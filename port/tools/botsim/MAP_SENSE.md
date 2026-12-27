# Slayer map learning

The offline trainer reads authoritative Slayer recordings with on-foot opponents. It needs at least 15 ticks of human trigger activity. It keeps free-for-all and team play separate and keys the table to the map and exact layout. Each cell covers 5 by 5 world units and 1.5 vertically. A cell can span a wall, so the bot still checks the navigation graph.

## Reproduce the first fit

Set `$archive` to the local archive directory containing `recordings`. Run from the repository root. Omit `--out` for an evaluation without changing files.

```powershell
python -B port/tools/botsim/map_sense.py $archive --train 0.20.3 0.20.4 1.0.0-beta.15 --check 1.0.0-beta.16 --before 2026-12-27T16:56:00 --out port/sdk/online/mp_bots_slayer_data.inl
python -B -m unittest discover -s port/tools/botsim -p test_map_sense.py
```

For a new fit, choose available releases, reserve a later build, and record the UTC cutoff. The trainer reads one recording at a time. Only aggregate cells supported by at least three hosts go into the game. The separate C++ fixture in `port/tools/tests/bot_map_sense.cpp` reads the production lookup and tests every generated row.

## What changes in a match

* Once every three seconds the trainer samples the human and gives the opposing bots the same total weight. It caps each host's contribution. Places humans frequent more than bots receive a small bonus during free patrol. This estimates a preference. It says nothing about the safety of a location.
* For players who change cells within two seconds, the trainer learns the most frequent destination from each starting cell. It skips displacements over seven world units. After a visual report of a human opponent, a bot can give that destination more weight among places already within reach. The effect peaks at two seconds and expires at four. A known route from the current match takes priority.
* A separate experiment measures the first kill or death over four seconds after a quiet moment, relative to the same player's other visits with that weapon in the match. It failed the later-build check and stays out of the game.

## Validation

The first fit used 538 matches from 31 hosts. Each host was also tested with all of their matches left out of training. The separate later-build check used 26 matches from five hosts who may overlap the training set.

Compare both route predictions on exactly the moves for which human and bot examples support a prediction. The reference chooses the most frequent recorded bot destination. It approximates where a bot would go. It does not simulate the existing opponent tracker.

| Correct area after two seconds | Human routes | Bot routes |
| --- | ---: | ---: |
| Omitted hosts | 1,319 / 4,192 | 1,120 / 4,192 |
| Omitted hosts after sight broke | 312 / 1,031 | 258 / 1,031 |
| Later build | 169 / 530 | 152 / 530 |
| Later build after sight broke | 42 / 124 | 25 / 124 |

The sight check requires a clear line within the bot's forward view, followed by two seconds of blocked sight while both players remain present on foot. Recordings approximate visibility at standing eye height and cannot establish what the bot actually noticed. Only two hosts contributed at least ten paired sight breaks in the later build.

The export checks for improved log likelihood on held-out occupancy data and improved route accuracy on both sets, including sight breaks. Unsupported cells, other modes, and layout changes keep the previous decisions. Use simulation mask `536870912` to withhold the learned preferences for comparison. Bot-only matches exercise patrol. Checking predictions after visual contact needs human opponents. Compare positions and match results separately before drawing conclusions about wins.
