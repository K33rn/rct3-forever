// A piece of track checked where it would be built, a guest who looks at what the stalls have, a click on the land or the water, a window's words with
// their shade, a picture of one's own brought in, a scenery item's shades (tested by tools/equiv/tests/repeats_zzzzzzzb.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzb;

// ---- 0x4ff730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t steps_up(float height) {   // in the land's steps, the next whole one
    const float steps = kept((Exact)at<float>(0x1106d08) * height);
    Exact level = steps;
    __asm__("frndint" : "+t"(level));
    return whole(kept(steps <= level ? level : level + 1.0f));
}
bool is_on_land(int32_t x, int32_t z) { return x >= 0 && x < grid_known()[ACROSS] && z >= 0 && z < grid_known()[ALONG]; }
uint8_t __thiscall piece_tried(uint8_t *self, uint8_t is_other_end) {   // how it lies on the land and the water, and what is at its ends
    g_repeats_zzzzzzzb++;
    enum : uint32_t { WHAT = 0xc4, PIECE_IS = 0xc8, OF_RIDE = 0xcc, X = 0xd0, LOWEST = 0xd4, HIGHEST = 0xd8, Z = 0xdc, END_X = 0xe0, END_TURN = 0xe4, END_Z = 0xe8, LAND_LOW = 0xec, LAND_HIGH = 0xf0, IS_WET = 0xf4, WET_LOW = 0xf8, WET_HIGH = 0xfc, LOOKS_AT = 0x100,
                      TRIED = 0x104, OVER_WATER = 0x108, ON_WATER = 0x10c, JUST_OVER = 0x110, LITTLE_OVER = 0x114, ON_LAND = 0x118, IS_STATION = 0x170, IS_SPECIAL = 0x174, EACH_KIND = 0x178 };
    enum What : uint32_t { ITS_PIECE = 0x40, ITS_X = 0x64, ITS_Z = 0x68, ITS_HEIGHT = 0x6c, ITS_RIDE = 0x94, IS_BARRED = 0xd4, IS_MIRRORED = 0x190 };
    enum : uint32_t { SHAPE = 0x9c, BUILDER = 0xac, SHAPE_WIDE = 0x10, SHAPE_DEEP = 0x14, KIND = 0x10 };
    const auto number = [self](uint32_t which) -> int32_t & { return in<int32_t>(self, which); };
    const auto what = [self] { return in<uint8_t *>(self, WHAT); };
    const auto piece = [self] { return in<void *>(self, PIECE_IS); };
    if (what()[IS_BARRED]) return 0;
    in(self, PIECE_IS) = ask(what() + ITS_PIECE, 0x94);
    if (!piece()) return 0;
    uint8_t *const ride = reference(what(), ITS_RIDE).its<ATTRACTION>();
    in<uint8_t *>(self, OF_RIDE) = ride;
    void *const shape = ride ? in<void *>(ride, SHAPE) : nullptr;
    if (!shape) return 0;
    number(X) = in<int32_t>(what(), ITS_X), number(Z) = in<int32_t>(what(), ITS_Z);
    int32_t high, low;
    tell(0x8386a0, shape, &high, &low);
    number(HIGHEST) = in<int32_t>(what(), ITS_HEIGHT) + high;
    number(LOWEST) = in<int32_t>(what(), ITS_HEIGHT) + low;
    self[IS_WET] = 0;
    number(WET_HIGH) = 0, number(WET_LOW) = 0;
    for (int32_t x = 0; x < in<int32_t>(shape, SHAPE_WIDE); x++)
        for (int32_t z = 0; z < in<int32_t>(shape, SHAPE_DEEP); z++) {
            float from, to;
            tell(0x8bcf80, grid_known(), (uint32_t)(uint8_t)(number(X) + x), (uint32_t)(uint8_t)(number(Z) + z), &from, &to);
            const int32_t land_from = steps_up(from), land_to = steps_up(to);
            const bool is_first = !x && !z;
            if (is_first || land_from < number(LAND_LOW)) number(LAND_LOW) = land_from;
            if (is_first || land_to > number(LAND_HIGH)) number(LAND_HIGH) = land_to;
            const int32_t here_x = number(X) + x, here_z = number(Z) + z;
            if (!tell<uint8_t>(0x93da00, called<void *>(0x436770), here_x, here_z, &from, &to)) continue;
            const int32_t wet_from = steps_up(from), wet_to = steps_up(to);
            const bool was_wet = self[IS_WET];
            if (!was_wet || wet_from < number(WET_LOW)) number(WET_LOW) = wet_from;
            if (!was_wet || wet_to > number(WET_HIGH)) number(WET_HIGH) = wet_to;
            self[IS_WET] = 1;
        }
    struct End {
        uint32_t room[0x10];
        End(uint8_t *self, bool is_turned) {   // one end of the piece or the other
            of(0xbc51e0, this);
            const uint32_t is_mirrored = in<uint8_t *>(self, WHAT)[IS_MIRRORED];
            void *const builder = in<void *>(in<void *>(self, OF_RIDE), BUILDER);
            tell(0xbc9430, in<void *>(self, PIECE_IS), of(0x59a2d0, builder), is_turned ^ is_mirrored, is_mirrored, this, 0u);
            tell(0xbc53d0, this, in(self, X), in(self, Z), in(self, HIGHEST));
        }
        int32_t x() { return of<int32_t>(0xbc5420, this); }
        uint32_t turn() { return of(0xbc5480, this); }
        int32_t z() { return of<int32_t>(0xbc5450, this); }
    };
    static_assert(sizeof(End) == 0x40);
    End end(self, !is_other_end);
    number(END_X) = end.x();
    in(self, END_TURN) = end.turn();
    number(END_Z) = end.z();
    End other(self, is_other_end != 0);
    const int32_t other_x = other.x();
    other.turn();
    const int32_t other_z = other.z();
    number(TRIED)++;
    in<int32_t *>(self, EACH_KIND)[in(piece(), KIND)]++;
    const int32_t height = number(HIGHEST);
    if (height == number(LAND_HIGH)) number(ON_LAND)++;
    if (self[IS_WET] && height >= number(WET_HIGH)) {
        const int32_t water = number(WET_HIGH);
        number(OVER_WATER)++;
        if (height == water) number(ON_WATER)++;
        else if (height == water + 1) number(JUST_OVER)++;
        if (height <= water + 8) number(LITTLE_OVER)++;
    }
    const auto looked_at = [self](int32_t x, int32_t z) { if (is_on_land(x, z)) tell(0x48c620, called<void *>(0x44cc40), x, z, self); };
    enum Looks : uint32_t { AT_END, BESIDE, AT_BOTH };
    number(LOOKS_AT) = AT_END;
    looked_at(number(END_X), number(END_Z));
    tell(0x4fe790, self, number(END_X), number(END_Z));
    if (number(LAND_LOW) <= number(HIGHEST)) {
        static const struct { int32_t x, z; } ASIDE[] = {{0, 1}, {1, 1}, {1, 0}, {1, -1}};
        const uint32_t turn = of(0xbc53b0, &end);
        const int32_t x = turn < 8 ? ASIDE[turn % 4].x : 0, z = turn < 8 ? ASIDE[turn % 4].z : 0;
        number(LOOKS_AT) = BESIDE;
        for (const int32_t side : (const int32_t[]){1, -1}) {
            looked_at(number(END_X) + side * x, number(END_Z) + side * z);
            tell(0x4fe790, self, number(END_X) + side * x, number(END_Z) + side * z);
        }
    }
    const uint32_t kind = in(piece(), KIND);
    if (kind >= 9 && kind <= 0xd) {
        number(LOOKS_AT) = AT_BOTH;
        looked_at(number(END_X), number(END_Z));
        tell(0x4fe790, self, number(END_X), number(END_Z));
        looked_at(other_x, other_z);
        tell(0x4fe790, self, other_x, other_z);
    }
    const uint32_t its_kind = in(piece(), KIND);
    if (its_kind == 1 || its_kind == 2) number(IS_STATION)++;
    if (its_kind == 0x23 || its_kind == 0x1b) number(IS_SPECIAL)++;
    tell(0x5c0f40, what(), self + 0x2c);
    return 1;
}

