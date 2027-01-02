// A picture cut to its frame, a seat taken, a car's wheels shown (tested by tools/equiv/tests/repeats_zzzzzzzzj.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzj;

template <int ORDER> Exact added(Exact a, Exact b, Exact c, Exact d) {   // the order as four digits
    const Exact all[] = {a, b, c, d};
    return ((all[ORDER / 1000] + all[ORDER / 100 % 10]) + all[ORDER / 10 % 10]) + all[ORDER % 10];
}
template <int... ORDERS> Matrix joined(const Matrix &its, const Matrix &on) {   // (an order for each of the sixteen)
    Matrix to;
    uint32_t n = 0;
    const auto put = [&]<int ORDER>() {
        const uint32_t r = n & ~3u, c = n & 3;
        to[n++] = kept(added<ORDER>((Exact)its[r] * on[c], (Exact)its[r + 1] * on[c + 4], (Exact)its[r + 2] * on[c + 8], (Exact)its[r + 3] * on[c + 12]));
    };
    (put.template operator()<ORDERS>(), ...);
    return to;
}

// ---- 0x691d80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Frame {
    Rect edge;
    uint32_t unknown10[4];
    float from_x, from_y, times_x, times_y;
    uint32_t unknown30, depth, unknown38[2];
};
static_assert(sizeof(Frame) == 0x40 && offsetof(Frame, depth) == 0x34);
struct Frames {   // one in another: the last is the one that counts
    const Frame *all;
    uint32_t unknown4, many;
};
struct Tint { float red, green, blue, alpha; };
enum Corner : uint32_t { LEFT_TOP, RIGHT_TOP, LEFT_BOTTOM, RIGHT_BOTTOM };
template <int ALPHA, int RED, int GREEN, int BLUE> uint32_t mixed(const Tint (&tints)[4], Exact a, Exact b, Exact c, Exact d) {
    const auto part = [&]<int ORDER>(float Tint::*which) { return (uint32_t)whole(added<ORDER>(a * tints[0].*which, b * tints[1].*which, c * tints[2].*which, d * tints[3].*which) * 255.0f); };
    const uint32_t alpha = part.template operator()<ALPHA>(&Tint::alpha), red = part.template operator()<RED>(&Tint::red), green = part.template operator()<GREEN>(&Tint::green), blue = part.template operator()<BLUE>(&Tint::blue);
    return (((((alpha << 8) | red) << 8) | green) << 8) | blue;
}
struct Cut { float left, top, right, bottom; };   // (shares of the whole)
void colours_cut(const Cut &cut, const uint32_t *colours, uint32_t *to) {
    Tint tints[4];
    for (uint32_t k = 0; k < 4; k++) tell(0x435a40, &tints[k], colours[k]);
    const Exact right = 1.0f - (Exact)cut.left, lower = 1.0f - (Exact)cut.top, left = 1.0f - (Exact)cut.right, upper = 1.0f - (Exact)cut.bottom;   // (what is left of it)
    const float lower_by = kept(lower), left_by = kept(left), upper_by = kept(upper);
    const Exact across_top = lower * cut.left;
    to[LEFT_TOP] = mixed<1203, 1230, 1230, 1230>(tints, lower_by * right, across_top, kept(cut.top * right), kept((Exact)cut.top * cut.left));
    to[RIGHT_TOP] = mixed<1203, 1230, 1203, 1203>(tints, (Exact)lower_by * cut.right, (Exact)left_by * lower_by, (Exact)cut.top * cut.right, left * cut.top);
    to[LEFT_BOTTOM] = mixed<1203, 1230, 1203, 1203>(tints, right * cut.bottom, (Exact)cut.bottom * cut.left, upper * right, across_top);   // (the game takes the top's share here as well, for the last)
    to[RIGHT_BOTTOM] = mixed<1203, 1230, 1203, 1203>(tints, (Exact)cut.bottom * cut.right, (Exact)left_by * cut.bottom, (Exact)upper_by * cut.right, (Exact)upper_by * left_by);
}
uint8_t __thiscall picture_cut(const Frames *self, const Rect *place, const Rect *shares, const uint32_t *colours, Rect *to, Rect *to_shares, uint32_t *to_colours, uint32_t *depth) {   // whether any of it is to be seen
    g_repeats_zzzzzzzzj++;
    enum : uint32_t { NO_DEPTH = 0xbf800000 };
    const auto as_they_are = [&] {
        if (shares) memcpy(to_shares, shares, sizeof *shares);
        if (colours) memcpy(to_colours, colours, 4 * sizeof *colours);
    };
    const auto on_pixel = [](Exact at) { return kept(below(kept(at + 0.5f))); };
    if (!self->many) {
        to->left = on_pixel(place->left), to->top = on_pixel(place->top), to->right = on_pixel(place->right), to->bottom = on_pixel(place->bottom);
        as_they_are();
        if (depth) *depth = NO_DEPTH;
        return true;
    }
    const Frame &frame = self->all[self->many - 1];
    const Rect &edge = frame.edge;
    to->left = on_pixel((Exact)frame.times_x * place->left + frame.from_x), to->top = on_pixel((Exact)place->top * frame.times_y + frame.from_y);
    to->right = on_pixel((Exact)place->right * frame.times_x + frame.from_x), to->bottom = on_pixel((Exact)place->bottom * frame.times_y + frame.from_y);
    const float wide = kept((Exact)to->right - to->left), high = kept((Exact)to->bottom - to->top);
    if (!(to->left < edge.right && to->right > edge.left && to->top < edge.bottom && to->bottom > edge.top && wide > 0 && high > 0)) return false;
    if (to->left < edge.left || to->right > edge.right || to->top < edge.top || to->bottom > edge.bottom) {
        const Cut cut = {
            to->left < edge.left ? kept(((Exact)edge.left - to->left) / wide) : 0,
            to->top < edge.top ? kept(((Exact)edge.top - to->top) / high) : 0,
            to->right > edge.right ? kept(((Exact)to->right - edge.right) / wide) : 0,
            to->bottom > edge.bottom ? kept(((Exact)to->bottom - edge.bottom) / high) : 0,
        };
        const auto cut_by = [&cut](const Rect &its, Exact across, Exact down) {
            return Rect{kept(across * cut.left + its.left), kept(down * cut.top + its.top), kept(its.right - across * cut.right), kept(its.bottom - down * cut.bottom)};
        };
        *to = cut_by(*to, wide, high);
        if (shares) *to_shares = cut_by(*shares, (Exact)shares->right - shares->left, (Exact)shares->bottom - shares->top);
        if (colours) colours_cut(cut, colours, to_colours);
    } else as_they_are();
    if (depth) *depth = frame.depth;
    return true;
}

