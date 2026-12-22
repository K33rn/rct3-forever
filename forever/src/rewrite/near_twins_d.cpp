// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): labels made with their picture,
// parts shown and hidden, makers' objects, shapes drawn, sums kept per square, things told how far away they are, and others.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"

namespace {

volatile long g_near_twins_d;

void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void made_ready(void *object) {
    if (!(field<uint8_t>(object, 0x2c) & 1)) tell(0x800860, object);
}
Exact below(float v) {   // the whole number at or below
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v >= r ? r : r - 1.0f;
}

// ---- a title and its picture ----------------------------------------------------------------------------------------------
struct Named { uint32_t words[2]; const uint16_t *chars; };
void *label() {
    void *const room = memory(0x118);
    return room ? tell<void *>(0x6ab2a0, room, 0u, 0u, 0x210u) : nullptr;
}
void titled(void *of, const Named *name, const void *more) {
    Text start(wide_or_none(name->chars)), whole;
    TextBlock *const *const made = tell<TextBlock *const *>(0x403bb0, &start, &whole, more);
    TextBlock *&text = field<TextBlock *>(of, 0x114);
    if (*made == text) return;
    let_go(text);
    text = *made;
    text->holders++;
}
void *__thiscall title_made(uint8_t *self, const Named *name, const void *more, uint32_t of, const uint32_t *colour, const uint32_t *second_colour, uint8_t how, uint32_t scope, uint32_t place) {
    g_near_twins_d++;
    tell(0x6af7e0, self, scope, place);
    field(self, 0) = 0xf42d10, field(self, 4) = 0xf42cfc;
    field<void *>(self, 0xd4) = label();
    field<void *>(self, 0xd8) = label();
    field(self, 0xdc) = of, self[0xe0] = how;
    titled(field<void *>(self, 0xd4), name, more);
    field(field<void *>(self, 0xd4), 0xe0) = *colour;
    field(field<void *>(self, 0xd8), 0xe0) = *second_colour;
    return self;
}
void *__thiscall title_made_with(uint8_t *self, const Named *name, void *picture, const void *more, uint32_t of, const uint32_t *colour, const uint32_t *second_colour, uint8_t how, uint32_t scope,
                                 uint32_t place) {
    g_near_twins_d++;
    tell(0x6af7e0, self, scope, place);
    field(self, 0) = 0xf42c08, field(self, 4) = 0xf42bf4;
    field<void *>(self, 0xd4) = label();
    field<void *>(self, 0xd8) = picture;
    field(self, 0xdc) = of, self[0xe0] = how;
    titled(field<void *>(self, 0xd4), name, more);
    field(field<void *>(self, 0xd4), 0xe0) = *colour;
    field(field<void *>(self, 0xd8), 0xe0) = *second_colour;
    return self;
}

// ---- what a part says of itself, nothing when it is not there -------------------------------------------------------------
template <uint32_t ID, uint32_t SAYS, bool SHARES, bool TOLD> TextBlock **__thiscall parts_text(uint8_t *self, TextBlock **to) {
    g_near_twins_d++;
    if (uint8_t *const part = kept_part<ID>(self + 0x38)) {
        if (!SHARES) tell(SAYS, part, to);
        else {   // (one of its own, held here too)
            *to = *tell<TextBlock **>(SAYS, part);
            (*to)->holders++;
        }
        return to;
    }
    if (TOLD) ask(self, 0x18, 1u);
    *to = wide_text((const char *)0xf264ad);
    return to;
}

// ---- shown and hidden, with all inside ------------------------------------------------------------------------------------
// every value of a list from `node` on, found again by a node of this function's own put in after each: the list may change meanwhile
template <class F> void each_value_as_it_changes(Node *node, F f) {
    Node here;
    here.next = node, here.prev = node->prev;
    node->prev->next = &here;
    node->prev = &here;
    while (here.next->next) {
        Node *const at = here.next;
        unlink(&here);
        here.next = at->next, here.prev = at;
        at->next->prev = &here;
        at->next = &here;
        if (at->value) f((uint8_t *)at->value);
    }
    unlink(&here);
}
template <bool SHOW, uint32_t ITSELF, uint32_t TOLD> void __thiscall all_shown(uint8_t *self) {
    g_near_twins_d++;
    enum { WANTED = 1, SHOWN = 2 };
    uint32_t &is = field(self, 0x94);
    if (!!(is & SHOWN) == SHOW) return;
    is ^= SHOWN;
    for (uint32_t list = 0x4c; list <= 0x64; list += 0x18)
        each_value_as_it_changes(field<Node *>(self, list), [](uint8_t *inside_it) {
            if (!SHOW || (inside_it[0x94] & WANTED)) tell(ITSELF, inside_it);
        });
    ask(self, TOLD);
}

// ---- constructors of four parts of one kind -------------------------------------------------------------------------------
void begun(uint8_t *self, uint32_t table, uint32_t part_table) {
    g_near_twins_d++;
    field(self, 0) = 0xf2694c;
    tell(0x967c10, self + 4, self);
    field(self, 0) = table, field(self, 4) = part_table;
}
template <class... At> void cleared(uint8_t *self, At... at) { ((field(self, at) = 0), ...); }
const uint32_t PART_KIND = 0x133d070, FARTHEST = 0x7f7fffff;
void *__thiscall part_a(uint8_t *self, uint8_t *maker) {
    begun(self, 0xf7ec28, 0xf7ec14);
    field(self, 0x10) = 1500;
    cleared(self, 0x28, 0x2c, 0x30, 0x60, 0x64, 0x68, 0x6c, 0x78);
    made_known(maker, 0x133f704, PART_KIND, 4);
    return self;
}
void *__thiscall part_b(uint8_t *self, uint8_t *maker) {
    begun(self, 0xf7e994, 0xf7e980);
    field(self, 0x10) = 1500;
    field(self, 0x2c) = field(self, 0x3c) = FARTHEST;
    cleared(self, 0x60, 0x64, 0x68);
    made_known(maker, 0x133d4a8, PART_KIND, 4);
    return self;
}
void *__thiscall part_c(uint8_t *self, uint8_t *maker) {
    begun(self, 0xf7e9ec, 0xf7e9d8);
    field(self, 0x1c) = field(self, 0x2c) = FARTHEST;
    cleared(self, 0x50, 0x54, 0x58);
    made_known(maker, 0x133e5c0, PART_KIND, 4);
    return self;
}
void *__thiscall part_d(uint8_t *self, uint8_t *maker) {
    begun(self, 0xf7eb78, 0xf7eb64);
    cleared(self, 0x20, 0x24, 0x28, 0x50);
    made_known(maker, 0x133f6ec, PART_KIND, 4);
    return self;
}

// ---- three points drawn in a colour, as a triangle or as the lines round it -----------------------------------------------
struct Corner { float x, y; uint32_t z, colour; };
template <uint32_t CORNERS, uint32_t KIND> void __fastcall three_drawn(void *view, const Corner *a, const Corner *b, const Corner *c, uint32_t colour) {
    g_near_twins_d++;
    float where[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    ask(view, 0xb8, 0u, (float *)where);
    ask(view, 0xac, *(uint32_t *)0x13d28a0, *(uint32_t *)0x13d0e34);
    void *const buffer = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(CORNERS, 0x201, 3);
    Corner *const to = ask<Corner *>(buffer, 8, 0u, CORNERS, 0u);
    const Corner *const from[4] = {a, b, c, a};
    for (uint32_t i = 0; i < CORNERS; i++) {
        to[i].x = kept(from[i]->x), to[i].y = kept(from[i]->y);
        to[i].z = from[i]->z, to[i].colour = colour;
    }
    ask(buffer, 0xc);
    void *const mesh = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(KIND, buffer, 0, 0x40000000, 0, 0, 0, 0, 0, 0);
    if (!--field<uint16_t>(buffer, 4)) ask(buffer, 0, 1u);
    ask(view, 0x44, mesh);
    if (!--field<uint16_t>(mesh, 4)) ask(mesh, 4);
}

// ---- a view's angle set by the mouse, or its box moved with it ------------------------------------------------------------
struct Rect { float left, top, right, bottom; };
template <bool LETTERBOXED> void __thiscall mouse_moved(uint8_t *self, const void *mouse) {
    g_near_twins_d++;
    enum { TITLE = 18 };
    const auto at = [mouse](uint32_t a) { return (Exact)field<float>((void *)mouse, a); };
    const auto own = [self](int32_t a) { return (Exact) * (const float *)(self + a); };
    if (self[0x2c]) {   // (being dragged)
        const float left = kept(at(0xf8) + own(0x30) - at(0xe8));
        const Exact top = at(0xfc) + own(0x34) - at(0xec);
        void *const window = field<void *>(*(void **)(self - 0xa0), 0x3c);
        const auto side = [window](uint32_t a) { return (Exact)field<float>(window, a); };
        const Rect moved = {left, kept(top), kept(side(0x84) - side(0x7c) + left), kept(side(0x88) - side(0x80) + top)};
        tell(0x6afaf0, window, (const Rect *)&moved);
        return;
    }
    if (!kept_part<0x13ce434>(self + 0x10)) return;
    float across;
    if (LETTERBOXED) {   // (the picture is square, in the middle)
        const float high = kept(own(-0x54) - own(-0x5c) - (float)TITLE), wide = kept(own(-0x58) - own(-0x60));
        const float square = high > wide ? wide : high;
        across = kept(at(0xf8) - (own(-0x58) - own(-0x60) - square) * 0.5f);
        if (!(across >= 0.0f)) across = 0.0f;
    } else across = kept(at(0xf8) - (own(-0x58) - own(-0x60)) * 0.5f);
    float down = kept(at(0xfc) - (float)TITLE);
    if (!(down >= 0.001f)) down = 0.001f;
    Exact angle, one = 1.0L;
    __asm__("fpatan" : "=t"(angle) : "0"(one), "u"((Exact)across / down) : "st(1)");
    field<float>(kept_part<0x13ce434>(self + 0x10), 0x40) = kept(angle);
}

// ---- the crew's places by kind --------------------------------------------------------------------------------------------
uint8_t *place(uint8_t *self, uint32_t which) { return kept_part<0x13cde74>(self + 0x218 + which * 0x1c); }
uint8_t *__thiscall place_by_number(uint8_t *self, uint32_t number, uint8_t none) {
    g_near_twins_d++;
    if (none) return nullptr;
    switch (number) {
    case 1: return place(self, 1);
    case 3: return place(self, 0);
    case 5: return place(self, 2);
    case 7: return place(self, 3);
    }
    return nullptr;
}
uint8_t *__thiscall place_by_bit(uint8_t *self, uint32_t bit) {
    g_near_twins_d++;
    switch (bit) {
    case 1: return place(self, 0);
    case 2: return place(self, 1);
    case 4: return place(self, 2);
    case 8: return place(self, 3);
    }
    return nullptr;
}

// ---- the mean of what is on each three by three squares, one more or one fewer --------------------------------------------
struct Mean { float x, y; int32_t count; uint32_t word; };
struct Means {
    uint8_t before[0x4c];
    int32_t left, top, right;   // (those it keeps, in squares)
    uint8_t pad[0x1c];
    Mean *means;                // +0x74
    uint32_t word78;
    int32_t from_x, from_y;     // +0x7c
    int32_t least_x, least_y, most_x, most_y;   // +0x84, all that changed
};
template <int STEP> void __thiscall mean_changed(Means *self, int32_t x, int32_t y, uint32_t what) {
    g_near_twins_d++;
    const int32_t first = (self->left - self->from_x) / 3, wide = (self->right - self->from_x) / 3 - first + 1;
    Mean &mean = self->means[(x - self->from_x) / 3 + ((y - self->from_y) / 3 - (self->top - self->from_y) / 3) * wide - first];
    const int32_t count = mean.count += STEP;
    float one[2];
    ((void(__fastcall *)(float *, int32_t, int32_t, uint32_t))0xabc300)(one, x, y, what);
    if (count > (STEP > 0 ? 1 : 0)) {
        const Exact before = (Exact)count - STEP, share = 1.0L / count;
        const Exact all_x = before * mean.x + (Exact)one[0] * STEP;
        const float all_y = kept((Exact)kept(before * mean.y) + (Exact)one[1] * STEP);
        mean.x = kept(share * all_x), mean.y = kept((Exact)all_y * kept(share));
    } else if (STEP > 0) mean.x = one[0], mean.y = one[1];
    if (x < self->least_x) self->least_x = x;
    if (y < self->least_y) self->least_y = y;
    if (x > self->most_x) self->most_x = x;
    if (y > self->most_y) self->most_y = y;
}

// ---- everything in a tree of squares told how far away it is --------------------------------------------------------------
struct Square { void *things[4]; float low[3]; uint32_t word1c; float high[3]; uint32_t word2c; int32_t count; uint32_t words[3]; };
struct Layer { int32_t width; uint32_t word4; Square *squares; };
// how far from a point: given, or (negative) to the nearest of the square's box
float how_far(const Square &square, const float *from, float given) {
    if (!(given < 0.0f)) return given;
    const auto off = [&](int i) { return (Exact)(from[i] > square.high[i] ? square.high[i] : from[i] < square.low[i] ? square.low[i] : from[i]) - from[i]; };
    const Exact x = kept(off(0)), y = off(1), z = off(2);
    return kept(root(z * z + y * y + x * x));
}
template <class TELL, class REST> void squares_told(uint8_t *self, int32_t layer, int32_t x, int32_t y, const float *from, float given, TELL tell_one, REST rest) {
    g_near_twins_d++;
    const auto here = [&]() -> Square & {
        const Layer &l = *field<Layer **>(self, 0x390)[layer];
        return l.squares[y * l.width + x];
    };
    while (here().count > 0) {
        const float away = how_far(here(), from, given);
        const int32_t at = (int32_t)(&here() - field<Layer **>(self, 0x390)[layer]->squares);
        for (int i = 0; i < 4; i++)
            if (void *const thing = field<Layer **>(self, 0x390)[layer]->squares[at].things[i]) tell_one(thing, away);
        if (!layer) return;
        // the four of the layer below, the last of them here
        layer--, x *= 2, y *= 2;
        rest(layer, x, y);
        rest(layer, x + 1, y);
        rest(layer, x, y + 1);
        x++, y++;
    }
}
void __thiscall squares_told_with(uint8_t *self, int32_t layer, int32_t x, int32_t y, const float *from, float given, uint32_t what) {
    squares_told(self, layer, x, y, from, given, [what](void *thing, float away) { ask(thing, 4, away, what); },
                 [=](int32_t l, int32_t i, int32_t j) { tell(0x88f1e0, self, l, i, j, from, given, what); });
}
void __thiscall squares_told_only(uint8_t *self, int32_t layer, int32_t x, int32_t y, const float *from, float given) {
    squares_told(self, layer, x, y, from, given, [](void *thing, float away) { ask(thing, 0, away); },
                 [=](int32_t l, int32_t i, int32_t j) { tell(0x88efe0, self, l, i, j, from, given); });
}

// ---- what is on the ground's squares near a place, told of it --------------------------------------------------------------
struct Placed { int32_t x, y; uint32_t word8; void *object; };
struct PlacedList { uint8_t before[0x10]; Placed **sorted; uint32_t word14; int32_t count; };   // (by y, then by x)
struct GroundPlace { uint8_t before[0xc]; float left, top, across, down; };
const GroundPlace &ground() {
    void *const world = singleton(0x40a090);
    made_ready(world);
    return *field<const GroundPlace *>(world, 0x54);
}
template <class F> void each_near(const PlacedList *self, float left, float right, float top, float bottom, F f) {   // (whole numbers, and one more all round)
    g_near_twins_d++;
    const int32_t from_x = whole(left) - 1, to_x = whole(right) + 1, from_y = whole(top) - 1, to_y = whole(bottom) + 1;
    for (int32_t y = from_y; y < to_y; y++)
        for (int32_t x = from_x; x < to_x; x++)
            for (int32_t low = 0, high = self->count - 1; low <= high;) {
                const int32_t middle = low + (high - low) / 2;
                const Placed *const p = self->sorted[middle];
                if (y == p->y && x == p->x) {
                    f(p->object);
                    break;
                }
                if (y > p->y || (y == p->y && x > p->x)) low = middle + 1;
                else high = middle - 1;
            }
}
void __thiscall near_told(const PlacedList *self, float x, float y, float round, uint32_t a, uint32_t b) {
    const GroundPlace &g = ground();
    const float across = kept(1.0L / g.across), down = kept(1.0L / g.down);
    const auto square = [](Exact v, float from, float times) { return kept(below(kept((v - from) * times))); };
    each_near(self, square((Exact)x - round, g.left, across), square((Exact)x + round, g.left, across), square((Exact)y - round, g.top, down), square((Exact)y + round, g.top, down),
              [&](void *thing) { tell(0x90aef0, thing, x, y, round, a, b); });
}
void __thiscall near_line_told(const PlacedList *self, float left, float right, float y, uint32_t a) {
    const GroundPlace &g = ground();
    const float across = kept(1.0L / g.across), row = kept(below(kept(((Exact)y - g.top) / g.down)));
    const auto square = [&](float v) { return kept(below(kept(((Exact)v - g.left) * across))); };
    each_near(self, square(left), square(right), row, row, [&](void *thing) { tell(0x90b150, thing, left, right, y, a); });
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x615ee0[] = {0x6a, 0xff, 0x68, 0x49, 0xaf, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::TitleMade", 0x615ee0, first_0x615ee0, (&title_made), &g_near_twins_d);
static const uint8_t first_0x6159a0[] = {0x6a, 0xff, 0x68, 0xae, 0xae, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::TitleMadeWith", 0x6159a0, first_0x6159a0, (&title_made_with), &g_near_twins_d);
static const uint8_t first_0x8b7780[] = {0x6a, 0xff, 0x68, 0x3b, 0x5b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartsText8B7780", 0x8b7780, first_0x8b7780, (&parts_text<0x13112f0, 0x8b6900, false, true>), &g_near_twins_d);
static const uint8_t first_0x98f7c0[] = {0x6a, 0xff, 0x68, 0x2b, 0xe2, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartsText98F7C0", 0x98f7c0, first_0x98f7c0, (&parts_text<0x1341354, 0x98da70, true, false>), &g_near_twins_d);
static const uint8_t first_0x7af770[] = {0x6a, 0xff, 0x68, 0xfb, 0x6a, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartsText7AF770", 0x7af770, first_0x7af770, (&parts_text<0x1309020, 0x7c8700, false, false>), &g_near_twins_d);
static const uint8_t first_0x6ae130[] = {0x83, 0xec, 0x0c, 0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x94, 0x00, 0x00, 0x00, 0x8b};
REWRITE("NearTwinsD::AllShown6AE130", 0x6ae130, first_0x6ae130, (&all_shown<true, 0x6ae130, 8>), &g_near_twins_d);
static const uint8_t first_0x6ae2f0[] = {0x83, 0xec, 0x0c, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x94, 0x00, 0x00, 0x00, 0x8b, 0xc8};
REWRITE("NearTwinsD::AllShown6AE2F0", 0x6ae2f0, first_0x6ae2f0, (&all_shown<false, 0x6ae2f0, 0xc>), &g_near_twins_d);
static const uint8_t first_0x978da0[] = {0x6a, 0xff, 0x68, 0x6b, 0xc6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartA", 0x978da0, first_0x978da0, (&part_a), &g_near_twins_d);
static const uint8_t first_0x974d80[] = {0x6a, 0xff, 0x68, 0x0b, 0xc1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartB", 0x974d80, first_0x974d80, (&part_b), &g_near_twins_d);
static const uint8_t first_0x976290[] = {0x6a, 0xff, 0x68, 0xdb, 0xc1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartC", 0x976290, first_0x976290, (&part_c), &g_near_twins_d);
static const uint8_t first_0x9776a0[] = {0x6a, 0xff, 0x68, 0xdb, 0xc4, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsD::PartD", 0x9776a0, first_0x9776a0, (&part_d), &g_near_twins_d);
static const uint8_t first_0xbf75c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xd9, 0x8b};
REWRITE("NearTwinsD::ThreeDrawnBF75C0", 0xbf75c0, first_0xbf75c0, (&three_drawn<4, 2>), &g_near_twins_d);
static const uint8_t first_0xbf86c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("NearTwinsD::ThreeDrawnBF86C0", 0xbf86c0, first_0xbf86c0, (&three_drawn<3, 3>), &g_near_twins_d);
static const uint8_t first_0xace520[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x2c, 0x84, 0xc0, 0x74, 0x75, 0x8b};
REWRITE("NearTwinsD::MouseMovedACE520", 0xace520, first_0xace520, (&mouse_moved<true>), &g_near_twins_d);
static const uint8_t first_0xaeb280[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x2c, 0x84, 0xc0, 0x74, 0x75, 0x8b};
REWRITE("NearTwinsD::MouseMovedAEB280", 0xaeb280, first_0xaeb280, (&mouse_moved<false>), &g_near_twins_d);
static const uint8_t first_0xab0780[] = {0x8a, 0x44, 0x24, 0x08, 0x84, 0xc0, 0x57, 0x8b, 0xf9, 0x74, 0x06, 0x33, 0xc0, 0x5f};
REWRITE("NearTwinsD::PlaceByNumber", 0xab0780, first_0xab0780, (&place_by_number), &g_near_twins_d);
static const uint8_t first_0xab0930[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x48, 0x83, 0xf8, 0x07, 0x57, 0x8b, 0xf9, 0x0f, 0x87};
REWRITE("NearTwinsD::PlaceByBit", 0xab0930, first_0xab0930, (&place_by_bit), &g_near_twins_d);
static const uint8_t first_0xabca20[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x77, 0x7c, 0x8b, 0x4f};
REWRITE("NearTwinsD::MeanChangedABCA20", 0xabca20, first_0xabca20, (&mean_changed<1>), &g_near_twins_d);
static const uint8_t first_0xabcbb0[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x77, 0x7c, 0x8b, 0x4f};
REWRITE("NearTwinsD::MeanChangedABCBB0", 0xabcbb0, first_0xabcbb0, (&mean_changed<-1>), &g_near_twins_d);
static const uint8_t first_0x88f1e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x8b, 0x5d, 0x08, 0x56};
REWRITE("NearTwinsD::SquaresToldWith", 0x88f1e0, first_0x88f1e0, (&squares_told_with), &g_near_twins_d);
static const uint8_t first_0x88efe0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x8b, 0x5d, 0x08, 0x56};
REWRITE("NearTwinsD::SquaresToldOnly", 0x88efe0, first_0x88efe0, (&squares_told_only), &g_near_twins_d);
static const uint8_t first_0x901600[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x8b, 0xd9, 0x56, 0x89, 0x5c, 0x24, 0x18, 0xe8, 0x7f};
REWRITE("NearTwinsD::NearTold", 0x901600, first_0x901600, (&near_told), &g_near_twins_d);
static const uint8_t first_0x901810[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x8b, 0xd9, 0x56, 0x89, 0x5c, 0x24, 0x14, 0xe8, 0x6f};
REWRITE("NearTwinsD::NearLineTold", 0x901810, first_0x901810, (&near_line_told), &g_near_twins_d);
