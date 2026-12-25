// What is drawn on the ground from the sky: clouds' shadows and the water's light, both turned as the wind has them; and a field of squares:
// which of it is in view, its shapes, and what is laid over it.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zz;

void *device() { return at<void *>(0x13d0db8); }
uint8_t *view_of_park() { return at<uint8_t *>(0x1103b6c); }
const Matrix4 AS_IT_IS = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
Exact sine(Exact v) {
    __asm__("fsin" : "+t"(v));
    return v;
}
Exact cosine(Exact v) {
    __asm__("fcos" : "+t"(v));
    return v;
}
Exact arcsine(Exact v) {   // (the game's own, which takes and gives it in the FPU)
    __asm__ volatile("call *%1" : "+t"(v) : "r"((uintptr_t)0xddee00) : "eax", "ecx", "edx", "memory", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v > r ? r + 1.0f : r;
}
void scaled(Matrix4 &to, const float *from, const float (&by)[2]) { ((void(__fastcall *)(Matrix4 *, const float *, const float *))0x4668d0)(&to, from, by); }

// ---- what the shaders are told -------------------------------------------------------------------------------------------------------------------------
enum Told : uint8_t { A_MATRIX = 0x1c, A_COLOUR = 4, A_PICTURE = 0 };
struct ToldAs { Told kind; uint8_t from; uint16_t unknown; };
void told(void *it, Told kind, const void *what) { tell(0x4377e0, it, ToldAs{kind, 0, 0}, what); }
void *shader_value(uint32_t which) { return field<void *>(at<void *>(0x1103c58), which); }

// ---- the camera ----------------------------------------------------------------------------------------------------------------------------------------
struct Camera {
    static constexpr uint32_t IT = 0x1400160, TURN = 0x1400280, PLACE = 0x1400240, NEARER = 0x14002fc, CHANGED = 0x1400304;
    static void is_nearer(float by) {
        at<uint16_t>(CHANGED) |= 1;
        at<float>(NEARER) = by;
        of(0xcd75c0, (void *)IT);
    }
    static void seen_if_changed() {
        if (at<uint8_t>(CHANGED) & 2) of(0xcd69c0, (void *)IT);
    }
    static Matrix4 turn() {   // (its rows as a flat picture's: the last the one that moves it)
        static constexpr uint32_t ROWS[4] = {TURN, TURN + 0x10, TURN + 0x20, TURN + 0x40};
        Matrix4 to;
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 3; c++) to.m[r][c] = at<float>(ROWS[r] + c * 4);
            to.m[r][3] = r == 3 ? 1 : 0;
        }
        return to;
    }
    static bool sees(const float (&from)[3], const float (&to)[3]) { return ask<uint8_t>((void *)IT, 0x24, &from, &to) != 0; }
    static void spans(const float (&from)[3], const float (&to)[3], const float (&step)[3], float &least, float &most) { ask((void *)IT, 0x20, &from, &to, &step, &least, &most); }
    static Matrix4 back_from_view(void *on) {
        Matrix4 view = *ask<const Matrix4 *>(on, 0xb4, 1u);
        of(0xc1fc30, &view);
        return view;
    }
};

// ---- a sheet of squares: so many by so many, where it begins and how large each is --------------------------------------------------------------------------
struct Sheet {
    uint32_t table;
    uint8_t wide, high, unknown[6];
    float from[2], size[2];
};
static_assert(__builtin_offsetof(Sheet, size) == 0x14);
const Sheet &the_ground() {
    uint8_t *const all = singleton<uint8_t *>(0x40a090);
    if (!(all[0x2c] & 1)) of(0x800860, all);
    return *field<const Sheet *>(all, 0x54);
}

