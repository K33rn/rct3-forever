// Larger ones: vehicles and animals stopped, a grid made wider, a heap kept in order, pools, textures filled from a file, effects, shaders with their parts found, what is hidden behind what,
// expressions written out, particles that end, combinations looked for.
#include "exact_math.h"
#include "growing_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzt;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void many_ended(void *all, uint32_t size, uint32_t ender) {   // how many there are is kept before them
    uint32_t *const start = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *start, ender);
    freed(start);
}
void freed_at(void *self, uint32_t offset) {   // (and none from here on)
    if (!in(self, offset)) return;
    freed(in<void *>(self, offset));
    in(self, offset) = 0;
}
void freed_if(void *room) { if (room) freed(room); }
int32_t lesser(int32_t a, int32_t b) { return a < b ? a : b; }
Node *&first_of(void *self, uint32_t offset) { return in<Node *>(self, offset); }
bool is_one(const Node *node) { return node && node->next; }   // (the last of a list is only its end)
uint32_t *zeros(uint32_t many) {   // rooms for numbers, all 0
    uint32_t *const all = (uint32_t *)room_for_many(many * 4);
    for (uint32_t i = 0; i < many; i++) all[i] = 0;
    return all;
}

// ---- 0x4845c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sounds_follow(uint8_t *self, uint32_t, uint32_t what) {   // whatever it is with is heard from where it is
    g_repeats_zzzzzt++;
    enum : uint32_t { HOLDS = 0x14, HANDLE = 0x18, OBJECT = 0xc, SOUND = 0xc0, BODY = 0x50, WHERE = 0x14, FIRST = 1, LAST = 4 };
    struct Part { uint32_t id, sound, flags; };
    static const Part PARTS[] = {{0x12f4c64, 0xf0, 0xe4}, {0x13d01dc, 0x2c, 0x7c}};
    if (what == FIRST || what == LAST)
        for (const Part &part : PARTS) {
            void *const object = in<void *>(in<void *>(self, HANDLE), OBJECT);
            uint8_t *const its = object ? part_in(object, part.id) : nullptr;
            if (!its) continue;
            void *const sound = ask<void *>(its, part.sound);
            if (tell<uint8_t>(0x6bce00, the_park(), sound, 0u, 0u, 0u)) {
                alignas(16) uint32_t place[4];
                of(0x6c34e0, sound, ask(its + BODY, WHERE, place, 0u));
                in(its, part.flags) |= 1;
            } else of(0x6bdf10, the_park());
        }
    of(0x6b0990, in<void *>(self, SOUND));
    reference(self, HOLDS).let_go();
}

// ---- 0xc48fc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct NamedColours {
    struct Colour { uint8_t red, green, blue, unused; } *colours;
    Block *names;
    uint32_t many;
};
NamedColours *__thiscall colours_named(NamedColours *self, const char *const *names, const uint32_t *reds, const uint32_t *greens, const uint32_t *blues, uint32_t many) {
    g_repeats_zzzzzt++;
    self->names = nullptr;
    self->many = many;
    if (names) {
        uint32_t *const room = (uint32_t *)room_for_many(many * 4 + 4);
        if (room) {
            *room = many;
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, 4, many, 0x448170, 0x403de0);
        }
        self->names = room ? (Block *)(room + 1) : nullptr;
    }
    self->colours = (NamedColours::Colour *)room_for_many(many * 4);
    if (self->colours)
        for (int32_t i = 0; i < (int32_t)many; i++) self->colours[i] = {};
    for (uint32_t i = 0; i < many; i++) {
        if (self->names) {
            let_go(self->names[i]);
            self->names[i] = names[i] ? made_by(0xbcfb10, names[i]) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1);
        }
        self->colours[i] = {(uint8_t)reds[i], (uint8_t)greens[i], (uint8_t)blues[i], 0};
    }
    return self;
}

// ---- 0xbd4e20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall square_drawn(uint8_t *self, uint32_t left, uint32_t top, uint32_t right, uint32_t bottom, uint32_t u0, uint32_t v0, uint32_t u1, uint32_t v1, uint8_t is_coloured) {   // put with those that are drawn together
    g_repeats_zzzzzt++;
    enum : uint32_t { ROOM = 0x1f8, MANY = 0x200, CORNERS = 0x208, ALL = 0x100, DRAWN = 8, BEGUN = 0, SIZE = 0x10, OPENED = 8, COLOURS = 0x1ac, ONE = 0x3f800000, WHITE = 0xffffff };
    struct Corner { uint32_t x, y, z, colour, u, v; };
    struct Square { Corner corners[4]; };
    static_assert(sizeof(Square) == 0x60);
    if (!in(self, ROOM) || in<int32_t>(self, MANY) >= (int32_t)ALL) {
        ask(self, DRAWN);
        ask(self, BEGUN);
    }
    const uint32_t from = in(self, MANY) * sizeof(Square), told = in(self, MANY) * 4;   // (the room is told of four bytes for each, not of all that a square takes)
    uint32_t &corners = in(self, CORNERS);
    if (!corners) {
        void *const room = in<void *>(self, ROOM);
        corners = ask(room, OPENED, told, in(room, SIZE) - told, 0u);
        if (!corners) return;
        corners -= from;   // (as if it began at the first)
    }
    const uint32_t plain = is_coloured ? 0 : WHITE;
    const auto colour = [self, plain](uint32_t corner) { return in(self, COLOURS + corner * 8) | plain; };
    *(Square *)(uintptr_t)(corners + from) = {{{left, top, ONE, colour(0), u0, v0}, {right, top, ONE, colour(1), u1, v0}, {right, bottom, ONE, colour(2), u1, v1}, {left, bottom, ONE, colour(3), u0, v1}}};
    in(self, MANY)++;
}

// ---- 0xb529b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall sight_left(uint8_t *self) {   // the animal is looked at no longer; where it is becomes the view, when that can be
    g_repeats_zzzzzt++;
    enum : uint32_t { VIEW = 0x130, HOLDS = 0x134, HANDLE = 0x138, OBJECT = 0xc, SIGN = 0x14c, WHAT = 0x104, IS_SEEN = 0x264, DONE = 0xfc, HOW = 0x14 };
    void *const object = in<void *>(in<void *>(self, HANDLE), OBJECT);
    uint8_t *const animal = object ? part_in(object, ANIMAL) : nullptr;
    const auto view_ended = [self] {
        of(0xb4ac70, in<void *>(self, VIEW));
        in(self, VIEW) = 0;
    };
    if (void *const sign = in<void *>(self, SIGN)) {
        const uint32_t what = in(sign, WHAT);
        uint8_t *const park = the_park();
        if (!tell<uint8_t>(0x6bce00, park, what, (uint32_t)HOW, 0u, of(0xb44ef0, animal))) {
            of(0x6bdf10, the_park());
            return ask(self, DONE);
        }
        view_ended();
        of<uint8_t *>(0xb51a40, self)[IS_SEEN] = 1;
        reference(self, HOLDS).let_go();
        of(0x6c2090, in<void *>(self, SIGN));
        in(self, SIGN) = 0;
        return ask(self, DONE);
    }
    view_ended();
    reference(self, HOLDS).let_go();
    return ask(self, DONE);
}

