// Windows indicator for the local, pre-launch bot league. It can attach to a
// running worker. No game or server calls and no changes to saved results.
using System;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Globalization;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Web.Script.Serialization;
using System.Windows.Forms;

internal sealed class LeagueMonitor
{
    internal const int Goal = 1250;
    internal readonly string Root;
    internal string State, Detail, Last;
    internal int Saved, Forecast;
    private double interval;
    private DateTime lastFinish;
    private int day = -1;
    private DateTime lastScan, directoryStamp;
    private readonly JavaScriptSerializer json = new JavaScriptSerializer();
    private static readonly DateTime Epoch = new DateTime(1970, 1, 1, 0, 0, 0, DateTimeKind.Utc);

    internal LeagueMonitor(string root) { Root = root; }

    private sealed class Match
    {
        public string id { get; set; }
        public int map { get; set; }
        public long finishedAt { get; set; }
        public int[] scores { get; set; }

        public string MapName
        {
            get {
                switch (map) {
                    case 300: return "Construct";
                    case 310: return "High Ground";
                    case 320: return "Guardian";
                    case 330: return "Isolation";
                    case 350: return "Epitaph";
                    case 360: return "Snowbound";
                    case 380: return "Narrows";
                    case 390: return "The Pit";
                    default: return "Map " + map;
                }
            }
        }
    }

    // The worker owns a Windows byte-range lock even during a break. A leftover
    // empty file after a crash is not evidence that the worker is still alive.
    private bool Running()
    {
        string name = Path.Combine(Root, "worker.lock");
        if (!File.Exists(name)) return false;
        using (var file = new FileStream(name, FileMode.Open, FileAccess.Read, FileShare.ReadWrite | FileShare.Delete)) {
            try { file.Lock(0, 1); }
            catch (IOException ex) {
                if ((ex.HResult & 0xffff) == 33) return true; // ERROR_LOCK_VIOLATION
                throw;
            }
            file.Unlock(0, 1);
            return false;
        }
    }

    // Share delete access so the worker can rename a marker or remove a log at any time.
    private static string Tail(string file)
    {
        if (!File.Exists(file)) return "";
        using (var input = new FileStream(file, FileMode.Open, FileAccess.Read, FileShare.ReadWrite | FileShare.Delete)) {
            input.Position = Math.Max(0, input.Length - 4096);
            using (var reader = new StreamReader(input, Encoding.UTF8)) return reader.ReadToEnd().TrimEnd();
        }
    }

    private void ReadResults(DateTime now)
    {
        string folder = Path.Combine(Root, "results");
        int today = (int)(now.Date - Epoch).TotalDays;
        var stamp = Directory.GetLastWriteTimeUtc(folder);
        if (today == day && stamp == directoryStamp && now - lastScan < TimeSpan.FromSeconds(30)) return;
        string prefix = today.ToString(CultureInfo.InvariantCulture) + "-";
        int highest = -1, count = 0;
        string latest = null;
        foreach (string file in Directory.EnumerateFiles(folder, prefix + "*.json")) {
            string id = Path.GetFileNameWithoutExtension(file);
            int index;
            if (!int.TryParse(id.Substring(prefix.Length), out index) || index < 0 ||
                index >= Goal || id != prefix + index) continue;
            count++;
            if (index > highest) { highest = index; latest = file; }
        }
        string last = "No matches saved today";
        interval = 0;
        if (latest != null) {
            var result = json.Deserialize<Match>(Tail(latest));
            if (result == null || result.scores == null || result.scores.Length != 6 ||
                result.id != Path.GetFileNameWithoutExtension(latest) || result.finishedAt <= 0)
                throw new InvalidDataException("Invalid last result");
            last = result.MapName + "   \u00b7   " + Epoch.AddMilliseconds(result.finishedAt).ToLocalTime().ToString("HH:mm:ss");
            lastFinish = Epoch.AddMilliseconds(result.finishedAt);
            // The last 20 intervals include the between-game pause and load time.
            int sample = Math.Min(20, highest);
            if (sample >= 3 && highest + 1 == count) {
                var older = json.Deserialize<Match>(Tail(Path.Combine(folder, prefix + (highest - sample) + ".json")));
                if (older != null && older.finishedAt > 0)
                    interval = (result.finishedAt - older.finishedAt) / (1000.0 * sample);
            }
        }
        Saved = count;
        Last = last;
        day = today;
        directoryStamp = stamp;
        lastScan = now;
    }

