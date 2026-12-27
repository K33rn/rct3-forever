// Many kinds again, larger ones: a colour's window, emitters begun, guests timed, matrices drawn, lists made anew, ratings told, stations looked for, places in order, animals bought and fed.
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzz;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void *array_of(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {   // (how many is kept before them)
    uint32_t *const room = (uint32_t *)room_for_many(many * size + 4);
    if (!room) return nullptr;
    *room = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, size, many, maker, ender);
    return room + 1;
}
void array_ended(void *all, uint32_t size, uint32_t ender) {
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, ender);
    freed(room);
}
void unlinked(Node *node) {   // (when it is in a list)
    if (!node->prev || !node->next || node->next->prev != node || node->prev->next != node) return;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node->prev = nullptr;
}
struct Matrix { float all[16]; };
constexpr Matrix SAME = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
struct Rect { float left, top, right, bottom; };
enum : uint32_t { CARD = 0x13d0db8, WRITER = 0x12f84c8, FINDER = 0x1306cd0, CARS_KIND = 0x130b5c8, PIECES_KIND = 0x12f5608 };
constexpr float TWO_PI = 6.2831855f;

void writer_there() {   // (it keeps itself)
    if (at(WRITER)) return;
    if (void *const room = memory(0x38)) of(0x699ea0, room);
}
void finder_there() {
    if (!at(FINDER)) made_new(0xe4, 0x7b6180, 0u);
}
void nothing_twice(uint8_t *area) {   // two references to nothing, given where they are made
    enum : uint32_t { REFERENCE = 0x14 };
    of(0x42e030, area + 4 + REFERENCE);
    of(0x42e030, area + 4);
}
void says(uint8_t *guest, uint32_t what) {   // a guest, about nothing
    enum : uint32_t { SAYS = 0xe0 };
    call_in_place(in(*(void **)guest, SAYS), guest, 4 + 2 * 0x14, [](uint8_t *area, void *context) {
        nothing_twice(area);
        *(uint32_t *)area = *(const uint32_t *)context;
    }, &what);
}

// ---- 0xacad60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colour_shown(uint8_t *self) {   // the four parts of a colour as numbers, over what is chosen
    g_repeats_zzzzzz++;
    enum : uint32_t { CHOSEN = 0xe8, PICKER = 0x13ce468, COLOUR = 0x40, LEFT = 0x7c, RIGHT = 0x84, SHADOW = 0x12f9cc4, FONT = 0x1301978, BLACK = 0xff000000 };
    static const uint32_t PARTS[] = {2, 1, 0, 3};
    of(0x6ace50, self);
    if (!other<PICKER>(self, CHOSEN)) return;
    writer_there();
    const uint32_t shadow = at(SHADOW), font = at(FONT);
    void *const writer = at<void *>(WRITER);
    for (int32_t i = 0; i < 4; i++) {
        Rect where;
        const auto across = [self](int32_t n) { return kept(((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT)) * n * (1.0f / 6)); };
        where.right = across(i + 1), where.left = across(i);
        where.top = 0, where.bottom = 17;
        const uint32_t colour = in(other<PICKER>(self, CHOSEN), COLOUR);
        char letters[0x14];
        print(letters, "%d", colour >> PARTS[i] * 8 & 0xff);
        const Text text(wide_text(letters));
        uint32_t with = BLACK;
        tell(0x695220, writer, &where, &text.block, &with, font, shadow, shadow, 1u, 2u, 0u, 0u);
    }
}

// ---- 0x9c65b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall emitter_begun(uint8_t *self) {
    g_repeats_zzzzzz++;
    struct Phase { float height, time; uint32_t unknown[0x1c]; int32_t last; uint32_t unknown7C[5]; };
    static_assert(sizeof(Phase) == 0x90 && offsetof(Phase, last) == 0x78);
    enum : uint32_t { EVERY = 0x4c, GIVEN = 0x54, GIVEN_MANY = 0x58, SOUND_NAME = 0x5c, LONG = 4, PHASES = 0x94, PHASES_MANY = 0x9c, NOW = 0xa0, BEFORE = 0xa4, TIMES = 0xc4, ALL = 0xcc, MANY = 0xd0, SOUND = 0xd4, WHOSE = 0xd8, PARTICLES = 0x1341548, REFERENCE = 0x14 };
    constexpr float LEAST_TIME = 0.05f, LOWEST = -100;
    in<void *>(self, WHOSE) = self;
    if (in<int32_t>(self, TIMES) < 0) in(self, TIMES) = 1;
    if (in<float>(self, EVERY) < LEAST_TIME) in<float>(self, EVERY) = LEAST_TIME;
    const int32_t many = in<int32_t>(self, GIVEN_MANY);
    if (void *const before = in<void *>(self, ALL)) {
        freed(before);
        in(self, ALL) = 0;
    }
    if (many) in<void *>(self, ALL) = room_for_many(many * 4);
    in<int32_t>(self, MANY) = many;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const its = part_of(&in(in<uint8_t *>(self, GIVEN), i * REFERENCE + 4), PARTICLES);
        const auto one = [=]() -> uint8_t *& { return in<uint8_t **>(self, ALL)[i]; };
        one() = its;
        made_known(one());
        tell(0x9cbc50, one(), in(self, WHOSE));
    }
    in<float>(self, NOW) = in<float>(self, BEFORE) = -1;
    for (int32_t i = 0; i < in<int32_t>(self, PHASES_MANY); i++) {
        Phase &phase = in<Phase *>(self, PHASES)[i];
        phase.last = -1;
        if (phase.time < LEAST_TIME) phase.time = LEAST_TIME;
        if (phase.height < LOWEST) phase.height = 0;
    }
    const auto keeper = [] { return called<void *>(0x477680); };
    in(self, SOUND) = in(in<void *>(self, SOUND_NAME), LONG) ? tell(0x9cea90, keeper(), self + SOUND_NAME) : 0;
    tell(0x9ceae0, keeper(), self);
}

// ---- 0x7f9bc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_timed(uint8_t *self, float time) {
    g_repeats_zzzzzz++;
    enum : uint32_t { STATE = 0x190, HOW = 0x194, IS_HELD = 0x274, HIGH = 0x408, OWN_HIGH = 0x418, LOOK = 0x428, WAITED = 0x5a4, SINCE = 0x5a8, FAMILY = 0x5bc, TALK = 0x5c0, TALKED = 0x5c4, TALK_KIND = 0x5c8, ITS_HIGH = 0xb8, IS_LONG = 0x44 };
    enum State : uint32_t { QUIET = 8, LEAVING = 10, IN_PARK = 14, FIRST_OF_FOUR = 0x102, LAST_OF_FOUR = 0x105, RIDING = 0x16 };
    enum : uint32_t { LEFT_HOW = 4, LEFT_KIND = 11, ASKS = 0xf0, SEARCH = 0xf74e70 };
    constexpr float BETWEEN = 3;
    in<float>(self, TALKED) = kept((Exact)time + in<float>(self, TALKED));
    in<float>(self, LOOK + 4) = in<float>(self, LOOK) = 0.5f;
    in(self, LOOK + 8) = 0;
    in(self, OWN_HIGH) = in(in<void *>(self, FAMILY), ITS_HIGH);
    in(self, HIGH) = in(in<void *>(self, FAMILY), ITS_HIGH);
    in<float>(self, WAITED) = kept((Exact)time + in<float>(self, WAITED));
    const Exact since = (Exact)time + in<float>(self, SINCE);
    in<float>(self, SINCE) = kept(since);
    if (since > BETWEEN) {
        in(self, SINCE) = 0;
        if (of<uint8_t>(0x7f8360, self)) {
            struct Search { uint32_t table, asks, found; void *who; };
            Search *const made = (Search *)memory(sizeof(Search));
            if (made) *made = {SEARCH, ASKS, 0, self};
            finder_there();
            tell(0x7b5010, at<void *>(FINDER), made);
            deleted(made);
        }
    }
    tell(in(self, STATE) == RIDING ? 0x7f83c0 : 0x76d890, self, time);
    void *const talk = in<void *>(self, TALK);
    if (!talk || in(self, IS_HELD)) return;
    const uint32_t state = in(self, STATE);
    if (in<uint8_t>(talk, IS_LONG)) {
        if (state != QUIET && state != LEAVING && state != IN_PARK && !(state >= FIRST_OF_FOUR && state <= LAST_OF_FOUR)) of(0x6fd190, talk);
    } else if (state == QUIET || state == LEAVING) of(0x6fc880, talk);
    else if (state == IN_PARK && in(self, HOW) == LEFT_HOW) {
        static const char TOLD[] = "VIP_LeftPark";
        call_in_place_fast(0x620470, (uint32_t)(uintptr_t)TOLD, 0, 0x14, [](uint8_t *area, void *who) { in_place::reference_to((uint32_t *)area, who); }, self);
        void *const its = in<void *>(self, TALK);
        in(self, TALKED) = 0;
        in(self, TALK_KIND) = LEFT_KIND;
        of(0x6fc880, its);
    }
}

