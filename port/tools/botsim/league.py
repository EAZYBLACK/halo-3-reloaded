"""Serial Windows runner for real, headless, offline Slayer games. See LEAGUE.md."""
import argparse
from contextlib import nullcontext
import ctypes
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time


class Scoreboard:
    """Only a final L line for each assigned persona, bracketed by simulation start/end."""
    def __init__(self, job):
        self.job = job
        self.start = None
        self.end = None
        self.seats = {}
        self.scores = {}

    def feed(self, line):
        lower = line.lower()
        if any(s in lower for s in ("out of memory", "device_lost", "device lost", "allocation failed")):
            raise RuntimeError("Game reported resource pressure")
        match = re.search(r'botsim ([MLK]) t=(\d+) (.*)', line)
        if not match:
            return None
        kind, tick, data = match.groups()
        tick = int(tick)
        fields = dict(re.findall(r'(\w+)=(-?\w+)', data))
        if kind == 'M' and fields.get('ev') == 'start':
            if self.start is not None or fields.get('teams') != '0' or fields.get('ab') != '0' or \
                    fields.get('engine') != '2' or int(fields['map']) != self.job['map']:
                raise ValueError("Wrong game, map or rules")
            self.start = tick
        elif kind == 'L':
            number = int(fields['profile'])
            seat = int(fields['p'])
            if (self.start is None or number not in self.job['players'] or number in self.seats.values()
                    or seat in self.seats or not 0 <= seat < 16):
                raise ValueError("Unexpected or repeated profile")
            if self.end is not None and tick != self.end:
                raise ValueError("Mixed scoreboards")
            self.end = tick
            self.seats[seat] = number
        elif kind == 'K':
            if self.end is None:
                return None
            number = self.seats.get(int(fields['p']))
            if tick != self.end or not number or number in self.scores:
                raise ValueError("Unmatched final score")
            self.scores[number] = int(fields['score'])
        elif fields.get('ev') == 'end':
            if self.start is None or tick != self.end or len(self.scores) != 6:
                raise ValueError("Missing final scores")
            scores = [self.scores[n] for n in self.job['players']]
            duration = tick - self.start
            if (not 300 <= duration <= 108000 or max(scores) < 1 or max(scores) > 30 or
                    min(scores) < -200 or (max(scores) < 25 and duration < 14370)):
                raise ValueError("Incomplete Slayer result")
            return dict(self.job, ticks=duration, scores=scores)
        return None


def memory_ok():
    # MEMORYSTATUSEX: first two DWORDs, then seven DWORDLONGs.
    status = (ctypes.c_ulonglong * 8)()
    status[0] = ctypes.sizeof(status)
    if not ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)):
        raise OSError("Cannot check system memory")
    return status[2] >= 3 * 1024**3 and (status[0] >> 32) < 85