// From where one looks to a picture spread over `times` of the ground's squares, which the sky's turn leans: as the shaders are told.
Matrix4 leaning_over_ground(const Sheet &ground, float times, Orders4 &orders) {
    const float by[2] = {kept((Exact)times / ground.size[0]), kept((Exact)times / ground.size[1])};
    Matrix4 on_ground;
    scaled(on_ground, ground.from, by);

    uint8_t *const park = view_of_park();
    const Exact lean = arcsine(sine(-(Exact)field<float>(park, 0x118)) * 0.7518796920776367f) * 0.5f;
    const float leans = kept(lean);
    float angles[3];
    for (int i = 0; i < 3; i++) angles[i] = kept((i == 2 ? lean : (Exact)leans) * field<float>(park, 0x3f0 + i * 4));
    struct { float m[3][4]; } turned;
    tell(0xbee460, &turned, &angles);

    Matrix4 leaning;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 3; c++) leaning.m[r][c] = r < 3 ? turned.m[r][c] : (&at<float>(0x13d29c0))[c];
        leaning.m[r][3] = r == 3 ? 1 : 0;
    }
    const Matrix4 between = multiplied(leaning, on_ground, orders), seen = Camera::turn();
    static constexpr Orders4 LAST = {{"2103", "0213", "0213", "0213"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}};
    Matrix4 to = multiplied(seen, between, LAST);
    // (its very last number is of one that was never rounded)
    to.m[3][3] = kept((((Exact)seen.m[3][2] * between.m[2][3] + (Exact)seen.m[3][1] * between.m[1][3]) + (Exact)seen.m[3][0] * between.m[0][3]) + row_by(leaning.m[3], on_ground, 3, orders[3][3]));
    return to;
}

struct Colour { float part[4]; };
Colour light_from_sky() {   // a third of what the park has
    Colour to = field<Colour>(view_of_park(), 0x140);
    for (int i = 0; i < 3; i++) to.part[i] = kept((Exact)to.part[i] * 0.35f);
    return to;
}
void *the_fireworks() { return singleton(0x425920); }

// 0x9fba50: only that light, from above and everywhere the same; the others off.
void __thiscall lit_from_above(uint8_t *self, const Colour *colour) {
    g_repeats_zz++;
    struct {
        uint32_t kind, unknown;
        Colour colour, shine, everywhere;
        float unknown_two[6], way[3], unknown_three, reach;
        uint32_t rest[8];
    } light;
    void *const on = device();
    of(0x4548d0, &light);
    const Exact by = at(0x10edb90) ? (Exact)field<float>(self, 0x74) * 0.5f : (Exact)field<float>(self, 0x74);
    light.kind = 3;
    light.colour = light.shine = {{0, 0, 0, 1}};
    for (int i = 0; i < 3; i++) light.everywhere.part[i] = kept(colour->part[i] * by);
    light.everywhere.part[3] = colour->part[3];
    light.way[0] = 0, light.way[1] = 1, light.way[2] = 0;
    light.reach = 999999.875f;
    ask(on, 0x88, 0u, &light);
    for (uint32_t i = 0; i < 4; i++) ask(on, 0x8c, i, i == 0 ? 1u : 0u);
}

// 0x94a340: each cloud, and what it lays on the ground when that is wanted.
void __fastcall clouds_drawn(uint8_t *self) {
    g_repeats_zz++;
    void *const on = device();
    uint8_t *const park = view_of_park();
    for (int32_t i = 0; i < field<int32_t>(self, 0x164); i++) {
        void *const cloud = tell<void *>(0x949210, self, i);
        if (!cloud) continue;
        if (field<uint8_t>(at<void *>(0x12f018c), 0xb0)) {
            struct { Colour colour; float shares[4]; float place[3]; } its;
            of(0x912a30, &its.colour);
            for (int k = 0; k < 4; k++) its.colour.part[k] = kept((Exact)its.colour.part[k] * field<float>(park, 0x1d4 + k * 4));
            float near_it, far_from_it, strength;
            tell(0x912c20, cloud, &near_it, &far_from_it, &strength);
            near_it = kept((Exact)near_it * field<float>(park, 0x1ec)), far_from_it = kept((Exact)far_from_it * field<float>(park, 0x1f0));
            strength = kept((Exact)strength * field<float>(park, 0x1c0));
            for (int k = 0; k < 3; k++) its.place[k] = at<float>(0x14002c0 + k * 4);
            its.shares[0] = far_from_it, its.shares[1] = near_it, its.shares[2] = strength, its.shares[3] = 0;
            its.colour.part[3] = field<float>(cloud, 4);
            uint32_t paint[16];
            const char usual = 0;
            const char *const u = &usual;
            void *const painted = tell<void *>(0x9473a0, paint, &its.colour, &its.shares, &its.place, u, u, u, u, u, u, u, u, u, u, u, u, u);
            ask(on, 0xb0, field(self, 0xf0), painted);
        }
        tell(0x912c80, cloud, on);
    }
}

