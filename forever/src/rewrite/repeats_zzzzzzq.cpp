// A group that sees somewhere to go and that stands around something, the options as they are set and as they are read from their file, which way the
// ground under four feet leans, whether a block stands in the way of a thing's shape, a tree of particles laid out, the waters' pictures, an enclosure's
// editor (tested by tools/equiv/tests/repeats_zzzzzzq.inc).
#include "in_place_call.h"
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzq;

constexpr float HALF = 0.5f;
const uint16_t *wide_words(uint32_t address) { return (const uint16_t *)(uintptr_t)address; }
template <class T> T between(T v, T least, T most) {
    v = v < least ? least : v;
    return v > most ? most : v;
}
float between(float v, float least, float most) {   // (as the FPU chooses, of what is no number too)
    const float above = least >= v ? least : v;
    return most > above ? above : most;
}
struct Kept {   // to an object that is known already, for a while
    uint32_t words[5];
    void *object;
    uint8_t is_known;
    Kept(uint32_t table, void *its) {
        in_place::reference_to(words, its);
        words[0] = table, object = its, is_known = 1;
    }
    Kept(const Kept &) = delete;
    ~Kept() { of(0x40f730, words); }
};
struct Shown {   // to an object, for a while, by a maker of its own
    uint32_t words[7];
    Shown(uint32_t maker, void *object) { tell(maker, words, object); }
    Shown(const Shown &) = delete;
    ~Shown() { of(0x40f730, words); }
};
struct ByItself : Text {
    explicit ByItself(uint32_t function) { of(function, this); }
};
struct After : Text {
    After(const Text &first, uint32_t letters) { tell(0x4420e0, (void *)&first, this, wide_words(letters)); }
};
struct Joined : Text {
    Joined(const Text &first, const Text &second) { tell(0x403bb0, (void *)&first, this, &second); }
};
struct Folder {   // where the options are: in the user's folder, by the game's name
    const ByItself game{0x458150}, folder{0x458820};
    const After in_folder{folder, 0xf2dc58};
    const Joined full{in_folder, game};
};
struct Path : After {   // of their file
    explicit Path(const Folder &folder = {}) : After(folder.full, 0xf2dc3c) {}
};
struct Option { uint32_t now, usual, least, most, unknown10; };
enum Options : uint32_t {   // each with what it may be
    FIRST_OPTION = 0x10ed668, WIDE_SCREEN = FIRST_OPTION, HIGH_SCREEN = 0x10ed67c, IN_WINDOW = 0x10ed690, HOW_SMOOTH = 0x10ed6a4, LANGUAGE = 0x10ed6cc, WATER = 0x10ed744, OLD_DETAIL = 0x10ed758, DETAIL = 0x10ed76c,
    MORE_DETAIL = 0x10ed780, SAMPLES = 0x10ed7bc, KEPT_OPTION = 0x10ed80c, MUSIC = 0x10ed860, EFFECTS = 0x10ed874, VOICES = 0x10ed888, SPEED = 0x10eda2c, GAMMA = 0x10eda90, FIRST_SWITCH = 0x10edab8, IS_COMPATIBLE = 0x10edb70, IS_INVERTED = 0x10edb78, IS_SHOWN = 0x10edbb8, IS_ASKED = 0x10edca0
};
Option &option(uint32_t which) { return at<Option>(which); }
template <class T> void chosen(uint32_t which, T v) {
    Option &its = option(which);
    *(T *)&its.now = between(v, *(const T *)&its.least, *(const T *)&its.most);
}
enum : uint32_t { SMOOTHNESS = 0x13d3184, SPEED_NOW = 0x10f45d0, INVERTED_NOW = 0x10f45d4, SHOWN_NOW = 0x1400150, NAME_NOW = 0x12f015c };

