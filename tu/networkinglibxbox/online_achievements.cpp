// networkinglibxbox/online_achievements.obj: from the records 0x3a4ba0 0x3a4bb0 0x3a4c88 0x3a4d80 0x3a4de0 0x3a4df0 0x3a4f78 0x3a4fb8 0x3a50c0 0x3a5160 0x3a53c0 0x3a5458
#include "cseries/crt_xdk.h"
#include "shell/shell.h"
#include <string.h>
#include <ppcintrinsics.h>
#include <stdlib.h>
#include "game/game.h"
#include "cseries/async_xoverlapped.h"
#include "cseries/async_xoverlapped_memory.h"
#include "math/integer_math.h"
#include "memory/bit_vectors.h"
#include "networking/online/online_achievements.h"
#include "game/game_achievements_types.h"
#include "game/game_time.h"
#include "interface/controller_types.h"
#include "interface/achievement_globals_types.h"
#include "interface/controller_achievements_types.h"
#include "cseries/async_xoverlapped_types.h"
#include "interface/c_gui_screen_widget.h"
#include "xbox/online_services.h"
#include "cseries/async_xoverlapped_allocation.h"
#include "memory/tls_globals.h"
#include "interface/controller_inline.h"
#include "cutscene/cinematic_globals_types.h"
#include "networking/online/online_globals_types.h"
#include "interface/c_window_manager.h"
#include "interface/user_interface_window_manager.h"
#include "tag_files/string_ids.h"
// @flags /TP /O2 /Oc
// @address 0x3baaa0 ?start@c_achievements_enumerate_overlapped_task@@UAAKPAX@Z
// @address 0x3bab80 ?success@c_achievements_enumerate_overlapped_task@@UAAXK@Z
// @address 0x3bb280 ?gamer_has_achievement@@YA_NW4e_controller_index@@W4e_achievement@@@Z
// @address 0x3bb320 ?gamer_grant_achievement@@YAXW4e_controller_index@@W4e_achievement@@@Z
// @address 0x129cb0 ?bit_vector_lowest_bit_set@@YAJPBKJ@Z
// @address 0x21eee0 ?overlapped_task_start_internal@@YA_NPAVc_overlapped_task@@PBDJ@Z
// @address 0x9db58 ?get_screen_by_name@c_window_manager@@QAAPAVc_gui_screen_widget@@W4e_window_index@@J@Z
// @address 0x3bb008 ?achievements_update@@YAXM@Z
// @address 0x3bac88 ?start@c_achievement_write_overlapped_task@@UAAKPAX@Z
// @address 0x119f700 g_window_manager
// @address 0x829748 g_achievement_progress


class c_achievements_enumerate_overlapped_task : public c_overlapped_task {
public:
 c_achievements_enumerate_overlapped_task() : c_overlapped_task(0, 0), controller_index(k_no_controller),
     enumeration_handle(0), achievements(0), achievement_count(0) {} 
 virtual const char *get_context_string() const;
 virtual void complete();
 virtual void success(unsigned long achievement_count);
 virtual unsigned long start(void *platform_handle);
 e_controller_index controller_index;
 void *enumeration_handle;
 XACHIEVEMENT_DETAILS *achievements;
 long achievement_count;
};
class c_achievement_write_overlapped_task : public c_overlapped_task {
public:
 c_achievement_write_overlapped_task() : c_overlapped_task(0, 0), controller_index(k_no_controller),
     m_achievements_bitvector(), m_achievement_storage(0)
 {
  memset(&m_achievements_bitvector, 0, sizeof(m_achievements_bitvector));
 }
 virtual unsigned long start(void *platform_handle);
 virtual const char *get_context_string() const;
 virtual void complete();
 e_controller_index controller_index;
 s_launch_and_dlc_achievement_bit_vector m_achievements_bitvector;
 XUSER_ACHIEVEMENT *m_achievement_storage;
};
typedef char achievement_details_size[(sizeof(void *) != 4 || ((sizeof(XACHIEVEMENT_DETAILS) == 36))) ? 1 : -1];
typedef char achievement_write_controller_offset[(sizeof(void *) != 4 || ((offsetof(c_achievement_write_overlapped_task, controller_index) == 8))) ? 1 : -1];
typedef char achievement_write_bits_offset[(sizeof(void *) != 4 || ((offsetof(c_achievement_write_overlapped_task, m_achievements_bitvector) == 12))) ? 1 : -1];
typedef char achievement_write_buffer_offset[(sizeof(void *) != 4 || ((offsetof(c_achievement_write_overlapped_task, m_achievement_storage) == 24))) ? 1 : -1];