// ---- 0x749810 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall body_placed(uint8_t *self, Matrix *to, uint32_t part, const Matrix *from) {   // the head turned to what is looked at
    g_repeats_zzzzzz++;
    enum : uint32_t { BODIES = 0xd94, BODY_SIZE = 0x10, WHICH = 0xc, SHAPE_SIZE = 0x1c, SHAPE = 0x14, POSES = 0x2b0, POSE = 0xde4, POSED = 0xde8, NOD = 0xdf4, TURN = 0xdf8, JOINTS = 0xe10, FLAGS = 0xe20, IS_LOOKING = 1, HOW = 0xef0 };
    enum Part : uint32_t { HEAD = 2, NECK };
    static const uint8_t BODY_OF[] = {1, 1, 0, 0};
    Matrix turned = SAME;
    tell(0xc208c0, &turned, kept((Exact)in<float>(self, NOD) * TWO_PI));
    tell(0xc20680, &turned, kept((Exact)in<float>(self, TURN) * TWO_PI));
    const auto shape = [self](uint32_t which) {
        uint8_t *const body = self + BODIES + which * BODY_SIZE;
        return in<void *>(in<uint8_t *>(body, 0) + in(body, WHICH) * SHAPE_SIZE, SHAPE);
    };
    const auto pose = [self] { return self + POSES + in(self, POSE) * 8; };
    if (part == HEAD || part == NECK) {
        void *const its = shape(0);
        if ((self[FLAGS] & IS_LOOKING) && its) tell(0x7bedb0, its, self + JOINTS, &turned, in(pose(), 0), in(self, POSED), (uint32_t)self[HOW]);
    }
    if (tell<uint8_t>(0x7bf550, shape(BODY_OF[part]), to, part, (uint32_t)*pose(), in(self, POSED), self + JOINTS, from, (uint32_t)self[HOW])) return;
    *to = *from;
}

// ---- 0x490a60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall kinds_window_filled(uint8_t *self) {   // a button for each kind, one under the other
    g_repeats_zzzzzz++;
    enum : uint32_t { BUTTONS = 0x158, MANY = 0x15c, KEEPER = 0x12f4658, ALL = 0x40, ALL_MANY = 0x44, KIND = 0x12f4680, KIND_SIZE = 0x1c, BUTTON_SIZE = 0xe8, HOW = 6 };
    constexpr float HIGH = 25, TOP = 35, LEFT = 10, RIGHT = 360;
    const auto buttons = [self]() -> void **& { return in<void **>(self, BUTTONS); };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        void *const one = buttons()[i];
        buttons()[i] = nullptr;
        deleted(one);
    }
    uint8_t *keeper = at<uint8_t *>(KEEPER);
    if (!keeper) keeper = (uint8_t *)made_new(0x48, 0x490530, 0u, 0u, 0u);
    const int32_t many = in<int32_t>(keeper, ALL_MANY);
    if (void *const before = buttons()) {
        freed(before);
        buttons() = nullptr;
    }
    if (many) buttons() = (void **)room_for_many(many * 4);
    in<int32_t>(self, MANY) = many;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        void *button = memory(BUTTON_SIZE);
        if (button) button = tell<void *>(0x48daa0, button, other<KIND>(in<uint8_t *>(keeper, ALL), i * KIND_SIZE));
        buttons()[i] = button;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const Exact top = (Exact)i * HIGH + TOP;
        const Rect where = {LEFT, kept(top), RIGHT, kept(top + HIGH)};
        tell(0x6b1640, buttons()[i], (uint32_t)HOW, self, &where);
    }
}

// ---- 0x416650 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall flash_drawn(uint8_t *self) {   // over the whole screen, then what is written on it
    g_repeats_zzzzzz++;
    enum : uint32_t { SCREEN = 0x1103c58, DRAWS = 0x50, STATE = 0x174, WAIT = 0x128, HAS_TEXTS = 0x178, HAS_PICTURE, BRIGHT = 0xc, TEXTURE = 0xe8, SHAPE = 0x100, TEXTS = 0x14, TEXTS_MANY = 0x20, TEXT_SIZE = 0x50 };
    enum : uint32_t { PLACED = 0xb8, DRAWN_WITH = 0xac, DRAWN = 0x44, WHITE = ~0u };
    const Matrix unmoved = SAME;
    ask(at<void *>(CARD), PLACED, 0u, &unmoved);
    if (in(self, STATE) <= 1 || in<float>(self, WAIT) > 0) return;
    void *const draws = in<void *>(at<void *>(SCREEN), DRAWS);
    if (self[HAS_PICTURE]) {
        uint32_t room[4];
        struct { uint32_t colour, texture; } look;
        look.colour = *tell<const uint32_t *>(0x402c40, room, 1.0f, 1.0f, 1.0f, kept((Exact)in<float>(self, BRIGHT) * 0.5f));
        look.texture = in(self, TEXTURE);
        uint32_t state[8];
        const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
        const uint32_t begun = tell(0x4164c0, state, &look.colour, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
        ask(draws, DRAWN_WITH, look.texture, begun);
        ask(draws, DRAWN, in(self, SHAPE));
    }
    if (self[HAS_TEXTS])
        for (int32_t i = 0; i < in<int32_t>(self, TEXTS_MANY); i++) ((uint32_t(__fastcall *)(void *, void *, float, uint32_t, uint32_t, uint32_t, uint32_t))0xbf7530)(draws, in<uint8_t *>(self, TEXTS) + i * TEXT_SIZE, 5, WHITE, 1, 1, 1);
}

// ---- 0x886620 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mark_taken(uint8_t *self, const float *where) {   // the one there, or a new one; it is kept from passing those beside it
    g_repeats_zzzzzz++;
    struct Name { uint32_t words[5]; };
    enum : uint32_t { LEFT = 0x7c, RIGHT = 0x84, BOX = 0xd4, LONG = 0xdc, CURVE = 0xf0, MANY = 0xf4, ALL = 0xfc, WHICH = 0x100, VALUE = 0x104, LOW = 0x108, HIGH = 0x10c };
    enum : uint32_t { LOCKED = 0x200006b, HELD = 0x200001d, MOVES = 0x4000000, LINE = 0x345, IS_DOWN = 0x64, MOVER_SIZE = 0x268 };
    constexpr float EDGE = 4;
    int32_t which = tell<int32_t>(0x8847a0, self, *where);
    if (which >= in<int32_t>(self, MANY) || !tell<uint8_t>(0x884890, self, which, where)) {
        const Exact wide = (Exact)in<float>(self, RIGHT) - in<float>(self, LEFT) - 2 * EDGE;
        which = tell<int32_t>(0x8849b0, self, kept(((Exact)where[0] - EDGE) / wide * in<float>(self, LONG)));
        of(0x8860f0, in<void *>(self, CURVE));
    }
    const auto all = [self] { return in<uint8_t *>(self, ALL); };
    const auto name = [](Name &to, uint32_t kind) { tell(0xbd1940, &to, kind, 0u, 0u, 0u); };
    in<int32_t>(self, WHICH) = which;
    in(self, VALUE) = in(all(), which * 4);
    Name locked, held;
    name(locked, LOCKED);
    name(held, HELD);
    uint8_t keys[0xa4];
    tell(0x6b2ff0, keys, ".\\Code\\Common\\SIDSoundEditor.cpp", (uint32_t)LINE, 0u, self, &held, &locked);
    if (keys[IS_DOWN]) {
        void *const curve = in<void *>(self, CURVE);
        in<float>(self, LOW) = tell<float>(0x885ad0, curve, in(self, VALUE));
        in<float>(self, HIGH) = tell<float>(0x885c80, curve, in(self, VALUE));
    } else {
        in(self, LOW) = which > 0 ? in(all(), which * 4 - 4) : 0;
        in(self, HIGH) = which < in<int32_t>(self, MANY) - 1 ? in(all(), which * 4 + 4) : in(self, LONG);
    }
    if (void *const mover = memory(MOVER_SIZE)) {
        Name none, moves;
        name(none, 0);
        name(moves, MOVES);
        tell(0x683060, mover, 0u, 0u, self + BOX, where, 1u, &moves, &none);
    }
    of(0x6b36d0, keys);
}

// ---- 0x6aaaa0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall words_written(uint8_t *self, uint32_t to) {
    g_repeats_zzzzzz++;
    enum : uint32_t { WORDS = 0xf4, LEFT = 0x7c, TOP = 0x80, RIGHT = 0x84, BOTTOM = 0x88, HOW = 0xdc, SHADOW = 0xe4, COLOUR = 0xe8, FONT = 0xf4, EDGE = 0x108 };
    enum How : uint32_t { ACROSS = 6, ACROSS_SECOND = 2, ACROSS_THIRD = 4, IS_CUT_AT = 3, DOWN = 0x30, DOWN_SECOND = 0x10, DOWN_THIRD = 0x20 };
    Text words;
    ask(self, WORDS, &words.block);
    if (!words.block->length) return 0;
    writer_there();
    const uint32_t how = in(self, HOW), across = how & ACROSS, down = how & DOWN;
    const float wide = kept((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT)), edge_x = in<float>(self, EDGE), edge_y = in<float>(self, EDGE + 4);
    const Rect where = {edge_x, edge_y, kept((Exact)wide - edge_x), kept((Exact)in<float>(self, BOTTOM) - in<float>(self, TOP) - edge_y)};
    return tell(0x692950, at<void *>(WRITER), to, &where, &words.block, in(self, FONT), in(self, COLOUR), in(self, SHADOW), across == ACROSS_SECOND ? 1u : across == ACROSS_THIRD ? 2u : 0u, down == DOWN_SECOND ? 1u : down == DOWN_THIRD ? 2u : 0u, how >> IS_CUT_AT & 1);
}

