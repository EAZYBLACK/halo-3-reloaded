// Local Lone Wolves standings. The compiled-in roster is the same ordered
// list as the game's. Only committed score records can put a bot on the board.
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Text.RegularExpressions;
using System.Web.Script.Serialization;
using System.Windows.Forms;

internal sealed class BotStanding
{
    internal string Name, Tag;
    internal int Rank, Skill, Games, Wins, Today;
    internal double Rating;
    internal double WinRate { get { return Games == 0 ? 0 : (double)Wins / Games; } }
}

internal sealed class BotStandings
{
    internal const int Size = 1000;
    internal List<BotStanding> Rows = new List<BotStanding>();
    internal int ActiveToday, Ranked;
    internal bool Unavailable;
    private readonly MatchCollection roster;
    private readonly string file;
    private DateTime stamp, day;
    private readonly JavaScriptSerializer json = new JavaScriptSerializer { MaxJsonLength = 16 * 1024 * 1024 };

    internal BotStandings(string root)
    {
        file = Path.Combine(root, "standings", "stats.json");
        using (var input = Assembly.GetExecutingAssembly().GetManifestResourceStream("BotPersonas"))
        using (var reader = new StreamReader(input)) {
            roster = Regex.Matches(reader.ReadToEnd(), @"^[ \t]*\{\s*""([^""]+)""\s*,\s*""([^""]+)""", RegexOptions.Multiline);
        }
        if (roster.Count != Size) throw new InvalidDataException("Wrong bot roster size");
    }

    // Keep the original 150 profiles and the reserved historical IDs separate.
    internal static string Profile(int number)
    {
        int suffix = number <= 150 ? 0x8000 + number : 0x8100 + number - 151;
        return "0009B0700000" + suffix.ToString("X4");
    }

    private void Load(DateTime now)
    {
        DateTime modified = File.GetLastWriteTimeUtc(file);
        if (stamp == modified && now.Date == day && !Unavailable) return;
        var stats = new Dictionary<string, Dictionary<string, object>>();
        if (File.Exists(file)) {
            using (var stream = new FileStream(file, FileMode.Open, FileAccess.Read, FileShare.ReadWrite | FileShare.Delete))
            using (var reader = new StreamReader(stream))
                stats = json.Deserialize<Dictionary<string, Dictionary<string, object>>>(reader.ReadToEnd());
            if (stats == null) throw new InvalidDataException("Missing standings");
        }
        string prefix = (now.Date - new DateTime(1970, 1, 1)).Days.ToString(CultureInfo.InvariantCulture) + "-";
        var rows = new List<BotStanding>(Size);
        for (int n = 1; n <= Size; n++) {
            var profile = roster[n - 1].Groups;
            var bot = new BotStanding { Name = profile[1].Value, Tag = profile[2].Value };
            Dictionary<string, object> record;
            if (stats.TryGetValue(Profile(n), out record)) {
                var playlist = (Dictionary<string, object>)record["11"];
                var rating = (Dictionary<string, object>)record["4294901769"]; // 0xffff0009
                bot.Games = Convert.ToInt32(playlist["2"]);
                bot.Wins = Convert.ToInt32(playlist["3"]);
                bot.Skill = Convert.ToInt32(playlist["4"]);
                // The server stores mu in units of the initial standard deviation.
                bot.Rating = Math.Round(Convert.ToDouble(rating["63"]) * 8.3333, 2, MidpointRounding.AwayFromZero);
                foreach (string id in (System.Collections.IEnumerable)record["botLeagueBank"])
                    if (id.StartsWith(prefix, StringComparison.Ordinal)) bot.Today++;
            }
            rows.Add(bot);
        }
        rows = rows.OrderByDescending(b => b.Skill).ThenByDescending(b => b.Rating)
                   .ThenByDescending(b => b.Wins).ThenBy(b => b.Name, StringComparer.OrdinalIgnoreCase).ToList();
        BotStanding previous = null;
        int ranked = 0;
        foreach (var b in rows) {
            if (b.Games == 0) continue;
            ++ranked;
            b.Rank = previous != null && previous.Skill == b.Skill && previous.Rating == b.Rating &&
                     previous.Wins == b.Wins ? previous.Rank : ranked;
            previous = b;
        }
        Rows = rows;
        Ranked = ranked;
        ActiveToday = rows.Count(b => b.Today > 0);
        day = now.Date;
        stamp = modified;
    }

    internal void Read(DateTime now)
    {
        try { Load(now); Unavailable = false; }
        catch (Exception e) {
            if (!(e is IOException || e is UnauthorizedAccessException || e is InvalidDataException ||
                  e is InvalidOperationException || e is ArgumentException || e is InvalidCastException ||
                  e is KeyNotFoundException || e is FormatException || e is OverflowException)) throw;
            Unavailable = true; // retain the last valid table and retry on the next tick
        }
    }

