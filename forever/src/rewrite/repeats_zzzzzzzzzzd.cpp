// More of the larger ones: what a part covers kept as a picture, paths that fit and the tool that places them, windows put beside each other, rows of a
// show dragged, a scroll bar's filler, the land's corners evened, sprays along a pool's edge.
#include "card_buffers.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzd;

// ---- what some of the below share ----
uint8_t *land_known_grid() { return in<uint8_t *>(land_there(), ITS_GRID); }
Exact cell_of(float where) { return below(where); }
// the nearest line of the land's squares, counted from its edge
float on_line(float where, float edge, float apart) {
    const float lines = kept(((Exact)where - edge) / apart + 0.5f);
    return kept((Exact)whole(below(lines)) * apart + edge);
}

// ---- 0x80ef60 ----
// A line half way between two numbers, one of those of its kind, which are kept in order: the one already near there, or a new one.
struct KeptLine { uint32_t kind; float at; uint32_t unknown[4]; };
struct KeptLines { KeptLine **all; int32_t many, room; };
enum LineKind : uint32_t { ALONG_LAND = 0, UPWARDS = 1, ACROSS_LAND = 2 };
KeptLine *__thiscall line_kept(uint8_t *self, uint32_t kind, float from, float to) {
    g_repeats_zzzzzzzzzzd++;
    enum : uint32_t { LINES = 0x10 };
    enum : int32_t { ROOM_AT_FIRST = 0x40 };
    KeptLines &lines = in<KeptLines>(self, LINES + kind * sizeof(KeptLines));
    float there = kept(((Exact)from + to) * 0.5f);
    if (kind == ALONG_LAND || kind == ACROSS_LAND) {
        uint8_t *const grid = land_known_grid();
        there = kind == ALONG_LAND ? on_line(there, in<float>(grid, FRONT), in<float>(grid, DEEP)) : on_line(there, in<float>(grid, LEFT), in<float>(grid, WIDE));
    } else if (kind == UPWARDS) there = kept((Exact)whole(below(kept((Exact)there + 0.5f))));
    int32_t first = 0;
    for (int32_t last = lines.many - 1; first <= last;) {
        const int32_t middle = first + (last - first) / 2;
        KeptLine *const line = lines.all[middle];
        if (__builtin_fabsl((Exact)there - line->at) < 0.1f) return line;
        if (there > line->at) first = middle + 1;
        else last = middle - 1;
    }
    KeptLine *const made = (KeptLine *)memory(sizeof(KeptLine));
    *made = {kind, there, {}};
    if (lines.many >= lines.room) {
        const int32_t room = lines.many > 0 ? lines.many * 2 : ROOM_AT_FIRST;
        KeptLine **const before = lines.all;
        lines.all = (KeptLine **)room_for_many((uint32_t)room * sizeof(KeptLine *));
        for (int32_t i = 0; i < first; i++) lines.all[i] = before[i];
        for (int32_t i = first; i < lines.many; i++) lines.all[i + 1] = before[i];
        freed(before);
        lines.room = room;
    } else {
        for (int32_t i = lines.many; i > first; i--) lines.all[i] = lines.all[i - 1];
    }
    lines.all[first] = made;
    lines.many++;
    return made;
}

// ---- 0x8dbd00 ----
// How high the land is at the corners of each square of an area: each corner the middle of what the squares that meet there have for it.
struct LandSquare { float corners[4]; uint32_t unknown[2]; };   // (front left, front right, back left, back right)
struct LandGrid { uint32_t unknown; uint8_t across, along, unknown6[0x1e]; LandSquare *squares; };
static_assert(__builtin_offsetof(LandGrid, squares) == 0x24);
struct LandArea { LandGrid *land; uint8_t left, front, right, back; float (*heights)[4]; };
void __stdcall corners_evened(const LandArea *area) {
    g_repeats_zzzzzzzzzzd++;
    enum : uint32_t { FRONT_LEFT, FRONT_RIGHT, BACK_LEFT, BACK_RIGHT };
    float(*to)[4] = area->heights;
    for (uint8_t row = area->front; row <= area->back; row++)
        for (uint8_t column = area->left; column <= area->right; column++) {
            const LandGrid &land = *area->land;
            float sums[4], many[4];
            const auto square = [&](int32_t across, int32_t along) -> const LandSquare & { return land.squares[(row + along) * land.across + column + across]; };
            const auto meets = [&](uint32_t corner, const LandSquare &its, uint32_t its_corner) {
                sums[corner] = kept((Exact)sums[corner] + its.corners[its_corner]);
                many[corner] = kept((Exact)many[corner] + 1.0f);
            };
            memcpy(sums, square(0, 0).corners, sizeof(sums));
            for (float &one : many) one = 1;
            const bool has_left = column > 0, has_right = column < land.across - 1, has_front = row > 0, has_back = row < land.along - 1;
            if (has_left) meets(FRONT_LEFT, square(-1, 0), FRONT_RIGHT), meets(BACK_LEFT, square(-1, 0), BACK_RIGHT);
            if (has_right) meets(FRONT_RIGHT, square(1, 0), FRONT_LEFT), meets(BACK_RIGHT, square(1, 0), BACK_LEFT);
            if (has_front) meets(FRONT_LEFT, square(0, -1), BACK_LEFT), meets(FRONT_RIGHT, square(0, -1), BACK_RIGHT);
            if (has_back) meets(BACK_LEFT, square(0, 1), FRONT_LEFT), meets(BACK_RIGHT, square(0, 1), FRONT_RIGHT);
            if (has_left && has_front) meets(FRONT_LEFT, square(-1, -1), BACK_RIGHT);
            if (has_right && has_front) meets(FRONT_RIGHT, square(1, -1), BACK_LEFT);
            if (has_left && has_back) meets(BACK_LEFT, square(-1, 1), FRONT_RIGHT);
            if (has_right && has_back) meets(BACK_RIGHT, square(1, 1), FRONT_LEFT);
            for (uint32_t i = 0; i < 4; i++) (*to)[i] = (float)((Exact)sums[i] / many[i]);
            to++;
        }
}

// ---- 0x7e45c0 ----
// A thing held by a bone of another: shown where the bone is now, or hidden while there is nothing to hold it.
// one of the numbers of two poses put together, what is added in the order of the four digits
Exact put_together(const Matrix &one, const Matrix &other, uint32_t row, uint32_t column, uint32_t order) {
    const auto product = [&](uint32_t k) { return (Exact)one[row * 4 + k] * other[k * 4 + column]; };
    return ((product(order / 1000) + product(order / 100 % 10)) + product(order / 10 % 10)) + product(order % 10);
}
void __thiscall bone_followed(uint8_t *self, void *when) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { POSE = 0x10, HOLDER = 0xa4, BONE = 0xa8, IS_HELD = 0xac, IS_POSE_ITSELF = 0xb8, SHOWN = 0xbc };
    enum : uint32_t { HOLDER_HOW = 0x14, HOLDER_IS_SHOWN = 1, HOLDER_POSE = 0x60, SHOWN_HOW = 0xc, IS_HIDDEN = 1 };
    const auto holder = [&] { return in<uint8_t *>(self, HOLDER); };
    if (in(self, IS_HELD)) tell(0x868000, holder(), when);
    if (!in(self, IS_HELD)) {
        if (holder()[HOLDER_HOW] & HOLDER_IS_SHOWN) tell(0x861050, holder(), 0u);
        in(in<void *>(self, SHOWN), SHOWN_HOW) |= IS_HIDDEN;
        return;
    }
    if (!(holder()[HOLDER_HOW] & HOLDER_IS_SHOWN)) tell(0x861050, holder(), 1u);
    in(in<void *>(self, SHOWN), SHOWN_HOW) &= ~IS_HIDDEN;
    const Matrix &bone = *in<const Matrix *>(self, BONE);
    Matrix &pose = in<Matrix>(self, POSE);
    if (self[IS_POSE_ITSELF]) {
        for (uint32_t i = 0; i < 16; i++) pose.all[i] = bone.all[i];
        return;
    }
    static const uint16_t ORDERS[4][4] = {{321, 2103, 132, 1032}, {1302, 3210, 3201, 321}, {1302, 3210, 3201, 321}, {1302, 3210, 3021, 321}};
    Matrix its;
    for (uint32_t i = 0; i < 16; i++) its[i] = (float)put_together(bone, in<const Matrix>(holder(), HOLDER_POSE), i / 4, i % 4, ORDERS[i / 4][i % 4]);
    pose = its;
}