def play(args, job, folder):
    if not memory_ok():
        raise RuntimeError("Low memory before game")
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith(('HALO3_', 'PORT_'))}
    env.update(HALO3_DATA=str(folder), HALO3_DISC=str(args.disc), HALO3_SHADER_PACK=str(args.pack),
               HALO3_LIVE_SERVER="off", HALO3_LAN="0", HALO3_PORT_MAPPING="0", HALO3_PROFILE_NAME="BotSim",
               HALO3_CUSTOM_BOTS="5", HALO3_BOT_SIM="1", HALO3_BOT_SIM_ENGINE="2", HALO3_BOT_SIM_TEAMS="0",
               HALO3_BOT_SIM_MAPS=str(job['map']), HALO3_BOT_SIM_SEED=str(job['seed']),
               HALO3_BOT_LEAGUE=','.join(str(n) for n in job['players']),
               HALO3_HEADLESS="1", HALO3_VULKAN="0", HALO3_FAST_SIM="1", HALO3_SKIP_INTRO="1",
               HALO3_AUDIO_BACKEND="null", HALO3_INPUT_SCRIPT="900000:space", HALO3_BOT_LOG="1",
               PORT_STUB_CONTINUE="1")
    started = time.monotonic()
    board = Scoreboard(job)
    # Keep one disposable log. Separate handles so checking scores cannot disturb game writes.
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        log = Path(tmp) / 'match.log'
        with log.open('wb') as output, log.open('rb') as stream:
            proc = subprocess.Popen([str(args.exe)], cwd=args.exe.parent, env=env,
                                    stdin=subprocess.DEVNULL, stdout=output, stderr=subprocess.STDOUT,
                                    creationflags=subprocess.CREATE_NO_WINDOW | subprocess.BELOW_NORMAL_PRIORITY_CLASS)
            try:
                partial = b''
                announced = False
                while True:
                    if not memory_ok():
                        raise RuntimeError("Low memory during game")
                    if proc.poll() is not None:
                        raise RuntimeError(f"Game exited unexpectedly ({proc.returncode})")
                    elapsed = time.monotonic() - started
                    if elapsed > 900 or (board.start is None and elapsed > 120):
                        raise TimeoutError("Match timed out")
                    chunk = stream.read(65536)
                    if not chunk:
                        time.sleep(0.4)
                        continue
                    lines = (partial + chunk).split(b'\n')
                    partial = lines.pop()
                    if len(partial) > 65536:
                        raise ValueError("Malformed game log")
                    for line in lines:
                        result = board.feed(line.decode('utf8', 'replace'))
                        if board.start is not None and not announced:
                            print("Slayer started", job['map'], job['players'], flush=True)
                            announced = True
                        if result:
                            print("Final scores", result['scores'], result['ticks'], "ticks",
                                  round(elapsed, 1), "seconds elapsed", flush=True)
                            return result
            except Exception:
                stream.seek(max(0, log.stat().st_size - 32768))
                (folder / 'last-error.log').write_bytes(stream.read(32768))
                raise
            finally:
                if proc.poll() is None:
                    proc.terminate()
                proc.wait(timeout=15)


def exchange(args, result):
    if args.bank:
        script = Path(__file__).resolve().parents[3] / 'server' / 'server.js'
        env = dict(os.environ, STORAGE_DIR=str(args.bank))
        reply = subprocess.run(['node', str(script), 'bot-bank', str(args.folder)],
                               text=True, input=json.dumps(result), stdout=subprocess.PIPE, check=True,
                               timeout=30, creationflags=subprocess.CREATE_NO_WINDOW, env=env)
        return json.loads(reply.stdout)
    cmd = ['ssh.exe', '-T', '-o', 'BatchMode=yes', '-o', 'IdentitiesOnly=yes', '-o', 'ConnectTimeout=10',
           '-o', 'StrictHostKeyChecking=yes', '-i', str(args.key), '--', args.host,
           'sudo -n -u halo3 node /opt/halo3-server/bot-league.js exchange']
    reply = subprocess.run(cmd, text=True, input=json.dumps(result), stdout=subprocess.PIPE,
                           check=True, timeout=30, creationflags=subprocess.CREATE_NO_WINDOW)
    return json.loads(reply.stdout)


def game_running():
    processes = subprocess.run(['tasklist.exe', '/fi', 'IMAGENAME eq halo3*', '/fo', 'csv', '/nh'],
                               stdout=subprocess.PIPE, check=True, timeout=15, creationflags=subprocess.CREATE_NO_WINDOW)
    return any(line.lower().startswith(b'"halo3') for line in processes.stdout.splitlines())


