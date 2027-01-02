// Pieces of a file by their names, shadows kept in order, pictures read and drawn, what is under the pointer, a land made of a picture.
#include "built_squares.h"
#include "near_squares.h"
#include "over_the_park.h"
#include "shadow_pieces.h"
#include "sorted_pieces.h"
#include "squares_shown.h"

namespace {
volatile long g_repeats_zzzzzzzzzw;

// ---- 0xc430f0 ----
// A file in pieces: each has the numbers it is good for (from one until another), how long it is, and a name.
struct Counted {
    uint32_t table;
    int32_t holders;
    void let_go() {
        if (!--holders) ask(this, 0, 1u);
    }
};
Counted *nothing_known() {   // (what there is when nothing was found)
    Counted *its = nullptr;
    of(0xc429e0, &its);
    return its;
}
struct InPieces {
    void *file;
    uint8_t is_turned;   // (numbers with their highest byte first)
    struct Piece { int32_t from, until, bytes, end; };

    bool begins() {   // (the function takes the file in a register of its own)
        uint32_t its = 0xc41460;
        __asm__ volatile("pushl %2\n\tcall *%0" : "+a"(its) : "S"(file), "D"(&is_turned) : "ecx", "edx", "memory", "cc");
        return (uint8_t)its != 0;
    }
    int32_t size() const { return of<int32_t>(0xbe4030, file); }
    int32_t here() const { return of<int32_t>(0xbe40b0, file); }
    void go_to(int32_t place) const { tell(0xbe4090, file, place); }
    void read(void *to, int32_t bytes) const { tell(0xbe5020, file, to, bytes); }
    template <uint32_t BYTES> uint32_t number() const {
        uint8_t its[4];
        read(its, BYTES);
        uint32_t all = 0;
        for (uint32_t i = 0; i < BYTES; i++) all = all << 8 | its[is_turned ? i : BYTES - 1 - i];
        return all;
    }
    Piece piece() const {
        Piece its;
        its.from = number<4>(), its.until = number<4>();
        its.bytes = number<4>();
        its.end = here() + its.bytes;
        return its;
    }
    char *name() const {
        const int32_t length = (int16_t)number<2>();
        char *const its = (char *)room_for_many(length + 1);
        read(its, length);
        its[length] = 0;
        return its;
    }
    bool is_more() const {
        const int32_t all = size();
        return here() < all;
    }
};
bool is_same(const char *one, const char *other) {
    for (; *one == *other; one++, other++)
        if (!*one) return true;
    return false;
}
enum : uint32_t { ITS_NAME = 0x10 };
uint8_t __fastcall pieces_told(void *about, void *file, int32_t from, int32_t until, void *asks) {   // (of all with the name that are good for no more than that)
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { TOLD = 8 };
    InPieces all = {file};
    const int32_t start = all.here();
    if (!all.begins()) return 0;
    Counted *const nothing = nothing_known();
    while (all.is_more()) {
        const InPieces::Piece piece = all.piece();
        if (from <= piece.from && until >= piece.until) {
            char *const name = all.name();
            if (is_same(letters_of(in<Block>(asks, ITS_NAME)), name)) ask(asks, TOLD, about, file, (uint32_t)all.is_turned, piece.bytes, piece.from);
            freed(name);
        }
        all.go_to(piece.end);
    }
    all.go_to(start);
    nothing->let_go();
    return 1;
}

// ---- 0xc42c30 ----
Counted **__fastcall piece_made(Counted **to, void *file, int32_t which, void *asks) {   // from the first with the name that is good for that number
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { MADE = 0 };
    InPieces all = {file};
    const int32_t start = all.here();
    Counted *its = nothing_known();
    if (all.begins()) {
        while (all.is_more()) {
            const InPieces::Piece piece = all.piece();
            if (piece.from <= which && which < piece.until) {
                char *const name = all.name();
                const bool is_it = is_same(letters_of(in<Block>(asks, ITS_NAME)), name);
                freed(name);
                if (is_it) {
                    const int32_t left = piece.end - all.here();
                    Counted *const made = ask<Counted *>(asks, MADE, file, (uint32_t)all.is_turned, left, which - piece.from);
                    its->let_go();
                    its = made;
                    its->holders++;
                    its->let_go();
                    break;
                }
            }
            all.go_to(piece.end);
        }
        all.go_to(start);
    }
    *to = its;
    its->holders++;
    its->let_go();
    return to;
}

// ---- 0x811be0 ----
// A piece put among those of a shadow (in order from the left, and by number from the front), and the shadow made larger for it.
void __thiscall shadow_piece_added(Shadow *self, const ShadowPiece *piece, uint32_t first, uint32_t second, uint32_t third) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { PLACE_OF = 0x80e340, ORDER_OF = 0x80e3a0, MADE_EACH = 0x402b90, PIECE_MADE = 0x80e190, OFF_ITS_SHEET = 0x80f610, NEW = 0x5c, TO_DRAW = 0x8c };
    enum : int32_t { AT_FIRST = 0x10 };
    const int32_t at_place = tell<int32_t>(PLACE_OF, self, piece), in_order = tell<int32_t>(ORDER_OF, self, piece);
    const auto later = [at_place](int32_t which) { return which >= at_place ? which + 1 : which; };
    const auto put_in = [&] {
        self->all[at_place] = *piece;
        self->known(at_place);
    };
    if (self->many >= self->room_for) {
        const int32_t room = self->many > 0 ? self->many * 2 : (int32_t)AT_FIRST;
        ShadowPiece *const old = self->all;
        const int32_t *const old_order = self->order;
        ShadowPiece *const all = (ShadowPiece *)room_for_many(room * sizeof(ShadowPiece));
        if (all) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))MADE_EACH)(all, sizeof(ShadowPiece), room, PIECE_MADE);
        self->all = all;
        self->order = (int32_t *)room_for_many(room * sizeof(int32_t));
        for (int32_t i = 0; i < at_place; i++) self->all[i] = old[i];
        put_in();
        for (int32_t i = at_place; i < self->many; i++) {
            self->all[i + 1] = old[i];
            self->known(i + 1);
        }
        for (int32_t i = 0; i < in_order; i++) self->order[i] = later(old_order[i]);
        self->order[in_order] = at_place;
        for (int32_t i = in_order; i < self->many; i++) self->order[i + 1] = later(old_order[i]);
        self->room_for = room;
        self->many++;
        freed(old);
        freed((void *)old_order);
    } else {
        for (int32_t i = self->many; i > at_place; i--) {
            self->all[i] = self->all[i - 1];
            self->known(i);
        }
        put_in();
        for (int32_t i = self->many; i > in_order; i--) self->order[i] = later(self->order[i - 1]);
        self->order[in_order] = at_place;
        for (int32_t i = 0; i < in_order; i++) self->order[i] = later(self->order[i]);
        self->many++;
    }
    bool is_larger = false;
    const auto reaches = [&is_larger](float &its, float to, bool further) {
        if (further) its = to, is_larger = true;
    };
    reaches(self->left, piece->left, self->left > piece->left);
    reaches(self->right, piece->right, self->right < piece->right);
    reaches(self->front, piece->front, self->front > piece->front);
    reaches(self->back, piece->back, self->back < piece->back);
    self->about[0] = first, self->about[1] = second, self->about[2] = third;
    if (is_larger) {
        if (self->sheet && self->room) tell(OFF_ITS_SHEET, self->sheet, self->room);
        self->sheet = self->room = nullptr;
        if (self->is_new) return;
        self->listed(NEW);
        self->is_new = 1;
    } else if (!self->is_to_be_drawn) {
        self->listed(TO_DRAW);
        self->is_to_be_drawn = 1;
    }
}

