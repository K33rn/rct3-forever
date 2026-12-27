// A picture of the sky all round, a camera on a train, a picture made small, models in a window, a guest who looks for a stall, a car's sound, what a car is made of
// (tested by tools/equiv/tests/repeats_zzzzzzo.inc).
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzo;

uint32_t whole_part(Exact v) {   // as the FPU rounds; of a large one what is left in a word
    int64_t its;
    __asm__ volatile("fistpll %0" : "=m"(its) : "t"(v) : "st");
    return (uint32_t)its;
}
Exact nearest_whole(Exact v) {
    Exact given;
    __asm__ volatile("frndint" : "=t"(given) : "0"(v));
    return given;
}
Exact natural_log(Exact v) {
    Exact given;
    __asm__("fldln2; fxch; fyl2x" : "=t"(given) : "0"(v));
    return given;
}
constexpr uint32_t UNMOVED_THERE = 0x10f2fa0, SHOWN_LIGHT = 0x1103b6c;
struct Referring {   // to an object, for a while
    uint32_t words[7];
    Referring(uint32_t maker, void *object) { tell(maker, words, object); }
    Referring(const Referring &) = delete;
    ~Referring() { of(0x40f730, words); }
};
void let_go_of(void *counted) {   // the last who has it ends it
    int32_t &holders = in<int32_t>(counted, 4);
    if (holders == 1) ask(counted, 0, 1u);
    else holders--;
}
void *lights() { return called<void *>(0x425920); }

// ---- 0x9df240 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sky_pictured(uint8_t *self) {   // six times, once to each side
    g_repeats_zzzzzzo++;
    enum : uint32_t { PICTURES = 0xc, IS_SAVED = 0x1c, SKY = 0x1341864, COLOURS = 0x1341840, NAME = 0xf85880, SIDE = 0x100, KIND = 2, SETS = 0xb8, FOG = 0x94, FOG_NOW = 0x90 };
    constexpr float BRIGHTER = 255, DARK = 0.150000006f;
    static const float SIDES[6][3][3] = {{{0, 0, 1}, {0, 1, 0}, {-1, 0, 0}}, {{0, 0, -1}, {0, 1, 0}, {1, 0, 0}}, {{1, 0, 0}, {0, 0, 1}, {0, -1, 0}},
                                         {{1, 0, 0}, {0, 0, -1}, {0, 1, 0}}, {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {{-1, 0, 0}, {0, 1, 0}, {0, 0, -1}}};
    static constexpr Matrix SEEN = {{ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, 0x3f8020cd, ONE, 0, 0, 0xc1202900, 0}};
    struct Fog { uint32_t kind; uint8_t is_on, how, unused[2]; uint32_t colour; float starts, ends; uint32_t rest[12]; };
    struct Look { uint32_t unknown00[4]; Bits way; uint32_t unknown1c; float light[4], shade[4]; uint32_t unknown40[12]; float one, other; uint32_t unknown78[30]; };
    static_assert(offsetof(Look, one) == 0x70 && sizeof(Look) == 0xf0);
    void *const device = at<void *>(SCREEN);
    void *const cube = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfcd30)(KIND, SIDE, SIDE, 0, 0);
    ask(device, 0xc8, cube);
    float tint[4];
    tell(0x435a40, tint, in(at<void *>(COLOURS), 8));
    uint32_t colour = whole_part((Exact)tint[1] * BRIGHTER) << 8;
    colour = (colour | whole_part((Exact)tint[2] * BRIGHTER)) & 0xffffff;
    colour |= (whole_part((Exact)tint[0] * BRIGHTER) & 0xff) << 16;
    Fog usual, its;
    ask(device, FOG_NOW, &usual);
    tell(0x84d220, &its, &usual);
    its.starts = 4000, its.ends = 6000;
    ask(device, FOG, &its);
    ask(device, SETS, 2u, &SEEN);
    ask(device, SETS, 0u, (void *)UNMOVED_THERE);
    Look look;
    tell(0x4263a0, &look, at<uint8_t *>(SHOWN_LIGHT) + 0x110);
    for (uint32_t k = 0; k < 4; k++) look.light[k] = k < 3 ? 0.899999976f : 1.0f, look.shade[k] = k < 3 ? 3.0f : 1.0f;
    look.other = 0.5f;
    uint32_t room[4];
    look.way = *tell<const Bits *>(0x426560, at<void *>(SHOWN_LIGHT), room, 0u);
    look.one = 0.5f;
    const float was = kept(of<Exact>(0x9fbed0, lights()));
    tell(0x9fbef0, lights(), DARK);
    for (uint32_t side = 0; side < 6; side++) {
        ask(device, 0x3c, 0u, 0u, 7u, colour, 1.0f, 0u);
        ask(device, 0x34);
        Matrix way = UNMOVED;
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t c = 0; c < 3; c++) way[r * 4 + c] = SIDES[side][r][c];
        ask(device, SETS, 1u, &way);
        ask(at<void *>(SCREEN), 0xa4, 9u, 15u);
        if (!at(SKY)) {
            made_new(0x460, 0x9e51d0, 0u, 0u, 0u);
            made_known(at<void *>(SKY));
        }
        tell(0x9e79e0, at<void *>(SKY), &look, 1u);
        ask(device, 0x50);
        ask(cube, 0x28, in(self, PICTURES), side, 0u, 0u, 1u);
    }
    tell(0x9fbef0, lights(), was);
    let_go_of(cube);
    ask(in<void *>(self, PICTURES), 0xc, 0u);
    ask(device, FOG, &usual);
    if (self[IS_SAVED]) {
        TextBlock *const name = wide_text(words(NAME));
        tell(0x9dede0, in<void *>(self, PICTURES), name);
    }
}

