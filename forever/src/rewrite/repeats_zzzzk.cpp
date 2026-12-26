// More functions that ask what a thing refers to: a coaster's trains told of its robot arm, prices and layouts of keys listed, sounds and
// lights begun, people's queues left, worlds and tracks ended.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzk;

enum : uint32_t { PARK = 0x12f4e4c, NO_REFERENCE = 0xf26ae0 };

template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void freed_at(void *self, uint32_t offset) {
    if (void *const room = in<void *>(self, offset)) {
        freed(room);
        in(self, offset) = 0;
    }
}
template <class T> void added_letters(Block &text, const T *from) {   // (as they are counted first)
    uint32_t many = 0;
    while (from[many]) many++;
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = sizeof(T) == 1 ? (uint8_t)from[i] : (uint16_t)from[i];
    to[i] = 0;
    text->length += many;
}
Block *said_with(const Text &what, Text &to, const char *more) { return joined(what.block, &to.block, more); }   // (and that after it)
void emptied(void *library, uint32_t place) {   // it is not looked in any more
    Source none;
    void *const its = of<void *>(0xbd9ad0, &none);
    looks_in(library, place, its);
}
void in_front_of(Node *end, Node *node) {   // the last in a list from here on
    node->prev = end->prev;
    end->prev->next = node;
    node->next = end;
    end->prev = node;
}
struct Kept {   // a reference to be given
    uint32_t words[5];
    explicit Kept(void *what) { in_place::reference_to(words, what); }
    ~Kept() { of(0x40f730, words); }
};

// ---- 0x4ad2f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall ride_opened(uint8_t *self, int32_t how) {   // a robot arm tells every other one like it that it is open
    g_repeats_zzzzk++;
    enum : uint32_t { HOW = 0x70, DESIGN = 0x3a8, COUNTS = 0x364, MANY = 0xc8, TESTS = 2, KIND_NAME = 0xb8, HEARS = 0x108, TELLS = 0x49c4a0, RIDES = 0x64, SHOP = 0x12f51b4, NOTHING = 0xf2651c };
    enum News : uint32_t { OF_ITSELF = 0xcb, OF_OTHER_KIND = 0xcc, OF_SAME_KIND = 0xd0 };
    const int32_t before = in<int32_t>(self, HOW);
    const uint8_t went = tell<uint8_t>(0x52f560, self, how);
    if (before == how || in(self, HOW) != TESTS) return went;
    const auto pieces = [self] {
        uint8_t *const design = in<uint8_t *>(self, DESIGN);
        return in<int32_t>(of<uint8_t>(0xbb5120, design) ? in<void *>(design, 0) : in<void *>(design, 0x18), MANY);
    };
    for (int32_t i = 0; i < pieces(); i++) in<uint32_t *>(self, COUNTS)[i] = 0;
    const auto is_robot_arm = [](uint8_t *ride) {
        uint8_t *const kind = of<uint8_t *>(0x4c02f0, ride);
        const Text name(wide_text("RobotArm"));
        return tell<int32_t>(0xbce970, kind + KIND_NAME, &name) == 0;
    };
    struct Said { uint32_t what; void *about, *from; };
    const auto told = [](uint8_t *ride, uint32_t what, void *about, void *from) {
        Said news = {what, about, from};
        call_in_place(TELLS, ride + HEARS, 0x2c, [](uint8_t *area, void *context) {
            const Said &its = *(const Said *)context;
            in_place::reference_to((uint32_t *)(area + 0x18), its.from);
            in_place::reference_to((uint32_t *)(area + 4), its.about);
            in(area, 0) = its.what;
        }, &news);
    };
    if (!is_robot_arm(self)) return went;
    told(self, OF_ITSELF, self, self);
    const Node *const first = in<Node *>(at<void *>(PARK), RIDES);
    for (uint8_t *ride = first->next ? (uint8_t *)first->value : nullptr; ride; ride = of<uint8_t *>(0x4bf970, ride)) {
        if (ride == self || !(called<float>(0x475180) > at<const float>(NOTHING)) || !part_in(ride, SHOP)) continue;
        const bool is_same = is_robot_arm(ride);
        told(ride, is_same ? OF_SAME_KIND : OF_OTHER_KIND, ride, self);
    }
    return went;
}