// ---- 0x5a85b0 ----
// A pose put to one of a ride's places: moved along its own third direction to where that place is, seen from it.
void __thiscall pose_levelled(uint8_t *self, uint32_t which, const Matrix *from, Matrix *to) {
    g_repeats_zzzzzzzzzzd++;
    enum : uint32_t { KIND = 0x38c, WITHOUT_TRAINS = 0xf, PLACES = 0x3d0 };
    struct TrainPlace { uint32_t train, car, where, unknown[7]; };
    static_assert(sizeof(TrainPlace) == 0x28);
    Matrix room;
    const Matrix *there;
    if (in(self, KIND) == WITHOUT_TRAINS) there = ((const Matrix *(__fastcall *)(Matrix *, void *, uint32_t))0x4c5460)(&room, self, which);
    else {
        const TrainPlace &place = in<const TrainPlace *>(self, PLACES)[which];
        const uint32_t where = place.where, car = place.car;
        there = tell<const Matrix *>(0x50e6a0, tell<void *>(0x561240, tell<void *>(0x5a7300, self, place.train), car), &room, where);
    }
    float stands[4];
    memcpy(stands, &there->all[12], sizeof(stands));
    Matrix back = *from;
    of(0xc1fc30, &back);
    Exact moved[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    moved[3][2] = (((Exact)back[14] * stands[3] + (Exact)back[10] * stands[2]) + (Exact)back[6] * stands[1]) + (Exact)back[2] * stands[0];
    Matrix its;
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t k = 0; k < 4; k++) {
            Exact all = moved[row][row] * (*from)[row * 4 + k];
            for (uint32_t i = 0; i < 4; i++)
                if (i != row) all = all + moved[row][i] * (*from)[i * 4 + k];
            its[row * 4 + k] = (float)all;
        }
    *to = its;
}

// ---- 0xcdca90 ----
// Whether anything of an opening is left to be seen once one of the pieces in a cell has cut it: its corners and the planes around it are
// put where the cutting takes them from, then cut by each face of the piece.
struct Corner4 { float x, y, z, unknown; };
struct Face { float across[3], unknown; };
struct CutPiece { uint32_t unknown[4]; int32_t many; const Face *faces; const float *distances; uint32_t unknown_too; };
static_assert(sizeof(CutPiece) == 0x20);
uint8_t __thiscall seen_through_pieces(uint8_t *self, const Matrix *pose, uint32_t kind, int32_t across, int32_t along, const Corner4 *corners, const uint32_t *planes, int32_t corners_many, int32_t planes_many) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { OF = 4, PIECES = 0x6c, MANY = 0x7c, LISTS = 0x88 };
    enum : uint32_t { CUT_MANY = 0x12dffe0, CUT_PLANES_MANY = 0x12dffe4, CUT_CORNERS = 0x12dfff0, CUT_PLANES = 0x12c7fe0, MARGIN = 0x10f45d8, ACROSS_MANY = 0x10 };
    enum : int32_t { LEAST = 3 };   // (corners of anything that can be seen)
    const int32_t cell = in<int32_t>(in<void *>(in<void *>(self, OF), 4), ACROSS_MANY) * along + across;
    for (int32_t i = 0; i < in<const int32_t *>(self, MANY + kind * 4)[cell]; i++) {
        const CutPiece &piece = in<const CutPiece *>(self, PIECES + kind * 4)[in<const int32_t *const *>(self, LISTS + kind * 4)[cell][i]];
        at<int32_t>(CUT_MANY) = corners_many, at<int32_t>(CUT_PLANES_MANY) = planes_many;
        for (int32_t k = 0; k < corners_many; k++) memcpy(&at<Corner4[]>(CUT_CORNERS)[k], &corners[k], 3 * sizeof(float));
        for (int32_t k = 0; k < planes_many; k++) at<uint32_t[]>(CUT_PLANES)[k] = planes[k];
        for (int32_t k = 0; k < piece.many; k++) {
            const Matrix &m = *pose;
            const Exact far_off = -(Exact)piece.distances[k];
            const float(&n)[3] = piece.faces[k].across;
            const Exact x = far_off * n[0], y = far_off * n[1], z = far_off * n[2];
            const float on_x = kept(((y * m[4] + x * m[0]) + z * m[8]) + m[12]), on_y = kept(((y * m[5] + z * m[9]) + x * m[1]) + m[13]);
            const Exact on_z = ((x * m[2] + y * m[6]) + z * m[10]) + m[14];
            float turned[4];
            turned[0] = kept((((Exact)n[1] * m[4] + (Exact)n[0] * m[0]) + (Exact)n[2] * m[8]) + (Exact)m[12] * 0.0f);
            turned[1] = kept((((Exact)n[2] * m[9] + (Exact)n[1] * m[5]) + (Exact)n[0] * m[1]) + (Exact)m[13] * 0.0f);
            const Exact turned_z = (((Exact)n[0] * m[2] + (Exact)n[2] * m[10]) + (Exact)n[1] * m[6]) + (Exact)m[14] * 0.0f;
            turned[2] = (float)turned_z;
            tell(0x466b30, turned, (float)(-((turned_z * on_z + (Exact)turned[1] * on_y) + (Exact)turned[0] * on_x) - at<float>(MARGIN)));
            if (at<int32_t>(CUT_MANY) < LEAST) break;
        }
        if (at<int32_t>(CUT_MANY) >= LEAST) return 1;
    }
    return 0;
}

