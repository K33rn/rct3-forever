// Families of near twins: names with a place left in them, squares of a map worked through, what is in sight, parts a thing has only
// once it is asked for, things dragged, and what the drawing is set to for pictures of a kind.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zm;

// ---- names --------------------------------------------------------------------------------------------------------------------------------
// The name given to a thing: "#Name#" is one of the game's texts, and any other may say %ME% where its owner's name goes.
struct Naming {
    struct Found {   // one of the game's texts, by a name in wide letters
        uint32_t room[7];
        explicit Found(const Block &name) {
            const Bytes its(name);
            tell(0x410c90, room, &its.block, 0x1303cfcu, 1u);
        }
        Found(const Found &) = delete;
        ~Found() { of(0xbd1880, room); }
        bool is_there() { return tell<uint8_t>(0xbd1420, room, 0u) != 0; }
        Block words() const { return wide_or_none((const uint16_t *)(uintptr_t)room[2]); }
    };
    static void put_for(Block &name, const Text &what, const Block *with) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&name, &what.block, with); }
    static void put_for(Block &name, const char *what, const uint16_t *with) {
        const Text its(wide_text(what)), other(wide_or_none(with));
        put_for(name, its, &other.block);
    }
    // false when it is none of the game's; `then` is done while what was found is still held
    template <class F> static bool is_the_games(Block &name, F then) {
        if (name->length <= 2 || own_letter(name, 0) != '#' || own_letter(name, name->length - 1) != '#') return false;
        Text inside;
        part_of_text(name, &inside.block, 1, (int32_t)name->length - 2);
        Found found(inside.block);
        if (found.is_there()) {
            let_go(name);
            name = found.words();
        }
        then();
        return true;
    }
    static bool is_the_games(Block &name) { return is_the_games(name, [] {}); }
};
constexpr const char ME[] = "%ME%";

// 0x4c0850
Block *__fastcall ride_named(uint8_t *self) {
    g_repeats_zm++;
    Block &name = field<Block>(self, 0x68);
    text_shared(name, field<const Block>(self, 0x6c));
    if (!Naming::is_the_games(name, [&name] {
            const Text wasp(wide_or_none(at<const uint16_t *>(0x13038f8))), its(wide_text("#LOOPINGWASP#"));
            Naming::put_for(name, its, &wasp.block);
        }))
        Naming::put_for(name, ME, field<const uint16_t *>(field<void *>(self, 0xa8), 4));
    return &name;
}
// 0xb87790
Block *__fastcall named_by_part(uint8_t *self) {
    g_repeats_zm++;
    Block &name = field<Block>(self, 0x58);
    text_shared(name, field<const Block>(self, 0x5c));
    if (!Naming::is_the_games(name)) {
        const Text its(wide_text(ME)), other(wide_or_none(of<const uint16_t *>(0xb92540, kept_part<0x13d0218>(self + 0x84))));
        Naming::put_for(name, its, &other.block);
    }
    return &name;
}
// 0xa89bf0
Block *__fastcall named_by_game(uint8_t *self) {
    g_repeats_zm++;
    Block &name = field<Block>(self, 0xe0);
    text_shared(name, field<const Block>(self, 0x68));
    if (!Naming::is_the_games(name)) {
        const Text other(wide_or_none(at<const uint16_t *>(0x12fdc8c))), its(wide_text(ME));
        Naming::put_for(name, its, &other.block);
    }
    return &name;
}
// 0x98da70
Block *__fastcall named_by_itself(uint8_t *self) {
    g_repeats_zm++;
    Block &name = field<Block>(self, 0x144);
    text_shared(name, field<const Block>(self, 0xec));
    if (!Naming::is_the_games(name)) {
        const Text its(wide_text(ME));
        Text room;
        Naming::put_for(name, its, tell<const Block *>(0x98a870, self, &room.block));
    }
    return &name;
}

// ---- what is in sight ---------------------------------------------------------------------------------------------------------------------
struct Sight {
    struct Item {
        float at[4], ahead[4], far_off;
        uint32_t value, rest[2];
    };
    static_assert(sizeof(Item) == 0x30);
    struct Items { Item *all; void *drawn_by; uint8_t is_on; };
    float planes[6][4];
    const Items *items;

