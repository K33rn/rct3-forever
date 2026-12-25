// Pictures that slide over what they are on, squares drawn as far as they are seen, and which of a row of clips plays at a time.
#include "exact_math.h"
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zv;

void *device() { return at<void *>(0x13d0db8); }
Matrix4 as_it_is(float across = 1, float up = 1) { return {{{across, 0, 0, 0}, {0, up, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}}; }
float part_past_whole(float v) { return kept(v - (Exact)kept(below(v))); }
Exact sine(Exact v) {
    __asm__("fsin" : "+t"(v));
    return v;
}
Exact cosine(Exact v) {
    __asm__("fcos" : "+t"(v));
    return v;
}

// ---- a value the shaders are told -----------------------------------------------------------------------------------------------------------
struct Told {
    uint8_t *base;
    uint32_t unknown;
    uint8_t kind, many;
    uint16_t where;

    enum : uint32_t { FIRST = 0x310, SECOND = 0x320, THIRD = 0x324 };
    static Told *the(uint32_t which) { return field<Told *>(at<void *>(0x1103c58), which); }
    void is(const Matrix4 &place) {
        struct { uint8_t matrix, from; uint16_t unknown; } what = {0x1c, 0, 0};
        tell(0x4377e0, this, what, &place);
    }
    uint32_t size() const {
        const uint32_t each = at(0x10f2ba8 + kind * 4);
        if (many == 0) return each;
        if (many == 1) return 0x10;
        return many > 0x7f ? (many - 0x7f) * each + 4 : 0;
    }
    void is_at_once(const Matrix4 &place) { __builtin_memcpy(field<uint8_t *>(base, 0x14) + where, &place, size()); }
};

// ---- 0x9e66b0: a shape with two pictures that slide over it, one in the light of a place, and brighter ones over that ----------------------------
struct Light {
    uint32_t kind, unknown;
    float colour[4], shine[4], everywhere[4];
    float unknown_too[6], way[3], unknown_three, reach;
    uint32_t rest[8];
};
static_assert(__builtin_offsetof(Light, way) == 0x50 && __builtin_offsetof(Light, reach) == 0x60);
struct Pictures {
    uint8_t unknown[0x30];
    uint16_t many;
    void ***first;
    void *shown() const { return *(many ? *first : nullptr); }
};
struct Slid {
    uint8_t unknown[0x158];
    void *shape;
    uint8_t unknown_two[8];
    const Pictures *over;
    uint8_t unknown_three[0x18];
    const Pictures *under;
    uint8_t unknown_four[0x10];
    uint32_t shader;
    uint8_t unknown_five[8];
    uint32_t bright;
    uint8_t unknown_six[0x10];
    float first, second, first_bright, second_bright;   // (how far each has slid)
};
static_assert(__builtin_offsetof(Slid, over) == 0x164 && __builtin_offsetof(Slid, under) == 0x180 && __builtin_offsetof(Slid, shader) == 0x194 && __builtin_offsetof(Slid, bright) == 0x1a0 &&
              __builtin_offsetof(Slid, first) == 0x1b4);

void __thiscall slid_drawn(const Slid *self, uint32_t what, float light, float more_light, const float *from) {
    g_repeats_zv++;
    if (!at(0x10edb38)) return;
    void *const to = device(), *const shape = self->shape;
    const float way[3] = {from[4], from[5], from[6]};
    const auto slides = [](uint32_t which, float size, float across, float up) {
        Matrix4 place = as_it_is(size, size);
        place.m[2][0] = across, place.m[2][1] = up;
        Told::the(which)->is(place);
    };
    slides(Told::THIRD, 1, part_past_whole(self->first), 0);
    slides(Told::SECOND, 2, part_past_whole(self->second), part_past_whole(self->second));

    Light lit;
    of(0x4548d0, &lit);
    lit.kind = 3;
    const float grey = kept(((Exact)light + more_light) * 0.75f);
    for (int i = 0; i < 4; i++) lit.colour[i] = i == 3, lit.shine[i] = 0, lit.everywhere[i] = i == 3 ? 1 : grey;
    for (int i = 0; i < 3; i++) lit.way[i] = -way[i];
    lit.reach = 999999.875f;
    tell(0x9fbc60, singleton(0x425920), &lit);

    const auto is_bright = [] { return at<uint8_t>(0x1106dc1) != 0; };
    const bool is_plain = !is_bright();
    uint32_t made;
    const uint32_t colour = *tell<const uint32_t *>(0x402c40, &made, 1.0f, 1.0f, 1.0f, 0.7f), none = 0;
    const uint32_t under = field(self->under->shown(), 0), over = field(self->over->shown(), 0);
    struct { const void *each[16]; } settings;
    const uint8_t usual = 0;
    for (const void *&each : settings.each) each = &usual;
    settings.each[0] = &over, settings.each[1] = &under, settings.each[2] = &colour;
    if (is_plain) settings.each[3] = &none;
    uint32_t room[8];
    ask(to, 0xb0, self->shader, tell(is_plain ? 0x9e63c0 : 0x9e6290, room, settings));
    tell(0xceff50, shape, what, 0u);
    if (!is_bright()) return;
    slides(Told::THIRD, 4, 0, part_past_whole(self->first_bright));
    slides(Told::SECOND, 8, part_past_whole(self->second_bright), 0);
    tell(0xcf0c00, shape, what, 0u, self->bright, 0u, 1.0f);
}

// ---- 0x92d560: what is under water, or the like: its pictures slide, and now and then something is added where one looks from -----------------------
struct Box {
    float low[4], high[4];
};
struct Places {
    struct Node {
        Node *next, *previous;
        uint8_t *place;
    };
    uint8_t unknown[0x28];
    uint8_t changed;
    uint8_t unknown_two[3];
    Node *first;
    uint8_t unknown_three[0x140];
    Matrix4 one, two;
    float slid[2];
    uint8_t unknown_four[8];
    Matrix4 three, four;
    float slid_more[2];
    uint8_t unknown_five[8];
    Matrix4 waves;
    uint8_t unknown_six[0x4c];
    float until_more;
};
static_assert(__builtin_offsetof(Places, one) == 0x170 && __builtin_offsetof(Places, slid) == 0x1f0 && __builtin_offsetof(Places, three) == 0x200 && __builtin_offsetof(Places, slid_more) == 0x280 &&
              __builtin_offsetof(Places, waves) == 0x290 && __builtin_offsetof(Places, until_more) == 0x31c);

void __thiscall places_moved(Places *self, const float *times) {
    g_repeats_zv++;
    void *const whole_of_it = (uint8_t *)self - 0x40;
    if (!(self->changed & 2)) of(0x92c710, whole_of_it);
    if (self->changed & 8) of(0x92bf40, whole_of_it);
    const float &passed = times[3];
    const auto slides = [&](float &how_far, float speed) { how_far = kept(how_far - (Exact)passed * speed); };
    slides(self->slid[0], 0.4f), slides(self->slid[1], 0.2f), slides(self->slid_more[0], 0.3f), slides(self->slid_more[1], 0.42000002f);
    if (field<uint8_t>(singleton(0x624440), 0x314)) {
        for (int i = 0; i < 2; i++) self->slid[i] = part_past_whole(self->slid[i]), self->slid_more[i] = part_past_whole(self->slid_more[i]);
        self->one.m[2][1] = -self->slid[0], self->two.m[2][1] = -self->slid[1];
        self->three.m[2][1] = self->slid_more[0], self->four.m[2][1] = self->slid_more[1];
        self->three.m[0][0] = self->four.m[0][0] = self->waves.m[0][0] = 4;
        self->waves.m[2][1] = kept(sine((Exact)self->slid_more[0] * 6.2831855f) * 0.025f);
        self->waves.m[2][0] = kept(sine((Exact)self->slid_more[0] * 9.424778f) * 0.025f);
    } else {
        self->one = self->two = self->three = self->four = self->waves = as_it_is();
        for (int i = 0; i < 2; i++) self->slid[i] = self->slid_more[i] = 0;
    }

    void *const &bubbles = at<void *>(0x133a0f4);
    if (!of<uint8_t>(0x912f30, bubbles)) return;
    const Exact left = (Exact)self->until_more - passed;
    self->until_more = kept(left);
    if (!(left < 0)) return;
    const float *const camera = &at<float>(0x14002c0);
    const float eye[3] = {camera[0], camera[1], camera[2]};
    for (const Places::Node *node = self->first; node->next; node = node->next) {
        const Box &box = *(const Box *)((uint8_t *)ref_interface<0x133a158>(node->place) + 0x350);
        bool is_in = true;
        for (int i = 0; i < 3 && is_in; i++) is_in = eye[i] > box.low[i] && eye[i] < box.high[i];
        if (!is_in) continue;
        // (which side it is near is told by the place itself, not by how far in it is)
        const auto near_middle = [&](int i) {
            const Exact half = ((Exact)box.high[i] - box.low[i]) * 0.5f;
            return (eye[i] > half ? (Exact)eye[i] - box.low[i] : (Exact)box.high[i] - eye[i]) / half;
        };
        tell(0x915bb0, bubbles, whole((near_middle(2) + near_middle(0)) * 0.5f * 5.0f));
    }
    self->until_more = kept((Exact)self->until_more + 1.0f);
}

// ---- 0xaf1460: which clip of a row plays at a time, and how far into it: the last one again and again after the others -------------------------------
struct Clip {   // (a reference)
    uint8_t reference[0x1c];
    float length() { return field<float>(it(), 0xbc); }
    void *it() { return ref_interface<0x13ce600>(reference); }
};
struct Row {
    uint8_t unknown[0x48];
    float when;
    Clip *clips;
    int32_t many;
    Clip *last;
    uint8_t unknown_two[4];
    uint8_t owner[0x1c];
    uint8_t unknown_three[0x1c];
    uint8_t was_changed, is_in_last;
    uint8_t unknown_four[2];
    int32_t turn;
};
static_assert(__builtin_offsetof(Row, last) == 0x54 && __builtin_offsetof(Row, owner) == 0x5c && __builtin_offsetof(Row, was_changed) == 0x94 && __builtin_offsetof(Row, turn) == 0x98);

Exact left_over(Exact v, float by) {   // (by the game's own division)
    int a, c, d;
    __asm__ volatile("flds %4\n\tmovl $0xddd39a, %%eax\n\tcalll *%%eax" : "+t"(v), "=a"(a), "=c"(c), "=d"(d) : "m"(by) : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}

void *__thiscall clip_now(Row *self, float *into) {
    g_repeats_zv++;
    float when = self->when;
    bool is_stopped = false;   // (one that has: its last clip is not begun)
    if (void *const owner = ref_interface<0x1341354>(self->owner)) {
        const float its = field<float>(owner, 0x100);
        if (its > 0 || field<uint8_t>(owner, 0xfc)) self->when = when = its;
        else is_stopped = true;
    }
    float begun = 0;
    for (int32_t i = 0; i < self->many; i++) {
        Clip &clip = self->clips[i];
        const Exact ends = (Exact)clip.length() + begun;
        if (!(ends < when) && !is_stopped) {
            self->is_in_last = 0;
            *into = kept((Exact)when - begun);
            return clip.it();
        }
        begun = kept(ends);
    }
    Clip &last = *self->last;
    const float length = last.length();
    const Exact past = (Exact)when - begun;
    const Exact left = left_over(past, length);
    float now = kept(left);
    if (left < 0) now = kept((Exact)now + length);
    self->is_in_last = 1;
    const int32_t turn = whole((Exact)kept(past) / length);
    if (self->was_changed && self->turn != turn) {
        now = length;
        self->was_changed = 0;
    }
    self->turn = turn;
    *into = now;
    return last.it();
}

// ---- 0x8c0cf0: a field of squares, those in view: each one's shape, then what lies on it layer by layer, in two ways of painting --------------------
struct FieldSquare {
    uint8_t unknown[0xc];
    void *shape;
    void *const *layers_under;
    void *const *layers;
    uint8_t unknown_three[0x18];
    uint8_t is_shown;
    uint8_t unknown_four[3];
};
static_assert(sizeof(FieldSquare) == 0x34 && __builtin_offsetof(FieldSquare, is_shown) == 0x30);
struct Field {
    uint8_t unknown[4], across, down, unknown_one[6];
    float from[2], size[2];
    uint8_t unknown_two[0x1c];
    uint8_t is_always;
    uint8_t unknown_three[3];
    uint8_t wide;
    uint8_t unknown_four[3];
    const FieldSquare *squares;
    int32_t layers_under, layers;
    Matrix4 *places_under, *seen_under;   // of each layer under: how it lies, and the same as it is seen
    uint8_t unknown_five[0x1c];
    uint8_t is_layered;
};
static_assert(__builtin_offsetof(Field, is_always) == 0x38 && __builtin_offsetof(Field, wide) == 0x3c && __builtin_offsetof(Field, layers) == 0x48 && __builtin_offsetof(Field, is_layered) == 0x70);

struct FieldView {   // the rows in view, and from where to where of each
    enum : uint32_t { CAMERA = 0x1400160, CHANGED = 0x1400304, FOURTH = 0x314, COUNTS = 0x1311364, PAINTED_WITH = 0x13d0e34 };
    const Field *field_of;
    void *to;
    int32_t first, last, left[8], right[8];

    template <class F> void each(F f) const {
        for (int32_t row = first; row <= last; row++)
            for (int32_t i = left[row]; i <= right[row]; i++) {
                const FieldSquare &square = field_of->squares[field_of->wide * row + i];
                if (square.is_shown) f(square);
            }
    }
    void drawn(void *shape) const {
        ask(to, 0x44, shape);
        tell(0xcd63a0, (void *)COUNTS, shape, 0u);
    }
    void painted(uint32_t way) const { ask(to, 0xac, at(way), at(PAINTED_WITH)); }
    void shapes(uint32_t way) const {
        painted(way);
        of(0xcd6480, (void *)COUNTS);
        each([&](const FieldSquare &square) { drawn(square.shape); });
    }
    static bool is_plain(const Field *field) {   // all in one way, however it is made
        void *const shown = at<void *>(0x12f018c);
        return field->is_always || (shown && ::field<uint8_t>(shown, 0x12));
    }
    Matrix4 begun(const Field *field) {   // looked for: what is in view, and how it is seen
        field_of = field, to = device();
        of(0x9fcaf0, singleton(0x425920));
        const Matrix4 nowhere = as_it_is();
        ask(to, 0xb8, 0u, &nowhere);
        Matrix4 view = *ask<const Matrix4 *>(to, 0xb4, 1u);
        of(0xc1fc30, &view);   // (the other way round)
        if (at<uint8_t>(CHANGED) & 2) of(0xcd69c0, (void *)CAMERA);
        tell(0x8beef0, (void *)field, (void *)CAMERA, &first, &last, left, right);
        return view;
    }
    void layers() const {
        for (int32_t which = 0; which < field_of->layers; which++) layer(which);
    }
    void layer(int32_t which) const {
        each([&](const FieldSquare &square) {
            if (void *const its = square.layers[which]) drawn(its);
        });
    }
};

void __fastcall field_drawn(const Field *self) {
    g_repeats_zv++;
    if (!FieldView::is_plain(self)) return;
    FieldView seen;
    const Matrix4 view = seen.begun(self);

    Matrix4 middle = {};
    middle.m[3][0] = middle.m[3][1] = 0.5f;
    Told::the(Told::FIRST)->is(middle);
    seen.shapes(0x13115fc);
    seen.layers();

    const float tenth[2] = {0.1f, 0.1f};
    Matrix4 sheet;
    ((void(__fastcall *)(Matrix4 *, const float *, const float *))0x4668d0)(&sheet, self->from, tenth);
    static constexpr Orders4 ORDERS = {{"0321", "0321", "0321", "0321"}, {"0321", "3210", "3210", "3210"}, {"0321", "3210", "3210", "3210"}, {"0321", "3210", "3210", "3210"}};
    Told::the(Told::FIRST)->is_at_once(multiplied(view, sheet, ORDERS));
    seen.shapes(0x13113c8);
    seen.painted(0x13115a8);
    seen.layers();
}

// ---- 0x8c8d30: the same field where it lies in layers: some under the squares, each in its own place, its picture over it, then what lies on it ------------
void scaled(Matrix4 &to, const void *from, const float (&by)[2]) { ((void(__fastcall *)(Matrix4 *, const void *, const float *))0x4668d0)(&to, from, by); }
Matrix4 on_whole_field(const Field *self) {   // 0 to 1 over all of it, upside down, as pictures are
    const float by[2] = {kept(1.0f / ((Exact)self->across * self->size[0])), kept(1.0f / ((Exact)self->down * self->size[1]))};
    Matrix4 sheet;
    scaled(sheet, self->from, by);
    sheet.m[2][1] = kept((Exact)sheet.m[2][1] * -1.0f);
    sheet.m[3][1] = kept(1.0f - (Exact)sheet.m[3][1]);
    return sheet;
}
void __fastcall layered_field_drawn(const Field *self) {
    g_repeats_zv++;
    struct Way { uint32_t painted; float by[2], unknown[2]; };
    enum : uint32_t { PICTURE = 0x1311490, IN_ONE = 0x1311554, PLAIN = 0x1311474, UNDER_ALL = 0x13114e4, UNDER = 0x1311614, OVER = 0x131161c };
    const auto picture_of_all = [] { return field<uint8_t *>(field<void *>(singleton<void *>(0x425920), 0x88), 0x40); };
    FieldView seen;
    const Matrix4 view = seen.begun(self);
    const auto shapes = [&] {
        of(0xcd6480, (void *)FieldView::COUNTS);
        seen.each([&](const FieldSquare &square) { seen.drawn(square.shape); });
    };

    if (!self->is_layered && !FieldView::is_plain(self)) {   // in one go, with two pictures
        const float tenth[2] = {0.1f, 0.1f};
        Matrix4 sheet;
        scaled(sheet, self->from, tenth);
        static constexpr Orders4 TENTHS = {{"0321", "0321", "0321", "0321"}, {"0321", "3210", "3210", "3210"}, {"0321", "3210", "3210", "3210"}, {"0321", "3210", "3210", "3210"}},
                                 WHOLE = {{"0321", "0132", "0321", "0321"}, {"3210", "1032", "3210", "3210"}, {"3210", "1032", "3210", "3210"}, {"3210", "1032", "3210", "3210"}};
        Told::the(Told::FIRST)->is(multiplied(view, sheet, TENTHS));
        Told::the(FieldView::FOURTH)->is(multiplied(view, on_whole_field(self), WHOLE));
        const auto shown = [](uint8_t *picture) { return ***(field<uint16_t>(picture, 0x30) ? field<uint32_t **const *>(picture, 0x34) : nullptr); };
        const uint32_t whole_picture = shown(picture_of_all()), tenths_picture = shown(at<uint8_t *>(PICTURE));
        uint32_t paint[16];
        const char usual = 0, *const u = &usual;
        void *const painted = tell<void *>(0x447610, paint, &tenths_picture, &whole_picture, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
        ask(seen.to, 0xac, at(IN_ONE), painted);
        shapes();
    } else {
        Matrix4 middle = {};
        middle.m[3][0] = middle.m[3][1] = 0.5f;
        Told::the(Told::FIRST)->is(middle);
        const bool is_plain = FieldView::is_plain(self);
        seen.shapes(is_plain ? PLAIN : UNDER_ALL);
        for (int32_t layer = 0; !is_plain && layer < self->layers_under; layer++) {
            bool is_begun = false;
            seen.each([&](const FieldSquare &square) {
                void *const its = square.layers_under[layer];
                if (!its) return;
                if (!is_begun) {   // (only where there is any of it in view)
                    is_begun = true;
                    const uint32_t way = (uint8_t)layer;
                    static constexpr Orders4 ORDERS = {{"1320", "1032", "3201", "1320"}, {"1032", "0132", "3201", "1320"}, {"1032", "0132", "3201", "1320"}, {"1032", "0132", "3201", "1320"}};
                    scaled(self->places_under[layer], self->from, at<Way *>(UNDER)[way].by);
                    self->seen_under[layer] = multiplied(view, self->places_under[layer], ORDERS);
                    Told::the(Told::FIRST)->is_at_once(self->seen_under[layer]);
                    ask(seen.to, 0xac, at<Way *>(UNDER)[way].painted, at(FieldView::PAINTED_WITH));
                    of(0xcd6480, (void *)FieldView::COUNTS);
                }
                seen.drawn(its);
            });
        }
        static constexpr Orders4 WHOLE = {{"3210", "0132", "0321", "0321"}, {"0321", "1032", "3210", "3210"}, {"0321", "1032", "3210", "3210"}, {"0321", "1032", "3210", "3210"}};
        Told::the(Told::FIRST)->is_at_once(multiplied(view, on_whole_field(self), WHOLE));
        ask(seen.to, 0xac, picture_of_all(), at(FieldView::PAINTED_WITH));
        shapes();
    }

    if (FieldView::is_plain(self)) seen.painted(PLAIN);
    for (int32_t layer = 0; layer < self->layers; layer++) {
        if (!FieldView::is_plain(self)) {
            ask(seen.to, 0xac, at<Way *>(OVER)[(uint8_t)layer].painted, at(FieldView::PAINTED_WITH));
            of(0xcd6480, (void *)FieldView::COUNTS);
        }
        seen.layer(layer);
    }
}

// ---- 0x94e790: what splashes, made: the pictures of its drops, the ways they fly, and what its shaders are told by name -----------------------------
struct Corner {   // where a drop's picture is on its sheet: four by four, in quarters
    float left, top, right, bottom;
};
struct Splash {
    uint32_t table;
    uint32_t parent;
    float step, fall;
    Corner pictures[20];
    uint8_t shapes[3][0x1c];
    uint32_t nothing[10];
    uint32_t told[6];
    uint32_t corners;
    uint32_t nothing_yet[5];
    uint32_t many[4];
};
static_assert(__builtin_offsetof(Splash, shapes) == 0x150 && __builtin_offsetof(Splash, told) == 0x1cc && __builtin_offsetof(Splash, many) == 0x1fc);

void ways_made() {   // from a ring of eight, each with 32 near it, all as long as one
    constexpr int RING = 8, NEAR_IT = 32;
    float(*const ring)[2] = &at<float[2]>(0x133a388);
    float(*const ways)[RING][4] = &at<float[RING][4]>(0x133a400);
    for (int i = 0; i < RING; i++) {
        const Exact turn = (Exact)i * 0.125f * 6.2831855f;
        ring[i][0] = kept(cosine(turn)), ring[i][1] = kept(sine(turn));
        for (int k = 0; k < NEAR_IT; k++) {
            float *const way = ways[k][i];
            way[0] = ring[i][0], way[1] = ring[i][1], way[2] = 0;
            for (int c = 0; c < 3; c++) way[c] = kept((((Exact(__cdecl *)())0x475180)() - 0.5f) * 0.5f + way[c]);
            const Exact length = root(((Exact)way[0] * way[0] + (Exact)way[1] * way[1]) + (Exact)way[2] * way[2]);
            if (length == 0) {
                way[2] = 1;
                continue;
            }
            const Exact by = 1.0f / length;
            for (int c = 0; c < 3; c++) way[c] = kept(by * way[c]);
        }
    }
}

Splash *__fastcall splash_made(Splash *self) {
    g_repeats_zv++;
    tell(0xcd2b30, self, at(0x10ec9e4));
    self->table = 0xf7e438;
    self->step = 1 / 15.0f;
    ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t, uint32_t))0xddcf99)(self->shapes, 0x1c, 3, 0x94d6b0, 0x94e060);
    for (uint32_t &each : self->nothing) each = 0;
    static constexpr const char *NAMES[] = {"WaterJet", "WaterJetRefraction", "WaterBlobAlpha", "WaterBlobAdditive", "WaterBlobRefraction", "WaterBlobPerPixelRefraction"};
    for (int i = 0; i < 6; i++) {
        const Text name(made_by(0xbcfb10, NAMES[i]));
        self->told[i] = tell(0xbdf160, at<void *>(0x13d0e04), &name.block);
    }
    self->corners = 0;
    for (uint32_t &each : self->nothing_yet) each = 0;
    self->fall = kept((Exact)self->step * -9.81f);
    static constexpr uint8_t QUARTERS[20][4] = {{0, 0, 1, 4}, {1, 0, 2, 4}, {3, 3, 4, 4}, {3, 1, 4, 2}, {3, 0, 4, 1}, {0, 2, 1, 3}, {0, 1, 1, 2}, {0, 0, 1, 1}, {3, 0, 4, 1}, {0, 1, 1, 2},
                                                {1, 0, 2, 1}, {1, 3, 2, 4}, {1, 2, 2, 3}, {1, 1, 2, 2}, {3, 3, 4, 4}, {0, 3, 1, 4}, {1, 3, 2, 4}, {1, 2, 2, 3}, {1, 1, 2, 2}, {3, 2, 4, 3}};
    constexpr float EDGE = 1 / 256.0f;
    for (int i = 0; i < 20; i++) {
        const float edge = i < 19 ? EDGE : 0;   // (the last reaches to its edges)
        const auto &its = QUARTERS[i];
        self->pictures[i] = {its[0] / 4.0f + edge, its[1] / 4.0f + edge, its[2] / 4.0f - edge, its[3] / 4.0f - edge};
    }
    ways_made();
    of(0x94ce10, self);
    struct Part { uint8_t type, use, which, unknown; };
    const Part parts[] = {{2, 0, 0, 0}, {2, 6, 0, 0}, {2, 6, 1, 0}, {4, 10, 0, 0}, {1, 5, 0, 0}, {1, 5, 1, 0}};
    uint32_t made;
    self->corners = *((const uint32_t *(__fastcall *)(uint32_t *, const Part *, uint32_t))0xbd95b0)(&made, parts, 6);
    for (uint32_t &each : self->many) each = 0;
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9e66b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0xa1, 0x38};
REWRITE("RepeatsZV::SlidDrawn", 0x9e66b0, first_0x9e66b0, (&slid_drawn), &g_repeats_zv);
static const uint8_t first_0x92d560[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0xf6};
REWRITE("RepeatsZV::PlacesMoved", 0x92d560, first_0x92d560, (&places_moved), &g_repeats_zv);
static const uint8_t first_0xaf1460[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x48, 0x89, 0x44, 0x24, 0x0c};
REWRITE("RepeatsZV::ClipNow", 0xaf1460, first_0xaf1460, (&clip_now), &g_repeats_zv);
static const uint8_t first_0x8c0cf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZV::FieldDrawn", 0x8c0cf0, first_0x8c0cf0, (&field_drawn), &g_repeats_zv);
static const uint8_t first_0x94e790[] = {0x6a, 0xff, 0x68, 0xbe, 0xb2, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZV::SplashMade", 0x94e790, first_0x94e790, (&splash_made), &g_repeats_zv);
static const uint8_t first_0x8c8d30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZV::LayeredFieldDrawn", 0x8c8d30, first_0x8c8d30, (&layered_field_drawn), &g_repeats_zv);