// ---- 0xa5e120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall scenery_named(uint8_t *self, Block *to) {   // the set that is chosen: its name, and its picture shown
    g_repeats_zzzzk++;
    enum : uint32_t { SETS = 0x134297c, CHOSEN = 0x114, SHOWN = 0x118, NAMES = 0x6c, NO_NAME = 0x13037fc };
    const auto sets = [] { return at<void *>(SETS) ? at<void *>(SETS) : called<void *>(0xa5de40); };
    Text says(no_wide_text());
    if (in<int32_t>(self, CHOSEN) < of<int32_t>(0xa5b900, sets())) {
        const uint32_t which = tell(0xa5b920, sets(), in(self, CHOSEN));
        {
            sets();
            Text name;
            text_shared(says.block, *((Block *(__fastcall *)(Block *, uint32_t))0xa5c260)(&name.block, which));
        }
        added_letters(says.block, "  ");
        {
            Text name;
            const uint32_t its = in<uint32_t *>(sets(), NAMES)[which];
            added(says.block, *((Block *(__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&name.block, its, 0));
        }
        of(0x6afc20, in<void *>(self, SHOWN));
        sets();
        Found picture;
        void *const its = ((void *(__fastcall *)(Found *, uint32_t))0xa5c8a0)(&picture, which);
        tell(0x6b0230, in<void *>(self, SHOWN), its, 0u);
    } else {
        of(0x6b0990, in<void *>(self, SHOWN));
        if (!in(self, CHOSEN)) {
            const uint16_t *const none = at<const uint16_t *>(NO_NAME);
            let_go(says.handed_over());
            says.block = wide_or_none(none);
        }
    }
    *to = says.shared();
    return to;
}

// ---- 0x4c0db0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall name_not_used(uint8_t *self, Block *to) {   // a ride's kind and the first number that no other has
    g_repeats_zzzzk++;
    enum : uint32_t { KIND = 0xa8, KIND_NAME = 4 };
    int32_t number = tell<int32_t>(0x4cdae0, at<void *>(PARK), in(self, KIND));
    Text name(no_wide_text());
    do {
        char letters[0x20];
        print(letters, "%d", number);
        const Text its_number(wide_text(letters)), space(wide_text(" "));
        Text start, whole;
        const Block *const kind = ((Block *(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&start.block, in<const uint16_t *>(in<void *>(self, KIND), KIND_NAME), &space.block);
        text_shared(name.block, *joined(*kind, &whole.block, its_number.block));
        number++;
    } while (tell<uint8_t>(0x4cdb30, at<void *>(PARK), &name));
    *to = name.shared();
    return to;
}

// ---- 0x496130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall thing_file_opened(uint8_t *self, const Block *path) {   // read in the background; the demo's when there is no such file
    g_repeats_zzzzk++;
    enum : uint32_t { PATH = 0x28, IS_READ = 0x2c, READER = 0x34, FILE = 0x38, LIBRARY = 0x70, READING = 0xa8, STYLES = 0x1342788, ANIMATED = 0x13412dc, DEMO_LETTERS = 4 };
    static const uint32_t TABLES[][2] = {{0, 0xf2ea3c}, {0x20, 0xf2ea34}, {0x24, 0xf2ea30}};
    of(0xc21020, self);
    tables_set(self, TABLES);
    in<Block>(self, PATH) = *path;
    (*path)->holders++;
    in<void *>(self, READER) = self + 0x20;
    of(0xbdbd90, self + FILE);
    of(0xbdbd90, self + LIBRARY);
    tell(0xbe79b0, self + READING, 0x495c10u, 0u);
    in(self, 0xb4) = in(self, 0xb8) = 0;
    in(self, 0xbc) = 1;
    in(self, 0xc0) = in(self, 0xc4) = in(self, 0xc8) = 0;
    tell(0xbe8230, called<void *>(0x496040), self + PATH, self);
    {
        const FilesHeld held;
        const auto is_there = [](const Block *file) { return of<uint8_t>(0xbdac20, (void *)file) != 0; };
        const auto read = [self](const Block *file) {
            Source source;
            looks_in(self + FILE, 0, (void *)call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&source, (uint32_t)(uintptr_t)file, sizeof(Source), source_given, self + LIBRARY));
        };
        const auto is_demos = [path] {
            const uint32_t many = (*path)->length;
            if (many <= DEMO_LETTERS) return false;
            Text end;
            Block &its = *tell<Block *>(0xbd0e90, (void *)path, &end, many - DEMO_LETTERS, -1);
            if (its->room <= its->length || its->bytes[its->length]) {
                tell(0xbd02b0, &its, its->length);
                its->bytes[its->length] = 0;
            }
            return ((int32_t(__cdecl *)(const char *, const char *))0xde22df)(its->bytes, "Demo") == 0;
        };
        if (is_there(path)) read(path);
        else if (is_demos()) {
            Text start;
            tell(0xbd0e90, (void *)path, &start, 0u, (*path)->length - DEMO_LETTERS);
            if (is_there(&start.block)) read(&start.block);
        }
        uint8_t *const library = self + LIBRARY;
        looks_in(library, 0, self + FILE);
        looks_in_games_own(library, 1);
        looks_in(library, 2, called<void *>(0x454800));
        {
            Source styles;
            looks_in(library, 3, tell<void *>(0x495bf0, at<void *>(STYLES), &styles));
        }
        {
            Source animated;
            looks_in(library, 4, tell<void *>(0x982a10, at<void *>(ANIMATED), &animated));
        }
        Source none;
        looks_in(library, 5, (void *)call_in_place_fast(0xbdaa50, (uint32_t)(uintptr_t)&none, (uint32_t)(uintptr_t)"nullbmp", sizeof(Source), [](uint8_t *area, void *) { of(0xbd9ad0, area); }, nullptr));
    }
    ask(self + FILE, 4, self + IS_READ);
    return self;
}

// ---- 0x73acd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_ended(uint8_t *self) {
    g_repeats_zzzzk++;
    enum : uint32_t { ALL = 0x1306450, IN_LIST = 0x15c, IS_KNOWN = 0x2c, IS_LIT = 0x168, SHOWN = 0x40, IS_SHOWN = 0xcc, LIBRARY = 0xc4, MODEL = 0xc8, SEATS = 0xd0, SEATS_MANY = 7, NAME = 0xc0, PLACES = 4 };
    static const uint32_t TABLES[][2] = {{0, 0xf6ab68}, {4, 0xf6ab64}, {0x40, 0xf6ab4c}, {0xb0, 0xf6ab44}, {0xbc, 0xf6ab24}};
    tables_set(self, TABLES);
    unlink(&in<Node>(self, IN_LIST));
    if (in(self, IS_SHOWN)) of(0x981350, self + SHOWN);
    if (self[IS_KNOWN] & 1) {
        if (!at<uint32_t *>(ALL)) {
            uint32_t *const all = (uint32_t *)memory(0xc);
            if (all) all[0] = all[1] = all[2] = 0;
            at<uint32_t *>(ALL) = all;
        }
        tell(0x739ad0, at<void *>(ALL), self);
    }
    if (self[IS_LIT]) of(0x7382c0, self);
    if (in(self, LIBRARY)) {
        if (void *const model = in<void *>(self, MODEL)) ask(model, 4, 1u);
        {
            const FilesHeld held;
            for (uint32_t place = PLACES; place--;) emptied(in<void *>(self, LIBRARY), place);
        }
        deleted(in<void *>(self, LIBRARY));
    }
    of(0xbe88b0, self + 0x174);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + SEATS, 0x14, SEATS_MANY, 0x40f730);
    let_go(in<Block>(self, NAME));
    of(0xcd2b50, self + 0xb0);
    of(0x981fd0, self + SHOWN);
    of(0x800940, self);
}

