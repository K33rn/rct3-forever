// Stretches that overlap made one, a letter typed, a sprite turned on the screen, names painted on their pictures, where a path would go under the
// pointer, a new stall's place looked for, a guest's turn at a viewing (tested by tools/equiv/tests/repeats_zzzzzzze.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzze;

// ---- 0x8c0170 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall stretches_joined(int32_t many) {   // from the highest down, each that touches the one above it made part of it; how many are left
    g_repeats_zzzzzzze++;
    struct Stretch { float from, to; };
    enum : uint32_t { ALL = 0x13113b8 };
    Stretch *const all = at<Stretch *>(ALL);
    if (many <= 1) return many;
    for (int32_t i = 0; i < many; i++)
        for (int32_t k = i + 1; k < many; k++)
            if (all[i].to < all[k].to) {
                const Stretch its = all[i];
                all[i] = all[k];
                all[k] = its;
            }
    for (int32_t i = 1; i < many;) {
        if (all[i].to < all[i - 1].from) {
            i++;
            continue;
        }
        if (!(all[i].from > all[i - 1].from)) all[i - 1].from = all[i].from;
        many--;
        for (int32_t k = i; k < many; k++) all[k] = all[k + 1];
    }
    return many;
}

// ---- 0x684c40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall letter_typed(uint8_t *self, int32_t key) {   // in a field for a text: written where the mark is, or the mark moved
    g_repeats_zzzzzzze++;
    enum : uint32_t { FLAGS = 0x94, TALL = 0xe8, FONT = 0xf4, TEXT = 0x124, MARK = 0x128, TYPED_AT = 0x138, ACROSS = 0x140, MOST = 0x148, SHOWN = 0xe4 };
    enum Flags : uint32_t { TAKES_LETTERS = 1u << 22, TAKES_DIGITS = 1u << 23, HAS_LINES = 1u << 25, IS_LARGE = 1u << 26, KEEPS_ACROSS = 1u << 27 };
    enum Key : int32_t { BACK = 0x10000, REMOVES, ENTER, DOWN, UP, LEFT, RIGHT, HOME = 0x10008, END };
    struct Point { uint32_t x; float y; };
    if (!in(self, TEXT)) return 0;
    in<uint64_t>(self, TYPED_AT) = called<uint64_t>(0xc1a8c0);
    uint32_t &flags = in(self, FLAGS);
    int32_t &mark = in<int32_t>(self, MARK);
    const auto length = [self] { return (*in<const Block *>(self, TEXT))->length; };
    const auto is_shown = [self] { ask(self, SHOWN); };
    const auto done = [&] { return is_shown(), (uint8_t)1; };
    const auto marked = [&](int32_t where) { return mark = where, is_shown(), done(); };
    const auto has_room = [&] { return !in(self, MOST) || in(self, MOST) > length(); };
    const auto written = [&](uint32_t letter) {
        tell(0x6841a0, self, mark, letter);
        mark++;
        return done();
    };
    const auto point_of_mark = [&](uint32_t *room) { return tell<const Point *>(0x6aac50, self, room, mark); };
    if (key == DOWN || key == UP) {   // as far across as where it began to go up and down
        const float *const font = in<const float *>(self, FONT);
        const float tall = kept(((Exact)font[2] + font[1]) * in<float>(self, TALL));
        uint32_t room[2], other_room[2];
        if (!(flags & KEEPS_ACROSS)) in(self, ACROSS) = point_of_mark(room)->x;
        flags |= KEEPS_ACROSS;
        const float y = point_of_mark(other_room)->y;
        const Point to = {in(self, ACROSS), kept(key == DOWN ? (Exact)tall * 1.5f + y : y - (Exact)tall * 0.5f)};
        return marked(tell<int32_t>(0x6aaaa0, self, &to));
    }
    flags &= ~KEEPS_ACROSS;
    const auto is_at_end = [&] { return (uint32_t)mark >= length(); };
    switch (key) {
    case BACK:
        if (mark > 0) {
            tell(0x684300, self, mark - 1);
            mark--;
        }
        return done();
    case REMOVES:
        if (!is_at_end()) {
            tell(0x684300, self, mark);
            if ((uint32_t)mark > length()) mark = (int32_t)length();
        }
        return done();
    case ENTER:
        if (flags & HAS_LINES && has_room()) return written('\n');
        of(0x6b08f0, self);
        return done();
    case LEFT: return mark > 0 ? marked(mark - 1) : done();
    case RIGHT: return is_at_end() ? done() : marked(mark + 1);
    case HOME: return marked(0);
    case END: return marked((int32_t)length());
    }
    if ((key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z') || (key >= 0x80 && key < BACK)) {
        if (!(flags & TAKES_LETTERS) || !has_room()) return done();
        return written(flags & IS_LARGE ? ((uint32_t(__cdecl *)(int32_t))0xdded5c)(key) : key);
    }
    const bool is_taken = key >= '0' && key <= '9' ? (flags & TAKES_DIGITS) != 0 : key >= ' ' && tell<uint8_t>(0x683770, self, key);
    return is_taken && has_room() ? written(key) : done();
}

