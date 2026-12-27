// Many kinds again: names said and found, watchers and windows ended, sounds begun, tables of what is told, axes of a stick, tiles and fences found, things put in order.
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "sound_begun.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzw;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void linked_after(Node *head, Node *node) {
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}
void unlinked(Node *node) {   // (as unlink, but one that is in no list is left as it is)
    if (!node || !node->prev || !node->next || node->next->prev != node || node->prev->next != node) return;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node->prev = nullptr;
}
void freed_at(void *self, uint32_t at_offset) {   // (when there is one)
    void *&room = in<void *>(self, at_offset);
    if (!room) return;
    freed(room);
    room = nullptr;
}
void *kept_one(uint32_t global, uint32_t maker) {   // the only one of a kind, asked for when there is none yet
    void *const its = at<void *>(global);
    return its ? its : called<void *>(maker);
}
void *watched_world() { return kept_one(0x13429a8, 0xa63450); }
Block text_at(uint32_t kept_at) { return wide_or_none(at<const uint16_t *>(kept_at)); }

// ---- 0x9843e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall dependency_missed(uint8_t *self) {   // said by the name of the research
    g_repeats_zzzzzw++;
    enum : uint32_t { NAME = 0x74, BOX = 0x78, HOW = 3 };
    char room[0x3f4];
    print(room, "Missing dependency for ResearchCatergory '%s'", letters_of(in<Block>(self, NAME)));
    const Text all(wide_text(room));
    ((void(__fastcall *)(void *, const Block *, uint32_t))0xc211c0)(in<void *>(self, BOX), &all.block, HOW);
}

// ---- 0xb47770 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_given(uint8_t *self, uint8_t is_new) {   // all that are held made whole, and a first one again
    g_repeats_zzzzzw++;
    enum : uint32_t { LAST = 0x78, ALL = 0x7c, IS_OPEN = 0xad, IS_HELD = 0xae, KIND = 0x13d0058, IS_WHOLE = 0x70, SIZE = 0x1c };
    self[IS_HELD] = self[IS_OPEN] = 0;
    for (int32_t i = 0; i <= in<int32_t>(self, LAST); i++) other<KIND>(in<uint8_t *>(self, ALL), i * SIZE)[IS_WHOLE] = 1;
    in<int32_t>(self, LAST) = -1;
    void *const made = is_new ? made_new(0xd8, 0xb7cd30, 0u, 0u, 0u) : of<void *>(0xb7d640, nullptr);
    if (!tell<uint8_t>(0xb47380, self, made)) deleted(made);
}

// ---- 0x7afc90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall watch_begun(uint8_t *self, void *thing, uint8_t is_second) {   // it is what the world is looked at with from here on
    g_repeats_zzzzzw++;
    enum : uint32_t { TOLD = 4, SECOND = 0xc, WHAT = 0x40, EYE = 0x60, EYE_BEFORE = 0x210, TIME = 0x214, WORLD_TOLD = 0x40, WORLD_EYE = 0x48, WORLD_OWN_EYE = 0x200, BEGUN = 0x14, ONLY = 0x1306ca4 };
    if (!thing) return;
    kept_anew(self + WHAT, 0xf26b34, thing, 0x410100);
    if (!is_second) {
        uint8_t *const world = (uint8_t *)watched_world();
        uint8_t *const eye = in<uint8_t *>(world, WORLD_EYE);
        in<uint8_t *>(self, EYE_BEFORE) = eye ? eye : world + WORLD_OWN_EYE;
    }
    ask(self + SECOND, BEGUN);
    in<uint8_t *>(watched_world(), WORLD_EYE) = self + EYE;
    if (!is_second) in(self, TIME) = 0;
    uint32_t event[6];
    of(0xcdb780, event);
    tell(0xcdb7b0, event, 0u, 0u);
    ask(self + TOLD, 0, event);
    ask((uint8_t *)watched_world() + WORLD_TOLD, 0, event);
    at<uint8_t *>(ONLY) = self;
}

// ---- 0xb21280 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall state_named(uint8_t *self, Block *to) {
    g_repeats_zzzzzw++;
    enum Name : uint8_t { FIRST, SECOND, THIRD, FOURTH, FIFTH, NAMELESS };
    static const Name NAMED[] = {FIRST, SECOND, THIRD, FIRST, FOURTH, FOURTH, FOURTH, FOURTH, FOURTH, NAMELESS, FOURTH, FOURTH, SECOND, FIRST, FIRST, FIRST, FIFTH};
    static const uint32_t TEXTS[] = {0x12faa38, 0x130585c, 0x12ff368, 0x130221c, 0x1300494};
    enum : uint32_t { STATE = 0x78 };
    const uint32_t state = in(self, STATE);
    const Name name = state < sizeof NAMED ? NAMED[state] : NAMELESS;
    *to = name == NAMELESS ? wide_text("") : text_at(TEXTS[name]);
    return to;
}

// ---- 0x7bc370 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall particles_file_found(uint8_t *self, const char *path) {   // (named without what kind of file it is)
    g_repeats_zzzzzw++;
    enum : uint32_t { TABLE = 4, KIND_LENGTH = 4, LONGEST = 0x1000 };
    static const char KIND[] = "prt";
    const int32_t length = (int32_t)strlen(path);
    if (length <= (int32_t)KIND_LENGTH || length >= (int32_t)LONGEST) return;
    for (uint32_t i = 0; i < 3; i++)
        if (((int32_t(__cdecl *)(int32_t))0xdde005)(path[length - 3 + i]) != KIND[i]) return;
    char name[LONGEST];
    memcpy(name, path, length - KIND_LENGTH);
    name[length - KIND_LENGTH] = 0;
    uint32_t found[7];
    tell(0x7bc4d0, found, name, in(self, TABLE), 1u);
    if (tell<uint8_t>(0xbd1420, found, 0u)) {
        void *const its = (void *)(uintptr_t)found[2];
        if (!in(its, 4)) of(0xbbe6d0, its);
    }
    of(0xbd1880, found);
}

// ---- 0x8211f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall place_taken(uint8_t *self, int32_t row, int32_t which, void *thing, float after, uint8_t is_sure) {   // unless it is another's
    g_repeats_zzzzzw++;
    enum : uint32_t { ROWS = 0x64, KEEPER = 0x133a380 };
    struct Place { int32_t light; float after; uint8_t reference[0x1c]; uint32_t is_taken; };
    struct Row { uint32_t unknown; Place *all; uint32_t unknown8; };
    static_assert(sizeof(Place) == 0x28 && offsetof(Place, is_taken) == 0x24);
    const auto place = [=]() -> Place & { return in<Row *>(self, ROWS)[row].all[which]; };
    if (!tell<uint8_t>(0x81faf0, self, row, which)) return 0;
    if (!is_sure && place().is_taken) return 0;
    if (place().light != -1) {
        tell(0x94eeb0, at<void *>(KEEPER), place().light, 0u);
        place().light = -1;
    }
    place().is_taken = 1;
    place().after = -after;
    kept_anew(place().reference, 0xf76334, thing, 0x81f530);
    return 1;
}

