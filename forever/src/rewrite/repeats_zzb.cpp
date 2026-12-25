// Things made of parts moved by keys: where each part is at a time, a tree of parts put where they are, and the camera at the front of a car.
#include "game_text.h"
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzb;

struct Point { float x, y, z; };
struct Turned {   // three rows (what follows each is not used, and large to show it)
    float rows[3][4];
};
constexpr float UNUSED = 3.4028235e38f;

// ---- 0xcc69a0, 0xcc6f00: the parts of a thing where its keys have them at a time ---------------------------------------------------------------------------
struct Key {
    float when;
    Point its;
};
struct PartKeys {
    int32_t part;
    int32_t places;
    const Key *place;
    int32_t turns;
    const Key *turn;
};
struct Moves {
    uint32_t unknown;
    int32_t count;
    uint32_t unknown_two;
    PartKeys *parts;
};
// what the keys have at a time, `at_key` being the last key before it; between two keys it is as `between` has it
template <class F> Point by_keys(const Key *keys, int32_t count, int32_t at_key, float time, F between) {
    if (at_key >= count - 1) return keys[count - 1].its;
    if (time <= keys[0].when) return keys[0].its;
    const Key &from = keys[at_key], &to = keys[at_key + 1];
    return between(from.its, to.its, ((Exact)time - from.when) / ((Exact)to.when - from.when));
}
void placed_by(const PartKeys &its, int32_t at_key, float time, Matrix4 *parts) {
    const Point place = by_keys(its.place, its.places, at_key, time, [](const Point &from, const Point &to, Exact by) {
        const Exact rest = 1.0f - by;
        return Point{kept((Exact)kept(rest * from.x) + kept(by * to.x)), kept((Exact)kept(rest * from.y) + kept(by * to.y)), kept(rest * from.z + kept(by * to.z))};
    });
    *(Point *)parts[its.part].m[3] = place;
}
void turned_by(const PartKeys &its, int32_t at_key, float time, Matrix4 *parts) {
    const Point angles = by_keys(its.turn, its.turns, at_key, time, [](const Point &from, const Point &to, Exact by) {
        const Point one = from, other = to;
        Point room;
        return *((const Point *(__fastcall *)(Point *, const Point *, const Point *, float))0xcc5c80)(&room, &one, &other, kept(by));
    });
    Turned turned;
    tell(0xbee460, &turned, &angles);
    for (int r = 0; r < 3; r++) *(Point *)parts[its.part].m[r] = *(const Point *)turned.rows[r];
}
struct Skeleton {
    uint8_t unknown[8];
    const Moves *const *moves;
    uint8_t unknown_two[0x18];
    int32_t count;
    uint32_t unknown_three;
    const int32_t *parents;
    const Matrix4 *usual;
};
static_assert(__builtin_offsetof(Skeleton, count) == 0x24 && __builtin_offsetof(Skeleton, usual) == 0x30);
struct Posed {
    const Skeleton *skeleton;
    const Matrix4 *place;
};
void __thiscall posed_at(const Posed *self, uint32_t which, float time, uint32_t, Matrix4 *parts) {
    g_repeats_zzb++;
    parts[0] = *self->place;
    const Skeleton &its = *self->skeleton;
    for (int32_t i = 1; i < its.count; i++) parts[i] = its.usual[i];
    const Moves &moves = *its.moves[which];
    for (int32_t i = 0; i < moves.count; i++) {
        PartKeys &keys = moves.parts[i];
        if (keys.places > 0) placed_by(keys, tell<int32_t>(0xe025f0, &keys, time), time, parts);
        if (keys.turns > 0) turned_by(keys, tell<int32_t>(0xe02670, &keys, time), time, parts);
    }
    static constexpr const char *ORDERS[4][3] = {{"210", "210", "210"}, {"210", "210", "210"}, {"102", "201", "201"}, {"021", "102", "102"}};
    for (int32_t i = 1; i < its.count; i++) {
        const Matrix4 &parent = parts[its.parents[i]];
        Matrix4 to = {};   // (its last number too: nothing asks for it)
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 3; c++) {
                const Exact sum = row_by(parts[i].m[r], parent, c, ORDERS[r][c]);
                to.m[r][c] = kept(r == 3 ? sum + parent.m[3][c] : sum);
            }
        parts[i] = to;
    }
}
struct Followed {   // the same for some of the parts, with the keys each was last between
    uint32_t unknown;
    Matrix4 *parts;
    uint32_t unknown_two;
    int32_t *placed_at, *turned_at;
};
void __thiscall followed_to(Followed *self, const Moves *moves, float time, int32_t from, int32_t to) {
    g_repeats_zzb++;
    for (int32_t i = from; i < to; i++) {
        PartKeys &keys = moves->parts[i];
        if (keys.places > 0) placed_by(keys, self->placed_at[keys.part] = tell<int32_t>(0xe02470, &keys, time, self->placed_at[keys.part]), time, self->parts);
        if (keys.turns > 0) turned_by(keys, self->turned_at[keys.part] = tell<int32_t>(0xe02530, &keys, time, self->turned_at[keys.part]), time, self->parts);
    }
}

