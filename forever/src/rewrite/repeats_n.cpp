// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the parts a guest is put
// together from, a film found for the screen there is, coasters looked for on other disks, the music list written out, a ride's stations
// told of, visitors joining a queue and leaving it, where a ride's ways in are, a camera's views moved on, and others.
#include "exact_math.h"
#include "game_text.h"
#include "growing_text.h"
#include "in_place_call.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_n;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void ended(void *thing) { if (thing) ask(thing, 0, 1u); }
void freed(void *room) { ((void(__cdecl *)(void *))0xbce000)(room); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block *joined_bytes(const Block &first, Block *to, const Block *second) { return tell<Block *>(0xbd12c0, (void *)&first, to, second); }   // (the second in bytes)
template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))function)(thing); }
uint8_t *part_in(void *object, uint32_t id) {   // another part of the same object
    void *handle[4] = {nullptr, nullptr, nullptr, object};
    return (uint8_t *)find_interface((uint8_t *)handle, (const int32_t *)id);
}
uint8_t *ready(uint8_t *window) {
    if (!(window[0x2c] & 1)) of(0x800860, window);
    return window;
}
void refers_to_nothing(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}
void reference_gone(uint8_t *reference) {
    field(reference, 0) = 0xf26ae0;
    forget(reference);
}
uint8_t *the_park() {
    uint8_t *const park = at<uint8_t *>(0x1305dd8);
    return park ? park : singleton<uint8_t *>(0x6c1da0);
}
struct Bytes : Text {   // the same text in bytes
    explicit Bytes(const Block &from) { tell(0xbd01c0, &block, &from); }
};
struct Files {   // those of a kind in a folder
    uint32_t unknown;
    void *it;
    Files(const Block &folder, const char *kind) {
        const Text every(made_by(0xbcfb10, kind));
        const Bytes in(folder);
        tell(0xbe5570, this, &in.block, &every.block);
    }
    ~Files() { of(0xbe47b0, this); }
    bool more() { return ask<uint8_t>(it, 4) != 0; }
    void next() { ask(it, 8); }
    bool is_folder() { return ask<uint8_t>(it, 0x10) != 0; }
    Block *name(Block *to) { return tell<Block *>(0x4042d0, this, to); }
};
struct FileName : Text {
    explicit FileName(Files &files) { files.name(&block); }
};
struct Copied : Text {   // (from a text in bytes)
    explicit Copied(const Block &from) { tell(0xbcfef0, &block, &from); }
};

// ---- a file window opened for a flying camera's route --------------------------------------------------------------------------
struct WindowName {   // one of the game's own texts, looked for as windows do
    uint32_t room[17];
    const void *found;
    explicit WindowName(const char *name) { found = tell<const void *>(0x41cb90, room, name, 0x1303cfcu, 1u); }
    ~WindowName() { of(0xbd1880, room); }
};
void *file_window(const char *title, const char *said, uint32_t saves, void *whose) {
    void *const room = memory(0x304);
    if (!room) return nullptr;
    const Text heading(wide_text(title)), kind(wide_text("fcr")), first(wide_text(""));
    const WindowName words(said);
    return tell<void *>(0x45bb70, room, 0u, 0u, &first.block, &kind.block, whose, saves, &heading.block, words.found);
}
uint8_t __thiscall route_window_told(uint8_t *self, uint32_t what, uint8_t *which) {
    g_repeats_n++;
    enum : uint32_t { PRESSED = 0x14, CHANGED = 0x15 };
    uint8_t *const route = field<uint8_t *>(self, 0x148);
    const auto is = [=](uint32_t place) { return which == field<uint8_t *>(self, place); };
    if (what == CHANGED && is(0x118) && route) {
        ended(field<void *>(route, 0xdc));
        return 1;
    }
    if (what == PRESSED) {
        if (is(0x114)) {   // (a new one)
            void *const room = memory(0x68);
            uint8_t *const made = room ? tell<uint8_t *>(0x9f4810, room, 0u, 0u, 0u) : nullptr;
            tell(0x9ed9c0, made, wide_text("temp00"));
            tell(0x9ed8c0, self, ready(made));
            return 1;
        }
        const bool saves = !is(0x140);
        if (!saves || is(0x144)) {
            if (saves && !(route && field(route, 0xdc))) return 1;
            void *const window = saves ? file_window("Save Flying Camera Route", "File_SaveGame", 1, self + 0x110) : file_window("Load Flying Camera Route", "File_LoadGame", 0, self + 0x110);
            tell(0x6b1330, window, 4u, at(0x12f83f0));
            return 1;
        }
    }
    return tell<uint8_t>(0x659c10, self, what, which);
}