// ---- 0xa533a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall unlockable_shown(uint8_t *self, int32_t which, uint8_t is_told) {   // how far one of the things to unlock is
    g_repeats_zzzzk++;
    enum : uint32_t { KINDS = 0xc, ANIMATED = 0x13412dc, BY_NAME = 0x44, STATE = 0x1c, HOW_FAR = 0xbc };
    struct Kind { uint32_t how, unknown4; };
    struct ByName { const char **names; uint32_t unknown4; uint8_t **each; uint32_t unknownc[2]; int32_t many; };
    float how_far = 0;
    switch (in<Kind *>(self, KINDS)[which].how) {
        case 3: how_far = 33; break;
        case 4: how_far = 66; break;
        case 5: how_far = 100; break;
    }
    Text name;
    {
        Text start;
        said_with(*tell<Text *>(0xa51d60, self, &start, which + 1), name, "_Unlockable");
    }
    Block &its = name.block;
    if (its->room <= its->length || its->wide[its->length]) {
        room_for(its, its->length);
        its->wide[its->length] = 0;
    }
    room_for(its, (its->length + 1) * 3);   // (the same in bytes is kept after it)
    const uint32_t many = its->length;
    char *const bytes = (char *)(its->wide + many + 1);
    uint32_t i = 0;
    for (; i < many && its->wide[i]; i++) bytes[i] = (char)its->wide[i];
    bytes[i] = 0;
    const char *const letters = (const char *)(its->wide + its->length + 1);
    const ByName &all = *(const ByName *)(at<uint8_t *>(ANIMATED) + BY_NAME);
    int32_t place, before;
    if (!((uint8_t(__fastcall *)(const char *const *, const char **, int32_t, int32_t *, int32_t *))0x982c70)(&letters, all.names, all.many, &place, &before)) return;
    uint8_t *const *const row = all.each + place;
    if (!row || !*row) return;
    uint8_t *const state = in<uint8_t *>(*row, STATE);
    if (!state) return;
    const float was = in<float>(state, HOW_FAR);
    in<float>(state, HOW_FAR) = how_far;
    if (is_told && was < how_far) tell(0x9839d0, *row, was, how_far);
}

// ---- 0x54f670 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_begun(uint8_t *self, uint32_t what, uint8_t is_wanted, uint32_t where) {   // by one that is free, or a new one, or the oldest when it matters
    g_repeats_zzzzk++;
    enum : uint32_t { ALL = 0x78, BY_AGE = 0x88, SOUND = 0x12f52bc, HOW = 0x40, IS_BUSY = 1, STARTED = 0x44, STATE = 0x74, MOST = 0x10ee890 };
    const auto its_sound = [](const Node *node) { return ((Reference *)node->value)->its<SOUND>(); };
    uint8_t *sound = nullptr;
    int32_t many = 0;
    for (const Node *node = in<Node *>(self, ALL); node && node->next; node = node->next) {
        uint8_t *const its = its_sound(node);
        if (!its || its[HOW] & IS_BUSY) continue;
        sound = its;
        break;
    }
    if (!sound) {
        for (const Node *node = in<Node *>(self, ALL); node && node->next; node = node->next) many++;
        if (many < at<int32_t>(MOST)) {
            sound = (uint8_t *)made_in(0x78, 0x54b420, 0u, 0u, 0u);
            made_known(sound);
            Node *const node = (Node *)memory(sizeof(Node));
            if (node) node->value = made_in(sizeof(Reference), 0x54d6f0, sound);
            in_front_of(in<Node *>(self, ALL), node);
        } else {
            if (!is_wanted) return;
            Node *const last = in<Node *>(self, BY_AGE);
            sound = its_sound(last->prev ? last : nullptr);
            of(0x548c40, sound);
            in(sound, HOW) &= ~3u;
            in(sound, STATE) = ~0u;
            in(sound, STARTED) = 0;
        }
    }
    tell(0x54ed80, sound, what, where);
}

// ---- 0x8f8f10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall ground_looks_made(uint8_t *self) {   // what the ground can look like, from its files, told to the one who draws it
    g_repeats_zzzzk++;
    struct Looks { uint8_t *each; uint32_t room; int32_t last; };
    struct Look { uint32_t unknown[2]; uint8_t *its; uint32_t unknownc[4]; };
    static_assert(sizeof(Look) == 0x1c);
    struct Reads { uint32_t table, its_table; void *library; void *all, *last; uint8_t is_cliff; };
    struct Ground { uint32_t colour, one, other, more; uint8_t is_odd, unknown11[3]; };
    enum : uint32_t { GROUNDS = 0x1311614, CLIFFS = 0x131161c, TABLE = 0xf7cda0, ITS_TABLE = 0xf7cdb0 };
    Looks &grounds = in<Looks>(self, 0x38), &cliffs = in<Looks>(self, 0x44);
    of(0xbdbd90, self);
    grounds = cliffs = {nullptr, 0, -1};
    {
        const FilesHeld held;
        uint32_t place = 0;
        static const char *const FILES[] = {"Terrain\\RCT3\\Terrain_RCT3", "Terrain\\CT\\Terrain_CT"};
        for (const char *const file : FILES) {
            const Text path(made_by(0xbcfb10, file));
            if (!of<uint8_t>(0xbdac20, (void *)&path)) continue;
            Source source;
            void *const its = source_in(source, path, self);
            looks_in(self, place++, its);
        }
        looks_in_games_own(self, place);
    }
    Reads reads = {TABLE, ITS_TABLE, self, &grounds, &grounds.last, 0};
    tell(0xbd9a90, self, &reads);
    Reads reads_cliffs = {TABLE, ITS_TABLE, self, &cliffs, &cliffs.last, 1};
    tell(0xbd9a90, self, &reads_cliffs);
    const auto each = [](const Looks &all, uint32_t to, bool is_ground) {
        for (int32_t i = 0; i <= all.last; i++) {
            const uint8_t *const its = ((const Look *)all.each)[i].its;
            if (!its) continue;
            const auto one = [&]() -> Ground & { return at<Ground *>(to)[(uint8_t)i]; };
            one().colour = in((void *)its, 0x14);
            one().one = in((void *)its, 0x28);
            one().other = in((void *)its, 0x2c);
            if (!is_ground) continue;
            one().more = in((void *)its, 0x20);
            one().is_odd = in((void *)its, 0x10) >> 1 & 1;
        }
    };
    ((void(__fastcall *)(uint8_t))0x8cb6f0)((uint8_t)(grounds.last + 1));
    each(grounds, GROUNDS, true);
    ((void(__fastcall *)(uint8_t))0x8cb700)((uint8_t)(cliffs.last + 1));
    each(cliffs, CLIFFS, false);
    return self;
}

