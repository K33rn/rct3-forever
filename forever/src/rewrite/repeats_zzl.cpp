// An animal kept on its way: along a path or straight on, turned on the spot by its own movements, and those movements run.
#include "land_heights.h"
#include "matrix_sums.h"

namespace {

volatile long g_repeats_zzl;

struct Point { float x, y, z; };
struct Vector { Exact x, y, z; };
const float LEAST_LENGTH = 1.17549435e-38f, UNSET = 3.40282347e+38f;

struct Movement {   // one of those it is in the middle of
    int32_t which;
    float time, weight;
    uint32_t unknown[2];
};
struct Movements {
    uint32_t unknown;
    Movement *its;
    int32_t count;
    uint8_t unknown_two[0x98];
    uint8_t *measures;
    uint8_t unknown_three[0x15];
    bool tells;   // (when one begins anew)

    Movement *of_sort(int32_t which) { return tell<Movement *>(0xb829c0, this, which); }
    float lasts(int32_t which) const { return field<float *>(field<uint8_t *>(measures, 4), 0x10)[which]; }
};
static_assert(__builtin_offsetof(Movements, measures) == 0xa4 && __builtin_offsetof(Movements, tells) == 0xbd);
struct Body {
    uint8_t unknown[0x40];
    union {
        Movements movements;
        struct {
            uint8_t unknown_two[0x10];
            Matrix4 at;   // across, up, ahead, and where it is
        };
    };
    Point &ahead() { return *(Point *)at.m[2]; }
    Point &place() { return *(Point *)at.m[3]; }
    void put(const float (&turned)[3][4], const Point &where) {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) field(&at.m[r][c], 0) = field((void *)&turned[r][c], 0);
            at.m[r][3] = 0;
        }
        place() = where, at.m[3][3] = 1;
    }
};
static_assert(__builtin_offsetof(Body, at) == 0x50);
struct Turned {   // three ways at right angles, one up
    float m[3][4] = {{0, 0, 0, UNSET}, {0, 0, 0, UNSET}, {0, 0, 0, UNSET}};
    explicit Turned(const Point &ahead) { tell(0xbed6e0, m, (const void *)0x10f2ea0, &ahead); }
};
// ---- 0xb84800: a movement run on by a time; how often it came to its end ----
int32_t __thiscall movement_run(Movements *self, int32_t which, float time) {
    g_repeats_zzl++;
    Movement *const it = self->of_sort(which);
    const float now = kept((Exact)time + it->time);
    it->time = now;
    const float lasts = self->lasts(which);
    if (lasts <= 0) {
        it->time = 0;
        return 1;
    }
    float times = 0;
    if (now >= lasts || now < 0) {
        times = kept(below(kept((Exact)now / lasts)));
        it->time = kept((Exact)it->time - (Exact)times * lasts);
        if (self->tells) tell(0xb83ae0, self, which, 0u);
    }
    return whole(times);
}
// ---- 0xb848f0: a movement brought in little by little, the others going out as much; whether it is all there ----
bool __thiscall movement_grown(Movements *self, int32_t which, float time) {
    g_repeats_zzl++;
    float weight = 0;
    for (int32_t i = 0; i < self->count; i++)
        if (self->its[i].which == which) {
            weight = self->its[i].weight;
            break;
        }
    const Exact more = (Exact)at<float>(0x10f295c) * time + weight;
    const float rounded_more = kept(more);
    if (more < 1.0f) {
        tell(0xb828a0, self, kept((1.0f - (Exact)rounded_more) / (1.0f - (Exact)weight)));
        self->of_sort(which)->weight = rounded_more;
        return false;
    }
    for (int32_t i = 0; i < self->count; i++) self->its[i].weight = 0;
    self->of_sort(which)->weight = 1;
    return true;
}
// ---- 0xb1cea0: both, for an animal ----
int32_t __thiscall body_moved(void *, int32_t which, float time, Body *body) {
    g_repeats_zzl++;
    tell(0xb848f0, &body->movements, which, time);
    return tell<int32_t>(0xb84800, &body->movements, which, time);
}
// ---- 0xb1c940: a way to turn to, no further from the one before than twice so much ----
void __fastcall turn_held(const Point *before, Point *to, float much) {
    g_repeats_zzl++;
    const float most = kept((Exact)much + much);
    const Exact both = ((Exact)before->x * to->x + (Exact)to->y * before->y) + (Exact)before->z * to->z;
    Exact cosine = most;
    __asm__("fcos" : "+t"(cosine));
    if (!(cosine * root(((Exact)to->x * to->x + (Exact)to->y * to->y) + (Exact)to->z * to->z) > both)) return;
    const Vector round = {(Exact)before->y * to->z - (Exact)to->y * before->z, (Exact)before->z * to->x - (Exact)before->x * to->z, (Exact)to->y * before->x - (Exact)to->x * before->y};
    *to = *before;
    const float round_z = kept(round.z);
    const Exact by = most / (root((round.z * round_z + round.x * round.x) + round.y * round.y) + LEAST_LENGTH);
    const float rounded_by = kept(by), x = kept(by * round.x);
    const Exact y = (Exact)rounded_by * round.y, z = (Exact)round_z * rounded_by, exact_angle = root((z * z + (Exact)x * x) + y * y);
    const float angle = kept(exact_angle);
    if (exact_angle < 9.99999968e-21f) return;
    const Exact part = 1.0f / (Exact)angle;
    const Point axis = {kept((Exact)x * part), kept(part * y), kept(z * part)};
    tell(0xbfb0b0, to, &axis, angle);
}
// ---- 0xb1cfc0: a step straight to a place, turning to where it goes; whether it is there ----
bool __thiscall stepped_to(void *self, Body *body, const Point *place, const Point *way, float step) {
    g_repeats_zzl++;
    const float off_x = kept((Exact)body->place().x - place->x);
    const Exact off_z = (Exact)body->place().z - place->z;
    if (root(off_z * off_z + (Exact)off_x * off_x) <= step) {
        for (int r = 0; r < 3; r++) body->at.m[r][3] = 0;
        body->place() = *place, body->at.m[3][3] = 1;
        return true;
    }
    if (step < 9.99999971718e-10f) return false;
    Point aim;
    tell(0xb1ced0, self, body, place, way, step, &aim);
    const Point from = body->place();
    const float to_x = kept((Exact)aim.x - from.x), to_z = kept((Exact)aim.z - from.z);
    const Exact by = step / (root((Exact)to_z * to_z + (Exact)to_x * to_x) + LEAST_LENGTH), x = by * to_x, y = (Exact)kept(by) * 0.0f;
    Point move = {kept(x), kept(y), kept((Exact)to_z * kept(by))};
    const Point now = {kept(x + from.x), kept(y + from.y), kept((Exact)from.z + move.z)}, before = body->ahead();
    ((void(__fastcall *)(const Point *, Point *, float))0xb1c940)(&before, &move, step);
    body->put(Turned(move).m, now);
    return false;
}