// ---- 0xc617f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Flat { float x, y; };
void __thiscall sprite_drawn(uint8_t *self, void *view) {   // turned about its middle as on a screen that is four by three
    g_repeats_zzzzzzze++;
    enum : uint32_t { SCREENS = 0x13e6d00, DEVICE = 0x108, NO_EFFECTS = 0x13d0e34, FLAGS = 0x1c, IS_HIDDEN = 0x80000, HAS_COLOUR = 0x10000, WHERE = 0x70, BLEND = 0xa0, COLOURED = 0xb0, PLAIN = 0xb4, IS_FROM_BEHIND = 0xb8, ANGLE = 0xbc, COLOUR = 0xc0, PICTURE = 0xcc, PART = 0xe0 };
    enum : uint32_t { SETS = 0xa4, BLENDS = 0x13, DRAWS_WITH = 0xac, DRAWS = 0x44, OPENED = 8, CLOSED = 0xc, TWO = 0x40000000 };
    const float AS_WIDE = 0.75f, AS_HIGH = 1.33333337f, LEAST = 0.001f;
    if (in(self, FLAGS) & IS_HIDDEN) return;
    void *const device = in<void *>(at<void *>(SCREENS), DEVICE);
    Rect on;
    ask(self, WHERE, &on, view);
    Flat corners[4] = {{on.left, on.top}, {on.left, on.bottom}, {on.right, on.top}, {on.right, on.bottom}};
    ask(device, SETS, (uint32_t)BLENDS, in(self, BLEND));
    ask(device, DRAWS_WITH, in(self, PICTURE), at(NO_EFFECTS));
    if (__builtin_fabsl(in<float>(self, ANGLE)) > LEAST) {
        const float some_x = kept((Exact)corners[0].x + corners[1].x), some_y = kept((Exact)corners[0].y + corners[1].y + corners[2].y);
        const Flat middle = {kept(((Exact)some_x + corners[2].x + corners[3].x) * 0.25f), kept(((Exact)some_y + corners[3].y) * 0.25f * AS_WIDE)};
        for (Flat &its : corners) {
            its.y = kept((Exact)its.y * AS_WIDE);
            Flat from = {kept((Exact)its.x - middle.x), kept((Exact)its.y - middle.y)};
            const Flat &turned = *tell<const Flat *>(0xc21230, &from, in<float>(self, ANGLE));
            its = {kept((Exact)middle.x + turned.x), kept((Exact)middle.y + turned.y)};
            its.y = kept((Exact)its.y * AS_HIGH);
        }
    }
    const bool has_colour = (in(self, FLAGS) & HAS_COLOUR) != 0;
    const auto buffer = [&] { return in<void *>(self, has_colour ? COLOURED : PLAIN); };
    const uint32_t colour = in(self, COLOUR);
    if (uint32_t *to = ask<uint32_t *>(buffer(), OPENED, 0u, 4u, 0u)) {
        const uint32_t *const part = &in(self, PART);   // (left, top, right, bottom)
        for (uint32_t i = 0; i < 4; i++) {
            const Flat &its = corners[self[IS_FROM_BEHIND] ? 3 - i : i];
            memcpy(to, &its, sizeof its);
            to[2] = ::ONE;
            to += 3;
            if (has_colour) *to++ = colour;
            *to++ = part[i & 2], *to++ = part[i & 1 ? 3 : 1];
        }
        ask(buffer(), CLOSED);
        void *const mesh = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(4, buffer(), 0, TWO, 0, 0, 0, 0, 0, 0);
        ask(device, DRAWS, mesh);
        if (!--in<uint16_t>(mesh, 4)) ask(mesh, 4);
    }
    ask(device, SETS, (uint32_t)BLENDS, 0u);
}