// ---- 0x9e4e60 ----
// A picture on a flat plate in the park: its middle, half its width and half its height as places, drawn as two triangles.
void __fastcall plate_drawn(uint32_t, uint32_t, const Place *middle, const uint32_t *colour, const Place *across, const Place *upwards, const uint32_t *part, void *picture) {
    g_repeats_zzzzzzzzzzd++;
    struct Plate { float x, y, z; uint32_t colour, u, v; };
    enum : uint32_t { CORNERS = 4, NUMBERS = 6, PLATE_FORMAT = 0x1201, SETTINGS = 0x13d0e34, PICTURE = 0xac, SHOWS_IT = 0x44 };
    enum Part : uint32_t { LEFT_PART, TOP_PART, RIGHT_PART, BOTTOM_PART };
    void *const vertices = card_vertices(CORNERS, PLATE_FORMAT);
    Plate *const plate = card_opened<Plate>(vertices, CORNERS);
    if (plate) {
        for (uint32_t i = 0; i < CORNERS; i++) {
            const bool is_right = i & 1, is_low = i >= 2;
            const auto aside = [&](float from, float by) { return is_right ? (Exact)from + by : (Exact)from - by; };
            const auto up = [&](Exact from, float by) { return is_low ? from - by : from + by; };
            plate[i].x = (float)up(aside(middle->x, across->x), upwards->x);
            plate[i].y = (float)up(kept(aside(middle->y, across->y)), upwards->y);
            plate[i].z = (float)up(kept(aside(middle->z, across->z)), upwards->z);
            plate[i].colour = *colour;
            plate[i].u = part[is_right ? RIGHT_PART : LEFT_PART], plate[i].v = part[is_low ? TOP_PART : BOTTOM_PART];
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(NUMBERS);
    uint16_t *const order = card_opened<uint16_t>(numbers, NUMBERS);
    if (order) {
        static const uint16_t BOTH[NUMBERS] = {0, 1, 2, 2, 1, 3};
        memcpy(order, BOTH, sizeof(BOTH));
        card_closed(numbers);
    }
    if (plate && order) {
        void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, NUMBERS, 0, CORNERS, 0, 0, 0, 0);
        not_moved();
        ask(at<void *>(SCREEN), PICTURE, picture, at(SETTINGS));
        ask(at<void *>(SCREEN), SHOWS_IT, drawn);
        if (!--in<uint16_t>(drawn, 4)) ask(drawn, 4);
    }
    card_dropped(vertices);
    card_dropped(numbers);
}

// ---- 0x678f10 ----
// Windows put one after the other from a place on, to a side of it: how wide and high they are is as given, the most of any of them, or each's own.
struct Spot2 { float x, y; };
struct WindowRow { WindowRow *next, *before; uint8_t *its; };
enum RowHow : uint32_t {
    ENDS_THERE = 4, STARTS_THERE = 8, TO_THE_RIGHT = 1,   // (4: its bottom or its right is at the place; 8: below it)
    WIDTH_HOW = 0x60, WIDEST = 0x40, OWN_WIDTH = 0x60, HEIGHT_HOW = 0x180, HIGHEST = 0x100, OWN_HEIGHT = 0x180
};
bool is_to_place(uint8_t *window) {   // (shown, and not of a kind that says no)
    enum : uint32_t { HOW = 0x94, IS_THERE = 1, MAY_BE_LEFT_OUT = 0x12f81fc };
    if (!(window[HOW] & IS_THERE)) return false;
    uint8_t *const part = part_in(window, MAY_BE_LEFT_OUT);
    return !part || ask<uint8_t>(part, 0);
}
template <class F> void each_to_place(WindowRow *from, WindowRow *to, F f) {
    for (WindowRow *row = from; row != to;) {
        if (row->its && is_to_place(row->its)) f(row->its);
        WindowRow *const next = row->next;
        row = next->next ? next : nullptr;
    }
}
template <class F> float most_of(WindowRow *from, WindowRow *to, F size) {
    float most = 0;
    each_to_place(from, to, [&](uint8_t *window) {
        const Exact its = size(window);
        if (its > most) most = kept(its);
    });
    return most;
}
Spot2 *__thiscall row_placed(uint8_t *self, Spot2 *size, const Spot2 *from, const Spot2 *given, WindowRow *first, WindowRow *last, uint32_t how) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { HOW_EACH = 0xf4, APART_ACROSS = 0x11c, APART_DOWN = 0x120 };
    enum : uint32_t { SIDEWAYS = 3, CORNER = 0xc, DIRECTION = 0xf };
    float across = given->x, down = given->y;
    if (!(how & SIDEWAYS)) {
        if ((how & WIDTH_HOW) == WIDEST) across = most_of(first, last, wide);
    } else if ((how & HEIGHT_HOW) == HIGHEST) down = most_of(first, last, high);
    float x = from->x, y = from->y;
    each_to_place(first, last, [&](uint8_t *window) {
        const uint32_t each = in(self, HOW_EACH);
        if ((each & WIDTH_HOW) == OWN_WIDTH) across = kept(wide(window));
        if ((each & HEIGHT_HOW) == OWN_HEIGHT) down = kept(high(window));
        const float its_wide = kept(wide(window)), its_high = kept(high(window));
        const uint32_t corner = how & CORNER;
        const Exact left = corner & ENDS_THERE ? (Exact)x - its_wide : x, top = corner & STARTS_THERE ? y : (Exact)y - its_high;
        put(window, left, top, left + its_wide, top + its_high);
        switch (how & DIRECTION) {
        case 0:
        case ENDS_THERE: y = kept(((Exact)y - down) - in<float>(self, APART_DOWN)); break;
        case STARTS_THERE:
        case STARTS_THERE | ENDS_THERE: y = kept(((Exact)y + in<float>(self, APART_DOWN)) + down); break;
        case TO_THE_RIGHT:
        case TO_THE_RIGHT | STARTS_THERE: x = kept(((Exact)x + in<float>(self, APART_ACROSS)) + across); break;
        case TO_THE_RIGHT | ENDS_THERE:
        case TO_THE_RIGHT | ENDS_THERE | STARTS_THERE: x = kept(((Exact)x - across) - in<float>(self, APART_ACROSS)); break;
        }
    });
    size->x = across, size->y = down;
    return size;
}

// ---- 0x6b17b0 ----
// A window opened beside what it belongs to (a list below its button, say), wholly on the page.
enum Beside : uint32_t { SIDE = 7, IS_BELOW = 0, IS_ABOVE = 1, IS_LEFT = 2, IS_RIGHT = 3, IS_RIGHT_OF_MIDDLE = 4, LINED_UP = 0x1f, IS_ONLY_MOVED = 0x100 };
void __thiscall window_opened_by(uint8_t *listens, uint8_t *by) {
    g_repeats_zzzzzzzzzzd++;
    enum : uint32_t { LISTENS = 4, HOW = 0x140, WHERE_ON_PAGE = 0x6adb60, PUT_INTO = 0x6b1330, LAST_IN = 4 };
    uint8_t *const self = listens - LISTENS;
    const float its_high = kept(high(self)), its_wide = kept(wide(self));
    Rect there;
    tell(WHERE_ON_PAGE, by, &there);
    float y = in<float>(self, Y0);
    Exact x = in<float>(self, X0);
    const uint32_t how = in(by, HOW);
    switch (how & SIDE) {
    case IS_BELOW: y = there.bottom; break;
    case IS_ABOVE: y = kept((Exact)there.top - its_high); break;
    case IS_LEFT: x = (Exact)there.left - its_wide; break;
    case IS_RIGHT: x = there.right; break;
    case IS_RIGHT_OF_MIDDLE:
        y = kept((there.bottom - ((Exact)there.bottom - there.top) * 0.5f) - 6.0f);
        x = there.right;
        break;
    }
    switch ((how & LINED_UP) >> 1) {
    case 0: x = there.left; break;
    case 1: y = kept((Exact)there.bottom - its_high); break;
    case 4: x = (Exact)there.right - its_wide; break;
    case 5: y = there.top; break;
    case 8: x = (((Exact)there.right + there.left) - its_wide) * 0.5f; break;
    case 9: y = kept((((Exact)there.bottom + there.top) - its_high) * 0.5f); break;
    }
    if (y < 0) y = 0;
    uint8_t *const page = at<uint8_t *>(PAGE);
    if ((Exact)y + its_high > high(page)) y = kept(high(page) - its_high);
    if (x + its_wide > wide(page)) x = wide(page) - its_wide;
    if (x < 0) x = 0;
    if (how & IS_ONLY_MOVED) {
        put(self, x, y, wide(self) + x, high(self) + y);
        shown(self);
        return;
    }
    put(self, x, y, wide(self) + x, (Exact)y + kept(high(self)));
    tell(PUT_INTO, self, (uint32_t)LAST_IN, page);
}

