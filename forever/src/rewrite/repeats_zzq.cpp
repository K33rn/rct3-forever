// The surface of a wave between two pieces of a slide, what stands between two pieces of a track that end beside each other, slides drawn to see by, and a thing's shadow cast.
#include "matrix_sums.h"
#include "slide_edges.h"

namespace {

volatile long g_repeats_zzq;

// ---- 0x930f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Surface {
    int32_t many;
    struct Place { float x, y, z, unknown; } *places;
    uint8_t unknown[8];
    uint16_t *corners;
    uint8_t unknown_two[4];
    struct Spot { float u, v; } *spots;   // of its picture
    uint8_t unknown_three[4];
    float *strengths;
};
struct Spots {
    Surface::Spot *its;
    int32_t room, many;
    void make_room(int32_t wanted) {
        if (room < wanted) tell(0x46f560, this, wanted);
    }
};
struct Waves {
    uint8_t unknown[0x20];
    Surface *surface;
    uint8_t unknown_two[0x30];
    float made;
    Spots spots;
    uint8_t unknown_three[0x1d4];
    Spots far_spots;
};
static_assert(__builtin_offsetof(Waves, made) == 0x54 && __builtin_offsetof(Waves, spots) == 0x58 && __builtin_offsetof(Waves, far_spots) == 0x238 && __builtin_offsetof(Surface, strengths) == 0x20);
struct Slide {
    uint8_t unknown[0x98], placed[0x1c];
    uint8_t unknown_two[0xc4], next[0x18];
    uint8_t is_other_way;
};
static_assert(__builtin_offsetof(Slide, next) == 0x178 && __builtin_offsetof(Slide, is_other_way) == 0x190);

float between(const Turned &its, const Point &from, const Point &to) {
    const Exactly a = turned_by(its, from), b = turned_by(its, to);
    const Exact x = kept(b.x) - a.x, y = (Exact)kept(b.y) - kept(a.y), z = (Exact)kept(b.z) - kept(a.z);
    return kept(root((x * x + z * z) + y * y));
}
void __thiscall surface_between(Waves *self, Slide *slide, void *of_all, const Edge *near_edge, const Edge *far_edge, int32_t kind, uint32_t, uint32_t moment) {
    g_repeats_zzq++;
    const int32_t many = near_edge->many;
    tell(0x92e7f0, self->surface, many * 2, many * 6 - 6, 0x40);
    const uint8_t *const placed = part<uint8_t, 0x130b5c8>(slide->placed);
    const Point where = *(const Point *)(placed + 0x120);
    const Turned turned = turned_as(placed);
    const float side = slide->is_other_way ? -1 : 1;
    // one that goes on in the next has its picture go on too
    bool goes_on = false;
    if (Slide *const next = part<Slide, 0x12f5608>(slide->next); next && next != of<Slide *>(0x5d5030, of_all)) {
        const auto says = [self](Slide *it) { return tell<uint8_t>(0x92e190, self, it); };
        goes_on = field<uint32_t>(ask<void *>((uint8_t *)next + 0x40, 0x94), 0x18) & 0x8000 && slide->is_other_way == next->is_other_way && says(slide) == says(next);
    }
    const auto *const near_bits = near_edge->bits, *const far_bits = far_edge->bits;
    const float width = between(turned, far_bits[many - 1].at, near_bits[0].at), length = between(turned, near_bits[many - 1].at, far_bits[0].at);
    void *const its_kind = ask<void *>((uint8_t *)slide + 0x40, 0x94);
    const bool is_near_first = of<uint8_t>(0xbc4200, field<void *>(its_kind, slide->is_other_way ? 0xc : 8));
    const bool is_whole = is_near_first && tell<uint8_t>(0x92e8b0, self, slide);
    Surface &surface = *self->surface;
    const auto place = [&](int32_t which, const Point &at) {
        const Exactly it = turned_by(turned, at);
        auto &to = surface.places[which];
        to.x = kept((Exact)kept(it.x) + where.x), to.y = kept((Exact)kept(it.y) + where.y), to.z = kept(it.z + where.z);
    };
    const float strength = kind == 3 ? 0.5f : 1.0f;
    for (int32_t i = 0; i < many; i++) {
        place(i, (is_near_first ? near_bits : far_bits)[i].at);
        surface.spots[i] = {0, 0}, surface.strengths[i] = strength;
    }
    for (int32_t i = 0; i < many; i++) {
        const Point &at = (is_near_first ? far_bits : near_bits)[i].at;
        place(many + i, at);
        Surface::Spot &spot = surface.spots[many + i];
        if (goes_on) {
            Surface::Spot room;
            spot = *tell<const Surface::Spot *>(0x92f510, self, &room, slide, of_all, i, many, moment);
        } else {
            const float across = kept(-((1.0f - ((Exact)width * 0.5f + at.x) / width) * side)), along = kept(((Exact)length * 0.5f + at.z) / length);
            spot = is_near_first ? Surface::Spot{across, along} : Surface::Spot{along, across};
        }
        surface.strengths[many + i] = kept(tell<Exact>(0x92e070, self, kind, i, many, (uint32_t)is_whole, 0u));
    }
    self->made = kept((Exact)self->made + 1.0f);
    for (int32_t i = 0; i < many - 1; i++) {
        const int32_t its[] = {i, i + many + 1, i + many, i, i + 1, i + many + 1};
        for (int k = 0; k < 6; k++) surface.corners[i * 6 + k] = (uint16_t)its[k];
    }
    if (!goes_on) {
        if (self->spots.room < surface.many) self->spots.make_room(surface.many), self->spots.many = surface.many;
        for (int32_t i = 0; i < many * 2; i++) self->spots.its[i] = surface.spots[i];
    }
    if (singleton<uint8_t *>(0x47dc30)[0x1b1]) {
        self->far_spots.make_room(surface.many);
        for (int32_t i = 0; i < many; i++) self->far_spots.its[i] = surface.spots[many + i];
        self->far_spots.many = many;
    }
}

