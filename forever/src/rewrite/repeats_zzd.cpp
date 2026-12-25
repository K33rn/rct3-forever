// A path kept as it is travelled, point by point, a file whose parts are gone past to find where it ends, and pools of light on the ground.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzd;

struct Point { float x, y, z; };
struct Turned {   // three rows, and how often it has been used
    float rows[3][4];
    uint32_t uses;
};

// ---- 0x939ee0: a path kept as it is travelled: where it was, how it leaned, how far it has come; it is closed where the track ends -----------------------
struct Length3 { Exact x, y, z; };
Length3 from_to(const Point &a, const Point &b) { return {(Exact)b.x - a.x, (Exact)b.y - a.y, (Exact)b.z - a.z}; }
Exact length_of(const Length3 &v) { return root((v.z * v.z + v.y * v.y) + v.x * v.x); }
struct Track {   // a piece of it
    uint8_t *its;
    enum : uint32_t { SHAPE = 0x40, STANDS = 0x94, ENDS = 0x158, IS_BACK = 0x190, STANDS_ID = 0x130b5c8, ENDS_ID = 0x12f5608 };
    enum Kind : uint32_t { STEEP = 0x55, STEEP_TOO = 0x56 };
    struct Cut { Point at; uint8_t unknown[0x18]; };   // where a rail is, all along the piece
    struct Rail { int32_t count; const Cut *cuts; };

    uint8_t *shape() const { return ask<uint8_t *>(its + SHAPE, 0x94); }
    uint8_t *stands() const { return (uint8_t *)ref_interface<STANDS_ID>(its + STANDS); }
    bool is_back() const { return its[IS_BACK]; }
    bool is_steep() const { return field(shape(), 0x10) == STEEP || field(shape(), 0x10) == STEEP_TOO; }
    float side() const {
        const uint32_t kind = field(shape(), 0x10);
        return kind == STEEP || kind == STEEP_TOO ? 6 : -1;
    }
};
struct Standing {   // how a piece stands, made square, and its two rails
    Turned turned;
    Point from;
    const Track::Rail *rail, *other;

    explicit Standing(const Track &track) {
        const Point its = field<Point>(track.stands(), 0x120);
        from = its;
        const float *const rows = &field<float>(track.stands(), 0xf0);
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) turned.rows[r][c] = rows[r * 4 + c];
        tell(0xbedac0, &turned, &turned.rows[2], &turned.rows[1]);
        turned.uses = 0;
    }
    Point middle(int32_t at) const {   // between the rails
        const Point &a = other->cuts[at].at, &b = rail->cuts[at].at;
        return {kept((Exact)kept((Exact)b.x + a.x) * 0.5f), kept((Exact)kept((Exact)b.y + a.y) * 0.5f), kept((Exact)kept((Exact)b.z + a.z) * 0.5f)};
    }
    // each sum is rounded where the game kept it: one way for the end, two others for what is seen from it
    enum Way { END, FAR_END, NEXT };
    Exact part(int r, int c, const float *v) const { return (Exact)turned.rows[r][c] * v[r]; }
    Point in_park(const Point &p, Way way, Length3 *exact = nullptr) const {
        const float *const v = &p.x;
        const auto round = [](Exact e) { return (Exact)kept(e); };
        Length3 to;
        if (way == END)
            to = {round(part(0, 0, v) + round(part(1, 0, v))) + round(part(2, 0, v)), round(round(part(0, 1, v) + round(part(1, 1, v))) + round(part(2, 1, v))),
                  round((round(part(0, 2, v)) + part(1, 2, v)) + round(part(2, 2, v)))};
        else if (way == FAR_END)
            to = {round(round(part(0, 0, v) + part(1, 0, v)) + part(2, 0, v)), (round(part(0, 1, v)) + part(1, 1, v)) + part(2, 1, v),
                  round(round(part(0, 2, v)) + round(part(1, 2, v))) + round(part(2, 2, v))};
        else
            to = {round(part(0, 0, v) + part(1, 0, v)) + part(2, 0, v), round(round(part(0, 1, v)) + part(1, 1, v)) + round(part(2, 1, v)),
                  round(round(round(part(0, 2, v)) + round(part(1, 2, v))) + round(part(2, 2, v)))};
        to = {to.x + from.x, to.y + from.y, to.z + from.z};
        if (exact) *exact = {round(to.x), to.y, to.z};
        return {kept(to.x), kept(to.y), kept(to.z)};
    }
};
struct Kept {   // a point of the path
    Point place;
    uint32_t unknown;
    Point seen;
    uint32_t unknown_two[5];
    Point up;
    uint32_t unknown_three;
    float leans, so_far;
    uint32_t unknown_four[2];
};
struct Path {
    uint8_t unknown[8], flags, unknown_two[0xf];
    int32_t added;
    Kept *points;
    int32_t room;
    uint8_t second[8], third[8];
    int32_t count;
    uint8_t unknown_three[0x18];
    Point off;
    uint8_t unknown_four[0xc];
    float longest;
    uint8_t *last;
    uint8_t unknown_five[0x10];
    Point end;
    uint32_t unknown_six;
    Point end_seen;

