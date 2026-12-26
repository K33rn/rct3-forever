// Sixty more functions that ask what a thing refers to: animals and trains chosen, shows and the fireworks in them, windows that ask before something is
// done, texts made to fit and put together, things that end, where the camera and the lights are.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzz;

enum : uint32_t { CARRIES = 0x130694c, FENCE = 0x13d05fc, COLOUR = 0x13ce47c, FIREWORK = 0x13ce600, PHOTO = 0x13ce570, GUEST = 0x12f4c64, LISTENERS = 0x10ec9e4, CAR_DESIGN = 0x12f5338 };

struct Point { float x, y, z; };
constexpr float NO_W = 3.402823466e+38f;
struct Way { float x, y, z, w; };
struct Turned { float rows[4][4]; };
struct Round { Way ways[3]; uint32_t turns; };   // which way something is turned
Way way_in(const float *row) { return {row[0], row[1], row[2], NO_W}; }
void squared(Round &to) { tell(0xbedac0, &to, &to.ways[2], &to.ways[1]); }
void turned_as(Round &to, const float *rows) {   // (rows of four)
    for (uint32_t i = 0; i < 3; i++) to.ways[i] = way_in(rows + i * 4);
    squared(to);
    to.turns = 0;
}
void put_at(void *to, const float *from) {   // (what is after the three stays)
    for (uint32_t i = 0; i < 3; i++) ((float *)to)[i] = from[i];
}
void turned_at(void *to, const Round &as) {
    for (uint32_t i = 0; i < 3; i++) put_at((uint8_t *)to + i * sizeof(Way), &as.ways[i].x);
    in(to, sizeof as.ways) = as.turns;
}
const Turned STRAIGHT = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};

Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
void *several(uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); }
void *room_with_nothing(uint32_t size, uint32_t maker) {   // a thing made with nothing to start from
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, 0u, 0u, 0u) : nullptr;
}
void put_in(Block &in, const Text &place, const Block &what) { ((void(__fastcall *)(Block *, const Text *, const Block *))0xcd23a0)(&in, &place, &what); }
void complain(const Text &about, const Text &message) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &about); }
struct Money : Text { explicit Money(int32_t sum) { ((void(__fastcall *)(Block *, int32_t, uint32_t))0x6be770)(&block, sum, 0); } };
Block wide_or_none(const char *text) { return text ? wide_text(text) : no_wide_text(); }
Block bytes_or_none(const char *text) { return text ? made_by(0xbcfb10, text) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
Block *part_of_bytes(const Block &text, Block *to, int32_t from, int32_t count) { return tell<Block *>(0xbd0e90, (void *)&text, to, from, count); }
void add_letters(Block &text, const uint16_t *letters) {
    uint32_t count = 0;
    while (letters[count]) count++;
    room_for(text, text->length + count + 1);
    uint16_t *const to = text->wide + text->length;
    for (uint32_t i = 0; i < count; i++) to[i] = letters[i];
    to[count] = 0;
    text->length += count;
}
void array_ended(void *self, uint32_t offset, uint32_t size, uint32_t ended_by) {   // one made with new[], its count before it
    void *&all = in<void *>(self, offset);
    if (!all) return;
    uint32_t *const head = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *head, ended_by);
    memory_free_aligned(head);
    all = nullptr;
}
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
void refers_to(uint8_t *reference, void *thing) {   // (to something else from here on)
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, thing));
}
void refers_to_none(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}
void *object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }
uint8_t *place_of(void *thing) { return of<uint8_t *>(0x833850, thing); }
float chance() { return singleton<float>(0x475180); }
int32_t any_number() { return singleton<int32_t>(0x4751e0); }
template <uint32_t WHERE> void *there_is(uint32_t size, uint32_t maker) {   // the only one of its kind, made when it is first wanted (it keeps itself there)
    if (!at(WHERE)) room_with_nothing(size, maker);
    return at<void *>(WHERE);
}
struct Lent {   // a reference that a function gives back
    uint32_t words[7];
    ~Lent() { of(0x40f730, this); }
};
struct Asset {   // one of the game's own things found by name
    uint32_t words[16];
    Asset(uint32_t finder, const char *name, const void *kind) { tell(finder, words, name, kind, 1u); }
    Asset(const Asset &) = delete;
    ~Asset() { of(0xbd1880, words); }
};

// ---- 0x760650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall leaves_or_looks(uint8_t *self) {
    g_repeats_zzzz++;
    enum : uint32_t { DOES = 0xe0, NEXT = 0x7c31e0, LEAVES = 0x1f, LOOKS = 0xe, LOOKS_AROUND = 0x23 };
    if (of<uint8_t>(0x7857c0, other<CARRIES>(self, 0x31c))) {
        tell(NEXT, self, (uint32_t)LEAVES, 0u);
        in(self, 0x49c)++;
        return 1;
    }
    tell(NEXT, self, (uint32_t)LOOKS, 0u);
    call_in_place(in(*(void **)self, DOES), self, 0x2c, [](uint8_t *area, void *) {
        in_place::reference_null((uint32_t *)(area + 0x18));
        in_place::reference_null((uint32_t *)(area + 4));
        in(area, 0) = LOOKS_AROUND;
    }, nullptr);
    return 0;
}

// ---- 0xb72370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void next_of_its_kind(uint8_t *self, int32_t way) {   // the window goes to the next or the last animal of the same kind
    enum : uint32_t { ALL = 0x3c, MANY = 0x48, SHOWN = 0xa0, SHOWS = 0x14 };
    struct Listed { uint8_t is_there, unknown[3]; void *animal; uint32_t unknown8; };
    const auto kind_of = [](void *animal) { return in(of<void *>(0xb449d0, animal), 0x54); };
    const auto shown = [self] { return other<ANIMAL>(self, SHOWN); };
    const auto all = [self] { return in<const Listed *>(self, ALL); };
    const uint32_t kind = kind_of(shown());
    const int32_t many = in<int32_t>(self, MANY);
    int32_t is = 0;
    while (is < many && all()[is].animal != shown()) is++;
    if (is < many)
        for (int32_t i = 1; i < many; i++) {
            const Listed &one = all()[(is + (way < 0 ? many - i : i)) % many];
            if (!one.is_there || !one.animal || kind_of(one.animal) != kind) continue;
            kept_anew<true>(self + SHOWN, 0xf29584, one.animal, 0x44e540);
            break;
        }
    ask(self, SHOWS);
}
void __fastcall last_animal_shown(uint8_t *self) {
    g_repeats_zzzz++;
    next_of_its_kind(self, -1);
    of(0x503930, self);
}

// ---- 0xb725a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_animal_shown(uint8_t *self) {
    g_repeats_zzzz++;
    next_of_its_kind(self, 1);
    of(0x5039f0, self);
}

// ---- 0x5a8a80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall any_train_first(uint8_t *self) {
    g_repeats_zzzz++;
    struct Turn { int32_t train; uint32_t unknown[9]; };
    int32_t &train = in<int32_t>(self, 0x3e4), &turn = in<int32_t>(self, 0x3ec);
    const int32_t many = in<int32_t>(self, 0x6b0);
    turn = in<int32_t>(self, 0x3e8) = train = -1;
    if (many <= 0 || in<int32_t>(self, 0x3d4) <= 0) return;
    train = singleton<int32_t>(0xddedd7) % many;
    in(self, 0x3e8) = in(self, 0x3e0) = 0;
    turn = 0;
    while (in<const Turn *>(self, 0x3d0)[turn].train != train) turn++;
    tell(0x55fb90, one_of(self, 0x6ac, train).its<CAR>(), 0u);
}

// ---- 0x9ffff0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Volume : Asset {   // (from what draws it)
    struct Drawn {
        uint32_t words[14];
        void *its;
        Drawn() { its = tell<void *>(0x9ffb70, singleton(0x425920), words); }
        ~Drawn() { of(0xbd99e0, words); }
    };
    Volume(uint32_t finder, const char *name) : Asset(finder, name, Drawn().its) {}
};
uint8_t *__thiscall lights_begun(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzz++;
    enum : uint32_t { FOUND = 0x403f30, SHAPE_FOUND = 0x69ae70, LOOKS_LIKE = 2 };
    static const uint32_t TABLES[][2] = {{0, 0xf86d44}, {4, 0xf86d3c}};
    tell(0xcd2b30, self + 4, at(LISTENERS));
    tables_set(self, TABLES);
    nothing_at(self, 0xc, 0x18);
    ::made_known(maker, 0x1341db0, 0x1400128, 4);
    at<void *>(0x1341da8) = self;
    const Volume front(FOUND, "LightVolumeFront");
    in(self, 0x1c) = front.words[LOOKS_LIKE];
    const Volume back(FOUND, "LightVolumeBack");
    in(self, 0x20) = back.words[LOOKS_LIKE];
    const Volume back_always(FOUND, "LightVolumeBackAlways");
    in(self, 0x24) = back_always.words[LOOKS_LIKE];
    const Volume sphere(SHAPE_FOUND, "Lightsphere");
    void *const room = memory(0x50);
    in<void *>(self, 0x28) = room ? tell<void *>(0xcf01e0, room, sphere.words[LOOKS_LIKE], 0u, 0u) : nullptr;
    return self;
}

// ---- 0xc17ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall file_opened(uint8_t *self, const Block *path, uint32_t how) {   // by the disk whose name the path begins with, or by this one
    g_repeats_zzzz++;
    enum : uint32_t { LETS_IN = 8, LETS_OUT = 4, OPENS = 4, SAME = 0x38, TELLS_ALL = 0x13e33a8 };
    const auto lock = [self](uint32_t slot) { ask(in<void *>(self, 0x18), slot); };
    lock(LETS_IN);
    uint8_t *const disk = tell<uint8_t *>(0xbe84f0, self + 4, path);
    if (disk) {
        const Block &its = in<Block>(disk, 0x14);
        Text start;
        part_of_bytes(*path, &start.block, 0, its->length);
        if (!((uint32_t(__fastcall *)(const Block *, const Text *))0xc167c0)(&its, &start)) {
            lock(LETS_OUT);
            Text rest;
            return tell<void *>(0xc17ec0, disk, part_of_bytes(*path, &rest.block, its->length, -1), how);
        }
    }
    void *const made = ask<void *>(self, OPENS, path, how);
    lock(LETS_OUT);
    if (made || !at(TELLS_ALL)) return made;
    for (int32_t i = (*path)->length - 1; i >= 0; i--) {   // (each folder on the way to it)
        if ((uint32_t)i >= (*path)->length || (*path)->bytes[i] != '\\') continue;
        Text before, folder;
        part_of_bytes(*path, &before.block, 0, i);
        part_of_bytes(*path, &folder.block, 0, i + 1);
        if (!before.block->length) continue;
        void *const room = memory(0xc);
        void *const looks = room ? tell<void *>(0xc56fb0, room, &folder, 0u, 0u, 0u, 1u, 0u) : nullptr;
        of(0xc569b0, looks);
        void *const found = in<void *>(looks, 8);
        const Text name(made_by(0xbcfb10, "ARSE"));
        tell(0xbcf040, inside((uint8_t *)found, SAME), &name);
    }
    return nullptr;
}