// ---- 0x4988c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall names_painted(uint8_t *self) {   // those not painted yet, and all of a picture that was lost
    g_repeats_zzzzzzze++;
    struct Page { void *picture; uint32_t unknown; uint8_t is_begun, unknown9[0x17]; };
    struct Name { uint8_t is_used, unknown1[3]; Block text; uint8_t is_wanted, unknown9[7]; int32_t page, line; };
    struct Sheet { uint32_t unknown[4]; Page *pages; int32_t many_pages; Name *names; uint32_t unknown1c[2]; int32_t many; };
    static_assert(sizeof(Page) == 0x20 && sizeof(Name) == 0x18 && offsetof(Sheet, many) == 0x24);
    enum : uint32_t { FONT = 0x1c, SHEETS = 0x6c, MANY_SHEETS = 4, IS_WANTED = 0x7c, PAINT = 0x13004b0, NO_EFFECTS = 0x13d0e34 };
    enum Device : uint32_t { DRAWS_ON = 0x34, CLEARED = 0x3c, DRAWN = 0x50, WRITES = 0x68, AS_LARGE = 0x6c, SETS = 0xa4, DRAWS_WITH = 0xac, PLACED = 0xb4, ONTO = 0xc8, AS_SEEN = 1, AS_FLAT = 2 };
    enum Picture : uint32_t { ITS_WIDE = 4, ITS_HIGH = 8, IS_LOST = 0x34, DONE = 0x20 };
    const auto sheet = [self](uint32_t i) { return in<Sheet *>(self, SHEETS + i * 4); };
    for (uint32_t s = 0; s < MANY_SHEETS; s++) {
        Sheet *const its = sheet(s);
        for (int32_t p = 0; p < its->many_pages; p++) {
            if (!ask<uint8_t>(its->pages[p].picture, IS_LOST)) continue;
            for (int32_t i = 0; i < its->many; i++)
                if (its->names[i].is_used) its->names[i].is_wanted = 1, self[IS_WANTED] = 1;
            its->pages[p].is_begun = 0;
        }
    }
    if (!self[IS_WANTED]) return;
    float as_large, above, below_it;
    uint32_t unused;
    int32_t line_high;
    tell(0x498630, self, &as_large, &above, &below_it, &unused, &line_high);
    void *const device = at<void *>(SCREEN);
    tell(0xbd76b0, device, self + FONT);
    tell(0xbd6aa0, device, 0x12u, 1u);
    ask(device, SETS, 0x2bu, 32.0f);
    ask(device, SETS, 0x2cu, 0.0f);
    struct Camera {
        enum : uint32_t { FLAT = 0xe0, NEAREST = 0x188, FARTHEST = 0x18c, WIDE_IS = 0x190, HIGH_IS = 0x194, CHANGED = 0x1a4 };
        alignas(16) uint8_t all[0x1b0];
    } camera;
    tell(0xcd7bb0, &camera);
    in<uint16_t>(&camera, Camera::CHANGED) |= 3;
    in<float>(&camera, Camera::HIGH_IS) = in<float>(&camera, Camera::WIDE_IS) = in<float>(&camera, Camera::NEAREST) = 1;
    in<float>(&camera, Camera::FARTHEST) = 1000;
    const Matrix seen = *ask<const Matrix *>(device, PLACED, (uint32_t)AS_SEEN), flat = *ask<const Matrix *>(device, PLACED, (uint32_t)AS_FLAT);
    Matrix room;
    placed_as(device, AS_SEEN, tell<const void *>(0xcd78a0, &camera, &room));
    if (camera.all[Camera::CHANGED] & 1) of(0xcd75c0, &camera);
    placed_as(device, AS_FLAT, camera.all + Camera::FLAT);
    const float scale = kept((Exact)32.0f / as_large);
    for (uint32_t s = 0; s < MANY_SHEETS; s++) {
        Sheet *const its = sheet(s);
        for (int32_t i = 0; i < its->many; i++) {
            Name &name = its->names[i];
            if (!name.is_used || !name.is_wanted) continue;
            Page &page = its->pages[name.page];
            void *const picture = page.picture;
            const auto size = [&](uint32_t which) { return kept((Exact)ask<int32_t>(picture, which) * scale); };
            ask(device, ONTO, picture);
            ask(device, DRAWS_ON);
            if (!page.is_begun) {
                ask(device, CLEARED, 0u, 0u, 7u, 0u, 1.0f, 0u);
                page.is_begun = 1;
            }
            const float high_is = size(ITS_HIGH), wide_is = size(ITS_WIDE);
            ask(device, AS_LARGE, wide_is, high_is);
            const float line = (float)line_high;
            const float top = kept(((Exact)name.line * line - 1.0f) * scale);
            ask(device, DRAWS_WITH, at(PAINT), at(NO_EFFECTS));
            tell(0xbd6b10, device, 0u);   // (the line is made black first)
            const float right = size(ITS_WIDE), bottom = kept(((Exact)line + 2.0f) * scale + top);
            tell(0xbd44b0, device, 0u, top);
            tell(0xbd4940, device, right, bottom, 0u);
            tell(0xbd6b10, device, ~0u);
            const Flat where = {0, kept((Exact)line * below_it / ((Exact)above + below_it) * scale + top + scale)};
            ask(device, WRITES, &where, &name.text, name.text->length, 1u, 0u, 0u, 0u);
            ask(device, DRAWN);
            ask(of<void *>(0xbfc470, picture), DONE, 0u);
            name.is_wanted = 0;
        }
    }
    self[IS_WANTED] = 0;
    ask(device, ONTO, 0u);
    placed_as(device, AS_SEEN, &seen);
    placed_as(device, AS_FLAT, &flat);
}