// ---- 0x4df1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall place_said(uint8_t *self, Block *to) {   // of a station, an entrance or an exit: the ride, what it is and its number
    g_repeats_zzzzk++;
    enum : uint32_t { WHOSE = 0x34, TRACKED_RIDE = 0x12f4b54, KIND = 0x250, NUMBER = 0x24c, ENTRANCE = 0x12fb858, EXIT = 0x1301208 };
    if (!other<TRACKED_RIDE>(self, WHOSE)) {
        *to = wide_text("");
        return to;
    }
    Text says;
    said_with(*of<const Text *>(0x4c0850, other<TRACKED_RIDE>(self, WHOSE)), says, "\\");
    switch (in(self, KIND)) {
        case 0: added_letters(says.block, at<const uint16_t *>(ENTRANCE)); break;
        case 1: added_letters(says.block, at<const uint16_t *>(EXIT)); break;
    }
    added_letters(says.block, "\\");
    {
        Text number;
        added(says.block, *numbered(&number.block, in<int32_t>(self, NUMBER) + 1));
    }
    *to = says.shared();
    return to;
}

// ---- 0xa364a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall needs_shown(uint8_t *self, uint8_t *all) {   // up to six of them, each said to be how good it is
    g_repeats_zzzzk++;
    enum : uint32_t { MOST = 6, SHOWN = 0xd8, KNOWN = 0xf0, MANY = 0x108, OF = 0xd4, HOW = 0x54, WHAT = 0x58, WORSE = 5, ITS_MANY = 0x5c, ITS_EACH = 0x60, PICTURES = 0x13428a0, WORDS = 0x10ef154 };
    struct Need { uint8_t *picture; const uint16_t *name; uint32_t shape; };
    if (in<int32_t>(all, ITS_MANY) > (int32_t)MOST) return false;
    uint8_t *found[MOST];
    int32_t many = 0;
    for (int32_t i = 0; i < in<int32_t>(all, ITS_MANY); i++) {
        const uint32_t its = in<uint32_t *>(all, ITS_EACH)[i];
        bool is_shown = false;
        for (int32_t k = 0; k < in<int32_t>(self, MANY); k++) is_shown |= in(self, KNOWN + k * 4) == its;
        for (int32_t k = 0; k < many; k++) is_shown |= in(found[k], WHAT) == its;
        if (is_shown) continue;
        uint8_t *const need = tell<uint8_t *>(0x591e60, in<void *>(self, OF), its);
        const int32_t how = in<int32_t>(need, HOW);
        if (how > 0 && how < (int32_t)WORSE) found[many++] = need;
    }
    if (in<int32_t>(self, MANY) + many > (int32_t)MOST) return false;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const its = found[i];
        const auto need = [its] { return in<const Need *>(its, WHAT); };
        in(self, KNOWN + (in(self, MANY) + i) * 4) = in(its, WHAT);
        void *shown = memory(0xd4);
        {
            Text picture;
            if (shown) shown = tell<void *>(0x6af7e0, shown, 0u, tell(0x6a39d0, &picture, need()->picture + 0x40, self, at(PICTURES)));
        }
        tell(0x6b01e0, shown, need()->shape, 0u);
        {
            const Text name(wide_or_none(need()->name));
            Text start, whole;
            const Text &so_far = *(const Text *)said_with(name, start, " : ");
            tell(0x6ae070, shown, tell(0x4420e0, (void *)&so_far, &whole, in<const uint16_t *>(at<void *const[]>(WORDS)[in(its, HOW)], 8)));
        }
        tell(0x6b1330, shown, 6u, self);
        in<void *>(self, SHOWN + (in(self, MANY) + i) * 4) = shown;
    }
    in(self, MANY) += many;
    return true;
}