// ---- 0x89f460 ----
void __thiscall piece_made_and_inserted(InOrder *self, uint32_t number, uint32_t about, uint32_t group, uint32_t first, uint32_t second, const Place *least, const Place *most, uint32_t third, uint32_t fourth, uint32_t fifth,
                                        uint32_t sixth, float shows, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { MADE = 0x89d190, FAR_OFF = (0x12c - 0x10) / 4 };
    Kept piece;
    piece.unknown_two = about;
    piece.rest[0] = piece.rest[1] = piece.rest[2] = 0;
    piece.rest[FAR_OFF] = NO_NUMBER;
    tell(MADE, self->places, &piece, number, group, first, second, third, fourth, fifth, sixth, whole(kept(below(kept((Exact)shows * 255.0f)))), a, b, c, d, e, f, g, h, 0u);
    inserted_in_order(self, &piece, least, most);
}

// ---- 0xbfad80 ----
// A picture read from a file, as large as the card can have it: those of its sizes that are larger are left out.
void *__fastcall picture_read(void *file) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { READ = 0xbe5020, HERE = 0xbe40b0, GO_TO = 0xbe4090, PICTURE_MADE = 0xbfacb0, MOST_WIDE = 0x2a8, MOST_HIGH = 0x2ac };
    enum Does : uint32_t { OPENS = 0x18, CLOSES = 0x1c, HAS_SIZES_TO = 0x20, ENDS = 0x4c };
    const auto number = [file] {
        uint32_t its;
        tell(READ, file, &its, 4u);
        return its;
    };
    const auto lesser = [](uint32_t a, uint32_t b) { return a > b ? b : a; };
    const auto at_least_one = [](uint32_t a) { return a > 1 ? a : 1; };
    const uint32_t kind = number();
    uint32_t across = number(), down = number();
    const uint32_t sizes = number();
    void *picture = nullptr;
    if (void *const screen = at<void *>(SCREEN)) {
        while (across > in(screen, MOST_WIDE) || down > in(screen, MOST_HIGH)) across >>= 1, down >>= 1;
        picture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))PICTURE_MADE)(kind, across, down, sizes, 0, 1);
    }
    uint32_t size = 0;
    for (;;) {
        const uint32_t its_across = number(), its_down = number(), line = number(), lines = number();
        if (!across || !down || !line || !lines) break;
        const uint32_t bytes = lines * line;
        const bool is_next = its_across == at_least_one(across >> (size & 31)) && its_down == at_least_one(down >> (size & 31));
        if (is_next && picture) {
            uint8_t *const all = (uint8_t *)room_for_many(bytes);
            tell(READ, file, all, bytes);
            struct { uint32_t line; uint8_t *lines; } open;
            ask(picture, OPENS, &open, size, 0u, 0u);
            if (!open.lines) {
                ask(picture, ENDS);
                freed(all);
                return nullptr;
            }
            for (uint32_t row = 0; row < lines; row++) memcpy(open.lines + open.line * row, all + line * row, lesser(line, open.line));
            ask(picture, CLOSES);
            freed(all);
        } else tell(GO_TO, file, of(HERE, file) + bytes);
        size += is_next;
    }
    if (size) {
        if (picture) ask(picture, HAS_SIZES_TO, size - 1);
        return picture;
    }
    if (picture) ask(picture, ENDS);
    return nullptr;
}

