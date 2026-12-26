// Sixty-five more functions that ask what a thing refers to: windows that end, texts by name, the coaster's stops and pieces, animals' groups,
// the lists a park's water and paths are kept in.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzw;

struct Turned { float rows[4][4]; };
struct Heard { Heard *next, *before; void *who; };   // (one with none after it is the list's end)
void put_in(Block &in, const Text &place, const Block &what) { ((void(__fastcall *)(Block *, const Text *, const Block *))0xcd23a0)(&in, &place, &what); }
void put_with(Text *to, const Block &form, const Text &place, const Block &what) { ((void(__fastcall *)(Text *, const Block *, const Text *, const Block *))0xcd25c0)(to, &form, &place, &what); }
void made_nothing(void *&thing) {
    deleted(thing);
    thing = nullptr;
}
void nothing_referred(void *self, uint32_t offset) { reference(self, offset).let_go(); }
uint8_t *lines_of(uint8_t *ride) { return of<uint8_t *>(0x59b030, ride); }
void *model_of(uint8_t *design) { return in<void *>(design, 0x84); }
void *looks_of(void *thing) { return in<void *>(of<void *>(0x833850, thing), 0x84); }
Block no_text_in_bytes() { return ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
void *named_setting(const char *name) {
    const Text its(made_by(0xbcfb10, name));
    return tell<void *>(0xbdf1a0, at<void *>(0x13d0e04), &its);
}
void *shape_of(uint8_t *piece) { return ask<void *>(piece + 0x40, 0x94); }
// what is wrong, for the log: its kind, and what it is
void complain(const Text &title, const Text &message) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
struct Found {   // one of the game's things by its name in bytes, by its class's own function
    uint32_t room[7];
    Found() {}
    Found(uint32_t by, const Bytes &name, uint32_t table) { tell(by, this, &name, table, 1u); }
    Found(uint32_t by, const char *name, uint32_t table) { tell(by, this, name, table, 1u); }
    ~Found() { of(0xbd1880, this); }
};
enum : uint32_t { TEXTS = 0x1303cfc };
Block called(const char *name) {
    const GameTextRef found(name);
    return words_of(found);
}

// ---- 0x7e16d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Told { uint32_t kind; uint8_t *handle; Node *next, *prev; void *owner; };   // (a reference given for good)
void refers_to(Told &to, uint8_t *handle) {
    to.kind = 0xf26ae0;
    to.owner = &to;
    to.handle = handle;
    Node *const link = (Node *)&to.next, *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
void refers_too(Told &to, uint8_t *handle) {   // (as another does)
    ++in(handle, 8);
    refers_to(to, handle);
}
Text *__thiscall thought_with_name(uint8_t *self, Text *to) {   // who thinks it first, when they have a name
    g_repeats_zzzw++;
    enum : uint32_t { NAMED = 0x12f0020 };
    uint8_t *const who = part_of(self + 0xac, NAMED);
    const auto thought = [self](Text &room) {
        if (in<int32_t>(self, 0xbc) < 0) return tell<const Block *>(0x61d000, self, &room);
        return (const Block *)(uintptr_t)call_in_place_fast(0x49bd10, (uint32_t)(uintptr_t)&room, in(self, 0xbc), 0x30, [](uint8_t *area, void *context) {
            uint8_t *const its = (uint8_t *)context;
            in(area, 0x2c) = in(its, 0xc4);
            refers_too(in<Told>(area, 0x18), in<uint8_t *>(its, 0xac));
            refers_too(in<Told>(area, 4), in<uint8_t *>(its, 0x74));
            in(area, 0) = in(its, 0xc0);
        }, self);
    };
    if (!who) {
        tell(0x61d000, self, to);
        return to;
    }
    Text said, name, start;
    const Block &its = *thought(said);
    joined(*joined(*ask<const Block *>(who, 0, &name), &start.block, ": "), &to->block, its);
    return to;
}

// ---- 0x598910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall label_written(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { HAS_TEXT = 0x400000 };
    const Text says(no_wide_text());
    void *const whose = in<void *>(self, 0x144);
    uint32_t &flags = in(self, 0x94);
    if (whose && !ask<uint8_t>(whose, 0x4c, in(self, 0x140), &says)) {
        flags |= HAS_TEXT;
        tell(0x6ae070, self, &says);
        return;
    }
    flags &= ~HAS_TEXT;
    const Text nothing(no_wide_text());
    tell(0x6ae070, self, &nothing);
}

// ---- 0xbdac20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall library_is_there(const Block *name) {
    g_repeats_zzzw++;
    Text path(no_text_in_bytes());
    const auto found = [&path](const Block *its) {
        Text whole_path;
        text_shared(path.block, *of<const Block *>(0xc3c260, &whole_path, its));
    };
    if (at<uint8_t>(0x13d0df1)) found(name);
    else {
        Text whole_name;
        found(tell<const Block *>(0x403e10, (void *)name, &whole_name, ".unique"));
    }
    uint32_t file[4];
    tell(0xbe5fd0, file, &path, 0u);
    const uint8_t is_open = of<uint8_t>(0xbe40d0, file);
    of(0xbe4f30, file);
    return is_open;
}

// ---- 0x544740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__stdcall ride_mode_text(Text *to, const Block *name) {
    g_repeats_zzzw++;
    Text key;
    {
        const Text start(wide_text("RideOpModeDialog_"));
        joined(start.block, &key.block, *name);
    }
    enum : uint32_t { MODES = 0x12f4c04 };
    Found found(0x410c90, Bytes(key.block), MODES);
    if (tell<uint8_t>(0xbd1420, &found, 0u)) {
        to->block = wide_or_none((const uint16_t *)(uintptr_t)found.room[2]);
        return to;
    }
    Text message;
    joined("Undefined symbol ", &message.block, key.block);
    {
        const Text title(wide_text("Undefined symbol"));
        complain(title, message);
    }
    to->block = key.shared();
    return to;
}

// ---- 0x567e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Stop {   // what a train looks for as it goes: between where and where, and whether it is there
    uint32_t unknown;
    uint32_t from, to;   // (as bits: it may be no number)
    uint8_t unknownc[0x1c];
    uint8_t is_there, unknown29[3];
    uint32_t unknown2c;
};
uint32_t bits(const float &of_it) { return *(const uint32_t *)&of_it; }
bool is_passed(uint32_t from, uint32_t where, uint32_t speed, uint32_t to) { return ((uint8_t(__stdcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0x59a1e0)(from, where, speed, to) != 0; }
void __thiscall train_stands(uint8_t *self, Stop *stop) {
    g_repeats_zzzw++;
    enum : uint32_t { STOPPED = 0x1f, OPENS = 0x27, WAITS = 0x32 };
    const auto line = [self] { return of<uint8_t *>(0x564420, self); };
    const auto train = [self] { return other<TRAIN>(self, 0x44); };
    const uint32_t platform = in(self, 0x27c);
    uint8_t *const mate = tell<uint8_t *>(0x5d6860, line(), platform);
    uint8_t *const its_line = line();
    uint8_t *const its = train(), *const same = train();
    const auto length = [](uint32_t function, uint8_t *of_train) { return ((float(__fastcall *)(void *))function)(of_train); };
    const float end = kept((Exact)length(0x5ae460, its) + *(float *)(in<uint8_t *>(its_line, 0x13c) + platform * 0x20 + 4));
    const float place = kept((Exact)end - length(0x5a1dc0, same));
    const float &speed = in<float>(self, 0x70);
    if (!is_passed(stop->from, in(self, 0x68), bits(speed), bits(place)) || !(__builtin_fabsl((Exact)speed) < 1)) return;
    in<float>(self, 0x68) = place;
    stop->is_there = 1;
    stop->unknown2c = 0;
    ask(self, 0x34, (uint32_t)STOPPED);
    if (in(mate, 0x60) == WAITS) ask(mate, 0x34, (uint32_t)OPENS);
}
// ---- 0x56f410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_meets_block(uint8_t *self, Stop *stop) {
    g_repeats_zzzw++;
    enum : uint32_t { RUNS = 0xd, WAITS = 0x34, SLOWS = 0xf };
    struct Row { uint32_t unknown, ahead, unknown8[2], behind; uint32_t unknown14, which, unknown1c; };
    if (in(self, 0x60) != RUNS) return;
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    const float &where = in<float>(self, 0x68), &speed = in<float>(self, 0x70);
    for (int32_t i = 0; i < in<int32_t>(line(), 0x150); i++) {
        const Row &row = in<const Row *>(line(), 0x14c)[i];
        const uint32_t behind = row.behind, ahead = row.ahead;
        const uint32_t which = row.which;
        const auto meets = [&] {
            if (speed > 0 && is_passed(stop->from, bits(where), bits(speed), ahead)) return true;
            if (!(speed < 0)) return false;
            float back = kept((Exact)where - in<float>(self, 0x6c));
            tell(0x5dbcd0, of<void *>(0x564420, self), &back);
            return is_passed(stop->to, bits(back), bits(speed), behind);
        };
        if (!meets()) continue;
        in(self, 0x228) = which;
        ask(self, 0x34, (uint32_t)(of<uint8_t>(0x56a530, self) ? WAITS : SLOWS));
        return;
    }
}

// ---- 0xa9f6a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { WATER = 0x13ce3d8 };
Reference &pool(uint8_t *self, int32_t i) { return in<Reference *>(self, 0x24)[i]; }
const int32_t &pools(uint8_t *self) { return in<int32_t>(self, 0x28); }
void __fastcall water_levelled(uint8_t *self) {
    g_repeats_zzzw++;
    if (!pools(self)) return;
    of(0x905140, in<void *>(singleton(0x436770), 0x154));
    const auto size = [](uint32_t way) {
        void *const land = singleton(0x40a090);
        made_known(land);
        return (uint32_t)in<uint8_t>(in<void *>(land, 0x54), 4 + way);
    };
    const uint32_t x = size(0), y = size(1);
    for (int32_t i = 0; i < pools(self); i++) {
        const auto its = [self, i] { return pool(self, i).its<WATER>(); };
        if (its()) tell(0xac1fe0, its(), x, y);
    }
}
// ---- 0xaa15a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall water_dried(uint8_t *self) {   // those with nothing in them gone, the rest from the first that has any to the last kept
    g_repeats_zzzw++;
    int32_t first = pools(self), last = 0;
    for (int32_t i = 0; i < pools(self); i++) {
        const auto its = [self, i] { return pool(self, i).its<WATER>(); };
        if (!its()) continue;
        of(0xac2570, its());
        if (in(its(), 0x60)) {
            if (i < first) first = i;
            last = i;
        } else of(0xaa0aa0, &pool(self, i));
    }
    int32_t &begins = in<int32_t>(self, 0x1c), &ends = in<int32_t>(self, 0x20);
    if (first > last) {
        begins = 0;
        ends = -1;
        tell(0xaa1000, self + 0x24, 0u);
        return;
    }
    const int32_t many = last - first + 1;
    if (first > 0)
        for (int32_t i = 0; i < many; i++) tell(0xa9a440, &pool(self, i), &pool(self, first + i));
    tell(0xaa10a0, self + 0x24, many);
    const int32_t base = begins;
    ends = base + last;
    begins = base + first;
}