    private void Set(string state, string detail) { State = state; Detail = detail; }

    internal static int ProgressWidth(int saved, int width)
    {
        if (saved <= 0) return 0;
        if (saved >= Goal) return width;
        return Math.Max(1, width * saved / Goal);
    }

    internal static int Project(int count, double seconds, DateTime last, DateTime now)
    {
        DateTime cutoff = now.Date.AddHours(23.75);
        if (seconds <= 0 || last > now || now >= cutoff || count >= Goal ||
            (now - last).TotalSeconds > Math.Max(180, 2 * seconds)) return 0;
        double remaining = Math.Min((cutoff - last).TotalSeconds, (cutoff - now).TotalSeconds + seconds);
        return count + (int)Math.Min(Goal - count, Math.Floor(remaining / seconds));
    }

    internal void Refresh(DateTime now)
    {
        ReadResults(now);
        string marker = Path.Combine(Root, "interrupted.json");
        bool running = Running();
        bool active = File.Exists(marker);
        bool pending = File.Exists(Path.Combine(Root, "pending.json"));
        bool stop = File.Exists(Path.Combine(Root, "stop"));
        Forecast = running && !stop ? Project(Saved, interval, lastFinish, now) : 0;
        if (!running) {
            if (active) Set("Interrupted", "The worker stopped during a match. Check the log.");
            else if (pending) Set("Stopped", "A completed match is still waiting to be saved.");
            else if (stop) Set("Stopped", "The worker stopped as requested.");
            else Set("Stopped", "The worker is offline. Saved results are safe.");
            return;
        }
        if (pending) { Set("Saving", "Recording the result and updating local ranks."); return; }
        if (active) {
            string raw = Tail(marker);
            var job = raw.Length == 0 ? null : json.Deserialize<Match>(raw);
            if (job == null || job.finishedAt > 0) { Set("Saving", "Updating the match record."); return; }
            TimeSpan age = now - File.GetLastWriteTimeUtc(marker);
            string log = Tail(Path.Combine(Root, "league.log"));
            int start = log.LastIndexOf("Starting " + job.id + "\r", StringComparison.Ordinal);
            if (start < 0) start = log.LastIndexOf("Starting " + job.id + "\n", StringComparison.Ordinal);
            if (start < 0 && log.EndsWith("Starting " + job.id, StringComparison.Ordinal)) start = log.Length;
            bool playing = start >= 0 && log.IndexOf("Slayer started ", start, StringComparison.Ordinal) >= 0;
            string phase = start < 0 ? "In progress" : playing ? "Playing" : "Loading";
            string detail = job.MapName + "   \u00b7   " + age.ToString(@"mm\:ss") + " elapsed";
            if (age.TotalMinutes > 15 || (phase == "Loading" && age.TotalSeconds > 120))
                Set("Check worker", "No result yet. " + detail);
            else Set(stop ? "Stopping" : phase, detail);
            return;
        }
        if (stop) Set("Stopping", "The worker will exit before the next match.");
        else BetweenMatches(now, Saved);
    }

    internal void BetweenMatches(DateTime now, int saved)
    {
        if (saved == Goal) Set("Day complete", "All matches saved. Resumes at 00:00 UTC.");
        else if (now.TimeOfDay >= new TimeSpan(23, 45, 0))
            Set("Day ended", "Daily window closed. Resumes at 00:00 UTC.");
        else Set("Waiting", "Worker running. Waiting for the next match.");
    }