// ---- 0x482d60 ----
// A picture over the whole screen that is never still: its columns go in and out as a row of numbers does.
void __fastcall waving_picture_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzw++;
    enum At : uint32_t { LOOK = 0x1c, GOES_BY = 0x20, COLUMNS = 0x24, ROWS = 0x28, WAVES = 0x2c, HOW = 0x30 };
    enum : uint32_t { CORNER_KIND = 0x1202, SEEN = 0xc0, LIBRARY = 0x10edba0, PICTURE_OF = 0xbfc470 };
    struct Corner { float x, y, depth; uint32_t one, colour; float u, v; };
    static_assert(sizeof(Corner) == 0x1c);
    void *const screen = at<void *>(SCREEN);
    const int32_t &columns = in<int32_t>(self, COLUMNS), &rows = in<int32_t>(self, ROWS);
    const uint32_t corners_many = columns * rows, numbers_many = (rows * 6 - 6) * (columns - 1);
    void *const held = card_vertices(corners_many, CORNER_KIND);
    Corner *const corners = card_opened<Corner>(held, corners_many);
    if (corners) {
        struct { int32_t x, y, wide, high; } seen;
        ask(screen, SEEN, &seen);
        const float left = kept((Exact)seen.x - 0.5f), top = kept((Exact)seen.y - 0.5f);
        const float across = kept((Exact)seen.wide + left - left), down = kept((Exact)seen.high + top - top);
        Corner *to = corners;
        const auto part = [](int32_t i, int32_t many) { return (Exact)i / (many - 1); };
        for (int32_t row = 0, wave = 0; row < rows; row++) {
            const float v = kept(part(row, rows));
            const Exact y = (Exact)v * down + top;
            for (int32_t column = 0; column < columns; column++, wave++, to++) {
                const Exact u = part(column, columns);
                Exact by = (Exact)in<const float *>(self, WAVES)[wave] + in<float>(self, GOES_BY);
                if (!(by < 1.0f)) by = by - 1.0f;
                by = by - 0.5f;
                *to = {kept(u * across + left), kept(y), 0.5f, ONE, ~0u, kept((by * by - 0.125f) * 0.06f + u), v};
            }
        }
        card_closed(held);
    }
    void *const order = card_numbers(numbers_many);
    uint16_t *numbers = card_opened<uint16_t>(order, numbers_many);
    if (numbers) {
        uint16_t *to = numbers;
        int32_t its = 0;
        for (int32_t row = 0; row < rows - 1; row++, its++)
            for (int32_t column = 0; column < columns - 1; column++, its++) {
                const int32_t each[6] = {its, its + 1, its + columns, its + columns, its + 1, its + columns + 1};
                for (const int32_t corner : each) *to++ = (uint16_t)corner;
            }
        card_closed(order);
    }
    if (corners && numbers) {
        void *const look = in<void *>(self, LOOK);
        const uint32_t picture = look && at(LIBRARY) ? of(PICTURE_OF, look) : 0;
        const PictureLooks its(picture);
        ask(screen, LOOKS_PICKED, in(self, HOW), its.picked);
        squares_drawn(held, order);
    }
    card_dropped(held);
    card_dropped(order);
}