// ---- 0x99e490 ----
// A firework dragged over the rows of a show: put where the pointer is, in the nearest row that is free, or back where it came from when none is.
void __thiscall row_dragged(uint8_t *listens, const Spot2 *by) {
    g_repeats_zzzzzzzzzzd++;
    enum : uint32_t { LISTENS = 0xd4, DRAWN_X = 0x28, DRAWN_Y = 0x2c, HELD = 0x1c, SHOW = 0x20 };
    enum : uint32_t { BY_X = 0xf8, BY_Y = 0xfc, ITS_WINDOW = 0x18c, LENGTH = 0x194, ON_LINE = 0x99c2a0, IS_FREE = 0x99c360, PUT_INTO = 0x6b1330, LAST_ABOVE = 6, ROW_HIGH = 0x13413b0 };
    enum : uint32_t { MOVED_X = 0x8c, MOVED_Y = 0x90, LOOK = 0xdc, LOOK_X = 0xd4, LOOK_Y = 0xd8 };
    uint8_t *const self = listens - LISTENS;
    const auto held = [&] { return in<uint8_t *>(listens, HELD); };
    const auto firework = [&] { return in<uint8_t *>(held(), 4); };
    const auto its_window = [&] { return in<uint8_t *>(firework(), ITS_WINDOW); };
    Spot2 there, pointed = {kept((Exact)in<float>(listens, DRAWN_X) + in<float>((void *)by, BY_X)), kept((Exact)in<float>(listens, DRAWN_Y) + in<float>((void *)by, BY_Y))};
    tell(ON_LINE, self, &there, &pointed);
    const int32_t length = in<int32_t>(firework(), LENGTH);
    const bool is_too_long = length >= of<int32_t>(0x989080, in<void *>(listens, SHOW));
    const bool has_first = !of<uint32_t>(0x98a670, in<void *>(listens, SHOW)) || is_too_long;
    float free_from;
    const auto is_free = [&](int32_t row) { return tell<uint8_t>(IS_FREE, self, row, there.x, held(), &free_from) != 0; };
    const float rows = kept(1.0f / (Exact)at<float>(ROW_HIGH));
    const int32_t was = whole(below(kept((Exact)rows * in<float>(its_window(), Y0)))), wanted = whole(below(kept((Exact)rows * there.y)));
    int32_t row = wanted;
    while (((wanted >= row && row >= was) || (was >= row && row >= wanted)) && !is_free(row)) row += was > wanted ? 1 : -1;
    const int32_t first = has_first ? 0 : 1;
    row = row < first ? first : row;
    const bool goes = is_free(row);
    uint8_t *window;
    if (is_too_long) row = 0;
    if (is_too_long || goes) {
        tell(PUT_INTO, its_window(), (uint32_t)LAST_ABOVE, self);
        window = its_window();
        const Exact y = (Exact)row * at<float>(ROW_HIGH);
        put(window, there.x, y, wide(window) + there.x, high(window) + y);
    } else {
        is_free(was);
        window = its_window();
        const Exact y = (Exact)was * at<float>(ROW_HIGH);
        put(window, free_from, y, wide(window) + free_from, high(window) + y);
    }
    // what is seen of the rows follows it
    const float before_x = in<float>(self, MOVED_X), before_y = in<float>(self, MOVED_Y);
    float &y = in<float>(self, MOVED_Y);
    window = its_window();
    if ((Exact)y + in<float>(window, Y0) < 16.0f) y = kept((Exact)16.0f - in<float>(window, Y0));
    else if (high(self) < (Exact)y + in<float>(window, Y1)) y = kept(high(self) - in<float>(window, Y1));
    const auto by_x = [&] { return (Exact)before_x - in<float>(self, MOVED_X); };
    const auto by_y = [&] { return (Exact)before_y - in<float>(self, MOVED_Y); };
    const Exact down = by_y();
    in<float>(listens, DRAWN_X) = kept(by_x() + in<float>(listens, DRAWN_X));
    in<float>(listens, DRAWN_Y) = kept(down + in<float>(listens, DRAWN_Y));
    if (before_x == in<float>(self, MOVED_X) && before_y == in<float>(self, MOVED_Y)) return;
    uint8_t *const look = in<uint8_t *>(at<void *>(PAGE), LOOK);
    const float look_x = kept((Exact)in<float>(look, X0) - in<float>(look, LOOK_X));
    const Spot2 moved = {kept(look_x - by_x()), kept(((Exact)in<float>(look, Y0) - in<float>(look, LOOK_Y)) - by_y())};
    tell(0x690b70, look, &moved, 0u);
}

// ---- 0xc66dd0 ----
// A scroll bar where it is told to be: its filler drawn over the whole of it and its handle where what it scrolls is, then what it scrolls moved.
void __thiscall scroll_placed(uint8_t *self, const Rect *given) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { IS_NEW = 0x12, HOW = 0x1c, NEW_POSE = 0x30, HANDLE = 0xd0, BAR_WIDE = 0xd8, SEEN = 0xdc, SCROLLED = 0xe0, COLOUR = 0xe4, ALL_OF_IT = 0x6c, PLACED = 0x68 };
    enum : uint32_t { IS_HIDDEN = 0x80000, HIDES_BAR = 0x8000, FILLER_MADE = 0xc66d30, FILLER_DRAWN = 0xc62670, FILLER_ENDED = 0xc66010, SEEN_SET = 0xc5e3c0, GUI = 0x13e6d00, WAITS = 0x9c };
    enum : uint32_t { GUI_DEVICE = 0x108, GUI_CHOSEN = 0x190, GUI_TIME = 0x19c };
    Rect its = *given;
    if (in(self, HOW) & IS_HIDDEN) return;
    const auto its_high = [&] { return (Exact)given->bottom - given->top; };
    const auto all_of_it = [&](const Rect &in_what) {
        Rect room;
        const Rect *const all = ask<const Rect *>(self, ALL_OF_IT, &room, &in_what);
        return kept((Exact)all->bottom - all->top);
    };
    const auto has_no_bar = [&] { return (in(self, HOW) & HIDES_BAR) != 0; };
    float all_high = all_of_it(*given);
    const float fits = kept(its_high() / all_high), share = fits > 1 ? 1 : fits;
    if (!(share < 0.999f) && has_no_bar()) tell(SEEN_SET, self, 1.0f);
    else {
        uint32_t filler[0x2e];
        {
            const Text name(wide_text("scroll filler"));
            tell(FILLER_MADE, filler, &name.block, in(self, COLOUR), 1.0f);
        }
        its.right = kept((Exact)its.right + -(Exact)in<float>(self, BAR_WIDE));
        all_high = all_of_it(its);
        tell(SEEN_SET, self, (float)(its_high() / all_high));
        its.left = its.right;
        its.right = kept((Exact)its.right + in<float>(self, BAR_WIDE));
        tell(FILLER_DRAWN, filler, &its);
        float dot[2];
        ask(ask<void *>(in<void *>(at<void *>(GUI), GUI_DEVICE), 0xcc), 0x10, dot);
        for (float &one : dot) one = kept(1.0f / (Exact)one);
        const float bar_high = kept((Exact)its.bottom - its.top);
        const float top = (float)(((Exact)its.bottom + dot[1]) - ((Exact)in<float>(self, SEEN) + in<float>(self, SCROLLED)) * bar_high);
        its.bottom = (float)(((Exact)its.bottom - dot[1]) - its_high() * in<float>(self, SCROLLED));
        its.top = top;
        its.left = kept((Exact)its.left + dot[0]);
        its.right = kept((Exact)its.right - dot[0]);
        uint8_t *const gui = at<uint8_t *>(GUI);
        if (self == in<uint8_t *>(gui, GUI_CHOSEN)) {   // (it swells while it is chosen)
            const Exact swells = ((sine((Exact)in<float>(gui, GUI_TIME) * 16.0f) + 1.0f) * in<float>(self, BAR_WIDE)) * 0.125f;
            its.left = kept((Exact)its.left + swells);
            its.right = kept((Exact)its.right - swells);
        }
        in<uint8_t *>(self, HANDLE)[WAITS] = 0;
        ask(in<void *>(self, HANDLE), PLACED, &its);
        of(FILLER_ENDED, filler);
    }
    tell(0xbe7450, &its, given);
    if (share < 0.999 || !has_no_bar()) its.right = kept(-(Exact)in<float>(self, BAR_WIDE) + its.right);
    Rect room;
    const Rect *const seen = tell<const Rect *>(0xbe7470, &its, &room, given);
    if (!(seen->left < seen->right) || !(seen->top < seen->bottom)) return;
    const float below_it = kept((Exact)all_high * in<float>(self, SCROLLED) + its.bottom);
    const Spot2 starts = {its.left, below_it};
    const Exact across = (Exact)its.right - its.left, down = (Exact)its.bottom - its.top;
    const Rect within = {-starts.x, (float)(-down - below_it), (float)(across - starts.x), -below_it};
    tell(0xc62700, self, &starts, &within);
    tell(0xc62290, self, &within);
    if (self[IS_NEW]) {
        tell(0xc5e270, at<void *>(GUI), self + NEW_POSE);
        self[IS_NEW] = 0;
    }
}

