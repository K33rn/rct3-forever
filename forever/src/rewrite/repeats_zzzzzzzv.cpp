// The boxes that things fly in drawn all at once; a line of text drawn in the scene, always as big on the screen; the box of a message opened with
// its buttons, its text and its bar (tested by tools/equiv/tests/repeats_zzzzzzzv.inc).
#include "card_buffers.h"
#include "drawn_alike.h"
#include "exact_math.h"
#include "game_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzv;

enum Device : uint32_t { DEVICE = 0x13d0db8, GLYPH = 0x78, SHOWS_SHAPE = 0x44, LOOK_SET = 0xac, PLACED_AT = 0xb8 };
enum Shapes : uint32_t { OPENED = 8, CLOSED = 0xc, HOLDERS = 4, TRIANGLES = 3, FAN = 4, IN_ORDER = 0x40000000, ONCE = 3 };
void *corners_made(uint32_t many, uint32_t parts) { return ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(many, parts, ONCE); }
void *shape_of(uint32_t kind, void *corners, void *numbers) {
    return ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(kind, corners, numbers, IN_ORDER, 0, 0, 0, 0, 0, 0);
}
void shape_let_go(void *shape) { if (--in<int16_t>(shape, HOLDERS) == 0) ask(shape, 4); }
void buffer_let_go(void *buffer) { if (--in<int16_t>(buffer, HOLDERS) == 0) ask(buffer, 0, 1u); }
Place scaled(const Place &v, float by) { return {kept((Exact)v.x * by), kept((Exact)v.y * by), kept((Exact)v.z * by)}; }
Place sum(const Place &a, const Place &b) { return {kept((Exact)a.x + b.x), kept((Exact)a.y + b.y), kept((Exact)a.z + b.z)}; }

// ---- 0x4323f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Flying {   // one of the things that fly
    uint32_t unknown00[4];
    Place goes;
    uint32_t unknown1c, picture, unknown24[2];
    float left, top, right, bottom;
    uint32_t unknown3c;
    Bits is_at;
    uint32_t unknown4c;
    Place up;
    uint32_t unknown5c;
    Place side;
};
static_assert(offsetof(Flying, picture) == 0x20 && offsetof(Flying, left) == 0x2c && offsetof(Flying, is_at) == 0x40 && offsetof(Flying, up) == 0x50 && offsetof(Flying, side) == 0x60);
class Kinds {   // the things that fly by the picture that they are drawn with
    uint32_t words[3];