// ---- 0x9fadc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall surfaces_ended(uint8_t *self) {
    g_repeats_zzzzzt++;
    struct Row { uint32_t unknown; void *its; uint32_t unknown8[7]; };
    struct Kept { uint8_t unknown[0x14]; void *where; uint32_t unknown18, size; int32_t which; };
    static_assert(sizeof(Row) == 0x24 && offsetof(Kept, which) == 0x20);
    enum : uint32_t { ROWS = 0x30, MORE_ROWS = 0x34, ROWS_MANY = 0x3c, KEPT = 0x84, KEPT_MANY = 0x8c, PLACES = 0x58, PLACE_SIZE = 0x48 };
    in(self, 0) = 0xf86c30, in(self, 4) = 0xf86c28;
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++)
        if (void *const its = in<Row *>(self, ROWS)[i].its) destroyed(its);
    for (int32_t i = 0; i < in<int32_t>(self, KEPT_MANY); i++)
        if (Kept *const its = in<Kept **>(self, KEPT)[i]) {
            if (its->which >= 0) tell(0x8501c0, its->where, its->which, its->size);
            destroyed(its);
        }
    freed_at(self, KEPT);
    freed_at(self, 0x78);
    freed_at(self, 0x6c);
    if (void *const places = in<void *>(self, PLACES)) {
        many_ended(places, PLACE_SIZE, 0x9f9d10);
        in(self, PLACES) = 0;
    }
    freed_at(self, 0x44);
    freed_if(in<void *>(self, ROWS));
    freed_if(in<void *>(self, MORE_ROWS));
    freed_at(self, 0x24);
    freed_if(in<void *>(self, 0x10));
    freed_if(in<void *>(self, 0x14));
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x53ecb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall film_list_ended(uint8_t *self) {
    g_repeats_zzzzzt++;
    struct Group { void *what; Node *first; };
    enum : uint32_t { NAME = 0x2c, GROUPS = 0x30, GROUPS_MANY = 0x34, LIST = 0x38, IS_OPEN = 0x50 };
    in(self, 0) = 0xf38cf0, in(self, 4) = 0xf38ce8;
    if (self[IS_OPEN]) of(0x53cd30, self);
    const auto list_ended = [](Node *const &first, uint32_t ender) {   // what is in it as well
        while (is_one(first)) {
            Node *const node = first;
            if (void *const its = node->value) {
                of(ender, its);
                destroyed(its);
            }
            unlink(node);
            destroyed(node);
        }
    };
    list_ended(first_of(self, LIST), 0x53b6a0);
    for (int32_t i = 0; i < in<int32_t>(self, GROUPS_MANY); i++) {
        const auto group = [self, i] { return in<Group **>(self, GROUPS)[i]; };
        if (void *const what = group()->what) {
            of(0x53cbd0, what);
            destroyed(what);
        }
        list_ended(group()->first, 0x53cc60);
        destroyed(group());
    }
    freed_at(self, GROUPS);
    let_go(in<Block>(self, NAME));
    of(0x478360, self + 0xc);
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x8e59c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct SquaresMark {   // one of the marks that a square may have
    uint32_t unknown[2];
    uint8_t is_put, unknown9[3];
    uint8_t which;
};
void __thiscall squares_marked(const SquaresMark *self, uint8_t *thing) {   // all those between a thing's two ends
    g_repeats_zzzzzt++;
    enum : uint32_t { ONE_END = 0xe8, OTHER_END = 0xf8, SQUARES = 0x54 };
    struct Square { uint8_t unknown[0x12]; uint8_t marks; uint8_t unknown13[5]; };
    struct Squares { uint32_t unknown; uint8_t wide, high; uint8_t unknown6[0x1e]; Square *all; };
    static_assert(sizeof(Square) == 0x18 && offsetof(Squares, all) == 0x24);
    uint8_t *const land = called<uint8_t *>(0x40a090);
    alignas(16) float one[4], other[4];
    one[3] = other[3] = FLT_MAX;
    if (!tell<uint8_t>(0x8d6e90, land, thing + ONE_END, one, 0u) || !tell<uint8_t>(0x8d6e90, land, thing + OTHER_END, other, 0u)) return;
    made_known(land);
    const Squares &squares = *in<const Squares *>(land, SQUARES);
    uint8_t left, top, right, bottom;
    tell(0x8bcc90, (void *)&squares, one[0], one[2], &left, &top);
    tell(0x8bcc90, (void *)&squares, other[0], other[2], &right, &bottom);
    const auto in_order = [](uint8_t &low, uint8_t &high) {
        if (low <= high) return;
        const uint8_t was = low;
        low = high, high = was;
    };
    in_order(left, right);
    in_order(top, bottom);
    if (right >= squares.wide || bottom >= squares.high) return;
    const uint8_t mark = (uint8_t)(1u << (self->which & 31));
    for (uint32_t z = top; z <= bottom; z++)
        for (uint32_t x = left; x <= right; x++) {
            uint8_t &marks = squares.all[z * squares.wide + x].marks;
            marks = self->is_put ? marks | mark : marks & ~mark;
        }
    tell(0x7036e0, called<void *>(0x7048e0), (uint32_t)left, (uint32_t)top, right + 1u, bottom + 1u);
}

// ---- 0xbf6bc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effect_ended(uint8_t *self) {
    g_repeats_zzzzzt++;
    struct User { uint32_t unknown[5]; uint8_t is_left, is_own; };
    enum : uint32_t { DESIGN = 4, USERS = 0x1c, LINK = 0x100, IS_LET_GO = 0xed, TEXTURES = 0x94, TEXTURES_MANY = 0x8c, POOLS = 0x98, ROOM = 0x18, OWN = 0x1c, OTHERS = 0x34 };
    struct Bound { uint32_t table, is_none, from, link; };
    static const Bound BOUND[] = {{0xc0, 0xd4, 0xc4, 0xc8}, {0xa4, 0xb8, 0xa8, 0xac}};
    in(self, 0) = 0xfa5908;
    in(in<void *>(self, DESIGN), USERS)--;
    unlink((Node *)(self + LINK));
    if (!self[IS_LET_GO]) of(0xbf4b20, self);
    void **const textures = in<void **>(self, TEXTURES);
    for (int32_t i = in<int32_t>(self, TEXTURES_MANY) - 1; i >= 0; i--) ask(textures[i], 0, 0u);
    freed(textures);
    for (void *pool = in<void *>(self, POOLS); pool;) {
        void *const next = in<void *>(pool, 0);
        of(0xbce060, pool);
        pool = next;
    }
    freed_if(in<void *>(self, ROOM));
    while (is_one(first_of(self, OWN))) {
        Node *const node = first_of(self, OWN);
        unlink(node);
        deleted(node->value);
    }
    for (Node *node = first_of(self, OTHERS), *next; is_one(node); node = next) {   // (those that are not its own are only told)
        next = is_one(node->next) ? node->next : nullptr;
        ((User *)node->value)->is_left = 1;
        User *const its = (User *)node->value;
        if (its->is_own) deleted(its);
    }
    for (const Bound &one : BOUND) {
        in(self, one.table) = 0xfa58e8;
        if (!self[one.is_none]) tell(0xbf5bf0, in<void *>(self, one.from), self + one.link);
    }
}

