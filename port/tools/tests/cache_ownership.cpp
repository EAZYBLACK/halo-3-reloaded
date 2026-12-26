// Run with cache_ownership.py. Exercise the actual PC methods on a 256-byte window.
#include <xtl.h>
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "cache/tag_resource_runtime_access.h"
#include "cache/tag_resource_external_access_calls.h"
#include "cache_slots.inl"

// Pin the Win64 layout.
using slots_view = c_cache_file_resource_optional_cache_backend;
static_assert(sizeof(slots_view) == 232 && sizeof(s_stolen_memory_user) == 32);
static_assert(offsetof(slots_view, m_active) == 8 && offsetof(slots_view, m_cache_stoler) == 16);
static_assert(offsetof(slots_view, m_cache_stoler) + offsetof(c_tag_resource_cache_stoler, m_stolen_blocks) == 24);
static_assert(offsetof(slots_view, m_pending_free_users) == 216 && offsetof(slots_view, m_memory_stoler) == 224);
static_assert(offsetof(s_stolen_memory_user, pinned) == 4 && offsetof(s_stolen_memory_user, pending) == 5);
static_assert(offsetof(s_stolen_memory_user, pointer) == 8 && offsetof(s_stolen_memory_user, size) == 16);
static_assert(offsetof(s_stolen_memory_user, callback) == 24);

extern "C" int printf(const char *, ...);
#define CHECK(x) do { if (!(x)) { printf("FAIL slots line %d  %s\n", __LINE__, #x); return false; } } while (0)

struct window : c_cache_file_resource_stoler {
    char data[256];
    long used = 0;
    int advances = 0;
    bool invalid = false;
    void *try_to_steal_memory(unsigned long count) override {
        if (count > sizeof(data) - used) return 0;
        used += count;
        return data + sizeof(data) - used;
    }
    void *steal_memory_shouldnt_fail(unsigned long count) override { return try_to_steal_memory(count); }
    void return_memory(void *unused, unsigned long count) override {
        invalid |= unused != 0 || count == 0 || count > (unsigned long)used;
        ++advances;
        used -= count;
    }
};

struct pool {
    window storage;
    c_cache_file_resource_optional_cache_backend slots;
    pool() {
        slots.m_cache_stoler = {};
        pending() = 0;
        slots.m_memory_stoler = &storage;
        slots.m_active = true;
    }
    unsigned long &pending() { return slots.m_pending_free_users.get_writeable_bits_direct()[0]; }
    void *take(int id, int bytes) { return slots.try_to_allocate(id, 0, bytes, 0); }
    void release(int id) {
        slots.deallocate(id, slots.m_cache_stoler.m_stolen_blocks[id].pointer);
    }
};

static bool release_order(int middle)
{
    pool p;
    CHECK(p.take(0, 32));
    CHECK(p.take(middle, 64));
    CHECK(p.take(5, 16));
    p.release(0);
    CHECK(p.storage.used == 112);
    p.release(5);
    CHECK(p.storage.used == 96); // still held beneath the live middle block
    CHECK(p.pending() == 1);
    p.release(middle);
    CHECK(p.storage.used == 0 && p.pending() == 0);
    CHECK(!p.storage.invalid && p.storage.advances == 2);
    return true;
}

static bool resize(int bytes)
{
    pool p;
    void *first = p.take(0, 32);
    CHECK(first && p.take(4, 16));
    p.release(0);
    CHECK(p.storage.used == 48 && p.pending() == 1);
    void *again = p.take(0, bytes);
    if (bytes > 32) {
        CHECK(!again && p.pending() == 1);
        p.release(4);
        CHECK(p.storage.used == 0);
        CHECK(p.take(0, bytes) && p.storage.used == bytes);
    } else {
        CHECK(again == first && p.pending() == 0);
        p.release(4);
        CHECK(p.storage.used == 32);
    }
    p.release(0);
    CHECK(p.storage.used == 0);
    return true;
}

// Compare all 6! release orders with a simple model. Storage stays allocated
// up to the highest live slot, including any holes below it.
static bool order(int *ids, int depth, unsigned taken)
{
    if (depth != 6) {
        for (int id = 0; id < 6; ++id) {
            if (taken & (1u << id)) continue;
            ids[depth] = id;
            if (!order(ids, depth + 1, taken | (1u << id))) return false;
        }
        return true;
    }
    pool p;
    for (int id = 0; id < 6; ++id) CHECK(p.take(id, 4 << id));
    for (int i = 0; i < 6; ++i) {
        p.release(ids[i]);
        taken &= ~(1u << ids[i]);
        unsigned allocated = 0;
        for (unsigned remaining = taken; remaining; remaining >>= 1)
            allocated = (allocated << 1) | 1;
        CHECK(!p.storage.invalid && p.storage.used == (long)(4 * allocated));
        CHECK(p.pending() == (allocated & ~taken));
        for (int id = 0; id < 6; ++id)
            CHECK((p.slots.m_cache_stoler.m_stolen_blocks[id].pointer != 0) == ((allocated >> id) & 1));
    }
    return true;
}

bool test_cache_slots()
{
    bool ok = release_order(1);
    ok &= release_order(3);
    ok &= resize(32);
    ok &= resize(16);
    ok &= resize(128);
    int ids[6];
    ok &= order(ids, 0, 0);
    if (ok) printf("720 release orders, sparse slots and capacity changes passed\n");
    return ok;
}

// Run the font cache's actual setup and cleanup with a borrowed pixel buffer.
// Record heap calls without ever passing an interior pointer to the OS.

static char arena[16 + 0x14000];
static int heap_frees, lru_deletes;
static void *runtime_state_malloc(const char *, const char *, long bytes)
{
    return bytes == 0x14000 ? arena + 16 : nullptr;
}