    static constexpr uint32_t CAMERA_IS_FLAT = 0x1400306, CAMERA_HEIGHT = 0x14002f8, CAMERA_AT = 0x14002c0, CAMERA_AHEAD = 0x14002a0;

    bool has(const float *low, const float *high, const char *const (&orders)[6]) const {
        for (int p = 0; p < 6; p++) {   // (the corner least far along each plane)
            const float *const plane = planes[p];
            const auto share = [&](int a) { return (Exact)(plane[a] > 0 ? low[a] : high[a]) * plane[a]; };
            const char *const o = orders[p];
            if (!(((share(o[0] - '0') + share(o[1] - '0')) + share(o[2] - '0')) + plane[3] <= 0)) return false;
        }
        return true;
    }
    // drawn when it is near enough and turned towards the camera
    template <int ORDER> void draw(uint32_t which) const {
        if (!items->is_on) return;
        const float *const camera = &at<const float>(CAMERA_AT), *const looks = &at<const float>(CAMERA_AHEAD);
        const bool is_flat = at<uint8_t>(CAMERA_IS_FLAT) != 0;
        Item &it = items->all[which];
        const Exact off = is_flat ? (Exact)at<const float>(CAMERA_HEIGHT) : root(squared<ORDER>((Exact)it.at[0] - camera[0], (Exact)it.at[1] - camera[1], (Exact)it.at[2] - camera[2]));
        if (!(off <= it.far_off)) return;
        const auto towards = [&](Exact x, Exact y, Exact z) { return (z * it.ahead[2] + y * it.ahead[1]) + x * it.ahead[0]; };
        if (is_flat) {
            if (!(towards(looks[0], looks[1], looks[2]) < 0)) return;
        } else {   // (from a little ahead of it)
            const float ahead_z = kept((Exact)it.ahead[2] * 0.2f), x = kept((Exact)it.ahead[0] * 0.2f + it.at[0]);
            const float to_x = kept((Exact)x - camera[0]), to_y = kept(((Exact)it.ahead[1] * 0.2f + it.at[1]) - camera[1]);
            if (!(towards(to_x, to_y, ((Exact)ahead_z + it.at[2]) - camera[2]) < 0)) return;
        }
        tell(0x430d00, items->drawn_by, &it.at, &it.ahead, it.value);
    }
};
static_assert(__builtin_offsetof(Sight, items) == 0x60);

// 0x431450
void __thiscall one_seen(const Sight *self, const uint32_t *which, const float *low, const float *high, bool may_be_out) {
    g_repeats_zm++;
    static constexpr const char *ORDERS[6] = {"201", "210", "210", "201", "021", "210"};
    if (may_be_out && !self->has(low, high, ORDERS)) return;
    self->draw<201>(*which);
}
struct SightLeaf {   // (of the tree of what can be seen)
    struct Boxed { float low[3], high[3]; uint32_t which, is_there; };
    uint32_t unknown[4];
    int32_t count;
    uint32_t unknown_too;
    Boxed *all;
};
// 0x431fd0
void __thiscall leaf_seen(const SightLeaf *self, const Sight *sight, bool may_be_out) {
    g_repeats_zm++;
    static constexpr const char *ORDERS[6] = {"102", "210", "021", "210", "021", "021"};
    for (int32_t i = 0; i < self->count; i++) {
        const SightLeaf::Boxed &it = self->all[i];
        if (!it.is_there || (may_be_out && !sight->has(it.low, it.high, ORDERS))) continue;
        sight->draw<12>(it.which);
    }
}

// ---- squares of a map ---------------------------------------------------------------------------------------------------------------------
// Each has the piece that is there and the one that is to be, both kept references.
struct MapPieces {
    static constexpr uint32_t PIECE = 0x13ce3bc;
    enum : uint32_t { LEVEL = 0x48, AREA = 0x4c, SQUARES = 0x5c };
    enum : uint32_t { BELOW = 0x124, ABOVE = 0x138 };   // (as many levels as a piece takes)
    struct Area { int32_t from_x, from_y, to_x, to_y; };
    struct Square {
        uint32_t now[7], next[7], rest[8];
        uint8_t *its_now() { return kept_part<PIECE>(now + 1); }
        uint8_t *its_next() { return kept_part<PIECE>(next + 1); }
    };
    static_assert(sizeof(Square) == 0x58);
    uint8_t *const self;

