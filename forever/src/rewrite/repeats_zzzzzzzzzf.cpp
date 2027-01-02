// What stands along the edges of the park's paths: which pieces each square needs, and those put there (tested by tools/equiv/tests/repeats_zzzzzzzzzf.inc).
#include "land_levels.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzf;

// ---- 0xba0b40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { FENCE = 0x13d05fc };
enum PathSides : uint32_t { LEFT_SIDE = 1, FAR_SIDE = 2, RIGHT_SIDE = 4, NEAR_SIDE = 8, ALL_SIDES = 0xf };
enum Corners : uint32_t { FAR_LEFT = 1, FAR_RIGHT = 2, NEAR_RIGHT = 4, NEAR_LEFT = 8 };
enum Code : uint8_t {   // which piece, and how it stands
    TURN = 3,
    FORM = 0x1c, STRAIGHT = 4, TWO_SIDES = 8, THREE_SIDES = 0xc, FOUR_SIDES = 0x10, CORNER_POST = 0x14, AT_A_WAY = 0x18,
    STEPPED = 0x20,
    LOOK = 0xc0, ONE_LOOK = 0x40, OTHER_LOOK = 0x80
};
struct PathSquare {
    int32_t kind, look;
    uint8_t codes[4];
    void **pieces;
    int32_t count;
    uint8_t ways, unused[3];   // the sides where one goes on and nothing may stand
};
static_assert(sizeof(PathSquare) == 0x18);
struct PathKind {
    uint8_t is_there, unused[3];
    uint32_t reference;
    const uint32_t *name;   // (of two words)
    uint8_t unknown[0x6c], is_made_anew, unknown_two[0x3f];
};
static_assert(sizeof(PathKind) == 0xb8 && __builtin_offsetof(PathKind, is_made_anew) == 0x78);
struct Paths {
    uint8_t unknown[0x64];
    int32_t wide, deep;
    PathSquare *squares;
    uint32_t unknown_two;
    PathKind *kinds;
    int32_t kind_count;
    uint8_t unknown_three[0x30];
    int32_t shown_kind;   // what is being tried out (-1: nothing)