// ---- a guest's parts read from a file ------------------------------------------------------------------------------------------
uint8_t __fastcall member_read(void *from, uint8_t *to) {
    g_repeats_n++;
    const auto finds = [from](const char *name) {
        const Text text(wide_text(name));
        return tell<uint8_t>(0x497890, from, &text.block);
    };
    const auto reads = [from](Block &text) { return tell(0x497d60, from, &text) != 0; };
    const auto number = [from](uint32_t &value) { if (!tell<uint8_t>(0x497a20, from, &value)) value = 0; };
    const auto is = [](const Block &text, const char16_t *name) { return !tell(0x741ed0, nullptr, &text, &name); };
    const auto one_of = [=](const Block &text, const char16_t *const *names, int32_t count) {
        for (int32_t i = 0; i < count; i++) if (is(text, names[i])) return i;
        return -1;
    };
    static const char16_t *const AGES[] = {u"Child", u"Teenage", u"Adult"}, *const KINDS[] = {u"Male", u"Female"};
    static const char16_t *const PARTS[] = {u"Head", u"Body", u"Legs", u"SwimSuitBody", u"SwimSuitLegs"};
    static const char16_t *const PALETTES[] = {u"Skin", u"UpperClothing", u"LowerClothing", u"UpperSwimSuit", u"LowerSwimSuit"};
    const auto chosen = [&](uint32_t place, const char *name, const char16_t *const *names, int32_t count) {
        field(to, place) = 0;
        if (!finds(name)) return;
        Text text(no_wide_text());
        if (!reads(text.block)) return;
        const int32_t which = one_of(text.block, names, count);
        field(to, place) = which < 0 ? 0 : which;
    };
    const uint8_t found = finds("Member");
    if (!found) return found;
    if (Block &name = *(Block *)to; !reads(name)) {
        let_go(name);
        name = wide_text("");
    }
    if (!of<uint8_t>(0x497980, from)) return found;
    chosen(4, "Type", AGES, 3);
    chosen(8, "SubType", KINDS, 2);
    Text word(no_wide_text());
    while (reads(word.block)) {
        if (is(word.block, u"Part")) {
            Text which(no_wide_text());
            if (!reads(which.block)) continue;
            const int32_t i = one_of(which.block, PARTS, 5);
            if (i >= 0 && reads(field<Block>(to, 0xc + i * 4))) number(field(to, 0x20 + i * 4));
        } else if (is(word.block, u"Palette")) {
            Text which(no_wide_text());
            if (!reads(which.block)) continue;
            const int32_t i = one_of(which.block, PALETTES, 5);
            if (i >= 0) number(field(to, 0x34 + i * 4));
        } else if (is(word.block, u"RideIntensity")) number(field(to, 0x4c));
    }
    of(0x497240, from);
    return found;
}

// ---- whether one of a ride's ways in is at a place -----------------------------------------------------------------------------
uint8_t __thiscall way_in_is_at(uint8_t *self, int32_t x, int32_t y) {
    g_repeats_n++;
    struct Way { int32_t along, across; };
    const auto ride = [self] { return kept_part<0x130bbec>(self + 0xa4); };
    const auto last = [=](uint32_t side) { return field<int32_t>(of<void *>(0x846ae0, ride() + 0x40), side) - 1; };
    const auto ways = [self]() -> uint8_t * { return field<uint8_t *>(self, 0x74); };
    for (int32_t i = 0; i < field<int32_t>(ways(), 0x44); i++) {
        const auto way = [=]() -> const Way & { return field<const Way *>(ways(), 0x48)[i]; };
        int32_t to_x = 0, to_y = 0;
        switch (ask(ride() + 0x40, 0x24)) {   // (as the ride is turned)
        case 0: to_x = way().along, to_y = way().across; break;
        case 1: to_x = way().across, to_y = last(0x14) - way().along; break;
        case 2: to_x = last(0x10) - way().along, to_y = last(0x14) - way().across; break;
        case 3: to_x = last(0x10) - way().across, to_y = way().along; break;
        }
        if (x == field<int32_t>(ride(), 0x64) + to_x && y == field<int32_t>(ride(), 0x68) + to_y) return 1;
    }
    return 0;
}

// ---- something that breaks down made -------------------------------------------------------------------------------------------
uint8_t *__thiscall breakable_made(uint8_t *self, uint8_t *maker, uint32_t b, uint32_t c) {
    g_repeats_n++;
    enum : uint32_t { OWN = 0x130b5f0, FLOAT = 0xf27b18, A_FLOAT = 0xf27b04 };
    static const struct { uint32_t name, type; uint8_t size, at; uint32_t table; } FIELDS[] = {
        {0xf32458, 0xf28db0, 4, 0x60, 0xf28d2c}, {0xf32448, 0xf28d68, 1, 0x5c, 0xf32288}, {0xf32430, FLOAT, 4, 0x70, A_FLOAT},    {0xf32418, FLOAT, 4, 0x64, A_FLOAT},
        {0xf323f8, FLOAT, 4, 0x6c, A_FLOAT},     {0xf323d8, FLOAT, 4, 0x68, A_FLOAT},     {0xf323bc, FLOAT, 4, 0x74, A_FLOAT},    {0xf323ac, 0xf294f8, 8, 0x80, 0xf31ea0},
        {0xf32398, 0xf294a0, 8, 0x94, 0xf3229c}, {0xf32388, FLOAT, 4, 0xb8, A_FLOAT}};
    tell(0x833a40, self, maker, b, c);
    tell(0x4de7d0, self + 0x58, -1.0f, 14.0f);
    tell(0xcd2b30, self + 0xb0, at(0x10ec9e4));
    field(self, 0) = 0xf77020, field(self, 4) = 0xf77018, field(self, 0x58) = 0xf76f78, field(self, 0xb0) = 0xf76f6c;
    field(self, 0xb8) = 0;
    field<Block>(self, 0xbc) = wide_text("UNDEFINED SCENERY ITEM NAME");
    const bool own = !maker;
    if (own) maker = at<uint8_t *>(OWN);
    if (!maker[4]) {
        static const struct { uint32_t kind, at; } PARTS[] = {{0x130b608, 0}, {0x1400128, 0xb0}, {0x12f4f24, 0x58}};
        for (const auto &part : PARTS) {
            uint32_t kind[5];
            tell(0xbecc10, maker, tell(0xbeca40, (uint32_t *)kind, part.kind, part.at));
            tell(0xbec5e0, (uint32_t *)kind);
        }
        if (uint8_t *const saved = part_in(maker, 0x130ac18))
            for (const auto &f : FIELDS) {
                void *const one = memory(0x2c);
                if (one) tell(0x8088c0, one, f.name, f.type, (uint32_t)f.size, (uint32_t)f.at), field(one, 0) = f.table;
                tell(0x8087e0, saved + 0x1c, one);
            }
    }
    if (own) at<uint8_t *>(OWN)[4] = 1;
    return self;
}