// ---- 0x979220 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall skinned_ones_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // people and animals, by what they are made of
    g_repeats_zzzzk++;
    enum : uint32_t { SETTINGS = 0x12f018c, CARD = 0x24, HAS_BIAS = 2, SET_STATE = 0xa4, BIAS = 5, FRAME = 0x14002e8, MOST_BONES = 0xc, LOOK = 0x1c, POINTS = 0x54, CORNERS = 0x58, SHADER = 0x74 };
    struct Look {
        uint32_t skin, bones, is[3], texture;
        uint8_t is_clear, is_moved, is_by_card, unknown1b;
        int32_t how;
        uint32_t mesh, more, drawn_by, unknown2c, is2[2];
        bool operator==(const Look &other) const {   // (the mesh may be another)
            return skin == other.skin && bones == other.bones && is[0] == other.is[0] && is[1] == other.is[1] && is[2] == other.is[2] && texture == other.texture && is_clear == other.is_clear && is_moved == other.is_moved && is_by_card == other.is_by_card && how == other.how && more == other.more && drawn_by == other.drawn_by && is2[0] == other.is2[0] && is2[1] == other.is2[1];
        }
    };
    static_assert(sizeof(Look) == 0x38);
    struct Mesh { uint32_t unknown0, skin, bones, unknownc[2], drawn_by; int32_t points, corners; };
    const auto biased = [](uint32_t how) {
        if (in<uint8_t *>(at<void *>(SETTINGS), CARD)[HAS_BIAS]) ask(at<void *>(SCREEN), SET_STATE, (uint32_t)BIAS, how);
    };
    const Timed timed(0x133f708);
    biased(2);
    in(self, 0x10) = at(FRAME);
    not_moved();
    Look &shown = in<Look>(self, LOOK);
    const auto nothing = [](Look &look) {
        look.skin = look.bones = look.is[0] = look.is[1] = look.is[2] = look.mesh = look.more = 0;
        look.is_clear = look.is_moved = look.is_by_card = 0;
        look.texture = look.is2[0] = look.is2[1] = ~0u;
        look.how = -1;
        look.drawn_by = 3;
    };
    Look look;
    nothing(shown);
    nothing(look);
    in(self, SHADER) = 0;
    int32_t &points = in<int32_t>(self, POINTS), &corners = in<int32_t>(self, CORNERS);
    points = corners = 0;
    Meshes meshes = {self - 4, all, 0, 0};
    const auto draws = [self, &shown](uint8_t *const *from, int32_t count) { tell(!shown.is_by_card ? 0x978810 : shown.is_moved ? 0x978970 : 0x9788a0, self - 4, from, count); };
    for (; meshes.i < many; meshes.i++) {
        uint8_t *const one = all[meshes.i];
        const Mesh &mesh = *in<const Mesh *>(one, 0x6c);
        look.skin = mesh.skin;
        look.bones = mesh.bones;
        for (uint32_t k = 0; k < 3; k++) look.is[k] = in(one, 0x78 + k * 4);
        look.texture = in(one, 0x84);
        look.is_clear = one[0x88];
        look.is_moved = one[0x89];
        look.mesh = in(one, 0x6c);
        if (look.is_moved) {
            look.is_by_card = mesh.corners <= in<int32_t>(self, MOST_BONES);
            look.how = look.is_by_card;
            if (look.is_by_card) look.mesh = 0;
        } else {
            look.how = in<int32_t>(one, 0x74);
            look.is_by_card = look.how != -1;
        }
        look.more = in(one, 0x90);
        look.drawn_by = mesh.drawn_by;
        look.is2[0] = in(one, 0x98);
        look.is2[1] = in(one, 0x9c);
        const bool is_joined = look.is_by_card && look.is_moved;
        const int32_t its_points = is_joined ? mesh.points : 0, its_corners = is_joined ? mesh.corners : 0;
        if (its_points + points <= MOST_POINTS && its_corners + corners <= MOST_CORNERS && look == shown) {
            points += its_points, corners += its_corners;
            continue;
        }
        meshes.drawn(draws);
        tell(0x978e80, self - 4, &shown, &look);
        shown = look;
        corners = its_corners;
        points = its_points;
    }
    meshes.drawn(draws);
    if (void *const shader = in<void *>(self, SHADER)) {
        of(0xcc2090, shader);
        destroyed(shader);
        in(self, SHADER) = 0;
    }
    of(0x9fcaf0, called<void *>(0x425920));
    view_as_before(1);
    ask(at<void *>(SCREEN), 0xbc, 0u, 0u, 0u);
    biased(3);
}

// ---- 0x9d3d70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall water_ended(uint8_t *self) {
    g_repeats_zzzzk++;
    enum : uint32_t { SHOWN = 0x1341850, GRIDS = 0xc0, GRIDS_MANY = 20, NAMES = 0xa0, NAMES_MANY = 0xa4, PARTS = 0xa8, PARTS_MANY = 0xb8, MIRROR = 0x21c, MIRROR_PART = 0x1341614, LIBRARY = 0x1c };
    static const uint32_t TABLES[][2] = {{0, 0xf84fdc}, {4, 0xf84fd4}, {0xc, 0xf84fd0}};
    struct Cell { uint8_t unknown[0x30]; void *room; uint8_t unknown34[0xc]; };
    struct Grid { Cell *each; uint32_t unknown4[2]; int32_t many; };
    tables_set(self, TABLES);
    if (void *const shown = at<void *>(SHOWN)) {
        ask(shown, 0, 1u);
        at(SHOWN) = 0;
    }
    for (uint32_t i = 0; i < GRIDS_MANY; i++) {
        Grid &grid = in<Grid[GRIDS_MANY]>(self, GRIDS)[i];
        for (int32_t k = 0; k < grid.many; k++) freed(grid.each[k].room);
    }
    for (int32_t i = 0; i < in<int32_t>(self, NAMES_MANY); i++) {
        Block *const name = in<Block **>(self, NAMES)[i];
        if (!name) continue;
        let_go(*name);
        destroyed(name);
    }
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) {
        void *const part = in<void **>(self, PARTS)[i];
        if (!part) continue;
        of(0x9d1370, part);
        destroyed(part);
        in<void **>(self, PARTS)[i] = nullptr;
    }
    deleted(other<MIRROR_PART>(self, MIRROR));
    {
        const FilesHeld held;
        for (uint32_t place = 2; place--;) emptied(self + LIBRARY, place);
    }
    reference_ended(&in(self, MIRROR));
    static const uint32_t ROOMS[] = {0x214, 0x20c, 0x204}, FIRST_ROOMS[] = {0xa0, 0x90, 0x88, 0x7c, 0x70};
    for (const uint32_t room : ROOMS) freed_at(self, room);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + GRIDS, sizeof(Grid), GRIDS_MANY, 0x9d0d90);
    for (uint32_t i = 0; i < 4; i++) freed(in<void *>(self, PARTS + i * 4));
    for (const uint32_t room : FIRST_ROOMS) freed_at(self, room);
    in(self, 0x60) = in(self, 0x54) = 0xf306b8;
    of(0xbd99e0, self + LIBRARY);
    of(0x440ed0, self + 0xc);
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x72cde0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall scenery_put_down(uint8_t *self, uint32_t how) {   // the one that is held, and another of the same is held from here on
    g_repeats_zzzzk++;
    enum : uint32_t { ALL = 0x130625c, SCENERY = 0x130647c, HELD = 0x74, FROM = 0xac, SIGN = 0x88 };
    const auto all = [] { return one_of(ALL, 0xd0, 0x7232c0); };
    if (void *const from = in<void *>(in<void *>(self, FROM), 0xc)) tell(0x82fb30, part_in(from, ATTRACTION), 0u, how);
    void *const object = in<void *>(in<void *>(self, HELD + 4), 0xc);
    if (uint8_t *const held = object ? part_in(object, SCENERY) : nullptr) {
        {
            const Kept its(held);
            tell(0x71d9d0, all(), its.words);
        }
        void *const next = of<void *>(0x73a5e0, tell<void *>(0x71df50, held, how));
        {
            const Kept its(next);
            tell(0x724050, all(), its.words);
        }
        forget(self + HELD);
        refer(self + HELD, of<uint8_t *>(0x805700, next));
    }
    const uint32_t one = self[SIGN], another = self[SIGN + 1];
    tell(0x735a20, called<void *>(0x47dbd0), one, another, one, another);
}