    enum : uint8_t { IS_NEW = 2 };
    void has_room() {
        if (count < room) return;
        const int32_t more = count + 0x40;
        tell(0x939ac0, &points, more), tell(0x417a20, second, more), tell(0x417a20, third, more);
    }
    Kept &put(const Point &place, const Point &up, float leans) {
        Point looks = off;
        if (!(__builtin_fabsl(leans) < 1e-20f)) tell(0xbfb0b0, &looks, &up, leans);
        Kept &to = points[count];
        to.seen = {kept((Exact)looks.x + place.x), kept((Exact)looks.y + place.y), kept((Exact)looks.z + place.z)};
        to.up = up, to.leans = leans;
        return to;
    }
    void measured(const Point &place) {
        Kept &to = points[count];
        to.so_far = count > 0 ? kept(length_of(from_to((&to)[-1].place, place)) + (&to)[-1].so_far) : 0;
    }
    static Length3 one_long(const Point &a, const Point &b, bool is_z_last) {
        const Exact x = (Exact)b.x - a.x, z = (Exact)b.z - a.z;
        const float y = kept((Exact)b.y - a.y), z_kept = kept(z);
        const Exact length = root(is_z_last ? ((Exact)y * y + x * x) + (Exact)z_kept * z_kept : (z * z_kept + (Exact)y * y) + x * x);
        if (length == 0) return {0, 0, 1};
        const float by = kept(1.0f / length);
        return {x * by, (Exact)y * by, (Exact)z_kept * by};
    }
    bool turns_back(bool is_z_last) const {   // the last step against the one before
        if (count <= 2) return false;
        const Kept *const to = &points[count];
        const Length3 step = one_long(to[-1].place, to[0].place, false), before = one_long(to[-2].place, to[-1].place, is_z_last);
        return (is_z_last ? (step.y * before.y + step.x * before.x) + step.z * before.z : (step.z * before.z + step.y * before.y) + step.x * before.x) < 0;
    }
};
static_assert(sizeof(Kept) == 0x50 && __builtin_offsetof(Kept, up) == 0x30 && __builtin_offsetof(Path, added) == 0x18 && __builtin_offsetof(Path, count) == 0x34);
static_assert(__builtin_offsetof(Path, off) == 0x50 && __builtin_offsetof(Path, last) == 0x6c && __builtin_offsetof(Path, end) == 0x80 && __builtin_offsetof(Path, end_seen) == 0x90);