// ---- 0xaf3640 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall layer_put(uint8_t *self, float where, void *layer) {   // among the others, before the first that ends past it
    g_repeats_zzzzzz++;
    enum : uint32_t { LAYERS = 0x4c, MANY = 0x50, LAYER = 0x13ce600, SIZE = 0x1c, HIGH = 0xbc, TABLE = 0xf308c0, KEPT = 0x4a47b0 };
    const auto row = [self](int32_t i) { return in<uint8_t *>(self, LAYERS) + i * SIZE; };
    float end = 0;
    int32_t place = 0;
    for (; place < in<int32_t>(self, MANY); place++) {
        const Exact next = (Exact)in<float>(other<LAYER>(row(place), 0), HIGH) + end;
        if (!(next < where)) break;
        end = kept(next);
    }
    tell(0x4a61f0, self + LAYERS, in<int32_t>(self, MANY) + 1);
    for (int32_t i = in<int32_t>(self, MANY) - 1; i > place; i--) tell(KEPT, row(i), row(i - 1));
    kept_where(TABLE, layer, KEPT, [=] { return row(place); });
    of(0xaf18c0, self);
}

// ---- 0x4d7c50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ratings_told(uint8_t *self) {   // each on a line of its own
    g_repeats_zzzzzz++;
    enum : uint32_t { RIDE = 0xec, HEAD = 0xf0, LINES = 0xf4, RATED = 0xc0 };
    enum Rating : uint32_t { IS_VALID = 0, EXCITE = 4, INTENSE = 8, QUEUE = 0xc, NAUSEA = 0x10, SUNBURN = 0x14, IDEAL = 0x18, FRACTION = 0x1c };
    const auto shown = [self](uint32_t line, const char *words) { tell(0x4d7e70, in<void *>(self, line), words); };
    void *const its = ask<void *>(in<void *>(self, RIDE), RATED);
    if (!its) return (void)shown(HEAD, "No Assessment methods");
    if (!ask<uint8_t>(its, IS_VALID)) return (void)shown(HEAD, "Assessment Invalid");
    shown(HEAD, "Assessment :-");
    char lines[7][0x80];
    print(lines[0], "excite %f", (double)ask<float>(its, EXCITE));
    print(lines[1], "intense %f", (double)ask<float>(its, INTENSE, 0u, 10.0f, 5.0f, 0u));
    print(lines[2], "queue %f", (double)ask<float>(its, QUEUE, 0u));
    print(lines[3], "nausea %f", (double)ask<float>(its, NAUSEA));
    print(lines[4], "sunburn %f", (double)ask<float>(its, SUNBURN));
    print(lines[5], "ideal %f", (double)ask<float>(its, IDEAL));
    print(lines[6], "fraction %f", (double)ask<float>(its, FRACTION));
    for (uint32_t i = 0; i < 7; i++) shown(LINES + i * 4, lines[i]);
}

// ---- 0x97a4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Look { uint32_t texture; uint8_t has_shape, unknown5[3]; uint32_t state; int32_t near_by; uint8_t is_unmoved, unknown11[3]; };
void __stdcall look_changed(const Look *before, const Look *now) {   // only what is not as it was
    g_repeats_zzzzzz++;
    enum : uint32_t { DRAWN_WITH = 0xac, PLACED = 0xb8, SHAPED = 0xbc, STATE_SET = 0xa4, SHAPE = 0x12f4b0c, DEPTH_SCALE = 0x14002fc, DEPTH_FLAGS = 0x1400304, DEPTH = 0x1400160, DEPTH_MATRIX = 0x1400240 };
    if (now->texture != before->texture || now->state != before->state) {
        const uint32_t what = now->state;
        void *const card = at<void *>(CARD);
        uint32_t state[8];
        const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
        const uint32_t begun = tell(0x8534a0, state, &what, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
        ask(card, DRAWN_WITH, of(0xcc1c60, (void *)(uintptr_t)now->texture), begun);
    }
    if (now->has_shape != before->has_shape) {
        uint8_t *const shape = now->has_shape ? at<uint8_t *>(SHAPE) : nullptr;
        if (shape) {
            ask(at<void *>(CARD), SHAPED, shape + 0x30, 0xfu, 0u);
            ask(at<void *>(CARD), STATE_SET, 3u, 2u);
        } else ask(at<void *>(CARD), SHAPED, 0u, 0u, 0u);
    }
    if (now->near_by != before->near_by) {
        void *const card = at<void *>(CARD);
        at<uint16_t>(DEPTH_FLAGS) |= 1;
        at<float>(DEPTH_SCALE) = kept((Exact)now->near_by * 0.0025f + 1.0f - 1.0f);
        of(0xcd75c0, (void *)(uintptr_t)DEPTH);
        ask(card, PLACED, 2u, (uint32_t)DEPTH_MATRIX);
    }
    if (now->is_unmoved && !before->is_unmoved) {
        const Matrix unmoved = SAME;
        ask(at<void *>(CARD), PLACED, 0u, &unmoved);
    }
}

// ---- 0xa33650 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall is_design_changed(uint8_t *self, uint8_t *kept_one, uint32_t how) {
    g_repeats_zzzzzz++;
    enum : uint32_t { DESIGN = 0x9c, COLOURS = 0x68, COLOURS_MANY = 4 };
    enum Kept : uint32_t { ITS_RATINGS = 0x58, ITS_COLOURS = 0x98, ITS_DESIGN = 0xa0, ITS_HOW = 0xa8 };
    static const uint32_t RATINGS[] = {0xa32200, 0xa32320, 0xa32440};
    if (!kept_one || in(kept_one, ITS_DESIGN) != in(self, DESIGN)) return 1;
    for (uint32_t i = 0; i < 3; i++) {
        const float its = in<float>(kept_one, ITS_RATINGS + i * 4);
        if (!(of<Exact>(RATINGS[i], self) == its)) return 1;
    }
    {
        Text name, its_name;
        const Block *const own = tell<const Block *>(0xa30980, self, &name.block);
        if (tell(0xbce970, tell<Block *>(0xa290d0, kept_one, &its_name.block), own)) return 1;
    }
    for (uint32_t i = 0; i < COLOURS_MANY; i++)
        if (self[COLOURS + i] != kept_one[ITS_COLOURS + i]) return 1;
    return how != in(kept_one, ITS_HOW);
}

// ---- 0x5ae990 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall is_room_for_car(uint8_t *self, uint32_t which) {   // no stretch that one is on, nor any piece, is shorter than it
    g_repeats_zzzzzz++;
    enum : uint32_t { MADE_SIZE = 0x3f0, LONG = 0x6c, DESIGN = 0x6f8, FIRST = 0x360, PIECE_KIND = 0x12f54e0, STRETCHES = 0x110, STRETCHES_MANY = 0x114, TRACK = 0x6f4 };
    enum Track : uint32_t { MANY = 0, PIECES = 4, IS_POWERED = 0x24, OWN_MANY = 0x130, POWER_LONG = 0x144 };
    enum Part : uint32_t { KIND = 0x10, FLAGS = 0x18, IS_STATION = 0x100, NO_CAR = 24 };
    struct Stretch { uint32_t unknown, from, unknown8[2], to, unknown14[7]; };
    static_assert(sizeof(Stretch) == 0x30);
    constexpr float SPARE = 0.01f;
    void *const car = made_new(MADE_SIZE, 0x56bf80, 0u, 0u, 0u);
    tell(0x56dc80, car, self + DESIGN, self, 0u, which, 0u, 1u, 1u);
    const float its_long = in<float>(car, LONG);
    ask(car, 0, 1u);
    for (void *piece = of<void *>(0x59b030, other<PIECE_KIND>(self, FIRST)); piece; piece = of<void *>(0x5d4970, piece))
        for (int32_t i = 0; i < in<int32_t>(piece, STRETCHES_MANY); i++) {
            const Stretch &one = in<const Stretch *>(piece, STRETCHES)[i];
            if (tell<Exact>(0x5dbba0, piece, one.from, one.to) < its_long) return 0;
        }
    const auto track = [self] { return in<uint8_t *>(self, TRACK); };
    if (in(track(), IS_POWERED)) {
        void *const its = track();
        const uint8_t how = of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, its))[1];
        const float power_long = how >= 2 ? in<float>(its, POWER_LONG) : 1.0f;
        if (of<Exact>(0x5ae460, self) - power_long - SPARE < its_long) return 0;
    }
    for (int32_t i = 0;; i++) {
        void *const its = track();
        if (i >= in<int32_t>(its, of<uint8_t>(0xbb4230, its) ? MANY : OWN_MANY)) return 1;
        void *const part = in<void **>(track(), PIECES)[i];
        if (!(in(part, FLAGS) & IS_STATION) || in(part, KIND) == NO_CAR) continue;
        if (of<Exact>(0xbc78f0, part) - SPARE < its_long) return 0;
    }
}