// ---- 0x7ac710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Remark { uint32_t what; void *about; };
void remark_filled(uint8_t *area, void *given) {   // (the last is made first)
    enum : uint32_t { FIRST = 4, SECOND = 0x18 };
    const Remark &its = *(const Remark *)given;
    in_place::reference_null((uint32_t *)(area + SECOND));
    if (its.about) in_place::reference_to((uint32_t *)(area + FIRST), its.about);
    else in_place::reference_null((uint32_t *)(area + FIRST));
    *(uint32_t *)area = its.what;
}
void remarks(void *guest, uint32_t what, void *about = nullptr) {
    Remark its = {what, about};
    enum : uint32_t { REMARKS = 0xe0, BYTES = 0x2c };
    call_in_place(in(*(void **)guest, REMARKS), guest, BYTES, remark_filled, &its);
}
uint8_t __thiscall stalls_looked_at(uint8_t *self) {   // what most are ill of or after here said, then the next stall gone to that will do
    g_repeats_zzzzzzzb++;
    enum : uint32_t { ASKED = 0x500, COUNTS = 0x544, ALL = 0x554, STALLS = 0x12f4e4c, STALL = 0x12f5494, GOODS = 0x208, GOES_TO = 0x1bc, PLACE = 0x80, WAY = 0x2b8, WAITS = 0x2dc, PRICES = 0x1341930, USUAL = 0x5c, GOES = 0xb };
    enum Says : uint32_t { TOO_DEAR = 0x8f, IS_CHEAP = 0x90 };
    enum Thinks : uint32_t { ENDS, TAKES_IT, GOES_ON };
    int32_t *const counts = &in<int32_t>(self, COUNTS);
    for (uint32_t i = 0; i < 5; i++) counts[i] = 0;
    if (!at(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7b5010, at<void *>(PEOPLE), self + ASKED);
    const int32_t quarter = in<int32_t>(self, ALL) / 4;
    static const uint32_t SAYS[] = {0x9c, 0x9d, 0x9e, 0xac};
    for (uint32_t i = 0; i < 4; i++) {   // (the first that is more than a quarter and than those after it)
        bool is_most = counts[i] > quarter;
        for (uint32_t k = i + 1; k < 4; k++) is_most = is_most && counts[i] > counts[k];
        if (is_most) {
            remarks(self, SAYS[i]);
            break;
        }
    }
    void *const stalls = at<void *>(STALLS);
    uint8_t *stall = nullptr;
    void *thing = nullptr;
    for (;;) {
        thing = tell<void *>(0x4cce80, stalls, thing);
        if (!thing) return 1;
        stall = part_in(thing, STALL);
        if (!stall) continue;
        uint32_t thinks = tell<uint32_t>(0x7aad50, self, thing);
        if (thinks == ENDS) return 0;
        if (thinks == GOES_ON) continue;
        thinks = tell<uint32_t>(0x7abef0, self, stall);
        if (thinks == ENDS) return 0;
        if (thinks != GOES_ON) break;
    }
    const auto many = [stall] {
        int32_t count = 0;
        for (const Node *goods = in<const Node *>(stall, GOODS); goods && goods->next; goods = goods->next) count++;
        return count;
    };
    for (int32_t i = 0; i < many(); i++) {
        void *const goods = tell<void *>(0x591dd0, stall, i);
        if (!goods) continue;
        struct Price { float is; int32_t usual; };
        const auto price = [goods] {
            void *const prices = at(PRICES) ? at<void *>(PRICES) : called<void *>(0x9ead70);
            const uint32_t usual = in(prices, USUAL);
            const float is = (float)of<int32_t>(0xa301b0, goods);
            return Price{is, tell<int32_t>(0xa339e0, goods, usual)};
        };
        const Price dear = price();
        if ((Exact)dear.usual + dear.usual < dear.is) {
            remarks(self, TOO_DEAR, thing);
            continue;
        }
        const Price cheap = price();
        if ((Exact)cheap.usual * 0.5f > cheap.is) remarks(self, IS_CHEAP, thing);
    }
    refers_to(self + GOES_TO, thing);
    const Bits here = in<Bits>(self, PLACE);
    const uint32_t way = tell(0x4bf1f0, thing, &here, 1u);
    in(self, WAY) = way;
    in(self, WAITS) = 0;
    tell(0x7cd220, self, (uint32_t)GOES, 0u);
    return 1;
}

// ---- 0x916b40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall water_clicked(uint8_t *self, const float *mouse) {   // a pool asked about or taken away, or water put on the square beside the cliff
    g_repeats_zzzzzzzb++;
    enum : uint32_t { WATERS = 0x133a270, WATERS_ACROSS = 0x58, HEARD_BY = 0x11c, BOX = 0x120, ASKED_OF = 0x124, BOX_IS_OPEN = 0x28 };
    enum Side : int8_t { WEST, EAST, SOUTH, NORTH };
    const float EDGE = 0.01f, STEEP = 0.95f;
    const auto waters_there = [] { return one_of<uint8_t>(WATERS, 0x178, 0x947720); };
    struct Ray { Place is; uint32_t w; } from, way, face;
    from.w = way.w = face.w = NO_NUMBER;
    uint8_t *const camera = camera_now(), *const waters = waters_there(), *const grid = grid_there();
    void *const page = at<void *>(PAGE);
    const Exact across = wide(page), down = high(page);
    const float x = mouse[0], y = mouse[1];
    const float over = kept((((Exact)y + y) - down) / down), aside = kept((((Exact)x + x) - across) / across);
    tell(0xcd79c0, camera, aside, over, &from, &way);
    float pool_far, land_far;
    void *const pool = tell<void *>(0x944250, waters, &from, &way, &pool_far);
    uint8_t cell_x, cell_z;
    int8_t side;
    const bool is_land = tell<uint8_t>(0x8c5360, grid, &from, &way, &land_far, &face, &cell_x, &cell_z, &side, 0u) != 0;
    if (pool && (!is_land || pool_far <= land_far)) {
        enum Pool : uint32_t { STANDS = 1, FALLS = 2 };
        if (of<uint8_t>(0x90c240, pool)) return;
        void *const box = in<void *>(self, BOX);
        if (box && in(box, BOX_IS_OPEN)) return;
        const uint32_t kind = of(0x942110, pool);
        if (kind == STANDS) tell(0x949290, waters_there(), pool, 1u);
        if (kind != FALLS) return;
        const bool has_box = in(self, BOX) != 0;
        in<void *>(self, ASKED_OF) = pool;
        if (!has_box) {
            void *const made = new_box(0);
            in<void *>(self, BOX) = made;
        }
        const Block start = wide_text(""), title = wide_text("");
        const GameTextRef question("Water_DeleteResponse_WaterfallPrompt");
        const Block message = words_of(question);
        box_asks(in<void *>(self, BOX), message, title, self + HEARD_BY, YES_OR_NO, start);
        return;
    }
    if (!is_land) return;
    if (!pool) {   // on the land, and not under water
        const float along_x = kept((Exact)way.is.x * land_far);
        const float there_z = kept((Exact)way.is.z * land_far + from.is.z), there_y = kept((Exact)way.is.y * land_far + from.is.y), there_x = kept((Exact)along_x + from.is.x);
        const float in_x = kept((Exact)there_x - in<float>(grid, LEFT)), in_z = kept((Exact)there_z - in<float>(grid, FRONT));
        if (!(in_x > EDGE) || !(in_z > EDGE)) return;
        if (!(in_x < (Exact)grid[ACROSS] * in<float>(grid, WIDE) - EDGE) || !(in_z < (Exact)grid[ALONG] * in<float>(grid, DEEP) - EDGE)) return;
        float level;
        if (tell<uint8_t>(0x93e7d0, waters, there_x, there_z, &level, 0u) && (Exact)there_y - EDGE < level) return;
    }
    if (!(face.is.y < STEEP)) return;
    switch (side) {
    case WEST: cell_x--; break;
    case EAST: cell_x++; break;
    case SOUTH: cell_z--; break;
    case NORTH: cell_z++; break;
    }
    if (cell_x >= waters[WATERS_ACROSS] || cell_z >= waters[WATERS_ACROSS + 1]) return;
    uint32_t made;
    tell(0x948220, waters, (uint32_t)(cell_x | cell_z << 8), kept((Exact)way.is.y * land_far + from.is.y), &made, -1);
    of(0x9489a0, waters);
    if (!at(LAND)) land_there();
    of(0x8d3940, at<void *>(LAND));
    called(0x9420e0);
}