// ---- 0x59d540 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *effects() {
    uint8_t *&all = at<uint8_t *>(0x133a1d8);
    if (!all) {
        if (void *const room = memory(0x1b8)) tell(0x92f800, room, 0u, 0u, 0u);
        made_known(all);
    }
    return all;
}
void __fastcall circuit_begun(uint8_t *self) {
    g_repeats_zzzw++;
    tell(0x59c270, self, 0u, 1u);
    if (!in<uint8_t>(of<void *>(0x59acc0, self), 0x48)) {
        Told me;
        refers_to(me, of<uint8_t *>(0x805700, self));
        tell(0x936d70, effects(), &me);
        reference_gone(&me, 0);
    }
    const auto trains = [self] {
        int32_t *const its = in<int32_t *>(other<TRAIN>(self, 0x50), 0x6f4);
        return of<uint8_t>(0xbb4230, its) ? *its : in<int32_t>(its, 0x130);
    };
    for (int32_t i = 0; i < trains(); i++) tell(0x59b230, self, i);
    for (uint8_t *line = other<LINE>(self, 0x6c); line; line = of<uint8_t *>(0x5d49d0, line)) of(0x5d46e0, line);
}

// ---- 0x4470b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall card_looked_up(uint32_t card) {   // what has to be done otherwise for this graphics card
    g_repeats_zzzw++;
    enum : uint32_t { FIXES = 0x10, IDENTIFIED = 0x14 };
    const auto maker = [] { return at<void *>(0x13d3180) ? at<void *>(0x13d3180) : singleton(0xc04430); };
    if (!maker()) return;
    const char *names[FIXES] = {"BeefynessForShaderModel", "AmbientLightForViewport3D", "Radeon7x00BillboardMadness", "NVidiaSpecularMasking", "NoReflections", "NoGlare", "NoExplicitDownsampling", "NoDynamicVBLockFlags",
                                "NoDynamicIBLockFlags", "NoStaticVB", "NoStaticIB", "StaticVBLockResetDevice", "StaticIBLockResetDevice", "DynamicVBDiscardOnly", "ResetDeviceInterval", "NoFullscreen16BitChange"};
    struct Fixes {
        void *all;
        uint32_t unknown[2];
        explicit Fixes(const char **names) { tell(0x446b80, this, "Graphics.fix", (uint32_t)FIXES, names); }
        ~Fixes() {
            if (all) memory_free_aligned(all);
        }
    } fixes(names);
    uint32_t identity[0x44c / 4];
    void *const direct3d = in<void *>(maker(), 4);
    ((int32_t(__stdcall *)(void *, uint32_t, uint32_t, void *))in(*(void **)direct3d, IDENTIFIED))(direct3d, card, 0, identity);
    {
        const Text log(wide_text("GraphFix.log"));
        ((void(__fastcall *)(const Text *, void *))0x446a10)(&log, identity);
    }
    for (uint32_t i = 0; i < FIXES; i++) at(0x1106c80 + i * 4) = tell(0x446910, &fixes, identity, i);
}

// ---- 0x5036d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall number_button_shown(uint8_t *self) {
    g_repeats_zzzw++;
    const auto button = [self] { return in<void *>(self, 0xec); };
    const auto whose = [self] { return in<void *>(self, 0x11c); };
    tell(0x67b3c0, button(), ask(whose(), 0x48), 1u);
    tell(0x67b800, button(), at(0x13038dc), 1u);
    Text says(wide_or_none(at<const uint16_t *>(0x12ffa30))), number;
    ask(whose(), 0x50, &number);
    {
        const Text mark(wide_text("#"));
        put_in(says.block, mark, number.block);
    }
    tell(0x6ae070, button(), &says);
}

// ---- 0x47e700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall drawing_made(uint8_t *self) {
    g_repeats_zzzw++;
    in(self, 0) = 0xf2ddd4;
    for (uint32_t i = 4; i < 0x13; i++) self[i] = 0;
    in<float>(self, 0x14) = 1;
    in<float>(self, 0x18) = 1;
    in<float>(self, 0x1c) = 0.0005f;
    self[0x20] = 0;
    self[0x21] = 1;
    in(self, 0x24) = 0;
    in<int32_t>(self, 0x28) = -1;
    self[0x2c] = 0;
    in<void *>(self, 0xb4) = named_setting("EnvCubemapTransform");
    in<void *>(self, 0xb8) = named_setting("LightmapTransform");
    in(self, 0xbc) = 0;
    self[0xc0] = self[0xc1] = 0;
    in(self, 0xc4) = 0;
    in<float>(self, 0xc8) = 0.5f;
    in<float>(self, 0xcc) = 0.9f;
    for (uint32_t at_ = 0xd0; at_ <= 0xe0; at_ += 4) in(self, at_) = 0;
    if (at<uint8_t>(0x10f07b0)) {
        void *const room = memory(0x3e0);
        in(self, 0xbc) = room ? of(0x89fc80, room) : 0;
    }
    *singleton<void **>(0xce7cc0) = self;
    const uint32_t given = at(0x10ed794);
    singleton<uint32_t *>(0xce7cc0)[1] = given;
    self[0xc0] = singleton<uint8_t>(0xc1c2d0) && !at(0x1106c94);
    of(0x47e260, self);
    void *room = memory(0x34);
    in(self, 0xdc) = room ? tell(0x482b70, room, 0u) : 0;
    room = memory(0x1a50);
    in(self, 0xe0) = room ? tell(0x986990, room, 0u) : 0;
    return self;
}

// ---- 0x63f310 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall date_and_time(uint8_t *self, Text *to) {
    g_repeats_zzzw++;
    if (in(self, 0x58)) {
        to->block = wide_text("");
        return to;
    }
    Text end, start, both;
    const uint32_t year = in(self, 0x44);
    const Block &time = *of<const Block *>(0x444b10, &end, in(self, 0x50));
    const Block &date = year ? *((const Block *(__fastcall *)(Text *, uint32_t, uint32_t, uint32_t, uint32_t))0x444c30)(&start, year, in(self, 0x48), in(self, 0x4c), 1)
                             : *((const Block *(__fastcall *)(Text *, uint32_t, uint32_t, uint32_t))0x444890)(&start, in(self, 0x48), in(self, 0x4c), 1);
    joined(*joined(date, &both.block, "  "), &to->block, time);
    return to;
}

// ---- 0x4f0a70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall state_picture(const char **self, void *to, int32_t which) {
    g_repeats_zzzw++;
    enum : uint32_t { PICTURES = 0x12f4ff8 };
    Text ending;
    {
        Text number;
        joined("State", &ending.block, *numbered(&number.block, which));
    }
    const Text start(*self ? wide_text(*self) : no_wide_text());
    Text all;
    const Bytes name(*joined(start.block, &all.block, ending.block));
    tell(0x41cab0, to, &name, (uint32_t)PICTURES, 1u);
    return to;
}

// ---- 0xb4d6c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_window_ended(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { LAST_PAGE = 3 };
    static const uint32_t TABLES[][2] = {{0, 0xf9a2d0}, {4, 0xf9a2b8}};
    tables_set(self, TABLES);
    if (other<ANIMAL>(self, 0xe4)) in(other<ANIMAL>(self, 0xe4), 0x1ec) = 0;
    at<int32_t>(0x10f2900) = -1;
    at(0x10f2904) = LAST_PAGE;
    for (const uint32_t page : (const uint32_t[]){0xd8u, 0xdcu, 0xe0u, 0x108u, 0x104u, 0x100u}) made_nothing(in<void *>(self, page));
    reference_gone(self, 0xe4);
    of(0x63a9c0, self);
}

// ---- 0xb8e820 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall feeder_made(uint8_t *self, uint32_t what, uint8_t *model, uint32_t a, uint32_t b) {   // with the bones its food goes to
    g_repeats_zzzw++;
    const uint32_t made = tell(0xb8e240, self, what, model, a, b);
    const int32_t many = in<int32_t>(self, 0x44);
    if (in<int32_t>(self, 0x64) != many) tell(0xb8cdf0, self + 0x60, many);
    if (in<int32_t>(self, 0x6c) != many) tell(0x417c20, self + 0x68, many);
    for (int32_t i = 0; i < many; i++) {
        Text bone;
        {
            Text number;
            const Block &its = *numbered(&number.block, i);
            const Text start(wide_text("food"));
            Text most;
            joined(*joined(start.block, &most.block, its), &bone.block, "0");
        }
        in<uint32_t *>(self, 0x68)[i] = ask(model + 8, 0, &bone);
    }
    return made;
}