// ---- 0x9faf80 ----
// The land in fifty parts each way, each with what is near it: made anew, and all that is known of is put in its parts.
struct FromPool {
    void *pool;
    uint32_t unknown, its;
    int32_t power;
    uint32_t many;
    void let_go() {
        if (power >= 0) tell(0x8501c0, pool, power, its);
        its = 0, power = -1, many = 0;
    }
};
struct LandPart {
    FromPool first, second;
    float left, middle, right, front, centre, back, size;
    int32_t seen;
};
static_assert(sizeof(LandPart) == 0x48);
void __fastcall land_parts_made(uint8_t *self) {
    g_repeats_zzzzzzzzzw++;
    enum At : uint32_t { SECOND_ONES = 0x10, SECOND_MANY = 0x1c, FIRST_ONES = 0x30, FIRST_MANY = 0x3c, PARTS = 0x58, PARTS_MANY = 0x5c, ACROSS_IS = 0x60, ALONG_IS = 0x64, TURN = 0x68, UNKNOWN = 0x74 };
    enum : uint32_t { RESIZED = 0x9fabc0, FIRST_PUT = 0x9fa2e0, SECOND_PUT = 0x9fa7b0 };
    enum : int32_t { EACH_WAY = 50, LAST_TURN = 0x40000000 };
    LandPart *const &parts = in<LandPart *>(self, PARTS);
    const int32_t &many = in<int32_t>(self, PARTS_MANY);
    const auto let_go = [](LandPart &part) { part.first.let_go(), part.second.let_go(); };
    for (int32_t i = 0; i < many; i++) let_go(parts[i]);
    uint8_t *const grid = grid_known();
    const float all_across = kept((Exact)grid[ACROSS] * in<float>(grid, WIDE)), all_along = kept((Exact)grid[ALONG] * in<float>(grid, DEEP));
    if (many != EACH_WAY * EACH_WAY) tell(RESIZED, self + PARTS, (uint32_t)(EACH_WAY * EACH_WAY));
    in<int32_t>(self, ACROSS_IS) = in<int32_t>(self, ALONG_IS) = EACH_WAY;
    const auto halfway = [](float a, float b) { return kept(((Exact)a + b) * 0.5f); };
    for (int32_t row = 0; row < EACH_WAY; row++)
        for (int32_t column = 0; column < EACH_WAY; column++) {
            LandPart &part = parts[row * EACH_WAY + column];
            let_go(part);
            const auto side = [grid](float all, int32_t which, uint32_t from) { return kept((Exact)in<float>(grid, from) + kept((Exact)all / (int32_t)EACH_WAY * which)); };
            part.left = side(all_across, column, LEFT), part.right = side(all_across, column + 1, LEFT);
            part.front = side(all_along, row, FRONT), part.back = side(all_along, row + 1, FRONT);
            part.middle = halfway(part.right, part.left), part.centre = halfway(part.back, part.front);
            part.size = kept(((Exact)part.back - part.front) * ((Exact)part.right - part.left));
            part.seen = -1;
        }
    in(self, UNKNOWN) = 0;
    int32_t &turn = in<int32_t>(self, TURN);
    if (turn > LAST_TURN) {
        turn = 1;
        for (int32_t i = 0; i < many; i++) parts[i].seen = 0;
    } else turn++;
    const auto put_all = [self](uint32_t ones, uint32_t their_many, uint32_t size, uint32_t is_there, uint32_t where, uint32_t put) {
        for (int32_t i = 0; i < in<int32_t>(self, their_many); i++) {
            uint8_t *const its = in<uint8_t *>(self, ones) + i * size;
            if (its[is_there] && in<int32_t>(its, where) != -1) tell(put, self, i);
        }
    };
    put_all(FIRST_ONES, FIRST_MANY, 0x24, 0, 8, FIRST_PUT);
    put_all(SECOND_ONES, SECOND_MANY, 0x90, 0x80, 0x6c, SECOND_PUT);
}

// ---- 0x7c0240 ----
// Somebody drawn: the parts of the body they have, and what they wear or carry.
struct Body {
    struct Part { uint8_t always, by_choice, unknown[2]; uint8_t *const *models; } parts[3];
    const struct Worn *const *worn;
};
struct Worn { uint32_t unknown[3]; int32_t triangles; const uint16_t (*numbers)[3]; int32_t corners; };
void shape_drawn(void *screen, void *corners, void *order) {
    enum : uint32_t { SHAPE_MADE = 0xbe8fe0, TRIANGLES = 3, ALL_IN_ORDER = 0x40000000 };
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE_MADE)(TRIANGLES, corners, order, ALL_IN_ORDER, 0, 0, 0, 0, 0, 0);
    card_dropped(corners);
    card_dropped(order);
    ask(screen, DRAWS, shape);
    if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
}
void __thiscall body_drawn(uint8_t *self, uint32_t skin, uint32_t looks, uint32_t pose, uint32_t chosen, const uint8_t *turn, int32_t part, const uint8_t *wears, uint8_t is_other) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { BODY = 0x1c, OTHER_BODY = 0x38, CORNER_KIND = 0x1005, PUT = 0xbbe480, WORN_PUT = 0xbc9c70 };
    const Body &body = in<Body>(self, is_other ? OTHER_BODY : BODY);
    const Body::Part &its = body.parts[part];
    for (uint8_t i = 0; i < its.always + its.by_choice; i++) {
        uint8_t *const model = its.models[i];
        if (!model || !*in<const uint8_t *>(model, 4)) continue;
        if (i >= its.always && !(chosen & 1u << ((i - its.always) & 31))) continue;
        void *const screen = at<void *>(SCREEN);
        ask(screen, LOOKS, in(model, 8), at(NO_SHADE));
        const uint32_t *const many = in<const uint32_t *>(model, 0xc);
        const uint32_t corners_many = many[0], numbers_many = many[1];
        void *const held = card_vertices(corners_many, CORNER_KIND), *const order = card_numbers(numbers_many);
        void *to = card_opened<void>(held, corners_many), *to_number = card_opened<void>(order, numbers_many);
        uint32_t before = 0;
        if (to && to_number) tell(PUT, model, skin, looks, pose, turn, &to, &to_number, &before);
        card_closed(held);
        card_closed(order);
        shape_drawn(screen, held, order);
    }
    if (!body.worn || !wears) return;
    enum : uint32_t { WHICH = 0x14, WORN_POSE = 0x18, WORN_PICTURE = 34 };
    const Worn &worn = *body.worn[(part + 6) * 6 + in<int32_t>((void *)wears, WHICH)];
    const float picture_at[2] = {kept((Exact)(*turn & 3) * 0.25f), kept((Exact)(*turn >> 2 & 3) * -0.25f)};
    void *const screen = at<void *>(SCREEN);
    ask(screen, LOOKS, body.worn[WORN_PICTURE], at(NO_SHADE));   // (after all that can be worn)
    void *const held = card_vertices(worn.corners, CORNER_KIND);
    if (void *const to = card_opened<void>(held, worn.corners)) ((void(__cdecl *)(const void *, void *, uint32_t, const float *))WORN_PUT)(&worn, to, in((void *)wears, WORN_POSE), picture_at);
    card_closed(held);
    void *const order = card_numbers(worn.triangles * 3);
    if (uint16_t (*const to)[3] = card_opened<uint16_t[3]>(order, worn.triangles * 3))
        for (int32_t i = 0; i < worn.triangles; i++)
            for (uint32_t k = 0; k < 3; k++) to[i][k] = worn.numbers[i][k];
    card_closed(order);
    shape_drawn(screen, held, order);
}