// ---- 0x77b820 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *chooser() {   // of where to go
    enum : uint32_t { CHOOSES = 0x1306554 };
    if (!at(CHOOSES)) {
        void *const room = memory(1);
        void *const made = room ? of<void *>(0x76dff0, room) : nullptr;
        at<void *>(CHOOSES) = made;
    }
    return at<void *>(CHOOSES);
}
uint8_t __thiscall somewhere_seen(uint8_t *self, uint8_t *guest) {   // by one of a group: the whole group goes there
    g_repeats_zzzzzzq++;
    enum : uint32_t { MANY = 0x48, MEMBERS = 0x60, DOES = 0x7c, STEP = 0x80, WHO = 0x84, WHERE = 0x98, ENTRANCE = 0xac, GOES_TO = 0x1a4, GOES_IN = 0x1c0, EACH = 0x14 };
    enum : uint32_t { HOLDS = 0x31c, HOLDER = 0x130694c, LIKES = 0x400, RIDES = 0x55c, USED = 0x12f4c64, THEIR_RIDE = 0x55c, MEMBER_ID = 0x130654c, KIND = 0xf6c754, PLACE = 0x80 };
    enum : uint32_t { GOES = 4, LOOKS = 0xb, SAYS = 0xe0, NOWHERE = 0x69 };
    const auto holder = [guest] { return other<HOLDER>(guest, HOLDS); };
    const auto likes = [guest] { return guest ? guest + LIKES : nullptr; };
    const auto is_going = [self](uint32_t does, uint32_t step) { in(self, DOES) = does, in(self, STEP) = step; };
    if (luck() < HALF) {
        void *const thing = of<void *>(0x784700, holder());
        if (uint8_t *const used = thing ? part_in(thing, USED) : nullptr) {
            const Place where = in<Place>(guest, PLACE);
            const uint32_t entrance = tell(0x4bf1f0, used, &where, 0u);
            uint8_t *const its = likes();
            if (tell<uint8_t>(0x76f8f0, chooser(), its, used, entrance, 0u, 0u)) {
                is_going(LOOKS, 1);
                refers_to(self + WHO, guest);
                refers_to(self + WHERE, used);
                in(self, ENTRANCE) = entrance;
                return 1;
            }
        }
    }
    if (other<USED>(guest, RIDES)) return 0;
    const float chance = tell<uint8_t>(0x7837d0, holder(), 8u, ~0u) ? 0.125f : 0.03f;
    if (!(luck() < chance)) return 0;
    uint8_t *const its = likes();
    union { float chance; void *ride; } found = {chance};
    uint32_t entrance;
    const int32_t &many = in<int32_t>(self, MANY);
    if (tell<uint8_t>(0x76f0d0, chooser(), its, &found, &entrance)) {
        void *const ride = found.ride;
        {
            const Shown its_own(0x77a480, ride);
            tell(0x777660, self + GOES_TO, its_own.words);
        }
        in(self, GOES_IN) = entrance;
        is_going(GOES, 0);
        refers_to(self + WHO, guest);
        const int32_t first_many = many;
        in(self, ENTRANCE) = entrance;
        if (first_many > 0)
            for (int32_t i = 0; i < many; i++) {
                const Kept theirs(KIND, ride);
                uint8_t *const member = part_of(in<uint8_t *>(self, MEMBERS) + i * EACH + 4, MEMBER_ID);
                tell(0x777660, inside(member, THEIR_RIDE), theirs.words);
            }
        return 1;
    }
    struct Which { uint8_t *self; int32_t i; };
    for (int32_t i = 0; i < many; i++) {
        if (!(luck() < 0.100000001f)) continue;
        void *const member = tell<void *>(0x773710, self, i);
        if (!member) continue;
        Which which = {self, i};
        call_in_place(in(*(void **)member, SAYS), member, 0x2c, [](uint8_t *area, void *context) {
            of(0x42e030, area + 0x18);
            of(0x42e030, area + 4);
            const Which &its = *(const Which *)context;
            tell(0x773710, its.self, its.i);
            in(area, 0) = NOWHERE;
        }, &which);
    }
    return 0;
}

// ---- 0x47b570 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t options_written() {   // as they are now, then to their file: whether there is one
    g_repeats_zzzzzzq++;
    enum : uint32_t { DEVICE = 0x12f4618, OPENING = 0x10eca08, FORMS = 0x10eca50, FULL = 100 };
    struct Device { uint8_t is_true, is_full; uint16_t unused02; int32_t wide, high, samples; float gamma; };
    if (const Device *const its = at<const Device *>(DEVICE)) {
        chosen(WIDE_SCREEN, its->wide);
        chosen(HIGH_SCREEN, at<const Device *>(DEVICE)->high);
        chosen(IN_WINDOW, (int32_t)!at<const Device *>(DEVICE)->is_full);
        chosen(SAMPLES, at<const Device *>(DEVICE)->samples);
        chosen(GAMMA, at<const Device *>(DEVICE)->gamma);
        at(FIRST_SWITCH) = at<const Device *>(DEVICE)->is_true != 0;
    }
    if (at(HOW_SMOOTH) != ~0u) {
        const uint32_t how = at(SMOOTHNESS) - 1;
        if (how > 2) at(HOW_SMOOTH) = ~0u;
        else ((void(__fastcall *)(uint32_t, uint32_t))0x479630)(3, how);
    }
    at(IS_COMPATIBLE) = 0;
    {
        Text its;
        const Block *const now = of<const Block *>(0x453630, &its);
        text_shared(at<Block>(NAME_NOW), *now);
    }
    const auto in_hundreds = [](Exact loud) { return kept(below(kept(loud * 100.0f + HALF))); };
    const auto loudness = [](uint32_t which) { return ((Exact(__fastcall *)(uint32_t))0x47be20)(which); };
    chosen(MUSIC, in_hundreds(loudness(0)));
    chosen(EFFECTS, in_hundreds(loudness(2)));
    chosen(VOICES, in_hundreds(at<float>(OPENING)));
    at(IS_INVERTED) = at(INVERTED_NOW) != 0;
    chosen(SPEED, at<float>(SPEED_NOW));
    at(IS_SHOWN) = at(SHOWN_NOW) != 0;
    chosen(LANGUAGE, called<int32_t>(0x49c9e0));
    at(IS_ASKED) = 0;
    struct File {
        uint32_t words[4];
        File() {
            const Folder folder;
            const Path path(folder);
            const Bytes name(path.block);
            tell(0xbe5fd0, this, &name, 1u);
        }
        File(const File &) = delete;
        ~File() { of(0xbe4f30, this); }
    } file;
    if (!of<uint8_t>(0xbe40d0, &file)) return 0;
    {
        Text all;
        ((void(__fastcall *)(Text *, uint32_t, uint32_t))0xc1bff0)(&all, 0, FORMS);
        const uint32_t length = all.block->length;
        const char *const letters = letters_of(all.block);
        tell(0xbe4060, &file, letters, length);
        of(0xbe5360, &file);
    }
    return 1;
}

