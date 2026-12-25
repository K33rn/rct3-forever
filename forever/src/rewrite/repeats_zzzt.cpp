// Sixty more functions that ask what a thing refers to: trains on their line and in their order, what ends with a thing, pools' tiles, texts put
// together, places in a design.
#include "referred.h"

namespace {

volatile long g_repeats_zzzt;

struct Place { float x, y, z; };
uint32_t as_word(float v) { return *(const uint32_t *)&v; }
typedef const float (*Turned)[4];

// ---- 0x77be30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool wants_none(void *person, uint32_t of_what) { return !tell<uint8_t>(0x7837d0, other<0x130694c>(person, 0x31c), of_what, ~0u); }
uint8_t __thiscall offered(uint8_t *self, uint8_t *who) {
    g_repeats_zzzt++;
    enum : uint32_t { OPEN = 0xb };
    if (in(self, 0x7c) != OPEN || !wants_none(who, 1) || !wants_none(who, 2)) return 0;
    const uint32_t price = in(self, 0xac);
    return tell<uint8_t>(0x7589f0, who, of(0x483f00, in<void *>(in<void *>(self, 0x9c), 0xc)), price);
}

// ---- 0x5ee9a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall builder_stepped_back(uint8_t *self) {
    g_repeats_zzzt++;
    in(self, 0xbc) = 1;
    const auto piece = [self] { return other<PIECE>(self, 0x100); };
    if (!piece()) return;
    tell(0x5f22f0, of<void *>(0x5ec260, self), self);
    kept_anew(self + 0x100, 0xf35618, piece_before(piece()), 0x4e6410);
    if (!piece()) return;
    if (void *const shown = of<void *>(0x4d1840, self)) in(shown, 0xb8) = in(shown, 0xbc) = 0;
    in(self, 0x134) = 3;
    in(self, 0x11c) = 1;
    in(self, 0x120) = in(self, 0x124) = in(self, 0x128) = 0;
    of(0x5ede30, self);
    tell(0x5f21a0, of<void *>(0x5ec260, self), self);
}

// ---- 0x848c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall design_set_down(uint8_t *self, uint32_t which, const Place *to) {
    g_repeats_zzzt++;
    Place &its = in<Place>(self, which ? 0x48 : 0x3c);
    its = *to;
    if (uint8_t *const design = other<ATTRACTION>(self, 0x54)) tell(0x82fb30, design, which, &its);
}

// ---- 0x5a6bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct FileRead {   // opened by the game's files
    uint32_t words[0x34 / 4];
    ~FileRead() { of(0xbd99e0, this); }
};
void *__fastcall track_file_opened(const Block *folder, const Block *name, void *to) {   // (kept in a folder of its own name)
    g_repeats_zzzt++;
    Text path;
    {
        Text start, own, before;
        joined(*joined(*joined(*joined(*folder, &start.block, "\\"), &own.block, *name), &before.block, "\\"), &path.block, *name);
    }
    const Bytes its_path(path.block), its_name(*name);
    FileRead file;
    const uint32_t opened = tell(0x496610, singleton(0x496040), &file, &its_path.block);
    tell(0x560c60, to, &its_name.block, opened, 1u);
    return to;
}

// ---- 0xb885c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall person_forgotten(uint8_t *self, uint8_t *who) {
    g_repeats_zzzt++;
    Reference &its = reference(self, 0x190);
    if (its.its<0x13064a0>() == who) its.let_go();
}
// ---- 0xaf0ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall may_be_closed(uint8_t *self) {
    g_repeats_zzzt++;
    if (in(self, 0x50)) return false;
    uint8_t *const its = other<0x1341354>(self, 0x5c);
    return !its || !of(0x989080, its);
}
// ---- 0x5c45e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_given(uint8_t *self, void *ride) {
    g_repeats_zzzt++;
    kept_anew(self + 0x13c, 0xf3b08c, ride, 0x560f00);
    tell(0x84b150, self + 0x40, ride);
    if (uint8_t *const its = other<0x12f561c>(self, 0x19c)) tell(0x84b150, its + 0x40, ride);
}

// ---- 0x4eb1f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall piece_picked(uint8_t *self) {   // the next to build: any that would fit, each as likely as another
    g_repeats_zzzt++;
    enum : uint32_t { FLAT = 3, CAN_END = 0x40, STEEP = 7, ENDS = 2, BUILDS = 4, FOR_A_WHILE = 0xbd };
    uint8_t *const last = other<PIECE>(self, 0x100);
    if (!last) return;
    void *const shape = ask<void *>(last + 0x40, 0x94);
    if ((in(shape, 0x10) != FLAT && !(in(shape, 0x18) & CAN_END)) || in(shape, 0x64) == STEEP) self[0x125] = 1;
    else if (self[0x125] && tell<uint8_t>(0x4e7380, self, other<PIECE>(self, 0x100))) {
        in(self, 0x140) = ENDS;
        return;
    }
    int32_t &one = in<int32_t>(self, 0x11c);
    in(self, 0x120) = ~0u;
    one = -1;
    for (int32_t i = 1; tell<uint8_t>(0x4e9e50, self, i, 1u); i++)
        if (singleton<int32_t>(0x4751e0) % i == 0) one = i;
    if (one < 1) {
        of(0x4ea3c0, self);
        return;
    }
    in(self, 0x120) = 1;
    tell(0x4e9060, self, one, 1u);
    in(self, 0x140) = BUILDS;
    if (void *const shown = of<void *>(0x4d1840, self)) in(shown, 0xb8) = FOR_A_WHILE, in(shown, 0xbc) = 0;
}

// ---- 0x4ac090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Place *__thiscall seat_place(uint8_t *self, Place *to, int32_t seat) {
    g_repeats_zzzt++;
    const int32_t in_front = in<int32_t>(self, 0x31c);
    uint8_t *const bones = in<uint8_t *>(design_of(piece_of(self, 0x358)), 0x84) + 8;
    const uint32_t which = seat < in_front ? in<uint32_t *>(self, 0x318)[seat] : in<uint32_t *>(self, 0x320)[seat - in<int32_t>(self, 0x31c)];
    float room[4][4];
    *to = *(const Place *)ask<Turned>(bones, 8, &room, which)[3];
    return to;
}

// ---- 0xa7db10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_part_ended(uint8_t *self) {
    g_repeats_zzzt++;
    static const uint32_t TABLES[][2] = {{0, 0xf8fdd8}, {4, 0xf8fdd4}, {0x40, 0xf8fd48}, {0x50, 0xf8fd24}, {0x54, 0xf8fd00}, {0x140, 0xf8fc60}, {0x198, 0xf8fc54}};
    static const uint8_t SIDES[] = {4, 8, 1, 2};
    tables_set(self, TABLES);
    if (other<POOL_TILE>(self, 0x1c8)) {
        const uint32_t way = ask(piece_of(self, 0x1ac) + 0x40, 0x24);
        const uint32_t side = way < 4 ? SIDES[way] : 0;
        tell(0xabb910, other<POOL_TILE>(self, 0x1c8), side);
    }
    of(0x4ad740, self + 0x1ac);
    int32_t &mark = in<int32_t>(self, 0x1f8), &sign = in<int32_t>(self, 0x1f4);
    if (mark >= 0) tell(0x734360, singleton(0x47dbd0), mark), mark = -1;
    if (sign >= 0) tell(0x4cde30, at<void *>(0x12f4e4c), sign), sign = -1;
    reference_gone(self, 0x1c8);
    reference_gone(self, 0x1ac);
    of(0x4c48d0, self);
}

// ---- 0x5abae0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_put_down(uint8_t *self, uint32_t is_undone) {
    g_repeats_zzzt++;
    tell(0x52f710, self, is_undone);
    if (uint8_t *const ride = other<RIDE>(self, 0x320)) ask(ride + 0x40, 0x30, is_undone);
    uint8_t *const whole = self - 0x40;
    if (!(uint8_t)is_undone) {
        of(0x532a20, whole);
        of(0x5329c0, whole);
        singleton<uint8_t *>(0x40a010)[0x91] = 1;
        if (ask<uint8_t>(whole, 0x13c)) tell(0xaa0e00, at<void *>(0x13cdfe4), whole);
    }
    in<uint8_t *>(self, 0x84)[0x10] = 1;
    self[0x88] = 0;
    of(0x5a52f0, whole);
}