    internal void Read()
    {
        try { Refresh(DateTime.UtcNow); }
        catch (Exception e) {
            // A marker can disappear or be half written as a match finishes.
            if (!(e is IOException || e is UnauthorizedAccessException || e is ArgumentException ||
                  e is InvalidOperationException || e is InvalidDataException)) throw;
            Set("Checking", "Waiting for a readable worker record.");
        }
    }
}

internal sealed class LeagueWindow : Form
{
    [DllImport("user32.dll")] private static extern bool SetProcessDPIAware();
    [DllImport("user32.dll")] private static extern bool DestroyIcon(IntPtr icon);

    private readonly LeagueMonitor league;
    private readonly NotifyIcon tray = new NotifyIcon();
    private readonly System.Windows.Forms.Timer timer = new System.Windows.Forms.Timer();
    private readonly Label state, detail, saved, last, time, coverage, projection;
    private readonly BotStandings rankings;
    private LeagueBoard board;
    private readonly Panel fill, track;
    private readonly Color light = Color.FromArgb(241, 247, 255), muted = Color.FromArgb(166, 187, 208);
    private readonly Color green = Color.FromArgb(77, 225, 173), blue = Color.FromArgb(105, 194, 255);
    private readonly Color red = Color.FromArgb(255, 130, 119), amber = Color.FromArgb(255, 201, 89);
    private readonly float scale;
    private bool quit, explained;
    private string previous;
    private Icon currentIcon;

    private int Px(int n) { return (int)Math.Round(n * scale); }

    private Label Caption(int x, int y, int w, int h, float size, Color color, bool bold, string text, bool right = false)
    {
        var label = new Label {
            Bounds = new Rectangle(Px(x), Px(y), Px(w), Px(h)),
            Font = new Font("Segoe UI", size, bold ? FontStyle.Bold : FontStyle.Regular),
            TextAlign = right ? ContentAlignment.MiddleRight : ContentAlignment.MiddleLeft,
            AutoEllipsis = true, ForeColor = color, Text = text
        };
        Controls.Add(label);
        return label;
    }

    private void Link(int x, int width, string label, Action action, bool primary = false)
    {
        var button = new Button {
            Text = label, Bounds = new Rectangle(Px(x), Px(266), Px(width), Px(32)),
            FlatStyle = FlatStyle.Flat, ForeColor = primary ? BackColor : light,
            BackColor = primary ? blue : Color.FromArgb(36, 57, 78),
            Font = new Font("Segoe UI", 9, FontStyle.Bold), Cursor = Cursors.Hand
        };
        button.FlatAppearance.BorderSize = 0;
        button.Click += delegate { action(); };
        Controls.Add(button);
    }

    private void Open(bool logs)
    {
        try {
            string error = Path.Combine(league.Root, "league-error.log");
            bool failed = league.State == "Interrupted" || league.State == "Stopped";
            string log = failed && File.Exists(error) && new FileInfo(error).Length > 0
                ? error : Path.Combine(league.Root, "league.log");
            if (logs && File.Exists(log)) Process.Start("notepad.exe", "\"" + log + "\"");
            else Process.Start("explorer.exe", "\"" + league.Root + "\"");
        } catch (System.ComponentModel.Win32Exception e) {
            MessageBox.Show(this, e.Message, "Bot League");
        }
    }

    protected override bool ShowWithoutActivation { get { return true; } }
    private void ShowBoard()
    {
        if (board == null || board.IsDisposed) {
            board = new LeagueBoard(rankings, scale, currentIcon);
            board.Show();
        }
        board.WindowState = FormWindowState.Normal;
        board.Activate();
    }

    private void RestorePanel()
    {
        Show();
        WindowState = FormWindowState.Normal;
        Activate();
    }

