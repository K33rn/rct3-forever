// The camera of an animal's own window, a picture of looking through a ball of glass, and a motion played into a body.
#include "interfaces.h"
#include "land_heights.h"
#include "matrix_sums.h"

namespace {

volatile long g_repeats_zzp;

struct Point { float x, y, z; };
struct Turned { float rows[3][4]; int32_t turns; };   // (and how often it was turned since its rows were last made square to each other)
void squared(Turned &its, const void *ahead, const void *up) { tell(0xbedac0, &its, ahead, up); }
Turned upright() { return {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}, 0}; }

// ---- 0xb6dd50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Watching {
    uint8_t unknown[0x14];
    uint8_t view[0x18];
    void *picture;
    uint8_t unknown_two[4];
    float turned, slanted, back;   // as asked for: how far round, how far down (for each step of it) and how far back
    uint8_t unknown_three[0x10];
    struct Member { uint8_t is_there; void *it; uint32_t unknown; } *members;
    uint8_t unknown_four[8];
    int32_t many_members;
    uint8_t unknown_five[4];
    void *mover;
    uint8_t unknown_six[4];
    int32_t nudge;
    float since;
    uint8_t unknown_seven[0x38];
    uint8_t (*others)[0x1c];   // references
    int32_t many_others;
    uint8_t unknown_eight[4], animal[0x1c];
    uint8_t unknown_nine[0x128];
    float rows[3][4];
    int32_t turns;
    uint8_t unknown_ten[0xc];
    Point eye;
    uint8_t unknown_eleven[0x38];
    uint8_t changed, unknown_twelve[2], is_sure, unknown_thirteen[0xc];
    uint8_t is_shown, unknown_fourteen[0xb];
    Point beside;
    uint8_t unknown_fifteen[4];
    int32_t from;
};
static_assert(__builtin_offsetof(Watching, picture) == 0x2c && __builtin_offsetof(Watching, turned) == 0x34 && __builtin_offsetof(Watching, members) == 0x50 && __builtin_offsetof(Watching, many_members) == 0x5c);
static_assert(__builtin_offsetof(Watching, mover) == 0x64 && __builtin_offsetof(Watching, nudge) == 0x6c && __builtin_offsetof(Watching, others) == 0xac && __builtin_offsetof(Watching, animal) == 0xb8);
static_assert(__builtin_offsetof(Watching, rows) == 0x1fc && __builtin_offsetof(Watching, eye) == 0x23c && __builtin_offsetof(Watching, changed) == 0x280 && __builtin_offsetof(Watching, is_shown) == 0x290);
static_assert(__builtin_offsetof(Watching, beside) == 0x29c && __builtin_offsetof(Watching, from) == 0x2ac);

Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}
uint8_t *body_of(void *animal) { return of<uint8_t *>(0xb44910, animal); }
const Matrix4 &placing(uint8_t *body) { return *(const Matrix4 *)(body + 0x50); }
// one of the bones of an animal's body, by its name: -1 when it has none so called
int32_t bone_named(void *animal, uint32_t name) {
    struct Name { int32_t users; uint32_t unknown[2]; void *letters; };
    Name *its = (Name *)memory(sizeof(Name));
    if (its) its = tell<Name *>(0xbcf850, its, name);
    const int32_t bone = ask<int32_t>(body_of(animal) + 0x40, 0, &its);
    if (!--its->users) {
        Name *const gone = its;
        ((void(__cdecl *)(void *))0xbce010)(gone->letters);
        ((void(__cdecl *)(void *))0xbce000)(gone);
    }
    return bone;
}
const Matrix4 &bone_at(uint8_t *body, int32_t which) { return field<const Matrix4 *>(field<uint8_t *>(body, 0xf0), 0x20)[which]; }
// made one long (straight on when it has no length)
Point one_long(const Point &way, Exact squares) {
    const Exact length = root(squares);
    if (length == 0) return {0, 0, 1};
    const float by = kept(1.0f / length);
    return {kept((Exact)by * way.x), kept((Exact)by * way.y), kept((Exact)by * way.z)};
}
Exact square(float v) { return (Exact)v * v; }
void see(Matrix4 &from, const Turned &its, const Point &where) {
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) from.m[r][c] = its.rows[r][c];
    from.m[3][0] = where.x, from.m[3][1] = where.y, from.m[3][2] = where.z;
}
void see_behind(Watching *self, void *animal, Matrix4 &from) {   // from its body towards a bone of its, the further back the further that is
    const int32_t which = bone_named(animal, 0xf9b440);
    if (which < 0) return;
    const Matrix4 &its = placing(body_of(animal)), &bone = bone_at(body_of(animal), which);
    const float z = kept(row_by(bone.m[3], its, 2, "3210")), y = kept(row_by(bone.m[3], its, 1, "3210")), x = kept(row_by(bone.m[3], its, 0, "3210"));
    const Point where = *(const Point *)placing(body_of(animal)).m[3];
    const Exact z_off = (Exact)where.z - z;
    const float y_off = kept((Exact)where.y - y), x_off = kept((Exact)where.x - x);
    Turned turned = upright();
    const Exact level = (Exact)y_off * 0.0f;
    const Point side = {kept(z_off - level), kept((Exact)x_off * 0.0f - z_off * 0.0f), kept(level - x_off)};
    const Point upwards = one_long(side, (square(side.y) + square(side.z)) + square(side.x));
    const Exact exactly = (square(x_off) + square(y_off)) + z_off * z_off;
    const float far_off = kept(exactly);
    const Exact length = root(exactly);
    Point ahead = {0, 0, 1};
    if (length != 0) {
        const float by = kept(1.0f / length);
        ahead = {kept((Exact)by * x_off), kept((Exact)by * y_off), kept(z_off * by)};
    }
    tell(0xbed970, &turned, &ahead, &upwards);
    see(from, turned, where);
    const float least = kept(raised(far_off, 0.25) * 1.33333337f);
    self->back = least < self->back ? self->back : least;
}
void see_from_eyes(void *animal, Matrix4 &from) {   // from a bone of its, the way that one looks
    const int32_t which = bone_named(animal, 0xf9b434);
    if (which < 0) return;
    const Matrix4 &its = placing(body_of(animal)), &bone = bone_at(body_of(animal), which);
    const float z = kept(row_by(bone.m[3], its, 2, "3210")), y = kept(row_by(bone.m[3], its, 1, "2301")), x = kept(row_by(bone.m[3], its, 0, "0132"));
    const float z_way = kept(row_by(bone.m[2], its, 2, "1320")), y_way = kept(row_by(bone.m[2], its, 1, "1032")), x_way = kept(row_by(bone.m[2], its, 0, "3201"));
    const Matrix4 &now = placing(body_of(animal));
    Turned turned = {};
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) turned.rows[r][c] = now.m[r][c];
    squared(turned, turned.rows[2], turned.rows[1]);
    turned.turns = 0;
    // what of the way it looks is across the way up
    const Point up = *(const Point *)turned.rows[1];
    const Exact p = (Exact)up.y * x_way - (Exact)up.x * y_way, q = (Exact)up.x * z_way - (Exact)up.z * x_way, r = (Exact)up.z * y_way - (Exact)up.y * z_way;
    const float z_level = kept(up.x * q - up.y * r), y_level = kept(up.z * r - up.x * p), x_level = kept(up.y * p - up.z * q);
    const Point level = {x_level, y_level, z_level}, ahead = one_long(level, (square(x_level) + square(y_level)) + square(z_level));
    squared(turned, &ahead, &up);
    see(from, turned, {x, y, z});
}
Exact ground_at(float x, float z) { return tell<Exact>(0x8f6760, field<void *>(land_there(), 0x7c), x, z, 0u); }
void see_beside(Watching *self, void *animal, Matrix4 &from) {   // from a place it is left at till the animal is too far from it
    const auto of_it = [&](uint32_t at) { return *(const Point *)(of<uint8_t *>(0xb448b0, animal) + at); };
    Point &eye = self->beside;
    const Point there = of_it(0x30);
    const float z_off = kept((Exact)eye.z - there.z);
    const Exact y_off = (Exact)eye.y - there.y, x_off = (Exact)eye.x - there.x;
    if ((x_off * x_off + y_off * y_off) + square(z_off) > 625.0f || (eye.x == 0 && eye.y == 0 && eye.z == 0)) {
        const Point ahead = of_it(0x20);
        const float z_on = kept((Exact)ahead.z * 18.0f), y_on = kept((Exact)ahead.y * 18.0f), x_on = kept((Exact)ahead.x * 18.0f);
        const Point now = of_it(0x30);
        const float z = kept((Exact)now.z + z_on), x = kept((Exact)now.x + x_on);
        eye = {kept((Exact)x - 4.0f), kept((Exact)now.y + y_on), kept((Exact)z - 4.0f)};
        eye.y = kept(ground_at(eye.x, eye.z) + 2.5f);
    }
    const Point now = of_it(0x30), off = {kept((Exact)now.x - eye.x), kept((Exact)now.y - eye.y), kept((Exact)now.z - eye.z)};
    const Point ahead = one_long(off, (square(off.z) + square(off.x)) + square(off.y));
    const float up_x = 0, up_y = 1, up_z = 0;
    const Exact p = (Exact)ahead.y * up_x - (Exact)up_y * ahead.x, q = (Exact)up_z * ahead.x - (Exact)ahead.z * up_x, r = (Exact)ahead.z * up_y - (Exact)ahead.y * up_z;
    const float z_level = kept(ahead.x * q - ahead.y * r), y_level = kept(ahead.z * r - ahead.x * p);
    const Exact x_level = ahead.y * p - ahead.z * q, length = root((x_level * x_level + square(y_level)) + square(z_level));
    Point upwards = {0, 0, 1};
    if (length != 0) {
        const Exact by = 1.0f / length;
        upwards = {kept(x_level * by), kept(y_level * by), kept(z_level * by)};
    }
    Turned turned = upright();
    squared(turned, &ahead, &upwards);
    see(from, turned, eye);
}
void __thiscall watched(Watching *self, const uint8_t *message) {
    g_repeats_zzp++;
    enum { FROM_BEHIND = 0, FROM_ITS_EYES = 1, FROM_BESIDE = 2 };
    struct Timer {   // (the time all this takes is counted)
        void *its = (void *)0x13ceef8;
        Timer() {
            if (!(at<uint8_t>(0x13cf24c) & 1)) of(0x46fc00, its);
            at<void *>(0x12f0058) = its;
            at<uint64_t>(0x13cf228) = ((uint64_t(__cdecl *)())0x4363d0)();
        }
        ~Timer() { of(0x4364d0, &its); }
    } timer;
    const float &passed_now = field<const float>((void *)message, 0xc);
    const float passed = passed_now;
    at<float>(0x13ce9a0) = passed;
    if (passed > 0)
        for (int32_t i = 0; i < self->many_members; i++)
            if (self->members[i].is_there) ask(self->members[i].it, 0x20, passed);
    if (ask<uint8_t>(self->mover, 0x114)) tell(0xb52180, self->mover, passed);
    const Exact since = (Exact)passed + self->since;
    self->since = kept(since);
    if (since > 12.8571424f) {   // (a nudge fades away)
        if (self->nudge) self->nudge -= self->nudge > 0 ? 1 : -1;
        self->since = 0;
    }
    for (int32_t i = 0; i < self->many_others; i++)
        if (ref_interface<0x13ce714>(self->others[i])) ask(ref_interface<0x13ce714>(self->others[i]), 0x1c, passed_now);
    at<float>(0x10ec7c8) = kept((Exact)at<float>(0x10ec7c8) + passed);
    void *const animal = kept_part<0x13ce968>(self->animal);
    if (!animal) {
        if (!self->is_shown) return;
        if (self->picture) ask(self->picture, 0, 1u);
        ask(self->view, 0x20);
        return;
    }
    self->is_shown = 1;
    Matrix4 from = at<const Matrix4>(0x10f2fa0);
    switch (self->from) {
    case FROM_BEHIND: see_behind(self, animal, from); break;
    case FROM_ITS_EYES: see_from_eyes(animal, from); break;
    case FROM_BESIDE: see_beside(self, animal, from); break;
    }
    Turned its = {};
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) its.rows[r][c] = from.m[r][c];
    const auto square_again = [&] { squared(its, its.rows[2], its.rows[1]), its.turns = 0; };
    square_again();
    const auto was_turned = [&] { if (++its.turns > 100) square_again(); };
    const bool is_back = self->back > 0;
    const float turned = self->turned;
    tell(0xbedd30, &its, -self->slanted);
    was_turned();
    const Exact step = turned / (root(1.0) + 1.17549435e-38f), none = step * 0.0f;
    Point about = {kept(none), kept(step), 0};
    const Exact exactly = root((none * none + square(about.y)) + square(about.x));
    if (exactly > 9.99999968e-21f) {
        const float angle = kept(exactly);
        const float by = kept(1.0f / (Exact)angle);
        about = {kept((Exact)by * about.x), kept((Exact)by * about.y), kept(none * by)};
        Exact sine = angle, cosine = angle;
        __asm__("fsin" : "+t"(sine));
        __asm__("fcos" : "+t"(cosine));
        const float s = kept(sine), c = kept(cosine);
        for (auto &row : its.rows) tell(0xbfb1c0, row, &about, s, c);
    }
    was_turned();
    // back from there, and no lower than a little over the ground
    const Exact far_back = (Exact)self->back * self->back;
    const Exact z_back = far_back * its.rows[2][2];
    const float y_back = kept(far_back * its.rows[2][1]), x_back = kept(far_back * its.rows[2][0]);
    Point eye = {kept(from.m[3][0] - (Exact)x_back * 0.75f), kept(from.m[3][1] - (Exact)y_back * 0.75f), kept(from.m[3][2] - z_back * 0.75f)};
    const Exact lowest = ground_at(eye.x, eye.z) + 0.5f;
    if (eye.y < lowest) {
        eye.y = kept(lowest);
        if (is_back) {
            const Point ahead = {kept((Exact)from.m[3][0] - eye.x), kept((Exact)from.m[3][1] - eye.y), kept((Exact)from.m[3][2] - eye.z)};
            squared(its, &ahead, its.rows[1]);
            its.turns = 0;
        }
    }
    const auto change = [self] { self->changed |= self->is_sure ? 3 : 2; };
    self->eye = eye;
    change();
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) self->rows[r][c] = its.rows[r][c];
    self->turns = its.turns;
    change();
}

