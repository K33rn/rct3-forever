// Longer ones, each of its own: a list's lines, pictures given to meshes, a square's colour on the map, an animal's herd and where it goes next, lights that are close
// to one another, a sound with its other half, a track looked at again (tested by tools/equiv/tests/repeats_zzzzzzzzzn.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzn;

// ---- 0x666020 ----
// The ground of a list: an edge, every second row darker, the same pattern on below the last row, down to where the window ends.
void __fastcall list_ground_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzn++;
    enum At : uint32_t { RIGHT = 0x84, LEFT = 0x7c, TOP = 0x88, BOTTOM = 0x80, WIDE = 0x16c, LOWEST = 0x170, ROWS = 0x174, ROWS_MANY = 0x178 };
    enum Colours : uint32_t { GROUND = 0x10eecd0, DARKER = 0x10eecd8, EDGE = 0x10eecdc };
    const float row_high = 16, least_high = -81, scroll_wide = 36;
    void *const writer = called<void *>(0x402f70);
    const auto filled = [writer](float left, float top, float right, float bottom, Colours colour) {
        const Rect area = {left, top, right, bottom};
        tell(0x694e90, writer, &area, (uint32_t)colour);
    };
    {
        uint32_t unused[4];
        const float row[] = {in<float>(self, WIDE), -15.0f};
        ((void(__fastcall *)(uint32_t *, const float *))0x6acbd0)(unused, row);
    }
    uint8_t *const *const rows = in<uint8_t *const *>(self, ROWS);
    const int32_t many = in<int32_t>(self, ROWS_MANY);
    const auto inner = [self] { return (Exact)in<float>(self, RIGHT) - in<float>(self, LEFT) - 1.0f; };
    float last = 0;
    for (int32_t i = 0; i < many && rows[i]; i++)
        if (in<float>(rows[i], BOTTOM) < last) last = in<float>(rows[i], BOTTOM);
    float end = last < in<float>(self, LOWEST) ? last : in<float>(self, LOWEST);
    if (least_high < end) end = least_high;
    filled(0, end, in<float>(self, RIGHT), 0, GROUND);
    filled(0, end, 2, -1, EDGE);
    for (int32_t i = 0; i < many && rows[i]; i += 2) filled(1, in<float>(rows[i], BOTTOM), kept(inner()), in<float>(rows[i], TOP), DARKER);
    if (many & 1) last = kept((Exact)last - row_high);
    for (Exact next = last; next > end;) {
        filled(1, kept((Exact)last - row_high), kept(inner()), last, DARKER);
        next = (Exact)last - 2 * row_high;
        last = kept(next);
    }
    rows_room(self, end, kept(inner() - scroll_wide));
    of(0x6a41c0, self);
    of(0x6a4260, self);
}

