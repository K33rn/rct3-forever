// Drops of water drawn as small pictures, and a strip of pages on the screen with the paths between them (tested by tools/equiv/tests/repeats_zzzzzzzzp.inc).
#include "card_buffers.h"
#include "drawn_alike.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzp;

enum : uint32_t { ALL_THERE_IS = 0x40000000, GAME = 0x12f018c };
void triangles_drawn(void *device, void *corners, void *numbers) {
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, numbers, ALL_THERE_IS, 0, 0, 0, 0, 0, 0);
    ask(device, 0x44, shape);
    if (!--field<uint16_t>(shape, 4)) ask(shape, 4);
}

// ---- 0x950f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Vec { Exact x, y, z; };   // (what of it is kept as a float is so where it is made)
struct Drop {
    Place at;
    uint32_t unknown;
    Place way;
    uint32_t unknown_two[3];
    float size;
    uint32_t unknown_three;
    float turn, unknown_four, lasts, age;
    uint32_t kind;
    float stretch;
    uint32_t is_dense;
    float spreads, high, deep;
    uint32_t unknown_five[5];
    uint32_t colour, what;
    uint8_t is_by_its_way;
    uint8_t unknown_six[0xb];
};
static_assert(sizeof(Drop) == 0x80 && __builtin_offsetof(Drop, size) == 0x28 && __builtin_offsetof(Drop, kind) == 0x40 && __builtin_offsetof(Drop, colour) == 0x6c && __builtin_offsetof(Drop, is_by_its_way) == 0x74);
struct Drops {
    const Drop *all;
    int32_t count;
};
struct Square { float left, top, right, bottom; };   // of the picture
struct Drawer {
    uint8_t unknown[0x10];
    Square pictures[20];
    uint8_t unknown_two[0x84];
    uint32_t drawn_with;
    uint8_t unknown_three[0x10];
    uint32_t red, green, blue;
};
static_assert(__builtin_offsetof(Drawer, drawn_with) == 0x1d4 && __builtin_offsetof(Drawer, red) == 0x1e8);
struct DropCorner {
    float x, y, z;
    uint32_t colour;
    float u, v;
};
uint32_t colour_of(float red, float green, float blue, float shows) {
    uint32_t to;
    return *((const uint32_t *(__thiscall *)(uint32_t *, float, float, float, float))0x402c40)(&to, red, green, blue, shows);
}
float at_most_one(Exact v) { const float its = kept(v); return its > 1 ? 1 : its; }
Exact part(uint32_t colour, int which) { return (Exact)(int32_t)(colour >> which * 8 & 0xff); }   // blue, green, red
Exact length_of(const Vec &v) { return root(squared<201>(v.x, v.y, v.z)); }

struct Light {   // of the weather, as it is and brightened
    uint32_t plain, bright;