// ---- 0x9af320 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall firework_followed(uint8_t *self, uint8_t *show, int32_t which) {
    g_repeats_zzzz++;
    enum : uint32_t { IN_SHOW = 0x12f4b54 };
    self[0x194] = 1;
    in(self, 0x158) = 0;
    kept_anew(self + 0x15c, 0xf308c0, one_of(show, 0x54, which).its<FIREWORK>(), 0x4a47b0);
    Lent whose;
    void *const its = tell<void *>(0x98a5f0, show, &whose);
    kept_anew(self + 0x178, 0xf348b8, part_of((uint8_t *)its + 4, IN_SHOW), 0x4defc0);
}

// ---- 0xc55800 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall proxy_begun(uint8_t *self, const Block *path) {
    g_repeats_zzzz++;
    enum : uint32_t { LETS_IN = 8, LETS_OUT = 4, IS_OPEN = 2, WAITS = 10 };
    {
        const Text start(made_by(0xbcfb10, "PROXY"));
        Text whole;
        tell(0xc54dc0, self, tell<const Block *>(0x7fbff0, (void *)&start, &whole, path), 0u, 1u);
    }
    in(self, 0) = 0xfb7440;
    ask(in<void *>(self, 0x28), LETS_IN);
    if (!(in(self, 0x10) & IS_OPEN)) in(self, 0x14) = WAITS;
    ask(in<void *>(self, 0x28), LETS_OUT);
    return self;
}

// ---- 0x589440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall kind_named(uint8_t *self) {   // by the game's own text, or as its file calls it
    g_repeats_zzzz++;
    const auto kind = [self] { return in<void *>(in<void *>(in<void *>(self, 0x104), 0x18), 8); };
    if (!in(self, 0x104)) return;
    const auto text_of_it = [kind] {
        Text name;
        const Bytes key(*tell<const Block *>(0x4efb90, kind(), &name));
        return GameTextRef(key);
    };
    const GameTextRef found = text_of_it();
    Text says(wide_text(""));
    if (tell<uint8_t>(0xbd1420, (void *)&found, 0u)) {
        let_go(says.handed_over());
        says.block = wide_or_none(found.chars);
    } else {
        const char *const name = *(const char *const *)kind();
        let_go(says.handed_over());
        says.block = wide_or_none(name);
    }
    text_shared(in<Block>(in<void *>(self, 0x150), 0x114), says.block);
    tell(0x6ae070, self, &says);
}

// ---- 0xb570b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_thing_ended(uint8_t *self) {
    g_repeats_zzzz++;
    enum : uint32_t { IS_KNOWN = 1, LISTED = 0x13cead8, SHOWN = 0x13ceaa4, HOLDS = 0x13ce864, SOUNDS = 0x78 };
    static const uint32_t TABLES[][2] = {{0, 0xf9aae4}, {4, 0xf9aae0}, {0x40, 0xf9aac4}, {0x48, 0xf9aab0}, {0x4c, 0xf9aaac}, {0x50, 0xf9aaa0}, {0x5c, 0xf9aa84}, {0x60, 0xf9aa70}};
    tables_set(self, TABLES);
    if (in(self, 0x2c) & IS_KNOWN) {
        tell(0xb5d5d0, at<void *>(LISTED), self);
        if (in(self, 0xbc)) of(0xb562e0, self);
        if (in(self, 0x138) == 1) of(0xb567a0, self);
        if (uint8_t *const held = other<HOLDS>(self, 0x118)) {
            const bool is_ending = held[0x41];
            in(held, 0x6c) = 0;
            if (!is_ending) deleted(held);
        }
        void *const shown = at<void *>(SHOWN);
        if (shown && of<uint8_t *>(0xb59d50, shown) == self) tell(0xb55d60, self + 0x60, 0u);
        if (in<int32_t>(self, 0x140) >= 0) tell(0x9fb280, in<void *>(singleton(0x425920), SOUNDS), in(self, 0x140));
        const int32_t effect = in<int32_t>(self, 0x13c);
        if (effect != -1) tell(0x8eb6c0, singleton(0x8ea330), effect);
    }
    reference_gone(self, 0x118);
    of(0xbd1880, self + 0x9c);
    reference_gone(self, 0x68);
    of(0x6835a0, self + 0x60);
    in(self, 0x5c) = 0xf99150;
    of(0x8fb110, self + 0x50);
    of(0x4749e0, self + 0x40);
    of(0x800940, self);
}

// ---- 0x6419f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall scenery_taken_from(uint8_t *self, int32_t many) {   // what is on each thing goes, once all are referred to
    g_repeats_zzzz++;
    enum : uint32_t { REFERENCE = 0x14, ALL = 0x128 };
    const auto kept = [self](int32_t i) { return self + ALL + i * REFERENCE; };
    for (int32_t i = 0; i < many; i++) refers_to(kept(i), part_in(in<void *>(self, 0x28 + i * 4), ATTRACTION));
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const piece = part_of(inside(part_of(kept(i) + 4, ATTRACTION), 0xbc), PLACED);
        if (!piece) continue;
        void *const on_it = of<void *>(0x849d20, piece + 0x40);
        if (on_it) deleted(part_in(on_it, GUEST));
    }
}

// ---- 0xa067b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall displays_begun(uint8_t *self, uint8_t *from) {   // a copy of each, where it is to be
    g_repeats_zzzz++;
    struct Placed { uint32_t handle[10]; Point where; uint32_t unknown34; };
    struct Kept { uint32_t words[5]; };
    static_assert(sizeof(Placed) == 0x38 && __builtin_offsetof(Placed, where) == 0x28);
    in<void *>(self, 0) = from;
    in(self, 4) = 0;
    in(self, 8) = in(self, 0xc) = ~0u;
    in(self, 0x10) = in(self, 0x14) = 0;
    const uint32_t many = in(from, 0x6c);
    uint32_t *const room = (uint32_t *)several(many * sizeof(Kept) + 4);
    if (room) {
        *room = many;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, sizeof(Kept), many, 0x42e030, 0x40f730);
    }
    in<void *>(self, 0x44) = room ? room + 1 : nullptr;
    in<void *>(self, 0x48) = room_with_nothing(0x120, 0x6c3050);
    const auto kept = [self](int32_t i) { return (uint8_t *)(in<Kept *>(self, 0x44) + i); };
    for (int32_t i = 0; i < in<int32_t>(from, 0x6c); i++) {
        refers_to_none(kept(i));
        Placed &one = in<Placed *>(from, 0x68)[i];
        uint8_t *const display = part_of(&one.handle[1], DISPLAY);
        if (!display) continue;
        void *const made = tell<void *>(0x840d90, singleton(0x841750), display, 0u, 0u, 0u);
        if (!made) continue;
        const Point where = one.where;
        tell(0x82fb30, made, 0u, &where);
        made_known(made);
        refers_to(kept(i), made);
    }
    of(0xa06560, self);
    return self;
}

// ---- 0x9f02f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { MOVED = 2, MOVED_AND_TURNED = 3 };
void changed(uint8_t *view, uint32_t how) {   // (all of it only when it is told of every change)
    if (view[0x1a7]) in<uint16_t>(view, 0x1a4) |= how;
    else view[0x1a4] |= MOVED;
}
void __thiscall flies_along(uint8_t *self, const float *time) {   // the camera on its way
    g_repeats_zzzz++;
    enum : uint32_t { GOES = 1, IS_SEEN = 2, CAMERAS = 0x13429a8, PLAYS = 0x1341cfc, HAS_ENDED = 0x10ec70d, SHOWN_BY = 0x48, ITS_OWN = 0x200 };
    uint32_t &flags = in(self, 0x60);
    float &so_far = in<float>(self, 0x1c);
    in<float>(self, 0x8c) = (float)((Exact)*time + in<float>(self, 0x8c));
    uint8_t is_still = 1;
    if (flags & GOES) {
        is_still = 0;
        so_far = (float)((Exact)*in<const float *>(self, 0x14) * *time + so_far);
        const Exact end = of<Exact>(0x9f5fe0, in<void *>(self, 0x18));
        if (end < so_far) {
            so_far = (float)end;
            flags &= ~GOES;
            at<uint8_t>(HAS_ENDED) = 1;
        }
    }
    at<uint8_t *>(PLAYS)[0x20] = is_still;
    void *const path = in<void *>(self, 8);
    if (!path) return;
    alignas(16) Way where, ahead;
    where.w = ahead.w = NO_W;
    if (tell<uint8_t>(0x9f5db0, path, so_far, &where, &ahead)) tell(0x9f6c90, in<void *>(self, 0x84), &where, &ahead);
    alignas(16) Round as;
    for (Way &way : as.ways) way.w = NO_W;
    alignas(16) const Way up = {0, 1, 0, NO_W};
    tell(0xbedac0, &as, &ahead, &up);
    const auto cameras = [] {
        void *const all = at<void *>(CAMERAS);
        return all ? all : singleton(0xa63450);
    };
    if (!(flags & IS_SEEN)) {
        in(cameras(), SHOWN_BY) = 0;
        tell(0x9eec20, in<void *>(self, 0xc), 1u);
        return;
    }
    uint8_t *const view = self + 0x9c;
    tell(0xcd6850, view, (uint8_t *)cameras() + ITS_OWN);
    put_at(view + 0x160, &where.x);
    changed(view, MOVED_AND_TURNED);
    alignas(16) Round turned;
    turned_as(turned, &as.ways[0].x);
    turned_at(view + 0x120, turned);
    changed(view, MOVED_AND_TURNED);
    in<void *>(cameras(), SHOWN_BY) = view;
    tell(0x9eec20, in<void *>(self, 0xc), 0u);
}

// ---- 0xa62f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_set(uint8_t *self, const uint32_t *time) {   // where it is now, for all to see
    g_repeats_zzzz++;
    enum : uint32_t { GAME = 0x12f4e4c, MAY_BE = 0x10, SETS = 0x18, FREE = 2, WAYS = 0x10f4640, PLACE = 0x10f4620 };
    uint8_t *&shown = in<uint8_t *>(self, 8);
    uint8_t *const first = self + 0x10, *const own = self + 0x1c0;
    if (shown == first && !ask<uint8_t>(at<void *>(GAME), MAY_BE, first)) shown = nullptr;
    if (!shown) {
        own[0x1a6] = in(self, 0x374) == FREE;
        in<uint16_t>(own, 0x1a4) |= MOVED_AND_TURNED;
        in(own, 0x198) = in(self, 0x370);
        void *const way = in<void *>(self, 0x378 + in(self, 0x374) * 4);
        ask(way, SETS, *time, self + 0x388);
        in(self, 0x3b0) = in(self, 0x3b4) = 0;
    }
    const uint8_t *const view = shown ? shown : own;
    const auto copied = [view](uint32_t to, uint32_t from) { for (uint32_t i = 0; i < 12; i += 4) at(to + i) = in<const uint32_t>((void *)view, from + i); };
    for (uint32_t i = 0; i < 3; i++) copied(WAYS + i * sizeof(Way), 0x120 + i * sizeof(Way));
    copied(PLACE, 0x160);
}

