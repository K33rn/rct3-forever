// Short functions that pass something on to what a thing refers to: told when it is there, asked for a number or an answer, and a coaster's
// pieces gone through one after the other (what each does is said at its head by the addresses of what it calls where nothing else is known).
#include "exact_math.h"
#include "references.h"

namespace {

volatile long g_repeats_zzzr;

// what a reference `at` in a thing refers to
template <uint32_t ID> uint8_t *other(void *self, uint32_t at) { return reference(self, at).its<ID>(); }
enum : uint32_t { DISPLAY = 0x1310f90, RIDE = 0x12f54e0, PIECE = 0x12f5608, LINE = 0x12f5638, RIDE_OF_CAR = 0x12f5544, CARD = 0x13ce468, ACT = 0x13ce834, SEAT = 0x12f4e84, SCENE = 0x13d0188, ANIMAL = 0x13ce968, ATTRACTION = 0x130b5c8 };
uint32_t shape_flags(void *part) { return in(ask<void *>(part, 0x94), 0x18); }
uint8_t *piece_after(void *piece) { return other<PIECE>(piece, 0x174); }
uint8_t *piece_before(void *piece) { return other<PIECE>(piece, 0x158); }
void *kind_of_ride(void *ride) { return in<void *>(of<void *>(0x59acc0, ride), 0x6f4); }
uint8_t *facts_of(void *kind) { return of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, kind)); }

// ---- 0x836bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall display_on(uint8_t *self) {
    g_repeats_zzzr++;
    if (!other<DISPLAY>(self, 0x17c)) return;
    other<DISPLAY>(self, 0x17c)[0x91] = 1;
    of(0x9814b0, other<DISPLAY>(self, 0x17c) + 0x44);
    ask(self + 0x14c, 0);
}
// ---- 0x836d00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall display_off(uint8_t *self) {
    g_repeats_zzzr++;
    if (!other<DISPLAY>(self, 0x17c)) return;
    other<DISPLAY>(self, 0x17c)[0x91] = 0;
    ask(self + 0x14c, 0);
}
// ---- 0x836360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall display_shown(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const its = other<DISPLAY>(self, 0x17c);
    if (void *const by = in<void *>(self, 0x1a0)) {
        ask(by, 4, its);
        return;
    }
    if (!its) return;
    tell(0x6630d0, singleton(0x41b0b0), its);
    tell(0x6621b0, singleton(0x41b0b0), 1u);
}

// ---- 0xb22600 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall act_begun(uint8_t *self, uint32_t) {
    g_repeats_zzzr++;
    enum : uint32_t { ALONE = 0xc, READY = 6, WAITING = 4 };
    uint32_t &state = in(self, 0x78);
    self[0xe1] = 1;
    uint8_t *const with = other<ACT>(self, 0x98);
    if (!with) {
        state = ALONE;
        return;
    }
    if (!ask<uint8_t>(with, 0x48)) return;
    const uint32_t both = of<uint8_t>(0xb35710, of<void *>(0xb7a5a0, self)) ? READY : WAITING;
    state = both;
    in(other<ACT>(self, 0x98), 0x78) = both;
}

// ---- 0x7f7760 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall seat_taken(uint8_t *self) {
    g_repeats_zzzr++;
    in(self, 0x8c) = 0;
    const auto seat = [self] { return other<SEAT>(self, 0x44); };
    void *const on = of<void *>(0x4d18c0, seat());
    ask(on, 0x94, seat() + 0x70, in(seat(), 0xbc));
    in(seat(), 0xb8) = 1;
    if (tell<uint8_t>(0x4d2800, seat(), 1u, 0u)) self[0x98] = self[0x99] = 1;
    return true;
}

// ---- 0x564550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall place_in_line(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const line = other<LINE>(self, 0xd8);
    if (!line) return 0;
    const uint32_t start = in(line, 0x120);
    return tell(0x5d6e80, line, in(self, 0xbc)) + start;
}

// ---- 0xaf18c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall window_redone(uint8_t *self) {
    g_repeats_zzzr++;
    enum : uint32_t { WINDOW = 0x1341354 };
    of(0x98dda0, other<WINDOW>(self, 0x5c));
    if (void *const part = in<void *>(other<WINDOW>(self, 0x5c), 0x94)) of(0x99c1a0, in<void *>(part, 0x158));
    of<float>(0xaf1290, self);
}

// ---- 0x420630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall design_chosen(uint8_t *self, uint32_t which) {
    g_repeats_zzzr++;
    tell(0x41e400, self, ~0u);
    self[0x184] = 0;
    in(self, 0x188) = ~0u;
    const auto design = [self] { return other<ATTRACTION>(self, 0x12c); };
    if (design()) {
        in(design(), 0x1b0) = which;
        void *const file = in<void *>(design(), 0x9c);
        const bool has_number = (int32_t)(in(file, 8) & 0xffff0000) >= 0x20000;
        const uint32_t number = has_number ? in(file, 0xe8) : ~0u;
        uint8_t *const shown = at<uint8_t *>(0x1106e38);
        in(shown, 0x844) = tell(0x45ef10, shown + 0x84c, which, number);
        tell(0x833650, design(), 1u);
    }
    ask(self, 0xe4);
}