    internal List<BotStanding> Select(string query, bool includeUnplayed, int column, bool descending)
    {
        string search = query.Trim();
        var list = Rows.Where(b => (includeUnplayed || b.Games != 0) &&
            (b.Name.IndexOf(search, StringComparison.OrdinalIgnoreCase) >= 0 ||
             b.Tag.IndexOf(search, StringComparison.OrdinalIgnoreCase) >= 0));
        Func<BotStanding, IComparable> key;
        switch (column) {
            case 1: key = b => b.Name; break;
            case 2: key = b => b.Tag; break;
            case 3: key = b => b.Skill; break;
            case 4: key = b => b.Rating; break;
            case 5: key = b => b.Games; break;
            case 6: key = b => b.Wins; break;
            case 7: key = b => b.WinRate; break;
            case 8: key = b => b.Today; break;
            default: key = b => b.Rank; break;
        }
        var ordered = list.OrderBy(b => b.Games == 0);
        return (descending ? ordered.ThenByDescending(key) : ordered.ThenBy(key)).ToList();
    }
}

internal sealed class LeagueBoard : Form
{
    private sealed class StandingsGrid : DataGridView
    {
        internal StandingsGrid() { DoubleBuffered = true; }
    }

    private readonly StandingsGrid table = new StandingsGrid();
    private readonly TextBox search = new TextBox();
    private readonly CheckBox showAll = new CheckBox();
    private readonly Label count = new Label();
    private readonly BotStandings standings;
    private readonly Color ink = Color.FromArgb(241, 247, 255), muted = Color.FromArgb(166, 187, 208);
    private readonly Color blue = Color.FromArgb(105, 194, 255), green = Color.FromArgb(77, 225, 173);
    private readonly float scale;
    private List<BotStanding> visible = new List<BotStanding>(), source;
    private bool descending, stale;
    private int sortColumn;

    private int Px(int n) { return (int)Math.Round(scale * n); }
    private Rectangle Box(int x, int y, int width, int height)
    {
        return new Rectangle(Px(x), Px(y), Px(width), Px(height));
    }

    internal LeagueBoard(BotStandings rankings, float dpi, Icon icon)
    {
        standings = rankings;
        scale = dpi;
        AutoScaleMode = AutoScaleMode.None;
        Text = "Lone Wolves leaderboard  |  Bot League";
        Icon = (Icon)icon.Clone();
        StartPosition = FormStartPosition.CenterScreen;
        BackColor = Color.FromArgb(15, 28, 43);
        ForeColor = ink;
        Font = new Font("Segoe UI", 10);
        ClientSize = new Size(Px(830), Px(565));
        MinimumSize = new Size(Px(620), Px(380));

        Controls.Add(new Label { Text = "LONE WOLVES    /    LOCAL RANKS", ForeColor = blue,
            Font = new Font("Segoe UI", 9, FontStyle.Bold), Bounds = Box(18, 16, 302, 21) });
        Controls.Add(new Label { Text = "Leaderboard", Bounds = Box(16, 38, 300, 40),
            Font = new Font("Segoe UI", 21, FontStyle.Bold) });
        count.Bounds = Box(319, 42, 492, 30);
        count.Anchor = AnchorStyles.Right | AnchorStyles.Top;
        count.TextAlign = ContentAlignment.MiddleRight;
        count.ForeColor = green;
        Controls.Add(count);
        Controls.Add(new Label { Text = "Gamertag or service tag", ForeColor = muted, Bounds = Box(18, 93, 164, 24) });
        search.Bounds = Box(189, 90, 264, 27);
        search.BackColor = Color.FromArgb(34, 54, 75);
        search.ForeColor = ink;
        search.AccessibleName = "Search by gamertag or service tag";
        search.TextChanged += delegate { Reload(true); };
        Controls.Add(search);
        showAll.Text = "Include unplayed bots";
        showAll.Bounds = Box(624, 89, 185, 26);
        showAll.Anchor = AnchorStyles.Top | AnchorStyles.Right;
        showAll.CheckedChanged += delegate { Reload(true); };
        Controls.Add(showAll);

        table.Bounds = Box(20, 131, 790, 369);
        table.Anchor = AnchorStyles.Top | AnchorStyles.Bottom | AnchorStyles.Left | AnchorStyles.Right;
        table.BorderStyle = BorderStyle.None;
        table.BackgroundColor = BackColor;
        table.EnableHeadersVisualStyles = false;
        table.RowHeadersVisible = false;
        table.AllowUserToAddRows = table.AllowUserToDeleteRows = table.AllowUserToResizeRows = false;
        table.AllowUserToResizeColumns = false;
        table.MultiSelect = false;
        table.ReadOnly = table.VirtualMode = true;
        table.SelectionMode = DataGridViewSelectionMode.FullRowSelect;
        table.CellBorderStyle = DataGridViewCellBorderStyle.None;
        table.ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle.None;
        table.ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode.DisableResizing;
        table.ColumnHeadersHeight = Px(34);
        table.RowTemplate.Height = Px(32);
        table.DefaultCellStyle = new DataGridViewCellStyle {
            ForeColor = ink, BackColor = Color.FromArgb(20, 36, 52),
            SelectionForeColor = Color.White, SelectionBackColor = Color.FromArgb(34, 75, 106),
            Alignment = DataGridViewContentAlignment.MiddleCenter };
        table.AlternatingRowsDefaultCellStyle.BackColor = Color.FromArgb(24, 42, 60);
        table.ColumnHeadersDefaultCellStyle = new DataGridViewCellStyle {
            BackColor = Color.FromArgb(37, 59, 82), ForeColor = muted,
            Font = new Font("Segoe UI", 9, FontStyle.Bold), Alignment = DataGridViewContentAlignment.MiddleCenter };
        string[] labels = { "#", "Gamertag", "Tag", "Skill", "Rating", "Games", "Wins", "Win %", "Today" };
        int[] widths = { 57, 173, 64, 71, 88, 80, 75, 85, 80 };
        for (int i = 0; i < labels.Length; i++) {
            var col = new DataGridViewTextBoxColumn { HeaderText = labels[i], Width = Px(widths[i]),
                SortMode = DataGridViewColumnSortMode.Programmatic };
            if (i == 1) {
                col.MinimumWidth = Px(156);
                col.AutoSizeMode = DataGridViewAutoSizeColumnMode.Fill;
                col.DefaultCellStyle.Alignment = DataGridViewContentAlignment.MiddleLeft;
                col.HeaderCell.Style.Alignment = DataGridViewContentAlignment.MiddleLeft;
            }
            if (i == 3) col.DefaultCellStyle.ForeColor = green;
            if (i == 4) col.DefaultCellStyle.ForeColor = blue;
            table.Columns.Add(col);
        }
        table.Columns[4].ToolTipText = "Estimated TrueSkill mean, on the scale where a new bot starts at 25.";
        table.Columns[8].ToolTipText = "Matches played today, counted from midnight UTC.";
        table.CellValueNeeded += CellValue;
        table.ColumnHeaderMouseClick += delegate(object sender, DataGridViewCellMouseEventArgs e) {
            if (e.ColumnIndex < 0) return;
            table.Columns[sortColumn].HeaderCell.SortGlyphDirection = SortOrder.None;
            descending = sortColumn == e.ColumnIndex ? !descending : e.ColumnIndex >= 3;
            sortColumn = e.ColumnIndex;
            Reload(true);
        };
        Controls.Add(table);
        Controls.Add(new Label { Text = "Ranked by skill, then rating and wins. Top-three finishes count as wins, including ties.",
            ForeColor = muted, Font = new Font("Segoe UI", 9), Bounds = Box(18, 513, 790, 39),
            Anchor = AnchorStyles.Left | AnchorStyles.Right | AnchorStyles.Bottom });
        KeyPreview = true;
        KeyDown += delegate(object sender, KeyEventArgs e) {
            if (e.Control && e.KeyCode == Keys.F) { search.Focus(); search.SelectAll(); e.SuppressKeyPress = true; }
            if (e.KeyCode == Keys.Escape) Close();
        };
        Reload(true);
    }

