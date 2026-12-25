// What a mesh needs of the card before it is drawn, and a bone's turn between two of its keys.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zt;

struct Point {
    float x, y, z;
};
struct Point4 {
    float x, y, z, w;
    const float &operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return (&x)[i]; }
};
struct Matrix {
    Point4 rows[4];
};

// the sum of four products, a row by a column, added in the order the digits give
Exact product(const char *order, const Point4 &row, const float *column, int step = 4) {
    const auto part = [&](char k) { return (Exact)row[k - '0'] * column[(k - '0') * step]; };
    return ((part(order[0]) + part(order[1])) + part(order[2])) + part(order[3]);
}

// ---- turns ------------------------------------------------------------------------------------------------------------------------------------
// From one turn to another, by a share. The game mixes them in a straight line, the share bent so that it goes round nearly evenly; the long way
// round it leaves to 0xc2f650.
Point4 mixed(const char *order, const char *length_order, const Point4 &from, const Point4 &to, float share) {
    const Exact close = product(order, from, &to.x, 1);
    Point4 its;
    if (close < 0) {
        ((void(__fastcall *)(Point4 *, const Point4 *, const Point4 *, float))0xc2f650)(&its, &from, &to, share);
        return its;
    }
    const Exact apart = 1.0f - close * *(const float *)0xf29640, bend = apart * apart * *(const float *)0xf3684c;
    const Exact by = ((((bend + bend) * share + (-bend - (bend + bend))) * share) + (bend + 1.0f)) * share;
    const Exact y = ((Exact)to.y - from.y) * by + from.y, w = (Exact)kept(kept((Exact)to.w - from.w) * by) + from.w;
    const float x = kept((Exact)kept(((Exact)to.x - from.x) * by) + from.x), z = kept((Exact)kept(kept((Exact)to.z - from.z) * by) + from.z);
    const auto square = [&](char k) { return k == '0' ? (Exact)x * x : k == '1' ? y * y : k == '2' ? (Exact)z * z : w * w; };
    const Exact length = root(((square(length_order[0]) + square(length_order[1])) + square(length_order[2])) + square(length_order[3]));
    if (!(length > *(const float *)0xf26e2c)) return {0, 0, 0, 1};
    const Exact each = 1.0f / length;
    return {kept(x * each), kept(y * each), kept(z * each), kept(w * each)};
}

struct Turns {
    uint32_t unknown[7];
    int32_t bones;
    uint32_t unknown_20[3];
    const Point4 *all;
    uint32_t unknown_30[3];
    const struct {
        uint16_t count, first;
    } *of_bone;         // or null: every bone has one for each frame
    uint32_t unknown_40[3];
    const uint16_t *times;
};
static_assert(__builtin_offsetof(Turns, all) == 0x2c && __builtin_offsetof(Turns, of_bone) == 0x3c && __builtin_offsetof(Turns, times) == 0x4c);
struct Player {
    uint32_t unknown[4];
    const Turns *turns;
    uint32_t unknown_14[8];
    float share;
    uint16_t unknown_38, frame;
};
static_assert(__builtin_offsetof(Player, share) == 0x34 && __builtin_offsetof(Player, frame) == 0x3a);

// 0xbb88a0: how a bone is turned now, or, `is_mixed`, a share of the way there from how it is
void __thiscall bone_turned(Player *player, Point4 *turn, int32_t bone, float share, uint8_t is_mixed) {
    g_repeats_zt++;
    const Turns &turns = *player->turns;
    const Point4 *from, *to;
    float between = player->share;
    const bool is_timed = turns.of_bone != nullptr;
    if (is_timed) {
        const auto &its = turns.of_bone[bone];
        int32_t key;
        tell(0xbb69e0, player, turns.times + its.first, (uint32_t)its.count, &key, &between);
        from = &turns.all[its.first + key], to = from + 1;
    } else from = &turns.all[player->frame * turns.bones + bone], to = from + turns.bones;
    const Point4 now = between == 0 ? *from : mixed(is_timed ? "2130" : "0312", is_timed && !is_mixed ? "0321" : "3210", *from, *to, between);
    *turn = is_mixed ? mixed(is_timed ? "1320" : "0132", "3210", *turn, now, share) : now;
}