// ---- 0x77a9e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall group_left(uint8_t *self, uint8_t *who) {   // by one of it: another leads it when that was who did, and it ends with the last
    g_repeats_zzzzk++;
    struct Name { uint32_t one, another; };
    struct Member { uint32_t table; Name *who; Node *next, *prev; void *owner; };
    static_assert(sizeof(Member) == 0x14);
    enum : uint32_t { MANY = 0x48, EACH = 0x60, LEADER = 0x4c, GUEST = 0x130654c, OWN_NAME = 0x20, THEIR_NAME = 0x4f0, LEADS = 0x777180 };
    int32_t &many = in<int32_t>(self, MANY);
    const auto members = [self] { return in<Member *>(self, EACH); };
    const Name its = in<Name>(who, OWN_NAME);
    for (int32_t i = 0; i < many; i++) {
        const Name &one = *members()[i].who;
        if (one.one != its.one || one.another != its.another) continue;
        Member *const left = members() + i, *const last = members() + --many;
        refers_as((uint8_t *)left, (uint8_t *)last);
        break;
    }
    if ((many ? part_of(self + LEADER + 4, GUEST) : nullptr) == who) {
        if (many) tell(LEADS, self, part_of((uint8_t *)members() + 4, GUEST));
        else reference(self, LEADER).let_go();
    }
    const Name &group = *in<const Name *>(who, THEIR_NAME);
    if (group.one == in(self, OWN_NAME) && group.another == in(self, OWN_NAME + 4)) tell(0x760790, who, 0u);
    if (!many) ask(self, 0, 1u);
}

// ---- 0xc35a20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Tint {   // (a colour given by its red, green and blue)
    uint32_t its;
    Tint(uint32_t red, uint32_t green, uint32_t blue) { tell(0x402bf0, this, red, green, blue); }
};
void __fastcall log_begun(uint8_t *self) {   // where what is told goes to, if not here
    g_repeats_zzzzk++;
    enum : uint32_t { LIST = 0x134, SCROLLS = 0x18, WHERE = 0x34, ADDS = 0xbc };
    enum Where : uint32_t { TO_FILE, TO_IDE, TO_LIST };
    void *const output = called<void *>(0xc345e0);
    of(0xc63700, in<void *>(self, LIST));
    const auto said = [self](const char *what) {
        Text says;
        void *line = memory(0x110);
        if (line) {
            says.block = wide_text(what);
            const Tint black(0, 0, 0);
            line = tell<void *>(0xc66380, line, &says, black.its, 0u);
        }
        ask(in<void *>(self, LIST), ADDS, line);
    };
    switch (in(output, WHERE)) {
        case TO_FILE: said("Redirecting to file"); break;
        case TO_IDE: said("Redirecting to IDE"); break;
        case TO_LIST: of(0xc32a70, output); break;
    }
    tell(0xc5e410, in<void *>(in<void *>(self, LIST), SCROLLS), 1.0f);
}