// ---- 0xb32420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall does_it_again(void *, uint8_t *from) {   // another of what an animal does, for the same thing
    g_repeats_zzzz++;
    enum : uint32_t { WITH = 0x13d01dc, WAITS = 4 };
    uint8_t *const made = (uint8_t *)room_with_nothing(0x130, 0xb30f30);
    in(made, 0x7c) = WAITS;
    kept_anew(made + 0x80, 0xf6ac9c, other<WITH>(from, 0x80), 0x73e100);
    tell(0x73e520, made + 0xa0, from + 0xa0);
    in(made, 0x78) = WAITS;
    refers_to_none(made + 0x110);
    return made;
}

// ---- 0x81d1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall breaks(uint8_t *self) {   // it looks broken from here on, in a cloud of dust
    g_repeats_zzzz++;
    enum : uint32_t { LOOKS = 0x9c, DUST = 0x12f523c };
    enum : int32_t { BROKEN = 1 };
    const auto looks = [self] { return in<void *>(place_of(self), LOOKS); };
    if (in<int32_t>(looks(), 0x50) <= BROKEN) {
        const Text name(wide_or_none(in<const uint16_t *>(looks(), 0x78))), message(wide_text("No visual provided for broken alterative!"));
        complain(name, message);
    }
    tell(0x8335e0, place_of(self), (uint32_t)BROKEN);
    Point where;
    put_at(&where, (const float *)(place_of(self) + 0x120));
    tell(0x54f610, there_is<DUST>(0xf0, 0x54bc30), &where);
}

// ---- 0x5eced0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall on_track_ended(uint8_t *self) {
    g_repeats_zzzz++;
    static const uint32_t TABLES[][2] = {{0, 0xf3fbc8}, {4, 0xf3fbc0}, {0xe0, 0xf3fba0}};
    tables_set(self, TABLES);
    of(0x5ec480, self + 0x138);
    if (other<PIECE>(self, 0x100)) tell(0x5f22f0, of<void *>(0x5ec260, self), self);
    for (const uint32_t kept : (const uint32_t[]){0x170, 0x154, 0x138, 0x100}) reference_gone(self, kept);
    of(0x552b40, self);
}

// ---- 0x79c950 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl one_looked_after() {   // one at a time: what nothing owns any more goes, and what is on a path that is not there
    g_repeats_zzzz++;
    enum : uint32_t { ALL = 0x1306bc8, FIRST = 0x1306be0, END = 0x1306be4, WHICH = 0x1306bb4, OWNER = 0x13063bc, IS_OWNED = 8, IS_ON_PATH = 0x40, GRID = 0x12f468c, HAS_LOOKED = 1, IS_CLEAR = 2 };
    if (at(0x1306bcc) == at(0x1306bd8)) return;
    int32_t &which = at<int32_t>(WHICH);
    if (which < 0 || which >= (int32_t)((at(END) - at(FIRST)) << 2) >> 2) which = 0;
    uint8_t *const thing = at<uint8_t **>(ALL)[at(FIRST) + which];
    const auto may_stay = [thing] {
        if (thing[0xb4] & IS_OWNED) {
            const auto owner = [thing] { return other<OWNER>(thing, 0xd4); };
            if (!owner() || !of<uint8_t>(0x7295e0, owner())) return false;
        }
        if (!(thing[0xb4] & IS_ON_PATH)) return true;
        uint8_t *const park = singleton<uint8_t *>(0x40a090);
        made_known(park);
        uint8_t x, y;
        tell(0x8bcc90, in<void *>(park, 0x54), in(thing, 0x50), in(thing, 0x58), &x, &y);
        struct Square { int32_t path; uint32_t unknown[5]; };
        const void *const paths = singleton(0x491140);
        const int32_t wide = in<const int32_t>((void *)paths, 0x64);
        if (x >= wide || y >= in<int32_t>((void *)paths, 0x68) || in<const Square *>((void *)paths, 0x6c)[y * wide + x].path == -1) return false;
        void *const known = at<void *>(GRID), *const grid = known ? known : singleton(0x494470);
        uint16_t &square = in<uint16_t *>(grid, 0x10)[in(grid, 8) * y + x];
        if (!(square & HAS_LOOKED)) square |= tell<uint8_t>(0x492350, grid, (uint32_t)x, (uint32_t)y) ? IS_CLEAR | HAS_LOOKED : HAS_LOOKED;
        return (square & IS_CLEAR) != 0;
    };
    if (thing && !may_stay()) deleted(thing);
    which++;
}

// ---- 0x66ce00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall picture_shown(uint8_t *self, int32_t which) {   // of those that a thing has, around and around
    g_repeats_zzzz++;
    struct Names { uint32_t unknown[2]; int32_t many; const char *const *all; };
    int32_t &shown = in<int32_t>(self, 0x13c);
    void *const says = in<void *>(self, 0x130);
    shown = which;
    tell(0x4d7e70, says, "");
    const auto thing = [self] { return in<void *>(self, 0xd4); };
    const Names &names = *of<const Names *>(0x66bb50, thing());
    if (shown >= names.many) shown = 0;
    if (shown < 0) shown = names.many - 1;
    if (!names.many) return;
    const auto its = [thing] { return of<uint8_t *>(0x66baf0, thing()); };
    const uint32_t at_first = shown;
    tell(0x487b90, in<void *>(self, 0x12c), its(), at_first);
    const Text name(wide_or_none(names.all[shown]));
    const auto is_none = [&name] {
        const Text none(wide_text("None"));
        return is_same(name, none);
    };
    if (is_none()) return;
    Asset &found = in<Asset>(self, 0x14c);
    {
        struct Found { uint32_t words[16]; ~Found() { of(0xbd1880, this); } } one;
        uint8_t *const first = its(), *const second = its();
        const void *const same = ((const void *(__fastcall *)(void *, const Text *, void *, void *))0x5a6db0)(&one, &name, second + 0xb8, first + 0xb4);
        tell(0xbd14e0, &found, same);
    }
    if (!tell<uint8_t>(0xbd1420, &found, 0u)) return;
    Text words;
    tell(0x41bea0, in<void *>(self, 0x130), of<const Block *>(0x5a7380, &words, in(self, 0x154)));
}

// ---- 0x8b8ca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Looked {   // for what is around a place
    struct Seen { void *thing; uint32_t x, y; };
    uint32_t table = 0xf7a838, kinds = 0xf0, unknown8 = 0;
    void *who;
    Point from;
    uint32_t unknown1c;
    float reach = 37.5f;
    Seen **all;
    int32_t most = 5, many = 0;
    explicit Looked(uint8_t *whose) : who(whose) {
        put_at(&from, (const float *)(place_of(whose) + 0x120));
        all = (Seen **)several(most * sizeof *all);
    }
    ~Looked() { of(0x8b5810, this); }
};
static_assert(sizeof(Looked) == 0x30 && __builtin_offsetof(Looked, reach) == 0x20);
void __thiscall looks_at_any(uint8_t *self, uint8_t is_anywhere) {   // one of five things near it, or just somewhere
    g_repeats_zzzz++;
    enum : uint32_t { THINGS = 0x1306cd0, AT_NOTHING = 1, AT_IT = 2 };
    constexpr float WIDE = 1.8849557638168335f, HALF = 0.9424778819084167f, HIGH = 1.2566370964050293f, LOW = 0.3141592741012573f;
    Looked around(self);
    if (!at(THINGS)) {
        void *const room = memory(0xe4);
        if (room) tell(0x7b6180, room, 0u);
    }
    tell(0x7b5010, at<void *>(THINGS), &around);
    const Looked::Seen *const seen = around.many > 0 ? around.all[any_number() % around.many] : nullptr;
    uint32_t &how = in(self, 0x1e0);
    if (seen) {
        in(self, 0x124) = seen->x;
        in(self, 0x128) = seen->y;
        kept_anew(self + 0x198, 0xf26b34, seen->thing, 0x410100);
        how = AT_IT;
        nothing_at(self, 0x1d0, 0x1d8);
    } else if (is_anywhere) {
        const float x = kept(singleton<Exact>(0x475180) * WIDE - HALF);
        const Exact y = singleton<Exact>(0x475180) * HIGH;
        in<float>(self, 0x124) = x;
        in<float>(self, 0x128) = (float)(y - LOW);
        how = AT_NOTHING;
    } else return;
    in(self, 0x1e4) = 0;
}

// ---- 0xb8c730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_born_at(uint8_t *self, uint8_t *whose, uint8_t *animal, int32_t which, int32_t cries) {   // at a bone, turned a little to one side or the other way
    g_repeats_zzzz++;
    enum : uint32_t { BONES = 8, BONE = 8, NONE = ~0u, MANY_TURNS = 100 };
    constexpr float HALF_TURN = 3.1415927410125732f;
    tell(0xb891a0, self, which);
    kept_anew((uint8_t *)&one_of(self, 0x60, which), 0xf9c1c8, animal, 0xb89460);
    alignas(16) Turned room;
    const uint32_t bone = in<const uint32_t *>(self, 0x68)[which];
    const Turned *at_bone = &room;
    if (bone != NONE) at_bone = ask<const Turned *>(whose + BONES, BONE, &room, bone);
    else ask(whose + BONES, BONE, &room, in<const uint32_t *>(self, 0x40)[which]);
    const Turned its = *at_bone;
    alignas(16) Round as;
    turned_as(as, its.rows[0]);
    const float *const where = its.rows[3];
    put_at(animal + 0x40, where);
    in<float>(animal, 0x9c) = where[1];
    if (cries > 0) {
        alignas(16) const Way from = way_in(where);
        ((void(__fastcall *)(int32_t, const Way *))0x6c34e0)(cries, &from);
    }
    float turn = kept(singleton<Exact>(0x475180) * 0.4f - 0.2f);
    if (any_number() % 2) turn = kept((Exact)turn + HALF_TURN);
    tell(0xbeddc0, &as, turn);
    if ((int32_t)++as.turns > (int32_t)MANY_TURNS) {
        squared(as);
        as.turns = 0;
    }
    turned_at(animal + 0x50, as);
    made_known(animal);
}

// ---- 0x5173d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_still_again(uint8_t *self) {
    g_repeats_zzzz++;
    enum : uint32_t { PART = 0x12f515c, STILL = 0x38, TURNS_BACK = 2 };
    of(0x513740, self + 0x190);
    self[0x31c] = 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0x314); i++) ask(one_of(self, 0x310, i).its<PART>(), STILL);
    nothing_at(self, 0x3a0, 0x3a8);
    for (const uint32_t is : (const uint32_t[]){0x3b0, 0x3b1, 0x3cc, 0x3cd}) self[is] = 0;
    for (const uint32_t how_much : (const uint32_t[]){0x3bc, 0x3c0, 0x3c8, 0x3d0, 0x3d4}) in<float>(self, how_much) = 1;
    in(self, 0x3c4) = ~0u;
    const uint8_t *const design = in<const uint8_t *>(self, 0x414);
    if (design[9] > 1 && in((void *)design, 0x110) & TURNS_BACK) tell(0x5122f0, self, 0u);
}