// ---- 0x837c30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall columns_made(uint8_t *self, int32_t across) {   // more or fewer in each row, what is in them kept
    g_repeats_zzzzzt++;
    struct Place { uint32_t unknown[3]; void *its; uint32_t size; };
    struct Rows { uint8_t unknown[0x10]; int32_t across, many; Place *all; } &rows = *(Rows *)self;
    Place *const old = rows.all;
    if (across > 0 && rows.many > 0) {
        rows.all = (Place *)room_for_many(rows.many * across * sizeof(Place));
        const int32_t kept = lesser(across, rows.across);
        for (int32_t row = 0; row < rows.many; row++) {
            const Place *const from = old + row * rows.across;
            Place *const to = rows.all + row * across;
            for (int32_t i = 0; i < across; i++) to[i] = i < kept ? from[i] : Place{{}, nullptr, 1};
            for (int32_t i = kept; i < rows.across; i++) freed_if(from[i].its);
        }
    } else rows.all = nullptr;   // (the original stops here if there were any)
    rows.across = across;
    freed_if(old);
}

// ---- 0x7f06f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sunk_in_order(uint8_t ***self, int32_t which, int32_t many, const int32_t *const *orders) {   // one of a heap goes down to where those below are no larger
    g_repeats_zzzzzt++;
    enum : uint32_t { WAYS = 0x10f0668, ORDERS = 12 };
    using Way = int32_t(__fastcall *)(uint8_t *, uint8_t *);
    const auto is_after = [orders](uint8_t *one, uint8_t *other) {   // by each way in turn, then by where they are
        for (uint32_t i = 0; i < ORDERS; i++)
            if (const int32_t order = ((const Way *)(uintptr_t)WAYS)[(*orders)[i]](one, other)) return order > 0;
        return (int32_t)(one - other) > 0;
    };
    uint8_t *const its = (*self)[which];
    for (int32_t below; (below = which * 2 + 1) < many; which = below) {
        if (below + 1 < many && !is_after((*self)[below], (*self)[below + 1])) below++;
        if (!is_after((*self)[below], its)) break;
        (*self)[which] = (*self)[below];
    }
    (*self)[which] = its;
}

// ---- 0xbfa640 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall texture_read(uint8_t *self, void *file) {   // each of its sizes, straight into the card's memory
    g_repeats_zzzzzt++;
    enum : uint32_t { MAKES = 0x10, HOW_MANY = 0x3c, OWNER = 0x30, TEXTURES = 0x470, WIDE = 8, HIGH = 0xc, LEVELS = 0x10, KIND = 0x18, TEXTURE = 0x2c, ON_CARD = 0x28, ROWS = 0x50, OPENED = 0x4c };
    enum : uint32_t { COLOURS = 2, PACKED = 0x12, PACKED_CLEAR = 0x13, PACKED_CLEARER = 0x14 };
    struct Level { uint32_t unknown[2]; uint32_t across; void *bits; };
    ask(self, MAKES);
    in(self, TEXTURE) = tell(0xc5c7f0, in<void *>(in<void *>(self, OWNER), TEXTURES), self + WIDE);
    uint32_t wide = in(self, WIDE), high = in(self, HIGH), each = 0;   // (no other kinds are known; the original would have any number here)
    switch (in(self, KIND)) {
    case COLOURS: each = 4; break;
    case PACKED: each = 8, wide >>= 2, high >>= 2; break;   // (squares of 4 by 4)
    case PACKED_CLEAR:
    case PACKED_CLEARER: each = 16, wide >>= 2, high >>= 2; break;
    }
    freed_if(in<void *>(self, ROWS));
    const int32_t many = ask<int32_t>(self, HOW_MANY);
    Level *const all = (Level *)room_for_many(many * sizeof(Level));
    if (all)
        for (int32_t i = 0; i < many; i++) all[i].unknown[0] = all[i].unknown[1] = 0;
    in<Level *>(self, ROWS) = all;
    for (uint32_t i = 0; i < ask(self, HOW_MANY); i++)
        if (com(in<void *>(in<void *>(self, TEXTURE), ON_CARD), OPENED, i, &in<Level *>(self, ROWS)[i].across, 0u, 0u)) in<Level *>(self, ROWS)[i].bits = nullptr;
    for (uint32_t i = 0; i < in(self, LEVELS); i++) {
        const auto halved = [i](uint32_t size) { return size >> (i & 31) > 1 ? size >> (i & 31) : 1; };
        const uint32_t across = halved(wide), down = halved(high);
        Level &level = in<Level *>(self, ROWS)[i];
        if (level.across != across * each) __builtin_debugtrap();
        tell(0xc31480, file, level.bits ? &level.bits : nullptr, down * across * each);
    }
}

// ---- 0x7cf180 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall remembered(uint8_t *self, void *object) {   // as the last one met; those that are gone are forgotten on the way
    g_repeats_zzzzzt++;
    enum : uint32_t { MET = 0x2ec, HEARS = 0x338, OBJECT = 0xc };
    Node *found = nullptr;
    for (Node *node = first_of(self, MET), *next; is_one(node); node = next) {
        next = node->next;
        uint32_t *const reference = (uint32_t *)node->value;
        void *const its = in<void *>((void *)(uintptr_t)reference[1], OBJECT);
        if (its == object && its) {
            unlink(node);
            found = node;
            break;
        }
        if (its) continue;
        unlink(node);
        if (reference) {
            reference_ended(reference);
            destroyed(reference);
        }
        destroyed(node);
    }
    if (!found && (found = (Node *)memory(sizeof(Node)))) found->value = made_new(0x14, 0x40f6e0, object);
    Node *const first = first_of(self, MET);
    found->prev = first->prev;
    first->prev->next = found;
    found->next = first;
    first->prev = found;
    const struct { uint32_t table; uint8_t *who; } event = {0xf6c618, self};
    tell(0x762860, self + HEARS, &event);
}

// ---- 0xbe2d30 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct ShaderToken {
    uint16_t what, at;
    bool is_changing() const { return (at & 0xc000) != 0; }   // (not in the values that are kept)
};
struct ShaderParts {   // those that stay as they are, then those that change
    uint16_t many, changing_many;
    ShaderToken *all, *changing;
    uint32_t unknown;
    void *corners, *points;
};
ShaderParts *__thiscall shader_parts_made(ShaderParts *self, uint8_t *shader, uint8_t *design) {
    g_repeats_zzzzzt++;
    enum : uint32_t { CORNERS = 0xbc, POINTS = 0xc0, STAGES = 0x98, VALUES = 0x20, STAGE_VALUES = 0x18, OWN_VALUES = 0x1d, OWN = 0xff00, TOKENS = 0xc, SIZE = 0x20c };
    self->unknown = 0;
    self->corners = self->points = nullptr;
    void *const corners = in<void *>(design, CORNERS), *const points = in<void *>(design, POINTS);
    if (corners) self->corners = made_new(0x20, 0xbe29e0, shader, corners);
    if (points) self->points = made_new(0x14, 0xbe27b0, shader, points);
    in(shader, SIZE) = 0;
    const auto put = [shader](const uint8_t *values, uint32_t many, uint32_t whose) {
        for (uint32_t i = 0; i < many; i++) tell(0xbdc800, shader, whose | i, tell(0xbe2250, shader, in((void *)values, VALUES + i * 4)));
    };
    if (!corners) {
        uint32_t stage = 0;
        for (const Node *node = in<const Node *>(design, STAGES); is_one(node); node = node->next) put((const uint8_t *)node->value, STAGE_VALUES, stage++ << 8);
    }
    put(design, OWN_VALUES, OWN);
    of(0xbe0a50, shader);
    const ShaderToken *const tokens = (const ShaderToken *)(shader + TOKENS);
    const uint32_t all = in(shader, SIZE) / sizeof(ShaderToken);
    uint32_t many = 0;
    while (many < all && !tokens[many].is_changing()) many++;
    self->many = (uint16_t)many;
    self->changing_many = (uint16_t)(all - many);
    const auto room = [](uint16_t some) { return some ? (ShaderToken *)room_for_many(some * sizeof(ShaderToken)) : nullptr; };
    self->all = room(self->many);
    self->changing = room(self->changing_many);
    for (uint32_t i = 0; i < self->many; i++) self->all[i] = tokens[i];
    for (uint32_t i = 0; i < self->changing_many; i++) self->changing[i] = tokens[many + i];
    return self;
}