// ---- before a mesh is drawn ----------------------------------------------------------------------------------------------------------------------
struct Light {
    uint32_t kind, unknown;     // 1: at a place, or else from a side
    Point4 colours[3];
    uint32_t unknown_38[2];
    Point4 place, way;
    float range, unknown_64, fades[3], unknown_74[3];
    uint8_t is_on, unknown_81[15];
};
static_assert(sizeof(Light) == 0x90 && __builtin_offsetof(Light, fades) == 0x68);
struct Lights {
    uint32_t count, unknown[3];
    Light all[1];
};
struct LightNumbers {
    Point4 colours[3], fades, place, way;
};
struct Views {
    uint32_t bones, unknown[3];
    Matrix model, view, whole, bone[1];
};
static_assert(__builtin_offsetof(Views, bone) == 0xd0);
struct Link {
    Link *next, *before;
};
// something to be drawn later, kept in a list
struct Later {
    Link link;
    Later *self;
    void *mesh, *parts[4];
};

// 0xc8e800: a mesh to be drawn: what of the look, the views and the lights has changed is put among the numbers for the shaders and told to the card;
// or, when what can be seen through is drawn later, all that is needed then is copied and put in the list for its layer.
void __thiscall mesh_readied(uint8_t *device, uint8_t *mesh) {
    g_repeats_zt++;
    enum : uint32_t { PLACE_CHANGED = 1, VIEW_CHANGED = 2, WHOLE_CHANGED = 4, BONES_CHANGED = 8, FOG_COLOUR_CHANGED = 0x10000 };
    if (!field<uint8_t>(device, 0x4c1) || !*(const uint32_t *)0x10f2f04 || !field(device, 0x4ec) || !field(mesh, 0x48)) return;
    if (!field(mesh, 0x40)) tell(0xbe9040, mesh);
    Views *const views = &field<Views>(device, 0x6d0);
    Lights *const lights = &field<Lights>(device, 0x17a0);
    const uint32_t bones = field<uint8_t>(field<void *>(mesh, 0x40), 0x10) == 0xff ? 0 : field(device, 0x20d0);
    if (views->bones != bones) views->bones = bones, field(device, 0x674) |= BONES_CHANGED;

    void **const copies = &field<void *>(device, 0x19f0);     // of the look, the views, the lights
    uint32_t *const changed = &field(device, 0x670), *const to_do = &field(device, 0x67c);
    for (int i = 0; i < 3; i++)
        if (changed[i]) to_do[i] |= changed[i], copies[i] = nullptr;
    const auto room = [&](uint32_t size, uint32_t step) { return tell<uint8_t *>(0xbdd860, device + 0x4a4, size, step); };
    const auto put_first = [](Link *list, Link *it) {
        it->next = list->next;
        list->next->before = it;
        it->before = list;
        list->next = it;
    };
    uint8_t *shared = nullptr;
    if (uint8_t *const shadows = field<uint8_t *>(device, 0x510)) {
        if (!copies[1]) {
            const uint32_t size = views->bones * sizeof(Matrix) + sizeof(Views) - sizeof(Matrix);
            copies[1] = room(size, 0x10);
            __builtin_memcpy(copies[1], views, size);
        }
        void *const declared = field<void *>(device, 0x4ec);
        tell(0xbdcf60, **field<void ***>(declared, 0xc), device, declared);
        shared = tell<uint8_t *>(0xc71aa0, mesh);
        Later *const it = (Later *)room(0x18, 4);
        it->self = it, it->mesh = shared, it->parts[0] = copies[1], it->parts[1] = field<void *>(field<void *>(device, 0x1a40), 0x34);
        put_first(field<Link *>(shadows, 0xa0), &it->link);
    }

    int32_t layer = field<int32_t>(device, 0x4f0) + field<int32_t>(device, 0x4f4);
    if (field<float>(device, 0x68c) < 1.0f) layer++;
    if (*(const uint32_t *)0x10f2f0c && layer > *(const int32_t *)0x13d3160) {
        if (!copies[0]) copies[0] = room(0x48, 4), tell(0xc760f0, copies[0], device + 0x688);
        if (!copies[1]) copies[1] = room(views->bones * sizeof(Matrix) + sizeof(Views) - sizeof(Matrix), 0x10), tell(0xc77570, copies[1], views);
        if (!copies[2]) copies[2] = room(lights->count * sizeof(Light) + 0x10, 0x10), tell(0xc775a0, copies[2], lights);
        Later *const it = (Later *)room(sizeof(Later), 4);
        it->self = it;
        if (shared) it->mesh = shared, field<uint16_t>(shared, 4)++;
        else it->mesh = tell<void *>(0xc71aa0, mesh);
        it->parts[0] = copies[0], it->parts[1] = copies[2], it->parts[2] = copies[1], it->parts[3] = field<void *>(device, 0x4ec);
        const auto layers = [&]() -> uint32_t ** { return field<uint32_t **>(device, 0x1a60); };
        int32_t made = field<int32_t>(device, 0x1a64);
        if (made <= layer) {
            tell(0xc774e0, device + 0x1a60, layer + 1);
            for (; (uint32_t)made < field(device, 0x1a64); made++) {
                uint32_t *const its = ((uint32_t * (__cdecl *)(uint32_t))0xbcdfc0)(0x18);
                if (its) its[2] = 0, its[5] = 0, its[1] = 0, its[0] = (uint32_t)&its[3], its[4] = (uint32_t)its, its[3] = 0;
                layers()[made] = its;
            }
        }
        put_first((Link *)layers()[layer][4], &it->link);
        changed[0] = changed[1] = changed[2] = 0;
        return;
    }

    Point4 *const numbers = &field<Point4>(device, 0x1a70);
    const auto is_told = [&](uint32_t from, uint32_t to) {
        uint32_t &first = field(device, 0x2080), &end = field(device, 0x2084);
        if (from < first) first = from;
        if (to > end) end = to;
    };
    uint8_t &are_lights_told = field<uint8_t>(device, 0x2088);
    if (const uint32_t look = to_do[0]) {
        if (look & 0x10) are_lights_told = 1;
        if (look & 3) {
            const uint32_t colour = field(device, 0x688);
            const auto part = [&](int shift) { return kept((Exact)(int32_t)(colour >> shift & 0xff) * *(const float *)0xf270f0); };
            numbers[2] = {part(16), part(8), part(0), field<float>(device, 0x68c)};
            is_told(2, 3);
            if (look & 2) field<uint8_t>(device, 0x4e8) = 1;
        }
        static const struct {
            uint16_t wanted, now, state;
        } STATES[] = {{0x690, 0x414, 0x08}, {0x694, 0x410, 0x9a}, {0x6a4, 0x428, 0x34}, {0x6a8, 0x42c, 0x35}, {0x6ac, 0x430, 0x36},
                      {0x6b0, 0x434, 0x37}, {0x6b4, 0x438, 0x38}, {0x6b8, 0x43c, 0x39}, {0x6bc, 0x440, 0x3a}, {0x6c0, 0x444, 0x3b}};
        for (const auto &state : STATES) {
            const uint32_t wanted = field(device, state.wanted);
            if (wanted == field(device, state.now)) continue;
            void *const card = field<void *>(device, 0x24c);
            (*(void(__stdcall ***)(void *, uint32_t, uint32_t))card)[0xe4 / 4](card, state.state, wanted);
            field(device, state.now) = wanted;
        }
        if (look & FOG_COLOUR_CHANGED) field(device, 0x1aac) = field(device, 0x6c8), is_told(3, 3);
    }

    if (const uint32_t view = to_do[1]) {
        if (view & (PLACE_CHANGED | VIEW_CHANGED | BONES_CHANGED)) {
            static const char *const SEEN[2][4][4] = {{{"0213", "0132", "2103", "0321"}, {"2301", "2130", "1302", "3210"}, {"2013", "3210", "1032", "3210"}, {"2013", "3210", "1032", "3210"}},
                                                      {{"2130", "3102", "3102", "0231"}, {"2301", "0132", "0321", "3210"}, {"2301", "1032", "3201", "3210"}, {"2301", "1032", "2301", "3210"}}};
            Point4 *const to = &numbers[0x33];
            Matrix seen;
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++) seen.rows[r][c] = kept(product(SEEN[views->bones != 0][r][c], views->model.rows[r], &views->view.rows[0][c]));
            if (!views->bones) {
                for (int r = 0; r < 4; r++)
                    for (int c = 0; c < 4; c++) to[c][r] = seen.rows[r][c];
                is_told(0x33, 0x36);
            } else {
                for (uint32_t i = 0; i < views->bones; i++) {   // (three rows for each; what is over goes under the next)
                    for (int r = 0; r < 4; r++)
                        for (int c = 0; c < 4; c++) to[i * 3 + c][r] = kept(product(c == 0 ? r == 0 ? "0231" : "0321" : r == 0 ? "2310" : "3210", views->bone[i].rows[r], &seen.rows[0][c]));
                }
                is_told(0x33, (views->bones + 0x11) * 3);
            }
        }
        if (view & WHOLE_CHANGED) {
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++) numbers[0x2f + c][r] = views->whole.rows[r][c];
            is_told(0x2f, 0x33);
        }
        if (view & 0x10) are_lights_told = 1;
    }

    const uint32_t lit = to_do[2], view = to_do[1];
    if (lit) are_lights_told = 1;
    if (lit || view & VIEW_CHANGED) {
        for (uint32_t i = 0; i < lights->count; i++) {
            const Light &light = lights->all[i];
            LightNumbers &its = ((LightNumbers *)&numbers[6])[i];
            uint32_t &kind = field(device, 0x20d8 + i * 4);
            if (!light.is_on) {
                kind = 0;
                continue;
            }
            const bool is_changed = lit & 1u << (i & 31);
            if (!is_changed && !(view & VIEW_CHANGED)) continue;
            if (is_changed) {
                static const uint8_t ARE_ANY[3] = {4, 8, 0};    // where it is said whether there is any of each colour
                for (int k = 0; k < 3; k++) {
                    const Point4 &colour = light.colours[k];
                    its.colours[k] = {colour.x, colour.y, colour.z, 0};
                    field<uint8_t>(device, 0x20e8 + ARE_ANY[k] + i) = !(colour.x == 0 && colour.y == 0 && colour.z == 0);
                }
                kind = light.kind;
                if (light.kind == 1) its.fades = {light.fades[0], light.fades[1], light.fades[2], kept((Exact)light.range * light.range)};
            }
            const auto seen = [&](const Point4 &at, float w, int c, const char *order) { return kept(product(order, Point4{at.x, at.y, at.z, w}, &views->view.rows[0][c])); };
            for (int c = 0; c < 4; c++) {
                if (light.kind == 1) its.place[c] = seen(light.place, 1, c, is_changed && c ? "0213" : "2103");
                its.way[c] = seen(light.way, 0, c, c ? "2103" : "2130");
            }
            is_told((is_changed ? 6 : 10) + i * 6, 12 + i * 6);
        }
        field(device, 0x20d4) = lights->count;
    }
    to_do[0] = to_do[1] = to_do[2] = 0;
    tell(0xc8ba70, device, mesh, device + 0x688, views, lights);
    changed[0] = changed[1] = changed[2] = 0;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbb88a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8b, 0x79};
REWRITE("RepeatsZT::BoneTurned", 0xbb88a0, first_0xbb88a0, (&bone_turned), &g_repeats_zt);
static const uint8_t first_0xc8e800[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZT::MeshReadied", 0xc8e800, first_0xc8e800, (&mesh_readied), &g_repeats_zt);