// ---- 0x771e50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall visitors_told(uint8_t *self, uint32_t what) {
    g_repeats_zzzt++;
    for (int32_t i = 0; i < in<int32_t>(self, 0x14); i++) {
        const auto one = [self, i] { return in<Reference *>(self, 0xc)[i].its<0x130654c>(); };
        if (!one()) continue;
        if (what) tell(0x758850, one(), what);
        else of(0x7587f0, one());
    }
}

// ---- 0x511130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_driven(uint8_t *self, float way) {
    g_repeats_zzzt++;
    const auto car = [self] { return other<CAR>(self, 0x168); };
    void *const line = of<void *>(0x564420, car());
    const float &back = in<float>(self, 0x3b4), &front = in<float>(self, 0x3b8);
    bool is_forward;
    if (of<uint8_t>(0x5d97a0, line)) {   // (all the way around)
        const float ahead = kept(tell<Exact>(0x5dbba0, line, back, front));
        is_forward = tell<Exact>(0x5dbba0, line, front, back) > ahead;
    } else is_forward = back < front;
    if (way < 0) is_forward = !is_forward;
    uint8_t *const its = car();
    if (its[0xb8] != is_forward) of(0x563870, its);
    const float step = is_forward ? -in<float>(self, 0x750) : in<float>(self, 0x74c);
    uint8_t *const moved = car();
    tell(0x55f4f0, moved, (float)((Exact)back - step));
}

// ---- 0x823260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Playing { uint32_t which, unknown4[9]; };   // an effect
static_assert(sizeof(Playing) == 0x28);
void __fastcall lights_out(uint8_t *self) {
    g_repeats_zzzt++;
    struct Row { uint32_t unknown; Playing *effects; uint32_t unknown8; };
    void *const effects = at<void *>(0x133a380);
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t i = 0; i < 4; i++) {
            const uint32_t one = in<Row *>(self, 0x64)[row].effects[i].which;
            if (one != ~0u) tell(0x94eeb0, effects, one, 0u);
        }
    if (uint8_t *const its = other<0x130b530>(self, 0xdc)) {
        deleted(its);
        in(self, 0x100) = 1;
        for (uint32_t i = 0; i < 4; i++)
            if (uint8_t *const light = other<0x130b540>(self, 0x6c + i * sizeof(Reference))) of(0x822db0, light);
    }
    of(0x8338b0, self);
}

// ---- 0x5d4e20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *train_of(uint8_t *self, uint32_t which) { return tell<uint8_t *>(0x5a7300, of<void *>(0x59acc0, other<RIDE>(self, 0x50)), which); }
uint8_t *__thiscall train_behind(uint8_t *self, uint8_t *car) {
    g_repeats_zzzt++;
    for (int32_t i = 0; i < in<int32_t>(self, 0xe8); i++) {
        uint8_t *const train = train_of(self, in<uint32_t *>(self, 0xe4)[i]);
        if (other<CAR>(train, 0x23c) == car) return train;
    }
    return nullptr;
}
// ---- 0x5d57f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_put_in_order(uint8_t *self, uint8_t *train) {
    g_repeats_zzzt++;
    const auto order = [self](int32_t i) -> uint32_t & { return in<uint32_t *>(self, 0xe4)[i]; };
    const auto its_place = [](uint8_t *its) -> int32_t & { return in<int32_t>(its, 0x11c); };
    const auto last = [self] { return in<int32_t>(self, 0xe8) - 1; };
    const auto changed = [&](int32_t i, int32_t to, uint32_t one, uint8_t *its, uint32_t next, uint8_t *next_its) {
        order(i) = next;
        its_place(next_its) = i;
        order(to) = one;
        its_place(its) = to;
    };
    for (int32_t i = its_place(train); i < last(); i++) {
        const uint32_t one = order(i), next = order(i + 1);
        uint8_t *const its = train_of(self, one), *const next_its = train_of(self, next);
        if (!tell<uint8_t>(0x565850, next_its, its)) break;
        changed(i, i + 1, one, its, next, next_its);
    }
    for (int32_t i = its_place(train); i > 0; i--) {
        const uint32_t one = order(i), next = order(i - 1);
        uint8_t *const its = train_of(self, one), *const next_its = train_of(self, next);
        if (!tell<uint8_t>(0x565850, its, next_its)) break;
        changed(i, i - 1, one, its, next, next_its);
    }
}

// ---- 0xb88390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pose_reset(uint8_t *self) {
    g_repeats_zzzt++;
    tell(0x869890, in<void *>(design_of(piece_of(self, 0xbc)), 0x84), 0u, 0u);
    in(self, 0x1ac) = 0;
}
// ---- 0xb1a8c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall wait_ended(uint8_t *self) {
    g_repeats_zzzt++;
    in(self, 0) = 0xf98364;
    in(self, 4) = 0xf98360;
    deleted(other<0x13ceedc>(self, 0xe0));
    reference_gone(self, 0xe0);
    of(0xb5f760, self);
}
// ---- 0xb171b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall follow_ended(uint8_t *self) {
    g_repeats_zzzt++;
    in(self, 0) = 0xf98208;
    in(self, 4) = 0xf98204;
    deleted(other<0x13ceec4>(self, 0xd4));
    of(0xb0e0d0, in<void *>(self, 0xb0));
    reference_gone(self, 0x110);
    reference_gone(self, 0xd4);
    reference_gone(self, 0xb4);
    of(0xb7b9d0, self);
}

// ---- 0x536c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall seats_filled(uint8_t *self) {
    g_repeats_zzzt++;
    made_known(self);
    const auto list = [self] { return other<0x12f5338>(self, 0x204); };
    for (int32_t i = 0; i < in<int32_t>(list(), 0x44); i++) {
        uint8_t *const one = in<uint8_t *>(list(), 0x40) + i * 0xe0;
        if (!of(0x558f80, one) || of(0x557b30, one)) continue;
        tell(0x559af0, one, of(0x737a70, self, i));
    }
}

// ---- 0x4ce890 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall choices_many(uint8_t *self) {
    g_repeats_zzzt++;
    const auto train = [self] { return other<TRAIN>(self, 0x34); };
    if (!train()) return 0;
    void *const car = tell<void *>(0x561240, tell<void *>(0x5a7300, train(), in(self, 0x50)), in(self, 0x54));
    uint32_t many = in<int32_t>(car, 0x8c0) > 0;
    if (of<uint8_t>(0x5aa810, train())) many++;
    if (in<int32_t>(car, 0x8c0) > 0) many++;
    return many;
}

// ---- 0x59c580 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_model_made(uint8_t *self, uint32_t how) {
    g_repeats_zzzt++;
    const auto lines = [self] { return other<LINE>(self, 0x6c); };
    const auto next = [](void *line) { return of<uint8_t *>(0x5d49d0, line); };
    uint32_t many = 0;
    for (uint8_t *line = lines(); line; line = next(line)) many += in(line, 0x118);
    void *const from = of<void *>(0x532f10, other<TRAIN>(self, 0x50));
    void *const room = memory(0x48);
    uint8_t *const made = room ? tell<uint8_t *>(0x55b870, room, 0u, 0u, 0u) : nullptr;
    tell(0x4aa270, inside(made, 0x40), many);
    tell(0x536ee0, other<TRAIN>(self, 0x50), made);
    for (uint8_t *line = lines(); line; line = next(line)) tell(0x5dbd70, line, from, made, how);
    deleted(from);
}

// ---- 0xabe060 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct TilePart { Reference first, second; uint8_t unknown38[0x20]; };
static_assert(sizeof(TilePart) == 0x58);
void __thiscall pool_moved(uint8_t *self, int32_t x, int32_t z) {
    g_repeats_zzzt++;
    static const uint8_t ACROSS[] = {0x4c, 0x54, 0x7c}, DOWN[] = {0x50, 0x58, 0x80};
    for (uint32_t k = 0; k < 3; k++) in<int32_t>(self, ACROSS[k]) += x, in<int32_t>(self, DOWN[k]) += z;
    for (int32_t i = 0; i < in<int32_t>(self, 0x60); i++) {
        const auto moved = [&](Reference TilePart::*which) {
            const auto its = [&] { return (in<TilePart *>(self, 0x5c)[i].*which).its<POOL_TILE>(); };
            if (its()) tell(0xaae080, its(), x, z);
        };
        moved(&TilePart::first);
        moved(&TilePart::second);
    }
}

