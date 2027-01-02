// Longer ones, each of its own: bars and outlines of controls, things standing in an area, meshes drawn by their looks, what a shader's numbers are
// as another kind, the sky's reflections (tested by tools/equiv/tests/repeats_zzzzzzzzzl.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzl;

// ---- 0xc6b710 ----
// Controls drawn: a bar that fills from one end, and what is drawn about any control that is pointed at.
enum : uint32_t { CONTROLS = 0x13e6d00, EDGE_WIDE = 0x194, EDGE_HIGH = 0x198, HOW = 0x1c, IS_HIDDEN = 0x80000, WHERE_IT_IS = 0x70 };
struct Filler {   // one colour, drawn over an area
    uint32_t room[0x30];
    Filler(uint32_t colour) { begun(this, colour); }
    Filler(const Filler &) = delete;
    ~Filler() { of(0xc66010, this); }
    void drawn(const Rect &area) { tell(0xc62670, this, &area); }
    static void *begun(void *room, uint32_t colour) {
        Text none;
        tell(0xbd05b0, &none.block, 0u);
        return tell<void *>(0xc66d30, room, &none.block, colour, 1.0f);
    }
};
struct Bar {   // (the ground of it)
    uint32_t table, room[0x33];
    uint32_t colour, line_colour;
    float strong;
    uint32_t unknown, shade, unknown_two[3];
    float left, bottom;
    uint8_t is_shown, unknown_three[7];
    enum : uint32_t { TABLE = 0xfb81b8, INSIDE = 3, GREY = 0xffc0c0c0, DARK = 0xff202020, FILLER_SIZE = 0xc0 };
    Bar(const Rect &area, uint32_t how, uint32_t its_colour, uint32_t its_line) {
        Text none, filler_none;
        void *filler = memory(FILLER_SIZE);
        if (filler) {
            tell(0xbd05b0, &filler_none.block, 0u);
            filler = tell<void *>(0xc66d30, filler, &filler_none.block, (uint32_t)GREY, 1.0f);
        }
        tell(0xbd05b0, &none.block, 0u);
        tell(0xc69910, this, &none.block, how | INSIDE, filler);
        colour = its_colour, line_colour = its_line;
        strong = 1;
        unknown = 0, shade = DARK, unknown_two[0] = 0;
        table = TABLE;
        left = area.left, bottom = area.bottom;
        is_shown = 0;
        let_go(none.handed_over());   // (this one first)
    }
    Bar(const Bar &) = delete;
    ~Bar() { of(0xc69a30, this); }
};
static_assert(sizeof(Bar) == 0x100 && __builtin_offsetof(Bar, colour) == 0xd0 && __builtin_offsetof(Bar, left) == 0xf0);
void __fastcall bar_drawn(uint8_t *self, uint32_t, const void *over) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { FULL_COLOUR = 0xb0, COLOUR = 0xb4, LINE_COLOUR = 0xb8, HOW_FULL = 0xbc, SAYS = 0x14, IS_ACROSS = 4 };
    uint8_t *const controls = at<uint8_t *>(CONTROLS);
    const float wide = in<float>(controls, EDGE_WIDE), high = in<float>(controls, EDGE_HIGH);
    Rect area;
    ask(self, WHERE_IT_IS, &area, over);
    if (in(self, HOW) & IS_HIDDEN) return;
    Bar bar(area, in(self, HOW), in(self, COLOUR), in(self, LINE_COLOUR));
    tell(0xc629e0, &bar, &area);
    of(0xc63700, &bar);
    Filler full(in(self, FULL_COLOUR));
    void *const said_by = in<void *>(self, HOW_FULL);
    const Exact part = said_by ? ask<Exact>(said_by, SAYS) : 0.0f;
    Rect filled = {kept((Exact)area.left + wide), kept((Exact)area.top + high), 0, 0};
    if (in(self, HOW) & IS_ACROSS) {
        filled.right = kept(part * (((Exact)area.right - area.left) - ((Exact)wide + wide)) + area.left + wide);
        filled.bottom = kept((Exact)area.bottom - high);
    } else {
        filled.right = kept((Exact)area.right - wide);
        filled.bottom = kept(part * (((Exact)area.bottom - area.top) - ((Exact)high + high)) + area.top + high);
    }
    full.drawn(filled);
}
struct Colour4 { float red, green, blue; };
void outlined(const Rect &area, const Colour4 &colour) {
    Text none;
    tell(0xbd05b0, &none.block, 0u);
    uint32_t its;
    tell(0x402bf0, &its, colour.red, colour.green, colour.blue);
    uint32_t filler[0x30];
    tell(0xc66d30, filler, &none.block, its, 1.0f);
    let_go(none.handed_over());
    tell(0xc62670, filler, &area);
    of(0xc66010, filler);
}
void __fastcall control_drawn(uint8_t *self, uint32_t, const Rect *over) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { SMALLER_TO = 0xbe7450, WHERE_SEEN = 0xc5e300, COMMON = 0xbe7470, IS_CHOSEN = 0xf8, IS_POINTED_AT = 0xf9, HAS_NO_OUTLINE = 0x20000, DRAWN_FROM = 0xc62700, DRAWN = 0xc62290, IS_NEW = 0x12, PLACE = 0x30, TOLD = 0xc5e270 };
    uint8_t *const controls = at<uint8_t *>(CONTROLS);
    const float wide = in<float>(controls, EDGE_WIDE), high = in<float>(controls, EDGE_HIGH);
    Rect area = *over, room;
    if (in(self, HOW) & IS_HIDDEN) return;
    tell(SMALLER_TO, &area, ask<const Rect *>(self, WHERE_IT_IS, &room, over));
    tell(SMALLER_TO, &area, tell<const Rect *>(WHERE_SEEN, self, &room, over));
    const Rect &seen = *tell<const Rect *>(COMMON, &area, &room, over);
    if (!(seen.left < seen.right) || !(seen.top < seen.bottom)) return;
    if (in<uint8_t>(self, IS_CHOSEN)) {
        area.left = kept((Exact)area.left + wide), area.top = kept((Exact)area.top + high);
        if (!(in(self, HOW) & HAS_NO_OUTLINE)) outlined(area, {1, 0, 0});
    } else if (in<uint8_t>(self, IS_POINTED_AT)) outlined(area, {0.439215689f, 0.439215689f, 0.439215689f});
    const struct { float left, bottom; } from = {area.left, area.bottom};
    const Rect its = {0, kept(-((Exact)area.bottom - area.top)), kept((Exact)area.right - area.left), 0};
    tell(DRAWN_FROM, self, &from, &its);
    tell(DRAWN, self, &its);
    if (in<uint8_t>(self, IS_NEW)) {
        tell(TOLD, at<void *>(CONTROLS), self + PLACE);
        in<uint8_t>(self, IS_NEW) = 0;
    }
}