    Square *square(int32_t x, int32_t y) const {
        const Area &all = field<Area>(self, AREA);
        if (x < all.from_x || x > all.to_x || y < all.from_y || y > all.to_y) return nullptr;
        return field<Square *>(self, SQUARES) + ((all.to_x - all.from_x + 1) * (y - all.from_y) - all.from_x + x);
    }
    template <class F> void each_next(const Area &of, F f) const {   // where a piece is to be
        for (int32_t x = of.from_x; x <= of.to_x; x++)
            for (int32_t y = of.from_y; y <= of.to_y; y++)
                if (Square *const its = square(x, y); its && its->its_next()) f(*its, x, y);
    }
};

// 0xac0560: the pieces that are to be there put there; one that cannot be is given up.
void __thiscall pieces_put(uint8_t *self, int32_t from_x, int32_t from_y, int32_t to_x, int32_t to_y) {
    g_repeats_zm++;
    MapPieces{self}.each_next({from_x, from_y, to_x, to_y}, [](MapPieces::Square &its, int32_t x, int32_t y) {
        if (!tell<uint8_t>(0xaad870, its.its_next(), x, y, 0u)) {
            of(0xabeac0, its.next);
            return;
        }
        if (its.its_now()) {
            uint8_t *const next = its.its_next();
            tell(0xab4f90, its.its_now(), next);
            of(0xabeac0, its.now);
        }
        its.its_next();
        tell(0x7cbf50, its.now, its.next);
        forget((uint8_t *)its.next);
        refer((uint8_t *)its.next, singleton<uint8_t *>(0x805750));
        if (!at<const uint8_t *>(0x13cdfe4)[0x2c]) of(0xaae290, its.its_now());
    });
    tell(0xabf250, self, from_x - 1, from_y - 1, to_x + 1, to_y + 1);   // (the squares around looked at again)
    singleton<void>(0x85c890);
}
// 0xabff60: the pieces that are to be there given up, and the levels they would have taken looked at again.
void __thiscall pieces_given_up(uint8_t *self, int32_t from_x, int32_t from_y, int32_t to_x, int32_t to_y) {
    g_repeats_zm++;
    int32_t above = 0, below = 2;
    MapPieces{self}.each_next({from_x, from_y, to_x, to_y}, [&](MapPieces::Square &its, int32_t, int32_t) {
        if (field<int32_t>(its.its_next(), MapPieces::ABOVE) > above) above = field<int32_t>(its.its_next(), MapPieces::ABOVE);
        if (field<int32_t>(its.its_next(), MapPieces::BELOW) > below) below = field<int32_t>(its.its_next(), MapPieces::BELOW);
        if (its.its_now()) tell(0xaae2d0, its.its_next(), 0u);
        of(0xabeac0, its.next);
    });
    const int32_t &level = field<int32_t>(self, MapPieces::LEVEL);
    for (int32_t i = level - above; i <= level + below; i++)
        if (void *const map = tell<void *>(0xa9f090, at<void *>(0x13cdfe4), i)) tell(0xabf250, map, from_x - 1, from_y - 1, to_x + 1, to_y + 1);
}
// 0xabd910: what the pieces that are to be there cost.
int32_t __thiscall pieces_cost(uint8_t *self, int32_t from_x, int32_t from_y, int32_t to_x, int32_t to_y) {
    g_repeats_zm++;
    int32_t all = 0;
    MapPieces{self}.each_next({from_x, from_y, to_x, to_y}, [&](MapPieces::Square &its, int32_t x, int32_t y) {
        if (!tell<uint8_t>(0xaad870, its.its_next(), x, y, 0u)) return;
        if (uint8_t *const now = its.its_now()) all += tell<int32_t>(0xab13f0, its.its_next(), now);
        else all += tell<int32_t>(0xab0c50, its.its_next(), 0u);
    });
    return all;
}