bool goes_on(Path *self, void *who) {
    Point place, up;
    tell(0x5779b0, who, &place), tell(0x5779f0, who, &up);
    const float leans = of<float>(0x577a70, who);
    const Track track = {of<uint8_t *>(0x561180, who)};
    if (!track.its || !track.shape() || !track.stands()) return false;
    const bool is_new = track.its != of<uint8_t *>(0x939340, self) && tell<uint8_t>(0x93ca20, singleton<void *>(0x47dcb0), track.its);
    const auto *const rail = field<const Track::Rail *>(track.shape(), 0x20), *const other = field<const Track::Rail *>(track.shape(), 0x24);
    if (!rail || !other) return false;
    Standing standing(track);
    standing.rail = rail, standing.other = other;
    const Point end = standing.in_park(standing.middle(track.is_back() ? other->count - 1 : 0), Standing::END);
    if (track.is_steep() && length_of(from_to(end, place)) > track.side()) return false;
    if (track.its != self->last && !is_new) of(0x939e40, self), self->last = track.its;

    self->has_room();
    self->points[self->count].place = place;
    if (self->count > 0 && length_of(from_to(self->points[self->count - 1].place, place)) < 0.1f) return true;   // (not yet far enough)
    self->put(place, up, leans);
    self->measured(place);
    if (self->points[self->count].so_far > self->longest || self->turns_back(false)) return false;
    const uint8_t was = self->flags;
    self->count++, self->added++;
    if (was & Path::IS_NEW) return false;
    if (is_new) self->flags |= Path::IS_NEW;
    return true;
}
bool is_closed(Path *self, void *who) {
    Point up;
    tell(0x5779f0, who, &up);
    const float leans = of<float>(0x577a70, who);
    const Track track = {of<uint8_t *>(0x561180, who)};
    if (!track.its || !track.shape() || !track.stands() || track.its != self->last) return false;
    if (ref_interface<Track::ENDS_ID>(track.its + Track::ENDS)) return false;
    self->has_room();
    const auto *const rail = field<const Track::Rail *>(track.shape(), 0x20), *const other = field<const Track::Rail *>(track.shape(), 0x24);
    if (!rail || !other) return false;
    Standing standing(track);
    standing.rail = rail, standing.other = other;
    const auto end_of = [&](bool is_last) {   // (each rail by its own count)
        const Point &a = other->cuts[is_last ? other->count - 1 : 0].at, &b = rail->cuts[is_last ? rail->count - 1 : 0].at;
        return Point{kept((Exact)kept((Exact)b.x + a.x) * 0.5f), kept((Exact)kept((Exact)b.y + a.y) * 0.5f), kept((Exact)kept((Exact)b.z + a.z) * 0.5f)};
    };
    const Point near_end = standing.in_park(end_of(track.is_back()), Standing::END);
    Point end = standing.in_park(end_of(!track.is_back()), Standing::FAR_END);
    if (track.is_steep()) {   // it goes on straight, as its last part does
        const int32_t next = track.is_back() ? (rail->count - 2 > 0 ? rail->count - 2 : 0) : 1;
        Length3 seen;
        standing.in_park(standing.middle(next), Standing::NEXT, &seen);
        const Point &from = track.is_back() ? end : near_end;
        const float x = kept(seen.x - from.x), y = kept(seen.y - from.y);
        const Exact z = seen.z - from.z;
        const float z_kept = kept(z);
        const Exact length = root((z * z_kept + (Exact)y * y) + (Exact)x * x);
        if (length == 0) up = {0, 0, 1};
        else {
            const float by = kept(1.0f / length);
            up = {kept((Exact)by * x), kept((Exact)y * by), kept((Exact)z_kept * by)};
        }
        const float side = track.side();
        end = {kept((Exact)kept((Exact)up.x * side) + near_end.x), kept((Exact)kept((Exact)up.y * side) + near_end.y), kept((Exact)side * up.z + near_end.z)};
    }

    self->end = end;
    Kept *const to = &self->points[self->count];
    to->place = end;
    if (self->count > 2) {
        const Length3 before = from_to(to[-2].place, to[-1].place);
        if (length_of({kept(before.x), kept(before.y), kept(before.z)}) * 0.25f > length_of(from_to(to[-1].place, end))) return false;
    }
    self->end_seen = self->put(end, up, leans).seen;
    self->measured(end);
    if (self->turns_back(true)) return false;
    self->count++, self->added++;
    return true;
}
bool __thiscall path_goes_on(Path *self, void *who, uint8_t is_at_end) {
    g_repeats_zzd++;
    if ((Exact)self->count >= at<float>(0x10f0c5c) || !who) return false;
    return is_at_end ? is_closed(self, who) : goes_on(self, who);
}