// ---- 0xa018d0 ----
// The things that stand within an area, all but those of some kinds and those that stand where the area has none of its own squares.
struct Ground {
    uint32_t table;
    uint8_t wide, unknown[7];
    float left, near_end, each_wide, each_deep;
    uint32_t unknown_two[2];
    struct Square { uint8_t unknown[0x12], how, unknown_two[5]; } *squares;
    enum : uint8_t { IS_OUTSIDE = 8 };
};
static_assert(__builtin_offsetof(Ground, left) == 0xc && __builtin_offsetof(Ground, squares) == 0x24 && sizeof(Ground::Square) == 0x18);
struct InArea {
    uint8_t unknown[0x30];
    float left, unknown_two, near_end, unknown_three, right, unknown_four, far_end;
    uint8_t unknown_five[0x14];
    Ground *ground;
    int32_t many;
    void **all;
    int32_t room;
    uint32_t handles[1];   // of what may stand there
};
static_assert(__builtin_offsetof(InArea, right) == 0x40 && __builtin_offsetof(InArea, ground) == 0x60 && __builtin_offsetof(InArea, handles) == 0x70);
bool is_kind_counted(const uint8_t *thing) {
    enum : uint32_t { DESIGN = 0x9c, KIND = 0x48 };
    switch (in<uint32_t>(in<void *>((void *)thing, DESIGN), KIND)) {
    case 0x6: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x12: case 0x13: case 0x15: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b:
    case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x25: case 0x26: case 0x27: case 0x28: return false;
    default: return true;
    }
}
void square_of(Ground *ground, Exact x, Exact z, uint8_t &column, uint8_t &row) { tell(0x8bcc90, ground, kept(x), kept(z), &column, &row); }
bool is_outside_met(const InArea &self, uint8_t *thing, const Place &least, const Place &most) {   // whether it stands on one of the squares outside
    enum : uint32_t { SHAPE = 0x40 };
    const float a_little = 0.1f;
    uint8_t column_from, row, column_to, row_to;
    square_of(self.ground, (Exact)least.x + a_little, (Exact)least.z + a_little, column_from, row);
    square_of(self.ground, (Exact)most.x - a_little, (Exact)most.z - a_little, column_to, row_to);
    bool is_met = false;
    for (; row <= row_to; row++)
        for (uint8_t column = column_from; column <= column_to; column++) {
            const Ground &ground = *self.ground;
            if (ground.squares[ground.wide * row + column].how & Ground::IS_OUTSIDE) continue;
            const Place low = least, high = most;
            const Exact left = ground.left, near_end = ground.near_end, x = column, z = row;
            if (ask<uint8_t>(thing + SHAPE, 0, &low, &high, kept(x * ground.each_wide + left + a_little), kept(z * ground.each_deep + near_end + a_little), kept((x + 1.0f) * ground.each_wide + left - a_little), kept((z + 1.0f) * ground.each_deep + near_end - a_little))) {
                is_met = true;
                break;
            }
        }
    return is_met;
}
void __fastcall things_in_area(InArea *self, uint32_t, int32_t many) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { THING_OF = 0x41b040, BOUNDS = 0x48caf0, PLACE = 0x40, MORE_ROOM = 0xa01c30, MORE = 0x100 };
    const float edge = 0.2f;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const thing = of<uint8_t *>(THING_OF, (void *)(uintptr_t)self->handles[i]);
        if (!thing || !is_kind_counted(thing)) continue;
        bool is_there = false;
        for (int32_t k = 0; k < self->many && !is_there; k++) is_there = self->all[k] == thing;
        if (is_there) continue;
        struct { Place at; uint32_t none; } least, most;
        least.none = most.none = NO_NUMBER;
        tell(BOUNDS, thing + PLACE, &least, &most);
        if (!((Exact)self->left - edge <= least.at.x && (Exact)self->right + edge >= most.at.x && (Exact)self->near_end - edge <= least.at.z && (Exact)self->far_end + edge >= most.at.z)) continue;
        if (is_outside_met(*self, thing, least.at, most.at)) continue;
        if (self->many >= self->room) tell(MORE_ROOM, &self->all, self->many + MORE);
        self->all[self->many++] = thing;
    }
}