    private LeagueWindow(LeagueMonitor source, EventWaitHandle show)
    {
        league = source;
        rankings = new BotStandings(source.Root);
        AutoScaleMode = AutoScaleMode.None;
        using (var g = CreateGraphics()) scale = g.DpiX / 96f;
        ClientSize = new Size(Px(390), Px(318));
        BackColor = Color.FromArgb(15, 28, 43);
        FormBorderStyle = FormBorderStyle.FixedSingle;
        MaximizeBox = false;
        StartPosition = FormStartPosition.Manual;
        Rectangle work = Screen.PrimaryScreen.WorkingArea;
        Location = new Point(Math.Max(work.Left, work.Right - Width - Px(20)), work.Top + Px(24));
        Caption(18, 12, 220, 22, 9, muted, true, "HALO 3    /    BOT LEAGUE");
        time = Caption(233, 12, 139, 22, 9, muted, false, "", true);
        state = Caption(16, 37, 358, 40, 21, green, true, "");
        detail = Caption(18, 78, 356, 23, 9.5f, light, false, "");
        Caption(18, 115, 201, 23, 10, light, false, "Matches saved today");
        saved = Caption(219, 115, 153, 23, 10, light, true, "", true);
        track = new Panel { Bounds = new Rectangle(Px(21), Px(145), Px(348), Px(6)), BackColor = Color.FromArgb(48, 69, 91) };
        fill = new Panel { BackColor = blue, Height = track.Height };
        track.Controls.Add(fill);
        Controls.Add(track);
        Caption(18, 159, 210, 22, 9, muted, false, "Bots in today's matches");
        coverage = Caption(228, 159, 144, 22, 9, light, true, "", true);
        Caption(18, 182, 210, 22, 9, muted, false, "Projected total by 23:45 UTC");
        projection = Caption(228, 182, 144, 22, 9, blue, true, "", true);
        Caption(18, 205, 104, 22, 9, muted, false, "Last saved");
        last = Caption(124, 205, 248, 22, 9, light, false, "", true);
        Caption(18, 230, 356, 22, 9, muted, false, "No new matches after 23:45 UTC   \u00b7   Resumes 00:00 UTC");
        Link(21, 144, "Leaderboard", ShowBoard, true);
        Link(175, 104, "Open folder", delegate { Open(false); });
        Link(289, 80, "View log", delegate { Open(true); });

        var menu = new ContextMenuStrip();
        menu.Items.Add("Show status", null, delegate { RestorePanel(); });
        menu.Items.Add("Leaderboard", null, delegate { ShowBoard(); });
        menu.Items.Add("Open league folder", null, delegate { Open(false); });
        menu.Items.Add("View log", null, delegate { Open(true); });
        menu.Items.Add(new ToolStripSeparator());
        menu.Items.Add("Exit indicator only", null, delegate { quit = true; Close(); });
        tray.ContextMenuStrip = menu;
        tray.MouseClick += delegate(object sender, MouseEventArgs e) {
            if (e.Button == MouseButtons.Left) RestorePanel();
        };
        tray.BalloonTipClicked += delegate { RestorePanel(); };
        UpdateView();
        tray.Visible = true;
        timer.Interval = 2000;
        timer.Tick += delegate {
            if (show.WaitOne(0)) RestorePanel();
            UpdateView();
        };
        timer.Start();
    }

    private Icon StatusIcon(Color color, string shape)
    {
        using (var bmp = new Bitmap(32, 32))
        using (var g = Graphics.FromImage(bmp))
        using (var brush = new SolidBrush(color))
        using (var ink = new SolidBrush(BackColor))
        using (var pen = new Pen(BackColor, 3.5f)) {
            g.SmoothingMode = SmoothingMode.AntiAlias;
            g.FillEllipse(brush, 1, 1, 30, 30);
            if (shape == "done") g.DrawLines(pen, new[] { new Point(8, 16), new Point(14, 22), new Point(24, 10) });
            else if (shape == "stop") g.FillRectangle(ink, 10, 10, 12, 12);
            else if (shape == "play") g.FillPolygon(ink, new[] { new Point(12, 8), new Point(24, 16), new Point(12, 24) });
            else { g.FillRectangle(ink, 10, 9, 4, 14); g.FillRectangle(ink, 18, 9, 4, 14); }
            IntPtr handle = bmp.GetHicon();
            try { return (Icon)Icon.FromHandle(handle).Clone(); }
            finally { DestroyIcon(handle); }
        }
    }

