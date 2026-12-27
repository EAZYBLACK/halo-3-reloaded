using Avalonia;
using Avalonia.Automation;
using Avalonia.Controls;
using Avalonia.Headless;
using Avalonia.Interactivity;
using Avalonia.Threading;
using Avalonia.VisualTree;

namespace HaloReloaded.Tests;

internal static class Check
{
    sealed class StandIn : IPackages, IGameProcess
    {
        public List<Command> Calls { get; } = [];
        public Task<Release> Find(Title title, bool beta, string? exact, CancellationToken token) =>
            throw new InvalidOperationException("Unexpected update check");
        public Task Fetch(Release release, string destination, Action<double> report, CancellationToken token) =>
            throw new InvalidOperationException("Unexpected download");
        public Task<RunResult> Run(Command command, Action<double, string>? progress, CancellationToken token)
        {
            Calls.Add(command);
            return Task.FromResult(new RunResult(0, ""));
        }
    }

    static void Require(bool ok, string message)
    {
        if (!ok) throw new InvalidOperationException(message);
    }

    [STAThread]
    static void Main()
    {
        string root = Path.Combine(AppContext.BaseDirectory, "fixture");
        var store = new LibraryStore(root);
        var fixtures = new StandIn();
        var h3 = new Installation(Path.Combine(root, "Halo3.exe"), "v1.0.0", false,
            Disc: Path.Combine(root, "disc"), LinkedPaths: store.Paths(Title.Halo3));
        var odst = new Installation(Path.Combine(root, "ODST.exe"), "v1.0.0", false,
            LinkedPaths: store.Paths(Title.Odst));
        const string pilot = "Test Pilot";
        store.Save(store.Current with { Offline = true, Selected = Game.Odst, Profile = pilot,
            Halo3 = new(h3), Odst = new(odst) });
        var engine = new GameLibrary(store, fixtures, fixtures);
        var script = Path.Combine(root, "Play (Dev) & Test.cmd");
        var marker = Path.Combine(root, "result.txt");
        // Only the test host gets this pointer. Never run the actual build command.
        File.WriteAllText(Path.Combine(AppContext.BaseDirectory, "dev-command.txt"), script);
        File.WriteAllText(script, "@exit /b 78\r\n");
        var player = engine.Profiles[Title.Halo3];
        var env = DevGame.StartInfo(h3, player with { Name = PlayerProfiles.Default }).Environment;
        Require(env["HALO3_PROFILE_NAME"] == " " && env["HALO_RELOADED_PLAYER"] == null &&
            env["HALO3_GAMERTAG"] == null, "Player 1 must not inherit another name");
        var failure = DevGame.Play(h3, player).GetAwaiter().GetResult();
        Require(failure.ExitCode == 1 && failure.Message.Contains("78"), "Dev errors must not request setup");
        File.WriteAllText(script, "@echo off\r\n" +
            "echo [%HALO3_PROFILE_NAME%][%HALO3_GAMERTAG%][%HALO_RELOADED_PLAYER%][%RECOMPLAUNCHER%]>result.txt\r\n" +
            "echo %HALO3_DATA%>>result.txt\r\necho %HALO3_DISC%>>result.txt\r\nexit /b 0\r\n");

        AppBuilder.Configure<App>().UseSkia().UseHeadless(new AvaloniaHeadlessPlatformOptions
            { UseHeadlessDrawing = false }).SetupWithoutStarting();
        var window = new LauncherWindow(engine, automatic: false);
        window.Show();
        Button? Find(string name) => window.GetVisualDescendants().OfType<Button>()
            .FirstOrDefault(b => AutomationProperties.GetName(b) == name);
        void Click(string name)
        {
            var button = Find(name) ?? throw new InvalidOperationException("Missing " + name);
            button.RaiseEvent(new RoutedEventArgs(Button.ClickEvent));
            Dispatcher.UIThread.RunJobs();
        }
        void Play(string button, Func<bool> ran)
        {
            Click(button);
            var limit = DateTime.UtcNow.AddSeconds(8);
            while ((!ran() || engine.Busy || !window.IsVisible) && DateTime.UtcNow < limit)
            {
                Dispatcher.UIThread.RunJobs();
                Thread.Sleep(10);
            }
            Require(ran() && window.IsVisible && !engine.Busy, button + " did not return to the launcher");
        }
        Dispatcher.UIThread.RunJobs();
        Require(window.Title == "Halo Reloaded (Dev)", "Missing dev title");
        Play("PLAY DEV", () => File.Exists(marker));
        Require(File.ReadAllLines(marker).SequenceEqual(new[] { $"[{pilot}][{pilot}][{pilot}][1]",
            player.Paths.Data, h3.Disc }), "Wrong profile, data or disc");
        Require(fixtures.Calls.Count == 0 && store.Current.Halo3.Install == h3, "Used or replaced installed Halo 3");
        Click("ODST");
        Require(Find("PLAY") != null && Find("PLAY DEV") == null, "ODST should keep its normal action");
        Play("PLAY", () => fixtures.Calls.Count > 0);
        Require(fixtures.Calls.Single().Program == odst.Entry, "ODST should run its installed program");
        window.Close();
        Console.WriteLine("Dev launch, player selection, failure handling, return to launcher and ODST passed.");
    }
}