// ---- 0x47aea0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void options_read() {   // from their file, over what is usual; then the game set by them
    g_repeats_zzzzzzq++;
    enum : uint32_t { IS_READ = 0x12f0150, TEXT_OPTIONS = 0x12f0154, TEXT_OPTIONS_END = 0x12f0164, FORMS = 0x10eca50, KEPT_NOW = 0x12f014c };
    at<uint8_t>(IS_READ) = 1;
    Path path;
    if (!is_file(path.block)) {
        const Text other_one(wide_text(wide_words(0xf2dc24)));
        of(0x479850, &path, &other_one);
    }
    const auto usual = [](uint32_t from, uint32_t end) {
        for (uint32_t which = from; which < end; which += sizeof(Option)) option(which).now = option(which).usual;
    };
    usual(FIRST_OPTION, 0x10ed85c);
    usual(MUSIC, FIRST_SWITCH);
    for (uint32_t which = FIRST_SWITCH; which < 0x10edd40; which += 8) at(which) = at<uint8_t>(which + 4) != 0;
    for (uint32_t which = TEXT_OPTIONS; which < TEXT_OPTIONS_END; which += 8) {
        const uint16_t *const its = at<const uint16_t *>(which + 4);
        let_go(at<Block>(which));
        at<Block>(which) = wide_or_none(its);
    }
    char name[0x800];
    for (uint32_t i = 0; i < path.block->length; i++) name[i] = (char)own_letter(path.block, i);
    name[path.block->length] = 0;
    {
        struct { uint32_t words[6]; } read;
        const char *names = name;
        int32_t which = 0;
        ((void(__fastcall *)(void *, uint32_t, int32_t *, const char **, uint32_t, uint32_t))0xc1be20)(&read, 0, &which, &names, 1, FORMS);
    }
    const uint32_t how = at(HOW_SMOOTH);
    at(SMOOTHNESS) = how <= 2 ? how + 1 : 0;
    called<void>(0x860a20);
    if (at(IS_COMPATIBLE)) chosen(WATER, (int32_t)2);
    if (at<Block>(NAME_NOW)->length) of(0x4547b0, &at(NAME_NOW));
    if (at(OLD_DETAIL) != ~0u) {   // (as it was written before)
        chosen(DETAIL, at<int32_t>(OLD_DETAIL));
        chosen(MORE_DETAIL, at(OLD_DETAIL) ? 2 : 0);
        at(OLD_DETAIL) = ~0u;
    }
    const auto share = [](uint32_t which) {
        float v = kept((Exact)at<float>(which) * 0.00999999978f);
        if (v > 1.0f) v = 1;
        return v >= 0.0f ? v : 0.0f;
    };
    const auto loud = [](uint32_t which, float share) { ((void(__fastcall *)(uint32_t, float))0x47c4e0)(which, share); };
    loud(0, share(MUSIC));
    loud(1, share(MUSIC));
    loud(2, share(EFFECTS));
    ((void(__stdcall *)(float))0x475c10)(share(VOICES));
    const uint32_t speed = at(SPEED), is_shown = at(IS_SHOWN);
    at(INVERTED_NOW) = at(IS_INVERTED) != 0;
    at(SPEED_NOW) = speed;
    at(SHOWN_NOW) = is_shown != 0;
    ((void(__fastcall *)(uint32_t))0x49cbe0)(at(LANGUAGE));
    at(KEPT_NOW) = at(KEPT_OPTION);
}

// ---- 0xb494f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall leans_with_ground(uint8_t *self) {   // the ground under its four feet: the more upright of the two halves' normals
    g_repeats_zzzzzzq++;
    enum : uint32_t { MODEL = 0xa8, UP = 0x130, USUAL = 0x10f2ea0, POSE_X = 0x90, POSE_Z = 0x98, BONE = 4, BONE_X = 0x30, BONE_Z = 0x38, LAND_GRID = 0x7c, SQUARES = 90 };
    const auto model = [self] { return in<uint8_t *>(self, MODEL); };
    const auto as_usual = [self] {
        for (uint32_t k = 0; k < 3; k++) in(self, UP + k * 4) = at(USUAL + k * 4);
    };
    if (!model()) return as_usual();
    int32_t bones[4];
    static const char *const NAMES[] = {"bottom01", "bottom02", "bottom03", "bottom04"};
    for (uint32_t k = 0; k < 4; k++) {
        const Text name(wide_text(NAMES[k]));
        bones[k] = ask<int32_t>(model(), BONE, &name, 0u);
    }
    for (const int32_t bone : bones)
        if (bone == -1) return as_usual();
    Place feet[4];
    uint8_t is_lost = 0;
    for (uint32_t k = 0; k < 4; k++) {
        uint8_t *const its = tell<uint8_t *>(0x8619e0, model(), bones[k], &is_lost);
        feet[k].z = in<float>(its, BONE_Z), feet[k].x = in<float>(its, BONE_X);
    }
    if (is_lost) return as_usual();
    const Exact z = in<float>(model(), POSE_Z), x = in<float>(model(), POSE_X);
    for (Place &foot : feet) foot.x = kept(foot.x + x), foot.z = kept(z + foot.z);
    if (!at(LAND)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), (uint32_t)SQUARES, (uint32_t)SQUARES);
    }
    void *const grid = in<void *>(at<void *>(LAND), LAND_GRID);
    struct { uint32_t unknown[3], none; } spot;
    spot.none = NO_NUMBER;
    const auto height = [&](const Place &foot) { return tell<Exact>(0x8f6760, grid, foot.x, foot.z, &spot); };
    auto &[a, b, c, d] = feet;
    a.y = kept(height(a)), b.y = kept(height(b)), c.y = kept(height(c));
    const Exact d_y = height(d);
    const auto upright = [](float &nx, float &ny, float &nz, Exact &exact_x, Exact exact_z) {
        const Exact length = root(exact_x * exact_x + exact_z * exact_z + (Exact)ny * ny);
        if (length == 0) {
            nz = 1;
            return;
        }
        const Exact inverse = 1.0f / length;
        exact_x *= inverse, ny = kept(ny * inverse), nz = kept(exact_z * inverse);
    };
    Place one, other_one;
    {
        const Exact ux = (Exact)b.x - a.x, uy = (Exact)b.y - a.y, uz = (Exact)b.z - a.z, vz = (Exact)c.z - a.z;
        const float vx = kept((Exact)c.x - a.x), vy = kept((Exact)c.y - a.y);
        one.x = kept(vz * uy - vy * uz);
        one.y = kept(uz * vx - vz * ux);
        Exact nx = one.x;
        const Exact nz = vy * ux - uy * vx;
        upright(one.x, one.y, one.z, nx, nz);
        one.x = kept(nx);
    }
    Exact nx;
    {
        const Place p = {kept((Exact)d.x - c.x), kept(d_y - c.y), kept((Exact)d.z - c.z)}, q = {kept((Exact)d.x - b.x), kept(d_y - b.y), kept((Exact)d.z - b.z)};
        nx = (Exact)q.y * p.z - (Exact)q.z * p.y;
        other_one.y = kept((Exact)q.z * p.x - (Exact)p.z * q.x);
        const Exact nz = (Exact)p.y * q.x - (Exact)q.y * p.x;
        upright(other_one.x, other_one.y, other_one.z, nx, nz);
        other_one.x = kept(nx);
    }
    in<Place>(self, UP) = one.y > other_one.y ? one : other_one;
}