// @address 0x27638 k_online_achievement_ids
// @rdata 0x82027638..0x82027774
extern "C" {
const unsigned long k_online_achievement_ids[79] = {
    0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x10, 0x11, 0x12, 0x33, 0x36,
    0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,
    0x19, 0x1A, 0x1B, 0x1F, 0x20, 0x21, 0x22, 0x34, 0x24, 0x25, 0x2A, 0x2B, 0x2C, 0x2D,
    0x26, 0x35, 0x2E, 0x23, 0x30, 0x28, 0x31,
    // TU2 (12070): the map pack and Vidmaster achievements
    0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D,
    0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C
};
}
// @rdata-end
static __forceinline long achievement_get_by_id(unsigned long id) {
 long result=-1;
 for(long achievement=0;achievement<k_launch_and_dlc_achievement_count;achievement++) { if(k_online_achievement_ids[achievement]==id) { result=achievement; break; } }
 return result;
}
#if !defined(_XBOX) || defined(__clang__)
// PC: whether `id` is one of this build's achievements (the port's XUserWriteAchievements keeps those even when the
// achievement list it has, the SPA, lacks them: the disc's has 49, Title Update 2 grants 79).
extern "C" bool online_achievement_id_is_known(unsigned long id)
{
 return achievement_get_by_id(id) >= 0;
}
extern "C" int port_achievements_take_restored(unsigned long user_index); // port/sdk/online/xlive_offline.cpp
#endif
#define BIT_VECTOR_TEST_FLAG(v, i) (((v)[(i) >> 5] & (1 << ((i) & 31))) != 0)
static __forceinline bool controller_has_achievement(const c_controller_interface *controller, long achievement)
{
    if ((unsigned long)achievement <= k_launch_and_dlc_achievement_count - 1)
        return controller->m_achievements.test(achievement);
    return false;
}


static __forceinline void controller_reset_achievements(c_controller_interface *controller) {
 controller->m_achievements.get_writeable_bits_direct()[0] = 0;
 controller->m_achievements.get_writeable_bits_direct()[1] = 0;
 controller->m_achievements.get_writeable_bits_direct()[2] = 0;
}

const char *c_achievements_enumerate_overlapped_task::get_context_string() const
{
 return "XUserCreateAchievementEnumerator";
}

unsigned long c_achievements_enumerate_overlapped_task::start(void *platform_handle)
{
 unsigned long result = 0;
 c_controller_interface *controller = controller_get(controller_index);
 controller_reset_achievements(controller);
 unsigned long buffer_size;
 result = ((c_controller_interface *)controller)->is_signed_in_to_machine()
  ? XUserCreateAchievementEnumerator(0, controller_index, 0, 32, 0, k_launch_and_dlc_achievement_count, &buffer_size, &enumeration_handle)
  : 0x80004005;
 if (result == 0) {
  if (buffer_size <= sizeof(XACHIEVEMENT_DETAILS) * k_launch_and_dlc_achievement_count) {
   achievements = (XACHIEVEMENT_DETAILS *)overlapped_malloc_tracked(sizeof(XACHIEVEMENT_DETAILS) * k_launch_and_dlc_achievement_count, 0, 0);
   if (achievements) result = XEnumerate(enumeration_handle, achievements, sizeof(XACHIEVEMENT_DETAILS) * k_launch_and_dlc_achievement_count, 0, platform_handle);
   else result = 8;
  } else result = 8;
 }
 return result;
}

void c_achievements_enumerate_overlapped_task::success(unsigned long return_result) {
 c_controller_interface *controller=controller_get(controller_index);
 long achievement_count=return_result;
 if(achievement_count>k_launch_and_dlc_achievement_count) achievement_count=k_launch_and_dlc_achievement_count;
#if !defined(_XBOX) || defined(__clang__)
 // PC fix for the 2008 Security armor glitch. Bungie stored each achievement's gamerscore by its place in the
 // enumeration (the SPA's order, by id), but the armor unlocks (c_player_profile_interface::
 // get_total_achievement_points) read it by the game's own achievement index, whose order differs from index 12
 // on. The total then added the wrong achievements' gamerscore and the 250/500/750/1000 unlocks came early, late
 // or never. Each value is now stored under the achievement it belongs to; one the game does not know is skipped.
 memset(g_achievement_progress, 0, sizeof(g_achievement_progress));
#endif
 for(long achievement_index=0;achievement_index<achievement_count;achievement_index++) {
  bool earned=(achievements[achievement_index].dwFlags & 0x20000)!=0;
#if !defined(_XBOX) || defined(__clang__)
  {
   long achievement=achievement_get_by_id(achievements[achievement_index].dwId);
   if(achievement>=0 && achievement<k_launch_and_dlc_achievement_count) g_achievement_progress[achievement]=achievements[achievement_index].dwCred;
  }
#else
  g_achievement_progress[achievement_index]=achievements[achievement_index].dwCred;
#endif
  if(earned) {
   unsigned long id=achievements[achievement_index].dwId;
   long achievement=achievement_get_by_id(id);
   if(achievement>=0 && achievement<k_launch_and_dlc_achievement_count) controller->m_achievements.m_storage[achievement >> 5] |= 1 << (achievement & 31);
  }
 }
}

