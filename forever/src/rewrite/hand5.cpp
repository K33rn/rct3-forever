// More game functions written by hand, one at a time (each from what it does: see its comment). Tests in
// tools/equiv/tests/hand5.inc. Where the game keeps an exception frame only to clean up after a C++ exception (a
// constructor that throws, say), the rewrite leaves it out, as the other rewrites of such functions do.
#include "wave.h"

// a virtual function: slot `offset` (in bytes) of the object's table
template <class F> static F h5_slot(const void *object, uint32_t offset) { return *(F *)(*(const uint8_t *const *)object + offset); }
static void h5_free_aligned(void *p) { ((void(__cdecl *)(void *))0xbce010)(p); }
static void h5_free(void *p) { ((void(__cdecl *)(void *))0xbce000)(p); }
// A shared text {uses, ..., +0xC its block} losing a use: freed (block, then itself) when that was the last.
static void h5_text_release(int32_t *text) {
    --text[0];
    if (!text[0] && text) {
        h5_free_aligned(*(void **)(text + 3));
        h5_free(text);
    }
}

// ---- TextRef::Assign(other) (0xBD14E0): makes a text reference refer to what another one does -----------------------------
// A reference {table, entry | flags (+4), +8, +0xC a listener, ..., +0x18 its shared text}. The old entry (+4 without its low
// two bits), if any, lets go of the listener (its slot 2); unless they share it, the old text loses a use and the other's gains
// one; +4 and +8 are copied and the new entry, if any, takes the listener (slot 1). Gives this.
static volatile long g_textref_assigns;
static uint8_t *__thiscall textref_assign(uint8_t *self, const uint8_t *other) {
    g_textref_assigns++;
    if (void *const entry = (void *)(*(uint32_t *)(self + 4) & ~3u)) h5_slot<void(__thiscall *)(void *, void *)>(entry, 8)(entry, self + 0xc);
    int32_t **const text = (int32_t **)(self + 0x18);
    int32_t *const theirs = *(int32_t *const *)(other + 0x18);
    if (theirs != *text) {
        h5_text_release(*text);
        *text = *(int32_t *const *)(other + 0x18);
        ++**text;
    }
    *(uint32_t *)(self + 4) = *(const uint32_t *)(other + 4);
    *(uint32_t *)(self + 8) = *(const uint32_t *)(other + 8);
    if (void *const entry = (void *)(*(uint32_t *)(self + 4) & ~3u)) h5_slot<void(__thiscall *)(void *, void *)>(entry, 4)(entry, self + 0xc);
    return self;
}
static const uint8_t textref_assign_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x04, 0x83, 0xe1, 0xfc, 0x74, 0x09, 0x8b};
REWRITE("TextRef::Assign", 0xbd14e0, textref_assign_original, &textref_assign, &g_textref_assigns);

