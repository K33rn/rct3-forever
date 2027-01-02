// One who falls: how they lie as their body swings, and what they fall into; and a pebble of glass, rough all over (tested by tools/equiv/tests/repeats_zzzzzzzzq.inc).
#include "how_one_lies.h"
#include "land_levels.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzq;

// ---- 0x7d68e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Fallen : Dropped {
    enum : uint32_t { SINCE = 0xbc, SPEED = 0x118, NEXT = 0x194, STAYS = 0x1a4, WITH = 0x1bc, WITH_HANDLE = 0x1c0, IS_IN_WATER = 0x224, BODY = 0x3dc, FELL_FROM = 0x3f4 };
    enum Next : uint32_t { AS_BEFORE = 0, HELD = 1, CARRIED = 2, LET_GO = 3, STANDS_UP = 4, LOOKS_ROUND = 5, STANDS_UP_TOO = 6, GETS_UP = 7, LOOKS_ROUND_TOO = 8, SWIMS = 9, CLIMBS_OUT = 0xa };
    enum Does : int32_t { LANDS = 0x23, LIES_DOWN = 0x111, LIES = 0x112, LOOKS = 0x113, IS_OUT = 0x119, IS_WET = 0x11f, SINKS = 0x120, SWINGS_ONCE = 0x132, SWINGS = 0x133, SWINGS_ONCE_TOO = 0x13c };
    enum Turns_to : uint32_t { WALKS = 0, DROWNS = 3, WAITS = 0x100, LOST = 0x103 };

    template <class T = uint32_t> T &its(uint32_t at) { return field<T>(this, at); }
    Place &at() { return its<Place>(0x80); }
    void *with() { return field<void *>(its<void *>(WITH_HANDLE), 0xc); }
    void turns_to(Turns_to what) { tell(0x7cd220, this, (uint32_t)what, 0u); }
    void goes_on() { tell(0x7d3fb0, this, 0u); }
    void begins(Does what) {
        if (doing != what) its<float>(SINCE) = 0;
        doing = what;
    }
    bool is_over() { return its<float>(SINCE) > ::at<const float[]>(0xfc35d8)[doing]; }

    bool has_begun(float time);
    void swum(float time);
    void climbed_out(bool is_moved);
    bool looked_after(uint32_t asked);
    void swings(uint8_t *body, bool is_out, bool is_stopped);
    void lies_anew(int32_t doing, const Matrix4 &body_at, Orders4 &orders) { stands = multiplied(lies_when(this, doing), body_at, orders); }
    void stood_up();
    void fell_in(void *piece, float fast, float fell);
    void sounded(const Place &spot, float fell);
    void left_lying(const Matrix4 &body_at);
    void fell_on_land();
    void now(float time);
};
void *piece_at(const Place &place) { return tell<void *>(0xa9f170, ::at<void *>(0x13cdfe4), &place); }
Exact height_of(void *piece) { return (Exact)field<int32_t>(piece, 0x134); }
struct Spot { Exact x, y, z; };
Spot foot_of(const Dropped &who, uint32_t which) {
    Point foot;
    const Point p = *((const Point *(__fastcall *)(Point *, uint32_t, uint32_t, uint32_t))0xa87e00)(&foot, which, who.who, who.is_small);
    const auto &m = who.stands.m;
    const auto along = [&](int c) { return (((Exact)p.y * m[1][c] + (Exact)p.x * m[0][c]) + (Exact)p.z * m[2][c]) + m[3][c]; };
    return {(((Exact)p.y * m[1][0] + (Exact)p.z * m[2][0]) + (Exact)p.x * m[0][0]) + m[3][0], along(1), along(2)};
}