// ---- 0x718370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall path_pointed_at(uint8_t *self, const void *pointer) {   // on the land, a path that is there, or something built: whichever is met first; the path when it is one
    g_repeats_zzzzzzze++;
    enum On : uint32_t { NOTHING, GROUND, PATH, BESIDE, ABOVE, BELOW };
    enum : uint32_t { SCENERY = 0x12f4e4c, ON = 0x150, HIGH_AT = 0x15c, COLUMN = 0x160, ROW = 0x164, SIDES = 0x168, HEIGHTS = 0x198, MARKED = 0x1a8, HELD = 0x230 };
    struct Spot { Place is; uint32_t w; } eye, way, where;
    eye.w = way.w = where.w = NO_NUMBER;
    uint32_t &on = in(self, ON);
    of(0x714120, self + MARKED);
    float far_path, far_built, far_ground, farthest = 0;
    void *const path = tell<void *>(0x7135a0, self, pointer, &eye, &way, &far_path);
    uint32_t side = 0;
    int32_t built_x, built_z, built_high;
    const uint32_t built = tell(0x4cc8f0, at<void *>(SCENERY), &eye, &way, &far_built, &built_x, &built_z, &built_high, &side, -1);
    uint8_t *const grid = grid_known();
    Cell cell;
    uint8_t ground_side;
    const bool is_ground = tell<uint8_t>(0x8c5360, grid, &eye, &way, &far_ground, &where, &cell.x, &cell.z, &ground_side, 0u) != 0;
    const bool is_free = !in(self, HELD);
    on = NOTHING;
    if (is_free) tell(0x717050, self, 0u);
    const auto is_first = [&](float its) { return on == NOTHING || its < farthest; };
    if (path && is_first(far_path)) farthest = far_path, on = PATH;
    if (built && is_first(far_built)) {
        farthest = far_built;
        if (built == 1) on = ABOVE;
        else if (built == 2) on = BESIDE;
        else if (built == 4 || built == 8 || built == 16) on = BELOW;
    }
    const bool is_under = of<uint8_t>(0x8bc480, grid_known()) != 0;
    if (is_ground && (!is_under || on != PATH) && is_first(far_ground)) farthest = far_ground, on = GROUND;
    uint32_t *const heights = &in(self, HEIGHTS);
    if (on == GROUND) {
        struct Tile { uint32_t heights[4], unknown[2]; };
        in(self, COLUMN) = cell.x, in(self, ROW) = cell.z;
        for (uint32_t k = 0; k < 4; k++) heights[k] = in<const Tile *>(grid, 0x24)[grid[ACROSS] * cell.z + cell.x].heights[k];
    } else if (on == PATH) tell(0x714d90, self, path);
    else if (on >= BESIDE && on <= BELOW) {
        in(self, COLUMN) = built_x, in(self, ROW) = built_z;
        const float high_is = (float)built_high;
        for (uint32_t k = 0; k < 4; k++) in<float>(heights, k * 4) = high_is;
    }
    if (on != NOTHING) {
        tell(0x713de0, self, &eye, &way, farthest);
        in<float>(self, HIGH_AT) = kept((Exact)way.is.y * farthest + eye.is.y);
    }
    if (on == PATH) tell(0x7141a0, self + MARKED, path);
    else of(0x714120, self + MARKED);
    of(0x713310, self);
    static const int32_t OPPOSITE[] = {1, 2, 0, 3};
    if (on == PATH) tell(0x713d70, self, path);
    else if (on >= BESIDE && on <= BELOW) {
        struct Side { uint8_t is_met, is_level, is_beside, unused; int32_t high; uint32_t none; };
        const int32_t which = side < 4 ? OPPOSITE[side] : built_z;
        Side &its = in<Side[]>(self, SIDES)[which];
        its.is_level = on != BESIDE, its.is_beside = on == BESIDE, its.is_met = 1;
        its.high = built_high, its.none = 0;
    }
    of(0x713390, self);
    return on == PATH ? path : nullptr;
}