// ---- 0x474a40 ----
// What is under the pointer, and where: the nearest of all kinds of things, or nothing when the land is before it.
void *__fastcall thing_pointed_at(Place *where, const float *pointer) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { RAY = 0xcd79c0, LOOKED_FOR = 0x44cc40, MET = 0x48c300, KIND = 0x12f0088, IS_UNDER_LAND = 0x8bc480, LAND_MET = 0x8c5360, IS_ANYWHERE = 0x18 };
    void *const camera = camera_now(), *const page = at<void *>(PAGE);
    const Exact broad = wide(page), tall = high(page);
    const auto from_middle = [](float at, Exact all) { return kept(((Exact)at + at - all) / all); };
    Ray from, way;
    tell(RAY, camera, from_middle(pointer[0], broad), from_middle(pointer[1], tall), &from, &way);
    float distance;
    uint8_t *its = nullptr;
    const uint32_t but[2] = {0, 0}, nor[2] = {0, 0};
    if (uint8_t *const met = tell<uint8_t *>(MET, called<void *>(LOOKED_FOR), &from, &way, &distance, but, nor))
        if (uint8_t *const kinds = ask<uint8_t *>(met, 4)) {
            const int32_t kind = at<int32_t>(KIND);
            uint8_t *const as = kind < in<int32_t>(kinds, 0x18) ? in<uint8_t **>(kinds, 0x14)[kind] : nullptr;
            if (as) its = met + in(as, 0x10);
        }
    const auto nearer = [&](uint8_t *other, float away, uint32_t part) {
        if (!other || (its && !(away < distance))) return;
        its = other + part;
        distance = away;
    };
    const auto of_kind = [&](uint32_t met, void *those, uint32_t part) {
        float away;
        uint8_t *const other = tell<uint8_t *>(met, those, &from, &way, &away, -1);
        nearer(other, away, part);
    };
    of_kind(0x7b9bb0, called<void *>(0x40da80), 0x40);
    of_kind(0xb75570, at<void *>(0x13ceee8), 0xb0);
    of_kind(0xb5f270, at<void *>(0x13cead8), 0x40);
    float away;
    uint8_t *const other = ((uint8_t * (__fastcall *)(const void *, const void *, float *))0xb4ae30)(&from, &way, &away);
    nearer(other, away, 0x50);
    if (its) *where = {kept((Exact)way.x * distance + from.x), kept((Exact)kept((Exact)way.y * distance) + from.y), kept((Exact)kept((Exact)way.z * distance) + from.z)};
    if (of<uint8_t>(IS_UNDER_LAND, grid_known()) || !its || ask<uint8_t>(its, IS_ANYWHERE) || !at(LAND)) return its;
    Ray face;
    float land_away;
    uint8_t column, row, side;
    return tell<uint8_t>(LAND_MET, grid_known(), &from, &way, &land_away, &face, &column, &row, &side, 0u) && land_away < distance ? nullptr : its;
}

