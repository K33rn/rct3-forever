// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): how the edges of a square of water
// meet those beside it, an advert chosen in its menu, how fences meet, shapes drawn with their paints and a piece of track made ready.
#include "exact_math.h"
#include "golf_paths.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zi;

// ---- how a square of water meets those beside it ----------------------------------------------------------------------------------------------
struct Edges {
    enum : uint32_t { X = 0x88, Z = 0x89, IS_APART = 0x8b, HEIGHT = 0x78, SHAPE = 0x94, CORNERS = 0x24 };
    enum Meets : uint32_t { AS_ONE, OPEN, CLOSED, UNKNOWN };
    enum Cells : uint32_t { WIDTH = 4, DEPTH = 5, ALL = 0x24, CELL_SIZE = 0x18, CELL_WAYS = 0x13 };
    struct Side {
        uint32_t neighbour;        // (where the one on that side is kept)
        int32_t x, z;
        uint8_t way;               // (its bit in a cell)
        uint32_t direction;
        uint32_t first, second;    // (the corners at its two ends)
    };
    enum Which : uint32_t { WEST, EAST, NORTH, SOUTH };
    static constexpr Side SIDES[] = {{0x64, -1, 0, 1, 0, 0, 2}, {0x68, 1, 0, 2, 2, 1, 3}, {0x6c, 0, -1, 4, 3, 0, 1}, {0x70, 0, 1, 8, 1, 2, 3}};
    struct Found { uint32_t side, first, second; };   // (the side, and round each of its ends)

    uint8_t *const self;
    void *const ground;
    uint8_t *const cells;
    alignas(16) float corners[4][4];

    uint8_t place(uint32_t axis) const { return self[axis]; }
    bool has_side(const Side &side) const {
        const uint8_t x = place(X), z = place(Z);
        if (side.x) return side.x < 0 ? x > 0 : x < (uint8_t)(cells[WIDTH] - 1);
        return side.z < 0 ? z > 0 : z < (uint8_t)(cells[DEPTH] - 1);
    }
    bool is_as_one(const uint8_t *other) const { return field((void *)other, HEIGHT) == field(self, HEIGHT) && !other[IS_APART]; }
    // Closed, unless the cell has a way there and the ground lets it through.
    uint32_t closed_or_not(uint8_t x, uint8_t z, const Side &to) const {
        const uint8_t ways = field<uint8_t *>(cells, ALL)[(z * cells[WIDTH] + x) * CELL_SIZE + CELL_WAYS];
        if (ways & to.way && tell<uint8_t>(0x721fb0, ground, (uint32_t)(uint8_t)(x + to.x), (uint32_t)(uint8_t)(z + to.z), 0u)) return UNKNOWN;
        return CLOSED;
    }
    uint32_t round_the_end(const uint8_t *beside, const Side &side, const Side &end) const {
        if (!has_side(end)) return OPEN;
        if (const uint8_t *const other = field<const uint8_t *>((void *)beside, end.neighbour)) return is_as_one(other) ? AS_ONE : OPEN;
        return closed_or_not((uint8_t)(place(X) + side.x), (uint8_t)(place(Z) + side.z), end);
    }
    bool is_wall(const Side &side) const {   // (something of the park's stands along it)
        const float first = corners[side.first][1], second = corners[side.second][1];
        const float level = kept(below(kept(((Exact)first + second + 1.0f) * 0.5f)));
        const auto is_level = [level](float y) { return __builtin_fabsl((Exact)y - level) < at<float>(0x1306364); };
        if (!(is_level(first) && is_level(second))) return false;
        return tell(0x4cc880, at<void *>(0x12f4e4c), 0x1fu, place(X) + side.x, place(Z) + side.z, whole(level), side.direction) != 0;
    }
    Found found(Which which) const {
        const Side &side = SIDES[which];
        if (!has_side(side)) return {OPEN, UNKNOWN, UNKNOWN};
        if (const uint8_t *const beside = field<const uint8_t *>(self, side.neighbour)) {
            const uint32_t ends = which < NORTH ? NORTH : WEST, so = is_as_one(beside) ? AS_ONE : OPEN;
            const uint32_t first = round_the_end(beside, side, SIDES[ends]);
            return {so, first, round_the_end(beside, side, SIDES[ends + 1])};
        }
        return {is_wall(side) ? (uint32_t)OPEN : closed_or_not(place(X), place(Z), side), UNKNOWN, UNKNOWN};
    }
    static uint32_t both(uint32_t a, uint32_t b) { return a == b ? a : a + b == 1 ? OPEN : CLOSED; }
    void joined_up() {
        for (auto &corner : corners) corner[3] = 3.40282347e+38f;
        ask(self, CORNERS, (float *)corners, cells);
        Found west = found(WEST), east = found(EAST), north = found(NORTH), south = found(SOUTH);
        // a side that does not go on takes what the sides across it know of its ends
        if (west.side > OPEN) west.first = north.first, west.second = south.first;
        if (east.side > OPEN) east.first = north.second, east.second = south.second;
        if (north.side > OPEN) north.first = west.first, north.second = east.first;
        if (south.side > OPEN) south.first = west.second, south.second = east.second;
        tell(0x727890, field<void *>(self, SHAPE), both(south.first, west.second), south.side, both(south.second, east.second), both(north.first, west.first), north.side,
             both(north.second, east.first), west.side, east.side);
    }
};

