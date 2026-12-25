// Where a ride's own camera is put, and the round rail between two pieces of a track made of eight-sided rings.
#include "interfaces.h"
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzr;

struct Point { float x, y, z; };
template <class T, uint32_t ID> T *part(void *holder) { return (T *)kept_part<ID>(holder); }
float lesser(float a, float b) { return a > b ? b : a; }

// ---- 0x4c6a40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Seat {
    uint8_t unknown[0x44], ride[0x1c];
    uint8_t train[0x18];
    uint32_t which;
    uint8_t unknown_two[0x24];
    Point from;
    uint32_t unknown_three;
    Point to;
    uint8_t unknown_four[0x20];
    void *car;
};
static_assert(__builtin_offsetof(Seat, train) == 0x60 && __builtin_offsetof(Seat, which) == 0x78 && __builtin_offsetof(Seat, from) == 0xa0 && __builtin_offsetof(Seat, to) == 0xb0 && __builtin_offsetof(Seat, car) == 0xdc);
struct Exactly { Exact x, y, z; };
void __fastcall seat_seen_from(Seat *self) {   // where one looks from in a seat and to, by the place of the track the car is at
    g_repeats_zzr++;
    const auto track = [self] { return of<uint8_t *>(0x5c0040, self->car); };
    const int32_t along = tell<int32_t>(0x5e1010, track(), self->which);
    if (along < 0) return;
    const int32_t place = field<int32_t>(track(), 0x120) + along;
    if (place < 0) return;
    field<int32_t>(part<uint8_t, 0x12f5300>(self->train), 0xf0) = place;
    Matrix4 at = field<const Matrix4>(of<void *>(0x4c5890, self), 0x50);
    float room[16];
    const Point &half_of = field<const Point>(tell<void *>(0x5c07f0, self->car, room, 1u), 0x20);
    const float y_half = kept((Exact)half_of.y * 0.5f), z_half = kept((Exact)half_of.z * 0.5f);
    at.m[3][0] = kept((Exact)half_of.x * 0.5f + at.m[3][0]), at.m[3][1] = kept((Exact)y_half + at.m[3][1]), at.m[3][2] = kept((Exact)z_half + at.m[3][2]);
    uint8_t *const ride = part<uint8_t, 0x12f5544>(self->ride);
    Matrix4 its;
    tell(0x559d10, tell<void *>(0x532e30, ride, place), &its, &at);
    const float on = field<float>(ride, 0x848);
    const Exact up = (Exact)field<float>(ride, 0x84c) + 2.0f;
    // turned a quarter round, from along the track to across it
    float turned[3][3];
    const auto &m = its.m;
    for (int c = 0; c < 3; c++) {
        const Exact none[] = {(Exact)m[0][c] * 0.0f, (Exact)m[1][c] * 0.0f, (Exact)m[2][c] * 0.0f, (Exact)m[3][c] * 0.0f};
        turned[0][c] = kept(((none[1] + none[0]) + none[3]) + m[2][c]);
        turned[1][c] = kept(((none[2] + none[0]) + none[3]) + m[1][c]);
        turned[2][c] = kept(((none[2] - m[0][c]) + none[1]) + none[3]);
        (&self->from.x)[c] = kept(((m[0][c] * up + (Exact)m[1][c] * on) + kept(none[2])) + m[3][c]);
    }
    const auto by_seat = [&]() -> Exactly {
        float its_room[4];
        const float *const v = tell<const float *>(0x4c5ea0, self, its_room);
        const auto of_two = [&](int c) { return kept((Exact)kept((Exact)turned[0][c] * v[0]) + kept((Exact)turned[1][c] * v[1])); };
        const auto last = [&](int c) { return kept((Exact)turned[2][c] * v[2]); };
        return {(kept((Exact)turned[0][0] * v[0]) + (Exact)turned[1][0] * v[1]) + (Exact)turned[2][0] * v[2], (Exact)of_two(1) + last(1), (Exact)of_two(2) + last(2)};
    };
    Point &from = self->from;
    const Exactly off = by_seat();
    from = {kept(from.x - off.x), kept(from.y - off.y), kept((Exact)from.z - kept(off.z))};
    const Exactly ahead = by_seat();
    self->to = {kept(ahead.x + from.x), kept((Exact)kept(ahead.y) + from.y), kept((Exact)kept(ahead.z) + from.z)};
    of(0x7c2950, of<void *>(0x4c5890, self));
}