// ---- 0x5a7d00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall asked_of_ride(uint8_t *self, uint32_t what) {
    g_repeats_zzzr++;
    uint8_t *const ride = other<RIDE>(self, 0x360);
    return ride ? tell(0x59b880, ride, what) : 0;
}
// ---- 0x4c1680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effects_told(uint8_t *self) {
    g_repeats_zzzr++;
    if (uint8_t *const its = other<0x12f4b34>(self, 0xe8)) of(0x981b10, its + 0x40);
}
// ---- 0xb2d560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall value_handed(uint8_t *self) {
    g_repeats_zzzr++;
    if (!self[0xb4]) return;
    if (uint8_t *const its = other<0x13d0680>(self, 0x94)) tell(0xbad230, its, in(self, 0xb0));
}

// ---- 0xaf0300 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t ID, uint32_t SCALE> int32_t scaled(uint8_t *self) {
    uint8_t *const its = other<ID>(self, 0xf4);
    if (!its) return 0;
    const float scale = in<float>(its, SCALE);
    return whole(ask<Exact>(its, 0x24) * scale);
}
int32_t __fastcall scaled_one(uint8_t *self) {
    g_repeats_zzzr++;
    return scaled<0x13ce628, 0x40>(self);
}
// ---- 0xad72c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall scaled_other(uint8_t *self) {
    g_repeats_zzzr++;
    return scaled<0x13ce508, 0x44>(self);
}

// ---- 0x8b70f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall visitor_out(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const its = other<0x130654c>(self, 0x108);
    if (!its) return;
    of(0x763380, its);
    of(0x8b6fb0, self);
}
// ---- 0x79a090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall handed_on(uint8_t *self, uint32_t what) {
    g_repeats_zzzr++;
    if (uint8_t *const its = other<0x13cdef8>(self, 0x4c0)) tell(0xa86f60, its, what);
    return true;
}
// ---- 0x4b51e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall has_ride(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const car = other<RIDE_OF_CAR>(self, 0x44);
    return car && other<RIDE>(car, 0x360);
}

// ---- 0x5c1590 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall fits_between(uint8_t *self) {
    g_repeats_zzzr++;
    enum : uint32_t { NEEDS_AFTER = 0x20000, AFTER = 0x40000, NEEDS_BEFORE = 0x80000, BEFORE = 0x100000 };
    void *const shape = ask<void *>(self + 0x40, 0x94);
    if (!in(shape, 0x30) || !in(shape, 0x34)) return false;
    if (in(shape, 0x18) & NEEDS_AFTER) {
        uint8_t *const after = piece_after(self);
        if (!after || !(shape_flags(after + 0x40) & AFTER)) return false;
    }
    if (in(shape, 0x18) & NEEDS_BEFORE) {
        uint8_t *const before = piece_before(self);
        if (!before || !(shape_flags(before + 0x40) & BEFORE)) return false;
    }
    return true;
}

// ---- 0x566390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Stretch { uint32_t unknown, starts, unknown8[2], ends, unknown14[3]; };   // of a line
static_assert(sizeof(Stretch) == 0x20);
void __thiscall next_stretch_freed(uint8_t *self, uint32_t) {
    g_repeats_zzzr++;
    enum : uint32_t { LEAVING = 0xd, STOPPED = 0x26, HELD = 0x1e, LET_ON = 0x32 };
    if (in(self, 0x60) != LEAVING) return;
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    const auto held = [self](int32_t i) { return tell<uint8_t *>(0x5d6860, of<void *>(0x564420, self), i); };
    for (int32_t i = 0; i < in<int32_t>(line(), 0x140); i++) {
        float back = (float)((Exact)in<float>(self, 0x68) - in<float>(self, 0x6c));
        tell(0x5dbcd0, line(), &back);
        const float front = in<float>(self, 0x68);
        if (!tell<uint8_t>(0x5dbbf0, line(), in<Stretch *>(line(), 0x13c)[i].starts, back, front)) continue;
        if (in(held(i), 0x60) != STOPPED) continue;
        ask(self, 0x34, (uint32_t)HELD);
        in<int32_t>(self, 0x27c) = i;
        uint8_t *const its = held(i);
        in(its, 0x280) = in(self, 0x120);
        in(its, 0x60) = LET_ON;
    }
}