// ---- 0x8f86f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall wind_heard(uint8_t is_on) {   // one of three, for as long as it blows
    g_repeats_zzzzzw++;
    enum : uint32_t { IS_HEARD = 0x10f0b20, ITS = 0x1339f58 };
    static const uint32_t DESIGNS[] = {0x1339f84, 0x1339fa0, 0x1339f64};
    if (!at<uint8_t>(IS_HEARD)) return;
    if (!is_on) {
        deleted(at<void *>(ITS));
        at(ITS) = 0;
        return;
    }
    if (at(ITS)) return;
    const int32_t chance = called<int32_t>(0xddedd7) % 3;
    uint8_t *const sound = (uint8_t *)made_new(SOUND_SIZE, 0x47cee0, 0u, 1u, at(DESIGNS[chance > 0 ? chance : 0]), 0u);
    at<uint8_t *>(ITS) = sound;
    sound_loud(sound, 0.2f);
    sound_begun(sound);
}

// ---- 0xa91880 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall group_of(uint8_t *self) {   // the one of its number, made in its place among them when there is none
    g_repeats_zzzzzw++;
    enum : uint32_t { IS_ALONE = 0x120, NUMBER = 0x118, OWN_NUMBER = 0x288, GROUPS = 0x13cdf80, GROUPS_MANY = 0x13cdf84, SIZE = 0x64 };
    if (in(self, IS_ALONE)) return nullptr;
    const int32_t own = in<int32_t>(self, OWN_NUMBER);
    struct Group { uint32_t table, unknown4; int32_t number; uint32_t unknownC, unknown10, unknown14, unknown18[8], unknown38, unknown3C, unknown40[8], unknown60; } key;
    static_assert(sizeof(Group) == SIZE && offsetof(Group, unknown38) == 0x38 && offsetof(Group, unknown60) == 0x60);
    key.table = 0xf918f4, key.unknown4 = 0, key.number = own == -1 ? in<int32_t>(self, NUMBER) : own;
    key.unknown10 = key.unknown14 = key.unknown38 = key.unknown3C = key.unknown60 = 0;
    const Group *const looked_for = &key;
    const auto all = [] { return at<void **>(GROUPS); };
    int32_t where;
    uint8_t unused;
    void *its;
    if (((uint8_t(__fastcall *)(const Group *const *, void **, int32_t, int32_t *, uint8_t *))0xa90980)(&looked_for, all(), at<int32_t>(GROUPS_MANY), &where, &unused)) its = all()[where];
    else {
        its = made_new(SIZE, 0xa915f0, self);
        tell(0xa90840, (void *)GROUPS, at(GROUPS_MANY) + 1);
        for (int32_t i = at<int32_t>(GROUPS_MANY) - 1; i > where; i--) all()[i] = all()[i - 1];
        all()[where] = its;
    }
    of(0xa90a30, &key);
    return its;
}

// ---- 0x7c7280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall splash_told(uint8_t *self) {   // when it falls into a pool, or on what is no path
    g_repeats_zzzzzw++;
    enum : uint32_t { STATE = 0x120, PLACE = 0x80, KIND_OF = 0x30, IS_POOL = 3, SQUARES = 0x54, WIDE = 0x64, HIGH = 0x68, GROUPS = 0x6c, TOLD = 0x13ceee8 };
    struct Group { int32_t which; uint32_t unknown[5]; };
    const uint32_t state = self[STATE];
    if (state == 5 || state == 8 || state == 9 || state == 12) return;
    float where[4];
    memcpy(where, self + PLACE, 12);
    void *const under = tell<void *>(0x71b370, called<void *>(0x40a010), where, 0u);
    if (under && ask(under, KIND_OF) != IS_POOL) return;
    const float x = in<float>(self, PLACE), z = in<float>(self, PLACE + 8);
    void *const land = called<void *>(0x40a090);
    made_known(land);
    uint8_t across, along;
    tell(0x8bcc90, in<void *>(land, SQUARES), x, z, &across, &along);
    void *const groups = called<void *>(0x491140);
    const int32_t wide = in<int32_t>(groups, WIDE);
    if (across >= wide || along >= in<int32_t>(groups, HIGH) || in<const Group *>(groups, GROUPS)[wide * along + across].which < 0) return;
    struct { uint32_t table; uint32_t unknown[0x40]; uint32_t none; uint8_t *whose; } event;
    static_assert(offsetof(decltype(event), none) == 0x104);
    memcpy(where, self + PLACE, 12);
    event.table = 0xf71cbc, event.none = 0, event.whose = self;
    void *const told = at<void *>(TOLD);
    const float far_off = ((float(__fastcall *)(uint32_t))0xcdf060)(3);
    tell(0xb75820, told, where, far_off, &event);
}

// ---- 0x9a4f50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall research_window_ended(uint8_t *self) {
    g_repeats_zzzzzw++;
    enum : uint32_t { HEARS = 0xd4, FIRST = 0xe4, ALL = 0xe8, MANY = 0xec, SHOWN = 0xf0, BUILT = 0xf4, SECOND = 0xf8, THIRD = 0x104, SHOWN_OF = 4, ITS_NUMBER = 0x194, IS_TOLD = 0x215 };
    static const uint32_t TABLES[][2] = {{0, 0xf81508}, {4, 0xf814f4}, {HEARS, 0xf814e0}};
    tables_set(self, TABLES);
    if (called<uint8_t *>(0x98e940)[IS_TOLD]) of(0x9890c0, in<void *>(self, BUILT));
    if (void *const built = in<void *>(self, BUILT)) {
        tell(0x991190, built, 0u);
        void *const shown = in<void *>(self, SHOWN);
        in(self, BUILT) = 0;
        tell(0x9a43b0, self, shown ? in<int32_t>(in<void *>(shown, SHOWN_OF), ITS_NUMBER) : -1);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) deleted(in<void **>(self, ALL)[i]);
    deleted(in<void *>(self, FIRST));
    deleted(in<void *>(self, THIRD));
    deleted(in<void *>(self, SECOND));
    freed_at(self, ALL);
    of(0x6835a0, self + HEARS);
    of(0x6b0ea0, self);
}

// ---- 0x6b3570 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall deed_of_one_key(uint8_t *self, uint32_t looks, uint32_t which, uint8_t *maker, uint8_t *keeper, const uint32_t *keys) {   // done by keys, in no window
    g_repeats_zzzzzw++;
    enum : uint32_t { HEARS = 4, KEYS = 0x24, IS_ON = 0x64, LOOKS = 0x68, WHICH = 0x6c, WAS_ON = 0x70, NAME = 0x74, OF = 0x94, LINK = 0x98, DEEDS = 0x1305d5c, DEEDS_LIST = 0x34, MAKER = 0x1305d6c, KIND = 0x1305d04 };
    in(self, 0) = 0xf2694c;
    tell(0x6af6c0, self + HEARS, self);
    of(0xbd2740, self + KEYS);
    static const uint32_t TABLES[][2] = {{0, 0xf60cd0}, {HEARS, 0xf60ca4}, {KEYS, 0xf60ca0}};
    tables_set(self, TABLES);
    in(self, LOOKS) = looks, in(self, WHICH) = which;
    tell(0x6af710, self + NAME, keeper, self + HEARS);
    in(self, OF) = 0;
    Node *const link = (Node *)(self + LINK);
    link->value = self;
    ::made_known(maker, MAKER, KIND, HEARS);
    tell(0xbd34e0, self + KEYS, keys);
    tell(0xbd3750, self + KEYS, in(keeper, OF) >> 2 & 0xffffff01);
    self[WAS_ON] = self[IS_ON];
    linked_after(in<Node *>(at<void *>(DEEDS), DEEDS_LIST), link);
    return self;
}

