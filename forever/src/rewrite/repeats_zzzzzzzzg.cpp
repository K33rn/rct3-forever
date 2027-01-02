// Flat shadows shown sheet by sheet, and a chain of bones given how it is turned (tested by tools/equiv/tests/repeats_zzzzzzzzg.inc).
#include "whereabouts.h"
#include "drawn_alike.h"
#include "card_buffers.h"

namespace {

volatile long g_repeats_zzzzzzzzg;

// ---- 0x8103e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shadow {
    enum Lies : uint32_t { ACROSS_Z, FLAT, ACROSS_X } lies;
    float at, left, top, right, bottom;   // (how high or how far; on the plane)
    float on_left, on_top, on_right, on_bottom;   // (on its sheet)
};
struct Lit {   // one with a second picture over it
    const Shadow *its;
    float left, top, right, bottom;
};
struct Sheet { uint32_t unknown00[4]; void *rooms; uint32_t unknown14; void *picture; };
static_assert(offsetof(Sheet, rooms) == 0x10 && offsetof(Sheet, picture) == 0x18);
struct OnSheet { float u, v; };
struct Vertex { Place is, faces; uint32_t colour; OnSheet on; };
struct LitVertex { Vertex its; OnSheet on_other; };
static_assert(sizeof(Vertex) == 0x24 && sizeof(LitVertex) == 0x2c);
struct Plane {   // where a place on it is, and which way it faces
    Shadow::Lies lies;
    float at;
    Place place(float across, float along) const {
        if (lies == Shadow::ACROSS_Z) return {across, along, at};
        return lies == Shadow::ACROSS_X ? Place{at, along, across} : Place{across, at, along};
    }
    Place faces() const { return lies == Shadow::ACROSS_Z ? Place{0, 0, -1} : lies == Shadow::ACROSS_X ? Place{1, 0, 0} : Place{0, 1, 0}; }
};
enum : uint32_t { POINTS_OF_ONE = 8, CORNERS_OF_ONE = 12 };
// seen from both sides, a little larger than it is
template <class F> void both_sides(const Shadow &its, F put) {
    constexpr float MORE = 0.25f;
    const float left = kept((Exact)its.left - MORE), top = kept((Exact)its.top - MORE), right = kept((Exact)its.right + MORE), bottom = kept((Exact)its.bottom + MORE);
    const Plane plane = {its.lies, its.at};
    const Place faces = plane.faces();
    for (uint32_t k = 0; k < POINTS_OF_ONE; k++) {
        const bool is_right = k & 1, is_top = k & 2, is_behind = k & 4;
        put(k, is_right, is_top, Vertex{plane.place(is_right ? right : left, is_top ? top : bottom), is_behind ? Place{-faces.x, -faces.y, -faces.z} : faces, 0xffffffff, {is_right ? its.on_right : its.on_left, is_top ? its.on_bottom : its.on_top}});
    }
}
// each put into the card's memory by PUTS, all shown as PAINTED makes them look
template <class V, class P, class L> void shown_together(void *device, int32_t many, uint32_t format, P puts, L look) {
    const uint32_t points = many * POINTS_OF_ONE, corners = many * CORNERS_OF_ONE;
    void *const vertices = card_vertices(points, format);
    V *const all = card_opened<V>(vertices, points);
    if (all) {
        for (int32_t i = 0; i < many; i++) puts(i, all + i * POINTS_OF_ONE);
        card_closed(vertices);
    }
    void *const numbers = card_numbers(corners);
    uint16_t *number = card_opened<uint16_t>(numbers, corners);
    const bool is_full = all && number;
    if (number) {
        static const uint8_t ORDER[CORNERS_OF_ONE] = {0, 1, 2, 2, 1, 3, 4, 6, 5, 5, 6, 7};
        for (int32_t i = 0; i < many; i++)
            for (const uint8_t corner : ORDER) *number++ = (uint16_t)(i * POINTS_OF_ONE + corner);
        card_closed(numbers);
    }
    if (is_full) {
        enum : uint32_t { PAINTED = 0xb0, DRAWS = 0x44, IN_ORDER = 0x40000000, GONE = 4 };
        uint32_t room[0x12];
        void *material;
        void *const paint = look(room, material);
        ask(device, PAINTED, material, paint);
        void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, IN_ORDER, 0, 0, 0, 0, 0, 0);
        ask(device, DRAWS, shape);
        if (!--in<uint16_t>(shape, 4)) ask(shape, GONE);
    }
    card_dropped(vertices);
    card_dropped(numbers);
}
void __thiscall shadows_shown(uint8_t *self) {
    g_repeats_zzzzzzzzg++;
    enum : uint32_t { SHEETS = 0x44, MANY_SHEETS = 0x4c, PLAIN_LOOK = 0x50, LIT_LOOK = 0x54, LIT_WITH = 0x58, VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, NEARER = 0x14002fc, SEEN_FROM = 0x14002c0 };
    enum : uint32_t { ONE_PICTURE = 0x1205, TWO_PICTURES = 0x2205, FARTHEST = 0x10eda54, PLAIN_ONES = 0x130ac88, LIT_ONES = 0x130ac98 };
    const Timed timed(0x130aca8);
    void *const device = at<void *>(SCREEN);
    at<float>(NEARER) = -0.00249999994f;   // (not to be lost in what they lie on)
    at<uint8_t>(IS_OLD) |= 1;
    of(0xcd75c0, &at(CAMERA));
    placed_as(device, OF_VIEW, &at(VIEW));
    of(0x9fcaf0, called<void *>(0x425920));
    for (int32_t k = 0; k < in<int32_t>(self, MANY_SHEETS); k++) {
        const Sheet &sheet = *in<const Sheet *const *>(self, SHEETS)[k];
        if (!sheet.rooms) continue;
        int32_t many_plain = 0, many_lit = 0;
        tell(0x8100e0, sheet.rooms, (uint32_t)SEEN_FROM, kept(((Exact)at<float>(FARTHEST) - 4.0f) * 0.970000029f), &many_plain, &many_lit);
        const char usual = 0, *const u = &usual;
        if (many_plain > 0)
            shown_together<Vertex>(device, many_plain, ONE_PICTURE, [](int32_t i, Vertex *to) {
                both_sides(*at<const Shadow *const *>(PLAIN_ONES)[i], [to](uint32_t k, bool, bool, const Vertex &its) { to[k] = its; });
            }, [&](void *room, void *&material) {
                material = in<void *>(self, PLAIN_LOOK);
                const uint32_t picture = of(0xbfc470, sheet.picture);
                return tell<void *>(0x431070, room, &picture, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
            });
        if (many_lit > 0)
            shown_together<LitVertex>(device, many_lit, TWO_PICTURES, [](int32_t i, LitVertex *to) {
                const Lit &lit = at<const Lit *>(LIT_ONES)[i];
                both_sides(*lit.its, [&](uint32_t k, bool is_right, bool is_top, const Vertex &its) { to[k] = {its, {is_right ? lit.right : lit.left, is_top ? lit.top : lit.bottom}}; });
            }, [&](void *room, void *&material) {
                material = in<void *>(self, LIT_LOOK);
                const uint32_t with = in(self, LIT_WITH), picture = of(0xbfc470, sheet.picture);
                return tell<void *>(0x447610, room, &picture, &with, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
            });
    }
    view_as_before(1);
}

// ---- 0xc250e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Rows { float its[3][4]; };
struct Bone {
    uint8_t unknown000[0x5c];
    const Bone *first_under, *beside;   // those held by it, and the next that the same one holds
    uint8_t unknown064[0x5c];
    Rows own;   // how it is turned in the whole body
    uint8_t unknown0f0[0x10];
    uint8_t turns[1];
};
static_assert(offsetof(Bone, first_under) == 0x5c && offsetof(Bone, own) == 0xc0 && offsetof(Bone, turns) == 0x100);
struct Joint {
    const Bone *bone, *over;
    uint8_t unknown08[8];
    Rows own;
    uint8_t unknown40[0x10];
    Rows world;
    uint8_t unknown80[0x30];
};
static_assert(sizeof(Joint) == 0xb0 && offsetof(Joint, world) == 0x50);
// (SHARE: a float, handed on as it came)
struct Chain { uint32_t unknown0; int32_t many; uint32_t unknown8[2], is_rest_kept; };
// one turning as seen from another
template <int... ORDERS> Rows seen_from(const Rows &its, const Rows &from) {
    Rows to;
    uint32_t n = 0;
    const auto put = [&]<int ORDER>() {
        const float (&a)[4] = its.its[n / 3], (&b)[4] = from.its[n % 3];
        to.its[n / 3][n % 3] = kept(summed<ORDER>((Exact)a[0] * b[0], (Exact)a[1] * b[1], (Exact)a[2] * b[2]));
        n++;
    };
    (put.template operator()<ORDERS>(), ...);
    return to;
}
struct About {   // what to turn about: as long as the angle
    Place axis = {0, 0, 0};
    float angle = 0;
    bool is_there = false;
    explicit About(const Place *by) {
        if (!by) return;
        const Exact x = by->x, y = by->y, z = by->z;
        angle = kept(root((x * x + y * y) + z * z));
        if (angle < 9.99999968e-21f) return;
        is_there = true;
        axis = *by;
        const Exact length = root((z * z + y * y) + x * x);
        if (length == 0) axis.z = 1;
        else {
            const Exact back = 1.0f / length;
            axis = {kept(x * back), kept(y * back), kept(z * back)};
        }
    }
    void turn(Rows &its) const {
        Exact sine = angle, cosine = angle;
        __asm__("fsin" : "+t"(sine));
        __asm__("fcos" : "+t"(cosine));
        for (float (&row)[4] : its.its) tell(0xbfb1c0, row, &axis, kept(sine), kept(cosine));
    }
};
void __stdcall chain_given_out(const Joint *joints, const Chain *chain, const Place *by, uint32_t when, uint32_t share) {   // to its bones, and to those that its last one holds so that they stay as they were, or turn BY
    g_repeats_zzzzzzzzg++;
    const About about(by);
    const auto given = [&](const Bone *bone, const Rows &turned) {
        float room[4];
        const void *const its = tell<const void *>(0xbee5b0, (void *)&turned, room);
        tell(0xc21520, (void *)bone->turns, its, when, share);
    };
    {
        const Rows first = seen_from<210, 21, 21, 21, 21, 21, 21, 21, 21>(joints[0].world, joints[0].over->own);
        float turn[4];
        tell(0xbee5b0, (void *)&first, turn);   // (its answer isn't looked at)
        tell(0xc21520, (void *)joints[0].bone->turns, turn, when, share);
    }
    for (int32_t i = 1; i < chain->many; i++) given(joints[i].bone, joints[i].own);
    if (!chain->is_rest_kept) return;
    const Joint &last = joints[chain->many - 1];
    for (const Bone *bone = last.bone->first_under; bone; bone = bone->beside) {
        Rows its = bone->own;
        if (about.is_there) about.turn(its);
        given(bone, seen_from<102, 21, 21, 102, 210, 210, 120, 120, 120>(its, last.world));
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8103e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x01, 0x00, 0x00, 0xf6, 0x05};
REWRITE("RepeatsZZZZZZZZG::ShadowsShown", 0x8103e0, first_0x8103e0, (&shadows_shown), &g_repeats_zzzzzzzzg);
static const uint8_t first_0xc250e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x8b, 0x4d};
REWRITE("RepeatsZZZZZZZZG::ChainGiven", 0xc250e0, first_0xc250e0, (&chain_given_out), &g_repeats_zzzzzzzzg);
