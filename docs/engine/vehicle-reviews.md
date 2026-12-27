# From driver input to the next physics tick

Run `python -B port/tools/tests/vehicle_handling.py` from the repository root. The [driver](../../port/tools/tests/vehicle_handling.py) extracts functions from five production files. The [cases](../../port/tools/tests/vehicle_handling.cpp) call jeep and tank physics updates at synthetic rates of 30 and 60 ticks per second. [Stand-ins](../../port/tools/tests/vehicle_stubs.h) provide the vehicle, time, gearing, straight wheel frames, identity inertia, contact state and forces. They capture velocity writes without simulating a world. Each rating applies only to the named decision.

## Starting the update

### Vehicle control and physics eligibility

**Understood** · [`vehicle_program_update`](../../tu/objectslibxbox/vehicle_motor_program.cpp#L969)

On the enabled physics path, a parent can send the vehicle to rest. For an eligible unparented vehicle the program runs [`update_control`](../../tu/objectslibxbox/vehicle_motor_program.cpp#L1002) before deciding whether to take the resting path. The active path can clear throttle and restore facing. It needs a successful [`havok_vehicle_physics_instance_new`](../../tu/objectslibxbox/vehicle_motor_program.cpp#L1038) and vehicle flag bit 2 clear to dispatch [`update_physics`](../../tu/objectslibxbox/vehicle_motor_program.cpp#L1040). Engine scales, suspension and airborne accounting follow inside the successful initialization block. No resting or parented state is simulated here.

### Selecting a vehicle physics implementation

**Understood** · [`c_vehicle_type_component::update_physics`](../../tu/objectslibxbox/vehicle_type_component.cpp#L146)

The switch uses the runtime vehicle type and hands the same instance to the [`get_type_human_tank`](../../tu/objectslibxbox/vehicle_type_component.cpp#L151) path for 0 or [`get_type_human_jeep`](../../tu/objectslibxbox/vehicle_type_component.cpp#L154) for 1. The implementations below write different wheel requests before entering a shared physics update. The fixture starts inside those implementations and supplies the prior control state.

## Driving

### Opposing input, braking and delay before damping

**Verified** · [`c_vehicle_braking_counter::update`](../../tu/objectslibxbox/vehicle_utilities.cpp#L335)

The jeep calls [`vehicle_compute_throttle1d`](../../tu/objectslibxbox/vehicle_utilities.cpp#L297). It takes the planar input magnitude, caps it at one, supplies the sign from the forward axis, then applies throttle scale. Pure lateral input gives zero. With scale one, (−0.6, 0.8) gives −1.

The counter sees opposing motion only above speed 1 with a nonzero forward input. While velocity stays forward at 2, the [`is_braking`](../../tu/objectslibxbox/vehicle_utilities.cpp#L366) test holds on updates 1–14 at 30 Hz and 1–29 at 60 Hz. The next update reaches half a second and allows reverse. Control mask 2 holds the brake beyond that time. At speed exactly 1 the opposing-input counter clears. This is distinct from the jeep's [`m_control_e_brake`](../../tu/objectslibxbox/vehicle_type_human_jeep.cpp#L57) mask 0x800. A slowing vehicle can reverse sooner than this constant-speed example.

The [`c_vehicle_stop_counter::update`](../../tu/objectslibxbox/vehicle_utilities.cpp#L308) path uses the stored translational speed, unlike the brake counter's velocity getter. With no input or forced braking, at least one gripping point and speed at most 1.75, the count advances. At speed exactly 1.75 and nonzero throttle scale, [`calculate_fraction`](../../tu/objectslibxbox/vehicle_utilities.cpp#L321) still gives zero. Below that boundary the count must exceed the rounded 0.45-second delay. The jeep reads it before incrementing. With a fresh counter the first observed reduction was on update 16 at 30 Hz and 29 at 60 Hz.

### Torque curve, gear timing and load feedback

**Verified** · [`vehicle_engine_update`](../../tu/objectslibxbox/vehicle_engine.cpp#L139)

The [`vehicle_engine_get_desired_gear`](../../tu/objectslibxbox/vehicle_engine.cpp#L71) upshift requires elapsed time strictly above the configured delay, normalized RPM strictly above the upshift fraction and enough throttle. In the fixture, 80% RPM, full throttle, a 75% threshold and a half-second delay first start the clutch on update 17 at 30 Hz or 32 at 60 Hz. The 0.05-second clutch interval truncates to 1 or 3 ticks, respectively, with the shift completing on update 18 or 35. A change from first to reverse bypasses that clutch wait.

The [`vehicle_get_torque_from_torque_curve_definition`](../../tu/objectslibxbox/vehicle_engine.cpp#L40) test uses maximum RPM 100, peak torque 10 at 50 RPM and exponent 2. At 75 RPM the descending curve yields 4.9. At 150 RPM the overrun line yields 1. A separate zero-curve case supplies wheel load on update one and observes RPM drop from 50 to 49 on update two. These are controlled inputs, independent of map tuning.

### Jeep wheel requests and contact feedback

**Verified** · [`c_vehicle_type_human_jeep::update_physics`](../../tu/objectslibxbox/vehicle_type_human_jeep.cpp#L88)

The gearbox gets signed input for direction and absolute input for engine update. Braking requests zero wheel speed. Otherwise the request is RPM times the selected ratio. The fourth wheel receives the same forward speed request as the first before contact resolution. After the shared update the jeep stores [`wheel_total_frictional_torque`](../../tu/objectslibxbox/vehicle_type_human_jeep.cpp#L130) and clears [`ticks_above_shift_threshold`](../../tu/objectslibxbox/vehicle_type_human_jeep.cpp#L138) if no point touched ground. Continuous loss of all contacts prevented the tested upshift.

The selector parameter named `airborne` receives [`motion_control_unit_index`](../../tu/objectslibxbox/vehicle_type_human_jeep.cpp#L100) compared with −1. At half RPM with more than one second on the idle counter, zero input retained first gear with a driver and selected neutral without one. The low-RPM branch can still select neutral. This describes the current call and leaves the original intent open.

### Tank differential and tread direction

**Verified** · [`c_vehicle_type_human_tank::update_physics`](../../tu/objectslibxbox/vehicle_type_human_tank.cpp#L260)

The tank supplies throttle magnitude and locks the selector's powered gear choice. Its control pass already sets [`m_engine.gear`](../../tu/objectslibxbox/vehicle_type_human_tank.cpp#L218). The test supplies that gear and differential. [`compute_tread_speeds`](../../tu/objectslibxbox/vehicle_type_human_tank.cpp#L57) uses the direction-specific limit. With wheel speed 5, positive half turn gives left 0 and right 5. Full turn gives −5 and 5. Reversing turn swaps the signs. Reverse gear at −5 and positive half turn gives −5 and 0. Even point indices receive left speed, odd indices right speed. Actual rotation depends on traction.

## Shared physics

### Wheel status bits, platform velocity and damping

**Verified** · [`havok_vehicle_physics_update`](../../tu/blamlibxbox/havok_vehicle_physics.cpp#L785)

The game clears the [`friction_points`](../../tu/blamlibxbox/havok_vehicle_physics.cpp#L289) array during initialization. The fixture supplies fresh contact decisions. The output [`slipping_wheels_bit_vector`](../../tu/blamlibxbox/havok_vehicle_physics.cpp#L858) mask has a **clear** bit for a touching, non-sliding point. Point 0 sliding and point 2 off the ground produced mask 5. Four sliding points produced 15 and cleared the stop counter. The individual point's `slipping_wheels_bit_vector` field has a different meaning. A wheel can touch the ground and slide at the same time.

With damping enabled, the update subtracts mover velocity, integrates force and torque, applies horizontal linear damping and yaw damping, then restores mover motion. With a supplied platform speed of 10 and vehicle speed of 13, full damping left 10 and preserved vertical speed 4. Without a platform the horizontal reduction was capped at 270 times the tick length. The yaw reduction was capped at 18 times the tick length. The test separately rejected damping through the compute result and observed the force contribution alone.

**Boundary.** The actual [`havok_vehicle_physics_compute`](../../tu/blamlibxbox/havok_vehicle_physics.cpp#L422) return requires [`grounded_count`](../../tu/blamlibxbox/havok_vehicle_physics.cpp#L740) above half the active count, enough upright orientation, friction points and no moving-object veto. The synthetic platform case isolates the velocity calculation by forcing acceptance. It cannot establish that a particular moving surface permits damping. Surface queries, friction coefficients, steering geometry, body activation and motion over a map remain open.

## Every type of vehicle

The entries from here on come from reading the source. No test covers them, and values from map files were not examined. [How vehicles and the Scarab work](vehicles.md) shows how they fit together.

### What all vehicles share

**Understood** · [`vehicle_new`](../../tu/objectslibxbox/vehicles.cpp#L449)

A vehicle type fills in one of ten blocks of settings, and that decides which driving code it uses. This file creates and resets a vehicle, moves its suspension and sway, and answers questions about it, for example whether it lies on its roof. When a vehicle is destroyed its driving code is switched off and the wreck moves like any other object. Tanks, cars and choppers are the exception ([`vehicle_physics_disabled`](../../tu/objectslibxbox/vehicles.cpp#L169)). Two checks here matter for checkpoints: whether a vehicle is moving near a player ([`vehicle_moving_near_any_player`](../../tu/objectslibxbox/vehicles.cpp#L609)), and whether a wreck near a player is about to explode ([`vehicle_about_to_detonate_near_any_player`](../../tu/objectslibxbox/vehicles.cpp#L338)).

### The Banshee

**Understood** · [`compute_new_trick_type`](../../tu/objectslibxbox/vehicle_type_alien_fighter.cpp#L165)

With a pilot and no input, the Banshee still flies at a set part of its speed; pulling the stick back switches that off. It gains speed when it dives and loses it when it climbs, and it starts to sink when it becomes slow. It leans into turns. When a trick is asked for, pulling the stick back makes a loop and pushing it to one side makes a roll, with a minimum time between two of them. The guns are fixed, so aiming means turning the whole craft.

### Ghost, Prowler and Wraith

**Understood** · [`update_physics`](../../tu/objectslibxbox/vehicle_type_alien_scout.cpp#L339)

Three hovering vehicles share this code with different settings. Speed is limited separately for forwards, backwards and sideways. The settings choose between ways of driving: one is slower uphill and faster downhill, another has no sideways movement. In the air it turns slowly to stay level, and it rights itself faster when it tips. A trick here is a hop with the nose up. The file also starts the dust below and the glow of the engines.

### The Hornet

**Understood** · [`compute_throttle`](../../tu/objectslibxbox/vehicle_type_vtol.cpp#L78)

A player makes the Hornet climb or sink by looking up or down past a small range where nothing happens; an AI pilot says directly how strongly to climb or sink. The code then holds a target height. It works out how much distance it needs to stop, and tilts its two engines towards the wanted direction ([`update_lift_vector`](../../tu/objectslibxbox/vehicle_type_vtol.cpp#L335)). It also damps rolling and turns it upright.

### The Brute Chopper

**Understood** · [`update_physics`](../../tu/objectslibxbox/vehicle_type_chopper.cpp#L287)

The Chopper has an engine with gears like a car. Which parts steer, and which way, is set in the map files. The front wheel grips sideways, and the tyre counts as smaller on one side while the vehicle turns. The heavy spinning wheel keeps it from rolling over. Boost adds speed straight ahead ([`update_boost`](../../tu/objectslibxbox/vehicle_type_chopper.cpp#L161)).

### Aircraft with three separate speeds

**Understood** · [`update_physics`](../../tu/objectslibxbox/vehicle_type_human_plane.cpp#L168)

This flying code keeps separate speeds for forwards, sideways and up. The separate speed up and down comes from jump and crouch. Flying forwards follows the view, so looking up while moving forwards climbs too. It pushes harder when a high speed is asked for, leans into turns and slows down when the stick is released. Dust is blown up from the ground below. The source also calls this kind a boat in one list. Which vehicles use it is set in the map files.

### A walking vehicle

**Understood** · [`update_leg_turn_and_displacment`](../../tu/objectslibxbox/vehicle_type_mantis.cpp#L138)

A legged machine with two groups of legs that step in turn. The length and height of a step are fixed settings; the speed decides how quickly the steps follow each other. It can crouch, leap and recover, and feet that hold on keep it steady. The code is complete, but no vehicle that uses it was identified here.

### A hovering machine that faces where it looks

**Understood** · [`update_physics`](../../tu/objectslibxbox/vehicle_type_guardian.cpp#L28)

This turns a floating body straight to where it looks and limits its speed separately in each direction, with a boost. The name points to a guardian. Which vehicle uses it is set in the map files.

### Turrets that aim by themselves

**Understood** · [`update_auto_target`](../../tu/objectslibxbox/vehicle_type_turret.cpp#L39)

A turret can be told to choose its own target among the players. After it changes target it waits a second, and then looks for a better one at every update. Without a given area it takes players within 10 units and prefers the nearest. With an area it prefers the player who is furthest away, which looks unintended. No check of teams was found here. It keeps a lost target for two seconds, aims ahead of a moving one and fires when it is within five degrees ([`track_auto_target`](../../tu/objectslibxbox/vehicle_type_turret.cpp#L120)). A predicting machine does not decide this.

## The Scarab

### Legs that find the ground

**Understood** · [`giant_update_foot_tracking`](../../tu/objectslibxbox/giants.cpp#L409)

The Scarab is moved by its walking animation. For each foot this looks ahead in the animation to where it will come down and searches for ground there. The body rises and sinks with the average of its feet, and the legs are bent so that they reach ([`giant_ik_foot_chain`](../../tu/objectslibxbox/giants.cpp#L787)). Before it goes down on its knees, the ground below is measured as a grid and many tilts are tried, and the body settles in the one that fits best ([`giant_setup_buckling_parameters`](../../tu/objectslibxbox/giants.cpp#L974)).

### Walking, going down and getting up

**Understood** · [`giant_update_buckling_state`](../../tu/objectslibxbox/giant_scarab_motor_program.cpp#L345)

This picks the next step: forwards, back, sideways or a turn. Going down on its knees has three parts: down, waiting and up. How long it waits depends on the difficulty. It does not get up while it has the order to stay down, and in its last form it stays down for good.