// ---- 0x94ce10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Bearing { Exact x; float y, z; };       // (its first number is not rounded)
struct Bent { Exact x, y, z; };
Exact squares(Exact x, Exact y, Exact z) { return (x * x + z * z) + y * y; }
Bearing one_long(Exact x, float y, Exact z) {
    const Exact length = root(squares(x, y, z));
    if (length == 0) return {x, y, 1};
    const Exact by = 1.0f / length;
    return {x * by, kept(y * by), kept(z * by)};
}
// light going on past a surface: `sine` along it and what is left of one across it (none when it cannot get through)
Bent bent(const Bearing &along, Exact sine, const Point &across, float towards) {
    Exact x, y, z;
    if (sine < 1.0f) {
        const float s = kept(sine);
        Exact cosine = root(1.0f - (Exact)s * s);
        if (towards < 0) cosine *= -1.0f;
        const Point part = {kept(across.x * cosine), kept(across.y * cosine), kept(across.z * cosine)};
        const float y_along = kept((Exact)along.y * s), z_along = kept((Exact)along.z * s);
        x = along.x * s + part.x, y = kept((Exact)y_along + part.y), z = kept((Exact)z_along + part.z);
    } else {
        const Point part = {kept((Exact)across.x * 0.0f), kept((Exact)across.y * 0.0f), kept((Exact)across.z * 0.0f)};
        x = along.x + part.x, y = kept((Exact)along.y + part.y), z = kept((Exact)along.z + part.z);
    }
    const Exact length = root(squares(x, y, z));
    if (length == 0) return {x, y, 1};
    const Exact by = 1.0f / length;
    return {x * by, y * by, z * by};
}
struct Picture { uint8_t unknown[0x1f8]; void *picture; };
void __fastcall ball_drawn(Picture *self) {   // where one looks through a ball of glass, for each place of a picture of it, and how much it shines there
    g_repeats_zzp++;
    enum { SIDE = 64 };
    self->picture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(2, SIDE, SIDE, 0, 0, 1);
    struct { uint32_t pitch, *dots; } open;
    ask(self->picture, 0x18, &open, 0u, 0u, 0u);
    uint32_t *to = open.dots;
    float through;   // (how far it is through the ball: as it was before when that is not found)
    const auto from_middle = [](int32_t at) { return kept(((Exact)at * 0.015873017f - 0.5f) * 3.33333325f); };
    for (int32_t row = 0; row < SIDE; row++) {
        const float z = from_middle(row);
        for (int32_t column = 0; column < SIDE; column++) {
            const float x = from_middle(column);
            const Exact out = root((Exact)z * z + (Exact)x * x);
            Exact x_seen, z_seen;
            float shine = 0;
            if (out < 1.0f) {
                const Point surface = {x, kept(root(1.0f - out * out)), z};
                const Exact exactly = ((Exact)kept((Exact)x * 0.0f) - surface.y) + kept((Exact)z * 0.0f);
                const float towards = kept(exactly);
                Exact steep = -exactly - 0.5f;
                steep += steep;
                const float faced = steep < 0 ? 0 : kept(steep);
                const float shines = kept(1.0f - raised(1.0f - (Exact)faced, 5.0));
                const Point back = {kept((Exact)x * towards), kept((Exact)surface.y * towards), kept((Exact)towards * z)};
                const Bearing along = one_long(-(Exact)back.x, kept(-1.0f - (Exact)back.y), -(Exact)back.z);
                const Bent into = bent(along, ((along.z + along.x) * 0.0f - along.y) * 0.751879692f, surface, towards);
                const Point way = {kept(into.x), kept(into.y), kept(into.z)};
                const float x_on = kept(into.x * 0.1f);
                const Point start = {kept((Exact)x_on + x), kept(into.y * 0.1f + surface.y), kept((Exact)way.z * 0.1f + z)}, middle = {0, 0, 0};
                ((void(__fastcall *)(const Point *, const Point *, const Point *, float, float *))0xcdb2a0)(&start, &way, &middle, 1.0f, &through);
                // out again on the other side
                const float x_far = kept((Exact)way.x * through + x), z_through = kept((Exact)way.z * through);
                const Exact y_far = (Exact)way.y * through + surface.y, z_far = (Exact)z_through + z;
                const Exact length = root(squares(x_far, y_far, z_far));
                Point far_side = {x_far, kept(y_far), 1};
                if (length != 0) {
                    const Exact by = 1.0f / length;
                    far_side = {kept(x_far * by), kept(y_far * by), kept(z_far * by)};
                }
                const Exact outwards = ((Exact)way.z * far_side.z + (Exact)way.x * far_side.x) + (Exact)way.y * far_side.y;
                const Point part = {kept(far_side.x * outwards), kept(far_side.y * outwards), kept(far_side.z * outwards)};
                const Bearing on = one_long((Exact)way.x - part.x, kept((Exact)way.y - part.y), (Exact)way.z - part.z);
                const Bent left = bent(on, (((Exact)way.x * on.x + (Exact)on.z * way.z) + (Exact)on.y * way.y) * 1.33000004f, far_side, kept(outwards));
                x_seen = left.x, z_seen = kept(left.z);
                if (!(__builtin_fabsl(left.y) < 0.1f)) shine = shines;
            } else {
                const float by = kept(1.0f / out);
                x_seen = (Exact)by * x, z_seen = (Exact)by * z;
            }
            const auto colour = [](Exact of_one) { return (uint32_t)whole(of_one * 255.0f); };
            const float x_shown = kept((x_seen + 1.0f) * 0.5f);
            const Exact z_shown = (z_seen + 1.0f) * 0.5f;
            *to++ = ((colour(shine) << 8 | colour(x_shown)) << 8 | colour(z_shown)) << 8 | 0xff;
        }
    }
    ask(self->picture, 0x1c);
    ask(self->picture, 0x20, 0u);
}