// 0x729b00
void __thiscall edges_joined(uint8_t *self, void *ground, uint8_t *cells) {
    g_repeats_zi++;
    Edges{self, ground, cells, {}}.joined_up();
}

// ---- an advert chosen in its menu ---------------------------------------------------------------------------------------------------------------
Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}
Exact natural_log(Exact v) {
    Exact given;
    __asm__("fldln2; fxch; fyl2x" : "=t"(given) : "0"(v));
    return given;
}
struct Advert {
    Block path;
    int32_t width, height;
    uint32_t unknown[5];
    uint8_t is_known, unknown_21, is_too_large, is_movie, unknown_24[4];
    uint8_t *shown_by;
};
static_assert(sizeof(Advert) == 0x2c);
struct Adverts {
    enum : uint32_t { WINDOW = 0xf8, MODEL = 0x12c, HAS_MODEL = 0x148, LIST = 0x158, WORDS = 0x160, SHOWN = 0x168, IS_PLAIN = 0x184, ALL = 0x118, COUNT = 0x11c, CHOSEN = 0x120 };
    static constexpr uint32_t THE_MODEL = 0x130b5c8, IS_CHOSEN = 0xdc;
    static constexpr int32_t LARGEST = 0x800, LARGEST_SHOWN = 0x200;
    static constexpr uint32_t MOST_BYTES = 2000000;
    uint8_t *const self;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    static uint8_t *all_adverts() { return at<uint8_t *>(0x1106e38); }
    Advert *chosen() const {
        const int32_t which = its<int32_t>(CHOSEN);
        return which < its<int32_t>(COUNT) && which >= 0 ? its<Advert *>(ALL) + which : nullptr;
    }
    void says(const Block &text) const { tell(0x41bea0, its<void *>(WORDS), &text); }
    void says(const char *what) const {
        const GameTextRef found(what);
        const Text text(words_of(found));
        says(text.block);
    }

    static uint32_t bytes_of(Block &path) {
        const char *const name = letters_of(path);
        void *const file = at<void *(__stdcall *)(const char *, uint32_t, uint32_t, void *, uint32_t, uint32_t, void *)>(0xf26120)(name, 0, 1, nullptr, 3, 0x80, nullptr);
        uint32_t about[13];   // (its size is in [8] and [9])
        const bool is_there = at<int(__stdcall *)(void *, uint32_t *)>(0xf26124)(file, about) != 0;
        const uint32_t size = !is_there ? 0 : about[8] ? ~0u : about[9];
        at<int(__stdcall *)(void *)>(0xf26144)(file);
        return size;
    }
    static bool is_small_enough(Advert &advert) { return !advert.is_movie || singleton<uint8_t *>(0x40ebc0)[0x14] || bytes_of(advert.path) < MOST_BYTES; }