// ---- 0xb91550 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__stdcall next_named_as(void *thing, uint32_t which, uint8_t *after) {   // from the first there is when there is none before
    g_repeats_zzzzzw++;
    enum : uint32_t { LINK = 0x170 };
    const auto next_of = [](const uint8_t *one) -> uint8_t * {
        const Node *const link = in<const Node *>((void *)one, LINK);
        return link->next ? (uint8_t *)link->value : nullptr;
    };
    uint8_t *its = after ? next_of(after) : tell<uint8_t *>(0xb9f8a0, called<void *>(0x491140), which);
    for (; its; its = next_of(its)) {
        Text name, its_name;
        const Block *const looked_for = tell<const Block *>(0xb0abc0, thing, &name.block);
        if (!tell(0xbce970, tell<Block *>(0xb870a0, its, &its_name.block), looked_for)) return its;
    }
    return nullptr;
}

// ---- 0xc01720 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall stick_begun(uint8_t *self, uint32_t input, uint32_t which) {   // how far each of its axes goes
    g_repeats_zzzzzw++;
    enum : uint32_t { DEVICE = 0xc, HOW_MANY = 0x38, SET = 0x18, RANGE = 4, BY_PLACE = 1 };
    tell(0xc01600, self, input, which, (uint32_t)HOW_MANY);
    in(self, 0) = 0xfa5e3c;
    struct { uint32_t size, head_size, what, how; int32_t least, most; } range = {0x18, 0x10, 0, BY_PLACE, -1000, 1000};
    static const uint8_t TURNS[] = {0xc, 0x10, 0x14, 0, 4, 8}, SLIDES[] = {0x18, 0x1c};
    const auto set = [&](uint32_t what) {
        range.what = what;
        com(in<void *>(self, DEVICE), SET, (uint32_t)RANGE, &range);
    };
    for (const uint32_t what : TURNS) set(what);
    range.least = 0;
    for (const uint32_t what : SLIDES) set(what);
    return self;
}

// ---- 0x9bce00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_shown(uint8_t *self) {   // (made when there is none)
    g_repeats_zzzzzw++;
    enum : uint32_t { REFERENCE = 0x128, HANDLE = 0x12c, OBJECT = 0xc, ITS = 0x13c, IS_LIT = 0x148 };
    if (!in(in<void *>(self, HANDLE), OBJECT)) {
        void *const made = made_new(0xf0, 0x9d50c0, 0u, 0u, 0u);
        in<void *>(self, ITS) = made;
        if (self[IS_LIT]) tell(0x9d4e40, made, 1u);
        uint32_t to_it[5];
        in_place::reference_to(to_it, in<void *>(self, ITS));
        refers_as(self + REFERENCE, (uint8_t *)to_it);
        of(0x40f730, to_it);
    }
    made_known(in<void *>(self, ITS));
}

// ---- 0x57feb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall rides_window_ended(uint8_t *self) {
    g_repeats_zzzzzw++;
    enum : uint32_t { HEARS = 0xd4, ROWS = 0xf8, ROWS_MANY = 0xfc, SECOND = 0x104 };
    static const uint32_t TABLES[][2] = {{0, 0xf3c068}, {4, 0xf3c054}, {HEARS, 0xf3c028}};
    static const uint16_t WINDOWS[] = {0x10c, 0x114, 0x118, 0x11c};
    struct Row { void *shown; uint32_t unknown; void *name; };
    tables_set(self, TABLES);
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) {
        const auto row = [=]() -> Row & { return in<Row *>(self, ROWS)[i]; };
        deleted(row().shown);
        row().shown = nullptr;
        if (void *const name = row().name) {
            of(0x6af760, name);
            destroyed(name);
        }
        row().name = nullptr;
    }
    for (const uint32_t one : WINDOWS) deleted(in<void *>(self, one));
    freed_at(self, SECOND);
    freed_at(self, ROWS);
    of(0x6b0150, self + HEARS);
    of(0x6b0ea0, self);
}

// ---- 0x7e91e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall shop_begun(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {
    g_repeats_zzzzzw++;
    enum : uint32_t { MAKER = 0x130a888, KIND = 0x130a878, LINK = 0x500, SHOWS = 0x200, ALL = 0x10f0620, END = 0x10f0630, NUMBER = 0x130a870 };
    tell(0x7eac20, self, maker ? maker : at<uint8_t *>(MAKER), a, b);
    static const uint32_t TABLES[][2] = {{0, 0xf735a8}, {4, 0xf735a0}, {0x40, 0xf73584}, {0x48, 0xf73564}, {0x400, 0xf73550}, {0x404, 0xf7354c}};
    tables_set(self, TABLES);
    Node *const link = (Node *)(self + LINK);
    link->value = self;
    uint8_t *const told = maker ? maker : at<uint8_t *>(MAKER);
    if (!told[4]) {
        uint32_t kind[5];
        tell(0xbecc10, told, tell(0xbeca40, kind, (uint32_t)KIND, 0u));
        tell(0xbec5e0, kind);
        ask(told, 4);
    }
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    if (!at<const Node *>(ALL)->next) at(NUMBER) = 0;   // (the first of them)
    in(self, SHOWS) = 0x130255c;
    linked_after(at<Node *>(END), link);
    return self;
}

// ---- 0x639d70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall choices_named(uint8_t *self) {   // five of them, then shown anew
    g_repeats_zzzzzw++;
    enum : uint32_t { LIST = 0x1c, ITS = 0x104, NAMES = 0x1c8, CHOICES = 0xf488b0, CHOICE_SIZE = 0x8c, MANY = 5, WINDOW = 0xf4, CHANGED = 0xe4 };
    uint8_t *const list = in<uint8_t *>(self, LIST) + ITS;
    for (uint32_t i = 0; i < MANY; i++) {
        const GameTextRef found(at<const char *>(CHOICES + i * CHOICE_SIZE));
        const Text name(words_of(found));
        text_shared(in<Block *>(list, NAMES)[i], name.block);
        of(0x6a0560, list);
    }
    ask(self - WINDOW, CHANGED);
}

// ---- 0x707530 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenario_named(uint8_t *self) {   // as one that has no name yet
    g_repeats_zzzzzw++;
    enum : uint32_t { NAME = 0x1dc, DESCRIPTION = 0x1e0 };
    const auto named = [self](uint32_t at_offset, const char *name) {
        const GameTextRef found(name);
        let_go(in<Block>(self, at_offset));
        in<Block>(self, at_offset) = words_of(found);
    };
    named(NAME, "Scenario_DefaultName");
    named(DESCRIPTION, "Scenario_DefaultDescription");
}