// ---- 0x8f7870 ----
// The land's surface at every size, each half as fine as the one before: room for the corners, edges and triangles of all of them.
struct SurfaceSize {
    int32_t across, along, half_across, half_along;
    void *edges;
    struct SurfaceCorner *corners, *corners_too;
    void *pictures;
    uint16_t (*numbers)[3];
    int32_t first;
    void *sides, *half_sides;
    int32_t corners_many() const { return (half_across + half_along) * 2; }
};
static_assert(sizeof(SurfaceSize) == 0x30);
struct SurfaceCorner { uint32_t unknown[3], none; };
SurfaceCorner *surface_corners(int32_t many) {
    SurfaceCorner *const its = (SurfaceCorner *)room_for_many(many * sizeof(SurfaceCorner));
    if (its)
        for (int32_t i = 0; i < many; i++) its[i].none = NO_NUMBER;
    return its;
}
struct Surface {
    const uint8_t *grid;
    int32_t sizes_many;
    SurfaceSize *sizes;
    void *squares;
    int32_t corners_many, triangles_many;
    SurfaceCorner *corners, *corners_too;
    uint32_t *pictures;
    uint16_t (*numbers)[3];
    uint32_t *kinds, shape, unknown;
    uint8_t texture[4];
};
static_assert(__builtin_offsetof(Surface, texture) == 0x34);
Surface *__thiscall surface_made(Surface *self, const uint8_t *grid) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { TEXTURE_NAMED = 0x403f30, NAME = 0xf7ad24, TEXTURES = 0x13113f8, ALL_MADE = 0xddcf99, SIZE_MADE = 0x8eee30, SIZE_ENDED = 0x8eee50, SIZE_FILLED = 0x8f0d30, KINDS_OF_SQUARES = 0x1311618, KINDS = 0x1311620 };
    self->grid = grid;
    memset(&self->sizes_many, 0, __builtin_offsetof(Surface, texture) - __builtin_offsetof(Surface, sizes_many));
    tell(TEXTURE_NAMED, self->texture, (uint32_t)NAME, (uint32_t)TEXTURES, 1u);
    const auto halvings = [](int32_t size) {
        int32_t many = 0;
        for (int32_t left = size * 2 - 1; left; left >>= 1) many++;
        return many;
    };
    const int32_t by_across = halvings(grid[ACROSS]), by_along = halvings(grid[ALONG]), sizes = by_across < by_along ? by_along : by_across;
    self->sizes_many = sizes;
    int32_t *const room = (int32_t *)room_for_many(sizes * sizeof(SurfaceSize) + 4);   // (how many there are is kept before them)
    if (room) {
        *room = sizes;
        ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t, uint32_t))ALL_MADE)(room + 1, sizeof(SurfaceSize), sizes, SIZE_MADE, SIZE_ENDED);
    }
    self->sizes = room ? (SurfaceSize *)(room + 1) : nullptr;
    int32_t across = grid[ACROSS], along = grid[ALONG], half_across = across, half_along = along;
    self->corners_many = (along + across) * 4;
    const auto counted = [self](const SurfaceSize &size) {
        self->triangles_many += (size.half_across + size.half_along + size.along + size.across) * 2;
        self->corners_many += size.corners_many();
    };
    for (int32_t i = 0; i < self->sizes_many; i++) {
        SurfaceSize &size = self->sizes[i];
        size.across = across, size.along = along, size.half_across = half_across, size.half_along = half_along;
        size.edges = room_for_many((half_along + half_across) * 8);
        size.sides = room_for_many((size.across + size.along) * 0x20);
        size.half_sides = room_for_many((size.half_along + size.half_across) * 0x20);
        counted(size);
        across = half_across, along = half_along;
        half_across = (half_across + 1) >> 1, half_along = (half_along + 1) >> 1;
    }
    self->corners = surface_corners(self->corners_many);
    self->corners_too = surface_corners(self->corners_many);
    self->pictures = (uint32_t *)room_for_many(self->corners_many * 4);
    self->numbers = (uint16_t(*)[3])room_for_many(self->triangles_many * 6);
    self->corners_many = (self->sizes->along + self->sizes->across) * 4, self->triangles_many = 0;
    for (int32_t i = 0; i < self->sizes_many; i++) {
        SurfaceSize &size = self->sizes[i];
        const int32_t first = self->corners_many;
        size.pictures = self->pictures + first, size.corners = self->corners + first, size.corners_too = self->corners_too + first;
        size.numbers = self->numbers + self->triangles_many, size.first = first;
        of(SIZE_FILLED, &size);
        counted(self->sizes[i]);
    }
    self->squares = room_for_many((grid[ACROSS] + grid[ALONG]) * at<int32_t>(KINDS_OF_SQUARES) << 4);
    self->kinds = (uint32_t *)room_for_many(at(KINDS) * 4);
    for (uint32_t i = 0; i < at(KINDS); i++) self->kinds[i] = 0;
    self->shape = 0;
    static constexpr uint32_t THEN[] = {0x8f2780, 0x8f3340, 0x8f3650, 0x8f6cb0, 0x8f6920, 0x8f34a0, 0x8f7500};
    for (const uint32_t next : THEN) of(next, self);
    return self;
}