// ---- 0xc40480 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall overlay_places_read(uint8_t *self, uint32_t what) {   // for each part of a file, the places in it to be set right; those that nobody has are set to none
    g_repeats_zzzzzt++;
    enum : uint32_t { NAME = 0x24, FILE = 0x28, MANY = 0x2c, IS_LATE = 0x65, LATE = 0x68, SIZES = 0x78, PLACES = 0x7c, STREAM = 8, IS_TOLD = 0x10f3058, SAYS = 0xfb11e0, IS_OTHER_WAY = 0x13d0df2, KINDS = 0x98 };
    struct Place { uint32_t at, unknown; };
    const auto file = [self] { return in<void *>(self, FILE); };
    const auto stream = [&] { return in<void *>(file(), STREAM); };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto places = [self]() -> Place **& { return in<Place **>(self, PLACES); };
    if (self[IS_LATE] && tell<uint8_t>(0xc3e840, self, -1)) {
        tell(0xc50b70, stream(), in(self, LATE));
        self[IS_LATE] = 0;
    }
    if (!file() && at<uint8_t>(IS_TOLD)) {
        Block &name = in<Block>(self, NAME);
        if (name->room <= name->length || name->bytes[name->length]) {
            tell(0xbd02b0, &name, name->length);
            name->bytes[name->length] = 0;
        }
        ((void(__cdecl *)(uint32_t, const char *))0xc34850)(SAYS, name->bytes);
    }
    const uint32_t kinds = in(called<void *>(0xc374c0), KINDS);
    uint32_t reader[8];
    tell(0xc30290, reader, file(), kinds, 0u);
    tell(0xc3ad70, self, reader, -1, tell(0xc51360, stream(), kinds));
    of(0xc569b0, file());
    in<uint32_t *>(self, SIZES)[0] = of(0xc3b860, self);
    tell(0xc3c850, self, what, -1);
    for (int32_t i = 0; i < many(); i++) in<uint32_t *>(self, SIZES)[i + 1] = 0;
    if (places()) {
        for (int32_t i = 0; i < many(); i++) freed_if(places()[i]);
        freed(places());
    }
    places() = nullptr;
    if (many()) places() = (Place **)room_for_many(many() * 4);
    const auto read = [&](void *to, uint32_t size) {
        void *const from = stream();
        tell(0xc53340, from, tell(0xc51360, from, to), size, 0u, 0u, 0u);
        of(0xc569b0, file());
    };
    for (int32_t i = 0; i < many(); i++) {
        uint32_t size;
        read(&size, 4);
        uint32_t &its = in<uint32_t *>(self, SIZES)[i + 1];
        its = at<uint8_t>(IS_OTHER_WAY) ? __builtin_bswap32(size) : size;
        if (its) {
            void *const room = room_for_many(its * sizeof(Place));
            places()[i] = (Place *)room;
            read(room, in<uint32_t *>(self, SIZES)[i + 1] * sizeof(Place));
        } else places()[i] = nullptr;
    }
    for (int32_t i = 0; i < many(); i++) {
        const uint32_t some = in<uint32_t *>(self, SIZES)[i + 1];
        for (uint32_t k = 0; k < some; k++)
            if (uint32_t *const its = tell<uint32_t *>(0xc3b130, self, places()[i][k].at)) *its = 0;
    }
    of(0xc3d1d0, self);
    of(0xc30c80, reader);
}

// ---- 0x872770 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall flock_left(uint8_t *self) {   // those that it follows are forgotten, its sounds ended
    g_repeats_zzzzzt++;
    enum : uint32_t { FOLLOWS = 0x70, FOLLOWS_MANY = 5, LIST_SIZE = 0x18, LEADER = 0xe8 };
    static const uint8_t SOUNDS[] = {0x10, 0x18, 0x20, 0x28, 0x30, 0x48, 0x38, 0x40, 0x60, 0x68};
    for (uint32_t i = 0; i < FOLLOWS_MANY; i++) {
        Node *const &first = first_of(self, FOLLOWS + i * LIST_SIZE);
        while (is_one(first)) {
            Node *const node = first;
            unlink(node);
            if (uint32_t *const reference = (uint32_t *)node->value) {
                reference_ended(reference);
                destroyed(reference);
            }
            destroyed(node);
        }
    }
    reference(self, LEADER).let_go();
    for (const uint32_t one : SOUNDS) of(0x6710b0, in<void *>(self, one));
    tell(0x87f320, called<void *>(0x8839b0), self - 4);
}

// ---- 0xc62ff0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall next_chosen(uint8_t *self, uint32_t is_forward, uint8_t *from) {   // whether there is another to go to: after (or before) the one now, then from the first again
    g_repeats_zzzzzt++;
    enum : uint32_t { KEEPER = 0x13e6d00, IS_ITSELF = 0xa0, CHOSEN = 0xf4, IS_CHOICE = 0x9c, ONLY_IN = 0x190, WHOSE = 0x10c, WINDOW = 0x18, NODE = 0x74, FIRST = 0xb0, LAST = 0xc0 };
    if (self != from && ask<uint8_t>(self, IS_ITSELF)) {
        ask(at<void *>(KEEPER), CHOSEN, self);
        return true;
    }
    uint8_t *const keeper = at<uint8_t *>(KEEPER);
    const auto is_chosen = [&](const Node *node, uint32_t way) {
        if (!ask<uint8_t>(node->value, IS_CHOICE, way, 0u)) return false;
        void *const only = in<void *>(keeper, ONLY_IN), *const whose = in<void *>(self, WHOSE);
        if (whose == only) return false;
        void *const window = in<void *>(only, WINDOW);
        return !window || !tell<uint8_t>(0xc5d6c0, window, whose);
    };
    const auto any_after = [&](const Node *node) {
        for (; is_one(node); node = node->next)
            if (is_chosen(node, is_forward)) return true;
        return false;
    };
    const auto any_before = [&](const Node *node) {
        for (; node && node->prev; node = node->prev)
            if (is_chosen(node, 0)) return true;
        return false;
    };
    if ((uint8_t)is_forward) return any_after(from ? in<const Node *>(from, NODE) : in<const Node *>(self, FIRST)) || any_after(in<const Node *>(self, FIRST));
    return any_before(from ? in<const Node *>(from, NODE + 4) : in<const Node *>(self, LAST)) || any_before(in<const Node *>(self, LAST));
}