// ---- 0x9d9f50 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall voucher_bought(uint8_t *self, int32_t months, uint32_t kind, uint32_t what, uint32_t which) {   // or let go of when it cannot be paid for
    g_repeats_zzzzzz++;
    enum : uint32_t { FROM = 0x4c, UNTIL = 0x50, KIND = 0x54, WHAT = 0x58, SHOWN = 0x5c, BANK = 0x1305dd8, CLOCK = 0x1106c54, DATE = 0x48, SPENT_ON = 0xe, SHOWN_SIZE = 0xb0, PICTURES = 0x1342788, PICTURE = 0x1342768, LOOK = 0xbc };
    enum Kind : uint32_t { BY_POST = 0, PRINTED = 2 };
    enum : int32_t { DAYS = 90 };
    void *bank = at<void *>(BANK);
    if (!bank) bank = called<void *>(0x6c1da0);
    const int32_t cost = ((int32_t(__fastcall *)(uint32_t, uint32_t))0x9d9c40)(kind, what);
    if (!tell<uint8_t>(0x6bce00, bank, cost * months, (uint32_t)SPENT_ON, 0u, 0u)) {
        deleted(self);
        return 0;
    }
    void *clock = at<void *>(CLOCK);
    if (!clock) clock = called<void *>(0x444090);
    const float now = in<float>(clock, DATE);
    in<float>(self, FROM) = now;
    in(self, KIND) = kind;
    in(self, WHAT) = what;
    in<float>(self, UNTIL) = kept((Exact)(months * DAYS) + now);
    if (kind == PRINTED || kind == BY_POST) {
        void *const shown = made_new(SHOWN_SIZE, 0xa29230, 0u, 0u, 0u);
        forget(self + SHOWN);
        refer(self + SHOWN, of<uint8_t *>(0x805700, shown));
        const Text name(wide_text("Voucher"));
        void *const found = tell<void *>(0xa2c580, at<void *>(PICTURES), &name.block);
        const uint32_t look = in(found, LOOK);
        tell(0xa297d0, part_of(&in(self, SHOWN + 4), PICTURE), look, which);
    }
    made_known(self);
    return 1;
}

// ---- 0x43a940 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tips_timed(uint8_t *self, const float *step) {   // one after the other, the next made ready as one ends
    g_repeats_zzzzzz++;
    enum : uint32_t { SHOWN = 0x14, NEXT = 0x18, IS_SHOWN = 0x2c, IS_NEXT, IS_LATER, TIME = 0x34, STATE = 0x38, HIDDEN = 0x4c };
    enum Settings : uint32_t { TIPS = 0x70, IS_OLD_KEPT = 0x8c };
    enum State : uint32_t { NOT_YET, FIRST, WAITING, PASSING };
    constexpr float WAIT = 3, PASS = 1;
    const auto settings = [] { return called<void *>(0x440fd0); };
    const bool has_tips = in(settings(), TIPS) == 1 || in(settings(), TIPS) == 3;
    if (!has_tips && in(self, STATE)) {
        for (uint32_t i = 0; i < 2; i++) {
            void *&one = in<void *>(self, SHOWN + i * 4);
            if (one) ask(one, HIDDEN);
            one = nullptr;
        }
        in(self, STATE) = FIRST;
        return;
    }
    if (!in(self, STATE)) in(self, STATE) = FIRST;
    const float time = kept((Exact)*step + in<float>(self, TIME));
    in<float>(self, TIME) = time;
    if (self[IS_LATER] && in(self, STATE) != FIRST) {
        self[IS_LATER] = 0;
        return;
    }
    const uint32_t state = in(self, STATE);
    if (state == FIRST || (state == WAITING && (time > WAIT || self[IS_NEXT]))) {
        in(self, STATE) = PASSING;
        in(self, TIME) = 0;
        for (int32_t i = state == FIRST ? 2 : 1; i; i--) {
            void *const before = in<void *>(self, SHOWN);
            in(self, SHOWN) = in(self, NEXT);
            self[IS_SHOWN] = self[IS_NEXT];
            if (!in(settings(), IS_OLD_KEPT)) {
                Text words;
                tell(0x43ab10, self, &words.block);
                self[IS_NEXT] = 0;
                in(self, NEXT) = of(0x43abe0, before, &words.block);
            } else {
                in<void *>(self, NEXT) = before;
                self[IS_NEXT] |= self[IS_SHOWN];
            }
        }
    } else if (state == PASSING && time > PASS) {
        in(self, STATE) = WAITING;
        in(self, TIME) = 0;
    }
}

// ---- cars at a station of the kind that has its own track -----------------------------------------------------------------------------------------------------------------
bool is_own_station(void *track) {
    enum : uint8_t { STATION = 0x15, LEAST = 3 };
    const auto kinds = [track] { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, track)); };
    return kinds()[1] >= LEAST && kinds()[0] == STATION;
}
struct Placed { uint8_t unknown[0x14]; float along; uint8_t unknown18[0x28]; };
struct Corner { float x, y, z, w; };
enum Piece : uint32_t { ON = 0xbc, OBJECT = 0xc, TRACK = 0x40, ITS_SHAPE = 0x98, SHAPE = 0xa8, IS_SHAPE_KNOWN = 0xac };
void track_end(uint8_t *piece, bool is_last, Placed *to) {
    of(0xbc51e0, to);
    tell(0x847530, piece + TRACK, (uint32_t)is_last, to);
}
template <class IS_OVER, class DONE> void stations_of(uint8_t *self, int32_t many, uint32_t low, IS_OVER is_over, float added, uint32_t to_add, DONE done) {   // both ends of each that a car is on, unless its shape is past a height
    enum : uint32_t { CARS = 0x28 };
    for (int32_t i = 0; i < many; i++) {
        void *const car = of<void *>(0x41b040, in<void *>(self, CARS + i * 4));
        void *const on = car ? in<void *>(in<void *>(car, ON), OBJECT) : nullptr;
        uint8_t *const piece = on ? of<uint8_t *>(0x491390, on) : nullptr;
        if (!piece || !of(0x5bffe0, piece)) continue;
        const auto track = [piece] { return of<void *>(0x5d4950, of<void *>(0x5bffe0, piece)); };
        if (!track() || !is_own_station(track())) continue;
        for (uint32_t k = 0; k < 2; k++) {
            if (is_over()) break;
            Placed place;
            track_end(piece, k, &place);
            if (!piece[IS_SHAPE_KNOWN]) {
                void *const its = in<void *>(in<void *>(piece, ITS_SHAPE), OBJECT);
                in(piece, SHAPE) = its ? of(0x41b040, its) : 0;
                piece[IS_SHAPE_KNOWN] = 1;
            }
            Corner least, most;
            most.w = least.w = FLT_MAX;
            tell(0x48caf0, in<uint8_t *>(piece, SHAPE) + TRACK, &most, &least);
            const bool is_low = least.y < in<float>(self, low);
            const bool is_high = (Exact)in<float>(self, low + to_add) + (to_add == 4 ? added : in<float>(self, low + 4)) < most.y;
            if (!is_low && !is_high) done(piece, &place);
        }
    }
}

// ---- 0xb369d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall station_looked_for(uint8_t *self, int32_t many) {   // at one place, the first that is there
    g_repeats_zzzzzz++;
    enum : uint32_t { FOUND = 0x1b8, LOW = 0x1bc, WHERE_X = 0x1c4, WHERE_Z };
    stations_of(self, many, LOW, [self] { return in(self, FOUND) != 0; }, 0.9f, 4, [self](uint8_t *piece, Placed *place) {
        if (of(0xbc5420, place) == self[WHERE_X] && of(0xbc5450, place) == self[WHERE_Z]) in<uint8_t *>(self, FOUND) = piece;
    });
}

// ---- 0xb9bc90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stations_told(uint8_t *self, int32_t many) {   // until it wants no more
    g_repeats_zzzzzz++;
    enum : uint32_t { WANTS_MORE = 0xc, TOLD = 8, LOW = 0x1c0 };
    stations_of(self, many, LOW, [self] { return !ask<uint8_t>(self, WANTS_MORE); }, 0, 8, [self](uint8_t *piece, Placed *place) { ask(self, TOLD, place, piece); });
}