  public:
    struct Group {
        uint32_t picture;
        Flying **all;
        uint32_t room, many;
    };
    Kinds() { tell(0xbe79b0, this, 0x42f4a0u, 0u); }
    Kinds(const Kinds &) = delete;
    ~Kinds() { of(0xbe88b0, this); }
    void has(uint32_t picture, Flying *one) {
        Group *group = tell<Group *>(0xbe82b0, this, picture);
        if (!group) {
            group = (Group *)memory(sizeof(Group));
            if (group) *group = {picture, nullptr, 0, 0};
            tell(0xbe8230, this, picture, group);
        }
        enum : uint32_t { MORE = 0x32 };
        if (group->many == group->room) tell(0x42f920, &group->all, group->many + MORE);
        group->all[group->many++] = one;
    }
};
void __thiscall beams_drawn(uint8_t *self, uint8_t *looks, uint32_t colour, uint32_t what, int32_t many) {   // nine squares for each thing, a cross with a middle
    g_repeats_zzzzzzzv++;
    enum At : uint32_t { HEAP = 0x64, HEAP_MANY = 0x6c, LOOK = 4, MODEL = 0xc, MODEL_CORNERS = 4, PICTURES = 0x12f46a4, FOLDERS = 0x13d0e04, FOLDER = 0xf28424, NO_SHADE = 0x13d0e34, SQUARES = 9 };
    if (many <= 0) return;
    Kinds kinds;
    const uint32_t squares = many * SQUARES;
    bool is_made = true;
    void *const corners = corners_made(squares * 4, 0x1201);
    void *out = ask<void *>(corners, OPENED, 0u, squares * 4, 0u);
    if (!out) is_made = false;
    for (int32_t i = 0; out && i < many; i++) {
        Flying **const heap = in<Flying **>(self, HEAP);
        Flying &it = *heap[0];
        heap[0] = heap[--in<int32_t>(self, HEAP_MANY)];
        tell(0x42fe40, self, 0u);
        Place middle;
        *(Bits *)&middle = it.is_at;
        const Place goes = it.goes;
        void *const pictures = at<void *>(PICTURES);
        uint32_t picture;
        {
            const Text folder(made_by(0xbcfb10, words(FOLDER)));
            picture = tell(0x4983b0, pictures, it.picture, tell(0xbdf160, at<void *>(FOLDERS), &folder));
        }
        kinds.has(picture, &it);

        // across its way, level with the land, and at right angles to both
        const float FLAT = 0;
        const Exact y_flat = (Exact)goes.y * FLAT;
        Place side;
        side.z = kept(goes.x - y_flat), side.y = kept((Exact)goes.z * FLAT - (Exact)goes.x * FLAT), side.x = kept(y_flat - goes.z);
        const Exact wide = root(squared<12>(side.x, side.y, side.z));
        if (wide == 0) side.z = 1;
        else {
            const Exact once = 1.0f / wide;
            side = {kept(side.x * once), kept(side.y * once), kept(side.z * once)};
        }
        Exact up_x = (Exact)side.z * goes.y - (Exact)side.y * goes.z, up_z = kept((Exact)side.y * goes.x - (Exact)goes.y * side.x);
        float up_y = kept((Exact)goes.z * side.x - (Exact)side.z * goes.x);
        const Exact high = root(squared<12>(up_x, up_y, up_z));
        if (high == 0) up_z = 1;
        else {
            const Exact once = 1.0f / high;
            up_x = up_x * once, up_y = kept(up_y * once), up_z = once * up_z;
        }
        const float NARROW = 0.1f, WIDE_OUT = 0.8f, HIGH_OUT = 0.3f;
        const Place edge = scaled(side, NARROW), out_side = scaled(side, WIDE_OUT);
        it.side = out_side;
        const Place edge_up = {kept(up_x * NARROW), kept((Exact)up_y * NARROW), kept(up_z * NARROW)};
        const Exact high_x = up_x * HIGH_OUT, high_y = (Exact)up_y * HIGH_OUT, high_z = up_z * HIGH_OUT;
        const Place out_up = {kept(high_x), kept(high_y), kept(high_z)}, all_up = {kept(edge_up.x + high_x), kept(high_y + edge_up.y), kept(high_z + edge_up.z)}, all_side = sum(out_side, edge);
        it.up = out_up;
        float least[2], most[2];
        tell(0x4987c0, at<void *>(PICTURES), it.picture, least, most);
        it.left = 0, it.top = most[1], it.right = 1, it.bottom = kept((Exact)least[1] + most[1]);

        struct Corners { uint32_t words[6]; };
        const auto square = [&](const Place &where, const Place &its_up, const Place &its_side, uint32_t which) {
            out = tell<void *>(0x42f320, self, out, &where, &its_up, &its_side, in<Corners *>(in<void *>(looks, MODEL), MODEL_CORNERS) + which, colour);
        };
        const Exact left_z = (Exact)middle.z - all_side.z;
        const Place left = {kept((Exact)middle.x - all_side.x), kept((Exact)middle.y - all_side.y), kept(left_z)};
        const Place under = {kept((Exact)middle.x - all_up.x), kept((Exact)middle.y - all_up.y), kept((Exact)middle.z - all_up.z)}, over = sum(middle, all_up);
        square({kept((Exact)left.x - all_up.x), kept((Exact)left.y - all_up.y), kept(left_z - all_up.z)}, edge_up, edge, 5);
        square(under, edge_up, out_side, 6);
        square(sum(under, all_side), edge_up, edge, 7);
        square(left, out_up, edge, 3);
        square(sum(middle, all_side), out_up, edge, 4);
        square(sum(left, all_up), edge_up, edge, 0);
        square(over, edge_up, out_side, 1);
        square(sum(over, all_side), edge_up, edge, 2);
        square(middle, out_up, out_side, 8);
    }
    ask(corners, CLOSED);
    void *const numbers = card_numbers(squares * 6);
    if (uint16_t *to = card_opened<uint16_t>(numbers, squares * 6)) {
        for (uint32_t i = 0; i < squares; i++) {
            const uint16_t first = (uint16_t)(i * 4);
            for (const uint16_t corner : (const uint16_t[]){0, 2, 1, 1, 2, 3}) *to++ = first + corner;
        }
    } else is_made = false;
    card_closed(numbers);
    if (is_made) {
        void *const device = at<void *>(DEVICE);
        void *const shape = shape_of(TRIANGLES, corners, numbers);
        ask(device, LOOK_SET, in(looks, LOOK), at(NO_SHADE));
        const Matrix unmoved = UNMOVED;
        ask(device, PLACED_AT, 0u, &unmoved);
        ask(device, SHOWS_SHAPE, shape);
        shape_let_go(shape);
    }
    buffer_let_go(corners);
    buffer_let_go(numbers);
    tell(0x431810, self, &kinds, what);
}