// ---- 0x517c10 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall seen_from_seat(uint8_t *self, int32_t which, uint8_t *camera) {   // but never through the track, nor from under the ground
    g_repeats_zzzzzzo++;
    enum : uint32_t { PIECES = 0x190, WHICH = 0x318, IS_KNOWN = 0x31c, PLACE = 0x320, TURN = 0x330, WAY = 0x350, OFF = 0x370, SOUNDS = 0x428, ITS_PIECE = 0x8ec, SOUNDS_NOW = 0x12f50b0, PIECE_TABLE = 0xf35618, HOLES = 0x13ce668 };
    enum : uint32_t { TILES = 0x40, TILE = 0x20, HEIGHTS = 0x24, CORNERS = 6, NEAREST = 0x188, WIDTH = 0x190 };
    constexpr float DEEPER = 2, HIGHER = 1.20000005f;
    if (which >= of<int32_t>(0x50e6d0, self)) return 0;
    if (in<int32_t>(self, WHICH) != which) {
        in(self, WHICH) = which;
        self[IS_KNOWN] = 0;
        const Referring none(0x4ea450, nullptr);
        tell(0x4e6410, self + ITS_PIECE, none.words);
    }
    if (in<int32_t>(self, WHICH) < 0 || !camera) {
        kept_anew(self + ITS_PIECE, PIECE_TABLE, nullptr, 0x4e6410);
        return 0;
    }
    at(SOUNDS_NOW) = in(self, SOUNDS);
    if (!self[IS_KNOWN]) return 0;
    const Place &stands = in<Place>(self, PLACE), &off = in<Place>(self, OFF);
    Place place = {kept((Exact)stands.x + off.x), kept((Exact)off.y + stands.y), kept((Exact)off.z + stands.z)};
    uint8_t *const grid = grid_there();
    const auto found = [&] {
        const int32_t z = whole_part(((Exact)place.z - in<float>(grid, FRONT)) / in<float>(grid, DEEP)), x = whole_part(((Exact)place.x - in<float>(grid, LEFT)) / in<float>(grid, WIDE));
        if (z < 0 || x < 0 || z >= grid[ALONG] || x >= grid[ACROSS]) return;
        const float *const corners = in<const float *>(grid, HEIGHTS) + ((uint32_t)(uint8_t)z * grid[ACROSS] + x) * CORNERS;
        float land = corners[0];
        for (uint32_t k = 1; k < 4; k++)
            if (land > corners[k]) land = corners[k];
        if (!(place.y < land) || tell<uint8_t>(0xafaed0, at<void *>(HOLES), &place)) return;
        Place best = place;   // under the ground: where it comes out of the track's own hole
        float nearest = 200000000;
        uint8_t *const first = of<uint8_t *>(0x512080, self + PIECES);
        if (!first) return;
        uint8_t *last = first;
        while (piece_after(last) && piece_after(last) != first) last = piece_after(last);
        uint8_t *piece = last;
        do {
            float under, over;
            if (ask<uint8_t>(piece + TILES, TILE, x, z, &under, &over)) {
                Place from = place;
                const auto edge = [grid](int32_t n, uint32_t size, uint32_t start) { return kept((Exact)n * in<float>(grid, size) + in<float>(grid, start)); };
                struct { Place its; uint32_t none; } least, most;
                least.none = most.none = NO_NUMBER;
                least.its = {edge(x, WIDE, LEFT), kept((Exact)under - DEEPER), edge(z, DEEP, FRONT)};
                most.its = {edge(x + 1, WIDE, LEFT), kept((Exact)over + HIGHER), edge(z + 1, DEEP, FRONT)};
                if (((uint8_t(__fastcall *)(const void *, const void *, Place *, const void *))0x85d520)(&least, &most, &from, self + WAY)) {
                    const Exact dx = (Exact)from.x - place.x, dy = (Exact)from.y - place.y, dz = (Exact)from.z - place.z, away = (dx * dx + dz * dz) + dy * dy;
                    if (away < nearest) nearest = kept(away), best = from;
                }
            }
            piece = piece_before(piece);
        } while (piece && piece != last);
        place = best;
    };
    found();
    camera_put(camera, (const Bits &)place);
    camera_turned(camera, in<Turn>(self, TURN));
    in<uint16_t>(camera, CAMERA_CHANGED) |= 3;
    in(camera, WIDTH) = 0x3fc90fdb;
    in<float>(camera, NEAREST) = 0.0500000007f;
    in<uint16_t>(camera, CAMERA_CHANGED) |= 3;
    return 1;
}