void Fallen::swum(float time) {
    void *const other = with();
    void *const piece = other ? of<void *>(0x7c1e00, other) : nullptr;
    if (!piece) return;
    const Place there = {at().x, kept(height_of(piece)), at().z};
    tell(0x7c2970, this, &there, kept((Exact)time * its<float>(SPEED)), 0.0f);
}
void Fallen::climbed_out(bool is_moved) {
    if (!is_over()) return;
    if (is_moved) {
        enum : uint32_t { AT_THE_EDGE = 2 };
        const Spot spot = foot_of(*this, AT_THE_EDGE);
        at() = {kept(spot.x), kept(spot.y), kept(spot.z)};
    }
    doing = IS_OUT, its<float>(SINCE) = 0;
    turns_to(LOST);
}
// what one does meanwhile; whether that is all there is to it
bool Fallen::has_begun(float time) {
    switch (its(NEXT)) {
    case STANDS_UP: case STANDS_UP_TOO:
        begins(LIES_DOWN);
        if (!(its<float>(SINCE) < 0.166666672f)) its(NEXT) = its(NEXT) == STANDS_UP ? AS_BEFORE : GETS_UP;
        break;
    case LOOKS_ROUND: case LOOKS_ROUND_TOO:
        begins(LOOKS);
        if (!(its<float>(SINCE) < 2.66666675f)) turns_to(WAITS), its<float>(STAYS) = kept(luck() * 16.0f);
        goes_on();
        return true;
    case HELD: doing = IS_WET; break;
    case CARRIED:
        if (doing != SWINGS_ONCE && doing != SWINGS_ONCE_TOO) doing = SWINGS;
        else if (is_over()) doing = SWINGS, its<float>(SINCE) = 0;
        break;
    case AS_BEFORE: case LET_GO: case GETS_UP: doing = LIES; break;
    case SWIMS: case CLIMBS_OUT: {
        const bool is_moved = its(NEXT) == SWIMS;
        swum(time), climbed_out(is_moved);
        return true;
    }
    default: break;
    }
    return false;
}
// whoever held them is told, and they are less happy for it
bool Fallen::looked_after(uint32_t asked) {
    enum : uint32_t { HOLDER = 0x436350, GUEST = 0x4712b0, PLEASED = 0x759690 };
    if (its(NEXT) == CARRIED) {
        if (void *const ride = of<void *>(0x448200, with())) tell(asked, ride, this);
    } else if (its(NEXT) == HELD && called<void *>(HOLDER))
        if (void *const held = of<void *>(0x7a66b0, called<void *>(HOLDER))) of(0x7a9340, held);
    if (void *const guest = of<void *>(GUEST, this)) tell(PLEASED, guest, -0.5f, -0.150000006f);
    tell(0x7cc220, this, 1u, 1u);
    return true;
}
enum : uint32_t { BODY_IS = 0x44, IS_READY = 1, IS_IN = 4, IS_OFF = 8, IS_LOOSE = 0x800, BODY_LEFT = 0x40 };
void Fallen::swings(uint8_t *body, bool is_in, bool is_off) {
    bool is_loose = true;
    switch (its(NEXT)) {
    case AS_BEFORE: case STANDS_UP: case LOOKS_ROUND: is_loose = tell<Exact>(0xa6f0a0, body, 20.0f) < 0.75f; break;
    case HELD: case CARRIED:
        if (!is_in && !is_off && field(body, BODY_IS) & IS_READY) looked_after(0x5b5b00), its(NEXT) = LET_GO;
        break;
    default: break;
    }
    uint32_t &flags = field(its<void *>(BODY), BODY_IS);
    if (is_loose) flags |= IS_LOOSE;
    else flags &= ~IS_LOOSE;
}
void Fallen::stood_up() {   // upright, turned the way they were
    const float (&ahead)[4] = stands.m[2];
    const Place way = {ahead[0], ahead[1], ahead[2]};
    Matrix4 turned;
    tell(0xbed6e0, &turned, 0x10f2ea0u, &way);
    for (int r = 0; r < 3; r++) memcpy(stands.m[r], turned.m[r], 12), stands.m[r][3] = 0;
    stands.m[3][3] = 1;
}
void Fallen::sounded(const Place &spot, float fell) {
    const Exact loud = (Exact)fell * 0.200000003f;
    tell(0x9d6110, ::at<void *>(0x13417d0), &spot, loud < 1 ? 1.0f : loud < 3 ? kept(loud) : 3.0f);
    tell(0x7cbfd0, this, 1.0f);
}
void Fallen::fell_in(void *piece, float fast, float fell) {
    enum : uint32_t { IN_WATER = 3, WAVES = 0x154 };
    const Spot foot = foot_of(*this, IN_WATER);
    const Place spot = {kept(foot.x), kept(height_of(piece)), kept(foot.z)};
    tell(0x9024b0, field<void *>(called<void *>(0x436770), WAVES), field(piece, 0x134), spot.x, spot.z, 0.600000024f, kept((Exact)fast * 0.100000001f), 0u);
    sounded(spot, fell);
}
constexpr Orders4 AS_THEY_WERE = {{"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}};
constexpr Orders4 AS_THEY_ARE = {{"1203", "1203", "1203", "1203"}, {"0312", "3120", "3120", "3120"}, {"0312", "3120", "3120", "3120"}, {"0312", "3120", "3120", "3120"}};
constexpr Orders4 ON_THEIR_FACE = {{"0312", "0312", "0312", "0312"}, {"1203", "0123", "0123", "0123"}, {"1203", "0123", "0123", "0123"}, {"1203", "0123", "0123", "0123"}};
void Fallen::left_lying(const Matrix4 &body_at) {
    lies_anew(LIES, body_at, ON_THEIR_FACE);
    tell(0x7c6e70, this, &stands, &stands, 1.0f);
    const float *const up = stands.m[1];
    if (!(((Exact)up[2] + up[0]) * 0.0f + up[1] < 0.9)) {   // (they lie flat)
        its(NEXT) = its(NEXT) == AS_BEFORE ? LOOKS_ROUND : LOOKS_ROUND_TOO;
        return;
    }
    doing = LANDS;
    lies_anew(LANDS, body_at, AS_THEY_ARE);
    goes_on();
    turns_to(WAITS);
    its<float>(STAYS) = kept(luck() * 5.0f);
}
void Fallen::fell_on_land() {   // or into the water on it
    looked_after(0x5b5b60);
    const Place &spot = at();
    const float bottom = kept(height_at<true>(*land_heights(), spot.x, spot.z));
    float top;
    if (!tell<uint8_t>(0x93e7d0, called<void *>(0x436770), spot.x, spot.z, &top, 0u)) return;
    const float deep = kept((Exact)top - bottom);
    if (((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0x7b05e0)(who, is_small, 0) < deep) return turns_to(DROWNS);
    Matrix4 turned = stands;
    tell(0xbedac0, &turned, turned.m[2], turned.m[1]);
    const Place up = {0, 1, 0};
    tell(0x548a70, &turned, &up, turned.m[2]);
    for (int r = 0; r < 3; r++) memcpy(stands.m[r], turned.m[r], 12), stands.m[r][3] = 0;
    stands.m[3][3] = 1;
    of(0x7c2f90, this);
    its(STAYS) = 0;
    turns_to(WALKS);
}
void Fallen::now(float time) {
    if (has_begun(time)) return;
    uint8_t *const body = its<uint8_t *>(BODY);
    if (!body) return turns_to(WALKS), goes_on();
    Matrix4 body_at;
    tell(0xa6d7b0, body, &body_at);
    lies_anew(doing, body_at, AS_THEY_WERE);

    const uint32_t flags = field(its<void *>(BODY), BODY_IS);
    const bool is_in = flags & IS_IN, is_off = flags & IS_OFF;
    swings(its<uint8_t *>(BODY), is_in, is_off);
    const float left = field<float>(its<void *>(BODY), BODY_LEFT);
    if (!(left > 0.25f) && !is_in && !is_off) {
        if (left > 0 && (its(NEXT) == AS_BEFORE || its(NEXT) == GETS_UP)) tell(0x7c6e70, this, &stands, &stands, kept((Exact)left * 4.0f));
        return;
    }

    // the body is done with
    Place moves;
    tell(0xa6ed40, its<void *>(BODY), &moves);
    const float fast = kept(root(squared<210>((Exact)moves.x, (Exact)moves.y, (Exact)moves.z)));
    of(0xa7a100, its<void *>(BODY));
    if (void *const old = its<void *>(BODY)) of(0xa79ee0, old), ((void(__cdecl *)(void *))0xbce000)(old);
    its(BODY) = 0;
    const Place spot = at();
    if (!piece_at(spot) && !is_off) return is_in ? fell_on_land() : left_lying(body_at);
    if (!is_in) {
        doing = LANDS;
        lies_anew(LANDS, body_at, AS_THEY_ARE);
        return turns_to(LOST);
    }
    const float fell = kept((Exact)its<float>(FELL_FROM) - at().y);
    if (its(NEXT) == HELD) {
        doing = SINKS, its<float>(SINCE) = 0, its(NEXT) = SWIMS;
        stood_up();
        void *const piece = piece_at(at());
        refers_to(&its(WITH), piece);
        if (piece) fell_in(piece, fast, fell);
        return;
    }
    stood_up();
    if (void *const piece = piece_at(at())) {
        its<uint8_t>(IS_IN_WATER) = 1;
        const Place surface = {at().x, kept(height_of(piece)), at().z};
        moves.y = moves.y <= -5.0f ? -5.0f : moves.y;
        tell(0x7c3ff0, this, &moves, field(piece, 0x134));
        sounded(surface, fell);
    }
    turns_to(LOST);
}
void __fastcall fallen_now(Fallen *self, uint32_t, float time) {
    g_repeats_zzzzzzzzq++;
    self->now(time);
}

// ---- 0x962c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Dot { float x, y, z, unknown; };
struct Pebble {   // what light is sent through (0x9619f0)
    int32_t dot_count;
    Dot *dots, *facing;
    int32_t (*faces)[3];
    int32_t face_count;
    uint8_t is_known, is_sorted, unknown[2];
    uint32_t unknown_two[5];
    float unused;
    uint32_t unknown_three[3];
    float unused_too;
    uint32_t unknown_four[3];
    float unused_three;
    void *sides;
    uint32_t unknown_five[3];
    void *boxes, *order;
    uint32_t unknown_six[2];
};
static_assert(__builtin_offsetof(Pebble, unused) == 0x2c && __builtin_offsetof(Pebble, unused_three) == 0x4c && __builtin_offsetof(Pebble, sides) == 0x50 && __builtin_offsetof(Pebble, order) == 0x64);
struct Edge { int32_t from, to, middle, rest; };   // (the rest: the edge from its middle on, once it is cut in two)
struct Facet { int32_t dots[3], edges[3]; };
const float NOT_USED = 3.40282347e+38f;
template <class T> T *many(int32_t count) { return (T *)((void *(__cdecl *)(uint32_t))0xbcdfd0)(count * sizeof(T)); }
void given_back(void *room) { ((void(__cdecl *)(void *))0xbce010)(room); }
Dot *dots_for(int32_t count) {
    Dot *const made = many<Dot>(count);
    if (made)
        for (int32_t i = 0; i < count; i++) made[i].unknown = NOT_USED;
    return made;
}
void made_one_long(Dot &dot) {
    const Exact length = root(squared<12>((Exact)dot.x, (Exact)dot.y, (Exact)dot.z));
    if (length == 0) {
        dot.z = 1;
        return;
    }
    const Exact by = 1.0f / length;
    dot.x = kept(by * dot.x), dot.y = kept(by * dot.y), dot.z = kept(by * dot.z);
}
struct Ball {   // two pyramids on one square, and each face cut in four as often as is wanted
    Dot *dots;
    float *rises;   // how far each dot is off the ball
    Facet *facets;
    Edge *edges;
    int32_t dot_count = 6, facet_count = 8, edge_count = 12;

    void begun() {
        static constexpr int8_t AT[6][3] = {{-1, -1, 0}, {-1, 1, 0}, {1, 1, 0}, {1, -1, 0}, {0, 0, -1}, {0, 0, 1}};
        for (int32_t i = 0; i < 6; i++) dots[i].x = AT[i][0], dots[i].y = AT[i][1], dots[i].z = AT[i][2];
        for (int32_t i = 0; i < 4; i++) {
            const int32_t next = (i + 1) % 4;
            facets[i] = {{i, next, 4}, {8 + i, next, i}};
            facets[4 + i] = {{next, i, 5}, {8 + i, 4 + i, 4 + next}};
            edges[i].from = i, edges[i].to = 4;
            edges[4 + i].from = i, edges[4 + i].to = 5;
            edges[8 + i].from = i, edges[8 + i].to = next;
        }
        for (int32_t i = 0; i < 6; i++) made_one_long(dots[i]), rises[i] = 0;
    }
    int32_t edge_at(int32_t which, int32_t dot) const { return edges[which].from == dot ? which : edges[which].rest; }   // the half of it that ends there
    void cut(float rough) {
        int32_t next = edge_count;
        for (int32_t i = 0; i < edge_count; i++) {
            Edge &edge = edges[i];
            const int32_t middle = dot_count + i;
            const Dot &one = dots[edge.from], &other = dots[edge.to];
            Dot &to = dots[middle];
            to.x = kept((Exact)one.x + other.x), to.y = kept((Exact)one.y + other.y), to.z = kept((Exact)one.z + other.z);
            made_one_long(to);
            rises[middle] = kept(((Exact)rises[edge.from] + rises[edge.to]) * 0.5f);
            rises[middle] = kept((luck() - 0.5f) * rough + rises[middle]);
            edge.middle = middle, edge.rest = next;
            edges[next].from = middle, edges[next].to = edge.to;
            next++;
        }
        for (int32_t i = 0; i < facet_count; i++) {
            Facet &facet = facets[i];
            Facet *const corners = facets + facet_count + i * 3;
            const auto &its = facet.edges;
            const auto &dot = facet.dots;
            const int32_t middles[3] = {edges[its[0]].middle, edges[its[1]].middle, edges[its[2]].middle}, inner = next;
            next += 3;   // (each across from the corner it cuts off)
            edges[inner].from = middles[2], edges[inner].to = middles[1];
            edges[inner + 1].from = middles[0], edges[inner + 1].to = middles[2];
            edges[inner + 2].from = middles[1], edges[inner + 2].to = middles[0];
            corners[0] = {{dot[0], middles[0], middles[2]}, {edge_at(its[0], dot[0]), inner + 1, edge_at(its[2], dot[0])}};
            corners[1] = {{middles[0], dot[1], middles[1]}, {edge_at(its[0], dot[1]), edge_at(its[1], dot[1]), inner + 2}};
            corners[2] = {{middles[2], middles[1], dot[2]}, {inner, edge_at(its[1], dot[2]), edge_at(its[2], dot[2])}};
            facet = {{middles[0], middles[1], middles[2]}, {inner + 2, inner, inner + 1}};
        }
        for (int32_t i = 0; i < edge_count; i++) edges[i].to = edges[i].middle;
        dot_count += edge_count;
        edge_count = facet_count * 3 + edge_count * 2;
        facet_count *= 4;
    }
};
void __fastcall pebble_seen_through(uint32_t picture, uint32_t wide, uint32_t parts, uint32_t left, uint32_t right, uint32_t top, uint32_t bottom, int32_t times, float rough, uint32_t blurs, uint32_t bends) {
    g_repeats_zzzzzzzzq++;
    int32_t dot_count = 6, facet_count = 8, edge_count = 12;
    for (int32_t i = 0; i < times; i++) dot_count += edge_count, edge_count = facet_count * 3 + edge_count * 2, facet_count *= 4;
    Dot *const dots = dots_for(dot_count), *const facing = dots_for(dot_count);
    int32_t(*const faces)[3] = many<int32_t[3]>(facet_count);
    float *const rises = many<float>(dot_count);
    Facet *const facets = many<Facet>(facet_count);
    Ball ball = {dots, rises, facets, many<Edge>(edge_count)};
    ball.begun();
    for (int32_t i = 0; i < times; i++) ball.cut(rough), rough = kept((Exact)rough * 0.5f);
    for (int32_t i = 0; i < facet_count; i++) memcpy(faces[i], facets[i].dots, sizeof faces[i]);
    for (int32_t i = 0; i < dot_count; i++) {
        facing[i].x = facing[i].y = facing[i].z = 0;
        const Exact by = (Exact)rises[i] + 1.0f;
        const auto put = [by](float &v) { v = kept((Exact)kept((Exact)kept(by * v) * 0.25f) + 0.5f); };   // (in the middle of a square that is one wide)
        put(dots[i].x), put(dots[i].y), put(dots[i].z);
    }
    given_back(rises), given_back(facets), given_back(ball.edges);

    Pebble pebble;
    pebble.unused = pebble.unused_too = pebble.unused_three = NOT_USED;
    pebble.dot_count = ball.dot_count, pebble.dots = dots, pebble.facing = facing, pebble.faces = faces, pebble.face_count = ball.facet_count;
    pebble.is_known = pebble.is_sorted = 0;
    of(0x95faa0, &pebble), of(0x960810, &pebble);
    ((void(__fastcall *)(Pebble *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x9619f0)(&pebble, picture, wide, parts, left, right, top, bottom, blurs, bends);
    given_back(pebble.dots), given_back(pebble.facing), given_back(pebble.faces), given_back(pebble.sides), given_back(pebble.boxes), given_back(pebble.order);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7d68e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZQ::FallenNow", 0x7d68e0, first_0x7d68e0, (&fallen_now), &g_repeats_zzzzzzzzq);
static const uint8_t first_0x962c90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb8, 0xb4, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZQ::PebbleSeenThrough", 0x962c90, first_0x962c90, (&pebble_seen_through), &g_repeats_zzzzzzzzq);
