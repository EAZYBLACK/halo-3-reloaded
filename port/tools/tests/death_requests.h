// Output one row per object_cause_damage call. Preserve the actual
// record_kill arguments and the separate unit aftermath fields.
void export_death_hit(int test,int step,float amount) {
    seen={};
    if (test>=11 && step) {
        s_game_globals_falling_damage fallback{{0}};
        materials.falling_damage={1,&fallback};
        effect.damage.damage_upper_bound={amount,amount};
        // Case 13 uses the arguments passed by team-change preparation.
        object_kill_instantly(0,0,test==13,test==13,nullptr,0);
        materials.falling_damage={};
    } else {
        fire(amount);
    }
    // Capture the unit call itself. The simulation callback runs later.
    assert(seen.unit_requests==1 && seen.unit_target==0);
    const auto &a=seen.unit_request;
    assert(a.flags==seen.aftermath.flags && a.owner_player_index==seen.aftermath.owner_player_index);
    assert(a.damage_owner_object_index==seen.aftermath.damage_owner_object_index);
    assert(a.owner_team==seen.aftermath.owner_team && a.damage_reporting_info==seen.aftermath.damage_reporting_info);
    assert(a.shield_damage==seen.aftermath.shield_damage && a.body_damage==seen.aftermath.body_damage);
    std::printf("%d %d %d %d %d %d %d %d %.9g %d %d %d %ld %ld %d %d %.9g\n",
        test,step,int(dead()),seen.stat_requests,seen.units_before_stat,
        seen.stat_player,seen.stat_team,seen.stat_info,seen.stat_damage,int(seen.stat_flag),
        seen.unit_requests,int(a.flags&1),a.owner_player_index,a.damage_owner_object_index,
        int(a.owner_team),int(a.damage_reporting_info),a.shield_damage+a.body_damage);
}
void export_deaths() {
    for (int test=0;test<14;++test) {
        reset();
        shot.damage_reporting_info=11<<2;
        if (test==6 || test==7 || test==8 || test==12) {
            export_death_hit(test,0,20);
            damage_data_new(&shot,0);
            shot.flags=8;
        }
        shot.damage_reporting_info=14<<2;
        switch (test) {
        case 0: case 8: shot.damage_owner.set(1,1,1); break;
        case 1: case 6: shot.damage_owner=unknown; break;
        case 2: case 7: shot.damage_owner.set(0,0,0); break;
        case 3: case 4:
            set_shooter_team(0);
            game.options.multiplayer_variant.social_options_flags=1;
            if (test==4) effect.damage.flags|=FLAG(18);
            break;
        case 5: game.options.game_simulation=4; break;
        case 9: stats.m_track_stats=false; break;
        case 10: shot.flags|=FLAG(7); break;
        }
        export_death_hit(test,1,160);
    }
}