// ---- 0xc1bff0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Fact {   // one thing to say of something, and what says it
    uint32_t about, unknown4, is_there, how, unknown10;
    Block *(__fastcall *says)(Block *to, void *of, uint32_t about, uint32_t how);
};
static_assert(sizeof(Fact) == 0x18);
Block *__fastcall facts_said(Block *to, void *thing, const Fact *facts) {   // a line for each that there is something to say of
    g_repeats_zzzz++;
    Text all(no_wide_text());
    for (; facts->is_there; facts++) {
        if (!facts->says) continue;
        const auto said = [&] {
            Text its;
            Block &same = *facts->says(&its.block, thing, facts->about, facts->how);
            same->holders++;
            return same;
        };
        const Text says(said());
        if (!says.block->length) continue;
        Text line;
        const Block its = *joined(says.block, &line.block, "\n");
        const uint32_t length = its->length;
        room_for(all.block, all.block->length + length + 1);
        uint16_t *const end = all.block->wide + all.block->length;
        uint32_t i = 0;
        for (; i < length && its->wide[i]; i++) end[i] = its->wide[i];
        end[i] = 0;
        all.block->length += length;
    }
    *to = all.shared();
    return to;
}

// ---- 0x741a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_gone_from(uint8_t *self, void *animal) {   // out of the group, which looks for someone else when it was with that one
    g_repeats_zzzz++;
    enum : uint32_t { WITH = 0x1bc, AN_ANIMAL = 0x13d01dc, MEETS = 0xe, FOLLOWS = 0xd, GOES_ON = 6 };
    uint8_t *const now = self + WITH;
    if (part_of(now + 4, AN_ANIMAL) == animal) return;
    const int32_t which = tell<int32_t>(0x73e600, self, animal);
    if (which == -1) return;
    const auto place = [self, which] { return (uint8_t *)&one_of(self, 0x510, which); };
    refers_to_none(place());
    const int32_t does = in<int32_t>(self, 0x190), step = in<int32_t>(self, 0x194);
    if ((does == MEETS && step >= 6 && step <= 7) || (does == FOLLOWS && step >= 0 && step <= 1 && in(self, 0x51c) == 2)) {
        void *const next = of<void *>(0x483fd0, object_of(now));
        if (next) {
            {
                Lent its;
                tell(0x73ec20, &its, next);
                tell(0x73e100, place(), &its);
            }
            in(self, 0x194) = GOES_ON;
            refers_to_none(now);
        }
    }
    tell(0x741940, self, animal);
}

// ---- 0x61fc00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall last_ones_taken(uint8_t *self) {   // from the last one put on back, around the ring, up to where nothing is
    g_repeats_zzzz++;
    enum : uint32_t { ON_IT = 0x12f57bc };
    made_known(self);
    const auto before = [self](int32_t i) { return i > 0 ? i - 1 : in<int32_t>(self, 0x44) - 1; };
    const auto end = [self] { return in<int32_t>(self, 0x48); };
    bool is_any = false;
    int32_t i = before(end());
    do {
        const auto place = [self, i] { return in<uint8_t *>(self, 0x40) + i * 0x14; };
        if (!object_of(place())) break;
        if (part_of(place() + 4, ON_IT)) {
            deleted(object_of(place()));
            refers_to_none(place());
            in(self, 0x54)--;
            is_any = true;
            of(0x61f3f0, in<void *>(self, 0x50));
        }
        i = before(i);
    } while (i != end());
    if (is_any) tell(0x61ef90, in<void *>(self, 0x50), 0u);
}

// ---- 0x51e990 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_speaks(uint8_t *self) {   // to those in it: how the ride begins, and what is next
    g_repeats_zzzz++;
    enum : uint32_t { SAYS_NEXT = 0x40, FOR_ALL = 0x10ee438, SOUNDS = 0x88, WAVES = 5 };
    enum : int32_t { WELCOME = 1, GOES = 2, STOPS = 3, HAS_ENDED = 4 };
    struct Stop { uint32_t unknown[2], is_station, unknownc[7]; };
    if (!in(self, 0x7d4)) return;
    void *const ride = of<void *>(0x560f80, other<CAR>(self, 0x168));
    struct Riders {
        uint8_t **all;
        ~Riders() { if (all) memory_free_aligned(all); }
    } riders = {(uint8_t **)several(in(self, 0x7b4) * 4)};
    int32_t &many = in<int32_t>(self, 0x7d8), &says = in<int32_t>(self, 0x38c), &playing = in<int32_t>(self, 0x398);
    uint32_t &flags = in(self, 0x39c);
    many = tell<int32_t>(0x51bbb0, self, &riders);
    const auto next = [&](int32_t what) {
        says = what;
        flags |= SAYS_NEXT;
    };
    if (says == WELCOME) {
        uint8_t *const first = riders.all[0], *const rider = first ? first : riders.all[1];
        next(in<const Stop *>(ride, 0x3d0)[in(rider, 0xbc)].is_station ? STOPS : GOES);
    } else if (says == GOES || says == STOPS) {
        next(HAS_ENDED);
        for (int32_t i = 0; i < many; i++) tell(0x7d6560, of<void *>(0x4d1840, riders.all[i]), (uint32_t)WAVES, 1u);
    }
    if (!(flags & SAYS_NEXT)) return;
    const auto begun = [self](int32_t sound) {
        ((void(__stdcall *)(int32_t, uint32_t))0x869890)(sound, 1);
        tell(0x860530, in<void *>(self, 0x42c), self + 0x160);
    };
    if (says >= WELCOME && says <= HAS_ENDED && in(self, 0x42c)) {
        const int32_t for_all = at<int32_t>(FOR_ALL);
        if (for_all >= 0) begun(for_all);
        else {
            const int32_t sound = in<int32_t>(in<void *>(self, 0x414), SOUNDS + (says - WELCOME) * 4), was = playing;
            const auto is_heard = [self] { return in(self, 0x7d0) || in(self, 0x7d4); };
            if (sound >= 0) {
                if (was < 0) begun(sound);
                else ((void(__stdcall *)(int32_t, int32_t))0x869950)(was, sound);
                playing = sound;
            } else if (was >= 0 && !is_heard()) {
                ((void(__stdcall *)(int32_t))0x865610)(was);
                playing = sound;
            }
        }
    }
    flags &= ~SAYS_NEXT;
}

// ---- 0xcae150 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall path_straightened(Block *to, const Block *from) {   // without the folders that are gone into and out of again
    g_repeats_zzzz++;
    Text path;
    of(0xcaddf0, &path, from);
    const auto next = [&path] { return tell<int32_t>(0xbcf460, &path, "\\..", 0u); };
    for (int32_t up = next(); up != -1 && up > 0; up = next()) {
        int32_t folder = up - 1;
        while (folder > 0 && own_byte((Text &&)path, folder) != '\\') folder--;
        Text rest, start, whole;
        const Block &its_rest = *part_of_bytes(path.block, &rest.block, up + 3, -1);
        const Block &its_start = *part_of_bytes(path.block, &start.block, 0, folder);
        text_shared(path.block, *tell<const Block *>(0x7fbff0, (void *)&its_start, &whole, &its_rest));
    }
    *to = path.shared();
    return to;
}

// ---- 0xb33d10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall file_held(uint8_t *self, uint32_t) {   // (read when it is first held)
    g_repeats_zzzz++;
    uint32_t &holders = in(self, 0x68);
    void *const its = in<void *>(self, 0x54);
    if (its && in(its, 0x14) && !holders) {
        if (in<int32_t>(self, 0x6c) > 0) of(0xb32a00, self + 0x70);
        else {
            const Text name(bytes_or_none(in<const char *>(its, 0x14)));
            const Bytes where(in<Block>(self, 0x44));
            tell(0x496a40, singleton(0x496040), &where, &name);
        }
    }
    holders++;
}

// ---- 0x577bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_set_off(uint8_t *self, uint8_t *piece, uint32_t why, float speed) {
    g_repeats_zzzz++;
    enum : uint32_t { BEGINS = 0x34, SLOWS = 0x44, RUNS = 0xd };
    constexpr float SLOWEST = 0.3f, A_LITTLE = 1e-6f;
    const auto ride = [piece] { return of<void *>(0x5bffe0, piece); };
    uint8_t *const track = of<uint8_t *>(0x5d4940, ride());
    void *const its_ride = ride(), *const same = of<void *>(0x5d4940, ride());
    tell(0x56dc80, self, track + 0x6f8, same, its_ride, 1u, 0u, 1u, 0u);
    in(self, 0x70) = why;
    void *const first = tell<void *>(0x561240, self, 0u);
    float faster = SLOWEST < speed ? speed : SLOWEST;
    if (!piece_after(piece)) faster = in<float>(first, 0x190);
    tell(0x55f4f0, self, (float)((Exact)faster + in<float>(piece, 0x1c0)));
    in(self, 0x234) = in(self, 0xbc) = 0;
    ask(self, BEGINS, (uint32_t)RUNS);
    ask(self, SLOWS, A_LITTLE);
}

// ---- 0x781910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall group_eats(uint8_t *self, uint32_t from, uint32_t is_hungry) {   // at something found for it, once all of them wait
    g_repeats_zzzz++;
    enum : uint32_t { WAITS = 0x10, FOR_FOOD = 2, GOES = 0xb, SITS_DOWN = 4, WALKS = 1, IS_CARRIED = 0x38, NO_FOOD = 0x12 };
    uint32_t &does = in(self, 0x7c), &how = in(self, 0x80);
    if (other<GUEST>(self, 0x1a4)) is_hungry = (is_hungry & ~0xffu) | 1;
    if (does != WAITS) return 0;
    const Holders all = members(self);
    if (any_part(all, MEMBER, [](uint8_t *one) { return state(one) != WAITS || step(one) != FOR_FOOD; })) return 0;
    uint8_t *food;
    uint32_t place;
    if (!tell<uint8_t>(0x76ffe0, singleton(0x757f50), from, self + 0x40, &food, &place, is_hungry)) return 0;
    of(0x77d970, self);
    deleted(in<void *>(in<void *>(self, 0x148), 0xc));
    each_part(all, MEMBER, [](uint8_t *one) { tell(0x7cd220, one, 0u, 0u); });
    void *const first = all.size() ? part_of(self + 0x50, MEMBER) : nullptr;
    does = GOES;
    how = WALKS;
    refers_to(self + 0x84, first);
    refers_to(self + 0x98, food);
    in(self, 0xac) = place;
    const uint32_t kind = *in<const uint8_t *>(food, 0xa8);
    if (ask<uint8_t>(food, IS_CARRIED) || kind == NO_FOOD || (!((uint32_t(__fastcall *)(uint32_t))0xbb52b0)(kind) && singleton<Exact>(0x475180) < 0.75f)) how = SITS_DOWN;
    if (!tell<uint8_t>(0x7778e0, self, first)) return 0;
    tell(0x77b750, self, first);
    return 1;
}