// ---- 0xb2da50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall stand_made(void *self) {   // in a free place of the enclosure that it is in, if what stands there may (none otherwise)
    g_repeats_zzzzzzze++;
    enum : uint32_t { SHAPES = 0x13d0038, ACROSS_ALL = 0x64, ALONG_ALL = 0x68, AREAS = 0x6c, EACH_AREA = 0x18, MOVED_TO = 0x14, TURNED_TO = 0x18, AS_LARGE_AS = 0x1c, MAY_STAND = 4 };
    uint8_t *const grid = grid_there();
    void *const areas = called<void *>(0x491140);
    void *const shapes = at(SHAPES) ? at<void *>(SHAPES) : called<void *>(0xb79110);
    uint8_t *const its = of<uint8_t *>(0xb448b0, self);
    Cell cell;
    tell(0x8bcc90, grid, in(its, 0x30), in(its, 0x38), &cell.x, &cell.z);
    int32_t area = -1;
    const int32_t across = in<int32_t>(areas, ACROSS_ALL);
    if (cell.x < across && cell.z < in<int32_t>(areas, ALONG_ALL)) area = *(const int32_t *)(in<const uint8_t *>(areas, AREAS) + (across * cell.z + cell.x) * EACH_AREA);
    uint32_t which;
    void *const places = ((void *(__fastcall *)(int32_t, uint32_t *))0xbaf790)(area, &which);
    if (!places) return nullptr;
    uint32_t column, row;
    tell(0xbad250, places, which, &column, &row);
    struct Corner { Place is; uint32_t w; } corners[4];
    for (uint32_t k = 0; k < 4; k++) {
        corners[k].w = NO_NUMBER;
        tell(0x8c0100, grid, &corners[k], column, row, k);
    }
    const auto between = [](float one, float other) { return ((Exact)one + other) * 0.5f; };
    const Place &a = corners[0].is, &b = corners[1].is, &c = corners[2].is, &d = corners[3].is;
    const float half_x = kept((Exact)b.x + a.x), other_half_x = kept((Exact)d.x + c.x), other_x = kept((Exact)other_half_x * 0.5f);
    const float one_z = kept(between(b.z, a.z)), other_z = kept(between(d.z, c.z));
    const Place whole_way = {kept((Exact)half_x * 0.5f + other_x), kept(between(d.y, c.y) + between(b.y, a.y)), kept((Exact)other_z + one_z)};
    const Place middle = {kept((Exact)whole_way.x * 0.5f), kept((Exact)whole_way.y * 0.5f), kept((Exact)whole_way.z * 0.5f)};
    ask(shapes, MOVED_TO, &middle);
    uint32_t room[16];
    ask(shapes, TURNED_TO, tell<const void *>(0xb354d0, self, room));
    const float large = kept((Exact)in<float>(in<void *>(of<uint8_t *>(0xb44910, self) + 0x40, 0xa4), 0x10) * 0.333330005f);
    const float MOST = 1.5f, some = large > 0 ? large : 0;
    ask(shapes, AS_LARGE_AS, MOST > some ? some : MOST);
    struct Met { uint8_t unknown[0x20], is_any, unknown21[0x2b]; uint32_t w; uint8_t unknown50[0xc]; uint32_t many, more; Met *own; } met;
    static_assert(offsetof(Met, w) == 0x4c && offsetof(Met, many) == 0x5c && offsetof(Met, own) == 0x64);
    met.is_any = 0, met.w = NO_NUMBER, met.many = met.more = 0, met.own = &met;
    if (!ask<uint8_t>(shapes, MAY_STAND, (uint32_t)cell.x, (uint32_t)cell.z, 0x14u, &met)) {
        tell(0xbad230, places, which);
        return nullptr;
    }
    return made_new(0xc0, 0xb2d830, 0u, 0u, 0u);
}