// ---- 0xb294d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall fight_made(uint8_t *self) {
    g_repeats_zzzt++;
    void *const room = memory(0x1f0);
    void *const made = room ? tell<void *>(0xb27000, room, 0u, 0u, 0u) : nullptr;
    uint8_t *const rival = other<ANIMAL>(self, 0xb4);
    tell(0xb27680, made, other<ANIMAL>(self, 0x98), rival);
    return made;
}

// ---- 0x531c30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_told(uint8_t *self, void *model, uint32_t what) {
    g_repeats_zzzt++;
    uint8_t *const whole = self - 0x1a8;
    const auto told = [&](uint32_t which_piece, int32_t i) {
        const auto piece = [&] { return tell<uint8_t *>(which_piece, whole, i); };
        if (!piece() || in<void *>(design_of(piece()), 0x84) != model) return;
        ask(design_of(piece()) + 0x68, 0, model, what);
    };
    for (int32_t i = 0; i < ask<int32_t>(whole, 0x138); i++) {
        told(0x5316a0, i);
        told(0x531730, i);
    }
}

// ---- 0x7cef60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall seat_waited_for(uint8_t *self, uint32_t) {
    g_repeats_zzzt++;
    enum : uint32_t { SITTING = 0xa, STILL = 6, ASKED = 7 };
    const auto seat = [self] { return other<SEAT>(self, 0x2bc); };
    const uint32_t &state = in(self, 0x190);
    uint32_t &step = in(self, 0x194);
    if (!seat() || !step) tell(0x7cd220, self, 0u, 0u);
    else if (step != STILL) step = ASKED;
    if (state == SITTING && step == ASKED) {
        ask(seat(), 0x44);
        step = STILL;
    }
    if (state == SITTING && step == STILL) {
        struct Matrix { uint32_t words[16]; };
        in<Matrix>(self, 0x50) = in<Matrix>(seat(), 0x70);
    }
    if (state) return;
    in(self, 0x1a4) = 0;
    ask(self, 0x13c);
    in(self, 0xb8) = in(self, 0x318);
    in(self, 0xbc) = 0;
}

// ---- 0x566b50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Marker { uint32_t unknown; float place; uint32_t unknown8[2]; float end; uint32_t unknown14[7]; };   // along a line
static_assert(sizeof(Marker) == 0x30);
struct Way { float from, front, back; uint32_t unknownc[2]; float whole; };   // gone in one step
bool is_passed(float from, float at_, float speed, float spot) { return ((uint8_t(__stdcall *)(float, float, float, float))0x59a1e0)(from, at_, speed, spot) != 0; }
float back_of(void *car) { return (float)((Exact)in<float>(car, 0x68) - in<float>(car, 0x6c)); }
void __thiscall lap_counted(uint8_t *self, const Way *way) {
    g_repeats_zzzt++;
    if (!(in<float>(self, 0x70) > 0)) return;
    const uint32_t which = in(self, 0x234);
    void *const line = of<void *>(0x564420, self);
    float back = back_of(self);
    tell(0x5dbcd0, of<void *>(0x564420, self), &back);
    if (!is_passed(way->back, back, in<float>(self, 0x70), in<Marker *>(line, 0x110)[which].end)) return;
    const auto train = [self] { return other<TRAIN>(self, 0x44); };
    in<int32_t>(self, 0x78)++;
    if (in<int32_t>(self, 0x78) <= in<int32_t>(train(), 0x280) || train()[0x3ab]) return;
    uint8_t *const its = train();
    its[0x3aa] = 0;
    its[0x3ab] = 1;
    in(its, 0x3ac) = in(self, 0x120);
    in(its, 0x3b0) = 0;
}
// ---- 0x567fa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stop_passed(uint8_t *self, const Way *way) {
    g_repeats_zzzt++;
    enum : uint32_t { PASSED = 0x23 };
    struct Stop { uint32_t unknown[4]; float place; uint32_t unknown14[4]; };
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    for (int32_t i = 0; i < in<int32_t>(line(), 0x158); i++) {
        uint8_t *const its = line();
        void *const kind = in<void *>(other<TRAIN>(self, 0x44), 0x6f4);
        float spot = kept((Exact)in<float>(kind, 0x18) + in<Stop *>(its, 0x154)[i].place);
        if (spot < 0) spot = kept((Exact)spot + way->whole);
        if (!(in<float>(self, 0x70) < 0) || !is_passed(way->front, in<float>(self, 0x68), in<float>(self, 0x70), spot)) continue;
        ask(self, 0x34, (uint32_t)PASSED);
        return;
    }
    tell(0x561c00, self, way, 0u);
}
// ---- 0x567c60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lift_passed(uint8_t *self, const Way *way) {
    g_repeats_zzzt++;
    enum : uint32_t { PASSED = 0x3e };
    struct Lift { uint32_t unknown; float place; uint32_t unknown8[3]; };
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    for (int32_t i = 0; i < in<int32_t>(line(), 0x138); i++) {
        if (!(in<float>(self, 0x70) < 0)) continue;
        uint8_t *const its = line();
        float back = back_of(self);
        tell(0x5dbcd0, line(), &back);
        if (!is_passed(way->back, back, in<float>(self, 0x70), in<Lift *>(its, 0x134)[i].place)) continue;
        const Lift &lift = in<Lift *>(of<void *>(0x564420, self), 0x134)[i];
        in<int32_t>(self, 0x22c) = i;
        in<float>(self, 0x68) = kept((Exact)lift.place + in<float>(self, 0x6c));
        ask(self, 0x34, (uint32_t)PASSED);
        tell(0x5d6d40, of<void *>(0x564420, self), self);
        return;
    }
    tell(0x561c00, self, way, 1u);
}

// ---- 0x4acd60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void part_changed(uint8_t *self, uint32_t which, uint32_t from, uint32_t to) {
    tell(0x869950, in<void *>(design_of(piece_of(self, 0x3ac)), 0x84), in<uint32_t *>(self, 0x38c)[at(from)], at(to));
    in<uint32_t *>(self, 0x38c)[at(which)] = at(to);
}
void __fastcall one_part_changed(uint8_t *self) {
    g_repeats_zzzt++;
    enum : uint32_t { WHICH = 0x12f4b64, TO = 0x12f4b68 };
    if (at(TO) != in<uint32_t *>(self, 0x38c)[at(WHICH)]) part_changed(self, WHICH, WHICH, TO);
}
// ---- 0x4acc70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall first_part_changed(uint8_t *self) {
    g_repeats_zzzt++;
    enum : uint32_t { TO = 0x12f4b5c, IS_ASKED = 0x12f4b60 };
    of(0x4ab750, self);
    if (!at<uint8_t>(IS_ASKED)) return;
    tell(0x869950, in<void *>(design_of(piece_of(self, 0x3ac)), 0x84), *in<uint32_t *>(self, 0x38c), at(TO));
    *in<uint32_t *>(self, 0x38c) = at(TO);
    at<uint8_t>(IS_ASKED) = 0;
}

// ---- 0x4c7420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall track_of(uint8_t *self) {
    g_repeats_zzzt++;
    return of(0x59b030, other<RIDE>(other<TRAIN>(self, 0x40), 0x360));
}
// ---- 0x5bc660 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall is_design_of(uint8_t *self, uint8_t *design) {
    g_repeats_zzzt++;
    return design == design_of(other<PIECE>(self, 0xf0)) ? 1 : tell<uint8_t>(0x849d80, self, design);
}

// ---- 0xa7c280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall stands_behind(uint8_t *self, uint32_t) {
    g_repeats_zzzt++;
    uint8_t *const design = design_of(piece_of(self, 0x1ac));
    if (!design) return 0;
    const Turned turned = in<float[4][4]>(design, 0xf0);
    constexpr float BEHIND = 4, NOT = 0;
    float spot[3];
    for (int k = 0; k < 3; k++) spot[k] = kept(((Exact)turned[2][k] + turned[1][k]) * NOT - (Exact)turned[0][k] * BEHIND + turned[3][k]);
    return tell(0x71b370, singleton(0x40a010), &spot, 0u);
}
// ---- 0x592130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall path_beside(uint8_t *self, uint32_t) {
    g_repeats_zzzt++;
    static const uint8_t SIDES[] = {2, 0, 3, 1};
    uint8_t *const design = design_of(piece_of(self, 0x1ec));
    if (!design) return 0;
    const uint32_t way = in(design, 0xac);
    return tell(0x71c730, singleton(0x40a010), in(design, 0xa0), in(design, 0xa4), (uint32_t)(way < 4 ? SIDES[way] : 0), in(design, 0xa8));
}