// ---- TextRef::~TextRef (0xBD1880): the table 0xFA14D0 back, the entry (if any) lets go of the listener (slot 2), the text --
// loses a use; then the base class's table (0xF2EA14).
static volatile long g_textref_dtors;
static void __thiscall textref_dtor(uint8_t *self) {
    g_textref_dtors++;
    *(uint32_t *)self = 0xfa14d0;
    if (void *const entry = (void *)(*(uint32_t *)(self + 4) & ~3u)) h5_slot<void(__thiscall *)(void *, void *)>(entry, 8)(entry, self + 0xc);
    h5_text_release(*(int32_t **)(self + 0x18));
    *(uint32_t *)self = 0xf2ea14;
}
static const uint8_t textref_dtor_original[] = {0x6a, 0xff, 0x68, 0x73, 0xd8, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("TextRef::~TextRef", 0xbd1880, textref_dtor_original, &textref_dtor, &g_textref_dtors);

// ---- SharedText::Copy1106DC4 (0x458150): this holds the shared text kept in 0x1106DC4, its use count raised; gives this ----
static volatile long g_shared_copies;
static int32_t **__thiscall sharedtext_copy_1106dc4(int32_t **self) {
    g_shared_copies++;
    int32_t *const text = *(int32_t **)0x1106dc4;
    *self = text;
    ++*text;
    return self;
}
static const uint8_t sharedtext_copy_1106dc4_original[] = {0x51, 0x8b, 0xc1, 0x8b, 0x0d, 0xc4, 0x6d, 0x10, 0x01, 0x89, 0x08, 0x8b};
REWRITE("SharedText::Copy1106DC4", 0x458150, sharedtext_copy_1106dc4_original, &sharedtext_copy_1106dc4, &g_shared_copies);

// ---- WideString::Copy(source) (0x41C740): this holds a new wide string made from the source's C text (+8), or the shared ----
// empty one (WideString::Empty 0xBD0490, given 1) when there is none. The new one is 16 bytes (0xBCDFC0) made by
// WideString::Create (0xBCF850); out of memory leaves null. Gives this.
static volatile long g_wide_copies;
static void **__thiscall widestring_copy(void **self, const uint8_t *source) {
    g_wide_copies++;
    const char *const text = *(const char *const *)(source + 8);
    void *made;
    if (text) {
        void *const block = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10);
        made = block ? ((void *(__thiscall *)(void *, const char *))0xbcf850)(block, text) : nullptr;
    } else {
        made = ((void *(__fastcall *)(uint32_t))0xbd0490)(1);
    }
    *self = made;
    return self;
}
static const uint8_t widestring_copy_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xcb, 0x65, 0xe0};
REWRITE("WideString::Copy", 0x41c740, widestring_copy_original, &widestring_copy, &g_wide_copies);

