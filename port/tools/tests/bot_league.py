"""Test the headless game worker without starting the game or contacting a server."""
import json
from pathlib import Path
import sys
import time
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "botsim"))
import league


JOB = dict(id="20814-0", players=[1000, 1, 255, 256, 257, 512], map=320, seed=9, due=int(time.time()*1000))
START = 'botsim M t=0 ev=start teams=0 ab=0 engine=2 map=320'
END = 'botsim M t=4010 ev=end'


def score(number, value):
    seat = JOB['players'].index(number) if number in JOB['players'] else 9
    return [f'botsim L t=4010 profile={number} p={seat}', f'botsim K t=4010 p={seat} score={value}']


class WorkerTests(unittest.TestCase):
    def test_score_order(self):
        board = league.Scoreboard(JOB)
        board.feed(START)
        self.assertIsNone(board.feed('botsim K t=2700 p=2 score=20'))
        for i, n in reversed(list(enumerate(JOB['players']))):
            for row in score(n, 25 - i):
                board.feed(row)
        self.assertEqual(board.feed(END), dict(JOB, ticks=4010, scores=[25, 24, 23, 22, 21, 20]))

    def test_invalid(self):
        for sequence in ([START, END], [START, *score(7, 12)], [START, *score(1, 20), *score(1, 25)],
                         [START, score(1, 20)[0], 'botsim K t=4000 p=1 score=20'],
                         [START, score(1, 20)[0], 'botsim K t=4010 p=2 score=20'],
                         [START.replace('teams=0', 'teams=1')], [START.replace('320', '300')],
                         [START, *[row for n in JOB['players'] for row in score(n, 2)], END]):
            with self.assertRaises(ValueError):
                board = league.Scoreboard(JOB)
                for line in sequence:
                    board.feed(line)
        with self.assertRaises(RuntimeError):
            league.Scoreboard(JOB).feed("VK_ERROR_DEVICE_LOST")

    @unittest.skipUnless(sys.platform == "win32", "Windows file lock")
    def test_interrupted_submission(self):
        with TemporaryDirectory() as tmp:
            args = SimpleNamespace(folder=Path(tmp), once=True, bank=None, exe=Path(sys.executable))
            result = dict(JOB, ticks=4010, scores=[25, 22, 14, 12, 10, 5])
            pending = args.folder / 'pending.json'
            with patch.object(league, 'memory_ok', return_value=True), patch.object(league, 'game_running', return_value=False), \
                    patch.object(league, 'play', return_value=result) as fake_game:
                with patch.object(league, 'exchange', side_effect=[{'job': JOB}, OSError('disconnected')]):
                    with self.assertRaises(OSError):
                        league.run(args)
                self.assertEqual(json.loads(pending.read_text()), result)
                with patch.object(league, 'exchange', return_value={'offline': True}):
                    with self.assertRaisesRegex(RuntimeError, 'offline'):
                        league.run(args)
                self.assertEqual(json.loads(pending.read_text()), result)
                with patch.object(league, 'exchange', return_value={'wait': 30}) as retry:
                    league.run(args)
                    retry.assert_called_once_with(args, result)
                self.assertFalse(pending.exists())
                fake_game.assert_called_once()

    @unittest.skipUnless(sys.platform == "win32", "Windows file lock")
    def test_no_restart_after_failure(self):
        with TemporaryDirectory() as tmp:
            args = SimpleNamespace(folder=Path(tmp), once=False, bank=None, exe=Path(sys.executable))
            with patch.object(league, 'memory_ok', return_value=True), patch.object(league, 'game_running', return_value=False), \
                    patch.object(league, 'exchange', return_value={'job': JOB}), \
                    patch.object(league, 'play', side_effect=RuntimeError('stopped')) as game:
                with self.assertRaises(RuntimeError):
                    league.run(args)
                with self.assertRaisesRegex(RuntimeError, "Previous game interrupted"):
                    league.run(args)
                game.assert_called_once()


if __name__ == '__main__':
    unittest.main()