// ---- a visitor sent to a queue, or on from it ----------------------------------------------------------------------------------
void __thiscall visitor_sent(uint8_t *self, uint8_t *visitor) {
    g_repeats_n++;
    enum : uint32_t { STATE = 0x190, STEP = 0x194, WAITS = 0x494, TO = 0x1bc, GROUP = 0x1a4, TIRED = 200, GOES = 0x7cd220 };
    const auto group = [self] { return kept_part<0x12f4c64>(self + GROUP + 4); };
    const auto may_join = [=] {
        const uint32_t state = field(visitor, STATE);
        return state == 4 || (field(self, 0x7c) == 0x10 && state == 0x10 && field(visitor, STEP) == 2);
    };
    if (!group() || !may_join()) {
        if (field(self, 0x7c) == 0xb) field(visitor, WAITS) = TIRED;
        forget(visitor + TO);
        uint8_t *const handle = field<uint8_t *>(self, 0x9c);
        field(handle, 8)++;
        refer(visitor + TO, handle);
        tell(GOES, visitor, field(self, 0x7c), field(self, 0x80));
        field(visitor, 0x2b8) = field(self, 0xac);
        return;
    }
    void *const its = group();
    forget(visitor + TO);
    refer(visitor + TO, of<uint8_t *>(0x805700, its));
    field(visitor, WAITS) = TIRED;
    tell(GOES, visitor, 0xbu, of<uint8_t>(0x7732d0, group()) ? 4u : 1u);
    field(visitor, 0x2b8) = field(self, 0x1c0);
    refers_to_nothing(visitor + 0x55c);
    bool all = true;   // (none of them left with this group)
    for (int32_t i = 0; i < field<int32_t>(self, 0x48); i++) {
        uint8_t *const member = part_of(field<uint8_t *>(self, 0x60) + i * 0x14 + 4, 0x130654c);
        const void *const theirs = kept_part<0x12f4c64>(member + 0x560);
        if (theirs == group()) all = false;
    }
    if (all) refers_to_nothing(self + GROUP);
}

// ---- where a car's body is, from its wheels ------------------------------------------------------------------------------------
void __fastcall body_from_wheels(float *to, uint8_t *model) {
    g_repeats_n++;
    void *const bones = model + 8;
    struct Place { float x, y, z; };
    const auto wheel = [bones](const char *name) {
        const Text text(wide_text(name));
        float room[16];
        const float *const its = ask<const float *>(bones, 8, (float *)room, ask(bones, 0, &text.block));
        return Place{its[12], its[13], its[14]};
    };
    const Place front_right = wheel("WheelFR"), front_left = wheel("WheelFL"), back_right = wheel("WheelRR"), back_left = wheel("WheelRL");
    const Exact quarter = 0.25f, half = 0.5f;
    Place middle;
    {
        const Exact x = kept((Exact)front_left.x + front_right.x + back_right.x), y = kept((Exact)front_left.y + front_right.y + back_right.y + back_left.y);
        const Exact z = kept((Exact)front_left.z + front_right.z);
        middle = {kept(kept(x + back_left.x) * quarter), kept(y * quarter), kept((z + back_right.z + back_left.z) * quarter)};
    }
    const auto between = [half](const Place &a, const Place &from_a, const Place &b, const Place &from_b) {   // (of two sides)
        const Exact y = kept((Exact)b.y - from_b.y), z = kept((Exact)b.z - from_b.z);
        return Place{kept(kept(((Exact)b.x - from_b.x) + ((Exact)a.x - from_a.x)) * half), kept((y + ((Exact)a.y - from_a.y)) * half), kept((z + kept((Exact)a.z - from_a.z)) * half)};
    };
    Place across = between(back_right, back_left, front_right, front_left), along = between(front_right, back_right, front_left, back_left);
    struct { float rows[3][4]; uint32_t kind; } turned;
    for (uint32_t i = 0; i < 3; i++) for (uint32_t k = 0; k < 3; k++) turned.rows[i][k] = i == k;
    turned.kind = 0;
    tell(0xbed590, &turned, &across, &along);
    for (uint32_t i = 0; i < 3; i++) {
        for (uint32_t k = 0; k < 3; k++) to[i * 4 + k] = turned.rows[i][k];
        to[i * 4 + 3] = 0;
    }
    to[12] = middle.x, to[13] = middle.y, to[14] = middle.z, to[15] = 1;
}

// ---- the film nearest to what the screen is ------------------------------------------------------------------------------------
Block *__fastcall film_for(Block *to, const Block *wanted) {
    g_repeats_n++;
    struct Size { int32_t wide, high, a_second; };
    const bool large = field(at<void *>(0x13d0db8), 0x31c) & 0xff00;
    const Size best = large ? Size{800, 600, 30} : Size{640, 480, 15};
    int32_t nearest = -1;
    Text found(no_wide_text());
    const Text folder(wide_text("Movies"));
    Files files(folder.block, "*.wmv");
    const auto apart = [](int32_t a, int32_t b) { return a < b ? b - a : a - b; };
    const auto is_wanted = [wanted](const Block &name) { return !tell(0xcd5640, nullptr, &name, wanted); };
    const auto this_one = [&] {
        const FileName name(files);
        Text in, path;
        joined_bytes(*joined(folder.block, &in.block, "\\"), &path.block, &name.block);
        text_shared(found.block, path.block);
    };
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        Text stem(no_wide_text());
        Size its;
        bool sized;
        {
            const FileName name(files);
            const Copied copy(name.block);
            sized = ((uint8_t(__fastcall *)(const Block *, Block *, int32_t *, int32_t *, int32_t *))0x46b250)(&copy.block, &stem.block, &its.wide, &its.high, &its.a_second);
        }
        if (sized && is_wanted(stem.block)) {
            const int32_t off = apart(its.a_second, best.a_second) + apart(its.high, best.high) + apart(its.wide, best.wide);
            if (nearest < 0 || off < nearest) {
                nearest = off;
                this_one();
            }
        }
        if (nearest >= 0) continue;
        {   // (none that says how large it is so far: any by the name)
            const FileName name(files);
            const Copied copy(name.block);
            text_shared(stem.block, copy.block);
        }
        {
            Text before;
            const uint32_t dot = tell(0xbced70, &stem.block, (uint32_t)'.', 0u);
            text_shared(stem.block, *tell<Block *>(0xbd0810, &stem.block, &before.block, 0u, dot));
        }
        if (is_wanted(stem.block)) this_one();
    }
    *to = found.shared();
    return to;
}