// ---- 0x5c83a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Kind {
    uint8_t unknown[0x18];
    uint32_t can;
    uint8_t unknown_two[0xc8];
    int32_t wide;
    uint8_t unknown_three[0x84];
    int32_t beside;
    void *between;
};
static_assert(__builtin_offsetof(Kind, wide) == 0xe4 && __builtin_offsetof(Kind, beside) == 0x16c);
struct Track {
    uint8_t unknown[0x98], placed[0x1c];
    uint8_t unknown_two[0xa8], before[0x1c], after[0x1c];
    const Kind *kind() { return ask<const Kind *>((uint8_t *)this + 0x40, 0x94); }
};
static_assert(__builtin_offsetof(Track, before) == 0x15c && __builtin_offsetof(Track, after) == 0x178);
void *ends_look(Track *track) {   // what the ends of its whole ride look like, when that is of the third kind or later
    void *const ride = of<void *>(0x5d4950, of<void *>(0x5bffe0, track));
    return of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, ride))[1] < 3 ? nullptr : field<void *>(ride, 0x19c);
}
void __thiscall ends_joined(Track *self, uint8_t is_before, void **between) {   // what stands between this piece's end and that of the one beside it put there or taken away
    g_repeats_zzq++;
    if (!ends_look(self)) return;
    const auto can_have = [self](const Kind *&kind) { return (kind = self->kind())->can & 0x400000 && kind->wide >= 3; };
    const Kind *kind;
    if (!can_have(kind) || !kind->between || !can_have(kind) || kind->beside != 1) return;
    Track *const other = of<Track *>(0x5c6e30, self);
    const auto neighbour = [is_before](Track *track) { return part<Track, 0x12f5608>(is_before ? track->before : track->after); };
    const auto is_plain = [](Track *track) { return !of<uint32_t>(0x4ed410, (void *)track->kind()); };
    bool is_wanted = false;
    if (other) {
        Track *const its = neighbour(self);
        is_wanted = its && is_plain(its);
        if (!is_wanted) {
            Track *const others = neighbour(other);
            is_wanted = others && is_plain(others);
        }
    }
    if (!is_wanted) {
        if (void *const it = *between) of(0x86a0d0, it), ((void(__cdecl *)(void *))0xbce000)(it);
        *between = nullptr;
        return;
    }
    void *it = *between;
    if (!it) {
        void *const room = memory(0x190);
        it = room ? tell<void *>(0x86d3a0, room, ends_look(self), 0x17u, 0u, 0u, 0u, 0u, 0u) : nullptr;
        *between = it;
        tell(0x86d0a0, it, 0u, tell<uint32_t>(0x846a90, (uint8_t *)self + 0x40, 0u));
    }
    Turned turned = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}, 0};
    Point here, there;
    tell(0x5c58b0, self, (uint32_t)!is_before, &here, &turned);
    tell(0x5c58b0, other, (uint32_t)!is_before, &there, (void *)nullptr);
    tell(0xbeddc0, &turned, 1.57079637f);
    if (++turned.turns > 100) squared(turned, turned.rows[2], turned.rows[1]);
    Matrix4 at = {};
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) at.m[r][c] = turned.rows[r][c];
    const float y = kept((Exact)there.y + here.y), z = kept((Exact)there.z + here.z);
    at.m[3][0] = kept(((Exact)here.x + there.x) * 0.5f), at.m[3][1] = kept((Exact)y * 0.5f), at.m[3][2] = kept((Exact)z * 0.5f), at.m[3][3] = 1;
    tell(0x869400, it, &at);
    tell(0x86d130, it, field<uint32_t>(field<void *>(part<uint8_t, 0x130b5c8>(self->placed), 0x84), 0x4c));
}