// ---- 0x8099c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall loading_ended(void *self) {
    g_repeats_zzzw++;
    const auto screen = [] { return at<void *>(0x12f5770); };
    of(0x555a60, self);
    {
        const Text says(wide_text(" "));
        tell(0x617eb0, screen(), &says, 0.8f, 1u);
    }
    Block nothing = wide_text("");   // (given for good)
    tell(0x617f40, screen(), 0u, nothing);
    nothing = wide_text("");
    tell(0x8098f0, at<void *>(0x130b464), nothing);
}

// ---- 0xb242b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_eats(uint8_t *self, uint32_t time) {
    g_repeats_zzzw++;
    constexpr uint32_t NEVER = 0xbf800000;   // (-1)
    uint32_t &when = in(self, 0xbc);
    if (when != NEVER && in<float>(of<void *>(0xb7bb70, self), 0x40) > in<float>(self, 0xbc)) {
        uint8_t *const food = other<0x13ceabc>(self, 0xa0);
        if (!food) {
            tell(0xb7aad0, self, 0u);
            return;
        }
        alignas(16) float to[4];
        to[0] = in<float>(self, 0xd0);
        to[1] = kept((Exact)in<float>(self, 0xd4) + 2);
        to[2] = in<float>(self, 0xd8);
        tell(0xb589c0, food, to, self + 0xe0, 1u);
        when = NEVER;
    }
    tell(0xb7cba0, self, time);
}

// ---- 0xc00680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mouse_heard(uint8_t *self, void *, uint32_t message, uint32_t what, uint32_t where) {
    g_repeats_zzzw++;
    enum : uint32_t { FIRST = 0x200, MOVED = 0, LEFT_DOWN = 1, LEFT_UP = 2, RIGHT_DOWN = 4, RIGHT_UP = 5, MIDDLE_DOWN = 7, MIDDLE_UP = 8, WHEEL = 10, MOST = 0x1f };
    enum : uint32_t { LEFT, RIGHT, MIDDLE, IS_AT_X = 4, IS_AT_Y, TURNS };
    struct Event { uint32_t kind; float value; };
    uint32_t &many = in(self, 0x10c);
    if (many >= MOST) return;
    const auto heard = [self, &many](uint32_t kind, float value) { in<Event>(self, 0xc + many * sizeof(Event)) = {kind, value}, many++; };
    int32_t &turned = at<int32_t>(0x13d2e9c);
    switch (message - FIRST) {
    case MOVED:
        heard(IS_AT_X, where & 0xffff);
        heard(IS_AT_Y, where >> 16);
        break;
    case LEFT_DOWN: heard(LEFT, 1); break;
    case LEFT_UP: heard(LEFT, 0); break;
    case RIGHT_DOWN: heard(RIGHT, 1); break;
    case RIGHT_UP: heard(RIGHT, 0); break;
    case MIDDLE_DOWN: heard(MIDDLE, 1); break;
    case MIDDLE_UP: heard(MIDDLE, 0); break;
    case WHEEL:
        turned += (int16_t)(what >> 16);
        heard(TURNS, turned);
        break;
    }
}

// ---- 0xa2e720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall first_named(uint8_t *self, uint32_t) {
    g_repeats_zzzw++;
    Text name;
    text_shared(in<Block>(self, 0x2c), *tell<const Block *>(0xa30980, other<0x134288c>(*in<uint8_t **>(self, 0x20), 0x18), &name));
}

// ---- 0x738b40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_member_ended(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { IS_KNOWN = 1, GROUPS = 0x130646c };
    static const uint32_t TABLES[][2] = {{0, 0xf6aae8}, {4, 0xf6aae4}, {0x40, 0xf6aadc}};
    constexpr float UNTIL_NEXT = 10;
    tables_set(self, TABLES);
    if (in(self, 0x2c) & IS_KNOWN) {
        if (void *const its = in<void *>(self, 0x70)) {
            of(0xcc2090, its);
            memory_free(its);
        }
        in(self, 0x70) = 0;
        uint8_t *const group = other<GROUPS>(self, 0x48);
        if (--in(group, 0x16c) == 0) in<float>(group, 0x170) = UNTIL_NEXT;
        tell(0xbe8230, group + 0x174, self + 0x64, 0u);
    }
    reference_gone(self, 0x48);
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}

// ---- 0x589180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall special_piece_shown(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { HAS_TEXT = 0x400000 };
    static const char *const NAMES[] = {"TrackSpecial_Left", "TrackSpecial_Right", "TrackSpecial_Up", "TrackSpecial_Down"};
    const auto button = [self] { return in<void *>(self, 0x108); };
    const auto picture = [self] { return in<void *>(self, 0x148); };
    const auto seen = [self](float how) {
        for (const uint32_t which : (const uint32_t[]){0x148u, 0x14cu, 0x150u}) in<float>(in<void *>(self, which), 0xc4) = how;
    };
    if (!in(self, 0x104)) {
        tell(0x67a7a0, button(), 0u);
        in(button(), 0x94) |= HAS_TEXT;
        seen(0.3f);
    } else {
        if (in(self, 0x114)) {
            tell(0x67b4b0, button(), self + 0x10c, 0u);
            tell(0x67a7a0, button(), 1u);
        }
        in(button(), 0x94) &= ~HAS_TEXT;
        uint32_t room;
        const uint32_t *const colour = in<uint8_t>(self, 0x154) ? tell<const uint32_t *>(0x402c40, &room, 1.0f, 1.0f, 1.0f, 1.0f) : tell<const uint32_t *>(0x402c40, &room, 0.0f, 0.5f, 1.0f, 0.4f);
        tell(0x67a8e0, button(), *colour);
        seen(1);
    }
    const uint32_t which = in(self, 0x100);
    if (which - 1 < 4) {
        const Found its(0x41cb90, NAMES[which - 1], TEXTS);
        tell(0x6b0230, picture(), &its, 0u);
    } else tell(0x6b01e0, picture(), 0u, 0u);
    if (uint8_t *const other_one = in<uint8_t *>(self, 0x158)) other_one[0x16c] = 1;
}

// ---- 0x4b0a20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *own_design(uint8_t *self) { return design_of(piece_of(self, 0x3ac)); }
void __fastcall track_looks_after(uint8_t *self) {   // each place of the track as what stands at it does
    g_repeats_zzzw++;
    enum : uint32_t { HAS_LOOKS = 0x1000, AT_A_PLACE = 3, MOST = 2 };
    if (!(in(self, 0xe4) & HAS_LOOKS)) return;
    const int32_t each = in<int32_t>(self, 0x370) / in<int32_t>(self, 0x394);
    each_value(in<Node *>(self, 0xcc), [self, each](uint8_t *one) {
        const uint8_t *const car = of<const uint8_t *>(0x4d1840, one);
        if (!car || in(one, 0xb0) != AT_A_PLACE) return;
        const uint32_t kind = car[0x120] > MOST ? (uint32_t)MOST : car[0x120];
        const int32_t place = in<int32_t>(one, 0xbc) / each;
        uint32_t &was = in<uint32_t *>(self, 0x3f0)[place];
        if (was == kind) return;
        was = kind;
        const uint32_t move = tell(0x4afef0, self, place);
        void *const model = model_of(own_design(self));
        const auto now = [self, place]() -> uint32_t & { return in<uint32_t *>(self, 0x38c)[place]; };
        tell(0x869950, model, now(), move);
        now() = move;
    });
}
// ---- 0x4b1d60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall track_place_next(uint8_t *self, int32_t next, int32_t place) {   // (whether there is another after it)
    g_repeats_zzzw++;
    enum : uint32_t { HAS_THINGS = 0x4000 };
    void **const its = in<void **>(self, 0x3a8);
    void *const design = of<uint8_t>(0xbb5120, its) ? *its : its[6];
    void *const first = *in<void **>(design, 0x54);
    if (next < in<int32_t>(*in<void **>(first, 0x18), 0x3c)) return true;
    of(0x4b0760, self);
    tell(0x4ace60, self, 0u);
    if (in(self, 0xe4) & HAS_THINGS && in<uint32_t *>(self, 0x358)[place]) {
        in<uint32_t *>(self, 0x358)[place] = 0;
        in<uint32_t *>(self, 0x364)[place] = 0;
    }
    const auto move = [self, place]() -> uint32_t & { return in<uint32_t *>(self, 0x38c)[place]; };
    void *const model = model_of(own_design(self));
    tell(0x869950, model, move(), 0u);
    move() = 0;
    return false;
}
// ---- 0x4ace60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_goes(uint8_t *self, uint32_t how) {
    g_repeats_zzzw++;
    enum : uint32_t { GOES_ON = 0x400, STANDS = 0, IS_KEPT = 5 };
    uint32_t &now = in(self, 0x354), &time = in(self, 0x3dc);
    if (now == how) return;
    now = how;
    in(self, 0x360) = 0;
    if (!(in(self, 0xe4) & GOES_ON)) return;
    if (how == IS_KEPT) in(self, 0x3e4) = time;
    else if (how == STANDS) {
        int32_t &gone = in<int32_t>(self, 0x3d8);
        if (const int32_t round = in<int32_t>(of<void *>(0x846ae0, piece_of(self, 0x3ac) + 0x40), 0xa0)) gone = (int32_t)(gone + time) % round;
    } else return;
    time = 0;
    in(self, 0x3e0) = 0;
}

