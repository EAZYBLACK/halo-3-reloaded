#ifndef OBJECTS_BLAST_TRACE_H
#define OBJECTS_BLAST_TRACE_H

#include "items/hit_registration_trace.h"
#include "objects/object_damage_flags.h"
#include "objects/object_type_enums.h"
#include "game/game_types.h"

// HALO3_HITREG_TRACE=all on a multiplayer host: who each explosion reached, and what it did to them. Simulation
// thread only. Reads the game and never changes it. Read the log with port/tools/explosions.py.
namespace blast_trace
{
    inline bool enabled(const s_damage_data *damage)
    {
        return game_globals->options.game_mode == _game_mode_multiplayer && hit_registration::tracing((unsigned char)(damage->damage_reporting_info >> 2));
    }

    inline void explosion(const s_damage_data *damage, const s_damage_effect_definition *effect)
    {
        if (enabled(damage))
            HITREG_TRACE("explosion tick=%ld kind=%d owner=%ld at=%.4f,%.4f,%.4f full=%.4f reach=%.4f shake=%.4f\n",
                game_time_globals->time, damage->damage_reporting_info >> 2, damage->damage_owner.damage_owner_player_index & 0xffff,
                damage->origin.x, damage->origin.y, damage->origin.z, effect->radius.lower, effect->radius.upper,
                effect->shake_radius);
    }

    // Lives as long as the engine is dealing with one object, and writes its line on the way out.
    class victim
    {
    public:
        bool blocked;

        victim(long object_index, const s_damage_data *data) :
            blocked(false), object(object_index), damage(data), player(-1), shield(0.0f), body(0.0f)
        {
            const unit_datum *unit = enabled(data) ? (const unit_datum *)object_try_and_get_and_verify_type(object, _object_mask_biped) : 0;
            if (unit && unit->unit.player_index != -1)
            {
                player = unit->unit.player_index & 0xffff;
                shield = unit->object.shield_vitality;
                body = unit->object.body_vitality;
            }
        }

        ~victim()
        {
            if (player == -1)
                return;
            const unit_datum *unit = (const unit_datum *)object_try_and_get_and_verify_type(object, _object_mask_biped);
            HITREG_TRACE("explosion_player tick=%ld player=%ld gap=%.4f strength=%.4f close=%d cover=%d dead=%d "
                "shield=%.5f,%.5f body=%.5f,%.5f\n", game_time_globals->time, player, damage->area_of_effect_distance, damage->area_of_effect_intensity,
                (int)damage->area_of_effect_spike, (int)blocked, (int)(!unit || ((unit->object.damage_flags >> _object_dead_bit) & 1)), shield,
                unit ? unit->object.shield_vitality : 0.0f, body, unit ? unit->object.body_vitality : 0.0f);
        }

    private:
        long object;
        const s_damage_data *damage;
        long player;
        float shield, body;
    };
}

#endif
