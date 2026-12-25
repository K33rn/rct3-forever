// Matrices put together: a skeleton's bone in its parent's place, and the numbers a vertex shader asks for.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zs;

struct Point {
    float x, y, z;
    float operator[](int i) const { return (&x)[i]; }
};
struct Point4 {
    float x, y, z, w;
    const float &operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return (&x)[i]; }
};
struct Matrix {
    Point4 rows[4];
};

// the sum of four products, a row by a column, added in the order the digits give
Exact product(const char *order, const Point4 &row, const float *column, int step = 4) {
    const auto part = [&](char k) { return (Exact)row[k - '0'] * column[(k - '0') * step]; };
    return ((part(order[0]) + part(order[1])) + part(order[2])) + part(order[3]);
}

// ---- bones ------------------------------------------------------------------------------------------------------------------------------------
struct Bone {
    uint32_t unknown[4];
    Matrix place;
    int32_t parent;
    uint32_t flags;
    uint32_t more[2];
};
static_assert(sizeof(Bone) == 0x60);
enum : uint32_t { BONE_PLACED = 0x2000 };
struct Key {
    float when;
    Point its;
};
struct Track {      // how one bone moves
    int32_t bone, places;
    Key *place;
    int32_t turns;
    Key *turn;
};
struct Motion {
    uint32_t unknown;
    int32_t count;
    uint32_t unknown_8;
    Track *tracks;
};
struct Skeleton {
    uint32_t unknown;
    int32_t motions;
    Motion **motion;
    uint32_t unknown_c;
    Bone *bones;
};

// 0xcc76c0: a bone, and what moves it, put where its parent is, so that the parent can be left out. (0xcc5a90: is it a bone to keep?)
void __thiscall bone_placed(Skeleton *skeleton, int32_t which) {
    g_repeats_zs++;
    Bone *const bone = &skeleton->bones[which];
    if (bone->flags & BONE_PLACED) return;
    bone->flags |= BONE_PLACED;
    if (bone->parent <= 0) return;
    Bone *const parent = &skeleton->bones[bone->parent];
    tell(0xcc76c0, skeleton, bone->parent);
    const bool is_moved = tell<uint8_t>(0xcc5a90, bone) != 0;
    if (tell<uint8_t>(0xcc5a90, parent)) return;

    static const char *const MOVED[4][4] = {{"3201", "3201", "3201", "3201"}, {"2301", "2031", "0321", "0321"}, {"2301", "2031", "0321", "0321"}, {"2301", "2031", "0321", "0321"}};
    static const char *const STILL[4][4] = {{"3201", "3201", "3201", "3201"}, {"1032", "1320", "1320", "1320"}, {"1032", "1320", "1320", "1320"}, {"1032", "1320", "1320", "1320"}};
    const Matrix by = parent->place, own = bone->place;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) bone->place.rows[r][c] = kept(product((is_moved ? MOVED : STILL)[r][c], own.rows[r], &by.rows[0][c]));

    for (int32_t m = 0; is_moved && m < skeleton->motions; m++) {
        for (int32_t t = 0; t < skeleton->motion[m]->count; t++) {
            const Track &track = skeleton->motion[m]->tracks[t];
            if (track.bone != which) continue;
            for (int32_t i = 0; i < track.places; i++) {
                Point &at = track.place[i].its;
                const Point it = at;
                const auto rounded = [&](int c) { return kept((Exact)kept((Exact)kept((Exact)it.x * by.rows[0][c] + kept((Exact)it.y * by.rows[1][c])) + kept((Exact)it.z * by.rows[2][c])) + by.rows[3][c]); };
                at = {rounded(0), rounded(1), kept((((Exact)kept((Exact)it.x * by.rows[0].z) + (Exact)it.y * by.rows[1].z) + kept((Exact)it.z * by.rows[2].z)) + by.rows[3].z)};
            }
            for (int32_t i = 0; i < track.turns; i++) {
                constexpr float UNUSED = 3.4028234663852886e38f;
                const Point angles = track.turn[i].its;
                Point4 turn[3];
                for (Point4 &row : turn) row.w = UNUSED;
                tell(0xbee460, turn, &angles);
                for (int r = 0; r < 3; r++) {
                    const Point4 row = turn[r];
                    const auto by_column = [&](int c, auto sum) { return kept(sum((Exact)row.x * by.rows[0][c], (Exact)row.y * by.rows[1][c], (Exact)row.z * by.rows[2][c])); };
                    turn[r].x = by_column(0, r == 0 ? summed<210> : summed<201>);
                    turn[r].y = by_column(1, summed<210>);
                    turn[r].z = by_column(2, summed<102>);
                }
                Point its;
                track.turn[i].its = *tell<const Point *>(0xbee5b0, turn, &its);
            }
        }
    }
    bone->parent = parent->parent;
}