// ---- 0xa021f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall help_pictured(uint8_t *self, uint32_t given) {   // the picture of a tool's help, made as small as it is shown
    g_repeats_zzzzzzo++;
    enum : uint32_t { SHAPE = 0x70, SHAPES = 0x12f7ecc, SHAPE_TABLE = 0xf85128, ACROSS_THERE = 0x44, DOWN_THERE = 0x48, NAMES = 0x13d0e04, WIDE_NOW = 0x10f1f40, HIGH_NOW = 0x10f1f44 };
    enum Shape : uint32_t { NAME = 0x40, X = 0x48, Y = 0x4c, IS_READY = 0x58, COLOURS = 0x5c };
    kept_anew(self + SHAPE, SHAPE_TABLE, made_new(0x70, 0x6404d0, 0u, 0u, 0u), 0x9d7430);
    const auto shape = [self] { return other<SHAPES>(self, SHAPE); };
    tell(0x640b20, shape(), given);
    {
        const GameTextRef found("SavedSelection_SubMenuHelp");
        TextBlock *&name = in<TextBlock *>(shape(), NAME);
        let_go(name);
        name = wide_or_none(found.chars);
    }
    in(shape(), IS_READY) = 1;
    const uint32_t x = in(self, ACROSS_THERE);
    in(shape(), X) = x;
    const uint32_t y = in(self, DOWN_THERE);
    in(shape(), Y) = y;
    uint8_t *const room = (uint8_t *)memory(0x44);
    if (!room) return;
    void *picture;
    {
        const Text icon(made_by(0xbcfb10, "GUIIcon"));
        const auto next_whole = [](float its_log) {
            const float exact = its_log;
            const Exact near_it = nearest_whole(exact);
            return kept(exact <= near_it ? near_it : near_it + 1);
        };
        const Exact two = natural_log(2.0);
        const float two_kept = kept(two);
        const float down = next_whole(kept(natural_log(at<float>(HIGH_NOW)) / two)), across = next_whole(kept(natural_log(at<float>(WIDE_NOW)) / two_kept));
        void *const device = at<void *>(SCREEN);
        const uint32_t named = tell(0xbdf160, at<void *>(NAMES), &icon.block);
        const uint32_t its_down = whole_part(down), its_across = whole_part(across);
        picture = tell<void *>(0xbfcf40, room, device, its_across, its_down, 0x20u, named, 0x10u);
    }
    if (!picture) return;
    tell(0xa00bf0, self, picture);
    void *const drawn = of<void *>(0xbfc470, picture);
    struct { int32_t row; const uint8_t *colours; } held;
    ask(drawn, 0x18, &held, 0u, 0u, 1u);
    const int32_t wide_there = whole_part(at<float>(WIDE_NOW)), high_there = whole_part(at<float>(HIGH_NOW));
    const float step = kept((Exact)ask<uint32_t>(drawn, 0x34) / wide_there);
    for (int32_t row = high_there - 1; row >= 0; row--, held.colours += held.row)
        for (int32_t i = 0; i < wide_there; i++) {
            const uint32_t colour = ((const uint32_t *)held.colours)[(int32_t)whole_part((Exact)i * step)];
            const uint32_t to = (row * wide_there + i) * 3;
            in<uint8_t *>(shape(), COLOURS)[to] = (uint8_t)(colour >> 16);
            in<uint8_t *>(shape(), COLOURS)[to + 1] = (uint8_t)(colour >> 8);
            in<uint8_t *>(shape(), COLOURS)[to + 2] = (uint8_t)colour;
        }
    ask(drawn, 0x1c);
    let_go_of(picture);
}