// ---- 0xbe1a00 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall shader_sides(uint8_t *self) {   // which sides are drawn; what is not needed for that is taken out, what tells of depth put in
    g_repeats_zzzzzt++;
    enum : uint32_t { TOKENS = 0xc, SIZE = 0x20c, VALUES = 0x24, PLACE = 0x3fff, FRONTS = 3, BACKS, DEPTH, UNKNOWN, WRITES, A_NUMBER = 0x22 };
    enum Sides : uint32_t { NONE = 0, ONLY_FRONTS = 2, ONLY_BACKS = 4 };
    const auto value = [self](uint32_t what) -> const uint32_t * {   // (none when it changes)
        const ShaderToken *const tokens = (const ShaderToken *)(self + TOKENS);
        for (uint32_t i = 0; i * sizeof(ShaderToken) < in(self, SIZE); i++)
            if (tokens[i].what == what) return tokens[i].is_changing() ? nullptr : (const uint32_t *)(in<const uint8_t *>(in<void *>(self, 0), VALUES) + (tokens[i].at & PLACE));
        return nullptr;
    };
    const uint32_t *const fronts = value(FRONTS), *const backs = value(BACKS);
    const bool no_fronts = fronts && !*fronts, no_backs = backs && !*backs;
    if (fronts && *fronts && backs && *backs) {
        in(self, SIZE) = 0;
        return NONE;
    }
    Sides sides = NONE;   // (the original has any number here when neither is drawn)
    if (!no_fronts) {
        tell(0xbdc770, self, (uint32_t)BACKS);
        sides = ONLY_FRONTS;
    } else if (!no_backs) {
        tell(0xbdc770, self, (uint32_t)FRONTS);
        sides = ONLY_BACKS;
    }
    static const uint32_t OTHERS[] = {WRITES, DEPTH};
    for (const uint32_t what : OTHERS) {
        const uint32_t *const its = value(what);
        if (!its || *its) continue;
        tell(0xbdc770, self, what);
        const uint32_t one = 1;
        tell(0xbdc800, self, what, tell(0xbe03a0, in<void *>(self, 0), (uint32_t)A_NUMBER, &one));
    }
    return sides;
}

// ---- 0x8514d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pools {   // of corners, in blocks for each power of two
    struct Kind { int32_t each; uint8_t **blocks; int32_t blocks_many; uint8_t **unused; int32_t unused_many; } *kinds;
    int32_t many;
};
uint8_t *__thiscall corners_taken(Pools *self, int32_t power) {
    g_repeats_zzzzzt++;
    enum : uint32_t { CORNER_SIZE = 0x50, BLOCK_SIZE = 0x1000 };
    const uint32_t size = 1u << (power & 31);
    const int32_t before = self->many;
    if (power >= before) {
        tell(0x84ec40, self, power + 1);
        const uint32_t each = BLOCK_SIZE / (size * CORNER_SIZE);
        for (int32_t i = before; i <= power; i++) self->kinds[i] = {(int32_t)each < 1 ? 1 : (int32_t)each, nullptr, 0, nullptr, 0};
    }
    Pools::Kind &kind = self->kinds[power];
    if (kind.unused_many <= 0) {   // one more block
        uint8_t **const old = kind.blocks;
        const int32_t many = kind.blocks_many + 1;
        kind.blocks = (uint8_t **)room_for_many(many * 4);
        for (int32_t i = 0; i < kind.blocks_many; i++) kind.blocks[i] = old[i];
        freed(old);
        freed(kind.unused);
        kind.unused = (uint8_t **)room_for_many(kind.each * many * 4);
        const int32_t corners = kind.each * (int32_t)size;
        uint8_t *const block = (uint8_t *)room_for_many(corners * CORNER_SIZE);
        if (block)
            for (int32_t i = 0; i < corners; i++) in<float>(block, i * CORNER_SIZE + 0xc) = in<float>(block, i * CORNER_SIZE + 0x1c) = FLT_MAX;
        kind.blocks[many - 1] = block;
        for (int32_t i = kind.each - 1; i >= 0; i--) kind.unused[kind.unused_many++] = kind.blocks[many - 1] + i * size * CORNER_SIZE;
        kind.blocks_many = many;
    }
    return kind.unused[--kind.unused_many];
}

// ---- 0x621100 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall queue_written(uint8_t *self, uint8_t *of_what, uint8_t *file) {   // with a sum of all that is in it
    g_repeats_zzzzzt++;
    enum : uint32_t { SIZE = 8, QUEUE_AT = 0x28, SUM = 0x10, KEY = 0x14 };
    struct Queue { uint32_t *all; int32_t first, room, many; };
    const auto written = [file](const void *what) {
        tell(0xbe4060, file, what, 4u);
        for (uint32_t i = 0; i < 4; i++) {   // (each byte is a part of the sum, by a key that it changes)
            uint16_t &key = in<uint16_t>(file, KEY);
            const uint8_t hidden = ((const uint8_t *)what)[i] ^ key >> 8;
            in(file, SUM) += hidden;
            key = (uint16_t)(0x58bf - (hidden + key) * 0x3193);
        }
    };
    const Queue &queue = *(const Queue *)(of_what + in(self, QUEUE_AT));
    const uint32_t size = ask(self, SIZE, of_what) - 4, version = ~0u;
    written(&size);
    written(&version);
    written(&queue.room);
    written(&queue.many);
    for (int32_t i = 0; i < queue.many; i++)
        if (const uint32_t *const its = &queue.all[(queue.first + i) % queue.room]) written(its);
}