// ---- 0x743c20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall saved_file_gone(uint8_t *self) {
    g_repeats_zzzt++;
    void *files;
    {
        const Text none(made_by(0xbcfb10, ""));
        files = of<void *>(0xc16d10, &none);
    }
    if (files) {
        Text name, folder, start, path;
        const Block &its = *tell<Block *>(0x742dc0, self, &name);
        joined(*joined(*tell<Block *>(0x742360, at<void *>(0x13064a4), &folder), &start.block, "\\"), &path.block, its);
        const Bytes whole(path.block);
        ask(files, 0x30, &whole.block);
    }
    of(0x741ff0, self);
    deleted(self);
}

// ---- 0x563cc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall let_off(uint8_t *self, uint8_t *car) {
    g_repeats_zzzt++;
    enum : uint32_t { HELD = 0x35, BACKING = 0x41, LEAVING = 0x37 };
    if (other<CAR>(self, 0x23c) != car) return false;
    if (in(self, 0x60) == HELD) ask(self, 0x34, (uint32_t)(other<TRAIN>(self, 0x44)[0x3a8] ? BACKING : LEAVING));
    return true;
}

// ---- 0xb42ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_window_ended(uint8_t *self) {
    g_repeats_zzzt++;
    static const uint32_t TABLES[][2] = {{0, 0xf99858}, {4, 0xf99844}, {0xdc, 0xf99830}, {0xe4, 0xf99828}};
    tables_set(self, TABLES);
    if (void *const its = in<void *>(self, 0x124)) ask(its, 0x14, 1u);
    deleted(in<void *>(self, 0x12c));
    Reference &animal = reference(self, 0x100);
    if (animal.its<0x13ce94c>()) {
        of(0xb33390, animal.its<0x13ce94c>());
        animal.let_go();
    }
    if (void *&rows = in<void *>(self, 0x270)) {
        ((void(__cdecl *)(void *))0xbce010)(rows);
        rows = nullptr;
    }
    of(0x6b2db0, self + 0x1f0);
    reference_gone(self, 0x100);
    of(0xcd2b50, self + 0xe4);
    of(0x6835a0, self + 0xdc);
    of(0x6ac050, self);
}
// ---- 0xaf3f10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall meshes_ended(uint8_t *self) {
    g_repeats_zzzt++;
    static const uint8_t MESHES[] = {0x48, 0x64, 0x80, 0x9c};
    in(self, 0) = 0xf968e8;
    in(self, 4) = 0xf968e4;
    for (uint32_t i = 0; i < 4; i++) deleted(other<MESH>(self, MESHES[i]));
    for (uint32_t i = 4; i-- > 0;) reference_gone(self, MESHES[i]);
    let_go(in<Block>(self, 0x44));
    of(0x800940, self);
}
// ---- 0x709c50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { ALL_KEYS = 0xf68fec };   // (an object with a table alone)
void keys_forgotten(void *keys) {
    const uint32_t all = ALL_KEYS;
    tell(0xbe83b0, keys, &all);
    of(0xbe8870, keys);
}
void __fastcall placing_ended(uint8_t *self) {
    g_repeats_zzzt++;
    in(self, 0) = 0xf68ffc;
    in(self, 4) = 0xf68ff0;
    keys_forgotten(self + 0xc);
    if (uint8_t *const its = other<DISPLAY>(self, 0x18)) of(0x880f60, its);
    reference_gone(self, 0x18);
    of(0xbe88b0, self + 0xc);
    of(0x8fb110, self + 4);
    in(self, 0) = 0xf2694c;
}
// ---- 0x709e10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *the_terrain() {
    if (!at<void *>(0x1311650)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(0x1311650));
        tell(0x8d41b0, at<void *>(0x1311650), 0x5au, 0x5au);
    }
    uint8_t *const its = at<uint8_t *>(0x1311650);
    made_known(its);
    return its;
}
void __thiscall placing_of(uint8_t *self, uint8_t *scenery) {
    g_repeats_zzzt++;
    const auto its = [self] { return other<DISPLAY>(self, 0x18); };
    if (its() == scenery) return;
    keys_forgotten(self + 0xc);
    if (its()) of(0x880f60, its());
    kept_anew(self + 0x18, 0xf3815c, scenery, 0x532a80);
    if (its()) tell(0x8826f0, its(), 1u);
    const uint8_t *const size = in<const uint8_t *>(the_terrain(), 0x54);
    tell(0x7096e0, self, 0u, 0u, (uint32_t)size[4], (uint32_t)size[5]);
}

// ---- 0xad0630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall turn_shown(uint8_t *self, const float *time) {
    g_repeats_zzzt++;
    uint8_t *const its = other<0x13ce434>(self, 8);
    if (!its) return;
    float &turned = in<float>(self, 0x30);
    turned = kept((Exact)in<float>(its, 0x40) * *time + turned);
    char words_[0x1c];
    print(words_, words(0xf94d6c));   // (no number is said)
    tell(0x4d7e70, in<void *>(self, 0x28), (const char *)words_);
}

// ---- 0x9b26b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall price_said(uint8_t *self, uint32_t) {
    g_repeats_zzzt++;
    Text whole;
    ask(self, 0x100, &whole);
    {
        const GameTextRef how(words(0xf82ec0));
        const uint32_t price = ask(self, 0x104);
        Text money, before, with, after, all;
        const Block &its = *((Block * (__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&money, price, 0);
        joined(*joined(*joined(whole.block, &before.block, " : "), &with.block, its), &after.block, ". ");
        text_shared(whole.block, *tell<Block *>(0x4420e0, &after, &all, how.chars));
    }
    tell(0x6ae070, self, &whole);
}

// ---- 0x786870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall staff_costs(uint8_t *self) {
    g_repeats_zzzt++;
    const auto costs = [] { return at<void *>(0x1342788); };
    tell(0x7861d0, self, 1u, 1u, 1u, 6u);
    tell(0x7861d0, self, 2u, 1u, 1u, 6u);
    tell(0x783e40, self, 1u, of(0xa2ccf0, costs()));
    const auto kind = [self] { return other<PERSON>(self, 0x104)[0x120]; };
    const bool is_usual = kind() == 0 || kind() == 1;
    tell(0x783e40, self, 2u, of(is_usual ? 0xa2d050 : 0xa2cea0, costs()));
}

// ---- 0x993920 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall view_opened(uint8_t *self) {
    g_repeats_zzzt++;
    if (!other<0x1341354>(self, 0x70)) return;
    void *const room = memory(0x2c8);
    if (!room) return;
    uint8_t *const scene = singleton<uint8_t *>(0x98e940);
    tell(0x503f60, room, 0u, 0u, other<0x1341354>(self, 0x70), scene ? scene + 0xc : nullptr);
}

// ---- 0x98e4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall next_with(uint8_t *self, uint32_t what, int32_t i, int32_t step, int32_t *where) {
    g_repeats_zzzt++;
    struct Entry { uint32_t unknown; Reference mesh; };
    static_assert(sizeof(Entry) == 0x20);
    const auto list = [self] { return other<MESH>(self, 0xb4); };
    for (;; i += step) {
        uint8_t *const its = list();
        if (i < 0 || i >= in<int32_t>(its, 0x4c)) return -1;
        uint8_t *const mesh = in<Entry *>(list(), 0x40)[i].mesh.its<0x13ce47c>();
        *where = tell<int32_t>(0x98c7f0, mesh ? part_in(mesh, 0x1341344) : nullptr, what);
        if (*where >= 0) return i;
    }
}

// ---- 0x6620e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Place *__thiscall view_place(uint8_t *self, Place *to, uint32_t) {
    g_repeats_zzzt++;
    uint8_t *const its = self[0x58] ? other<DISPLAY>(self, 0x3c) : nullptr;
    if (its) *to = *of<const Place *>(0x87eec0, its);
    else tell(0x838a00, in<void *>(self, 0x5c), to);
    return to;
}

// ---- 0x5c1dd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall is_such_a_piece(uint8_t *self, const uint8_t *what) {
    g_repeats_zzzt++;
    enum : uint8_t { NO_MARK = 2, MARKED = 4, NONE_AFTER = 8, NONE_BEFORE = 0x10 };
    if (!((uint8_t(__fastcall *)(void *, const void *))0x5bf180)(self + 0x250, what)) return 0;
    if (what[1] & NONE_AFTER && piece_after(self)) return 0;
    if (what[1] & NONE_BEFORE && piece_before(self)) return 0;
    if (what[1] & NO_MARK && self[0x190]) return 0;
    return !(what[1] & MARKED && !self[0x190]);
}