// ---- 0xa8a6c0 ----
// What something made of several others is like: each's own numbers by how much of it there is, its name that of the largest when it has none.
struct Parts { const int32_t *many; int32_t count; };
struct Limits { float least, usual, most; };
struct Steps { float step, usual; };
void __thiscall mixed_from(uint8_t *self, const Parts *parts) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { PRICE = 0x4c, SUM_A = 0x50, SUM_B = 0x54, FIRST = 0x58, SECOND = 0x5c, THIRD = 0x60, FOURTH = 0x64, NAME = 0x68, SIZE = 0x6c, SUM_C = 0xdc };
    enum : uint32_t { KINDS = 0x13cdfe4, KIND_AT = 0xaa0250, MADE_OF = 0xa893b0, NAME_MADE = 0xa8a040, NAMED = 0xa89f30, FIRST_LIMITS = 0x10f24d4, SECOND_LIMITS = 0x10f24e0, THIRD_STEPS = 0x10f24ec, FOURTH_STEPS = 0x10f24f4 };
    enum : int32_t { USUAL_PRICE = 100 };
    static const uint32_t SUMS[] = {SUM_A, SUM_B, SUM_C}, MIDDLES[] = {FIRST, SECOND, THIRD, FOURTH};
    for (uint32_t where : SUMS) in(self, where) = 0;
    for (uint32_t where : MIDDLES) in(self, where) = 0;
    int32_t &price = in<int32_t>(self, PRICE);
    price = 0;
    int32_t all = 0, largest = 0;
    Block name = no_wide_text();
    for (int32_t i = 0; i < parts->count; i++) {
        if (!parts->many[i]) continue;
        uint8_t *const kind = tell<uint8_t *>(KIND_AT, at<void *>(KINDS), i);
        if (!kind) continue;
        const int32_t many = parts->many[i], size = in<int32_t>(kind, SIZE);
        const Exact share = (Exact)many / size;
        for (uint32_t where : SUMS) in<float>(self, where) = kept(share * in<float>(kind, where) + in<float>(self, where));
        if (of<int32_t>(MADE_OF, kind) <= 0) continue;
        all += parts->many[i];
        price += in<int32_t>(kind, PRICE) * parts->many[i];
        for (uint32_t where : MIDDLES) in<float>(self, where) = kept((Exact)parts->many[i] * in<float>(kind, where) + in<float>(self, where));
        if (in<int32_t>(kind, SIZE) > largest) {
            largest = in<int32_t>(kind, SIZE);
            text_shared(name, in<Block>(kind, NAME));
        }
    }
    const Limits &first = at<Limits>(FIRST_LIMITS), &second = at<Limits>(SECOND_LIMITS);
    const Steps &third = at<Steps>(THIRD_STEPS), &fourth = at<Steps>(FOURTH_STEPS);
    if (all > 0) {
        price /= all;
        const Exact each = 1.0f / (Exact)all;
        for (uint32_t where : MIDDLES) in<float>(self, where) = kept(each * in<float>(self, where));
    } else {
        price = USUAL_PRICE;
        in<float>(self, FIRST) = first.usual, in<float>(self, SECOND) = second.usual, in<float>(self, THIRD) = third.usual, in<float>(self, FOURTH) = fourth.usual;
    }
    text_shared(in<Block>(self, NAME), name);
    if (!in<Block>(self, NAME)->length) {
        Block made;
        text_shared(in<Block>(self, NAME), *tell<Block *>(NAME_MADE, self, &made));
        let_go(made);
        of(NAMED, self);
    }
    price = whole(below(kept((Exact)price * 0.1f)) * 10.0f);   // (in tens)
    const auto within = [&](uint32_t where, const Limits &limits) {
        float &its = in<float>(self, where);
        if (its < limits.least) its = limits.least;
        else if (its > limits.most) its = limits.most;
    };
    const auto stepped = [&](uint32_t where, const Steps &steps) { in<float>(self, where) = (float)(below(kept((Exact)in<float>(self, where) / steps.step + 0.5f)) * steps.step); };
    within(FIRST, first);
    within(SECOND, second);
    stepped(THIRD, third);
    stepped(FOURTH, fourth);
    let_go(name);
}

// ---- 0x71dfb0 ----
// Whether a piece of a path may be on a square: nothing of the land, the water, a building or another path where it is or within three above it.
enum PathSlope : int32_t { FLAT = 0, UP_BY_TWO = 1, DOWN_BY_TWO = 2, FLAT_TOO = 3, UP_BY_ONE = 4, DOWN_BY_ONE = 5 };
uint8_t __thiscall path_fits(uint8_t *self, uint32_t column, uint32_t row, int32_t level, int32_t slope, uint32_t way, uint8_t is_over_water, uint8_t has_other, uint32_t other_column, uint32_t other_row) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { COLUMNS = 0x5c, ROWS = 0x5d, HIGHEST_LEVEL = 0xa4, LOWEST_LEVEL = 0xa8 };
    enum : uint32_t { THE_GAME = 0x440fd0, MAY = 0x43ffb0, ANYWHERE = 0x2a, MODE = 0x70, IN_EDITOR = 7, SQUARE_HOW = 0x12, IS_OWNED = 2, SQUARES = 0x24, SQUARE_SIZE = 0x18 };
    enum : uint32_t { PATH_RULES = 0x1306194, RULES_HOW = 0x5c, ARE_LOW = 0x10, LAND_HEIGHT = 0x8bcf80, WATER = 0x436770, WATER_AT = 0x93da00 };
    if ((uint8_t)column > self[COLUMNS] || (uint8_t)row > self[ROWS]) return 0;
    int32_t highest = in<int32_t>(self, HIGHEST_LEVEL);
    if (slope == UP_BY_TWO) highest -= 2;
    else if (slope == UP_BY_ONE) highest--;
    if (level > highest || level < in<int32_t>(self, LOWEST_LEVEL)) return 0;
    uint8_t *const grid = grid_known();
    if (!tell<uint8_t>(MAY, singleton<void *>(THE_GAME), (uint32_t)ANYWHERE)) {
        const uint32_t square = grid[ACROSS] * (uint32_t)(uint8_t)row + (uint8_t)column;
        if (!(in<uint8_t *>(grid, SQUARES)[square * SQUARE_SIZE + SQUARE_HOW] & IS_OWNED)) return 0;
    }
    const float stands = kept((Exact)level);
    float low = kept((Exact)level), top = kept((Exact)3.0f + low);
    switch (slope) {
    case UP_BY_TWO: top = kept((Exact)top + 2.0f); break;
    case UP_BY_ONE: top = kept((Exact)top + 1.0f); break;
    case DOWN_BY_TWO: low = kept((Exact)low - 2.0f); break;
    case DOWN_BY_ONE: low = kept((Exact)low - 1.0f); break;
    }
    if (in(singleton<void *>(THE_GAME), MODE) != IN_EDITOR) {
        uint8_t *const its = at<uint8_t *>(PATH_RULES), *const rules = its ? its : called<uint8_t *>(0x708520);
        if (rules[RULES_HOW] & ARE_LOW && top > 18.0f) return 0;
    }
    if (tell<uint8_t>(0x71be20, self, low, top, column, row)) return 0;
    float lowest, land_top;
    if (has_other) {
        float other_top;
        tell(LAND_HEIGHT, grid_known(), other_column, other_row, &lowest, &other_top);
        if (other_top < low) return 0;
    }
    tell(LAND_HEIGHT, grid_known(), column, row, &lowest, &land_top);

    float water_low, water_top;
    if (((uint8_t(__fastcall *)(uint8_t, uint8_t, int32_t, int32_t))0x71c670)((uint8_t)column, (uint8_t)row, slope, level)) {   // (it goes along with what is beside it)
        for (uint32_t side = 0; side < 4; side++) {
            uint8_t *const beside = tell<uint8_t *>(0x71c730, self, (uint32_t)(uint8_t)column, (uint32_t)(uint8_t)row, side, level);
            if (!beside) continue;
            if (!tell<uint8_t>(WATER_AT, singleton<void *>(WATER), (uint32_t)beside[0x88], (uint32_t)beside[0x89], &water_low, &water_top)) continue;
            if ((Exact)low - 0.5f < water_top && (Exact)top + 0.5f > water_low) return 0;
        }
    } else {
        if (slope == FLAT || slope == FLAT_TOO) {
            if ((Exact)low + 0.01f < land_top) return 0;
        } else {
            float edges[4];
            tell(0x71da80, self, edges, row, column, way);
            const float here = edges[1] < edges[0] ? edges[0] : edges[1], there = edges[3] < edges[2] ? edges[2] : edges[3];
            Exact ends = stands;
            switch (slope) {
            case UP_BY_TWO: ends = ends + 2.0f; break;
            case UP_BY_ONE: ends = ends + 1.0f; break;
            case DOWN_BY_TWO: ends = ends - 2.0f; break;
            case DOWN_BY_ONE: ends = ends - 1.0f; break;
            }
            if (here > stands || there > ends) return 0;
        }
        if (tell<uint8_t>(WATER_AT, singleton<void *>(WATER), (uint32_t)(uint8_t)column, (uint32_t)(uint8_t)row, &water_low, &water_top) && !is_over_water && water_top > low) return 0;
    }

    if (tell<uint8_t>(0x71c040, self, low, top, column, row, 0u, 0u)) return 0;
    return !tell<uint8_t>(0xb9a780, singleton<void *>(0x491140), (uint32_t)(uint8_t)column, (uint32_t)(uint8_t)row, (float)((Exact)low - 1.0f), top);
}

