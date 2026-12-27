// Use the status build inputs with /main:LeagueStatusTest. Never starts a game.
using System;
using System.IO;
using System.Linq;

internal static class LeagueStatusTest
{
    static void Expect(LeagueMonitor monitor, DateTime now, string state, int count)
    {
        monitor.Refresh(now);
        if (monitor.State != state || count != monitor.Saved)
            throw new Exception("Wanted " + state + " and " + count + ", got " + monitor.State + " and " + monitor.Saved);
    }

    public static void Main(string[] args)
    {
        var root = Path.Combine(Path.GetTempPath(), "h3-league-test-" + Guid.NewGuid().ToString("N"));
        var folder = Directory.CreateDirectory(Path.Combine(root, "results"));
        var monitor = new LeagueMonitor(root);
        var now = DateTime.UtcNow.Date.AddHours(12);
        var id = (now - new DateTime(1970, 1, 1)).Days + "-0";
        string marker = Path.Combine(root, "interrupted.json"), pending = Path.Combine(root, "pending.json");
        string entry = "{\"id\":\"" + id + "\",\"map\":320}";
        try {
            CheckBoard(root, now, id);
            Expect(monitor, now, "Stopped", 0);
            File.WriteAllText(marker, entry);
            Expect(monitor, now, "Interrupted", 0);
            using (var file = new FileStream(Path.Combine(root, "worker.lock"), FileMode.Create, FileAccess.ReadWrite, FileShare.ReadWrite)) {
                file.Lock(0, 1);
                string log = Path.Combine(root, "league.log");
                File.WriteAllText(log, "Slayer started 380 [1,2,3,4,5,6]\r\nStarting " + id + "\r\n");
                File.SetLastWriteTimeUtc(marker, now.AddSeconds(-5));
                Expect(monitor, now, "Loading", 0);
                File.AppendAllText(log, "Slayer started 320 [1,2,3,4,5,6]\r\n");
                Expect(monitor, now, "Playing", 0);
                if (!monitor.Detail.Contains("Guardian")) throw new Exception("Wrong map");
                Expect(monitor, now.AddMinutes(16), "Check worker", 0);
                File.Move(marker, pending);
                Expect(monitor, now, "Saving", 0);
                File.Delete(pending);
                string saved = entry.TrimEnd('}') + ",\"scores\":[3,4,5,1,2,6],\"finishedAt\":1798395374608}";
                File.WriteAllText(Path.Combine(folder.FullName, id + ".json"), saved);
                File.WriteAllText(Path.Combine(folder.FullName, id + ".json.tmp"), saved);
                Expect(monitor, now, "Waiting", 1);
                if (!monitor.Last.Contains("Guardian")) throw new Exception("Missing last result");
                Expect(monitor, now.Date.AddHours(23.75), "Day ended", 1);
                monitor.BetweenMatches(now, 1250);
                if (monitor.State != "Day complete") throw new Exception("Full day not recognised");
                Expect(monitor, now.Date.AddDays(1), "Waiting", 0);
                file.Unlock(0, 1);
            }
            Expect(monitor, now, "Stopped", 1);
            if (args.Length == 1) {
                var live = new LeagueMonitor(args[0]);
                live.Refresh(DateTime.UtcNow);
                Console.WriteLine("{0} | {1} | {2} saved | {3}", live.State, live.Detail, live.Saved, live.Last);
                var board = new BotStandings(args[0]);
                board.Read(DateTime.UtcNow);
                if (board.Unavailable || board.Rows.Sum(b => b.Today) != 6 * live.Saved)
                    throw new Exception("Standings and saved matches differ");
                Console.WriteLine("{0} ranked, {1} active today, projection {2}, leader {3}",
                    board.Ranked, board.ActiveToday, live.Forecast, board.Rows[0].Name);
            }
            Console.WriteLine("Indicator tests passed");
        } finally {
            Directory.Delete(root, true);
        }
    }

    private static void CheckBoard(string root, DateTime now, string id)
    {
        if (BotStandings.Profile(150) != "0009B07000008096" || BotStandings.Profile(151) != "0009B07000008100" ||
            BotStandings.Profile(1000) != "0009B07000008451") throw new Exception("Incorrect profile mapping");
        var board = new BotStandings(root);
        board.Read(now);
        if (board.Rows.Count != 1000 || board.Ranked != 0) throw new Exception("Missing roster");
        var standings = Directory.CreateDirectory(Path.Combine(root, "standings"));
        string file = Path.Combine(standings.FullName, "stats.json");
        string row = ":{\"11\":{\"2\":1,\"3\":1,\"4\":3},\"4294901769\":{\"63\":3},\"botLeagueBank\":[\"" + id + "\"]}";
        File.WriteAllText(file, "{\"0009B07000008001\"" + row + ",\"0009B07000008100\"" + row +
            ",\"0009B07000008451\"" + row.Replace("\"63\":3", "\"63\":2.89") + "}");
        board.Read(now);
        if (board.Unavailable || board.Ranked != 3 || board.ActiveToday != 3 ||
            board.Rows[0].Rating != 25 || board.Rows[1].Rank != 1 || board.Rows[2].Rank != 3 ||
            board.Select("DARKHORSE82", false, 0, false).Count != 1 ||
            board.Select("D42", false, 0, false).Count == 0 ||
            board.Select("", false, 4, false)[0].Rank != 3 ||
            board.Select("", true, 0, false).Count != 1000) throw new Exception("Incorrect leaderboard");
        board.Read(now.AddDays(1));
        if (board.ActiveToday != 0 || board.Ranked != 3) throw new Exception("Bad standings at midnight");
        string original = "{\"asOf\":1798395374000,\"1\":{\"4\":146,\"5\":32}," +
            "\"11\":{\"2\":34,\"3\":20,\"4\":12},\"4294901769\":{\"63\":2.79}}";
        string combined = "{\"1\":{\"4\":147,\"5\":32},\"11\":{\"2\":35,\"3\":21,\"4\":13}," +
            "\"4294901769\":{\"63\":2.80},\"botLeagueOrigin\":" + original + ",\"botLeagueBank\":[\"" + id + "\"]}";
        File.WriteAllText(file, "{\"0009B07000008001\":" + combined + ",\"0009B07000008100\"" + row + "}");
        board.Read(now);
        var server = board.Select("", false, 0, false, true).Single();
        if (board.Unavailable || board.ActiveToday != 2 || board.Ranked != 2 || board.Rows[0].Skill != 13 ||
            board.Rows[0].CareerExp != 115 || board.Rows[0].Games != 35 || board.Rows[0].Wins != 21 ||
            server.Skill != 12 || server.CareerExp != 114 || server.Games != 34 || server.Wins != 20 || server.Today != 0)
            throw new Exception("Server and combined standings differ from their respective records");
        if (LeagueMonitor.ProgressWidth(0, 348) != 0 ||
            LeagueMonitor.ProgressWidth(1, 348) != 1 ||
            LeagueMonitor.ProgressWidth(187, 348) != 52 ||
            LeagueMonitor.ProgressWidth(1249, 348) != 347 ||
            LeagueMonitor.ProgressWidth(1250, 348) != 348)
            throw new Exception("Progress bar must track the daily match count");
        DateTime start = now.Date.AddHours(20);
        if (LeagueMonitor.Project(100, 60, start, start) != 325 ||
            LeagueMonitor.Project(1249, 60, start, start) != 1250 ||
            LeagueMonitor.Project(100, 60, start, start.AddHours(1)) != 0)
            throw new Exception("Bad daily projection");
    }
}
