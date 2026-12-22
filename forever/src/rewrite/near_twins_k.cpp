// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): a land cut smaller from each of
// its sides, a grid of lists made larger, a model's vertices handed over, a texture stage's settings, a half circle drawn with its
// hand, what keeps a table file let go.
#include "exact_math.h"
#include "game_text.h"
#include "model_vertices.h"

namespace {

volatile long g_near_twins_k;
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void *of_many(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(size); }
void many_gone(void *what) { ((void(__cdecl *)(void *))0xbce010)(what); }

// ---- a land cut smaller ------------------------------------------------------------------------------------------------------
struct Land { void *calls; uint8_t wide, tall; uint32_t word8; float x, z, step_x, step_z; };
// a square of one land made like one of another's (the lands in esi and edx)
void square_copied(const Land *from, Land *to, uint8_t x, uint8_t z, uint8_t to_x, uint8_t to_z) {
    const uint32_t places[] = {x, z, to_x, to_z};
    const uint32_t *at = places;
    uint32_t function = 0x8d67a0;
    __asm__ volatile("pushl 12(%0)\n\tpushl 8(%0)\n\tpushl 4(%0)\n\tpushl (%0)\n\tcall *%1" : "+a"(at), "+c"(function), "+d"(to) : "S"(from) : "memory", "cc");
}
// things there are one of, made when first asked for; some made ready each time until they are
void made_ready(uint8_t *thing) {
    if (!(thing[0x2c] & 1)) tell(0x800860, thing);
}
uint8_t *the_first() {
    uint8_t *&the = *(uint8_t **)0x130625c;
    if (!the) {
        void *const room = memory(0xd0);
        the = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        made_ready(the);
    }
    return the;
}
void *the_second() {
    void *&the = *(void **)0x12f4634;
    if (!the) {
        void *const room = memory(0x24);
        the = room ? tell<void *>(0x48a400, room) : nullptr;
    }
    return the;
}
void *the_third() {   // (its maker keeps it, as the next one's does)
    void *volatile &the = *(void *volatile *)0x1306cd0;
    if (!the)
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    return the;
}
uint8_t *the_fourth() {
    uint8_t *volatile &the = *(uint8_t *volatile *)0x133a270;
    if (!the) {
        if (void *const room = memory(0x178)) tell(0x947720, room, 0u, 0u, 0u);
        made_ready(the);
    }
    return the;
}
struct Squares { int32_t x, z, to_x, to_z; };
// ACROSS: the columns are cut, else the rows; FIRST: the first ones and the rest moved up, else the last ones
template <bool ACROSS, bool FIRST> bool __thiscall land_cut(uint8_t *self, int32_t by) {
    g_near_twins_k++;
    Land *&land = field<Land *>(self, 0x54);
    if (by <= 0 || (ACROSS ? land->wide : land->tall) - by < 1) return false;
    if (void *const waiting = *(void **)0x13ce668) tell(0xafa6b0, waiting);
    const float number = (float)by, HIGHEST = 32767.0f, LOWEST = -32768.0f, NEXT = 0.009999999776482582f;
    float start[2] = {land->x, land->z};
    if (FIRST) start[!ACROSS] = kept((Exact)by * (ACROSS ? land->step_x : land->step_z) + start[!ACROSS]);
    Land *const made = ((Land *(__fastcall *)(uint8_t, uint8_t, const float *, const float *, bool))0x8c8ba0)(
        (uint8_t)(land->wide - (ACROSS ? by : 0)), (uint8_t)(land->tall - (ACROSS ? 0 : by)), FIRST ? start : &land->x, &land->step_x, !*(uint32_t *)0x10edc58);
    const int32_t from_x = FIRST && ACROSS ? (uint8_t)by : 0, from_z = FIRST && !ACROSS ? (uint8_t)by : 0;
    for (int32_t z = from_z; z < land->tall - (FIRST || ACROSS ? 0 : by); z++)
        for (int32_t x = from_x; x < land->wide - (FIRST || !ACROSS ? 0 : by); x++) square_copied(land, made, (uint8_t)x, (uint8_t)z, (uint8_t)(x - from_x), (uint8_t)(z - from_z));

    tell(ACROSS ? FIRST ? 0x7241e0 : 0x7242c0 : FIRST ? 0x724300 : 0x7243e0, the_first(), by);
    uint8_t *windows = *(uint8_t **)0x1306194;
    if (!windows) windows = singleton<uint8_t *>(0x708520);
    tell(0x709560, field<void *>(windows, 0x190));
    // what lay on the squares cut off is told, and what lies on the others that they move
    const int32_t dx = ACROSS ? -by : 0, dz = ACROSS ? 0 : -by;
    Squares cut = {0, 0, land->wide - 1, land->tall - 1};
    if (FIRST) (ACROSS ? cut.to_x : cut.to_z) = by - 1;
    else if (ACROSS) cut.x = land->wide - by;
    else cut.z = land->wide - by, cut.to_z = land->wide - 1;   // (as wide, not as tall: the game's own slip)
    ((void(__fastcall *)(int32_t, int32_t, int32_t, int32_t))0x42e5f0)(cut.x, cut.z, cut.to_x, cut.to_z);
    const auto cut_told = [&] { tell(0x7343a0, singleton(0x47dbd0), cut.x, cut.z, cut.to_x, cut.to_z); };
    if (FIRST) {
        ((void(__fastcall *)(int32_t, int32_t))0x42e680)(dx, dz);
        tell(0xba2ac0, singleton(0x491140), dx, dz, 0, 0);
        cut_told();
        tell(0x733b10, singleton(0x47dbd0), dx, dz);
    } else {
        cut_told();
        tell(0xba2ac0, singleton(0x491140), 0, 0, dx, dz);
    }
    {
        // the space above and below the squares cut off, but for a little beside those that stay
        float low[3] = {land->x, LOWEST, land->z};
        const Exact x = land->x, z = land->z, step_x = land->step_x, step_z = land->step_z;
        float high[3] = {kept(land->wide * step_x + x), HIGHEST, kept(land->tall * step_z + z)};
        if (FIRST && ACROSS) high[0] = kept((number * step_x + x) - NEXT);
        else if (FIRST) high[2] = kept((number * step_z + z) - NEXT);
        else if (ACROSS) low[0] = kept(((land->wide - by) * step_x + x) + NEXT);
        else low[2] = kept(((land->tall - by) * step_z + z) + NEXT);
        uint32_t look[10], room[3];
        const int32_t none[2] = {0, 0}, all[2] = {-1, -1};
        tell(0x488290, (uint32_t *)look, 1u, (uint32_t *)room, (const int32_t *)none, (const int32_t *)all);
        look[0] = 0xf7c198;
        tell(0x48c5d0, the_second(), (float *)low, (float *)high, (uint32_t *)look);
        tell(0x4882d0, (uint32_t *)look);
    }
    if (FIRST) {
        tell(0x83fe80, singleton(0x841750), dx, dz);
        tell(0x4cc830, *(void **)0x12f4e4c, dx, dz);
        tell(0xa9f570, *(void **)0x13cdfe4, dx, dz);
        tell(0x42d400, *(void **)0x1103be0, dx, dz);
        tell(0x846530, singleton(0x846590), dx, dz);
        tell(0x7b5310, the_third(), dx, dz);
    }
    // the new land in the old one's place
    void *&shown = field<void *>(self, 0x7c);
    if (void *const old = shown) {
        tell(0x8f4a40, old);
        ((void(__cdecl *)(void *))0xbce000)(old);
    }
    if (land) ask(land, 0, 1u);
    land = made;
    void *const room = memory(0x50);
    shown = room ? tell<void *>(0x8f7870, room, land) : nullptr;
    ask(made, 0xc, 0u, 0u, (uint32_t)(uint8_t)(made->wide - 1), (uint32_t)(uint8_t)(made->tall - 1), 0x3fu);
    tell(ACROSS ? FIRST ? 0x94bca0 : 0x94be40 : FIRST ? 0x94bfd0 : 0x94c160, the_fourth(), by);
    tell(0x48ad70, the_second(), made);
    tell(0x7b7a80, the_third(), land);
    tell(0xb73e80, *(void **)0x13ceee8, land);
    tell(0xb5de60, *(void **)0x13cead8, land);
    tell(0x724580, the_first(), 0u, 0u, (uint8_t)(made->wide - 1), (uint8_t)(made->tall - 1));
    tell(0x8d3830, self);
    return true;
}

// ---- a grid of lists made larger ----------------------------------------------------------------------------------------------
struct Listed { void **things; uint8_t x, z, has_first; uint16_t room, count; uint32_t more; };
struct Grid { uint8_t wide, tall; Listed **squares; };
// ACROSS: more columns, else more rows; BEFORE: before those there are, which move up
template <bool ACROSS, bool BEFORE> bool __thiscall grid_larger(Grid *self, int32_t by) {
    g_near_twins_k++;
    uint8_t &size = ACROSS ? self->wide : self->tall;
    if (by <= 0 || size + by > 0xfe) return false;
    const int32_t wide = self->wide + (ACROSS ? by : 0), tall = self->tall + (ACROSS ? 0 : by);
    const uint32_t bytes = wide * tall * 4;
    Listed **const squares = (Listed **)of_many(bytes);
    __builtin_memset(squares, 0, bytes);
    const int32_t dx = ACROSS && BEFORE ? by : 0, dz = !ACROSS && BEFORE ? by : 0;
    for (int32_t z = 0; z < self->tall; z++)
        for (int32_t x = 0; x < self->wide; x++) {
            Listed *const old = self->squares[z * self->wide + x];
            if (!old) continue;
            Listed *const made = (Listed *)memory(sizeof(Listed));
            if (made) {
                const uint16_t room = (uint16_t)(old->count + 1);
                made->things = (void **)of_many(room * 4);
                made->x = (uint8_t)(x + dx), made->z = (uint8_t)(z + dz), made->has_first = 0;
                made->room = room, made->count = 0, made->more = 0;
                __builtin_memset(made->things, 0, room * 4);
            }
            squares[(z + dz) * wide + x + dx] = made;
            tell(0x72f480, self, old, made, dx, dz);
        }
    many_gone(self->squares);
    size = (uint8_t)(size + by);
    self->squares = squares;
    return true;
}

// ---- a model's vertices handed over, where they are ---------------------------------------------------------------------------
template <int X, int Y, int Z> ModelVertex *vertices_moved(const Model *const &model, Matrix where, uint32_t colour, ModelVertex *to) {
    for (int32_t i = 0; i < model->vertex_count; i++, to++) {
        const ModelVertex &from = model->vertices[i];
        vertex_moved<X, Y, Z>(from, where, *to);
        Order<X, Y, Z>::turn(from, where, *to);
        to->colour = colour;
        __builtin_memcpy(&to->u, &from.u, 8);
    }
    return to;
}
// put in `to`, or, when someone is to have them, in the game's own room for them and given to it with `to`
template <uint32_t ROOM> void handed_over(void *taker, ModelVertex *to, const Model *model, Matrix where, uint32_t more) {
    ask(taker, 0, (ModelVertex *)ROOM, to, model->vertex_count, 0x24u, where, more);
}
void __thiscall vertices_given_clear(uint8_t *self, ModelVertex *to, Matrix where, float opaque, void *taker, uint32_t more) {
    g_near_twins_k++;
    const Model *const &model = field<const Model *>(self, 0xc);
    const uint32_t colour = opaque_bits(opaque) | 0xffffff;
    if (!taker) vertices_moved<120, 12, 120>(model, where, colour, to);
    else {
        vertices_moved<12, 12, 12>(model, where, colour, (ModelVertex *)0x1409b50);
        handed_over<0x1409b50>(taker, to, model, where, more);
    }
}
void __thiscall vertices_given(uint8_t *self, ModelVertex *to, Matrix where, void *taker, uint32_t more) {
    g_near_twins_k++;
    const Model *const &model = field<const Model *>(self, 0xc);
    if (!taker) vertices_moved<201, 120, 12>(model, where, 0xffffffff, to);
    else {
        vertices_moved<201, 12, 12>(model, where, 0xffffffff, (ModelVertex *)0x1408bb0);
        handed_over<0x1408bb0>(taker, to, model, where, more);
    }
}

// ---- how a texture stage is set, told to the device and partly kept -----------------------------------------------------------
template <class... A> void device_told(void *device, uint32_t slot, A... a) { ((uint32_t(__stdcall *)(void *, A...))field(*(void **)device, slot))(device, a...); }
// a texture found by its name when it is first shown (the flat ones' and the cubes' differ in where they have things)
template <uint32_t FOUND, uint32_t OWNER, uint32_t NAME, uint32_t USED, uint32_t FIND> void *texture_shown(uint8_t *texture) {
    if (!texture) return nullptr;
    void *&found = field<void *>(texture, FOUND);
    if (!found) found = tell<void *>(FIND, field<void *>(field<void *>(texture, OWNER), 0x470), texture + NAME);
    if (!found) return nullptr;
    texture[USED] = 0;
    return field<void *>(found, FOUND);
}
struct Kept { static const uint32_t AT = 0x1a40, STAGES = 0x30, SHINES = 0x20; static const bool SHADES = true; };
struct Fixed { static const uint32_t AT = 0xa70, STAGES = 0x64, SHINES = 0x5e; static const bool SHADES = false; };
template <class KIND> void __thiscall stage_set(uint8_t *self, uint32_t stage, uint32_t what, const uint32_t *value) {
    g_near_twins_k++;
    uint8_t *const &kept_here = field<uint8_t *>(self, KIND::AT);
    void *const &device = field<void *>(self, 0x24c);
    uint32_t &stages = field(kept_here, KIND::STAGES);
    stages = stages > stage + 1 ? stages : stage + 1;
    if (!value) return;
    const auto sampler = [&](uint32_t state) { device_told(device, 0x114, stage, state, *value); };
    const auto state_set = [&](uint32_t state, uint32_t to) { device_told(device, 0x10c, stage, state, to); };
    const auto source = [&](uint32_t state) {   // (4: how it shines)
        state_set(state, *value);
        kept_here[KIND::SHINES] |= *value == 4;
    };
    const uint32_t TRANSFORM = 0x18;
    switch (what) {
    case 0: return sampler(1);
    case 1: return sampler(2);
    case 2: return state_set(4, *value);
    case 3: return source(0x1b);
    case 4: return source(5);
    case 5: return source(6);
    case 6: return device_told(device, 0x104, stage, texture_shown<0x28, 0x30, 8, 0x34, 0xc5c7f0>(*(uint8_t *const *)value));
    case 7:
        for (uint32_t i = 0; i < 4; i++) state_set(7 + i, value[i]);
        return;
    case 8:
    case 9: return state_set(0x16, *value);
    case 10: return state_set(1, *value);
    case 11: return source(0x1a);
    case 12: return source(2);
    case 13: return source(3);
    case 14: return device_told(device, 0x104, stage, texture_shown<0x24, 0x28, 0x14, 0x2c, 0xc5c990>(*(uint8_t *const *)value));
    case 15: return sampler(5);
    case 16: return sampler(9);
    case 17: return sampler(6);
    case 18: return sampler(7);
    case 19: return sampler(8);
    case 20: return state_set(0x1c, *value);
    case 21:
        if (KIND::SHADES) field(kept_here, 0x48 + stage * 4) = *value;
        else if (*value == 0xff) state_set(0xb, 0), state_set(TRANSFORM, 0);
        else state_set(0xb, *value == 0x11 ? 0x20000 : *value == 0x10 ? 0x10000 : *value == 0x12 ? 0x30000 : *value);
        return;
    case 22:
        if (KIND::SHADES) {   // (three rows of a shader's numbers for each stage, and which of them are new)
            const uint32_t first = stage * 3 + 5;
            const float *const m = (const float *)value;
            for (uint32_t row = 0; row < 3; row++) {
                float *const to = &field<float>(kept_here, (first + 6 + row) * 16);
                __builtin_memcpy(to, m + row, 4);
                for (uint32_t i = 1; i < 4; i++) to[i] = kept(m[row + i * 4]);
            }
            uint32_t &from = field(kept_here, 0x58), &end = field(kept_here, 0x5c);
            from = from < first ? from : first;
            end = end > first + 3 ? end : first + 3;
        } else device_told(device, 0xb0, stage + 0x10, value);
        return;
    case 23:
        if (KIND::SHADES) {
            int32_t &how = field<int32_t>(kept_here, 0x38 + stage * 4);
            how = (int32_t)*value;
            if (how == 0 || how == 1) state_set(TRANSFORM, 0);
            else if (how == 2) state_set(TRANSFORM, 0x100);
        } else if (*value == 0) state_set(TRANSFORM, 0);
        else if (*value == 1) state_set(TRANSFORM, 2);
        else if (*value == 2) state_set(TRANSFORM, 0x103);
    }
}

// ---- a half circle drawn line by line, and its hand ----------------------------------------------------------------------------
Exact to_the_power(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}
Exact sine(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
Exact cosine(Exact v) { __asm__("fcos" : "+t"(v)); return v; }
struct Bounds { float left, top, right, bottom; };
// WHOLE: a whole one, about the middle; else the right half, put so that it is in the middle
template <bool WHOLE> void __fastcall dial_drawn(uint8_t *self) {
    g_near_twins_k++;
    const auto of = [self] { return kept_part<0x13ce434>(self + 0xec); };
    if (!of()) return;
    tell(0x6ace50, self);
    void *const lines = singleton(0x402f70);
    const Bounds &b = field<Bounds>(self, 0x7c);
    const float DOWN = 18.0f;
    const auto width = [&] { return (Exact)b.right - b.left; };
    const auto height = [&] { return (Exact)b.bottom - b.top; };
    const auto radius_now = [&] {
        const float across = kept(width()), down = kept(height() - DOWN);
        return down > across ? across : down;
    };
    const auto points = [&](uint32_t count, uint32_t colour) {
        const float box[4] = {0, 0, kept(width()), kept(height())};
        return tell<float *>(0x695e80, lines, (const float *)box, count, &colour);
    };
    const auto middle = [&](float radius) { return WHOLE ? width() * 0.5f : (width() - radius) * 0.5f; };
    float radius = radius_now();
    const float at = kept(middle(radius)), squared = kept((Exact)radius * radius);
    for (int32_t i = 0; (float)i < radius; i++) {
        float *const line = points(2, 0xff99ccff);
        const Exact out = to_the_power((Exact)squared - i * i, 0.5L);
        line[0] = kept(out + at), line[1] = kept((Exact)(float)i + DOWN);
        line[2] = WHOLE ? kept(at - out) : at, line[3] = line[1];
    }
    float *const hand = points(4, 0xff000000);
    radius = radius_now();
    const Exact angle = field<float>(of(), 0x40), x = middle(radius);
    hand[0] = kept(x), hand[1] = kept((Exact)radius + DOWN), hand[2] = kept(x), hand[3] = DOWN;
    hand[4] = kept(sine(angle) * radius + x), hand[5] = kept(cosine(angle) * radius + DOWN), hand[6] = kept(x + 1.0f), hand[7] = 19.0f;
}

// ---- what has things from a table file let go ----------------------------------------------------------------------------------
struct Parts { uint32_t at, size, count; };
struct Scenery {
    static constexpr uint32_t LINK = 0xbe8, PLAYED = 0xcc, LIST = 0x13063d8, TAKEN_OFF = 0x731880, MADE = 0xd0, FILE = 0xc4, READER = 0xc8, NAME = 0xc0;
    static constexpr struct { uint32_t at, calls; } TABLES[] = {{0, 0xf6a8c0}, {4, 0xf6a8bc}, {0x40, 0xf6a8a4}, {0xb0, 0xf6a8dc}, {0xbc, 0xf6a884}};
    static constexpr Parts PARTS[] = {{0xbd4, 0, 1}, {0x6d4, 0x14, 0x40}, {0xe4, 0x14, 0x4c}};
    static constexpr bool PLAYS = true, HAS_MORE = true;
};
struct Guests {
    static constexpr uint32_t LINK = 0x7b8, PLAYED = 0xc0, LIST = 0x13ce3dc, TAKEN_OFF = 0xac3510, MADE = 0, FILE = 0xb8, READER = 0xbc, NAME = 0xb4;
    static constexpr struct { uint32_t at, calls; } TABLES[] = {{0, 0xf934c4}, {4, 0xf934c0}, {0x40, 0xf934a8}, {0xb0, 0xf93488}};
    static constexpr Parts PARTS[] = {{0xc4, 0x14, 0x59}};
    static constexpr bool PLAYS = true, HAS_MORE = false;
};
struct Weather {
    static constexpr uint32_t LINK = 0x10c, PLAYED = 0, LIST = 0x13d05e0, TAKEN_OFF = 0xba5380, MADE = 0, FILE = 0x48, READER = 0x4c, NAME = 0x44;
    static constexpr struct { uint32_t at, calls; } TABLES[] = {{0, 0xf9d120}, {4, 0xf9d11c}, {0x40, 0xf9d0fc}};
    static constexpr Parts PARTS[] = {{0x54, 0x14, 9}};
    static constexpr bool PLAYS = false, HAS_MORE = false;
};
void table_file_gone(uint8_t *self, uint32_t file, uint32_t reader) {
    void *const &table = field<void *>(self, file);
    if (!table) return;
    if (void *const r = field<void *>(self, reader)) ask(r, 4, 1u);
    singleton(0xbdadc0);
    for (int32_t i = 2; i >= 0; i--) {   // (each of its three made nothing)
        alignas(16) uint8_t room[0x40];
        void *const nothing = tell<void *>(0xbd9ad0, (uint8_t *)room);
        tell(0xbd9d20, tell<void *>(0xbdbe60, table, i), nothing);
        tell(0xbd99e0, (uint8_t *)room);
    }
    singleton(0xbd9fa0);
    if (table) ask(table, 0, 1u);
}
template <class KIND> void __fastcall kept_with_file_gone(uint8_t *self) {
    g_near_twins_k++;
    for (const auto &t : KIND::TABLES) field(self, t.at) = t.calls;
    unlink((Node *)(self + KIND::LINK));
    if (KIND::PLAYS && field(self, KIND::PLAYED)) tell(0x981350, self + 0x40);
    if (self[0x2c] & 1) {
        uint32_t *&list = *(uint32_t **)KIND::LIST;
        if (!list) {
            uint32_t *const made = (uint32_t *)memory(12);
            if (made) made[0] = made[1] = made[2] = 0;
            list = made;
        }
        tell(KIND::TAKEN_OFF, list, self);
    }
    if (KIND::HAS_MORE && field(self, KIND::MADE)) tell(0x730800, self);
    table_file_gone(self, KIND::FILE, KIND::READER);
    for (const Parts &p : KIND::PARTS) {
        if (p.count == 1) tell(0x40f730, self + p.at);
        else ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0xddcf39)(self + p.at, p.size, p.count, 0x40f730);
    }
    let_go(field<TextBlock *>(self, KIND::NAME));
    if (KIND::HAS_MORE) tell(0xcd2b50, self + 0xb0);
    if (KIND::PLAYS) tell(0x981fd0, self + 0x40);
    tell(0x800940, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8d6fc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x20, 0x7a, 0xe6, 0x00, 0x64};
REWRITE("NearTwinsK::LandCut8D6FC0", 0x8d6fc0, first_0x8d6fc0, (&land_cut<true, true>), &g_near_twins_k);
static const uint8_t first_0x8d7ac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf0, 0x7a, 0xe6, 0x00, 0x64};
REWRITE("NearTwinsK::LandCut8D7AC0", 0x8d7ac0, first_0x8d7ac0, (&land_cut<false, true>), &g_near_twins_k);
static const uint8_t first_0x8d7580[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x85, 0x7a, 0xe6, 0x00, 0x64};
REWRITE("NearTwinsK::LandCut8D7580", 0x8d7580, first_0x8d7580, (&land_cut<true, false>), &g_near_twins_k);
static const uint8_t first_0x8d8080[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x55, 0x7b, 0xe6, 0x00, 0x64};
REWRITE("NearTwinsK::LandCut8D8080", 0x8d8080, first_0x8d8080, (&land_cut<false, false>), &g_near_twins_k);
static const uint8_t first_0x730210[] = {0x6a, 0xff, 0x68, 0x2b, 0xc9, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::GridLarger730210", 0x730210, first_0x730210, (&grid_larger<false, true>), &g_near_twins_k);
static const uint8_t first_0x72fe30[] = {0x6a, 0xff, 0x68, 0xeb, 0xc8, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::GridLarger72FE30", 0x72fe30, first_0x72fe30, (&grid_larger<true, true>), &g_near_twins_k);
static const uint8_t first_0x730020[] = {0x6a, 0xff, 0x68, 0x0b, 0xc9, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::GridLarger730020", 0x730020, first_0x730020, (&grid_larger<true, false>), &g_near_twins_k);
static const uint8_t first_0x730400[] = {0x6a, 0xff, 0x68, 0x4b, 0xc9, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::GridLarger730400", 0x730400, first_0x730400, (&grid_larger<false, false>), &g_near_twins_k);
static const uint8_t first_0xce9b30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0xd9, 0x45, 0x10, 0x53, 0xd8};
REWRITE("NearTwinsK::VerticesGivenClear", 0xce9b30, first_0xce9b30, (&vertices_given_clear), &g_near_twins_k);
static const uint8_t first_0xce9830[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x8b, 0x5d, 0x10, 0x56};
REWRITE("NearTwinsK::VerticesGiven", 0xce9830, first_0xce9830, (&vertices_given), &g_near_twins_k);
static const uint8_t first_0xc75310[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87};
REWRITE("NearTwinsK::StageSetC75310", 0xc75310, first_0xc75310, (&stage_set<Kept>), &g_near_twins_k);
static const uint8_t first_0xc6fdb0[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x70};
REWRITE("NearTwinsK::StageSetC6FDB0", 0xc6fdb0, first_0xc6fdb0, (&stage_set<Fixed>), &g_near_twins_k);
static const uint8_t first_0xace200[] = {0x83, 0xec, 0x30, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("NearTwinsK::DialDrawnACE200", 0xace200, first_0xace200, (&dial_drawn<false>), &g_near_twins_k);
static const uint8_t first_0xaeaf80[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("NearTwinsK::DialDrawnAEAF80", 0xaeaf80, first_0xaeaf80, (&dial_drawn<true>), &g_near_twins_k);
static const uint8_t first_0x732310[] = {0x6a, 0xff, 0x68, 0x7c, 0xcd, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::KeptWithFileGone732310", 0x732310, first_0x732310, (&kept_with_file_gone<Scenery>), &g_near_twins_k);
static const uint8_t first_0xac3f80[] = {0x6a, 0xff, 0x68, 0xbd, 0x8a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::KeptWithFileGoneAC3F80", 0xac3f80, first_0xac3f80, (&kept_with_file_gone<Guests>), &g_near_twins_k);
static const uint8_t first_0xba5f90[] = {0x6a, 0xff, 0x68, 0x91, 0xb0, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsK::KeptWithFileGoneBA5F90", 0xba5f90, first_0xba5f90, (&kept_with_file_gone<Weather>), &g_near_twins_k);