// ---- 0x8b7e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void part_named(uint8_t *part, uint32_t offset, Block &name) { text_shared(in<Block>(part, offset), name); }
bool is_changed(uint8_t *self, uint32_t was, uint32_t now) { return tell<int32_t>(0xbce970, self + was, self + now) != 0; }
void __fastcall name_window_ended(uint8_t *self) {   // (what it names has the name typed)
    g_repeats_zzzw++;
    enum : uint32_t { NAMED = 0x13112f0 };
    static const uint32_t TABLES[][2] = {{0, 0xf7a958}, {4, 0xf7a940}};
    tables_set(self, TABLES);
    if (other<NAMED>(self, 0xd8) && is_changed(self, 0xfc, 0xf8)) {
        Text name(in<Block>(self, 0xf8));
        name.shared();
        part_named(other<NAMED>(self, 0xd8), 0x144, name.block);
    }
    deleted(in<void *>(self, 0xf4));
    let_go(in<Block>(self, 0xfc));
    let_go(in<Block>(self, 0xf8));
    reference_gone(self, 0xd8);
    of(0x63a9c0, self);
}
// ---- 0x81b360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall path_window_ended(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { NAMED = 0x130b478 };
    static const uint32_t TABLES[][2] = {{0, 0xf76068}, {4, 0xf76050}, {0xd8, 0xf76048}};
    tables_set(self, TABLES);
    if (other<NAMED>(self, 0xdc) && is_changed(self, 0x100, 0xfc)) part_named(other<NAMED>(self, 0xdc), 0x74, in<Block>(self, 0xfc));
    for (const uint32_t page : (const uint32_t[]){0xf8u, 0x104u, 0x108u, 0x110u, 0x10cu}) deleted(in<void *>(self, page));
    let_go(in<Block>(self, 0x100));
    let_go(in<Block>(self, 0xfc));
    reference_gone(self, 0xdc);
    of(0x63a9c0, self);
}
// ---- 0x8b2dd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sign_window_ended(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { NAMED = 0x1311260 };
    static const uint32_t TABLES[][2] = {{0, 0xf7a520}, {4, 0xf7a508}};
    tables_set(self, TABLES);
    if (other<NAMED>(self, 0xd8) && is_changed(self, 0x110, 0x10c)) part_named(other<NAMED>(self, 0xd8), 0x84, in<Block>(self, 0x10c));
    if (self[0x108]) of(0x8b1690, self);
    for (const uint32_t page : (const uint32_t[]){0xf4u, 0xf8u, 0x100u}) deleted(in<void *>(self, page));
    let_go(in<Block>(self, 0x110));
    let_go(in<Block>(self, 0x10c));
    reference_gone(self, 0xd8);
    of(0x63a9c0, self);
}

// ---- 0xa5d3c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *said_with_name(uint8_t *self, Text *to, uint32_t namer) {
    const Text mark(wide_text("%NAME%"));
    Text name, form;
    const Block &its = *of<const Block *>(namer, &name, in(self, 0x70));
    put_with(to, *tell<const Block *>(0x61cb70, self, &form), mark, its);
    return to;
}
Text *__thiscall research_said(uint8_t *self, Text *to) {
    g_repeats_zzzw++;
    return said_with_name(self, to, 0xa5c260);
}
// ---- 0x9db2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall weather_said(uint8_t *self, Text *to) {
    g_repeats_zzzw++;
    return said_with_name(self, to, 0x9da260);
}

// ---- 0xb890a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lost_animals_forgotten(uint8_t *self) {
    g_repeats_zzzw++;
    const int32_t many = in<int32_t>(self, 0x4c);
    for (int32_t i = 0; i < many; i++) {
        const auto one = [self, i]() -> Reference & { return in<Reference *>(self, 0x48)[i]; };
        uint8_t *const animal = one().its<ANIMAL>();
        if (animal && !of<uint8_t>(0xb45460, animal)) one().let_go();
    }
}

// ---- 0xa874d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { LIGHT = 0x1306ba8 };
void light_placed(uint8_t *light, void *model, int32_t bone) {   // where the bone is
    alignas(16) Turned room;
    tell(0x799780, light, ask<const Turned *>((uint8_t *)model + 8, 8, &room, bone));
}
void __thiscall lamp_moves(uint8_t *self, uint32_t) {   // (a part of the lamp, 0x58 in)
    g_repeats_zzzw++;
    uint8_t *const lamp = self - 0x58;
    if (other<LIGHT>(self, 0x10)) {
        void *const model = looks_of(lamp);
        light_placed(other<LIGHT>(self, 0x10), model, in<int32_t>(self, 8));
    } else if (self[0xc]) deleted(of<void *>(0x833850, lamp));
}
// ---- 0xa87a50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lamp_lit(uint8_t *self) {
    g_repeats_zzzw++;
    kept_anew(self + 0x68, 0xf9122c, of<void *>(0x79a6b0, nullptr), 0xa87450);
    tell(0x79aad0, other<LIGHT>(self, 0x68), self);
    void *const model = looks_of(self);
    light_placed(other<LIGHT>(self, 0x68), model, in<int32_t>(self, 0x60));
    self[0x64] = 1;
}

// ---- 0x8dc760 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void helps_with(uint8_t *button, const Block &name, uint32_t does) {   // what it says when it is pointed at, and does
    {
        Text whole_name;
        const Bytes help(*joined(name, &whole_name.block, "Help"));
        const GameTextRef found((const Text &)help);
        tell(0xbd14e0, button + 0x9c, &found);
    }
    tell(0x6b1330, button, 6u, does);
}
void __fastcall picture_button_made(uint8_t *button, uint32_t does, const Block *name) {
    g_repeats_zzzw++;
    tell(0x67a7a0, button, 1u);
    {
        const Bytes its(*name);
        const Found picture(0x41cab0, its, TEXTS);
        tell(0x67b4b0, button, &picture, 0u);
    }
    const uint32_t plain = at(0x12fdef4), lit = at(0x12fc0c4);
    tell(0x67b710, button, plain, plain, lit, lit, lit, plain, 1u);
    helps_with(button, *name, does);
}
// ---- 0x61b7a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall plain_button_made(uint8_t *button, uint32_t does, const Block *name) {
    g_repeats_zzzw++;
    tell(0x67b800, button, at(0x13038dc), 1u);
    helps_with(button, *name, does);
}

// ---- 0x511e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall station_lit(uint8_t *self, bool is_lit) {   // (what has no lights of its own is never)
    g_repeats_zzzw++;
    enum : uint32_t { BESIDE = 0x12f515c, IS_LIT = 1 };
    const auto can_be = [is_lit](uint8_t *its) { return is_lit && of<uint8_t>(0x506dd0, its) != 0; };
    for (int32_t i = 0; i < in<int32_t>(self, 0x314); i++) {
        const auto its = [self, i] { return in<Reference *>(self, 0x310)[i].its<BESIDE>(); };
        if (!its()) continue;
        const bool is = can_be(its());
        ask(its(), 0x24, (uint32_t)is);
    }
    const bool is = can_be(self);
    const auto lamps = [self, is](uint32_t from, uint32_t apart, uint32_t many) {
        for (uint32_t i = 0; i < many; i++) {
            uint8_t *const lamp = in<uint8_t *>(self, from + i * apart);
            if (lamp && (lamp[0x14] & IS_LIT) != is) tell(0x861050, lamp, (uint32_t)is);
        }
    };
    lamps(0x438, 0x90, 4);
    lamps(0x674, 0x50, 2);
    tell(0x5064b0, self, (uint32_t)is);
}

// ---- 0xa86710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lake_chosen(uint8_t *self, uint8_t *lake) {
    g_repeats_zzzw++;
    if (other<0x13ce3f8>(self, 0x30) == lake) return;
    kept_anew(self + 0x30, 0xf911c4, lake, 0xa85410);
    tell(0xaa3d60, in<void *>(self, 0x24), lake);
    tell(0xa84ac0, self, at(0x10f2190));
}

// ---- 0x48cf20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall amount_said(uint8_t *self, Text *to, uint32_t amount) {   // where the text has its mark, or before it
    g_repeats_zzzw++;
    const Block &form = in<Block>(self, 4);
    const auto said = [amount](Text &room) { return ((const Block *(__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&room, amount, 0); };
    if (tell<int32_t>(0xbd0960, (void *)&form, "#", 0u) == -1) {
        Text its;
        joined(*said(its), &to->block, form);
        return to;
    }
    const Text mark(wide_text("#"));
    Text its;
    put_with(to, form, mark, *said(its));
    return to;
}

// ---- 0xb38560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall descendant_ending(uint8_t *self, Text *to) {   // after the name of one of a later generation
    g_repeats_zzzw++;
    const auto generation = [self] { return in<int32_t>(self, 0x110); };
    if (generation() <= 1) {
        to->block = wide_text("");
        return to;
    }
    Text number, whole_name;
    const Block &its = *numbered(&number.block, generation());
    Bytes name(*joined("AnimalDescendantSuffix", &whole_name.block, its));
    const GameTextRef found((const Text &)name);
    let_go(name.handed_over());
    let_go(whole_name.handed_over());
    let_go(number.handed_over());
    if (tell<uint8_t>(0xbd1420, (void *)&found, 0u)) to->block = words_of(found);
    else numbered(&to->block, generation());
    return to;
}

// ---- 0xb33290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_look_loaded(uint8_t *self) {
    g_repeats_zzzw++;
    struct File {
        uint32_t room[0xd];
        explicit File(const Bytes &path) { tell(0x496610, singleton(0x496040), this, &path); }
        ~File() { of(0xbd99e0, this); }
    } file((Bytes(in<Block>(self, 0x44))));
    {
        const Bytes name(in<Block>(self, 0x48));
        uint32_t found[7];
        tell(0xbd14e0, self + 0x4c, tell(0xb32a80, found, &name, &file, 1u));
        of(0xbd1880, found);
    }
    self[0x7c] = 1;
}