// ---- 0x420800 ----
// The land made as high as a picture is light.
void __fastcall land_from_picture(uint8_t *self) {
    g_repeats_zzzzzzzzzw++;
    enum At : uint32_t { PICTURES = 0x118, PICTURES_MANY = 0x11c, PICKED = 0x120 };
    struct Listed { Block path; int32_t across, along; uint32_t unknown[5]; uint8_t is_good; uint32_t unknown_too[2]; };
    static_assert(sizeof(Listed) == 0x2c && __builtin_offsetof(Listed, is_good) == 0x20);
    enum : int32_t { MOST = 0xff, SIDE = 0x100 };
    enum : uint32_t { PICTURE_MADE = 0xbfacb0, SHOWN_BEGUN = 0x41f910, READ = 0xcf478b, LAND_OF = 0x40a090, LAND_SIZED = 0x8d9b50, LAND_CHANGED = 0xc, ALL_CHANGED = 0x33, TOLD = 0x8fb270, DOTS = 0x15, PLAIN = 2 };
    enum Does : uint32_t { OPENS = 0x18, CLOSES = 0x1c, ENDS = 0x4c };
    const int32_t picked = in<int32_t>(self, PICKED);
    if (picked >= in<int32_t>(self, PICTURES_MANY) || picked < 0) return;
    Listed &its = in<Listed *>(self, PICTURES)[picked];
    if (!its.is_good || its.across >= MOST || its.along >= MOST) return;
    void *const picture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))PICTURE_MADE)(PLAIN, SIDE, SIDE, 1, 0, 1);
    if (!picture) return;
    struct Open { uint32_t line; const uint32_t *dots; } open;
    ask(picture, OPENS, &open, 0u, 0u, 2u);
    if (open.dots) {
        struct { uint32_t begun[2], kind, unknown[5], across, along; const uint32_t *dots; uint32_t line; } shown;
        static_assert(__builtin_offsetof(decltype(shown), across) == 0x20);
        of(SHOWN_BEGUN, &shown);
        shown.dots = open.dots, shown.line = open.line, shown.across = shown.along = SIDE, shown.kind = DOTS;
        uint32_t size[7];
        if (!((uint32_t(__stdcall *)(const void *, uint32_t, uint32_t, const char *, uint32_t, uint32_t, uint32_t, void *))READ)(&shown, 0, 0, letters_of(its.path), 0, 1, 0, size)) {
            ask(picture, CLOSES);
            tell(LAND_SIZED, called<void *>(LAND_OF), (uint32_t)(uint8_t)(its.across - 1), (uint32_t)(uint8_t)(its.along - 1));
            uint8_t *const grid = grid_known();
            const uint32_t *const dots = ask<const Open *>(picture, OPENS, &open, 0u, 0u, 1u)->dots;
            struct Square { float corner[4]; uint32_t rest[2]; };
            for (int32_t y = 0; y < its.along; y++)
                for (int32_t x = 0; x < its.across; x++) {
                    const uint32_t dot = dots[y * SIDE - x + its.across - 1];   // (seen from the other side)
                    const auto light = [dot](uint32_t shift) { return (Exact)(int32_t)(dot >> shift & 0xff); };
                    const float height = kept((light(8) * 0x1.020304p-16f + light(0) * 0x1.010202p-24f + light(16) * 0x1.010102p-8f) * 150.0f);
                    const auto corner = [&](int32_t column, int32_t row) -> float * { return in<Square *>(grid, 0x24)[(uint8_t)row * grid[ACROSS] + (uint8_t)column].corner; };
                    const bool is_before = x < its.across - 1, is_behind = y < its.along - 1;
                    if (x > 0 && y > 0) corner(x - 1, y - 1)[3] = height;
                    if (x > 0 && is_behind) corner(x - 1, y)[1] = height;
                    if (is_before && y > 0) corner(x, y - 1)[2] = height;
                    if (is_before && is_behind) corner(x, y)[0] = height;
                }
            const uint32_t last_column = (uint8_t)(its.across - 2), last_row = (uint8_t)(its.along - 2);
            ask(grid, LAND_CHANGED, 0u, 0u, last_column, last_row, (uint32_t)ALL_CHANGED);
            ((void(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t))TOLD)(0, 0, (uint8_t)(its.across - 2), (uint8_t)(its.along - 2));
        }
    }
    ask(picture, CLOSES);
    ask(picture, ENDS);
}

