// A ride chosen by its worth, the nearest ride of several, waters parted into those that touch, the land's pictures laid out again, displays by height, a model moved,
// land made level (tested by tools/equiv/tests/repeats_zzzzzzzk.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzk;

// ---- 0x76f0d0, 0x76fb20 ------------------------------------------------------------------------------------------------------------------------------------------------------
enum Guest : uint32_t { THINKS = 0, IS_TOLD = 8, STANDS_AT = 0xc, LIKES = 0x2c, MINDS = 0x3c, TIRES_AT = 0x58, IS_KIND = 0x6c };
enum Ride : uint32_t { RIDES = 0x12f4e4c, TROUBLE = 0xe4, IS_BROKEN = 1 << 2, IS_FULL = 1 << 4, IS_FAR_SEEN = 0x38, DOORS = 0x64, DOOR = 0x68, TAKES = 0x70, IS_THERE = 0xbc, LOOKS = 0xc0 };
enum Thought : uint32_t { CHOSEN = 0, TOO_UGLY = 0x16 };
uint8_t *ride_after(void *rides, void *ride) { return tell<uint8_t *>(0x4cce80, rides, ride); }
void thinks_of(void *guest, uint32_t what, void *ride) {
    struct Thinks { uint32_t what; void *ride; } of_it = {what, ride};
    call_in_place(in(*(void **)guest, THINKS), guest, 4 + 0x14, [](uint8_t *area, void *context) {
        const Thinks &its = *(const Thinks *)context;
        in_place::reference_to((uint32_t *)(area + 4), its.ride);
        *(uint32_t *)area = its.what;
    }, &of_it);
}
struct Standing { Place at; float most; uint8_t column, row; };
Standing standing(void *guest) {
    Standing its;
    its.most = 3.40282347e+38f;
    ask(guest, STANDS_AT, &its.at);
    tell(0x8bcc90, grid_there(), its.at.x, its.at.z, &its.column, &its.row);
    return its;
}
bool __thiscall ride_by_worth(void *self, void *guest, uint8_t **chosen, int32_t *door) {   // one by chance, the better ones more often; with the way in to it
    g_repeats_zzzzzzzk++;
    enum : uint32_t { KEEPER = 0x13cde74, NOW = 0x48, COLUMN = 0x88, ROW = 0x89, LOOKS_BY = 0x10ef890, NEAR_BY = 0x10ef894, LOOKS_GOOD = 0xc };
    enum Counted : uint32_t { IS_NEAR = 3, IS_GOOD = 6, ALL_OF_IT = 9 };
    enum : int32_t { FAR_OFF = 400, ANYWHERE = 65536 };
    const float TURNS = 2500;
    const auto counted = [](void *ride, Counted what, float much) { tell(0x4bfc00, ride, (uint32_t)what, much); };
    const bool is_told = ask<uint8_t>(guest, IS_TOLD) != 0;
    const int32_t most = is_told ? ANYWHERE : FAR_OFF;
    const Standing from = standing(guest);
    void *const rides = at<void *>(RIDES);
    *chosen = nullptr;
    float all = 0;
    for (uint8_t *ride = ride_after(rides, nullptr); ride; ride = ride_after(rides, ride)) {
        if (!ask<uint8_t>(ride, IS_THERE)) continue;
        if (part_in(ride, KEEPER)) {
            const float tires = kept(ask<Exact>(guest, TIRES_AT));
            if ((Exact)in<float>(times(), NOW) - tires < 300) continue;
        }
        if (ask<int32_t>(ride, DOORS) < 1 || in(ride, TROUBLE) & IS_BROKEN || in(ride, TROUBLE) & IS_FULL) continue;
        int32_t reach = most;
        if (ask<uint8_t>(ride, IS_FAR_SEEN) && reach > FAR_OFF) reach = FAR_OFF;
        const float liked = kept(tell<Exact>(0x76e3a0, self, guest, ride, 1u));
        if (liked == 0) continue;
        for (int32_t i = ask<int32_t>(ride, DOORS) - 1; i >= 0; i--) {
            uint8_t *const way_in = ask<uint8_t *>(ride, DOOR, i);
            if (!way_in) continue;
            const int32_t across = way_in[COLUMN] - from.column, along = way_in[ROW] - from.row, far_off = along * along + across * across;
            if (far_off > reach || !ask<uint8_t>(ride, TAKES, i, ask(guest, IS_KIND))) continue;
            float looks = 0;
            if (void *const shown = ask<void *>(ride, LOOKS)) {
                looks = kept(ask<Exact>(shown, LOOKS_GOOD, i));
                counted(ride, IS_GOOD, looks);
                looks = kept((Exact)at<float>(LOOKS_BY) * looks);
            }
            // from 1 down to -1, steepest at either end
            const Exact off = far_off;
            const float closeness = kept(off <= TURNS ? off * off * 1.59999999e-07f - off * 0.00079999998f + 1.0f : (0.00079999998f - off * 1.59999999e-07f) * off - 1.0f);
            counted(ride, IS_NEAR, closeness);
            float worth = kept((Exact)at<float>(NEAR_BY) * closeness + looks + liked);
            if (ask<uint8_t>(ride, IS_FAR_SEEN)) worth = kept(worth - luck());
            counted(ride, ALL_OF_IT, worth);
            if (worth > 0) {
                all = kept((Exact)worth + all);
                if (luck() * all < worth) *chosen = ride, reach = far_off, *door = i;
            } else if (looks < -0.200000003f && liked > 0.200000003f && ask<uint8_t>(guest, MINDS, ride)) {
                struct Thinks { void *ride; } of_it = {ride};
                call_in_place(in(*(void **)guest, THINKS), guest, 4 + 0x14, [](uint8_t *area, void *context) {
                    tell(0x40f6e0, area + 4, ((const Thinks *)context)->ride);
                    *(uint32_t *)area = TOO_UGLY;
                }, &of_it);
            }
        }
    }
    if (*chosen && is_told) thinks_of(guest, CHOSEN, *chosen);
    return *chosen != nullptr;
}
bool __thiscall ride_by_way(void *self, void *guest, void *left_out, uint8_t **chosen, int32_t *door) {   // one of the five best by how near they are and liked, by chance
    g_repeats_zzzzzzzk++;
    enum : uint32_t { LIKED = 0x12f5494 };
    enum : int32_t { MOST = 5 };
    *door = -1;
    const bool is_told = ask<uint8_t>(guest, IS_TOLD) != 0;
    const float reach = kept((is_told ? 65536.0f : 400.0f) * (Exact)16.0f);
    const Standing from = standing(guest);
    struct Found { uint8_t *ride; int32_t door; float worth; } best[MOST] = {{nullptr, -1, 0}, {nullptr, -1, 0}, {nullptr, -1, 0}, {nullptr, -1, 0}, {nullptr, -1, 0}};
    int32_t many = 0;
    void *const rides = at<void *>(RIDES);
    for (uint8_t *ride = ride_after(rides, nullptr); ride; ride = ride_after(rides, ride)) {
        if (ask<uint8_t>(left_out, 0, ride)) continue;
        int32_t nearest = -1;
        float away = reach;
        bool is_open = true;   // (by each way in)
        for (int32_t i = 0; i < ask<int32_t>(ride, DOORS) && is_open; i++) {
            if (!tell<uint8_t>(0x76f8f0, self, guest, ride, i, 1u, 0u)) {
                is_open = false;
                continue;
            }
            void *const way_in = ask<void *>(ride, DOOR, i);
            if (!way_in) continue;
            Place room;
            const Place &its = *tell<const Place *>(0x726930, way_in, &room);
            const Exact x = (Exact)its.x - from.at.x, z = (Exact)its.z - from.at.z, its_away = z * z + x * x;
            if (its_away < away) away = kept(its_away), nearest = i;
        }
        if (!is_open || nearest < 0) continue;
        void *const part = part_in(ride, LIKED);
        const Exact liked = part ? ask<Exact>(guest, LIKES, part) : 1.0L;
        const Exact worth = liked / ((Exact)away + 1.0f);
        if (many < MOST) {
            best[many++] = {ride, nearest, kept(worth)};
            continue;
        }
        int32_t least = 0;
        for (int32_t i = 1; i < MOST; i++)
            if (best[i].worth <= best[least].worth) least = i;
        if (worth > best[least].worth) best[least] = {ride, nearest, kept(worth)};
    }
    Exact all = 0;
    for (int32_t i = 0; i < many; i++) all += best[i].worth;
    *chosen = nullptr;
    if (all > 0) {
        Exact left = luck() * kept(all);
        int32_t after = 0;
        for (; after < many && left >= 0; after++) left -= best[after].worth;
        const Found &its = best[after - 1];
        *chosen = its.ride, *door = its.door;
        if (*chosen && is_told) thinks_of(guest, CHOSEN, *chosen);
    }
    return *chosen != nullptr;
}

