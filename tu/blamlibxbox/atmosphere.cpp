// blamlibxbox/atmosphere.obj: from the records 0x16c730 0x16c7d8 0x16ca48 0x16fbf8 0x180618 0x23d218 0x23d268
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "objects/object_reference_types.h"
#include "tag_files/tag_index.h"
#include "objects/object_types.h"
#include "memory/data.h"
#include <xtl.h>
#include "math/matrix_math.h"
#include "math/real_math.h"
#include "math/real_math_constant_storage.h"
#include "tag_files/tag_groups.h"
#include "effects/effects.h"
#include "sky_atm/atmosphere.h"
#include "sky_atm/atmosphere_render_interface.h"
#include "sky_atm/real_linear_rgb_color_types.h"
#include "scenario/scenario.h"
#include "scenario/scenario_tag.h"
#include "effects/effect_vector_types.h"
#include "structures/cluster_bit_vectors.h"
#include "rasterizer/rasterizer_main_globals.h"
#include "sky_atm/atmosphere_fog_interface.h"
#include "structures/structure_bsp_tag.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "game/player_mapping_types.h"
#include "rasterizer/rasterizer_game_states.h"
#include "rasterizer/rasterizer.h"
#include "math/real_math_trigonometry.h"
#include "sky_atm/weighted_atmosphere_parameters.h"
#include "sky_atm/sky_atm_parameters_types.h"
#include "sky_atm/atmosphere_external.h"
#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"
#include "models/model_types.h"
#include "models/render_model_definitions.h"
#include "objects/object_definitions.h"
#include "scenario/scenario_definitions.h"

// @address 0x80b8d8 ?m_default_parameters@c_atmosphere_fog_interface@@2Us_weighted_atmosphere_parameters@@A
s_weighted_atmosphere_parameters c_atmosphere_fog_interface::m_default_parameters;

enum
{
    k_atmosphere_vertex_constant_register = 234,
    k_atmosphere_disabled = -3
};

struct s_atmosphere_constant_tag
{
    UINT64 mask;
    DWORD index;
};

typedef char atmosphere_setting_size[(sizeof(c_atmosphere_setting) == 0xa4) ? 1 : -1];
typedef char atmosphere_weather_index_offset[(offsetof(c_atmosphere_setting, effect_tag.index) == 152) ? 1 : -1];

typedef real_linear_rgb_color c_color_RGB;

class c_color_XYZ
{
public:
    float x;
    float y;
    float z;
};

class c_color_xyY
{
public:
    float x;
    float y;
    float luminance;
};

struct s_atmosphere_sky_index
{
    signed char index;
    unsigned char pad;
};

__forceinline s_atmosphere_constant_tag &atmosphere_vertex_constant_tag()
{
    static s_atmosphere_constant_tag tag = { D3DTag_ShaderConstantMask(k_atmosphere_vertex_constant_register, 1), D3DTag_Index(D3DTAG_VERTEXSHADERCONSTANTS) };
    return tag;
}

// the atmosphere whose constants the device holds
long c_atmosphere_fog_interface::m_last_custom_index = -1;

// @address 0x17c7a8 ?populate_atmosphere_parameters@c_atmosphere_fog_interface@@SAXUs_cluster_reference@@PAUs_weighted_atmosphere_parameters@@@Z
void c_atmosphere_fog_interface::populate_atmosphere_parameters(s_cluster_reference starting_cluster_reference, s_weighted_atmosphere_parameters *atmosphere_parameters)
{
    if (tls_rasterizer_game_states()->atmosphere_fog_enabled)
    {
        datum_index sky_index = global_scenario->global_atmosphere_settings.index;
        if (sky_index != NONE)
        {
            const s_sky_atm_parameters_definition *definition = TAG_GET('skya', const s_sky_atm_parameters_definition, sky_index);
            if (definition)
            {
                for (long setting_index = 0; setting_index < definition->atmosphere_settings.count; setting_index++)
                {
                    const c_atmosphere_setting *setting = TAG_BLOCK_GET_ELEMENT(&definition->atmosphere_settings, setting_index, const c_atmosphere_setting);
                    atmosphere_fog_interface_accumulate_atmosphere_settings(starting_cluster_reference, setting, atmosphere_parameters, setting->weight);
                }
            }
        }
    }
}