// ---- The game's lazily made singletons: Terrain::Get (0x40A090), PathManager::Get (0x40A010), GameTime::Get (0x444090) ------
// Each object is allocated (0xBCDFC0) and constructed with (0, 0, 0); the terrain's and the clock's constructors keep the
// object in the global themselves, the path manager's is kept by Get (null when out of memory). The object is then activated
// (ManagedObject::Activate 0x800860) unless bit 0 of its flags (+0x2C) says it already is. The terrain also gets its size,
// 90 x 90 (0x8D41B0). The terrain and the path manager are only made when the global is empty; the clock is made every time
// Get is asked (as in the game). Each gives the global.
static volatile long g_singletons;
static uint8_t *activate_global(uint8_t *const *global) {
    uint8_t *object = *global;
    if (!(*(uint32_t *)(object + 0x2c) & 1)) {
        ((void(__thiscall *)(void *))0x800860)(object);
        object = *global;
    }
    return object;
}
static uint8_t *__cdecl terrain_get() {
    g_singletons++;
    uint8_t **const global = (uint8_t **)0x1311650;
    if (*global) return *global;
    if (void *const block = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x98))
        ((void(__thiscall *)(void *, uint32_t, uint32_t, uint32_t))0x8d63a0)(block, 0, 0, 0);
    uint8_t *const terrain = activate_global(global);
    ((void(__thiscall *)(void *, uint32_t, uint32_t))0x8d41b0)(terrain, 0x5a, 0x5a);
    return *global;
}
static uint8_t *__cdecl pathmanager_get() {
    g_singletons++;
    uint8_t **const global = (uint8_t **)0x130625c;
    if (*global) return *global;
    void *const block = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0xd0);
    *global = block ? ((uint8_t * (__thiscall *)(void *, uint32_t, uint32_t, uint32_t))0x7232c0)(block, 0, 0, 0) : nullptr;
    return activate_global(global);
}
static uint8_t *__cdecl gametime_get() {
    g_singletons++;
    if (void *const block = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x60))
        ((void(__thiscall *)(void *, uint32_t, uint32_t, uint32_t))0x442230)(block, 0, 0, 0);
    return activate_global((uint8_t **)0x1106c54);
}
static const uint8_t terrain_get_original[] = {0x6a, 0xff, 0x68, 0xfb, 0x51, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
static const uint8_t pathmanager_get_original[] = {0x6a, 0xff, 0x68, 0xdb, 0x51, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
static const uint8_t gametime_get_original[] = {0x6a, 0xff, 0x68, 0x3b, 0x9a, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("Terrain::Get", 0x40a090, terrain_get_original, &terrain_get, &g_singletons);
REWRITE("PathManager::Get", 0x40a010, pathmanager_get_original, &pathmanager_get, &g_singletons);
REWRITE("GameTime::Get", 0x444090, gametime_get_original, &gametime_get, &g_singletons);

// ---- Callback::~Callback (0xBE47B0): deletes what it holds at +4 (its deleting destructor with 1), then 0xBCDDF0 on ---------
// 0x10F2CE0, whose answer is given back.
static volatile long g_callback_dtors;
static uint32_t __thiscall callback_dtor(uint8_t *self) {
    g_callback_dtors++;
    if (void *const held = *(void **)(self + 4)) h5_slot<void(__thiscall *)(void *, uint32_t)>(held, 0)(held, 1);
    return ((uint32_t(__thiscall *)(void *))0xbcddf0)((void *)0x10f2ce0);
}
static const uint8_t callback_dtor_original[] = {0x6a, 0xff, 0x68, 0xd8, 0xe0, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("Callback::~Callback", 0xbe47b0, callback_dtor_original, &callback_dtor, &g_callback_dtors);

// ---- IdSet::IdSet (0x48A400): its first value cleared, its slot pool (+4) set up for 256 slots growing by 128; gives it ------
static volatile long g_idset_ctors;
static uint32_t *__thiscall idset_ctor(uint32_t *self) {
    g_idset_ctors++;
    self[0] = 0;
    ((void(__thiscall *)(void *, uint32_t, uint32_t))0xcded30)(self + 1, 0x100, 0x80);
    return self;
}
static const uint8_t idset_ctor_original[] = {0x56, 0x8b, 0xf1, 0x68, 0x80, 0x00, 0x00, 0x00, 0x68, 0x00, 0x01, 0x00};
REWRITE("IdSet::IdSet", 0x48a400, idset_ctor_original, &idset_ctor, &g_idset_ctors);

// ---- SetTableAndCall402970 (0x402970): the table 0xF264B0, then 0xBD36C0 on the object (its answer given back) -------------
static volatile long g_table_402970;
static uint64_t __thiscall settable_402970(uint32_t *self) {
    g_table_402970++;
    self[0] = 0xf264b0;
    return ((uint64_t(__thiscall *)(void *))0xbd36c0)(self);
}
static const uint8_t settable_402970_original[] = {0xc7, 0x01, 0xb0, 0x64, 0xf2, 0x00, 0xe9, 0x45, 0x0d, 0x7d, 0x00};
REWRITE("SetTableAndCall402970", 0x402970, settable_402970_original, &settable_402970, &g_table_402970);

// ---- SlotPool::Init(n, step) (0xCDED30): a pool of n slots {slots, n, free list, its capacity, free count, step, lowest, -----
// highest}: the slots (n x 4 bytes, aligned 0xBCDFD0) all cleared, the free list (room for the larger of n and step) holding
// every slot, the highest first (n - 1, ..., 0); lowest and highest used 0. Gives the pool.
static volatile long g_slot_pool_inits;
static uint32_t *__thiscall slotpool_init(uint32_t *self, int32_t n, int32_t step) {
    g_slot_pool_inits++;
    void *(__cdecl *const alloc_aligned)(uint32_t) = (void *(__cdecl *)(uint32_t))0xbcdfd0;
    self[1] = (uint32_t)n;
    self[0] = (uint32_t)(uintptr_t)alloc_aligned((uint32_t)n * 4);
    const int32_t room = n > step ? n : step;
    self[3] = (uint32_t)room;
    self[2] = (uint32_t)(uintptr_t)alloc_aligned((uint32_t)room * 4);
    self[4] = (uint32_t)n, self[5] = (uint32_t)step, self[6] = 0, self[7] = 0;
    for (int32_t i = 0; i < n; i++) {
        ((uint32_t *)(uintptr_t)self[0])[i] = 0;
        ((int32_t *)(uintptr_t)self[2])[i] = n - 1 - i;
    }
    return self;
}
static const uint8_t slotpool_init_original[] = {0x6a, 0xff, 0x68, 0x38, 0x6f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("SlotPool::Init", 0xcded30, slotpool_init_original, &slotpool_init, &g_slot_pool_inits);

// ---- SlotPool::Remove(n) (0xCDEDE0): empties slot n and puts it on the free list ------------------------------------------
// The free list grows (Array4::SetCapacity 0x417C20, to its count plus the step) when full. When n was the lowest used slot
// (+0x18) the lowest becomes the next used one after it (0 when none); when n + 1 was the highest (+0x1C) it becomes one past
// the used slot before n (0 when none). Gives what the game's search leaves: n + 1 when n + 1 wasn't the highest, else one past
// the slot found, or the last place looked at (-1, or n - 1 when that is negative already).
static volatile long g_slot_pool_removes;
static int32_t __thiscall slotpool_remove(int32_t *self, int32_t n) {
    g_slot_pool_removes++;
    int32_t *const slots = (int32_t *)(uintptr_t)self[0];
    slots[n] = 0;
    if (self[4] >= self[3]) ((void(__thiscall *)(void *, int32_t))0x417c20)(self + 2, self[5] + self[4]);
    ((int32_t *)(uintptr_t)self[2])[self[4]++] = n;
    if (n == self[6]) {
        self[6] = 0;
        for (int32_t i = n + 1; i < self[1]; i++)
            if (((int32_t *)(uintptr_t)self[0])[i]) {
                self[6] = i;
                break;
            }
    }
    if (n + 1 != self[7]) return n + 1;
    self[7] = 0;
    int32_t i = n - 1;
    for (; i >= 0; i--)
        if (((int32_t *)(uintptr_t)self[0])[i]) return self[7] = i + 1;
    return i < n - 1 ? -1 : n - 1;
}
static const uint8_t slotpool_remove_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0xc7, 0x04};
REWRITE("SlotPool::Remove", 0xcdede0, slotpool_remove_original, &slotpool_remove, &g_slot_pool_removes);

// ---- Window::SetFlagsDC(mask, values) (0x6A9E50): the flag bits (+0xDC) chosen by the mask take the values given -----------
// When bit 0 is among them, the window's text (+0xEC) and its two colours (+0xE4, +0xE8) follow it: set, the text reference
// at 0x12FF5E4 (TextRef::Assign 0xBD14E0) and the colour at 0x1301E2C; clear, 0x13037D8 and 0x1302BD8. Gives the colour, or
// the new flags when bit 0 wasn't asked about.
static volatile long g_flags_dc;
static uint32_t __thiscall window_setflagsdc(uint8_t *self, uint32_t mask, uint32_t values) {
    g_flags_dc++;
    uint32_t &flags = *(uint32_t *)(self + 0xdc);
    flags = (flags & ~mask) | (mask & values);
    if (!(mask & 1)) return flags;
    const bool on = flags & 1;
    ((void(__thiscall *)(void *, uintptr_t))0xbd14e0)(self + 0xec, on ? 0x12ff5e4 : 0x13037d8);
    const uint32_t colour = *(const uint32_t *)(on ? 0x1301e2c : 0x1302bd8);
    *(uint32_t *)(self + 0xe4) = colour;
    *(uint32_t *)(self + 0xe8) = colour;
    return colour;
}
static const uint8_t window_setflagsdc_original[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x10, 0x8b, 0x96};
REWRITE("Window::SetFlagsDC", 0x6a9e50, window_setflagsdc_original, &window_setflagsdc, &g_flags_dc);

// ---- Window::ForEachChild(request) (0x6AE7C0): hands a request to every child window ---------------------------------------
// The children's list (nodes {next, previous, child} from the one at +0x24, up to a node whose next is null) is walked with
// a cursor node of its own, put in before the first node and moved past each node in turn, so a child may leave the list while
// it is being told. Each node's child, if any, has the request's slot 0 called with the value at +0x1C of its +0x1C object.
// Taking the cursor out checks the list as the game does (a broken one stops at a breakpoint). Gives the node before the
// cursor at the end.
static volatile long g_each_child;
struct ListLink {
    ListLink *next, *prev;
    void *child;
};
static ListLink *__thiscall window_foreachchild(uint8_t *self, void *request) {
    g_each_child++;
    ListLink *const first = *(ListLink **)(self + 0x24);
    ListLink cursor;
    cursor.child = nullptr;   // (another walk of the list meanwhile, begun by a child told, skips it)
    cursor.prev = first->prev;
    first->prev->next = &cursor;
    cursor.next = first;
    first->prev = &cursor;
    auto unlink = [&cursor]() {
        ListLink *const after = cursor.next, *const before = cursor.prev;
        if (!before || after->prev != &cursor || before->next != &cursor) {
            __builtin_debugtrap();
            __builtin_unreachable();
        }
        after->prev = before;
        before->next = cursor.next;
    };
    while (cursor.next->next) {
        ListLink *const node = cursor.next;
        unlink();
        cursor.next = nullptr, cursor.prev = nullptr;
        cursor.next = node->next;   // past the node
        node->next->prev = &cursor;
        cursor.prev = node;
        node->next = &cursor;
        if (uint8_t *const child = (uint8_t *)node->child) {
            const uint32_t value = *(const uint32_t *)(*(const uint8_t *const *)(child + 0x1c) + 0x1c);
            h5_slot<void(__thiscall *)(void *, uint32_t)>(request, 0)(request, value);
        }
    }
    unlink();
    return cursor.prev;
}
static const uint8_t window_foreachchild_original[] = {0x83, 0xec, 0x0c, 0x8b, 0x41, 0x24, 0x56, 0x33, 0xf6, 0x89, 0x74, 0x24};
REWRITE("Window::ForEachChild", 0x6ae7c0, window_foreachchild_original, &window_foreachchild, &g_each_child);

// ---- String::String(text, borrow) (0xBEC4B0): a String {text, hash, owns} from C text --------------------------------------
// With no text it is the shared empty one (0x13D0F60), hash 0, not owned. Otherwise the text is copied into an aligned block of
// its own (0xBCDFD0; owned) or, when borrow is set, referred to. The hash is the sum over the characters (signed bytes, a-z
// taken as upper case) of (character - 0x1A) x ((place + 1) mod 6), in 32-bit arithmetic. Gives the String.
static volatile long g_string_ctors;
static uint8_t *__thiscall string_ctor(uint8_t *self, const char *text, uint32_t borrow) {
    g_string_ctors++;
    *(uint32_t *)self = 0x13d0f60;
    *(uint32_t *)(self + 4) = 0;
    self[8] = 0;
    if (!text) return self;
    int32_t length = 0;
    while (text[length]) length++;
    if (!borrow) {
        char *const copy = ((char *(__cdecl *)(uint32_t))0xbcdfd0)((uint32_t)length + 1);
        *(char **)self = copy;
        for (int32_t i = 0; i <= length; i++) copy[i] = text[i];
        self[8] = 1;
    } else {
        *(const char **)self = text;
    }
    uint32_t hash = 0;
    for (int32_t i = 0; i < length; i++) {
        int8_t c = (*(const int8_t *const *)self)[i];
        if (c >= 'a' && c <= 'z') c = (int8_t)(c - 0x20);
        hash += (uint32_t)((int32_t)c - 0x1a) * (uint32_t)((i + 1) % 6);
    }
    *(uint32_t *)(self + 4) = hash;
    return self;
}
static const uint8_t string_ctor_original[] = {0x55, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x85, 0xff, 0x8b, 0xe9, 0xc7, 0x45};
REWRITE("String::String", 0xbec4b0, string_ctor_original, &string_ctor, &g_string_ctors);

// ---- NameTable::Set(name) (0xBECC10): makes sure the table (+0x14 entries, +0x18 count) has an entry for the name's number --
// (+0xC). A table too small grows: to the larger of number + 4 and 3/2 of its count (an aligned block 0xBCDFD0, the old
// entries copied, the old block freed with 0xBCE010, the new ones cleared), or, when it has no block yet, to number + 4. An
// empty entry gets a new 20-byte name object (0xBCDFC0, built from the name by 0xBEC570, its +0xC and +0x10 copied from the
// name), or null when out of memory.
static volatile long g_name_sets;
static void __thiscall nametable_set(uint8_t *self, const uint8_t *name) {
    g_name_sets++;
    void *(__cdecl *const alloc_aligned)(uint32_t) = (void *(__cdecl *)(uint32_t))0xbcdfd0;
    const int32_t number = *(const int32_t *)(name + 0xc);
    uint32_t *&entries = *(uint32_t **)(self + 0x14);
    int32_t &count = *(int32_t *)(self + 0x18);
    if (number >= count) {
        if (entries) {
            const int32_t grown = (int32_t)((uint32_t)count * 3) / 2, size = number + 4 < grown ? grown : number + 4;
            uint32_t *const bigger = (uint32_t *)alloc_aligned((uint32_t)size * 4);
            for (int32_t i = 0; i < count; i++) bigger[i] = entries[i];
            h5_free_aligned(entries);
            entries = bigger;
            for (int32_t i = count; i < size; i++) entries[i] = 0;
            count = size;
        } else {
            count = number + 4;
            entries = (uint32_t *)alloc_aligned((uint32_t)count * 4);
            for (int32_t i = 0; i < count; i++) entries[i] = 0;
        }
    }
    if (entries[number]) return;
    uint8_t *made = (uint8_t *)((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x14);
    if (made) {
        ((void(__thiscall *)(void *, const void *))0xbec570)(made, name);
        *(uint32_t *)(made + 0xc) = *(const uint32_t *)(name + 0xc);
        *(uint32_t *)(made + 0x10) = *(const uint32_t *)(name + 0x10);
    }
    entries[number] = (uint32_t)(uintptr_t)made;
}
static const uint8_t nametable_set_original[] = {0x6a, 0xff, 0x68, 0x3b, 0xe6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("NameTable::Set", 0xbecc10, nametable_set_original, &nametable_set, &g_name_sets);

// ---- Section::Enter (0x46FC00): enters a section: the current section (0x12F0058) becomes its parent (+0x350) -------------
// Flag 1 of +0x354 is set. With a parent the section joins the front of the parent's list of children (the head the parent
// keeps at +0x348); without one, flag 2 too, and it joins the list of top sections, whose holder (0x12F005C: 24 bytes from
// 0xBCDFC0, {head, 0, 0, an empty end node at +0xC, 0, itself}) is made the first time (its head kept at +0x10). The link is
// at +0x358.
static volatile long g_section_enters;
static void __thiscall section_enter(uint8_t *self) {
    g_section_enters++;
    uint8_t *const parent = *(uint8_t **)0x12f0058;
    *(uint8_t **)(self + 0x350) = parent;
    uint32_t &flags = *(uint32_t *)(self + 0x354);
    flags |= 1;
    uint8_t **head;
    if (parent) {
        head = *(uint8_t ***)(parent + 0x348);
    } else {
        flags |= 2;
        uint32_t *holder = *(uint32_t **)0x12f005c;
        if (!holder) {
            holder = (uint32_t *)((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x18);
            if (holder) {
                holder[2] = 0, holder[5] = 0, holder[1] = 0;
                holder[0] = (uint32_t)(uintptr_t)(holder + 3);
                holder[4] = (uint32_t)(uintptr_t)holder;
                holder[3] = 0;
            }
            *(uint32_t **)0x12f005c = holder;
        }
        head = (uint8_t **)(uintptr_t)holder[4];
    }
    uint8_t **const link = (uint8_t **)(self + 0x358);
    link[0] = head[0];
    ((uint8_t **)head[0])[1] = (uint8_t *)link;
    link[1] = (uint8_t *)head;
    head[0] = (uint8_t *)link;
}
static const uint8_t section_enter_original[] = {0xa1, 0x58, 0x00, 0x2f, 0x01, 0x56, 0x8b, 0xf1, 0x89, 0x86, 0x50, 0x03};
REWRITE("Section::Enter", 0x46fc00, section_enter_original, &section_enter, &g_section_enters);

// ---- RenderStats::AddBatch(batch, detail) (0xCD63A0): adds a draw call to the render statistics -----------------------------
// Its primitives (by the type at +6: 3, a list, gives the count +8 / 3; 4 and 5, strips and fans, the count - 2; others 0) go
// into the total (+0) and the calls (+4) go up by one; the smallest (+0x10) and largest (+0x14) batch follow. With detail (a
// byte): the batch's vertex buffer (slot 4 with 0), if any, adds (end +0x10 - start +0xC) x its stride (+0xC) to the bytes
// (+8); its index buffer (slot 5), if any, adds the count x 2.
static volatile long g_render_batches;
static void __thiscall renderstats_addbatch(int32_t *self, uint8_t *batch, uint32_t detail) {
    g_render_batches++;
    const uint32_t type = *(const uint16_t *)(batch + 6);
    const int32_t count = *(const int32_t *)(batch + 8);
    int32_t primitives = 0;
    if (type == 3) primitives = count / 3;
    else if (type == 4 || type == 5) primitives = (int32_t)((uint32_t)count - 2);
    // (sums in 32-bit unsigned arithmetic, wrapping as the processor's do)
    self[0] = (int32_t)((uint32_t)self[0] + (uint32_t)primitives);
    self[1] = (int32_t)((uint32_t)self[1] + 1);
    if (self[4] > primitives) self[4] = primitives;
    if (self[5] < primitives) self[5] = primitives;
    if (!(uint8_t)detail) return;
    if (const uint8_t *const vertices = h5_slot<const uint8_t *(__thiscall *)(void *, uint32_t)>(batch, 0x10)(batch, 0))
        self[2] = (int32_t)((uint32_t)self[2] + (*(const uint32_t *)(batch + 0x10) - *(const uint32_t *)(batch + 0xc)) * *(const uint32_t *)(vertices + 0xc));
    if (h5_slot<void *(__thiscall *)(void *)>(batch, 0x14)(batch)) self[2] = (int32_t)((uint32_t)self[2] + *(const uint32_t *)(batch + 8) * 2);
}
static const uint8_t renderstats_addbatch_original[] = {0x83, 0xec, 0x08, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x14, 0x8b, 0xf1, 0x0f};
REWRITE("RenderStats::AddBatch", 0xcd63a0, renderstats_addbatch_original, &renderstats_addbatch, &g_render_batches);

// ======== batch 5 ========

// ---- Array4::SetCapacity(n) (0x423DE0): resizes an array of 4-byte items {block, count} to n ------------------------------
// Nothing when it already has n. Otherwise a new aligned block (0xBCDFD0; none for 0) gets the first min(n, count) items, the
// old block is freed (0xBCE010) and the array keeps the new one and n. Gives n.
static volatile long g_array4_capacities;
static int32_t __thiscall array4_setcapacity(uint32_t *self, int32_t n) {
    g_array4_capacities++;
    if (n == (int32_t)self[1]) return n;
    uint32_t *block = nullptr;
    if (n) {
        block = ((uint32_t * (__cdecl *)(uint32_t))0xbcdfd0)((uint32_t)n * 4);
        const int32_t count = (int32_t)self[1], keep = n > count ? count : n;
        for (int32_t i = 0; i < keep; i++) block[i] = ((const uint32_t *)(uintptr_t)self[0])[i];
    }
    if (self[0]) {
        h5_free_aligned((void *)(uintptr_t)self[0]);
        self[0] = 0;
    }
    self[0] = (uint32_t)(uintptr_t)block;
    self[1] = (uint32_t)n;
    return n;
}
static const uint8_t array4_setcapacity_original[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("Array4::SetCapacity", 0x423de0, array4_setcapacity_original, &array4_setcapacity, &g_array4_capacities);

// ---- ManagedObject::ManagedObject(owner, id low, id high) (0x800A80): constructor (tables 0xF75314, 0xF75310) ---------------
// Its list holder at +8 starts empty ({an end node at +0x14, 0, 0, ..., itself at +0x18}). The 64-bit id (+0x20, +0x24) is
// the one given, or, for 0, the next from the counter at 0x10F06C8 (which goes up); the counter is kept above any id given.
// Flags (+0x2C) 0, +0x38 = itself. The owner (or, for none, the object at 0x130ABEC, which is then marked ready at +4) is set
// up first (its slot 1) unless ready already. Then its handle (Handle::For 0x805700) at +0x28, and its link (+0x30) joins the
// front of the list of all managed objects (the head 0x10F06E0 points to). Gives the object.
static volatile long g_managed_ctors;
static uint8_t *__thiscall managedobject_ctor(uint8_t *self, uint8_t *owner, uint32_t low, uint32_t high) {
    g_managed_ctors++;
    uint32_t *const s = (uint32_t *)self;
    s[1] = 0xf75140;
    s[0x10 / 4] = 0, s[0x1c / 4] = 0, s[0xc / 4] = 0;
    s[8 / 4] = (uint32_t)(uintptr_t)(self + 0x14);
    s[0x18 / 4] = (uint32_t)(uintptr_t)(self + 8);
    s[0x14 / 4] = 0;
    s[0] = 0xf75314, s[1] = 0xf75310;
    uint64_t &counter = *(uint64_t *)0x10f06c8;
    uint64_t id = (uint64_t)high << 32 | low;
    if (!id) id = counter++;
    s[0x24 / 4] = (uint32_t)(id >> 32);
    s[0x20 / 4] = (uint32_t)id;
    s[0x2c / 4] = 0;
    s[0x38 / 4] = (uint32_t)(uintptr_t)self;
    const bool shared = !owner;
    if (shared) owner = *(uint8_t **)0x130abec;
    if (!owner[4]) h5_slot<void(__thiscall *)(void *)>(owner, 4)(owner);
    if (shared) (*(uint8_t **)0x130abec)[4] = 1;
    if ((int64_t)id >= (int64_t)counter) counter = id + 1;
    s[0x28 / 4] = (uint32_t)(uintptr_t)((void *(__thiscall *)(void *))0x805700)(self);
    uint8_t **const head = *(uint8_t ***)0x10f06e0;
    uint8_t **const link = (uint8_t **)(self + 0x30);
    link[0] = head[0];
    ((uint8_t **)head[0])[1] = (uint8_t *)link;
    link[1] = (uint8_t *)head;
    head[0] = (uint8_t *)link;
    return self;
}
static const uint8_t managedobject_ctor_original[] = {0x6a, 0xff, 0x68, 0x73, 0xbd, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("ManagedObject::ManagedObject", 0x800a80, managedobject_ctor_original, &managedobject_ctor, &g_managed_ctors);

// ---- WideString::FromCAndWide(out, text, wide) (0x403CE0; out in ecx, text in edx): a new wide string of the C ----
// text followed by the wide string (*wide, {uses, length +4, ..., +0xC characters}). Made 16 bytes (0xBCDFC0) by 0xBCF940 with
// room for both and a 0; the C text's bytes widened (to its end), then the wide characters (up to its length or a 0), each part
// ended with a 0, the length the sum of the two. Kept in *out, which is given back.
static volatile long g_wide_joins;
static void **__fastcall widestring_fromcandwide(void **out, const char *text, uint8_t *const *wide) {
    g_wide_joins++;
    uint32_t length = 0;
    while (text[length]) length++;
    uint8_t *made = nullptr;
    if (void *const block = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10))
        made = ((uint8_t * (__thiscall *)(void *, uint32_t))0xbcf940)(block, *(const uint32_t *)(*wide + 4) + length + 1);
    uint16_t *const chars = *(uint16_t **)(made + 0xc);
    uint32_t i = 0;
    for (; i < length && text[i]; i++) chars[i] = (uint8_t)text[i];
    chars[i] = 0;
    const uint32_t more = *(const uint32_t *)(*wide + 4);
    const uint16_t *const from = *(const uint16_t *const *)(*wide + 0xc);
    uint16_t *const to = *(uint16_t **)(made + 0xc) + length;
    uint32_t j = 0;
    for (; j < more && from[j]; j++) to[j] = from[j];
    to[j] = 0;
    *(uint32_t *)(made + 4) = *(const uint32_t *)(*wide + 4) + length;
    *out = made;
    return out;
}
static const uint8_t widestring_fromcandwide_original[] = {0x6a, 0xff, 0x68, 0x8b, 0x4a, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("WideString::FromCAndWide", 0x403ce0, widestring_fromcandwide_original, &widestring_fromcandwide, &g_wide_joins);