// ---- 0x717840 ----
// A button of the path tool: another way to place paths, the piece to place turned to where it is, or whether it is placed on the ground.
enum PathButton : uint32_t { PRESSED_LESS, PRESSED_PLACE, PRESSED_MORE, AS_SECOND, AS_FIFTH, AS_FIRST, AS_FOURTH, AS_ONE, PRESSED_LOOK, PRESSED_ON, PRESSED_OFF };
void __thiscall path_tool_pressed(uint8_t *self, uint32_t which, uint8_t *panel) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { PLACED = 0x214, TURNED = 0x228, WAY = 0x22c, CHOSEN = 0x23c, HOW = 0x24c, CAMERA = 0x84 };
    enum : uint32_t { PATH = 0x13063bc, WITH_LOOK = 0x130638c, WITH_LOOK_TOO = 0x13063a0, KIND = 0x30, SHOWN_AS = 0x70f680, HANDLE_OBJECT = 0xc };
    const auto chosen = [&] { return in<uint8_t *>(in<void *>(self, CHOSEN), HANDLE_OBJECT); };
    const auto shown_again = [&] {
        of(0x715170, self);
        const uint8_t turned = self[TURNED];
        called<uint8_t *>(0x40a010)[CAMERA] = turned;
    };
    const auto places = [&] { tell(0x716290, self, of<void *>(0x717400, self)); };
    const auto as = [&](uint32_t way) {
        if (in(self, WAY) == way) places();
        else in(self, WAY) = way;
        shown_again();
    };
    const auto looks_at = [&](uint8_t *part, uint32_t where, const Place &there) { ask(part + where, 0x10, &there); };
    switch (which) {
    case PRESSED_LESS:
    case PRESSED_MORE:
        tell(0x716c30, self, which == PRESSED_MORE ? 1u : 0u);
        shown_again();
        break;
    case PRESSED_PLACE:
        if (in(in<void *>(self, PLACED), HANDLE_OBJECT)) places(), shown_again();
        break;
    case AS_SECOND: as(2); break;
    case AS_FIFTH: as(5); break;
    case AS_FIRST: as(0); break;
    case AS_FOURTH: as(4); break;
    case AS_ONE: as(1); break;
    case PRESSED_LOOK:
        if (chosen()) {
            enum : uint32_t { LOOK_KIND = 0x8b, OWN_LOOK = 0x94, LOOKS_OF = 0xac, CORNERS = 0x24 };
            uint8_t *const grid = grid_known();
            uint8_t *const piece = part_in(chosen(), PATH);
            struct { float x, y, z; uint32_t none; } corners[4];
            for (auto &corner : corners) corner.none = NO_NUMBER;
            ask(piece, CORNERS, corners, grid);
            // the middle of it, a square further on for the way it is turned
            const Exact x = (Exact)corners[1].x + corners[0].x, y = (Exact)corners[1].y + corners[0].y;
            const float z = kept((Exact)corners[1].z + corners[0].z);
            Place there;
            there.x = kept((Exact)corners[3].x + kept((Exact)corners[2].x + x));
            there.y = kept((Exact)corners[3].y + ((Exact)corners[2].y + y));
            there.z = kept((Exact)corners[3].z + ((Exact)corners[2].z + z));
            const Exact middle_y = (Exact)there.y * 0.25f, middle_z = (Exact)there.z * 0.25f;
            there = {kept((Exact)there.x * 0.25f), (float)middle_y, (float)middle_z};
            const float across = kept((Exact)in<float>(grid, WIDE) * 0.25f), along = kept((Exact)in<float>(grid, DEEP) * 0.25f);
            const uint32_t turned = in(self, TURNED);
            if (turned < 4) {
                if (turned == 0) there.x = kept((-(Exact)across + there.x) + across);
                else if (turned != 2) there.x = kept((Exact)there.x + across);
                if (turned == 0 || turned == 3) there.z = kept(middle_z + along);
                there.z = kept(-(Exact)along + there.z);
            }
            void *const fits = tell<void *>(0x7158f0, self, piece);
            const uint8_t kind = piece[LOOK_KIND];
            if (kind <= 2) {
                uint8_t *const own = kind == 1 ? nullptr : in<uint8_t *>(piece, OWN_LOOK);
                if (own) looks_at(own, 0x2c, there);
                else {
                    uint8_t *const with = part_in(piece, kind == 1 ? WITH_LOOK : WITH_LOOK_TOO);
                    if (uint8_t *const its = of<uint8_t *>(0x41b040, in<void *>(in<void *>(with, LOOKS_OF), HANDLE_OBJECT))) looks_at(its, 0x64, there);
                }
            }
            tell(0x717050, self, fits);
            of(fits ? 0x715170 : 0x714f30, self);
        }
        break;
    case PRESSED_ON:
        in(self, HOW) |= 1;
        shown_again();
        break;
    case PRESSED_OFF: in(self, HOW) &= ~1u; break;
    }
    if (!chosen()) return;
    enum : uint32_t { NOT_LIT = 0, LIT = 2, HAS_NONE = 3, KINDS = 5 };
    const uint32_t kind = ask(part_in(chosen(), PATH), KIND);
    const uint32_t lit = kind >= 1 && kind <= KINDS && kind != HAS_NONE ? LIT : NOT_LIT;
    tell(SHOWN_AS, panel, 0u, lit);
    tell(SHOWN_AS, panel, 2u, lit);
}