// 0x94b170: the clouds over the ground, a little nearer than it, with nothing in the fog but black.
struct Fog {
    uint32_t kind;
    uint8_t unknown[4];
    uint32_t colour, rest[13];
};
void fog_is(const Fog &fog) {
    ask(device(), 0x50);
    ask(device(), 0x94, &fog);
    ask(device(), 0x34);
}
void __fastcall clouds_over_ground(uint8_t *self) {
    g_repeats_zz++;
    if (field(self, 0x68) == field(self, 0x74)) return;
    void *const on = device();
    const Sheet &ground = the_ground();
    Fog usual, black;
    ask(device(), 0x90, &usual);
    tell(0x84d220, &black, &usual);
    black.colour = 0xff000000;
    fog_is(black);
    ask(on, 0xb8, 0u, &AS_IT_IS);
    const auto nearer = [&](float by) {
        Camera::is_nearer(by);
        ask(on, 0xb8, 2u, Camera::PLACE);
    };
    nearer(0.01f);

    static constexpr Orders4 ORDERS = {{"2103", "2103", "2103", "2103"}, {"0213", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}};
    const Matrix4 place = leaning_over_ground(ground, 0.5f, ORDERS);
    told(shader_value(0x310), A_MATRIX, &place);
    const Colour light = light_from_sky();
    tell(0x9fba50, the_fireworks(), &light);
    if (!field<uint8_t>(at<void *>(0x12f018c), 0xb0)) ask(on, 0xb0, field(self, 0xec), at(0x13d0e34));
    of(0x94a340, self);
    fog_is(usual);
    nearer(0);
}

// 0x9437b0: what the water's shaders are told: how its light leans, its two pictures by where their clips are, and the sky's colour on it.
struct Clip {
    uint8_t unknown[8];
    struct Pictures {
        uint8_t unknown[0x30];
        uint16_t many;
        uint32_t ***first;
    } *pictures;
    uint8_t unknown_two[0x10];
    uint32_t picture() const { return **(pictures->many ? *pictures->first : nullptr); }
};
static_assert(sizeof(Clip) == 0x1c);
void __fastcall water_told(uint8_t *self) {
    g_repeats_zz++;
    enum : uint32_t { PLACE = 0x104, LIGHT = 0x108, SKY = 0x10c, WAVES = 0xd8, LIGHT_CLIPS = 0xf4, WAVE_CLIPS = 0xc8 };
    static constexpr Orders4 ORDERS = {{"2103", "0213", "0213", "0213"}, {"0213", "2103", "2103", "2103"}, {"0213", "2103", "2103", "2103"}, {"0213", "2103", "2103", "2103"}};
    const Matrix4 place = leaning_over_ground(the_ground(), 1.5f, ORDERS);
    told(field<void *>(self, PLACE), A_MATRIX, &place);
    const auto picture_told = [&](uint32_t which, uint32_t clips, uint32_t shown) {
        const uint32_t picture = field<const Clip *>(self, clips)[at(shown)].picture();
        told(field<void *>(self, which), A_PICTURE, &picture);
    };
    picture_told(LIGHT, LIGHT_CLIPS, 0x133a27c);

    const Colour light = light_from_sky();
    Colour room, sky = *tell<const Colour *>(0x9fbd30, the_fireworks(), &room, &light);
    uint32_t colour = whole((Exact)sky.part[3] * 255.0f);
    for (int i = 0; i < 3; i++) {
        if (sky.part[i] > 1) sky.part[i] = 1;
        colour = colour << 8 | whole((Exact)sky.part[i] * 255.0f);
    }
    told(field<void *>(self, SKY), A_COLOUR, &colour);
    picture_told(WAVES, WAVE_CLIPS, 0x133a278);
}