// ---- 0x6c2500 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Letter { uint16_t is[2]; float wide; };
struct Writes {   // the same words four times dark around, then once bright
    void *writer, *font;
    uint32_t size;
    void operator()(const Block &text, const uint32_t &colour, Exact left, Exact top, Exact right, Exact bottom) const {
        const Rect to = {kept(left), kept(top), kept(right), kept(bottom)};
        tell(0x695220, writer, &to, &text, &colour, font, size, size, 0u, 0u, 1u, 0u);
    }
};
Exact sine_of(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
void __thiscall words_waved(uint8_t *self) {   // (each letter up and down by itself while it goes on)
    g_repeats_zzzzzzzb++;
    enum : uint32_t { PARENT = 0x3c, OPACITY = 0xc4, IS_SHOWN = 0x101, MANY_SHOWN = 0x104, WORDS = 0x108, WAVE = 0x10c, LETTERS = 0x110, ROOM = 0x114, MANY = 0x118, FONT = 8, SIZE = 0x24, ABOVE = 4, UNDER = 8 };
    if (!self[IS_SHOWN]) return;
    writer_there();
    const Exact half = wide(self);
    const float width = kept(half + half);
    void *const writer = at<void *>(WRITER), *const font = in<void *>(writer, FONT);
    const float size = in<float>(writer, SIZE);
    const bool is_usual = in<int32_t>(self, MANY_SHOWN) < 0;
    void *const parent = in<void *>(self, PARENT);
    const auto opacity = [&]() -> Exact {
        const float its = in<float>(self, OPACITY);
        return parent ? of<Exact>(0x484c70, parent) * its : (Exact)its;
    };
    uint32_t room;
    const float clear = kept(opacity());
    const uint32_t bright = is_usual ? *tell<const uint32_t *>(0x402c40, &room, 0.44f, 0.81f, 0.34f, clear) : *tell<const uint32_t *>(0x402c40, &room, 1.0f, 0.02f, 0.0f, clear);
    const uint32_t dark = (uint32_t)whole(opacity() * 255.0f) << 24;
    const float tall = kept(((Exact)in<float>(font, UNDER) + in<float>(font, ABOVE)) * size);
    const Writes write = {writer, font, in(writer, SIZE)};
    Block &words = in<Block>(self, WORDS);
    if (in<float>(self, WAVE) < 0) {
        const float down = kept((Exact)size * 0.2f);
        const float top = kept((Exact)down + 1.0f), over = kept((Exact)down - 1.0f);
        const Exact end = (Exact)down + tall;
        const float low = kept(end), bottom = kept(end + 1.0f), high_end = kept((Exact)over + tall);
        write(words, dark, -1, top, width, bottom);
        write(words, dark, 1, top, (Exact)width + 2.0f, bottom);
        write(words, dark, -1, over, width, high_end);
        write(words, dark, 1, over, width, high_end);
        write(words, bright, 0, down, width, low);
        return;
    }
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto letters = [self] { return in<Letter *>(self, LETTERS); };
    if (!many()) {   // each letter and how wide it is
        const int32_t length = (int32_t)words->length;
        const bool is_more = length > in<int32_t>(self, ROOM);
        in<int32_t>(self, MANY) = length;
        if (is_more) tell(0x6c2260, self + LETTERS, length);
        for (int32_t i = 0; i < many(); i++) {
            Letter &its = letters()[i];
            its.is[0] = own_letter(words, (uint32_t)i);
            its.is[1] = 0;
            uint32_t measured[2];
            {
                const Text one(wide_text(its.is));
                tell(0x692710, writer, measured, &one.block, 0u, 0u, 0u, 0u);
            }
            *(uint32_t *)&its.wide = measured[0];
        }
    }
    float x = 0;
    const float tall_more = kept((Exact)tall + 1.0f);
    for (int32_t i = 0; i < many(); i++) {
        const Letter *const its = &letters()[i];
        const float down = kept((sine_of((Exact)i * 1.3f - (Exact)in<float>(self, WAVE) * 10.0f) + 1.0f) * size * 0.2f);
        const auto one = [its] { return its ? wide_text(its->is) : no_wide_text(); };
        const auto right = [&] { return (Exact)x + its->wide; };
        const Exact before = (Exact)x - 1.0f;
        const float left = kept(before), top = kept((Exact)down + 1.0f), low = kept((Exact)down + tall_more), after = kept((Exact)x + 1.0f), over = kept((Exact)down - 1.0f), high_end = kept((Exact)over + tall);
        {
            const Text text(one());
            write(text.block, dark, left, top, before + its->wide, low);
        }
        {
            const Text text(one());
            write(text.block, dark, after, top, right() + 1.0f, low);
        }
        {
            const Text text(one());
            write(text.block, dark, left, over, (Exact)left + its->wide, high_end);
        }
        {
            const Text text(one());
            write(text.block, dark, after, over, right() + 1.0f, high_end);
        }
        {
            const Text text(one());
            write(text.block, bright, x, down, right(), (Exact)down + tall);
        }
        x = kept(right());
    }
}

// ---- 0x465180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact log_of(Exact v) {
    Exact its;
    __asm__("fldln2; fxch; fyl2x" : "=t"(its) : "0"(v));
    return its;
}
void array_ended(void *all, uint32_t each, uint32_t unmade_by) {   // (how many there are is before them)
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, each, *room, unmade_by);
    freed(room);
}
int32_t __thiscall picture_brought(uint8_t *self, const Block *name, uint32_t is_apart, int32_t place) {   // at its place, in the first that is free, or after the last; how large it will be when it is shown
    g_repeats_zzzzzzzb++;
    enum : uint32_t { ITEMS = 0x14, MANY = 0x18, CHANGED = 0x84c };
    enum Item : uint32_t { KIND = 0x30, IS_USED = 0x34, IS_NEW = 0x35, WIDE_IS = 0x28, HIGH_IS = 0x2c, SHOWN = 0x38, FILES = 0x40, MANY_FILES = 0x44, LASTS = 0x48, MORE = 0x54, MANY_MORE = 0x58, IS_MOVED = 0x5c, USERS = 0x60, MANY_USERS = 0x64 };
    enum : uint32_t { OWN = 1, LARGEST = 0x200 };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto item = [self](int32_t i) -> uint8_t *& { return in<uint8_t **>(self, ITEMS)[i]; };
    Text short_name(no_wide_text()), path(no_wide_text());
    tell(0x45fe30, self, name, &path.block);
    tell(0x45fad0, self, &path.block, &short_name.block);
    const bool is_placed = place > -1;
    int32_t which = many();
    if (is_placed && place <= many()) which = place;
    else
        for (int32_t i = 0, all = many(); i < all; i++) {
            uint8_t *const its = item(i);
            bool is_free = in(its, KIND) == OWN && !(uint8_t)is_apart;
            for (int32_t k = 0; is_free && k < in<int32_t>(its, MANY_USERS); k++) is_free = !in<const uint32_t *>(its, USERS)[k];
            if (!is_free) continue;
            which = i;
            if (void *const files = in<void *>(its, FILES)) {
                array_ended(files, sizeof(Block), 0x4012e0);
                in(its, FILES) = 0;
            }
            in(its, MANY_FILES) = 0;
            item(i)[IS_MOVED] = 0;
            uint8_t *const again = item(i);
            if (void *const more = in<void *>(again, MORE)) {
                freed(more);
                in(again, MORE) = 0;
            }
            in(again, MANY_MORE) = 0;
            break;
        }
    struct { int32_t wide, high; uint32_t unknown[5]; } about;
    bool is_read = !((int32_t(__stdcall *)(const char *, void *))0xcf3edb)(letters_of(path.block), &about);
    if (!is_read) {   // (not a kind the card knows: by the game's own two readers)
        struct Reader { uint32_t unknown[8]; void *parts; } reader;
        static_assert(sizeof(Reader) == 0x24);
        of(0x445fb0, &reader);
        uint32_t other = 0;
        of(0x46aa80, &other);
        struct { void *all; uint32_t many; } points = {};
        uint32_t wide_is = is_apart, high_is = (uint32_t)(uintptr_t)name;
        is_read = tell<uint8_t>(0x445eb0, &reader, &path.block, 0u, 0u, 0u, &points, &wide_is, &high_is, 0u, 0u) || tell<uint8_t>(0x46aa90, &other, &path.block, 0u, 0u, 0u, &points, &wide_is, &high_is, 1u, 0u);
        if (is_read) about.wide = (int32_t)wide_is, about.high = (int32_t)high_is;
        if (points.all) freed(points.all);
        if (reader.parts) array_ended(reader.parts, 0x14, 0x41bc10);
    }
    if (!is_read) return -1;
    if (which >= many()) {
        tell(0x45ea10, self + ITEMS, which + 1);
        void *const room = memory(0x68);
        item(which) = room ? of<uint8_t *>(0x4613f0, room) : nullptr;
        in(item(which), KIND) = OWN;
    }
    tell(0x463a00, self + CHANGED, which);
    uint8_t *const its = item(which);
    its[IS_USED] = 1;
    let_go(in<Block>(its, 0));
    in<Block>(its, 0) = wide_text("CustomContent");
    const int32_t files = in<int32_t>(its, MANY_FILES) + 1;
    in(its, KIND) = OWN;
    tell(0x460f20, its + FILES, files);
    text_shared(in<Block *>(its, FILES)[in<int32_t>(its, MANY_FILES) - 1], short_name.block);
    in<float>(its, LASTS) = 100;
    if (!is_placed) {
        in(its, WIDE_IS) = in(its, HIGH_IS) = 0;
        if (void *const shown = in<void *>(its, SHOWN)) {
            ask(shown, 0x4c);
            in(its, SHOWN) = 0;
        }
        const float by = kept(1.0f / log_of(2));
        const auto two_to = [](float power) { return raised(2, kept(below(power))); };
        const float shape = kept(two_to(kept(log_of((Exact)about.wide * 8.0f / about.high + 0.5f) * by)) * 0.125f);   // (a power of two)
        const auto rounded = [&](int32_t size) { return whole(two_to(kept(log_of(size) * by + 0.9f))); };
        int32_t across = rounded(about.wide), down = rounded(about.high);
        if (across > (int32_t)LARGEST) across = LARGEST, down = whole(512.0f / (Exact)shape);
        if (down > (int32_t)LARGEST) down = LARGEST, across = whole((Exact)shape * 512.0f);
        in<int32_t>(its, WIDE_IS) = across, in<int32_t>(its, HIGH_IS) = down;
    }
    its[IS_NEW] = 1;
    return which;
}