    internal void Reload(bool reset)
    {
        if (!reset && source == standings.Rows && stale == standings.Unavailable) return;
        source = standings.Rows;
        stale = standings.Unavailable;
        int top = reset ? 0 : Math.Max(0, table.FirstDisplayedScrollingRowIndex);
        string selected = !reset && table.CurrentRow != null && table.CurrentRow.Selected ?
            visible[table.CurrentRow.Index].Name : null;
        visible = standings.Select(search.Text, showAll.Checked, sortColumn, descending);
        count.Text = stale ? "Waiting for local standings" :
            string.Format("{0:N0} ranked   \u00b7   {1:N0} played today   \u00b7   {2:N0} shown",
                          standings.Ranked, standings.ActiveToday, visible.Count);
        table.Columns[sortColumn].HeaderCell.SortGlyphDirection = descending ? SortOrder.Descending : SortOrder.Ascending;
        table.RowCount = visible.Count;
        table.ClearSelection();
        if (visible.Count > 0) {
            int index = selected == null ? -1 : visible.FindIndex(b => b.Name == selected);
            if (index >= 0) table.CurrentCell = table[1, index];
            table.FirstDisplayedScrollingRowIndex = Math.Min(top, visible.Count - 1);
        }
        table.Invalidate();
    }

    private void CellValue(object sender, DataGridViewCellValueEventArgs e)
    {
        if (e.RowIndex < 0 || e.RowIndex >= visible.Count) return;
        BotStanding b = visible[e.RowIndex];
        bool played = b.Games != 0;
        switch (e.ColumnIndex) {
            case 0: e.Value = played ? b.Rank.ToString() : "\u2014"; break;
            case 1: e.Value = b.Name; break;
            case 2: e.Value = b.Tag; break;
            case 3: e.Value = played ? b.Skill.ToString() : "\u2014"; break;
            case 4: e.Value = played ? b.Rating.ToString("F2") : "\u2014"; break;
            case 5: e.Value = b.Games; break;
            case 6: e.Value = b.Wins; break;
            case 7: e.Value = played ? b.WinRate.ToString("0.#%") : "\u2014"; break;
            case 8: e.Value = b.Today; break;
        }
    }
}
