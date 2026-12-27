"""Read the original 150 bot profiles for offline scoring. See LEAGUE.md."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile


# Filter on the service machine. Human rows, credentials and unrelated
# playlists never cross the connection. Refuse a post-import baseline.
EXPORT = """
import json, sys, time
with open('/opt/halo3-server/data/stats.json') as source:
    stats = json.load(source)
profiles = {}
for number in range(1, 151):
    xuid = '0009B0700000%04X' % (0x8000 + number)
    record = stats[xuid]
    if record.get('botLeagueBank') or record.get('botLeague'):
        sys.exit('League games already present on the server')
    profiles[xuid] = {view: record[view] for view in ('1', '11', '4294901769')}
json.dump(dict(asOf=int(time.time()*1000), profiles=profiles), sys.stdout, allow_nan=False)
"""


def snapshot(host, key, folder):
    standings = folder / 'standings'
    if not (folder / 'results').is_dir() or not standings.is_dir():
        raise ValueError('Choose an existing offline league folder')
    reply = subprocess.run([
        'ssh', '-T', '-o', 'BatchMode=yes', '-o', 'IdentitiesOnly=yes', '-o', 'UpdateHostKeys=no',
        '-o', 'ConnectTimeout=10', '-o', 'StrictHostKeyChecking=yes', '-i', str(key), '--', host,
        'sudo -n -u halo3 python3 -B -'
    ], text=True, input=EXPORT, stdout=subprocess.PIPE, timeout=30, check=True)
    # Validate with the same rules as the scorer before queuing a refresh.
    module = Path(__file__).resolve().parents[3] / 'server' / 'bot-league.js'
    check = "require(process.argv[1]).originalProfiles(JSON.parse(require('fs').readFileSync(0, 'utf8')))"
    subprocess.run(['node', '-e', check, str(module)], input=reply.stdout, text=True, check=True, timeout=10)
    dest = standings / 'online.json'
    data = json.loads(reply.stdout)
    if dest.exists() and json.loads(dest.read_text())['asOf'] >= data['asOf']:
        raise ValueError('Refusing to replace a more recent snapshot')
    # The active worker is the only writer of stats.json. It picks up this
    # snapshot between games and re-rates the original saved scoreboards.
    temp = None
    try:
        with tempfile.NamedTemporaryFile(mode='w', dir=standings, delete=False) as out:
            temp = Path(out.name)
            json.dump(data, out, separators=(',', ':'))
            out.flush()
            os.fsync(out.fileno())
        temp.replace(dest)
    finally:
        if temp:
            temp.unlink(missing_ok=True)
    print('Saved', len(data['profiles']), 'server profiles for the next offline scoring pass.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--host', required=True)
    parser.add_argument('--key', type=Path, required=True)
    parser.add_argument('--folder', type=Path, required=True)
    args = parser.parse_args()
    snapshot(args.host, args.key, args.folder)