// ---- 0xb462f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { DOING = 0x13d0058 };   // what an animal does, and what for: the last is what it does now
Reference &doing(uint8_t *self, int32_t i) { return in<Reference *>(self, 0x7c)[i]; }
int32_t &last_doing(uint8_t *self) { return in<int32_t>(self, 0x78); }
void __thiscall animal_does(uint8_t *self, void *what) {
    g_repeats_zzzw++;
    enum : uint32_t { USUAL = 0x34 };
    if (last_doing(self) < 0) {
        for (int32_t i = 0; i < in<int32_t>(self, 0x80); i++) deleted(doing(self, i).its<DOING>());
        last_doing(self) = 0;
        void *const usual = ask<void *>(self, USUAL);
        kept_anew<true>((uint8_t *)&doing(self, last_doing(self)), 0xf992ec, usual, 0xb37d60);
    }
    tell(0xb7aba0, of<void *>(0xb44da0, self), what);
    of(0xb83510, other<0x13d0168>(self, 0x5c) + 0x40);
}
// ---- 0xb46530 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *next_doing(uint8_t *self) {   // (nothing when it was one before the last, though that is begun)
    enum : uint32_t { USUAL = 0x34, WHOSE = 0x28 };
    doing(self, last_doing(self)).let_go();
    const auto put = [self](void *what) { kept_anew((uint8_t *)&doing(self, last_doing(self)), 0xf992ec, what, 0xb37d60); };
    if (--last_doing(self) < 0) {
        void *const usual = ask<void *>(self, USUAL);
        last_doing(self) = 0;
        put(usual);
        tell(0xb7aa10, usual, ask(self, WHOSE));
        return usual;
    }
    uint8_t *const before = doing(self, last_doing(self)).its<DOING>();
    if (before) of(0xb7a3f0, before);
    else if (last_doing(self)) next_doing(self);
    else {
        Reference made;
        tell(0xb3a6d0, &made, ask(self, USUAL));
        tell(0xb37d60, &doing(self, last_doing(self)), &made);
        reference_gone(&made, 0);
        of(0xb7a3f0, doing(self, last_doing(self)).its<DOING>());
    }
    return before;
}
void *__fastcall animal_does_next(uint8_t *self) {
    g_repeats_zzzw++;
    return next_doing(self);
}
// ---- 0xb36bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall animal_first_does(uint8_t *self) {   // what it was given to do, else the usual
    g_repeats_zzzw++;
    if (uint8_t *const given = other<DOING>(self, 0x170)) {
        tell(0xb7aa10, given, self);
        nothing_referred(self, 0x170);
        return given;
    }
    void *const room = memory(0xd8);
    void *const usual = room ? tell<void *>(0xb7cd30, room, 0u, 0u, 0u) : nullptr;
    tell(0xb7aa10, usual, self);
    return usual;
}

// ---- 0x4cf470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall train_view_left(uint8_t *self) {   // (a part of the view, 4 in)
    g_repeats_zzzw++;
    enum : uint32_t { SHOWN_AS = 0x30 };
    uint8_t *const view = self - 4;
    of(0x501fb0, self);
    void *const screen = at<void *>(0x13429a8);
    tell(0xa62d60, screen ? screen : singleton(0xa63450), 0u);
    in<int32_t>(self, 0x84) = -1;
    if (other<TRAIN>(self, 0x34) && of<uint8_t>(0x4cdf90, view)) {
        const uint32_t which = in(view, 0x58);
        if (void *const car = tell<void *>(0x561240, of<void *>(0x4ce0e0, view), which)) ask(car, SHOWN_AS, -1, 0u);
    }
    nothing_referred(self, 0x34);
}

// ---- 0xae1e60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall photo_window_ended(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { PHOTO = 0x13ce570 };
    static const uint32_t TABLES[][2] = {{0, 0xf95600}, {4, 0xf955e8}, {0xd4, 0xf955d4}, {0xdc, 0xf955c8}};
    tables_set(self, TABLES);
    for (const uint32_t page : (const uint32_t[]){0x120u, 0x124u, 0x128u, 0x12cu, 0x130u, 0x118u, 0x11cu}) deleted(in<void *>(self, page));
    deleted(other<PHOTO>(self, 0x148));
    if (in(self, 0x144)) of(0xae11a0, other<PHOTO>(self, 0xf8));
    reference_gone(self, 0x148);
    let_go(in<Block>(self, 0x140));
    reference_gone(self, 0xf8);
    of(0x67d000, self + 0xdc);
    of(0x6835a0, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0x5a9cc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall place_on_track(uint8_t *self, int32_t which) {   // the piece that has it, counted from the first; else as for a ride without
    g_repeats_zzzw++;
    enum : uint32_t { HAS_NINE = 0x400000, MANY_WAYS = 2 };
    const auto lines = [self] { return lines_of(other<RIDE>(self, 0x30c)); };
    const auto places = [](uint8_t *piece) {
        void *const shape = shape_of(piece);
        return in(shape, 0x18) & HAS_NINE && in<int32_t>(shape, 0xe4) >= (int32_t)MANY_WAYS ? in<int32_t>(shape, 0xec) : 0;
    };
    for (uint8_t *piece = of<uint8_t *>(0x5d4fd0, lines()); piece; piece = piece_before(piece)) {
        const int32_t its = places(piece);
        if (which < its) {
            void *const room = memory(0x50);
            if (!room) return 0;
            const uint32_t place = in<uint32_t *>(shape_of(piece), 0xf0)[which];
            alignas(16) Turned where;
            return tell(0x58a6c0, room, place, tell(0x5c0720, piece, &where));
        }
        which -= its;
        if (piece == of<uint8_t *>(0x5d5030, lines())) break;
    }
    return tell(0x4bf480, self, which);
}

// ---- 0x6bd2a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __cdecl money_kind() {   // whether the texts have the system's own currency
    g_repeats_zzzw++;
    enum : uint32_t { HAS_NONE = 0xa, HAS = 0xb };
    Text whole_name;
    {
        const Text ending(wide_text("a"));
        Text system;
        const Block &its = *of<const Block *>(0x453630, &system);
        const Text start(wide_text("Money"));
        Text most;
        joined(*joined(start.block, &most.block, its), &whole_name.block, ending.block);
    }
    const Bytes name(whole_name.block);
    return GameTextRef((const Text &)name).chars ? HAS : HAS_NONE;
}

// ---- 0x7feac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl characters_loaded() {
    g_repeats_zzzw++;
    void *const room = memory(0x38);
    at(0x130abe0) = room ? of(0xbdbd90, room) : 0;
    singleton(0xbdadc0);
    {
        const char *const folder = singleton<const char *>(0xc03a80);
        const Text start(folder ? made_by(0xbcfb10, folder) : no_text_in_bytes());
        Text path;
        of(0x7fcc30, tell<void *>(0x403e10, (void *)&start, &path, "Characters"));
    }
    singleton(0xbd9fa0);
}

// ---- 0x7856c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Holder { uint8_t *handle; uint32_t unknown[4]; };
enum : int32_t { HANDS = 7 };
enum : uint32_t { CARRIED = 0x1342768 };
void *hand(uint8_t *self, int32_t i) { return self + 0x60 + i * sizeof(Holder); }
struct Eaten { uint8_t unknown[0x60]; float room, so_far; };
bool __thiscall hands_emptied(uint8_t *self, Eaten *eaten) {   // of what can be thrown in, while there is room
    g_repeats_zzzw++;
    enum : uint32_t { IS_LITTER = 4 };
    bool is_any = false;
    for (int32_t i = 0; i < HANDS; i++) {
        uint8_t *const thing = part_of(hand(self, i), CARRIED);
        if (!thing || !(in(in<void *>(thing, 0xa0), 0x28) & IS_LITTER)) continue;
        const Exact with = (Exact)in<float>(in<void *>(part_of(hand(self, i), CARRIED), 0xa0), 0x50) + eaten->so_far;
        if (with > eaten->room) continue;
        eaten->so_far = (float)with;
        tell(0x783e40, self, i, 0u);
        is_any = true;
    }
    return is_any;
}
// ---- 0x783c60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall hands_looked_at(uint8_t *self) {
    g_repeats_zzzw++;
    const auto person = [self] { return other<PERSON>(self, 0x104); };
    if (!person()) {
        deleted(self);
        return;
    }
    for (int32_t i = 0; i < HANDS; i++) {
        uint8_t *const thing = part_of(hand(self, i), CARRIED);
        if (!thing) continue;
        made_known(thing);
        void *const whole_thing = in<void *>(*(void **)hand(self, i), 0xc);
        if (whole_thing && of(0x46c0a0, whole_thing)) tell(0x7838d0, self, i);
    }
    of(0x7caf00, person());
}

// ---- 0x9c5710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall particles_ended(Heard **self) {   // (each takes itself out of the list as it ends)
    g_repeats_zzzw++;
    enum : uint32_t { GROUP_OF = 0x1341524 };
    tell(0xbe8230, of<void *>(0x9c5560, self), &in<Block>(self, 0x34), 0u);
    while (*self && (*self)->next) deleted((*self)->who);
    if (other<GROUP_OF>(self, 0x18)) of(0x9c7310, other<GROUP_OF>(self, 0x18));
    let_go(in<Block>(self, 0x34));
    reference_gone(self, 0x18);
}

// ---- 0x8b7370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall water_squirted(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { FROM_A_PERSON = 0x19, FROM_NOBODY = 0x1d };
    constexpr float FASTEST = 25, NO_W = 3.402823466e+38f, QUARTER_ROUND = 1.5707963705062866f;
    struct Way { float x, y, z, w; };
    void *const room = memory(0xb0);
    void *const water = room ? tell<void *>(0x9c48e0, room, 0u, 0u, 0u) : nullptr;
    alignas(16) Turned bone;
    ask((uint8_t *)looks_of(self) + 8, 8, &bone, in(self, 0xfc));
    alignas(16) struct { Way ways[3]; uint32_t turns; } round;
    for (uint32_t i = 0; i < 3; i++) round.ways[i] = {bone.rows[i][0], bone.rows[i][1], bone.rows[i][2], NO_W};
    round.turns = 0;
    tell(0xbedac0, &round, &round.ways[2], &round.ways[1]);
    round.turns = 0;
    tell(0xbedd30, &round, QUARTER_ROUND);
    alignas(16) Way speed = {}, from = {bone.rows[3][0], bone.rows[3][1], bone.rows[3][2], NO_W};
    const Way &ahead = round.ways[1];
    speed.x = kept((Exact)ahead.x * FASTEST);
    speed.y = kept((Exact)ahead.y * FASTEST);
    speed.z = kept((Exact)ahead.z * FASTEST);
    speed.w = NO_W;
    const uint32_t kind = other<0x130654c>(self, 0x108) ? FROM_A_PERSON : FROM_NOBODY;
    tell(0x9c52b0, water, &from, &speed, 0u, at(0x13112f8), 1.0f, 1.5f, 1.5f, kind, self + 0x64);
}