// ---- 0xc365a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall loader_begun(uint8_t *self) {   // with nothing to load yet
    g_repeats_zzzzzw++;
    enum : uint32_t { NAMES = 0xc, FIRST_MAP = 0x1c, SECOND_MAP = 0x28, HASHED = 0xcad790, ROOM = 0x80, READER = 0x98, WRITER = 0x9c, TIME = 0xa8 };
    static const uint8_t LISTS[] = {0x34, 0x4c, 0x64, 0x7c};
    in(self, 0) = 0xfb0a3c, in(self, 4) = 0;
    self[8] = self[9] = self[0xa] = 0;
    tell(0xbe86f0, self + NAMES, (uint32_t)ROOM);
    tell(0xbe79b0, self + FIRST_MAP, (uint32_t)HASHED, self + NAMES);
    tell(0xbe79b0, self + SECOND_MAP, (uint32_t)HASHED, 0u);
    for (const uint32_t one : LISTS) {
        Node *const head = (Node *)(self + one), *const end = head + 1;
        *head = {end, nullptr, nullptr};
        *end = {nullptr, head, nullptr};
    }
    in(self, 0x94) = 0;
    void *const reader = memory(0x14);
    if (reader) {
        of(0xc31000, reader);
        in(reader, 0) = 0xfa59e8;
    }
    in<void *>(self, READER) = reader;
    void *const room = memory(0x34);
    in<void *>(self, WRITER) = room ? of<void *>(0xc312c0, room) : nullptr;
    in(self, 0xa0) = in(self, 0xa4) = 0;
    in(self, 0xac) = ~0u;
    in<float>(self, TIME) = -1;
    in(self, 0xb0) = ~0u, in(self, 0xb4) = 0;
    return self;
}

// ---- 0xcba4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__stdcall constants_bound(void *to, const uint8_t *design, const uint8_t *shader) {   // each of a shader's constants by its place in the design's
    g_repeats_zzzzzw++;
    enum : uint32_t { NAMES = 0xc, NAMES_MANY = 0x14, ALL = 0xc, KIND = 'c', FEW = 8 };
    struct Constant { uint32_t name; uint8_t kind, unknown5[3]; uint16_t at, unknownA, many, unknownE; };
    struct Bound { uint16_t which, from, at, many; };
    struct { uint32_t many, room, unknown; Bound *all; } bound;
    static_assert(sizeof(Constant) == 0x10 && sizeof(Bound) == 8);
    if (!design) {
        of(0xc46720, to);
        return to;
    }
    bound.many = 0, bound.room = FEW, bound.unknown = 0;
    bound.all = (Bound *)room_for_many(FEW * sizeof(Bound));
    for (uint32_t i = 0; i < in((void *)shader, 0); i++) {
        const auto constant = [=]() -> const Constant & { return in<const Constant *>((void *)shader, ALL)[i]; };
        const Constant &its = constant();
        if (its.kind != KIND) continue;
        for (uint32_t k = 0; k < in((void *)design, NAMES_MANY); k++) {
            if (tell(0xbcf040, in<uint32_t *>((void *)design, NAMES) + k, &its)) continue;
            const Bound one = {(uint16_t)k, 0, constant().at, constant().many};
            tell(0xcb29a0, &bound, bound.many + 1);
            bound.all[bound.many++] = one;
            break;
        }
    }
    of(0xcb2a00, &bound);
    tell(0xc480f0, to, &bound);
    freed(bound.all);
    return to;
}

// ---- 0x994ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pair_kept(uint8_t *self, int32_t first, int32_t second) {   // in order, and only once
    g_repeats_zzzzzw++;
    struct Pair { int32_t first, second; };
    struct Pairs { Pair *all; int32_t many, room; } &pairs = in<Pairs>(self, 0x1f4);
    enum : int32_t { MORE = 0x20 };
    int32_t low = 0, high = pairs.many - 1;
    while (low <= high) {
        const int32_t middle = low + (high - low) / 2;
        const Pair &its = pairs.all[middle];
        if (its.first == first && its.second == second) return;
        if (first > its.first || (first == its.first && second > its.second)) low = middle + 1;
        else high = middle - 1;
    }
    if (pairs.many < pairs.room) {
        for (int32_t i = pairs.many; i > low; i--) pairs.all[i] = pairs.all[i - 1];
        pairs.all[low] = {first, second};
        pairs.many++;
        return;
    }
    Pair *const before = pairs.all;
    const int32_t room = pairs.many + MORE;
    pairs.all = (Pair *)room_for_many(room * sizeof(Pair));
    for (int32_t i = 0; i < low; i++) pairs.all[i] = before[i];
    pairs.all[low] = {first, second};
    for (int32_t i = low; i < pairs.many; i++) pairs.all[i + 1] = before[i];
    freed(before);
    pairs.room = room;
    pairs.many++;
}

// ---- 0x6950b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall square_kept(uint32_t look, uint32_t of_what, const uint32_t *how, const uint32_t *colour, uint32_t extra) {   // to be drawn, the last of them all
    g_repeats_zzzzzw++;
    struct Square { uint32_t unknown[4], flags; uint16_t number, next; uint32_t place, unknown1C[4], colours[4], of_what; };   // (those that are free are chained by their numbers)
    enum : uint32_t { FREE = 0x10eedb4, FIRST = 0x10eedcc, LAST = 0x10eedce, SQUARES = 0x12f84cc, SQUARES_MANY = 0x12f84d0, KEPT = 0x12f8614, USUAL = 0x10eedbc, MORE = 0x100, WHITE = 0xffffffff };
    enum : uint16_t { NONE = 0xffff };
    static_assert(sizeof(Square) == 0x40 && offsetof(Square, colours) == 0x2c);
    const auto square = [](uint32_t which) -> Square & { return at<Square *>(SQUARES)[which]; };
    uint16_t which = at<uint16_t>(FREE);
    if (which == NONE) {   // more of them
        const uint32_t before = at(SQUARES_MANY), after = before + MORE;
        tell(0x6930b0, (void *)SQUARES, after);
        for (uint32_t i = before; i < after; i++) square(i).number = (uint16_t)i, square(i).next = (uint16_t)(i + 1);
        square(after - 1).next = NONE;
        which = (uint16_t)before;
    }
    Square &its = square(which);
    const uint16_t next = its.next;
    at<uint16_t>(FREE) = next;
    if (!tell<uint8_t>(0x691d80, (void *)KEPT, look, how ? how : (const uint32_t *)USUAL, extra, &its, its.unknown1C, its.colours, &its.place)) {
        its.next = next;
        at<uint16_t>(FREE) = its.number;
        return;
    }
    its.flags = (its.flags & 0xffffff01) | 1;
    if (colour)
        for (uint32_t &one : its.colours) one = *colour;
    else if (!extra)
        for (uint32_t &one : its.colours) one = WHITE;
    its.of_what = of_what;
    if (at<uint16_t>(FIRST) == NONE) at<uint16_t>(FIRST) = its.number;
    else square(at<uint16_t>(LAST)).next = its.number;
    at<uint16_t>(LAST) = its.number;
    its.next = NONE;
}