// ---- 0xb53850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Beside { Beside *next; uint32_t unknown; Reference *who; };   // (one with none after it is the list's end)
void group_gone_through(uint8_t *self, uint32_t round, void *visitor) {
    in(self, 0xc8) = round;
    ask(visitor, 0, self);
    const auto on = [&](uint8_t *its) { if (its && in(its, 0xc8) != round) group_gone_through(its, round, visitor); };
    on(other<0x13cea98>(self, 0x78));
    on(other<0x13cea98>(self, 0x5c));
    for (Beside *one = in<Beside *>(self, 0x94); one->next; one = one->next) on(one->who->its<0x13cea98>());
}
void __thiscall whole_group_told(uint8_t *self, uint32_t round, void *visitor) {
    g_repeats_zzzt++;
    group_gone_through(self, round, visitor);
}

// ---- 0x72d090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_window_left(uint8_t *self) {
    g_repeats_zzzt++;
    const auto its = [self] { return other<DISPLAY>(self, 0x104); };
    if (its()) {
        made_known(its());
        tell(0x8826f0, its(), 1u);
    }
    of(0x72ca50, self);
    void *const list = in<void *>(in<void *>(self, 0xd8), 0xc);
    if (!list) return;
    uint8_t *const whole = part_in(list, 0x1306424);
    if (!(whole[0x2c] & 1)) of(0x800860, whole);
    unlink((Node *)(self + 0xe8));
    tell(0x736830, whole, self + 0xe8);
}

// ---- 0x59be00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_coloured(uint8_t *self) {
    g_repeats_zzzt++;
    uint8_t *const lines = of<uint8_t *>(0x59b030, self);
    made_known(lines);   // (there is always one)
    for (uint8_t *line = lines; line; line = of<uint8_t *>(0x5d49d0, line)) {
        uint8_t *piece = of<uint8_t *>(0x5d4fd0, line);
        if (piece) made_known(piece);
        for (; piece; piece = piece_before(piece)) {
            tell(0x5bd860, piece, in(self, 0xb0));
            if (of<uint8_t *>(0x5d5030, line) == piece) break;
        }
        if (other<LINE>(self, 0x88) == line) break;
    }
}
// ---- 0x5aa810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall has_a_photo_piece(uint8_t *self) {
    g_repeats_zzzt++;
    uint8_t *const ride = other<RIDE>(self, 0x360);
    if (!ride) return false;
    for (void *line = of<void *>(0x59b030, ride); line; line = of<void *>(0x5d49d0, line)) {
        uint8_t *const first = of<uint8_t *>(0x5d4fd0, line);
        for (uint8_t *piece = first; piece;) {
            if (of<uint8_t>(0x5c1010, piece)) return true;
            piece = piece_before(piece);
            if (piece == first) break;
        }
    }
    return false;
}
// ---- 0x5d6500 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall turned_as_the_first(uint8_t *first, bool is_backwards) {
    g_repeats_zzzt++;
    struct { uint32_t is_known; float *angles; uint32_t many; } its;
    of(0x581220, &its);
    tell(0x5bf340, first, &its);
    for (uint8_t *piece = first; piece;) {
        tell(0x5bf3e0, piece, &its);
        piece = is_backwards ? piece_before(piece) : piece_after(piece);
        if (piece == first) break;
    }
    if (its.angles) ((void(__cdecl *)(void *))0xbce010)(its.angles);
}

// ---- 0xb7be40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_ended(uint8_t *self) {
    g_repeats_zzzt++;
    Reference &group = reference(self, 0x78);
    deleted(group.its<GROUP>());
    group.let_go();
}
// ---- 0xb7bc40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_ended_if_any(uint8_t *self) {
    g_repeats_zzzt++;
    Reference &group = reference(self, 0x78);
    uint8_t *const its = group.its<GROUP>();
    if (!its) return;
    deleted(its);
    group.let_go();
}

// ---- 0x52d390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_moving(uint32_t state) {   // a car
    static const uint8_t STATES[] = {0xd, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46};
    for (uint32_t i = 0; i < sizeof(STATES); i++)
        if (state == STATES[i]) return true;
    return false;
}
bool __thiscall may_look_around(uint8_t *self, uint8_t *piece) {
    g_repeats_zzzt++;
    enum : uint32_t { CURVED = 2, LIFTS = 0x40, HAS_BLOCKS = 0x400000, HOLDS_ON = 0x20 };
    const auto car = [self] { return other<RIDER>(self, 0xc0); };
    if (!is_moving(in(of<void *>(0x510d30, car()), 0x60))) {
        uint8_t *const facts = in<uint8_t *>(car(), 0x414);
        if (facts[9] >= 3 && in(facts, 0x14c)) return false;
    }
    uint8_t *const facts = in<uint8_t *>(car(), 0x414);
    void *const shape = ask<void *>(piece + 0x40, 0x94);
    const uint32_t flags = in(shape, 0x18), kind = in(shape, 0x10);
    if ((flags & (CURVED | LIFTS) || (kind >= 1 && kind <= 3)) && facts[9] > 1 && in(facts, 0x110) & HOLDS_ON) return false;
    return !(flags & HAS_BLOCKS && in<int32_t>(shape, 0xe4) >= 2 && in(shape, 0x128) & 2);
}

// ---- 0xac6320 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Place *__thiscall tile_place(uint8_t *self, Place *to) {
    g_repeats_zzzt++;
    const auto tile = [self] { return other<POOL_TILE>(self, 4); };
    Place its;
    const uint32_t flags = self[0x20] & 1, side = self[0x21];
    tell(0xab23c0, tile(), &its, side, flags);
    static const volatile float HEIGHT = 1;   // (of a tile: multiplied by all the same, which rounds)
    to->y = kept((Exact)in<int32_t>(tile(), 0x134) * HEIGHT - 0.5f);
    to->z = its.z;
    to->x = its.x;
    return to;
}

// ---- 0xad7b80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Key { float time; Reference pose; };
static_assert(sizeof(Key) == 0x20);
void __thiscall poses_mixed(uint8_t *self, float time, void *to) {
    g_repeats_zzzt++;
    const int32_t i = tell<int32_t>(0x988f60, self, time);
    if (i < 0) return;
    const auto key = [self](int32_t which) -> Key & { return in<Key *>(self, 0x40)[which]; };
    const auto pose = [&key](int32_t which) { return key(which).pose.its<0x13ce47c>(); };
    if (i + 1 >= in<int32_t>(self, 0x4c)) {
        uint8_t *const last = pose(in<int32_t>(self, 0x4c) - 1);
        ask(to, 0x20, pose(in<int32_t>(self, 0x4c) - 1), last, 1.0f);
        return;
    }
    if (i == 0 && time < key(0).time) {
        uint8_t *const first = pose(0);
        ask(to, 0x20, pose(0), first, 0.0f);
        return;
    }
    const float share = (float)(((Exact)time - key(i).time) / ((Exact)key(i + 1).time - key(i).time));
    uint8_t *const next = pose(i + 1);
    ask(to, 0x20, pose(i), next, share);
}

// ---- 0xabd1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Tile {
    Reference below, above;
    uint8_t unknown38[0x1c], is_above, is_changed, unknown56[2];
};
static_assert(sizeof(Tile) == 0x58);
struct Tiles { int32_t left, top, right, bottom; Tile *all; };
Tile *tile_at(const Tiles &map, int32_t x, int32_t z) {
    if (x < map.left || x > map.right || z < map.top || z > map.bottom) return nullptr;
    return map.all + (z - map.top) * (map.right - map.left + 1) - map.left + x;
}
uint8_t *__thiscall pool_at(uint8_t *self, int32_t x, int32_t z) {
    g_repeats_zzzt++;
    Tile *const tile = tile_at(in<Tiles>(self, 0x4c), x, z);
    if (!tile) return nullptr;
    const auto above = [tile] { return tile->above.its<POOL_TILE>(); };
    const auto below = [tile] { return tile->below.its<POOL_TILE>(); };
    return above() && (tile->is_above || !below()) ? above() : below();
}
// ---- 0xac02b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pools_redone(uint8_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom) {
    g_repeats_zzzt++;
    int32_t deepest = 0, highest = 2;
    for (int32_t x = left; x <= right; x++)
        for (int32_t z = top; z <= bottom; z++) {
            Tile *const tile = tile_at(in<Tiles>(self, 0x4c), x, z);
            if (!tile) continue;
            const auto its = [tile] { return tile->below.its<POOL_TILE>(); };
            if (!its() || !tile->is_changed) continue;
            if (in<int32_t>(its(), 0x138) > deepest) deepest = in<int32_t>(its(), 0x138);
            if (in<int32_t>(its(), 0x124) > highest) highest = in<int32_t>(its(), 0x124);
            of(0xabeac0, tile);
            tile->is_changed = 0;
        }
    const int32_t &level = in<int32_t>(self, 0x48);
    for (int32_t i = level - deepest; i <= level + highest; i++)
        if (void *const map = tell<void *>(0xa9f090, at<void *>(0x13cdfe4), i)) tell(0xabf250, map, left - 1, top - 1, right + 1, bottom + 1);
}