static __forceinline void atmosphere_convert_RGB_to_XYZ(const c_color_RGB &rgb, c_color_XYZ &xyz)
{
    xyz.x = 0.412424f * rgb.red + 0.357579f * rgb.green + 0.180464f * rgb.blue;
    xyz.y = 0.212656f * rgb.red + 0.715158f * rgb.green + 0.0721856f * rgb.blue;
    xyz.z = 0.0193324f * rgb.red + 0.119193f * rgb.green + 0.950444f * rgb.blue;
}

static __forceinline void atmosphere_convert_XYZ_to_xyY(const c_color_XYZ &xyz, c_color_xyY &xyY)
{
    float sum = xyz.x + xyz.y + xyz.z;
    float x;
    float y;
    if (sum != 0.0f)
    {
        x = xyz.x / sum;
        y = xyz.y / sum;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
    }
    xyY.x = x;
    xyY.luminance = xyz.y;
    xyY.y = y;
}

static __forceinline void atmosphere_convert_RGB_to_xyY(const c_color_RGB &rgb, c_color_xyY &xyY)
{
    c_color_XYZ xyz;
    atmosphere_convert_RGB_to_XYZ(rgb, xyz);
    atmosphere_convert_XYZ_to_xyY(xyz, xyY);
}

static __forceinline void atmosphere_convert_xyY_to_XYZ(const c_color_xyY &xyY, float intensity, c_color_XYZ &xyz)
{
    float x;
    float y;
    float z;
    if (xyY.y != 0.0f)
    {
        float one_minus_x = 1.0f - xyY.x;
        float ratio = intensity / xyY.y;
        float z_fraction = one_minus_x - xyY.y;
        x = ratio * xyY.x;
        y = intensity;
        z = z_fraction * ratio;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    xyz.x = x;
    xyz.y = y;
    xyz.z = z;
}

static __forceinline void atmosphere_convert_XYZ_to_RGB(const c_color_XYZ &xyz, c_color_RGB &rgb)
{
    rgb.red = 3.240479f * xyz.x - 1.53715f * xyz.y - 0.498535f * xyz.z;
    rgb.green = -0.969256f * xyz.x + 1.875991f * xyz.y + 0.041556f * xyz.z;
    rgb.blue = 0.055648f * xyz.x - 0.204043f * xyz.y + 1.057311f * xyz.z;
}

static __forceinline void atmosphere_convert_xyY_to_RGB(const c_color_xyY &xyY, float intensity, c_color_RGB &rgb)
{
    c_color_XYZ xyz;
    atmosphere_convert_xyY_to_XYZ(xyY, intensity, xyz);
    atmosphere_convert_XYZ_to_RGB(xyz, rgb);
}

// @address 0x17c850 atmosphere_fog_interface_get_sun_parameters
extern "C" void atmosphere_fog_interface_get_sun_parameters(s_atmosphere_sky_index starting_cluster_reference, const c_atmosphere_setting *setting,
    // match: 0x17c850: __restrict keeps xyz in fprs across the color stores (removal adds an lfs xyz reload and recolors the fmuls chain)
    real_linear_rgb_color *__restrict sun_intensity, real_vector3d *__restrict sun_direction)
{
    if (TEST_BIT(setting->m_atmosphere_flags, 1))
    {
        c_color_RGB rgb;
        rgb.red = setting->m_dominant_light_color.red;
        rgb.green = setting->m_dominant_light_color.green;
        rgb.blue = setting->m_dominant_light_color.blue;
        c_color_xyY xyY;
        atmosphere_convert_RGB_to_xyY(rgb, xyY);
        float intensity = setting->m_dominant_light_intensity;
        c_color_RGB converted;
        atmosphere_convert_xyY_to_RGB(xyY, intensity, converted);
        sun_intensity->red = converted.red;
        sun_intensity->green = converted.green;
        sun_intensity->blue = converted.blue;
        float pitch_sine = sine((setting->dominant_light_theta * 0.0055555557f) * 3.1415927f);
        float yaw_cosine = cosine((setting->dominant_light_phi * 0.0055555557f) * 3.1415927f);
        float next_pitch_angle = setting->dominant_light_theta * 0.0055555557f;
        sun_direction->i = pitch_sine * yaw_cosine;
        sun_direction->j = sine(next_pitch_angle * 3.1415927f) * (float)sin((double)((setting->dominant_light_phi * 0.0055555557f) * 3.1415927f));
        sun_direction->k = cosine((setting->dominant_light_theta * 0.0055555557f) * 3.1415927f);
    }
    else
    {
        if (starting_cluster_reference.index != -1)
            get_sun_constants_from_sky(
                (long)((scenario_structure_bsp_reference *)global_scenario->structure_bsp_references.address)[starting_cluster_reference.index].default_sky_reference_index,
                sun_intensity, sun_direction);
    }
}

// @address 0x17cac0 ?set_constant@c_atmosphere_fog_interface@@SAXPBUs_weighted_atmosphere_parameters@@_N1@Z
void c_atmosphere_fog_interface::set_constant(const s_weighted_atmosphere_parameters *parameters, bool fogged, bool vertex_shader)
{
    if (parameters && tls_rasterizer_game_states()->atmosphere_fog_enabled)
    {
        fogged = parameters && parameters->atmosphere_enabled;
        if (!fogged)
            disable_atmosphere();
        else
        {
            real_vector3d sun_direction = parameters->sun_direction;
            normalize3d_with_default(&sun_direction, &k_negative_identity4x3.up);
            real_vector4d constants[7];
            float mie_scale = 1.0f - parameters->heyey_greenstein * parameters->heyey_greenstein;
            constants[0].x = sun_direction.i;
            constants[0].w = parameters->distance_bias;
            constants[0].y = sun_direction.j;
            float red_scattering = parameters->beta_m.red + parameters->beta_p.red;
            constants[0].z = sun_direction.k;
            float green_scattering;
            float blue_scattering;
            if (!(red_scattering <= k_real_epsilon) &&
                !((green_scattering = parameters->beta_p.green + parameters->beta_m.green) <= k_real_epsilon) &&
                !((blue_scattering = parameters->beta_p.blue + parameters->beta_m.blue) <= k_real_epsilon))
            {
                constants[1].x = parameters->sun_intensity.red / red_scattering;
                constants[1].y = parameters->sun_intensity.green / green_scattering;
                constants[1].z = parameters->sun_intensity.blue / blue_scattering;
            }
            else
            {
                constants[1].x = 0.0f;
                constants[1].y = 0.0f;
                constants[1].z = 0.0f;
            }
            constants[1].w = parameters->max_fog_thickness < 0.1f ? 0.1f : parameters->max_fog_thickness;
            constants[2].x = parameters->beta_m.red * 1.442695f;
            constants[2].y = parameters->beta_m.green * 1.442695f;
            constants[2].z = parameters->beta_m.blue * 1.442695f;
            constants[2].w = parameters->heyey_greenstein + 1.0f;
            constants[3].x = parameters->beta_p.red * 1.442695f;
            constants[3].y = parameters->beta_p.green * 1.442695f;
            constants[3].z = parameters->beta_p.blue * 1.442695f;
            constants[3].w = parameters->reference_datum_plane;
            constants[4].x = parameters->beta_m_angular.red;
            constants[4].y = parameters->beta_m_angular.green;
            constants[4].z = parameters->beta_m_angular.blue;
            constants[4].w = parameters->mie_height;
            constants[5].x = parameters->beta_p_angular.red * mie_scale;
            constants[5].y = parameters->beta_p_angular.green * mie_scale;
            constants[5].z = parameters->beta_p_angular.blue * mie_scale;
            constants[5].w = parameters->rayleigh_height;
            constants[6].x = constants[6].y = constants[6].z = constants[6].w = parameters->heyey_greenstein * 2.0f;
            if (vertex_shader)
            {
                c_rasterizer::get_device()->SetVertexShaderConstantF(233, &constants[0].x, 6);
                c_rasterizer::get_device()->SetVertexShaderConstantF(15, &constants[6].x, 1);
            }
            else
            {
                c_rasterizer::get_device()->SetPixelShaderConstantF(233, &constants[0].x, 6);
                c_rasterizer::get_device()->SetPixelShaderConstantF(239, &constants[6].x, 1);
            }
        }
    }
    else
        disable_atmosphere();
}

// @address 0x17fc70 get_sun_constants_from_sky
extern "C" void get_sun_constants_from_sky(long scenario_sky_index, real_linear_rgb_color *sun_intensity, real_vector3d *sun_direction)
{
    sun_intensity->red = sun_intensity->green = sun_intensity->blue = 1.0f;
    *sun_direction = *global_down3d;

    const s_tag_block *skies = &global_scenario->sky_references;
    if (!VALID_INDEX(scenario_sky_index, skies->count))
        return;

    // match: 0x17fcd8: Byte-scaled sky lookup puts the block base in the first add operand and the scaled index in the second.
    const long &sky_offset = scenario_sky_index * static_cast<long>(sizeof(scenario_sky_reference));
    const char *const &sky_data = static_cast<const char *>(skies->address);
    const scenario_sky_reference *sky = reinterpret_cast<const scenario_sky_reference *>(sky_data + sky_offset);
    const datum_index sky_object_index = sky->sky_reference.index;
    if (sky_object_index == NONE)
        return;

    const _object_definition *object = TAG_GET('scen', const _object_definition, sky_object_index);
    if (object->model.index == NONE)
        return;

    const s_model_definition *model = TAG_GET('hlmt', const s_model_definition, object->model.index);
    if (model->render_model_index == NONE)
        return;

    const render_model_definition *render_model = TAG_GET('mode', const render_model_definition, model->render_model_index);
    const s_tag_block *lights = &render_model->lightgen_lights;
    if (lights->count <= 0)
        return;

    const s_sky_gen_light *light = TAG_BLOCK_GET_ELEMENT(lights, lights->count - 1, const s_sky_gen_light);
    sun_intensity->red = (light->intensity.red * light->solid_angle) * 0.2f;
    sun_intensity->green = (light->intensity.green * light->solid_angle) * 0.2f;
    sun_intensity->blue = (light->intensity.blue * light->solid_angle) * 0.2f;
    *sun_direction = light->direction;
}

// @address 0x190690 ?disable_atmosphere@c_atmosphere_fog_interface@@SAXXZ
void c_atmosphere_fog_interface::disable_atmosphere()
{
    D3DDevice *device = c_rasterizer::get_device();
    if (device != NULL && c_atmosphere_fog_interface::m_last_custom_index != k_atmosphere_disabled)
    {
        s_atmosphere_constant_tag &tag = atmosphere_vertex_constant_tag();
        D3DVECTOR4 *constant = &device->m_Constants.VertexShaderF[k_atmosphere_vertex_constant_register];
        constant->x = 0.0f;
        constant->y = 0.0f;
        constant->z = 0.0f;
        c_atmosphere_fog_interface::m_last_custom_index = k_atmosphere_disabled;
        constant->w = -1.0f;
        c_rasterizer::get_device()->m_Pending.m_Mask[tag.index] |= tag.mask;
    }
}

// The March release map folds these empty game-system callbacks into the shared blr at 0x5bec98.
// @address 0x233de8 ?initialize@c_atmosphere_fog_interface@@SAXXZ
void c_atmosphere_fog_interface::initialize()
{
}

// @address 0x233de8 ?dispose@c_atmosphere_fog_interface@@SAXXZ
void c_atmosphere_fog_interface::dispose()
{
}

// @address 0x24dda8 ?initialize_for_new_map@c_atmosphere_fog_interface@@SAXXZ
void c_atmosphere_fog_interface::initialize_for_new_map()
{
    memset(g_rasterizer_game_states->weather_effect_indices, -1, sizeof(g_rasterizer_game_states->weather_effect_indices));
}

// @address 0x233de8 ?dispose_from_old_map@c_atmosphere_fog_interface@@SAXXZ
void c_atmosphere_fog_interface::dispose_from_old_map()
{
}

// @address 0x233de8 ?dispose_from_old_structure_bsp@c_atmosphere_fog_interface@@SAXK@Z
void c_atmosphere_fog_interface::dispose_from_old_structure_bsp(unsigned long)
{
}

// @address 0x24ddc8 ?initialize_for_new_structure_bsp@c_atmosphere_fog_interface@@SAXK@Z
void c_atmosphere_fog_interface::initialize_for_new_structure_bsp(unsigned long)
{
    s_game_cluster_bit_vectors old_pvs;
    memset(&old_pvs, 0, sizeof(old_pvs));
    change_pvs(&old_pvs, (const s_game_cluster_bit_vectors *)&tls_game_globals()->cluster_pvs_local, true);
}

// @address 0x24de18 ?change_pvs@c_atmosphere_fog_interface@@SAXPBUs_game_cluster_bit_vectors@@0_N@Z
void c_atmosphere_fog_interface::change_pvs(const s_game_cluster_bit_vectors *, const s_game_cluster_bit_vectors *new_cluster_activation, bool local)
{
    if (local != 1)
        return;
    scenario *sky_scenario = global_scenario;
    if (!sky_scenario)
        return;
    if (tls_player_mapping_globals()->active_output_user_count != 1)
        return;
    datum_index sky_index = sky_scenario->global_atmosphere_settings.index;
    if (sky_index == NONE)
        return;
    c_static_flags<128> used;
    used.clear();
    const s_sky_atm_parameters_definition *sky = TAG_GET('skya', s_sky_atm_parameters_definition, sky_index);
    long active_mask = g_active_structure_bsp_mask;
    for (long bsp_index = 0; bsp_index < sky_scenario->structure_bsp_references.count; bsp_index++)
    {
        if (((1 << bsp_index) & active_mask) == 0)
            continue;
        const structure_bsp *bsp = TAG_GET('sbsp', structure_bsp,
            ((const scenario_structure_bsp_reference *)global_scenario->structure_bsp_references.address)[bsp_index].structure_bsp.index);
        for (short cluster_index = 0; cluster_index < bsp->clusters.count; cluster_index++)
        {
            if (!new_cluster_activation->bit_vectors[bsp_index].test(cluster_index))
                continue;
            const structure_cluster *cluster = TAG_BLOCK_GET_ELEMENT(&bsp->clusters, cluster_index, structure_cluster);
            signed char palette = cluster->atmosphere_palette_index;
            if (palette == -1)
                continue;
            const structure_atmosphere_palette_entry *palette_entry =
                TAG_BLOCK_GET_ELEMENT(&bsp->atmosphere_palette, palette, structure_atmosphere_palette_entry);
            if (!VALID_INDEX(palette_entry->atmosphere_setting_index, sky->atmosphere_settings.count))
                continue;
            used.set(palette_entry->atmosphere_setting_index, true);
            const c_atmosphere_setting *weather =
                TAG_BLOCK_GET_ELEMENT(&sky->atmosphere_settings, palette_entry->atmosphere_setting_index, c_atmosphere_setting);
            c_tag_index definition_index(weather->effect_tag.index);
            if (definition_index == -1)
                continue;
            if (tls_rasterizer_game_states()->weather_effect_indices[palette_entry->atmosphere_setting_index] == -1)
            {
                long new_effect_index = effect_new_weather(definition_index);
                tls_rasterizer_game_states()->weather_effect_indices[palette_entry->atmosphere_setting_index] = new_effect_index;
            }
            long effect_index = tls_rasterizer_game_states()->weather_effect_indices[palette_entry->atmosphere_setting_index];
            if (effect_index != -1)
            {
                union { s_cluster_reference reference; unsigned short combined; } cluster_ref;
                cluster_ref.reference.bsp_index = (signed char)bsp_index;
                cluster_ref.reference.cluster_index = (unsigned char)cluster_index;
                effect_refresh_location(effect_index, &cluster_ref.reference);
            }
        }
    }
    for (long palette_index = 0; palette_index < sky->atmosphere_settings.count; palette_index++)
    {
        if (!used.test(palette_index))
        {
            long effect_index = tls_rasterizer_game_states()->weather_effect_indices[palette_index];
            if (effect_index != -1)
            {
                effect_handle_deleted_atmosphere(effect_index);
                tls_rasterizer_game_states()->weather_effect_indices[palette_index] = -1;
            }
        }
    }
}