// ---- 0x568860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Answer { uint8_t unknown[0x28], is_done, unknown29[3]; uint32_t what; };
void __thiscall stretch_awaited(uint8_t *self, Answer *answer) {
    g_repeats_zzzr++;
    enum : uint32_t { LET_ON = 0x32, STOPPED = 0x26, WAITING = 0x2c };
    const auto train = [self] { return other<RIDE_OF_CAR>(self, 0x44); };
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    int32_t i = 0, last = in<int32_t>(train(), 0x6b0) - 1;
    const int32_t only = in<int32_t>(self, 0x280);
    if (only >= 0 && only < in<int32_t>(train(), 0x6b0)) i = only, last = only + 1;
    for (; i < last; i++) {
        uint8_t *const car = tell<uint8_t *>(0x5a7300, train(), i);
        uint8_t *const its_line = line();
        const float front = in<float>(car, 0x68);
        float back = (float)((Exact)in<float>(car, 0x68) - in<float>(car, 0x6c));
        tell(0x5dbcd0, other<LINE>(car, 0xd8), &back);
        const Stretch &its = in<Stretch *>(its_line, 0x13c)[in(self, 0x27c)];
        if (tell<uint8_t>(0x5dbc60, its_line, back, front, its.starts, its.ends)) break;
    }
    if (i != last) return;
    ask(self, 0x34, (uint32_t)(in(self, 0x60) == LET_ON ? STOPPED : WAITING));
    answer->is_done = 1;
    answer->what = 0;
}

// ---- 0xa7c440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall number_looked_up(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const its = other<0x13ce3bc>(self, 0x1c8);
    return its ? tell(0xaa0250, at<void *>(0x13cdfe4), in(its, 0x13c)) : 0;
}

// ---- 0xac8e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Colour { uint8_t blue, green, red, alpha; };
void coloured(void *window, Colour colour) { tell(0x6ad0b0, window, colour); }
void __fastcall card_coloured(uint8_t *self) {
    g_repeats_zzzr++;
    if (uint8_t *const card = other<CARD>(self, 0x108)) coloured(self, in<Colour>(card, 0x40));
}
// ---- 0xacb0e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colour_taken(uint8_t *self) {
    g_repeats_zzzr++;
    const auto card = [self] { return other<CARD>(self, 0xe8); };
    if (!card()) return;
    const Colour its = in<Colour>(card(), 0x40);
    in(self, 0x110) = its.blue;
    in(self, 0x10c) = its.green;
    in(self, 0x108) = its.red;
    in(self, 0x114) = its.alpha;
    coloured(in<void *>(self, 0x128), in<Colour>(card(), 0x40));
    if (void *const after = in<void *>(self, 0x104)) ask(after, 0xe4);
}

// ---- 0xa2e430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void all_set(uint8_t *self, uint32_t to) {
    const auto lists = [self] { return other<0x134288c>(self, 0x18); };
    for (uint32_t list = 0; list < 2; list++)
        for (int32_t i = 0; i < of<int32_t>(0xa301e0, lists()); i++) tell(0xa30510, lists(), list, i, to);
}
void __fastcall all_off(uint8_t *self) {
    g_repeats_zzzr++;
    all_set(self, 0);
}
// ---- 0xa2e2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall all_on(uint8_t *self) {
    g_repeats_zzzr++;
    all_set(self, 1);
}

// ---- 0x5e8260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Swap { uint32_t from, to; };   // of a piece for another
void __fastcall pieces_swapped(uint8_t *self) {
    g_repeats_zzzr++;
    const auto ride = [self] { return other<RIDE>(self, 0x50); };
    for (int32_t i = 0;; i++) {
        void *const kind = kind_of_ride(ride());
        const int32_t many = facts_of(kind)[1] < 2 ? 0 : in<int32_t>(kind, 0x148);
        if (i >= many) break;
        Swap *const swap = in<Swap *>(kind_of_ride(ride()), 0x14c) + i;
        for (uint8_t *piece = other<PIECE>(self, 0x6c); piece; piece = piece_before(piece)) {
            if (tell<uint8_t>(0x5d4d20, self, swap, piece)) piece = tell<uint8_t *>(0x5e7240, self, swap, piece);
            if (piece == other<PIECE>(self, 0x88)) break;
        }
    }
}

// ---- 0x84a8d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall asked_of_its(uint8_t *self, uint32_t, uint32_t what) {
    g_repeats_zzzr++;
    uint8_t *const its = other<0x130bbcc>(self, 0xb0);
    return its ? ask<uint8_t>(its, 0x20, self, what) : 0;
}

// ---- 0x8b6730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sounds_stopped(uint8_t *self) {
    g_repeats_zzzr++;
    int32_t &sound = in<int32_t>(self, 0xa4);
    if (sound >= 0) {
        tell(0xcdede0, (void *)0x13112fc, sound);
        sound = -1;
    }
    if (uint8_t *const its = other<0x13417cc>(self, 0xc0)) of(0x9d5970, its);
    of(0x8338b0, self);
}
// ---- 0x8b6e80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effects_ended(uint8_t *self) {
    g_repeats_zzzr++;
    enum : uint32_t { NONE = ~0u, EFFECTS = 0x133a380 };
    uint32_t &one = in(self, 0xdc), &first = in(self, 0x94), &second = in(self, 0x98);
    if (uint8_t *const its = other<0x13417cc>(self, 0xc0)) of(0x9d4ea0, its);
    else if (one != NONE) {
        tell(0x94eeb0, at<void *>(EFFECTS), one, 0u);
        one = NONE;
    }
    if (first != NONE) {
        tell(0x94ef60, at<void *>(EFFECTS), first);
        first = NONE;
        tell(0x94ef60, at<void *>(EFFECTS), second);
        second = NONE;
    }
    in(self, 0x1f0) = 1;
    in(self, 0x90) = 0;
}