// ---- 0xbb9410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Turn { float v[4]; };
struct Motion {
    uint8_t unknown[0x1c];
    uint32_t many;   // bones
    uint8_t unknown_two[0xc];
    const Turn *turns;
    uint8_t unknown_three[0xc];
    const struct Keys { uint16_t many, first; } *keys;   // each bone's own (none: all have one for every moment)
    uint8_t unknown_four[0xc];
    const uint16_t *moments;
};
struct Playing {
    uint8_t unknown[0x10];
    const Motion *motion;
    uint8_t unknown_two[0x1c];
    float share, along;   // of all that is played; how far from this moment to the next
    uint8_t unknown_three[2];
    uint16_t moment;
    const struct { uint32_t unknown; const uint16_t *bones; } *body;   // which of the body's bones each of its is
};
static_assert(__builtin_offsetof(Motion, turns) == 0x2c && __builtin_offsetof(Motion, keys) == 0x3c && __builtin_offsetof(Motion, moments) == 0x4c);
static_assert(__builtin_offsetof(Playing, share) == 0x30 && __builtin_offsetof(Playing, moment) == 0x3a && __builtin_offsetof(Playing, body) == 0x3c);
template <const auto &ORDER> Exact alike(const Turn &a, const Turn &b) {
    Exact all = (Exact)a.v[ORDER[0] - '0'] * b.v[ORDER[0] - '0'];
    for (int i = 1; i < 4; i++) all += (Exact)a.v[ORDER[i] - '0'] * b.v[ORDER[i] - '0'];
    return all;
}
// from one turn towards another: straight there, the speed made nearly even
template <const auto &ORDER, bool IS_LAST_FIRST = false> Turn between(const Turn &a, const Turn &b, float much) {
    const Exact same = alike<ORDER>(a, b);
    Turn to;
    if (same < 0) {
        ((void(__fastcall *)(Turn *, const Turn *, const Turn *, float))0xc2f650)(&to, &a, &b, much);
        return to;
    }
    const Exact off = 1.0f - same * 0.9f, by = off * off * 0.449999988f;
    const Exact on = (((by + by) * much + (-by - (by + by))) * much + (by + 1.0f)) * much;
    const float z_off = kept((Exact)b.v[2] - a.v[2]), w_off = kept((Exact)b.v[3] - a.v[3]);
    const float x_on = kept(((Exact)b.v[0] - a.v[0]) * on), z_on = kept(z_off * on), w_on = kept(w_off * on);
    const float x = kept((Exact)x_on + a.v[0]), z = kept((Exact)z_on + a.v[2]);
    const Exact y = ((Exact)b.v[1] - a.v[1]) * on + a.v[1], w = (Exact)w_on + a.v[3];
    const Exact length = root(IS_LAST_FIRST ? ((w * w + square(z)) + y * y) + square(x) : ((square(x) + w * w) + square(z)) + y * y);
    if (!(length > 1.17549435e-38f)) return {{0, 0, 0, 1}};
    const Exact back = 1.0f / length;
    return {{kept(x * back), kept(y * back), kept(z * back), kept(w * back)}};
}
constexpr char BY_KEYS[] = "3021", BY_KEYS_IN[] = "1230", BY_MOMENTS[] = "3210", BY_MOMENTS_IN[] = "0123";
void __thiscall played_into(const Playing *self, Turn *turns, float *shares, const uint8_t *are_wanted) {   // a body's bones turned as in what is played, by its share
    g_repeats_zzp++;
    if (!(self->share > 0.01f)) return;
    const uint32_t many = self->motion->many;
    for (uint32_t i = 0; i < many; i++) {
        const uint32_t bone = self->body->bones[i];
        if (!are_wanted[bone]) continue;
        const Motion &motion = *self->motion;
        const bool has_keys = motion.keys;
        Turn now;
        if (has_keys) {
            const auto &keys = motion.keys[i];
            int32_t which;
            float along;
            tell(0xbb69e0, (void *)self, motion.moments + keys.first, (uint32_t)keys.many, &which, &along);
            const Turn *const before = &self->motion->turns[keys.first + which];
            now = along == 0 ? *before : between<BY_KEYS>(before[0], before[1], along);
        } else {
            const Turn *const before = &motion.turns[self->moment * many + i];
            now = self->along == 0 ? *before : between<BY_MOMENTS>(before[0], before[many], self->along);
        }
        float &all = shares[bone];
        Turn &turn = turns[bone];
        if (!(all > 0)) {
            all = self->share, turn = now;
            continue;
        }
        const Exact sum = (Exact)all + self->share;
        all = kept(sum);
        const float much = kept(self->share / sum);
        turn = has_keys ? between<BY_KEYS_IN>(turn, now, much) : between<BY_MOMENTS_IN, true>(turn, now, much);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb6dd50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x66, 0x71, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZP::Watched", 0xb6dd50, first_0xb6dd50, (&watched), &g_repeats_zzp);
static const uint8_t first_0x94ce10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZP::BallDrawn", 0x94ce10, first_0x94ce10, (&ball_drawn), &g_repeats_zzp);
static const uint8_t first_0xbb9410[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZP::PlayedInto", 0xbb9410, first_0xbb9410, (&played_into), &g_repeats_zzp);