// ---- 0x4914f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall is_in_the_way(uint8_t *self, int32_t many) {   // anything under it but a station that is not reached
    g_repeats_zzzzzz++;
    enum : uint32_t { THINGS = 0x28, IS_BLOCKED = 0x428, X = 0x42c, Z = 0x430, HIGH = 0x434, DESIGN = 0x9c };
    constexpr float SPARE = 1.2f;
    if (self[IS_BLOCKED]) return;
    const auto blocks = [self](void *thing) {
        uint8_t *const car = thing ? part_in(thing, CARS_KIND) : nullptr;
        if (!car) return true;
        uint32_t x, z;
        if (!tell<uint8_t>(0x827530, car + DESIGN, in(self, X), in(self, Z), &x, &z)) return false;
        void *const on = in<void *>(in<void *>(car, ON), OBJECT);
        uint8_t *const piece = on ? part_in(on, PIECES_KIND) : nullptr;
        if (!piece || !of(0x5c0040, piece)) return true;
        const auto track = [piece] { return of<void *>(0x5d4950, of<void *>(0x5c0040, piece)); };
        if (!track() || !is_own_station(track())) return true;
        float furthest = 0;
        for (uint32_t k = 0; k < 2; k++) {
            Placed place;
            track_end(piece, k, &place);
            if (!k || furthest < place.along) furthest = place.along;
        }
        return (Exact)in<float>(self, HIGH) + SPARE < furthest;
    };
    bool is_blocked = false;
    for (int32_t i = 0; i < many && !self[IS_BLOCKED]; i++)
        if (blocks(in<void *>(self, THINGS + i * 4))) is_blocked = true;
    if (is_blocked) self[IS_BLOCKED] = 1;
}

// ---- 0xb9ce90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stations_gathered(uint8_t *self, int32_t many) {   // those between two heights; or that something else is there
    g_repeats_zzzzzz++;
    enum : uint32_t { THINGS = 0x28, HIGHEST = 0x428, LOWEST = 0x42c, HAS_OTHER = 0x430, FOUND = 0x434, SHAPED = 0x12f464c, DESIGN = 0x94 };
    enum Design : uint32_t { KIND = 0x10, FLAGS = 0x18, SECOND_KIND = 0x64, IS_COVERED = 0x40, PLATFORM = 3, IS_OPEN = 7 };
    const auto station = [](void *thing) -> uint8_t * {
        uint8_t *const car = thing ? part_in(thing, CARS_KIND) : nullptr;
        void *const on = car ? in<void *>(in<void *>(car, ON), OBJECT) : nullptr;
        uint8_t *const piece = on ? part_in(on, PIECES_KIND) : nullptr;
        if (!piece || !is_own_station(of<void *>(0x5d4950, of<void *>(0x5bffe0, piece)))) return nullptr;
        void *const design = ask<void *>(piece + TRACK, DESIGN);
        return (in(design, KIND) != PLATFORM && !(in(design, FLAGS) & IS_COVERED)) || in(design, SECOND_KIND) == IS_OPEN ? piece : nullptr;
    };
    for (int32_t i = 0; i < many; i++) {
        const auto thing = [=] { return in<void *>(self, THINGS + i * 4); };
        void *const shaped = thing() ? part_in(thing(), SHAPED) : nullptr;
        Corner least, most;
        least.w = most.w = FLT_MAX;
        tell(0x48caf0, shaped, &least, &most);
        if (!(least.y < in<float>(self, LOWEST)) || !(most.y > in<float>(self, HIGHEST))) continue;
        uint8_t *const piece = station(thing());
        if (!piece) {
            self[HAS_OTHER] = 1;
            continue;
        }
        Node *const node = (Node *)memory(sizeof(Node));
        if (node) node->value = piece;
        Node *const end = in<Node *>(self, FOUND);
        node->prev = end->prev;
        end->prev->next = node;
        node->next = end;
        end->prev = node;
    }
}

// ---- 0x9328c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct TubeRow { int32_t corners; uint32_t unknown4[2]; int32_t numbers; uint32_t unknown10[7], handle, unknown30[3]; int32_t detail; };
struct TubeRows { TubeRow *all; uint32_t unknown; int32_t many; };
void __thiscall tubes_counted(const uint8_t *self, TubeRows *tubes, int32_t *corners, int32_t *numbers) {   // by how near each is, how many corners they need
    g_repeats_zzzzzz++;
    static_assert(sizeof(TubeRow) == 0x40 && offsetof(TubeRow, handle) == 0x2c);
    enum : uint32_t { SMOOTH = 0x10edb50, BY_DISTANCE = 0x10f0c3c, IS_ROUND = 1, WHERE = 0x1c };
    *corners = *numbers = 0;
    for (int32_t i = 0; i < tubes->many; i++) {
        TubeRow &row = tubes->all[i];
        const bool is_smooth = at(SMOOTH) && (*self & IS_ROUND);
        int32_t detail = 0;
        if (at<uint8_t>(BY_DISTANCE) && is_smooth) {
            uint32_t where[6];
            of(0x843900, where);
            uint8_t *const piece = part_of(&row.handle, PIECES_KIND);
            if (!piece) continue;
            ask(piece + TRACK, WHERE, where);
            const Exact far_exact = tell<Exact>(0x92e3f0, called<void *>(0x47dc30), where);
            const float far_off = kept(far_exact);
            detail = far_exact > 40 ? 0 : far_off > 30 ? 1 : far_off > 20 ? 3 : far_off > 10 ? 7 : 15;
        }
        row.detail = detail;
        const bool is_round = detail > 0 && (*self & IS_ROUND);
        if (at<uint8_t>(BY_DISTANCE) && is_round && is_smooth) {
            const int32_t half = row.corners / 2;
            *corners += (detail + 2) * half;
            *numbers += (half * 6 - 6) * (detail + 1);
        } else {
            *corners += row.corners;
            *numbers += row.numbers;
        }
    }
}

// ---- 0x991c30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall event_put(uint8_t *self, float when, void *what) {   // among the others by its time
    g_repeats_zzzzzz++;
    struct Event { float when; uint32_t reference[5]; uint32_t object; uint8_t is_kept, unknown[3]; };
    static_assert(sizeof(Event) == 0x20);
    enum : uint32_t { TABLE = 0xf7ff14, KEPT = 0x98a550 };
    struct Events { Event *all; int32_t room; uint32_t unknown; int32_t many; } &events = in<Events>(self, 0x40);
    if (events.many + 1 >= events.room) tell(0x991910, &events, events.many + 20);
    Event &added = events.all[events.many];
    added.when = when;
    kept_anew((uint8_t *)events.all[events.many].reference, TABLE, what, KEPT);
    for (int32_t i = events.many; i; i--) {
        if (!(events.all[i - 1].when > events.all[i].when)) break;
        const Event &later = events.all[i];
        const float its_when = later.when;
        struct { uint32_t words[5], object; uint8_t is_kept; } its;
        its.words[0] = 0xf26ae0, its.words[4] = (uint32_t)(uintptr_t)&its;
        uint8_t *const handle = (uint8_t *)(uintptr_t)later.reference[1];
        in(handle, 8)++;
        in<uint8_t *>(its.words, 4) = handle;
        Node *const head = in<Node *>(handle, 0x20), *const link = (Node *)(its.words + 2);
        link->next = head->next;
        head->next->prev = link;
        link->prev = head;
        head->next = link;
        its.words[0] = TABLE;
        its.object = later.object, its.is_kept = later.is_kept;
        events.all[i].when = events.all[i - 1].when;
        tell(KEPT, events.all[i].reference, events.all[i - 1].reference);
        events.all[i - 1].when = its_when;
        tell(KEPT, events.all[i - 1].reference, &its);
        reference_ended(its.words);
    }
    events.many++;
}

// ---- 0xc36d80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall strength_set(uint8_t *self, void *what, float strength, int32_t place) {   // of one place of something, listed when it is new
    g_repeats_zzzzzz++;
    struct Strength { void *what; float strength; int32_t place; };
    struct Listed { Strength *all; void *shown; uint32_t unknown; int32_t shown_place; uint32_t room, many; } &listed = in<Listed>(self, 0xa0);
    enum : uint32_t { IS_CHANGED = 8 };
    if (place < 0 || place >= of<int32_t>(0xcada40, what)) return;
    if (listed.shown && what == listed.shown && place == listed.shown_place) {
        self[IS_CHANGED] = 0;
        return;
    }
    Strength *const known = tell<Strength *>(0xc35f10, self, what, place);
    if (strength <= 0) strength = 0;
    if (known) known->strength = strength;
    else {
        Strength *const added = &listed.all[listed.many];
        listed.many++;
        if (listed.many >= listed.room) {
            const uint32_t room = listed.room * 2;
            listed.room = room;
            Strength *const all = (Strength *)array_of(room, sizeof(Strength), 0xc36180, 0xc35d20);
            for (uint32_t i = 0; i < listed.many; i++) {
                all[i].strength = listed.all[i].strength;
                all[i].what = listed.all[i].what;
                all[i].place = listed.all[i].place;
            }
            if (listed.all) array_ended(listed.all, sizeof(Strength), 0xc35d20);
            listed.all = all;
        }
        added->what = what, added->strength = strength, added->place = place;   // (as in the game: where it was to be before there was more room)
    }
    if (!listed.shown) of(0xc36880, self);
}