// ---- 0x97a700 ----
// Meshes drawn one after another, the device told only what is not as it was for the one before.
struct Look { uint32_t texture; uint8_t has_shape, unknown5[3]; uint32_t state; int32_t near_by; uint8_t is_unmoved, unknown11[3]; };
struct Mesh {
    enum Kind : uint32_t { PLAIN, WITH_SHAPE, PLAIN_BY_ITSELF, SHAPE_BY_ITSELF };
    uint8_t unknown[0x1c];
    Kind kind;
    struct Model { uint8_t unknown[0x18], has_shape, unknown_two[3]; uint32_t state; int32_t near_by; uint32_t unknown_three[3], texture; } *model;
};
static_assert(__builtin_offsetof(Mesh::Model, texture) == 0x30 && __builtin_offsetof(Mesh, model) == 0x20);
struct MeshDrawer { uint8_t unknown[0xc]; uint32_t times; Look look; };
static_assert(__builtin_offsetof(MeshDrawer, look) == 0x10);
bool is_alike(const Look &one, const Look &other) {
    return one.texture == other.texture && one.has_shape == other.has_shape && one.state == other.state && one.near_by == other.near_by && one.is_unmoved == other.is_unmoved;
}
void device_set(uint32_t what, uint32_t how) { ask(at<void *>(SCREEN), 0xa4, what, how); }
bool is_wired() {   // (shown as wires)
    enum : uint32_t { GAME = 0x12f018c, SETTINGS = 0x24 };
    return in<uint8_t *>(at<void *>(GAME), SETTINGS)[2] != 0;
}
void __fastcall meshes_drawn(MeshDrawer *self, uint32_t, Mesh *const *all, int32_t many) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { FILLS = 5, WIRES = 2, WHOLE = 3, TIMES = 0x14002e8, LOOK_CHANGED = 0x97a4f0, SHAPED = 0xbc };
    static constexpr struct { uint32_t timer, draws; } BY_KIND[] = {{0x133fde0, 0x97adf0}, {0x1340150, 0x97afa0}, {0x1340820, 0x97bce0}, {0x13404b8, 0x97c2f0}};
    if (is_wired()) device_set(FILLS, WIRES);
    self->times = at(TIMES);
    not_moved();
    self->look = {0, 0, {}, 0xffffffff, 0, 1, {}};
    for (int32_t i = 0; i < many; i++) {
        const Mesh &mesh = *all[i];
        const Look now = {mesh.model->texture, mesh.model->has_shape, {}, mesh.model->state, mesh.model->near_by, mesh.kind == Mesh::PLAIN || mesh.kind == Mesh::PLAIN_BY_ITSELF, {}};
        if (!is_alike(now, self->look)) {
            ((void(__stdcall *)(const Look *, const Look *))LOOK_CHANGED)(&self->look, &now);
            self->look = now;
        }
        if (mesh.kind > Mesh::SHAPE_BY_ITSELF) continue;
        {
            const Timed timed(BY_KIND[mesh.kind].timer);
            of(BY_KIND[mesh.kind].draws, mesh.model);
        }
        if (mesh.kind >= Mesh::PLAIN_BY_ITSELF) self->look.texture = 0;   // (it was drawn with others of its own)
    }
    view_as_before(1);
    if (is_wired()) device_set(FILLS, WHOLE);
    ask(at<void *>(SCREEN), SHAPED, 0u, 0u, 0u);
}

