"""Small, synthetic recording tests. No private data required."""
from collections import Counter
import unittest

import map_sense as ms


def self_row(tick, kills=0, vehicle=False):
    row = [0] * 37
    row[1], row[3] = 3 if vehicle else 1, tick
    row[4], row[14], row[21], row[23], row[-1] = 0.1 * tick, 255 if tick < 16 else 0, 255, 17, kills
    return 1, tuple(row), ()


def trace(end, kill=0, die=False, vehicle=0, skip=0, peer_gap=0):
    yield 3, (3, 1, -1, 0, 1), ()
    for t in range(1, end + 1):
        if t == skip:
            continue
        yield self_row(t, int(bool(kill and t >= kill)), t == vehicle)
        if t % 3 == 0:
            # Two enemy bots, one friendly and an enemy in a vehicle, all behind a wall.
            enemies = ((1, 65, t * 5, 0, 0), (2, 65, 100, 0, 0), (3, 64, 20, 0, 0), (4, 69, 0, 0, 0))
            yield 2, (2, 4, 0, t), enemies[1:] if t == peer_gap else enemies
    if die:
        yield 3, (3, 2, -1, 0, end + 1), ()


class Training(unittest.TestCase):
    def test_movement(self):
        self.assertEqual(ms.cell((-.1, -5, -1.51)), (-1, -1, -2))
        _, people, bots, moves, peer, _ = ms.observe(trace(93))
        self.assertEqual(sum(people.values()), 1)
        self.assertEqual(sum(bots.values()), 1)
        self.assertEqual(moves, Counter({((0, 0, 0), (1, 0, 0)): 1}))
        self.assertEqual(moves, peer)
        self.assertFalse(ms.observe(trace(93, peer_gap=60))[4])
        for change in (dict(skip=53), dict(vehicle=56)):
            self.assertFalse(ms.observe(trace(93, **change))[3])

    def test_first_result_and_censoring(self):
        # The trigger is released at 16 and the first qualifying world sample is 33.
        self.assertFalse(ms.observe(trace(152))[0])
        for kwargs, outcome in (({}, 0), (dict(kill=45), 1), (dict(die=True), -1),
                                (dict(die=True, kill=60), 1)):
            visits = ms.observe(trace(97 if kwargs.get("die") else 153, **kwargs))[0]
            self.assertEqual([v.outcome for v in visits], [outcome])

    def test_break_in_sight(self):
        def follow(facing=0, reappear=False, missing=False):
            check = ms.SightBreaks()
            for t in range(0, 61, 3):
                sight = t == 0 or (reappear and t == 21)
                enemy = (7, 67 if sight else 65, -140, 0, 0, facing)
                check.step(t, (t * .1, 0, 0), () if missing and t == 39 else (enemy,))
            return sum(check.moves.values())
        self.assertEqual(follow(), 1)
        self.assertEqual(follow(facing=127), 0)
        self.assertEqual(follow(reappear=True), 0)
        self.assertEqual(follow(missing=True), 0)

    def test_support_and_host_isolation(self):
        key, start, end = (320, 11, 0), (-1, 0, 1), (0, 0, 1)
        hosts = {h: {start: ms.Stats(people=15, bots=3, moves=Counter({end: 5}))} for h in range(3)}
        self.assertFalse(ms.train({key: hosts}, omit=0))
        model = ms.train({key: hosts})
        self.assertEqual(model[key][start].move[0], end)
        self.assertGreater(model[key][start].traffic, 0)
        self.assertIn("{ 0, 0, 1 }", ms.render(model, True))
        self.assertNotIn("{ 0, 0, 1 }", ms.render(model, False))
        hosts[2][start].moves = Counter({(1, 0, 1): 4})
        self.assertIsNone(ms.train({key: hosts})[key][start].move)
        hosts[0][start].people = 100000
        self.assertFalse(ms.train({key: {0: hosts[0]}}))
        self.assertFalse(ms.train({(320, h, 0): {h: hosts[h]} for h in hosts}))

    def test_outcomes_never_exported(self):
        value_only = {(1, 1, 0): {(1, 0, 0): ms.Prediction(value=40)}}
        with self.assertRaises(ValueError):
            ms.render(value_only, True)

    def test_requires_gain_after_losing_sight(self):
        counts = Counter(paired=200, human_pick=80, bot_pick=60,
                         lost=100, lost_human_pick=30, lost_bot_pick=40)
        self.assertFalse(ms.supported_routes(counts))
        counts["lost_human_pick"] = 45
        self.assertTrue(ms.supported_routes(counts))


if __name__ == "__main__":
    unittest.main()