// ---- 0xc41460: a file of one of five versions gone past, part by part, as each says how long it is -------------------------------------------------------
struct PastFile {
    void *file;
    bool is_swapped;   // (its numbers have their high byte first)

    int32_t place() const { return of<int32_t>(0xbe40b0, file); }
    void go(int32_t to) const { tell(0xbe4090, file, to); }
    void past(int32_t many) const { go(place() + many); }
    void read(void *to, uint32_t many) const { tell(0xbe5020, file, to, many); }
    void unread(int32_t numbers) const {
        for (uint32_t left; numbers > 0; numbers--) read(&left, 4);
    }
    int32_t number() const {
        uint32_t got;
        read(&got, 4);
        return is_swapped ? __builtin_bswap32(got) : got;
    }
    int16_t half() const {
        uint16_t got;
        read(&got, 2);
        return is_swapped ? __builtin_bswap16(got) : got;
    }
    int32_t sum(int32_t many) const {
        int32_t all = 0;
        for (; many > 0; many--) all += number();
        return all;
    }
    void past_number(int32_t each = 1) const {
        const int32_t many = number();
        past(many * each);
    }
    void past_half() const {
        const int32_t many = half();
        past(many);
    }
};
constexpr uint32_t RECORD = 20;   // what counts the last parts: eight bytes, the counts, eight more
void past_first_version(const PastFile &file) {
    const int32_t counts = file.sum(2) + 1;
    const int32_t parts = counts - 1 + file.sum(7);
    int32_t last = 0;
    for (int32_t i = 0; i < parts; i++) {
        const int32_t size = file.number();
        if (i != counts) {
            file.past(size);
            continue;
        }
        for (uint32_t left = size > 0 ? (uint32_t)(size - 1) / RECORD + 1 : 0; left; left--) file.past(8), last += file.number(), file.past(8);
    }
    file.past_number(4);
    for (; last > 0; last--) file.past_number();
}
void past_later_versions(const PastFile &file, int32_t version, int32_t extra, int32_t starts) {
    int32_t index = 0, kept_here = 0, kept_apart = 0, counts_at = 0, counts_size = 0, ends = 0;
    // how many there are of a kind, and how many of them are here; the rest are in the second part
    const auto kind = [&](int32_t counts) {
        const int32_t all = file.number(), here = file.number();
        if (version == 5) file.unread(extra);
        for (int32_t i = 0; i < here; i++, index++) {
            const int32_t size = file.number();
            if (index == counts) counts_at = kept_here, counts_size = size;
            kept_here += size;
        }
        const int32_t apart = all - (here > 0 ? here : 0);
        if (apart > 0) kept_apart += file.sum(apart), index += apart;
    };
    for (int i = 0; i < 2; i++) kind(-1);
    const int32_t counts = index + 1;
    for (int i = 0; i < 7; i++) kind(counts);
    if (version == 5) {
        const int32_t from = file.place();
        file.go(file.number() + from);
    }
    file.unread(1);
    const int32_t last_apart = file.sum(file.number());

    int32_t *const last = ((int32_t *(__cdecl *)(uint32_t))0xbcdfd0)(8);
    last[0] = last[1] = 0;
    file.past(counts_at);
    for (uint32_t left = counts_size > 0 ? (uint32_t)(counts_size - 1) / RECORD + 1 : 0; left; left--) file.past(8), last[0] += file.half(), last[1] += file.half(), file.past(8);
    file.past(kept_here - counts_at - counts_size);
    file.past_number(4);
    for (int32_t i = version == 5 ? extra : 1; i > 0; i--) file.past_number(8);
    for (int32_t i = 0; i < last[0]; i++) file.past_number();
    uint8_t filler;
    if (version == 3)
        while (file.place() & 3) file.read(&filler, 1);
    if (version >= 4) ends = file.place(), file.go(starts);
    file.past(kept_apart), file.past(last_apart);
    ((void(__cdecl *)(void *))0xbce010)(last);
    if (version >= 4) file.go(ends);
}
uint32_t __stdcall file_gone_past(void *at_file, uint8_t *is_swapped) {
    g_repeats_zzd++;
    PastFile file = {at_file, false};
    file.go(4);
    uint8_t kind;
    file.read(&kind, 1);
    file.is_swapped = kind & ~2;
    file.go(8);
    const uint32_t version = file.number();
    if (version < 1 || version > 5) {
        ((void(__cdecl *)(uint32_t))0xbdab30)(0xfb1230);
        return 0;
    }
    int32_t starts = 0, extra = 0;
    if (version >= 4) {
        const int32_t to = file.number();
        starts = file.place();
        file.go(to);
    }
    if (version == 5) {
        extra = (uint16_t)file.half(), file.half();
        if (extra) {
            const int32_t from = file.place();
            file.go(file.number() + from);
        }
    }
    for (int i = 0; i < 2; i++)
        for (int32_t left = file.number(); left > 0; left--) file.past_half();
    const int32_t sets = file.number();
    for (int32_t left = sets; left > 0; left--) file.past_half(), file.past_half(), file.past(4), file.past_half();
    if (version == 5) file.past(sets * 8);
    if (version == 1) past_first_version(file);
    else past_later_versions(file, version, extra, starts);
    *is_swapped = file.is_swapped;
    return 1;
}
__attribute__((naked)) void file_gone_past_regs() {   // the file in esi
    __asm__("pushl 4(%%esp)\n\tpushl %%esi\n\tcalll %P0\n\tret $4" : : "i"(&file_gone_past));
}