// ---- 0x83a8c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall models_drawn(uint8_t *self) {   // in a window, with a title in the middle of it
    g_repeats_zzzzzzo++;
    enum : uint32_t { ABOVE = 0x3c, SEEN = 0xc4, MODELS = 0xe4, MODELS_MANY = 0xe8, VIEWED = 0x150, LIT_FROM = 0x190, TITLE = 0x1a0, IS_DARK = 0x1106c84, DRAWS_FOR = 0x1106e38, TIMES = 0x844, BONES = 0x1103b60, SHAPES = 0x10ffa14, PICTURES = 0x10ff9c4 };
    enum Kind : uint32_t { A_MESH, A_WHOLE = 2, A_SHAPE, A_PICTURE };
    struct Model { uint8_t *its; int32_t frame; uint32_t unknown08[5]; void *whole; uint32_t unknown20; uint32_t shape; uint32_t *look; uint32_t unknown2c[2]; };
    static_assert(sizeof(Model) == 0x34);
    constexpr float HALF = 0.5f, FULL = 255;
    if (in<int32_t>(self, MODELS_MANY) > 0 && in<const Model *>(self, MODELS)->its) {
        void *const device = at<void *>(SCREEN);
        ask(device, 0x38);
        const Matrix world = UNMOVED;
        ask(device, 0xb8, 1u, self + VIEWED);
        Turn turn = UNTURNED;
        tell(0xbedf70, &turn, HALF);
        const float *const from = &in<float>(self, LIT_FROM);
        const auto along = [&](uint32_t c) {
            const auto part = [&](uint32_t r) { return (Exact)((const float *)turn.rows[r])[c] * from[r]; };
            if (!c) return kept(((Exact)kept(part(0)) + part(1)) + part(2));
            return kept((Exact)kept((Exact)kept(part(0)) + kept(part(1))) + kept(part(2)));
        };
        const Place lit_from = {along(0), along(1), along(2)};
        struct { uint32_t kind, how; float colour[3][4]; uint32_t unknown38[6]; Place from; uint32_t unknown5c; float farthest; uint32_t unknown64[7]; } light;
        static_assert(offsetof(decltype(light), from) == 0x50 && offsetof(decltype(light), farthest) == 0x60);
        of(0x4548d0, &light);
        light.kind = light.how = 3;
        static constexpr float BRIGHT[2][3] = {{1, 0.25f, 0.400000006f}, {0, 0, 0.899999976f}};
        const uint32_t is_dark = at(IS_DARK) != 0;
        for (uint32_t which = 0; which < 3; which++)
            for (uint32_t c = 0; c < 4; c++) light.colour[which][c] = c < 3 || !which ? BRIGHT[is_dark][which] : 1.0f;
        light.from = lit_from;
        light.farthest = 1000000;
        ask(device, 0x88, 0u, &light);
        for (uint32_t which = 0; which < 4; which++) ask(device, 0x8c, which, (uint32_t)(which == 0));
        const auto again = [] { return in(at<void *>(DRAWS_FOR), TIMES); };
        for (int32_t i = 0; i < in<int32_t>(self, MODELS_MANY); i++) {
            const auto model = [self, i]() -> const Model & { return in<const Model *>(self, MODELS)[i]; };
            uint8_t *const its = model().its;
            const int32_t frame = model().frame;
            uint8_t *const *const frames = in<uint8_t **>(its, 0x54);
            uint8_t *const look = frames[frame >= in<int32_t>(its, 0x50) ? 0 : frame];
            uint8_t *const drawn = *in<uint8_t **>(look, 0x18);
            const uint32_t kind = in(drawn, 0);
            if (kind == A_MESH) {
                Matrix pose = at<Matrix>(UNMOVED_THERE);
                if ((int32_t)(in(look, 0) & 0xff000000) >= 0x2000000 && in<int32_t>(look, 0x38) >= 0)
                    if (void *const bones = tell<void *>(0x463530, at<void *>(DRAWS_FOR), again(), in(look, 0x38)))
                        if (void *const bone = part_in(bones, BONES)) pose = *ask<const Matrix *>(bone, 0);
                void *const mesh = tell<void *>(0xcec560, called<void *>(0xcec500), in(drawn, 8), 0u, &pose);
                const uint32_t times = again();
                tell(0xcf0740, mesh, &world, model().look, 0u, 1.0f, times);
            } else if (kind == A_SHAPE) {
                tell(0x40c300, at<void *>(SHAPES), model().shape);
                const uint32_t times = again();
                void *const shape = tell<void *>(0x40c380, at<void *>(SHAPES), model().shape);
                ((void(__fastcall *)(void *, uint32_t *, uint32_t, float, uint32_t))0xccc720)(shape, model().look, 0, 1, times);
            } else if (kind == A_PICTURE) {
                const uint32_t *const shows = &in(drawn, 0x28);
                const uint32_t part[] = {shows[0], shows[2], shows[1], shows[3]};
                const Place none = {0, 0, 0}, up = {0, 1, 0};
                tell(0x409830, at<void *>(PICTURES), *model().look, &none, in(drawn, 0x20), in(drawn, 0x24), -1, &up, part);
            } else if (kind == A_WHOLE && model().whole) {
                tell(0xcd87a0, model().whole, &world);
                tell(0xcd8520, model().whole, device, 1u, 0u);
            }
        }
        ask(device, 0x38);
        of(0x9fcaf0, lights());
    }
    if (tell<uint8_t>(0x403c20, self + TITLE, "")) return;
    uint8_t *const writer = called<uint8_t *>(0x402f70);
    void *const above = in<void *>(self, ABOVE);
    const Exact opacity = above ? of<Exact>(0x484c70, above) * in<float>(self, SEEN) : (Exact)in<float>(self, SEEN);
    const uint32_t colour = whole_part(opacity * FULL) << 24 | 0xffffff, font = in(writer, 8), how = in(writer, 0x24);
    const float across = kept(wide(self)), down = kept(high(self));
    struct { float wide, high; } size;
    tell(0x692710, writer, &size, self + TITLE, 0u, 0u, 0u, 0u);
    const Exact top = ((Exact)down - size.high) * HALF, left = ((Exact)across - size.wide) * HALF;
    const Rect all = {kept(left), kept(top), kept(left + size.wide), kept((Exact)size.high + top)};
    tell(0x695220, writer, &all, self + TITLE, &colour, font, how, how, 0u, 0u, 1u, 0u);
}