// ---- a shader's numbers ------------------------------------------------------------------------------------------------------------------------
struct Light {
    uint32_t kind;      // 1: at a place, or else from a side
    uint32_t unknown;
    Point4 colours[3];
    uint32_t unknown_38[2];
    Point place;
    uint32_t unknown_4c;
    Point way;
    uint32_t unknown_5c;
    float range, unknown_64, fades[3];
};
static_assert(__builtin_offsetof(Light, place) == 0x40 && __builtin_offsetof(Light, way) == 0x50 && __builtin_offsetof(Light, range) == 0x60 && __builtin_offsetof(Light, fades) == 0x68);
struct Views {
    uint32_t unknown[4];
    Matrix model, view, whole, bones[1];
};
struct Wish {
    uint16_t kind, which, first, count;
};
struct Shader {
    uint32_t unknown[4];
    uint32_t count;
    const Wish *wishes;
    struct {
        uint16_t first, end;
    } copied;
};
static_assert(__builtin_offsetof(Shader, copied) == 0x18);
enum WishKind : uint16_t {
    LIGHT_PLACE, LIGHT_COLOUR_THIRD, LIGHT_COLOUR_FIRST, LIGHT_COLOUR_SECOND, LIGHT_FADES, FIRST_COLOUR, SECOND_COLOUR, THIRD_COLOUR, SHINE, TINT, FOG, FOG_PLANE, WHOLE_VIEW,
    TEXTURE_MOVED, TEXTURE_MOVED_LAST = TEXTURE_MOVED + 3, MODEL_VIEW, BONE_VIEW,
};

Point4 colour_of(uint32_t colour) {
    const auto part = [&](int shift) { return kept((Exact)(int32_t)(colour >> shift & 0xff) * *(const float *)0xf270f0); };
    return {part(16), part(8), part(0), part(24)};
}