// ---- 0x5bdc00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall signs_shown(uint8_t *self, void *to) {   // those beside a piece, as its design has them
    g_repeats_zzzzzw++;
    enum : uint32_t { TRACK = 0x40, DESIGN = 0x94, RIDE = 0x24, FLAGS = 0x18, HAS_MORE = 0x400000, VERSION = 0xe4, SIGNS_MANY = 0xf4, SIGNS = 0xf8, IS_SHOWN = 0x600, SIZE = 0x44 };
    struct Sign { uint32_t along, across; int32_t turned; uint32_t flags; };
    uint8_t *const track = self + TRACK;
    const auto design = [track] { return ask<uint8_t *>(track, DESIGN); };
    const auto has_signs = [](void *its) { return (in(its, FLAGS) & HAS_MORE) && in<int32_t>(its, VERSION) >= 2; };
    if (!design()) return;
    uint8_t *const first = design();
    if (!has_signs(first) || in<int32_t>(first, SIGNS_MANY) <= 0) return;
    for (int32_t i = 0;; i++) {
        uint8_t *const its = design();
        if (i >= (has_signs(its) ? in<int32_t>(its, SIGNS_MANY) : 0)) break;
        const Sign &sign = in<const Sign *>(design(), SIGNS)[i];
        if (!(sign.flags & IS_SHOWN)) continue;
        struct { uint32_t place[4]; int32_t turned; uint32_t unknown; } where;
        of(0x843900, &where);
        tell(0x846ff0, track, &where, sign.along, sign.across);
        where.turned += sign.turned;
        const uint32_t flags = sign.flags;
        const uint32_t look = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(flags & 0xf, of(0x59a2d0, ask<void *>(track, RIDE)));
        tell(0x80b670, to, made_new(SIZE, 0x80b940, &where, look, 0u, 0u, -1, &sign));
    }
}

// ---- 0x7fd9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__cdecl attribute_fields() {   // what an attribute is read by
    g_repeats_zzzzzw++;
    struct Field { const char *name, *type; uint32_t size, at, table; };
    static const Field FIELDS[] = {{"OVERLAYFILENAME", "string", 0, 0x10, 0xf29780}, {"SYMBOLNAME", "string", 0, 0x14, 0xf29780}, {"ATTRTYPE", "int32", 4, 0x18, 0xf28d2c}};
    void *const all = memory(0x20);
    if (all) {
        of(0x808700, all);
        in(all, 0x18) = 0xf30a0c, in(all, 0x1c) = 0x7fd960;
    }
    for (const Field &one : FIELDS) {
        void *const field = made_new(0x2c, 0x8088c0, one.name, one.type, one.size, one.at);
        if (field) in(field, 0) = one.table;
        tell(0x8087e0, all, field);
    }
    return all;
}

// ---- 0xca2cf0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall film_loaded(uint8_t *self) {   // as far as it can be now
    g_repeats_zzzzzw++;
    enum State : uint32_t { NEW, OPENED, MADE_ANEW, LOADING };
    enum : uint32_t { FROM = 4, HOW = 8, FILE = 0xc, IS_DONE = 0x10, STATE = 0x14, ITS = 0x18, FILE_BUSY = 0x14, FILE_SIZE = 0x44, FILE_FILM = 0xf0, SMALLEST = 0x12 };
    enum : uint32_t { SIZE = 0x48, FILM_FILE = 0x20, STREAM = 0x3c, PLACES = 0x40, PLACES_MANY = 0x44, STREAM_MANY = 8, STREAM_PLACES = 0x40, ENDED = 0x14 };
    const auto its = [self] { return in<uint8_t *>(self, ITS); };
    const auto stream = [its] { return in<void *>(its(), STREAM); };
    while (!self[IS_DONE]) {
        const uint32_t state = in(self, STATE);
        if (state > LOADING) return;
        if (state == NEW) {
            of(0xc50250, in<void *>(self, FILE));
            in(self, STATE) = OPENED;
        }
        if (state <= OPENED) {
            of(0xc55040, in<void *>(self, FILE));
            void *const file = in<void *>(self, FILE);
            if (in(file, FILE_BUSY)) return;
            const uint32_t size = in(file, FILE_SIZE);
            if (size == ~0u || size < SMALLEST) {
                self[IS_DONE] = 1;
                return;
            }
        }
        if (state <= MADE_ANEW) {
            void *const made = made_new(SIZE, 0xca29c0, in(self, FROM), self + HOW);
            in<void *>(self, ITS) = made;
            tell(0xcb7880, in<void *>(made, STREAM), in<void *>(self, FILE));
            in(self, STATE) = LOADING;
        }
        if (!of<uint8_t>(0xcb7d30, stream())) continue;
        if (of<uint8_t>(0xcb7970, stream())) {
            in(its(), PLACES_MANY) = in(stream(), STREAM_MANY) + 1;
            void *const places = room_for_many(in(its(), PLACES_MANY) * 8);
            in<void *>(its(), PLACES) = places;
            ((void(__fastcall *)(void *, void *))0xcb81b0)(in<void *>(stream(), STREAM_PLACES), in<void *>(its(), PLACES));
            in<void *>(its(), FILM_FILE) = in<void *>(self, FILE);
            in<void *>(in<void *>(self, FILE), FILE_FILM) = its();
            in(self, FILE) = 0;
        } else {
            if (its()) ask(its(), ENDED, 1u);
            in(self, ITS) = 0;
        }
        self[IS_DONE] = 1;
    }
}

// ---- 0xbecd70 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t *__thiscall kind_numbered(uint32_t *self, const char *name, uint32_t of_what) {   // each name once, by one number
    g_repeats_zzzzzw++;
    enum : uint32_t { MANY = 0x13d23bc, NUMBERS_BY_NAME = 0x13d23c0, NAMES = 0x13d23c8, NUMBERS = 0x13d0f68, NUMBER = 3 };
    enum : int32_t { MOST = 300 };
    tell(0xbec4b0, self, name, of_what);
    if (!name) return self;
    if (at<int32_t>(MANY) >= MOST)
        ((void(__cdecl *)(const char *, int32_t, int32_t))0xc34850)("There are more than %i interfaces (%i, in fact): the ClassInfo interface arrays should become cleverer.", MOST, at<int32_t>(MANY) + 1);
    if (!at(MANY)) {
        at<void *>(NUMBERS_BY_NAME) = made_new(0xc, 0xbe79b0, 0xbec670u, 0u);
        for (int32_t i = 0; i < MOST; i++) at<int32_t>(NUMBERS + i * 4) = i;
    }
    if (const uint32_t *const known = tell<const uint32_t *>(0xbe82b0, at<void *>(NUMBERS_BY_NAME), self)) {
        self[NUMBER] = *known;
        return self;
    }
    self[NUMBER] = at(MANY);
    void *const kept_name = made_new(0xc, 0xbec570, self);
    const uint32_t many = at(MANY);
    at<void *>(NAMES + many * 4) = kept_name;
    tell(0xbe8230, at<void *>(NUMBERS_BY_NAME), kept_name, (void *)(uintptr_t)(NUMBERS + many * 4));
    at(MANY)++;
    return self;
}