    static uint32_t byte(Exact v) { return (uint32_t)whole(v * 255.0f); }
    Light() {
        enum : uint32_t { WEATHER = 0x1103b6c, RED = 0x130, GREEN = 0x134, BLUE = 0x138, STRONG = 0x13c };
        const uint8_t *const its = at<const uint8_t *>(WEATHER);
        const auto channel = [its](uint32_t which) { return byte(*(const float *)(its + which)); };
        plain = ((channel(STRONG) << 8 | channel(RED)) << 8 | channel(GREEN)) << 8 | channel(BLUE);
        bright = plain;
        for (int i = 2; i >= 0; i--) bright = (bright & ~(0xffu << i * 8)) | byte(raised(part(bright, i) * (1 / 255.0f), 0.5L)) << i * 8;
    }
    float lit(int which, float more) const { return at_most_one(part(plain, which) * (1 / 255.0f) + more); }
};
enum : uint32_t { FOAM = 0, MIST = 1, MIST_TOO = 2, TINTED = 3, TINTED_TOO = 4, AS_SET = 5, AS_SET_LAST = 7, LIT = 8, PALE = 9, LIT_MORE = 0xa, GREY = 0xb, GREY_LAST = 0xd, MIST_LATE = 0xe, MIST_LAST = 0xf, BLUISH = 0x10, BLUISH_LAST = 0x12 };
// how strongly it shows: it comes and goes as it ages, and is thinner where it has spread
float shown_now(const Drop &drop) {
    const float now = at_most_one((1.0f - __builtin_fabsl((Exact)drop.age / drop.lasts - 0.600000024f) * 2) * 3.0f);
    const float shows = now >= 0 ? now : 0;
    if (!(drop.spreads > 0)) return shows;
    const Exact spread = (Exact)drop.size / drop.spreads * 0.00999999978f + 1.0f;
    return kept(shows / (spread * spread));
}
// (one of a kind that is not known is given the colour of the one before)
void coloured(uint32_t &colour, const Drawer &self, const Light &light, const Drop &drop, float shows) {
    const float out = at_most_one(__builtin_fabsl((Exact)drop.at.y - drop.high) / drop.deep), near_it = out > 0 ? out : 0;
    switch (drop.kind) {
    case FOAM: case MIST: colour = colour_of(0.949999988f, 0.949999988f, 1, shows); break;
    case MIST_TOO: case MIST_LATE: case MIST_LAST: colour = (uint32_t)whole((Exact)shows * 255.0f) << 24 | 0xccccff; break;
    case TINTED: case TINTED_TOO: {
        const Exact its = 1.0f - (Exact)near_it;
        const auto mixed = [&](int which) { return kept((part(drop.colour, which) * its + part(light.bright, which) * near_it) * (1 / 255.0f)); };
        colour = colour_of(mixed(2), mixed(1), mixed(0), drop.is_dense ? shows : kept((Exact)shows * 0.300000012f));
        break;
    }
    case AS_SET: case AS_SET + 1: case AS_SET_LAST: {
        enum : uint32_t { COLOUR_OF = 0x402c40 };
        uint32_t to;
        colour = *tell<const uint32_t *>(COLOUR_OF, &to, self.red, self.green, self.blue, kept((Exact)shows * 0.600000024f));
        break;
    }
    case LIT: colour = colour_of(light.lit(2, 0.200000003f), light.lit(1, 0.200000003f), light.lit(0, 0.25f), kept((Exact)shows * 0.300000012f)); break;
    case PALE: colour = colour_of(light.lit(2, 0.0500000007f), light.lit(1, 0.0500000007f), light.lit(0, 0.0625f), kept((Exact)shows * 0.300000012f)); break;
    case LIT_MORE: colour = colour_of(0.800000012f, 0.800000012f, 0.800000012f, kept((Exact)shows * 0.800000012f)); break;
    case GREY: case GREY + 1: case GREY_LAST: colour = colour_of(0.5f, 0.5f, 0.5f, kept((Exact)shows * 0.5f)); break;
    case BLUISH: case BLUISH + 1: case BLUISH_LAST: colour = colour_of(0.800000012f, 0.800000012f, 1, shows); break;
    }
}
struct Facing { Vec side, up; };   // the two ways a picture is spread
Facing facing(const Place &look) {   // whoever looks that way
    const float flat = kept((Exact)look.y * 0.0f), level = kept((Exact)look.x * 0.0f - (Exact)look.z * 0.0f);
    Vec side = {(Exact)look.z - flat, level, (Exact)flat - look.x};
    const float deep = kept(side.z);
    Vec up = {side.z * look.y - (Exact)level * look.z, side.x * look.z - (Exact)deep * look.x, kept((Exact)level * look.x - side.x * look.y)};
    side.z = deep;
    const auto made_one_long = [](Vec &v) {
        const Exact length = length_of(v);
        if (length == 0) return (void)(v.z = 1);
        const Exact by = 1.0f / length;
        v = {v.x * by, v.y * by, v.z * by};
    };
    made_one_long(side), made_one_long(up);
    return {{kept(side.x), kept(side.y), kept(side.z)}, {kept(up.x), kept(up.y), kept(up.z)}};
}
Facing facing_its_way(const Place &way) {
    Vec side = {0, 0, 1};
    const Exact length = root(squared<12>((Exact)way.x, (Exact)way.y, (Exact)way.z));
    if (length != 0) {
        const float by = kept(1.0f / length);
        side = {(Exact)by * way.x, (Exact)by * way.y, (Exact)by * way.z};
    }
    const float flat = kept(side.y * 0.0f);
    const Vec across = {kept(side.y * 0.0f - side.z), kept(side.z * 0.0f - side.x * 0.0f), side.x - flat};
    const float deep = kept(across.z);
    Vec up = {0, 0, 1};
    const Exact long_now = root(across.z * deep + across.y * across.y + across.x * across.x);
    if (long_now != 0) {
        const float by = kept(1.0f / long_now);
        up = {kept(by * across.x), by * across.y, kept((Exact)by * deep)};
    }
    return {{kept(side.x), kept(side.y), kept(side.z)}, up};
}
DropCorner corner_at(const Vec &at, uint32_t colour, float u, float v) { return {kept(at.x), kept(at.y), kept(at.z), colour, u, v}; }
// a round one, turned about the way one looks
void turned_drop(DropCorner *to, const Drop &drop, const Square &its, const Facing &spread, uint32_t colour) {
    const float along = kept(cosine(drop.turn) * drop.size);
    const Exact over = sine(drop.turn) * drop.size;
    const float back = kept(-over);
    const Vec &side = spread.side, &up = spread.up;
    const auto corner = [&](Exact by_side, Exact by_up, float u, float v) {
        return corner_at({up.x * by_up + kept(side.x * by_side) + drop.at.x, (Exact)kept((Exact)kept(side.y * by_side) + kept(up.y * by_up)) + drop.at.y,
                          (Exact)kept((Exact)kept(side.z * by_side) + kept(up.z * by_up)) + drop.at.z}, colour, u, v);
    };
    const float both = kept((Exact)back + along), less = kept(over - along);
    to[0] = corner((Exact)back - along, (Exact)along - over, its.left, its.top);
    to[1] = corner((Exact)back + along, (Exact)along + over, its.right, its.top);
    to[2] = corner(-both, -((Exact)along + over), its.left, its.bottom);
    const Exact by_side = (Exact)along - back;
    to[3] = corner_at({(Exact)kept(side.x * by_side + kept((over - along) * up.x)) + drop.at.x, (Exact)kept(kept(side.y * by_side) + up.y * less) + drop.at.y,
                       kept(side.z * by_side) + up.z * less + drop.at.z}, colour, its.right, its.bottom);
}
// one stretched along its way, fainter behind
void long_drop(DropCorner *to, const Drop &drop, const Square &its, const Facing &spread, const Place &look, uint32_t colour) {
    Place along, wide;
    Exact wide_z, reach;
    const Place &way = drop.way;
    if (drop.is_by_its_way) {
        along = {kept(spread.side.x), kept(spread.side.y), kept(spread.side.z)}, wide = {kept(spread.up.x), kept(spread.up.y), 0}, wide_z = spread.up.z;
        reach = root(squared<12>((Exact)way.x, (Exact)way.y, (Exact)way.z)) * drop.stretch;
    } else {
        wide = {kept((Exact)way.z * look.y - (Exact)way.y * look.z), kept((Exact)way.x * look.z - (Exact)look.x * way.z), kept((Exact)way.y * look.x - (Exact)way.x * look.y)};
        if (wide.x == 0 && wide.y == 0 && wide.z == 0) wide.y = 1, wide_z = 0;
        else {
            const Exact length = length_of({wide.x, wide.y, wide.z});
            if (length == 0) wide_z = 1;
            else {
                const Exact by = 1.0f / length;
                wide.x = kept(wide.x * by), wide.y = kept(wide.y * by), wide_z = wide.z * by;
            }
        }
        const Vec over = {(Exact)wide.y * look.z - wide_z * look.y, wide_z * look.x - (Exact)wide.x * look.z, (Exact)wide.x * look.y - (Exact)wide.y * look.x};
        along = {kept(over.x), kept(over.y), kept(over.z)};
        reach = summed<210>(over.x * way.x, over.y * way.y, over.z * way.z) * drop.stretch;
        if (drop.stretch < 0) reach = -reach;
    }
    const float reaches = kept(reach);
    wide.x = kept((Exact)wide.x * drop.size), wide.y = kept((Exact)wide.y * drop.size), wide_z = wide_z * drop.size;
    const Exact near_end = drop.size, far_end = (Exact)reaches + drop.size;
    const bool is_ahead = drop.stretch > 0;
    const uint32_t faint = colour & 0xffffff;
    const auto corner = [&](int ahead, int side, uint32_t its_colour, float u, float v) {
        const Exact by = (ahead > 0) == is_ahead ? far_end : near_end;
        const Exact x = (Exact)drop.at.x + along.x * by * ahead, y = (Exact)drop.at.y + (Exact)kept(along.y * by) * ahead;
        const float z = kept((Exact)drop.at.z + (Exact)kept(along.z * by) * ahead);
        return corner_at({x + (Exact)wide.x * side, y + (Exact)wide.y * side, z + wide_z * side}, its_colour, u, v);
    };
    to[0] = corner(-1, 1, faint, its.right, its.top);
    to[1] = corner(1, 1, colour, its.left, its.top);
    to[2] = corner(-1, -1, faint, its.right, its.bottom);
    to[3] = corner(1, -1, colour, its.left, its.bottom);
}
void __fastcall drops_drawn(Drawer *self, uint32_t, const Drops *drops, uint32_t picture, const Place *look, uint32_t what) {
    g_repeats_zzzzzzzzp++;
    enum : int32_t { AT_ONCE = 0x3fff };
    static constexpr uint8_t TWO_TRIANGLES[] = {0, 1, 2, 2, 1, 3};
    const Facing to_looker = facing(*look);
    const Light light;
    for (int32_t start = 0; start < drops->count; start += AT_ONCE) {
        const int32_t end = drops->count - start < AT_ONCE ? drops->count : start + AT_ONCE;
        uint32_t colour = Light::byte(*(const float *)(at<const uint8_t *>(0x1103b6c) + 0x138));
        int32_t shown = 0;
        void *const corners = card_vertices((end - start) * 4, 0x1201);
        if (DropCorner *to = card_opened<DropCorner>(corners, (end - start) * 4)) {
            for (const Drop *drop = drops->all + start; drop < drops->all + end; drop++) {
                if (drop->what != what) continue;
                coloured(colour, *self, light, *drop, shown_now(*drop));
                const Square &its = self->pictures[drop->kind];
                const Facing spread = drop->is_by_its_way ? facing_its_way(drop->way) : to_looker;
                if (drop->stretch > -9.99999997e-07f && drop->stretch < 9.99999997e-07f) turned_drop(to, *drop, its, spread, colour);
                else long_drop(to, *drop, its, spread, *look, colour);
                to += 4, shown++;
            }
            card_closed(corners);
        }
        if (shown > 0) {
            void *const numbers = card_numbers(shown * 6);
            if (uint16_t *to = card_opened<uint16_t>(numbers, shown * 6)) {
                for (int32_t i = 0; i < shown; i++)
                    for (const uint8_t corner : TWO_TRIANGLES) *to++ = (uint16_t)(i * 4 + corner);
                card_closed(numbers);
                void *const device = at<void *>(SCREEN);
                const uint32_t with = self->drawn_with, its_picture = picture;
                uint32_t how[8];
                uint8_t none;
                const auto n = &none;
                ask(device, 0xb0, with, tell(0x431070, how, &its_picture, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n));
                triangles_drawn(device, corners, numbers);
            }
            card_dropped(numbers);
        }
        card_dropped(corners);
    }
}