// ---- 0xbd89e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Letter {   // (where it lies in the font's picture, and how far from the pen)
    float before, across;
    int16_t unknown08, page;
    float u0, v0, u1, v1, left, top;
};
static_assert(offsetof(Letter, u0) == 0xc && offsetof(Letter, top) == 0x20);
void __thiscall words_in_scene(uint8_t *self, const Place *from, TextBlock *const *text, int32_t many, bool is_drawn, float between, float between_words) {
    g_repeats_zzzzzzzv++;
    enum At : uint32_t { FONT_KEPT = 0x74, FONT = 0x7c, HIGH = 0x90, WIDE_AS = 0x94, FONT_LOOK = 0x14, ROWS = 0xb4, SCREEN = 0xc0, LOOK_USED = 0xac, DRAWS = 0x44, VIEW = 1, LENS = 2, SPACE = 0x20 };
    if (!tell<uint8_t>(0xbd1420, self + FONT_KEPT, 0u)) return;
    const float high = in<float>(self, HIGH), wide_as = in<float>(self, WIDE_AS), wide = wide_as != 0 ? wide_as : high;
    float *const font = in<float *>(self, FONT);
    const uint32_t look = in(font, FONT_LOOK);
    const float wide_size = kept((Exact)wide * *font), high_size = kept((Exact)high * *font);
    const Matrix view = *ask<const Matrix *>(self, ROWS, (uint32_t)VIEW);
    const float lens = (*ask<const Matrix *>(self, ROWS, (uint32_t)LENS))[0];
    const Place start = *from;
    struct { uint32_t x, y; int32_t wide, high; uint32_t unknown10[8]; } screen;
    ask(self, SCREEN, &screen);
    // what a point of the screen is, so far from the camera
    const Exact point = ((Exact)view[10] * start.z + (Exact)view[6] * start.y + (Exact)view[2] * start.x + view[14]) / lens * (2.0f / (Exact)screen.wide);
    const Place right = {kept(view[0] * point), kept(view[4] * point), kept(view[8] * point)}, up = {kept(view[1] * point), kept(view[5] * point), kept(view[9] * point)};
    Place pen;
    *(Bits *)&pen = *(const Bits *)from;
    const auto drawn = [&](const Letter &letter) {
        const float PICTURE = 256;
        struct { uint32_t words[16]; } page;
        uint8_t unused;
        const int32_t number = letter.page;
        uint8_t *const none = &unused;
        void *const its = tell<void *>(0xbd80a0, &page, &number, none, none, none, none, none, none, none, none, none, none, none, none, none, none, none);
        ask(self, LOOK_USED, look, its);
        const float across = kept(((Exact)letter.u1 - letter.u0) * PICTURE), down = kept(((Exact)letter.v1 - letter.v0) * PICTURE);
        struct Corner { float x, y, z, u, v; };
        void *const corners = corners_made(4, 0x1001);
        Corner *const to = card_opened<Corner>(corners, 4);
        // along one of the ways: the last of the three is rounded in between
        const auto z_along = [](const Place &way, float by, float size) { return kept((Exact)kept((Exact)way.z * by) * size); };
        const Exact top_x = (Exact)up.x * letter.top * high_size, top_y = (Exact)kept((Exact)up.y * letter.top) * high_size;
        const float top_z = z_along(up, letter.top, high_size);
        const Exact left_x = (Exact)right.x * letter.left * wide_size, left_y = (Exact)kept((Exact)right.y * letter.left) * wide_size;
        const float left_z = z_along(right, letter.left, wide_size);
        const float x0 = kept(kept(left_x + pen.x) + top_x), y0 = kept((left_y + pen.y) + top_y);
        const Exact z0 = (Exact)kept((Exact)left_z + pen.z) + top_z;
        const Place wide_way = {kept((Exact)across * right.x * wide_size), kept((Exact)right.y * across * wide_size), z_along(right, across, wide_size)};
        const Place high_way = {kept((Exact)down * up.x * high_size), kept((Exact)down * up.y * high_size), z_along(up, down, high_size)};
        const Exact x1 = (Exact)wide_way.x + x0, y1 = (Exact)wide_way.y + y0;
        const float y1_kept = kept(y1), z1 = kept(wide_way.z + z0), u0 = letter.u0, v0 = letter.v0, u1 = letter.u1, v1 = letter.v1;
        to[0] = {x0, y0, kept(z0), u0, v0};
        to[1] = {kept(x1), y1_kept, z1, u1, v0};
        to[2] = {kept((Exact)high_way.x + x0), kept((Exact)high_way.y + y0), kept(high_way.z + z0), u0, v1};
        to[3] = {kept(x1 + high_way.x), kept((Exact)y1_kept + high_way.y), kept((Exact)z1 + high_way.z), u1, v1};
        card_closed(corners);
        void *const shape = shape_of(FAN, corners, nullptr);
        buffer_let_go(corners);
        ask(self, DRAWS, shape);
        shape_let_go(shape);
    };
    const auto moved = [&](const Exact by) {
        const Exact x = right.x * by, y = right.y * by;
        const float z = kept(right.z * by);
        pen = {kept(x + pen.x), kept((Exact)kept(y) + pen.y), kept((Exact)z + pen.z)};
    };
    for (int32_t i = 0; i < many; i++) {
        const TextBlock *const its = *text;
        const uint16_t sign = (uint32_t)i < its->length ? its->wide[i] : 0;
        const Letter *const letter = ask<const Letter *>(at<void *>(DEVICE), GLYPH, (uint32_t)sign, font, 0u);
        if (!letter) continue;
        if (is_drawn) drawn(*letter);
        moved(((Exact)letter->across + letter->before) * wide + between);
        if (sign != SPACE) continue;
        const Exact x = (Exact)right.x * between_words, y = (Exact)right.y * between_words;
        const float z = kept((Exact)right.z * between_words);
        pen = {kept(x + pen.x), kept(y + pen.y), kept((Exact)z + pen.z)};
    }
}