    private void UpdateView()
    {
        league.Read();
        rankings.Read(DateTime.UtcNow);
        if (board != null && !board.IsDisposed) board.Reload(false);
        string s = league.State;
        bool stopped = s == "Stopped" || s == "Interrupted" || s == "Check worker";
        bool done = s == "Day complete" || s == "Day ended";
        bool game = s == "Playing" || s == "In progress" || s == "Loading";
        string count = league.Saved.ToString("N0");
        time.Text = "Updated " + DateTime.Now.ToString("HH:mm:ss");
        state.Text = s;
        detail.Text = league.Detail;
        saved.Text = count + " / " + LeagueMonitor.Goal.ToString("N0");
        projection.Text = league.Forecast > 0 ? "About " + league.Forecast.ToString("N0") :
            done ? "Closed" : "\u2014";
        coverage.Text = rankings.Unavailable ? "Updating" :
            (rankings.ActiveToday == BotStandings.Size ? "All " : "") + rankings.ActiveToday.ToString("N0");
        last.Text = league.Last ?? "Checking results";
        fill.Width = LeagueMonitor.ProgressWidth(league.Saved, track.Width);
        Text = s + "  |  Bot League  " + count + " saved";
        string tip = "Bot League  \u00b7  " + s + "  \u00b7  " + count + " matches today";
        if (tray.Text != tip) tray.Text = tip;
        if (s == previous) return;
        Color color = stopped ? red : done ? blue : game ? green : amber;
        state.ForeColor = color;
        Icon old = currentIcon;
        currentIcon = StatusIcon(color, stopped ? "stop" : done ? "done" : game ? "play" : "pause");
        tray.Icon = Icon = currentIcon;
        if (old != null) old.Dispose();
        if (previous != null && (done || stopped)) {
            tray.ShowBalloonTip(10000, "Bot League - " + s, count + " saved today. " + league.Detail,
                                stopped ? ToolTipIcon.Warning : ToolTipIcon.Info);
        }
        previous = s;
    }

    protected override void OnFormClosing(FormClosingEventArgs e)
    {
        if (!quit && e.CloseReason == CloseReason.UserClosing) {
            e.Cancel = true;
            Hide();
            if (!explained)
                tray.ShowBalloonTip(4500, "Bot League", "Still monitoring. Click the tray icon to reopen.", ToolTipIcon.Info);
            explained = true;
            return;
        }
        timer.Dispose();
        tray.Visible = false;
        tray.ContextMenuStrip.Dispose();
        tray.Dispose();
        if (board != null && !board.IsDisposed) board.Close();
        if (currentIcon != null) currentIcon.Dispose();
        base.OnFormClosing(e);
    }

    [STAThread]
    public static void Main(string[] args)
    {
        SetProcessDPIAware();
        Application.EnableVisualStyles();
        var source = new LeagueMonitor(AppDomain.CurrentDomain.BaseDirectory);
        bool first;
        string name = @"Local\Halo3BotLeagueStatus-" + source.Root.ToUpperInvariant().GetHashCode();
        using (var show = new EventWaitHandle(false, EventResetMode.AutoReset, name, out first)) {
            if (!first) { show.Set(); return; }
            var panel = new LeagueWindow(source, show);
            if (Array.IndexOf(args, "--leaderboard") >= 0)
                panel.Shown += delegate { panel.ShowBoard(); };
            Application.Run(panel);
        }
    }
}