// ---- 0x9fcda0: the park's lights laid over its ground as pools, seen from straight above, five corners each ----------------------------------------------------
struct Ground {   // the park's squares, each in two halves with the heights of its corners
    struct Square { float heights[4], unknown[2]; };
    uint8_t unknown[4], wide, high, unknown_two[6];
    float from[2], size[2], squares_by[2];
    const Square *squares;

    static const Ground &it() {
        uint8_t *const all = singleton<uint8_t *>(0x40a090);
        if (!(all[0x2c] & 1)) of(0x800860, all);
        return *field<const Ground *>(all, 0x54);
    }
    Exact height_at(float x, float z, bool is_far_corner_last) const {   // (the order is that of the sum in the game)
        const float across = kept(((Exact)x - from[0]) * squares_by[0]), down = kept(((Exact)z - from[1]) * squares_by[1]);
        const float square_x = kept(below(across)), square_z = kept(below(down));
        const int32_t i = whole(square_x), k = whole(square_z);
        if (i < 0 || k < 0 || i >= wide || k >= high) return -32768.0f;
        const float *const its = squares[k * wide + i].heights;
        const Exact dx = (Exact)across - square_x, dz = (Exact)down - square_z, both = dx + dz;
        if (!(both > 1)) return ((1.0f - both) * its[0] + dx * its[1]) + dz * its[2];
        const Exact far_corner = (both - 1.0f) * its[3], one = (1.0f - dx) * its[2], other = (1.0f - dz) * its[1];
        return is_far_corner_last ? (one + other) + far_corner : (far_corner + one) + other;
    }
};
static_assert(__builtin_offsetof(Ground, squares) == 0x24 && sizeof(Ground::Square) == 0x18);
struct Lamp {
    uint32_t kind;
    uint32_t unknown;
    float colour[4], unknown_two[4], shade[4], unknown_three[2];
    Point at;
    uint8_t unknown_four[0x14];
    float reach;
};
static_assert(__builtin_offsetof(Lamp, shade) == 0x28 && __builtin_offsetof(Lamp, at) == 0x40 && __builtin_offsetof(Lamp, reach) == 0x60);
struct LampHeld {
    uint8_t is_on, unknown[3];
    int32_t doing;
    const Lamp *lamp;
    uint8_t unknown_two[0x24];
    bool lights_ground() const { return is_on && lamp->kind == 1 && doing > 0 && doing != 2; }
};
static_assert(sizeof(LampHeld) == 0x30);
struct Lamps {
    uint8_t unknown[0x54];
    const LampHeld *all;
    uint8_t unknown_two[8];
    int32_t count;
    uint8_t unknown_three[0x10];
    float bright;
    uint8_t unknown_four[0x10];
    uint32_t onto, painted;
};
static_assert(__builtin_offsetof(Lamps, count) == 0x60 && __builtin_offsetof(Lamps, bright) == 0x74 && __builtin_offsetof(Lamps, onto) == 0x88);
struct Held {   // counted by those who hold it
    uint32_t *calls;
    uint16_t holders;