// ---- 0x8eb0f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Point { uint32_t x, y, z; };
int32_t __thiscall light_put(uint8_t *self, const Point *from, const Point *to, uint32_t kind, uint8_t is_still, uint8_t is_bright, uint32_t whose, uint8_t is_night) {
    g_repeats_zzzzk++;
    enum : uint32_t { LIGHTS = 0x118, MANY = 0x124, STILL_MANY = 0x128, ORDER = 0x12c, IS_CHANGED = 0x134, MESHES = 0x138, MOVING_MANY = 0x18c, WIDE = 0x110, WIDE_STILL = 0x114, FIRST_MANY = 200 };
    struct Light {
        uint8_t is_used, is_still, is_bright, is_on, is_night, unknown5[3];
        float strength;
        uint32_t since, wide, unknown14[3];
        Point from; uint32_t unknown2c;
        Point to; uint32_t unknown3c[5];
        uint8_t way[0x30], one[0x10], another[0x10];
        uint32_t mesh, unknowna4[2];
        uint8_t is_moving, is_seen, unknownae[2];
        struct { Point low; uint32_t unknownc; Point high; uint32_t unknown1c; } reaches[3];
        Point down; uint32_t unknown11c;
        uint32_t whose, unknown124[3];
    };
    static_assert(sizeof(Light) == 0x130 && offsetof(Light, way) == 0x50 && offsetof(Light, mesh) == 0xa0 && offsetof(Light, reaches) == 0xb0 && offsetof(Light, whose) == 0x120);
    struct Lights { Light *each; int32_t *free; int32_t used, many; };
    Lights &all = in<Lights>(self, LIGHTS);
    if (is_still) in(self, STILL_MANY)++;
    const int32_t before = all.many;
    if (all.used >= all.many) tell(0x8e9330, &all, all.many > 0 ? all.many * 2 : (int32_t)FIRST_MANY);
    const int32_t which = all.free[all.many - all.used - 1];
    const auto light = [&all, which]() -> Light & { return all.each[which]; };
    light().is_used = 1;
    all.used++;
    int32_t *&order = in<int32_t *>(self, ORDER);
    if (in<int32_t>(self, MANY) > before) {
        int32_t *const old = order;
        order = (int32_t *)room_for_many(in(self, MANY) * 4);
        for (int32_t i = 0; i < before; i++) order[i] = old[i];
        for (int32_t i = before; i < in<int32_t>(self, MANY); i++) order[i] = i;
        freed(old);
    }
    const uint32_t place = tell(0x8e90e0, self, kind);
    void *const mesh = in<void **>(self, MESHES)[place];
    light().is_still = is_still;
    light().is_bright = is_bright;
    light().is_on = 1;
    light().is_night = is_night;
    light().strength = 1;
    light().since = 0;
    light().wide = in(self, is_still ? WIDE_STILL : WIDE);
    light().from = *from;
    light().to = *to;
    tell(0x8e6980, self, from, to, light().way, (uint32_t)!is_still);
    tell(0x8e6d20, self, light().way, light().wide, light().one, light().another);
    light().mesh = (uint32_t)(uintptr_t)mesh;
    light().is_seen = 0;
    light().is_moving = !is_still;
    if (!is_still) in(self, MOVING_MANY)++;
    enum : uint32_t { VERY_FAR = 0x4e6e6b28, FAR_BACK = 0xce6e6b28, DOWN = 0xbf800000 };   // (1e9, -1e9, -1)
    for (auto &reach : light().reaches) {
        reach.low = {VERY_FAR, VERY_FAR, VERY_FAR};
        reach.high = {FAR_BACK, FAR_BACK, FAR_BACK};
    }
    light().down = {0, DOWN, 0};
    light().whose = whose;
    tell(0x8ea430, mesh, which);
    self[IS_CHANGED] = 1;
    return which;
}

// ---- 0x69e5a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall keyboards_told(uint8_t *self, void *hears) {   // each of Windows' layouts of keys by its name, those of a language only once
    g_repeats_zzzzk++;
    enum : uint32_t { ALL = 0x18, MANY = 0x1c, LANGUAGE = 0x3ff, NOW = 0xf2633c };
    struct Keyboard { Text name; uint8_t is_now, has_writer, unknown6[2]; uint32_t layout; };
    const auto described = [](uint32_t layout, uint16_t *to, uint32_t many) { return ((uint32_t(__stdcall *)(uint32_t, uint16_t *, uint32_t))0xbb25c0)(layout, to, many); };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const uint32_t layout = in<uint32_t *>(self, ALL)[i];
        Keyboard keyboard;
        keyboard.name.block = no_wide_text();
        Block &name = keyboard.name.block;
        const Text called_so(wide_text("?"));
        {
            const char *const more = tell<uint8_t>(0x69ba20, self, layout, &called_so) ? "*: " : ": ";
            Text start;
            text_shared(name, *said_with(called_so, start, more));
        }
        const uint32_t letters = described(layout, nullptr, 0);
        if (letters) {
            uint16_t *const its = (uint16_t *)room_for_many((letters + 1) * 2);
            described(layout, its, letters + 1);
            its[letters] = 0;
            added_letters(name, its);
            freed(its);
        }
        keyboard.is_now = at<uint32_t(__stdcall *)(uint32_t)>(NOW)(0) == layout;
        keyboard.has_writer = ((uint32_t(__stdcall *)(uint32_t))0xbb2572)(layout) != 0;
        keyboard.layout = layout;
        bool is_first = true;
        for (int32_t k = 0; k < i && is_first; k++) is_first = (in<uint32_t *>(self, ALL)[k] & LANGUAGE) != (layout & LANGUAGE);
        if (letters || keyboard.has_writer || is_first) ask(hears, 0, &keyboard);
    }
}