// ---- 0x98a870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall show_named(uint8_t *self, Block *to) {   // after what it is a show of
    g_repeats_zzzz++;
    enum : uint32_t { SHOW = 0x13ce5ec };
    const auto show = [self] { return other<SHOW>(self, 0x98); };
    if (!show()) {
        const GameTextRef none("FireworkDisplayDefaultName");
        *to = words_of(none);
        return to;
    }
    uint8_t *const its = part_in(show(), SHOW);
    const auto whose = [its](Lent &room) { return tell<uint8_t *>(0x98a5f0, its, &room); };
    const auto has_any = [whose] {
        Lent room;
        return object_of(whose(room)) != nullptr;
    };
    if (its && has_any()) {
        const auto place = [whose] {
            Lent room;
            return part_of(whose(room) + 4, GUEST);
        };
        if (void *const there = place()) {
            *to = *of<const Block *>(0x4c0850, there);
            (*to)->holders++;
            return to;
        }
    }
    *to = wide_text("Error: Show has invalid attraction");
    return to;
}

// ---- 0xb1ad70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_follows(uint8_t *self, void *animal, void *by) {
    g_repeats_zzzz++;
    enum : uint32_t { THING = 0x18 };
    kept_anew(self + 0x114, 0xf29584, animal, 0x44e540);
    refers_to(self + 0x130, by ? ask<void *>(by, THING) : nullptr);
}

// ---- 0x7816f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall group_goes_to_said(uint8_t *self, Block *to) {
    g_repeats_zzzz++;
    enum : uint32_t { GOES_TO = 0x12f95fc };
    void *const to_see = other<GUEST>(self, 0x1a4), *const place = to_see ? part_in(to_see, GUEST) : nullptr;
    if (!place) {
        *to = looked_up("GuestGroup_State_Wandering");
        return to;
    }
    const Text space(wide_text(" "));
    Text start;
    const Block &says = *((const Block *(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&start.block, at<const uint16_t *>(GOES_TO), &space.block);
    joined(says, to, *of<const Block *>(0x4c0850, place));
    return to;
}

// ---- 0xa35f80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall item_profit_shown(uint8_t *self) {
    g_repeats_zzzz++;
    const auto item = [self] { return in<void *>(self, 0x100); };
    Text says(no_wide_text());
    if (says.block->length) add_letters(says.block, "\n");
    {
        const GameTextRef form("StallItemLine_Profit");
        add_letters(says.block, form.chars);
    }
    {
        const Text mark(wide_text("%NAME%"));
        Text name;
        put_in(says.block, mark, *tell<const Block *>(0xa30980, item(), &name));
    }
    the_park();
    {
        const Text mark(wide_text("%PROFIT%"));
        const int32_t earned = of<int32_t>(0xa301b0, item()), cost = of<int32_t>(0xa326a0, item());
        const Money profit(earned - cost);
        put_in(says.block, mark, profit.block);
    }
    tell(0x6ae070, in<void *>(self, 0x114), &says);
}

// ---- 0x5bb860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall stall_line_emptied(uint8_t *self) {
    g_repeats_zzzz++;
    self[0x214] = 0;
    of(0x5bc310, self);
    of(0x5bc310, self + 0xa0);
    kept_anew(self + 0x1e0, 0xf35618, nullptr, 0x4e6410);
    for (const uint32_t many : (const uint32_t[]){0x1fc, 0x204, 0x20c}) in(self, many) = 0;
    for (const uint32_t is : (const uint32_t[]){0x200, 0x201, 0x208, 0x210, 0x211, 0x212, 0x213}) self[is] = 0;
    self[0x215] = 1;
}

// ---- 0x537840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lamps_changed(uint8_t *self, void *kind) {   // those at one end of each car, for ones of another kind where they were
    g_repeats_zzzz++;
    enum : uint32_t { FRONT = 0x18, BACK = 0x19, LOOKS = 0x40, LOOKS_AS = 0x80, STYLE = 0xf };
    struct End { uint32_t lamp, taken, added; };
    static const End ENDS[] = {{0x558f80, 0x55ac90, 0x534970}, {0x559040, 0x55ad30, 0x534c00}};
    if (!kind) return;
    const uint32_t which = in(in<void *>(kind, 0xcc), 0x48);
    if (which != FRONT && which != BACK) return;
    const End &end = ENDS[which == BACK];
    for (int32_t i = 0; i < in<int32_t>(other<CAR_DESIGN>(self, 0x204), 0x44); i++) {
        void *const car = tell<void *>(0x532e30, self, i);
        const auto lamp = [&] { return of<uint8_t *>(end.lamp, car); };
        if (!lamp()) continue;
        uint8_t *const was = reference(lamp(), 0x94).its<ATTRACTION>();
        uint8_t *const made = (uint8_t *)room_with_nothing(0x130, 0x84cae0);
        ask(made + LOOKS, LOOKS_AS, kind, 0u, 0u, 0u, 0u, 0u, 1u);
        const uint32_t third = in(was, 0xa8), fourth = in(was, 0xac), first = in(was, 0xa0), second = in(was, 0xa4);
        deleted(lamp());
        tell(end.taken, car, 0u);
        tell(0x843d60, made + LOOKS, 0u, first, second, &third, &fourth, 0u, (uint32_t)STYLE, 0u, 0u, 0u, 1u);
        tell(end.added, self, i, made, 1u);
    }
}

// ---- 0xb71bc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_sale_asked(uint8_t *self, void *animal) {
    g_repeats_zzzz++;
    const auto box = [self] { return in<void *>(self, 0x6c); };
    const auto message = [] {
        const GameTextRef form("SellAnimalConfirmMessage");
        return words_of(form);
    };
    Text says(message());
    {
        const Text mark(wide_text("%AMOUNT%"));
        const Money price(of<int32_t>(0xb35560, animal));
        put_in(says.block, mark, price.block);
    }
    of(0x6a65b0, box());
    const Block start = wide_text(""), title = wide_text("");
    box_asks(box(), says.shared(), title, self + 0x4c, YES_OR_NO, start);
    kept_anew(self + 0x78, 0xf29584, animal, 0x44e540);
}

// ---- 0x485c10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shape_moved(uint8_t *self, void **shape) {   // as its bones are, where the thing is
    g_repeats_zzzz++;
    enum : uint32_t { MOVES = 0x10ffa14, NEVER = 2, WITH_BONES = 3, PLAYS_FROM = 3, NO_WAY = 0x10f2fa0 };
    struct Shape { uint32_t kind; const uint16_t *unused; };
    if (!*shape) return;
    uint32_t *const its = *in<uint32_t **>(*shape, 0x18);
    int32_t &moves = in<int32_t>(shape, 0x10);
    const auto all = [] { return at<void *>(MOVES); };
    if (*its == WITH_BONES) {
        ((void(__stdcall *)(uint32_t))0xce24d0)(0);
        alignas(16) const Turned as = at<Turned>(NO_WAY);
        Point where;
        put_at(&where, &in<float>(self, 0x100));
        const int32_t made = tell<int32_t>(0x40d840, all(), &as, 1.0f, its, &where, 0u, 0u, 1u);
        moves = made;
        if (in<int32_t>(its, 0x3c) >= 4) {
            if (*in<const uint32_t *>(in<void *>(its, 0x44), 0xc)) tell<Exact>(0x40d010, all(), made, (uint32_t)PLAYS_FROM, 0u);
            else {
                const Text name(wide_or_none(in<const char *>(its, 4))), message(wide_text("Missing Anim(3) for BoneShape"));
                complain(name, message);
            }
        }
    } else if (*its == NEVER) __builtin_debugtrap();
    if (moves == -1) return;
    tell(0x40c260, all(), moves, 0u, 1u);
    tell(0x40c300, all(), moves);
}

// ---- 0xcc04e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall script_read(uint32_t from, uint32_t length, uint32_t name, uint32_t how, Block *says, Block *warns, uint32_t options) {   // whether it has no mistakes
    g_repeats_zzzz++;
    struct Reader {
        uint32_t words[27];
        Reader() { of(0xcbe430, this); }
        ~Reader() { of(0xcbe500, this); }
    } reader;
    enum : uint32_t { MISTAKES = 5 };
    tell(0xcc0400, &reader, from, length, name, how, options);
    const auto told = [&reader](Block &to, uint32_t by) {
        Text its;
        text_shared(to, *tell<const Block *>(by, &reader, &its));
    };
    told(*says, 0xcbd010);
    told(*warns, 0xcbd030);
    return reader.words[MISTAKES] == 0;
}

// ---- 0x8b4f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall capacity_read(uint8_t *self, const Block *words) {
    g_repeats_zzzz++;
    struct Words { Text all; uint32_t at; } each;
    tell(0x834180, &each, words);
    Text word(no_wide_text());
    uint32_t &most = in(self, 0x68);
    const auto is_capacity = [&word] {
        const Text mark(wide_text("capacity"));
        return is_same(word, mark);
    };
    while (!tell(0x834540, &each, &word)) {
        if (!is_capacity()) continue;
        if (tell(0x8345a0, &each, &most)) most = 0;
        if (in<float>(self, 0x6c) > in<float>(self, 0x68)) in(self, 0x6c) = most;
    }
}

// ---- 0x4842e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thing_asked_about(uint8_t *self, void *thing) {
    g_repeats_zzzz++;
    enum : uint32_t { NAMED = 0x12f0020, NAME = 0 };
    if (!thing) return;
    void *const box = self + 0x30;
    const auto button = [self] { return in<void *>(self, 0xc8); };
    if (in(self, 0x58)) {
        of(0x6a65b0, box);
        of(0x6b0990, button());
    }
    refers_to(self + 0x1c, thing);
    void *const over = in<void *>(button(), 0x3c);
    const float area[4] = {0, 0, (float)((Exact)in<float>(over, 0x84) - in<float>(over, 0x7c)), (float)((Exact)in<float>(over, 0x88) - in<float>(over, 0x80))};
    tell(0x6afd40, button(), area);
    of(0x6b1670, button());
    uint8_t *const its = part_in(thing, NAMED);
    Text says(wide_or_none(in<const uint16_t *>(self, 0xd4)));
    {
        const Text mark(wide_text("%NAME%"));
        Text name;
        put_in(says.block, mark, *ask<const Block *>(its, NAME, &name));
    }
    const Block start = wide_text(""), title = wide_or_none(in<const uint16_t *>(self, 0xf0));
    box_asks(box, says.shared(), title, self + 8, YES_OR_NO, start);
}

// ---- 0x92e910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall ends_face_away(void *, void *piece) {   // (whether what is at one end of it looks the other way from what is at the other)
    g_repeats_zzzz++;
    enum : uint32_t { MIDDLE = 2 };
    alignas(16) Turned one = STRAIGHT, other = STRAIGHT;
    const auto is_at = [piece](Turned &to, uint32_t end) { return tell<uint8_t>(0x5c4eb0, piece, 0u, 0u, &to, 0.5f, end, 0u, 0u, 0u, 0u) != 0; };
    if (!is_at(one, 4) || !is_at(other, 0)) return 0;
    const float *const a = other.rows[MIDDLE], *const b = one.rows[MIDDLE];
    return ((Exact)a[2] * b[2] + (Exact)a[1] * b[1]) + (Exact)a[0] * b[0] < 0;
}