// ---- 0x9148a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot { float x, y; };
struct Page {   // on the strip, with the path that leads to it
    uint32_t unknown;
    Spot at;
    uint32_t unknown_two[2];
    const Spot *corners;
    uint32_t unknown_three[4];
    float time;
    uint32_t unknown_four[5];
    Spot way;
    uint32_t unknown_five;
    float moves, shows;
    uint32_t unknown_six[12];
    uint32_t has_path, unknown_seven;
    const Spot *path;
    uint32_t unknown_eight;
    int32_t path_count;
};
static_assert(sizeof(Page) == 0x98 && __builtin_offsetof(Page, corners) == 0x14 && __builtin_offsetof(Page, time) == 0x28 && __builtin_offsetof(Page, moves) == 0x4c && __builtin_offsetof(Page, has_path) == 0x84 && __builtin_offsetof(Page, path) == 0x8c);
struct Strip {
    uint8_t unknown[0x24];
    uint32_t chosen, unknown_two;
    enum : uint32_t { PLAIN = 0, BY_ITSELF = 1 };
    uint32_t how;
    const Spot *from;      // of the picture, for each corner
    uint32_t unknown_three;
    const Spot *from_too;
};
static_assert(__builtin_offsetof(Strip, how) == 0x2c && __builtin_offsetof(Strip, from_too) == 0x38);
struct PageCorner {
    float x, y, z, w;
    uint32_t colour;
    Spot from, from_too;
    float bent, zero;
    float across;
    uint32_t zero_too;
    float bent_less, down;
};
static_assert(sizeof(PageCorner) == 0x3c && __builtin_offsetof(PageCorner, across) == 0x2c && __builtin_offsetof(PageCorner, down) == 0x38);
enum : uint32_t { CORNERS = 0x10f0b40, STARTS = 0x10f0b44, TAKES = 0x10f0b48, BENT = 0x10f0b8c };
struct Across {   // the part of the screen it is shown in
    float left, top, wide, high;