// ---- 0xce80a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Emitted {   // one of a thing's particles, and the group that it is in
    uint32_t unknown[2];
    int32_t group, at;
};
struct Emitter {
    uint8_t unknown[0x58];
    void *hears;
    uint32_t unknown5c;
    Emitted *all;
    uint32_t unknown64[3];
};
struct Particles {   // a group of them, the largest first
    struct One { int32_t emitter, which; uint32_t unknown; int32_t size; };
    int32_t level;
    uint32_t unknown[2];
    int32_t size, smallest;
    One *all;
    uint32_t unknown18;
    int32_t many;
};
void __thiscall particle_ended(uint8_t *self, uint32_t emitter, uint32_t which) {   // its place filled from the last groups, those left empty taken away
    g_repeats_zzzzzt++;
    enum : uint32_t { GROUPS = 0x20, GROUPS_MANY = 0x28, ALL = 0x2c, LEVEL = 0x30, IS_CHANGED = 0x34, EMITTERS = 8, SIZES = 0x10f4688 };
    const auto its = [](uint32_t number) -> Emitter & { return in<Emitter *>(called<void *>(0xce7cc0), EMITTERS)[number]; };
    const auto groups = [self] { return in<Particles **>(self, GROUPS); };
    const auto many = [self] { return in<int32_t>(self, GROUPS_MANY); };
    const auto last_gone = [&] {
        tell(0xce7450, self, many() - 1);
        in<int32_t>(self, LEVEL) = many() > 0 ? groups()[many() - 1]->level : -1;
    };
    const auto ended = [self] {
        in(self, ALL)--;
        self[IS_CHANGED] = 1;
    };
    static_assert(sizeof(Emitter) == 0x70 && offsetof(Emitter, all) == 0x60 && offsetof(Particles, many) == 0x1c);
    const Emitted gone = its(emitter).all[which];
    tell(0xce7d30, groups()[gone.group], gone.at);
    bool is_smaller = false;   // the last group has fewer now
    if (gone.group == many() - 1) {
        if (groups()[many() - 1]->many <= 0) {
            last_gone();
            ended();
            return;
        }
        is_smaller = true;
    }
    while (gone.group + 1 < many()) {   // (as many as go into its group)
        Particles &last = *groups()[many() - 1];
        const Particles::One moved = last.all[last.many - 1];
        if (moved.size > groups()[gone.group]->smallest) break;
        Emitter &from = its(moved.emitter);
        Emitted &to = from.all[moved.which];
        tell(0xce7d30, &last, last.many - 1);
        const int32_t place = tell<int32_t>(0xce7370, groups()[gone.group], moved.emitter, moved.which, moved.size);
        to.group = gone.group, to.at = place;
        if (from.hears) ask(from.hears, 0, moved.emitter, gone.group);
        is_smaller = last.many > 0;
        if (!is_smaller) last_gone();
    }
    if (is_smaller) {
        Particles *const last = groups()[many() - 1];
        int32_t level = last->level;
        while (level > 0 && ((const int32_t *)(uintptr_t)SIZES)[level - 1] >= last->size) level--;
        in<int32_t>(self, LEVEL) = level;
        tell(0xce6820, last, level);
    }
    ended();
}

// ---- 0xafd160 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct CardThing {   // (gone with the last that holds it)
    uint32_t table;
    int16_t holders;
};
void __thiscall glow_drawn(uint8_t *self, uint32_t a, uint32_t b) {
    g_repeats_zzzzzt++;
    enum : uint32_t { CARD = 0x13d0db8, TURN = 0x13d0e34, OWN_LOOK = 0x1094, LOOK = 0x1311438, SET = 0xa4, LOOKS = 0xac, DRAWS = 0x44, PUT = 0x3c, CORNER_SIZE = 0x24, FAN = 3, ONE = 0x3f800000 };
    struct Setting { uint32_t what, how; };
    static const Setting FIRST[] = {{0xb, 1}, {0xf, 8}, {0xd, 1}, {0xc, 1}, {0x10, 1}, {0x11, 1}, {0x12, 1}, {0xe, 3}}, SECOND[] = {{0xb, 1}, {0x10, 1}, {0xf, 6}, {0xe, 1}};
    void *const card = at<void *>(CARD);
    CardThing *points = nullptr, *corners = nullptr;
    tell(0xaf8fb0, self, &points, &corners, a, b);
    of(0x9fcaf0, called<void *>(0x425920));
    CardThing *const shape = ((CardThing * (__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(FAN, points, corners, CORNER_SIZE, 0, 0, 0, 0, 0, 0);
    ask(at<void *>(CARD), LOOKS, in(self, OWN_LOOK), at(TURN));
    for (const Setting &one : FIRST) ask(card, SET, one.what, one.how);
    ask(card, DRAWS, shape);
    ask(card, LOOKS, at(LOOK), at(TURN));
    for (const Setting &one : SECOND) ask(card, SET, one.what, one.how);
    ask(card, DRAWS, shape);
    ask(card, SET, 0xbu, 0u);
    if (!--shape->holders) ask(shape, 4);
    if (!--corners->holders) ask(corners, 0, 1u);
    if (!--points->holders) ask(points, 0, 1u);
    ask(card, PUT, 0u, 0u, 4u, 0u, (uint32_t)ONE, 0u);
}

// ---- 0x58f560 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Rings {   // which of the rows have what, one after another or round and round
    struct Row { int32_t next; uint32_t many, unknown; const uint32_t *has; uint32_t unknown10; } *rows;
    int32_t many;
    uint32_t unknown;
    uint8_t *view;
};
enum Nearest : uint32_t { AHEAD = 0, BEHIND, NEITHER, IT_HAS };
uint32_t __thiscall nearest_with(Rings *self, int32_t which, uint32_t what) {
    g_repeats_zzzzzt++;
    enum : uint32_t { LIST = 0xc, IS_ROUND = 8 };
    uint8_t *const view = self->view;
    of(0x58ea70, view);
    const bool is_round = ask<uint8_t>(in<void *>(view, LIST), IS_ROUND);
    const Rings::Row *const rows = self->rows;
    const auto has = [rows, what](int32_t row) { return what < rows[row].many && rows[row].has[what / 32] >> what % 32 & 1; };
    if (has(which)) return rows[which].next != -1 ? IT_HAS : NEITHER;
    int32_t ahead = which, behind = which;   // (none yet)
    for (int32_t i = 0; i < which; i++)
        if (has(i)) {
            behind = i;
            if (is_round && ahead == which) ahead = self->many + i;
        }
    for (int32_t i = self->many - 1; i > which; i--)
        if (has(i)) {
            ahead = i;
            if (is_round && behind == which) behind = i - self->many;
        }
    if (is_round && (ahead == which || behind == which)) return NEITHER;
    if (ahead == which) return behind == which ? NEITHER : BEHIND;
    if (behind == which) return AHEAD;
    return which - behind < ahead - which ? BEHIND : AHEAD;
}

// ---- 0xc464d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Settings {   // what is set for each of the names
    const Block *names;
    const uint8_t *kinds;
    uint32_t many;
};
void __thiscall settings_written(const Settings *self, GrowingBytes &to) {   // a line for each that has a kind: that, then its name
    g_repeats_zzzzzt++;
    enum : uint32_t { KINDS = 0x10f31e0 };
    for (uint32_t i = 0; i < self->many; i++) {
        const uint8_t kind = self->kinds[i];
        if (!kind) continue;
        add_c_text(to, ((const char *const *)(uintptr_t)KINDS)[kind]);
        add_c_text(to, " ");
        const Block &name = self->names[i];
        const uint32_t length = name->length;
        ((void(__thiscall *)(void *, uint32_t))0xbd02b0)(&to, to.block->length + length + 1);
        const char *const from = name->bytes;
        char *const end = to.block->bytes + to.block->length;
        uint32_t k = 0;
        for (; k < length && from[k]; k++) end[k] = from[k];
        end[k] = 0;
        to.block->length += length;
        add_c_text(to, ";\n");
    }
}

// ---- 0xcedd90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sorted_out(uint8_t *self) {   // those drawn, of two kinds; the kinds whose time has come are drawn and taken out
    g_repeats_zzzzzt++;
    struct Drawn { uint8_t unknown[0xc]; };
    enum : uint32_t { KIND = 8, EACH = 0x20, IS_KEPT = 0x24, MANY = 0x28, ALL = 0x30, FIRST_MANY = 0x34, SECOND_MANY = 0x38, PLACES = 0x3c, FIRST_TIME = 0x4c, SECOND_TIME = 0x58 };
    struct Emitters { uint8_t unknown[0x50]; uint8_t is_second; uint8_t unknown51[0x13]; uint8_t *counts; uint32_t unknown68[2]; };
    static_assert(sizeof(Emitters) == 0x70);
    const auto many = [self]() -> int32_t & { return in<int32_t>(self, MANY); };
    const auto all = [self] { return in<uint32_t *>(self, ALL); };
    const auto its = [](uint32_t number) -> Emitters & { return (*called<Emitters **>(0xcec500))[number]; };
    if (!self[IS_KEPT] && many() > 0) {
        int32_t first = 0, second = 0;
        for (int32_t i = 0; i < many(); i++) (its(all()[i]).is_second ? second : first)++;
        const bool is_first = in<int32_t>(self, FIRST_TIME) > 0 && first > 0, is_second = in<int32_t>(self, SECOND_TIME) > 0 && second > 0;
        if (is_first || is_second)
            for (int32_t i = 0; i < many(); i++) {
                const uint32_t which = all()[i];
                const bool is_other = its(which).is_second;
                if (is_other ? is_second : is_first) tell(is_other ? 0xced190 : 0xcecee0, self, all()[i]);
            }
        if (is_first && is_second) many() = 0, in(self, FIRST_MANY) = in(self, SECOND_MANY) = 0;
        else if (is_first || is_second)
            for (int32_t i = 0; i < many(); i++) {
                const Emitters &gone = its(all()[i]);
                if (!(gone.is_second ? is_second : is_first)) continue;
                for (int32_t k = i; k < many() - 1; k++) {
                    all()[k] = all()[k + 1];
                    in(its(all()[k]).counts, in(self, KIND) * sizeof(Drawn) + 8)--;
                }
                many()--;
                in(self, gone.is_second ? SECOND_MANY : FIRST_MANY)--;
                i--;
            }
    }
    const int32_t places = in<int32_t>(self, FIRST_TIME) / in<int32_t>(self, EACH) + 1;
    if (places < in<int32_t>(self, PLACES)) tell(0xcebc50, self, places);
}

