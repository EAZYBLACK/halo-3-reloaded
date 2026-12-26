# When can network timing cost a battle rifle hit?

**A burst can spend three rounds, launch three projectiles on the host and still damage the target only twice.** In a controlled crossing, waiting for a send opportunity, missing a packet by one bit or polling just before arrival each moved the third shot behind cover. Even spacing between rounds did not guarantee timely hits.

This is a sensitivity test with a deliberately marginal target. No measured live miss rate follows from it. The [paired match recordings](multiplayer-network-telemetry.md#client-and-host-timing) establish differences in spacing. They cannot say which of these mechanisms ran or which hits changed.

## Follow the last round

Only the target moves. Its centre stays at zero through tick 4, then moves sideways 0.08 units per tick at x=5. A wall at x=4 starts at y=0.096 in the crossing case or 0.16 in the later cover case. The host uses the predicted contact on a moving node. At ticks 5, 6 and 7 the same third round crosses the wall plane at y=0.071945, 0.135945 and 0.199945 respectively. The first two rounds hit in every case.

The [driver](../../port/tools/tests/br_delivery.py) uses absolute host ticks from the start of the burst. The client generates rounds at ticks 0, 2 and 4. Waits are measured from the final report becoming ready, before the modelled link. The clock offset is +25 ms except for the individual early reads.

| Control or change | Wait for packet to open | Extra wait to fit | Host ticks | Hits at 0.096 | Hits at 0.16 |
| --- | ---: | ---: | --- | ---: | ---: |
| Stream start 19, 139 bits available | 0 ms | 0 ms | 1/3/5 | 3 | 3 |
| Same, 138 bits available | 0 ms | 33.33 ms | 1/3/6 | 2 | 3 |
| Same 138-bit case, competitor given lower priority | 0 ms | 0 ms | 1/3/5 | 3 | 3 |
| Stream start 21, ample room | 25 ms | 0 ms | 1/3/6 | 2 | 3 |
| Stream start 21, 138 bits available | 25 ms | 33.33 ms | 1/3/7 | 2 | 2 |
| Stream off, final tick poll 5 ms early | 0 ms | 0 ms | 1/3/5 | 3 | 3 |
| Stream off, final tick poll 6 ms early | 0 ms | 0 ms | 1/3/6 | 2 | 3 |

At 139 bits the report just fits. At 138 the scheduler admits its 113-bit estimate, then the [`get_space_left_in_bits`](../../tu/networkinglibxbox/replication_event_manager_view.cpp#L227) check fails. [`pop_position`](../../tu/networkinglibxbox/replication_event_manager_view.cpp#L242) rolls back the write. The following packet gets the report. This happens before any loss or retransmission. Sizes include a single impact hint and owner reference, with no aim target, conical seed or tracking data. Other report shapes have [different costs](multiplayer-network.md#sender-pacing).

The last pair changes a single read. With fixed 53⅓ ms transit, a poll exactly at arrival counts as received. Polling 1 ms before it makes the host wait for a later frame and then the next simulation tick. The extra tick is 33⅓ ms. This boundary depends on the chosen clocks and tie rule.

**Controls.** All seven distinct schedules gave three shield hits against a stationary target and three against the moving target in the open. In the crossing, a target contact removed 10 synthetic shield units and a wall contact removed zero. No round failed readiness. The seed sequence, spread limit and target trajectory within each comparison stayed fixed.

## Why spacing alone misses delays

The sweep repeats 99 overlapping burst starts per clock setting. At each start the same stream timer runs from initialisation through all three rounds. Counts below use the earlier wall. The host checks for arrivals once per frame. The offset describes when it polls on the frame running each tick, relative to that tick's deadline.

| Stream control | Host offset | Uneven bursts | Third round blocked | Blocked despite even spacing |
| --- | ---: | ---: | ---: | ---: |
| Off, tick traffic | +19 ms | 0 | 99 | 99 |
| Off, tick traffic | +20, +25 or +29 ms, each | 0 | 0 | 0 |
| On | +19 ms | 0 | 99 | 99 |
| On | +20 or +25 ms, each | 8 | 74 | 70 |
| On | +29 ms | 8 | 49 | 45 |

At +25 ms with stream control, 70 of 74 blocks were evenly spaced 2/4/6 bursts. The other four uneven bursts that still hit show the opposite problem with using spacing as a proxy. All launches with the same application ticks share one replay per scene. The 204 sender histories feed 800 timing cases. Those consist of 792 regular timing combinations, six packet pressure controls and two single-poll changes. That yields seven schedules and 28 scene replays. These are deterministic alternatives, not independent matches.

## What ran and where the model takes over

1. The [client firing test](../../port/tools/tests/br_trace.cpp) uses local map settings and a fixed seed. The [first sweep](../../port/tools/tests/br_timing.cpp) must predict three target contacts. A repeat of the burst with a contact-centred synthetic node passes through [`simulation_action_weapon_fire`](../../tu/networkinglibxbox/simulation_game_action.cpp#L2095). The driver takes generation tick, entity and node from the resulting reports and checks their shape.
2. The [sender](../../port/tools/tests/br_delivery.cpp) keeps one observer, event list and scheduler per burst. [`channel_should_send_packet`](../../tu/networkinglibxbox/network_observer.cpp#L1986) selects opportunities. [`c_replication_scheduler::write_to_packet`](../../tu/networkinglibxbox/replication_scheduler.cpp#L88) handles request order. The test checks event identity, committed sequence, pending state and counted widths. The sender uses reduced records, a counting bitstream, 196 bits of control traffic, 96 bits of channel overhead and five terminator bits. No acknowledgement returns during the burst.
3. The model takes packet commit as departure, adds constant transit and supplies first-read frames. Both sides run at 120 frames/s and 30 ticks/s. Event markers pass through [`simulation_world_build_move_queue`](../../tu/networkinglibxbox/simulation_world.cpp#L1918). The host reconstructs the matching request in order and applies it through [`simulation_queue_event_apply`](../../tu/networkinglibxbox/simulation_world.cpp#L2353) at the resulting tick. The queue markers carry timing only. No socket, actual wire byte stream, CPU stall, loss, live physics world or retail comparison is involved.
4. The [contact and damage stages](br-trace.md#can-one-tick-change-a-hit) use the resulting host rays and persistent target shields. Synthetic patches replace map collision queries. The observed changes establish the outcome for this crossing, not a weapon tuning defect.

## Reproduce

Use Windows, Python and Clang with the local scenario maps. The optional coverage mode also uses the LLVM profiling tools. Run one command at a time.

```powershell
python -B port/tools/tests/br_delivery.py "$env:LOCALAPPDATA/halo3/disc/maps"
python -B port/tools/tests/br_delivery.py "$env:LOCALAPPDATA/halo3/disc/maps" --verbose
python -B port/tools/tests/br_delivery.py "$env:LOCALAPPDATA/halo3/disc/maps" --coverage
```

Verbose round times are generation, first eligible packet, committed packet, modelled arrival and first host read, all in milliseconds relative to the burst. The last fields give the synthetic packet sequence, host tick and contact. Coverage reports only the sender stage. It measured 20 of 21 selected functions and 148 of 302 reported condition outcomes. The aim-target entity encoder had no calls. See the [function inventory](function-map.md#battle-rifle-delivery-extension) for overlap.

## Next evidence needed

The local [`hit_evidence::fire`](../../tu/objectslibxbox/weapons.cpp#L5015) and [`hit_evidence::launch`](../../tu/objectslibxbox/weapons.cpp#L5341) records carry shot IDs. The host [`hit_evidence::queue`](../../tu/networkinglibxbox/simulation_game_weapons.cpp#L1567) record sets both ID fields to −1. Its [`struct queue`](../../include/items/hit_evidence.h#L17) contains no packet sequence. Joining by weapon, slot and order alone cannot prove a particular packet caused a missed hit.

For a future paired capture, record report readiness, first opportunity, commit or rollback and packet sequence on the sender. Match the sequence and event ordinal to receive, queue insertion, application, first contact and shield change on the host. Keep retry attempts separate. Compare intervals on each machine before comparing clocks across machines. Include evenly spaced bursts and stationary controls before considering changes to scheduling or weapon behaviour.