// ---- what a visitor is told ----------------------------------------------------------------------------------------------------
uint8_t __thiscall visitor_told(uint8_t *self, uint32_t what, uint32_t about) {
    g_repeats_n++;
    enum : uint32_t { STATE = 0x190, STEP = 0x194, PLAYS = 0xb8, SINCE = 0xbc, GOES = 0x7cd220 };
    const auto seat = [self] { return kept_part<0x12f4e84>(self + 0x2c0); };
    const auto takes_its_place = [=] {
        const uint32_t *const its = (const uint32_t *)(seat() + 0x70);
        uint32_t *const own = (uint32_t *)(self + 0x50);
        for (uint32_t i = 0; i < 16; i++) own[i] = its[i];
    };
    const auto plays = [self](uint32_t which) { field(self, PLAYS) = which, field(self, SINCE) = 0; };
    switch (what) {
    case 0: return part_of(self + 0x1c0, 0x12f4c64) == (uint8_t *)(uintptr_t)about;
    case 4:
        field(self, STEP) = 6;
        plays(0xf0);
        break;
    case 1:
        ask(self, 0x13c);
        plays(field(self, 0x318));
        break;
    case 2:
        if (field(self, STATE) == 8) field(self, STEP) = ~0u;
        of(0x7c3100, self);
        break;
    case 5:
        field(self, 0x308) = 4;
        field(self, STEP) = 8;
        field(self, 0x304) = about == 1 ? 10 : about;
        of(0x7cab60, self);
        break;
    case 6:
        if (field(self, STATE) == 8) ask(self, 0x138, about);
        break;
    case 14: {
        tell(0x7cf180, self, of(0x4d18c0, seat()));
        takes_its_place();
        tell(GOES, self, 0x103u, 0u);
        for (uint32_t i = 0x240; i <= 0x26c; i += 4) field(self, i) = 0;
        if (!of(0x4712b0, self)) break;
        if (void *const its = of<void *>(0x758b10, of<void *>(0x4712b0, self))) tell(0x7c7d60, its, 0u);
        break;
    }
    case 13: {
        takes_its_place();
        if (field(self, STATE) == 8) tell(GOES, self, 9u, 0u);
        if (field(self, STATE) != 10) break;
        Exact turn;
        __asm__("fpatan" : "=t"(turn) : "0"((Exact)field<float>(self, 0x78)), "u"((Exact)field<float>(self, 0x70)) : "st(1)");
        field<float>(self, 0x110) = (float)-turn;
        float &height = field<float>(self, 0x84);
        void *const land = field<void *>(ready(singleton<uint8_t *>(0x40a090)), 0x54);
        uint32_t here[3] = {field(self, 0x80), field(self, 0x84), field(self, 0x88)};
        const Exact ground = ((Exact(__fastcall *)(uint32_t *, void *, void *))0x7c22e0)(here, singleton(0x40a010), land);
        if (ground < (Exact)height - 0.1f) tell(GOES, self, 2u, 0u);   // (it falls)
        else {
            height = (float)ground;
            field(self, 0x1a4) = 0;
            tell(GOES, self, 0u, 0u);
        }
        break;
    }
    case 0x100:
        takes_its_place();
        tell(GOES, self, 2u, 0u);
        if (uint8_t *const member = part_in(self, 0x130654c)) tell(0x759690, member, -0.2f, 0u);
        break;
    }
    return 1;
}

// ---- a pen's lists cleared of what is gone -------------------------------------------------------------------------------------
void __fastcall pen_updated(uint8_t *self) {
    g_repeats_n++;
    uint8_t *const slot = self + 0x5c;
    const auto window = [slot] { return kept_part<0x1341354>(slot + 4); };
    if (!window()) {
        void *const room = memory(0x150);
        void *const made = room ? tell<void *>(0x9905e0, room, 0u, 0u, 0u) : nullptr;
        kept_anew(slot, 0xf7ff18, made, 0x98bc00);
        tell(0xaf2490, window(), self);
    }
    for (const uint32_t list : (const uint32_t[]){0x54, 0x4c}) {   // those still there moved up, the rest let go
        const auto one = [=](int32_t i) { return field<uint8_t *>(self, list) + i * 0x1c; };
        const auto there = [=](int32_t i) { return kept_part<0x13ce600>(one(i) + 4); };
        int32_t kept_so_far = 0;
        for (int32_t i = 0; i < field<int32_t>(self, list + 4); i++) {
            if (!there(i)) continue;
            if (kept_so_far < i) {
                void *const object = there(i);
                kept_anew<true>(one(kept_so_far), 0xf308c0, object, 0x4a47b0);
            }
            kept_so_far++;
        }
        if (kept_so_far < field<int32_t>(self, list + 4)) tell(0x4a61f0, self + list, kept_so_far);
    }
    ready(window());
}