// ---- 0x950b00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lights_ended(uint8_t *self) {
    g_repeats_zzzzzw++;
    enum : uint32_t { GROUPS = 0x150, LIGHTS_MANY = 0x1fc, LIGHTS = 0x200, GLOWS_MANY = 0x204, GLOWS = 0x208, SHOWS = 0x1f8, LET_GO = 0x4c };
    static const uint16_t ROOMS[] = {0x1b4, 0x1b8, 0x1a4, 0x1a8};
    in(self, 0) = 0xf7e438;
    for (int32_t i = 0; i < in<int32_t>(self, LIGHTS_MANY); i++) tell(0x94eeb0, self, in<const uint32_t *>(self, LIGHTS)[i], 1u);
    freed(in<void *>(self, LIGHTS));
    for (int32_t i = 0; i < in<int32_t>(self, GLOWS_MANY); i++) {
        const int32_t glow = in<const int32_t *>(self, GLOWS)[i];
        if (glow != -1) tell(0x94ef60, self, glow);
    }
    freed(in<void *>(self, GLOWS));
    if (void *const shows = in<void *>(self, SHOWS)) ask(shows, LET_GO);
    for (const uint32_t one : ROOMS)
        if (void *const room = in<void *>(self, one)) freed(room);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + GROUPS, 0x1c, 3, 0x94e060);
    of(0xcd2b50, self);
}

// ---- 0x72b1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall fence_beside(uint8_t *self, uint32_t side) {   // one that it goes on in, of those on the square beside
    g_repeats_zzzzzw++;
    enum : uint32_t { ACROSS = 0x88, ALONG = 0x89, WIDE = 0x54, SQUARES = 0x58, KIND = 0x8b, IS_FENCE = 2, PART = 0x13063a0, REFERENCE = 0xcc, HANDLE = 0xd8, IS_ALONE = 0x1306444, LINK = 0xe8, OBJECT = 0xc };
    uint8_t *const paths = called<uint8_t *>(0x40a010);
    uint8_t across = self[ACROSS], along = self[ALONG];
    if (!tell<uint8_t>(0x71bf70, paths, &across, &along, side)) return nullptr;
    void *const square = in<void **>(paths, SQUARES)[paths[WIDE] * along + across];
    if (!square) return nullptr;
    void *const *all;
    const int32_t many = tell<int32_t>(0x72f060, square, &all);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const one = (uint8_t *)all[i];
        if (one[KIND] != IS_FENCE) continue;
        uint8_t *const fence = part_in(one, PART);
        if (part_of(&in(fence, HANDLE), IS_ALONE)) continue;
        const uint32_t *const its = in<const uint32_t *>(fence, HANDLE), *const own = in<const uint32_t *>(self, HANDLE);
        if (own[0] == its[0] && own[1] == its[1]) continue;
        if (its[OBJECT / 4]) {   // (it has one before it and one after it)
            const Node *const next = in<const Node *>(fence, LINK), *const before = in<const Node *>(fence, LINK + 4);
            if (next->next && before->prev) continue;
        }
        if (tell<uint8_t>(0x7230b0, paths, self, fence)) return fence;
    }
    return nullptr;
}

// ---- 0x406d70 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall picture_opened(uint8_t *self, const void *path) {   // whether it could be
    g_repeats_zzzzzw++;
    enum : uint32_t { ITS = 0x110, SCALE = 0x18, SIZE = 0x34, WIDE = 0x10, HIGH = 0x14, FLAGS = 0x18, IS_BAD = 1 << 2 };
    void *made = nullptr;
    if (void *const room = memory(SIZE)) {
        Text full;
        Block *const name = ((Block *(__fastcall *)(Block *, const void *))0x404ba0)(&full.block, path);
        made = tell<void *>(0x46b750, room, letters_of(*name), 0u);
    }
    in<void *>(self, ITS) = made;
    void *const its = in<void *>(self, ITS);
    if (!(in(its, FLAGS) & IS_BAD) && in(its, WIDE) && in(its, HIGH)) in<float>(self, SCALE) = 1;
    else {
        deleted(its);
        in(self, ITS) = 0;
    }
    return in(self, ITS) != 0;
}

// ---- 0x924f60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall waterfall_kept(uint8_t *self, uint32_t why, uint32_t) {   // said when it is on land that is not the park's
    g_repeats_zzzzzw++;
    enum : uint32_t { BOX = 0x150, OVER = 0x11c, IS_OPEN = 0x28, LONG = 0x20, LONG_ONE = 39543434, NOT_OWNED = 1 };
    void *const box = in<void *>(self, BOX);
    if (in(box, IS_OPEN)) return;
    in(box, LONG) = LONG_ONE;
    if (why != NOT_OWNED) return;
    const Block start = wide_text(""), title = wide_text("");
    const GameTextRef found("Waterfall_DeletionFailure_LandNotOwned");
    box_asks(in<void *>(self, BOX), words_of(found), title, self + OVER, ONE_BUTTON, start);
}

// ---- 0x89fda0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scene_ended(uint8_t *self) {
    g_repeats_zzzzzw++;
    enum : uint32_t { SLOTS = 0x10, DRAWN = 0x390, DRAWN_MANY = 0x394, LAST = 0x3d0, LAYERS = 0x3d4, LAYERS_MANY = 0x3d8 };
    struct Layer { uint32_t unknown[6]; void *its; uint32_t unknown1C; };
    static const uint16_t ROOMS[] = {DRAWN, 0x3b0, 0x3b4, 0x3bc, 0x3c4};
    const auto ended = [](uint32_t ender, void *thing) {
        if (!thing) return;
        of(ender, thing);
        destroyed(thing);
    };
    in(self, 0) = 0xf7a254;
    for (int32_t i = 0; i < in<int32_t>(self, DRAWN_MANY); i++) ended(0x89ca70, in<void **>(self, DRAWN)[i]);
    for (const uint32_t one : ROOMS) freed(in<void *>(self, one));
    for (int32_t i = 0; i < in<int32_t>(self, LAYERS_MANY); i++) ended(0xcc2090, in<Layer *>(self, LAYERS)[i].its);
    freed(in<void *>(self, LAYERS));
    ended(0x87a7d0, in<void *>(self, LAST));
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + SLOTS, 0x1c, 0x20, 0x88f7d0);
    of(0x946f80, self);
}

// ---- 0xcb6270 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mesh_sized(uint8_t *self, uint32_t corners, uint32_t shapes, uint32_t numbers, uint32_t shorts) {   // room for as many of each
    g_repeats_zzzzzw++;
    enum : uint32_t { CORNERS = 0x80, SHAPES = 0x88, NUMBERS = 0x90, SHORTS = 0xa8 };   // (how many, then where they are)
    const auto array = [](uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) -> void * {
        if (!many) return nullptr;
        uint32_t *const room = (uint32_t *)room_for_many(many * size + 4);
        if (!room) return nullptr;
        *room = many;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, size, many, maker, ender);
        return room + 1;
    };
    of(0xcb61e0, self);
    in(self, CORNERS) = corners, in(self, SHAPES) = shapes, in(self, NUMBERS) = numbers;
    in<void *>(self, CORNERS + 4) = array(corners, 0x10, 0xcb5760, 0xcb58e0);
    in<void *>(self, SHAPES + 4) = array(shapes, 4, 0xcb5750, 0xcb5900);
    in<void *>(self, NUMBERS + 4) = numbers ? room_for_many(numbers * 4) : nullptr;
    in<void *>(self, SHORTS) = shorts ? room_for_many(shorts * 2) : nullptr;
}

