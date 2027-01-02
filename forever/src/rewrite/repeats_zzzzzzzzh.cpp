// The land's pieces sewn together and shown, a chain of bones bent towards a place, how high the land goes, faces in order three ways
// (tested by tools/equiv/tests/repeats_zzzzzzzzh.inc).
#include "whereabouts.h"
#include "card_buffers.h"

namespace {

volatile long g_repeats_zzzzzzzzh;

// ---- 0x902b80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Vertex { uint32_t words[9]; };
static_assert(sizeof(Vertex) == 0x24);
struct Edge { uint32_t unknown[3]; const int32_t *many; };
enum Side : uint32_t { BY_ONE = 1, BY_TWO = 2, BY_FOUR = 4, BY_EIGHT = 8 };   // (each a bit)
struct Piece {
    enum Kind : uint32_t { LAND, SEAM, CORNER } kind;
    union Its {
        const int32_t *land;   // (how many vertices each way)
        struct Seam { uint32_t unknown[2]; bool is_across; const Edge *one, *other; } *seam;
        struct Corner { uint32_t unknown[2]; const Edge *around[4]; } *corner;
    } its;
};
struct Pieces {
    uint8_t unknown00[0x1c];
    enum Shown : int32_t { PLAINLY, ONCE_MORE, TWICE } how;
    uint8_t unknown20[0x28];
    const Piece *all;
};
static_assert(offsetof(Pieces, how) == 0x1c && offsetof(Pieces, all) == 0x48);
const Vertex *along_edge(const Edge *edge, Side side) { return tell<const Vertex *>(0x908470, (void *)edge->many, (uint32_t)side); }
Vertex *vertices_of(const Pieces *self, const Piece &piece, Vertex *to) {
    if (piece.kind == Piece::LAND) return tell<Vertex *>(self->how >= Pieces::ONCE_MORE ? 0x908940 : 0x9084e0, (void *)piece.its.land, to);
    if (piece.kind == Piece::SEAM) {
        const auto &seam = *piece.its.seam;
        const int32_t many = *seam.one->many;
        const Vertex *const from = along_edge(seam.one, seam.is_across ? BY_FOUR : BY_TWO);
        for (int32_t i = many - 1; i >= 0; i--) *to++ = from[i];   // (round the piece it goes the other way)
        const int32_t many_others = *seam.other->many;
        const Vertex *const others = along_edge(seam.other, seam.is_across ? BY_EIGHT : BY_ONE);
        for (int32_t i = 0; i < many_others; i++) *to++ = others[i];
    } else if (piece.kind == Piece::CORNER) {
        static const struct { Side side; uint8_t at; } CORNERS[] = {{BY_TWO, 1}, {BY_EIGHT, 2}, {BY_FOUR, 0}, {BY_ONE, 3}};
        const Vertex *its[4];
        for (uint32_t k = 0; k < 4; k++) its[CORNERS[k].at] = along_edge(piece.its.corner->around[k], CORNERS[k].side);
        for (const Vertex *const from : its) *to++ = *from;
    }
    return to;
}
struct Numbers {
    uint16_t *to;
    int32_t from = 0;
    void put(int32_t which) { *to++ = (uint16_t)(from + which); }
    void land(int32_t many) {   // squares halved this way and that, as on a draughtboard
        static const uint8_t HALVES[2][6] = {{2, 3, 0, 0, 3, 1}, {0, 2, 1, 1, 2, 3}};
        for (int32_t z = 0; z < many - 1; z++)
            for (int32_t x = 0; x < many - 1; x++)
                for (const uint8_t corner : HALVES[(z + x) & 1]) put(z * many + x + (corner & 1) + (corner & 2 ? many : 0));
        from += many * many;
    }
    void seam(int32_t many, int32_t many_others) {   // the two edges joined, a step taken on the one that is behind
        int32_t i = 0, k = 0, so_far = many_others - 1, others_so_far = many - 1;
        while (i < many - 1 || k < many_others - 1) {
            put(i), put(many + k);
            if (so_far < others_so_far) put(++i), so_far += many_others - 1;
            else put(many + ++k), others_so_far += many - 1;
        }
        from += many + many_others;
    }
    void corner() {
        for (const uint8_t which : (const uint8_t[]){0, 1, 3, 3, 1, 2}) put(which);
        from += 4;
    }
};
void __thiscall pieces_shown(const Pieces *self, int32_t many, uint32_t many_vertices, uint32_t many_numbers) {
    g_repeats_zzzzzzzzh++;
    void *const vertices = card_vertices(many_vertices);
    Vertex *const all = card_opened<Vertex>(vertices, many_vertices);
    if (all) {
        Vertex *to = all;
        for (int32_t i = 0; i < many; i++) to = vertices_of(self, self->all[i], to);
        card_closed(vertices);
    }
    void *const numbers = card_numbers(many_numbers);
    uint16_t *const each = card_opened<uint16_t>(numbers, many_numbers);
    if (each) {
        Numbers to = {each};
        for (int32_t i = 0; i < many; i++) {
            const Piece &piece = self->all[i];
            if (piece.kind == Piece::LAND) to.land(*piece.its.land);
            else if (piece.kind == Piece::SEAM) to.seam(*piece.its.seam->one->many, *piece.its.seam->other->many);
            else if (piece.kind == Piece::CORNER) to.corner();
        }
        card_closed(numbers);
    }
    if (all && each) {
        enum : uint32_t { IN_ORDER = 0x40000000, DRAWS = 0x44, GONE = 4, SCREEN_IS = 0x13d0db8 };
        void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, IN_ORDER, 0, 0, 0, 0, 0, 0);
        const auto drawn = [&](uint32_t look) {
            tell(0x9026f0, (void *)self, look);
            ask(at<void *>(SCREEN_IS), DRAWS, shape);
        };
        if (self->how == Pieces::PLAINLY) drawn(1);
        else if (self->how == Pieces::ONCE_MORE) drawn(2);
        else if (self->how == Pieces::TWICE) drawn(3), drawn(2);
        if (!--in<uint16_t>(shape, 4)) ask(shape, GONE);
    }
    card_dropped(vertices);
    card_dropped(numbers);
}