// ---- 0x6e0870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall bought_said(uint8_t *self, Text *to, int32_t which) {
    g_repeats_zzzw++;
    if (which) {
        tell(0x6d6ca0, self, to, which - 1);
        return to;
    }
    Text said(called("NumItemsBoughtCondition_Current"));
    {
        const Text mark(wide_text("#"));
        Text number;
        put_in(said.block, mark, *numbered(&number.block, in(self, 0xa4)));
    }
    to->block = said.shared();
    return to;
}

// ---- 0xa83bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pools_listed(uint8_t *self, const Block *folder) {
    g_repeats_zzzw++;
    const auto many = [self] { return in<int32_t>(self, 0xe0); };
    for (Files files(*folder, "*.pool"); files.more(); files.next()) {
        if (files.is_folder()) continue;
        tell(0x460f20, self + 0xdc, many() + 1);
        const FileName name(files);
        Text path;
        const Block &its = *joined_bytes(*folder, &path.block, name.block);
        text_shared(in<Block *>(self, 0xdc)[many() - 1], its);
    }
}

// ---- 0x87f5b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall no_mesh_told(void *, const void *what) {
    g_repeats_zzzw++;
    const char *const name = ((const char *const *)what)[1];
    const Text title(name ? wide_text(name) : no_wide_text()), message(wide_text("Missing mesh data for LOD"));
    complain(title, message);
}

// ---- 0x82ddb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Turned *__thiscall firework_slot(uint8_t *self, Turned *to, int32_t which, bool is_second) {
    g_repeats_zzzw++;
    struct Slot { uint8_t unknown[0x10]; Turned first, second; };
    static_assert(sizeof(Slot) == 0x90);
    if (which >= 0 && which < in<int32_t>(self, 0x1a0)) {
        const Slot &slot = in<const Slot *>(self, 0x19c)[which];
        const uint32_t *const from = (const uint32_t *)(is_second ? &slot.second : &slot.first);
        for (uint32_t i = 0; i < 16; i++) ((uint32_t *)to)[i] = from[i];
        return to;
    }
    char said[0x400];
    {
        Text name;
        // (the text itself is given for the %s, as the game does)
        print(said, "Slot %d in %s", which, *ask<const Block *>(*in<uint8_t **>(self, 0x9c) + 0x44, 8, &name));
    }
    {
        const Text title(wide_text("Missing firework slot matrix")), message(wide_text(said));
        complain(title, message);
    }
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t i = 0; i < 4; i++) to->rows[row][i] = row == i;
    return to;
}

// ---- 0x983450 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_changed(uint8_t *self, const char *called) {   // (what is after a colon is its kind)
    g_repeats_zzzw++;
    Text name(called ? wide_text(called) : no_wide_text());
    {
        const int32_t colon = tell<int32_t>(0xbcef20, &name, (uint32_t)':', -1);
        Text start;
        text_shared(name.block, *part_of_text(name.block, &start.block, 0, colon));
    }
    const Bytes its(name.block);
    uint32_t found[7];
    tell(0x983230, in<void *>(self, 8), tell(0x9835e0, found, &its, in(self, 0xc), 1u));
    of(0xbd1880, found);
}

// ---- 0x9e4530 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall rain_is(uint8_t *self, uint32_t how) {
    g_repeats_zzzw++;
    struct Kind { float lasts; uint32_t colour; float wide, high, deep, fast, least, most; };
    static const Kind KINDS[] = {{15, 0xaf6f6faf, 0.5f, 0.75f, 0.5f, 1, 0.025f, 0.05f}, {20, 0xaf4f4f8f, 0.7f, 1, 0.7f, 2, 0.05f, 0.05f}, {30, 0xaf4f4f6f, 1, 1.5f, 1, 3, 0.05f, 0.075f}};
    enum : uint32_t { MANY = 0x10f0e60, FALLS = 0x10f0e6c, MORE = 0x80, SIZE = 0x30 };
    int32_t &many = in<int32_t>(self, 0x28);
    in(self, 0x58) = 0;
    in(self, 0xe0) = 0;
    of(0x9e2e60, self);
    in(self, 0xe0) = how;
    if (how - 1 < 3) {
        const Kind &its = KINDS[how - 1];
        many = at<int32_t>(MANY + (how - 1) * 4);
        in<float>(self, 0x5c) = its.lasts;
        in(self, 0x3c) = at(FALLS + (how - 1) * 4);
        in(self, 0xbc) = its.colour;
        in<float>(self, 0xc0) = its.wide;
        in<float>(self, 0xc4) = its.high;
        in<float>(self, 0xc8) = its.deep;
        in<float>(self, 0xd0) = its.fast;
        in<float>(self, 0xd4) = its.least;
        in<float>(self, 0xd8) = its.most;
    }
    const Exact each = (Exact)many / in<int32_t>(self, 0x3c), part = (Exact)in<float>(self, 0x14) / in<float>(self, 0x5c);
    in<float>(self, 0x58) = (float)((part + part) * each);
    if (many >= in<int32_t>(self, 0x24)) tell(0x9e30f0, self + 0x20, many + (int32_t)MORE);
    for (int32_t i = 0; i < many; i++) of(0x9e2640, in<uint8_t *>(self, 0x20) + i * SIZE);
}

// ---- 0xb9d990 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall is_in_the_way(uint8_t *self, int32_t x, int32_t y) {
    g_repeats_zzzw++;
    enum : uint32_t { SQUARE = 0x18, OWNER = 0xb8 };
    if (x < 0 || y < 0 || x >= in<int32_t>(self, 0x64) || y >= in<int32_t>(self, 0x68)) return false;
    const int32_t whose = *(const int32_t *)(in<uint8_t *>(self, 0x6c) + (in<int32_t>(self, 0x64) * y + x) * SQUARE);
    if (whose < 0) return false;
    const auto owner = [self, whose] { return in<uint8_t *>(self, 0x74) + whose * OWNER; };
    const auto its = [&owner] { return other<0x13d0634>(owner(), 0x5c); };
    if (!*owner() || !its()) return false;
    for (const Heard *one = in<const Heard *>(its(), 0xb4); one && one->next; one = one->next)
        if (tell<uint8_t>(0xb888c0, one->who, x, y)) return true;
    return false;
}

// ---- 0x8b4160 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall hose_ended(uint8_t *self) {
    g_repeats_zzzw++;
    enum : uint32_t { IS_OPEN = 1, MANY = 4, MEMBERS = 0x130654c, SOUNDS = 0x1311234, ENDED_BY = 0x471cd0 };
    static const uint32_t TABLES[][2] = {{0, 0xf7a6b8}, {4, 0xf7a6b0}, {0x58, 0xf7a6a8}};
    tables_set(self, TABLES);
    if (in(self, 0x54) & IS_OPEN) of(0x8b3a50, self);
    for (uint32_t i = 0; i < MANY; i++) {
        const auto its = [self, i] { return in<Reference *>(self, 0x7c)[i].its<MEMBERS>(); };
        if (its()) of(0x763380, its());
    }
    int32_t &sound = in<int32_t>(self, 0x60);
    if (sound >= 0) {
        tell(0xcdede0, (void *)SOUNDS, sound);
        sound = -1;
    }
    for (Node *one; (one = in<Node *>(self, 0x64))->next;) {   // references of its own
        unlink(one);
        if (uint8_t *const its = (uint8_t *)one->value) {
            in(its, 0) = 0xf26ae0;
            forget(its);
            memory_free(its);
        }
        memory_free(one);
    }
    if (uint32_t *const its = in<uint32_t *>(self, 0x158)) {
        *its = 0xf284e0;
        memory_free(its);
    }
    of(0x63ab90, self + 0x88);
    let_go(in<Block>(self, 0x84));
    if (void *&all = in<void *>(self, 0x7c)) {   // an array made with new[], its count before it
        uint32_t *const head = (uint32_t *)all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, sizeof(Reference), *head, ENDED_BY);
        memory_free_aligned(head);
        all = nullptr;
    }
    of(0xcd2b50, self + 0x58);
    of(0x833c50, self);
}

// ---- 0x822880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall owner_spreads(uint8_t *self) {   // to all those round what it has, and round them
    g_repeats_zzzw++;
    enum : uint32_t { OWNER = 0x130b530, BESIDE = 0x130b540, WAYS = 4, ENDS = 1 };
    const auto waiting = [] { return at<Node *>(0x10f0784); };
    const auto owner = [](uint8_t *one) { return other<OWNER>(one, 0xdc); };
    for (Node *one; (one = waiting())->next;) {
        uint8_t *const its = (uint8_t *)one->value;
        if (its && owner(its) != self) {
            for (uint32_t i = 0; i < WAYS; i++) {
                uint8_t *const beside = other<BESIDE>(its, 0x6c + i * sizeof(Reference));
                if (!beside || in(beside, 0x100) == ENDS || owner(beside) == self) continue;
                deleted(owner(beside));
                Node *const added = (Node *)memory(sizeof(Node));
                if (added) added->value = beside;
                Node *const last = at<Node *>(0x10f0794);
                added->next = last->next;
                last->next->prev = added;
                added->prev = last;
                last->next = added;
            }
            tell(0x821ae0, self, its, 0u);
        }
        unlink(one);
        memory_free(one);
    }
}