// ---- 0x763440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall viewing_goes_on(uint8_t *self, float time) {   // from a seat at a window, or at a telescope: walks up to it, looks for a while, says what it was like, and leaves
    g_repeats_zzzzzzze++;
    enum : uint32_t { SEAT_KIND = 0x1311260, SCOPE_KIND = 0x13112f0, MOVES_LAST = 0xfc35d8, BEGINS_FOR = 0xfc3a28, ENDS_FOR = 0xfc3a30 };
    enum Guest : uint32_t { POSE = 0x50, MOVE = 0xb8, MOVED_FOR = 0xbc, WALKS = 0x118, IS_BUSY = 0x1a4, LOOKS_AT = 0x1bc, DOES = 0x190, STEP = 0x194, MOVE_AFTER = 0x318, LIKES = 0x40c, VIEW = 0x4ac, REMARKS = 0xe0, MOVES_ON = 0x13c };
    enum : uint32_t { VIEWS = 0x11, SEEN_FOR = 0xc };
    enum Step : uint32_t { COMES, SITS, LOOKS, BENDS, RISES };
    const float WELL = 0.7f, BADLY = 0.3f;
    void *const handle = in<void *>(self, LOOKS_AT + 4);
    uint8_t *seat = nullptr, *scope = nullptr;
    if (in(handle, 0xc)) seat = part_of(self + LOOKS_AT + 4, SEAT_KIND), scope = part_of(self + LOOKS_AT + 4, SCOPE_KIND);
    bool is_over = !seat && !scope;
    uint32_t &step = in(self, STEP), &move = in(self, MOVE);
    float &moved_for = in<float>(self, MOVED_FOR);
    const auto is_at = [&](uint32_t which) { return in(self, DOES) == VIEWS && step == which; };
    const auto moves_as_before = [&] { move = in(self, MOVE_AFTER); };
    const auto says = [self](uint32_t what) {   // (about nothing)
        call_in_place(in(*(void **)self, REMARKS), self, 0x2c, [](uint8_t *area, void *its) {
            in_place::reference_null((uint32_t *)(area + 0x18));
            in_place::reference_null((uint32_t *)(area + 4));
            *(uint32_t *)area = *(const uint32_t *)its;
        }, &what);
    };
    const auto leaves = [&] {
        uint8_t *const reference = self + LOOKS_AT;
        forget(reference);
        refer(reference, called<uint8_t *>(0x805750));
        tell(0x7cd220, self, 0u, 0u);
        if (seat) tell(0x8b24f0, seat, self);
        in(self, IS_BUSY) = 0;
        ask(self, MOVES_ON);
        moves_as_before();
        moved_for = 0;
        of(0x760810, self);
    };
    if (is_at(COMES)) {
        if (!seat && !scope) return leaves();
        of(0x7c3100, self);
        const auto walks = [&](const void *to, const void *ahead, float by) { return tell<uint8_t>(0x7c2f40, self, to, ahead, by) != 0; };
        bool is_there = false;
        if (seat) {
            const float by = kept((Exact)time * in<float>(self, WALKS));
            uint32_t room[4], other_room[4];
            const void *const ahead = tell<const void *>(0x8b0350, seat, room);
            if (!walks(tell<const void *>(0x8b23b0, seat, other_room, self), ahead, by)) {
                step = SITS;
                ask(self, MOVES_ON);
                moves_as_before();
                moved_for = 0;
                is_there = true;
            }
        }
        if (!is_there && scope) {
            Matrix pose;
            tell(0x8b5380, scope, &pose);
            if (!walks(&pose.all[12], &pose.all[8], kept((Exact)time * in<float>(self, WALKS)))) step = BENDS, move = 0x114, moved_for = 0;
        }
    }
    if (scope) {
        if (is_at(BENDS) && !(moved_for < at<float>(BEGINS_FOR))) {
            moved_for = 0, move = 0x115, step = SITS;
            of(0x8b6e60, scope);
        }
        if (is_at(RISES) && !(moved_for < at<float>(ENDS_FOR))) is_over = true;
        if (is_at(SITS)) {
            Matrix room;
            in<Matrix>(self, POSE) = *tell<const Matrix *>(0x8b5380, scope, &room);
            const float chance = kept((Exact)time * 0.0333333351f);
            if (luck() < chance) {
                moved_for = 0, move = 0x116, step = RISES;
                of(0x7cadd0, self);
                of(0x8b6fb0, scope);
            }
        }
    }
    const auto view = [self]() -> void *& { return in<void *>(self, VIEW); };
    if (seat) {
        if (is_at(SITS)) {   // (from as high as the eyes are)
            deleted(view());
            Matrix eyes = in<Matrix>(self, POSE);
            eyes[13] = kept((Exact)eyes[13] + 1.3f);
            struct Wide { float one, other; };
            void *const room = memory(0xc0);
            view() = room ? tell<void *>(0x8aee00, room, 0u, &eyes, Wide{1, 0.5f}) : nullptr;
            step = LOOKS;
        }
        if (is_at(LOOKS)) {
            const float lasts = at<const float[]>(MOVES_LAST)[move];
            if (lasts <= moved_for) {
                moved_for = kept((Exact)moved_for - lasts);
                ask(self, MOVES_ON);
            }
            moves_as_before();
            if (!view()) return leaves();
            if (in<float>(view(), SEEN_FOR) > 10.0f) {
                float &likes = in<float>(self, LIKES);
                const Exact seen = of<Exact>(0x8afff0, view());
                if (seen > WELL) {
                    const Exact more = (Exact)likes + BADLY;
                    likes = kept(more);
                    if (more > 1.0f) likes = 1;
                    of(0x760650, self);
                    says(0x55);
                } else if (seen < BADLY) {
                    const Exact less = (Exact)likes - BADLY;
                    likes = kept(less);
                    if (less < 0) likes = 0;
                    tell(0x7c31e0, self, 0x1eu, 0u);
                }
                if (of<Exact>(0x8ae2d0, view()) > WELL) {
                    static const uint8_t PLEASED[] = {0x61, 0x62, 0x63, 0x64, 0xa6, 0xa7, 0xf4, 0xf5}, AMAZED[] = {0x65, 0x66, 0x67, 0x68, 0xa8, 0xa9, 0xf6, 0xf7};
                    const auto kind = [&] { return of(0x8ae2e0, view()); };
                    if (luck() < 0.3f && kind()) {
                        const uint8_t *const all = luck() < 0.8f ? PLEASED : AMAZED;
                        const uint32_t which = kind() - 1;
                        if (which < 8) says(all[which]);
                    } else says(0x56);
                }
                deleted(view());
                view() = nullptr;
                return leaves();
            }
        }
    }
    if (is_over) leaves();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8c0170[] = {0x83, 0xec, 0x1c, 0x53, 0x8b, 0xd9, 0x83, 0xfb, 0x01, 0x89, 0x5c, 0x24, 0x0c, 0x0f};