// ---- 0x87c130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *shader(const char *name) {
    enum : uint32_t { SHADERS = 0x13d0e04 };
    const Text its(made_by(0xbcfb10, name));
    return tell<void *>(0xbdf160, at<void *>(SHADERS), &its);
}
uint8_t *__thiscall shapes_begun(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzz++;
    enum : uint32_t { RED = 0xffff0000, KINDS = 0x130bb48 };
    static const uint32_t TABLES[][2] = {{0, 0xf78f18}, {4, 0xf78f10}};
    tell(0xcd2b30, self + 4, at(LISTENERS));
    tables_set(self, TABLES);
    nothing_at(self, 0xc, 0x18);
    tell(0x403f30, self + 0x1c, "ShapeBlueprint", (uint32_t)KINDS, 1u);
    nothing_at(self, 0x3c, 0x44);
    in(self, 0x4c) = 0;
    in(self, 0x50) = RED;
    in(self, 0x54) = ~0u;
    ::made_known(maker, 0x1310f10, 0x1400128, 4);
    in<void *>(self, 0x38) = shader("ShapeNormalEdge");
    in<void *>(self, 0x48) = shader("TerrainTileBlueprint");
    return self;
}

// ---- 0xac8900 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colour_marks_made(uint8_t *self) {   // a button for each colour that there is
    g_repeats_zzzz++;
    enum : uint32_t { MAKES = 0xf4, STAYS_ON_TOP = 6 };
    struct Mark { float at; Reference colour; };
    void **&buttons = in<void **>(self, 0xe8);
    self[0xf0] = 1;
    of(0xac7d90, self);
    const auto colours = [self] { return in<void *>(self, 0xe0); };
    const int32_t many = in<int32_t>(colours(), 0x4c);
    if (buttons) {
        memory_free_aligned(buttons);
        buttons = nullptr;
    }
    if (many) buttons = (void **)several(many * 4);
    in(self, 0xec) = many;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const colour = in<Mark *>(colours(), 0x40)[i].colour.its<COLOUR>();
        void *const made = ask<void *>(in<void *>(self, 0xe4), MAKES, colour, i);
        buttons[i] = made;
        tell(0x6b1330, buttons[i], (uint32_t)STAYS_ON_TOP, self);
    }
    of(0xac7b20, self);
    self[0xf0] = 0;
}

// ---- 0xae62a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall album_ended(uint8_t *self) {   // (each photo in it is in one album less)
    g_repeats_zzzz++;
    static const uint32_t TABLES[][2] = {{0, 0xf957f8}, {4, 0xf957f4}};
    tables_set(self, TABLES);
    for (int32_t i = 0; i < in<int32_t>(self, 0x44); i++)
        if (uint8_t *const photo = one_of(self, 0x40, i).its<PHOTO>()) in(photo, 0x78)--;
    array_ended(self, 0x40, sizeof(Reference), 0x4785f0);
    in(self, 0x44) = 0;
    array_ended(self, 0x48, 4, 0x4012e0);
    of(0x800940, self);
}

// ---- 0x56a400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_no_longer_first(uint8_t *self, void *car) {
    g_repeats_zzzz++;
    enum : uint32_t { DOES = 0x34, STOPS = 0x35, STANDS = 5, RUNS = 0xd };
    if (other<CAR>(self, 0x23c) != car) return;
    kept_anew(self + 0x23c, 0xf36f64, nullptr, 0x510800);
    ask(self, DOES, in(self, 0x60) == STOPS ? (uint32_t)STANDS : (uint32_t)RUNS);
}

// ---- 0xba4030 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall fence_put_around(uint8_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom) {   // the squares that were of the one before are of the new one
    g_repeats_zzzz++;
    enum : uint32_t { ALL = 0x13d05e0, FENCE_SIZE = 0xb8, HAS_CHANGED = 0x79, IS_FENCED = 1 };
    struct Square { int32_t whose; uint32_t unknown[4]; uint8_t unknown14, flags, unknown16[2]; };
    static_assert(sizeof(Square) == 0x18 && __builtin_offsetof(Square, flags) == 0x15);
    const auto fence = [self] { return other<FENCE>(self, 0xb0); };
    if (!fence()) {
        if (!at(ALL)) {
            void *const room = memory(0xc);
            at<void *>(ALL) = room ? of<void *>(0xba5e40, room) : nullptr;
        }
        kept_anew(self + 0xb0, 0xf9c950, of<void *>(0xba4d80, at<void *>(ALL)), 0xb956f0);
    }
    int32_t &now = in<int32_t>(self, 0xac);
    const int32_t was = now;
    if (was >= 0) in<uint8_t *>(self, 0x74)[was * FENCE_SIZE + HAS_CHANGED] = 1;
    now = tell<int32_t>(0xba3f20, self, fence());
    tell(0xb9d510, self, left, top, right, bottom);
    for (int32_t x = left; x <= right; x++)
        for (int32_t y = top; y <= bottom; y++) {
            Square &square = in<Square *>(self, 0x6c)[in<int32_t>(self, 0x64) * y + x];
            if ((square.whose < 0 || square.whose == was) && square.flags & IS_FENCED) square.whose = now;
        }
    if (was >= 0) tell(0xb9c920, self, was);
    tell(0xb98870, self, left - 1, top - 1, right + 1, bottom + 1);
}

// ---- 0xae50f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall photo_kept(uint8_t *self, void *photo, const Block *name) {   // in place of the same one, or after all of them
    g_repeats_zzzz++;
    const int32_t many = in<int32_t>(self, 4);
    const auto named = [self, name](int32_t i) { text_shared(in<Block *>(self, 8)[i], *name); };
    const auto has_no_name = [name] {
        const Text none(wide_text(""));
        return is_same(*(const Text *)name, none);
    };
    bool is_there = false;
    for (int32_t i = 0; i < many; i++) {
        const auto one = [self, i] { return one_of(self, 0, i).its<PHOTO>(); };
        if (!one() || !photo || !tell<uint8_t>(0xae0980, one(), photo)) continue;
        if (!has_no_name()) named(i);
        is_there = true;
    }
    if (is_there) return;
    tell(0xae4fe0, self, many + 1);
    tell(0x460f20, self + 8, many + 1);
    kept_anew<true>((uint8_t *)&one_of(self, 0, many), 0xf956f4, photo, 0xae1620);
    named(many);
}

// ---- 0xcc3160 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall picture_coloured(uint32_t *to, int32_t size, const uint8_t *from, const uint8_t *how_clear, const uint32_t *colours, uint32_t first, uint32_t second, uint32_t third, uint32_t is_changed) {   // a square one, a third of its colours for each of what can be painted anew
    g_repeats_zzzz++;
    enum : uint32_t { EACH = 85, PARTS = 3, SOLID = 0xff000000 };
    uint32_t all[1 + PARTS * EACH];
    all[0] = colours[0];
    const uint32_t anew[PARTS] = {first, second, third};
    for (uint32_t part = 0; part < PARTS; part++) {
        const uint32_t begins = 1 + part * EACH;
        const uint32_t *const its = is_changed >> part & 1 ? ((const uint32_t *(__fastcall *)(uint32_t, uint32_t))0xcc4d20)(part, anew[part]) : colours + begins;
        for (uint32_t i = 0; i < EACH; i++) all[begins + i] = its[i];
    }
    for (uint32_t *const end = to + size * size; to < end; to++) *to = all[*from++] | (how_clear ? (uint32_t)*how_clear++ << 24 : (uint32_t)SOLID);
}

// ---- 0x5db080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall joint_begun(uint8_t *self, void *track, uint32_t of_what, uint8_t *piece, uint8_t is_left, uint32_t is_whole) {   // one side of a piece, from the one before to the one after
    g_repeats_zzzz++;
    enum : uint32_t { AT_THE_END = 0x847530, PUTS = 0x5dad90, FREE_END = 2 };
    if (is_whole) {
        in(self, 4) = 0xf3f768;
        in(self, 0x18) = 0;
    }
    in(self, 0) = 0xf3f764;
    in<void *>(self, 8) = track;
    in(self, 0xc) = of_what;
    in<void *>(self, 0x10) = piece;
    self[0x14] = is_left;
    alignas(16) Turned after, before;
    of(0xbc51e0, &after);
    of(0xbc51e0, &before);
    const uint32_t left = is_left != 0;
    struct Ends { uint32_t first, second; } one, other_one;
    const auto found = [piece](Turned &to, uint8_t *beside, uint32_t its_end) {   // (whether there is another piece there)
        const bool is = beside && beside != piece;
        if (is) tell(AT_THE_END, beside + 0x40, its_end, &to);
        else tell(AT_THE_END, piece + 0x40, 1 - its_end, &to);
        return is;
    };
    if (found(after, piece_after(piece), 0)) one.first = left, other_one.first = 0;
    else one.first = FREE_END + left, other_one.first = FREE_END;
    if (found(before, piece_before(piece), 1)) one.second = !left, other_one.second = 0;
    else one.second = FREE_END + !left, other_one.second = FREE_END;
    for (const Ends &ends : (const Ends[]){one, other_one}) tell(PUTS, track, self, &after, &before, piece, ends.first, ends.second, piece);
    return self;
}

// ---- 0x6f5880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall small_window_closed(uint8_t *self) {
    g_repeats_zzzz++;
    enum : uint32_t { WINDOW = 0x1306154, OPENS_IT = 0x130abd4 };
    const auto window = [self] { return other<WINDOW>(self, 0x84); };
    if (!window()) return;
    void *const was = window();
    refers_to_none(self + 0x84);
    if (object_of(self + 0x70)) {
        in(inside(part_of(self + 0x74, OPENS_IT), 0x5c0), 0) = 0;
        singleton(0x7f8530);
    }
    of(0x6f22f0, self);
    deleted(was);
}

// ---- 0x4a6ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall firework_show_ended(uint8_t *self) {
    g_repeats_zzzz++;
    enum : uint32_t { IS_KNOWN = 1, SHOWS = 0x12f4b1c };
    static const uint32_t TABLES[][2] = {{0, 0xf309bc}, {4, 0xf309b8}, {0x40, 0xf309a0}, {0xb0, 0xf30980}};
    tables_set(self, TABLES);
    unlink((Node *)(self + 0x1d0));
    of(0x981350, self + 0x40);
    if (in(self, 0x2c) & IS_KNOWN) tell(0xbe8230, at<uint8_t *>(SHOWS) + 0xc, self + 0xb4, 0u);
    for (int32_t i = 0; i < in<int32_t>(self, 0x1c8); i++) deleted(one_of(self, 0x1c4, i).its<FIREWORK>());
    array_ended(self, 0x1c4, sizeof(Reference), 0x4a47a0);
    in(self, 0x1c8) = 0;
    for (uint32_t text = 0x1a0; text >= 0xc0; text -= 0x1c) of(0xbd1880, self + text);
    of(0x4a35b0, self + 0xb4);
    of(0x981fd0, self + 0x40);
    of(0x800940, self);
}