// ---- 0xb15430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall food_eaten(uint8_t *self, uint32_t) {
    g_repeats_zzzt++;
    const auto food = [self] { return other<0x13ce714>(self, 0x98); };
    uint8_t &is_gone_to = self[0x94], &is_eaten = self[0x95];
    if (is_eaten || !food()) {
        tell(0xb7aad0, self, 0u);
        return;
    }
    if (!self[0x41] || self[0x40]) return;
    const auto does = [self](void *what) { tell(0xb47380, of<void *>(0xb7a5a0, self), what); };
    if (is_gone_to) {
        struct { uint32_t words[3]; } place = in<decltype(place)>(food(), 0x40);
        does(tell<void *>(0xb7e8a0, &place, 1.0f));
        is_gone_to = 0;
        return;
    }
    in(food(), 0x94)--;
    void *const room = memory(0xb0);
    void *const meal = room ? tell<void *>(0xb14c80, room, 0u, 0u, 0u) : nullptr;
    tell(0xb14a70, meal, 8u, 9u, 0xau, 12.0f, 1u);
    does(meal);
    is_gone_to = 0;
    is_eaten = 1;
}

// ---- 0x9d7e70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall smoke_ended(uint8_t *self) {
    g_repeats_zzzt++;
    deleted(other<MESH>(self, 0x50));
    deleted(other<0x12f7ecc>(self, 0x84));
    kept_anew(self + 0x84, 0xf85128, nullptr, 0x9d7430);
}

// ---- 0xb223d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __stdcall may_go_together(uint8_t *one, uint8_t *next) {   // polar bears only with their like
    g_repeats_zzzt++;
    Text name, its_name;
    tell(0xb37f70, one, &name, 0u, 0u, 0u);
    tell(0xb37f70, next, &its_name, 0u, 0u, 0u);
    const auto word_for = [](uint32_t called) {
        const GameTextRef found(words(called));
        return words_of(found);
    };
    const Text bear(word_for(0xf98734));
    if (!is_same(name, bear) || !is_same(its_name, bear)) return true;
    return (one[0xfd] != 0) == (next[0xfd] != 0);
}

// ---- 0x990400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall mix_named(uint8_t *self, Text *to) {
    g_repeats_zzzt++;
    const auto its = [self] { return other<0x1341354>(self, 0x70); };
    if (!its()) {
        to->block = wide_text("");
        return to;
    }
    const Text mark(wide_text("%NAME%"));
    Text name;
    const Text *const own = tell<const Text *>(0x61cb70, self, &name);
    ((void(__fastcall *)(Text *, const Text *, const Text *, uint32_t))0xcd25c0)(to, own, &mark, of(0x98da70, its()));
    return to;
}

// ---- 0x84b430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall attraction_made(uint8_t *self, uint32_t where) {
    g_repeats_zzzt++;
    uint8_t *const design = other<DISPLAY>(self, 4);
    const uint32_t is_new = !self[0xec], how = ask(self, 0xa8);
    void *const made = tell<void *>(0x840d90, singleton(0x841750), design, where, how, is_new);
    kept_anew(self + 0x54, 0xf2776c, made, 0x733a90);
    if (uint8_t *const its = other<ATTRACTION>(self, 0x54)) tell(0x8335e0, its, in(self, 0x90));
    ask(self, 0x8c);
}

// ---- 0xb9f8a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall first_beside(uint8_t *self, int32_t i) {
    g_repeats_zzzt++;
    if (i < 0) return 0;
    const auto one = [self, i] { return in<uint8_t *>(self, 0x74) + i * 0xb8; };
    const auto its = [&one] { return other<0x13d0634>(one(), 0x5c); };
    if (!one()[0] || !its()) return 0;
    void *const list = in<void *>(its(), 0xb4);
    return in(list, 0) ? in(list, 8) : 0;
}

// ---- 0x981b10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void switched_on(uint8_t *self) {   // (and what it is a part of)
    if (of<uint8_t>(0x981700, self)) return;
    of(0x9814b0, self);
    of(0x981500, self);
    if (uint8_t *const its = other<0x13412c8>(self, 0x28)) switched_on(its + 0x40);
    self[0x4d] = self[0x4e] = 1;
    of(0x9817b0, self);
}
void __fastcall lamp_on(uint8_t *self) {
    g_repeats_zzzt++;
    switched_on(self);
}

// ---- 0xb93330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall icon_of(uint8_t *self) {
    g_repeats_zzzt++;
    void **const kinds = in<void **>(self, 0x68);
    if (!kinds) return nullptr;
    void *const icon = in<void *>(*kinds, 0x58);
    if (!icon || in(icon, 4)) return icon;
    Text message;
    {
        const Text start(wide_text("Icon missing texture for attraction "));
        joined_bytes(start.block, &message.block, in<Block>(self, 0x64));
    }
    const Text title(wide_text("Missing icon texture"));
    ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title);
    return icon;
}

// ---- 0x573af0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_started(uint8_t *self, uint32_t) {
    g_repeats_zzzt++;
    in(self, 0x228) = ~0u;
    if (!of<uint8_t>(0x56a530, self)) return;
    in<float>(self, 0x68) = kept((Exact)in<float>(self, 0x6c) + 0.1f);
    in(self, 0x70) = in(in<void *>(other<TRAIN>(self, 0x44), 0x6f4), 0x54);
    of(0x56b290, self);
    for (int32_t i = 0; i < in<int32_t>(self, 0xc4); i++) of(0x5173d0, in<Reference *>(self, 0xc0)[i].its<RIDER>());
}

// ---- 0x75ee40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall wants_to_leave(uint8_t *self) {
    g_repeats_zzzt++;
    enum : uint8_t { STAFF = 3 };
    constexpr float TIRED = 2 / 3.0f, UNHAPPY = 0.3921568691730499f, HALF = 0.5f;
    if (self[0x404]) return false;
    if (in<float>(self, 0x420) > TIRED || in<float>(self, 0x418) < UNHAPPY) return true;
    if (self[0x120] == STAFF) return false;
    if (!wants_none(self, 1) && in<float>(self, 0x428) < HALF) return true;
    return !wants_none(self, 2) && in<float>(self, 0x42c) < HALF;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x77be30[] = {0x55, 0x8b, 0xe9, 0x83, 0x7d, 0x7c, 0x0b, 0x74, 0x06, 0x32, 0xc0, 0x5d, 0xc2, 0x04};