// ---- 0x93cdf0: a turn made of angles ---------------------------------------------------------------------------------------------------------------------------
Turned *__thiscall turn_made(Turned *self, const Point *angles) {
    g_repeats_zzb++;
    for (auto &row : self->rows) row[3] = UNUSED;
    tell(0xbee460, self, angles);
    return self;
}

// ---- 0xc21df0: a part and all that hangs from it put where they are --------------------------------------------------------------------------------------------
struct Hung {
    float place[3];
    uint8_t unknown[0x50];
    Hung *first, *next;
    uint8_t unknown_two[0xc];
    Point angles;
    uint32_t unknown_three;
    Matrix4 stands;
};
static_assert(__builtin_offsetof(Hung, first) == 0x5c && __builtin_offsetof(Hung, angles) == 0x70 && __builtin_offsetof(Hung, stands) == 0x80);
void __thiscall hung_from(Hung *self, const Matrix4 *above) {
    g_repeats_zzb++;
    static constexpr Orders4 ORDERS = {{"120", "012", "210", "102"}, {"120", "012", "201", "120"}, {"120", "012", "201", "120"}, {"120", "012", "201", "120"}};
    Turned turned;
    tell(0xbee460, &turned, &self->angles);
    Matrix4 place;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) place.m[r][c] = kept(row_by(r < 3 ? turned.rows[r] : self->place, *above, c, ORDERS[r][c]) + (Exact)above->m[3][c] * (r < 3 ? 0.0f : 1.0f));
    self->stands = place;
    of(0xc1fc30, &self->stands);   // (kept the other way round)
    for (Hung *part = self->first; part; part = part->next) hung_from(part, &place);
}