// ---- a field of squares -------------------------------------------------------------------------------------------------------------------------------
struct FieldSquare {
    uint32_t unknown_yet;
    float low, high;
    uint8_t unknown[0xc];
    void *shapes[2];
    uint8_t has_shape[2];
    uint8_t unknown_two[0xe];
    uint8_t is_shown;
    uint8_t unknown_three[3];
};
struct Field {
    Sheet sheet;
    uint8_t unknown[0x20];
    uint8_t wide, high_rows, unknown_two[2];
    FieldSquare *squares;
    uint8_t unknown_three[0x1c];
    const float *lows, *highs;
    float low, high;
    uint8_t unknown_four[0x18];
    float leans_at;
    uint8_t unknown_five[0x54];
    float turn;
    uint8_t is_simple;
    uint8_t unknown_six[3];
    uint32_t painted_with;

    FieldSquare &square(int32_t row, int32_t i) const { return squares[wide * row + i]; }
};
static_assert(sizeof(FieldSquare) == 0x34 && __builtin_offsetof(Field, wide) == 0x3c && __builtin_offsetof(Field, lows) == 0x60 && __builtin_offsetof(Field, leans_at) == 0x88 &&
              __builtin_offsetof(Field, turn) == 0xe0 && __builtin_offsetof(Field, painted_with) == 0xe8);

// 0x8beef0: which of a field's rows are in view, from where to where of each, and which of those squares.
void __thiscall field_in_view(Field *self, void *camera, int32_t *first, int32_t *last, int32_t *left, int32_t *right) {
    g_repeats_zz++;
    constexpr float SQUARE = 32, NEAR_ENOUGH = 0.01f;
    const Sheet &sheet = self->sheet;
    const float x = sheet.from[0], z = sheet.from[1];
    const Exact step_z = (Exact)sheet.size[1] * SQUARE;
    const float wide = kept((Exact)sheet.size[0] * SQUARE), high = kept(step_z);
    const float ends_x = kept(((Exact)(sheet.wide + 1) * sheet.size[0] + x) + NEAR_ENOUGH), ends_z = kept(((Exact)(sheet.high + 1) * sheet.size[1] + z) + NEAR_ENOUGH);
    const auto in_view = [&](const float(&from)[3], const float(&to)[3], const float(&step)[3], int32_t many, int32_t &begins, int32_t &ends) {
        float least = 0, most = (float)(many - 1);
        ask(camera, 0x20, &from, &to, &step, &least, &most);
        begins = whole(kept(above(least)));
        ends = whole(kept(below(most)));
    };
    {
        const float from[3] = {x, self->low, z}, to[3] = {ends_x, self->high, kept(step_z + z)}, step[3] = {0, 0, high};
        in_view(from, to, step, self->high_rows, *first, *last);
    }
    for (int32_t row = *first; row <= *last; row++) {
        const float begins = kept((Exact)row * high + z);
        const Exact ends = (Exact)begins + high;
        const float from[3] = {x, self->lows[row], begins}, to[3] = {kept((Exact)wide + x), self->highs[row], ends > ends_z ? ends_z : kept(ends)}, step[3] = {wide, 0, 0};
        in_view(from, to, step, self->wide, left[row], right[row]);
    }

    int32_t row = *first;
    float from_z = kept(((Exact)row * high + z) - NEAR_ENOUGH), to_z = kept(((Exact)(row + 1) * high + z) + NEAR_ENOUGH);
    for (; row <= *last; row++) {
        if (to_z > ends_z) to_z = ends_z;
        int32_t i = left[row];
        float from_x = kept(((Exact)i * wide + x) - NEAR_ENOUGH), to_x = kept(((Exact)(i + 1) * wide + x) + NEAR_ENOUGH);
        for (; i <= right[row]; i++) {
            if (to_x > ends_x) to_x = ends_x;
            FieldSquare &square = self->square(row, i);
            const float from[3] = {from_x, square.low, from_z}, to[3] = {to_x, square.high, to_z};
            square.is_shown = ask<uint8_t>(camera, 0x24, &from, &to);
            from_x = kept((Exact)from_x + wide), to_x = kept((Exact)to_x + wide);
        }
        from_z = kept((Exact)from_z + high), to_z = kept((Exact)to_z + high);
    }
}

// 0x8c49d0: how the picture on it is turned and squeezed, about its middle
void __fastcall field_turn_told(const Field *self) {
    g_repeats_zz++;
    const Exact turn = -(Exact)self->turn;
    const float by = self->is_simple ? 0.5f : -0.5f, up = kept(sine(turn));
    Matrix4 place = AS_IT_IS;
    place.m[0][0] = kept(cosine(turn) * by), place.m[1][0] = kept((Exact)up * by), place.m[1][1] = 0;
    place.m[2][0] = 0.5f, place.m[2][1] = self->leans_at;
    told(shader_value(0x310), A_MATRIX, &place);
}

