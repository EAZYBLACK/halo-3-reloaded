using System.Diagnostics;

namespace HaloReloaded;

// Only compiled into the local Windows launcher. The installed game supplies
// the paths and player, but its executable and update channel stay untouched.
internal static class DevGame
{
    static string Script()
    {
        string script = File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "dev-command.txt")).Trim();
        if (!Path.IsPathFullyQualified(script) || !File.Exists(script) ||
            !Path.GetExtension(script).Equals(".cmd", StringComparison.OrdinalIgnoreCase))
            throw new IOException("The Halo 3 development command is missing. Rebuild the dev launcher.");
        return script;
    }

    // Check the deployed app without opening the user's library, contacting a
    // service or running the build. An installable bundle would be unsafe here.
    public static int Check()
    {
        try
        {
            _ = Script();
            var assembly = typeof(DevGame).Assembly;
            using var art = assembly.GetManifestResourceStream("!AvaloniaResources");
            using var icon = assembly.GetManifestResourceStream("HaloReloaded.svg");
            return !DesktopIntegration.Available && Environment.Is64BitProcess &&
                art is { Length: > 100_000 } && icon is { Length: > 0 } ? 0 : 2;
        }
        catch (IOException) { return 2; }
    }

    internal static ProcessStartInfo StartInfo(Installation game, GameProfile profile)
    {
        string script = Script();
        // Give the build its own console for progress and interactive errors.
        // Expand the command path once, with delayed expansion disabled. No
        // player or library data is interpolated into a shell command.
        var start = new ProcessStartInfo(Path.Combine(Environment.SystemDirectory, "cmd.exe"))
        {
            UseShellExecute = false,
            WorkingDirectory = Path.GetDirectoryName(script)!,
            Arguments = "/d /v:off /s /c \"\"%HALO3_DEV_COMMAND%\"\""
        };
        var env = start.Environment;
        env["HALO3_DEV_COMMAND"] = script;
        env["HALO3_DATA"] = profile.Paths.Data;
        env["HALO3_CONFIG"] = profile.Paths.Config;
        env["HALO3_DLC"] = profile.Paths.Dlc;
        env["HALO3_DISC"] = profile.Paths.SavedDisc(Title.Halo3, game) ?? game.Disc;
        env["HALO3_LIVE_ACCOUNT"] = Path.Combine(profile.Paths.Data, "live_account.json");
        bool named = profile.Name != PlayerProfiles.Default;
        // An unset name lets the build script re-read the last launcher.ini
        // player. A space suppresses that fallback but normalises to an empty
        // name in builtin_player_one, preserving Player 1's original save ID.
        env["HALO3_PROFILE_NAME"] = named ? profile.Name : " ";
        env["HALO3_GAMERTAG"] = named ? profile.Name : null;
        env["RECOMPLAUNCHER"] = "1";
        env["RECOMPLAUNCHER_DATA"] = profile.Paths.Data;
        env["HALO_RELOADED_PLAYER"] = named ? profile.Name : null;
        return start;
    }

    public static async Task<RunResult> Play(Installation game, GameProfile profile)
    {
        using var process = Process.Start(StartInfo(game, profile))
            ?? throw new IOException("Could not start the Halo 3 development build.");
        await process.WaitForExitAsync();
        // A build error must never mark the installed game as needing setup (78).
        return process.ExitCode == 0 ? new(0, "") :
            new(1, $"The Halo 3 development command exited with code {process.ExitCode}.");
    }
}