// ---- 0x900da0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Edges { float left, front, right, back; };
struct WaterSquare {
    int32_t x, z;
    uint8_t sides, unknown09[3];
    struct Look { int32_t size; uint32_t unknown04[6]; float deep; uint32_t unknown20[2]; float share; } *look;
    uint32_t unknown10[8];
    int32_t water;   // (which of them it is in; -1: not known yet)
    enum Sides : uint8_t { LEFT = 1, RIGHT = 2, BACK = 4, FRONT = 8 };   // where it goes on
};
static_assert(offsetof(WaterSquare, water) == 0x30 && offsetof(WaterSquare::Look, deep) == 0x1c && offsetof(WaterSquare::Look, share) == 0x28);
struct Water { int32_t squares; float size; uint32_t unknown08[2]; Edges *parts; int32_t many; Edges all; };
static_assert(sizeof(Water) == 0x28);
struct Waters { uint32_t unknown00[3]; float size; WaterSquare **squares; uint32_t unknown14; int32_t many_squares; uint32_t unknown1c; Water *all; int32_t many, room; };
static_assert(offsetof(Waters, squares) == 0x10 && offsetof(Waters, all) == 0x20);
void __fastcall waters_parted(Waters *self) {   // squares that touch are of one water; each then has its parts, a row's squares side by side in one
    g_repeats_zzzzzzzk++;
    enum : uint32_t { LISTS_MADE = 0x133a04c, LIST = 0x133a044, LIST_ROOM = 0x133a048, LIST_ENDS = 0xf21a30, PARTS = 0x133a03c, PARTS_ROOM = 0x133a040, PARTS_END = 0xf21a10, MADE = 0x8fd0c0, ENDED = 0x8fd0d0 };
    const auto list_known = [](uint32_t which, uint32_t list, uint32_t ends) {   // (ended with the game)
        if (at(LISTS_MADE) & which) return;
        at(LISTS_MADE) |= which;
        at(list) = at(list + 4) = 0;
        ((void(__cdecl *)(uint32_t))0xddc870)(ends);
    };
    list_known(1, LIST, LIST_ENDS);
    if (at<int32_t>(LIST_ROOM) < self->many_squares) {
        const int32_t twice = self->many_squares * 2, room = twice < 0x80 ? 0x80 : twice;
        if (at(LIST)) freed(at<void *>(LIST)), at(LIST) = 0;
        at<void *>(LIST) = room_for_many(room * 4);
        at<int32_t>(LIST_ROOM) = room;
    }
    for (int32_t i = 0; i < self->many_squares; i++) self->squares[i]->water = -1;
    const auto at_place = [self](int32_t x, int32_t z) -> WaterSquare * {   // (they are in order, by row)
        for (int32_t from = 0, to = self->many_squares - 1; from <= to;) {
            const int32_t middle = (to - from) / 2 + from;
            WaterSquare *const its = self->squares[middle];
            if (its->z == z && its->x == x) return its;
            if (z > its->z || (z == its->z && x > its->x)) from = middle + 1;
            else to = middle - 1;
        }
        return nullptr;
    };
    int32_t many = 0;
    for (int32_t i = 0; i < self->many_squares; i++) {
        if (self->squares[i]->water != -1) continue;
        WaterSquare **const list = at<WaterSquare **>(LIST);
        int32_t listed = 0;
        const auto add = [&](WaterSquare *its) {
            if (!its || its->water != -1) return;
            list[listed++] = its;
            its->water = many;
        };
        add(self->squares[i]);
        for (int32_t k = 0; k < listed; k++) {
            const WaterSquare &its = *list[k];
            if (its.sides & WaterSquare::LEFT) add(at_place(its.x - 1, its.z));
            if (its.sides & WaterSquare::RIGHT) add(at_place(its.x + 1, its.z));
            if (its.sides & WaterSquare::BACK) add(at_place(its.x, its.z + 1));
            if (its.sides & WaterSquare::FRONT) add(at_place(its.x, its.z - 1));
        }
        many++;
    }
    if (many >= self->room) {
        const int32_t room = many * 2 < 0x40 ? 0x40 : many * 2;
        if (self->all) {
            int32_t *const counted = (int32_t *)self->all - 1;
            ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0xddcf39)(self->all, sizeof(Water), *counted, ENDED);
            freed(counted);
        }
        int32_t *const counted = (int32_t *)room_for_many(room * sizeof(Water) + 4);
        Water *made = nullptr;
        if (counted) {
            *counted = room;
            made = (Water *)(counted + 1);
            ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t, uint32_t))0xddcf99)(made, sizeof(Water), room, MADE, ENDED);
        }
        self->all = made;
        self->room = room;
    }
    self->many = many;
    const float FAR_OFF = 1e9f;
    for (int32_t i = 0; i < self->many; i++) {
        self->all[i].squares = 0, self->all[i].size = 0;
        destroyed(self->all[i].parts);
        Water &its = self->all[i];
        its.parts = nullptr, its.many = 0;
        its.all = {FAR_OFF, FAR_OFF, -FAR_OFF, -FAR_OFF};
    }
    self->size = 0;
    for (int32_t i = 0; i < self->many_squares; i++) {
        const WaterSquare &square = *self->squares[i];
        Water &its = self->all[square.water];
        its.squares++;
        const Exact size = (Exact)(square.look->size * square.look->size) * square.look->share * square.look->deep;
        its.size = kept(size + its.size);
        self->size = kept(size + self->size);
    }
    const uint8_t *const grid = grid_there();
    const float step_x = *(const float *)(grid + WIDE), step_z = *(const float *)(grid + DEEP), left = *(const float *)(grid + LEFT), front = *(const float *)(grid + FRONT);
    list_known(2, PARTS, PARTS_END);
    struct Part { Edges edges; int32_t water; };
    int32_t many_parts = 0;
    struct { int32_t x, z, last_x, water; } now = {0, -1, 0, -1};   // (the squares side by side so far)
    const auto part_done = [&] {
        if (now.water == -1) return;
        if (many_parts >= at<int32_t>(PARTS_ROOM)) tell(0x8ffb90, &at(PARTS), many_parts > 0 ? many_parts * 2 : 0x80);
        at<Part *>(PARTS)[many_parts++] = {{kept((Exact)now.x * step_x + left), kept((Exact)now.z * step_z + front), kept((Exact)(now.last_x + 1) * step_x + left), kept((Exact)(now.z + 1) * step_z + front)}, now.water};
        self->all[now.water].many++;
    };
    for (int32_t i = 0; i < self->many_squares; i++) {
        const WaterSquare &square = *self->squares[i];
        if (square.z != now.z || square.x != now.last_x + 1) {
            part_done();
            now.x = square.x, now.z = square.z, now.water = self->squares[i]->water;
        }
        now.last_x = square.x;
    }
    part_done();
    for (int32_t i = 0; i < self->many; i++)
        if (self->all[i].many > 0) {
            void *const room = room_for_many(self->all[i].many * sizeof(Edges));
            self->all[i].parts = (Edges *)room;
            self->all[i].many = 0;
        }
    for (int32_t i = 0; i < many_parts; i++) {
        const Part &part = at<const Part *>(PARTS)[i];
        Water &its = self->all[part.water];
        tell(0xbe7450, its.parts + its.many++, &part.edges);
        if (part.edges.left < its.all.left) its.all.left = part.edges.left;
        if (part.edges.right > its.all.right) its.all.right = part.edges.right;
        if (part.edges.front < its.all.front) its.all.front = part.edges.front;
        if (part.edges.back > its.all.back) its.all.back = part.edges.back;
    }
}