// ---- 0x753ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall flat_things_ended(uint8_t *self) {   // each drawn where it was a last time
    g_repeats_zzzzzw++;
    enum : uint32_t { PLACE = 0x60, LINK = 0x70, DESIGN = 0x90, THINGS = 0x94, FIRST = 0x98, NUMBERS = 0x9c, SECOND = 0xa0, PIECES_MANY = 0x24, PIECES = 0x28, SCENE = 0x12f018c, DRAWER_OF = 0xbc, KEEPER = 0x130bbf8, USUAL = 0x1310e60, WAYS = 0x10 };
    struct Piece { uint32_t unknown; void *look; uint32_t mesh; };
    in(self, 0) = 0xf6c0d8;
    const int32_t many = in<int32_t>(in<void *>(self, DESIGN), PIECES_MANY);
    void *const drawer = in<void *>(at<void *>(SCENE), DRAWER_OF), *const keeper = at<void *>(KEEPER);
    for (int32_t i = 0; i < many; i++) {
        const Piece &piece = *in<const Piece *const *>(in<void *>(self, DESIGN), PIECES)[i];
        uint32_t where[3];
        memcpy(where, self + PLACE, sizeof where);
        void *const look = piece.look ? piece.look : at<void *>(USUAL);
        const uint32_t ways = in(look, WAYS);   // (it may move along some only)
        for (uint32_t k = 0; k < 3; k++)
            if (!(ways >> k & 1)) where[k] = 0;
        tell(0x89c9d0, drawer, look, piece.mesh, where, 0u);
        const uint32_t number = in<const uint32_t *>(self, NUMBERS)[i];
        tell(0x855a20, in<void **>(self, THINGS)[i], number, 0u);
        tell(0x8536c0, keeper, in<void **>(self, THINGS)[i]);
    }
    tell(0x8915d0, drawer, many, in(self, FIRST));
    tell(0x8915d0, drawer, many, in(self, SECOND));
    in(self, 0) = 0xf6c0bc;
    unlinked((Node *)(self + LINK));
}

// ---- 0x4f3980 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall piece_looked_for(uint8_t *self) {   // the next that may be built, by the one it goes on from
    g_repeats_zzzzzw++;
    enum : uint32_t { STATE = 0x144, TRACK = 0x5d4, FROM = 0x5e4, HAS_NEXT = 0x604, SPEED = 0x608, CHOSEN = 0x660, IS_BACK = 0x668, WANTED = 0x80c };
    enum : uint32_t { AT_END = 3, AT_PIECE = 4, FIRST_ONE = 1, FLAT = 2, SLOPED = 4 };
    enum : uint32_t { PIECE_TRACK = 0x40, DESIGN = 0x94, FLAGS = 0x18, HAS_MORE = 0x400000, VERSION = 0xe4, OPPOSITE = 0x170 };
    if (!in(self, WANTED)) return;
    const auto looked = [self](uint32_t how) { tell(0x4ef1d0, self, how, self + WANTED, self + FROM, self + IS_BACK, self + TRACK); };
    uint8_t *piece = nullptr;
    if (in(self, STATE) == AT_PIECE) piece = in<uint8_t *>(self, CHOSEN);
    if (in(self, STATE) == AT_END) piece = of<uint8_t *>(self[IS_BACK] ? 0x5d5030 : 0x5d4fd0, in<void *>(self, TRACK));
    if (!piece) return looked(FIRST_ONE);
    const auto opposite = [piece] {
        void *const design = ask<void *>(piece + PIECE_TRACK, DESIGN);
        return (in(design, FLAGS) & HAS_MORE) && in<int32_t>(design, VERSION) >= 3 ? in(design, OPPOSITE) : 0;
    };
    in(self, SPEED) = of(0x5d1600, of<void *>(0x5be0c0, piece));
    in(self, HAS_NEXT) = ((uint32_t(__fastcall *)(uint8_t))0x5d15f0)(opposite() != 0);
    if (opposite()) return looked(FIRST_ONE);
    looked(of(0x5be0c0, piece) == 1 ? FLAT : SLOPED);
}

// ---- 0x47d3f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall sound_faded_in(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b, uint32_t c) {   // (from nothing)
    g_repeats_zzzzzw++;
    enum : uint32_t { HEARS = 4, ITS = 0xc, FULL = 0x10, NAMED = 0x10ec9e8, LONG = 0x1c, IS_ENDING = 0x24, MAKER = 0x12f017c, KIND = 0x1400128 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + HEARS, at(NAMED));
    in(self, 0) = 0xf2dc90, in(self, HEARS) = 0xf2dc88;
    in<void *>(self, ITS) = made_new(SOUND_SIZE, 0x47cee0, 0u, a, b, c);
    in<float>(self, FULL) = 1;
    in(self, 0x14) = in(self, 0x18) = in(self, 0x20) = in(self, 0x28) = 0;
    in<float>(self, LONG) = 10;
    self[IS_ENDING] = 0;
    ::made_known(maker, MAKER, KIND, HEARS);
    if (uint8_t *const sound = in<uint8_t *>(self, ITS)) {
        sound_loud(sound, 0);
        sound_begun(in<uint8_t *>(self, ITS));
    }
    return self;
}