// ---- 0xb70be0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_gone(uint8_t *self, uint8_t *which) {
    g_repeats_zzzr++;
    if (other<ANIMAL>(self, 0x94) != which && other<ANIMAL>(self, 0x78) != which) return;
    void *const window = in<void *>(self, 0x6c);
    if (window && in(window, 0x28)) of(0x6a65b0, window);
}

// ---- 0xbaf160 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Met { uint32_t unknown; uint8_t *handle; uint32_t unknown8[4]; };
static_assert(sizeof(Met) == 0x18);
// How much two have the same friends: each of one's, the more the later they met, if the other has not met them as lately.
Exact __thiscall unlike(uint8_t *self, void *who) {
    g_repeats_zzzr++;
    if (!who) return 1;
    constexpr float LATELY = 300, A_WHILE = 600, SHARE = 1 / 300.0f;
    const auto its = [self] { return other<0x1306c44>(self, 0x1f0); };
    const auto has_met = [](void *one, void *other, float since) { return tell<uint8_t>(0x7a2de0, one, other, since) != 0; };
    const auto met = [](void *one, void *other) { return tell<Exact>(0x7a2e90, one, other); };
    float all = 0;
    for (int32_t i = 0; i < in<int32_t>(its(), 0x44); i++) {
        void *const friend_ = in<void *>(in<Met *>(its(), 0x48)[i].handle, 0xc);
        if (!friend_ || !has_met(its() + 0x40, friend_, LATELY)) continue;
        const float close = kept((LATELY - met(its() + 0x40, friend_)) * SHARE);
        Exact more = close;
        if (has_met(who, friend_, LATELY)) more = 0;
        else if (has_met(who, friend_, A_WHILE)) more = (met(who, friend_) - LATELY) * close * SHARE;
        all = kept(more + all);
    }
    if (in<int32_t>(its(), 0x44) <= 0) return 0;
    return all / (Exact)in<int32_t>(its(), 0x44);
}

// ---- 0x84b5f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall attraction_let_go(uint8_t *self) {
    g_repeats_zzzr++;
    if (void *const counted = in<void *>(self, 0xb0)) {
        in(counted, 0x38)--;
        in(self, 0xb0) = 0;
    }
    if (uint8_t *const its = other<ATTRACTION>(self, 0x54)) {
        tell(0x83fc50, singleton(0x841750), its);
        kept_anew(self + 0x54, 0xf2776c, nullptr, 0x733a90);
    }
    if (uint8_t *const its = other<0x130bbcc>(self, 0x70)) {
        ask(its + 0x40, 0x3c);
        ask(other<0x130bbcc>(self, 0x70) + 0x40, 0x40);
    }
    int32_t &light = in<int32_t>(self, 0xa4);
    if (light >= 0) {
        tell(0x44a690, at<void *>(0x1106cf8), light);
        light = -1;
    }
    ask(self, 0x60);
}

// ---- 0xb8c150 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall how_full(uint8_t *self) {   // (-1: there is room, 0, 1: too many)
    g_repeats_zzzr++;
    if (!other<SCENE>(self, 0xe0)) return 0;
    const int32_t least = of<int32_t>(0xb88850, self), most = of<int32_t>(0xb896b0, other<SCENE>(self, 0xe0));
    const int32_t many = of<int32_t>(0xb89610, other<SCENE>(self, 0xe0));
    return many <= least ? -1 : many >= most - 1;
}

// ---- 0x768f80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall seat_lost(uint8_t *self, void *on) {
    g_repeats_zzzr++;
    enum : uint32_t { SITTING_DOWN = 8, SITTING = 0xa, GOING = 7 };
    Reference &seat = reference(self, 0x2bc);
    const auto its = [&seat] { return seat.its<SEAT>(); };
    if (!its() || of<void *>(0x4d18c0, its()) != on || its()[0xc0]) return;
    its()[0xc0] = 1;
    const uint32_t state = in(self, 0x190);
    if (state == SITTING_DOWN || state == SITTING) ask(its(), 0x44);
    else {
        const uint32_t next = state == GOING && in<int32_t>(self, 0x194) >= 4 ? GOING : 0;
        of(0x7ce720, self);
        of(0x7622d0, &seat);
        tell(0x7cd220, self, next, next);
    }
    tell(0x759690, self, -0.05f, 0u);
}

// ---- 0x44ea10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall height_above(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const its = other<ANIMAL>(self, 0x48);
    if (!its) return 0;
    return (Exact)in<float>(of<void *>(0xb448b0, its), 0x34) + in<float>(self, 0x168);
}