// ---- 0xc248e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Joint {
    uint32_t unknown00[4];
    float own[4][4], world[4][4];   // (the last row: where it is)
    uint8_t unknown90[0x20];
};
static_assert(sizeof(Joint) == 0xb0 && offsetof(Joint, world) == 0x50);
struct Chain { uint32_t unknown0; int32_t many, rounds; float near_enough; };
constexpr float NEXT_TO_NOTHING = 9.99999968e-21f;
Place away(const Place &to, const float (&from)[4]) { return {kept((Exact)to.x - from[0]), kept((Exact)to.y - from[1]), kept((Exact)to.z - from[2])}; }
struct Turning { Place about; float angle; };
// what turns one way onto another (as in repeats_zzw.cpp)
Turning turned_onto(const Place &from, Exact from_z, const Place &to) {
    Exact a = from_z * to.y - (Exact)from.y * to.z, b = (Exact)to.z * from.x - (Exact)from.z * to.x, c = (Exact)from.y * to.x - (Exact)to.y * from.x;
    const Exact length = root(squared<210>(a, b, c));
    if (length == 0) c = 1;
    else {
        const Exact back = 1.0f / length;
        a *= back, b *= back, c *= back;
    }
    const auto along = [&](const Place &its) { return summed<210>(a * its.x, b * its.y, c * its.z); };
    const Exact to_along = along(to), from_along = along(from);
    const Exact to_x = to.x - a * to_along, to_y = to.y - (Exact)kept(b * to_along);
    const float to_z = kept((Exact)to.z - kept(c * to_along));
    const Place off = {kept(from.x - a * from_along), kept((Exact)from.y - kept(b * from_along)), kept((Exact)from.z - kept(c * from_along))};
    const float x = kept((Exact)off.y * to_z - off.z * to_y), y = kept(off.z * to_x - (Exact)to_z * off.x);
    const Exact z = off.x * to_y - off.y * to_x;
    const Exact sine = summed<210>(x * a, y * b, z * c), cosine = summed<210>(off.x * to_x, off.y * to_y, (Exact)off.z * to_z);
    Exact angle;
    __asm__("fpatan" : "=t"(angle) : "0"(cosine), "u"(sine) : "st(1)");
    return {{kept(a), kept(b), kept(c)}, kept(angle)};
}
void joint_turned(Joint *joints, int32_t which, const Turning &by) {
    Place about = by.about;
    if (which > 0) {   // as the one that holds it sees it
        const auto seen = [&](const float (&row)[4]) { return kept(summed<21>((Exact)by.about.x * row[0], (Exact)by.about.y * row[1], (Exact)by.about.z * row[2])); };
        const auto &rows = joints[which - 1].world;
        about = {seen(rows[0]), seen(rows[1]), seen(rows[2])};
    }
    if (!(__builtin_fabsl(by.angle) > NEXT_TO_NOTHING)) return;
    Exact sine = by.angle, cosine = by.angle;
    __asm__("fsin" : "+t"(sine));
    __asm__("fcos" : "+t"(cosine));
    for (uint32_t r = 0; r < 3; r++) tell(0xbfb1c0, joints[which].own[r], &about, kept(sine), kept(cosine));
}
void joints_placed(Joint *joints, int32_t many) {
    for (uint32_t r = 0; r < 3; r++) memcpy(joints[0].world[r], joints[0].own[r], sizeof(Place));
    for (int32_t i = 1; i < many; i++) {
        Joint &its = joints[i];
        const float (&before)[4][4] = joints[i - 1].world, (&at)[4] = its.own[3];
        const auto part = [&](uint32_t k, uint32_t c) { return (Exact)at[k] * before[k][c]; };
        const auto place = [&](uint32_t c) { return kept((Exact)kept((Exact)kept((Exact)kept(part(0, c)) + kept(part(1, c))) + kept(part(2, c))) + before[3][c]); };
        const Place there = {kept(((kept(part(0, 0)) + part(1, 0)) + part(2, 0)) + before[3][0]), place(1), place(2)};
        memcpy(its.world[3], &there, sizeof there);
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t c = 0; c < 3; c++) its.world[r][c] = kept(summed<210>((Exact)its.own[r][0] * before[0][c], (Exact)its.own[r][1] * before[1][c], (Exact)its.own[r][2] * before[2][c]));
    }
}
void __stdcall chain_bent(Place *to, Joint *joints, const Chain *chain, const Place *target, const Place *start) {   // from its end on, each joint turned so that the end points at the target, round after round
    g_repeats_zzzzzzzzh++;
    Place end = *start;
    const float near_enough = kept((Exact)chain->near_enough * chain->near_enough);
    for (int32_t round = 0; round < chain->rounds; round++) {
        if (squared<210>((Exact)end.x - target->x, (Exact)end.y - target->y, (Exact)end.z - target->z) < near_enough) break;
        for (int32_t i = chain->many - 1; i >= 0; i--) {
            const float (&at)[4] = joints[i].world[3];
            const Place wanted = away(*target, at);
            Place now = away(end, at);
            const Turning turning = turned_onto(now, (Exact)end.z - at[2], wanted);
            const Place *turned = &now;
            if (!(__builtin_fabsl(turning.angle) < NEXT_TO_NOTHING)) turned = tell<const Place *>(0xbfb0b0, &now, &turning.about, turning.angle);
            end = {kept((Exact)turned->x + at[0]), kept((Exact)turned->y + at[1]), kept((Exact)turned->z + at[2])};
            joint_turned(joints, i, turning);
        }
        joints_placed(joints, chain->many);
    }
    *to = end;
}