// ---- parts made when they are asked for ---------------------------------------------------------------------------------------------------
// 0x5c6c80
uint8_t *__fastcall led_part(uint8_t *self) {
    g_repeats_zm++;
    const auto its = [self] { return kept_part<0x12f56a8>(self + 0x1cc); };
    if (!its()) {
        void *const room = memory(0xc0);
        kept_anew(self + 0x1c8, 0xf3f0e0, room ? tell<void *>(0x5f27a0, room, 0u, 0u, 0u) : nullptr, 0x5c1d50);
        tell(0x5f1f20, its(), self);
    }
    return its();
}
// 0x56bd20
void __thiscall part_changed(uint8_t *self, uint8_t *to) {
    g_repeats_zm++;
    const auto its = [self] { return kept_part<0x12f5638>(self + 0xdc); };
    if (to == its()) return;
    tell(0x5d5730, its(), self);
    kept_anew(self + 0xd8, 0xf3b08c, to, 0x560f00);
    tell(0x5da750, its(), self);
}
// 0xa9b800
void __fastcall map_let_go(uint8_t *self) {
    g_repeats_zm++;
    uint8_t *const its = kept_part<0x13ce3d8>(self + 0x19c);
    if (!its) return;
    const uint32_t x = self[0x1b8], y = self[0x1b9];
    tell(0xabff60, its, x, y, x, y);
    kept_anew(self + 0x198, 0xf91d50, nullptr, 0xa9a440);
}
// 0x9a7d90
uint8_t *__fastcall chosen_part(uint8_t *self) {
    g_repeats_zm++;
    if (!kept_part<0x1341354>(self + 0x74)) {
        struct Listed { void *next, *prev, *it; };
        const Listed *const first = at<const Listed *>(0x10f0ce8);
        kept_anew(self + 0x70, 0xf7ff18, first->next && first ? first->it : nullptr, 0x98bc00);
    }
    return kept_part<0x1341354>(self + 0x74);
}
// 0x9d4c70
uint8_t *__fastcall made_part(uint8_t *self) {
    g_repeats_zm++;
    if (!kept_part<0x1341614>(self + 0x220)) kept_anew(self + 0x21c, 0xf84fac, singleton(0x9d4800), 0x9d2640);
    return kept_part<0x1341614>(self + 0x220);
}
// 0xb7c9a0
uint32_t __thiscall shown_anew(uint8_t *self, void *what) {
    g_repeats_zm++;
    enum : uint8_t { IS_READY = 1 };
    const auto its = [self] { return kept_part<0x13cee84>(self + 0x7c); };
    if (uint8_t *const old = its()) {
        ask(old, 0, 1u);
        forget(self + 0x78);
        refer(self + 0x78, singleton<uint8_t *>(0x805750));
    }
    kept_anew(self + 0x78, 0xf9857c, ask<void *>(self, 0x48), 0xb1ecb0);
    if (!(its()[0x2c] & IS_READY)) of(0x800860, its());
    uint8_t *const now = its();
    return ask(now, 0x1c, of(0xb44910, what));
}

// ---- dragged with the mouse ---------------------------------------------------------------------------------------------------------------
// What is at 0xa0 in a window: while it is moved the window goes along, else the number it stands for follows the mouse.
struct Dragged {
    static constexpr float EDGE = 18;
    struct Mouse {
        uint8_t unknown[0xe8];
        float was[4], at[2];
    };
    static_assert(__builtin_offsetof(Mouse, at) == 0xf8);
    struct Box { float left, top, right, bottom; };
    uint8_t *const self;