// ---- 0x721d80 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall go_together(void *self, uint8_t *one, uint8_t *other, uint32_t is_turned) {   // by the kinds that the two are
    g_repeats_zzzzzt++;
    enum : uint32_t { KIND = 0x8b, PLAIN = 0, SMALL, LARGE, SMALL_PART = 0x130638c, LARGE_PART = 0x13063a0 };
    const uint32_t other_way = (uint8_t)is_turned ^ 1;
    const auto small = [&](uint8_t *its) { return of(0x71a8d0, its); };
    const auto large = [&](uint8_t *its) { return of(0x71a900, its); };
    const auto asked = [self](uint32_t which, auto... a) { return tell<uint8_t>(which, self, a...) != 0; };
    const uint8_t kind = other[KIND];
    switch (one[KIND]) {
    case LARGE: {
        uint8_t *const its = part_in(one, LARGE_PART);
        switch (kind) {
        case PLAIN: return asked(0x721020, other, its, other_way, 0u);
        case SMALL: return asked(0x721100, small(other), its, other_way, 0u);
        case LARGE: return asked(0x7214a0, its, large(other), is_turned, 0u);
        }
        break;
    }
    case SMALL: {
        uint8_t *const its = part_in(one, SMALL_PART);
        switch (kind) {
        case PLAIN: return asked(0x720f70, other, its, other_way);
        case SMALL: return asked(0x71e6c0, its, small(other), is_turned);
        case LARGE: return asked(0x721100, its, large(other), is_turned, 0u);
        }
        break;
    }
    case PLAIN:
        switch (kind) {
        case PLAIN: return asked(0x71cfa0, one, other, is_turned);
        case SMALL: return asked(0x720f70, one, small(other), is_turned);
        case LARGE: return asked(0x721020, one, large(other), is_turned, 0u);
        }
        break;
    }
    return false;
}

// ---- 0xdfd630 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Id { uint32_t words[4]; };
struct Category {   // of filters, with what each takes
    struct Type { const Id *major, *minor; };
    struct Filter { uint32_t a, b, c, d, e; const Id *kind; uint32_t f, many; const Type *types; };
    const Id *id;
    uint32_t name, merit;
    uint32_t many;
    const Filter *filters;
};
int32_t __stdcall category_known(const Category *category, void *to, uint32_t is_wanted) {   // taken out, then put in again when it is wanted
    g_repeats_zzzzzt++;
    enum : uint32_t { TAKE_OUT = 0x1c, PUT = 0xc, PUT_FILTER = 0x14, PUT_TYPE = 0x18 };
    enum : int32_t { NOTHING_TO_DO = 1, NOT_FOUND = (int32_t)0x80070002 };
    if (!category) return NOTHING_TO_DO;
    int32_t how = com<int32_t>(to, TAKE_OUT, *category->id);
    if (is_wanted) {
        how = com<int32_t>(to, PUT, *category->id, category->name, category->merit);
        for (uint32_t i = 0; how >= 0 && i < category->many; i++) {
            const Category::Filter &its = category->filters[i];
            how = com<int32_t>(to, PUT_FILTER, *category->id, its.a, its.b, its.c, its.d, its.e, *its.kind, its.f);
            for (uint32_t k = 0; how >= 0 && k < its.many; k++) how = com<int32_t>(to, PUT_TYPE, *category->id, its.a, *its.types[k].major, *its.types[k].minor);
        }
    }
    return how == NOT_FOUND ? 0 : how;
}