// ---- 0x92fcb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// Lines and dots drawn to see by while the game was made.
void line(const void *from, const void *to, uint32_t colour) { tell(0x481620, singleton<void *>(0x481560), from, to, colour, colour); }
void dot(const void *at, uint32_t colour) { tell(0x482160, singleton<void *>(0x481560), at, 0.5f, &colour); }
struct Shown {
    uint8_t unknown[0x1f8];
    uint32_t has_way;
    uint8_t unknown_two[0x54];
    Point from;
    uint32_t unknown_three;
    Point to;
    uint32_t unknown_four;
    Point way;
    uint32_t unknown_five;
    const struct Mark { Point at; uint32_t unknown; } *marks;
    uint32_t unknown_six;
    int32_t many_marks;
};
static_assert(__builtin_offsetof(Shown, from) == 0x250 && __builtin_offsetof(Shown, marks) == 0x280 && __builtin_offsetof(Shown, many_marks) == 0x288);
struct Part {
    uint8_t unknown[0x98], placed[0x1c];
    uint8_t unknown_two[0xa8], before[0x18];
    uint8_t unknown_three[0x1c], is_other_way;
};
static_assert(__builtin_offsetof(Part, before) == 0x15c && __builtin_offsetof(Part, is_other_way) == 0x190);
void start_shown(const Turned &turned, const Point &where, const Point &a, const Point &b) {   // a post in the middle of where it starts
    const Point at = {kept((Exact)kept((Exact)b.x + a.x) * 0.5f), kept(((Exact)b.y + a.y) * 0.5f), 0};
    const Exact z = ((Exact)b.z + a.z) * 0.5f;
    const auto &[r, s, t] = turned.rows;
    const float x_in = kept((Exact)at.x * r[0] + (Exact)s[0] * at.y), y_in = kept((Exact)kept((Exact)r[1] * at.x) + (Exact)s[1] * at.y), z_in = kept((Exact)kept((Exact)r[2] * at.x) + kept((Exact)s[2] * at.y));
    const Point foot = {kept((x_in + t[0] * z) + where.x), kept(((Exact)y_in + kept(t[1] * z)) + where.y), kept((Exact)kept((Exact)z_in + kept(t[2] * z)) + where.z)};
    const Point top = {foot.x, kept((Exact)foot.y + 2.0f), foot.z};
    line(&foot, &top, 0xffffff00);
}
void edge_shown(const Edge &edge, const Turned &turned, const Point &where, uint32_t colour) {   // a post at each point of it, with as many strokes as its number, in fives
    const Exact stroke = 0.01f / (root(1.0) + 1.17549435e-38f);
    const Point step = {kept(stroke), kept(stroke * 0.0f), kept(stroke * 0.0f)};
    for (int32_t i = 0; i < edge.many; i++) {
        const Exactly it = turned_by(turned, edge.bits[i].at);
        const Point foot = {kept(it.x + where.x), kept((Exact)kept(it.y) + where.y), kept((Exact)kept(it.z) + where.z)}, top = {foot.x, kept((Exact)foot.y + 1.5f), foot.z};
        line(&foot, &top, 0xffffffff);
        for (int32_t k = 0; k < i; k++) {
            const Point on = {kept((Exact)step.x * k), kept((Exact)step.y * k), kept((Exact)step.z * k)};
            const auto end = [&](float height) { return Point{kept((Exact)top.x + on.x), kept(((Exact)top.y + height) + on.y), kept((Exact)top.z + on.z)}; };
            const Point low = end(0.1f), high = end(0.2f);
            line(&low, &high, k / 5 % 2 ? 0xffff0000 : 0xff0000ff);
        }
        dot(&foot, colour);
    }
}
void __thiscall slides_shown(uint8_t *self, Shown *shown) {
    g_repeats_zzq++;
    if (!self[0x1b1]) return;
    uint32_t reference[7];
    uint8_t *const its = tell<uint8_t *>(0x92ecd0, shown, reference);
    void *const slides = find_interface(field<uint8_t *>(its, 4), (const int32_t *)0x12f54e0);
    of(0x40f730, reference);
    for (void *slide = slides ? of<void *>(0x59b030, slides) : nullptr; slide; slide = of<void *>(0x5d49d0, slide)) {
        const auto first = [slide] { return of<Part *>(0x5d4fd0, slide); };
        Part *it = first();
        while (it) {
            if (const uint8_t *const placed = part<uint8_t, 0x130b5c8>(it->placed)) {
                const auto edge = [it](uint32_t at) { return field<const Edge *>(ask<void *>((uint8_t *)it + 0x40, 0x94), at); };
                const Edge *const near_edge = edge(0xd8), *const far_edge = edge(0xdc);
                if (near_edge && far_edge) {
                    const Point where = *(const Point *)(placed + 0x120);
                    const Turned turned = turned_as(placed);
                    if (it == first()) {
                        const int32_t which = it->is_other_way ? near_edge->many - 1 : 0;
                        start_shown(turned, where, far_edge->bits[which].at, near_edge->bits[which].at);
                    }
                    const bool is_other_way = it->is_other_way;
                    edge_shown(*near_edge, turned, where, is_other_way ? 0xff007f00 : 0xff00ff00);
                    edge_shown(*far_edge, turned, where, is_other_way ? 0xff7f0000 : 0xffff0000);
                }
            }
            it = part<Part, 0x12f5608>(it->before);
            if (it == first()) break;
        }
    }
    if (shown->has_way) {
        const Point &from = shown->from, &to = shown->to, &way = shown->way;
        line(&from, &to, 0xff000000);
        const Point middle = {kept(((Exact)to.x + from.x) * 0.5f), kept(((Exact)to.y + from.y) * 0.5f), kept((Exact)kept((Exact)to.z + from.z) * 0.5f)};
        const Point end = {kept((Exact)middle.x + way.x), kept((Exact)middle.y + way.y), kept((Exact)middle.z + way.z)};
        line(&middle, &end, 0xff000000);
    }
    for (int32_t i = 0; i < shown->many_marks; i++) dot(&shown->marks[i], 0xff0000ff);
}

