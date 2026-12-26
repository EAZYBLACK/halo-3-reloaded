#ifndef GAME_MAP_VARIANT_H
#define GAME_MAP_VARIANT_H

#include <stddef.h>

#include "cseries/cseries_wrapped.h"
#include "memory/static_arrays.h"
#include "math/real_math_types.h"
#include "shell/shell.h"
#include "game/game_types.h"
#include "objects/object_types.h"
#include "saved_games/saved_game_file_types.h"
#include "saved_games/metadata_file_type.h"

class c_bitstream;
enum e_object_type;

#include "game/map_variant_object_properties_types.h"

enum e_variant_object_placement_flags
{
    _map_variant_occupied_slot = 0,
    _map_variant_object_edited,
    _map_variant_never_created_scenario_object,
    _map_variant_scenario_object_bit,
    _map_variant_placement_create_at_rest_bit,
    _map_variant_scenario_object_removed,
    _map_variant_object_suspended,
    _map_variant_object_candy_monitored,
    _map_variant_spawns_attached,
    _map_variant_hard_attachment,
    k_number_of_map_variant_object_placement_flags
};


enum e_object_removal_origin {
    _map_variant_object_removed_from_game_engine = 0,
    _map_variant_object_removed_from_candy_monitor = 1,
    _map_variant_object_removed_from_editor = 2
};

#include "saved_games/saved_game_item_metadata.h"

enum e_object_creation_origin
{
    _map_variant_object_created_by_player = 0,
    _map_variant_object_created_by_engine,
    k_number_of_object_creation_origins
};


struct s_variant_object_datum {
    s_variant_object_datum();
    c_flags<e_variant_object_placement_flags, unsigned short, k_number_of_map_variant_object_placement_flags> flags;
    short reuse_timeout;
    long object_index;
    long helper_object_index;
    long definition_index;
    real_point3d position;
    real_vector3d forward;
    real_vector3d up;
    c_object_identifier spawn_attached_to;
    s_variant_multiplayer_object_properties_definition multiplayer_game_object_properties;
};

struct s_variant_quota {
    s_variant_quota() { initialize_to_default(); }
    void initialize_to_default() {
        object_definition_index = -1;
        minimum_count = 0;
        maximum_count = 0;
        placed_on_map = 0;
        maximum_allowed = 255;
        price_per_item = -1.0f;
    }

    long object_definition_index;
    unsigned char minimum_count;
    unsigned char maximum_count;
    unsigned char placed_on_map;
    unsigned char maximum_allowed;
    float price_per_item;
};

class c_map_variant {
public:
    c_map_variant();
    void create_default(e_map_id map_id);
    void initialize_for_scenario();
    void recalculate_quota(long definition_index, long affect_runtime_values);
    long get_scenario_object_reserved_map_variant_index(e_object_type object_type, long scenario_datum_index) const;
    bool update_scenario_object_properties(long object_index) const;
    bool get_object_scenario_properties(long map_variant_index, e_object_type *object_type, long *scenario_datum_index);
    bool register_scenario_object(long object_index, bool edited);
    void register_scenario_object(e_object_type object_type, long scenario_datum_index);
    void register_object(long object_index, long map_variant_index);
    void remove_object(long variant_object_index, e_object_removal_origin removal_origin);
    bool get_variant_object_datum(long map_variant_index, s_variant_object_datum *variant_object) const;
    void set_variant_object_datum(long map_variant_index, const s_variant_object_datum *variant_object, bool mark_as_edited);
    void save_to(c_map_variant *destination) const;
    void encode(c_bitstream *packet) const;
    void apply_multiplayer_properties(long map_variant_index, long new_object_index) const;
    void apply_multiplayer_properties(const s_variant_multiplayer_object_properties_definition *multiplayer_properties, long new_object_index) const;
    long find_definition_index(long variant_object_index);
    static void setup_object_properties(s_variant_object_datum *variant_object);

    union {
        s_saved_game_item_metadata m_metadata;
        s_saved_game_item_metadata metadata;
        struct {
            // Leading bytes of the metadata: the unique id plus the first six
            // wide characters of the metadata name. The display name follows at
            // the UI's read offset (see parse_variant_name_string).
            unsigned __int64 unique_id;
            wchar_t name_prefix[6];
            wchar_t name[16];
        };
    };
    short m_map_variant_version;
    short m_number_of_scenario_objects;
    short m_number_of_variant_objects;
    short m_number_of_placeable_object_quotas;
    union {
        long map_id;
        e_map_id m_map_id;
    };
    real_rectangle3d m_variant_scenario_bounds;
    union {
        long m_game_engine_subtype;
        long game_engine_subtype;
    };
    union {
        float m_maximum_budget;
        float maximum_budget;
    };
    float m_spent_budget;
    unsigned char m_showing_helpers;
    union {
        bool m_built_in;
        bool built_in;
    };
    long m_original_map_signature_hash;
    s_variant_object_datum m_variant_objects[640];
    short m_object_type_start_index[14];
    c_static_array<s_variant_quota, 256> quotas;
    long m_gamestate_indices[80];
};
void map_variant_register_object(long object_index, long desired_map_variant_index, long creation_origin);

typedef char map_variant_size_metadata[(sizeof(s_saved_game_item_metadata) == 0xf8) ? 1 : -1];
typedef char map_variant_size_mp_props[(sizeof(s_variant_multiplayer_object_properties_definition) == 24) ? 1 : -1];
typedef char map_variant_size_obj_datum[(sizeof(s_variant_object_datum) == 0x54) ? 1 : -1];
typedef char map_variant_size_quota[(sizeof(s_variant_quota) == 12) ? 1 : -1];
typedef char map_variant_size_variant[(sizeof(c_map_variant) == 0xe090) ? 1 : -1];
typedef char map_variant_off_name[(offsetof(c_map_variant, name) == 20) ? 1 : -1];
typedef char map_variant_off_m_variant_objects[(offsetof(c_map_variant, m_variant_objects) == 0x130) ? 1 : -1];
typedef char map_variant_off_quotas[(offsetof(c_map_variant, quotas) == 0xd34c) ? 1 : -1];

#endif // GAME_MAP_VARIANT_H