    bool is_other(int32_t column, int32_t row, int32_t kind) const;
    void edged(int32_t column, int32_t row, const LandHeights &land);
    bool is_shown(const PathSquare &square) const { return square.kind == shown_kind; }
};
static_assert(__builtin_offsetof(Paths, kinds) == 0x74 && __builtin_offsetof(Paths, shown_kind) == 0xac);
struct SidesSeen {   // the sides that each piece stands on, and what its ends are beside
    enum : uint32_t { OF_CODES = 0x10f29f8, FOR_SIDES = 0x10f2a78 };
    static uint16_t of(uint8_t code) { return at<const uint16_t>(OF_CODES + code * 2u); }
};
// whether there is not the same path there
bool Paths::is_other(int32_t column, int32_t row, int32_t kind) const {
    if (column < 0 || row < 0 || column >= wide || row >= deep) return true;
    const int32_t there = squares[wide * row + column].kind;
    if (there < 0) return true;
    if (there == kind) return false;
    if (there != shown_kind && kind != shown_kind) return true;
    const uint32_t *const one = kinds[there].name, *const other = kinds[kind].name;
    return one[0] != other[0] || one[1] != other[1];
}
// which of these sides one comes to the path at, as from a shop or a ride
uint8_t ways_to(int32_t column, int32_t row, uint32_t high, uint32_t sides) {
    struct { uint32_t words[0x74]; uint8_t sides, unused[3]; uint32_t unknown; } finder;
    enum : uint32_t { BEGUN = 0xb982d0, ENDED = 0x4882d0, FOUND = 0x48c620, ITS_CLASS = 0xf9cd10 };
    tell(BEGUN, &finder, column, row, high);
    finder.words[0] = ITS_CLASS, finder.sides = 0, finder.unknown = 0;
    tell(FOUND, looker(), column, row, &finder);
    const uint8_t found = finder.sides & sides;
    of(ENDED, &finder);
    return found;
}
// Which pieces stand on steps: those that have the land beside them higher or lower where they end.
uint16_t steps_at(const LandHeights &land, uint8_t column, uint8_t row, uint16_t looked_at) {
    static constexpr struct { int8_t right, along; uint8_t own, other; } BESIDE[] = {{0, 1, 2, 0}, {1, 0, 3, 2}, {0, -1, 1, 3}, {-1, 0, 0, 1}, {-1, 0, 2, 3}, {0, 1, 3, 1}, {1, 0, 1, 0}, {0, -1, 0, 2}, {-1, 1, 2, 1}, {1, 1, 3, 0}, {1, -1, 1, 2}, {-1, -1, 0, 3}};
    const auto heights = [&](uint8_t across, uint8_t down) { return land.squares[land.wide * down + across]; };
    uint16_t steps = 0;
    for (uint32_t i = 0; i < sizeof BESIDE / sizeof *BESIDE; i++) {
        if (!(looked_at >> i & 1)) continue;
        const auto &its = BESIDE[i];
        const Exact step = (Exact)heights(column, row)[its.own] - heights((uint8_t)(column + its.right), (uint8_t)(row + its.along))[its.other];
        if (__builtin_fabsl(step) > 0.100000001f) steps |= 1 << i;
    }
    return steps;
}
void *model_of(void *fence, uint8_t code) {
    enum : uint32_t { ITS = 0xba4b90 };
    static constexpr uint8_t WHICH[] = {3, 2, 1, 0, 4, 5};
    const uint32_t form = (code & FORM) / 4;
    return fence && form >= 1 && form <= 6 ? tell<void *>(ITS, fence, (uint32_t)WHICH[form - 1]) : nullptr;
}
void *kind_of_model(void *model) { return in<void *>(model, 0xcc); }
void placed(Matrix &to, void *model, int32_t column, int32_t row, uint8_t code) {
    ((void(__fastcall *)(Matrix *, void *, int32_t, int32_t, uint32_t, uint32_t, uint32_t))0x85db30)(&to, kind_of_model(model), column, row, 0, code & TURN, 0);
}
// what bends a piece to the slope it stands on (-1 on flat ground)
int32_t bent_as(uint8_t code, const Matrix &matrix) {
    const auto slopes = [](float v) { return __builtin_fabsl((Exact)v) > 0.100000001f; };
    if (!slopes(matrix[1]) && !slopes(matrix[9])) return -1;
    const uint8_t form = code & FORM;
    return form == TWO_SIDES ? (code + 1) & TURN : form == THREE_SIDES || form == FOUR_SIDES ? 4 : -1;
}
void bent(void *thing, void *by, void *whose) { tell(0x86d370, thing, by, whose); }
void *bend(int32_t which) {
    enum : uint32_t { BENDS = 0x13d0230 };
    void *const its = at<void *>(BENDS + (uint32_t)which * 4);
    return its ? (uint8_t *)its + 4 : nullptr;
}
void shown_as_tried(void *thing, bool is_tried) { tell(0x86d130, thing, (uint32_t)is_tried); }
bool is_moved(const Matrix &from, const Matrix &to) {
    for (uint32_t i = 0; i < 16; i++)
        if (i % 4 != 3 && from[i] != to[i]) return true;
    return false;
}
void Paths::edged(int32_t column, int32_t row, const LandHeights &land) {
    PathSquare &square = squares[wide * row + column];
    const int32_t kind = square.kind;
    if (kind < 0) {
        if (shown_kind < 0) square.look = 0;
        return;
    }
    if (kind >= kind_count || !kinds[kind].is_there) return;
    void *const fence = other<FENCE>(&kinds[kind], 4);
    const auto edge = [&](int32_t right, int32_t far_off, uint32_t bit) { return is_other(column + right, row + far_off, kind) ? bit : 0; };
    const uint32_t sides = edge(-1, 0, LEFT_SIDE) | edge(1, 0, RIGHT_SIDE) | edge(0, -1, NEAR_SIDE) | edge(0, 1, FAR_SIDE);
    const uint32_t corners = edge(-1, 1, FAR_LEFT) | edge(1, 1, FAR_RIGHT) | edge(1, -1, NEAR_RIGHT) | edge(-1, -1, NEAR_LEFT);
    union { uint8_t codes[12]; uint32_t all; } pieces = {};
    int32_t count = 0;
    const auto needed = [&](uint8_t code) { pieces.codes[count++] = code; };
    bool is_at_a_way = false;
    if (sides) {
        enum : uint32_t { DESIGN = 0x50, HIGH = 0x58 };
        const uint32_t free = ~square.ways & sides & ALL_SIDES;
        const uint8_t ways = ways_to(column, row, in(in<void *>(fence, DESIGN), HIGH), free);
        const uint16_t two = at<const uint16_t>(SidesSeen::FOR_SIDES + (free & ~ways) * 2);
        if ((uint8_t)two) needed((uint8_t)two);
        if (two >> 8) needed(two >> 8);
        if (ways & LEFT_SIDE) needed(AT_A_WAY);
        if (ways & RIGHT_SIDE) needed(AT_A_WAY + 2);
        if (ways & FAR_SIDE) needed(AT_A_WAY + 1);
        if (ways & NEAR_SIDE) needed(AT_A_WAY + 3);
        is_at_a_way = ways != 0;
        for (int32_t i = 0; i < count; i++)
            if (SidesSeen::of(pieces.codes[i]) & ALL_SIDES & ~corners) pieces.codes[i] |= STEPPED;
    }
    // a post where only a corner is open
    static constexpr uint8_t BESIDE[] = {LEFT_SIDE | FAR_SIDE, FAR_SIDE | RIGHT_SIDE, RIGHT_SIDE | NEAR_SIDE, NEAR_SIDE | LEFT_SIDE};
    for (uint32_t i = 0; i < 4; i++)
        if ((corners >> i & 1) && !(sides & BESIDE[i])) needed((uint8_t)(CORNER_POST + i));
    if (count) {
        uint16_t looked_at = 0;
        for (int32_t i = 0; i < count; i++) looked_at |= SidesSeen::of(pieces.codes[i]);
        const uint16_t steps = steps_at(land, (uint8_t)column, (uint8_t)row, looked_at);
        for (int32_t i = 0; i < count; i++) {
            uint8_t &code = pieces.codes[i];
            code = SidesSeen::of(code) & steps ? code | STEPPED : code & ~STEPPED;
            if ((code & STEPPED) && (code & FORM) == CORNER_POST) code = 0;
        }
        int32_t left = 0;
        for (int32_t i = 0; i < count; i++)
            if (pieces.codes[i]) pieces.codes[left++] = pieces.codes[i];
        count = left;
    }
    if (square.look) {
        if (count <= 0 && shown_kind < 0) square.look = 0;
        for (int32_t i = 0; i < count; i++) {
            uint8_t &code = pieces.codes[i];
            if ((code & FORM) == STRAIGHT) {
                if (square.look == 1) code = (code & ~LOOK) | ONE_LOOK;
                else if (square.look == 2) code = (code & ~LOOK) | OTHER_LOOK;
            } else if (shown_kind < 0) square.look = 0;
        }
    }
    enum : uint32_t { THING = 0x30, THING_MATRIX = 0x60 };
    if (*(const uint32_t *)square.codes == pieces.all && !kinds[square.kind].is_made_anew && !is_at_a_way) {   // as they stand already, but the land may have changed
        for (int32_t i = 0; i < square.count; i++) {
            if (!square.pieces[i]) continue;
            const uint8_t code = pieces.codes[i];
            Matrix matrix;
            placed(matrix, model_of(fence, code), column, row, code);
            void *const thing = in<void *>(square.pieces[i], THING);
            if (is_moved(matrix, in<Matrix>(thing, THING_MATRIX))) {
                const int32_t which = bent_as(code, matrix);
                if (which >= 0) bent(thing, bend(which), this);
                else bent(thing, nullptr, nullptr);
                tell(0x869400, in<void *>(square.pieces[i], THING), &matrix);
                of(0x86d880, square.pieces[i]);
            }
            shown_as_tried(in<void *>(square.pieces[i], THING), is_shown(square));
        }
        return;
    }
    tell(0xb9be60, this, &square);
    *(uint32_t *)square.codes = pieces.all;
    if (square.pieces) freed(square.pieces), square.pieces = nullptr;
    if (count) square.pieces = (void **)room_for_many((uint32_t)count * 4);
    square.count = count;
    for (int32_t i = 0; i < count; i++) {
        square.pieces[i] = nullptr;
        const uint8_t code = pieces.codes[i];
        void *const model = code ? model_of(fence, code) : nullptr;
        if (!model) continue;
        const int32_t look = (code & LOOK) == ONE_LOOK ? 2 : (code & LOOK) == OTHER_LOOK ? 3 : code & STEPPED ? 1 : 0;
        enum : uint32_t { TIMES_USED = 0x108, THING_SIZE = 0x190, PIECE_SIZE = 0x98, UNKNOWN = 0x48, LOOKS = 0x50, LOOK_KINDS = 0x54, DESIGN = 0x50, HIGH = 0x58 };
        in(fence, TIMES_USED)++;
        tell(0x8826f0, model, 1u);
        Matrix matrix;
        placed(matrix, model, column, row, code);
        const Place nothing = {0, 0, 0};
        void *thing = nullptr;
        if (void *const room = memory(THING_SIZE)) {
            void *const its = kind_of_model(model);
            const uint32_t *const looks = in<const uint32_t *>(its, LOOK_KINDS);
            thing = tell<void *>(0x86d5e0, room, look < in<int32_t>(its, LOOKS) ? looks[look] : looks[0], in(its, UNKNOWN), &matrix, (uint32_t)(code & TURN), &nothing, &nothing, 0u, 0u, 0u, 0u, 0u);
        }
        if (is_shown(square)) shown_as_tried(thing, true);
        const int32_t which = bent_as(code, matrix);
        if (which >= 0) bent(thing, bend(which), this);
        void *const room = memory(PIECE_SIZE);
        void *const piece = room ? tell<void *>(0xba05d0, room, thing, 0u, column, row, (uint32_t)code, in(in<void *>(fence, DESIGN), HIGH)) : nullptr;
        square.pieces[i] = piece;
    }
}
void __fastcall paths_edged(Paths *self, uint32_t, int32_t left, int32_t near_end, int32_t right, int32_t far_end) {
    g_repeats_zzzzzzzzzf++;
    enum : uint32_t { MAP_OF_ALL = 0x1310ef8, CHANGED = 0x874cf0 };
    left = left < 0 ? 0 : left, near_end = near_end < 0 ? 0 : near_end;
    right = right > self->wide - 1 ? self->wide - 1 : right, far_end = far_end > self->deep - 1 ? self->deep - 1 : far_end;
    const LandHeights &land = *in<const LandHeights *>(land_there(), ITS_GRID);
    for (int32_t column = left; column <= right; column++)
        for (int32_t row = near_end; row <= far_end; row++) self->edged(column, row, land);
    tell(CHANGED, at<void *>(MAP_OF_ALL), left, near_end, right + 1, far_end + 1);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xba0b40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x23, 0xaa, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZF::PathsEdged", 0xba0b40, first_0xba0b40, (&paths_edged), &g_repeats_zzzzzzzzzf);