    explicit Across(void *device) {
        int32_t its[4];
        ask(device, 0xc0, its);
        left = kept((Exact)its[0] - 0.5f), top = kept((Exact)its[1] - 0.5f);
        wide = kept((Exact)its[2] + left - left), high = kept((Exact)its[3] + top - top);
    }
    PageCorner corner(Exact x, Exact down, Spot moved, uint32_t colour, Spot from, Spot from_too, float bent, float bent_less) const {
        const Exact y = 1.0f - down;
        return {kept(x * wide + left + moved.x), kept(y * high + top + moved.y), 0.5f, 1, colour, from, from_too, bent, 0, kept(x), 0, bent_less, kept(y)};
    }
};
// the picture of a path ends in its first and its last two corners; what lies between is halfway
Spot path_from(const Spot *all, int32_t i, int32_t count) {
    if (i < 2) return all[i];
    if (i == count - 2) return all[2];
    if (i == count - 1) return all[3];
    const int side = i % 2;
    return {all[side].x, kept(((Exact)all[side].y - all[side + 2].y) * 0.5f)};
}
PageCorner *path_laid(PageCorner *to, const Strip &self, const Page &page, const Across &screen) {
    for (int32_t i = 0; i < page.path_count; i++) {
        const Exact takes = (Exact)at<float>(TAKES) + at<float>(STARTS) - at<float>(STARTS), now = ((Exact)page.time - at<float>(STARTS)) / takes;
        const int32_t first = 3 - whole(now * -3.0f), last = 5 - whole(now * -11.0f), half = i / 2;
        const Exact shows = half < first ? 1.0L : half > last ? 0.0L : 1.0f - ((Exact)half - first) / ((Exact)last - first);   // (it goes from its end)
        uint32_t strong = (uint32_t)whole((Exact)page.shows * 0.75f * 255.0f) & 0xff;
        if (shows < 1) strong = (uint32_t)whole((Exact)(int32_t)strong * shows * (1 / 255.0f) * 255.0f);
        const Exact bent = (Exact)at<float>(BENT) * shows;
        *to++ = screen.corner(page.path[i].x, page.path[i].y, {0, 0}, strong << 24, path_from(self.from, i, page.path_count), path_from(self.from_too, i, page.path_count), kept(-bent), kept(bent * 0.75f));
    }
    return to;
}
PageCorner *page_laid(PageCorner *to, const Strip &self, const Page &page, const Across &screen, bool is_chosen) {
    const uint32_t colour = (uint32_t)whole((Exact)page.shows * 255.0f) << 24 | (is_chosen ? 0x262626 : 0x0c0c0c);
    for (int32_t i = 0; i < at<int32_t>(CORNERS); i++) {
        Spot moved = {0, 0};
        if (i == 2 || i == 3) moved = {kept((Exact)kept(-(Exact)page.way.x * page.moves) * screen.wide), kept(-(Exact)page.way.y * page.moves * screen.wide)};
        *to++ = screen.corner((Exact)page.corners[i].x + page.at.x, (Exact)page.corners[i].y + page.at.y, moved, colour, self.from[i], self.from_too[i], -at<float>(BENT), at<float>(BENT));
    }
    return to;
}
void *strip_format() {   // how a corner of it is made up
    struct Part { uint8_t type, use, which, unknown; };
    const Part parts[] = {{3, 9, 0, 0}, {4, 0xa, 0, 0}, {1, 5, 0, 0}, {1, 5, 1, 0}, {2, 5, 2, 0}, {2, 5, 3, 0}};
    void *made;
    return *((void *const *(__fastcall *)(void **, const Part *, uint32_t))0xbd95b0)(&made, parts, 6);
}
void shown_plain(void *device, uint32_t picture) {
    enum : uint32_t { VIEW = 0xdc, TEXTURES = 0x133a380, ITS_OWN = 0x1f8 };
    const uint32_t scene = of<uint32_t>(0x941010, called<void *>(0x436770)), behind = of<uint32_t>(0x4828b0, in<void *>(at<void *>(GAME), VIEW)), own = in<uint32_t>(at<void *>(TEXTURES), ITS_OWN);
    float still[16];
    for (int i = 0; i < 16; i++) still[i] = i % 5 ? 0 : 1;
    uint32_t how[0x18];
    uint8_t none;
    const auto n = &none;
    ask(device, 0xb0, picture, tell(0x9143c0, how, &scene, &behind, &own, still, n, n, n, n, n, n, n, n, n, n, n, n));
}
void __fastcall strip_shown(const Strip *self, uint32_t, const Page *const *pages, int32_t count, uint32_t picture) {
    g_repeats_zzzzzzzzp++;
    enum : uint32_t { LAYER = 0xa4, TURNED_OVER = 5 };
    if (count <= 0) return;
    void *const device = at<void *>(SCREEN);
    int32_t on_paths = 0, number_count = count * 6;
    for (int32_t i = 0; i < count; i++)
        if (const int32_t its = (*pages)[i].path_count) on_paths += its, number_count += its * 3 - 6;
    const int32_t corner_count = at<int32_t>(CORNERS) * count + on_paths;
    void *const corners = ((void *(__fastcall *)(int32_t, uint32_t, void *))0xbec370)(corner_count, 3, strip_format());
    const PageCorner *const begun = card_opened<PageCorner>(corners, corner_count);
    if (PageCorner *to = const_cast<PageCorner *>(begun)) {
        const Across screen(device);
        for (int32_t i = 0; i < count; i++) to = path_laid(to, *self, (*pages)[i], screen);
        for (int32_t i = 0; i < count; i++) to = page_laid(to, *self, (*pages)[i], screen, picture == self->chosen);
        card_closed(corners);
    }
    void *const numbers = card_numbers(number_count);
    uint16_t *const numbered = card_opened<uint16_t>(numbers, number_count);
    if (uint16_t *to = numbered) {
        const auto square = [&to](int32_t first) {
            static constexpr uint8_t ITS[] = {0, 1, 2, 1, 3, 2};
            for (const uint8_t corner : ITS) *to++ = (uint16_t)(first + corner);
        };
        int32_t first = 0;
        for (int32_t i = 0; i < count; i++) {
            for (int32_t k = 0; k < (*pages)[i].path_count - 2; k += 2) square(first), first += 2;
            if ((*pages)[i].has_path) first += 2;
        }
        for (int32_t i = 0; i < count; i++) square(on_paths + i * 4);
        card_closed(numbers);
    }
    if (begun && numbered) {
        if (self->how == Strip::PLAIN) shown_plain(device, picture);
        else if (self->how == Strip::BY_ITSELF) of(0x4823c0, called<void *>(0x481560)), ask(device, LAYER, (uint32_t)TURNED_OVER, 2u);
        triangles_drawn(device, corners, numbers);
    }
    card_dropped(corners), card_dropped(numbers);
    if (self->how == Strip::BY_ITSELF) ask(device, LAYER, (uint32_t)TURNED_OVER, 3u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x950f30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x03, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZZP::DropsDrawn", 0x950f30, first_0x950f30, (&drops_drawn), &g_repeats_zzzzzzzzp);
static const uint8_t first_0x9148a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZP::StripShown", 0x9148a0, first_0x9148a0, (&strip_shown), &g_repeats_zzzzzzzzp);