// ---- 0x966ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall matches_begun(uint8_t *self) {   // of 17 with each other, in 9 classes
    g_repeats_zzzzzt++;
    struct Ends { Node before, after; };   // (of a list with nothing in it)
    static_assert(sizeof(Ends) == 0x18);
    enum : uint32_t { MANY = 4, ONES = 8, PAIRS = 0xc, OTHERS = 0x10, SUMS = 0x14, CLASSES = 0x38, CLASS_ONES = 0x3c, FIRST_LISTS = 0x40, SECOND_LISTS = 0x44, CLASS_ORDER = 0x48, ALL = 17, ALL_CLASSES = 9 };
    in(self, 0) = 0xf7e598;
    memset(self + SUMS, 0, 9 * 4);
    of(0x9659e0, self + 0x4c);
    memset(self + 0x74, 0, 3 * 4);
    in(self, MANY) = ALL;
    in<uint32_t *>(self, ONES) = zeros(ALL);
    in<uint32_t *>(self, PAIRS) = zeros(ALL * ALL);
    in<uint32_t *>(self, OTHERS) = zeros(ALL);
    in(self, CLASSES) = ALL_CLASSES;
    uint32_t *const ones = in<uint32_t *>(self, CLASS_ONES) = (uint32_t *)room_for_many(ALL_CLASSES * 4);
    static const uint32_t LISTS[] = {FIRST_LISTS, SECOND_LISTS};
    for (const uint32_t lists : LISTS) {
        Ends *const all = (Ends *)room_for_many(ALL_CLASSES * sizeof(Ends));
        if (all)
            for (uint32_t i = 0; i < ALL_CLASSES; i++) all[i] = {{&all[i].after, nullptr, nullptr}, {nullptr, &all[i].before, nullptr}};
        in<Ends *>(self, lists) = all;
    }
    uint32_t *const order = in<uint32_t *>(self, CLASS_ORDER) = (uint32_t *)room_for_many(ALL_CLASSES * 4);
    for (uint32_t i = 0; i < ALL_CLASSES; i++) ones[i] = 0, order[i] = i;
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4845c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x8b, 0x45, 0x0c, 0x48, 0x53};
REWRITE("RepeatsZZZZZT::SoundsFollow", 0x4845c0, first_0x4845c0, (&sounds_follow), &g_repeats_zzzzzt);
static const uint8_t first_0xc48fc0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x06, 0x19, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::ColoursNamed", 0xc48fc0, first_0xc48fc0, (&colours_named), &g_repeats_zzzzzt);
static const uint8_t first_0xbd4e20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZT::SquareDrawn", 0xbd4e20, first_0xbd4e20, (&square_drawn), &g_repeats_zzzzzt);
static const uint8_t first_0xb529b0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x38, 0x01, 0x00, 0x00, 0x8b, 0x70};
REWRITE("RepeatsZZZZZT::SightLeft", 0xb529b0, first_0xb529b0, (&sight_left), &g_repeats_zzzzzt);
static const uint8_t first_0x9fadc0[] = {0x6a, 0xff, 0x68, 0xfa, 0x80, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::SurfacesEnded", 0x9fadc0, first_0x9fadc0, (&surfaces_ended), &g_repeats_zzzzzt);
static const uint8_t first_0x53ecb0[] = {0x6a, 0xff, 0x68, 0xf0, 0xc0, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::FilmListEnded", 0x53ecb0, first_0x53ecb0, (&film_list_ended), &g_repeats_zzzzzt);
static const uint8_t first_0x8e59c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZT::SquaresMarked", 0x8e59c0, first_0x8e59c0, (&squares_marked), &g_repeats_zzzzzt);
static const uint8_t first_0xbf6bc0[] = {0x6a, 0xff, 0x68, 0xec, 0xe6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::EffectEnded", 0xbf6bc0, first_0xbf6bc0, (&effect_ended), &g_repeats_zzzzzt);
static const uint8_t first_0x837c30[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x28, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZT::ColumnsMade", 0x837c30, first_0x837c30, (&columns_made), &g_repeats_zzzzzt);
static const uint8_t first_0x7f06f0[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x8b, 0x11, 0x8b, 0x14, 0x82, 0x53, 0x55};
REWRITE("RepeatsZZZZZT::SunkInOrder", 0x7f06f0, first_0x7f06f0, (&sunk_in_order), &g_repeats_zzzzzt);
static const uint8_t first_0xbfa640[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x57, 0xff, 0x50, 0x10};
REWRITE("RepeatsZZZZZT::TextureRead", 0xbfa640, first_0xbfa640, (&texture_read), &g_repeats_zzzzzt);
static const uint8_t first_0x7cf180[] = {0x6a, 0xff, 0x68, 0x26, 0x83, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::Remembered", 0x7cf180, first_0x7cf180, (&remembered), &g_repeats_zzzzzt);
static const uint8_t first_0xbe2d30[] = {0x6a, 0xff, 0x68, 0x86, 0xdf, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::ShaderPartsMade", 0xbe2d30, first_0xbe2d30, (&shader_parts_made), &g_repeats_zzzzzt);
static const uint8_t first_0xc40480[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc8, 0x15, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::OverlayPlacesRead", 0xc40480, first_0xc40480, (&overlay_places_read), &g_repeats_zzzzzt);
static const uint8_t first_0x872770[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8d, 0x45, 0x70, 0x56, 0x89, 0x44, 0x24};
REWRITE("RepeatsZZZZZT::FlockLeft", 0x872770, first_0x872770, (&flock_left), &g_repeats_zzzzzt);
static const uint8_t first_0xc62ff0[] = {0x56, 0x8b, 0x74, 0x24, 0x0c, 0x57, 0x8b, 0xf9, 0x3b, 0xfe, 0x74, 0x22, 0x8b, 0x07};
REWRITE("RepeatsZZZZZT::NextChosen", 0xc62ff0, first_0xc62ff0, (&next_chosen), &g_repeats_zzzzzt);
static const uint8_t first_0xbe1a00[] = {0x83, 0xec, 0x0c, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x96, 0x0c, 0x02, 0x00, 0x00, 0x8d};
REWRITE("RepeatsZZZZZT::ShaderSides", 0xbe1a00, first_0xbe1a00, (&shader_sides), &g_repeats_zzzzzt);
static const uint8_t first_0x8514d0[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x55, 0x56, 0x8b, 0xf1, 0xbd, 0x01};
REWRITE("RepeatsZZZZZT::CornersTaken", 0x8514d0, first_0x8514d0, (&corners_taken), &g_repeats_zzzzzt);
static const uint8_t first_0x621100[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x8b, 0x11, 0x53, 0x55, 0x8b, 0x69, 0x28};
REWRITE("RepeatsZZZZZT::QueueWritten", 0x621100, first_0x621100, (&queue_written), &g_repeats_zzzzzt);
static const uint8_t first_0xce80a0[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xd9, 0xe8, 0x14, 0xfc, 0xff, 0xff, 0x8b, 0x4c};
REWRITE("RepeatsZZZZZT::ParticleEnded", 0xce80a0, first_0xce80a0, (&particle_ended), &g_repeats_zzzzzt);
static const uint8_t first_0xafd160[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x10, 0x53, 0x55, 0x56, 0x8b, 0x35, 0xb8, 0x0d};
REWRITE("RepeatsZZZZZT::GlowDrawn", 0xafd160, first_0xafd160, (&glow_drawn), &g_repeats_zzzzzt);
static const uint8_t first_0x58f560[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x77, 0x0c, 0x8b, 0xce};
REWRITE("RepeatsZZZZZT::NearestWith", 0x58f560, first_0x58f560, (&nearest_with), &g_repeats_zzzzzt);
static const uint8_t first_0xc464d0[] = {0x83, 0xec, 0x08, 0x8b, 0x41, 0x08, 0x33, 0xd2, 0x85, 0xc0, 0x89, 0x4c, 0x24, 0x04};
REWRITE("RepeatsZZZZZT::SettingsWritten", 0xc464d0, first_0xc464d0, (&settings_written), &g_repeats_zzzzzt);
static const uint8_t first_0xcedd90[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x24, 0x84, 0xc0, 0x0f, 0x85, 0x9f};
REWRITE("RepeatsZZZZZT::SortedOut", 0xcedd90, first_0xcedd90, (&sorted_out), &g_repeats_zzzzzt);
static const uint8_t first_0x721d80[] = {0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x10, 0x0f, 0xb6, 0x86, 0x8b, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZZT::GoTogether", 0x721d80, first_0x721d80, (&go_together), &g_repeats_zzzzzt);
static const uint8_t first_0xdfd630[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x33, 0xf6, 0x3b, 0xfe, 0x75};
REWRITE("RepeatsZZZZZT::CategoryKnown", 0xdfd630, first_0xdfd630, (&category_known), &g_repeats_zzzzzt);
static const uint8_t first_0x966ec0[] = {0x6a, 0xff, 0x68, 0xeb, 0xb5, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZT::MatchesBegun", 0x966ec0, first_0x966ec0, (&matches_begun), &g_repeats_zzzzzt);