// ---- 0x85e7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall stands_in_way(const uint32_t *self, void *thing, uint32_t square, uint32_t place, const float *corners) {   // a block under four corners, in a thing's shape or else over the ground
    g_repeats_zzzzzzq++;
    enum : uint32_t { FLAGS = 4, HAS_NO_SHAPE = 0x100000, SCENE = 0x9c, OTHER_SCENE = 0x94, IS_WHOLE = 8, RAISED = 0x124, MANY_WIDE = 0x10, HEIGHTS = 0x18, STEP_HIGH = 0x1106d08 };
    constexpr float MORE = 0.25f, DEEP = 10000;
    uint8_t *shape = nullptr, *scene = nullptr;
    if (!(in((void *)(uintptr_t)self[0], FLAGS) & HAS_NO_SHAPE)) {
        scene = ask<uint8_t *>(thing, SCENE);
        void *const other_one = ask<void *>(thing, OTHER_SCENE);
        if (scene && other_one) {
            shape = tell<uint8_t *>(0xcdeb10, called<void *>(0x5bd2f0), scene, other_one);
            if (shape && !shape[IS_WHOLE]) shape = nullptr;
        }
    }
    uint32_t along, across;
    tell(0x827530, (void *)self, square, place, &along, &across);
    if (!shape) {
        uint8_t *const kind = (uint8_t *)(uintptr_t)self[0];
        const uint32_t which = in(kind, MANY_WIDE) * across + along;
        const int32_t ground = in(in<void *>(kind, HEIGHTS), which * 0x14 + 4) + self[3];
        Exact highest = corners[1];
        for (uint32_t k = 1; k < 4; k++)
            if (highest < corners[k * 4 + 1]) highest = corners[k * 4 + 1];
        const float steps = kept(highest * at<float>(STEP_HIGH));
        Exact up = steps;
        __asm__("frndint" : "+t"(up));
        if (steps > up) up = up + 1.0f;
        return whole(kept(up)) > ground;
    }
    alignas(16) Matrix pose;
    ((void(__fastcall *)(Matrix *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x85cc50)(&pose, self[0], self[1], self[2], self[3], self[4], self[5]);
    enum : uint32_t { MOST = 0x20, MOST_CORNERS = 0x80 };
    struct alignas(16) Point { float x, y, z, unused; };
    struct Corners { int32_t many; int32_t which[MOST_CORNERS]; };
    struct Solid {   // six points, eight sides and five edges round
        uint32_t many, unused04[3];
        Point points[MOST];
        Corners sides, edges;
        uint32_t unused[2];
    };
    static_assert(sizeof(Solid) == 0x620);
    const Exact raised = in<float>(scene, RAISED);
    Point top[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float *const its = corners + k * 4;
        const auto moved = [](float v, bool is_more) { return kept(is_more ? (Exact)v + MORE : (Exact)v - MORE); };
        top[k].x = moved(its[0], k & 1), top[k].y = kept(its[1] - raised), top[k].z = moved(its[2], k & 2);
    }
    Solid solids[2];
    for (Solid &its : solids) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(its.points, sizeof(Point), MOST, 0x407490);
    static const uint8_t SIDES[] = {0, 2, 1, 3, 4, 5, 5, 2, 3, 3, 2, 0, 3, 0, 4, 4, 0, 1, 4, 1, 5, 5, 1, 2}, EDGES[] = {0, 2, 1, 3, 4, 5, 5, 2, 3, 3, 0, 4, 4, 1, 5}, FROM[2][3] = {{0, 1, 2}, {3, 2, 1}};
    for (uint32_t n = 0; n < 2; n++) {
        Solid &its = solids[n];
        its.many = 6;
        for (uint32_t k = 0; k < 3; k++) {
            const Point &from = top[FROM[n][k]];
            its.points[k].x = from.x, its.points[k].y = from.y, its.points[k].z = from.z;
            its.points[k + 3].x = from.x, its.points[k + 3].y = kept((Exact)from.y - DEEP), its.points[k + 3].z = from.z;
        }
        its.sides.many = sizeof(SIDES), its.edges.many = sizeof(EDGES);
        for (uint32_t k = 0; k < sizeof(SIDES); k++) its.sides.which[k] = SIDES[k];
        for (uint32_t k = 0; k < sizeof(EDGES); k++) its.edges.which[k] = EDGES[k];
    }
    const auto meets = [&](uint32_t how) { return tell<uint8_t>(0xcde1a0, shape, &pose, how, along, across, solids, 2u) != 0; };
    return meets(0) || meets(2);
}

// ---- 0x9bd360 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall branch_laid(uint8_t *self, float x, float y) {   // with all that is under it: how many rows that takes
    g_repeats_zzzzzzq++;
    enum : uint32_t { ABOUT = 0x20, LINES = 0x3c, BUTTON = 0x44, IS_OPEN = 0x48, IS_MARKED = 0x49, UNDER = 0x4c, UNDER_MANY = 0x50, EMITTER = 0x1341524, SORT = 0xa8, MARKED = 0x10eeea4, UNMARKED = 0x10eee90, STEP = 0x1341470 };
    const auto step = [] { return (Exact)at<float>(STEP); };
    const float line_x = kept(step() + x), next_x = kept(step() + step() + x);
    if (other<EMITTER>(self, ABOUT)) {
        const bool is_marked = self[IS_MARKED];
        const uint32_t sort = in(other<EMITTER>(self, ABOUT), SORT);
        tell(0x67b4b0, in<void *>(self, BUTTON), at((is_marked ? MARKED : UNMARKED) + sort * 4), 0u);
    }
    {
        void *const button = in<void *>(self, BUTTON);
        const Exact top = y - step();
        put_and_shown(button, x, top, wide(button) + x, high(button) + top);
    }
    const auto rows_open = [self](uint32_t rows) { tell(0x9bc2d0, self, rows); };
    rows_open(0);
    const int32_t &many = in<int32_t>(self, UNDER_MANY);
    if (!self[IS_OPEN] || many <= 0) return 1;
    uint32_t rows = 0;
    const auto drawn = [&](uint32_t which, const char *name) {
        const Picture picture((uint32_t)(uintptr_t)name);
        tell(0x6b0230, in<void **>(self, LINES)[which], &picture, 0u);
    };
    const auto line_put = [&](uint32_t which, Exact top) {
        void *const line = in<void **>(self, LINES)[which];
        put(line, line_x, top, wide(line) + line_x, high(line) + top);
    };
    for (int32_t i = 0; i < many; i++) {
        const int32_t its = branch_laid(in<uint8_t **>(self, UNDER)[i], next_x, y);
        if (many == 1) {
            rows_open(1);
            drawn(0, "GUI2_ParticleDesigner_TreeHorizontal");
            line_put(0, y - step());
        } else if (i == many - 1) {
            rows_open(rows + 1);
            drawn(rows, "GUI2_ParticleDesigner_TreeCorner");
            line_put(rows, y - step());
        } else {
            rows_open(rows + its);
            drawn(rows, i ? "GUI2_ParticleDesigner_TreeRightT" : "GUI2_ParticleDesigner_TreeDownT");
            line_put(rows, y - step());
            for (int32_t n = 1; n < its; n++) {
                drawn(rows + n, "GUI2_ParticleDesigner_TreeVertical");
                line_put(rows + n, y - (n + 1) * step());
            }
        }
        rows += its;
        y = kept(y - its * step());
    }
    return rows;
}