    Exact wide() const { return (Exact)field<const float>(self, 0u - 0x58) - field<const float>(self, 0u - 0x60); }
    Exact high() const { return (Exact)field<const float>(self, 0u - 0x54) - field<const float>(self, 0u - 0x5c); }
    float least_side() const {
        const float down = kept(high() - EDGE), across = kept(wide());
        return down > across ? across : down;
    }
    void move(const Mouse &mouse, const float *held_at) const {
        const float x = kept(((Exact)mouse.at[0] + held_at[0]) - mouse.was[0]);
        const Exact y = ((Exact)mouse.at[1] + held_at[1]) - mouse.was[1];
        void *const window = field<void *>(field<void *>(self, 0u - 0xa0), 0x3c);
        const Box &its = field<const Box>(window, 0x7c), to = {x, kept(y), kept(((Exact)its.right - its.left) + x), kept(((Exact)its.bottom - its.top) + y)};
        tell(0x6afaf0, window, &to);
    }
    // the number is worked out only when there is something that has it
    template <class F> void follow(const Mouse &mouse, uint32_t is_moved, uint32_t part, F number) const {
        if (self[is_moved]) return move(mouse, &field<const float>(self, is_moved + 4));
        if (!kept_part<0x13ce434>(self + part)) return;
        const float to = number();
        field<float>(kept_part<0x13ce434>(self + part), 0x40) = to;
    }
    static float at_most(float v, float most) { return v > most ? most : v; }
    static float at_least(float v, float least) { return !(v >= least) ? least : v; }
};
Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}

// 0xaea420: by how far it is from the middle
void __thiscall dragged_from_middle(uint8_t *self, const Dragged::Mouse *mouse) {
    g_repeats_zm++;
    const Dragged its{self};
    its.follow(*mouse, 0x2c, 0x10, [&] {
        const float middle_y = kept((its.high() - Dragged::EDGE) * 0.5f), middle_x = kept(its.wide() * 0.5f), side = its.least_side();
        const float x = kept((Exact)mouse->at[0] - middle_x);
        const Exact y = ((Exact)mouse->at[1] - Dragged::EDGE) - middle_y;
        const float far_off = kept(raised(y * kept(y) + (Exact)x * x, 0.5) * 5.0f / ((Exact)side * 0.5f));
        return Dragged::at_least(Dragged::at_most(far_off, 5), 0.001f);
    });
}
// 0xacf3a0: by how steeply it is from the edge of the round thing drawn there
void __thiscall dragged_steeply(uint8_t *self, const Dragged::Mouse *mouse) {
    g_repeats_zm++;
    const Dragged its{self};
    its.follow(*mouse, 0x2c, 0x10, [&] {
        float x = mouse->at[0];
        if (its.wide() * 0.5f > x) x = kept(its.wide() - x);
        const float side = its.least_side();
        const float steep = kept((x - (its.wide() * 0.5f + (Exact)side * 0.25f)) / ((Exact)mouse->at[1] - Dragged::EDGE) + 1.0f);
        return Dragged::at_most(Dragged::at_least(steep, 0.8f), 3);
    });
}
// 0xaebf50: by how far down it is
void __thiscall dragged_down(uint8_t *self, const Dragged::Mouse *mouse) {
    g_repeats_zm++;
    const Dragged its{self};
    its.follow(*mouse, 0x2c, 0x10, [&] {
        const float down = Dragged::at_least(kept((Exact)mouse->at[1] - Dragged::EDGE), 0);
        return Dragged::at_least(Dragged::at_most(kept((Exact)down * 20.0f / (its.high() - Dragged::EDGE)), 20), 0);
    });
}
// 0xad0710: by how far it has gone sideways
void __thiscall dragged_sideways(uint8_t *self, const Dragged::Mouse *mouse) {
    g_repeats_zm++;
    Dragged{self}.follow(*mouse, 0x44, 0x18, [&] { return kept(((Exact)mouse->at[0] - mouse->was[0]) * 0.02f + field<const float>(self, 0x40)); });
}