// ---- 0x6a6ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
class Message {
    uint8_t *self;

  public:
    enum At : uint32_t {
        ITS_ROW = 0x14, ABOUT = 0x20, IS_OPEN = 0x24, IS_URGENT = 0x25, FRAME = 0x28, WORDS = 0x2c, BAR = 0x30, BUTTONS = 0x34, TOLD = 0x64, WRITTEN = 0x68, FIELD = 0x6c, USUAL = 0x70, CHOICES = 0x74, TEXT = 0x78, HEARD_BY = 0x7c, GONE = 4
    };
    enum : uint32_t { OPEN_ONES = 0x10ef210, OPEN_END = 0x10ef21c, FRAME_SCOPE = 0xe4, HOW_PUT = 6, PUT_IN = 0x6b1640, NAMED = 0x41c740, FRAME_NAME = 0x1305c9c, BAR_NAME = 0x1305ca0 };
    static constexpr float INSIDE = 282.0f - 12.0f - 15.0f, GAP = 8, LINE = 16;
    explicit Message(uint8_t *self) : self(self) {}
    void *frame() const { return in<void *>(self, FRAME); }
    void *&button(int32_t which) const { return in<void *>(self, BUTTONS + which * 4); }
    void put_in(void *window, Exact x0, Exact y0, Exact x1, Exact y1) const {
        const Rect to = {kept(x0), kept(y0), kept(x1), kept(y1)};
        tell(PUT_IN, window, (uint32_t)HOW_PUT, in(frame(), FRAME_SCOPE), &to);
    }