// ---- 0xc0cff0 ----
// A shader's number that is known already, as a number of another kind (none when it cannot be that).
struct Known {
    uint16_t holders;
    uint8_t kind, is_row;
    uint32_t is_reckoned;
    const int32_t *value;
};
struct Literal { uint8_t kind, is_row, unknown[2]; const void *value; };
enum NumberKind : uint8_t { ANY = 0, TRUTH = 2, OF_TRUTH = 6, ONLY_NOUGHT = 7, REAL = 8, WHOLE = 0x1d, SMALL = 0x21, NOUGHT = 0x22, ONE_OR_NOUGHT = 0x24, BYTE = 0x25 };
Known *number_known(const Literal &its) { return of<Known *>(0xc0b980, &its); }
Known *number_known(NumberKind kind, const void *value) { return number_known(Literal{kind, 0, {}, value}); }
Known *number_known(NumberKind kind, int32_t value) { return number_known(kind, &value); }
Known *number_of(uint32_t maker, const int32_t *value) {
    Literal its;
    return number_known(*tell<const Literal *>(maker, &its, value));
}
Known *truth_as(const Known &self, uint8_t kind) {
    const int32_t value = *self.value;
    if (kind == ONE_OR_NOUGHT) return number_known(ONE_OR_NOUGHT, value ? 1 : 0);
    if (value) return nullptr;
    switch (kind) {
    case OF_TRUTH: return number_known(OF_TRUTH, 1);
    case SMALL: return number_known(SMALL, 0xff);
    case NOUGHT: return number_known(NOUGHT, 0);
    default: return nullptr;
    }
}
Known *whole_as(const Known &self, uint8_t kind) {
    enum : uint32_t { SMALL_OF = 0xc0a270, BYTE_OF = 0xc0a310 };
    const int32_t value = *self.value;
    switch (kind) {
    case ANY: return value ? nullptr : number_known(ANY, 0);
    case TRUTH: return number_known(TRUTH, value != 0);
    case ONLY_NOUGHT: return value ? nullptr : number_known(ONLY_NOUGHT, 0);
    case REAL: {
        const float real = (float)value;
        return number_known(REAL, &real);
    }
    case SMALL: return value >= 0 && value < 8 ? number_of(SMALL_OF, self.value) : nullptr;
    case BYTE: return value >= -0x80 && value < 0x80 ? number_of(BYTE_OF, self.value) : nullptr;
    default: return nullptr;
    }
}
Known *__fastcall known_as(Known *self, uint32_t, uint16_t wanted) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { BOTH = 0xc0aff0, LET_GO = 0xc0b9a0, WHOLE_OF = 0x87b650 };
    const uint8_t kind = (uint8_t)wanted;
    if (wanted == (self->kind | self->is_row << 8)) {
        self->holders++;
        return self;
    }
    if (self->is_reckoned || self->is_row || wanted >> 8) return nullptr;
    switch (self->kind) {
    case TRUTH: return truth_as(*self, kind);
    case ONLY_NOUGHT: {
        if (kind != ANY) return nullptr;
        Known *const nought = number_known(WHOLE, 0), *const made = of<Known *>(BOTH, self, nought);
        of(LET_GO, nought);
        return made;
    }
    case REAL: return kind == WHOLE ? number_known(WHOLE, whole(*(const float *)self->value)) : nullptr;
    case WHOLE: return whole_as(*self, kind);
    case BYTE: return kind == WHOLE ? number_of(WHOLE_OF, self->value) : nullptr;
    default: return nullptr;
    }
}