// ---- 0x8bea40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Heights { float least, most; };
struct Region {   // 32 squares each way
    uint8_t left, front, right, back;
    Heights heights;
    uint8_t unknown[0x28];
};
static_assert(sizeof(Region) == 0x34);
struct Land {
    uint8_t unknown00[4], across, along, unknown06[0x1e];
    const struct Tile { float corners[4]; uint32_t unknown[2]; } *tiles;
    uint8_t unknown28[0x14], regions_across, regions_along, unknown3e[2];
    Region *regions;
    uint8_t unknown44[0x1c];
    float *least, *most;   // of each row of regions
    Heights of_all;
    const Tile &tile(uint32_t x, uint32_t z) const { return tiles[across * z + x]; }
};
static_assert(offsetof(Land, tiles) == 0x24 && offsetof(Land, regions) == 0x40 && offsetof(Land, least) == 0x60 && offsetof(Land, of_all) == 0x68);
void region_summed(const Land *land, Region &region) {
    Heights &its = region.heights;
    its = {1e20f, -1e20f};
    const auto lower = [&its](float height) { if (its.least > height) its.least = height; };
    for (uint32_t z = region.front; z <= region.back; z++)
        for (uint32_t x = region.left; x <= region.right; x++)
            for (const float height : land->tile(x, z).corners) {
                lower(height);
                if (its.most < height) its.most = height;
            }
    // and how low the squares around it go where they meet it
    const auto lower_at = [&](uint32_t x, uint32_t z, uint32_t one, uint32_t other) {
        const Land::Tile &tile = land->tile(x, z);
        lower(tile.corners[one]), lower(tile.corners[other]);
    };
    for (uint32_t z = region.front; z <= region.back; z++) {
        if (region.left) lower_at(region.left - 1, z, 1, 3);
        if (region.right + 1 < land->across) lower_at(region.right + 1, z, 0, 2);
    }
    for (uint32_t x = region.left; x <= region.right; x++) {
        if (region.front) lower_at(x, region.front - 1, 2, 3);
        if (region.back + 1 < land->along) lower_at(x, region.back + 1, 0, 1);
    }
    constexpr float MORE = 0.00999999978f;
    its = {kept((Exact)its.least - MORE), kept((Exact)its.most + MORE)};
}
void __thiscall heights_summed(Land *self, uint8_t left, uint8_t front, uint8_t right, uint8_t back) {   // again for the regions that these squares are in
    g_repeats_zzzzzzzzh++;
    enum : uint32_t { REGION = 32 };
    for (uint32_t z = front / REGION; z <= back / REGION; z++) {
        Region *const row = self->regions + self->regions_across * z;
        for (uint32_t x = left / REGION; x <= right / REGION; x++) region_summed(self, row[x]);
        self->least[z] = row->heights.least, self->most[z] = row->heights.most;
        for (uint32_t x = 1; x < self->regions_across; x++) {
            if (row[x].heights.least < self->least[z]) self->least[z] = row[x].heights.least;
            if (row[x].heights.most > self->most[z]) self->most[z] = row[x].heights.most;
        }
    }
    self->of_all = {self->least[0], self->most[0]};
    for (uint32_t z = 1; z < self->regions_along; z++) {
        if (self->least[z] < self->of_all.least) self->of_all.least = self->least[z];
        if (self->most[z] > self->of_all.most) self->of_all.most = self->most[z];
    }
}