    bool is_open_already() const {   // about the same
        const uint32_t about = in(self, ABOUT);
        if (!about) return false;
        for (const Row *row = at<const Row *>(OPEN_ONES); row != (const Row *)OPEN_END; row = row->next)
            if (in(row->its, ABOUT) == about) return true;
        return false;
    }
    bool is_kept_from() const {   // (something that is going on lets no message up)
        enum : uint32_t { GOING_ON = 0x1342708, NO_MESSAGES = 0xa4 };
        if (self[IS_URGENT]) return false;
        uint8_t **const all = at<uint8_t **>(GOING_ON);
        return all && *all && (*all)[NO_MESSAGES];
    }
    void kept_as_open() const {
        self[IS_OPEN] = 1;
        uint32_t row[3];
        tell(0x6a60b0, (void *)OPEN_ONES, row, (uint32_t)OPEN_ONES, (uint32_t)OPEN_END, (uint32_t)OPEN_END, self);
        in<Bits>(self, ITS_ROW) = *(const Bits *)row;
    }
    void frame_made() const {
        void *const made = memory(0xf0);
        if (made) {
            Text name;
            const Text *const its = tell<const Text *>(NAMED, &name, at(FRAME_NAME));
            tell(0x65a2d0, made, at(FRAME_NAME), its);
        }
        if (made) tables_set(made, {{0, 0xf5f5d8}, {4, 0xf5f5c0}, {0xd4, 0xf5f5ac}}), in<void *>(made, 0xec) = self;
        in<void *>(self, FRAME) = made;
    }
    void *button_made(int32_t which) const {
        char name[0x14];
        ((int(__cdecl *)(char *, const char *, int32_t))0xddcdb5)(name, words(0xf5f7e0), which);
        void *const room = memory(0x144);
        if (!room) return nullptr;
        const Text text(wide_text(name));
        Text full;
        const Text *const its = tell<const Text *>(0x6a39d0, &full, &text, frame(), ask(frame(), 4));
        return tell<void *>(0x67c370, room, 0u, its, 1u);
    }
    float buttons_made(uint32_t choices) const {   // from the right to the left: how high they are
        enum : uint32_t { HEARS = 0x13c, TOLD_TO = 0x140, FLAGS = 0x94, IS_PRESSED_ONCE = 0x200000, HEARS_WITH = 0x6a6690, AGREES = 0x1304f94, REFUSES = 0x12fcbe4, OTHERWISE = 0x12fc030, FADED = 0x3f2f286c };
        enum : int32_t { MANY = 12, FADED_ONE = 10 };
        static const uint32_t SOUNDS[MANY] = {AGREES, REFUSES, AGREES, REFUSES, AGREES, REFUSES, REFUSES, AGREES, AGREES, REFUSES, OTHERWISE, AGREES};
        float its_high = 0;
        int32_t many = 0;
        for (int32_t i = MANY - 1; i >= 0; i--) {
            if (!(choices & 1u << i)) continue;
            void *const made = button_made(i);
            button(i) = made;
            in(made, HEARS) = HEARS_WITH;
            in<void *>(made, TOLD_TO) = self;
            tell(0x67a7a0, button(i), 1u);
            tell(0x67b4b0, button(i), SOUNDS[i], 0u);
            in(button(i), FLAGS) |= IS_PRESSED_ONCE;
            if (i == FADED_ONE) tell(0x67a8a0, button(FADED_ONE), (uint32_t)FADED);
            tell(0x67b800, button(i), at(0x12f87c4), 1u);
            void *const its = button(i);
            its_high = kept(high(its));
            const Exact n = ++many, x = (INSIDE - kept(wide(its)) * n) - n * GAP;
            put_in(its, x, GAP, wide(its) + x, high(its) + GAP);
        }
        enum Choice : uint32_t { NO = 2, CANCELLED = 8 };
        in(self, USUAL) = many == 1 ? choices : choices & NO ? (uint32_t)NO : choices & CANCELLED;
        return its_high;
    }
    float field_made(TextBlock *const &written, uint32_t how, float its_high) const {   // to write in, when there is something written: how high it is
        {
            const Text nothing(wide_text(words(0xf264ad)));
            if (tell<int32_t>(0xbce970, (void *)&written, &nothing) == 0) return 0;
        }
        enum : uint32_t { WRITES_TO = 0x124, SIZE = 0x20 };
        text_shared(in<TextBlock *>(self, WRITTEN), written);
        void *const made = made_new(0x220, 0x6846f0, 0u, 0u, at(0xf516dc), how);
        in<void *>(self, FIELD) = made;
        in<void *>(made, WRITES_TO) = self + WRITTEN;
        uint32_t room[2];
        const float its_size = ask<const float *>(made, SIZE, room)[1], top = kept((Exact)its_high + LINE);
        put_in(made, GAP, top, (Exact)INSIDE - GAP - GAP + GAP, (Exact)top + its_size + 4.0f);
        return kept(high(in<void *>(self, FIELD)) + GAP);
    }
    void words_made(TextBlock *const &text, float its_high, float field_high) const {
        enum : uint32_t { LOOK = 0x210, ITS_TEXT = 0x114, HIGH_WHEN = 0x24, EDGE = 8 };
        void *const made = made_new(0x118, 0x6ab2a0, 0u, 0u, (uint32_t)LOOK);
        in<void *>(self, WORDS) = made;
        const Exact half = wide(at<void *>(PAGE)) * 0.5f;
        const float x = in<float>(made, X0), y = in<float>(made, Y0);
        put(made, x, y, half + x, (Exact)y + 24.0f);
        const auto its = [this] { return in<void *>(self, WORDS); };
        text_shared(in<TextBlock *>(its(), ITS_TEXT), text);
        float size[2];
        text->holders++;
        tell(0x6aa4d0, its(), size, text);
        const float widest = INSIDE - LINE;
        if (size[0] > widest) {
            tell(0x6a9e50, its(), (uint32_t)EDGE, (uint32_t)EDGE);
            size[0] = widest;
            size[1] = kept(ask<Exact>(its(), HIGH_WHEN, widest));
        }
        const Exact top = (Exact)its_high + field_high + LINE;
        put_in(its(), GAP, top, (Exact)size[0] + GAP, size[1] + top);
    }
    void bar_made(float its_high) const {
        void *const made = memory(0x118);
        if (made) {
            Text name;
            const Text *const its = tell<const Text *>(NAMED, &name, at(BAR_NAME));
            tell(0x6aae60, made, at(BAR_NAME), its, 0x210u);
        }
        if (made) tables_set(made, {{0, 0xf5f6e0}, {4, 0xf5f6cc}}), in<void *>(made, 0x114) = self;
        in<void *>(self, BAR) = made;
        in(made, 0xe0) = at(0x10ef20c);
        const Exact top = ((Exact)its_high - LINE) * 0.5f + GAP;
        put_in(made, GAP, top, (Exact)INSIDE * 0.5f + GAP, top + LINE);
    }
    void middled() const {
        enum : uint32_t { WITHIN = 0x3c };
        void *const its = frame(), *const within = in<void *>(its, WITHIN);
        const Exact x = (kept(wide(within)) - wide(its)) * 0.5f, y = (Exact)kept(high(within) - high(its)) * 0.5f;
        put(its, x, y, wide(its) + x, y + kept(high(its)));
    }
};
void __thiscall message_opened(uint8_t *self, TextBlock *text, TextBlock *title, uint32_t told, uint32_t choices, TextBlock *written, uint32_t how) {
    g_repeats_zzzzzzzv++;
    using M = Message;
    const Text its_written(written), its_title(title), its_text(text);
    const M message(self);
    if (message.is_open_already()) {
        ask(self, M::GONE, 1u);
        return;
    }
    text_shared(in<TextBlock *>(self, M::TEXT), text);
    if (message.is_kept_from()) {
        ask(self, M::GONE, 1u);
        return;
    }
    message.kept_as_open();
    in(self, M::CHOICES) = choices;
    in(self, M::TOLD) = told;
    message.frame_made();
    const float its_high = message.buttons_made(choices), field_high = message.field_made(written, how, its_high);
    message.words_made(text, its_high, field_high);
    message.bar_made(its_high);
    enum : uint32_t { FITS = 0xf0, EDGE = 0x41000000, IN_FRONT = 4, IS_ASKED = 0x1305c90 };
    ask(message.frame(), FITS, (uint32_t)EDGE);
    if (void *const heard_by = in<void *>(self, M::HEARD_BY)) {
        of(0x6a0bb0, heard_by);
        at<uint8_t>(IS_ASKED) = 1;
    }
    tell(0x6b1330, message.frame(), (uint32_t)IN_FRONT, at(PAGE));
    message.middled();
    if (void *const field = in<void *>(self, M::FIELD)) of(0x6b0740, field);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4323f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x14, 0x81, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZV::BeamsDrawn", 0x4323f0, first_0x4323f0, (&beams_drawn), &g_repeats_zzzzzzzv);
static const uint8_t first_0xbd89e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZV::WordsInScene", 0xbd89e0, first_0xbd89e0, (&words_in_scene), &g_repeats_zzzzzzzv);
static const uint8_t first_0x6a6ac0[] = {0x6a, 0xff, 0x68, 0x9e, 0xd7, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZV::MessageOpened", 0x6a6ac0, first_0x6a6ac0, (&message_opened), &g_repeats_zzzzzzzv);
