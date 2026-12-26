"""Run the PC checkpoint paths with synthetic storage. No game, profiles or assets."""
from pathlib import Path
import subprocess
import tempfile

from cache_ownership import ENGINE, definitions
import engine_names


def run(tmp):
    state = (ENGINE / "game_state.cpp").read_text(encoding="utf-8")
    # Keep the conditional PC signature and the retail wrapper together.
    start = state.index("static __forceinline unsigned char game_state_saved_file_valid(")
    end = state.index('extern "C" unsigned char game_state_header_prepare_to_load(', start)
    change = state.index("    if (main_game_globals.map_change_pending) {",
                         state.index("void main_game_change_update()"))
    functions = [
        *definitions("game_state.cpp", """
            game_state_should_autosave_checkpoint game_state_delete_campaign_session_autosave
            game_state_release_load_buffer game_state_read_from_file
            game_state_try_and_load_from_persistent_storage
        """),
        state[start:end],
        *definitions("main.cpp", "main_save_map_and_exit_private"),
        "void process_map_change() {\n" + state[change:state.index("\n}", change) + 2],
    ]
    (tmp / "checkpoint_paths.inl").write_text("\n".join(functions), encoding="utf-8")
    test = Path(__file__).resolve().with_suffix(".cpp")
    exe = tmp / "checkpoint_overwrite.exe"
    command = ["clang++", "-std=c++17", "-fms-extensions", "-Wall", "-Wextra", "-Werror", "-I", tmp, test]
    subprocess.run([*command, *engine_names.arguments(command, tmp), "-o", exe], cwd=tmp, check=True)
    subprocess.run([exe], cwd=tmp, check=True, timeout=5)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        run(Path(directory))
