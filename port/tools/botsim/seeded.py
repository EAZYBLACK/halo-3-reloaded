"""Seeded all-bot matches without a window: what repeat.py and seeds.py start (see repeat.py for what a seed does)."""
import os
import shutil
import subprocess
import time

import paths
from botsim import ENGINES, REPO


def arguments(ap):
    ap.add_argument("--exe", default=os.path.join(REPO, "build-pc", "win64", "probe", "halo3_probe.exe"))
    ap.add_argument("--seed", type=int, default=1, help="which match (1 or more)")
    ap.add_argument("--map", type=int, default=320, help="map id, see botsim.py (320 is Guardian)")
    ap.add_argument("--engine", default="slayer", help=", ".join(sorted(ENGINES)))
    ap.add_argument("--teams", type=int, default=1, choices=(0, 1))
    ap.add_argument("--bots", type=int, default=7)
    ap.add_argument("--play", type=int, default=120, help="seconds of play to run, by the match's own clock")
    ap.add_argument("--set", action="append", default=[], metavar="NAME=VALUE", help="more environment for the game")


def play(args, exe, seed, out):
    """Play one match to args.play seconds and return its log. Each run has a data folder of its own."""
    local = os.environ.get("LOCALAPPDATA", "")
    main_data = os.path.join(local, "halo3")
    data = os.path.join(out, "data")
    shutil.rmtree(data, ignore_errors=True)
    os.makedirs(data)
    env = {k: v for k, v in os.environ.items() if not k.startswith("HALO3_")}
    env.update({
        "HALO3_DATA": data,
        "HALO3_CONFIG": os.path.join(data, "halo3.ini"),  # the settings as they come, not this machine's
        "HALO3_DISC": os.path.join(main_data, "disc"),
        "HALO3_SHADER_PACK": os.path.join(main_data, "shaders", "halo3_shaders.pack"),
        "PORT_STUB_CONTINUE": "1",
        "HALO3_SKIP_INTRO": "1",
        "HALO3_AUDIO_BACKEND": "null",
        "HALO3_LIVE_SERVER": "off",
        "HALO3_PROFILE_NAME": "BotSim",
        "HALO3_CUSTOM_BOTS": str(args.bots),
        "HALO3_BOT_LOG": "1",
        "HALO3_BOT_SIM": "1",
        "HALO3_BOT_SIM_SEED": str(seed),
        "HALO3_BOT_SIM_MAPS": str(args.map),
        "HALO3_BOT_SIM_TEAMS": str(args.teams),
        "HALO3_BOT_SIM_ENGINE": str(ENGINES.get(args.engine, args.engine)),
        "HALO3_INPUT_SCRIPT": "900000:space",  # (presses nothing in time: it keeps a controller signed in)
        "HALO3_VULKAN": "0",
        "HALO3_HEADLESS": "1",
        "HALO3_FAST_SIM": "1",
    })
    env.update(s.split("=", 1) for s in args.set)
    log = os.path.join(out, "game.log")
    started, last_tick, result = time.time(), -1, "time limit"
    with open(log, "wb") as f:
        game = subprocess.Popen([exe], cwd=os.path.join(local, "Programs", "Halo 3"), env=env, stdin=subprocess.DEVNULL,
                                stdout=f, stderr=subprocess.STDOUT, creationflags=0x08000000)
    try:
        while time.time() - started < 60 + args.play * 2:
            time.sleep(0.5)
            if game.poll() is not None:
                result = "the game exited with code %s" % game.returncode
                break
            with open(log, "rb") as f:
                f.seek(max(0, os.path.getsize(log) - 20000))
                tail = f.read()
            i = tail.rfind(b"botsim SUM t=")
            if i >= 0:
                last_tick = int(tail[i + 13:i + 23].split()[0])
            if last_tick >= args.play * 30 or b"ev=end" in tail:
                result = "done"
                break
            if last_tick < 0 and time.time() - started > 90:
                result = "no match started"
                break
    finally:
        if game.poll() is None:
            game.kill()
            game.wait(timeout=20)
    print("%s: %s, %d s of play in %.0f s" % (out, result, max(last_tick, 0) / 30, time.time() - started), flush=True)
    shutil.rmtree(data, ignore_errors=True)
    return log