// ---- 0x950830 ----
// What is drawn by a shader of the game's own: its name, and what it is given.
template <class... A> void *material(uint32_t maker, void *room, A... given) {   // (fifteen more at the most, those not given pointed nowhere)
    static const uint8_t none = 0;
    const void *const n = &none;
    if constexpr (sizeof...(A) == 1) return tell<void *>(maker, room, given..., n, n, n, n, n, n, n, n, n, n, n, n, n, n, n);
    else return tell<void *>(maker, room, given..., n, n, n, n, n, n, n, n, n, n, n, n, n);
}
enum : uint32_t { WITH_A_PICTURE = 0x431070, WITH_TWO_PICTURES = 0x9506f0, SHADERS = 0x13d0e04, SHADER_NAMED = 0xbdf160, SHADER_SAID = 0xbdf180, DRAWN_BY = 0xb0 };
template <class... A> void shader_set(void *device, const char *name, uint32_t found_by, uint32_t maker, A... given) {
    const Text its(made_by(0xbcfb10, name));
    void *const shaders = at<void *>(SHADERS);
    uint32_t room[0x40];
    void *const with = material(maker, room, given...);
    ask(device, DRAWN_BY, tell(found_by, shaders, &its.block), with);
}
void __fastcall jet_look_set(uint8_t *self) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { HOW_DRAWN = 0x10, ALONG = 0x14, PICTURE = 0x18, IS_SET = 0x28, GAME = 0x12f018c, SEEN = 0xdc, SEEN_PICTURE = 0x4828b0, COUNTS = 0x133a284, COUNTED = 0xcd6480 };
    self[IS_SET] = 1;
    const uint32_t how = in(self, HOW_DRAWN);
    if (how == 0) {   // what is behind it bent
        const float moved[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {in<float>(self, ALONG), 0, 1, 0}, {0, 0, 0, 0}};
        const uint32_t behind = of(SEEN_PICTURE, in<void *>(at<void *>(GAME), SEEN)), picture = in(self, PICTURE);
        shader_set(at<void *>(SCREEN), "WaterJetRefraction", SHADER_NAMED, WITH_TWO_PICTURES, &picture, &behind, &moved);
    } else if (how == 1) {
        const uint32_t picture = in(self, PICTURE);
        shader_set(at<void *>(SCREEN), "WaterJet", SHADER_NAMED, WITH_A_PICTURE, &picture);
    }
    of(COUNTED, (void *)(uintptr_t)COUNTS);
}