def run(args, game_lock=nullcontext):
    import msvcrt
    args.folder.mkdir(parents=True, exist_ok=True)
    pending = args.folder / 'pending.json'
    interrupted = args.folder / 'interrupted.json'
    executable = args.exe.stat()
    with (args.folder / 'worker.lock').open('a+b') as lock:
        lock.seek(0)
        msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        while True:
            if interrupted.exists():
                raise RuntimeError(f"Previous game interrupted. Inspect {interrupted} before resuming.")
            if not memory_ok():
                raise RuntimeError("Low memory")
            result = json.loads(pending.read_text()) if pending.exists() else None
            try:
                answer = exchange(args, result)
            except (subprocess.TimeoutExpired, subprocess.CalledProcessError) as e:
                # Only retry transport. A failed game, bad scoreboard or unsafe machine stops the worker.
                if args.once or args.bank or (isinstance(e, subprocess.CalledProcessError) and e.returncode != 255):
                    raise
                time.sleep(60)
                continue
            if answer.get('offline'):
                if args.once:
                    raise RuntimeError("Bot league service is offline")
                time.sleep(60)
                continue
            if 'job' not in answer and 'wait' not in answer:
                raise ValueError("Missing acknowledgement from league service")
            if result:
                pending.unlink()
                print("Saved" if args.bank else "Submitted", result['id'], flush=True)
                if args.once:
                    return
                # Leave a gap for other work between games.
                time.sleep(5)
            if (args.folder / 'stop').exists():
                return
            if 'wait' in answer:
                if args.once:
                    return
                time.sleep(min(max(1, answer['wait']), 300))
                continue
            job = answer['job']
            if (len(job['players']) != 6 or len(set(job['players'])) != 6 or
                    not all(type(n) is int and 1 <= n <= 1000 for n in job['players'])):
                raise ValueError("Invalid lineup")
            if game_running():
                if args.once:
                    return
                time.sleep(30)
                continue
            with game_lock():
                if args.exe.stat().st_mtime_ns != executable.st_mtime_ns:
                    raise RuntimeError("Game installation changed during the run")
                if (args.folder / 'stop').exists():
                    return
                # A lock may have taken us into another UTC day. Refresh the job first.
                if int(time.time()) // 86400 != job['due'] // 86400000:
                    if args.once:
                        return
                    continue
                # Leave this marker in place on any game failure, even a power loss.
                # Neither logon nor a second invocation can repeat a failing workload.
                with interrupted.open('x') as marker:
                    json.dump(job, marker)
                    marker.flush()
                    os.fsync(marker.fileno())
                print(time.strftime('%Y-%m-%d %H:%M:%S'), "Starting", job['id'], flush=True)
                result = play(args, job, args.folder)
                if args.bank:
                    result['finishedAt'] = time.time_ns() // 1000000
            with interrupted.open('w') as marker:
                json.dump(result, marker)
                marker.flush()
                os.fsync(marker.fileno())
            interrupted.replace(pending)


def main(game_lock=nullcontext):
    local = Path(os.environ.get('LOCALAPPDATA', '')) / 'halo3'
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--host', help='SSH destination of the private Halo service')
    mode.add_argument('--bank', type=Path, help='Score locally with this title storage directory')
    parser.add_argument('--key', type=Path)
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--folder', type=Path, required=True, help='Dedicated league data directory')
    parser.add_argument('--disc', type=Path, default=local / 'disc')
    parser.add_argument('--pack', type=Path, default=local / 'shaders' / 'halo3_shaders.pack')
    parser.add_argument('--once', action='store_true', help='Play at most one due fixture, then exit')
    args = parser.parse_args()
    if sys.platform != 'win32':
        parser.error('The headless game runner requires Windows.')
    for key in ('exe', 'disc', 'pack', 'folder'):
        setattr(args, key, getattr(args, key).resolve())
    if args.host and (not args.key or not args.key.is_file()):
        parser.error('Missing SSH key')
    if args.bank and not (args.bank / 'default_hoppers').is_dir():
        parser.error('Missing playlist data')
    if not args.exe.is_file() or not args.disc.is_dir() or not args.pack.is_file():
        parser.error('Missing game, disc or shader pack')
    if args.folder in (local.resolve(), args.exe.parent, args.disc):
        parser.error('Use a separate simulator directory')
    run(args, game_lock)


if __name__ == '__main__':
    main()