// ---- what the drawing is set to for a kind of picture -------------------------------------------------------------------------------------
// Only what differs from how the last one was drawn is set again.
struct Look {
    uint8_t *it;
    static uint32_t material(const Look &of) {
        const uint32_t own = field(of.it, 0);
        return own ? own : at(0x1310e60);
    }
    bool has(uint32_t flag) const { return it[flag] != 0; }
    uint32_t word(uint32_t which) const { return field(it, which); }
    bool is_as(const Look &other) const {   // (the same material, and used alike)
        if (material(*this) != material(other)) return false;
        for (uint32_t i = 4; i < 0x18; i += 4)
            if (word(i) != other.word(i)) return false;
        return true;
    }
};
struct Drawing {
    static uint8_t *device() { return at<uint8_t *>(0x13d0db8); }
    static void *made(void **to, const Look &look) {
        return tell<void *>(0xcc1f30, to, Look::material(look), look.word(4), look.word(8), look.word(0xc), look.word(0x10), look.word(0x14));
    }
    static void set(void *way, void *values, uint32_t settings) {
        ask(device(), 0xac, way, values);
        of(0xcd6480, (void *)(uintptr_t)settings);
    }
    // by its picture alone, or with two numbers more (that it is, and nothing)
    static void set(void *way, uint32_t picture, bool is_more, uint32_t settings = 0x1408b88) {
        uint8_t none;
        uint32_t room[16];
        const void *const n = &none;
        if (is_more) {
            const uint32_t yes = 1, no = 0;
            set(way, tell<void *>(0x499160, room, &picture, &yes, &no, n, n, n, n, n, n, n, n, n, n, n, n, n), settings);
        } else {
            set(way, tell<void *>(0x8534a0, room, &picture, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n), settings);
        }
    }
    static void nowhere() {   // (where they are drawn is where they say)
        static constexpr Matrix4 PLAIN = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
        const Matrix4 plain = PLAIN;
        ask(device(), 0xb8, 0u, &plain);
    }
    static void nearer(int32_t by) {   // a little nearer to the camera
        uint8_t *const on = device();
        at<uint8_t>(0x1400304) |= 1;
        at<float>(0x14002fc) = kept(((Exact)by * 0.0025f + 1.0f) - 1.0f);
        of(0xcd75c0, (void *)0x1400160);
        ask(on, 0xb8, 2u, (void *)0x1400240);
    }
    static void at_place(uint32_t x, uint32_t y) { tell(0x9f8b40, field<void *>(singleton(0x425920), 0x78), x, y); }
    // the material kept from one to the next, the last one let go
    static void *kept_way(uint8_t *self, uint32_t kept_at, uint32_t way_at, const Look &look) {
        void **&its = field<void **>(self, kept_at);
        if (its) {
            of(0xcc2090, its);
            ((void(__cdecl *)(void *))0xbce000)(its);
            its = nullptr;
        }
        void **const room = (void **)memory(4);
        if (room) made(room, look);
        its = room;
        return field<void *>(self, way_at) = of<void *>(0xcc1c60, *its);
    }
    struct Material {   // (only while it is set)
        void *it;
        explicit Material(const Look &look) { made(&it, look); }
        Material(const Material &) = delete;
        ~Material() { of(0xcc2090, &it); }
    };
};