// ---- 0x510990 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Bone { int32_t which; uint32_t unknown[2]; uint8_t is_of_second, unknownd[0x13]; };
struct Bones { Bone *all; int32_t many; };
void __thiscall bones_found(uint8_t *self, Bones *bones, Block name, int32_t many) {   // numbered from 1, in either model (the name is let go here)
    g_repeats_zzzw++;
    Text start(name);
    int32_t found = 0;
    for (int32_t i = 0; i < many; i++) {
        if (found >= bones->many) tell(0x50ff10, bones, found + many + 1);
        char its[0x100];
        print(its, "%s%.2d", letters_of(start.block), found + 1);
        const auto bone_in = [self, &its](uint32_t model) {
            const Text called(wide_text(its));
            return ask<int32_t>(in<void *>(self, model), 0, &called);
        };
        int32_t bone = bone_in(0x420);
        if (bone >= 0) bones->all[found].which = bone;
        else {
            bone = bone_in(0x424);
            if (bone < 0) continue;
            bones->all[found].which = bone;
            bones->all[found].is_of_second = 1;
        }
        found++;
    }
    tell(0x50ff10, bones, found);
}

// ---- 0x500ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_photo_begun(uint8_t *self, bool is_kept) {   // from the first piece that has something to see
    g_repeats_zzzw++;
    enum : uint32_t { NOT_A_RIDE = 5, NOTHING = 0, KEPT_FIRST = 3, IS_A_LOOP = 3, IS_SPECIAL = 0x40, PLAIN = 7 };
    const auto ride = [self]() -> uint8_t *& { return in<uint8_t *>(self, 0xbc); };
    const auto let_ride_go = [&ride, self] {
        if (ride()) tell(0x59ab70, ride(), self + 0x28);
        ride() = nullptr;
    };
    uint32_t &state = in(self, 0xb0);
    let_ride_go();
    if (!in(self, 0xb4) || !in(in<void *>(self, 0xb4), 0x70)) {
        let_ride_go();
        in(self, 0xb8) = 0;
        state = 0;
        return;
    }
    if (!is_kept) of(0x500860, self + 0x104);
    uint8_t *const train = part_in(in<void *>(self, 0xb4), TRAIN);
    in<uint8_t *>(self, 0xb8) = train;
    if (!train) {
        state = NOT_A_RIDE;
        return;
    }
    if (!in(train, 0x66c) && !of<uint8_t>(0x5a1b70, train)) {
        tell(0x4fe5d0, self, (uint32_t)NOTHING);
        return;
    }
    ride() = other<RIDE>(in<uint8_t *>(self, 0xb8), 0x360);
    if (ride()) tell(0x59ab30, ride(), self + 0x28);
    uint8_t *&piece = in<uint8_t *>(self, 0xc0);
    in(self, 0xc4) = 0;
    piece = nullptr;
    for (uint8_t *one = of<uint8_t *>(0x5d4fd0, lines_of(ride())); one; one = piece_before(one)) {
        void *const shape = shape_of(one);
        if ((in(shape, 0x10) != IS_A_LOOP && !(in(shape, 0x18) & IS_SPECIAL)) || in(shape, 0x64) == PLAIN) continue;
        piece = one;
        break;
    }
    if (!piece) {
        let_ride_go();
        in(self, 0xb8) = 0;
        state = 0;
        return;
    }
    in<uint8_t *>(self, 0xc4) = piece;
    tell(0x4fe5d0, self, KEPT_FIRST + (uint32_t)is_kept);
}

// ---- 0xb105f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall carcass_of(uint8_t *self) {   // (loaded when it is not yet)
    g_repeats_zzzw++;
    void *const all = singleton(0x8839b0);
    const Block &kind = in<Block>(self, 0x98);
    Text path;
    {
        const Text folder(wide_text("Objects\\Carcass\\"));
        joined(folder.block, &path.block, kind);
    }
    const auto found = [&] { return tell<void *>(0x661660, all, &path, &kind); };
    void *its = found();
    if (!its) {
        tell(0x881f60, all, path.shared());
        its = found();
    }
    return its ? in<void *>(its, 0xcc) : nullptr;
}