// ---- 0x46be00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pictures_drawn(uint8_t *self) {   // two triangles for each
    g_repeats_zzzzzz++;
    struct Point { uint32_t x, y; };
    struct Corner { Point at; float z; uint32_t colour, u, v; };
    static_assert(sizeof(Corner) == 0x18);
    struct Picture { Point first, last; };
    struct Pictures { Picture places[9], looks[9]; uint32_t colour; int32_t many; } &pictures = *(Pictures *)self;
    static_assert(offsetof(Pictures, looks) == 0x90 && offsetof(Pictures, colour) == 0x120);
    enum : uint32_t { CORNERS = 6, FORMAT = 0x1201, TRIANGLES = 3, HOW = 0x40000000, OPENED = 8, CLOSED = 0xc, DRAWN = 0x44, DELETED = 4 };
    const auto let_go_of = [](uint8_t *thing) { return --in<uint16_t>(thing, 4) == 0; };
    uint8_t *const corners = ((uint8_t * (__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(pictures.many * CORNERS, FORMAT, 3);
    uint8_t *const shape = ((uint8_t * (__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(TRIANGLES, corners, 0, HOW, 0, 0, 0, 0, 0, 0);
    Corner *to = ask<Corner *>(corners, OPENED, 0u, pictures.many * CORNERS, 0u);
    for (int32_t i = 0; i < pictures.many; i++) {
        const Picture &look = pictures.looks[i];
        const auto on_screen = [](Point from) {
            Point made;
            ((void(__fastcall *)(Point *, const Point *))0x6acad0)(&made, &from);
            return made;
        };
        const Point first = on_screen(pictures.places[i].first), last = on_screen(pictures.places[i].last);
        const auto corner = [&](bool is_right, bool is_low) {
            *to++ = {{is_right ? last.x : first.x, is_low ? last.y : first.y}, 1, pictures.colour, is_right ? look.last.x : look.first.x, is_low ? look.last.y : look.first.y};
        };
        corner(false, true);
        corner(true, true);
        corner(false, false);
        corner(false, false);
        corner(true, true);
        corner(true, false);
    }
    ask(corners, CLOSED);
    ask(at<void *>(CARD), DRAWN, shape);
    if (let_go_of(corners)) ask(corners, 0, 1u);
    if (let_go_of(shape)) ask(shape, DELETED);
}

// ---- 0x779d20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall riders_look_round(uint8_t *self) {   // now and then, when nobody there is of the kind that may not
    g_repeats_zzzzzz++;
    enum : uint32_t { PARK = 0x1306194, IS_OPEN = 0x1d4, OWN_MOOD = 0x40, RIDERS_MANY = 0x48, RIDERS = 0x60, RIDER = 0x130654c, RIDER_MOOD = 0x400, REFERENCE = 0x14, PEOPLE = 0x12f4e4c, FIRST = 0x64, KIND = 0xa8, GUARD = 0x12, LOOKS_ROUND = 0xb6 };
    enum Mood : uint32_t { TIRED = 0x50, MERRY = 0x54 };
    uint8_t *park = at<uint8_t *>(PARK);
    if (!park) park = called<uint8_t *>(0x708520);
    if (!in(park, IS_OPEN) || !(called<Exact>(0x475180) < 0.1f)) return;
    const auto merry = [](uint8_t *mood) { return ask<Exact>(mood, MERRY) > 1.0f; };
    const auto tired = [](uint8_t *mood) { return ask<Exact>(mood, TIRED) > 0.6f; };
    if (!merry(self + OWN_MOOD) || !tired(self + OWN_MOOD)) return;
    uint8_t *const people = at<uint8_t *>(PEOPLE);
    const Node *const first = in<const Node *>(people, FIRST);
    for (uint8_t *one = first->next ? (uint8_t *)first->value : nullptr; one; one = tell<uint8_t *>(0x4cce80, people, one))
        if (*in<const uint8_t *>(one, KIND) == GUARD) return;
    for (int32_t i = 0; i < in<int32_t>(self, RIDERS_MANY); i++) {
        uint8_t *const rider = part_of(&in(in<uint8_t *>(self, RIDERS), i * REFERENCE + 4), RIDER);
        if (!merry(rider + RIDER_MOOD) || !tired(rider + RIDER_MOOD)) continue;
        uint32_t what = LOOKS_ROUND;
        call_in_place(in(*(void **)rider, 0xe0), rider, 4 + 2 * REFERENCE, [](uint8_t *area, void *its) {
            in_place::reference_null((uint32_t *)(area + 4 + REFERENCE));
            in_place::reference_null((uint32_t *)(area + 4));
            *(uint32_t *)area = *(const uint32_t *)its;
        }, &what);
        tell(0x759690, rider, -0.01f, 0u);
    }
}

// ---- 0x8d41b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall land_begun(uint8_t *self, uint8_t wide, uint8_t high) {   // new squares, and all that knows of them told
    g_repeats_zzzzzz++;
    enum : uint32_t { SQUARES = 0x54, DRAWN = 0x7c, WATER = 0x13ce668, IS_PLAIN = 0x10edc58, WAYS = 0x12f4634, SCENE = 0x1103b6c, GUESTS = 0x13ceee8, ANIMALS = 0x13cead8, SHOWN = 0x10 };
    constexpr float SIZE = 4;
    made_known(self);
    if (void *const water = at<void *>(WATER)) of(0xafa6b0, water);
    const float size[2] = {SIZE, SIZE}, start[2] = {(float)(wide * (Exact)(-SIZE / 2)), (float)(high * (Exact)(-SIZE / 2))};
    if (void *const drawn = in<void *>(self, DRAWN)) {
        of(0x8f4a40, drawn);
        destroyed(drawn);
        in(self, DRAWN) = 0;
    }
    const auto squares = [self]() -> void *& { return in<void *>(self, SQUARES); };
    deleted(squares());
    squares() = ((void *(__fastcall *)(uint8_t, uint8_t, const float *, const float *, uint32_t))0x8c8ba0)(wide, high, start, size, !at(IS_PLAIN));
    in<void *>(self, DRAWN) = made_new(0x50, 0x8f7870, squares());
    if (squares()) {
        uint32_t room[5];
        ask(squares(), SHOWN, tell(0x4262f0, at<void *>(SCENE), room), 1u);
    }
    if (!at(WAYS)) at<void *>(WAYS) = made_new(0x24, 0x48a400);
    tell(0x48ad70, at<void *>(WAYS), squares());
    finder_there();
    tell(0x7b7a80, at<void *>(FINDER), squares());
    tell(0xb73e80, at<void *>(GUESTS), squares());
    tell(0xb5de60, at<void *>(ANIMALS), squares());
    of(0x8d3830, self);
}

// ---- 0x75c150 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_dances(uint8_t *self, uint32_t step) {   // where the music is; then has something to say of it
    g_repeats_zzzzzz++;
    enum : uint32_t { TO = 0x1c0, MUSIC = 0x1306520, WHERE = 0x80, LAST_MOVE = 0xb8, TIME = 0xbc, IS_CHILD = 0x120, STATE = 0x194, NEXT = 0x1a4, MOVE = 0x318, IS_PLEASED = 0x4a4, MOVED = 0x13c, TIMES = 0xfc35d8, ARRIVED = 1 };
    enum Says : uint32_t { NOT_FOR_ME = 0x26, LIKES_IT };
    const auto moved = [self] { ask(self, MOVED); };
    uint8_t *const music = part_of(&in(self, TO), MUSIC);
    if (!music) {
        tell(0x7cd220, self, 0u, 0u);
        in(self, NEXT) = 0;
        moved();
        in(self, LAST_MOVE) = in(self, MOVE);
        in(self, TIME) = 0;
        return;
    }
    const float its_time = at<const float>(TIMES + in(self, LAST_MOVE) * 4);
    if (its_time <= in<float>(self, TIME)) {
        in<float>(self, TIME) = kept((Exact)in<float>(self, TIME) - its_time);
        moved();
    }
    in(self, LAST_MOVE) = in(self, MOVE);
    uint32_t where[3];
    memcpy(where, music + WHERE, sizeof where);
    tell(0x7c6280, self, where, step, 0u);
    if (in(self, STATE) != ARRIVED) return;
    tell(0x7cd220, self, 0u, 0u);
    const auto one_in = [](int32_t many) { return called<int32_t>(0xddedd7) % many; };
    const auto acts = [self](uint32_t how) { tell(0x7c31e0, self, how, 0u); };
    if (!self[IS_PLEASED]) {
        const int32_t luck = one_in(3);
        acts(luck == 1 ? 0x2d : luck == 2 ? 0x18 : 0x11);
        says(self, NOT_FOR_ME);
        tell(0x759690, self, 0.1f, 0u);
        return;
    }
    if (!self[IS_CHILD]) {
        const int32_t luck = one_in(2);
        if (!luck) acts(0xab);
        else if (luck == 1) acts(0x1d);
    } else {
        const int32_t luck = one_in(3);
        acts(luck == 1 ? 0x2c : luck == 2 ? 0x14 : 0x1e);
    }
    says(self, LIKES_IT);
}

// ---- 0xb1c670 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall partner_called(uint8_t *self) {   // each given the other to go to, when they are free, well and have room
    g_repeats_zzzzzz++;
    enum : uint32_t { DEED = 0xa4, HEALTH = 0x130, NEEDS = 8, IS_EASY = 0x14, FENCES = 0x13d01e8, GUESTS = 0x13ceee8, DEED_SIZE = 0x130, OTHER = 0x78, WITH = 0x7c, IS_FIRST = 0x98 };
    if (in(self, DEED)) return nullptr;
    struct { int32_t health, room; } needs = in<decltype(needs)>(of<void *>(0xb36e30, self), NEEDS);
    if (called<const uint8_t *>(0x40eed0)[IS_EASY]) needs = {0, 0};
    if ((Exact)needs.health > (Exact)in<float>(self, HEALTH) * 100) return nullptr;
    const int32_t house = tell<int32_t>(0xb9aae0, called<void *>(0x491140), self);
    if (house == -1) return nullptr;
    float place[8];
    tell(0xb3af20, self, place);
    if ((Exact)needs.room > place[2]) return nullptr;
    void *const fences = at<void *>(FENCES);
    if (!tell(0xb91550, fences, of(0xb44ef0, self), house, 0u)) return nullptr;
    struct { uint32_t unknown[5]; void *found; } search;
    tell(0xb1b490, &search, house, self, needs.health);
    tell(0xb6c2e0, at<void *>(GUESTS), &search);
    void *const keeper = search.found ? of<void *>(0xb44ff0, search.found) : nullptr;
    if (!keeper) return nullptr;
    const auto deed = [](bool is_first) {
        uint8_t *const made = (uint8_t *)made_new(DEED_SIZE, 0xb1bd00, 0u, 0u, 0u);
        made[IS_FIRST] = is_first;
        in(made, OTHER) = 0;
        return made;
    };
    const auto joined_to = [](uint8_t *one, uint8_t *with) {
        uint32_t reference[7];
        tell(0xb1bbc0, reference, with);
        tell(0xb1b930, one + WITH, reference);
        of(0x40f730, reference);
    };
    uint8_t *const own = deed(true);
    uint8_t *const its = (uint8_t *)made_new(DEED_SIZE, 0xb1bd00, 0u, 0u, 0u);
    joined_to(its, own);
    its[IS_FIRST] = 0;
    in(its, OTHER) = 0;
    joined_to(own, its);
    tell(0xb7d0b0, keeper, its);
    return own;
}

// ---- 0xc68d80 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall words_that_fit(uint8_t *self, const float *left, const float *right, uint32_t) {   // how many letters of it there is room for
    g_repeats_zzzzzz++;
    enum : uint32_t { FIT = 0xf0, WORDS = 0xf4, KEEPER = 0x13e6d00, CHOSEN = 0xf4, SIZED = 0x6c };
    ask(at<void *>(KEEPER), CHOSEN, self);
    const float room = kept((Exact)*right - *left);
    Block &words = in<Block>(self, WORDS);
    for (uint32_t many = 1; many <= words->length; many++) {
        words->holders++;
        const Text all(words);
        {
            Text start;
            text_shared(words, *part_of_text(words, &start.block, many, -1));
        }
        float sizes[4];
        const float *const size = ask<const float *>(self, SIZED, sizes, left);
        const float wide = kept((Exact)size[2] - size[0]);
        text_shared(words, all.block);
        if (!(wide > room)) continue;
        in(self, FIT) = many - 1;
        return 1;
    }
    in(self, FIT) = words->length;
    return 1;
}