// ---- 0xac0b70 ----
// The sprays along a pool's edge: on while it is light, each third square with one as large as what there is of it on its square.
struct Spray { float x, z; int32_t many, which; };
struct Squares { int32_t left, front, right, back; };
void __thiscall sprays_placed(uint8_t *self, uint32_t) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { LEVEL = 8, AREA = 0xc, ALL = 0x34, ORIGIN_X = 0x3c, ORIGIN_Z = 0x40, CHANGED = 0x44, ARE_ON = 0x54, POOL = 0x40, TO_BUILD = 0x64 };
    enum : uint32_t { POOLS = 0x13cdfe4, ARE_KEPT = 0x2c, LIGHT = 0x1103b6c, TIME = 0x4c, GONE = 0x9fe2a0, MADE = 0x9fea10, SPRAY_AT = 0x9fc8f0, SIZED = 0x9fc910, STARTED = 0x9fc980, COLOURED = 0x454850, BUILT = 0xabf250 };
    enum : int32_t { NOTHING = 0xff, SQUARES_EACH = 3, NONE = -1 };
    const auto nothing = [](Squares &its) { its = {NOTHING, NOTHING, 0, 0}; };
    at<uint8_t *>(POOLS)[ARE_KEPT] = 0;
    uint8_t *const pool = self - POOL;
    Squares &build = in<Squares>(pool, TO_BUILD);
    if (build.right >= build.left && build.back >= build.front) {
        tell(BUILT, pool, build.left, build.front, build.right, build.back);
        nothing(build);
    }
    at<uint8_t *>(POOLS)[ARE_KEPT] = 1;
    void *const sprays = called<void *>(0x425920);
    const Spot2 apart = in<Spot2>(grid_known(), WIDE), edge = in<Spot2>(grid_known(), LEFT);
    const float now = in<float>(times(), TIME);
    const float starts = kept(of<Exact>(0x4261e0, at<void *>(LIGHT)) * 0.0416666679f);
    const Exact ends = of<Exact>(0x4261d0, at<void *>(LIGHT)) * 0.0416666679f;
    Squares &changed = in<Squares>(self, CHANGED);
    if (self[ARE_ON] ? now > ends && now < starts : now > starts) {
        self[ARE_ON] = !self[ARE_ON];
        changed = in<Squares>(self, AREA);
    }
    if (changed.right < changed.left || changed.back < changed.front) return;
    const auto from = [&](uint32_t square, uint32_t origin) { return (in<int32_t>(self, square) - in<int32_t>(self, origin)) / SQUARES_EACH; };
    for (int32_t column = from(CHANGED, ORIGIN_X); column <= from(CHANGED + 8, ORIGIN_X); column++)
        for (int32_t row = from(CHANGED + 4, ORIGIN_Z); row <= from(CHANGED + 12, ORIGIN_Z); row++) {
            const int32_t left = from(AREA, ORIGIN_X), across = from(AREA + 8, ORIGIN_X) - left + 1;
            Spray &spray = in<Spray *>(self, ALL)[(row - from(AREA + 4, ORIGIN_Z)) * across - left + column];
            if (spray.which >= 0) {
                tell(GONE, sprays, spray.which);
                spray.which = NONE;
            }
            if (!self[ARE_ON] || spray.many <= 0) continue;
            const Exact as_given = (Exact)spray.many * 0.125f + 0.5f;
            const float strong = as_given > 1 ? 1 : (float)as_given;
            uint32_t colour = 0xffffff00 | (uint32_t)whole((Exact)strong * 170.0f);
            colour = colour << 8 | (uint32_t)whole((Exact)strong * 220.0f);
            colour = colour << 8 | (uint32_t)whole((Exact)strong * 255.0f);
            const float size = kept(((Exact)strong + 1.0f) * 0.75f);
            const float middle_x = kept(((Exact)column + 0.5f) * 3.0f), middle_z = kept(((Exact)row + 0.5f) * 3.0f);
            float x = spray.x;
            if ((Exact)x - size < (Exact)middle_x - 2.4f) x = kept(((Exact)middle_x - 2.4f) + size);
            if ((Exact)x + size > (Exact)middle_x + 2.4f) x = kept(((Exact)middle_x + 2.4f) - size);
            Exact z = spray.z;
            const float least_z = kept((Exact)middle_z - 2.4f), most_z = kept((Exact)middle_z + 2.4f);
            if (z - size < least_z) z = (Exact)least_z + size;
            if (size + z > most_z) z = (Exact)most_z - size;
            const Place there = {kept((Exact)apart.x * x + edge.x), kept((Exact)in<int32_t>(self, LEVEL) - 0.5f), kept((Exact)apart.y * z + edge.y)};
            spray.which = tell<int32_t>(MADE, sprays, 1u, 2u);
            uint8_t *const its = tell<uint8_t *>(SPRAY_AT, called<void *>(0x425920), spray.which);
            in(its, 0) = 1;
            for (uint32_t k = 0; k < 4; k++) in(its, 0x28 + k * 4) = 0;
            in<Place>(its, 0x40) = there;
            tell(SIZED, sprays, spray.which, (float)((Exact)size * 3.9f));
            tell(COLOURED, its + 8, colour);
            tell(COLOURED, its + 0x18, colour);
            tell(STARTED, sprays, spray.which);
        }
    nothing(changed);
}

// ---- 0x7c53e0 ----
// Which way something faces that may stand in the water: on when it is in water of its own that is shallow enough, with nothing in its way; else back.
float __thiscall way_to_face(uint8_t *self, const Place *from) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { HERE = 0x80, KIND = 0x120, AGE = 0x121, WATER_LEVEL = 0x3a4, AHEAD_X = 0x3ac, AHEAD_Z = 0x3b0 };
    enum : uint32_t { WATERS = 0x133a270, WATERS_SIZE = 0x178, WATERS_MAKER = 0x947720, WATER_OVER = 0x93e7d0, SQUARE_AT = 0x8bcc90, SQUARES = 0x24 };
    struct Around { uint32_t room[0xf]; uint8_t is_hit, more[7]; };
    const float half_x = kept((Exact)in<float>(self, AHEAD_X) * 0.5f), half_z = kept((Exact)in<float>(self, AHEAD_Z) * 0.5f);
    const float z = kept((Exact)in<float>(self, AHEAD_Z) * 0.5f + from->z), x = kept((Exact)half_x + from->x);
    uint8_t *const grid = grid_there();
    enum : uint32_t { PER_X = 0x1c, PER_Z = 0x20 };
    const float column = kept(((Exact)x - in<float>(grid, LEFT)) * in<float>(grid, PER_X)), row = kept(((Exact)z - in<float>(grid, FRONT)) * in<float>(grid, PER_Z));
    const Exact at_column = below(column), at_row = below(row);
    const int32_t across = whole(at_column), along = whole(at_row);
    float ground = -32768.0f;
    if (across >= 0 && along >= 0 && across < grid[ACROSS] && along < grid[ALONG]) {
        const float *const corners = in<const LandSquare *>(grid, SQUARES)[along * grid[ACROSS] + across].corners;
        const Exact v = row - at_row, u = column - at_column, both = u + v;
        if (both > 1.0f) ground = kept(((1.0f - u) * corners[2] + (1.0f - v) * corners[1]) + (both - 1.0f) * corners[3]);
        else ground = kept(((1.0f - both) * corners[0] + u * corners[1]) + v * corners[2]);
    }
    float level;
    bool is_in_water = tell<uint8_t>(WATER_OVER, one_of(WATERS, WATERS_SIZE, WATERS_MAKER), x, z, &level, 0u);
    if (is_in_water) {
        if (in<float>(self, WATER_LEVEL) != level) is_in_water = false;
        const float deep = kept((Exact)level - ground);
        if (((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0x7b05e0)(self[KIND], self[AGE], 0) >= deep) is_in_water = false;
    }
    uint8_t square[2];
    tell(SQUARE_AT, grid_there(), x, z, &square[0], &square[1]);
    const Place &here = in<Place>(self, HERE);
    const float middle_z = kept((Exact)half_z + in<float>(self, HERE + 8));
    const Exact middle_x = (Exact)here.x + half_x;
    const float stands = here.y, above = kept((Exact)stands + 2.5f);
    const Place least = {(float)(middle_x - 0.5f), stands, (float)((Exact)middle_z - 0.5f)}, most = {(float)(middle_x + 0.5f), above, (float)((Exact)middle_z + 0.5f)};
    Around around;
    tell(0x7b03e0, &around, (uint32_t)square[0], (uint32_t)square[1], stands, above);
    tell(0x48c5d0, looker(), &least, &most, &around);
    const bool turns_back = around.is_hit || !is_in_water;
    of(0x4882d0, &around);
    return turns_back ? 3.14159274f : 0;
}