// ---- 0xcf0400 ----
// Meshes drawn, each with its picture: one of the park's own, one of several that it may have, or one in colours of its own.
struct MeshLook { uint32_t unknown, kind, unknown_two[2], flags, how; };
struct MeshesLooks { MeshLook *const *looks; int32_t many; void *const *meshes; };
void __thiscall meshes_with_pictures(const MeshesLooks *self, const void *where, const uint32_t *colours, uint8_t is_faded, float strong, int32_t which) {
    g_repeats_zzzzzzzzzn++;
    enum Flags : uint32_t { IS_PARKS_OWN = 0x1000, IS_OF_SEVERAL = 0x8000 };
    enum : uint32_t { PARKS_OWN = 0x1103be0, SEVERAL = 0x1106e38, USUAL_KIND = 0x1310e60, DRAWN_WITH = 0x1408b88, FADED = 0x5bab50, PLAIN = 0x8534a0, PICTURE_OF = 0x465860, LOOKS_SET = 0xac, DRAWN = 0x44 };
    void *const device = at<void *>(SCREEN);
    placed_as(device, OF_WORLD, where);
    for (int32_t i = 0; i < self->many; i++) {
        const MeshLook &look = *self->looks[i];
        uint32_t picture = 0;
        void *coloured = nullptr;
        if (look.flags & IS_PARKS_OWN) {
            uint32_t own[5];
            of(0x42d200, own);
            tell(0x42dd30, at<void *>(PARKS_OWN), own, look.flags);
            picture = own[0];
        } else if (look.flags & IS_OF_SEVERAL) {
            void *const several = at<void *>(SEVERAL);
            const bool is_there = which >= 0 && which < in<int32_t>(several, 0x18);
            picture = of(PICTURE_OF, is_there ? in<void *const *>(several, 0x14)[which] : in<void *>(several, 0x1c));
        } else if (const uint32_t maker = of(0xce1390, nullptr)) {
            if (void *const room = memory(4)) coloured = tell<void *>(0xcc1f30, room, look.kind ? look.kind : at(USUAL_KIND), maker, colours[0], colours[1], colours[2], 0u);
            picture = of(0xcc1c60, in<void *>(coloured, 0));
        }
        const uint8_t unused = 0, *const u = &unused;
        uint32_t room[6];
        const uint32_t how = look.how;
        void *settings;
        if (is_faded) {
            const uint32_t yes[] = {1, 1}, colour = (uint32_t)whole((Exact)strong * 255.0f) << 24 | 0xffffff;
            settings = tell<void *>(FADED, room, &how, &yes[0], &yes[1], &colour, u, u, u, u, u, u, u, u, u, u, u, u);
        } else settings = tell<void *>(PLAIN, room, &how, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
        ask(device, LOOKS_SET, picture, settings);
        of(0xcd6480, &at(DRAWN_WITH));
        ask(device, DRAWN, self->meshes[i]);
        if (coloured) {
            of(0xcc2090, coloured);
            destroyed(coloured);
        }
        tell(0xcd63a0, &at(DRAWN_WITH), self->meshes[i], 0u);
    }
}

// ---- 0x6b64b0 ----
// A square's colour on the small map: that of what stands there, grey for a path, else the ground's, lighter where it slopes up and darker where down.
struct ColourSought {   // (told of each thing that stands on the square)
    uint32_t table, all[9], colour, is_found;
    uint32_t room[0x100];
    ColourSought() {
        enum : uint32_t { TABLE = 0xf61404, SCENERY = 0x1bec, NONE_KNOWN = 0xff408000 };
        const uint32_t kinds[] = {SCENERY, 1}, none[] = {0, 0};
        tell(0x488290, this, 0x100u, room, kinds, none);
        table = TABLE, colour = NONE_KNOWN, is_found = 0;
    }
    ColourSought(const ColourSought &) = delete;
    ~ColourSought() { of(0x4882d0, this); }
};
static_assert(__builtin_offsetof(ColourSought, colour) == 0x28 && __builtin_offsetof(ColourSought, room) == 0x30);
uint32_t lighter(uint32_t colour, uint32_t by) {   // (each part of it no more than full)
    enum : uint32_t { LESS = 0xffefeff0, PARTS = 0xfefeff, OVER = 0x1010100 };
    const uint32_t sum = ((colour + LESS) & PARTS) + (by & PARTS);
    uint32_t full = sum & OVER;
    for (uint32_t i = 1; i <= 4; i *= 2) full |= full >> i;
    return full >> 1 | sum | 0xff000000;
}
uint32_t __fastcall map_colour(uint32_t column, uint32_t row) {
    g_repeats_zzzzzzzzzn++;
    enum : uint32_t { MAP_WIDE = 0x54, MAP_SQUARES = 0x58, PATH = 0xff707070, SQUARES = 0x24, SQUARE_SIZE = 0x18, KINDS = 0x1339fb4, KIND_SIZE = 0x1c };
    struct Square { float high; uint32_t unknown[2]; float high_beyond; uint8_t kind; };
    void *const all = looker();
    ColourSought sought;
    tell(0x48c620, all, column, row, &sought);
    if (sought.is_found) return sought.colour;
    if (!at(MAP)) {
        at<void *>(MAP) = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
        made_known(at<void *>(MAP));
    }
    uint8_t *const map = at<uint8_t *>(MAP);
    const uint32_t x = (uint8_t)column, z = (uint8_t)row;
    void *const path = in<void *const *>(map, MAP_SQUARES)[map[MAP_WIDE] * z + x];
    if (path && (in<uint16_t>(path, 0xa) || in<uint8_t>(path, 6) || in(path, 0xc))) return PATH;
    uint8_t *const grid = grid_there();
    const Square &square = *(const Square *)(in<uint8_t *>(grid, SQUARES) + (grid[ACROSS] * z + x) * SQUARE_SIZE);
    const int32_t slope = whole(kept(below(kept(((Exact)square.high_beyond - square.high) * 16.0f + 64.0f))));
    const uint32_t grey = slope < 0 ? 0 : slope > 0x7f ? 0x7f : slope;
    void *const kind = in<void *>(in<uint8_t *>(at<void *>(KINDS), 0x38) + square.kind * KIND_SIZE, 8);
    return lighter(in(kind, 0x24), grey << 16 | grey << 8 | grey);
}

// ---- 0xb198b0 ----
// The animals of a kind that stand in one area, as many as fifty, and the middle of where they are.
struct Herd {
    enum : int32_t { MOST = 50 };
    uint8_t unknown[0x108];
    int32_t many;
    uint32_t unknown_two;
    struct { Place where; uint32_t unknown; } at[MOST];
    Place middle;
    uint32_t unknown_three;
    void *all[MOST], *whose;
    uint32_t unknown_four;
};
static_assert(sizeof(Herd) == 0x510 && __builtin_offsetof(Herd, middle) == 0x430 && __builtin_offsetof(Herd, all) == 0x440 && __builtin_offsetof(Herd, whose) == 0x508);
enum : uint32_t { SQUARE_AT = 0x8bcc90, TURN_OF = 0xb448b0, ITS_PLACE = 0x30 };
const Place &place_of(void *animal) { return in<const Place>(of<void *>(TURN_OF, animal), ITS_PLACE); }
int32_t area_of(uint8_t *grid, void *animal) {   // (none: -1)
    enum At : uint32_t { AREAS_WIDE = 0x64, AREAS_DEEP = 0x68, AREAS = 0x6c, SIZE = 0x18 };
    uint8_t column, row;
    const float z = place_of(animal).z, x = place_of(animal).x;
    tell(SQUARE_AT, grid, x, z, &column, &row);
    uint8_t *const all = called<uint8_t *>(0x491140);
    const int32_t wide = in<int32_t>(all, AREAS_WIDE);
    if (column >= wide || row >= in<int32_t>(all, AREAS_DEEP)) return -1;
    return in<int32_t>(in<uint8_t *>(all, AREAS), (wide * row + column) * SIZE);
}
bool is_same_kind(void *one, void *other) {
    const auto kind_of = [](void *animal, Text &to) { return tell<Block *>(0xb37f70, animal, &to.block, 0u, 0u, 0u); };
    Text its(nullptr);
    Block *const kind = kind_of(one, its);
    Text another(nullptr);
    return !tell(0xbce970, kind_of(other, another), kind);
}
int32_t __thiscall herd_found(Herd *self, void *const *animals, int32_t many) {
    g_repeats_zzzzzzzzzn++;
    uint8_t *const grid = grid_there();
    const int32_t own_area = area_of(grid, self->whose);
    int32_t found = 0;
    for (int32_t i = 0; i < many; i++) {
        void *const animal = animals[i];
        if (!is_same_kind(self->whose, animal) || animal == self->whose || found >= Herd::MOST || area_of(grid, animal) != own_area) continue;
        Place &its = self->at[found].where, &middle = self->middle;
        its = place_of(animal);
        self->all[found++] = animal;
        middle.x = kept((Exact)middle.x + its.x), middle.y = kept((Exact)middle.y + its.y), middle.z = kept((Exact)middle.z + its.z);
    }
    self->many = found;
    const Exact each = 1.0f / (Exact)found;
    Place &middle = self->middle;
    middle = {kept(each * middle.x), kept(each * middle.y), kept(each * middle.z)};
    return found;
}

// ---- 0xb19570 ----
// Where an animal goes next to be with its herd: to the middle of it, when there is a way, else to the nearest of them. None when that is very near.
struct WayFound {   // (its steps in it, as long as they are few)
    uint32_t steps[8];
    uint8_t is_there = 0;
    uint8_t unknown[0x2b];
    uint32_t far_off = NO_NUMBER, unknown_two[3], many = 0, at = 0;
    uint32_t *all = steps;
};
static_assert(__builtin_offsetof(WayFound, far_off) == 0x4c && __builtin_offsetof(WayFound, all) == 0x64);
void *__fastcall animal_goes(void *self) {
    g_repeats_zzzzzzzzzn++;
    enum : uint32_t { ABOUT = 0xb18de0, LOOKED_FOR = 0xb75820, ANIMALS = 0x13ceee8, WAYS = 0x13d0038, MOST_STEPS = 0x14, MADE = 0xb18f40, MADE_SIZE = 0xa0 };
    uint8_t *const grid = grid_there();
    Herd *const herd = (Herd *)made_new(sizeof(Herd), ABOUT, self);
    {
        const Place &its = place_of(self);
        const Place where = {its.x, kept(its.y), kept(its.z)};
        tell(LOOKED_FOR, at<void *>(ANIMALS), &where, 35.0f, herd);
    }
    void *const ways = at(WAYS) ? at<void *>(WAYS) : called<void *>(0xb79110);
    const bool is_any = herd->many > 0;
    const Place here = place_of(self);
    union { Place place; Bits bits; } to = {herd->middle};
    ask(ways, 0x14, &to);
    WayFound way;
    uint8_t column, row;
    tell(SQUARE_AT, grid, here.x, here.z, &column, &row);
    if (!is_any || !ask<uint8_t>(ways, 4, (uint32_t)column, (uint32_t)row, (uint32_t)MOST_STEPS, &way)) {
        Exact x = 0;
        uint32_t y = 0, z = 0;
        float across = 10000, along = 10000;   // (to the nearest so far)
        for (int32_t i = 0; i < herd->many; i++) {
            if (!herd->all[i]) continue;
            const Place &its = herd->at[i].where;
            const float its_along = kept((Exact)its.z - here.z);
            const Exact off = (Exact)its.x - here.x;
            const float its_across = kept(off);
            if (!(root(off * its_across + (Exact)its_along * its_along) < root((Exact)across * across + (Exact)along * along))) continue;
            x = its.x, y = *(const uint32_t *)&its.y, z = *(const uint32_t *)&its.z;
            across = its_across, along = its_along;
        }
        to.place.x = kept(x), to.bits.y = y, to.bits.z = z;
    }
    void *goes = nullptr;
    if (is_any) {
        const Exact along = (Exact)to.place.z - here.z, across = (Exact)to.place.x - here.x;
        const float far_off = kept(root(across * across + along * along));
        if (luck() * 20.0f < far_off) goes = made_new(MADE_SIZE, MADE, 0u, 0u, 0u);
    }
    destroyed(herd);
    return goes;
}

// ---- 0x916620 ----
// Lights of a show: which are on, and which are so near one another that one is seen for both, or each is told of the other.
struct Near { int32_t which; float far_off; };
struct NearList {
    Near *all;
    int32_t room, many;
    void add(int32_t which, float far_off) {
        enum : int32_t { MORE = 4 };
        if (many >= room) tell(0x9130a0, this, many + MORE);
        all[many] = {which, far_off};
        many++;
    }
};
struct Light {
    uint32_t unknown;
    float x, z;
    uint8_t unknown_two[0x1c];
    float wide;
    int32_t stands_for;
    uint32_t unknown_three[2];
    enum Is : uint32_t { HIDDEN = 2 } is;
    uint8_t unknown_four[0xc];
    float bright;
    uint8_t unknown_five[0xc];
    float fades;
    uint32_t unknown_six;
    int32_t behind;
    float off_x, off_z;
    uint32_t unknown_seven;
    NearList near_it;
    uint8_t unknown_eight[0x1c];
    void hides(int32_t which, float by_x) {
        enum : uint32_t { FADES = 0x10f0b88 };
        fades = kept(at<float>(FADES));
        behind = which, is = HIDDEN, off_x = by_x, off_z = 0;
    }
};
static_assert(sizeof(Light) == 0x98 && __builtin_offsetof(Light, is) == 0x38 && __builtin_offsetof(Light, bright) == 0x48 && __builtin_offsetof(Light, fades) == 0x58 && __builtin_offsetof(Light, near_it) == 0x70);
struct Lights {
    uint32_t unknown[2], flags;
    Light *all;
    uint32_t room;
    int32_t many;
    Light *others;
    uint32_t others_room;
    int32_t others_many;
    uint8_t unknown_two[0x1c];
    float shape;   // (of what it is seen in)
};
static_assert(__builtin_offsetof(Lights, others_many) == 0x20 && __builtin_offsetof(Lights, shape) == 0x40);
void __thiscall lights_reckoned(Lights *self, const uint32_t *about) {
    g_repeats_zzzzzzzzzn++;
    enum Flags : uint32_t { ARE_TOLD = 1, ARE_JOINED = 2, THIRD = 4, FOURTH = 0x10 };
    enum : uint32_t { IS_SHOWN = 0x10edba0, IS_SHOWN_TOO = 0x10edd08, SEEN_IN = 0xc0, BEGINS = 0x916580, RECKONED = 0x916310, CLOSE = 0x10f0b38, TOUCHING = 0x10f0b3c };
    static const struct { uint32_t setting, flag; } SETTINGS[] = {{0x10f0bb4, ARE_TOLD}, {0x10f0bb0, ARE_JOINED}, {0x10f0bac, THIRD}, {0x10f0ba8, FOURTH}};
    if (!at(IS_SHOWN) || !at(IS_SHOWN_TOO)) {
        self->many = self->others_many = 0;
        return;
    }
    for (const auto &its : SETTINGS) self->flags = at(its.setting) ? self->flags | its.flag : self->flags & ~its.flag;
    struct { int32_t left, top, wide, high; float nearest, farthest; } seen_in;
    ask(at<void *>(SCREEN), SEEN_IN, &seen_in);
    self->shape = kept((Exact)seen_in.high / seen_in.wide);
    of(BEGINS, self);
    for (int32_t i = 0; i < self->many; i++) tell(RECKONED, &self->all[i], about[0]);
    for (int32_t i = 0; i < self->others_many; i++) tell(RECKONED, &self->others[i], about[0]);
    for (int32_t i = 0; i < self->many; i++)
        for (int32_t k = i + 1; k < self->many; k++) {
            Light &one = self->all[i], &other = self->all[k];
            const float by_x = kept((Exact)one.x - other.x);
            const Exact by_z = (Exact)one.z - other.z;
            const float far_off = kept(root(by_z * kept(by_z) + (Exact)by_x * by_x));
            const auto within = [&](uint32_t reach) { return (Exact)at<float>(reach) * one.wide + (Exact)at<float>(reach) * other.wide > far_off; };
            if (!within(CLOSE)) continue;
            if (within(TOUCHING)) {
                if (!(self->flags & ARE_JOINED)) continue;
                const bool is_first = one.bright > other.bright;
                Light &seen = is_first ? one : other, &hidden = is_first ? other : one;
                if (hidden.is == Light::HIDDEN) continue;
                seen.stands_for++;
                hidden.hides(is_first ? i : k, by_x);
            } else if (self->flags & ARE_TOLD) {
                if (one.z > other.z) {
                    if (other.is != Light::HIDDEN) one.near_it.add(k, far_off);
                } else if (one.is != Light::HIDDEN) other.near_it.add(i, far_off);
            }
        }
}

// ---- 0xc18df0 ----
// A sound file opened, made from another kind first when it is not there; and its other half, whose name ends in the same letters counted from the alphabet's end.
struct Opening {
    uint32_t room[0xf];
    Opening(const Block *path, uint32_t how) { tell(0xc51580, this, path, how, 1u); }
    Opening(const Opening &) = delete;
    ~Opening() { of(0xc51600, this); }
};
struct Sound {
    enum At : uint32_t { ABOUT = 0x20, FILE = 0x24, OTHER_HALF = 0x28, OTHER = 0x2c };
    enum How : uint32_t { TO_MAKE = 1, TO_READ = 2 };
    uint8_t *self;
    uint8_t *&file() const { return in<uint8_t *>(self, FILE); }
    uint8_t *&other() const { return in<uint8_t *>(self, OTHER); }
    static void closed(void *file) { tell(0xc501d0, file, 0u); }
    static void done() { called<void>(0xc53980); }
    static uint32_t size_of(const uint8_t *its) {   // (nought when not known)
        const uint32_t size = in((void *)its, 0x44);
        return size == ~0u ? 0 : size;
    }
    void opened(const Block *path, const Opening &how) const { file() = tell<uint8_t *>(0xc17070, at<void *>(0x13e33ac), path, &how); }
    bool is_there() const {
        of(0xc55050, file());
        return !(in(file(), 0x10) & 2);
    }
    bool is_opened_anew(const Block *path, How how) const {
        closed(file());
        done();
        {
            const Opening anew(path, how);
            opened(path, anew);
        }
        return is_there();
    }
    bool is_opened(const Block *path) const {
        const Opening reads(path, TO_READ);
        opened(path, reads);
        if (is_there()) return true;
        if (!is_opened_anew(path, TO_MAKE)) return false;
        tell(0xc502a0, file(), size_of(in<uint8_t *>(self, ABOUT)));
        of(0xc55050, file());
        of(0xc50aa0, file());
        return is_opened_anew(path, TO_READ);
    }
    bool has_other_half(const Block *path) const {
        enum : uint32_t { SIZE = 0x24, MADE = 0xc18a70, ROOM = 0x8000, IS_GOOD = 0x1c, ITS = 0x20 };
        Text name(of<Block>(0xbd0520, (const void *)1));
        {
            Text turned((*path));
            turned.block->holders++;
            const int32_t length = turned.block->length;
            for (int32_t i = length > 3 ? length - 3 : 0; i < length; i++) {
                char letter = own_byte((Text &&)turned, i);
                if (letter >= 'a' && letter <= 'z') letter -= 'a' - 'A';
                own_byte((Text &&)turned, i) = (char)('A' + 'Z' - letter);
            }
            if (turned.block != name.block) {
                let_go(name.block);
                name.block = turned.shared();
            }
        }
        void *const room = memory(SIZE);
        other() = room ? tell<uint8_t *>(MADE, room, &name.block, size_of(file()), (uint32_t)ROOM) : nullptr;
        if (!other()[IS_GOOD]) return false;
        in(self, OTHER_HALF) = in(other(), ITS);
        return true;
    }
    void ends() const {
        if (other()) {
            freed(in<void *>(other(), 0xc));
            closed(in<void *>(other(), 0x20));
            destroyed(other());
            other() = nullptr;
        }
        if (file()) {
            closed(file());
            file() = nullptr;
        }
    }
};
uint32_t __thiscall sound_opened(uint8_t *self, const Block *path) {
    g_repeats_zzzzzzzzzn++;
    enum : uint32_t { HAS_HALVES = 0x4000000 };
    const Sound sound = {self};
    if (sound.is_opened(path) && sound.has_other_half(path)) in(in<void *>(self, Sound::ABOUT), 0x10) |= HAS_HALVES;
    else sound.ends();
    return sound.file() != nullptr;
}

// ---- 0x4f5530 ----
// The pieces that may follow on a track found again: from the piece that is chosen, or at the end that is built on (the other end when nothing can follow there).
struct Watcher {   // (told what was found)
    uint32_t table = 0xf359d4, its[0xb];
    Watcher() { of(0x5d10b0, its); }
};
struct TrackBuilt {
    enum At : uint32_t { TURN = 0x13c, SHOWS = 0x144, WHAT = 0x5cc, IS_ON = 0x5d0, TRACK = 0x5d4, FOUND = 0x5d8, OF_PIECE = 0x5f0, IS_CHANGED = 0x658, PIECE = 0x660, AT_START = 0x668, FOUND_MANY = 0x28, PIECE_PART = 0x40, KIND = 0x94 };
    enum : uint32_t { SHOWS_PIECE = 4 };
    uint8_t *self;
    uint8_t *track() const { return in<uint8_t *>(self, TRACK); }
    uint8_t *found() const { return in<uint8_t *>(self, FOUND); }
    uint8_t *piece() const { return in<uint8_t *>(self, PIECE); }
    uint32_t at_start() const { return self[AT_START]; }
    bool is_any_found() const { return in(found(), FOUND_MANY) != 0; }
    void finds_from(uint32_t what) const { tell(0x5d1f20, found(), what); }
    void watched_by(const Watcher *who) const { in<const Watcher *>(found() + in(in<void *>(found(), 4), 4), 4) = who; }
    void turned() const { tell(0x5ea110, track(), at_start(), self + TURN); }
    void finds() const { tell(0x5e8480, track(), found(), at_start(), self + IS_CHANGED, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 1u, 0u, 0u); }
    void other_end() const { self[AT_START] = !self[AT_START]; }
    uint8_t *first() const { return of<uint8_t *>(0x5d4fd0, track()); }
    uint8_t *last() const { return of<uint8_t *>(0x5d5030, track()); }
    uint8_t *at_end() const { return self[AT_START] ? last() : first(); }
    uint8_t *kind() const { return ask<uint8_t *>(piece() + PIECE_PART, KIND); }
    bool has_one_piece() const {
        if (!first()) return false;
        uint8_t *const its = last();
        return first() == its;
    }
    void shown() const { tell(0x4ef940, self, found()); }
};
void __thiscall track_found_again(uint8_t *self, uint32_t is_quiet, uint32_t keeps_choice, uint32_t is_automatic, uint32_t about) {
    g_repeats_zzzzzzzzzn++;
    typedef TrackBuilt T;
    const T its = {self};
    if (in(self, T::IS_ON)) {
        its.finds_from(0);
        if (!keeps_choice) of(0x4f3980, self);
        if (in(self, T::SHOWS) == T::SHOWS_PIECE && its.piece()) {
            const Watcher watcher;
            tell(0x4ee440, self, &watcher);
            its.watched_by(&watcher);
            its.finds_from(1);
            tell(0x5db9f0, its.track(), its.found() ? its.found() + 8 : nullptr, its.piece(), its.at_start());
            its.watched_by(nullptr);
            self[T::IS_CHANGED] = 0;
            if (!keeps_choice) {
                static const uint32_t ABOUT_KIND[] = {0x5d1590, 0x5d15a0, 0x5d15b0, 0x5d15c0};
                for (uint32_t i = 0; i < 4; i++) in(self, T::OF_PIECE + i * 4) = of(ABOUT_KIND[i], in<void *>(its.kind(), 0x1c));
            }
            its.shown();
            if (!keeps_choice) {
                const uint32_t is_of_station = (is_automatic & ~0xffu) | its.piece()[0x190];
                void *const part = its.piece() + T::PIECE_PART;
                const uint32_t second = of(0x5bdd90, its.piece()), first = of(0x5bdd80, its.piece());
                tell(0x4edc80, self, ask(part, T::KIND), is_of_station, first, second);
            }
        } else {
            its.turned();
            const Watcher watcher;
            tell(0x4ee440, self, &watcher);
            its.watched_by(&watcher);
            its.finds();
            if (!its.is_any_found() && (!in(in<void *>(in<void *>(self, T::WHAT), 0x6f4), 0xe8) || its.has_one_piece())) {
                its.other_end();
                its.turned();
                its.finds_from(0);
                its.finds();
                if (!its.is_any_found()) {
                    its.other_end();
                    its.finds_from(0);
                    its.finds();
                }
            }
            its.watched_by(nullptr);
            if ((uint8_t)is_automatic && !its.is_any_found()) {   // (nothing can follow: the piece there is chosen)
                tell(0x4edf70, self, its.at_end(), 0u);
                in(self, T::SHOWS) = T::SHOWS_PIECE;
                track_found_again(self, 0, 0, 0, 0);
                return;
            }
            its.shown();
            if (!keeps_choice)
                if (uint8_t *const end = its.at_end()) tell(0x4edcd0, self, end);
        }
    }
    tell(0x4f1740, self, about);
    of(0x4f5060, self);
    tell(0x4f41c0, self, (uint32_t)!is_quiet);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x666020[] = {0x83, 0xec, 0x38, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0x42, 0xcf, 0xd9, 0xff};
REWRITE("RepeatsZZZZZZZZZN::ListGroundDrawn", 0x666020, first_0x666020, (&list_ground_drawn), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0xcf0400[] = {0x6a, 0xff, 0x68, 0x3b, 0x79, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZN::MeshesWithPictures", 0xcf0400, first_0xcf0400, (&meshes_with_pictures), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0x6b64b0[] = {0x6a, 0xff, 0x68, 0x05, 0xef, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZN::MapColour", 0x6b64b0, first_0x6b64b0, (&map_colour), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0xb198b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xdb, 0x14, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZN::HerdFound", 0xb198b0, first_0xb198b0, (&herd_found), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0xb19570[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xac, 0x14, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZN::AnimalGoes", 0xb19570, first_0xb19570, (&animal_goes), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0x916620[] = {0x83, 0xec, 0x30, 0xa1, 0xa0, 0xdb, 0x0e, 0x01, 0x53, 0x56, 0x33, 0xf6, 0x3b, 0xc6};
REWRITE("RepeatsZZZZZZZZZN::LightsReckoned", 0x916620, first_0x916620, (&lights_reckoned), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0xc18df0[] = {0x6a, 0xff, 0x68, 0x9e, 0xfb, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZN::SoundOpened", 0xc18df0, first_0xc18df0, (&sound_opened), &g_repeats_zzzzzzzzzn);
static const uint8_t first_0x4f5530[] = {0x83, 0xec, 0x30, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xd0, 0x05, 0x00, 0x00, 0x85};
REWRITE("RepeatsZZZZZZZZZN::TrackFoundAgain", 0x4f5530, first_0x4f5530, (&track_found_again), &g_repeats_zzzzzzzzzn);