// ---- 0x497890 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall line_is_ahead(uint8_t *self, const Block *line) {   // read up to it
    g_repeats_zzzw++;
    enum : uint32_t { AT_THE_END = 2 };
    const uint32_t length = (*line)->length;
    while (in(self, 0x818) != AT_THE_END) {
        const Text read(no_wide_text());
        if (tell(0x497300, self, &read) == length && is_same(*(const Text *)line, read)) return true;
    }
    return false;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7e16d0[] = {0x6a, 0xff, 0x68, 0xa0, 0x8f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::ThoughtWithName", 0x7e16d0, first_0x7e16d0, (&thought_with_name), &g_repeats_zzzw);
static const uint8_t first_0x598910[] = {0x6a, 0xff, 0x68, 0x60, 0x1e, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::LabelWritten", 0x598910, first_0x598910, (&label_written), &g_repeats_zzzw);
static const uint8_t first_0xbdac20[] = {0x6a, 0xff, 0x68, 0xf8, 0xdb, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::LibraryIsThere", 0xbdac20, first_0xbdac20, (&library_is_there), &g_repeats_zzzw);
static const uint8_t first_0x544740[] = {0x6a, 0xff, 0x68, 0xda, 0xcd, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::RideModeText", 0x544740, first_0x544740, (&ride_mode_text), &g_repeats_zzzw);
static const uint8_t first_0x567e40[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x7c, 0x02, 0x00, 0x00};
REWRITE("RepeatsZZZW::TrainStands", 0x567e40, first_0x567e40, (&train_stands), &g_repeats_zzzw);
static const uint8_t first_0x56f410[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0x83, 0x7e, 0x60, 0x0d, 0x0f, 0x85, 0x8d, 0x01};
REWRITE("RepeatsZZZW::TrainMeetsBlock", 0x56f410, first_0x56f410, (&train_meets_block), &g_repeats_zzzw);
static const uint8_t first_0xa9f6a0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x28, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZW::WaterLevelled", 0xa9f6a0, first_0xa9f6a0, (&water_levelled), &g_repeats_zzzw);
static const uint8_t first_0xaa15a0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x45, 0x28, 0x33, 0xdb, 0x57};
REWRITE("RepeatsZZZW::WaterDried", 0xaa15a0, first_0xaa15a0, (&water_dried), &g_repeats_zzzw);
static const uint8_t first_0x59d540[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf3, 0x24, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZW::CircuitBegun", 0x59d540, first_0x59d540, (&circuit_begun), &g_repeats_zzzw);
static const uint8_t first_0x4470b0[] = {0x6a, 0xff, 0x68, 0xe4, 0x9d, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::CardLookedUp", 0x4470b0, first_0x4470b0, (&card_looked_up), &g_repeats_zzzw);
static const uint8_t first_0x5036d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xde, 0x8f, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZW::NumberButtonShown", 0x5036d0, first_0x5036d0, (&number_button_shown), &g_repeats_zzzw);
static const uint8_t first_0x47e700[] = {0x6a, 0xff, 0x68, 0xd5, 0xdd, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::DrawingMade", 0x47e700, first_0x47e700, (&drawing_made), &g_repeats_zzzw);
static const uint8_t first_0x63f310[] = {0x6a, 0xff, 0x68, 0xab, 0x17, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::DateAndTime", 0x63f310, first_0x63f310, (&date_and_time), &g_repeats_zzzw);
static const uint8_t first_0x4f0a70[] = {0x6a, 0xff, 0x68, 0xec, 0x71, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::StatePicture", 0x4f0a70, first_0x4f0a70, (&state_picture), &g_repeats_zzzw);
static const uint8_t first_0xb4d6c0[] = {0x6a, 0xff, 0x68, 0xf6, 0x52, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::AnimalWindowEnded", 0xb4d6c0, first_0xb4d6c0, (&animal_window_ended), &g_repeats_zzzw);
static const uint8_t first_0xb8e820[] = {0x6a, 0xff, 0x68, 0xab, 0x92, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::FeederMade", 0xb8e820, first_0xb8e820, (&feeder_made), &g_repeats_zzzw);
static const uint8_t first_0x8099c0[] = {0x6a, 0xff, 0x68, 0x69, 0xca, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::LoadingEnded", 0x8099c0, first_0x8099c0, (&loading_ended), &g_repeats_zzzw);
static const uint8_t first_0xb242b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x81, 0xbe};
REWRITE("RepeatsZZZW::AnimalEats", 0xb242b0, first_0xb242b0, (&animal_eats), &g_repeats_zzzw);
static const uint8_t first_0xc00680[] = {0x8b, 0x81, 0x0c, 0x01, 0x00, 0x00, 0x83, 0xf8, 0x1f, 0x0f, 0x83, 0x53, 0x01, 0x00};
REWRITE("RepeatsZZZW::MouseHeard", 0xc00680, first_0xc00680, (&mouse_heard), &g_repeats_zzzw);
static const uint8_t first_0xa2e720[] = {0x6a, 0xff, 0x68, 0x98, 0xc9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::FirstNamed", 0xa2e720, first_0xa2e720, (&first_named), &g_repeats_zzzw);
static const uint8_t first_0x738b40[] = {0x6a, 0xff, 0x68, 0x3a, 0xd5, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::GroupMemberEnded", 0x738b40, first_0x738b40, (&group_member_ended), &g_repeats_zzzw);
static const uint8_t first_0x589180[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb0, 0x10, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZW::SpecialPieceShown", 0x589180, first_0x589180, (&special_piece_shown), &g_repeats_zzzw);
static const uint8_t first_0x4b0a20[] = {0x83, 0xec, 0x0c, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xe4, 0x00, 0x00, 0x00, 0xc1, 0xe8};
REWRITE("RepeatsZZZW::TrackLooksAfter", 0x4b0a20, first_0x4b0a20, (&track_looks_after), &g_repeats_zzzw);
static const uint8_t first_0x4b1d60[] = {0x56, 0x8b, 0xf1, 0x57, 0x8b, 0xbe, 0xa8, 0x03, 0x00, 0x00, 0x8b, 0xcf, 0xe8, 0xaf};
REWRITE("RepeatsZZZW::TrackPlaceNext", 0x4b1d60, first_0x4b1d60, (&track_place_next), &g_repeats_zzzw);
static const uint8_t first_0x4ace60[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x3b, 0x86, 0x54, 0x03, 0x00, 0x00, 0x0f};
REWRITE("RepeatsZZZW::TrackGoes", 0x4ace60, first_0x4ace60, (&track_goes), &g_repeats_zzzw);
static const uint8_t first_0x8b7e90[] = {0x6a, 0xff, 0x68, 0xd2, 0x5b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::NameWindowEnded", 0x8b7e90, first_0x8b7e90, (&name_window_ended), &g_repeats_zzzw);
static const uint8_t first_0x81b360[] = {0x6a, 0xff, 0x68, 0x92, 0xde, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::PathWindowEnded", 0x81b360, first_0x81b360, (&path_window_ended), &g_repeats_zzzw);
static const uint8_t first_0x8b2dd0[] = {0x6a, 0xff, 0x68, 0x32, 0x55, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::SignWindowEnded", 0x8b2dd0, first_0x8b2dd0, (&sign_window_ended), &g_repeats_zzzw);
static const uint8_t first_0xa5d3c0[] = {0x6a, 0xff, 0x68, 0xac, 0x29, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::ResearchSaid", 0xa5d3c0, first_0xa5d3c0, (&research_said), &g_repeats_zzzw);
static const uint8_t first_0x9db2d0[] = {0x6a, 0xff, 0x68, 0x7c, 0x58, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::WeatherSaid", 0x9db2d0, first_0x9db2d0, (&weather_said), &g_repeats_zzzw);
static const uint8_t first_0xb890a0[] = {0x83, 0xec, 0x08, 0x8b, 0x41, 0x4c, 0x85, 0xc0, 0x89, 0x0c, 0x24, 0x0f, 0x8e, 0xe4};
REWRITE("RepeatsZZZW::LostAnimalsForgotten", 0xb890a0, first_0xb890a0, (&lost_animals_forgotten), &g_repeats_zzzw);
static const uint8_t first_0xa874d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZW::LampMoves", 0xa874d0, first_0xa874d0, (&lamp_moves), &g_repeats_zzzw);
static const uint8_t first_0xa87a50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd8, 0x4d, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZW::LampLit", 0xa87a50, first_0xa87a50, (&lamp_lit), &g_repeats_zzzw);
static const uint8_t first_0x8dc760[] = {0x6a, 0xff, 0x68, 0x98, 0x7f, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::PictureButtonMade", 0x8dc760, first_0x8dc760, (&picture_button_made), &g_repeats_zzzw);
static const uint8_t first_0x61b7a0[] = {0x6a, 0xff, 0x68, 0x88, 0xbd, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::PlainButtonMade", 0x61b7a0, first_0x61b7a0, (&plain_button_made), &g_repeats_zzzw);
static const uint8_t first_0x511e90[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x14, 0x03, 0x00, 0x00, 0x33};
REWRITE("RepeatsZZZW::StationLit", 0x511e90, first_0x511e90, (&station_lit), &g_repeats_zzzw);
static const uint8_t first_0xa86710[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0x4c, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZW::LakeChosen", 0xa86710, first_0xa86710, (&lake_chosen), &g_repeats_zzzw);
static const uint8_t first_0x48cf20[] = {0x6a, 0xff, 0x68, 0xac, 0xe8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::AmountSaid", 0x48cf20, first_0x48cf20, (&amount_said), &g_repeats_zzzw);
static const uint8_t first_0xb38560[] = {0x6a, 0xff, 0x68, 0x86, 0x36, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::DescendantEnding", 0xb38560, first_0xb38560, (&descendant_ending), &g_repeats_zzzw);
static const uint8_t first_0xb33290[] = {0x6a, 0xff, 0x68, 0xc0, 0x30, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::AnimalLookLoaded", 0xb33290, first_0xb33290, (&animal_look_loaded), &g_repeats_zzzw);
static const uint8_t first_0xb462f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x38, 0x49, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZW::AnimalDoes", 0xb462f0, first_0xb462f0, (&animal_does), &g_repeats_zzzw);
static const uint8_t first_0xb46530[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x60, 0x49, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZW::AnimalDoesNext", 0xb46530, first_0xb46530, (&animal_does_next), &g_repeats_zzzw);
static const uint8_t first_0xb36bd0[] = {0x6a, 0xff, 0x68, 0x6b, 0x34, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::AnimalFirstDoes", 0xb36bd0, first_0xb36bd0, (&animal_first_does), &g_repeats_zzzw);
static const uint8_t first_0x4cf470[] = {0x53, 0x56, 0x57, 0x8b, 0xd9, 0xe8, 0x36, 0x2b, 0x03, 0x00, 0xa1, 0xa8, 0x29, 0x34};
REWRITE("RepeatsZZZW::TrainViewLeft", 0x4cf470, first_0x4cf470, (&train_view_left), &g_repeats_zzzw);
static const uint8_t first_0xae1e60[] = {0x6a, 0xff, 0x68, 0xe4, 0xba, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::PhotoWindowEnded", 0xae1e60, first_0xae1e60, (&photo_window_ended), &g_repeats_zzzw);
static const uint8_t first_0x5a9cc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2b, 0x30, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZW::PlaceOnTrack", 0x5a9cc0, first_0x5a9cc0, (&place_on_track), &g_repeats_zzzw);
static const uint8_t first_0x6bd2a0[] = {0x6a, 0xff, 0x68, 0x96, 0xf9, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::MoneyKind", 0x6bd2a0, first_0x6bd2a0, (&money_kind), &g_repeats_zzzw);
static const uint8_t first_0x7feac0[] = {0x6a, 0xff, 0x68, 0x46, 0xb8, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::CharactersLoaded", 0x7feac0, first_0x7feac0, (&characters_loaded), &g_repeats_zzzw);
static const uint8_t first_0x7856c0[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x55, 0x56, 0x57, 0x89, 0x4c, 0x24};
REWRITE("RepeatsZZZW::HandsEmptied", 0x7856c0, first_0x7856c0, (&hands_emptied), &g_repeats_zzzw);
static const uint8_t first_0x783c60[] = {0x53, 0x8b, 0xd9, 0x8a, 0x83, 0x1c, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x75, 0x43};
REWRITE("RepeatsZZZW::HandsLookedAt", 0x783c60, first_0x783c60, (&hands_looked_at), &g_repeats_zzzw);
static const uint8_t first_0x9c5710[] = {0x6a, 0xff, 0x68, 0xd6, 0x3e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::ParticlesEnded", 0x9c5710, first_0x9c5710, (&particles_ended), &g_repeats_zzzw);
static const uint8_t first_0x8b7370[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x9e, 0x5a, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZW::WaterSquirted", 0x8b7370, first_0x8b7370, (&water_squirted), &g_repeats_zzzw);
static const uint8_t first_0x6e0870[] = {0x6a, 0xff, 0x68, 0x26, 0x4a, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::BoughtSaid", 0x6e0870, first_0x6e0870, (&bought_said), &g_repeats_zzzw);
static const uint8_t first_0xa83bb0[] = {0x6a, 0xff, 0x68, 0x43, 0x45, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::PoolsListed", 0xa83bb0, first_0xa83bb0, (&pools_listed), &g_repeats_zzzw);
static const uint8_t first_0x87f5b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x96, 0x39, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZW::NoMeshTold", 0x87f5b0, first_0x87f5b0, (&no_mesh_told), &g_repeats_zzzw);
static const uint8_t first_0x82ddb0[] = {0x6a, 0xff, 0x68, 0x22, 0xf5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::FireworkSlot", 0x82ddb0, first_0x82ddb0, (&firework_slot), &g_repeats_zzzw);
static const uint8_t first_0x983450[] = {0x6a, 0xff, 0x68, 0x0b, 0xd7, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::SoundChanged", 0x983450, first_0x983450, (&sound_changed), &g_repeats_zzzw);
static const uint8_t first_0x9e4530[] = {0x56, 0x57, 0x8b, 0xf1, 0x33, 0xff, 0x89, 0x7e, 0x58, 0x89, 0xbe, 0xe0, 0x00, 0x00};
REWRITE("RepeatsZZZW::RainIs", 0x9e4530, first_0x9e4530, (&rain_is), &g_repeats_zzzw);
static const uint8_t first_0xb9d990[] = {0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x4c, 0x24, 0x0c, 0x85, 0xc9, 0x56, 0x57, 0x0f, 0x8c};
REWRITE("RepeatsZZZW::IsInTheWay", 0xb9d990, first_0xb9d990, (&is_in_the_way), &g_repeats_zzzw);
static const uint8_t first_0x8b4160[] = {0x6a, 0xff, 0x68, 0x86, 0x57, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::HoseEnded", 0x8b4160, first_0x8b4160, (&hose_ended), &g_repeats_zzzw);
static const uint8_t first_0x822880[] = {0x83, 0xec, 0x10, 0xa1, 0x84, 0x07, 0x0f, 0x01, 0x89, 0x0c, 0x24, 0x83, 0x38, 0x00};
REWRITE("RepeatsZZZW::OwnerSpreads", 0x822880, first_0x822880, (&owner_spreads), &g_repeats_zzzw);
static const uint8_t first_0x510990[] = {0x6a, 0xff, 0x68, 0x0a, 0x99, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::BonesFound", 0x510990, first_0x510990, (&bones_found), &g_repeats_zzzw);
static const uint8_t first_0x500ab0[] = {0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x8f, 0xbc, 0x00, 0x00, 0x00, 0x33, 0xdb, 0x3b, 0xcb};
REWRITE("RepeatsZZZW::RidePhotoBegun", 0x500ab0, first_0x500ab0, (&ride_photo_begun), &g_repeats_zzzw);
static const uint8_t first_0xb105f0[] = {0x6a, 0xff, 0x68, 0x8b, 0x07, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::CarcassOf", 0xb105f0, first_0xb105f0, (&carcass_of), &g_repeats_zzzw);
static const uint8_t first_0x497890[] = {0x6a, 0xff, 0x68, 0x78, 0xf6, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZW::LineIsAhead", 0x497890, first_0x497890, (&line_is_ahead), &g_repeats_zzzw);