// ---- 0xcdf840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shape {
    uint8_t unknown00[0x18];
    int32_t many_vertices, many_numbers;
    const struct ItsVertex { Bits at; uint32_t unknown[6]; } *vertices;
    uint32_t *numbers;
};
static_assert(sizeof(Shape::ItsVertex) == 0x24 && offsetof(Shape, numbers) == 0x24);
struct Point { Place is; uint32_t w; };
struct Face { uint32_t points[3], unknown; Place ahead; uint32_t w; };
static_assert(sizeof(Face) == 0x20);
template <class T> T *room_for_all(int32_t many) { return ((T *(__cdecl *)(uint32_t))0xbcdfd0)(many * sizeof(T)); }
Place ahead_of(const Place &a, const Place &b, const Place &c) {   // (as long as it comes out)
    const Exact y = (Exact)b.y - a.y, other_z = (Exact)c.z - a.z;
    const Place one = {kept((Exact)b.x - a.x), 0, kept((Exact)b.z - a.z)}, other = {kept((Exact)c.x - a.x), kept((Exact)c.y - a.y), kept(other_z)};
    return {kept(other_z * y - (Exact)other.y * one.z), kept((Exact)one.z * other.x - (Exact)other.z * one.x), kept((Exact)other.y * one.x - y * other.x)};
}
void __fastcall faces_in_order(Shape *self) {   // one after the other along each axis, so that those behind may be drawn first
    g_repeats_zzzzzzzzh++;
    Point *const points = room_for_all<Point>(self->many_vertices);
    if (points) for (int32_t i = 0; i < self->many_vertices; i++) points[i].w = NO_NUMBER;
    for (int32_t i = 0; i < self->many_vertices; i++) *(Bits *)&points[i].is = self->vertices[i].at;
    const int32_t many = self->many_numbers / 3;
    Face *const faces = room_for_all<Face>(many);
    if (faces) for (int32_t i = 0; i < many; i++) faces[i].w = NO_NUMBER;
    for (int32_t i = 0; i < many; i++) {
        Face &face = faces[i];
        for (uint32_t k = 0; k < 3; k++) face.points[k] = self->numbers[i * 3 + k];
        face.ahead = ahead_of(points[face.points[0]].is, points[face.points[1]].is, points[face.points[2]].is);
    }
    freed(self->numbers);
    self->numbers = room_for_all<uint32_t>(self->many_numbers * 3);
    uint32_t n = 0;
    for (const Place &axis : (const Place[]){{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}) {
        ((void(__fastcall *)(int32_t, Face *, const Point *, const Place *))0xcdf690)(many, faces, points, &axis);
        for (int32_t i = 0; i < many; i++)
            for (const uint32_t point : faces[i].points) self->numbers[n++] = point;
    }
    freed(faces);
    freed(points);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x902b80[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x30, 0x57, 0x8b, 0xd9, 0x6a};
REWRITE("RepeatsZZZZZZZZH::PiecesShown", 0x902b80, first_0x902b80, (&pieces_shown), &g_repeats_zzzzzzzzh);
static const uint8_t first_0xc248e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZZH::ChainBent", 0xc248e0, first_0xc248e0, (&chain_bent), &g_repeats_zzzzzzzzh);
static const uint8_t first_0x8bea40[] = {0x81, 0xec, 0x8c, 0x00, 0x00, 0x00, 0x0f, 0xb6, 0x84, 0x24, 0x90, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZH::HeightsSummed", 0x8bea40, first_0x8bea40, (&heights_summed), &g_repeats_zzzzzzzzh);
static const uint8_t first_0xcdf840[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZH::FacesInOrder", 0xcdf840, first_0xcdf840, (&faces_in_order), &g_repeats_zzzzzzzzh);