// ---- 0x9933f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mark_between(uint8_t *self, void *colour, uint8_t *one, int32_t which, uint8_t *other_one, int32_t other_which, float between) {   // so far from one, so far from another
    g_repeats_zzzz++;
    enum : uint32_t { MARKED = 0x1341344 };
    struct Mark { float at, size; uint32_t colour[7]; float least; };
    static_assert(sizeof(Mark) == 0x28);
    const auto marks_of = [](uint8_t *kept) { return part_in(reference(kept, 4).its<COLOUR>(), MARKED); };
    uint8_t *const first = marks_of(one), *const second = marks_of(other_one);
    if (!first || !second) return;
    int32_t &many = in<int32_t>(self, 0x48);
    if (many >= in<int32_t>(self, 0x44)) tell(0x991af0, self + 0x40, many * 2);
    const auto last = [&]() -> Mark & { return in<Mark *>(self, 0x40)[many]; };
    {
        Lent its;
        tell(0x41f760, &its, colour);
        tell(0x733a90, &last().colour, &its);
    }
    const Exact rest = (Exact)1 - between;
    const Mark &from = in<const Mark *>(first, 0x40)[which], &to = in<const Mark *>(second, 0x40)[other_which];
    last().size = (float)(rest * from.size + (Exact)between * to.size);
    last().at = (float)((Exact)between * to.at + rest * from.at);
    in(&last(), 0x24) = 0x3424e9d9;   // (hardly any)
    many++;
}

// ---- 0x8250f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall text_line_made(uint8_t *self) {
    g_repeats_zzzz++;
    enum : uint32_t { MAKER = 0x130b59c };
    static const uint32_t TABLES[][2] = {{0, 0xf76690}, {4, 0xf76678}};
    void *const room = memory(0xdc);
    if (!room) return nullptr;
    const uint32_t what = in(self, 0x4c), how = in(self, 0x40);
    {
        Text name;
        const Block *const its = tell<const Block *>(0x41c740, &name, at(MAKER));
        tell(0x63b780, room, at(MAKER), its, how);
    }
    in(room, 0xd8) = what;
    tables_set(room, TABLES);
    at<uint8_t *>(MAKER)[4] = 1;
    return room;
}

// ---- 0xc6ac40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void light_begun(uint8_t *self, const void *name, uint32_t kind, uint32_t table) {
    tell(0xc65f20, self, name, kind);
    uint8_t *const first = self + 0xb0, *const last = self + 0xbc;   // a list with nothing in it, its own beginning and end
    nothing_at(self, 0xb4, 0xc4);
    in<void *>(first, 0) = last;
    in<void *>(first, 0x10) = first;
    in<float>(self, 0xc8) = 0.04f;
    in(self, 0) = table;
    in(self, 0xd0) = 0;
}
uint8_t *__thiscall glow_begun(uint8_t *self, const void *name) {   // with another behind it
    g_repeats_zzzz++;
    enum : uint32_t { GREY = 0xff606060 };
    light_begun(self, name, 0x80, 0xfb8790);
    in(self, 0xd4) = in(self, 0xdc) = in(self, 0xe4) = in(self, 0xf4) = 0;
    in<float>(self, 0xd8) = 1;
    in(self, 0xe0) = GREY;
    uint8_t *const room = (uint8_t *)memory(0xe0);
    if (room) {
        Text none;
        tell(0xbd05b0, &none, 0u);
        light_begun(room, &none, 0x84, 0xfb82a8);
        in<void *>(self, 0xf0) = room;
    } else in(self, 0xf0) = 0;
    tell(0xc67710, self, in(self, 0xf0));
    return self;
}

// ---- 0xa3f580 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall old_ride_named(uint8_t track, uint8_t vehicle, uint32_t *how) {   // what the first game's rides are in this one
    g_repeats_zzzz++;
    struct Old { uint8_t track, vehicle, unknown2[10]; const char *name, *its_vehicle; uint32_t how; };
    static_assert(sizeof(Old) == 0x18);
    enum : uint32_t { FIRST = 0xf8a420, END = 0xf8afa8, LOG = 0x13428d4 };
    const Old *its = &at<const Old>(FIRST);
    const Old *const end = &at<const Old>(END);
    while (its < end && (its->track != track || its->vehicle != vehicle)) its++;
    void *const log = at<void *>(LOG);
    char line[0x400];
    if (its == end) {
        if (log) {
            print(line, "No match for RCT1 ( Track %d Vehicle %d )", (uint32_t)track, (uint32_t)vehicle);
            tell(0xa3e960, at<void *>(LOG), line);
        }
        return nullptr;
    }
    if (log) {
        print(line, "Creating RCT1 ( Track %d Vehicle %d ) as ( Track '%s' Vehicle '%s' )", (uint32_t)track, (uint32_t)vehicle, its->name, its->its_vehicle);
        tell(0xa3e860, at<void *>(LOG), line);
    }
    *how = its->how;
    const Text its_vehicle(wide_or_none(its->its_vehicle)), name(wide_or_none(its->name));
    return of<void *>(0xa3efe0, &name, &its_vehicle);
}

// ---- 0xa8b690 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_thing_kept(uint8_t *self, void *thing) {   // once, where nothing is any more or after all of them
    g_repeats_zzzz++;
    enum : uint32_t { POOL_THING = 0x13cde74, ALL = 0xcc, MANY = 0xd0 };
    if (!thing) return;
    const auto many = [self] { return in<int32_t>(self, MANY); };
    int32_t place = -1;
    for (int32_t i = 0; i < many(); i++) {
        const auto one = [self, i] { return one_of(self, ALL, i).its<POOL_THING>(); };
        if (one() == thing) return;
        if (place < 0 && !one()) place = i;
    }
    if (place < 0) {
        place = many();
        tell(0xa8aea0, self + ALL, place + 1);
    }
    kept_anew<true>((uint8_t *)&one_of(self, ALL, place), 0xf8fb8c, thing, 0xa7b900);
}

// ---- 0x6e4cd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall escaped_said(uint8_t *self, Block *to, int32_t which) {
    g_repeats_zzzz++;
    enum : uint32_t { SO_FAR = 0x68 };
    if (which) return tell(0x6d6ca0, self, to, which - 1), to;
    if (!self[0x80] && self[0x54]) {
        *to = wide_text("");
        return to;
    }
    Text says;
    {
        const Text space(wide_text(" "));
        const GameTextRef form("EscapedAnimalsCondition_Current");
        ((void(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&says.block, form.chars, &space.block);
    }
    {
        char digits[0x18];
        print(digits, "%d", whole(ask<Exact>(self, SO_FAR)));
        const Text many(wide_text(digits)), mark(wide_text("#"));
        put_in(says.block, mark, many.block);
    }
    *to = says.shared();
    return to;
}

// ---- 0x6435f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall letters_made_smaller(uint8_t *self) {   // when its words are too wide for it, and smaller still
    g_repeats_zzzz++;
    enum : uint32_t { MEASURES = 0x12f84c8, SAYS = 0xf4, NORMAL = 0x1301cf8, NORMAL_SIZE = 0x1303914, SMALL = 0x12ff5e4, SMALL_SIZE = 0x1301e2c, SMALLEST = 0x13037d8, SMALLEST_SIZE = 0x1302bd8 };
    struct Size { float wide, high; };
    const auto is_too_wide = [self](uint32_t letters, uint32_t size) {
        Size its;
        {
            Text says;
            const Block *const words = ask<const Block *>(self, SAYS, &says);
            const uint32_t how_big = at(size), kind = at(letters);
            if (!at(MEASURES)) {
                void *const room = memory(0x38);
                if (room) of(0x699ea0, room);
            }
            tell(0x692710, at<void *>(MEASURES), &its, words, kind, how_big, how_big, 0u);
        }
        return (Exact)in<float>(self, 0x84) - in<float>(self, 0x7c) < its.wide;
    };
    const auto set = [self](uint32_t letters, uint32_t size) {
        tell(0xbd14e0, self + 0xec, letters);
        in(self, 0xe4) = in(self, 0xe8) = at(size);
    };
    if (!is_too_wide(NORMAL, NORMAL_SIZE)) return;
    if (is_too_wide(SMALL + 8, SMALL_SIZE)) set(SMALLEST, SMALLEST_SIZE);
    else set(SMALL, SMALL_SIZE);
}