// ---- 0x52c350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pivot_found(uint8_t *self, uint8_t *shape) {
    g_repeats_zzzr++;
    tell(0x507950, self, shape);
    {
        const Text name(wide_text(words(0xf2e2c4)));
        in(self, 0x208) = ask(shape + 8, 0, &name);
    }
    if (in(self, 0x208) != ~0u) return;
    const Text title(wide_text(words(0xf37c10)));
    Text called;
    const Text *const its = of<const Text *>(0xbdb590, &called, in(shape, 0xc));
    ((void(__fastcall *)(const Text *, const Text *))0x468450)(&title, its);
}

// ---- 0xa9a980 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Place { uint32_t x, y, z; };   // (as words)
void __thiscall design_moved(uint8_t *self, uint32_t how, Place to) {
    g_repeats_zzzr++;
    in<Place>(self, 0x1c4) = to;
    if (uint8_t *const design = other<ATTRACTION>(self, 0x144)) tell(0x82fb30, design, how, &to);
}

// ---- 0x4c74d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall time_chosen(uint8_t *self) {
    g_repeats_zzzr++;
    uint8_t *const ride = other<RIDE>(other<RIDE_OF_CAR>(self, 0x40), 0x360);
    const float usual = in<float>(of<void *>(0x59b030, ride), 0x108);
    return ((Exact(__stdcall *)(float, float))0x475230)(0.5f, 2.0f) * usual;
}

// ---- 0x75ae90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Whereabouts { Place turned; uint32_t unknownc; float x, y, z; uint32_t unknown1c; };
void __thiscall wait_felt(uint8_t *self, float time) {
    g_repeats_zzzr++;
    constexpr float FAST = 3.5f, A_SHARE = 1 / 30.0f;
    if (in(self, 0x194) != ~0u) {
        uint8_t *const on = part_of(self + 0x1c0, 0x12f4b54);
        if (on && in(on, 0x354) == 3) {
            union { Whereabouts its; float words[8]; } now;
            tell(0x6f0f60, &now, on + 0x230);
            if (now.words[1] > FAST && time * (Exact)A_SHARE > ((Exact(__cdecl *)())0x475180)())
                if (uint8_t *const feels = other<0x130694c>(self, 0x31c)) of(0x7854e0, feels);
        }
    }
    tell(0x7de330, self, time);
}

// ---- 0x5e6550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t pieces_in(int32_t *kind) { return of<uint8_t>(0xbb4230, kind) ? kind[0] : kind[0x130 / 4]; }
void __fastcall other_half_used(uint8_t *self) {   // each piece made anew with the one half the list further on
    g_repeats_zzzr++;
    const auto ride = [self] { return other<RIDE>(self, 0x50); };
    uint8_t *piece = of<uint8_t *>(0x5d4fd0, self);
    while (piece) {
        int32_t which = 0;
        for (; which < pieces_in((int32_t *)kind_of_ride(ride())); which++) {
            void *const one = in<void **>(kind_of_ride(ride()), 4)[which];
            if (ask<void *>(piece + 0x40, 0x94) == one) break;
        }
        const int32_t half = pieces_in((int32_t *)kind_of_ride(ride())) / 2;
        which += which < half ? half : -half;
        const uint32_t with = tell(0x59a550, ride(), which);
        uint8_t *const made = tell<uint8_t *>(0x5dbad0, self, with, piece, 1u);
        ask(piece, 0, 1u);
        tell(0x5e63f0, self, made);
        piece = piece_before(made);
        if (piece && piece == other<PIECE>(self, 0x6c)) break;
    }
}

// ---- 0x5d9640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_told(uint8_t *self, uint32_t what) {
    g_repeats_zzzr++;
    for (uint8_t *piece = of<uint8_t *>(0x5d4fd0, self), *next; piece; piece = next) {
        next = piece_before(piece);
        tell(0x5cc740, piece, what);
        if (next && next == other<PIECE>(self, 0x6c)) break;
    }
}
// ---- 0x5d9cf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_told_too(uint8_t *self, uint32_t what) {
    g_repeats_zzzr++;
    for (uint8_t *piece = of<uint8_t *>(0x5d4fd0, self); piece;) {
        tell(0x5cd4d0, piece, what);
        piece = piece_before(piece);
        if (piece == other<PIECE>(self, 0x6c)) break;
    }
}
// ---- 0x5d9af0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *before_unless_last(void *train, uint8_t *piece) {   // (none after the last)
    uint8_t *const next = piece_before(piece);
    return next && next != other<PIECE>(train, 0x6c) ? next : nullptr;
}
void __thiscall pieces_from_the_back_told(uint8_t *self, uint32_t what) {
    g_repeats_zzzr++;
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, self); piece; piece = before_unless_last(self, piece)) tell(0x5bdc00, piece, what);
}
// ---- 0x5d9a00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_from_the_back_told_both(uint8_t *self, uint32_t one, uint32_t other_) {
    g_repeats_zzzr++;
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, self); piece; piece = before_unless_last(self, piece)) tell(0x5ca360, piece, one, other_);
}