void c_achievements_enumerate_overlapped_task::complete()
{
 if (enumeration_handle && enumeration_handle != (void *)-1) {
  CloseHandle(enumeration_handle);
  enumeration_handle = (void *)-1;
 }
 if (achievements) {
  overlapped_free(achievements);
  achievements = 0;
 }
}

const char *c_achievement_write_overlapped_task::get_context_string() const
{
 return "XUserWriteAchievements";
}

void c_achievement_write_overlapped_task::complete()
{
 if (m_achievement_storage) {
  overlapped_free(m_achievement_storage);
  m_achievement_storage = 0;
 }
}

unsigned long c_achievement_write_overlapped_task::start(void *platform_handle)
{
    int achievement_count;
    achievement_count = 0;
    int achievement_index;
    achievement_index = 0;
    c_controller_interface *controller;
    controller = controller_get(this->controller_index);
    int storage_index;
    int achievement_id_or_mask;
    do {
        storage_index = achievement_index >> 5;
        achievement_id_or_mask = 1 << (achievement_index & 31);
        if (bit_vector_test(this->m_achievements_bitvector.bits, achievement_index)) {
            int achievement_out_of_range = achievement_index < 0 ? 1 : achievement_index >= k_launch_and_dlc_achievement_count ? 1 : 0;
            if (!achievement_out_of_range) {
                unsigned long *word_pointer = &controller->m_achievements.get_writeable_bits_direct()[storage_index];
                unsigned long &word = *word_pointer;
                word |= (unsigned int)achievement_id_or_mask;
            }
            achievement_count = achievement_count + 1;
        }
        achievement_index = achievement_index + 1;
    } while (achievement_index < k_launch_and_dlc_achievement_count);
    if (achievement_count > 0) {
        XUSER_ACHIEVEMENT *achievement_storage;
        achievement_storage = (XUSER_ACHIEVEMENT *)::overlapped_malloc_tracked(achievement_count * sizeof(XUSER_ACHIEVEMENT), 0, 0);
        this->m_achievement_storage = achievement_storage;
        if (achievement_storage != 0) {
            storage_index = 0;
            achievement_index = 0;
            do {
                if (bit_vector_test(this->m_achievements_bitvector.bits, achievement_index)) {
                    if ((unsigned int)achievement_index <= k_launch_and_dlc_achievement_count - 1)
                        achievement_id_or_mask = k_online_achievement_ids[achievement_index];
                    if ((unsigned int)achievement_index <= k_launch_and_dlc_achievement_count - 1 && (unsigned int)achievement_id_or_mask != 0) {
                        this->m_achievement_storage[storage_index].dwUserIndex = this->controller_index;
                        this->m_achievement_storage[storage_index].dwAchievementId = achievement_id_or_mask;
                        ++storage_index;
                    } else {
                        achievement_count = achievement_count - 1;
                    }
                }
                achievement_index = achievement_index + 1;
            } while (achievement_index < k_launch_and_dlc_achievement_count);
            if (achievement_count > 0 && controller->is_signed_in_to_machine()) {
                XUSER_ACHIEVEMENT *storage = this->m_achievement_storage;
                return XUserWriteAchievements(achievement_count, storage, platform_handle);
            } else {
                return 0x80004005;
            }
        } else {
            return 8;
        }
    } else {
        return 0x80004005;
    }
    return 0;
}

// @tu0-address 0x4462c ??_7c_achievements_enumerate_overlapped_task@@6B@
// @tu0-address 0x44650 ??_7c_achievement_write_overlapped_task@@6B@

void achievements_initialize(void)
{
 g_achievement_globals.enumeration_task = new (0, 0, _overlapped_allocation_marker) c_achievements_enumerate_overlapped_task;
 g_achievement_globals.achievement_write_task = new (0, 0, _overlapped_allocation_marker) c_achievement_write_overlapped_task;

 for (long controller = 0; controller < 4; controller++) {
  g_achievement_globals.pending_enumerations[controller] = 0;
  memset(&g_achievement_globals.pending_achievement_writes[controller], 0, sizeof(g_achievement_globals.pending_achievement_writes[controller]));
 }
 g_achievement_globals.achievement_wait_for_cinematics_finished_timer = 0.0f;
}

void achievements_dispose()
{
 if (g_achievement_globals.enumeration_task) {
  overlapped_track_delete(g_achievement_globals.enumeration_task);
  g_achievement_globals.enumeration_task = 0;
 }
 if (g_achievement_globals.achievement_write_task) {
  overlapped_track_delete(g_achievement_globals.achievement_write_task);
  g_achievement_globals.achievement_write_task = 0;
 }
}