// ---- 0xcb7d30 ----
// What is in an archive, read a little each time it is asked: true once it is all there, or cannot be.
struct Entry {
    uint8_t flags, kind;
    uint16_t length;
    uint32_t place, size;
    int32_t many;
    Entry *first, *above;   // (until all are read, `above` of one that was ended is the next beside it)
    uint32_t unknown[4];
    enum : uint8_t { IS_READ = 1, BEGINS = 2 };
    enum Kind : uint8_t { THING = 1, FOLDER, FOLDER_END };
};
static_assert(sizeof(Entry) == 0x28);
struct Archive {
    uint32_t flags, block;
    uint32_t many, letters_many, unknown;
    void *file;
    uint32_t path[5];
    char *letters;
    Entry *all;
    uint32_t so_far;
    char *letter;
    Entry *folder, *root;
    enum : uint32_t { GOES_ON = 1, IS_OPEN = 2 };
};
static_assert(__builtin_offsetof(Archive, root) == 0x40);
bool entry_put(Archive *self, Entry *entry) {   // (false for what cannot be)
    if (!(entry->flags & Entry::IS_READ)) return false;
    Entry *const folder = self->folder;
    switch (entry->kind) {
    case Entry::THING:
        folder->many++;
        entry->above = folder->first;
        folder->first = entry;
        return true;
    case Entry::FOLDER:
        folder->many++;
        entry->above = folder;
        self->folder = entry;
        return true;
    case Entry::FOLDER_END:
        if (Entry *const above = folder->above) {
            folder->above = above->first;
            above->first = folder;
            self->folder = above;
            return true;
        }
    }
    return false;
}
uint8_t __fastcall archive_read(Archive *self) {
    g_repeats_zzzzzzzzzw++;
    enum : uint32_t { FILE_GOES_ON = 0xc55040, WENT_WRONG = 0x14, ENTRY_DONE = 0xcb79b0, ENTRY_ASKED = 0xcb7980, ALL_THERE = 0xcb78e0, OPENED = 0xc56d00, PLACE_IN = 0xc51360, READ = 0xc53340, WAITED = 0xc50aa0, CLOSED = 0xc501d0 };
    enum : uint32_t { HOW = 0x12, MARK = 0x50415a, MARK_END = 0xa0d, MADE_EACH = 0x402b90, ENTRY_MADE = 0xcb7800 };
    of(FILE_GOES_ON, self->file);
    if (in(self->file, WENT_WRONG)) return 0;
    if (self->flags & Archive::IS_OPEN) {
        if (!tell<uint8_t>(ENTRY_DONE, &self->all[self->so_far], &self->letter)) return 0;
        if (!entry_put(self, &self->all[self->so_far])) self->flags &= ~Archive::GOES_ON;
        if (self->flags & Archive::GOES_ON && ++self->so_far < self->many) {
            tell(ENTRY_ASKED, &self->all[self->so_far], self->file);
            return 0;
        }
        self->many = self->so_far;
        of(ALL_THERE, self);
        return 1;
    }
    uint32_t mark = 0, mark_end = 0;
    void *from;
    ((void *(__fastcall *)(void **, void *, uint32_t))OPENED)(&from, self->path, HOW);
    const auto read = [&from](void *to, uint32_t bytes) { tell(READ, from, of(PLACE_IN, from), to, bytes, 0u, 0u, 0u); };
    read(&mark, 4), read(&self->block, 4), read(&self->many, 4), read(&self->letters_many, 4), read(&mark_end, 2);
    of(WAITED, from);
    tell(CLOSED, from, 0u);
    if (mark != MARK || (uint16_t)mark_end != MARK_END) return 1;
    const uint32_t many = self->many + 1;
    Entry *const all = (Entry *)room_for_many(many * sizeof(Entry));
    if (all) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))MADE_EACH)(all, sizeof(Entry), many, ENTRY_MADE);
    self->all = all;
    self->letters = self->letter = (char *)room_for_many(self->letters_many + 2);
    Entry *const root = self->root = self->folder = &all[self->many];   // (after all the others)
    root->flags = Entry::IS_READ, root->kind = Entry::FOLDER;
    root->first = root->above = nullptr, root->size = 0, root->length = 0;
    self->flags |= Archive::GOES_ON | Archive::IS_OPEN;
    if (!self->many) return 1;
    tell(ENTRY_ASKED, &self->all[self->so_far], self->file);
    return 0;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc430f0[] = {0x6a, 0xff, 0x68, 0xb8, 0x16, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZW::PiecesTold", 0xc430f0, first_0xc430f0, (&pieces_told), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0xc42c30[] = {0x6a, 0xff, 0x68, 0x69, 0x16, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZW::PieceMade", 0xc42c30, first_0xc42c30, (&piece_made), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x811be0[] = {0x6a, 0xff, 0x68, 0x31, 0xd1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZW::ShadowPieceAdded", 0x811be0, first_0x811be0, (&shadow_piece_added), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x89f460[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xde, 0x50, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZW::PieceMadeAndInserted", 0x89f460, first_0x89f460, (&piece_made_and_inserted), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0xbfad80[] = {0x83, 0xec, 0x44, 0x53, 0x55, 0x56, 0x57, 0x6a, 0x04, 0x8d, 0x44, 0x24, 0x30, 0x50};
REWRITE("RepeatsZZZZZZZZZW::PictureRead", 0xbfad80, first_0xbfad80, (&picture_read), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x482d60[] = {0x83, 0xec, 0x44, 0x53, 0x8b, 0xd9, 0x8b, 0x4b, 0x24, 0x8b, 0x43, 0x28, 0x55, 0x8b};
REWRITE("RepeatsZZZZZZZZZW::WavingPictureDrawn", 0x482d60, first_0x482d60, (&waving_picture_drawn), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x9faf80[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x5c, 0x33, 0xed, 0x33};
REWRITE("RepeatsZZZZZZZZZW::LandPartsMade", 0x9faf80, first_0x9faf80, (&land_parts_made), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x7c0240[] = {0x8a, 0x44, 0x24, 0x20, 0x83, 0xec, 0x20, 0x84, 0xc0, 0x53, 0x55, 0x56, 0x57, 0x74};
REWRITE("RepeatsZZZZZZZZZW::BodyDrawn", 0x7c0240, first_0x7c0240, (&body_drawn), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x474a40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xa1, 0xa8, 0x29, 0x34, 0x01};
REWRITE("RepeatsZZZZZZZZZW::ThingPointedAt", 0x474a40, first_0x474a40, (&thing_pointed_at), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x8f7870[] = {0x6a, 0xff, 0x68, 0x16, 0x8a, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZW::SurfaceMade", 0x8f7870, first_0x8f7870, (&surface_made), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0x420800[] = {0x8b, 0x81, 0x1c, 0x01, 0x00, 0x00, 0x83, 0xec, 0x68, 0x57, 0x8b, 0xb9, 0x20, 0x01};
REWRITE("RepeatsZZZZZZZZZW::LandFromPicture", 0x420800, first_0x420800, (&land_from_picture), &g_repeats_zzzzzzzzzw);
static const uint8_t first_0xcb7d30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xdb, 0x5f, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZW::ArchiveRead", 0xcb7d30, first_0xcb7d30, (&archive_read), &g_repeats_zzzzzzzzzw);