// ---- 0x5c9370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_long(void *part) {
    void *const shape = ask<void *>(part, 0x94);
    return in(shape, 0x18) & 0x400000 && in<int32_t>(shape, 0xe4) >= 3 && in(shape, 0x170);
}
bool __thiscall goes_beside(uint8_t *self, uint8_t *who) {   // (what it is given is the part at 0x40 of a piece)
    g_repeats_zzzr++;
    if (is_long(self)) return false;
    uint8_t *const place = part_of(who + 0xbc, 0x130bbec);
    if (!place) return false;
    uint8_t *const piece = ask<uint8_t *>(place + 0x40, 0x88);
    if (!piece || is_long(piece + 0x40)) return false;
    const auto are_side_by_side = [](uint8_t *one, uint8_t *next) { return one && next && of<uint8_t *>(0x5c6e30, one) == next; };
    uint8_t *const left = other<PIECE>(self, 0x118);
    if (are_side_by_side(left, piece_before(piece))) return true;
    uint8_t *const right = other<PIECE>(self, 0x134);
    return are_side_by_side(right, piece_after(piece));
}

// ---- 0xa9a720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall square_chosen(uint8_t *self, uint32_t what) {
    g_repeats_zzzr++;
    uint8_t *const map = other<0x13ce3d8>(self, 0x198);
    void *const square = map ? tell<void *>(0xabd360, map, (uint32_t)self[0x1b8], (uint32_t)self[0x1b9]) : nullptr;
    if (square) of(0xabbc00, square);
    else tell(0x5f7900, self, what);
}

// ---- 0x4c5a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_put_back(uint8_t *self, uint32_t) {
    g_repeats_zzzr++;
    enum : uint32_t { ON_A_RIDE = 0xf };
    if (in(of<void *>(0x4c5890, self), 0x194) != ON_A_RIDE) return;
    ask(other<0x12f5300>(self, 0x5c), 0x44);
    in<Place>(other<0x12f5300>(self, 0x5c), 0xa0) = in<Place>(self, 0xb0);
}

// ---- 0x586b40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Box { uint32_t ends[6]; };
void __fastcall ground_marked(uint8_t *self) {
    g_repeats_zzzr++;
    const auto piece = [self] { return piece_of(self, 0x1d4); };
    if (!piece()) return;
    for (uint32_t side = 0; side < 4; side++)
        in(self, 0x1fc + side * 4) = tell(0x4d0cb0, at<void *>(0x12f4e4c), 4u, in(piece(), 0x64), in(piece(), 0x68), in(piece(), 0x6c), side, self);
    Box box;
    tell(0x843900, &box);
    ask(piece() + 0x40, 0x1c, &box);
    const uint32_t x = in(piece(), 0x64), y = in(piece(), 0x68);
    uint32_t &mark = in(self, 0x20c);
    const auto marks = [] { return singleton(0x47dbd0); };
    tell(0x734360, marks(), mark);
    uint8_t *const design = design_of(piece());
    Box same;
    tell(0x8439b0, &same, &box);
    mark = tell(0x735d20, marks(), same, x, y, design, -1, 1u);
    const auto beside = [&](uint32_t to_x, uint32_t to_y) { tell(0x7359a0, marks(), mark, to_x, to_y); };
    beside(x + 1, y);
    beside(x - 1, y);
    beside(x, y + 1);
    beside(x, y - 1);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x836bd0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x94, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0xb3};