    struct Shape { int32_t width, height; };
    static Shape shape_of(float width, float height) {   // powers of two at or below its own, none over the largest
        const float a_doubling = kept(1.0f / natural_log(2.0));
        const auto power = [a_doubling](Exact v) { return raised(2.0, kept(below(kept(natural_log(v) * a_doubling)))); };
        const float ratio = kept(power((Exact)width * 8.0f / height + 0.5f) * 0.125f);
        Shape shape;
        shape.width = whole(power(width));
        shape.height = whole(power(height));
        if (shape.width > LARGEST_SHOWN) shape = {LARGEST_SHOWN, whole(512.0f / (Exact)ratio)};
        if (shape.height > LARGEST_SHOWN) shape = {whole((Exact)ratio * 512.0f), LARGEST_SHOWN};
        return shape;
    }
    void shown(uint32_t ratio, bool is_large) const {
        const Text names[] = {Text(wide_text("8:1")), Text(wide_text("4:1")), Text(wide_text("2:1")), Text(wide_text("1:1")), Text(wide_text("1:2")), Text(wide_text("1:4")), Text(wide_text("1:8"))};
        {   // "640x480 (~1:1)"
            const Advert &advert = *chosen();
            Text height, width, texts[5];
            numbered(&height.block, advert.height);
            const Block *all = joined(*numbered(&width.block, advert.width), &texts[0].block, "x");
            all = joined(*all, &texts[1].block, height.block);
            all = joined(*all, &texts[2].block, " (~");
            all = joined(*all, &texts[3].block, names[ratio].block);
            says(*joined(*all, &texts[4].block, ")"));
        }
        const bool is_plain = its<uint8_t>(IS_PLAIN);
        uint32_t made = 0;
        if (!is_plain) {
            made = tell(0x465180, all_adverts(), chosen(), 0u, -1);
            field(all_adverts(), 0x844) = made;
        } else if (is_large) box_says(new_box(0x5b7f), "AdMenu_ImageTooLarge");
        if (its<uint8_t>(HAS_MODEL)) on_model(made);
        else in_window(ratio);
    }
    void on_model(uint32_t made) const {
        const auto model = [this] { return ref_interface<THE_MODEL>(self + MODEL); };
        if (!model() || its<uint8_t>(IS_PLAIN)) return;
        uint8_t *const it = (uint8_t *)model();
        field(it, 0x1b0) = tell(0x45eea0, all_adverts() + 0x84c, made);
        tell(0x833650, model(), 1u);
    }
    void in_window(uint32_t ratio) const {
        its<void *>(SHOWN) = window();
        its<void *>(WINDOW + 4) = its<void *>(SHOWN);
        tell(0x672130, its<void *>(SHOWN), self + WINDOW);
        tell(0x6b1330, its<void *>(SHOWN), 6u, self);
        struct { uint32_t table; void *window; uint32_t ratio; uint8_t is_movie; } told = {0xf27378, its<void *>(SHOWN), ratio, chosen()->is_movie};
        tell(0x87f320, singleton(0x8839b0), &told);
        of(0x674b70, its<void *>(SHOWN));
        of(0x6742e0, its<void *>(SHOWN));
    }
    static void *window() {
        void *const room = memory(0x154);
        if (!room) return nullptr;
        const GameTextRef title("AdMenu_SuitableScenery");
        return tell<void *>(0x676320, room, 0u, 0u, 0u, 0u, words_of(title), 0u, 1u);
    }
    void chosen_shown() const {
        Advert *const it = chosen();
        it->shown_by[IS_CHOSEN] = 1;
        if (void *const old = its<void *>(SHOWN)) ask(old, 0, 1u);
        its(SHOWN) = 0;
        if (!it->is_known) return says("AdMenu_InvalidImage");
        const bool is_good = is_small_enough(*it);
        it->is_too_large = !is_good;
        if (!is_good) {
            box_says(new_box(0x701990), "AdMenu_MovieTooLarge");
            return says("AdMenu_MovieTooLarge_Text");
        }
        const Shape shape = shape_of((float)it->width, (float)it->height);
        shown(tell(0x45e430, all_adverts(), shape.width, shape.height), it->width > LARGEST || it->height > LARGEST);
    }
};

// 0x41e400
void __thiscall advert_chosen(uint8_t *self, uint32_t which) {
    g_repeats_zi++;
    const Adverts its{self};
    if (Advert *const old = its.chosen()) old->shown_by[Adverts::IS_CHOSEN] = 0;
    its.its(Adverts::CHOSEN) = which;
    field(its.its<void *>(Adverts::LIST), 0xd8) = which;
    if (its.chosen()) its.chosen_shown();
    ask(self, 0xe4);
}