// ---- 0x5eade0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall list_in_order(uint8_t *self) {   // each line put where it belongs, then all placed again, every other one in another colour
    g_repeats_zzzzzz++;
    enum : uint32_t { LEFT = 0x7c, RIGHT = 0x84, SCROLLED = 0x154, IS_SHOWN = 0x16c, IS_CHOSEN = 0x16d, LINES = 0x170, IS_OWN = 0x154 };
    enum Colour : uint32_t { EVEN = 0x10ee9e4, ODD = 0x10ee9ec, OWN = 0x10ee9f4 };
    constexpr float HIGH = 16, EDGE = 18;
    Node *const first = in<Node *>(self, LINES);
    self[IS_SHOWN] = 0;
    Node sorted;   // (those before it are in order)
    sorted.value = nullptr;
    sorted.next = first;
    sorted.prev = first->prev;
    first->prev->next = &sorted;
    first->prev = &sorted;
    while (sorted.next->next) {
        Node *const one = sorted.next;
        unlinked(one);
        Node *before = &sorted;
        while (before->prev && before->prev->prev && tell<uint8_t>(0x5ea970, self, one->value, before->prev->value)) before = before->prev;
        one->prev = before->prev;
        before->prev->next = one;
        one->next = before;
        before->prev = one;
    }
    unlinked(&sorted);
    float top = 0;
    bool is_odd = true;
    for (const Node *node = in<const Node *>(self, LINES); node && node->next; node = node->next) {
        uint8_t *const line = (uint8_t *)node->value;
        top = kept((Exact)top - HIGH);
        const Rect where = {0, top, kept((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT) - EDGE), kept((Exact)top + HIGH)};
        tell(0x6afaf0, line, &where);
        tell(0x6ad0b0, line, at(line[IS_OWN] ? OWN : is_odd ? ODD : EVEN));
        is_odd = !is_odd;
    }
    const Rect all = {0, top, 50, 0};
    tell(0xbe7450, self + SCROLLED, &all);
    of(0x6a3e90, self);
    if (self[IS_CHOSEN]) of(0x5eaad0, self);
    of(0x6a41c0, self);
}

// ---- 0xc587f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stream_told(uint8_t *self, uint32_t what) {   // that it is to go on, to stop, or that a part was played and the next is wanted
    g_repeats_zzzzzz++;
    enum : uint32_t { FLAGS = 0x10, STARTED = 0x20, SPEED = 0x24, IS_BEHIND = 0x6c, HEAD = 0x70, LONG = 0x78, BEGIN = 0x7c, START = 0x80, PLACE = 0x84, TIMES = 0x88, HOW = 0xb4, SOURCE = 0xec, ASKED = 0xf8, LOCK = 0xfc, FROM = 0x148, NOW = 0x10f3204 };
    enum Flag : uint32_t { IS_STOPPED = 1 << 2, IS_WAITING = 1 << 4, IS_ASKED = 1 << 5, IS_TIMED = 1 << 20 };
    enum What : uint32_t { GOES_ON = 1, STOPS, PLAYED = 5 };
    enum : uint32_t { GUARD = 0x1c, HELD = 8, LET_GO = 4 };
    const auto flags = [self]() -> uint32_t & { return in(self, FLAGS); };
    const auto asked = [&] { flags() = (flags() & ~IS_WAITING) | IS_ASKED; };
    if (!of<uint8_t>(0xcb06e0, self + LOCK)) return asked();
    if (what == GOES_ON) flags() = (flags() & ~IS_ASKED) | IS_STOPPED;
    else if (what == STOPS) flags() &= ~IS_STOPPED;
    if (what != PLAYED) return;
    const auto source = [self] { return in<uint8_t *>(self, SOURCE); };
    ask(in<void *>(source(), GUARD), HELD);
    const auto place = [self]() -> int32_t & { return in<int32_t>(self, PLACE); };
    const auto left = [&] { return in<int32_t>(self, LONG) - place() + in<int32_t>(self, START); };
    const bool was_asked = flags() & IS_ASKED;
    flags() &= ~IS_ASKED;
    if (was_asked) {
        if (tell<uint8_t>(0xc168e0, source(), in(self, ASKED))) asked();
        else {
            place() += left();
            self[IS_BEHIND] = 1;
            if (!++in(self, TIMES)) in(self, TIMES) = 1;
            of(0xc51c80, self);
        }
    } else {
        const bool is_timed = flags() & IS_TIMED;
        const Exact speed = is_timed ? (Exact)(in<int32_t>(self, STARTED) - at<int32_t>(NOW)) * 1e-6f : (Exact)in<float>(self, SPEED);
        const uint32_t moves = !(speed == 0);
        const int32_t from = in<int32_t>(self, FROM) + place();
        const int32_t head = in(self, HEAD) ? place() + in<int32_t>(self, BEGIN) - in<int32_t>(self, START) + in<int32_t>(self, HEAD) : 0;
        in(self, ASKED) = tell(0xc16890, source(), from, head, left(), (float)is_timed, moves, in(self, HOW));
        asked();
    }
    ask(in<void *>(source(), GUARD), LET_GO);
}