// ---- 0xc9c490 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shadow {
    struct Owner { uint8_t unknown[0x2c]; Node *all; uint8_t unknown_two[0x34]; int32_t next_number; } *owner;
    Node link;
    Matrix4 seen, flat;   // as seen from the light, and that made flat
    uint8_t unknown_two[0x18];
    struct Drawn {
        void *next_free;
        uint8_t unknown[8];
        int32_t number;
        float strength;
        uint8_t unknown_two[0xc];
        uint32_t what;
        uint8_t unknown_three[0xc];
        uint8_t sides[6][0x20];
        uint8_t unknown_four[0x10];
        Matrix4 seen, flat;
    } *drawn;
};
static_assert(__builtin_offsetof(Shadow, seen) == 0x10 && __builtin_offsetof(Shadow, drawn) == 0xa8 && __builtin_offsetof(Shadow::Drawn, sides) == 0x30);
static_assert(__builtin_offsetof(Shadow::Drawn, seen) == 0x100 && __builtin_offsetof(Shadow::Drawn, flat) == 0x140 && __builtin_offsetof(Shadow::Owner, next_number) == 0x64);
struct Corner { float v[4]; };
// four corners of what the light shines through, `far_off` from it
void corners_at(Corner (&to)[4], const Matrix4 &back, float far_off, bool is_near) {
    const auto &m = back.m;
    const Exact other = -(Exact)far_off;
    for (int c = 0; c < 3; c++) {
        const float ahead = is_near ? kept((Exact)far_off * m[3][c] + (Exact)m[2][c] * 0.0f) : kept(((Exact)m[3][c] + m[2][c]) * far_off), right = kept((Exact)far_off * m[0][c]), above = kept((Exact)far_off * m[1][c] + ahead);
        to[0].v[c] = kept((other * m[0][c] + other * m[1][c]) + ahead);
        to[1].v[c] = kept((other * m[1][c] + right) + ahead);
        to[2].v[c] = kept(other * m[0][c] + above);
        to[3].v[c] = kept((Exact)above + right);
    }
}
void __thiscall shadow_cast(Shadow *self, void *thing, const Matrix4 *view, const float *scale, const Point *light, float further, float strength_word) {
    g_repeats_zzq++;
    const float &given = strength_word;
    Point place;
    ask(thing, 8, &place);
    const float size = kept(ask<Exact>(thing, 0xc));
    // the weaker the further off or the smaller to see
    const auto &m = view->m;
    const Exact depth = (((Exact)place.x * m[0][2] + (Exact)place.z * m[2][2]) + (Exact)place.y * m[1][2]) + m[3][2];
    if (depth > 50.0f) return;
    float strength = given;
    if (depth > 40.0f) strength = kept(((depth - 40.0f) * given) * 0.1f);
    const float seen_size = kept(*scale / depth * size);
    if (!(seen_size > 0.0399999991f)) {
        if (!(seen_size > 0.0199999996f)) return;
        strength = kept((((Exact)seen_size - 0.0199999996f) * strength) * 50.0f);
    }
    const Exact x_off = (Exact)light->x - place.x, z_off = (Exact)light->z - place.z;
    const float y_off = kept((Exact)light->y - place.y);
    const Exact exactly = root((x_off * x_off + z_off * z_off) + (Exact)y_off * y_off);
    const float far_off = kept(exactly);
    if (exactly < 0.01f) return;
    const Exact by = 1.0f / (Exact)far_off;
    const Point way = {kept(x_off * by), kept(y_off * by), kept(z_off * by)};
    // the latest of its owner's, with a new thing to draw it by
    of(0xc9be80, &self->link);
    Node *const all = self->owner->all;
    self->link.next = all->next;
    all->next->prev = &self->link;
    self->link.prev = all;
    all->next = &self->link;
    if (Shadow::Drawn *const old = self->drawn) {
        old->what = 0xf284e0;
        old->next_free = at<void *>(0x13e6df4), at<void *>(0x13e6df4) = old, at<int32_t>(0x13e6dfc)++;
    }
    Shadow::Drawn *made = of<Shadow::Drawn *>(0xc9bda0, (const void *)0x180);
    if (made) made = of<Shadow::Drawn *>(0xc9bd60, made);
    self->drawn = made;
    made->number = self->owner->next_number, self->owner->next_number++;
    const Point ahead = {-way.x, -way.y, -way.z}, up = {0, 1, 0};
    Turned turned;
    squared(turned, &ahead, &up);
    const auto &rows = turned.rows;
    Matrix4 &seen = self->seen, &flat = self->flat;
    const Point back = {-light->x, -light->y, -light->z};
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) seen.m[c][r] = rows[r][c];
        seen.m[r][3] = 0;
    }
    const float x_on = kept((Exact)back.x * rows[0][0] + kept((Exact)rows[0][1] * back.y)), y_on = kept((Exact)back.x * rows[1][0] + kept((Exact)rows[1][1] * back.y));
    seen.m[3][0] = kept((Exact)x_on + kept((Exact)rows[0][2] * back.z)), seen.m[3][1] = kept((Exact)y_on + kept((Exact)rows[1][2] * back.z));
    seen.m[3][2] = kept(((Exact)back.y * rows[2][1] + kept((Exact)back.x * rows[2][0])) + kept((Exact)back.z * rows[2][2])), seen.m[3][3] = 1;
    const Exact twice = (Exact)size + size, end = twice + far_off;
    const float start = kept(far_off - twice);
    made->seen = seen;
    made->strength = strength;
    struct Flat { float x, y; } least, most;
    const float ratio = kept(end / (end - start));
    ask(thing, 0x10, &seen, &least, &most);
    flat = {};
    const Exact wide = (Exact)most.x - least.x, high = (Exact)most.y - least.y;
    flat.m[0][0] = kept(2.0f / wide), flat.m[3][0] = kept(((Exact)least.x + most.x) / wide);
    flat.m[1][1] = kept(2.0f / high), flat.m[3][1] = kept(((Exact)least.y + most.y) / high);
    flat.m[2][2] = ratio, flat.m[2][3] = 1, flat.m[3][2] = kept(-((Exact)ratio * start));
    // the same from the thing on, as far as asked for
    const Exact last = ((Exact)far_off + size) + further, its_ratio = last / (last - far_off);
    Matrix4 on = flat;
    on.m[2][2] = kept(its_ratio), on.m[3][2] = kept(-(its_ratio * far_off));
    made->flat = on;
    const float near_by = kept((Exact)on.m[2][3] * far_off + on.m[3][3]), far_by = kept(on.m[2][3] * last + on.m[3][3]);
    of(0xc1fc30, &on);
    Corner corners[2][4];
    ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0x402b90)(corners, sizeof(Corner), 8, 0x407490);
    corners_at(corners[0], on, near_by, true), corners_at(corners[1], on, far_by, false);
    const float to_light[] = {light->x, light->y, light->z};
    for (auto &some : corners)
        for (auto &[v] : some) {
            const float x = v[0], y = v[1], z = v[2];
            const Exact across = ((Exact)y * rows[1][0] + kept((Exact)rows[0][0] * x)) + (Exact)rows[2][0] * z;
            const auto other = [&](int c) { return (Exact)kept((Exact)kept((Exact)rows[0][c] * x) + kept((Exact)y * rows[1][c])) + kept((Exact)z * rows[2][c]); };
            const float upwards = kept(other(1)), on_from = kept(other(2));
            v[0] = kept(across + to_light[0]), v[1] = kept((Exact)upwards + to_light[1]), v[2] = kept((Exact)on_from + to_light[2]);
        }
    static const uint8_t SIDES[6][3] = {{0, 2, 1}, {5, 7, 4}, {4, 6, 0}, {1, 3, 5}, {4, 0, 5}, {2, 6, 3}};
    const auto corner = [&](int which) { return &corners[which / 4][which % 4]; };
    for (int i = 0; i < 6; i++) tell(0xc9b970, made->sides[i], corner(SIDES[i][0]), corner(SIDES[i][1]), corner(SIDES[i][2]));
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x930f30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZQ::SurfaceBetween", 0x930f30, first_0x930f30, (&surface_between), &g_repeats_zzq);
static const uint8_t first_0x5c83a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2b, 0x51, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZQ::EndsJoined", 0x5c83a0, first_0x5c83a0, (&ends_joined), &g_repeats_zzq);
static const uint8_t first_0x92fcb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0b, 0xa6, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZQ::SlidesShown", 0x92fcb0, first_0x92fcb0, (&slides_shown), &g_repeats_zzq);
static const uint8_t first_0xc9c490[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZQ::ShadowCast", 0xc9c490, first_0xc9c490, (&shadow_cast), &g_repeats_zzq);