// ---- 0xaf7b50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Track {
    uint8_t unknown[0x98], placed[0x1c];
    uint8_t unknown_two[0xa8], before[0x1c], after[0x18];
    uint8_t is_other_way;
};
static_assert(__builtin_offsetof(Track, before) == 0x15c && __builtin_offsetof(Track, after) == 0x178 && __builtin_offsetof(Track, is_other_way) == 0x190);
struct Path { uint8_t unknown[0xc]; float length; };
Path *side_of(Track *track, bool is_far) {   // the way along one side of a piece, as one goes along it
    void *const kind = ask<void *>((uint8_t *)track + 0x40, 0x94);
    return tell<Path *>((track->is_other_way != 0) != is_far ? 0xbc5b40 : 0xbc5ab0, kind, 0u);
}
struct Rail {
    uint8_t unknown[0x14];
    struct Dot { Point at, away; uint32_t colour; float round, along; } *dots;
    uint16_t *corners;
    int32_t many_dots, many_corners;
    uint8_t unknown_two[8];
    struct Piece { Track *track; uint8_t is_wanted; } *pieces;
};
static_assert(__builtin_offsetof(Rail, many_dots) == 0x1c && __builtin_offsetof(Rail, pieces) == 0x2c && sizeof(Rail::Dot) == 0x24);
Point placed_by(const Matrix4 &its, const Point &by) {
    const auto one = [&](int c) { return kept((((Exact)by.x * its.m[0][c] + (Exact)by.z * its.m[2][c]) + (Exact)by.y * its.m[1][c]) + its.m[3][c]); };
    return {one(0), one(1), one(2)};
}
Exact square(float v) { return (Exact)v * v; }
void __thiscall rail_made(Rail *self, int32_t which, uint8_t is_counted, int32_t *dots_wanted, int32_t *corners_wanted) {   // (or only how much room it needs told)
    g_repeats_zzr++;
    enum { AROUND = 8 };
    const auto &piece = self->pieces[which];
    if (!piece.is_wanted) return;
    Track *const track = piece.track;
    const bool is_other_way = track->is_other_way;
    Path *const near_side = side_of(track, false), *const far_side = side_of(track, true);
    const float length = lesser(far_side->length, near_side->length);
    const int32_t rings = 1 - (int32_t)whole((Exact)length * -0.5f);
    if (is_counted) {
        *dots_wanted += rings * AROUND, *corners_wanted += (rings - 1) * AROUND * 6;
        return;
    }
    of(0xaf7a10, self);
    const Exact part_of = 1.0f / (Exact)length;
    const float near_part = kept(part_of * near_side->length), far_part = kept(part_of * far_side->length);
    const int32_t first = self->many_dots;
    const float step = rings > 0 ? kept(1.0f / (Exact)(rings - 1)) : 0;
    Point ahead, a, b;   // (what is not found stays as it was)
    float on = 0;
    for (int32_t i = 0; i < rings; i++) {
        const Exact so_far = length * (is_other_way ? (Exact)on : 1.0f - (Exact)on);
        float near_on = kept(so_far * near_part), far_on = kept(so_far * far_part);
        Track *its = track;
        Path *near_its = near_side, *far_its = far_side;
        // where two pieces meet the later in memory says how it is, so both have it the same
        const bool is_first = i == 0;
        if (is_first || i == rings - 1) {
            Track *const next = part<Track, 0x12f5608>(is_first ? track->before : track->after);
            if (next && (int32_t)(uintptr_t)track < (int32_t)(uintptr_t)next) {
                its = next, near_its = side_of(next, false), far_its = side_of(next, true);
                const bool is_at_end = (next->is_other_way != 0) == is_first;
                near_on = is_at_end ? near_its->length : 0, far_on = is_at_end ? far_its->length : 0;
            }
        }
        tell(0xbcc740, near_its, near_on, &a, &ahead, 0u, 0u);
        tell(0xbcc740, far_its, far_on, &b, &ahead, 0u, 0u);
        const Matrix4 &placed = field<const Matrix4>(part<uint8_t, 0x130b5c8>(its->placed), 0xf0);
        const auto &m = placed.m;
        const Exact x_ahead = ((Exact)ahead.z * m[2][0] + (Exact)ahead.y * m[1][0]) + (Exact)ahead.x * m[0][0];
        const auto other = [&](int c) { return kept(((Exact)m[0][c] * ahead.x + (Exact)ahead.z * m[2][c]) + (Exact)ahead.y * m[1][c]); };
        const float y_ahead = other(1), z_ahead = other(2), long_ahead = kept(root((x_ahead * x_ahead + square(z_ahead)) + square(y_ahead)));
        if (long_ahead == 0) ahead = {kept(x_ahead), y_ahead, 1};
        else {
            const Exact by = 1.0f / (Exact)long_ahead;
            ahead = {kept(by * x_ahead), kept(y_ahead * by), kept(z_ahead * by)};
        }
        a = placed_by(placed, a), b = placed_by(placed, b);
        // the rail goes round the middle of a chord of a circle
        const float x_off = kept((Exact)b.x - a.x);
        const Exact y_off = (Exact)b.y - a.y, z_off = (Exact)b.z - a.z, apart = root((square(x_off) + z_off * z_off) + y_off * y_off);
        Point across = {0, 0, 1};
        if (apart != 0) {
            const Exact by = 1.0f / apart;
            across = {kept(x_off * by), kept(y_off * by), kept(z_off * by)};
        }
        const volatile int32_t side = its->is_other_way ? 1 : -1;   // (multiplied by, not turned round: there may be no height)
        const float height = kept(root(4.0f - ((square(x_off) + square(kept(z_off))) + y_off * y_off) * 0.25f) * side);
        const Exact x_up = (Exact)across.y * ahead.z - (Exact)across.z * ahead.y, z_exact = (Exact)ahead.y * across.x - (Exact)across.y * ahead.x;
        const float y_up = kept((Exact)across.z * ahead.x - (Exact)ahead.z * across.x), z_up = kept(z_exact);
        const Exact long_up = root((z_exact * z_up + square(y_up)) + x_up * x_up);
        Exact x_one = 0, y_one = 0;
        float z_one = 1;
        if (long_up != 0) {
            const float by = kept(1.0f / long_up);
            x_one = x_up * by, y_one = (Exact)y_up * by, z_one = kept((Exact)z_up * by);
        }
        const float x_middle = kept(((Exact)b.x + a.x) * 0.5f), z_middle = kept((Exact)kept((Exact)b.z + a.z) * 0.5f);
        const Point middle = {kept((Exact)x_middle + kept(x_one * height)), kept(((Exact)b.y + a.y) * 0.5f + y_one * height), kept(z_middle + (Exact)z_one * height)};
        if (its->is_other_way) ahead = {-ahead.x, -ahead.y, -ahead.z};
        const float along = kept((Exact)i * 0.142857149f);
        for (int32_t k = 0; k < AROUND; k++) {
            Point away = across;
            const float round = kept((Exact)(k > AROUND - k ? AROUND - k : k) * 0.142857149f);
            const Exact angle = (Exact)k * 0.785398006f;
            if (!(__builtin_fabsl(angle) < 9.99999968e-21f)) tell(0xbfb0b0, &away, &ahead, kept(angle));
            Rail::Dot &dot = self->dots[self->many_dots++];
            dot.at = {kept((Exact)away.x * 2.5f + middle.x), kept((Exact)kept((Exact)away.y * 2.5f) + middle.y), kept((Exact)kept((Exact)away.z * 2.5f) + middle.z)};
            dot.away = {-away.x, -away.y, -away.z}, dot.colour = 0xffffffff, dot.round = round, dot.along = along;
        }
        on = kept((Exact)step + on);
    }
    for (int32_t i = 0; i < rings - 1; i++) {
        const int32_t ring = first + i * AROUND, next = first + (i + 1) % rings * AROUND;
        for (int32_t k = 0; k < AROUND; k++) {
            const int32_t other = (k + 1) % AROUND, its[] = {ring + k, ring + other, next + other, ring + k, next + other, next + k};
            for (int32_t corner : its) self->corners[self->many_corners++] = (uint16_t)corner;
        }
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4c6a40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZR::SeatSeenFrom", 0x4c6a40, first_0x4c6a40, (&seat_seen_from), &g_repeats_zzr);
static const uint8_t first_0xaf7b50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZR::RailMade", 0xaf7b50, first_0xaf7b50, (&rail_made), &g_repeats_zzr);