// ---- 0x5b9180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Goer {
    uint32_t unknown00[0x1c];
    Matrix place;
    int32_t state;
    uint32_t unknownb4[2], who, unknownc0[0x10];
    uint32_t does;
};
static_assert(offsetof(Goer, place) == 0x70 && offsetof(Goer, state) == 0xb0 && offsetof(Goer, who) == 0xbc && offsetof(Goer, does) == 0x100);
struct Shop {
    uint8_t unknown000[0x848];
    float seats_up, seats_ahead;
    bool is_told;   // (who gets there is made known, and stands beside)
    float seats_back;
};
static_assert(offsetof(Shop, is_told) == 0x850 && offsetof(Shop, seats_back) == 0x854);
void __fastcall seat_taken(Goer *self) {   // or the errand given up
    g_repeats_zzzzzzzzj++;
    enum : uint32_t { WHICH_SEAT = 0x58, ITS_SHOP = 0x68, SEATS = 0x138, GIVEN_UP = 13 };
    enum : int32_t { GOES_TO_SEAT = 3 };
    enum Does : uint32_t { STANDS = 3, SITS = 8 };
    if (self->state != GOES_TO_SEAT) return;
    const auto which = [self] { return ask<int32_t>(self, WHICH_SEAT); };
    const auto shop = [self] { return ask<Shop *>(self, ITS_SHOP); };
    void *const seat = [&]() -> void * {
        if (which() < 0) return nullptr;
        const int32_t many = ask<int32_t>(shop(), SEATS);
        if (which() >= many) return nullptr;
        const int32_t its = which();
        void *const there = tell<void *>(0x532e30, shop(), its);
        return there && of<uint8_t>(0x559bf0, there) ? there : nullptr;
    }();
    if (!seat) {
        tell(0x4d2800, self, (uint32_t)GIVEN_UP, 0u);
        return;
    }
    const auto seat_place = [&](Matrix &room) -> const Matrix & { return *tell<const Matrix *>(0x559d10, seat, &room, &self->place); };
    Matrix room;
    if (shop()->is_told) {
        static constexpr float BESIDE[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 2.5f, 1, 0, 1};
        self->does = STANDS;
        const Matrix there = joined<123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 312, 312, 123>(*(const Matrix *)BESIDE, seat_place(room));
        const uint32_t who = self->who;
        tell(0x5a85b0, shop(), who, &there, &self->place);
    } else {
        self->does = SITS;
        const float up = shop()->seats_up, ahead = shop()->seats_ahead, along = kept((Exact)ahead + 2.0f - shop()->seats_back);
        const float turned[16] = {0, 0, 1, 0, 0, 1, 0, 0, -1, 0, 0, 0, along, up, 0, 1};   // (a quarter round)
        self->place = joined<123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123>(*(const Matrix *)turned, seat_place(room));
    }
    of(0x552cd0, self);
}