// ---- 0x959ae0 ----
// The shadows' pictures shown in a corner of the screen, to look for faults.
struct Pictures { uint32_t unknown; uint32_t *all; };
void picture_shown(void *device, uint32_t picture, float top, float bottom) {
    enum : uint32_t { PICTURE_OF = 0xbfc470, FROM = 0xbd44b0, TO = 0xbd4940 };
    const float across = 150;
    const uint32_t its = of(PICTURE_OF, (void *)(uintptr_t)picture);
    shader_set(device, "GE_Shadows_DebugShadowBuffer", SHADER_SAID, WITH_A_PICTURE, &its);
    tell(FROM, device, 0.0f, top);
    tell(TO, device, across, bottom, 0u);
}
void __fastcall shadows_shown(int32_t which, const Pictures *first, const Pictures *second) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { IS_WIRED = 0x133b42c, IS_READY = 0x133a26c, FILLS = 5, WHOLE = 3, DEPTH_KEPT = 0xb, IS_OLD = 0x1400304, CAMERA = 0x1400160, VIEW = 0x1400240, WAS_PLACED = 0xb4, ON_PAGE = 0x6c, LAST = 10 };
    if (!first && !second) return;
    void *const device = at<void *>(SCREEN);
    if (which > LAST) which = LAST;
    if (at(IS_WIRED)) ask(device, 0xa4, (uint32_t)FILLS, (uint32_t)WHOLE);
    ask(device, 0xa4, (uint32_t)DEPTH_KEPT, 0u);
    if (at<uint8_t>(IS_OLD) & 1) of(0xcd75c0, (void *)(uintptr_t)CAMERA);
    placed_as(device, OF_VIEW, (void *)(uintptr_t)VIEW);
    if (!at(IS_READY)) return;
    alignas(16) const Matrix world = *ask<const Matrix *>(device, WAS_PLACED, 0u);
    alignas(16) const Matrix other = *ask<const Matrix *>(device, WAS_PLACED, 1u);
    ask(device, ON_PAGE, 800.0f, 600.0f);
    if (first) picture_shown(device, first->all[which], 0, 150);
    if (second) picture_shown(device, (uint32_t)(uintptr_t)second->all, 150, 300);
    placed_as(device, 1, &other);
    placed_as(device, OF_WORLD, &world);
}