// ---- 0x485fb0: the camera at the front of a car: far enough to have all of it in view, over what its front part leans to -------------------------------------------
struct Bone {
    TextBlock *name;
    uint8_t unknown[0xc];
    Matrix4 leans;
    int32_t parent;
    uint8_t unknown_two[0xc];
};
static_assert(sizeof(Bone) == 0x60);
Exact sine(Exact v) {
    __asm__ volatile("fsin" : "+t"(v));
    return v;
}
struct Length3 { Exact x, y, z; };
void made_one_long(Length3 &way) {   // (and one with no length made to look along z)
    const Exact length = root((way.z * way.z + way.y * way.y) + way.x * way.x);
    if (length == 0) {
        way.z = 1;
        return;
    }
    const Exact by = 1.0f / length;
    way.x *= by, way.y *= by, way.z *= by;
}
void __fastcall camera_to_front(uint8_t *self) {
    g_repeats_zzb++;
    enum : uint32_t { SHOWN = 0x224, SHOWN_TOO = 0x20c, SHOWN_ELSE = 0x1f4, IS_PLAIN = 0x1f0, TURN = 0x10c, SEES = 0x120, STANDS = 0x160, LOOKS = 0x1a0 };
    enum Kind : uint32_t { PLAIN = 0, WITH_BONES = 3, FLAT = 4 };
    void *const shape = field(self, SHOWN) ? field<void *>(self, SHOWN) : field(self, SHOWN_TOO) ? field<void *>(self, SHOWN_TOO) : field<void *>(self, SHOWN_ELSE);
    if (!shape) return;
    uint8_t *const its = *field<uint8_t **>(shape, 0x18);
    const uint32_t kind = field(its, 0);
    if (kind != PLAIN && kind != WITH_BONES && kind != FLAT) return;

    Matrix4 leans = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    if (kind == WITH_BONES && !self[IS_PLAIN]) {
        uint8_t *const bones = field<uint8_t *>(its, 0x14);
        int32_t at_bone;
        {
            const Text name(wide_text((const char *)0xf2e188));
            at_bone = tell<int32_t>(0xcc8ee0, bones, &name);
        }
        static constexpr Orders4 ORDERS = {{"1230", "0123", "0123", "0123"}, {"0123", "1023", "1023", "1023"}, {"0213", "2013", "2013", "2013"}, {"0312", "3012", "3012", "3012"}};
        while (at_bone >= 0) {
            const Bone &bone = field<const Bone *>(bones, 0x10)[at_bone];
            leans = multiplied(leans, bone.leans, ORDERS);
            at_bone = bone.parent;
        }
    }

    Point low, high;
    ((void(__fastcall *)(void *, Point *, Point *))0x864150)(shape, &low, &high);
    const Point middle = {kept(((Exact)high.x + low.x) * 0.5f), kept(((Exact)high.y + low.y) * 0.5f), kept((Exact)kept((Exact)high.z + low.z) * 0.5f)};
    constexpr float WIDE = 0.3926991f;
    const Exact dx = (Exact)low.x - middle.x, dy = (Exact)low.y - middle.y, dz = (Exact)low.z - middle.z;
    const Exact far_off = root((dx * dx + dz * dz) + dy * dy) / sine((Exact)WIDE * 0.5f);

    const float(&m)[4][4] = leans.m;
    const auto leant = [&](int c, float ahead) { return (Exact)kept((Exact)m[0][c] * 0.0f + m[1][c]) + kept((Exact)m[2][c] * ahead); };
    const Point up = {kept(leant(0, 0)), kept(leant(1, 0)), kept(leant(2, 0))};
    Length3 way = {leant(0, -2), leant(1, -2), leant(2, -2)};
    made_one_long(way);
    Point eye = {kept(way.x * far_off), kept(way.y * far_off), kept((Exact)kept(way.z) * far_off)};
    const float turn = field<float>(self, TURN);
    if (!(__builtin_fabsl(turn) < 1e-20f)) tell(0xbfb0b0, &eye, &up, turn);
    eye = {kept((Exact)eye.x + middle.x), kept((Exact)eye.y + middle.y), kept((Exact)eye.z + middle.z)};
    Length3 looks = {(Exact)middle.x - eye.x, (Exact)middle.y - eye.y, (Exact)middle.z - eye.z};
    made_one_long(looks);
    field<Point>(self, LOOKS) = {kept(looks.x), kept(looks.y), kept(looks.z)};
    tell(0x466470, self + SEES, 1.0f, 1000.0f, WIDE, 1.0f);
    ((void(__fastcall *)(void *, const Point *, const Point *, const Point *))0x466660)(self + STANDS, &eye, &middle, &up);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcc69a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZB::PosedAt", 0xcc69a0, first_0xcc69a0, (&posed_at), &g_repeats_zzb);
static const uint8_t first_0xcc6f00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZB::FollowedTo", 0xcc6f00, first_0xcc6f00, (&followed_to), &g_repeats_zzb);
static const uint8_t first_0x93cdf0[] = {0x56, 0x8b, 0xf1, 0xb8, 0xff, 0xff, 0x7f, 0x7f, 0x89, 0x46, 0x0c, 0x89, 0x46, 0x1c};
REWRITE("RepeatsZZB::TurnMade", 0x93cdf0, first_0x93cdf0, (&turn_made), &g_repeats_zzb);
static const uint8_t first_0xc21df0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x56, 0x8b, 0xf1, 0x8d, 0x46};
REWRITE("RepeatsZZB::HungFrom", 0xc21df0, first_0xc21df0, (&hung_from), &g_repeats_zzb);
static const uint8_t first_0x485fb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x99, 0xe5, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZB::CameraToFront", 0x485fb0, first_0x485fb0, (&camera_to_front), &g_repeats_zzb);