// counted as it is drawn, for how much there is of each kind
struct Counted {
    uint32_t counts;
    void begun() const { of(0xcd6480, (void *)counts); }
    void drawn(void *on, void *shape) const {
        ask(on, 0x44, shape);
        tell(0xcd63a0, (void *)counts, shape, 0u);
    }
};

// 0x8ca830: a field's shapes, the simple or the full ones, under the light that is laid on it
void __fastcall field_shapes_drawn(Field *self) {
    g_repeats_zz++;
    if (at(0x10edae8)) return;
    void *const on = device();
    ask(on, 0xb8, 0u, &AS_IT_IS);
    Camera::seen_if_changed();
    int32_t first, last, left[8], right[8];
    tell(0x8beef0, self, Camera::IT, &first, &last, left, right);
    const Matrix4 view = Camera::back_from_view(on);

    const Sheet &sheet = self->sheet;
    const float by[2] = {kept(1.0f / ((Exact)sheet.wide * sheet.size[0])), kept(1.0f / ((Exact)sheet.high * sheet.size[1]))};
    Matrix4 on_sheet;
    scaled(on_sheet, sheet.from, by);
    on_sheet.m[2][1] = kept((Exact)on_sheet.m[2][1] * -1.0f);   // (upside down, as pictures are)
    on_sheet.m[3][1] = kept(1.0f - (Exact)on_sheet.m[3][1]);
    static constexpr Orders4 ORDERS = {{"0321", "0132", "0321", "0321"}, {"0321", "1032", "3210", "3210"}, {"0321", "1032", "3210", "3210"}, {"0321", "1032", "3210", "3210"}};
    const Matrix4 place = multiplied(view, on_sheet, ORDERS);
    of(0x8c49d0, self);

    uint32_t paint[16], painted_with = self->painted_with;
    const uint32_t kind = 3;
    const char usual = 0;
    const char *const u = &usual;
    void *painted;
    if (uint8_t *const laid = field<uint8_t *>(singleton(0x8ea330), 0x178)) {
        told(shader_value(0x314), A_MATRIX, &place);
        uint32_t strength;
        tell(0x8e6880, singleton(0x8ea330), &strength);
        painted_with = field(laid, 0x40);
        painted = tell<void *>(0x8c8a70, paint, &kind, &strength, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    } else {
        painted = tell<void *>(0x8534a0, paint, &kind, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    }
    ask(on, 0xac, painted_with, painted);
    const Counted counted = {0x1311390};
    counted.begun();
    const auto bias = [&](uint32_t to) { if (at<uint8_t>(0x1106dc1)) ask(on, 0xa4, 9u, to); };
    bias(8);
    for (int32_t row = first; row <= last; row++)
        for (int32_t i = left[row]; i <= right[row]; i++) {
            const FieldSquare &square = self->square(row, i);
            const int which = self->is_simple ? 0 : 1;
            if (square.is_shown && square.has_shape[which]) counted.drawn(on, square.shapes[which]);
        }
    bias(0xf);
}

// ---- 0x8f7c00: what lies round a sheet of squares, when any side of it is in view: its two parts, then each other that is there --------------------------------
struct Around {
    Sheet *sheet;
    uint8_t unknown[0x24];
    void *const *others;
    void *parts[2];
    uint8_t unknown_two[8];
    uint32_t painted_with;
};
static_assert(__builtin_offsetof(Around, painted_with) == 0x3c);
bool any_side_in_view(Sheet &sheet) {
    const float x = sheet.from[0], z = sheet.from[1], wide = sheet.size[0], high = sheet.size[1];
    const Exact all_wide = (Exact)(sheet.wide + 1) * wide, all_high = (Exact)(sheet.high + 1) * high;
    const float ends_x = kept(all_wide + x), ends_z = kept(all_high + z), near_z = kept((Exact)z + high);
    // (once and twice its size beyond, on the one side and on the other)
    const float out_x = kept(((Exact)x + wide) - (all_wide + all_wide)), out_z = kept((Exact)near_z - (all_high + all_high));
    const float far_x = kept((Exact)kept(all_wide * 3.0f) + ((Exact)x - wide)), far_z = kept((Exact)kept((Exact)z - high) + all_high * 3.0f);
    float low, high_up;
    ask(&sheet, 0x3c, &low, &high_up);
    if (low > 0) low = 0;
    else if (high_up < 0) high_up = 0;
    const auto seen = [&](float x_from, float z_from, float x_to, float z_to) {
        const float from[3] = {x_from, low, z_from}, to[3] = {x_to, high_up, z_to};
        return Camera::sees(from, to);
    };
    return seen(out_x, out_z, far_x, near_z) || seen(out_x, kept((Exact)ends_z - high), far_x, far_z) ||
           seen(out_x, out_z, kept((Exact)x + wide), far_z) || seen(kept((Exact)ends_x - wide), out_z, far_x, far_z);
}
void __fastcall around_drawn(const Around *self) {
    g_repeats_zz++;
    void *const on = device();
    Camera::seen_if_changed();
    if (!any_side_in_view(*self->sheet)) return;
    ask(on, 0xb8, 0u, &AS_IT_IS);
    const Matrix4 view = Camera::back_from_view(on);
    const float tenth[2] = {0.1f, 0.1f};
    Matrix4 on_sheet;
    scaled(on_sheet, self->sheet->from, tenth);
    static constexpr const char *ALL = "3210";
    static constexpr Orders4 ORDERS = {{ALL, ALL, ALL, ALL}, {ALL, ALL, ALL, ALL}, {ALL, ALL, ALL, ALL}, {ALL, ALL, ALL, ALL}};
    const Matrix4 place = multiplied(view, on_sheet, ORDERS);
    told(shader_value(0x310), A_MATRIX, &place);

    const Counted counted = {0x1311364};
    for (uint32_t part = 0; part < 2; part++) {
        const uint32_t with = self->painted_with;
        uint32_t paint[16];
        const char usual = 0;
        const char *const u = &usual;
        void *const painted = tell<void *>(0x8f7750, paint, &part, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
        ask(on, 0xac, with, painted);
        counted.begun();
        counted.drawn(on, self->parts[1 - part]);
    }
    struct Way { uint32_t paint; uint8_t unknown[0x10]; };
    for (int32_t i = 0; i < at<int32_t>(0x1311620); i++) {
        if (!self->others[i]) continue;
        ask(on, 0xac, at<const Way *>(0x131161c)[(uint8_t)i].paint, at(0x13d0e34));
        counted.begun();
        counted.drawn(on, self->others[i]);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9fba50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x88, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZ::LitFromAbove", 0x9fba50, first_0x9fba50, (&lit_from_above), &g_repeats_zz);
static const uint8_t first_0x94a340[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0xa1, 0xb8};
REWRITE("RepeatsZZ::CloudsDrawn", 0x94a340, first_0x94a340, (&clouds_drawn), &g_repeats_zz);
static const uint8_t first_0x94b170[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x02, 0x00, 0x00, 0x8b, 0x41};
REWRITE("RepeatsZZ::CloudsOverGround", 0x94b170, first_0x94b170, (&clouds_over_ground), &g_repeats_zz);
static const uint8_t first_0x9437b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x34, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZ::WaterTold", 0x9437b0, first_0x9437b0, (&water_told), &g_repeats_zz);
static const uint8_t first_0x8beef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZ::FieldInView", 0x8beef0, first_0x8beef0, (&field_in_view), &g_repeats_zz);
static const uint8_t first_0x8c49d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x50, 0xd9, 0x81, 0xe0, 0x00, 0x00};
REWRITE("RepeatsZZ::FieldTurnTold", 0x8c49d0, first_0x8c49d0, (&field_turn_told), &g_repeats_zz);
static const uint8_t first_0x8ca830[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x01, 0x00, 0x00, 0xa1, 0xe8};
REWRITE("RepeatsZZ::FieldShapesDrawn", 0x8ca830, first_0x8ca830, (&field_shapes_drawn), &g_repeats_zz);
static const uint8_t first_0x8f7c00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0xf6, 0x05};
REWRITE("RepeatsZZ::AroundDrawn", 0x8f7c00, first_0x8f7c00, (&around_drawn), &g_repeats_zz);