// ---- 0x77cc80 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall stands_around(uint8_t *self, uint8_t *thing, uint8_t how) {   // a group, before something or where it is: the first at the front, children and others in rows
    g_repeats_zzzzzzq++;
    enum : uint32_t { MANY = 0x48, LEADER = 0x50, DOES = 0xe4, STEP = 0xe8, FRONT = 0xf0, SQUARE = 0x100, FIRST = 0x114, SECOND = 0x128, PLACES = 0x13c, PLACES_MANY = 0x140, SINCE = 0x168, THING = 0x16c, HOW = 0x180, WAITED = 0x184, AHEAD = 0x190 };
    enum : uint32_t { IS_TAKEN = 0x154, ITS_PLACE = 0x80, SORT = 0x120, MEMBER_ID = 0x130654c, IS_THERE = 0x500, LOOKS_AT = 0x4b8, STATE = 0x10, WALKS = 3 };
    constexpr float FULL_TURN = 6.28318548f, WIDEST = 3.79999995f, NEARLY_NONE = 1.17549435e-38f;
    if (in(self, MANY) == 1) return 0;
    void *square;
    Bits ahead;
    if (thing) {
        if (thing[IS_TAKEN]) return 0;
        void *const map = map_kept();
        uint32_t room[4], other_room[4];
        square = tell<void *>(0x71b370, map, tell<const void *>(0x8b0320, thing, room), 0u);
        ahead = *tell<const Bits *>(0x8b0350, thing, other_room);
    } else {
        const Bits here = in<Bits>(of<void *>(0x772b50, self), ITS_PLACE);
        square = tell<void *>(0x71b370, map_kept(), &here, 0u);
    }
    if (!square || of<uint8_t>(0x774520, square)) return 0;
    if (thing) thing[IS_TAKEN] = 1;
    else {   // any way
        static const Place RIGHT = {1, 0, 0}, UPWARDS = {0, 1, 0};
        const Place right = RIGHT, up = UPWARDS;
        Turn turn = UNTURNED;
        tell(0xbed6e0, &turn, &up, &right);
        turn.times = 0;
        tell(0xbeddc0, &turn, kept(luck() * FULL_TURN));
        turn.counted();
        ahead = *(const Bits *)turn.rows[2];
    }
    struct { float x, y, z, more; } middle;
    tell(0x726930, square, &middle);
    in(self, SINCE) = 0;
    refers_to(self + SQUARE, square);
    refers_to(self + THING, thing);
    const Place way = *(const Place *)&ahead;
    in<Bits>(self, AHEAD) = ahead;
    self[HOW] = how;
    in(self, WAITED) = 0;
    const auto off_middle = [&](float by) -> Place { return {kept((Exact)kept((Exact)way.x * by) + middle.x), kept((Exact)middle.y + kept((Exact)way.y * by)), kept((Exact)way.z * by + middle.z)}; };
    in<Place>(self, FRONT) = off_middle(-1.88f);
    refers_to(self + FIRST, of<void *>(0x772b50, self));
    reference(self, SECOND).let_go();
    const int32_t &many = in<int32_t>(self, MANY);
    if (in<int32_t>(self, PLACES_MANY) != many) tell(0x417a20, self + PLACES, many);
    struct alignas(16) Spot { float x, y, z, unused; };
    const auto put_in = [self](int32_t i, const Place &where) {
        Spot &its = in<Spot *>(self, PLACES)[i];
        its.x = where.x, its.y = where.y, its.z = where.z;
    };
    struct List { int32_t many; uint8_t **all; int32_t unknown8; const int32_t *which; int32_t unknown10; };
    struct Lists {
        List *all;
        int32_t many;
        explicit Lists(int32_t count) { tell(0x7752f0, this, count); }
        Lists(const Lists &) = delete;
        ~Lists() {
            if (!all) return;
            int32_t *const room = (int32_t *)all - 1;
            ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0xddcf39)(all, sizeof(List), *room, 0x773670);
            ((void(__cdecl *)(void *))0xbce010)(room);
        }
    } lists(2);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const member = tell<uint8_t *>(0x773710, self, i);
        const uint8_t *const leader = many ? part_of(self + LEADER, MEMBER_ID) : nullptr;
        if (member == leader) put_in(i, off_middle(-1.98000002f));
        else if (const uint8_t sort = member[SORT]; sort <= 2) tell(0x7741e0, &lists.all[sort ? 0 : 1], member, i);
        tell(0x7cd220, member, (uint32_t)STATE, (uint32_t)WALKS);
    }
    Place centre = off_middle(1.10000002f);
    const auto scaled = [](const Place &v, float by) -> Place { return {kept((Exact)v.x * by), kept((Exact)v.y * by), kept((Exact)v.z * by)}; };
    const Place back = scaled(way, 0.349999994f);
    Place aside;   // (across the way ahead)
    {
        constexpr float APART = 0.449999988f;
        const Exact none = (Exact)way.y * 0.0f, x = (Exact)way.x - none;
        const float y = kept((Exact)way.z * 0.0f - (Exact)way.x * 0.0f), z = kept(none - way.z);
        aside = {kept((Exact)z * APART), kept((Exact)y * APART), kept(x * APART)};
    }
    const float squared = kept((Exact)aside.x * aside.x + (Exact)aside.y * aside.y + (Exact)aside.z * aside.z);
    int32_t left = lists.many;
    for (List *list = lists.all; left > 0; list++, left--) {
        Place each = aside;
        const int32_t count = list->many;
        const float as_float = kept(count);
        if (count * root(squared) > WIDEST) {   // nearer to each other, when they are so many
            const Exact by = (Exact)WIDEST / as_float / (root(squared) + NEARLY_NONE);
            each = {kept(aside.x * by), kept(aside.y * by), kept(by * aside.z)};
        }
        const float half = kept((Exact)as_float * HALF);
        if (count <= 0) continue;
        int32_t i = 0;
        do {
            uint8_t *const member = list->all[i];
            member[IS_THERE] = 0;
            reference(member, LOOKS_AT).let_go();
            const Exact off = (Exact)i - half;
            const Place from = {kept(each.x * off), kept(each.y * off), kept(each.z * off)};
            put_in(list->which[i], {kept((Exact)from.x + centre.x), kept((Exact)centre.y + from.y), kept((Exact)centre.z + from.z)});
            i++;
        } while (i < list->many);
        if (list->many > 0) centre = {kept((Exact)centre.x - back.x), kept((Exact)centre.y - back.y), kept((Exact)centre.z - back.z)};
    }
    in(self, DOES) = 4, in(self, STEP) = 1;
    return 1;
}

