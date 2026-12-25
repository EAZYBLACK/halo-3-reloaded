# Why did that rocket do nothing?

**An explosion gives each player one of four results: killed, hurt, saved by cover or too far.** The damage area is much smaller than the screen shake. A rocket shakes screens out to 30 m but only hurts within 6.1 m.

[Projectile flight](projectile-flight.md) covers how a round reaches its contact. This page starts there and uses the numbers installed on the disc. One world unit is ten feet, 3.05 m.

## The order of decisions

1. [`projectile_apply_detonation_damage`](../../tu/objectslibxbox/projectiles.cpp#L1916) asks for area damage at the contact point.
2. [`area_of_effect_cause_damage`](../../tu/objectslibxbox/damage.cpp#L2579) collects up to 64 nearby objects. It adds players who are out of damage range but inside the screen shake radius. Each object gets its own copy of the request.
3. [`area_of_effect_cause_damage_to_object`](../../tu/objectslibxbox/damage.cpp#L1995) measures from the blast to the nearest point of the physics body. Strength is 1 inside the first radius and falls in a straight line to 0 at the second. Past the second it sets the damage multiplier to zero.
4. [`area_effect_damage_test_obstruction`](../../tu/objectslibxbox/damage.cpp#L3711) looks for cover.
5. [`object_cause_damage`](../../tu/objectslibxbox/damage.cpp#L3835) takes the result from shields, then health. It also runs for players who are only shaken, with no damage to give.

## Cover is all or nothing

For a living player the test tries four points around the blast, up to the weapon's core radius away. From each it draws a line to the **centre of mass**. One clear line lets the full damage through.

- Chest hidden, feet or head in plain view: no damage.
- Chest visible, feet hidden: full damage.
- A knee-high wall is little help against a rocket on the ground. One of the four points is usually half a unit above the blast and sees over it.

In replayed community matches 26 players were in reach of a rocket or Brute Shot round with every line blocked. 25 of them lost nothing. None of those the engine called blocked had the head or feet in view, so the odd case above is possible but rare.

## Reach of each blast

Distances in metres from the blast to the nearest part of a standing player at default settings. "No shields" means full health with the shield down. A dash means that blast alone cannot do it from any distance. These leave out separate contact damage, which some rounds also deal, and grenades stuck to a player.

| Explosive | Kills from full shields | Breaks a full shield | Kills with no shields | Hurts | Shakes the screen |
| --- | ---: | ---: | ---: | ---: | ---: |
| Rocket | 3.0 | 4.8 | 5.9 | 6.1 | 30 |
| Frag grenade | - | 2.3 | 4.2 | 5.3 | 24 |
| Plasma grenade | 1.7 | 3.6 | 4.7 | 5.3 | 24 |
| Spike grenade | - | - | - | 3.0 | 24 |
| Brute Shot | - | - | - | 3.4 | 21 |
| Missile pod | 0.5 | 0.5 | 1.2 | 2.3 | 37 |
| Banshee bomb | 0.5 | 2.3 | 3.7 | 4.6 | 37 |
| Wraith mortar | 3.8 | 4.7 | 5.2 | 5.3 | 52 |
| Scorpion shell | 3.2 | 4.8 | 5.7 | 6.1 | 52 |

The armour table halves all of these against Spartan and Elite shields and bodies. The figures are arithmetic on the installed values. The rocket and Brute Shot rows are also supported by the replay below. The others have not been compared with recorded matches.

## Does the engine really do this in play?

`port/tools/tests/blast_replay.py` puts a recorded shot through the engine functions above over the real static map. It was run on the hosting player's own rockets and Brute Shot rounds in community recordings, 2,671 rounds in all. The typical recorded loss was within 4 points of the replay, out of 115, in every distance band.

| Rocket, metres from the body | Players | Recorded loss | Replayed loss |
| --- | ---: | ---: | ---: |
| 0 to 3.0 | 233 | 115 | 115 |
| 3.0 to 3.8 | 82 | 104 | 100 |
| 3.8 to 4.6 | 67 | 90 | 87 |
| 4.6 to 5.3 | 72 | 71 | 67 |
| 5.3 to 6.1 | 63 | 48 | 48 |

93% of players clear of the edge and with no static cover lost shield or health (1,016 of 1,091). The mesh has no vehicles, crates or placed Forge pieces, so some of the rest may have had cover the replay could not see. Of 2,349 rounds with a recorded time, 16% went off more than two ticks from the replayed one and were left out.

## Rockets inherit a running start

[`weapon_barrel_create_projectiles`](../../tu/objectslibxbox/weapons.cpp#L4910) starts a round with the shooter's own forward speed. A rocket leaves at 8 units a second and speeds up, so a running start matters. In the recordings, rockets fired while moving forward averaged 34 m/s over their first 5 to 9 units. Those fired standing or backing away averaged 27 m/s. Moving backwards does not slow one down.

## How much does delay matter?

The host decides with its own copy of every player. The replay moved each target on by a set time and compared the result with the original, for 591 recorded rocket injuries. A player who died was carried on at their last speed.

| Target further on by | Same result, within 10 points | Clearly less damage | No damage | Full-shield kills that were not |
| --- | ---: | ---: | ---: | ---: |
| 67 ms | 73% | 26% | 6% | 11% |
| 100 ms | 63% | 36% | 9% | 15% |
| 200 ms | 49% | 48% | 21% | 29% |

"No damage" is part of "clearly less". These are not measured network delays. They show how sensitive a real rocket is to a target being somewhere else. They do not model how the shooter's own rocket is drawn or how players adjust their aim.