struct c_font_cache_scope_lock {};
enum { _lruv_hole_algorithm_age };
struct s_lruv_cache { long hole_algorithm; };
static s_lruv_cache lru;
static struct { bool emergency_mode; } g_font_globals;
static struct { void set(long) {} } g_font_cache_initialized;
static struct { s_lruv_cache *character_cache; char *character_base_address; } cache;
static auto *g_font_cache_globals = &cache;
static void tracking_data_initialize() {}
static void lruv_delete(s_lruv_cache *p)
{
    if (p == &lru)
        ++lru_deletes;
}
#define lruv_new(...) (&lru)
#define RtlFreeHeap(heap, flags, pointer) (++heap_frees)
#include "font_pixels.inl"

bool test_font_pixels()
{
    heap_frees = lru_deletes = 0;
    font_cache_new();
    if (cache.character_base_address != arena + 16 || cache.character_cache != &lru)
        return false;
    font_cache_pixels_delete();
    if (cache.character_base_address || cache.character_cache || lru_deletes != 1)
        return false;
    font_cache_pixels_delete();
    bool ok = !cache.character_base_address && !cache.character_cache && lru_deletes == 1 && !heap_frees;
    printf("font pixels: %d heap frees, %d LRU deletes, repeated cleanup %s\n",
        heap_frees, lru_deletes, ok ? "passed" : "FAILED");
    return ok;
}

#include "memory/hashtable.h"

// Use a live decoy so following a stale checkpoint pointer fails the check safely.
static s_hash_table *g_actor_firing_position_hash;
struct test_hash_owner : c_allocation_base {
    int releases = 0;
    void *allocate(unsigned int, const char *) override { return nullptr; }
    void deallocate(void *table) override {
        if (table == g_actor_firing_position_hash) {
            ++releases;
            g_actor_firing_position_hash = nullptr;
        }
    }
};
static test_hash_owner g_actor_firing_position_hash_allocator;
static unsigned long firing_position_ref_hash_function(void *) { return 0; }
static unsigned char firing_position_ref_hash_compare(void *a, void *b) { return a == b; }
#include "ai_ownership.inl"

static bool test_ai_checkpoint()
{
    test_hash_owner previous;
    s_hash_table table = {};
    g_actor_firing_position_hash = &table;
    table.allocation = &previous;
    ai_initialize_for_saved_game(0x404);
    ai_initialize_for_saved_game(0);
    bool rebound = table.allocation == &g_actor_firing_position_hash_allocator &&
        table.hash_function == firing_position_ref_hash_function && table.compare_function == firing_position_ref_hash_compare;
    ai_dispose();
    ai_dispose();
    bool ok = rebound && !g_actor_firing_position_hash && previous.releases == 0 &&
        g_actor_firing_position_hash_allocator.releases == 1;
    printf("AI checkpoint owner and repeated shutdown: %s\n", ok ? "passed" : "FAILED");
    return ok;
}

#include "memory/checkpoint_array_owners.h"
s_checkpoint_array_owners g_checkpoint_array_owners;
#define csstrnzcpy(dest, src, bytes) strncpy(dest, src, bytes)
#include "array_ownership.inl"
#undef csstrnzcpy

struct array_owner : c_allocation_base {
    void *expected = nullptr;
    int releases = 0;
    void *allocate(unsigned int, const char *) override { return nullptr; }
    void deallocate(void *data) override { releases += data == expected ? 1 : -1; }
};

static bool test_checkpoint_arrays()
{
    static s_data_array storage[513];
    static array_owner owners[512];
    array_owner previous;
    auto &saved = g_checkpoint_array_owners;
    auto *arrays = storage + 1;
    saved.reset((char *)arrays);
    CHECK(!saved.contains(storage));
    CHECK(!saved.contains((s_data_array *)((size_t)arrays + k_game_state_file_size - sizeof(s_data_array) + 1)));
    for (unsigned i = 0; i < 512; ++i) {
        owners[i].expected = &arrays[i];
        data_initialize_disconnected(&arrays[i], "slot", 1, 4, 0, &owners[i], (char *)&arrays[i + 1]);
    }
    CHECK(saved.count == 512);
    for (int pass = 0; pass < 2; ++pass) {
        // Simulate a restore from another build, including a null saved owner.
        for (unsigned i = 0; i < 512; ++i)
            arrays[i].allocation = (i & 1) ? nullptr : &previous;
        saved.restore();
        for (unsigned i = 0; i < 512; ++i)
            CHECK(arrays[i].allocation == &owners[i] && arrays[i].signature == 0x64407440);
    }
    for (unsigned i = 0; i < 512; ++i) {
        data_dispose(&arrays[i]);
        CHECK(owners[i].releases == 1);
    }
    saved.restore();
    CHECK(!saved.count && !previous.releases && !arrays[0].allocation);
    data_initialize_disconnected(arrays, "old", 1, 4, 0, &previous, (char *)(arrays + 1));
    data_initialize_disconnected(arrays, "new", 1, 4, 0, &owners[0], (char *)(arrays + 1));
    arrays[0].allocation = &previous;
    saved.restore();
    CHECK(saved.count == 1 && arrays[0].allocation == &owners[0]);
    saved.reset(nullptr);
    CHECK(!saved.count && !saved.contains(arrays));
    printf("Checkpoint array owners: repeated load, release and slot reuse passed\n");
    return true;
}

int main()
{
    bool slots = test_cache_slots();
    bool fonts = test_font_pixels();
    bool ai = test_ai_checkpoint();
    bool arrays = test_checkpoint_arrays();
    return slots && fonts && ai && arrays ? 0 : 1;
}