// ---- 0x50d310 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Bogie {
    uint32_t bone;
    void *drawn;
    uint32_t unknown8[2];
    Matrix loose;   // (as it flies off)
};
struct Wheel {
    uint32_t bone;
    void *body, *drawn;
    uint32_t unknownc;
    Matrix loose;
    Turn turn;
    uint32_t unknown84[3];
};
struct Steered {
    Turn turn;
    uint32_t unknown34[7];
};
struct Roller {
    uint32_t unknown0;
    float round, angle;
    uint32_t unknownc;
};
struct Driving {
    bool is_backwards;
    float speed;
    uint8_t unknown08[0x1c];
    uint32_t steers;
};
struct Kind {
    uint8_t unknown00[0xa8];
    struct { uint32_t is_mirrored, unknown4; } wheels[4];
    uint32_t unknownc8, steer[2];
};
struct Car {
    uint8_t unknown000[0x19c];
    Driving driving;
    uint8_t unknown1c4[0x8c];
    bool is_driving;
    uint8_t unknown251[0x133];
    int32_t state;
    uint8_t unknown388[0x8c];
    const Kind *kind;
    uint8_t *body;
    uint8_t unknown41c[0x14];
    Wheel wheels[4];
    Bogie bogies[2];
    uint8_t unknown710[0xe0];
    Steered steered[2];
    uint8_t unknown890[0x1c];
    Roller *rollers;
    uint32_t unknown8b0;
    int32_t many_rollers;
    Driving *now() { return is_driving ? &driving : nullptr; }
};
static_assert(sizeof(Wheel) == 0x90 && sizeof(Bogie) == 0x50 && sizeof(Steered) == 0x50 && offsetof(Driving, steers) == 0x24 && offsetof(Kind, steer) == 0xcc);
static_assert(offsetof(Car, is_driving) == 0x250 && offsetof(Car, state) == 0x384 && offsetof(Car, kind) == 0x414 && offsetof(Car, wheels) == 0x430 && offsetof(Car, bogies) == 0x670 && offsetof(Car, steered) == 0x7f0 && offsetof(Car, rollers) == 0x8ac);
Bits bone_place(void *body, uint32_t bone) {
    enum : uint32_t { BONE = 8 };
    Matrix room;
    return ask<const Matrix *>(body, BONE, &room, bone)->bits();
}
void __thiscall wheels_shown(Car *self, float time) {
    g_repeats_zzzzzzzzj++;
    enum : int32_t { WRECKED = 6 };
    enum : uint32_t { MODEL = 8, PLACE = 0x60 };
    if (!self->now()) return;
    const auto shown = [time](void *drawn, const Matrix &place) {
        tell(0x869400, drawn, &place);
        tell(0x868000, drawn, time);
    };
    if (self->state == WRECKED) {
        const auto body = [self]() -> const Matrix & { return *(const Matrix *)(self->body + PLACE); };
        for (const Wheel &wheel : self->wheels)
            if (wheel.drawn) shown(wheel.drawn, joined<321, 132, 1320, 3210, 321, 132, 1320, 3210, 321, 132, 1320, 3210, 321, 2013, 1302, 3102>(wheel.loose, body()));
        for (const Bogie &bogie : self->bogies)
            if (bogie.drawn) shown(bogie.drawn, joined<3210, 1320, 3201, 3210, 3210, 1320, 3201, 3210, 3210, 1320, 3201, 3210, 3210, 1302, 3021, 3210>(bogie.loose, body()));
    } else {
        const bool is_backwards = self->now()->is_backwards;
        for (uint32_t i = 0; i < 2; i++) {
            const Bogie &bogie = self->bogies[i];
            if (!bogie.drawn) continue;
            const Bits place = bone_place(self->body + MODEL, bogie.bone);
            const Turn &steered = self->steered[i].turn;
            Turn turn = steered;
            const uint32_t much = self->kind->steer[i];
            Driving *const driving = self->now();
            tell(0x50b7e0, self, &turn, &steered, driving ? &driving->steers : nullptr, much);
            shown(bogie.drawn, placed_at(turn, &place));
        }
        for (uint32_t i = 0; i < 4; i++) {
            const Wheel &wheel = self->wheels[i];
            if (!wheel.drawn) continue;
            static constexpr float HALF_ROUND[16] = {-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, -1, 0, 0, 0, 0, 1};
            const Bits place = bone_place(wheel.body, wheel.bone);
            Matrix there = placed_at(self->wheels[is_backwards ? i ^ 1 : i].turn, &place);
            if ((self->kind->wheels[i].is_mirrored != 0) != is_backwards) there = joined<123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123, 123>(*(const Matrix *)HALF_ROUND, there);
            shown(wheel.drawn, there);
        }
    }
    const Driving *const driving = self->now();
    const float speed = driving ? driving->speed : 0;
    if (self->many_rollers <= 0) return;
    const float gone = kept((Exact)speed * time);
    for (int32_t i = 0; i < self->many_rollers; i++) {
        constexpr float WHOLE_TURN = 6.28318548f, TURNS = 0.159154937f;
        Roller &roller = self->rollers[i];
        const Exact angle = (Exact)gone / roller.round + roller.angle;
        roller.angle = kept(angle);
        roller.angle = kept(roller.angle - (Exact)kept(below(kept(angle * TURNS))) * WHOLE_TURN);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x691d80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x6c, 0x8b, 0x51, 0x08, 0x85, 0xd2};
REWRITE("RepeatsZZZZZZZZJ::PictureCut", 0x691d80, first_0x691d80, (&picture_cut), &g_repeats_zzzzzzzzj);
static const uint8_t first_0x5b9180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZJ::SeatTaken", 0x5b9180, first_0x5b9180, (&seat_taken), &g_repeats_zzzzzzzzj);
static const uint8_t first_0x50d310[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZJ::WheelsShown", 0x50d310, first_0x50d310, (&wheels_shown), &g_repeats_zzzzzzzzj);