// ---- what a group or a guest is called -----------------------------------------------------------------------------------------
Block *__thiscall called(uint8_t *self, Block *to) {
    g_repeats_n++;
    void *const group = field<void *>(self, 0x118), *const guest = field<void *>(self, 0x114);
    float happy = 0;
    if (group) happy = of<float>(0x7739d0, group);
    else if (guest) happy = of<float>(0x758c30, guest);
    GrowingWide text(wide_or_none(field<const uint16_t *>(((void *(__stdcall *)(float))0x4ff4a0)(happy), 8)));
    if (at(0x1103b9c)) {   // (numbers for those who made the game)
        uint32_t first = 0, second = 0;
        if (guest) first = field(guest, 0x43c), second = field(guest, 0x438);
        else if (group) first = field(group, 0xcc), second = field(group, 0xd0);
        struct Number : Text {
            explicit Number(uint32_t value) { ((Block * (__fastcall *)(Block *, const char *, uint32_t))0xcd2520)(&block, "%.1f", value); }
        };
        const union { float value; uint32_t bits; } mood = {.value = happy};
        const Text close(wide_text(")"));
        const Number third(mood.bits);
        const Text comma(wide_text(", "));
        const Number next(second);
        const Text another(wide_text(", "));
        const Number one(first);
        const Text open(wide_text("\n("));
        Text a, b, c, d, e, all;
        joined(open.block, &a.block, one.block);
        joined(a.block, &b.block, another.block);
        joined(b.block, &c.block, next.block);
        joined(c.block, &d.block, comma.block);
        joined(d.block, &e.block, third.block);
        joined(e.block, &all.block, close.block);
        text.add(all);
    }
    *to = text.shared();
    return to;
}