// 0x978e80
void __thiscall shadows_look(uint8_t *self, const Look last, const Look look) {
    g_repeats_zm++;
    enum : uint32_t { IS_CUT = 0x18, IS_MORE = 0x19, IS_NOWHERE = 0x1a, NEARER = 0x24, PICTURE = 0x28, PLACE = 0x30 };
    if (!look.is_as(last) || look.it[IS_MORE] != last.it[IS_MORE] || look.word(PICTURE) != last.word(PICTURE))
        Drawing::set(Drawing::kept_way(self, 0x78, 0x18, look), look.word(PICTURE), look.has(IS_MORE));
    if (look.has(IS_NOWHERE) && !last.has(IS_NOWHERE)) Drawing::nowhere();
    if (look.it[IS_CUT] != last.it[IS_CUT]) {
        uint8_t *const cut = at<uint8_t *>(0x12f4b0c);
        if (look.has(IS_CUT) && cut) {
            ask(Drawing::device(), 0xbc, cut + 0x30, 0xfu, 0u);
            ask(Drawing::device(), 0xa4, 3u, 2u);
        } else {
            ask(Drawing::device(), 0xbc, 0u, 0u, 0u);
        }
    }
    if (look.word(NEARER) != last.word(NEARER)) Drawing::nearer((int32_t)look.word(NEARER));
    if (look.word(PLACE) != last.word(PLACE) || look.word(PLACE + 4) != last.word(PLACE + 4)) Drawing::at_place(look.word(PLACE), look.word(PLACE + 4));
}
// 0x977770
void __thiscall marks_look(uint8_t *self, const Look last, const Look look) {
    g_repeats_zm++;
    enum : uint32_t { IS_MORE = 0x18, NEARER = 0x1c, PICTURE = 0x20, PLACE = 0x28 };
    if (!look.is_as(last) || look.it[IS_MORE] != last.it[IS_MORE] || look.word(PICTURE) != last.word(PICTURE))
        Drawing::set(Drawing::kept_way(self, 0x50, 0x14, look), look.word(PICTURE), look.has(IS_MORE), 0x1400318);
    if (look.word(NEARER) != last.word(NEARER)) Drawing::nearer((int32_t)look.word(NEARER));
    if (look.word(PLACE) != last.word(PLACE) || look.word(PLACE + 4) != last.word(PLACE + 4)) Drawing::at_place(look.word(PLACE), look.word(PLACE + 4));
}
// 0x979d00
void __thiscall trails_look(uint8_t *self, const Look last, const Look look) {
    g_repeats_zm++;
    enum : uint32_t { IS_NOWHERE = 0x18, IS_MORE = 0x19, NEARER = 0x1c, PICTURE = 0x20 };
    const bool goes_nowhere = look.has(IS_NOWHERE) && !last.has(IS_NOWHERE);
    if (!look.is_as(last) || look.it[IS_MORE] != last.it[IS_MORE] || look.word(PICTURE) != last.word(PICTURE) || goes_nowhere) {
        const Drawing::Material its(look);
        void *const way = field<void *>(self, 0x18) = of<void *>(0xcc1c60, its.it);
        Drawing::set(way, look.word(PICTURE), look.has(IS_MORE));
    }
    if (goes_nowhere) Drawing::nowhere();
    if (look.word(NEARER) != last.word(NEARER)) Drawing::nearer((int32_t)look.word(NEARER));
}
// 0x974e60
void __thiscall lights_look(uint8_t *self, const Look last, const Look look) {
    g_repeats_zm++;
    enum : uint32_t { IS_NOWHERE = 0x18, IS_THE_GAMES = 0x19, IS_MORE = 0x1a, NEARER = 0x1c, PICTURE = 0x20 };
    const bool goes_nowhere = look.has(IS_NOWHERE) && !last.has(IS_NOWHERE);
    if (!look.is_as(last) || look.it[IS_THE_GAMES] != last.it[IS_THE_GAMES] || look.it[IS_MORE] != last.it[IS_MORE] || look.word(PICTURE) != last.word(PICTURE) || goes_nowhere) {
        const Drawing::Material its(look);
        void *const way = field<void *>(self, 0x54) = of<void *>(0xcc1c60, its.it);
        if (look.has(IS_THE_GAMES)) Drawing::set(way, at<void *>(0x13d0e34), 0x10ff9ccu);
        else Drawing::set(way, look.word(PICTURE), look.has(IS_MORE));
    }
    if (goes_nowhere) Drawing::nowhere();
    if (look.word(NEARER) != last.word(NEARER)) Drawing::nearer((int32_t)look.word(NEARER));
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4c0850[] = {0x6a, 0xff, 0x68, 0x15, 0x2d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZM::RideNamed", 0x4c0850, first_0x4c0850, (&ride_named), &g_repeats_zm);
static const uint8_t first_0xb87790[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x3f, 0x8d, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZM::NamedByPart", 0xb87790, first_0xb87790, (&named_by_part), &g_repeats_zm);
static const uint8_t first_0xa89bf0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x4f, 0x4f, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZM::NamedByGame", 0xa89bf0, first_0xa89bf0, (&named_by_game), &g_repeats_zm);
static const uint8_t first_0x98da70[] = {0x6a, 0xff, 0x68, 0x94, 0xe0, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZM::NamedByItself", 0x98da70, first_0x98da70, (&named_by_itself), &g_repeats_zm);
static const uint8_t first_0x431450[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x8a, 0x45, 0x14, 0x84, 0xc0};
REWRITE("RepeatsZM::OneSeen", 0x431450, first_0x431450, (&one_seen), &g_repeats_zm);
static const uint8_t first_0x431fd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x8b, 0xd9, 0x8b, 0x4b};
REWRITE("RepeatsZM::LeafSeen", 0x431fd0, first_0x431fd0, (&leaf_seen), &g_repeats_zm);
static const uint8_t first_0xac0560[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x18, 0x55, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x3b};
REWRITE("RepeatsZM::PiecesPut", 0xac0560, first_0xac0560, (&pieces_put), &g_repeats_zm);
static const uint8_t first_0xabff60[] = {0x83, 0xec, 0x10, 0x8b, 0x44, 0x24, 0x1c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24};
REWRITE("RepeatsZM::PiecesGivenUp", 0xabff60, first_0xabff60, (&pieces_given_up), &g_repeats_zm);
static const uint8_t first_0xabd910[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x8b, 0x54, 0x24, 0x14, 0x53, 0x56, 0x8b};
REWRITE("RepeatsZM::PiecesCost", 0xabd910, first_0xabd910, (&pieces_cost), &g_repeats_zm);
static const uint8_t first_0x5c6c80[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x93, 0x50, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZM::LedPart", 0x5c6c80, first_0x5c6c80, (&led_part), &g_repeats_zm);
static const uint8_t first_0x56bd20[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xa8, 0xf2, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZM::PartChanged", 0x56bd20, first_0x56bd20, (&part_changed), &g_repeats_zm);
static const uint8_t first_0xa9b800[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf8, 0x64, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZM::MapLetGo", 0xa9b800, first_0xa9b800, (&map_let_go), &g_repeats_zm);
static const uint8_t first_0x9a7d90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb8, 0x0e, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZM::ChosenPart", 0x9a7d90, first_0x9a7d90, (&chosen_part), &g_repeats_zm);
static const uint8_t first_0x9d4c70[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa8, 0x4e, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZM::MadePart", 0x9d4c70, first_0x9d4c70, (&made_part), &g_repeats_zm);
static const uint8_t first_0xb7c9a0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa8, 0x7d, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZM::ShownAnew", 0xb7c9a0, first_0xb7c9a0, (&shown_anew), &g_repeats_zm);
static const uint8_t first_0xaea420[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x2c, 0x84, 0xc0, 0x74, 0x75, 0x8b};
REWRITE("RepeatsZM::DraggedFromMiddle", 0xaea420, first_0xaea420, (&dragged_from_middle), &g_repeats_zm);
static const uint8_t first_0xacf3a0[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x2c, 0x84, 0xc0, 0x74, 0x75, 0x8b};
REWRITE("RepeatsZM::DraggedSteeply", 0xacf3a0, first_0xacf3a0, (&dragged_steeply), &g_repeats_zm);
static const uint8_t first_0xaebf50[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x2c, 0x84, 0xc0, 0x74, 0x75, 0x8b};
REWRITE("RepeatsZM::DraggedDown", 0xaebf50, first_0xaebf50, (&dragged_down), &g_repeats_zm);
static const uint8_t first_0xad0710[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x44, 0x84, 0xc0, 0x74, 0x75, 0x8b};
REWRITE("RepeatsZM::DraggedSideways", 0xad0710, first_0xad0710, (&dragged_sideways), &g_repeats_zm);
static const uint8_t first_0x978e80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x8b, 0xc6, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZM::ShadowsLook", 0x978e80, first_0x978e80, (&shadows_look), &g_repeats_zm);
static const uint8_t first_0x977770[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x15, 0x60, 0x0e, 0x31, 0x01};
REWRITE("RepeatsZM::MarksLook", 0x977770, first_0x977770, (&marks_look), &g_repeats_zm);
static const uint8_t first_0x979d00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x38, 0xc7, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZM::TrailsLook", 0x979d00, first_0x979d00, (&trails_look), &g_repeats_zm);
static const uint8_t first_0x974e60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x28, 0xc1, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZM::LightsLook", 0x974e60, first_0x974e60, (&lights_look), &g_repeats_zm);