// ---- 0x8bf330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Mesh {   // what is drawn: its corners and the order of them, each held by so many
    uint32_t *calls;
    uint16_t holders;
    enum : uint32_t { ENDS = 0, GONE = 4, OPENS = 8, CLOSES = 0xc, ITS_CORNERS = 0x10, ITS_ORDER = 0x14 };
    void *opened(int32_t many) { return ask<void *>(this, OPENS, 0u, many, 0u); }
    void closed() { ask(this, CLOSES); }
    void given_back() {
        if (!--holders) ask(this, ENDS, 1u);
    }
    void let_go() {
        if (!--holders) ask(this, GONE);
    }
};
struct Chunk { uint8_t x, z, to_x, to_z; uint32_t unknown04[3]; Mesh **meshes; uint32_t unknown14[6]; const uint32_t *kinds; uint32_t unknown30; };
static_assert(sizeof(Chunk) == 0x34 && offsetof(Chunk, meshes) == 0x10 && offsetof(Chunk, kinds) == 0x2c);
struct Ground {
    uint32_t unknown00;
    uint8_t wide, tall, unknown06[6];
    float left, front, step_x, step_z;
    uint32_t unknown1c[2];
    struct Square { float high[4]; uint32_t unknown10[2]; } *squares;
    uint32_t unknown28[5];
    uint8_t chunks_wide, unknown3d[3];
    Chunk *chunks;
    int32_t many_kinds;
    uint32_t unknown48[3];
    const uint8_t (*shares)[4];   // (how much each kind shows at a square's corners: all of the squares for one, then for the next)
    uint32_t unknown58;
    const struct Face { uint32_t words[4]; } (*faces)[4];
};
static_assert(offsetof(Ground, squares) == 0x24 && offsetof(Ground, chunks_wide) == 0x3c && offsetof(Ground, shares) == 0x54 && offsetof(Ground, faces) == 0x5c);
void __thiscall ground_laid(Ground *self, uint8_t x, uint8_t z, uint8_t to_x, uint8_t to_z) {   // of each kind of ground its squares, where it can be seen; 32 by 32 together
    g_repeats_zzzzzzzk++;
    enum : uint32_t { CHUNK = 32, PARTS = 0x205, ONCE = 1, TRIANGLES = 3, HOW_MANY = 8, CORNERS_MANY = 0x10, WHITE = 0xffffff, MOST_KINDS = 32 };
    struct Corner { Place is; uint32_t faces[3], colour; };
    static_assert(sizeof(Corner) == 0x1c);
    const int32_t many_squares = self->wide * self->tall;
    const auto laid = [&](Chunk &chunk) {
        int32_t counts[MOST_KINDS] = {};
        const auto each = [&chunk](auto with) {   // its squares, each with the kinds it has
            const uint32_t *kinds = chunk.kinds;
            for (int32_t z = chunk.z; z <= chunk.to_z; z++)
                for (int32_t x = chunk.x; x <= chunk.to_x; x++) with(x, z, *kinds++);
        };
        each([&](int32_t, int32_t, uint32_t kinds) {
            for (int32_t k = 0; k < self->many_kinds; k++) counts[k] += kinds >> k & 1;
        });
        for (int32_t k = 0; k < self->many_kinds; k++) {
            const int32_t many = counts[k], many_corners = many * 4, many_in_order = many * 6;
            Mesh *&mesh = chunk.meshes[k];
            if (!many) {
                if (mesh) mesh->let_go(), mesh = nullptr;
                continue;
            }
            Mesh *corners = nullptr, *order = nullptr;
            if (mesh) {   // what there is of as many is used again
                corners = ask<Mesh *>(mesh, Mesh::ITS_CORNERS, 0u);
                order = ask<Mesh *>(mesh, Mesh::ITS_ORDER);
                if (in<int32_t>(corners, CORNERS_MANY) != many_corners) corners = nullptr;
                if (in<int32_t>(order, HOW_MANY) != many_in_order) order = nullptr;
                if (!corners || !order) {
                    if (corners) corners->holders++;
                    else if (order) order->holders++;
                    mesh->let_go();
                    mesh = nullptr;
                }
            }
            if (!mesh) {
                if (!corners) corners = ((Mesh * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(many_corners, PARTS, ONCE);
                if (!order) {
                    order = ((Mesh * (__fastcall *)(int32_t, uint32_t))0xbffb60)(many_in_order, ONCE);
                    uint16_t *to = (uint16_t *)order->opened(many_in_order);
                    for (int32_t i = 0; i < many; i++) {
                        const uint16_t two[] = {0, 2, 1, 1, 2, 3};
                        for (const uint16_t corner : two) *to++ = (uint16_t)(i * 4 + corner);
                    }
                    order->closed();
                }
                mesh = ((Mesh * (__fastcall *)(uint32_t, Mesh *, Mesh *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(TRIANGLES, corners, order, 0x40000000, 0, 0, 0, 0, 0, 0);
                corners->given_back();
                order->given_back();
            }
            Corner *to = (Corner *)corners->opened(many_corners);
            each([&](int32_t x, int32_t z, uint32_t kinds) {
                if (!(kinds >> k & 1)) return;
                const int32_t which = self->wide * z + x;
                const Exact left = (Exact)x * self->step_x + self->left, front = (Exact)z * self->step_z + self->front;
                const float xs[] = {kept(left), kept(left + self->step_x)}, zs[] = {kept(front), kept(front + self->step_z)};
                for (uint32_t i = 0; i < 4; i++) {
                    const uint32_t *const faces = self->faces[which][i].words;
                    *to++ = {{xs[i & 1], self->squares[which].high[i], zs[i >> 1]}, {faces[0], faces[1], faces[2]}, (uint32_t)self->shares[many_squares * k + which][i] << 24 | WHITE};
                }
            });
            corners->closed();
        }
    };
    for (int32_t cz = z / CHUNK; cz <= to_z / (int32_t)CHUNK; cz++)
        for (int32_t cx = x / CHUNK; cx <= to_x / (int32_t)CHUNK; cx++) laid(self->chunks[self->chunks_wide * cz + cx]);
}

// ---- 0x876810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall displays_shown(uint8_t *self) {   // the first time: all of them, those of the last list put by their heights
    g_repeats_zzzzzzzk++;
    enum : uint32_t { LISTS = 4, SECOND_LIST = 0x10, LAST_LIST = 0x38, WIDEST = 0x34, OWN = 0x44, OWN_HIGH = 0x58, TIMES = 0x60, MODELS = 0xcc, MODEL = 0x54, BOXES = 0x18, BOX = 8 };
    enum : int32_t { LISTS_MANY = 4 };
    struct Kept { uint32_t calls; uint8_t *handle; void *next, *before, *owner; float high; };
    struct List { Kept *all; int32_t room, many; };
    struct Box { uint32_t unknown; float least[3], most[3]; };
    static_assert(offsetof(Box, most) == 0x10);
    if (in<int32_t>(self, TIMES)++) return;
    const auto display = [](const uint8_t *handle) { return part_in(in<void *>((void *)handle, 0xc), DISPLAY); };
    const auto show_all = [&](const List &list) {
        for (int32_t i = 0; i < list.many; i++) tell(0x8826f0, display(list.all[i].handle), 1u);
    };
    for (int32_t i = 0; i < LISTS_MANY; i++) show_all(in<const List>(self, LISTS + i * sizeof(List)));
    List &last = in<List>(self, LAST_LIST);
    show_all(last);
    uint8_t *const &own = in<uint8_t *>(self, OWN + 4);
    if (in(own, 0xc)) tell(0x8826f0, display(own), 1u);
    const auto box = [](uint8_t *its) -> const uint8_t * { return **(const uint8_t *const *const *)(**(uint8_t *const *const *)((*(uint8_t **)(its + MODELS)) + MODEL) + BOXES); };
    const auto sides = [&box](uint8_t *its) -> const float * { return *(const float *const *)(box(its) + BOX); };
    const List &second = in<const List>(self, SECOND_LIST);
    if (second.many && in(second.all[0].handle, 0xc)) {
        const float *const its = sides(display(second.all[0].handle));
        const float x = its[3], z = its[5];
        in<float>(self, WIDEST) = z < x ? x : z;
    }
    const auto high = [&sides](uint8_t *its) {
        const float *const all = sides(its);
        return kept((Exact)all[4] - all[1]);
    };
    for (int32_t i = 0; i < last.many; i++) last.all[i].high = high(display(last.all[i].handle));
    for (int32_t i = 0; i < last.many; i++)
        for (int32_t k = i + 1; k < last.many; k++) {
            if (!(last.all[k].high < last.all[i].high)) continue;
            Kept one = {0xf26ae0, last.all[i].handle, nullptr, nullptr, &one, last.all[i].high};
            in(one.handle, 8)++;
            struct Link { Link *next, *before; } *const link = (Link *)&one.next, *const head = in<Link *>(one.handle, 0x20);
            *link = {head->next, head};
            head->next->before = link;
            head->next = link;
            tell(0x876190, &last.all[i], &last.all[k]);
            tell(0x876190, &last.all[k], &one);
            reference_ended((uint32_t *)&one);
        }
    in<float>(self, OWN_HIGH) = high(display(own));
}

// ---- 0x869400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Within { Place is; float most = 3.40282347e+38f; };
struct Model {   // a thing in the world, made of parts of several kinds
    uint32_t unknown00[3];
    uint8_t *look;
    uint32_t unknown10, how, parts[4], on_ground, bones;
    uint32_t place[6], colours;
    void *bones_of;
    uint32_t unknown50[4];
    Matrix turned;
    uint32_t unknownA0[3], unknownAc, unknownB0[20];
    int32_t lit_by;
    uint8_t *effects;
    int32_t many_effects;
    uint32_t unknown10c[14], unknown144, unknown148;
    int32_t shadow;
    enum How : uint32_t { IS_ON_GROUND = 1 << 3, IS_ANIMATED = 1 << 4 };
};
static_assert(offsetof(Model, on_ground) == 0x28 && offsetof(Model, colours) == 0x48 && offsetof(Model, turned) == 0x60 && offsetof(Model, unknownAc) == 0xac && offsetof(Model, lit_by) == 0x100 && offsetof(Model, shadow) == 0x14c);
void __thiscall model_moved(Model *self, const Matrix &to) {   // all of its parts told where they are now, those made that were not there
    g_repeats_zzzzzzzk++;
    enum : uint32_t { HIGH = 4, MANY_PARTS = 0x14, PARTS = 0x18, LOOK_HOW = 0, STANDS_STILL = 2, KEEPER = 0x10ffa14, GROUND = 0x12f018c, GROUND_ITS = 0xbc, SHADOWS = 0x1103be0, IS_SIMPLE = 0x13d3184, HAS_SHADOWS = 0x10edc30, LIGHTS = 0x78, LIGHT_SIZE = 0x90 };
    enum Kind : uint32_t { PLAIN = 0, BONED = 2, CLOTH = 3 };
    enum : uint32_t { NONE = ~0u };
    struct PartKind { uint32_t kind, unknown4; void *its; };
    self->turned = to;
    for (int32_t i = 0; i < self->many_effects; i++)
        if (self->effects[i * 0x48 + 0x34]) tell(0x8625d0, self, i);
    const auto lights = [] { return in<void *>(called<void *>(0x425920), LIGHTS); };
    if (self->lit_by != -1) {
        Within from, until;
        tell(0x865410, self, &from, &until);
        tell(0x9fb360, lights(), self->lit_by, &from, &until);
    }
    alignas(16) Matrix stands;
    tell(0x860790, self, &stands);
    const auto parts = [self](int32_t i) { return in<const PartKind *const *>(self->look, PARTS)[i]; };
    const auto casts_shadow = [self]() -> uint32_t { return at(IS_SIMPLE) != 1 && in<float>(self->look, HIGH) > 0.00999999978f && at(HAS_SHADOWS); };
    const auto keeper = [] { return at<void *>(KEEPER); };
    const auto plain_ones = [] { return called<void *>(0xce7cc0); };
    for (int32_t i = 0; i < in<int32_t>(self->look, MANY_PARTS); i++) {
        uint32_t &part = (&self->parts[0])[i];
        if (part == NONE) continue;
        switch (parts(i)->kind) {
        case BONED: tell(0x40bc00, keeper(), part, &stands); break;
        case CLOTH: tell(0x40c1b0, keeper(), part, &stands, self->unknownAc, &self->place, self->colours, self); break;
        case PLAIN: {
            const uint32_t old = part;
            tell(0xce9000, plain_ones(), old);
            const uint32_t high = in(self->look, HIGH), casts = casts_shadow();
            void *const its = parts(i)->its;
            const uint32_t shade = self->unknown50[0];
            part = tell(0xce8b00, plain_ones(), its, &stands, self->unknownAc, &self->place, self->colours, casts, high, self, shade);
        }
        }
    }
    const auto is_on_ground = [self] { return (self->how & Model::IS_ON_GROUND) != 0; };
    if (self->on_ground != NONE) {
        void *const ground = in<void *>(at<void *>(GROUND), GROUND_ITS);
        if (is_on_ground()) tell(0x890510, ground, self->on_ground, &stands);
        else {
            tell(0x8a0530, ground, self->on_ground);
            uint32_t light = 0, its_light = 0;
            if (self->lit_by != -1) {
                uint8_t *const its = in<uint8_t *>(lights(), 0x10) + self->lit_by * LIGHT_SIZE;
                light = in(its, 0x10), its_light = in(its, 0x14);
            }
            self->on_ground = tell(0x89fef0, ground, self, self->look, self->unknown10, &stands, &self->place, self->colours, light, its_light, self->unknownAc, self->parts[0], self->parts[1], self->parts[2], self->parts[3], self->unknown144, self->shadow, self->unknown148, casts_shadow(), self->how >> 3 & 0xffffff01);
        }
    }
    if (self->bones_of) tell(0x87b910, called<void *>(0x87c930), self->bones, &stands);
    if (self->how & Model::IS_ANIMATED && !is_on_ground()) {
        const uint32_t kind = parts(0)->kind;
        const auto boned = [&] { return tell<void *>(0x40be00, keeper(), self->parts[0]); };
        if (kind == BONED) {
            of(0xcd8f90, boned());
            tell(0xcd84c0, boned(), 0u);
        } else if (kind == CLOTH) tell(0x40c2b0, keeper(), self->parts[0]);
    }
    if (!(in(self->look, LOOK_HOW) & STANDS_STILL)) of(0x8656e0, self);
    if (self->shadow < 0) return;
    Within from, until;
    if (is_on_ground()) {
        Within one, other;
        ((void(__fastcall *)(void *, Within *, Within *))0x864150)(self->look, &one, &other);
        ((void(__fastcall *)(const Within *, const Within *, const Matrix *, Within *, Within *))0x85d2f0)(&one, &other, &self->turned, &from, &until);
    } else ((void(__fastcall *)(void *, Within *, Within *, const Matrix *))0x864620)(self->look, &from, &until, &self->turned);
    tell(0x42d8e0, at<void *>(SHADOWS), self->shadow, &from, &until);
}

// ---- 0x8de960 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Levels { int32_t from_x, from_z, to_x, to_z; };
struct LandChange {   // one made to the land, with what it costs and what is needed to take it back
    uint8_t unknown00[0x40];
    int32_t from_x, to_x, from_z, to_z;
    uint32_t kind;
    uint32_t kept_squares[2];   // (a list: all, room)
    int32_t unknown5c, needs, cost;
    float more;
    int32_t level;
};
static_assert(offsetof(LandChange, kind) == 0x50 && offsetof(LandChange, needs) == 0x60 && offsetof(LandChange, level) == 0x6c);
void __thiscall made_level(LandChange *self, const Levels *area, int32_t level, bool is_sure) {   // (when that may be done and there is something to do)
    g_repeats_zzzzzzzk++;
    enum : uint32_t { HOW = 0x1313c64, IS_DONE = 8, ONLY_DUG = 0x20, IS_TAKEN_BACK = 0x10edc40, BEFORE = 0x14, KEEPER = 0x10f0aa4, CHANGED = 0xc, WHAT_CHANGED = 0x23, WATERS_WIDE = 0x58, WATERS_ALL = 0x5c };
    self->level = level;
    if (at(HOW) & IS_DONE) return;
    self->cost = 0, self->more = 0;
    uint8_t *const grid = grid_known();
    self->from_x = area->from_x, self->to_x = area->to_x, self->from_z = area->from_z, self->to_z = area->to_z;
    self->kind = ((const uint32_t *)area)[4];
    self->unknown5c = 0;
    const float to = (float)level;
    uint8_t *const waters = called<uint8_t *>(0x436770);
    const auto square = [grid](int32_t x, int32_t z) { return in<uint8_t *>(grid, 0x24) + ((uint8_t)z * grid[ACROSS] + (uint8_t)x) * 0x18; };
    const auto height = [](uint8_t *square, uint32_t corner) {   // (as it was before the change, if that is kept)
        const float *const before = in<const float *>(square, BEFORE);
        return (before ? before : (const float *)square)[corner];
    };
    if (!is_sure) {
        bool changes = false;
        for (int32_t x = self->from_x; x <= self->to_x; x++)
            for (int32_t z = self->from_z; z <= self->to_z; z++) {
                uint32_t found, which;
                if (tell<uint8_t>(0x93da00, waters, x, z, &found, &which)) return;
                float now[4], then[4] = {to, to, to, to};
                for (uint32_t i = 0; i < 4; i++) {
                    now[i] = height(square(x, z), i);
                    if (at(HOW) & ONLY_DUG) {
                        if (now[i] > then[i]) changes = true;
                        else then[i] = now[i];
                    } else if (!changes) changes = now[i] > then[i] || (Exact)now[i] + 0.00999999978f < then[i];
                }
                if (!((uint8_t(__fastcall *)(uint8_t, uint8_t, const float *, const float *))0x8fb1f0)((uint8_t)x, (uint8_t)z, now, then)) return;
            }
        if (!changes) return;
        // no water may lie against it
        struct Side { uint32_t unknown0, its, unknown8[3]; uint8_t how, unknown15[3]; };
        static_assert(sizeof(Side) == 0x18);
        const auto holds_water = [waters](int32_t x, int32_t z, uint32_t layer, uint8_t how) {
            const Side &its = in<const Side (*)[2]>(waters, WATERS_ALL)[(uint8_t)z * waters[WATERS_WIDE] + (uint8_t)x][layer];
            return its.its && its.how & how;
        };
        enum : uint8_t { ACROSS_X = 5, ACROSS_Z = 3 };
        const auto beside = [&](int32_t x, uint32_t layer) {
            for (int32_t z = self->from_z; z <= self->to_z; z++)
                if (holds_water(x, z, layer, ACROSS_X)) return true;
            return false;
        };
        const auto along = [&](int32_t z, uint32_t layer) {
            for (int32_t x = self->from_x; x <= self->to_x; x++)
                if (holds_water(x, z, layer, ACROSS_Z)) return true;
            return false;
        };
        if (self->from_x > 0 && beside(self->from_x - 1, 1)) return;
        if (self->to_x < grid[ACROSS] - 1 && beside(self->to_x + 1, 0)) return;
        if (self->from_z > 0 && along(self->from_z - 1, 1)) return;
        if (self->to_z < grid[ALONG] - 1 && along(self->to_z + 1, 0)) return;
    }
    if (at(IS_TAKEN_BACK)) {
        const int32_t needs = (area->to_z - area->from_x - area->from_z + area->to_x) * 2 + 8;
        if ((int32_t)self->kept_squares[1] < needs) tell(0x8dcd40, self->kept_squares, needs * 2);
        self->needs = needs;
    }
    self->unknown5c = 0;
    float moved = 0;
    for (int32_t x = self->from_x; x <= self->to_x; x++)
        for (int32_t z = self->from_z; z <= self->to_z; z++) {
            for (uint32_t i = 0; i < 4; i++) {
                uint8_t *const its = square(x, z);
                const Exact over = (Exact)height(its, i) - to;
                if (at<uint8_t>(HOW) & ONLY_DUG && !(over > 0)) continue;
                moved = kept((over < 0 ? -over : over) + moved);
                if (!in(its, BEFORE)) in(its, BEFORE) = tell(0x41cd80, (void *)KEEPER, its);
                ((float *)its)[i] = to;
            }
            if (at(IS_TAKEN_BACK)) tell(0x8de6d0, self, x, z);
        }
    Levels all;
    tell(0x8dcaa0, self, &all.from_x, &all.from_z, &all.to_x, &all.to_z);
    ask(grid, CHANGED, all.from_x, all.from_z, all.to_x, all.to_z, (uint32_t)WHAT_CHANGED);
    ((void(__fastcall *)(uint8_t, uint8_t, int32_t, int32_t))0x8fb270)((uint8_t)all.from_x, (uint8_t)all.from_z, all.to_x, all.to_z);
    const float EACH = 25;
    const float cost = kept(((Exact)moved + self->more) * EACH);
    const Exact least = below(cost);
    self->cost = whole(least < cost ? least + 1.0f : least);
    at(HOW) |= IS_DONE;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x76f0d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x1b, 0x12, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZK::RideByWorth", 0x76f0d0, first_0x76f0d0, (&ride_by_worth), &g_repeats_zzzzzzzk);
static const uint8_t first_0x76fb20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3b, 0x12, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZK::RideByWay", 0x76fb20, first_0x76fb20, (&ride_by_way), &g_repeats_zzzzzzzk);
static const uint8_t first_0x900da0[] = {0x6a, 0xff, 0x68, 0xd6, 0x8e, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZK::WatersParted", 0x900da0, first_0x900da0, (&waters_parted), &g_repeats_zzzzzzzk);
static const uint8_t first_0x8bf330[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0xbc, 0x00, 0x00, 0x00, 0x0f, 0xb6};
REWRITE("RepeatsZZZZZZZK::GroundLaid", 0x8bf330, first_0x8bf330, (&ground_laid), &g_repeats_zzzzzzzk);
static const uint8_t first_0x876810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf8, 0x33, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZK::DisplaysShown", 0x876810, first_0x876810, (&displays_shown), &g_repeats_zzzzzzzk);
static const uint8_t first_0x869400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZK::ModelMoved", 0x869400, first_0x869400, (&model_moved), &g_repeats_zzzzzzzk);
static const uint8_t first_0x8de960[] = {0x83, 0xec, 0x40, 0x8b, 0x44, 0x24, 0x48, 0x55, 0x8b, 0xe9, 0x89, 0x45, 0x6c, 0xf6};
REWRITE("RepeatsZZZZZZZK::MadeLevel", 0x8de960, first_0x8de960, (&made_level), &g_repeats_zzzzzzzk);