// ---- 0xb10780 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shape_shown(uint8_t *self) {   // where it stands (made when there is none)
    g_repeats_zzzzzw++;
    enum : uint32_t { ROWS = 0x40, SHOWN = 0xa0, DESIGNS = 0x54, HOW = 0xb, FLAGS = 0x14 };
    if (in(self, SHOWN)) return;
    void *const design = of<void *>(0xb105f0, self);
    if (!design) return;
    void *const room = memory(0x190);
    void *const made = room ? tell<void *>(0x86d3a0, room, *in<const uint32_t *>(design, DESIGNS), (uint32_t)HOW, 0u, 0u, 0u, 0u, 0u) : nullptr;
    alignas(16) float rows[4][4];
    static const uint8_t FROM[] = {0x50, 0x60, 0x70, ROWS};   // (its place is kept first)
    for (uint32_t i = 0; i < 4; i++) {
        memcpy(rows[i], self + FROM[i], 12);
        rows[i][3] = i == 3 ? 1.0f : 0.0f;
    }
    tell(0x869400, made, rows);
    if (!(in(made, FLAGS) & 1)) tell(0x861050, made, 1u);
    in<void *>(self, SHOWN) = made_new(0x48, 0x86df00, made, 0u, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9843e0[] = {0x6a, 0xff, 0x68, 0xb9, 0xd8, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::DependencyMissed", 0x9843e0, first_0x9843e0, (&dependency_missed), &g_repeats_zzzzzw);
static const uint8_t first_0xb47770[] = {0x6a, 0xff, 0x68, 0x4b, 0x4b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::PiecesGiven", 0xb47770, first_0xb47770, (&pieces_given), &g_repeats_zzzzzw);
static const uint8_t first_0x7afc90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc8, 0x6b, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::WatchBegun", 0x7afc90, first_0x7afc90, (&watch_begun), &g_repeats_zzzzzw);
static const uint8_t first_0xb21280[] = {0x6a, 0xff, 0x68, 0xa2, 0x1b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::StateNamed", 0xb21280, first_0xb21280, (&state_named), &g_repeats_zzzzzw);
static const uint8_t first_0x7bc370[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x2b, 0x73, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZW::ParticlesFileFound", 0x7bc370, first_0x7bc370, (&particles_file_found), &g_repeats_zzzzzw);
static const uint8_t first_0x8211f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd8, 0xe5, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::PlaceTaken", 0x8211f0, first_0x8211f0, (&place_taken), &g_repeats_zzzzzw);
static const uint8_t first_0x8f86f0[] = {0x6a, 0xff, 0x68, 0x2b, 0x8a, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::WindHeard", 0x8f86f0, first_0x8f86f0, (&wind_heard), &g_repeats_zzzzzw);
static const uint8_t first_0xa91880[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x43, 0x5a, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::GroupOf", 0xa91880, first_0xa91880, (&group_of), &g_repeats_zzzzzw);
static const uint8_t first_0x7c7280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x34, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZW::SplashTold", 0x7c7280, first_0x7c7280, (&splash_told), &g_repeats_zzzzzw);
static const uint8_t first_0x9a4f50[] = {0x6a, 0xff, 0x68, 0xef, 0x06, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::ResearchWindowEnded", 0x9a4f50, first_0x9a4f50, (&research_window_ended), &g_repeats_zzzzzw);
static const uint8_t first_0x6b3570[] = {0x6a, 0xff, 0x68, 0x91, 0xe9, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::DeedOfOneKey", 0x6b3570, first_0x6b3570, (&deed_of_one_key), &g_repeats_zzzzzw);
static const uint8_t first_0xb91550[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x4c, 0x24, 0x0c, 0x85, 0xc9, 0x6a, 0xff};
REWRITE("RepeatsZZZZZW::NextNamedAs", 0xb91550, first_0xb91550, (&next_named_as), &g_repeats_zzzzzw);
static const uint8_t first_0xc01720[] = {0x6a, 0xff, 0x68, 0xe8, 0xea, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::StickBegun", 0xc01720, first_0xc01720, (&stick_begun), &g_repeats_zzzzzw);
static const uint8_t first_0x9bce00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x93, 0x31, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::CarShown", 0x9bce00, first_0x9bce00, (&car_shown), &g_repeats_zzzzzw);
static const uint8_t first_0x57feb0[] = {0x6a, 0xff, 0x68, 0x8d, 0x06, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::RidesWindowEnded", 0x57feb0, first_0x57feb0, (&rides_window_ended), &g_repeats_zzzzzw);
static const uint8_t first_0x7e91e0[] = {0x6a, 0xff, 0x68, 0x20, 0x97, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::ShopBegun", 0x7e91e0, first_0x7e91e0, (&shop_begun), &g_repeats_zzzzzw);
static const uint8_t first_0x639d70[] = {0x6a, 0xff, 0x68, 0x3b, 0x0d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::ChoicesNamed", 0x639d70, first_0x639d70, (&choices_named), &g_repeats_zzzzzw);
static const uint8_t first_0x707530[] = {0x6a, 0xff, 0x68, 0x66, 0x99, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::ScenarioNamed", 0x707530, first_0x707530, (&scenario_named), &g_repeats_zzzzzw);
static const uint8_t first_0xc365a0[] = {0x6a, 0xff, 0x68, 0xef, 0x0a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::LoaderBegun", 0xc365a0, first_0xc365a0, (&loader_begun), &g_repeats_zzzzzw);
static const uint8_t first_0xcba4e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb8, 0x62, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::ConstantsBound", 0xcba4e0, first_0xcba4e0, (&constants_bound), &g_repeats_zzzzzw);
static const uint8_t first_0x994ac0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x9f, 0xf8, 0x01, 0x00, 0x00, 0x33, 0xf6};
REWRITE("RepeatsZZZZZW::PairKept", 0x994ac0, first_0x994ac0, (&pair_kept), &g_repeats_zzzzzw);
static const uint8_t first_0x6950b0[] = {0x53, 0x55, 0x56, 0x57, 0x66, 0x8b, 0x3d, 0xb4, 0xed, 0x0e, 0x01, 0x66, 0x81, 0xff};
REWRITE("RepeatsZZZZZW::SquareKept", 0x6950b0, first_0x6950b0, (&square_kept), &g_repeats_zzzzzw);
static const uint8_t first_0x5bdc00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3b, 0x4b, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::SignsShown", 0x5bdc00, first_0x5bdc00, (&signs_shown), &g_repeats_zzzzzw);
static const uint8_t first_0x7fd9d0[] = {0x6a, 0xff, 0x68, 0x8c, 0xb5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::AttributeFields", 0x7fd9d0, first_0x7fd9d0, (&attribute_fields), &g_repeats_zzzzzw);
static const uint8_t first_0xca2cf0[] = {0x6a, 0xff, 0x68, 0x9b, 0x46, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::FilmLoaded", 0xca2cf0, first_0xca2cf0, (&film_loaded), &g_repeats_zzzzzw);
static const uint8_t first_0xbecd70[] = {0x6a, 0xff, 0x68, 0x6e, 0xe6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::KindNumbered", 0xbecd70, first_0xbecd70, (&kind_numbered), &g_repeats_zzzzzw);
static const uint8_t first_0x950b00[] = {0x6a, 0xff, 0x68, 0x4c, 0xb3, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::LightsEnded", 0x950b00, first_0x950b00, (&lights_ended), &g_repeats_zzzzzw);
static const uint8_t first_0x72b1c0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xd9, 0xe8, 0x42, 0xee, 0xcd, 0xff};
REWRITE("RepeatsZZZZZW::FenceBeside", 0x72b1c0, first_0x72b1c0, (&fence_beside), &g_repeats_zzzzzw);
static const uint8_t first_0x406d70[] = {0x6a, 0xff, 0x68, 0xb4, 0x50, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::PictureOpened", 0x406d70, first_0x406d70, (&picture_opened), &g_repeats_zzzzzw);
static const uint8_t first_0x924f60[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x29, 0x9e, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::WaterfallKept", 0x924f60, first_0x924f60, (&waterfall_kept), &g_repeats_zzzzzw);
static const uint8_t first_0x89fda0[] = {0x6a, 0xff, 0x68, 0x2e, 0x51, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::SceneEnded", 0x89fda0, first_0x89fda0, (&scene_ended), &g_repeats_zzzzzw);
static const uint8_t first_0xcb6270[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x76, 0x5f, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::MeshSized", 0xcb6270, first_0xcb6270, (&mesh_sized), &g_repeats_zzzzzw);
static const uint8_t first_0x753ce0[] = {0x6a, 0xff, 0x68, 0x48, 0xfc, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::FlatThingsEnded", 0x753ce0, first_0x753ce0, (&flat_things_ended), &g_repeats_zzzzzw);
static const uint8_t first_0x4f3980[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x0c, 0x08, 0x00, 0x00, 0x85, 0xc0, 0x57, 0x8d, 0xbe};
REWRITE("RepeatsZZZZZW::PieceLookedFor", 0x4f3980, first_0x4f3980, (&piece_looked_for), &g_repeats_zzzzzw);
static const uint8_t first_0x47d3f0[] = {0x6a, 0xff, 0x68, 0x46, 0xdc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZW::SoundFadedIn", 0x47d3f0, first_0x47d3f0, (&sound_faded_in), &g_repeats_zzzzzw);
static const uint8_t first_0xb10780[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb6, 0x07, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZW::ShapeShown", 0xb10780, first_0xb10780, (&shape_shown), &g_repeats_zzzzzw);