// ---- 0xb1d320: an animal kept on its way: to the start of a path, along it, and to where it is to stand in the end; turned on the spot first where it faces away --
struct Path {
    uint8_t *it;
    float length;
    void where(uint32_t from_start, Point &place, Point &way) const { ask(it, 0x18, from_start, 0u, &place, &way); }
};
struct Following {
    void **table;
    uint8_t unknown[0x3c];
    float time, whole_time;
    bool is_done;
    uint8_t unknown_two[8];
    bool is_over;
    uint8_t unknown_three[0x12];
    uint8_t *order;
    uint8_t unknown_four[0x18];
    Matrix4 end;
    uint8_t unknown_five, state;
    uint8_t unknown_six[14];
    uint32_t doing;
    float along;
    bool goes_back, may_leave, is_still;
    uint8_t unknown_seven;
    int32_t turning;
    Path path;

    enum Doing : uint32_t { BEGINS = 1, TO_THE_PATH, ON_THE_PATH, TO_THE_END, AT_THE_END, TURNS_THERE, TURNS };
    void turns(int32_t which) { turning = which, tell(0xb5f7a0, this, which); }
};
static_assert(__builtin_offsetof(Following, is_done) == 0x48 && __builtin_offsetof(Following, is_over) == 0x51 && __builtin_offsetof(Following, order) == 0x64 && __builtin_offsetof(Following, end) == 0x80);
static_assert(__builtin_offsetof(Following, state) == 0xc1 && __builtin_offsetof(Following, doing) == 0xd0 && __builtin_offsetof(Following, turning) == 0xdc && __builtin_offsetof(Following, path) == 0xe0);
Exact cosine_of(double angle) {
    Exact v = angle;
    __asm__("fcos" : "+t"(v));
    return v;
}
struct Level {   // a way over the ground, one long
    float x;
    Exact exact_x, z;
    Level(float x_way, float z_way) {
        const Exact by = 1.0f / (root((Exact)z_way * z_way + (Exact)x_way * x_way) + LEAST_LENGTH);
        exact_x = by * x_way, x = kept(exact_x), z = by * z_way;
    }
};
// its movements that turn it on the spot
enum : int32_t { LEFT_A_LITTLE = 0x19, LEFT_BY_HALF, LEFT_ROUND, RIGHT_A_LITTLE, RIGHT_BY_HALF, RIGHT_ROUND };
float degrees_of(int32_t turning) {
    static const float DEGREES[6] = {20, 45, 90, -20, -45, -90};
    const uint32_t which = (uint32_t)(turning - LEFT_A_LITTLE);
    return which < 6 ? DEGREES[which] : 0;
}
uint32_t __thiscall way_followed(Following *self, float time, Body *body) {
    g_repeats_zzl++;
    enum : uint32_t { STOPS = 2 };
    int32_t own = -1;
    self->whole_time = kept((Exact)time + self->whole_time), self->time = kept((Exact)time + self->time);
    const Matrix4 before = body->at;
    const LandHeights &land = *land_heights();
    const Square from = square_at(land, before.m[3][0], before.m[3][2]);
    if (from.column < land.wide && from.row < land.deep) own = standing_at(from.column, from.row);
    if (self->is_still) return 1;
    if (self->state == 0) return STOPS;
    if (self->state != 1 && !field(self->order, 0xc)) {
        self->is_over = true;
        return STOPS;
    }
    uint8_t *const measures = field<uint8_t *>(body->movements.measures, 4);
    const float step = kept((Exact)field<float *>(measures, 0x14)[0] * time);
    const auto walks = [&] { tell(0xb1cea0, self, 0u, time, body); };
    const auto on_path = [&](Point &place, Point &way) {
        self->path.where(field(&self->along, 0), place, way);
        if (self->goes_back) way = {-way.x, -way.y, -way.z};
    };
    const auto steps_to = [&](const Point &place, const Point &way) { return tell<uint8_t>(0xb1cfc0, self, body, &place, &way, step) != 0; };
    const auto facing = [](const Level &one, const Level &other) { return kept(other.z * one.z + (Exact)other.x * one.x); };
    // one of its movements that turn it: by how much in this time
    const auto turned = [&](int32_t &ends) {
        ends = tell<int32_t>(0xb84800, &body->movements, self->turning, time);
        return kept((Exact)degrees_of(self->turning) / body->movements.lasts(self->turning) * time * 0.0174532924f);
    };
    const auto turns_by = [&](float angle) {
        Matrix4 now = body->at;
        tell(0xc208c0, &now, angle);
        body->at = now;
    };
    const Point &end_way = *(const Point *)self->end.m[2], &end = *(const Point *)self->end.m[3];
    const Point &across = *(const Point *)body->at.m[0];
    Point place, way;
    switch (self->doing) {
    case Following::BEGINS: {
        Point aim;
        if (self->path.it && !(self->path.length < 0)) {
            self->along = self->goes_back ? self->path.length : 0, self->doing = Following::TO_THE_PATH;
            self->path.where(field(&self->along, 0), place, way);
        } else self->doing = Following::TO_THE_END, place = end, way = end_way;
        tell(0xb1ced0, self, body, &place, &way, step, &aim);
        if (self->turning >= 0) {
            self->turning = -1;
            break;
        }
        const Point to = {kept((Exact)aim.x - body->place().x), 0, kept((Exact)aim.z - body->place().z)};
        const float cosine = facing(Level(body->ahead().x, body->ahead().z), Level(to.x, to.z));
        const bool is_left = summed<210>((Exact)end_way.x * across.x, (Exact)end_way.y * across.y, (Exact)end_way.z * across.z) < 0;
        if (cosine_of(0.3490658700466156) < cosine || cosine_of(0.7853981852531433) < cosine) break;
        self->doing = Following::TURNS;
        if (cosine_of(1.5707963705062866) < cosine) self->turns(is_left ? LEFT_BY_HALF : RIGHT_BY_HALF);
        else self->turns(is_left ? LEFT_ROUND : RIGHT_ROUND);
        break;
    }
    case Following::TO_THE_PATH:
        if (!self->path.it) {
            self->doing = Following::TO_THE_END;
            break;
        }
        on_path(place, way);
        if (steps_to(place, way)) self->doing = Following::ON_THE_PATH;
        else walks();
        break;
    case Following::ON_THE_PATH: {
        if (!self->path.it) {
            self->doing = Following::TO_THE_END;
            break;
        }
        const Exact now = self->goes_back ? (Exact)self->along - step : (Exact)step + self->along;
        self->along = kept(now);
        if (self->goes_back ? now < 0 : now > self->path.length) self->along = self->goes_back ? 0 : self->path.length, self->doing = Following::TO_THE_END;
        on_path(place, way);
        const Point ahead = body->ahead();
        ((void(__fastcall *)(const Point *, Point *, float))0xb1c940)(&ahead, &way, step);
        body->put(Turned(way).m, place);
        walks();
        break;
    }
    case Following::TO_THE_END:
        if (self->goes_back) self->is_over = true;
        place = end, way = end_way;
        if (steps_to(place, way)) self->doing = Following::AT_THE_END;
        else walks();
        break;
    case Following::AT_THE_END: {
        const float cosine = facing(Level(body->ahead().x, body->ahead().z), Level(end_way.x, end_way.z));
        const bool is_left = summed<201>((Exact)end_way.x * across.x, (Exact)end_way.y * across.y, (Exact)end_way.z * across.z) < 0;
        if (cosine_of(0.3490658700466156) < cosine) {
            body->at = self->end;
            if (!self->is_done) ask(self, 0x20, body);
            break;
        }
        self->doing = Following::TURNS_THERE;
        if (cosine_of(0.7853981852531433) < cosine) self->turns(is_left ? LEFT_A_LITTLE : RIGHT_A_LITTLE);
        else if (cosine_of(1.5707963705062866) < cosine) self->turns(is_left ? LEFT_BY_HALF : RIGHT_BY_HALF);
        else self->turns(is_left ? LEFT_ROUND : RIGHT_ROUND);
        break;
    }
    case Following::TURNS_THERE: {
        if (self->turning < 0) return STOPS;
        int32_t ends;
        const float angle = turned(ends);
        const Level now(body->ahead().x, body->ahead().z), then(end_way.x, end_way.z);
        if (then.exact_x * now.x + then.z * now.z > cosine_of(angle)) body->at = self->end, self->doing = Following::AT_THE_END;
        else turns_by(angle);
        break;
    }
    case Following::TURNS: {
        if (self->turning < 0) return STOPS;
        int32_t ends;
        turns_by(turned(ends));
        if (ends > 0) self->doing = Following::BEGINS;
        break;
    }
    default: return STOPS;
    }
    // it stays on its own land, back where it was if it would leave it
    if (!self->may_leave) {
        const Square now = square_at(land, body->place().x, body->place().z);
        if (!BuiltSquares::it()->filled_by(own, now.column, now.row, 0)) {
            body->at = before;
            return 1;
        }
    }
    return self->is_done;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb84800[] = {0x83, 0xec, 0x0c, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x57, 0x8b, 0xf1, 0xe8, 0xaf};
REWRITE("RepeatsZZL::MovementRun", 0xb84800, first_0xb84800, (&movement_run), &g_repeats_zzl);
static const uint8_t first_0xb848f0[] = {0x8b, 0x51, 0x08, 0x55, 0x8b, 0x6c, 0x24, 0x08, 0x56, 0x33, 0xc0, 0x85, 0xd2, 0x57};
REWRITE("RepeatsZZL::MovementGrown", 0xb848f0, first_0xb848f0, (&movement_grown), &g_repeats_zzl);
static const uint8_t first_0xb1cea0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x57, 0x8b, 0x7c, 0x24};
REWRITE("RepeatsZZL::BodyMoved", 0xb1cea0, first_0xb1cea0, (&body_moved), &g_repeats_zzl);
static const uint8_t first_0xb1c940[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x20, 0xd9, 0x45, 0x08, 0xdc, 0xc0};
REWRITE("RepeatsZZL::TurnHeld", 0xb1c940, first_0xb1c940, (&turn_held), &g_repeats_zzl);
static const uint8_t first_0xb1cfc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa8, 0x00, 0x00, 0x00, 0x8b, 0x55};
REWRITE("RepeatsZZL::SteppedTo", 0xb1cfc0, first_0xb1cfc0, (&stepped_to), &g_repeats_zzl);
static const uint8_t first_0xb1d320[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZL::WayFollowed", 0xb1d320, first_0xb1d320, (&way_followed), &g_repeats_zzl);