// ---- 0x76d890 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_goes_on(uint8_t *self, float seconds) {   // where it is going: a stall or a shop on the way may be better
    g_repeats_zzzzzzo++;
    enum : uint32_t { STATE = 0x190, GOES_TO = 0x1bc, WAITS = 0x4a0, ITS_SQUARE = 0x4b8, ITS_GROUP = 0x4f0, UNTIL_LOOKS = 0x514, SQUARES = 0x13063bc, GROUPS = 0x1306920, LIKES_IT = 0x94, GOES = 0x11, FOLLOWS = 0x200 };
    constexpr float HALF = 0.5f, SELDOM = 0.200000003f, NOW_AND_THEN = 0.300000012f, OFTEN = 0.600000024f;
    float &waits = in<float>(self, WAITS);
    if (waits > 0) waits = kept((Exact)waits - seconds);
    const auto square = [self] { return other<SQUARES>(self, ITS_SQUARE); };
    const auto no_square = [self] {
        const Referring none(0x7623a0, nullptr);
        tell(0x75ae10, self + ITS_SQUARE, none.words);
    };
    const auto goes_to = [&](void *it) {
        tell(0x7cd220, self, (uint32_t)GOES, 0u);
        no_square();
        refers_to(self + GOES_TO, it);
    };
    if (square()) {
        void *const group = has_object(self + ITS_GROUP) ? part_of(self + ITS_GROUP, GROUPS) : nullptr;
        void *const leader = group ? of<void *>(0x772b50, group) : self;
        if (!tell<uint8_t>(0x772f40, group, self)) {
            void *const stall = of<void *>(0x8b3af0, square(), leader);
            void *shop = of<void *>(0x8b71b0, square(), self);
            if (shop && stall && luck() < HALF) shop = nullptr;
            if (!shop && stall) {
                if (group) {
                    if (leader == self) tell(0x77d630, group, stall);
                } else if (luck() < SELDOM && ask<uint8_t>(self, LIKES_IT) && tell<uint8_t>(0x8b2210, stall, self)) goes_to(stall);
            } else if (shop && luck() < NOW_AND_THEN && ask<uint8_t>(self, LIKES_IT) && tell<uint8_t>(0x8b9dd0, shop, self)) goes_to(shop);
        }
        if (square()) {
            tell(0x760000, self, square());
            no_square();
        }
    }
    float &until = in<float>(self, UNTIL_LOOKS);
    if (until > 0) until = kept((Exact)until - seconds);
    else {
        until = kept(((Exact(__stdcall *)(float, float))0x475230)(40, 160));
        const uint32_t one = luck() < NOW_AND_THEN, other_one = luck() < OFTEN;
        tell(0x76a450, self, other_one, one, 0u, 0u);
    }
    static const uint32_t DOES[] = {0x75ca40, 0x75b160, 0x75b690, 0x75ba90, 0x769df0, 0x763440, 0x75c3b0, 0x75bdd0, 0x75c150};   // from the twelfth on
    const uint32_t state = in(self, STATE), which = state - 12;
    if (which < sizeof(DOES) / sizeof(*DOES)) tell(DOES[which], self, seconds);
    else if (state == 21) ask(self, 0x14c, seconds);
    else tell(state == FOLLOWS ? 0x76b260 : 0x7e1490, self, seconds);
}