// ---- 0x9de820 ----
// What the sky reflects, made anew from the six pictures of this hour's sky, each upside down in its file.
struct Library : Source {
    uint32_t unknown;
    Library() { of(0xbdbd90, this); }
    void looks_nowhere(uint32_t place) {
        Source none;
        looks_in(this, place, of<void *>(0xbd9ad0, &none));
    }
};
struct Locked { uint32_t pitch; uint32_t *points; };
void upside_down(const Locked &to, const Locked &from, int32_t size) {
    for (int32_t row = 0; row < size; row++) {
        const uint32_t *const its = from.points + (size - row - 1) * from.pitch / sizeof(uint32_t);
        uint32_t *const out = to.points + to.pitch * row / sizeof(uint32_t);
        for (int32_t i = 0; i < size; i++) out[i] = its[i];
    }
}
void *first_picture(const void *found) {
    enum : uint32_t { MANY = 0x30, ALL = 0x34 };
    void ***const its = in<uint16_t>((void *)found, MANY) ? *in<void ****>((void *)found, ALL) : nullptr;
    return **its;
}
void __fastcall sky_reflected(uint8_t *self) {
    g_repeats_zzzzzzzzzl++;
    enum : uint32_t { REFLECTION = 0xc, HOUR = 0x10, NAMES = 0x1341874, DESCRIBED = 0x30, SIDE_LOCKED = 4, SIDE_LET_GO = 8, IS_CHANGED = 0xc, LOCKED = 0x18, LET_GO = 0x1c, SIDES = 6, FOUND = 0x403e50, ALL_ENDED = 0xddcf39, TEXT_ENDED = 0x4012e0 };
    const Text hour(at<const Text>(NAMES + in(self, HOUR) * 4).shared());
    static constexpr uint32_t WHICH[SIDES] = {0, 1, 2, 3, 4, 5};
    Block sides[SIDES];
    static const char *const SIDE_NAMES[SIDES] = {"PX", "NX", "PY", "NY", "PZ", "NZ"};
    for (uint32_t i = 0; i < SIDES; i++) sides[i] = wide_text(SIDE_NAMES[i]);
    {
        Text path;
        joined("Sky\\EnvCubemap_", &path.block, hour.block);
        Library library;
        looks_in(&library, letters_of(path.block));
        void *const reflection = in<void *>(self, REFLECTION);
        uint32_t room[8];
        const int32_t size = *ask<const int32_t *>(reflection, DESCRIBED, room);
        for (uint32_t i = 0; i < SIDES; i++) {
            Text name;
            joined("EnvCubemap", &name.block, sides[i]);
            Found found;
            {
                const Bytes its(name.block);
                tell(FOUND, &found, &its.block, &library, 1u);
            }
            if (!found.is_there()) continue;
            void *const picture = first_picture(found.its);
            Locked from, to;
            ask(picture, LOCKED, &from, 0u, 0u, 1u);
            ask(in<void *>(self, REFLECTION), SIDE_LOCKED, &to, WHICH[i], 0u, 0u, 2u);
            upside_down(to, from, size);
            ask(picture, LET_GO);
            ask(in<void *>(self, REFLECTION), SIDE_LET_GO);
        }
        ask(in<void *>(self, REFLECTION), IS_CHANGED, 0u);
        const FilesHeld held;
        library.looks_nowhere(1);
        library.looks_nowhere(0);
    }
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))ALL_ENDED)(sides, sizeof(Block), SIDES, TEXT_ENDED);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc6b710[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x1c, 0x31, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZL::BarDrawn", 0xc6b710, first_0xc6b710, (&bar_drawn), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0xc67210[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xac, 0x29, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZL::ControlDrawn", 0xc67210, first_0xc67210, (&control_drawn), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0xa018d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x8b, 0x45, 0x08, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZZZZL::ThingsInArea", 0xa018d0, first_0xa018d0, (&things_in_area), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0x97a700[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xa1, 0x8c, 0x01, 0x2f, 0x01};
REWRITE("RepeatsZZZZZZZZZL::MeshesDrawn", 0x97a700, first_0x97a700, (&meshes_drawn), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0xc0cff0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x50, 0x66, 0x8b, 0x45, 0x08, 0x56};
REWRITE("RepeatsZZZZZZZZZL::KnownAs", 0xc0cff0, first_0xc0cff0, (&known_as), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0x950830[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x02, 0xb3, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZL::JetLookSet", 0x950830, first_0x950830, (&jet_look_set), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0x959ae0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x02, 0xb4, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZL::ShadowsShown", 0x959ae0, first_0x959ae0, (&shadows_shown), &g_repeats_zzzzzzzzzl);
static const uint8_t first_0x9de820[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x47, 0x5f, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZL::SkyReflected", 0x9de820, first_0x9de820, (&sky_reflected), &g_repeats_zzzzzzzzzl);