REWRITE("RepeatsZZZZZZZE::StretchesJoined", 0x8c0170, first_0x8c0170, (&stretches_joined), &g_repeats_zzzzzzze);
static const uint8_t first_0x684c40[] = {0x83, 0xec, 0x30, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x24, 0x01, 0x00, 0x00, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZZE::LetterTyped", 0x684c40, first_0x684c40, (&letter_typed), &g_repeats_zzzzzzze);
static const uint8_t first_0xc617f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0xf7};
REWRITE("RepeatsZZZZZZZE::SpriteDrawn", 0xc617f0, first_0xc617f0, (&sprite_drawn), &g_repeats_zzzzzzze);
static const uint8_t first_0x4988c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3b, 0xf7, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZE::NamesPainted", 0x4988c0, first_0x4988c0, (&names_painted), &g_repeats_zzzzzzze);
static const uint8_t first_0x718370[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x57};
REWRITE("RepeatsZZZZZZZE::PathPointedAt", 0x718370, first_0x718370, (&path_pointed_at), &g_repeats_zzzzzzze);
static const uint8_t first_0xb2da50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2c, 0x28, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZE::StandMade", 0xb2da50, first_0xb2da50, (&stand_made), &g_repeats_zzzzzzze);
static const uint8_t first_0x763440[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd4, 0x09, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZE::ViewingGoesOn", 0x763440, first_0x763440, (&viewing_goes_on), &g_repeats_zzzzzzze);