// ---- 0x880fb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum MeshKind : uint32_t { PLAIN = 0, CARDS = 2, BONES = 3 };
struct Level { uint32_t flags, unknown[4]; int32_t many; uint8_t **meshes; };
static_assert(offsetof(Level, many) == 0x14 && offsetof(Level, meshes) == 0x18);
struct Box { Place least; uint32_t w0; Place most; uint32_t w1; };
Exact seen_from(const void *mesh, float usual) {   // how far off a mesh is seen (it takes the mesh in eax)
    Exact its;
    uint32_t bits, function = 0x87f6c0;
    memcpy(&bits, &usual, 4);
    __asm__ volatile("pushl %2; call *%3" : "=t"(its), "+a"(mesh) : "S"(bits), "D"(function) : "ecx", "edx", "memory", "cc");
    return its;
}
Box box_of(uint32_t function, const void *what) {
    Box its;
    its.w0 = its.w1 = NO_NUMBER;
    ((void(__fastcall *)(const void *, void *, void *))function)(what, &its.least, &its.most);
    return its;
}
bool is_any_of(uint32_t which, uint64_t all) { return which < 64 && (all >> which & 1); }
constexpr uint64_t all_of() { return 0; }
template <class... R> constexpr uint64_t all_of(uint32_t first, R... rest) { return 1ull << first | all_of(rest...); }
void __thiscall scenery_shaded(uint8_t *self, uint8_t is_said) {   // which shades each of its levels has, and the box that it is in
    g_repeats_zzzzzzzb++;
    enum : uint32_t { LOOK = 0xcc, NAME = 0xdc, LEVELS = 0x54, MANY_LEVELS = 0x50, FLAGS = 4, SORT = 8, FORM = 0x48, LOOK_WIDE = 0x10, LOOK_DEEP = 0x14, LEAST = 0x1c, MOST = 0x28 };
    enum Shade : uint32_t { AS_LINE = 8, HAS_SHADE = 0x80, IS_NEAR = 0x100, IS_LOW = 0x200, TWICE = 0x10000, THRICE = 0x20000 };
    enum : uint32_t { LAST_FAR = 0x10ed7f8, OTHER_FAR = 0x10ed7e4, THIN = 0x10eda68, THIN_KEPT = 0x1310f94, IS_THIN_KEPT = 0x1310f98, CARDS_ALL = 0x10ffa14 };
    uint8_t *const look = in<uint8_t *>(self, LOOK);
    const Level *const *const levels = in<const Level *const *>(look, LEVELS);
    const Level *const first = levels[0];
    const auto many_levels = [look] { return in<int32_t>(look, MANY_LEVELS); };
    if (!first) {
        if (!is_said) return;
        Block &name = in<Block>(self, NAME);
        if (name->room <= name->length || name->bytes[name->length]) {
            tell(0xbd02b0, &name, name->length);
            name->bytes[name->length] = 0;
        }
        const Text whose(name->bytes ? wide_text(name->bytes) : no_wide_text());
        const Text says(wide_text("No :svd for :sid"));
        ((void(__fastcall *)(const Block *, const Block *))0x468450)(&says.block, &whose.block);
        return;
    }
    const uint32_t sort = in<uint16_t>(look, SORT), form = in(look, FORM);
    for (int32_t i = 0; i < many_levels(); i++) {
        const Level &level = *in<const Level *const *>(look, LEVELS)[i];
        if (!(level.flags >> 12 & 1))
            for (int32_t k = 0; k < level.many; k++) tell(0x8387e0, look, i, k, kept(seen_from(level.meshes[k], at<float>(k < level.many - 1 ? OTHER_FAR : LAST_FAR))));
        const auto has = [look, i](uint32_t shade) { tell(0x837bf0, look, i, shade); };
        const auto has_not = [look, i](uint32_t shade) { tell(0x837c10, look, i, shade); };
        const auto is_as_line = [&] {   // thin and high: a post or a tree by itself
            if (in<int32_t>(look, LOOK_WIDE) > 1 || in<int32_t>(look, LOOK_DEEP) > 1) return false;
            const Box lowest = box_of(0x863c30, level.meshes[0]);
            if (!((Exact)lowest.most.y - lowest.least.y < 6.0f)) return false;
            enum : uint32_t { ITS_MESH = 8, PARTS = 0x28, MANY_PARTS = 0x24, PART_KIND = 0xc, IS_SEEN_THROUGH = 2 };
            for (int32_t k = 0; k < level.many; k++) {
                uint8_t *const mesh = level.meshes[k];
                if (in(mesh, 0) == BONES) return false;
                if (in(mesh, 0) != PLAIN) continue;
                void *const its = in<void *>(mesh, ITS_MESH);
                for (int32_t p = 0; p < in<int32_t>(its, MANY_PARTS); p++)
                    if (in(in<void **>(its, PARTS)[p], PART_KIND) == IS_SEEN_THROUGH) return false;
            }
            const uint8_t *const last = level.meshes[level.many - 1];
            if (*(const uint32_t *)last != PLAIN || form == 4 || form == 0x2d || !(sort == 3 || is_any_of(form, all_of(5u, 7u, 8u, 9u, 0xbu, 0x22u, 0x23u, 0x24u, 0x2cu)))) return false;
            const Box box = box_of(0x863c30, last);
            const Exact across = (Exact)box.most.x - box.least.x;
            const float x = kept(across), y = kept((Exact)box.most.y - box.least.y), z = kept((Exact)box.most.z - box.least.z);
            Exact least, one, other;
            if (across < y && across < z) least = across, one = y, other = z;
            else if (y < across && y < z) least = y, one = x, other = z;
            else least = z, one = x, other = y;
            if (!(at<uint8_t>(IS_THIN_KEPT) & 1)) {
                at(IS_THIN_KEPT) |= 1;
                at(THIN_KEPT) = at(THIN);
            }
            return least / one < at<float>(THIN_KEPT) && least / other < at<float>(THIN_KEPT) && !(in(look, FLAGS) >> 25 & 1);
        };
        if (is_as_line()) has(AS_LINE);
        else has_not(AS_LINE);
        for (const uint32_t shade : (const uint32_t[]){HAS_SHADE, IS_NEAR, IS_LOW, TWICE, THRICE}) has_not(shade);
        if (!is_any_of(form, all_of(6u, 0x1eu, 0x1fu, 0x20u, 0x21u, 0x25u))) {
            has(HAS_SHADE);
            if (is_any_of(form, all_of(0u, 1u, 2u, 3u, 4u, 0xcu, 0xdu, 0xeu, 0xfu, 0x10u, 0x11u, 0x1au, 0x1du, 0x29u, 0x2au))) {
                has(IS_NEAR);
                if (form <= 2) has(IS_LOW);
            } else {
                const int32_t more = level.many - (is_any_of(form, all_of(5u, 0x12u, 0x13u, 0x22u, 0x23u, 0x24u)) ? 1 : 2);
                if (more == 1 || more == 3) has(TWICE);
                if (more == 2 || more == 3) has(THRICE);
            }
        }
        Box box = box_of(0x864150, &level);
        const Place least = in<Place>(look, LEAST), most = in<Place>(look, MOST);
        uint8_t *const grid = grid_there();
        const Exact across = (Exact)in<int32_t>(look, LOOK_WIDE) * in<float>(grid, WIDE) * 0.5f, deep = (Exact)in<int32_t>(look, LOOK_DEEP) * in<float>(grid, DEEP) * 0.5f;
        const float left = kept(least.x - across), front = kept(least.z - deep), right = kept(most.x - across);
        const Exact back = most.z - deep;
        if (box.least.x > left) box.least.x = left;
        if (box.least.y > least.y) box.least.y = least.y;
        if (box.least.z > front) box.least.z = front;
        if (box.most.x < right) box.most.x = right;
        if (box.most.y < most.y) box.most.y = most.y;
        if (box.most.z < back) box.most.z = kept(back);
        tell(0x8387c0, look, i, &box.least, &box.most);
    }
    for (int32_t k = 0; k < first->many; k++) {
        uint8_t *const mesh = first->meshes[k];
        const float far_off = kept((Exact)(first->many - k - 1) * 0.0025f + 1.0f);
        switch (in(mesh, 0)) {
        case PLAIN: {
            void *const its = in<void *>(mesh, 8);
            tell(0xcec040, called<void *>(0xcec500), its, far_off);
            break;
        }
        case BONES: tell(0xce24d0, (void *)first, k); break;
        case CARDS: tell(0x40cb90, at<void *>(CARDS_ALL), mesh, far_off); break;
        }
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4ff730[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZB::PieceTried", 0x4ff730, first_0x4ff730, (&piece_tried), &g_repeats_zzzzzzzb);
static const uint8_t first_0x7ac710[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3b, 0x68, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZB::StallsLookedAt", 0x7ac710, first_0x7ac710, (&stalls_looked_at), &g_repeats_zzzzzzzb);
static const uint8_t first_0x916b40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x90, 0x93, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZB::WaterClicked", 0x916b40, first_0x916b40, (&water_clicked), &g_repeats_zzzzzzzb);
static const uint8_t first_0x6c2500[] = {0x6a, 0xff, 0x68, 0x99, 0x05, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZB::WordsWaved", 0x6c2500, first_0x6c2500, (&words_waved), &g_repeats_zzzzzzzb);
static const uint8_t first_0x465180[] = {0x6a, 0xff, 0x68, 0x26, 0xc1, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZB::PictureBrought", 0x465180, first_0x465180, (&picture_brought), &g_repeats_zzzzzzzb);
static const uint8_t first_0x880fb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x30, 0x3d, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZB::SceneryShaded", 0x880fb0, first_0x880fb0, (&scenery_shaded), &g_repeats_zzzzzzzb);