// ---- 0xb58f40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animals_sent(uint8_t *self, void *const *animals, int32_t many) {   // to a place, those of the kind that is wanted that can reach it
    g_repeats_zzzzzz++;
    enum : uint32_t { TO = 0x108, HOW = 0x10c, WHERE = 0x100, FINDER_KEPT = 0x13d0038, FAR_MOST = 0x32 };
    enum How : uint32_t { TAME = 1, WILD = 2, GROWN = 4, YOUNG = 8 };
    enum Animal : uint32_t { AGE = 0xd8, SPEED = 0xec, HEALTH = 0x130, IS_TAME = 0x14, ADULT = 100, PLACE = 0x30 };
    enum Finder : uint32_t { FOUND = 4, FROM = 0x14, COSTS = 0x18, SPARE = 0x1c };
    const auto finder = [] {
        void *const one = at<void *>(FINDER_KEPT);
        return one ? one : called<void *>(0xb79110);
    };
    const auto is_wanted = [self](uint8_t *animal) {
        const auto how = [self] { return in(self, HOW); };
        const auto is_tame = [animal] { return in(of<void *>(0xb36e30, animal), IS_TAME) != 0; };
        const auto age = [animal] { return in<int32_t>(animal, SPEED) * in<int32_t>(animal, AGE); };
        const bool is_kind = how() & TAME ? is_tame() : how() & WILD ? !is_tame() : true;
        if (how() & GROWN ? age() < (int32_t)ADULT : (how() & YOUNG) && age() >= (int32_t)ADULT) return false;
        return is_kind;
    };
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const animal = (uint8_t *)animals[i];
        if (!animal || !is_wanted(animal)) continue;
        struct { uint32_t place[3]; float unknown; } where;
        memcpy(where.place, in<uint8_t *>(self, TO) + WHERE, sizeof where.place);
        where.unknown = FLT_MAX;
        ask(finder(), FROM, &where);
        void *const its_finder = finder();
        uint32_t costs[4];
        ask(its_finder, COSTS, tell(0xb354d0, animal, costs));
        ask(finder(), SPARE, 0u);
        const uint32_t *const from = &in(of<void *>(0xb448b0, animal), PLACE);
        const uint32_t from_x = from[0], from_z = from[2];
        void *const land = called<void *>(0x40a090);
        made_known(land);
        uint8_t x, z;
        tell(0x8bcc90, in<void *>(land, 0x54), from_x, from_z, &x, &z);
        uint32_t way[0x19];
        of(0xb0dd20, way);
        if (!ask<uint8_t>(finder(), FOUND, (uint32_t)x, (uint32_t)z, (uint32_t)FAR_MOST, way)) continue;
        const auto may_eat = [animal] { return of<uint8_t>(0xb45310, animal) && !of<uint8_t>(0xb453a0, animal) && (Exact)in<float>(animal, HEALTH) * 100 >= 0.4f; };
        if (may_eat()) {
            if (const uint32_t meal = of(0xb58950, in<void *>(self, TO))) tell(0xb47380, animal, meal);
        } else if (void *const keeper = of<void *>(0xb44ff0, animal)) tell(0xb7d000, keeper, in(self, TO));
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xacad60[] = {0x6a, 0xff, 0x68, 0x5e, 0x96, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::ColourShown", 0xacad60, first_0xacad60, (&colour_shown), &g_repeats_zzzzzz);
static const uint8_t first_0x9c65b0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xc4, 0x00, 0x00, 0x00, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZZ::EmitterBegun", 0x9c65b0, first_0x9c65b0, (&emitter_begun), &g_repeats_zzzzzz);
static const uint8_t first_0x7f9bc0[] = {0x6a, 0xff, 0x68, 0xfb, 0xaf, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::GuestTimed", 0x7f9bc0, first_0x7f9bc0, (&guest_timed), &g_repeats_zzzzzz);
static const uint8_t first_0x749810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0xd9};
REWRITE("RepeatsZZZZZZ::BodyPlaced", 0x749810, first_0x749810, (&body_placed), &g_repeats_zzzzzz);
static const uint8_t first_0x490a60[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x66, 0xee, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::KindsWindowFilled", 0x490a60, first_0x490a60, (&kinds_window_filled), &g_repeats_zzzzzz);
static const uint8_t first_0x416650[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xa1, 0x34, 0xe6, 0x0f, 0x01};
REWRITE("RepeatsZZZZZZ::FlashDrawn", 0x416650, first_0x416650, (&flash_drawn), &g_repeats_zzzzzz);
static const uint8_t first_0x886620[] = {0x6a, 0xff, 0x68, 0xb9, 0x44, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::MarkTaken", 0x886620, first_0x886620, (&mark_taken), &g_repeats_zzzzzz);
static const uint8_t first_0x6aaaa0[] = {0x6a, 0xff, 0x68, 0x83, 0xdd, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::WordsWritten", 0x6aaaa0, first_0x6aaaa0, (&words_written), &g_repeats_zzzzzz);
static const uint8_t first_0xaf3640[] = {0x6a, 0xff, 0x68, 0xf8, 0xdb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::LayerPut", 0xaf3640, first_0xaf3640, (&layer_put), &g_repeats_zzzzzz);
static const uint8_t first_0x4d7c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0x88, 0x03, 0x00, 0x00, 0xa1, 0x34};
REWRITE("RepeatsZZZZZZ::RatingsTold", 0x4d7c50, first_0x4d7c50, (&ratings_told), &g_repeats_zzzzzz);
static const uint8_t first_0x97a4f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x8b, 0x5d, 0x08, 0x8b};
REWRITE("RepeatsZZZZZZ::LookChanged", 0x97a4f0, first_0x97a4f0, (&look_changed), &g_repeats_zzzzzz);
static const uint8_t first_0xa33650[] = {0x6a, 0xff, 0x68, 0x52, 0xd2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::IsDesignChanged", 0xa33650, first_0xa33650, (&is_design_changed), &g_repeats_zzzzzz);
static const uint8_t first_0x5ae990[] = {0x6a, 0xff, 0x68, 0x3b, 0x32, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::IsRoomForCar", 0x5ae990, first_0x5ae990, (&is_room_for_car), &g_repeats_zzzzzz);
static const uint8_t first_0x9d9f50[] = {0x6a, 0xff, 0x68, 0xfe, 0x55, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::VoucherBought", 0x9d9f50, first_0x9d9f50, (&voucher_bought), &g_repeats_zzzzzz);
static const uint8_t first_0x43a940[] = {0x6a, 0xff, 0x68, 0xf8, 0x87, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::TipsTimed", 0x43a940, first_0x43a940, (&tips_timed), &g_repeats_zzzzzz);
static const uint8_t first_0xb369d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x8b, 0x45, 0x08, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZ::StationLookedFor", 0xb369d0, first_0xb369d0, (&station_looked_for), &g_repeats_zzzzzz);
static const uint8_t first_0xb9bc90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x8b, 0x45, 0x08, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZ::StationsTold", 0xb9bc90, first_0xb9bc90, (&stations_told), &g_repeats_zzzzzz);
static const uint8_t first_0x4914f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x8b, 0xd9, 0x8a, 0x83};
REWRITE("RepeatsZZZZZZ::IsInTheWay", 0x4914f0, first_0x4914f0, (&is_in_the_way), &g_repeats_zzzzzz);
static const uint8_t first_0xb9ce90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x8b, 0x45, 0x08, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZ::StationsGathered", 0xb9ce90, first_0xb9ce90, (&stations_gathered), &g_repeats_zzzzzz);
static const uint8_t first_0x9328c0[] = {0x83, 0xec, 0x24, 0x8b, 0x44, 0x24, 0x30, 0x55, 0x8b, 0x6c, 0x24, 0x30, 0x89, 0x4c};
REWRITE("RepeatsZZZZZZ::TubesCounted", 0x9328c0, first_0x9328c0, (&tubes_counted), &g_repeats_zzzzzz);
static const uint8_t first_0x991c30[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x50, 0xe6, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::EventPut", 0x991c30, first_0x991c30, (&event_put), &g_repeats_zzzzzz);
static const uint8_t first_0xc36d80[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xab, 0x0b, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::StrengthSet", 0xc36d80, first_0xc36d80, (&strength_set), &g_repeats_zzzzzz);
static const uint8_t first_0x46be00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xd9, 0x8b};
REWRITE("RepeatsZZZZZZ::PicturesDrawn", 0x46be00, first_0x46be00, (&pictures_drawn), &g_repeats_zzzzzz);
static const uint8_t first_0x779d20[] = {0x6a, 0xff, 0x68, 0xe8, 0x18, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::RidersLookRound", 0x779d20, first_0x779d20, (&riders_look_round), &g_repeats_zzzzzz);
static const uint8_t first_0x8d41b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc1, 0x78, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZ::LandBegun", 0x8d41b0, first_0x8d41b0, (&land_begun), &g_repeats_zzzzzz);
static const uint8_t first_0x75c150[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x50, 0x04, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZ::GuestDances", 0x75c150, first_0x75c150, (&guest_dances), &g_repeats_zzzzzz);
static const uint8_t first_0xb1c670[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xbe, 0x18, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::PartnerCalled", 0xb1c670, first_0xb1c670, (&partner_called), &g_repeats_zzzzzz);
static const uint8_t first_0xc68d80[] = {0x6a, 0xff, 0x68, 0xf0, 0x2a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZ::WordsThatFit", 0xc68d80, first_0xc68d80, (&words_that_fit), &g_repeats_zzzzzz);
static const uint8_t first_0x5eade0[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x70, 0x01, 0x00, 0x00, 0xc6};
REWRITE("RepeatsZZZZZZ::ListInOrder", 0x5eade0, first_0x5eade0, (&list_in_order), &g_repeats_zzzzzz);
static const uint8_t first_0xc587f0[] = {0x56, 0x8b, 0xf1, 0x8d, 0x8e, 0xfc, 0x00, 0x00, 0x00, 0xe8, 0xe2, 0x7e, 0x05, 0x00};
REWRITE("RepeatsZZZZZZ::StreamTold", 0xc587f0, first_0xc587f0, (&stream_told), &g_repeats_zzzzzz);
static const uint8_t first_0xb58f40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZ::AnimalsSent", 0xb58f40, first_0xb58f40, (&animals_sent), &g_repeats_zzzzzz);