// ---- how a fence meets those beside it --------------------------------------------------------------------------------------------------------
struct Fence {
    enum : uint32_t { SHOWN = 0x118, LOOK = 0x11c, KIND = 0x120, SECOND = 0x124, X = 0x128, Z = 0x12c, FIRST = 0x134, OF = 0x138, SQUARES = 0x160, IS_CHANGED = 0x20c, LEFT_OUT = 0x210, PIECES = 0x288 };
    enum Piece : uint32_t { SORT = 7, IS_FENCE = 1, END = 0x38, PLAIN_END = 0, JOINED_END = 8, SIDE = 0xc0, NOT_SIDE = 0x3f, WHOLE = 0xc };
    static constexpr uint32_t THE_SQUARES = 0x13ce3d8;
    uint8_t *const self;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    bool is_whole(int32_t x, int32_t z) const {   // (the square there has a whole piece of the same fence)
        uint8_t *const other = tell<uint8_t *>(0xabd1c0, (void *)ref_interface<THE_SQUARES>(self + SQUARES), x, z);
        return other && !field(other, KIND) && field(other, OF) == its(OF) && (of(0xa905d0, other) & NOT_SIDE) == WHOLE;
    }
    void ends_joined() const {
        uint32_t &all = its(PIECES);
        uint8_t pieces[4];
        for (uint32_t i = 0; i < 4; i++) pieces[i] = (uint8_t)(all >> i * 8);
        static constexpr int8_t BESIDE[][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        for (uint8_t &piece : pieces) {
            if (!piece) break;
            const uint32_t end = piece & END;
            if ((piece & SORT) != IS_FENCE || (end != PLAIN_END && end != JOINED_END)) continue;
            const int32_t x = its<int32_t>(X), z = its<int32_t>(Z);
            const auto &first = BESIDE[piece >> 6], &second = BESIDE[((piece >> 6) + 1) & 3];
            const bool is_joined = (pieces[0] & NOT_SIDE) == WHOLE || is_whole(x + first[0], z + first[1]) || is_whole(x + second[0], z + second[1]);
            piece = (uint8_t)((piece & ~END) | (is_joined ? JOINED_END : PLAIN_END));
        }
        all = pieces[3] << 24 | pieces[2] << 16 | pieces[1] << 8 | pieces[0];
    }
    void changed() const { its<uint8_t>(IS_CHANGED) = 1; }
    void looks(uint32_t x, uint32_t z) const {
        const auto look_of = [x, z](uint32_t piece) { return tell(0xaa0d80, at<void *>(0x13cdfe4), x, z, piece); };
        const uint32_t kind = its(KIND);
        uint32_t look = 0;
        if (kind == 2) {
            look = look_of(its(FIRST) + its(SECOND)) << 4;
            look |= look_of(its(FIRST));
        } else if (kind <= 4) look = look_of(its(FIRST));
        look &= ~its(LEFT_OUT);
        if (look == its<uint8_t>(LOOK)) return;
        its<uint8_t>(LOOK) = (uint8_t)look;
        changed();
    }
};

// 0xaafc00
void __thiscall fences_meet(uint8_t *self, uint32_t x, uint32_t z) {
    g_repeats_zi++;
    const Fence its{self};
    if (!its.its(Fence::KIND)) its.ends_joined();
    if (its.its(Fence::PIECES) != its.its(Fence::SHOWN)) {
        its.its(Fence::SHOWN) = its.its(Fence::PIECES);
        its.changed();
    }
    its.its(Fence::PIECES) = ~0u;
    its.looks(x, z);
}

// ---- shapes drawn, each with its paint --------------------------------------------------------------------------------------------------------
struct Painted {
    uint32_t when;       // (the drawings it is in)
    void *paint;         // (none: the plain one)
    uint32_t unknown, how;
    uint32_t unknown_10;
    void *colours;
};
struct PaintedShapes {
    enum How : uint32_t { COLOURS_ONLY, PAINTED, PAINTED_SEEN_THROUGH };
    static constexpr uint32_t SETTINGS = 0x1408b88;
    Painted **paints;
    int32_t count;
    void **shapes;