// ---- something known told to those it is about ---------------------------------------------------------------------------------
struct Reference { uint32_t table; uint8_t *handle; uint32_t links[2], owner; };
struct Known {   // what is given in place: what it is, who it is about, who says so
    void *what;
    uint8_t *handle;   // (whose it is, or else the object itself)
    void *about, *by;
};
void reference_shared(uint32_t *to, uint8_t *handle) {
    to[0] = 0xf26ae0;
    to[4] = (uint32_t)(uintptr_t)to;
    field(handle, 8)++;
    to[1] = (uint32_t)(uintptr_t)handle;
    Node *const link = (Node *)(to + 2), *const head = field<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
int32_t known_to(void *list, Known known) {
    return call_in_place(0x49c4a0, list, 0x2c, [](uint8_t *area, void *context) {
        const Known &k = *(const Known *)context;
        uint32_t *const words = (uint32_t *)area;
        if (k.by) in_place::reference_to(words + 6, k.by);
        else in_place::reference_null(words + 6);
        if (k.handle) reference_shared(words + 1, k.handle);
        else in_place::reference_to(words + 1, k.about);
        words[0] = (uint32_t)(uintptr_t)k.what;
    }, &known);
}
void __thiscall news_told(uint8_t *self, void *what, Reference about, Reference also) {
    g_repeats_n++;
    enum : uint32_t { SECRET = 0x38, ENDED = 0x40f730 };
    const uint32_t kind = of(0x7ad8a0, what);
    if (kind == SECRET) {
        of(ENDED, &about);
        of(ENDED, &also);
        return;
    }
    const auto told = [&] {
        uint8_t *const family = part_of(&about.handle, 0x13cdf10);
        const auto one = [family](int32_t i) { return tell<uint8_t *>(0xa89450, family, i); };
        void *chosen = nullptr;
        if (family) {
            for (int32_t i = 0; !chosen; i++) {
                if (i >= field<int32_t>(family, 0xd0)) return;
                chosen = one(i);
            }
        }
        if (known_to(self + 0x278, {what, chosen ? nullptr : about.handle, chosen, nullptr}) < 0) return;
        if (has_object(&about.handle) || has_object(&also.handle)) {
            const auto either = [&](uint32_t id) {
                uint8_t *const its = part_of(&also.handle, id);
                return its ? its : part_of(&about.handle, id);
            };
            const Known by_us = {what, about.handle, nullptr, self};
            if (uint8_t *const animal = either(0x12f4c64)) known_to(animal + 0x108, by_us);
            else if (uint8_t *const theirs = family ? family : part_of(&also.handle, 0x13cdf10))
                for (int32_t i = 0; i < field<int32_t>(theirs, 0xd0); i++)
                    if (uint8_t *const its = tell<uint8_t *>(0xa89450, theirs, i)) known_to(its + 0x108, {what, nullptr, its, self});
            if (uint8_t *const place = either(0x13d0680)) known_to(place + 0x108, by_us);
            if (uint8_t *const party = either(0x13ce968)) known_to(party + 0x200, by_us);
        }
        if (!chosen) {
            tell(0x7a8da0, self, &about, kind);
            return;
        }
        uint32_t reference[5];
        in_place::reference_to(reference, chosen);
        tell(0x7a8da0, self, (uint32_t *)reference, kind);
        of(ENDED, reference);
    };
    told();
    reference_gone((uint8_t *)&about);
    reference_gone((uint8_t *)&also);
}

// ---- a camera's views moved on by one ------------------------------------------------------------------------------------------
void __thiscall views_moved_on(uint8_t *self, uint8_t anew, uint8_t keeps) {
    g_repeats_n++;
    enum : uint32_t { BEFORE = 0x20, NOW = 0x80, NEXT = 0xb0, READ = 0xe0, WATCHED = 0x1c0 };
    if (at<int32_t>(0x10ed780) > 0 && anew) {
        void *const watched = field<void *>(self, WATCHED);
        if (!keeps && watched) ask(watched, 0xc);
        field(self, WATCHED) = 0;
    }
    const auto moved = [self](uint32_t to, uint32_t from) {
        for (uint32_t row = 0; row < 0x30; row += 0x10) for (uint32_t i = 0; i < 0xc; i += 4) field(self, to + row + i) = field(self, from + row + i);
    };
    uint8_t *const world = at<uint8_t *>(0x1103b6c);
    const auto read = [=](uint32_t from) { tell(0x8e6150, self, world + from); };
    bool changed = true;
    if (anew) {
        read(0x80), moved(BEFORE, READ);
        read(0x260), moved(NOW, READ);
        read(0x350), moved(NEXT, READ);
    } else {
        read(0x350);
        const float *const before = &field<float>(self, BEFORE), *const now = &field<float>(self, READ);
        changed = !(before[0] == now[0] && before[1] == now[1] && before[2] == now[2]);
        moved(BEFORE, NOW), moved(NOW, NEXT), moved(NEXT, READ);
    }
    if (changed) {
        for (int32_t i = 0; i < field<int32_t>(self, 0x124); i++) {
            uint8_t *const one = field<uint8_t *>(self, 0x118) + i * 0x130;
            if (one[0]) one[0xad] = 0;
        }
        field(self, 0x1bc) = 0;
        self[0x17d] = 1;
        self[0x11] = anew;
        field(self, WATCHED) = 0;
    }
    uint32_t *const turns = &field(self, 0x180);
    const uint32_t first = turns[0];
    turns[0] = turns[1], turns[1] = turns[2], turns[2] = first;
}

// ---- something put down with the mouse -----------------------------------------------------------------------------------------
void __thiscall put_down(uint8_t *self, const uint32_t *place) {
    g_repeats_n++;
    const auto building = [self] { return kept_part<0x130b5c8>(self + 0x148); };
    const auto piece = [self] { return kept_part<0x13ce3bc>(self + 0x180); };
    const auto pool = [self] { return kept_part<0x13cdfc4>(self + 0x164); };
    if (!piece()) return;
    if (!building() || !pool()) {   // (drawn out from here)
        if (field<int32_t>(self, 0x124) < 0 || !kept_part<0x13ce3d8>(self + 0x19c)) return;
        if (!self[0x220]) {
            field(self, 0x1d0) = place[0], field(self, 0x1d4) = place[1];
            field<float>(self, 0x1d8) = tell<float>(0xa99c10, self, place);
        }
        if (void *const room = memory(0x268)) {
            uint32_t last[5], first[5];
            tell(0xbd1940, (uint32_t *)last, 0x4000001u, 0u, 0u, 0u);
            tell(0xbd1940, (uint32_t *)first, 0x4000000u, 0u, 0u, 0u);
            tell(0x683060, room, 0u, 0u, self + 0x11c, place, 1u, (uint32_t *)first, (uint32_t *)last);
        }
        tell(0xa9a4c0, self, place);
        return;
    }
    {
        void *const its = piece();
        if (!tell<uint8_t>(0xa97800, pool(), its, field(self, 0x1c0))) return;
    }
    void *&price = field<void *>(self, 0x1b4);
    const int32_t cost = price ? field<int32_t>(price, 0x104) : 0;
    {
        uint8_t *const park = the_park();
        if (cost > 0 && field<int32_t>(park, 0x58) < cost && !(park[0x68] & 1)) {
            of(0x6bdf10, the_park());   // (not enough money)
            return;
        }
    }
    tell(0x6bce00, the_park(), cost, 0u, 0u, 0u);
    if (price) {
        of(0x6c2090, price);
        price = nullptr;
    }
    tell(0x82fc00, building(), 0u);
    field(building(), 0x58) &= ~1u;
    const uint32_t each = 0xf77200;
    tell(0x8294a0, building(), &each);
    {
        void *const its = piece();
        tell(0xa97f70, pool(), its);
    }
    const int32_t height = field<int32_t>(piece(), 0x134);
    const auto level = [](int32_t which) { return tell<void *>(0xa9f090, at<void *>(0x13cdfe4), which); };
    void *const ground = level(height);
    const int32_t x = field<int32_t>(piece(), 0x128), y = field<int32_t>(piece(), 0x12c);
    const auto changed = [=](void *map) { if (map) tell(0xabf250, map, x - 1, y - 1, x + 1, y + 1); };
    changed(ground);
    if (field<int32_t>(pool(), 0x90) > 0) changed(level(field<int32_t>(pool(), 0x90) + height));
    refers_to_nothing(self + 0x144);
    refers_to_nothing(self + 0x160);
    tell(0xa9b950, self, kept_part<0x1310f90>(self + 0x12c));
}

// ---- coasters looked for in a folder -------------------------------------------------------------------------------------------
void __thiscall coasters_found_in(uint8_t *self, Block folder) {
    g_repeats_n++;
    const auto same = [](uint32_t how, const Text &a, const Text &b) { return !tell(how, (void *)&a.block, &b.block); };
    const Text given(folder);   // (let go at the end)
    Files files(given.block, "*.*");
    const auto inside_it = [&](Block *to) {
        const FileName name(files);
        Text in;
        joined_bytes(*joined(given.block, &in.block, "\\"), to, &name.block);
        return to;
    };
    const auto folder_noted = [&] {
        const Text left_out[] = {Text(wide_text("..")), Text(wide_text(".")), Text(wide_text("WINNT")), Text(wide_text("RECYCLED")), Text(wide_text("RECYCLER")), Text(wide_text(""))};
        for (const Text *one = left_out;; one++) {
            {
                const Text none(wide_text(""));
                if (same(0xbce970, *one, none)) break;
            }
            const FileName name(files);
            if (same(0xbcea50, *one, name)) return;
        }
        Node *const node = (Node *)memory(0xc);
        if (node) {
            Block *const room = (Block *)memory(4);
            node->value = room ? inside_it(room) : nullptr;
        }
        Node *const all = field<Node *>(self, 0x16c);
        node->next = all->next;
        all->next->prev = node;
        node->prev = all;
        all->next = node;
        field(self, 0x18c)++;
    };
    const auto is_coaster = [](const Block &name) {   // (.td4 or .td6)
        const uint32_t length = name->length;
        const auto letter = [=](uint32_t from_end) { return ((int(__cdecl *)(int))0xdde005)(name->wide[length - from_end]); };
        if ((int32_t)length <= 4 || name->wide[length - 4] != '.' || letter(3) != 't' || letter(2) != 'd') return false;
        return name->wide[length - 1] == '6' || name->wide[length - 1] == '4';
    };
    const auto brought_in = [&] {
        Text from, to;
        inside_it(&from.block);
        {
            const FileName name(files);
            Text own, documents, a, b, c;
            of(0x458150, &own.block);
            joined(*of<Block *>(0x458130, &documents.block), &a.block, "\\");
            joined(a.block, &b.block, own.block);
            joined(b.block, &c.block, "\\Coasters\\");
            joined_bytes(c.block, &to.block, &name.block);
        }
        {
            const Bytes path(to.block);
            if (of<uint8_t>(0xbe45e0, &path.block)) return;   // (there already)
        }
        ((void(__fastcall *)(Block *, Block *))0xa3b690)(&to.block, &from.block);
        field(self, 0x19c)++;
        self[0x189] = 1;
    };
    for (; files.more(); files.next()) {
        if (files.is_folder()) {
            folder_noted();
            continue;
        }
        Text path;
        {
            const FileName name(files);
            tell(0xbcfef0, &path.block, &name.block);
        }
        if (is_coaster(path.block)) brought_in();
    }
}

// ---- the list of music written out ---------------------------------------------------------------------------------------------
void add_letters(GrowingWide &text, const char *letters) {   // C text, widened as it is added
    uint32_t count = 0;
    while (letters[count]) count++;
    tell(0xbcffe0, &text.block, text.block->length + count + 1);
    uint16_t *const to = text.block->wide + text.block->length;
    for (uint32_t i = 0; i < count; i++) to[i] = (uint8_t)letters[i];
    to[count] = 0;
    text.block->length += count;
}
const char *letters_of(Block &text) {   // a text's letters as bytes, kept after its own (it is made longer for them)
    enum : uint32_t { ROOM = 0xbcffe0 };
    if (text->room <= text->length || text->wide[text->length]) {
        tell(ROOM, &text, text->length);
        text->wide[text->length] = 0;
    }
    tell(ROOM, &text, (text->length + 1) * 3);
    const uint32_t length = text->length;
    char *const to = (char *)(text->wide + length + 1);
    uint32_t i = 0;
    for (; i < length && text->wide[i]; i++) to[i] = (char)text->wide[i];
    to[i] = 0;
    return to;
}
void __fastcall music_written(uint8_t *self) {
    g_repeats_n++;
    GrowingWide text(wide_text(""));
    const Text line(wide_text("#######################################")), remark(wide_text("# "));
    const auto line_added = [&](const char *end) {
        Text whole;
        joined(line.block, &whole.block, end);
        text.add(whole);
    };
    const auto remark_added = [&](const char *name, const char *end) {
        const GameTextRef words(name);
        Text said, whole;
        joined(*tell<Block *>(0x4420e0, (void *)&remark.block, &said.block, words.chars), &whole.block, end);
        text.add(whole);
    };
    line_added("\n");
    remark_added((const char *)0xf38c88, "\n");
    line_added("\n\n");
    remark_added((const char *)0xf38c6c, "\n\n");
    for (int32_t i = 0; i < field<int32_t>(self, 0x34); i++) {
        const auto kind = [=] { return field<void **>(self, 0x30)[i]; };
        Text its_name;
        tell(0x53cba0, *(void **)kind(), &its_name.block);
        each_value(field<Node *>(kind(), 4), [&](uint8_t *piece) {
            {
                const auto marked = [](const Block &from, Block *to) { return tell<Block *>(0x53c920, (void *)&from, to, (uint32_t)'*'); };
                Text folder, path, a, b, c;
                joined(field<Block>(piece, 8), &folder.block, "\\");
                joined(folder.block, &path.block, *(Block *)piece);
                marked(path.block, &a.block);
                joined(a.block, &b.block, its_name.block);
                marked(b.block, &c.block);
                text.add(c);
            }
            add_letters(text, piece[4] ? "y" : "n");
            add_letters(text, "\n");
        });
    }
    Text path;
    {
        Text own, documents, a, b;
        of(0x458150, &own.block);
        joined(*of<Block *>(0x458820, &documents.block), &a.block, "\\Atari\\");
        joined(a.block, &b.block, own.block);
        joined(b.block, &path.block, "\\MusicGenre.txt");
    }
    uint32_t file[8];
    {
        const Bytes name(path.block);
        tell(0xbe5fd0, (uint32_t *)file, &name.block, 1u);
    }
    const uint32_t length = text.block->length;
    tell(0xbe4060, (uint32_t *)file, letters_of(text.block), length);
    of(0xbe5360, file);
    self[0x50] = 0;
    of(0xbe4f30, file);
}

// ---- a ride's stations and queues looked over ----------------------------------------------------------------------------------
void __fastcall stations_looked_over(uint8_t *self) {
    g_repeats_n++;
    enum : uint32_t { STATIONS = 0x204, MARK = 0x1a8 };
    const auto stations = [self] { return kept_part<0x12f5338>(self + STATIONS + 4); };
    if (!stations()) {
        void *const room = memory(0x48);
        kept_anew(self + STATIONS, 0xf38160, room ? tell<void *>(0x55b870, room, 0u, 0u, 0u) : nullptr, 0x530fe0);
    }
    of(0x4c1d20, self);
    if (field(the_park(), 0x68) >> 2 & 1) field(self, 0x224) = 0;
    static const struct { uint32_t window, shown; } WINDOWS[] = {{0x1d0, 0x2b4}, {0x1ec, 0x2b5}};
    for (const auto &w : WINDOWS) {
        const auto window = [&] { return kept_part<0x1310f90>(self + w.window); };
        if (!window() || self[w.shown]) continue;
        tell(0x8826f0, ready(window()), 1u);
        self[w.shown] = 1;
    }
    if (field<int32_t>(self, 0x2bc) > 0) tell(0x55c0f0, stations(), self + 0x2b8);
    else if (kept_part<0x130bbec>(self + 0x2c4) || kept_part<0x130bbec>(self + 0x2e0)) tell(0x55bc50, stations(), self + 0x2c0);
    ready(stations());
    of(0x536c90, self);
    for (int32_t i = 0; i < ask<int32_t>(self, 0x138); i++) {
        uint8_t *const station = field<uint8_t *>(stations(), 0x40) + i * 0xe0;
        const auto way = [=](uint32_t which, uint32_t is_gone) -> uint8_t * {   // a way in or out: marked, or gone when it leads nowhere
            uint8_t *const its = of<uint8_t *>(which, station);
            if (!its) return nullptr;
            ready(its);
            const auto building = [its] { return kept_part<0x130b5c8>(its + 0x98); };
            if (!field(building(), 0x84)) {
                ask(its, 0, 1u);
                tell(is_gone, station, 0u);
            } else {
                ready(building());
                tell(0x860530, field<void *>(building(), 0x84), self + MARK);
            }
            return its;
        };
        if (uint8_t *const in = way(0x558f80, 0x55ac90); in && !(field(self, 0xe4) & 0x2000)) {
            struct { uint32_t table, where, count; } counted = {0xf37da4, field(of<void *>(0x827eb0, kept_part<0x130b5c8>(in + 0x98)), 0xc0), 0};
            tell(0x87f320, singleton(0x8839b0), &counted);
            if (void *const queue = tell<void *>(0x532930, self, i)) tell(0x737ce0, queue, counted.count);
        }
        way(0x559040, 0x55ad30);
        for (Node *node = *of<Node **>(0x557bc0, station); node && node->next;) {   // those no longer waiting taken off
            uint8_t *const visitor = (uint8_t *)node->value;
            const auto waits = [=] {
                if (!visitor || !kept_part<0x1309020>(visitor + 4)) return false;
                return tell<uint8_t>(0x7ce670, kept_part<0x1309020>(visitor + 4), node) != 0;
            };
            if (waits()) {
                node = node->next;
                continue;
            }
            Node *const gone = node;
            node = node->next;
            unlink(gone);
            if (visitor) {
                reference_gone(visitor);
                freed(visitor);
            }
            freed(gone);
        }
    }
    uint8_t *const &platform = field<uint8_t *>(self, 0x294);
    const auto several = [&] { return of<const uint8_t *>(0xbb3e70, platform)[1] > 1; };
    if (several() && field(platform, 0x28) == 4) tell(0x5376c0, self, 0u);
    if (several() && field(platform, 0x2c) == 4) tell(0x537760, self, 0u);
    tell(0x55b5f0, stations(), self);
    tell(0x4de250, self + 0x140, of<float>(0x4c3610, field<void *>(self, 0x260)));
    field<float>(self, 0x164) = 14.0f;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9eda70[] = {0x6a, 0xff, 0x68, 0xe8, 0x74, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::RouteWindowTold", 0x9eda70, first_0x9eda70, (&route_window_told), &g_repeats_n);
static const uint8_t first_0x743500[] = {0x6a, 0xff, 0x68, 0xfc, 0xe1, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::MemberRead", 0x743500, first_0x743500, (&member_read), &g_repeats_n);
static const uint8_t first_0xb888c0[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x74, 0x8b, 0x48, 0x44, 0x85, 0xc9};
REWRITE("RepeatsN::WayInIsAt", 0xb888c0, first_0xb888c0, (&way_in_is_at), &g_repeats_n);
static const uint8_t first_0x835a80[] = {0x6a, 0xff, 0x68, 0xd0, 0xfe, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::BreakableMade", 0x835a80, first_0x835a80, (&breakable_made), &g_repeats_n);
static const uint8_t first_0x7771f0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0xd9, 0x8a, 0x83, 0xbc, 0x01, 0x00, 0x00};
REWRITE("RepeatsN::VisitorSent", 0x7771f0, first_0x7771f0, (&visitor_sent), &g_repeats_n);
static const uint8_t first_0x5819e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf4, 0x09, 0xe2, 0x00, 0x64};
REWRITE("RepeatsN::BodyFromWheels", 0x5819e0, first_0x5819e0, (&body_from_wheels), &g_repeats_n);
static const uint8_t first_0x404ba0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x57, 0x4e, 0xe0, 0x00, 0x64};
REWRITE("RepeatsN::FilmFor", 0x404ba0, first_0x404ba0, (&film_for), &g_repeats_n);
static const uint8_t first_0x7cfee0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsN::VisitorTold", 0x7cfee0, first_0x7cfee0, (&visitor_told), &g_repeats_n);
static const uint8_t first_0xaf3000[] = {0x6a, 0xff, 0x68, 0xc3, 0xdb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::PenUpdated", 0xaf3000, first_0xaf3000, (&pen_updated), &g_repeats_n);
static const uint8_t first_0x7e22e0[] = {0x6a, 0xff, 0x68, 0x60, 0x91, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::Called", 0x7e22e0, first_0x7e22e0, (&called), &g_repeats_n);
static const uint8_t first_0x7aae80[] = {0x6a, 0xff, 0x68, 0x09, 0x67, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::NewsTold", 0x7aae80, first_0x7aae80, (&news_told), &g_repeats_n);
static const uint8_t first_0x8e84d0[] = {0xa1, 0x80, 0xd7, 0x0e, 0x01, 0x85, 0xc0, 0x53, 0x56, 0x57, 0x8b, 0xf1, 0x7e, 0x29};
REWRITE("RepeatsN::ViewsMovedOn", 0x8e84d0, first_0x8e84d0, (&views_moved_on), &g_repeats_n);
static const uint8_t first_0xa9c040[] = {0x6a, 0xff, 0x68, 0xeb, 0x65, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::PutDown", 0xa9c040, first_0xa9c040, (&put_down), &g_repeats_n);
static const uint8_t first_0xa3b860[] = {0x6a, 0xff, 0x68, 0x92, 0xe4, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::CoastersFoundIn", 0xa3b860, first_0xa3b860, (&coasters_found_in), &g_repeats_n);
static const uint8_t first_0x53cd30[] = {0x6a, 0xff, 0x68, 0x01, 0xbe, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::MusicWritten", 0x53cd30, first_0x53cd30, (&music_written), &g_repeats_n);
static const uint8_t first_0x539090[] = {0x6a, 0xff, 0x68, 0x23, 0xb7, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsN::StationsLookedOver", 0x539090, first_0x539090, (&stations_looked_over), &g_repeats_n);