// ---- 0x500e90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall push_told(uint8_t *self) {   // how a guest is moved by the ride they are on, by the rules that the ride's kind has for them
    g_repeats_zzzzzzo++;
    enum : uint32_t { STATE = 0x28, FROM = 0xb0, WHO_IS = 0xb4, ITS_TRAIN = 0xb8, ENDS = 0xbc, LEFT_OF = 0x170, NUMBERS = 0x178, PEOPLE_KIND = 0x12f4b54, BY = 0x12f5034 };
    enum Rule : uint32_t { ANY, OF_KIND, IS_LESS, ADDS = 8, TIMES, FALLS, SHAKES, POINTS };
    uint8_t *const who = in<uint8_t *>(self, WHO_IS);
    const auto train = [self] { return in<uint8_t *>(self, ITS_TRAIN); };
    const auto told = [&] {
        float values[36] = {0, 1};
        values[2] = (float)ask<int32_t>(who, 0x11c);
        const auto at_least_none = [](int32_t v) { return kept((Exact)(v < 0 ? 0 : v)); };
        values[3] = at_least_none(ask<int32_t>(who, 0x110));
        values[4] = kept(ask<Exact>(who, 0x114));
        values[5] = kept(of<Exact>(0x5003f0, self));
        void *const person = part_in(in<void *>(self, WHO_IS), PEOPLE_KIND);
        bool is_held = false;
        if (person) {
            values[33] = kept((Exact)of<int32_t>(0x4a8af0, person));
            if (of(0x4ab6f0, person)) {
                is_held = true;
                values[34] = kept(of<Exact>(0xaf1290, of<void *>(0x4ab6f0, person)));
            }
        }
        struct { Place its; uint32_t none; } ways[4];
        for (auto &way : ways) way = {{0, 0, 0}, NO_NUMBER};
        if (uint8_t *its = train()) {
            const float *const now = &in<float>(its, 0x5d0);
            const int32_t *const counts = (const int32_t *)now;
            if (!in(its, 0x66c) && !of<uint8_t>(0x5a1b70, its)) return;
            const float many = at_least_none(of<int32_t>(0x5a1b40, train()));
            its = train();
            values[3] = many, values[8] = 0;
            const auto as_it_is = [&](uint32_t to, const void *from) { memcpy(&values[to], from, sizeof(uint32_t)); };
            as_it_is(9, its + 0x394), as_it_is(10, its + 0x3a4), as_it_is(11, its + 0x398);
            values[6] = kept((Exact)in<int32_t>(its, 0x6b0)), values[7] = kept((Exact)in<int32_t>(its, 0x3cc));
            values[12] = of<uint8_t>(0x5d97a0, of<void *>(0x59b030, other<RIDE>(its, 0x360)));
            if (!of<uint8_t>(0x5a1b70, train())) {
                const Exact by = at<float>(BY);
                as_it_is(4, now + 2), as_it_is(13, now), as_it_is(14, now + 1), as_it_is(15, now + 3), as_it_is(19, now + 7), as_it_is(21, now + 9), as_it_is(24, now + 12), as_it_is(25, now + 13);
                for (uint32_t k = 0; k < 3; k++) values[16 + k] = kept(by * now[4 + k]);
                static const uint8_t COUNTS[][2] = {{20, 8}, {22, 10}, {23, 11}, {26, 14}, {27, 15}, {28, 16}};
                for (const auto &one : COUNTS) values[one[0]] = kept((Exact)counts[one[1]]);
                values[29] = kept((Exact)now[12] / now[3]);
                static const uint32_t WAYS[] = {0x4fe8f0, 0x4fea70, 0x4fedf0, 0x4feeb0};
                for (uint32_t k = 0; k < 4; k++)
                    if (!tell<uint8_t>(WAYS[k], self, &ways[k])) return;
            }
            values[32] = kept(of<Exact>(0x4fefc0, self));
            values[30] = kept((Exact)in<int32_t>(self, LEFT_OF)), values[31] = kept((Exact)in<int32_t>(self, LEFT_OF + 4));
            values[35] = kept(of<Exact>(0x59ba50, other<RIDE>(train(), 0x360)));
        }
        Place all = {0, 0, 0}, way = {0, 0, 0};
        float falls = 0, shakes = 0;
        bool is_so = true, is_asked = false;
        const auto number = [self](int32_t which) { return (Exact)in<const int32_t *>(self, NUMBERS)[which]; };
        for (void *const *next = in<void *const *>(in<void *>(in<void *>(self, WHO_IS), 0x294), 8); *next; next++) {
            uint8_t *const rule = (uint8_t *)*next;
            const uint32_t kind = in(rule, 0);
            if (kind > POINTS) continue;
            if (kind < ADDS) {   // whether what comes after them holds: all of those that are together
                if (kind == ANY) {
                    is_asked = is_so = true;
                    continue;
                }
                if (!is_asked) is_so = is_asked = true;
                else if (!is_so) continue;
                if (kind == OF_KIND) {
                    if (train() && in(train(), 0x38c) != in(rule, 4)) is_so = false;
                    continue;
                }
                float value = 0;
                int32_t which = of<int32_t>(0xbb5940, in<void *>(rule, 4));
                if (which > 0) value = kept(values[which]);
                else if ((which = of<int32_t>(0xbb59a0, in<void *>(rule, 4))) >= 0) value = kept(number(which));
                if (!tell<uint8_t>(0xbb5880, rule, value)) is_so = false;
                continue;
            }
            is_asked = false;
            if (!is_so) continue;
            if (kind == ADDS) {
                float its[3];
                memcpy(its, rule + 4, sizeof(its));
                Exact x, y;
                void *const by = in<void *>(rule, 0x10);
                int32_t which = of<int32_t>(0xbb5940, by);
                const auto scaled = [&](Exact scale) {
                    const float same = kept(scale);
                    x = scale * its[0], y = (Exact)its[1] * same, its[2] = kept((Exact)its[2] * same);
                };
                if (which > 0) scaled(values[which]);
                else if ((which = of<int32_t>(0xbb5970, in<void *>(rule, 0x10))) >= 0) {
                    const Place &its_way = ways[which].its;
                    x = (Exact)its[0] * its_way.x, y = (Exact)its[1] * its_way.y, its[2] = kept((Exact)its[2] * its_way.z);
                } else if ((which = of<int32_t>(0xbb59a0, in<void *>(rule, 0x10))) >= 0) scaled(number(which));
                else x = its[0], y = its[1];
                const float times = in<float>(rule, 0x14);
                const float more_x = kept(times * x);
                const Exact more_y = y * times, more_z = (Exact)its[2] * times;
                all = {kept((Exact)more_x + all.x), kept(more_y + all.y), kept(more_z + all.z)};
            } else if (kind == TIMES || kind == POINTS) {
                const Place &its = in<Place>(rule, 4);
                if (kind == TIMES) all = {kept((Exact)its.x * all.x), kept((Exact)its.y * all.y), kept((Exact)its.z * all.z)};
                else {
                    way.x = kept(its.x);
                    memcpy(&way.y, &its.y, 2 * sizeof(float));
                }
            } else {
                Exact much = in<float>(rule, 4);
                const int32_t which = of<int32_t>(0xbb5940, in<void *>(rule, 8));
                if (which > 0) much *= values[which];
                (kind == FALLS ? falls : shakes) = kept(much);
            }
        }
        if (is_held && of<uint8_t>(0xaf0ef0, of<void *>(0x4ab6f0, person))) all = {0, 0, 0};
        Place more;
        if (train() && tell<uint8_t>(0x500780, self, &more)) all = {kept((Exact)more.x + all.x), kept((Exact)more.y + all.y), kept((Exact)more.z + all.z)};
        void *const has = in<void *>(in<void *>(self, WHO_IS), 0x298);
        if (void *const nature = has ? in<void *>(has, 0x5c) : nullptr) {
            const float bold = in<float>(nature, 4);
            if (all.y < 10 && all.y > 0 && bold != 0) {
                const Exact room = bold < 0 ? (Exact)all.y : bold > 0 ? 10.0f - (Exact)all.y : (Exact)0;
                all.y = kept(room * bold * 0.200000003f + all.y);
            }
        }
        all.x = kept(((Exact(__stdcall *)(float, float))0x4ff2f0)(all.x, all.y));
        float much = kept(((Exact)way.z * all.z + (Exact)way.y * all.y) + (Exact)way.x * all.x);
        static constexpr float LESS[][2] = {{15, 0.800000012f}, {20, 0.600000024f}, {25, 0.400000006f}, {30, 0.200000003f}, {35, 0.100000001f}};
        for (const auto &one : LESS)
            if (all.y > one[0]) much = kept((Exact)much * one[1]);
        if (0 > much) much = 0;
        const float most = much > 2000 ? 2000.0f : much;
        tell(0x531170, in<void *>(self, WHO_IS), &all, most, shakes, falls);
    };
    if (who && in(who, 0x70)) told();
    if (void *const ends = in<void *>(self, ENDS)) tell(0x59ab70, ends, self + STATE);
    in(self, ENDS) = in(self, ITS_TRAIN) = in(self, FROM) = 0;
}