    // What a drawing is set to: one or two values, and nothing for the rest.
    template <class... A> static void set(void *on, uint32_t way, uint32_t maker, A... values) {
        uint8_t none;
        uint32_t room[16];
        const void *const n = &none;
        void *made;
        if constexpr (sizeof...(A) == 1) made = tell<void *>(maker, (uint32_t *)room, values..., n, n, n, n, n, n, n, n, n, n, n, n, n, n, n);
        else made = tell<void *>(maker, (uint32_t *)room, values..., n, n, n, n, n, n, n, n, n, n, n, n, n, n);
        ask(on, 0xac, at(way), made);
        of(0xcd6480, (void *)SETTINGS);
    }
    static void *first_picture(void *paint) {
        uint8_t *const all = of<uint8_t *>(0xcc1c60, paint);
        void ***const first = field<uint16_t>(all, 0x30) ? field<void ****>(all, 0x34)[0] : nullptr;
        return **first;
    }
    void drawn(void *on, int32_t i) const {
        void **own = nullptr;   // (a paint made for this drawing)
        const Painted &it = *paints[i];
        if (it.how == COLOURS_ONLY) {
            void *colours = it.colours;
            set(on, 0x130bba4, 0x8534a0, &colours);
        } else if (it.how == PAINTED || it.how == PAINTED_SEEN_THROUGH) {
            const bool is_plain = it.how == PAINTED;
            const auto paint_of = [&it] { return it.paint ? it.paint : at<void *>(0x1310e60); };
            void *paint = of<void *>(0xcc1a20, paint_of());
            if (!paint) {
                const uint32_t kind = of(0xce1390, (void *)(is_plain ? 3 : 4));
                void *const room = memory(4);
                own = room ? tell<void **>(0xcc1f30, room, paint_of(), kind, 0u, 0u, 0u, 0u) : nullptr;
                paint = *own;
            }
            void *picture = first_picture(paint), *colours = it.colours;
            set(on, is_plain ? 0x130bab0 : 0x130bb88, 0x85b290, &picture, &colours);
        }
        ask(on, 0x44, shapes[i]);
        if (own) {
            of(0xcc2090, own);
            ((void(__cdecl *)(void *))0xbce000)(own);
        }
        tell(0xcd63a0, (void *)SETTINGS, shapes[i], 0u);
    }
};

// 0xcf1290
void __thiscall shapes_painted(const PaintedShapes *self, uint32_t how, uint32_t when) {
    g_repeats_zi++;
    void *const on = at<void *>(0x13d0db8);
    ask(on, 0xb8, 0u, how);
    for (int32_t i = 0; i < self->count; i++)
        if (self->paints[i]->when & when) self->drawn(on, i);
}

// ---- a piece of track made ready --------------------------------------------------------------------------------------------------------------
struct Matrix { float m[4][4]; };
struct TrackPiece {
    enum : uint32_t {
        FLAGS = 0x2c, THING = 0x40, MODEL = 0x94, PLACE = 0x130, KIND = 0x134, OVERLAY = 0x138, RIDE = 0x13c, STATE = 0x194, NEXT = 0x19c, TOLD = 0x1e4, NEW_STATE = 0x24c, TRACK = 0x250, CAR_BONE = 0x26c,
        CAR_PLACE = 0x270
    };
    static constexpr uint32_t THE_RIDE = 0x12f5638, THE_NEXT = 0x12f561c, THE_MODEL = 0x130b5c8;
    uint8_t *const self;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    static void ready(void *object) {
        if (!(field<uint8_t>(object, 0x2c) & 1)) of(0x800860, object);
    }
    void *ride() const { return (void *)ref_interface<THE_RIDE>(self + RIDE); }
    uint8_t *model() const { return (uint8_t *)ref_interface<THE_MODEL>(self + MODEL); }

    void next_ready() const {
        uint8_t *const reference = self + NEXT;
        const auto next = [reference] { return (uint8_t *)ref_interface<THE_NEXT>(reference); };
        if (!next()) return;
        ready(next());
        if (!tell(0x846ae0, next() + 0x40)) of(0x5c2590, reference);
    }
    void *cars() const { return of<void *>(0x59acc0, of<void *>(0x5d4870, ride())); }
    void ride_ready() const {
        ready(ride());
        ready(of<void *>(0x5d4870, ride()));
        ready(cars());
    }
    bool has_track() const { return tell<uint8_t>(0xbd1420, self + TRACK, 0u) != 0; }
    void track_found(const Block &overlay) const {
        if (has_track()) return;
        singleton(0xbdadc0);
        const OpenFile file(overlay);
        {
            const Bytes name(its<Block>(OVERLAY));
            uint32_t found[16];
            tell(0xbd14e0, self + TRACK, tell<void *>(0x5bfe80, (uint32_t *)found, &name.block, &file, 0u));
            of(0xbd1880, found);
        }
        singleton(0xbd9fa0);
        if (has_track()) return;
        Text whole;
        {
            Text start;
            joined(*joined(its<Block>(OVERLAY), &start.block, ", overlay "), &whole.block, overlay);
        }
        const Text what(wide_text("TrackPiece::Activation(): failed to resolve symbol"));
        of(0x468450, &whole.block, &what.block);
    }
    void track_taken() const {
        if (!has_track()) return;
        tell(0x5bd9d0, self, its(TRACK + 8));
        tell(0x84ba40, self + THING, of(0xbc9280, its<void *>(TRACK + 8)));
    }