REWRITE("RepeatsZZZT::Offered", 0x77be30, first_0x77be30, (&offered), &g_repeats_zzzt);
static const uint8_t first_0x5ee9a0[] = {0x6a, 0xff, 0x68, 0x68, 0x66, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::BuilderSteppedBack", 0x5ee9a0, first_0x5ee9a0, (&builder_stepped_back), &g_repeats_zzzt);
static const uint8_t first_0x848c90[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x85, 0xdb, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x0f, 0x85};
REWRITE("RepeatsZZZT::DesignSetDown", 0x848c90, first_0x848c90, (&design_set_down), &g_repeats_zzzt);
static const uint8_t first_0x5a6bd0[] = {0x6a, 0xff, 0x68, 0x81, 0x2c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::TrackFileOpened", 0x5a6bd0, first_0x5a6bd0, (&track_file_opened), &g_repeats_zzzt);
static const uint8_t first_0xb885c0[] = {0x8a, 0x81, 0xa8, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57, 0x8d, 0xb9, 0x90, 0x01};
REWRITE("RepeatsZZZT::PersonForgotten", 0xb885c0, first_0xb885c0, (&person_forgotten), &g_repeats_zzzt);
static const uint8_t first_0xaf0ef0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x50, 0x85, 0xc0, 0x57, 0x0f, 0x85, 0x9a, 0x00, 0x00};
REWRITE("RepeatsZZZT::MayBeClosed", 0xaf0ef0, first_0xaf0ef0, (&may_be_closed), &g_repeats_zzzt);
static const uint8_t first_0x5c45e0[] = {0x6a, 0xff, 0x68, 0x08, 0x50, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::RideGiven", 0x5c45e0, first_0x5c45e0, (&ride_given), &g_repeats_zzzt);
static const uint8_t first_0x4eb1f0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x18, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0xbb};
REWRITE("RepeatsZZZT::PiecePicked", 0x4eb1f0, first_0x4eb1f0, (&piece_picked), &g_repeats_zzzt);
static const uint8_t first_0x4ac090[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZT::SeatPlace", 0x4ac090, first_0x4ac090, (&seat_place), &g_repeats_zzzt);
static const uint8_t first_0xa7db10[] = {0x6a, 0xff, 0x68, 0xb4, 0x3c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::PoolPartEnded", 0xa7db10, first_0xa7db10, (&pool_part_ended), &g_repeats_zzzt);
static const uint8_t first_0x5abae0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x56, 0x57, 0x53, 0x8b, 0xf1, 0xe8, 0x21, 0x3c, 0xf8};
REWRITE("RepeatsZZZT::RidePutDown", 0x5abae0, first_0x5abae0, (&ride_put_down), &g_repeats_zzzt);
static const uint8_t first_0x771e50[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x14, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("RepeatsZZZT::VisitorsTold", 0x771e50, first_0x771e50, (&visitors_told), &g_repeats_zzzt);
static const uint8_t first_0x511130[] = {0x51, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x80, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZT::CarDriven", 0x511130, first_0x511130, (&car_driven), &g_repeats_zzzt);
static const uint8_t first_0x823260[] = {0x53, 0x8b, 0x1d, 0x80, 0xa3, 0x33, 0x01, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0x33, 0xff};
REWRITE("RepeatsZZZT::LightsOut", 0x823260, first_0x823260, (&lights_out), &g_repeats_zzzt);
static const uint8_t first_0x5d4e20[] = {0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xe8, 0x00, 0x00, 0x00, 0x56, 0x33, 0xdb, 0x85};
REWRITE("RepeatsZZZT::TrainBehind", 0x5d4e20, first_0x5d4e20, (&train_behind), &g_repeats_zzzt);
static const uint8_t first_0x5d57f0[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x8e};
REWRITE("RepeatsZZZT::TrainPutInOrder", 0x5d57f0, first_0x5d57f0, (&train_put_in_order), &g_repeats_zzzt);
static const uint8_t first_0xb88390[] = {0x55, 0x8b, 0xe9, 0x8a, 0x85, 0xd4, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x75, 0x43};
REWRITE("RepeatsZZZT::PoseReset", 0xb88390, first_0xb88390, (&pose_reset), &g_repeats_zzzt);
static const uint8_t first_0xb1a8c0[] = {0x6a, 0xff, 0x68, 0x46, 0x15, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::WaitEnded", 0xb1a8c0, first_0xb1a8c0, (&wait_ended), &g_repeats_zzzt);
static const uint8_t first_0xb171b0[] = {0x6a, 0xff, 0x68, 0x72, 0x12, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::FollowEnded", 0xb171b0, first_0xb171b0, (&follow_ended), &g_repeats_zzzt);
static const uint8_t first_0x536c90[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0xf6, 0x47, 0x2c, 0x01, 0x75, 0x05, 0xe8, 0xbf};
REWRITE("RepeatsZZZT::SeatsFilled", 0x536c90, first_0x536c90, (&seats_filled), &g_repeats_zzzt);
static const uint8_t first_0x4ce890[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x4c, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x38};
REWRITE("RepeatsZZZT::ChoicesMany", 0x4ce890, first_0x4ce890, (&choices_many), &g_repeats_zzzt);
static const uint8_t first_0x59c580[] = {0x6a, 0xff, 0x68, 0x7b, 0x23, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::TrackModelMade", 0x59c580, first_0x59c580, (&track_model_made), &g_repeats_zzzt);
static const uint8_t first_0xabe060[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x4c, 0x24, 0x14, 0x8b};
REWRITE("RepeatsZZZT::PoolMoved", 0xabe060, first_0xabe060, (&pool_moved), &g_repeats_zzzt);
static const uint8_t first_0xb294d0[] = {0x6a, 0xff, 0x68, 0x5b, 0x24, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::FightMade", 0xb294d0, first_0xb294d0, (&fight_made), &g_repeats_zzzt);
static const uint8_t first_0x531c30[] = {0x8b, 0x81, 0x58, 0xfe, 0xff, 0xff, 0x53, 0x55, 0x8d, 0xa9, 0x58, 0xfe, 0xff, 0xff};
REWRITE("RepeatsZZZT::ModelTold", 0x531c30, first_0x531c30, (&model_told), &g_repeats_zzzt);
static const uint8_t first_0x7cef60[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd4, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZT::SeatWaitedFor", 0x7cef60, first_0x7cef60, (&seat_waited_for), &g_repeats_zzzt);
static const uint8_t first_0x566b50[] = {0x51, 0x56, 0x8b, 0xf1, 0xd9, 0x46, 0x70, 0xd8, 0x1d, 0xe0, 0x64, 0xf2, 0x00, 0xdf};
REWRITE("RepeatsZZZT::LapCounted", 0x566b50, first_0x566b50, (&lap_counted), &g_repeats_zzzt);
static const uint8_t first_0x567fa0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x33, 0xdb, 0x57, 0x8b, 0xf1, 0x89, 0x5c, 0x24};
REWRITE("RepeatsZZZT::StopPassed", 0x567fa0, first_0x567fa0, (&stop_passed), &g_repeats_zzzt);
static const uint8_t first_0x567c60[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x33, 0xdb, 0x57, 0x8b, 0xf1, 0x89, 0x5c, 0x24};
REWRITE("RepeatsZZZT::LiftPassed", 0x567c60, first_0x567c60, (&lift_passed), &g_repeats_zzzt);
static const uint8_t first_0x4acd60[] = {0x8b, 0x15, 0x68, 0x4b, 0x2f, 0x01, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x8c, 0x03, 0x00};
REWRITE("RepeatsZZZT::OnePartChanged", 0x4acd60, first_0x4acd60, (&one_part_changed), &g_repeats_zzzt);
static const uint8_t first_0x4acc70[] = {0x55, 0x8b, 0xe9, 0xe8, 0xd8, 0xea, 0xff, 0xff, 0xa0, 0x60, 0x4b, 0x2f, 0x01, 0x84};
REWRITE("RepeatsZZZT::FirstPartChanged", 0x4acc70, first_0x4acc70, (&first_part_changed), &g_repeats_zzzt);
static const uint8_t first_0x4c7420[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0, 0x75, 0x3a, 0x8b, 0x47, 0x44};
REWRITE("RepeatsZZZT::TrackOf", 0x4c7420, first_0x4c7420, (&track_of), &g_repeats_zzzt);
static const uint8_t first_0x5bc660[] = {0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x08, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x75, 0x43};
REWRITE("RepeatsZZZT::IsDesignOf", 0x5bc660, first_0x5bc660, (&is_design_of), &g_repeats_zzzt);
static const uint8_t first_0xa7c280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x57, 0x8b, 0xf9, 0x8a};
REWRITE("RepeatsZZZT::StandsBehind", 0xa7c280, first_0xa7c280, (&stands_behind), &g_repeats_zzzt);
static const uint8_t first_0x592130[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x04, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZT::PathBeside", 0x592130, first_0x592130, (&path_beside), &g_repeats_zzzt);
static const uint8_t first_0x743c20[] = {0x6a, 0xff, 0x68, 0x6b, 0xe2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::SavedFileGone", 0x743c20, first_0x743c20, (&saved_file_gone), &g_repeats_zzzt);
static const uint8_t first_0x563cc0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x54, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZT::LetOff", 0x563cc0, first_0x563cc0, (&let_off), &g_repeats_zzzt);
static const uint8_t first_0xb42ce0[] = {0x6a, 0xff, 0x68, 0xc4, 0x45, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::AnimalWindowEnded", 0xb42ce0, first_0xb42ce0, (&animal_window_ended), &g_repeats_zzzt);
static const uint8_t first_0xaf3f10[] = {0x6a, 0xff, 0x68, 0x35, 0xdd, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::MeshesEnded", 0xaf3f10, first_0xaf3f10, (&meshes_ended), &g_repeats_zzzt);
static const uint8_t first_0x709c50[] = {0x6a, 0xff, 0x68, 0xe5, 0x9e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::PlacingEnded", 0x709c50, first_0x709c50, (&placing_ended), &g_repeats_zzzt);
static const uint8_t first_0x709e10[] = {0x6a, 0xff, 0x68, 0x03, 0x9f, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::PlacingOf", 0x709e10, first_0x709e10, (&placing_of), &g_repeats_zzzt);
static const uint8_t first_0xad0630[] = {0x83, 0xec, 0x24, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x8b, 0xf1, 0x89, 0x44, 0x24};
REWRITE("RepeatsZZZT::TurnShown", 0xad0630, first_0xad0630, (&turn_shown), &g_repeats_zzzt);
static const uint8_t first_0x9b26b0[] = {0x6a, 0xff, 0x68, 0xf8, 0x23, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::PriceSaid", 0x9b26b0, first_0x9b26b0, (&price_said), &g_repeats_zzzt);
static const uint8_t first_0x786870[] = {0x56, 0x57, 0x6a, 0x06, 0x6a, 0x01, 0x6a, 0x01, 0x6a, 0x01, 0x8b, 0xf1, 0xe8, 0x4f};
REWRITE("RepeatsZZZT::StaffCosts", 0x786870, first_0x786870, (&staff_costs), &g_repeats_zzzt);
static const uint8_t first_0x993920[] = {0x6a, 0xff, 0x68, 0x7b, 0xe9, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::ViewOpened", 0x993920, first_0x993920, (&view_opened), &g_repeats_zzzt);
static const uint8_t first_0x98e4f0[] = {0x51, 0x8b, 0x44, 0x24, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x1c, 0x8b};
REWRITE("RepeatsZZZT::NextWith", 0x98e4f0, first_0x98e4f0, (&next_with), &g_repeats_zzzt);
static const uint8_t first_0x6620e0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x58, 0x84, 0xc0, 0x57, 0x0f, 0x84, 0xac, 0x00, 0x00};
REWRITE("RepeatsZZZT::ViewPlace", 0x6620e0, first_0x6620e0, (&view_place), &g_repeats_zzzt);
static const uint8_t first_0x5c1dd0[] = {0x55, 0x8b, 0x6c, 0x24, 0x08, 0x56, 0x8b, 0xf1, 0x8d, 0x8e, 0x50, 0x02, 0x00, 0x00};
REWRITE("RepeatsZZZT::IsSuchAPiece", 0x5c1dd0, first_0x5c1dd0, (&is_such_a_piece), &g_repeats_zzzt);
static const uint8_t first_0xb53850[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x8b, 0xf1, 0x57};
REWRITE("RepeatsZZZT::WholeGroupTold", 0xb53850, first_0xb53850, (&whole_group_told), &g_repeats_zzzt);
static const uint8_t first_0x72d090[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x1c, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0xbb};
REWRITE("RepeatsZZZT::SceneryWindowLeft", 0x72d090, first_0x72d090, (&scenery_window_left), &g_repeats_zzzt);
static const uint8_t first_0x59be00[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0x25, 0xf2, 0xff, 0xff, 0x8b, 0xd8, 0xf6};
REWRITE("RepeatsZZZT::TrackColoured", 0x59be00, first_0x59be00, (&track_coloured), &g_repeats_zzzt);
static const uint8_t first_0x5aa810[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x78, 0x03, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZT::HasAPhotoPiece", 0x5aa810, first_0x5aa810, (&has_a_photo_piece), &g_repeats_zzzt);
static const uint8_t first_0x5d6500[] = {0x6a, 0xff, 0x68, 0x08, 0x57, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::TurnedAsTheFirst", 0x5d6500, first_0x5d6500, (&turned_as_the_first), &g_repeats_zzzt);
static const uint8_t first_0xb7be40[] = {0x8a, 0x81, 0x90, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57, 0x8d, 0x79, 0x78, 0x75};
REWRITE("RepeatsZZZT::GroupEnded", 0xb7be40, first_0xb7be40, (&group_ended), &g_repeats_zzzt);
static const uint8_t first_0xb7bc40[] = {0x8a, 0x81, 0x90, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57, 0x8d, 0x79, 0x78, 0x75};
REWRITE("RepeatsZZZT::GroupEndedIfAny", 0xb7bc40, first_0xb7bc40, (&group_ended_if_any), &g_repeats_zzzt);
static const uint8_t first_0x52d390[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZT::MayLookAround", 0x52d390, first_0x52d390, (&may_look_around), &g_repeats_zzzt);
static const uint8_t first_0xac6320[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x46};
REWRITE("RepeatsZZZT::TilePlace", 0xac6320, first_0xac6320, (&tile_place), &g_repeats_zzzt);
static const uint8_t first_0xad7b80[] = {0x8b, 0x44, 0x24, 0x04, 0x55, 0x50, 0x8b, 0xe9, 0xe8, 0xd3, 0x13, 0xeb, 0xff, 0x8b};
REWRITE("RepeatsZZZT::PosesMixed", 0xad7b80, first_0xad7b80, (&poses_mixed), &g_repeats_zzzt);
static const uint8_t first_0xabd1c0[] = {0x8b, 0x41, 0x4c, 0x53, 0x8b, 0x5c, 0x24, 0x08, 0x3b, 0xd8, 0x56, 0x57, 0x0f, 0x8c};
REWRITE("RepeatsZZZT::PoolAt", 0xabd1c0, first_0xabd1c0, (&pool_at), &g_repeats_zzzt);
static const uint8_t first_0xac02b0[] = {0x83, 0xec, 0x10, 0x8b, 0x44, 0x24, 0x14, 0x8b, 0x54, 0x24, 0x1c, 0x53, 0x55, 0x8b};
REWRITE("RepeatsZZZT::PoolsRedone", 0xac02b0, first_0xac02b0, (&pools_redone), &g_repeats_zzzt);
static const uint8_t first_0xb15430[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xab, 0x0f, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZT::FoodEaten", 0xb15430, first_0xb15430, (&food_eaten), &g_repeats_zzzt);
static const uint8_t first_0x9d7e70[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x28, 0x52, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZT::SmokeEnded", 0x9d7e70, first_0x9d7e70, (&smoke_ended), &g_repeats_zzzt);
static const uint8_t first_0xb223d0[] = {0x6a, 0xff, 0x68, 0x9b, 0x1c, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::MayGoTogether", 0xb223d0, first_0xb223d0, (&may_go_together), &g_repeats_zzzt);
static const uint8_t first_0x990400[] = {0x6a, 0xff, 0x68, 0x76, 0xe3, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZT::MixNamed", 0x990400, first_0x990400, (&mix_named), &g_repeats_zzzt);
static const uint8_t first_0x84b430[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xd8, 0x10, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZT::AttractionMade", 0x84b430, first_0x84b430, (&attraction_made), &g_repeats_zzzt);
static const uint8_t first_0xb9f8a0[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x85, 0xed, 0x56, 0x57, 0x8b, 0xd9, 0x0f, 0x8c};
REWRITE("RepeatsZZZT::FirstBeside", 0xb9f8a0, first_0xb9f8a0, (&first_beside), &g_repeats_zzzt);
static const uint8_t first_0x981b10[] = {0x56, 0x8b, 0xf1, 0xe8, 0xe8, 0xfb, 0xff, 0xff, 0x84, 0xc0, 0x0f, 0x85, 0xb4, 0x00};
REWRITE("RepeatsZZZT::LampOn", 0x981b10, first_0x981b10, (&lamp_on), &g_repeats_zzzt);
static const uint8_t first_0xb93330[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xce, 0x9b, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZT::IconOf", 0xb93330, first_0xb93330, (&icon_of), &g_repeats_zzzt);
static const uint8_t first_0x573af0[] = {0x51, 0x55, 0x8b, 0xe9, 0xc7, 0x85, 0x28, 0x02, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff};
REWRITE("RepeatsZZZT::TrainStarted", 0x573af0, first_0x573af0, (&train_started), &g_repeats_zzzt);
static const uint8_t first_0x75ee40[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x04, 0x04, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x37, 0xd9};
REWRITE("RepeatsZZZT::WantsToLeave", 0x75ee40, first_0x75ee40, (&wants_to_leave), &g_repeats_zzzt);