// ---- 0xb46080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall step_begun(uint8_t *self) {   // of a show: the first, the one after, or the one that it is at
    g_repeats_zzzzk++;
    enum : uint32_t { IS_DONE = 0xac, WHICH = 0x78, STEPS = 0x7c, NEXT = 0x84, STEP = 0x13d0058, STEP_SIZE = 0xd8, STARTS = 0xb7aad0, WHO = 0x28, LOUD = 0x38, SPLASHES = 0x1306c68, TELLS = 0xe0, SPLASH = 0xfd };
    int32_t &which = in<int32_t>(self, WHICH);
    const auto kept = [](void *to, void *step) {
        uint32_t reference[7];
        tell(0xb3a6d0, reference, step);
        tell(0xb37d60, to, reference);
        of(0x40f730, reference);
    };
    const auto steps = [self] { return in<Reference *>(self, STEPS); };
    const auto who = [self] { return ask<void *>(self, WHO); };
    const auto new_step = [] { return made_in(STEP_SIZE, 0xb7cd30, 0u, 0u, 0u); };
    self[IS_DONE] = 0;
    if (which > 0) tell(STARTS, of<void *>(0xb44da0, self), 0u);
    else if (which == 0) {
        kept(self + NEXT, new_step());
        tell(STARTS, steps()[which].its<STEP>(), 0u);
    } else {
        which = 0;
        void *const step = new_step();
        kept(&steps()[which], step);
        tell(0xb7aa10, step, who());
    }
    const auto listed = [] { return called<void *>(0x491140); };
    void *const one = who();
    const int32_t place = tell<int32_t>(0xb9aae0, listed(), one);
    if (place == -1) return;
    uint8_t *const its = tell<uint8_t *>(0xb9c990, listed(), place);
    uint8_t *const how = its ? in<uint8_t *>(its, 0x50) : nullptr;
    if (!how) return;
    const float loud = in<float>(how, 0x50);
    if (!(loud < in<float>(of<void *>(0xb44ef0, self), LOUD))) return;
    if (!at<void *>(SPLASHES)) made_in(0x58, 0x7a70a0, 0u, 0u, 0u);
    void *const hears = of<void *>(0x7a66b0, at<void *>(SPLASHES));
    if (!hears) return;
    call_in_place(in<uint32_t>(in<void *>(hears, 0), TELLS), hears, 0x2c, [](uint8_t *area, void *of_whom) {
        of(0x42e030, area + 0x18);
        void *const its_own = ask<void *>(of_whom, WHO);
        tell(0x40f6e0, area + 4, its_own);
        in(area, 0) = SPLASH;
    }, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4ad2f0[] = {0x6a, 0xff, 0x68, 0xce, 0x14, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::RideOpened", 0x4ad2f0, first_0x4ad2f0, (&ride_opened), &g_repeats_zzzzk);
static const uint8_t first_0xa5e120[] = {0x6a, 0xff, 0x68, 0xe4, 0x2b, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::SceneryNamed", 0xa5e120, first_0xa5e120, (&scenery_named), &g_repeats_zzzzk);
static const uint8_t first_0x4c0db0[] = {0x6a, 0xff, 0x68, 0xa7, 0x2d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::NameNotUsed", 0x4c0db0, first_0x4c0db0, (&name_not_used), &g_repeats_zzzzk);
static const uint8_t first_0x496130[] = {0x6a, 0xff, 0x68, 0x9f, 0xf4, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::ThingFileOpened", 0x496130, first_0x496130, (&thing_file_opened), &g_repeats_zzzzk);
static const uint8_t first_0x73acd0[] = {0x6a, 0xff, 0x68, 0x0c, 0xda, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::SceneryEnded", 0x73acd0, first_0x73acd0, (&scenery_ended), &g_repeats_zzzzk);
static const uint8_t first_0xa533a0[] = {0x6a, 0xff, 0x68, 0x50, 0x15, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::UnlockableShown", 0xa533a0, first_0xa533a0, (&unlockable_shown), &g_repeats_zzzzk);
static const uint8_t first_0x54f670[] = {0x6a, 0xff, 0x68, 0x01, 0xd8, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::SoundBegun", 0x54f670, first_0x54f670, (&sound_begun), &g_repeats_zzzzk);
static const uint8_t first_0x8f8f10[] = {0x6a, 0xff, 0x68, 0x9c, 0x8b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::GroundLooksMade", 0x8f8f10, first_0x8f8f10, (&ground_looks_made), &g_repeats_zzzzk);
static const uint8_t first_0x4df1c0[] = {0x6a, 0xff, 0x68, 0x44, 0x5a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::PlaceSaid", 0x4df1c0, first_0x4df1c0, (&place_said), &g_repeats_zzzzk);
static const uint8_t first_0xa364a0[] = {0x6a, 0xff, 0x68, 0x97, 0xd7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::NeedsShown", 0xa364a0, first_0xa364a0, (&needs_shown), &g_repeats_zzzzk);
static const uint8_t first_0x979220[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xf6, 0x05};
REWRITE("RepeatsZZZZK::SkinnedOnesDrawn", 0x979220, first_0x979220, (&skinned_ones_drawn), &g_repeats_zzzzk);
static const uint8_t first_0x9d3d70[] = {0x6a, 0xff, 0x68, 0x35, 0x4d, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::WaterEnded", 0x9d3d70, first_0x9d3d70, (&water_ended), &g_repeats_zzzzk);
static const uint8_t first_0x72cde0[] = {0x6a, 0xff, 0x68, 0xb6, 0xc5, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::SceneryPutDown", 0x72cde0, first_0x72cde0, (&scenery_put_down), &g_repeats_zzzzk);
static const uint8_t first_0x77a9e0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x14, 0x8b, 0xd9, 0x8b, 0x43, 0x48};
REWRITE("RepeatsZZZZK::GroupLeft", 0x77a9e0, first_0x77a9e0, (&group_left), &g_repeats_zzzzk);
static const uint8_t first_0xc35a20[] = {0x6a, 0xff, 0x68, 0x3e, 0x0a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::LogBegun", 0xc35a20, first_0xc35a20, (&log_begun), &g_repeats_zzzzk);
static const uint8_t first_0x8eb0f0[] = {0x8a, 0x44, 0x24, 0x10, 0x83, 0xec, 0x08, 0x84, 0xc0, 0x53, 0x55, 0x56, 0x57, 0x8b};
REWRITE("RepeatsZZZZK::LightPut", 0x8eb0f0, first_0x8eb0f0, (&light_put), &g_repeats_zzzzk);
static const uint8_t first_0x69e5a0[] = {0x6a, 0xff, 0x68, 0x63, 0xc8, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZK::KeyboardsTold", 0x69e5a0, first_0x69e5a0, (&keyboards_told), &g_repeats_zzzzk);
static const uint8_t first_0xb46080[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x19, 0x49, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZK::StepBegun", 0xb46080, first_0xb46080, (&step_begun), &g_repeats_zzzzk);