// ---- 0x519540 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_put_together(uint8_t *self) {   // of one part or two, how long each is and how long all
    g_repeats_zzzzzzo++;
    enum : uint32_t { KIND = 0x164, ITS_CAR = 0x168, SHOWN = 0x184, LENGTH = 0x194, PARTS = 0x310, PARTS_MANY = 0x314, DESIGN = 0x414, IS_BACKWARDS = 0x290, FIGURES = 0x12f515c, PART_TABLE = 0xf36f68, A_LINK = 5, SETS = 0x2c };
    enum Part : uint32_t { ITS_LENGTH = 0x200, ITS_END = 0x204 };
    enum Design : uint32_t { NAME = 0, PARTS_KIND = 9, SHORTER = 0x10, FRONT_LENGTH = 0x1c, BACK_LENGTH = 0xe0 };
    const auto design = [self] { return in<uint8_t *>(self, DESIGN); };
    const auto parts_kind = [&](int32_t i) { return in<int32_t>(design(), i ? 0xdc : 0x18); };
    const auto shape = [&](int32_t i, bool is_back) { return in(design(), i ? (is_back ? 0x130 : 0xd8) : is_back ? 0x12c : 0x14); };
    const auto part = [self](int32_t i) { return other<FIGURES>(in<uint8_t *>(self, PARTS), i * sizeof(Reference)); };
    const uint8_t many = design()[PARTS_KIND];
    tell(0x518650, self + PARTS, many > 1 ? 2u : 1u);
    int32_t made_many = 0;
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) {
        if (!part(i)) {
            const int32_t kind = parts_kind(i);
            if (kind <= 0 || kind > 4) break;
            void *const made = kind <= 3 ? made_new(0x2b0, 0x52cf40, 0u, 0u, 0u) : made_new(0x2c0, 0x529570, 0u, 0u, 0u);
            if (!made) break;
            const bool is_back = in(of<void *>(0x510d30, self), IS_BACKWARDS) != 0;
            ask(made, SETS, self, i, parts_kind(i), in(self, SHOWN), in(self, SHOWN + 4), (uint32_t)(shape(i, is_back) == 0));
            kept_anew<true>(in<uint8_t *>(self, PARTS) + i * sizeof(Reference), PART_TABLE, made, 0x510780);
        }
        if (!part(i)) continue;
        made_many++;
        if (in(self, KIND) != A_LINK) continue;
        Text message;
        {
            const Text first(wide_text("Swing/spin part not allowed for link car: "));
            joined(first.block, &message.block, in<const char *>(design(), NAME));
        }
        const Text title(wide_text("illegal ride car part"));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title);
    }
    tell(0x518650, self + PARTS, made_many);
    float length, end = 0;
    memcpy(&length, design() + SHORTER, sizeof(length));
    for (int32_t i = in<int32_t>(self, PARTS_MANY) - 1; i >= 0; i--) {
        const float its = in<float>(design(), i ? BACK_LENGTH : FRONT_LENGTH);
        end = kept((Exact)its + end);
        in<float>(part(i), ITS_LENGTH) = its;
        in<float>(part(i), ITS_END) = end;
        if (shape(i, in(other<CAR>(self, ITS_CAR), IS_BACKWARDS) != 0)) length = kept((Exact)its + length);
    }
    in<float>(self, LENGTH) = length;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9df240[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3c, 0x60, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZO::SkyPictured", 0x9df240, first_0x9df240, (&sky_pictured), &g_repeats_zzzzzzo);
static const uint8_t first_0x517c10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xeb, 0x9a, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZO::SeenFromSeat", 0x517c10, first_0x517c10, (&seen_from_seat), &g_repeats_zzzzzzo);
static const uint8_t first_0xa021f0[] = {0x6a, 0xff, 0x68, 0xa5, 0x85, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZO::HelpPictured", 0xa021f0, first_0xa021f0, (&help_pictured), &g_repeats_zzzzzzo);
static const uint8_t first_0x83a8c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZO::ModelsDrawn", 0x83a8c0, first_0x83a8c0, (&models_drawn), &g_repeats_zzzzzzo);
static const uint8_t first_0x76d890[] = {0x6a, 0xff, 0x68, 0xb8, 0x11, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZO::GuestGoesOn", 0x76d890, first_0x76d890, (&guest_goes_on), &g_repeats_zzzzzzo);
static const uint8_t first_0x500e90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZO::PushTold", 0x500e90, first_0x500e90, (&push_told), &g_repeats_zzzzzzo);
static const uint8_t first_0x519540[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x0c, 0x9d, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZZO::CarPutTogether", 0x519540, first_0x519540, (&car_put_together), &g_repeats_zzzzzzo);