    static float times(const float *a, const Matrix &b, uint32_t column, bool first_goes_first) {   // (added in the game's own order)
        const auto part = [&](uint32_t k) { return (Exact)a[k] * b.m[k][column]; };
        return first_goes_first ? kept(part(0) + part(3) + part(2) + part(1)) : kept(part(3) + part(2) + part(1) + part(0));
    }
    void car_placed(uint8_t *shape) const {
        const int32_t bone = [&] {
            const Text name(wide_text("CarTransform"));
            return its<int32_t>(CAR_BONE) = ask<int32_t>(shape + 8, 0, &name.block);
        }();
        if (bone < 0) return;
        Matrix of_bone, back;
        ask(field<uint8_t *>(model(), 0x84) + 8, 8, &of_bone, bone);
        const uint32_t *const from = &field(model(), 0xf0);
        for (uint32_t i = 0; i < 16; i++) ((uint32_t *)&back)[i] = from[i];
        of(0xc1fc30, &back);
        float *const to = &its<float>(CAR_PLACE);
        for (uint32_t row = 0; row < 4; row++)
            for (uint32_t column = 0; column < 4; column++) to[row * 4 + column] = times(of_bone.m[row], back, column, !row || !column);
        of(0xc1fc30, to);
    }
    void model_ready() const {
        uint8_t *const it = model();
        if (!it) return;
        const auto is_ours = [&] { tell(0x82af50, it, self); };
        if (of<uint8_t *>(0x828820, it) != self + KIND) is_ours();
        ready(it);
        const auto shape = [it] { return field<uint8_t *>(it, 0x84); };
        if (!shape()) return;
        const uint32_t was = field(shape(), 0x148);
        if (ask(self + KIND, 0) != was) {
            is_ours();
            tell(0x8335e0, it, 0u);
        }
        uint8_t *const now = shape();
        tell(0x860530, now, self + PLACE);
        car_placed(now);
    }
    void park_told() const {   // (of a piece that shows for all)
        void *const thing = self + THING;
        if (!(its<uint8_t>(FLAGS) & 1) || !ask(thing, 0x94) || !(ask<uint32_t *>(thing, 0x94)[6] & 0x1000000)) return;
        uint32_t reference[8];
        tell(0x40f6e0, (uint32_t *)reference, self);
        if (!at(0x133a25c))
            if (void *const room = memory(0x38)) tell(0x93c390, room, 0u);
        tell(0x93c590, at<void *>(0x133a25c), (uint32_t *)reference);
        tell(0x40f730, (uint32_t *)reference);
    }
    void made_ready() const {
        next_ready();
        ride_ready();
        Text overlay;
        ask(cars(), 0x40, &overlay.block);
        track_found(overlay.block);
        track_taken();
        of(0x84bca0, self);
        model_ready();
        each_value(its<Node *>(TOLD), [](uint8_t *told) { of(0x826e30, told); });
        park_told();
        if (field(singleton(0x440fd0), 0x70) == 0x10) of(0x5cb500, self);
    }
};

// 0x5cc7b0
void __fastcall track_piece_ready(uint8_t *self) {
    g_repeats_zi++;
    const TrackPiece its{self};
    int32_t &state = its.its<int32_t>(TrackPiece::NEW_STATE);
    if (state >= 0) {
        its.its<int32_t>(TrackPiece::STATE) = state;
        state = -1;
    }
    if (its.ride()) return its.made_ready();
    of(0x84bca0, self);   // (with no ride it goes)
    ask(self, 0, 1u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x729b00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xb8, 0x03};
REWRITE("RepeatsZI::EdgesJoined", 0x729b00, first_0x729b00, (&edges_joined), &g_repeats_zi);
static const uint8_t first_0x41e400[] = {0x6a, 0xff, 0x68, 0x2f, 0x6b, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZI::AdvertChosen", 0x41e400, first_0x41e400, (&advert_chosen), &g_repeats_zi);
static const uint8_t first_0xaafc00[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00};
REWRITE("RepeatsZI::FencesMeet", 0xaafc00, first_0xaafc00, (&fences_meet), &g_repeats_zi);
static const uint8_t first_0xcf1290[] = {0x6a, 0xff, 0x68, 0x6c, 0x79, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZI::ShapesPainted", 0xcf1290, first_0xcf1290, (&shapes_painted), &g_repeats_zi);
static const uint8_t first_0x5cc7b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x22, 0x53, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZI::TrackPieceReady", 0x5cc7b0, first_0x5cc7b0, (&track_piece_ready), &g_repeats_zi);
