// Someone who flees an animal finds the way back to a path, and where a person that is held over the park may be let down
// (tested by tools/equiv/tests/repeats_zzzzzzzzx.inc).
#include "land_levels.h"
#include "over_the_park.h"

namespace {

volatile long g_repeats_zzzzzzzzx;

enum : uint32_t { AREAS = 0x491140, PATHS = 0x40a010 };

// ---- 0x7d32d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Side : int32_t { NONE_OF_THEM = -1, LEFT_SIDE, RIGHT_SIDE, FRONT_SIDE, BACK_SIDE };
int32_t across_from(int32_t side) { return side ^ 1; }
int32_t area_of(uint32_t column, uint32_t row) {   // (-1 for none, and out of the park)
    uint8_t *const park = called<uint8_t *>(AREAS);
    const int32_t wide = in<int32_t>(park, 0x64);
    return (int32_t)column >= wide || (int32_t)row >= in<int32_t>(park, 0x68) ? -1 : in<int32_t *>(park, 0x6c)[(wide * row + column) * 6];
}
int32_t fled_how(int32_t fierceness, uint32_t who) {   // (the game hands these two over in registers of their own)
    uint32_t function = 0x7c43e0;
    __asm__ volatile("call *%2" : "+a"(fierceness), "+c"(who), "+d"(function) : : "cc");
    return fierceness;
}
int32_t cornered_how(uint32_t who) {
    uint32_t function = 0x7c4440;
    __asm__ volatile("call *%1" : "+a"(who), "+c"(function) : : "edx", "cc");
    return (int32_t)who;
}
bool is_open(uint32_t column, uint32_t row) {   // a square that can be walked on, found out when first asked for
    enum : uint32_t { BUILT = 0x12f468c, WIDTH = 8, FLAGS = 0x10 };
    enum : uint16_t { HAS_LOOKED = 1, IS_CLEAR = 2 };
    uint8_t *const built = at(BUILT) ? at<uint8_t *>(BUILT) : called<uint8_t *>(0x494470);
    uint16_t &square = in<uint16_t *>(built, FLAGS)[in(built, WIDTH) * row + column];
    if (!(square & HAS_LOOKED)) square |= tell<uint8_t>(0x492350, built, column, row) ? IS_CLEAR | HAS_LOOKED : HAS_LOOKED;
    return square & IS_CLEAR;
}
// how far it is to the side of its square that one is driven to, along the way one is driven
struct Driven {
    int32_t side = NONE_OF_THEM;
    Exact far_off = 0;
    Driven(float along, float aside, float from, uint8_t square, float wide, float first, int32_t lower) {
        const float STILL = 0.01f;
        Exact left;
        if (along > STILL) side = lower + 1, left = (((Exact)square + 1.0f) * wide + first) - from;
        else if (along < -STILL) side = lower, left = (Exact)from - ((Exact)square * wide + first);
        else return;
        const Exact slope = (Exact)aside / along;
        far_off = root((slope * slope + 1.0f) * left * left);
    }
};
void __thiscall back_to_the_way(uint8_t *self, float speed) {
    g_repeats_zzzzzzzzx++;
    enum : uint32_t {
        PLACE = 0x80, GOES_HOW = 0xb8, GOES_SINCE = 0xbc, ASIDE = 0x100, STEP = 0x118, WHO = 0x120, FLEES_FROM = 0x1a4, FEARED = 0x1c0, IS_CORNERED = 0x1e0, CRIES = 0x398,
        IS_AWAY = 0x1f4, IS_HELD = 0xac, HOW_FIERCE = 0x4c, SEEN_AT = 0x30, GIVES_UP = 0x7cd220, WALKS = 0x7c2f40, IS_MOVED = 0x7c2f90
    };
    uint8_t *const feared = part_of(self + FEARED, ANIMAL);
    const auto gives_up = [self] { tell(GIVES_UP, self, 0x100u, 0u), in(self, FLEES_FROM) = 0; };
    if (!feared || feared[IS_AWAY] || feared[IS_HELD]) return gives_up();

    Place &place = in<Place>(self, PLACE);
    uint8_t *const grid = grid_known();
    const Tile here(grid, place.x, place.z);
    const float left = in<float>(grid, LEFT), front = in<float>(grid, FRONT), wide = in<float>(grid, WIDE), deep = in<float>(grid, DEEP);
    const int32_t area = area_of(here.column, here.row);
    tell(0xb9aae0, called<void *>(AREAS), feared);
    const Place &from = in<Place>(of<uint8_t *>(0xb448b0, feared), SEEN_AT);
    Place ahead = {kept((Exact)place.x - from.x), kept((Exact)place.y - from.y), kept((Exact)place.z - from.z)};
    const auto fierceness = [feared] { return in<int32_t>(of<uint8_t *>(0xb44cd0, feared), HOW_FIERCE); };
    const Exact frightens = of<Exact>(0xcdf0a0, (void *)fierceness()), far_off = root(squared<210>(ahead.x, ahead.y, ahead.z));
    const float distance = kept(far_off);
    if (far_off > __builtin_fabsl(in<float>(self, ASIDE)) * 5.0f + frightens) return gives_up();

    // the sides of its square that it may leave by: the nearer one it is driven to, the other, and the ones across from them
    const Place there = place;
    const uint8_t *const path = tell<const uint8_t *>(0x71b370, called<void *>(PATHS), &there, 0u);
    const Driven across(ahead.x, ahead.z, place.x, here.column, wide, left, LEFT_SIDE), along(ahead.z, ahead.x, place.z, here.row, deep, front, FRONT_SIDE);
    const float along_far = kept(along.far_off);
    float nearer = 8, farther = 8;
    int32_t sides[4];
    if (across.side < 0) {
        sides[0] = along.side < 0 ? (int32_t)BACK_SIDE : along.side, sides[1] = LEFT_SIDE;
        if (along.side >= 0) nearer = along_far;
    } else if (along.side < 0) sides[0] = across.side, sides[1] = BACK_SIDE, nearer = kept(across.far_off);
    else if (across.far_off > along_far) sides[0] = along.side, sides[1] = across.side, nearer = along_far, farther = kept(across.far_off);
    else sides[0] = across.side, sides[1] = along.side, nearer = kept(across.far_off), farther = along_far;
    sides[2] = across_from(sides[1]), sides[3] = across_from(sides[0]);

    Tile beside = here;
    const auto leads_on = [&](int32_t side) {
        enum : uint32_t { BESIDE = 0x64, SORT = 0x30, ENDS_OPEN = 3, SQUARES = 0x24 };
        struct Square { float corners[4]; uint32_t unknown[2]; };
        static const uint8_t SHARED[4][4] = {{2, 0, 3, 1}, {3, 1, 2, 0}, {0, 1, 2, 3}, {2, 3, 0, 1}};   // two of its own corners, and the ones beside them
        const float STEP_UP = 0.1f;
        beside = here;
        (side < FRONT_SIDE ? beside.column : beside.row) += side & 1 ? 1 : -1;
        if (path) {
            if (*(const uint32_t *)(path + BESIDE + side * 4)) return true;
            if (ask((void *)path, SORT) != ENDS_OPEN) return false;
        }
        if (beside.column >= grid[ACROSS] || beside.row >= grid[ALONG]) return false;
        const int32_t area_there = area_of(beside.column, beside.row);
        if (area_there != area) {   // from one enclosure to another only where neither is closed
            const auto is_closed = [](const Tile &tile) { return !tell<uint8_t>(0xb9abf0, called<void *>(AREAS), (uint32_t)tile.column, (uint32_t)tile.row); };
            bool is_shut = false;
            if (area >= 0 && is_closed(here)) is_shut = true;
            if (area_there >= 0 && is_closed(beside)) is_shut = true;
            if (is_shut || (area < 0 && area_there >= 0)) return false;
        }
        if (tell(0x71b4a0, called<void *>(PATHS), (uint32_t)beside.column, (uint32_t)beside.row)) return true;
        if (!is_open(beside.column, beside.row)) return false;
        const auto corners = [grid](const Tile &tile) { return in<const Square *>(grid, SQUARES)[tile.row * grid[ACROSS] + tile.column].corners; };
        const float *const own = corners(here), *const its = corners(beside);
        const uint8_t *const shared = SHARED[side];
        return __builtin_fabsl((Exact)own[shared[0]] - its[shared[2]]) < STEP_UP && __builtin_fabsl((Exact)own[shared[1]] - its[shared[3]]) < STEP_UP;
    };
    int32_t found = -1;
    for (int32_t i = 0; i < 2 && found < 0; i++)
        if (leads_on(sides[i])) found = i;

    const auto walks = [&](const Place &to, const Place &faces) { return tell<uint8_t>(WALKS, self, &to, &faces, kept((Exact)speed * in<float>(self, STEP))) != 0; };
    const auto flees = [&] { in<int32_t>(self, GOES_HOW) = fled_how(fierceness(), self[WHO]); };
    if (found == 0) {   // on, as it was driven
        flees();
        const Exact by = (((Exact)farther - nearer) * 0.5f + nearer) / ((Exact)distance + 1.17549435e-38f);
        ahead = {kept(ahead.x * by), kept(ahead.y * by), kept(ahead.z * by)};
        walks({kept((Exact)place.x + ahead.x), kept((Exact)place.y + ahead.y), kept((Exact)place.z + ahead.z)}, ahead);
    } else if (found > 0) {   // aside, by a whole square
        flees();
        const int32_t side = sides[found];
        const Place &axis = at<Place>(side < FRONT_SIDE ? 0x10f2e90 : 0x10f2eb0);
        const Exact size = side < FRONT_SIDE ? wide : deep, by = side & 1 ? size : -size;
        const Place to = {kept(by * axis.x + place.x), kept(by * axis.y + place.y), kept((Exact)kept(by * axis.z) + place.z)};
        walks(to, {kept((Exact)to.x - place.x), kept((Exact)to.y - place.y), kept((Exact)to.z - place.z)});
    } else {   // cornered: to its place in the square's middle, and turned to what it flees from
        const Place &aside = in<Place>(self, ASIDE);
        const float x = kept(((Exact)here.column + 0.5f) * wide + left), z = kept(((Exact)here.row + 0.5f) * deep + front);
        void *const its_grid = grid_known();
        const Place middle = {kept((Exact)x + aside.x), kept((Exact)place.y + aside.y), kept((Exact)z + aside.z)};
        const Exact ground = ((Exact(__fastcall *)(const Place *, void *, void *))0x7c22e0)(&middle, called<void *>(PATHS), its_grid);
        const Place to = {kept((Exact)x + aside.x), kept(ground + aside.y), kept((Exact)z + aside.z)};
        if (walks(to, {-ahead.x, -ahead.y, -ahead.z})) flees();
        else {
            enum : int32_t { HIDES_ITS_FACE = 0x2a };
            const int32_t how = cornered_how(self[WHO]);
            in<int32_t>(self, GOES_HOW) = how, in(self, GOES_SINCE) = 0, self[IS_CORNERED] = 1;
            if (how == HIDES_ITS_FACE) self[CRIES] = 0;
        }
    }

    // never out of the two squares
    const auto lower = [](uint8_t a, uint8_t b) { return a < b ? a : b; };
    const auto upper = [](uint8_t a, uint8_t b) { return a > b ? a : b; };
    const float INSIDE = 0.1f, EDGE = 0.3f;
    const float least_x = kept((Exact)lower(here.column, beside.column) * wide + left), most_x = kept(((Exact)upper(here.column, beside.column) + 1.0f) * wide + left);
    const float least_z = kept((Exact)lower(here.row, beside.row) * deep + front + EDGE);
    const Exact most_z = ((Exact)upper(here.row, beside.row) + 1.0f) * deep + front - EDGE;
    if (place.x < least_x) place.x = kept((Exact)least_x + INSIDE);
    if (place.x > most_x) place.x = kept((Exact)most_x - INSIDE);
    if (place.z < least_z) place.z = kept((Exact)least_z + INSIDE);
    if (most_z < place.z) place.z = kept(most_z - INSIDE);
    of(IS_MOVED, self);
}

// ---- 0x7b0af0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *waters_there() { return one_of(0x133a270, 0x178, 0x947720); }
struct Nearest {   // what of all the pointer meets is nearest
    bool is_any = false;
    float away = 0;
    bool is(bool is_met, float its) {
        if (!is_met || (is_any && !(away > its))) return false;
        is_any = true, away = its;
        return true;
    }
};
void __thiscall person_held_at(uint8_t *self, const float *pointer) {
    g_repeats_zzzzzzzzx++;
    enum : uint32_t {
        PLACE = 0x120, HELD = 0x138, FITS = 0x148, HIGH = 0x14c, IS_OVER_WATER = 0x150, WAS_AT = 0x15c, IS_AT = 0x164, MOVED = 0x16c, WILL_SINK = 0x175, MAY_LEAVE = 0x176,
        WHO = 0x120, WHO_TOO = 0x121, MAY_SINK = 0x10edcd8
    };
    self[FITS] = 0, self[WILL_SINK] = 0;
    uint8_t *const person = part_of(self + HELD, PERSON);
    if (!person) return;
    const Pointed it(pointer);
    float to_path, to_ground, to_water, to_thing = 0, away;
    const uint8_t *const path = tell<const uint8_t *>(0x71cc40, map_kept(), &it.from, &it.way, &to_path, 0u);
    Ray normal;
    Tile tile;
    uint8_t side;
    const bool is_ground = tell<uint8_t>(0x8c5360, it.grid, &it.from, &it.way, &to_ground, &normal, &tile.column, &tile.row, &side, 0u) != 0;
    self[IS_OVER_WATER] = tell(0x944250, waters_there(), &it.from, &it.way, &to_water) != 0;

    // what is in the way: one thing of its own sort, or something else that can be looked at
    bool is_thing = false;
    if (tell<uint8_t>(0x900b40, in<void *>(waters_there(), 0x154), &it.from, &it.way, &away)) to_thing = away, is_thing = true;
    const uint32_t but[2] = {0, 0x80000}, kinds[2] = {0xc, 0x80000};
    void *const hit = tell<void *>(0x48c300, looker(), &it.from, &it.way, &away, kinds, but);
    const auto is_in_the_way = [](void *hit) {
        enum : uint32_t { DESIGN = 0xbc, OBJECT = 0xc, SORT = 0x120, FIRST_LOW = 2, LAST_LOW = 4 };
        uint8_t *const part = part_in(hit, ATTRACTION);
        if (!part) return false;
        void *const object = in<void *>(in<void *>(part, DESIGN), OBJECT);
        void *const design = object ? of<void *>(0x7b03a0, object) : nullptr;
        if (!design || !of(0xaa8f90, design)) return false;
        const int32_t sort = in<int32_t>(of<void *>(0xaa8f90, design), SORT);
        return sort < FIRST_LOW || sort > LAST_LOW;
    };
    if (hit && (!is_thing || away < to_thing) && is_in_the_way(hit)) to_thing = away, is_thing = true;

    Nearest nearest;
    if (nearest.is(path != nullptr, to_path)) self[FITS] = 1;
    const bool is_inside = tile.path() >= 0;
    if (nearest.is(is_ground, to_ground)) self[FITS] = (self[MAY_LEAVE] != 0) == is_inside;
    if (nearest.is(self[IS_OVER_WATER], to_water)) self[FITS] = !self[MAY_LEAVE];
    if (nearest.is(is_thing, to_thing)) {
        enum : uint8_t { FIRST_WORKER = 4, VISITOR = 0xb, AFTER_WORKERS = 0xe };
        const uint8_t who = person[WHO];
        self[FITS] = who < FIRST_WORKER || who >= AFTER_WORKERS || who == VISITOR;
    }
    if (nearest.is_any) {
        const Exact up = (Exact)it.way.y * nearest.away;
        const float off_x = kept((Exact)it.way.x * nearest.away), high = in<float>(self, HIGH);
        Place at_it = {kept((Exact)off_x + it.from.x), kept(up + it.from.y), kept((Exact)it.way.z * nearest.away + it.from.z)};
        Place &place = in<Place>(self, PLACE);
        place = {at_it.x, kept((Exact)at_it.y + high), at_it.z};
        if (self[FITS] && !Tile(it.grid, place.x, place.z).is_free(it.grid)) self[FITS] = 0;
        if (self[FITS]) {
            const Tile under(it.grid, at_it.x, at_it.z);
            const Standing things(under, Room(it.grid, under, at_it.y, high));
            if (things.is_found) self[FITS] = 0;
            float lowest, highest;
            tell(0x8bcf80, grid_there(), (uint32_t)under.column, (uint32_t)under.row, &lowest, &highest);
            const float STEEP = 2;
            if (!path && !((Exact)highest - lowest < STEEP)) {
                if (self[IS_OVER_WATER] && to_water < to_ground) {   // let down into the water where it can stand
                    float surface;
                    bool is_shallow = false;
                    if (tell<uint8_t>(0x93e7d0, waters_there(), place.x, place.z, &surface, 0u)) {
                        const float depth = kept((Exact)surface - height_at<true>(*(const LandHeights *)grid_there(), place.x, place.z));
                        const uint32_t which = person[WHO_TOO] || self[MAY_LEAVE];
                        is_shallow = !(((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0x7b05e0)(person[WHO], which, 0) > depth);
                    }
                    if (!is_shallow) self[FITS] = 0;
                } else if (!at(MAY_SINK) || self[MAY_LEAVE]) self[FITS] = 0;
                else self[WILL_SINK] = 1;
            }
        }
    }
    if (self[FITS] && !is_inside && self[MAY_LEAVE]) self[FITS] = 0;

    // how far it was moved about in all
    float *const was = &in<float>(self, WAS_AT), *const is = &in<float>(self, IS_AT);
    memcpy(was, is, 2 * sizeof(float)), memcpy(is, pointer, 2 * sizeof(float));
    const Exact x = (Exact)is[0] - was[0], y = (Exact)is[1] - was[1];
    in<float>(self, MOVED) = kept(root(y * y + x * x) + in<float>(self, MOVED));
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7d32d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZX::BackToTheWay", 0x7d32d0, first_0x7d32d0, (&back_to_the_way), &g_repeats_zzzzzzzzx);
static const uint8_t first_0x7b0af0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe6, 0x6c, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZX::PersonHeldAt", 0x7b0af0, first_0x7b0af0, (&person_held_at), &g_repeats_zzzzzzzzx);