REWRITE("RepeatsZZZR::DisplayOn", 0x836bd0, first_0x836bd0, (&display_on), &g_repeats_zzzr);
static const uint8_t first_0x836d00[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x94, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::DisplayOff", 0x836d00, first_0x836d00, (&display_off), &g_repeats_zzzr);
static const uint8_t first_0x836360[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa0, 0x01, 0x00, 0x00, 0x85, 0xc0, 0x8a, 0x86, 0x94};
REWRITE("RepeatsZZZR::DisplayShown", 0x836360, first_0x836360, (&display_shown), &g_repeats_zzzr);
static const uint8_t first_0xb22600[] = {0x53, 0x56, 0x8b, 0xf1, 0xb3, 0x01, 0x88, 0x9e, 0xe1, 0x00, 0x00, 0x00, 0x8a, 0x86};
REWRITE("RepeatsZZZR::ActBegun", 0xb22600, first_0xb22600, (&act_begun), &g_repeats_zzzr);
static const uint8_t first_0x7f7760[] = {0x56, 0x8b, 0xf1, 0xc7, 0x86, 0x8c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x8a};
REWRITE("RepeatsZZZR::SeatTaken", 0x7f7760, first_0x7f7760, (&seat_taken), &g_repeats_zzzr);
static const uint8_t first_0x564550[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xf0, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::PlaceInLine", 0x564550, first_0x564550, (&place_in_line), &g_repeats_zzzr);
static const uint8_t first_0xaf18c0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x74, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x60};
REWRITE("RepeatsZZZR::WindowRedone", 0xaf18c0, first_0xaf18c0, (&window_redone), &g_repeats_zzzr);
static const uint8_t first_0x420630[] = {0x53, 0x56, 0x57, 0x6a, 0xff, 0x8b, 0xf1, 0xe8, 0xc4, 0xdd, 0xff, 0xff, 0xc6, 0x86};
REWRITE("RepeatsZZZR::DesignChosen", 0x420630, first_0x420630, (&design_chosen), &g_repeats_zzzr);
static const uint8_t first_0x5a7d00[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x78, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::AskedOfRide", 0x5a7d00, first_0x5a7d00, (&asked_of_ride), &g_repeats_zzzr);
static const uint8_t first_0x4c1680[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::EffectsTold", 0x4c1680, first_0x4c1680, (&effects_told), &g_repeats_zzzr);
static const uint8_t first_0xb2d560[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xb4, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x0f, 0x84, 0xb8};
REWRITE("RepeatsZZZR::ValueHanded", 0xb2d560, first_0xb2d560, (&value_handed), &g_repeats_zzzr);
static const uint8_t first_0xaf0300[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x0c, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZR::ScaledOne", 0xaf0300, first_0xaf0300, (&scaled_one), &g_repeats_zzzr);
static const uint8_t first_0xad72c0[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x0c, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZR::ScaledOther", 0xad72c0, first_0xad72c0, (&scaled_other), &g_repeats_zzzr);
static const uint8_t first_0x8b70f0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x20, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::VisitorOut", 0x8b70f0, first_0x8b70f0, (&visitor_out), &g_repeats_zzzr);
static const uint8_t first_0x79a090[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd8, 0x04, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::HandedOn", 0x79a090, first_0x79a090, (&handed_on), &g_repeats_zzzr);
static const uint8_t first_0x4b51e0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x48};
REWRITE("RepeatsZZZR::HasRide", 0x4b51e0, first_0x4b51e0, (&has_ride), &g_repeats_zzzr);
static const uint8_t first_0x5c1590[] = {0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x40, 0x8d, 0x4e, 0x40, 0xff, 0x90, 0x94, 0x00};
REWRITE("RepeatsZZZR::FitsBetween", 0x5c1590, first_0x5c1590, (&fits_between), &g_repeats_zzzr);
static const uint8_t first_0x566390[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x83, 0x7e, 0x60, 0x0d, 0x0f, 0x85, 0x44, 0x02};
REWRITE("RepeatsZZZR::NextStretchFreed", 0x566390, first_0x566390, (&next_stretch_freed), &g_repeats_zzzr);
static const uint8_t first_0x568860[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x33, 0xed, 0x84};
REWRITE("RepeatsZZZR::StretchAwaited", 0x568860, first_0x568860, (&stretch_awaited), &g_repeats_zzzr);
static const uint8_t first_0xa7c440[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xe0, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::LookedUp", 0xa7c440, first_0xa7c440, (&number_looked_up), &g_repeats_zzzr);
static const uint8_t first_0xac8e40[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x20, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::CardColoured", 0xac8e40, first_0xac8e40, (&card_coloured), &g_repeats_zzzr);
static const uint8_t first_0xacb0e0[] = {0x51, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZR::ColourTaken", 0xacb0e0, first_0xacb0e0, (&colour_taken), &g_repeats_zzzr);
static const uint8_t first_0xa2e430[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0xbb, 0x01, 0x00, 0x00, 0x00, 0x8d};
REWRITE("RepeatsZZZR::AllOff", 0xa2e430, first_0xa2e430, (&all_off), &g_repeats_zzzr);
static const uint8_t first_0xa2e2d0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0xbb, 0x01, 0x00, 0x00, 0x00, 0x8d};
REWRITE("RepeatsZZZR::AllOn", 0xa2e2d0, first_0xa2e2d0, (&all_on), &g_repeats_zzzr);
static const uint8_t first_0x5e8260[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x33, 0xff, 0x8b, 0xe9, 0x89, 0x7c, 0x24, 0x10, 0x8d};
REWRITE("RepeatsZZZR::PiecesSwapped", 0x5e8260, first_0x5e8260, (&pieces_swapped), &g_repeats_zzzr);
static const uint8_t first_0x84a8d0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xc8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::AskedOfIts", 0x84a8d0, first_0x84a8d0, (&asked_of_its), &g_repeats_zzzr);
static const uint8_t first_0x8b6730[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa4, 0x00, 0x00, 0x00, 0x85, 0xc0, 0x57, 0x7c, 0x15};
REWRITE("RepeatsZZZR::SoundsStopped", 0x8b6730, first_0x8b6730, (&sounds_stopped), &g_repeats_zzzr);
static const uint8_t first_0x8b6e80[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::EffectsEnded", 0x8b6e80, first_0x8b6e80, (&effects_ended), &g_repeats_zzzr);
static const uint8_t first_0xb70be0[] = {0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xac, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZR::AnimalGone", 0xb70be0, first_0xb70be0, (&animal_gone), &g_repeats_zzzr);
static const uint8_t first_0xbaf160[] = {0x83, 0xec, 0x0c, 0x53, 0x8b, 0x5c, 0x24, 0x14, 0x33, 0xc0, 0x3b, 0xd8, 0x56, 0x8b};
REWRITE("RepeatsZZZR::Unlike", 0xbaf160, first_0xbaf160, (&unlike), &g_repeats_zzzr);
static const uint8_t first_0x84b5f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf8, 0x10, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZR::AttractionLetGo", 0x84b5f0, first_0x84b5f0, (&attraction_let_go), &g_repeats_zzzr);
static const uint8_t first_0xb8c150[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xf8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::HowFull", 0xb8c150, first_0xb8c150, (&how_full), &g_repeats_zzzr);
static const uint8_t first_0x768f80[] = {0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8a, 0x85, 0xd4, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x8d};
REWRITE("RepeatsZZZR::SeatLost", 0x768f80, first_0x768f80, (&seat_lost), &g_repeats_zzzr);
static const uint8_t first_0x44ea10[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x60, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x4c};
REWRITE("RepeatsZZZR::HeightAbove", 0x44ea10, first_0x44ea10, (&height_above), &g_repeats_zzzr);
static const uint8_t first_0x52c350[] = {0x6a, 0xff, 0x68, 0xbe, 0xad, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZR::PivotFound", 0x52c350, first_0x52c350, (&pivot_found), &g_repeats_zzzr);
static const uint8_t first_0xa9a980[] = {0x8b, 0x54, 0x24, 0x0c, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x0c, 0x8d, 0x86, 0xc4};
REWRITE("RepeatsZZZR::DesignMoved", 0xa9a980, first_0xa9a980, (&design_moved), &g_repeats_zzzr);
static const uint8_t first_0x4c74d0[] = {0x51, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0, 0x75, 0x3a, 0x8b, 0x47};
REWRITE("RepeatsZZZR::TimeChosen", 0x4c74d0, first_0x4c74d0, (&time_chosen), &g_repeats_zzzr);
static const uint8_t first_0x75ae90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x56, 0x57, 0x8b, 0xf9, 0x83};
REWRITE("RepeatsZZZR::WaitFelt", 0x75ae90, first_0x75ae90, (&wait_felt), &g_repeats_zzzr);
static const uint8_t first_0x5e6550[] = {0x53, 0x56, 0x8b, 0xf1, 0xe8, 0x77, 0xea, 0xfe, 0xff, 0x8b, 0xd8, 0x85, 0xdb, 0x0f};
REWRITE("RepeatsZZZR::OtherHalfUsed", 0x5e6550, first_0x5e6550, (&other_half_used), &g_repeats_zzzr);
static const uint8_t first_0x5d9640[] = {0x53, 0x57, 0x8b, 0xd9, 0xe8, 0x87, 0xb9, 0xff, 0xff, 0x8b, 0xf8, 0x85, 0xff, 0x0f};
REWRITE("RepeatsZZZR::PiecesTold", 0x5d9640, first_0x5d9640, (&pieces_told), &g_repeats_zzzr);
static const uint8_t first_0x5d9cf0[] = {0x55, 0x57, 0x8b, 0xe9, 0xe8, 0xd7, 0xb2, 0xff, 0xff, 0x8b, 0xf8, 0x85, 0xff, 0x0f};
REWRITE("RepeatsZZZR::PiecesToldToo", 0x5d9cf0, first_0x5d9cf0, (&pieces_told_too), &g_repeats_zzzr);
static const uint8_t first_0x5d9af0[] = {0x55, 0x57, 0x8b, 0xe9, 0xe8, 0x17, 0xb4, 0xff, 0xff, 0x8b, 0xf8, 0x85, 0xff, 0x0f};
REWRITE("RepeatsZZZR::PiecesFromTheBackTold", 0x5d9af0, first_0x5d9af0, (&pieces_from_the_back_told), &g_repeats_zzzr);
static const uint8_t first_0x5d9a00[] = {0x55, 0x57, 0x8b, 0xe9, 0xe8, 0x07, 0xb5, 0xff, 0xff, 0x8b, 0xf8, 0x85, 0xff, 0x0f};
REWRITE("RepeatsZZZR::PiecesFromTheBackToldBoth", 0x5d9a00, first_0x5d9a00, (&pieces_from_the_back_told_both), &g_repeats_zzzr);
static const uint8_t first_0x5c9370[] = {0x53, 0x8b, 0xd9, 0x8b, 0x03, 0x55, 0xff, 0x90, 0x94, 0x00, 0x00, 0x00, 0x8b, 0x48};
REWRITE("RepeatsZZZR::GoesBeside", 0x5c9370, first_0x5c9370, (&goes_beside), &g_repeats_zzzr);
static const uint8_t first_0xa9a720[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xb0, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZR::SquareChosen", 0xa9a720, first_0xa9a720, (&square_chosen), &g_repeats_zzzr);
static const uint8_t first_0x4c5a90[] = {0x56, 0x8b, 0xf1, 0xe8, 0xf8, 0xfd, 0xff, 0xff, 0x83, 0xb8, 0x94, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZR::GuestPutBack", 0x4c5a90, first_0x4c5a90, (&guest_put_back), &g_repeats_zzzr);
static const uint8_t first_0x586b40[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xec, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZR::GroundMarked", 0x586b40, first_0x586b40, (&ground_marked), &g_repeats_zzzr);