bool gamer_has_achievement(e_controller_index controller_index, e_achievement achievement)
{
    return (unsigned char)(controller_has_achievement(controller_get(controller_index), achievement)
        || BIT_VECTOR_TEST_FLAG(g_achievement_globals.pending_achievement_writes[controller_index].bits, achievement));
}

void gamer_grant_achievement(e_controller_index controller_index, e_achievement achievement)
{
 if (game_is_playback()) return;
 c_controller_interface *controller = controller_get(controller_index);
 if (!((c_controller_interface *)controller)->in_use()) return;
 if (((c_controller_interface *)controller)->is_guest()) return;
 if ((bool)(_rotl(controller->m_state_flags, 32 - _temporary_bit) & 1)) return;
 if (gamer_has_achievement(controller_index, achievement)) return;
 g_achievement_globals.pending_achievement_writes[controller_index].bits[achievement >> 5] |= 1 << (achievement & 31);
}

template<class t_task> static __forceinline bool achievement_task_busy(const t_task *task)
{
 short state = (short)task->get_task_state();
 bool busy;
 if (state == 1 || state == 2 || state == 3)
  busy = true;
 else
  busy = false;
 return busy;
}
static __forceinline bool achievement_game_suppressed()
{
 bool result = false;
 if (cinematic_globals)
  result = cinematic_globals->cinematic_in_progress;
 return result;
}
static __forceinline void achievement_write_initialize(c_achievement_write_overlapped_task *task, long controller, const s_launch_and_dlc_achievement_bit_vector *bits)
{
 task->controller_index = (e_controller_index)controller;
 task->m_achievements_bitvector.bits[0] = bits->bits[0];
 task->m_achievements_bitvector.bits[1] = bits->bits[1];
 task->m_achievements_bitvector.bits[2] = bits->bits[2];
}

void achievements_update(float world_seconds_elapsed)
{
 s_achievement_globals *globals = &g_achievement_globals;
#if !defined(_XBOX) || defined(__clang__)
 // PC: achievements the server gave back to a profile (a new PC, a profile made again) are read again, so the armor
 // unlocks count them (port/sdk/online/xlive_offline.cpp port_achievements_restore).
 for (long controller = 0; controller < k_number_of_controllers; ++controller)
  if (port_achievements_take_restored(controller))
   globals->pending_enumerations[controller] = 1;
#endif
 long enumeration_controller = -1;
 long write_controller = -1;
 for (long controller = 0; controller < k_number_of_controllers; ++controller)
 {
  if (enumeration_controller == -1 && globals->pending_enumerations[controller])
   enumeration_controller = controller;
  if (write_controller == -1 && bit_vector_lowest_bit_set(globals->pending_achievement_writes[controller].bits, k_launch_and_dlc_achievement_count) != -1)
   write_controller = controller;
 }
 if ((unsigned long)enumeration_controller <= _controller3 && globals->enumeration_task && !achievement_task_busy(globals->enumeration_task))
 {
  globals->enumeration_task->reset();
  globals->enumeration_task->controller_index = (e_controller_index)enumeration_controller;
  if (overlapped_task_start_internal((c_overlapped_task *)globals->enumeration_task, "..\\networking\\online\\online_achievements.cpp", 625))
   globals->pending_enumerations[enumeration_controller] = 0;
 }
 c_gui_screen_widget *screen = g_window_manager.get_screen_by_name(_console_window, _string_id_gui__start_menu);
 if (game_time_get_paused() || online_guide_is_active() || screen)
  globals->achievement_wait_for_cinematics_finished_timer = 0.0f;
 else if (achievement_game_suppressed())
  globals->achievement_wait_for_cinematics_finished_timer = 2.0f;
 else if (globals->achievement_wait_for_cinematics_finished_timer > 0.0f)
  globals->achievement_wait_for_cinematics_finished_timer -= world_seconds_elapsed;
 if ((unsigned long)write_controller <= _controller3 && globals->achievement_write_task && !achievement_task_busy(globals->achievement_write_task) &&
     globals->achievement_wait_for_cinematics_finished_timer <= 0.0f)
 {
  globals->achievement_write_task->reset();
  achievement_write_initialize(globals->achievement_write_task, write_controller, &globals->pending_achievement_writes[write_controller]);
  if (overlapped_task_start_internal((c_overlapped_task *)globals->achievement_write_task, "..\\networking\\online\\online_achievements.cpp", 673))
   memset(&globals->pending_achievement_writes[write_controller], 0, sizeof(globals->pending_achievement_writes[write_controller]));
 }
}

// @address 0x829708 g_achievement_globals
#if !defined(_XBOX) || defined(__clang__)
s_achievement_globals g_achievement_globals;
#endif