// ---- 0x4293a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall waters_made(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzzzq++;
    enum : uint32_t { NAMED = 4, STARTS = 0xc, WAVES = 0x20, WAVES_EACH = 0xf0, WAVES_MANY = 4, WHOLE = 0x3f0, TEXTURES = 0x400, SURFACES = 0x40c, SQUARE = 0x418, RIPPLES = 0x420, IS_SET = 0x668, KEEPER = 0x684, LOOKS = 0x688 };
    enum : uint32_t { ITS_KIND = 0x10eca04, OWN = 0x1103b98, KIND_OF = 0x1400128, ONLY = 0x1103b6c, PICTURES = 0x13113f8, TARGETS = 0x13d0e04 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + NAMED, at(ITS_KIND));
    of(0x441030, self + STARTS);
    tables_set(self, {{STARTS, 0xf27c90}, {0, 0xf27c9c}, {NAMED, 0xf27c94}});
    uint8_t *const first = self + WAVES;
    for (uint32_t k = 0; k < WAVES_MANY; k++) of(0x425a60, first + k * WAVES_EACH);
    const auto nothing = [self](uint32_t from, uint32_t end) {
        for (uint32_t k = from; k < end; k += 4) in(self, k) = 0;
    };
    nothing(0x3e0, 0x3ec);
    in<float>(self, WHOLE) = 1;
    nothing(0x3f4, 0x3fc);
    nothing(SURFACES, RIPPLES);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + RIPPLES, 0x10, 0x24, 0x426760, 0x426770);
    self[0x669] = 0, self[0x66a] = 0, self[0x674] = 0;
    nothing(0x66c, 0x674);
    nothing(0x678, KEEPER);
    ::made_known(maker, OWN, KIND_OF, NAMED);
    at<void *>(ONLY) = self;
    {
        void *const keeper = made_new(0x10, 0x426bc0, 0u);
        in<void *>(self, KEEPER) = keeper;
    }
    self[IS_SET] = 1;
    of(0x428fb0, self);
    const uint32_t start = in(self, 0x3e8);
    in(first, 0) = 0;
    in(first, 4) = start;
    tell(0x426f40, self, first);
    for (uint32_t k = 1; k < WAVES_MANY; k++) tell(0x425b80, first + k * WAVES_EACH, first);
    struct Pictures : Found {
        explicit Pictures(const char *name) { tell(0x403f30, this, name, (uint32_t)PICTURES, 1u); }
    } const shiny("EnvMapShiny"), chrome("EnvMapChrome"), water("EnvMapWater");
    in(self, TEXTURES) = (uint32_t)(uintptr_t)shiny.its, in(self, TEXTURES + 4) = (uint32_t)(uintptr_t)chrome.its, in(self, TEXTURES + 8) = (uint32_t)(uintptr_t)water.its;
    int32_t size = 0;
    for (uint32_t k = 0; k < 3; k++) {   // for each a surface as large, to the next power of two
        enum : uint32_t { FRAMES_MANY = 0x30, FRAMES = 0x34, ITS_SIZE = 0x34, DEPTH = 0x20 };
        void *const texture = in<void *>(self, TEXTURES + k * 4);
        void ***const frame = in<uint16_t>(texture, FRAMES_MANY) ? *in<void ****>(texture, FRAMES) : nullptr;
        size = ask<int32_t>(**frame, ITS_SIZE);
        uint32_t bits = 0;
        for (; size > 1 && (int32_t)(1u << (bits & 31)) < size; bits++) {}
        Text name;
        void *made = nullptr;
        if (void *const room = memory(0x44)) {
            name.block = made_by(0xbcfb10, "EnvMap");
            void *const targets = at<void *>(TARGETS), *const device = at<void *>(SCREEN);
            void *const target = tell<void *>(0xbdf160, targets, &name);
            made = tell<void *>(0xbfcf40, room, device, bits, bits, (uint32_t)DEPTH, target, 0u);
        }
        in<void *>(self, SURFACES + k * 4) = made;
    }
    const float half_dot = kept(HALF / (Exact)size);
    void *square = nullptr;
    if (void *const room = memory(0x24)) {
        struct Corner { float x, y; };
        const float before = -half_dot, after = kept((Exact)half_dot + 1.0f);
        const Corner least = {before, before}, most = {after, after};
        square = tell<void *>(0x6a3b60, room, &least, &most, ~0u);
    }
    in<void *>(self, SQUARE) = square;
    in<float>(square, 0x10) = 0, in<float>(square, 0x14) = 1, in<float>(square, 0x18) = 1, in<float>(square, 0x1c) = 0;
    in(self, LOOKS) = 3;
    for (uint32_t k = LOOKS + 4; k < 0x728; k += 4) in<float>(self, k) = 1;
    in(self, 0x6d8) = 0;
    in<float>(self, 0x728) = 32;
    in(self, 0x72c) = 0;
    return self;
}

