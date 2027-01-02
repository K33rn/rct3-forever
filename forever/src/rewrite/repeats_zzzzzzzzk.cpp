// What an animal does next, ground levelled for what is laid on it (tested by tools/equiv/tests/repeats_zzzzzzzzk.inc).
#include "whereabouts.h"
#include "game_text.h"
#include "in_place_call.h"

namespace {

volatile long g_repeats_zzzzzzzzk;

// ---- 0xb7ef80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Animal : uint32_t { FLAGS = 0xa8, IS_OUT = 0xac, IS_ALONE = 0xfc, LEAVES_OTHERS = 0xfd, WAS_ASKED = 0x1d0, TIME_LEFT = 0x230, YOUNG = 0x234, TRIES = 0x260, IN_HERD = 1, IS_KEPT = 4 };
enum Errand : uint32_t { TO_EAT = 1, TO_DRINK = 2, TO_REST = 3, TO_GIVE_BIRTH = 5 };
struct Needs { float calm, fed, watered, unknown0c[3], tired, unknown1c, sheds, sleepy; };
static_assert(offsetof(Needs, tired) == 0x18 && offsetof(Needs, sheds) == 0x20 && offsetof(Needs, sleepy) == 0x24);
struct Mind {
    uint8_t unknown00[0x64];
    float since;
    uint32_t waits;
    uint8_t unknown6c[0x2c];
    Reference seen, told;
    float asked_at;
};
static_assert(offsetof(Mind, since) == 0x64 && offsetof(Mind, seen) == 0x98 && offsetof(Mind, told) == 0xb4 && offsetof(Mind, asked_at) == 0xd0);
void *animal_of(Mind *mind) { return of<void *>(0xb7a5a0, mind); }
void *errand(Errand which, void *animal) { return ((void *(__fastcall *)(uint32_t, void *))0xb31c90)(which, animal); }
bool gives_birth(void *animal) { return in<int32_t>(animal, YOUNG) > 0 && in<float>(animal, TIME_LEFT) <= 0; }
bool is_free(void *animal) { return !(in(animal, FLAGS) & IS_KEPT) || in<bool>(animal, IS_OUT); }
const Place &place_of(void *who) { return *(const Place *)(of<uint8_t *>(0xb448b0, who) + 0x30); }
struct Odds { float hungry, thirsty, tired; };
Odds odds_of(const Needs *needs) {
    Odds odds = {0, 0, 0};
    if (!needs) return odds;
    if (needs->tired > 0.600000024f) {
        const Exact tired = (Exact)needs->tired - 0.400000006f;
        odds.tired = kept(tired);
        if (tired > 0) {   // more so at night
            enum : uint32_t { DAY = 0x1103b6c, HOUR = 0x114 };
            constexpr float PART_OF_DAY = 0.0416666679f;
            void *const day = at<void *>(DAY);
            const float &hour = in<float>(day, HOUR);
            const bool is_day = of<Exact>(0x4261d0, day) * PART_OF_DAY < hour && of<Exact>(0x4261e0, at<void *>(DAY)) * PART_OF_DAY > hour;
            if (!is_day) odds.tired = kept((Exact)odds.tired + 0.200000003f);
        }
    }
    odds.hungry = kept(1.0f - (Exact)needs->fed), odds.thirsty = kept(1.0f - (Exact)needs->watered);
    if (needs->calm > 0.200000003f) {
        constexpr float LESS = 0.200000003f, LEAST = 0.150000006f;
        if (odds.hungry < 1.0f - (Exact)needs->sleepy) odds.hungry = kept((Exact)odds.hungry * LESS);
        if (odds.thirsty < 0.5f) odds.thirsty = kept((Exact)odds.thirsty * LESS);
        if (odds.hungry < LEAST) odds.hungry = 0;
        if (odds.thirsty < LEAST) odds.thirsty = 0;
    }
    return odds;
}
void *what_it_needs(Mind *self, const Odds &odds) {
    enum : uint32_t { MEAL = 0x14 };
    if (luck() < odds.hungry) {
        if (!in(of<void *>(0xb36e30, animal_of(self)), MEAL))
            if (void *const hunt = of<void *>(0xb15a30, animal_of(self))) return hunt;
        return errand(TO_EAT, animal_of(self));
    }
    if (luck() < odds.thirsty) return errand(TO_DRINK, animal_of(self));
    if (!(luck() < odds.tired)) return nullptr;
    if (luck() < 0.75f)
        if (void *const rest = errand(TO_REST, animal_of(self))) return rest;
    return of<void *>(0xb7ecf0, animal_of(self));
}
void *game_with_other(void *animal) {   // another near by asked to join in
    enum : uint32_t { WITH = 0x4c, PLAYS = 2 };
    constexpr float AROUND = 35;
    const Place &at = place_of(animal);
    const Place low = {kept((Exact)at.x - AROUND), kept((Exact)at.y - 1.0f), kept((Exact)at.z - AROUND)}, high = {kept((Exact)at.x + AROUND), kept((Exact)at.y + 1.0f), kept((Exact)at.z + AROUND)};
    void *const other = ((void *(__fastcall *)(void *, const Place *, const Place *))0xb1fce0)(animal, &low, &high);
    if (!other) return nullptr;
    void *const game = ((void *(__fastcall *)(void *, uint32_t, uint32_t))0xb23700)(other, 0, PLAYS);
    ask(game, WITH, tell(0xb34d50, other, animal, game));
    return game;
}
void *back_to_herd(Mind *self) {   // when its leader is too far off
    if (in<bool>(animal_of(self), IS_ALONE) || !(in(animal_of(self), FLAGS) & IN_HERD)) return nullptr;
    void *const leader = of<void *>(0xb53710, of<void *>(0xb7b8f0, of<void *>(0xb37ca0, animal_of(self))));
    if (!leader) return nullptr;
    const Place &there = place_of(leader);
    const float x = there.x, z = there.z;
    const Place &here = place_of(animal_of(self));
    const float off_z = kept((Exact)here.z - z);
    const Exact off_x = (Exact)here.x - x;
    if (!(root(off_x * off_x + (Exact)off_z * off_z) > 1.5f)) return nullptr;
    return ((void *(__fastcall *)(void *, void *, float))0xb18aa0)(animal_of(self), leader, 2.5f);
}
void *what_it_likes(Mind *self, void *animal) {
    if (uint8_t *const seen = self->seen.its<0x13ceabc>()) {
        void *const goes = of<void *>(0xb58950, seen);
        self->seen.let_go();
        if (goes) return goes;
    }
    if (luck() < 0.5f && is_free(animal)) {
        void *found[3];
        void *const who = animal_of(self);
        if (tell<uint8_t>(0xb9f120, called<void *>(0x491140), who, &found[0], &found[1], &found[2]))
            if (void *const goes = ((void *(__fastcall *)(void *, void *, void *))0xb16780)(found[0], found[1], found[2])) return goes;
    }
    if (is_free(animal)) {
        enum : uint32_t { IS_LIVELY = 0x14 };
        const float odds = in<bool>(called<void *>(0x40eed0), IS_LIVELY) ? 1 : 0.200000003f;
        if (luck() < odds)
            if (void *const goes = of<void *>(0xb1c670, animal_of(self))) return goes;
    }
    if (luck() < 0.300000012f)
        if (void *const game = game_with_other(animal_of(self))) return game;
    if (void *const goes = back_to_herd(self)) return goes;
    if (luck() < 0.300000012f && is_free(animal))
        if (void *const goes = of<void *>(0xb2da50, animal_of(self))) return goes;
    if (luck() < 0.150000006f && is_free(animal))
        if (void *const goes = made_new(0x170, 0xb2ae80, 0u, 0u, 0u)) return goes;
    return made_new(0xa8, 0xb7d160, 0u, 0u, 0u);   // (it wanders)
}
void *what_comes_first(Mind *self, void *animal) {   // young, what it was told, what was asked of it
    enum : int32_t { MOST_TRIES = 3 };
    enum : uint32_t { SAYS = 0xf9bc10 };
    void *next = nullptr;
    if (gives_birth(animal) && in<int32_t>(animal, TRIES) <= MOST_TRIES && is_free(animal)) {
        next = errand(TO_GIVE_BIRTH, animal_of(self));
        if (!next) in(animal, TRIES)++;
        else if (in<int32_t>(animal, TRIES) % MOST_TRIES == 0) {
            call_in_place_fast(0x620470, SAYS, 0, 0x14, [](uint8_t *area, void *who) { tell(0x40f6e0, area, who); }, animal_of(self));
            in(animal, TRIES) = 0;
        }
    }
    if (uint8_t *const told = self->told.its<0x13ce7e0>()) {
        self->told.let_go();
        next = told;
    }
    if (!next && of<uint8_t>(0xb12d00, animal_of(self))) return made_new(0x98, 0xb12e10, 0u, 0u, 0u);
    in<bool>(animal_of(self), WAS_ASKED) = false;
    return next;
}
void others_called(Mind *self) {   // one after the other
    struct Node { Node *next, *before; void *who; };
    constexpr float EACH = 3;
    if (in<bool>(animal_of(self), LEAVES_OTHERS)) return;
    const int32_t many = of<int32_t>(0xb17c50, of<void *>(0xb37ca0, animal_of(self)));
    const Node *node = of<const Node *>(0xb53830, of<void *>(0xb37ca0, animal_of(self)));
    for (int32_t i = 0; i < many; i++) {
        void *const other = of<void *>(0xb53710, reference(node->who, 0).its<0x13cea98>());
        if (other && !in<bool>(other, IS_ALONE) && of<uint8_t>(0xb45310, other)) {
            const float when = kept((Exact)(i + 1) * EACH);
            tell(0xb34d90, other, animal_of(self), when);
        }
        node = node->next->next ? node->next : nullptr;
    }
}
struct Square {
    uint8_t x, z;
    Square(void *grid, const Place &place) { tell(0x8bcc90, grid, place.x, place.z, &x, &z); }
    bool is_open() const {   // (asked about once)
        enum : uint32_t { IT = 0x12f468c, ACROSS_MAP = 8, SQUARES = 0x10 };
        enum : uint16_t { IS_KNOWN = 1, IS_OPEN = 2 };
        uint8_t *const map = at(IT) ? at<uint8_t *>(IT) : called<uint8_t *>(0x494470);
        uint16_t &flags = in<uint16_t *>(map, SQUARES)[in(map, ACROSS_MAP) * z + x];
        if (!(flags & IS_KNOWN)) flags |= tell<uint8_t>(0x492350, map, (uint32_t)x, (uint32_t)z) ? IS_KNOWN | IS_OPEN : IS_KNOWN;
        return (flags & IS_OPEN) != 0;
    }
};
void something_dropped(Mind *self, void *animal, float seconds) {   // behind it, now and then
    enum : uint32_t { BODY = 0x40, WAYS = 0x50, SHAPE = 0xf0, BONES = 0x20, KIND = 0xe4, SIZE = 0x28, HIPS = 0xf9bc08 };
    Needs *const needs = of<Needs *>(0xb7a600, self);
    if (!needs) return;
    const float odds = kept((Exact)needs->sheds * seconds);
    if (!(luck() < odds)) return;
    void *const made = of<void *>(0xb7b010, of<void *>(0xb7bb70, self));
    if (!made) return;
    uint8_t *const look = of<uint8_t *>(0xb44910, animal);
    const int32_t bone = [look] {
        const Text name(wide_text(words(HIPS)));
        return ask<int32_t>(look + BODY, 0, &name.block);
    }();
    if (bone < 0) return;
    const Place at = in<const Matrix *>(in<void *>(look, SHAPE), BONES)[bone].place();
    const Matrix &ways = in<const Matrix>(look, WAYS);
    const Place off = {
        kept((Exact)kept((Exact)kept((Exact)at.x * ways[0]) + kept((Exact)at.y * ways[4])) + kept((Exact)at.z * ways[8])),
        kept((Exact)kept((Exact)at.y * ways[5] + kept((Exact)at.x * ways[1])) + kept((Exact)at.z * ways[9])),
        kept((Exact)kept((Exact)at.x * ways[2] + (Exact)at.y * ways[6]) + kept((Exact)at.z * ways[10])),
    };
    const Place here = place_of(animal);
    const Place there = {kept((Exact)off.x + here.x), 0, kept((Exact)off.z + here.z)};
    if (!Square(grid_there(), there).is_open()) return;
    tell(0xb609c0, made, &off, &here, in(in<void *>(look, KIND), SIZE));
    needs->sheds = kept((Exact)needs->sheds - 0.0500000007f);
}
void __thiscall animal_thinks(Mind *self, float seconds) {
    g_repeats_zzzzzzzzk++;
    enum : uint32_t { NOW = 0x48 };
    enum : int32_t { MANY_TRIES = 3 };
    constexpr float THINKS_EACH = 3, WHEN_GIVING_BIRTH = 60, ASKS_EACH = 5;
    void *const animal = animal_of(self);
    const bool is_stuck = gives_birth(animal) && in<int32_t>(animal, TRIES) > MANY_TRIES;
    if ((is_stuck ? WHEN_GIVING_BIRTH : THINKS_EACH) < self->since && !self->waits && !in<bool>(animal, IS_OUT)) {
        of(0xb35770, animal);
        void *next = what_comes_first(self, animal);
        if (!next) next = what_it_needs(self, odds_of(of<const Needs *>(0xb7a600, self)));
        if (!next) next = what_it_likes(self, animal);
        others_called(self);
        tell(0xb47380, animal, next);
        return;
    }
    if (is_stuck) {
        if ((Exact)in<float>(times(), NOW) - self->asked_at > ASKS_EACH) {
            tell(0xb41ee0, animal, 0u);
            self->asked_at = in<float>(times(), NOW);
        }
    } else something_dropped(self, animal, seconds);
    tell(0xb7cba0, self, seconds);
}

// ---- 0x9225b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Tile {
    float corners[4];
    uint8_t unknown10[2], flags, unknown13;
    float *tops;   // (of what stands there, if any)
    float height(uint32_t c) const { return tops ? tops[c] : corners[c]; }
};
static_assert(sizeof(Tile) == 0x18);
struct Ground {
    uint32_t table;
    uint8_t across, along, unknown06[0x1e];
    Tile *tiles;
    Tile &tile(uint32_t x, uint32_t z) const { return tiles[across * (uint8_t)z + (uint8_t)x]; }
};
static_assert(offsetof(Ground, tiles) == 0x24);
struct Edge {   // drawn beside what is laid
    Place from;
    uint32_t unknown0c;
    Place way;
    uint32_t unknown1c;
    float colour[4], length, length_again;
    uint32_t unknown38[2];
};
struct Corner4 { Place is; uint32_t w; };
struct Piece {
    uint32_t sinks, raises, raises_too, fixed;   // (a bit for each corner)
    int32_t x, z;
    uint32_t unknown18;
    float heights[4];
};
static_assert(sizeof(Piece) == 0x2c && sizeof(Edge) == 0x40 && offsetof(Piece, heights) == 0x1c);
struct Laid {
    uint8_t unknown000[0x40];
    uint32_t flags;
    uint8_t unknown044[0x7c];
    Corner4 middle;
    uint32_t unknown0d0[4];
    Corner4 way;
    uint32_t unknown0f0;
    float height;
    uint8_t unknown0f8[0x20];
    uint32_t cost;
    uint8_t unknown11c[0x14];
    Piece *pieces;
    uint32_t unknown134;
    int32_t many_pieces;
    uint8_t unknown13c[0x74];
    struct Column { int32_t from, to; } *columns;
    int32_t many_columns;
    uint8_t unknown1b8[8];
    Corner4 corners[4];
    Edge edges[4];
};
static_assert(offsetof(Laid, middle) == 0xc0 && offsetof(Laid, way) == 0xe0 && offsetof(Laid, height) == 0xf4 && offsetof(Laid, cost) == 0x118 && offsetof(Laid, pieces) == 0x130 && offsetof(Laid, columns) == 0x1b0 && offsetof(Laid, corners) == 0x1c0 && offsetof(Laid, edges) == 0x200);
Exact half_of(Exact squares) { return 0.5f / (root(squares) + 1.17549435e-38f); }   // (what makes it half as long as one)
void edge_shown(Edge &edge, const Place &from, const Place &way, float length) {
    enum : uint32_t { PALE = 0x3fffffff };
    edge.from = from, edge.way = way, edge.length = edge.length_again = length;
    tell(0x454850, edge.colour, (uint32_t)PALE);
}
Place offset(const Place &from, const Place &by, Exact sign) { return {kept(from.x + sign * by.x), kept(from.y + sign * by.y), kept(from.z + sign * by.z)}; }
void edges_ahead(Laid *self, uint32_t which, Exact sign) {
    const Place way = self->way.is, &one = self->corners[1].is, &other = self->corners[2].is;
    const Exact scale = half_of(squared<21>(way.x, way.y, way.z));
    const Place from = offset(self->middle.is, {kept(way.x * scale), kept(way.y * scale), kept(way.z * scale)}, sign);
    const Exact z = (Exact)other.z - one.z;
    const float length = kept(root(summed<210>(((Exact)other.x - one.x) * ((Exact)other.x - one.x), ((Exact)other.y - one.y) * ((Exact)other.y - one.y), z * kept(z))));
    edge_shown(self->edges[which], from, way, length);
}
void edge_beside(Laid *self, uint32_t which, uint32_t corner, bool is_first) {   // at a right angle to the side from this corner to the next
    const Place &one = self->corners[corner].is, &other = self->corners[corner + 1].is;
    const Exact ahead_x = (Exact)other.x - one.x, ahead_y = (Exact)other.y - one.y, ahead_z = (Exact)other.z - one.z;
    const float y = kept(ahead_y), z = kept(ahead_z);
    const Exact length = root(is_first ? summed<210>(ahead_x * ahead_x, (Exact)y * y, ahead_z * z) : summed<21>(ahead_x * ahead_x, (Exact)y * y, (Exact)z * z));
    Exact unit_x = 0, unit_y = 0, unit_z = 1;
    if (length != 0) {
        const float back = kept(1.0f / length);
        unit_x = ahead_x * back, unit_y = (Exact)y * back, unit_z = (Exact)z * back;
    }
    const Exact none = unit_y * 0.0f, across_y = unit_z * 0.0f - unit_x * 0.0f, across_z = unit_x - kept(none);
    const Place across = {kept(none - unit_z), kept(across_y), kept(across_z)};
    const Exact scale = half_of(is_first ? summed<201>((Exact)across.x * across.x, across_y * across_y, across_z * across.z) : summed<12>((Exact)across.x * across.x, across_y * across_y, (Exact)across.z * across.z));
    const Place from = offset(one, {kept(across.x * scale), kept(scale * across_y), kept(across.z * scale)}, -1);
    edge_shown(self->edges[which], from, across, kept(root(summed<21>(ahead_x * ahead_x, ahead_y * ahead_y, (Exact)z * z))));
}
struct Area { int32_t left, front, right, back; };
void corners_asked(Ground *grid, int32_t x, int32_t z) {   // (not used)
    enum : uint32_t { CORNERS = 0x2c };
    Corner4 corners[4];
    for (Corner4 &corner : corners) corner.w = NO_NUMBER;
    ask(grid, CORNERS, corners, x, z);
}
Area area_of(const Laid *self, const Ground *grid) {
    Area area = {grid->across, grid->along, 0, 0};
    for (int32_t i = 0; i < self->many_columns; i++) {
        const auto &column = self->columns[i];
        if (column.to >= column.from) area.left = area.left > i ? i : area.left, area.right = area.right < i ? i : area.right;
        if (area.front > column.from) area.front = column.from;
        if (area.back < column.to) area.back = column.to;
    }
    return area;
}
bool may_be_lowered(Laid *self, const Ground *grid, float height) {
    enum : uint32_t { NOT_HERE = 7, NOT_OWN = 8 };
    enum : uint8_t { IS_TAKEN = 2 };
    for (int32_t x = 0; x < self->many_columns; x++)
        for (int32_t z = self->columns[x].from; z <= self->columns[x].to; z++) {
            const Tile &tile = grid->tile(x, z);
            float before[4], after[4];
            for (uint32_t c = 0; c < 4; c++) {
                before[c] = tile.height(c);
                after[c] = before[c] > height ? height : before[c];
            }
            tell(0x91d8c0, self, x, z, before);
            if (((uint8_t(__fastcall *)(uint32_t, uint32_t, const float *, const float *))0x8fb1f0)((uint8_t)x, (uint8_t)z, before, after)) continue;
            const uint32_t why = grid->tile(x, z).flags & IS_TAKEN ? NOT_OWN : NOT_HERE;
            tell(0x925dd0, called<void *>(0x624440), why, 0u, 0u);
            return false;
        }
    return true;
}
uint8_t __thiscall ground_levelled(Laid *self, float height) {   // and its edges drawn; whether it could be
    g_repeats_zzzzzzzzk++;
    enum Flags : uint32_t { IS_LEVEL = 1, IS_SETTLED = 2, IS_LOW = 0x200 };
    enum : uint32_t { CHANGED = 0xc, ALL_OF_IT = 0x23 };
    if (self->flags & IS_LEVEL) {
        if (!(self->flags & IS_SETTLED)) of(0x920910, self);
        return true;
    }
    Ground *const grid = (Ground *)grid_known();
    self->cost = 0;
    Area area = area_of(self, grid);
    if (!may_be_lowered(self, grid, height)) return false;
    if (area.right < area.left || area.back < area.front) return false;

    edges_ahead(self, 0, 1), edges_ahead(self, 1, -1);
    edge_beside(self, 2, 0, true), edge_beside(self, 3, 2, false);

    for (int32_t x = 0; x < self->many_columns; x++)
        for (int32_t z = self->columns[x].from; z <= self->columns[x].to; z++) {
            corners_asked(grid, x, z);
            for (uint32_t c = 0; c < 4; c++) {
                const float now = grid->tile(x, z).height(c);
                grid->tile(x, z).corners[c] = now > height ? height : now;
            }
        }
    const float under = kept((Exact)at<float>(0x10f0bc0) + self->height);
    for (int32_t i = 0; i < self->many_pieces; i++) {
        const Piece &piece = self->pieces[i];
        for (uint32_t c = 0; c < 4; c++)
            if (piece.sinks >> c & 1) grid->tile(piece.x, piece.z).corners[c] = under;
    }
    for (int32_t i = 0; i < self->many_pieces; i++) {
        const Piece &piece = self->pieces[i];
        corners_asked((Ground *)grid_known(), piece.x, piece.z);
        for (uint32_t c = 0; c < 4; c++)
            if (piece.fixed >> c & 1) grid->tile(piece.x, piece.z).corners[c] = piece.heights[c];
    }
    if (!(self->flags & IS_LOW))
        for (int32_t i = 0; i < self->many_pieces; i++) {
            const Piece &piece = self->pieces[i];
            for (uint32_t c = 0; c < 4; c++) {
                float &corner = grid->tile(piece.x, piece.z).corners[c];
                if (((piece.raises | piece.raises_too) >> c & 1) && corner < piece.heights[c]) corner = piece.heights[c];
            }
        }
    tell(0x919b20, self, &area.left, &area.front, &area.right, &area.back);
    ask(grid, CHANGED, area.left, area.front, area.right, area.back, (uint32_t)ALL_OF_IT);
    ((void(__fastcall *)(uint32_t, uint32_t, int32_t, int32_t))0x8fb270)((uint8_t)area.left, (uint8_t)area.front, area.right, area.back);
    of(0x92d210, called<void *>(0x624440));
    self->flags |= IS_LEVEL;
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb7ef80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf1, 0x82, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZK::AnimalThinks", 0xb7ef80, first_0xb7ef80, (&animal_thinks), &g_repeats_zzzzzzzzk);
static const uint8_t first_0x9225b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZK::GroundLevelled", 0x9225b0, first_0x9225b0, (&ground_levelled), &g_repeats_zzzzzzzzk);