// ---- 0x5b9c60 ----
// What a part of a ride covers, seen from above and behind: drawn into a picture of its own, and how dense each dot of it is kept in bytes (up to
// 0x3f how dense, 0x40 to 0xfe so many empty dots, 0xff the most of them).
void __thiscall cover_kept(uint8_t *self, uint32_t view, uint8_t *part) {
    g_repeats_zzzzzzzzzzd++;
    enum At : uint32_t { PICTURE = 0x40, WIDE_DOTS = 0x44, HIGH_DOTS = 0x48, KEPT = 0x54, KEPT_ROOM = 0x58, PART_DRAWN = 0x40 };
    enum : uint32_t { DOTS = 0x200, ROOM = 0x40000, DRAWN_BY = 0xf3eeec, NEAR_AND_FAR = 0x4664e0, LOOKS_FROM = 0x466660, CUT_TO = 0x5b9b20 };
    enum Device : uint32_t { DRAWS_INTO = 0xc8, BEGINS = 0x2c, CLEARS = 0x3c, SCENE = 0x34, SCENE_OVER = 0x50, ENDS = 0x30 };
    enum : uint32_t { DENSE_SHIFT = 2, EMPTY_MOST = 0xc0, EMPTY_FROM = 0x3f, EMPTY_ALL = 0xff };
    enum : uint32_t { OF_LOOK = 1 };
    static const volatile double FAR_SQUARED = 125;   // (of 0, -5, 10)
    const Exact far_off = root((Exact)FAR_SQUARED), by = 1.0f / far_off;
    const Exact look_x = 0.0f * by;
    const float ahead[3] = {(float)look_x, kept(by * -5.0f), kept(by * 10.0f)}, upwards[3] = {(float)look_x, kept(by * 10.0f), kept(by * 5.0f)};
    struct { int32_t left, front, right, back, low, high; } covers;
    of(0x843900, &covers);
    uint8_t *const drawn = part + PART_DRAWN;
    ask(drawn, 0x1c, &covers);
    const auto middle = [](int32_t both) { return kept((Exact)both * 0.5f); };
    const float middle_x = middle(covers.right + covers.left + 1), middle_z = middle(covers.back + covers.front + 1), middle_y = middle(covers.high + covers.low);
    uint8_t *const grid = grid_known();
    const float x = kept((Exact)in<float>(grid, WIDE) * middle_x + in<float>(grid, LEFT)), z = kept((Exact)in<float>(grid, DEEP) * middle_z + in<float>(grid, FRONT));
    const int32_t across = covers.right - covers.left + 1, along = covers.back - covers.front + 1, upright = covers.high - covers.low;
    float seen_wide = kept((Exact)across * in<float>(grid, WIDE));
    float seen_high = kept((__builtin_fabsl(((Exact)along * upwards[2]) * in<float>(grid, DEEP)) + __builtin_fabsl((Exact)upright * upwards[1])) * 1.30499995f);
    if (seen_high > seen_wide) seen_wide = seen_high;
    if (seen_wide > seen_high) seen_high = seen_wide;
    uint8_t *const device = at<uint8_t *>(SCREEN);
    alignas(16) Matrix world, looks, lens;
    ((void(__fastcall *)(Matrix *, uint32_t))0x85cb30)(&world, view);
    tell(NEAR_AND_FAR, &lens, 1.0f, 1000.0f, seen_wide, seen_high);
    const float to[3] = {x, middle_y, z};
    float from[3];
    from[0] = (float)((Exact)ahead[0] * -100.0f + x);
    from[1] = (float)((Exact)ahead[1] * -100.0f + middle_y);
    from[2] = (float)((Exact)kept((Exact)ahead[2] * -100.0f) + z);
    ((void(__fastcall *)(Matrix *, const float *, const float *, const float *))LOOKS_FROM)(&looks, from, to, upwards);
    ask(device, DRAWS_INTO, in(self, PICTURE));
    ask(device, BEGINS);
    ask(device, CLEARS, 0u, 0u, 7u, 0u, 1.0f, 0u);
    ask(device, SCENE);
    placed_as(device, OF_VIEW, &lens);
    placed_as(device, OF_LOOK, &looks);
    placed_as(device, OF_WORLD, &world);
    const uint32_t draws = DRAWN_BY;
    ask(drawn, 0x80, &draws);
    ask(device, SCENE_OVER);
    ask(device, ENDS);
    ask(device, DRAWS_INTO, 0u);
    struct { int32_t apart; const uint8_t *dots; } locked;
    ask(of<void *>(0xbfc470, in<void *>(self, PICTURE)), 0x18, &locked, 0u, 0u, 1u);
    in(self, WIDE_DOTS) = in(self, HIGH_DOTS) = DOTS;
    uint8_t *&all = in<uint8_t *>(self, KEPT);
    if (all) {
        freed(all);
        all = nullptr;
    }
    all = (uint8_t *)room_for_many(ROOM);
    in(self, KEPT_ROOM) = ROOM;
    int32_t many = 0;
    uint32_t empty = 0;
    for (int32_t row = 0; row < in<int32_t>(self, HIGH_DOTS); row++, locked.dots += locked.apart)
        for (int32_t column = 0; column < in<int32_t>(self, WIDE_DOTS); column++) {
            enum : uint32_t { DOT = 4, RED = 2 };
            const uint8_t dense = locked.dots[(uint32_t)column * DOT + RED] >> DENSE_SHIFT;
            if (dense) {
                if (empty) all[many++] = (uint8_t)(empty + EMPTY_FROM), empty = 0;
                all[many++] = dense;
            } else if (++empty == EMPTY_MOST) all[many++] = EMPTY_ALL, empty = 0;
        }
    for (uint32_t i = 0; i < 2; i++) all[many++] = 0;
    tell(CUT_TO, &all, many);
    tell(0xbe6970, in<void *>(in<void *>(self, PICTURE), 0x40), 0u, 0u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5b9c60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0xdd, 0x05};
REWRITE("RepeatsZZZZZZZZZZD::CoverKept", 0x5b9c60, first_0x5b9c60, (&cover_kept), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x7c53e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x20, 0x7a, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZD::WayToFace", 0x7c53e0, first_0x7c53e0, (&way_to_face), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0xc66dd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x74, 0x29, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZD::ScrollPlaced", 0xc66dd0, first_0xc66dd0, (&scroll_placed), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0xa8a6c0[] = {0x6a, 0xff, 0x68, 0xa0, 0x50, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZD::MixedFrom", 0xa8a6c0, first_0xa8a6c0, (&mixed_from), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x71dfb0[] = {0x8a, 0x44, 0x24, 0x04, 0x83, 0xec, 0x24, 0x53, 0x8b, 0xd9, 0x3a, 0x43, 0x5c, 0x0f};
REWRITE("RepeatsZZZZZZZZZZD::PathFits", 0x71dfb0, first_0x71dfb0, (&path_fits), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x717840[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZZZZD::PathToolPressed", 0x717840, first_0x717840, (&path_tool_pressed), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x8dbd00[] = {0x83, 0xec, 0x30, 0x8b, 0x44, 0x24, 0x34, 0x8b, 0x48, 0x08, 0x53, 0x8a, 0x58, 0x05};
REWRITE("RepeatsZZZZZZZZZZD::CornersEvened", 0x8dbd00, first_0x8dbd00, (&corners_evened), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x7e45c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZZZZZD::BoneFollowed", 0x7e45c0, first_0x7e45c0, (&bone_followed), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0xcdca90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x8b, 0x41, 0x04, 0x8b, 0x50};
REWRITE("RepeatsZZZZZZZZZZD::SeenThroughPieces", 0xcdca90, first_0xcdca90, (&seen_through_pieces), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x678f10[] = {0x83, 0xec, 0x5c, 0x8b, 0x44, 0x24, 0x68, 0x8b, 0x50, 0x04, 0x53, 0x8b, 0x5c, 0x24};
REWRITE("RepeatsZZZZZZZZZZD::RowPlaced", 0x678f10, first_0x678f10, (&row_placed), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x6b17b0[] = {0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x57};
REWRITE("RepeatsZZZZZZZZZZD::WindowOpenedBy", 0x6b17b0, first_0x6b17b0, (&window_opened_by), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x9e4e60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x6a, 0x03};
REWRITE("RepeatsZZZZZZZZZZD::PlateDrawn", 0x9e4e60, first_0x9e4e60, (&plate_drawn), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x80ef60[] = {0x6a, 0xff, 0x68, 0x76, 0xcf, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZD::LineKept", 0x80ef60, first_0x80ef60, (&line_kept), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0xac0b70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xa1, 0xe4, 0xdf, 0x3c, 0x01};
REWRITE("RepeatsZZZZZZZZZZD::SpraysPlaced", 0xac0b70, first_0xac0b70, (&sprays_placed), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x99e490[] = {0x83, 0xec, 0x30, 0x8b, 0x44, 0x24, 0x34, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0xd9, 0x46};
REWRITE("RepeatsZZZZZZZZZZD::RowDragged", 0x99e490, first_0x99e490, (&row_dragged), &g_repeats_zzzzzzzzzzd);
static const uint8_t first_0x5a85b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xfc, 0x00, 0x00, 0x00, 0x83, 0xb9};
REWRITE("RepeatsZZZZZZZZZZD::PoseLevelled", 0x5a85b0, first_0x5a85b0, (&pose_levelled), &g_repeats_zzzzzzzzzzd);