// ---- 0xb95ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall enclosure_editor_made(uint8_t *self, uint8_t *maker, Block *name, uint32_t how, uint32_t about) {
    g_repeats_zzzzzzq++;
    enum : uint32_t { NAMED = 0xd8, CHOICE = 0xe0, ABOUT = 0xe4, ITEMS = 0xe8, ITEMS_MANY = 0xec, DELETES = 0xf0, SAYS = 0xf4, ITEM_SIZE = 0x20, TOLD = 0x9c, FONT = 0xec, COLOUR = 0xe4 };
    enum : uint32_t { OWN = 0x13d022c, OWN_NAME = 8, ITS_KIND = 0x10ec9e8, KIND_OF = 0x1400128, IS_USED = 0x10f2ad0, DELETE_LOOK = 0x13003e4, LETTERS = 0x12fdef4, BEHIND = 0x12fc0c4, ITS_FONT = 0x1304744, WHITE = 0x12fec4c, HEARS = 0x13d05e0, ENCLOSURE = 0x13d05fc, BEGINS = 0xf8 };
    constexpr float LEFT_MOST = 20, TOP = 50;
    {
        Text own_name;
        if (name) {   // (after whose it is)
            const uint8_t *const its = at<const uint8_t *>(OWN);
            const char *const scope = *(const char *const *)(its + OWN_NAME);
            const Text first(scope ? wide_text(scope) : no_wide_text());
            struct WithMark : Text {
                explicit WithMark(const Text &first) { tell(0x403be0, (void *)&first, this, words(0xf2738c)); }
            } const marked(first);
            struct Joined : Text {
                Joined(const Text &first, const Block *second) { tell(0x403bb0, (void *)&first, this, second); }
            } const full(marked, name);
            text_shared(*name, full.block);
        } else tell(0x41c740, &own_name, at(OWN));
        void *const its = maker ? maker : at<uint8_t *>(OWN);
        tell(0x63b780, self, its, name ? name : &own_name.block, how);
    }
    tell(0xcd2b30, self + NAMED, at(ITS_KIND));
    tables_set(self, {{0, 0xf9c988}, {4, 0xf9c974}, {NAMED, 0xf9c96c}});
    const auto made_named = [self](uint32_t slot, uint32_t size, const char *called_so, auto makes) {
        Text its, full;
        void *made = nullptr;
        if (void *const room = memory(size)) {
            its.block = wide_text(called_so);
            const void *const full_name = tell<const void *>(0x6a39d0, &full, &its, self, at(OWN));
            made = makes(room, full_name);
        }
        in<void *>(self, slot) = made;
    };
    made_named(CHOICE, 0x160, "Editor", [](void *room, const void *full) { return tell<void *>(0xb94fd0, room, 0u, full, 0u); });
    in(self, ABOUT) = about;
    in(self, ITEMS) = 0, in(self, ITEMS_MANY) = 0;
    made_named(DELETES, 0x13c, "Delete", [](void *room, const void *full) { return tell<void *>(0x67be80, room, 0u, full, 0x20dbb3fu, 0xbu); });
    {
        void *const says = made_new(0x118, 0x6ab2a0, 0u, 0u, 8u);
        in<void *>(self, SAYS) = says;
    }
    ::made_known(maker, OWN, KIND_OF, NAMED);
    at(IS_USED) = 1;
    const auto deletes = [self] { return in<uint8_t *>(self, DELETES); };
    const auto says = [self] { return in<uint8_t *>(self, SAYS); };
    {
        struct Named : Found {
            const void *found;
            explicit Named(const char *name) { found = tell<const void *>(0x4040f0, this, name, (uint32_t)TEXTS, 1u); }
        } const tells("EnclosureDeleteTool_TT");
        tell(0xbd14e0, deletes() + TOLD, tells.found);
    }
    tell(0x67b4b0, deletes(), (uint32_t)DELETE_LOOK, 0u);
    tell(0x67a7a0, deletes(), 1u);
    {
        const uint32_t letters = at(LETTERS), behind = at(BEHIND);
        tell(0x67b710, deletes(), letters, letters, behind, behind, behind, letters, 1u);
    }
    tell(0x6b1330, says(), 7u, self);
    tell(0x4d7e70, says(), words(0xf264ad));
    tell(0xbd14e0, says() + FONT, (uint32_t)ITS_FONT);
    {
        const uint32_t white = at(WHITE);
        in(says(), COLOUR) = white, in(says(), COLOUR + 4) = white;
    }
    struct { uint32_t table; void *its; } const hears = {0xf9c94c, self};
    if (!at(HEARS)) {
        void *const room = memory(0xc);
        void *const made = room ? of<void *>(0xba5e40, room) : nullptr;
        at<void *>(HEARS) = made;
    }
    tell(0xba4dd0, at<void *>(HEARS), &hears);
    float x = LEFT_MOST;
    const auto beside = [&](auto window) {
        void *const its = window();
        const Rect where = {x, TOP, kept(wide(its) + x), kept(high(its) + TOP)};
        tell(0x6b1640, its, 6u, self, &where);
        x = kept(wide(window()) + x);
    };
    const auto item = [self](int32_t i) { return in<uint8_t *>(self, ITEMS) + i * ITEM_SIZE; };
    for (int32_t i = 0; i < in<int32_t>(self, ITEMS_MANY); i++) beside([&] { return in<void *>(item(i), 0); });
    beside(deletes);
    {
        const Rect where = {LEFT_MOST, 0, kept((Exact)x - LEFT_MOST + LEFT_MOST), 32};
        tell(0x6afaf0, says(), &where);
    }
    {
        const Exact left = in<float>(self, X0), top = in<float>(self, Y0);
        put(self, left, top, left + x, top + 100.0f);
    }
    tell(0x67a580, in<void *>(item(0), 0), 1u);
    tell(0xb94bd0, in<void *>(self, CHOICE), other<ENCLOSURE>(item(0), 4));
    ask(in<void *>(self, CHOICE), BEGINS);
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x77b820[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x06, 0x1a, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZQ::SomewhereSeen", 0x77b820, first_0x77b820, (&somewhere_seen), &g_repeats_zzzzzzq);
static const uint8_t first_0x47b570[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd8, 0xda, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZZQ::OptionsWritten", 0x47b570, first_0x47b570, (&options_written), &g_repeats_zzzzzzq);
static const uint8_t first_0x47aea0[] = {0x6a, 0xff, 0x68, 0x77, 0xda, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZQ::OptionsRead", 0x47aea0, first_0x47aea0, (&options_read), &g_repeats_zzzzzzq);
static const uint8_t first_0xb494f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x87, 0x4c, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZQ::LeansWithGround", 0xb494f0, first_0xb494f0, (&leans_with_ground), &g_repeats_zzzzzzq);
static const uint8_t first_0x85e7b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x0d, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZQ::StandsInWay", 0x85e7b0, first_0x85e7b0, (&stands_in_way), &g_repeats_zzzzzzq);
static const uint8_t first_0x9bd360[] = {0x6a, 0xff, 0x68, 0xcb, 0x31, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZQ::BranchLaid", 0x9bd360, first_0x9bd360, (&branch_laid), &g_repeats_zzzzzzq);
static const uint8_t first_0x77cc80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x67, 0x1a, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZQ::StandsAround", 0x77cc80, first_0x77cc80, (&stands_around), &g_repeats_zzzzzzq);
static const uint8_t first_0x4293a0[] = {0x6a, 0xff, 0x68, 0x54, 0x7a, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZQ::WatersMade", 0x4293a0, first_0x4293a0, (&waters_made), &g_repeats_zzzzzzq);
static const uint8_t first_0xb95ad0[] = {0x6a, 0xff, 0x68, 0x26, 0xa1, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZQ::EnclosureEditorMade", 0xb95ad0, first_0xb95ad0, (&enclosure_editor_made), &g_repeats_zzzzzzq);