// ---- 0x7cd220 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall does_and_says(uint8_t *self, uint32_t what, uint32_t first) {   // (told only when it is something else to say)
    g_repeats_zzzz++;
    Block &said = in<Block>(self, 0x2a0);
    const auto is_followed = [self] { return self[0x29e] != 0; };
    const auto says = [self](Text &room) -> const Block & { return *tell<const Block *>(0x7c9c60, self, &room); };
    if (is_followed()) {
        Text now;
        text_shared(said, says(now));
    }
    in(self, 0x190) = what;
    in(self, 0x194) = first;
    if (!is_followed()) return;
    Text now;
    says(now);
    if (is_same(now, *(const Text *)&said)) return;
    text_shared(said, now.block);
    of(0x6206f0, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x760650[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x88, 0x07, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZ::LeavesOrLooks", 0x760650, first_0x760650, (&leaves_or_looks), &g_repeats_zzzz);
static const uint8_t first_0xb72370[] = {0x6a, 0xff, 0x68, 0x38, 0x75, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::LastAnimalShown", 0xb72370, first_0xb72370, (&last_animal_shown), &g_repeats_zzzz);
static const uint8_t first_0xb725a0[] = {0x6a, 0xff, 0x68, 0x58, 0x75, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::NextAnimalShown", 0xb725a0, first_0xb725a0, (&next_animal_shown), &g_repeats_zzzz);
static const uint8_t first_0x5a8a80[] = {0x56, 0x8b, 0xf1, 0x83, 0xc8, 0xff, 0x57, 0x8b, 0xbe, 0xb0, 0x06, 0x00, 0x00, 0x85};
REWRITE("RepeatsZZZZ::AnyTrainFirst", 0x5a8a80, first_0x5a8a80, (&any_train_first), &g_repeats_zzzz);
static const uint8_t first_0x9ffff0[] = {0x6a, 0xff, 0x68, 0x62, 0x84, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::LightsBegun", 0x9ffff0, first_0x9ffff0, (&lights_begun), &g_repeats_zzzz);
static const uint8_t first_0xc17ec0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xbe, 0xf9, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZ::FileOpened", 0xc17ec0, first_0xc17ec0, (&file_opened), &g_repeats_zzzz);
static const uint8_t first_0x9af320[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x38, 0x1c, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZ::FireworkFollowed", 0x9af320, first_0x9af320, (&firework_followed), &g_repeats_zzzz);
static const uint8_t first_0xc55800[] = {0x6a, 0xff, 0x68, 0x93, 0x21, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::ProxyBegun", 0xc55800, first_0xc55800, (&proxy_begun), &g_repeats_zzzz);
static const uint8_t first_0x589440[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x01, 0x11, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZ::KindNamed", 0x589440, first_0x589440, (&kind_named), &g_repeats_zzzz);
static const uint8_t first_0xb570b0[] = {0x6a, 0xff, 0x68, 0x9b, 0x64, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::AnimalThingEnded", 0xb570b0, first_0xb570b0, (&animal_thing_ended), &g_repeats_zzzz);
static const uint8_t first_0x6419f0[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x85, 0xc0, 0x53, 0x56, 0x57, 0x89, 0x4c};
REWRITE("RepeatsZZZZ::SceneryTakenFrom", 0x6419f0, first_0x6419f0, (&scenery_taken_from), &g_repeats_zzzz);
static const uint8_t first_0xa067b0[] = {0x6a, 0xff, 0x68, 0xa6, 0x8c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::DisplaysBegun", 0xa067b0, first_0xa067b0, (&displays_begun), &g_repeats_zzzz);
static const uint8_t first_0x9f02f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZ::FliesAlong", 0x9f02f0, first_0x9f02f0, (&flies_along), &g_repeats_zzzz);
static const uint8_t first_0xa62f90[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x08, 0x8d, 0x46, 0x10, 0x3b, 0xc8, 0x75, 0x1a, 0x8b};
REWRITE("RepeatsZZZZ::CameraSet", 0xa62f90, first_0xa62f90, (&camera_set), &g_repeats_zzzz);
static const uint8_t first_0xb32420[] = {0x6a, 0xff, 0x68, 0x83, 0x2e, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::DoesItAgain", 0xb32420, first_0xb32420, (&does_it_again), &g_repeats_zzzz);
static const uint8_t first_0x81d1c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x71, 0xe2, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZ::Breaks", 0x81d1c0, first_0x81d1c0, (&breaks), &g_repeats_zzzz);
static const uint8_t first_0x5eced0[] = {0x6a, 0xff, 0x68, 0x90, 0x65, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::OnTrackEnded", 0x5eced0, first_0x5eced0, (&on_track_ended), &g_repeats_zzzz);
static const uint8_t first_0x79c950[] = {0x51, 0xa1, 0xcc, 0x6b, 0x30, 0x01, 0x2b, 0x05, 0xd8, 0x6b, 0x30, 0x01, 0x0f, 0x84};
REWRITE("RepeatsZZZZ::OneLookedAfter", 0x79c950, first_0x79c950, (&one_looked_after), &g_repeats_zzzz);
static const uint8_t first_0x66ce00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x06, 0x7a, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZ::PictureShown", 0x66ce00, first_0x66ce00, (&picture_shown), &g_repeats_zzzz);
static const uint8_t first_0x8b8ca0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa3, 0x5d, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZ::LooksAtAny", 0x8b8ca0, first_0x8b8ca0, (&looks_at_any), &g_repeats_zzzz);
static const uint8_t first_0xb8c730[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x78, 0x8e, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZ::AnimalBornAt", 0xb8c730, first_0xb8c730, (&animal_born_at), &g_repeats_zzzz);
static const uint8_t first_0x5173d0[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xf1, 0x8d, 0x8e, 0x90, 0x01, 0x00, 0x00, 0xe8};
REWRITE("RepeatsZZZZ::CarStillAgain", 0x5173d0, first_0x5173d0, (&car_still_again), &g_repeats_zzzz);
static const uint8_t first_0xc1bff0[] = {0x6a, 0xff, 0x68, 0x71, 0xfd, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::FactsSaid", 0xc1bff0, first_0xc1bff0, (&facts_said), &g_repeats_zzzz);
static const uint8_t first_0x741a30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa8, 0xde, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZ::AnimalGoneFrom", 0x741a30, first_0x741a30, (&animal_gone_from), &g_repeats_zzzz);
static const uint8_t first_0x61fc00[] = {0x51, 0x55, 0x8b, 0xe9, 0xf6, 0x45, 0x2c, 0x01, 0x75, 0x05, 0xe8, 0x51, 0x0c, 0x1e};
REWRITE("RepeatsZZZZ::LastOnesTaken", 0x61fc00, first_0x61fc00, (&last_ones_taken), &g_repeats_zzzz);
static const uint8_t first_0x51e990[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x98, 0xa3, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZ::CarSpeaks", 0x51e990, first_0x51e990, (&car_speaks), &g_repeats_zzzz);
static const uint8_t first_0xcae150[] = {0x6a, 0xff, 0x68, 0x44, 0x59, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::PathStraightened", 0xcae150, first_0xcae150, (&path_straightened), &g_repeats_zzzz);
static const uint8_t first_0xb33d10[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6b, 0x32, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZ::FileHeld", 0xb33d10, first_0xb33d10, (&file_held), &g_repeats_zzzz);
static const uint8_t first_0x577bd0[] = {0x51, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x14, 0x8b, 0xf1, 0x8b, 0xcf, 0xe8, 0xff};
REWRITE("RepeatsZZZZ::TrainSetOff", 0x577bd0, first_0x577bd0, (&train_set_off), &g_repeats_zzzz);
static const uint8_t first_0x781910[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0xbc, 0x01, 0x00, 0x00, 0x84};
REWRITE("RepeatsZZZZ::GroupEats", 0x781910, first_0x781910, (&group_eats), &g_repeats_zzzz);
static const uint8_t first_0x98a870[] = {0x6a, 0xff, 0x68, 0x4f, 0xdd, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::ShowNamed", 0x98a870, first_0x98a870, (&show_named), &g_repeats_zzzz);
static const uint8_t first_0xb1ad70[] = {0x6a, 0xff, 0x68, 0xe8, 0x15, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::AnimalFollows", 0xb1ad70, first_0xb1ad70, (&animal_follows), &g_repeats_zzzz);
static const uint8_t first_0x7816f0[] = {0x6a, 0xff, 0x68, 0x27, 0x1f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::GroupGoesToSaid", 0x7816f0, first_0x7816f0, (&group_goes_to_said), &g_repeats_zzzz);
static const uint8_t first_0xa35f80[] = {0x6a, 0xff, 0x68, 0xf6, 0xd6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::ItemProfitShown", 0xa35f80, first_0xa35f80, (&item_profit_shown), &g_repeats_zzzz);
static const uint8_t first_0x5bb860[] = {0x6a, 0xff, 0x68, 0x98, 0x49, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::StallLineEmptied", 0x5bb860, first_0x5bb860, (&stall_line_emptied), &g_repeats_zzzz);
static const uint8_t first_0x537840[] = {0x6a, 0xff, 0x68, 0x46, 0xb4, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::LampsChanged", 0x537840, first_0x537840, (&lamps_changed), &g_repeats_zzzz);
static const uint8_t first_0xb71bc0[] = {0x6a, 0xff, 0x68, 0x4c, 0x74, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::AnimalSaleAsked", 0xb71bc0, first_0xb71bc0, (&animal_sale_asked), &g_repeats_zzzz);
static const uint8_t first_0x485c10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x76, 0xe5, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZ::ShapeMoved", 0x485c10, first_0x485c10, (&shape_moved), &g_repeats_zzzz);
static const uint8_t first_0xcc04e0[] = {0x6a, 0xff, 0x68, 0xd8, 0x65, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::ScriptRead", 0xcc04e0, first_0xcc04e0, (&script_read), &g_repeats_zzzz);
static const uint8_t first_0x8b4f90[] = {0x6a, 0xff, 0x68, 0x33, 0x59, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::CapacityRead", 0x8b4f90, first_0x8b4f90, (&capacity_read), &g_repeats_zzzz);
static const uint8_t first_0x4842e0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x4c, 0xe4, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZ::ThingAskedAbout", 0x4842e0, first_0x4842e0, (&thing_asked_about), &g_repeats_zzzz);
static const uint8_t first_0x92e910[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x8c, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZ::EndsFaceAway", 0x92e910, first_0x92e910, (&ends_face_away), &g_repeats_zzzz);
static const uint8_t first_0x87c130[] = {0x6a, 0xff, 0x68, 0x52, 0x37, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::ShapesBegun", 0x87c130, first_0x87c130, (&shapes_begun), &g_repeats_zzzz);
static const uint8_t first_0xac8900[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xf1, 0x57, 0xc6, 0x86, 0xf0, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZ::ColourMarksMade", 0xac8900, first_0xac8900, (&colour_marks_made), &g_repeats_zzzz);
static const uint8_t first_0xae62a0[] = {0x6a, 0xff, 0x68, 0x0e, 0xc1, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::AlbumEnded", 0xae62a0, first_0xae62a0, (&album_ended), &g_repeats_zzzz);
static const uint8_t first_0x56a400[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0xf2, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZ::CarNoLongerFirst", 0x56a400, first_0x56a400, (&car_no_longer_first), &g_repeats_zzzz);
static const uint8_t first_0xba4030[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x23, 0xad, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZ::FencePutAround", 0xba4030, first_0xba4030, (&fence_put_around), &g_repeats_zzzz);
static const uint8_t first_0xae50f0[] = {0x6a, 0xff, 0x68, 0xbb, 0xbf, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::PhotoKept", 0xae50f0, first_0xae50f0, (&photo_kept), &g_repeats_zzzz);
static const uint8_t first_0xcc3160[] = {0x55, 0x8b, 0xec, 0x81, 0xec, 0x28, 0x04, 0x00, 0x00, 0x57, 0x51, 0x8d, 0xbd, 0xd8};
REWRITE("RepeatsZZZZ::PictureColoured", 0xcc3160, first_0xcc3160, (&picture_coloured), &g_repeats_zzzz);
static const uint8_t first_0x5db080[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZ::JointBegun", 0x5db080, first_0x5db080, (&joint_begun), &g_repeats_zzzz);
static const uint8_t first_0x6f5880[] = {0x51, 0x8a, 0x81, 0x9c, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57, 0x8d, 0xb9, 0x84};
REWRITE("RepeatsZZZZ::SmallWindowClosed", 0x6f5880, first_0x6f5880, (&small_window_closed), &g_repeats_zzzz);
static const uint8_t first_0x4a6ac0[] = {0x6a, 0xff, 0x68, 0x29, 0x0f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::FireworkShowEnded", 0x4a6ac0, first_0x4a6ac0, (&firework_show_ended), &g_repeats_zzzz);
static const uint8_t first_0x9933f0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x18, 0xe9, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZ::MarkBetween", 0x9933f0, first_0x9933f0, (&mark_between), &g_repeats_zzzz);
static const uint8_t first_0x8250f0[] = {0x6a, 0xff, 0x68, 0xec, 0xec, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::TextLineMade", 0x8250f0, first_0x8250f0, (&text_line_made), &g_repeats_zzzz);
static const uint8_t first_0xc6ac40[] = {0x6a, 0xff, 0x68, 0x0c, 0x2f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::GlowBegun", 0xc6ac40, first_0xc6ac40, (&glow_begun), &g_repeats_zzzz);
static const uint8_t first_0xa3f580[] = {0x6a, 0xff, 0x68, 0x12, 0xe9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::OldRideNamed", 0xa3f580, first_0xa3f580, (&old_ride_named), &g_repeats_zzzz);
static const uint8_t first_0xa8b690[] = {0x6a, 0xff, 0x68, 0x38, 0x52, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::PoolThingKept", 0xa8b690, first_0xa8b690, (&pool_thing_kept), &g_repeats_zzzz);
static const uint8_t first_0x6e4cd0[] = {0x6a, 0xff, 0x68, 0xc4, 0x55, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::EscapedSaid", 0x6e4cd0, first_0x6e4cd0, (&escaped_said), &g_repeats_zzzz);
static const uint8_t first_0x6435f0[] = {0x6a, 0xff, 0x68, 0x46, 0x1e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::LettersMadeSmaller", 0x6435f0, first_0x6435f0, (&letters_made_smaller), &g_repeats_zzzz);
static const uint8_t first_0x7cd220[] = {0x6a, 0xff, 0x68, 0x70, 0x81, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZ::DoesAndSays", 0x7cd220, first_0x7cd220, (&does_and_says), &g_repeats_zzzz);