    template <class T> T *opened(int32_t bytes) { return ask<T *>(this, 8, 0u, bytes, 0u); }
    void closed() { ask(this, 0xc); }
    void let_go() {
        if (!--holders) ask(this, 0, 1u);
    }
};
struct Corner {
    Point at;
    uint32_t colour;
    float u, v;
};
struct Span {   // one way across a pool: from where to where, how much of its picture that is, and how it fades by the edge of the park
    float from, to, picture_from = 0, picture_to = 1, fades_from = 1, fades_to = 1;

    Span(float middle, float reach, float square, const float (&inside)[2]) : from(kept((Exact)middle - reach)), to(kept((Exact)middle + reach)) {
        if (from < inside[0]) picture_from = kept(((Exact)inside[0] - from) / ((Exact)to - from)), from = inside[0];
        if (to > inside[1]) picture_to = kept(((Exact)inside[1] - from) / ((Exact)to - from)), to = inside[1];
        fades_from = faded(from, square, inside), fades_to = faded(to, square, inside);
    }
    static float faded(float at, float square, const float (&inside)[2]) {
        float by = 1;
        const Exact after = (Exact)at - inside[0], before = (Exact)inside[1] - at;
        if (after < square) by = kept(after / square);
        if (before < square) by = kept(before / square);
        return by;
    }
};
void pool_laid(Corner *to, const Ground &ground, const Lamp &lamp, float bright, const float (&across)[2], const float (&down)[2]) {
    const auto seen = [&](int i) { return ((Exact)lamp.colour[i] + lamp.shade[i]); };
    const float red = kept(seen(0) * bright), blue = kept((Exact)kept(seen(2)) * bright);
    const Exact green = seen(1) * bright;
    const float colour[3] = {red > 1 ? 1 : red, green > 1 ? 1 : kept(green), blue > 1 ? 1 : blue};
    const Span x(lamp.at.x, lamp.reach, ground.size[0], across), z(lamp.at.z, lamp.reach, ground.size[1], down);
    const auto corner = [&](float at_x, float at_z, float fade_x, float fade_z, float u, float v, bool order) {
        const Exact height = ground.height_at(at_x, at_z, order);
        Exact off = __builtin_fabsl(lamp.at.y - height) / lamp.reach;
        if (off > 1) off = 1;
        const Exact squared = off * off, shown = ((1.0f - squared * squared) / ((squared * 3.0f + off) + 1.0f)) * (fade_x < fade_z ? fade_x : fade_z);
        const auto part = [](Exact of_one) { return (uint32_t)whole(of_one * 255.0f); };
        const uint32_t made = ((part(lamp.colour[3]) << 8 | part(kept(shown * colour[0]))) << 8 | part(kept(shown * colour[1]))) << 8 | part(shown * colour[2]);
        *to++ = {{at_x, kept(height), at_z}, made, u, v};
    };
    corner(x.from, z.to, x.fades_from, z.fades_to, x.picture_from, z.picture_to, true);
    corner(x.to, z.to, x.fades_to, z.fades_to, x.picture_to, z.picture_to, false);
    corner(x.from, z.from, x.fades_from, z.fades_from, x.picture_from, z.picture_from, false);
    corner(x.to, z.from, x.fades_to, z.fades_from, x.picture_to, z.picture_from, false);
    const auto half_way = [](float a, float b) { return kept(((Exact)a + b) * 0.5f); };
    corner(half_way(x.from, x.to), half_way(z.from, z.to), x.fades_to, z.fades_from, half_way(x.picture_from, x.picture_to), half_way(z.picture_from, z.picture_to), true);
}
void __fastcall lamps_laid(const Lamps *self) {
    g_repeats_zzd++;
    void *const to = at<void *>(0x13d0db8);
    ask(to, 0xc8, self->onto);
    ask(to, 0x3c, 0u, 0u, 7u, 0xff000000u, 1.0f, 0u);
    ask(to, 0x34);
    ask(to, 0xb8, 0u, (void *)0x10f2fa0);

    const Ground &ground = Ground::it();   // all of it, from high above
    const float wide = kept((Exact)ground.wide * ground.size[0]), high = kept((Exact)ground.high * ground.size[1]);
    const float left = ground.from[0], top = ground.from[1], right = kept((Exact)left + wide), bottom = kept((Exact)top + high);
    Matrix4 sees, stands;
    tell(0x4664e0, &sees, 1.0f, 1000.0f, wide, high);
    ask(to, 0xb8, 2u, &sees);
    const float x = kept(((Exact)right + left) * 0.5f), z = kept(((Exact)bottom + top) * 0.5f);
    const Point eye = {x, 500, z}, middle = {x, 0, z}, up = {0, 0, 1};
    ((void(__fastcall *)(Matrix4 *, const Point *, const Point *, const Point *))0x466660)(&stands, &eye, &middle, &up);
    ask(to, 0xb8, 1u, &stands);

    int32_t many = 0;
    for (int32_t i = 0; i < self->count; i++) many += self->all[i].lights_ground();
    if (many > 0) {
        enum : uint32_t { CORNER_PARTS = 0x1201, OFTEN_CHANGED = 3, TRIANGLES = 3 };
        Held *const corners = ((Held * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(many * 5, CORNER_PARTS, OFTEN_CHANGED);
        Corner *const put = corners->opened<Corner>(many * 5);
        if (put) {
            const float bright = at(0x10edb90) ? kept((Exact)self->bright * 0.5f) : self->bright;
            const Exact edge_x = (Exact)ground.size[0] * 0.05f, edge_z = (Exact)ground.size[1] * 0.05f;
            const float across[2] = {kept(edge_x + left), kept(right - edge_x)}, down[2] = {kept(edge_z + top), kept(bottom - edge_z)};
            Corner *next = put;
            for (int32_t i = 0; i < self->count; i++)
                if (self->all[i].lights_ground()) pool_laid(next, ground, *self->all[i].lamp, bright, across, down), next += 5;
            corners->closed();
        }
        Held *const order = ((Held * (__fastcall *)(int32_t, uint32_t))0xbffb60)(many * 12, OFTEN_CHANGED);
        uint16_t *const which = order->opened<uint16_t>(many * 12);
        if (which) {
            static const uint8_t FOUR_TRIANGLES[12] = {0, 1, 4, 1, 3, 4, 3, 2, 4, 2, 0, 4};
            for (int32_t i = 0; i < many * 12; i++) which[i] = (uint16_t)(i / 12 * 5 + FOUR_TRIANGLES[i % 12]);
            order->closed();
        }
        if (put && which) {
            ask(to, 0xac, self->painted, at(0x13d0e34));
            Held *const all = ((Held * (__fastcall *)(uint32_t, Held *, Held *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(TRIANGLES, corners, order, 0x40000000, 0, 0, 0, 0, 0, 0);
            ask(at<void *>(0x13d0db8), 0x44, all);
            if (!--all->holders) ask(all, 4);
        }
        corners->let_go(), order->let_go();
    }
    ask(to, 0x50);
    ask(to, 0xc8, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x939ee0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZD::PathGoesOn", 0x939ee0, first_0x939ee0, (&path_goes_on), &g_repeats_zzd);
static const uint8_t first_0xc41460[] = {0x83, 0xec, 0x54, 0x53, 0x55, 0x6a, 0x04, 0x8b, 0xce, 0xe8, 0x22, 0x2c, 0xfa, 0xff};
REWRITE("RepeatsZZD::FileGonePast", 0xc41460, first_0xc41460, (&file_gone_past_regs), &g_repeats_zzd);
static const uint8_t first_0x9fcda0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZD::LampsLaid", 0x9fcda0, first_0x9fcda0, (&lamps_laid), &g_repeats_zzd);