// 0xc91780: what has changed of the numbers a shader wants, worked out, put in their places and sent to the card in one piece.
void __thiscall shader_told(uint8_t *device, uint8_t is_all) {
    g_repeats_zs++;
    const uint32_t views_changed = field(device, 0x1cb0), lights_changed = field(device, 0x1cb4), looks_changed = field(device, 0x1cb8), textures_changed = field(device, 0x1cbc),
                   fog_changed = field(device, 0x1cc0), tint_changed = field(device, 0x1cac) & 3;
    if (!is_all && !views_changed && !lights_changed && !tint_changed && !field<uint8_t>(device, 0x4e8) && !(looks_changed & 8) && !(textures_changed & 1) && !fog_changed) return;
    const Views &views = *field<const Views *>(device, 0x2138);
    static const char *const SEEN[4][3] = {{"0213", "3102", "2310"}, {"0231", "1320", "1320"}, {"0231", "1320", "1320"}, {"2031", "2130", "1302"}};
    float seen[4][4];
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 3; c++) seen[r][c] = kept(product(SEEN[r][c], views.model.rows[r], &views.view.rows[0][c]));

    const Shader *const shader = field<const Shader *>(device, 0x1cc8);
    uint32_t first = ~0u, end = 0;
    const auto is_sent = [&](uint32_t from, uint32_t to) {
        if (from < first) first = from;
        if (to > end) end = to;
    };
    for (uint32_t i = 0; i < shader->count; i++) {
        const Wish wish = shader->wishes[i];
        Point4 *const to = &field<Point4 *>(device, 0x2198)[wish.first];
        uint8_t *const looks = field<uint8_t *>(device, 0x2140);
        const auto light = [&]() -> const Light & { return *field<const Light *>(device, 0x2100 + wish.which * 4); };
        // as many columns, or rows, as there is room for, and never none
        const auto put = [&](int most, auto its) {
            for (int n = 0; n < most && (n == 0 || n < wish.count); n++) to[n] = its(n);
        };
        switch (wish.kind) {
        case LIGHT_PLACE: {
            const bool is_placed = light().kind == 1;
            const Point at = is_placed ? light().place : light().way;
            const Point4 row = {at.x, at.y, at.z, is_placed ? 1.0f : 0.0f};
            for (int c = 0; c < 4; c++) (*to)[c] = kept(product(is_placed || c == 0 ? "2103" : "0213", row, &views.view.rows[0][c]));
            break;
        }
        case LIGHT_COLOUR_FIRST:
        case LIGHT_COLOUR_SECOND:
        case LIGHT_COLOUR_THIRD:
            if (!is_all && !lights_changed) continue;
            *to = light().colours[wish.kind == LIGHT_COLOUR_THIRD ? 2 : wish.kind - LIGHT_COLOUR_FIRST];
            break;
        case LIGHT_FADES:
            if (!is_all && !lights_changed) continue;
            *to = {light().fades[0], light().fades[1], light().fades[2], kept((Exact)light().range * light().range)};
            break;
        case FIRST_COLOUR:
        case SECOND_COLOUR:
        case THIRD_COLOUR:
            if (!is_all && !looks_changed) continue;
            *to = colour_of(field(looks, 0x14 + (wish.kind - FIRST_COLOUR) * 4));
            break;
        case SHINE: {
            if (!is_all && !looks_changed) continue;
            Point4 its = colour_of(field(looks, 0x20));
            its.w = field<float>(looks, 0x24);
            *to = its;
            break;
        }
        case TINT: {
            if (!is_all && !looks_changed && !tint_changed) continue;
            uint8_t *const tint = field<uint8_t *>(device, 0x2134);
            Point4 its = {1, 1, 1, 1};
            if (field<uint8_t>(looks, 0x11)) its = colour_of(field(tint, 0));
            its.w = field<float>(tint, 8);
            *to = its;
            break;
        }
        case FOG: {
            if (!is_all && !fog_changed) continue;
            constexpr float NEARLY_ONE = 0.99607843160629272f;
            const float each = kept(1.0f / (Exact)*(const float *)0x10f3440);
            if (field(device, 0x6b0) == 5) *to = {field<float>(device, 0x6dc), field<float>(device, 0x6d8), each, NEARLY_ONE};
            else {
                const Exact by = 1.0f / ((Exact)field<float>(device, 0x6c0) - field<float>(device, 0x6bc));
                *to = {kept(by * field<float>(device, 0x6c0)), -kept(by), each, NEARLY_ONE};
            }
            break;
        }
        case FOG_PLANE: {
            if (!is_all && !fog_changed) continue;
            Matrix back = views.view;
            tell(0xc1fc30, &back);
            const Point4 &plane = field<Point4>(device, 0x6e0);
            for (int r = 0; r < 4; r++) (*to)[r] = kept(product(r == 0 ? "3021" : "3210", back.rows[r], &plane.x, 1));
            break;
        }
        case WHOLE_VIEW:
            if (!is_all && !(views_changed & 4)) continue;
            put(4, [&](int c) { return Point4{views.whole.rows[0][c], views.whole.rows[1][c], views.whole.rows[2][c], views.whole.rows[3][c]}; });
            break;
        case TEXTURE_MOVED ... TEXTURE_MOVED_LAST:
            if (!is_all && !(textures_changed & 1)) continue;
            put(3, [&](int r) { return field<const Point4 *>(device, 0x2144)[(wish.kind - TEXTURE_MOVED) * 3 + r]; });
            break;
        case MODEL_VIEW:
            if (!is_all && !(views_changed & 3)) continue;
            put(3, [&](int c) { return Point4{seen[0][c], seen[1][c], seen[2][c], seen[3][c]}; });
            break;
        case BONE_VIEW: {
            if (!is_all && !(views_changed & 0xb)) continue;
            const Matrix &bone = views.bones[wish.which];
            static const char *const BY_BONE[4][3] = {{"3201", "3210", "3210"}, {"0321", "3201", "3201"}, {"0132", "0132", "0132"}, {"0132", "0132", "0132"}};
            put(3, [&](int c) {
                Point4 its;
                for (int r = 0; r < 4; r++) its[r] = kept(product(BY_BONE[r][c], bone.rows[r], &seen[0][c]));
                return its;
            });
            break;
        }
        default: continue;
        }
        is_sent(wish.first, wish.first + wish.count);
    }
    Point4 *const all = field<Point4 *>(device, 0x2198);
    void *const declared = field<void *>(field<uint8_t *>(device, 0x2140), 0x30);
    if (declared && field<uint8_t>(device, 0x4e8)) {
        tell(0xbddc00, declared, field(device, 0x44c), &shader->copied, field(device, 0x4ec), all);
        is_sent(shader->copied.first, shader->copied.end);
    }
    if (first < end) {
        void *const card = field<void *>(device, 0x24c);
        (*(void(__stdcall ***)(void *, uint32_t, const Point4 *, uint32_t))card)[0x178 / 4](card, first, &all[first], end - first);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcc76c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZS::BonePlaced", 0xcc76c0, first_0xcc76c0, (&bone_placed), &g_repeats_zs);
static const uint8_t first_0xc91780[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x01, 0x00, 0x00, 0x8a, 0x45};
REWRITE("RepeatsZS::ShaderTold", 0xc91780, first_0xc91780, (&shader_told), &g_repeats_zs);
