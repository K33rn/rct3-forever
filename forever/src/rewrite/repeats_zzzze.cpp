// More functions that ask what a thing refers to: windows opened and closed, things ended with all that they held, animals moved by hand, cars made by their
// names, folders of tracks and coasters gone through, stubs of libraries that are read before the libraries are.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzze;

enum : uint32_t { MEMBER_CLASS = 0xf2cd44, PRICES = 0x13ce94c, ENCLOSURE = 0x13d0168, POOL_STYLE = 0x13ce53c, POOL_STYLE_TOO = 0x13ce638 };

void through_fpu(void *to, const void *from) { *(volatile float *)to = *(const volatile float *)from; }
void *object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }
void *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
void said(const Text &message, const Text &title) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
template <class T = void *> T the_one(uint32_t global, uint32_t maker) {   // made the first time it is asked for
    T const one = at<T>(global);
    return one ? one : singleton<T>(maker);
}
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
struct Bits { uint32_t x, y, z; };   // (a place, whatever its numbers are)
struct Found {   // one of the game's own things by its name, let go when done with
    uint32_t room[2];
    void *its;
    uint32_t more[4];
    Found() {}
    Found(const Found &) = delete;
    ~Found() { of(0xbd1880, this); }
    bool is_there() { return tell<uint8_t>(0xbd1420, this, 0u) != 0; }
};
struct Referred {   // a reference to a thing, for as long as it is needed
    uint32_t room[7];
    Referred() {}
    Referred(const Referred &) = delete;
    ~Referred() { of(0x40f730, this); }
};
void self_given(uint8_t *area, void *what) { in_place::reference_to((uint32_t *)area, what); }   // (a reference made where it is handed on)

// where the game's own things are looked for: several places, first to last
struct Source {
    uint32_t room[0xd];
    Source() {}
    Source(const Source &) = delete;
    ~Source() { of(0xbd99e0, this); }
};
struct FilesHeld {   // (while they are read from)
    FilesHeld() { ((void(__cdecl *)())0xbdadc0)(); }
    ~FilesHeld() { ((void(__cdecl *)())0xbd9fa0)(); }
};
struct Library : Source {
    Library() { of(0xbdbd90, this); }
    void looks_in(uint32_t place, void *from) { tell(0xbd9d20, tell<void *>(0xbdbe60, this, place), from); }
    void looks_nowhere(uint32_t place) {
        Source none;
        looks_in(place, of<void *>(0xbd9ad0, &none));
    }
};
void source_given(uint8_t *area, void *library) { tell(0xbd9c10, area, library); }
void *source_in(Source &made, const Text &path, void *library) {   // a file of a library, by its path in bytes
    return (void *)call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&made, (uint32_t)(uintptr_t)&path, sizeof(Source), source_given, library);
}

struct FilesBelow {   // those of a kind in a folder whose name is in bytes already
    uint32_t unknown;
    void *it;
    FilesBelow(const Block *folder, const char *kind) {
        const Text every(made_by(0xbcfb10, kind));
        tell(0xbe5570, this, folder, &every.block);
    }
    FilesBelow(const FilesBelow &) = delete;
    ~FilesBelow() { of(0xbe47b0, this); }
    bool more() { return ask<uint8_t>(it, 4) != 0; }
    void next() { ask(it, 8); }
    bool is_folder() { return ask<uint8_t>(it, 0x10) != 0; }
    void name_to(Text &name) { tell(0x4042d0, this, &name.block); }
};

// ---- 0x8b1690 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall style_window_turned(uint8_t *self) {   // what a style's own look is, shown or put away again
    g_repeats_zzzze++;
    enum : uint32_t { SHOWN_OF = 0xd8, WINDOW = 0x100, LOOK_BEFORE = 0x104, IS_SHOWN = 0x108, LOOK = 0x48, OWN_LOOK = 0x200, LOOKS = 0x158 };
    const auto lights = [] { return the_one<uint8_t *>(0x13429a8, 0xa63450); };
    const auto pointer = [] { return singleton<void *>(0x42df90); };
    const auto picture = [] { return singleton<uint32_t *>(0x8b0410); };
    if (self[IS_SHOWN]) {
        const bool was_own = in<uint8_t *>(self, LOOK_BEFORE) == lights() + OWN_LOOK;
        in(lights(), LOOK) = was_own ? 0 : in(self, LOOK_BEFORE);
        uint8_t *const style = other<DISPLAY>(self, SHOWN_OF);
        tell(0xa62ef0, lights(), in(style, LOOKS) + 0x160);
        if (pointer()) tell(0x6595a0, pointer(), 3u);
        singleton(0x642cb0);
        self[IS_SHOWN] = 0;
        picture()[2] = 0;
        of(0x6b0990, in<void *>(self, WINDOW));
        return;
    }
    uint8_t *const its = lights();
    in(self, LOOK_BEFORE) = in(its, LOOK) ? in(its, LOOK) : (uint32_t)(uintptr_t)(its + OWN_LOOK);
    if (pointer()) {
        tell(0x6595d0, pointer(), 0u);
        tell(0x6595d0, pointer(), 1u);
    }
    ((void(__fastcall *)(uint8_t))0x642c50)(0);
    singleton(0x6a6760);
    uint8_t *const style = other<DISPLAY>(self, SHOWN_OF);
    in(lights(), LOOK) = in(style, LOOKS);
    self[IS_SHOWN] = 1;
    uint8_t *const same = other<DISPLAY>(self, SHOWN_OF);
    uint32_t *const drawn = picture();
    drawn[2] = (uint32_t)(uintptr_t)same;
    drawn[3] = in(same, 0x140);
    through_fpu(drawn + 4, same + 0x144);
    drawn[5] = in(same, 0x148);
    of(0x6afc20, in<void *>(self, WINDOW));
}

// ---- 0x9c08b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall effect_begun(uint8_t *self, void *what, void *from) {   // with those that belong to it, as its kind has them
    g_repeats_zzzze++;
    enum : uint32_t { KIND = 0x1341524, EFFECT = 0x1341548, KIND_OF = 0x20, SHOWN = 0x44, ALL = 0x4c, MANY = 0x50, OF_EACH = 0x54 };
    const auto kind = [self] { return other<KIND>(self, KIND_OF); };
    tell(0x9be750, self, what);
    if (kind()) {
        const int32_t how = in<int32_t>(kind(), 0xa8);
        tell(0x67b4b0, in<void *>(self, SHOWN), ((const uint32_t *)0x10eee90)[how < 0 || how >= 5 ? 0 : how], 0u);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        if (void *const one = in<void **>(self, ALL)[i]) {
            of(0x9bfc80, one);
            ((void(__cdecl *)(void *))0xbce000)(one);
        }
    const uint32_t many = in(kind(), 0x58);
    if (void *const all = in<void *>(self, ALL)) {
        ((void(__cdecl *)(void *))0xbce010)(all);
        in(self, ALL) = 0;
    }
    if (many) in<void *>(self, ALL) = ((void *(__cdecl *)(uint32_t))0xbcdfd0)(many * 4);
    in(self, MANY) = many;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        void *const room = memory(OF_EACH);
        in<void **>(self, ALL)[i] = room ? tell<void *>(0x9be5e0, room, from, self) : nullptr;
        const auto one = [self, i] { return in<uint8_t **>(self, ALL)[i]; };
        const uint32_t its_kind = in<uint32_t *>(kind(), 0xcc)[i];
        tell(0x9be910, one(), its_kind);
        const uint32_t its = in(other<EFFECT>(one(), 4), 0xa0);
        tell(0x9c08b0, one(), its, from);
    }
}

// ---- 0x6631c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *night_lights() {
    if (!at<void *>(0x1313c60)) {
        if (void *const room = memory(0x88)) tell(0x8dd190, room, 0u, 0u, 0u);
        made_known(at<void *>(0x1313c60));
    }
    return at<uint8_t *>(0x1313c60);
}
void __fastcall lamp_ended(uint8_t *self) {
    g_repeats_zzzze++;
    enum : uint32_t { ONE = 0x20, SECOND = 0x3c, HOW = 0x1313c64 };
    static const uint32_t TABLES[][2] = {{0, 0xf4e4d4}, {0xc, 0xf4e4c4}, {0x10, 0xf4e4bc}, {0x14, 0xf4e4b4}};
    tables_set(self, TABLES);
    deleted(in<void *>(self, 0xb8));
    in(self, 0xb8) = 0;
    if (other<DISPLAY>(self, ONE)) {
        void *const lit = in<void *>(other<DISPLAY>(self, ONE), 0xcc);
        if (tell<uint8_t>(0x8dd060, night_lights(), lit)) {
            (void)night_lights();
            at(HOW) &= ~0x10u;
            void *const lights = night_lights();
            if (at<uint8_t>(HOW) & 2 || at(0x10edc40)) {
                at(HOW) &= ~2u;
                ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x31, 0);
                of(0x8dd710, lights);
                tell(0x8dd380, lights, 2u);
            }
        }
        of(0x880f60, other<DISPLAY>(self, ONE));
    }
    if (other<DISPLAY>(self, SECOND)) of(0x880f60, other<DISPLAY>(self, SECOND));
    for (const uint32_t at : (const uint32_t[]){0xb4, 0xbc, 0xc0}) {
        deleted(in<void *>(self, at));
        in(self, at) = 0;
    }
    of(0x63ab90, self + 0x5c);
    reference_gone(self, SECOND);
    reference_gone(self, ONE);
    of(0x8dd6d0, self + 0x14);
    of(0x4e4110, self);
}

// ---- 0x7fcc30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall stubs_read(const Block *folder) {   // of each library in it, and in the folders below
    g_repeats_zzzze++;
    {
        FilesBelow files(folder, "*_Stub.common.ovl");
        for (; files.more(); files.next()) {
            enum : uint32_t { ENDING = 0xb };   // (".common.ovl")
            Text name, whole;
            files.name_to(name);
            {
                Text stem, start;
                const Block *const its = tell<Block *>(0xbd0e90, &name.block, &stem.block, 0u, name.block->length - ENDING);
                tell(0x7fbff0, tell<void *>(0x403e10, (void *)folder, &start.block, "\\"), &whole.block, its);
            }
            if (of<uint8_t>(0xbdac20, &whole.block)) {
                Source made;
                void *const its = source_in(made, whole, at<void *>(0x130abe0));
                tell(0xbdbe70, at<void *>(0x130abe0), its);
            }
        }
    }
    FilesBelow files(folder, "*");
    for (; files.more(); files.next()) {
        if (!files.is_folder()) continue;
        Text name;
        files.name_to(name);
        if (own_byte((Text &&)name, 0) == '.') continue;
        Text start, whole;
        tell(0x7fbff0, tell<void *>(0x403e10, (void *)folder, &start.block, "\\"), &whole.block, &name.block);
        of(0x7fcc30, &whole.block);
    }
}

// ---- 0x9ec8b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall looks_at_next(uint8_t *self) {   // the person that it looks at now is the one before; another is chosen, and where they are
    g_repeats_zzzze++;
    enum : uint32_t { BEFORE = 8, NOW = 0x24, SINCE = 0x40, FROM = 0x50, TO = 0x60, PEOPLE = 0x1306cd0, KEPT = 0x771dd0 };
    kept_anew(self + BEFORE, MEMBER_CLASS, other<MEMBER>(self, NOW), KEPT);
    for (uint32_t i = 0; i < 0xc; i += 4) in(self, FROM + i) = in(self, TO + i);
    struct { uint32_t table, kinds, many; void *chosen; uint32_t best; } chooser = {0xf8628c, 0xf0, 0, nullptr, 0};
    if (!at<void *>(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7b5010, at<void *>(PEOPLE), &chooser);
    kept_anew(self + NOW, MEMBER_CLASS, chooser.chosen, KEPT);
    if (other<MEMBER>(self, NOW)) {
        uint8_t *const person = other<MEMBER>(self, NOW);
        const uint32_t z = in(person, 0x88);
        through_fpu(self + TO, person + 0x80);
        through_fpu(self + TO + 4, person + 0x84);
        in(self, TO + 8) = z;
    }
    in(self, SINCE) = 0;
}

// ---- 0x849730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_stand_among(uint8_t *self, int32_t many, void **all, uint32_t where, uint32_t turned, uint8_t *place, uint8_t *without) {   // none of those that are there is in its way
    g_repeats_zzzze++;
    enum : uint32_t { OWN_STYLE = 4, OWN = 0x54, SCENERY = 0x130bbcc, OWN_SCENERY = 0x70, ANYWHERE = 0x10edc70, GROUND = 0x9c };
    if (at(ANYWHERE)) return 1;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const one = all[i] ? part_in(all[i], ATTRACTION) : nullptr;
        if (!one || one == other<ATTRACTION>(self, OWN) || ask<uint8_t>(self, 0xa0, one)) continue;
        void *const shown = in<void *>(in<void *>(one, 0xbc), 0xc);
        uint8_t *const drawn = shown ? of<uint8_t *>(0x483ec0, shown) : nullptr;
        uint8_t is_in_the_way;
        if (drawn) {
            uint8_t *const its = drawn + 0x40;
            if (without && tell<uint8_t>(0x80b9f0, without, its)) continue;
            (void)other<DISPLAY>(self, OWN_STYLE);
            (void)other<ATTRACTION>(self, OWN);
            (void)other<SCENERY>(self, OWN_SCENERY);
            ask(self, 0x48);
            const uint32_t how = ask<uint8_t>(self, 0xa4, one);
            is_in_the_way = ((uint8_t(__fastcall *)(void *, void *, void *, void *, uint32_t, uint32_t, uint32_t))0x85f4f0)(place, self, one + GROUND, its, where, turned, how);
        } else is_in_the_way = ((uint8_t(__fastcall *)(void *, void *, uint32_t, uint32_t))0x85eee0)(place, one + GROUND, where, turned);
        if (is_in_the_way) return 0;
    }
    return 1;
}

// ---- 0x5b4ff0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void list_gone(void *self, uint32_t offset, uint32_t size, uint32_t end) {   // with each in it, how many before the first
    uint32_t *const all = in<uint32_t *>(self, offset);
    if (!all) return;
    uint32_t *const start = all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *start, end);
    ((void(__cdecl *)(void *))0xbce010)(start);
    in(self, offset) = 0;
}
void __fastcall train_ended(uint8_t *self) {
    g_repeats_zzzze++;
    enum : uint32_t { ITS_RIDE = 0x360, SOUNDS_OF = 0x354, SOUNDS_MANY = 0x35c, FIRST_FOUND = 0x6f8, LAST_FOUND = 0x82c };
    static const uint32_t TABLES[][2] = {{0, 0xf3ea70},     {4, 0xf3ea6c},     {0x40, 0xf3e9e0},  {0x50, 0xf3e9bc},  {0x54, 0xf3e998}, {0x140, 0xf3e8f8},
                                         {0x198, 0xf3e8f0}, {0x1a8, 0xf3e8e4}, {0x1ac, 0xf3e8c4}, {0x1b0, 0xf3e8c0}, {0x350, 0xf3e8a4}};
    tables_set(self, TABLES);
    if (other<RIDE>(self, ITS_RIDE)) {
        of(0x5b0370, self);
        for (const uint32_t leaves : (const uint32_t[]){0x59c7b0, 0x59c810, 0x59c870}) of(leaves, other<RIDE>(self, ITS_RIDE));
        of(0x5aa9d0, self + ITS_RIDE);
    }
    while (in(self, SOUNDS_MANY)) {
        const uint32_t last = --in(self, SOUNDS_MANY), its = in<uint32_t *>(self, SOUNDS_OF)[last * 2];
        tell(0x9fe2a0, singleton(0x425920), its);
    }
    in(self, SOUNDS_MANY)--;
    for (uint32_t at = LAST_FOUND; at >= FIRST_FOUND; at -= sizeof(Found)) of(0xbd1880, self + at);
    of(0x5aef00, self + 0x6cc);
    let_go(in<Block>(self, 0x6b8));
    let_go(in<Block>(self, 0x6b4));
    list_gone(self, 0x6ac, 0x1c, 0x510700);
    of(0x5ab300, self + 0x3f0);
    list_gone(self, 0x3d0, 0x28, 0x5ab1f0);
    let_go(in<Block>(self, 0x380));
    let_go(in<Block>(self, 0x37c));
    reference_gone(self, ITS_RIDE);
    if (void *const sounds = in<void *>(self, SOUNDS_OF)) {
        ((void(__cdecl *)(void *))0xbce010)(sounds);
        in(self, SOUNDS_OF) = 0;
    }
    of(0x539c40, self);
}

// ---- 0xac1bf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_put(uint8_t *self, uint32_t what, uint32_t how, void *next_to, uint32_t x, uint32_t y, uint8_t is_above, uint8_t is_edge, uint32_t a, uint32_t b, uint32_t c, void *place) {   // a tile of a pool, where there is none yet
    g_repeats_zzzze++;
    enum : uint32_t { BELOW = 0, ABOVE = 0x1c, IS_EDGE = 0x54 };
    uint8_t *const here = tell<uint8_t *>(0xac1b90, self, x, y);
    if (other<POOL_TILE>(here, is_above ? ABOVE : BELOW)) return;
    void *const room = memory(0x298);
    uint8_t *const tile = room ? tell<uint8_t *>(0xab8f50, room, 0u, 0u, 0u) : nullptr;
    tell(0xab4430, tile, self, what, x, y, how, next_to, a, b, c);
    if (is_above && other<POOL_TILE>(here, BELOW)) tell(0xaae2d0, tile, other<POOL_TILE>(here, BELOW));
    if (place) ask(tile + 0x40, 0x10, 0u, place);
    here[IS_EDGE] = other<POOL_TILE>(here, BELOW) && next_to && tell<uint8_t>(0xabc990, self, x, y) ? 0 : is_edge;
    Referred its;
    tell(0xa7ca50, &its, tile);
    tell(0x7cbf50, here + (is_above ? ABOVE : BELOW), &its);
}

// ---- 0xb7aba0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_put_down(uint8_t *self, float time) {   // some time after it was let go of
    g_repeats_zzzze++;
    enum : uint32_t { IS_DONE = 0x40, IS_LET_GO = 0x41, FOR = 0x60, SINCE = 0x64, STEP = 0x68, IS_BOUGHT = 0x70, SWIMS = 0xad, SWAM = 0xae };
    if (self[IS_BOUGHT]) {
        of(0xb7a620, self);
        return;
    }
    if (!self[IS_LET_GO] || self[IS_DONE]) return;
    const auto its = [self] { return of<void *>(0xb7a5a0, self); };
    if (!its()) {
        tell(0xb7aad0, self, 0u);
        return;
    }
    for (const uint32_t at : (const uint32_t[]){FOR, SINCE}) in<float>(self, at) = (float)((Exact)time + in<float>(self, at));
    if (!in(self, STEP)) {
        Referred animal;
        tell(0x44eb70, &animal, its());
        if (other<ANIMAL>(&animal, 0)) other<ANIMAL>(&animal, 0)[SWIMS] = 0;
        ask(self, 0x30, time);
        if (other<ANIMAL>(&animal, 0)) {
            uint8_t *const put = other<ANIMAL>(&animal, 0);
            put[SWIMS] = put[SWAM];
        }
        return;
    }
    if (!ask<uint8_t>(self, 0x34, time)) return;
    void *const what = its();
    tell(0xb47040, what, self, (uint32_t)(in(self, STEP) != 2));
    const uint32_t step = in(self, STEP);
    self[IS_DONE] = 1;
    in(self, STEP) = 0;
    if (step == 2) tell(0xb7aad0, self, 1u);
}

// ---- 0x7fc4a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class F> bool stub_has(const Text &path, F has) {   // whether a library, looked in on its own, has what is looked for
    if (!of<uint8_t>(0xbdac20, &path.block)) return false;
    Library library;
    {
        const FilesHeld held;
        Source made;
        library.looks_in(0, source_in(made, path, &library));
    }
    const bool is = has(library);
    const FilesHeld held;
    library.looks_nowhere(0);
    return is;
}
uint8_t __fastcall stub_has_track(uint8_t *self) {   // the library whose name it has, a track by its other name
    g_repeats_zzzze++;
    const Bytes path(in<Block>(self, 8)), name(in<Block>(self, 0xc));
    return stub_has(path, [&name](Library &library) {
        Text wide;
        tell(0xbcfef0, &wide.block, &name.block);
        Found found;
        return tell<uint8_t>(0xbd1420, tell<void *>(0x5cdf30, &found, &wide.block, &library), 0u) != 0;
    });
}

// ---- 0x719710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void added(Block &text, const uint16_t *from, uint32_t many) {   // up to the first letter that is none
    tell(0xbcffe0, &text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
void __fastcall tip_shown(uint8_t *self) {   // what the pointer is over, and the key for it
    g_repeats_zzzze++;
    enum : uint32_t { WHAT = 0x14, IS_SHOP = 0x28, SHOP = 0x130646c, STALL = 0x13063f0, WINDOW = 0x15c };
    Text tip(wide_text("invalid tooltip"));
    void *const what = object_of(self + WHAT);
    if (uint8_t *const its = (uint8_t *)part_or_none(what, self[IS_SHOP] ? SHOP : STALL)) {
        Text name;
        text_shared(tip.block, *ask<Block *>(its + 0x40, 8, &name.block));
    }
    {
        Text key, more;
        const Block &its = *joined(" : ", &more.block, *of<Block *>(0x6bef60, &key.block, at(0x10ef718)));
        added(tip.block, its->wide, its->length);
    }
    tell(0x6ae070, self - WINDOW, &tip.block);
}

// ---- 0x7bcb20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stub_shown(uint8_t *self, const char *name) {   // what a library's stub has, told to the one that has asked for it
    g_repeats_zzzze++;
    enum : uint32_t { ALL = 0x40, GAMES_OWN = 0x13d0e0c };
    const int32_t which = tell<int32_t>(0x495720, self + ALL, name);
    if (which == -1) return;
    Library library;
    {
        const FilesHeld held;
        {
            const Text start(name ? wide_text(name) : no_wide_text());
            Text whole;
            const Bytes path(*joined(start.block, &whole.block, "_Stub"));
            Source made;
            library.looks_in(0, source_in(made, path, &library));
        }
        Source games_own;
        tell(0xbd9ba0, &games_own, (uint32_t)GAMES_OWN);
        library.looks_in(1, &games_own);
    }
    struct { uint32_t table, table_too; int32_t which; void *library; } told = {0xf7199c, 0xf719ac, which, &library};
    tell(0xbd9a90, &library, &told);
    const FilesHeld held;
    library.looks_nowhere(0);
    library.looks_nowhere(1);
}

// ---- 0x8ee9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Turned { float all[4][4]; };
Turned as_it_is() { return {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}}; }
void __fastcall fireworks_drawn(uint8_t *self) {   // each of them, nearer to the eye than all else
    g_repeats_zzzze++;
    enum : uint32_t { ARE_SHOWN = 0x10ed780, TIME = 0x1313ca8, DRAWS = 0x13d0db8, EYE = 0x1400160, EYE_SEEN = 0x1400240, NEARER = 0x14002fc, IS_CHANGED = 0x1400304, ALL = 0x138, MANY = 0x148, PLACES = 0xb8 };
    if (!at(ARE_SHOWN)) return;
    at<float>(TIME) = (float)((Exact)at<float>(TIME) + *(const float *)0xf37a78);
    void *const draws = at<void *>(DRAWS);
    const auto nearer = [draws](float much) {
        at<uint8_t>(IS_CHANGED) |= 1;
        at<float>(NEARER) = much;
        of(0xcd75c0, (void *)EYE);
        ask(draws, PLACES, 2u, (void *)EYE_SEEN);
    };
    const struct { uint8_t what, how; uint16_t unknown; } told = {0x1c, 0, 0};
    const Turned one = as_it_is();
    tell(0x4377e0, in<void *>(at<void *>(0x1103c58), 0x310), told, &one);
    const Turned another = as_it_is();
    ask(draws, PLACES, 0u, &another);
    nearer(0.011f);
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        if (void *const its = in<void **>(self, ALL)[i]) of(0x8ee400, its);
    nearer(0);
}

// ---- 0xa44140 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenarios_listed(uint8_t *self) {   // a pack's, each with its picture and how far it has been played
    g_repeats_zzzze++;
    enum : uint32_t { PACK = 0x134292c, WHICH = 0x1c, SCENARIOS = 0x20, MANY = 0x24, PAGE = 0x194, TITLE = 0x23c, BUTTONS = 0x240, BUTTONS_MANY = 0x244, CHOSEN = 0x248, FIRST_NAME = 0x1ed8c9c, OF_BUTTON = 0x140, PADLOCK = 0x13c, FLAGS = 0x94, NOT_TO_BE_PRESSED = 0x400000 };
    enum State : uint32_t { LOCKED = 1, LOCKED_TOO = 2, APPRENTICE = 3, ENTREPRENEUR = 4, TYCOON = 5 };
    const auto shown = [self](uint32_t window, bool is) { of(is ? 0x6afc20 : 0x6b0990, in<void *>(self, window)); };
    uint8_t *const pack = at<uint8_t *>(PACK);
    if (pack && in(pack, MANY)) {
        const bool is_first = in(self, PAGE) == 1;
        shown(0x270, !is_first);
        shown(0x25c, !is_first);
        shown(0x278, is_first);
        {
            Text name, title;
            tell(0x9bead0, in<void *>(self, TITLE), joined(*tell<Block *>(0xa53a90, pack, &name.block, in(pack, WHICH)), &title.block, "\\"));
        }
        ask(in<void *>(self, TITLE), 0x104);
        in(self, CHOSEN) = in(pack, WHICH);
        of(0xa40680, self);
        tell(0xa40630, self + BUTTONS, in(pack, MANY));
        for (int32_t i = 0; i < in<int32_t>(self, BUTTONS_MANY); i++) {
            void *const room = memory(OF_BUTTON);
            uint8_t *const button = room ? tell<uint8_t *>(0xa40700, room, 0u, 0u, i + (uint32_t)FIRST_NAME, 0x10bu) : nullptr;
            Text whole;
            {
                Text number;
                const Block *const its = of<Block *>(0xa415f0, &number.block, i + 1);
                const Text start(wide_text("ScenarioIcon_"));
                tell(0x403bb0, (void *)&start.block, &whole.block, its);
            }
            Found picture;
            {
                const Bytes name(whole.block);
                tell(0x41cab0, &picture, &name.block, at(0x1342900) + 0x364, 1u);
            }
            const auto padlock = [](const char *name) {
                Found found;
                return in<void *>(tell<void *>(0x41cb90, &found, name, 0x1303cfcu, 1u), 8);
            };
            void *how_far = padlock("GUI2PadlockLocked");
            switch (in<uint32_t *>(pack, SCENARIOS)[i * 2]) {
            case LOCKED:
            case LOCKED_TOO: how_far = padlock("GUI2PadlockUnlocked"); break;
            case APPRENTICE: how_far = at<void *>(0x130340c); break;
            case ENTREPRENEUR: how_far = at<void *>(0x13054dc); break;
            case TYCOON: how_far = at<void *>(0x1300da8); break;
            default: in(button, FLAGS) |= NOT_TO_BE_PRESSED;
            }
            tell(0x6b01e0, in<void *>(button, PADLOCK), how_far, 0u);
            of(how_far ? 0x6afc20 : 0x6b0990, in<void *>(button, PADLOCK));
            tell(0xa47190, self, 3u, i, button, &picture, self, 0u);
            in<void **>(self, BUTTONS)[i] = button;
        }
        const auto chosen = [self, pack] { return in<void **>(self, BUTTONS)[in(pack, WHICH)]; };
        tell(0x67a580, chosen(), 1u);
        tell(0xa40450, self, chosen(), 1u);
        of(0xa432a0, self);
    }
    ask(self, 0xe4);
}

// ---- 0x9aec50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall object_named(uint8_t *self, Block given) {   // by which it is found: a pool's, or its other kind, or any
    g_repeats_zzzze++;
    enum : uint32_t { NAME = 0xe0, ANY = 0xe4, FIRST = 0x100, SECOND = 0x11c, IS_NAMED = 0x154, IS_FOUND = 0x194 };
    const Text name(given);
    self[IS_FOUND] = 0;
    text_shared(in<Block>(self, NAME), name.block);
    of(0x9ae960, self);
    kept_anew(self + FIRST, 0xf82aac, of<void *>(0xadff60, &name.block), 0x9ac830);
    if (!other<POOL_STYLE>(self, FIRST)) {
        kept_anew(self + SECOND, 0xf82ab0, of<void *>(0xaf73a0, &name.block), 0x9ac8b0);
        if (!other<POOL_STYLE_TOO>(self, SECOND)) {
            Referred its;
            tell(0x5128c0, &its, tell(0x9c5d50, singleton(0x9c5560), &name.block));
            tell(0x510890, self + ANY, &its);
        }
    }
    self[IS_NAMED] = 1;
    of(0x9acb70, self);
    of(0x9ac930, self);
}

// ---- 0xb49100 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void crates_measured() {   // how high each kind of crate is, once
    g_repeats_zzzze++;
    enum : uint32_t { ARE_MEASURED = 0x13ce9c0, HEIGHTS = 0x10f27e8, APART = 0x1c, KINDS = 10, CRATE_CLASS = 0xf2951c, GAMES_OWN = 0x13d0e0c };
    if (at<uint8_t>(ARE_MEASURED)) return;
    Library library;
    {
        const FilesHeld held;
        {
            Source made;
            library.looks_in(0, (void *)call_in_place_fast(0xbdaa50, (uint32_t)(uintptr_t)&made, (uint32_t)(uintptr_t) "WildAnimals\\Crates\\Crates", sizeof(Source), source_given, &library));
        }
        Source games_own;
        tell(0xbd9ba0, &games_own, (uint32_t)GAMES_OWN);
        library.looks_in(1, &games_own);
    }
    for (int32_t i = 0; i < KINDS; i++) {
        Found crate;
        of(0xbd1550, &crate);
        crate.room[0] = CRATE_CLASS;
        if (!i) {
            Found found;
            tell(0xbd14e0, &crate, tell<void *>(0x44e2a0, &found, "Crate02Small", &library, 1u));
        } else {
            char number[8];
            print(number, "%02d", i);
            Text whole;
            {
                Text its_number(wide_text(number));
                const Text start(wide_text("Crate"));
                tell(0x403bb0, (void *)&start.block, &whole.block, &its_number.block);
            }
            const Bytes name(whole.block);
            Found found;
            tell(0xbd14e0, &crate, tell<void *>(0xa65670, &found, &name.block, &library, 1u));
        }
        if (!crate.its) continue;
        float least[4], most[4];
        at<uint8_t>(ARE_MEASURED) = 1;
        most[3] = least[3] = __FLT_MAX__;
        ((void(__fastcall *)(void *, float *, float *))0x864150)(crate.its, most, least);
        at<float>(HEIGHTS + i * APART) = (float)((Exact)least[1] - most[1]);
    }
    const FilesHeld held;
    library.looks_nowhere(1);
    library.looks_nowhere(0);
}

// ---- 0x40d010 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall bones_move(uint8_t *self, int32_t which, int32_t movement, float time) {   // what is wrong with a shape's movements is said
    g_repeats_zzzze++;
    struct Moved { uint32_t unknown; uint8_t *shape; void *bones; uint32_t unknown2; float since; int32_t many; uint32_t unknown3[3]; };
    enum : uint32_t { ALL = 0x2c, NAME = 4, MANY = 0x3c, MOVEMENTS = 0x44 };
    Moved &its = in<Moved *>(self, ALL)[which];
    if (movement >= in<int32_t>(its.shape, MANY)) {
        char message[0x400];
        print(message, "BoneShape '%s' is missing animations", in<const char *>(its.shape, NAME));
        const Text title(wide_text("Missing Animation")), words(wide_text(message));
        said(words, title);
    }
    if (!*in<const uint32_t **>(its.shape, MOVEMENTS)[movement]) {
        char message[0x64];
        print(message, "Animation %d missing", movement);
        const Text words(wide_text(message));
        const char *const name = in<const char *>(its.shape, NAME);
        const Text title(name ? wide_text(name) : no_wide_text());
        said(title, words);
    }
    tell(0xcc6280, its.bones, movement, (float)((Exact)time - its.since));
    if (its.many > 1) its.many = 1;
    tell(0xcc73a0, *(void **)its.bones, movement);
}

// ---- 0x5e3f00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_changed(uint8_t *self, uint8_t *piece, void *into, uint32_t how, uint8_t is_backwards) {   // one after the other, for those that go in their place
    g_repeats_zzzze++;
    struct Wanted {   // a piece of another kind, once found
        uint32_t table = 0xf3f6ec, table_too = 0xf3f6f0;
        void *found = nullptr;
        uint32_t how, unknown = 0;
        explicit Wanted(uint32_t how) : how(how) {}
        ~Wanted() {
            if (!found) return;
            of(0xbd1880, found);
            ((void(__cdecl *)(void *))0xbce000)(found);
        }
    };
    uint8_t *first = nullptr;
    while (piece) {
        if (ask(into, 0, ask(piece + 0x40, 0x94))) return;
        Wanted wanted(how);
        tell(0x5e29d0, self, &wanted, piece);
        if (!wanted.found) return;
        uint8_t *const made = tell<uint8_t *>(0x5dba20, self, wanted.found, piece, 1u);
        if (!first) first = made;
        ask(piece, 0, 1u);
        piece = is_backwards ? piece_before(made) : piece_after(made);
        if (piece == first) return;
    }
}

// ---- 0x564af0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_found(uint8_t *self) {   // by its name; one that is not there is gone, and its train told
    g_repeats_zzzze++;
    enum : uint32_t { NAME = 0xd0, PATH = 0xd4, SHAPE = 0x294, ITS_TRAIN = 0x44, SPARKS = 0x310, SPARK_SIZES = 0x3d0, SPARK_TIMES = 0x3dc };
    static const struct { const char *name, *path; } OWN[] = {{"ElevatorCar:rit", "Cars\\TrackedRideCars\\ElevatorCar\\ElevatorCar"},
                                                              {"LauncherFFSeats:rit", "Cars\\TrackedRideCars\\LauncherFFSeats\\LauncherFFSeats"},
                                                              {"RotoDropCar:rit", "Cars\\TrackedRideCars\\RotoDropCar\\RotoDropCar"}};
    for (const auto &one : OWN) {
        uint8_t compares = 0;
        if (tell(0xcd5370, &compares, self + NAME, one.name)) continue;
        let_go(in<Block>(self, PATH));
        in<Block>(self, PATH) = wide_text(one.path);
        break;
    }
    Source source;
    {
        const FilesHeld held;
        const Bytes path(in<Block>(self, PATH));
        tell(0x496610, singleton(0x496040), &source, &path.block);
    }
    {
        const Bytes name(in<Block>(self, NAME));
        Found found;
        tell(0xbd14e0, self + SHAPE, tell<void *>(0x560c60, &found, &name.block, &source, 0u));
    }
    struct Own {   // (itself, as long as it is there)
        uint32_t room[5];
        explicit Own(void *of) { in_place::reference_to(room, of); }
        void *its() { return object_of(room); }
    } own(self);
    const auto train = [self] { return other<TRAIN>(self, ITS_TRAIN); };
    if (!tell<uint8_t>(0xbd1420, self + SHAPE, 0u)) {
        if (train()) of(0x5b0370, train());
        deleted(own.its());
    }
    if (own.its() && train()) made_known(train());
    if (!own.its()) {
        of(0x40f730, &own);
        return;
    }
    tell(0x562520, self, 0u, 0u);
    static const float SIZES[] = {0.13f, 0.08f, 0.06f};
    for (uint32_t i = 0; i < 3; i++) {
        in<Turned>(self, SPARKS + i * sizeof(Turned)) = as_it_is();
        in<float>(self, SPARK_SIZES + i * 4) = SIZES[i];
        in<float>(self, SPARK_TIMES + i * 4) = (float)(((Exact(__cdecl *)())0x475180)() * *(const float *)0xf268dc);
    }
    forget((uint8_t *)own.room);
}

// ---- 0x8368d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall style_name_shown(uint8_t *self) {   // of those that may be, unless it is locked
    g_repeats_zzzze++;
    enum : uint32_t { STYLE = 0x30, WINDOW = 0x14c, FILTER = 0x12f57d0 };
    const auto style = [self] { return other<DISPLAY>(self, STYLE); };
    Found name;
    {
        Source from;
        tell(0x4040f0, &name, "StyleName", tell(0xbd14b0, style() + 0xc4, &from), 1u);
    }
    bool is_shown;
    {
        const Text words(wide_or_none((const uint16_t *)name.its));
        is_shown = tell<uint8_t>(0x620c20, the_one<>(FILTER, 0x620d30), &words.block) != 0;
        if (is_shown) {
            uint8_t *const its = style(), *const filter = the_one<uint8_t *>(FILTER, 0x620d30);
            const bool is_locked = !of<uint8_t>(0x981700, its + 0x44);
            is_shown = !filter[4] || !is_locked;
        }
    }
    of(is_shown ? 0x6afc20 : 0x6b0990, self - WINDOW);
}

// ---- 0xb3b230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_grown(uint8_t *self) {   // counted as what it is now, and said
    g_repeats_zzzze++;
    enum : uint32_t { KIND = 0x40, HERD = 0x5c, STAGE = 0xa4, FLAGS = 0xa8, IS_GROWN = 0xfc };
    enum Stage : uint32_t { MALE = 0, FEMALE = 1, YOUNG_MALE = 2, YOUNG_FEMALE = 3 };
    uint32_t &stage = in(self, STAGE);
    self[IS_GROWN] = 1;
    if (stage == YOUNG_FEMALE) stage = FEMALE;
    else if (stage == YOUNG_MALE) stage = MALE;
    const auto kind = [self] { return in<uint8_t *>(other<PRICES>(self, KIND), 0x54); };
    {
        const char *const name = in<const char *>(kind(), 0x14);
        const Text words(name ? wide_text(name) : no_wide_text());
        const uint8_t *const its = kind();
        const uint32_t worth = ((const uint32_t *)(its + 0x18))[stage < YOUNG_FEMALE ? stage : YOUNG_FEMALE];
        tell(0xb84390, other<ENCLOSURE>(self, HERD) + 0x40, worth, in(self, FLAGS) >> 3 & 1, &words.block);
    }
    call_in_place_fast(0x620470, (uint32_t)(uintptr_t) "WildAnimalMessage_GrownToAdult", ~0u, 0x14, self_given, self);
}

// ---- 0xa55200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scores_written(uint8_t *self) {   // of a pack of scenarios
    g_repeats_zzzze++;
    enum : uint32_t { SCORES = 0x14, WHICH = 0x28, NAME = 0x2c };
    void *const room = memory(0x58);
    void *const what = room ? tell<void *>(0xa54720, room, 0u, 0u, 0u, self ? self + SCORES : nullptr) : nullptr;
    made_known(what);
    void *files;
    {
        const Text none(made_by(0xbcfb10, ""));
        files = of<void *>(0xc16d10, &none.block);
    }
    {
        Text folder, whole;
        const Bytes path(*joined(*of<Block *>(0xa52740, &folder.block, in(self, WHICH)), &whole.block, in<Block>(self, NAME)));
        ask(files, 0x34, &path.block);
    }
    {
        Text path;
        const Block name = in<Block>(self, NAME);
        name->holders++;   // (it is let go of there)
        Block *const its = ((Block * (__fastcall *)(Block *, uint32_t, Block))0xa52b40)(&path.block, in(self, WHICH), name);
        call_in_place(0x804d50, its, 0x14, self_given, what);
    }
    ask(what, 0, 1u);
    tell(0xa53d70, of<void *>(0xa550e0, in<void *>(self, WHICH)), self + SCORES);
}

// ---- 0xa3aa10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t small_letter(const Block &text, uint32_t i) { return ((int(__cdecl *)(int))0xdde005)(i < text->length ? text->wide[i] : 0); }
bool is_design(const Block &name) {   // "....td6" or "....td4"
    const int32_t many = (int32_t)name->length;
    if (many <= 4 || name->wide[many - 4] != '.' || small_letter(name, many - 3) != 't') return false;
    const auto ends_in = [&name, many](uint16_t last) { return small_letter(name, many - 2) == 'd' && name->wide[many - 1] == last; };
    return ends_in('6') || ends_in('4');
}
void __fastcall designs_listed(uint8_t *self) {   // those of the games before this one
    g_repeats_zzzze++;
    enum : uint32_t { MANY = 0x174, IS_OLD = 0x189, LIST = 0xf0, OF_DESIGN = 0xc0 };
    if (!self[IS_OLD]) return;
    self[IS_OLD] = 0;
    in(self, MANY) = 0;
    of(0x673ac0, self + LIST);
    Text folder;
    {
        Text game, documents, start, whole;
        const Block *const its_game = of<Block *>(0x458150, &game.block);
        const Block *const with = joined(*of<Block *>(0x458130, &documents.block), &start.block, "\\");
        joined(*joined(*with, &whole.block, *its_game), &folder.block, "\\Coasters\\");
    }
    Files files(folder.block, "*.t*");
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        Text name;
        {
            const FileName its(files);
            tell(0xbcfef0, &name.block, &its.block);
        }
        if (!is_design(name.block)) continue;
        void *const room = memory(OF_DESIGN);
        void *const one = room ? tell<void *>(0xa39c90, room, 0u, 0u, 0u) : nullptr;
        const Block path = name.shared(), title = name.shared();
        tell(0xa39e50, one, path, title);
        tell(0x677110, self, one);
        in(self, MANY)++;
    }
    ask(self, 0xe4);
}

// ---- 0x7b6790 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Swimwear { int32_t is; Block shape, texture; };
void name_kept(Block &kept, uint32_t function, void *from, uint32_t which) {
    Text name;
    text_shared(kept, *tell<Block *>(function, from, &name.block, which));
}
void __thiscall swimwear_given(uint8_t *self, uint8_t *person) {   // one of those of the first stall that sells it, by who they are
    g_repeats_zzzze++;
    enum : uint32_t { IS_READ = 0x130ac24, ALLOWS = 0x130ac28, STALLS = 0x12f4b1c, ALL = 0x98, ARE_FOUND = 0xe0, AGE = 0x120, SEX = 0x121, IS_WORN = 0x80000, KINDS = 3 };
    if (!at<uint8_t>(IS_READ)) of(0x80a7f0, (void *)ALLOWS);
    if (!(at<uint8_t>(ALLOWS) & 1) || person[AGE] > 2 || person[SEX] >= 2) return;
    Swimwear *const all = &in<Swimwear>(self, ALL);
    if (!self[ARE_FOUND]) {
        of(0x4a4950, at<void *>(STALLS));
        const auto parks = [] { return singleton<uint8_t *>(0x8839b0); };
        const auto looked_for = [](Block *where, Text &what) { return tell<void *>(0x4ade80, at<void *>(STALLS), where, &what.block); };
        void *stall;
        {
            Text what(wide_text("SwimSuitStall")), where;
            stall = looked_for(tell<Block *>(0x4a3640, parks(), &where.block, 0u), what);
        }
        for (int32_t i = 0; !stall && i < in<int32_t>(in<void *>(parks(), 0x10), 0xc); i++) {
            Text what(wide_text("SwimSuitStall")), where;
            stall = looked_for(tell<Block *>(0x4a3670, parks(), &where.block, 0u, i), what);
        }
        if (stall) {
            struct Sold { uint8_t *what; uint32_t unknown; };
            void *const sells = of<void *>(0x4a1880, stall);
            for (int32_t i = 0; i < KINDS; i++) {
                const Sold *const sold = i < in<int32_t>(sells, 4) ? in<const Sold *>(sells, 8) + i : nullptr;
                uint8_t *const what = sold->what;
                if (!(in(what, 0x28) & IS_WORN)) continue;
                const uint32_t who = in(what, 0x2c);
                uint32_t age = 0;
                while (age < KINDS && (who >> age * 2 & 3) != 3) age++;   // (both sexes of it)
                if (age == KINDS) continue;
                for (uint32_t sex = 0; sex < 2; sex++) {
                    Swimwear &one = all[age * 2 + sex];
                    one.is = 0;
                    name_kept(one.shape, 0x75a5d0, what, sex);
                    name_kept(one.texture, 0x75a6a0, what, sex);
                }
            }
        }
        self[ARE_FOUND] = 1;
    }
    const Swimwear &worn = all[person[AGE] * 2 + person[SEX]];
    if (worn.is == -1) return;
    const uint32_t colour = singleton<uint32_t>(0x4751e0) & 0xf;
    worn.texture->holders++;   // (they are let go of there)
    worn.shape->holders++;
    tell(0x7618f0, person, worn.shape, worn.texture, colour);
}

// ---- 0x9e2070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall rain_made(uint8_t *self, uint8_t *maker) {   // in place of what there was; how much of it there is, by how good the pictures are to be
    g_repeats_zzzze++;
    enum : uint32_t { LISTENS = 4, SOURCES = 0x60, FLARE = 0xb8, THE_ONE = 0x1341850, MAKER = 0x1341860, KIND = 0x1400128, GAMES_OWN = 0x13d0e0c, AMOUNTS = 0x10f0e60 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + LISTENS, at(0x10ec9e4));
    in(self, 0) = 0xf85b54;
    in(self, LISTENS) = 0xf85b4c;
    for (uint32_t i = 0; i < 0xc; i += 4) in(self, 0x10 + i) = at(0x10f0ea0 + i);
    nothing_at(self, 0x20, 0x38);
    for (const uint32_t none : (const uint32_t[]){0x40, 0x4c, 0x50, 0x54}) in(self, none) = 0;
    in(self, 0x5c) = at(0x10f0e7c);
    in<float>(self, 0x58) = 2;
    Library &sources = *(Library *)(self + SOURCES);
    of(0xbdbd90, &sources);
    tell(0x403f30, self + 0x98, "RainAdditive", &sources, 1u);
    {
        const Text name(made_by(0xbcfb10, "ParticleAdditive"));
        in(self, 0xb4) = tell(0xbdf160, at<void *>(0x13d0e04), &name.block);
    }
    in<float>(self, 0xcc) = __FLT_MAX__;
    nothing_at(self, 0xe0, 0xe4);
    ::made_known(maker, MAKER, KIND, LISTENS);
    deleted(at<void *>(THE_ONE));
    at<void *>(THE_ONE) = self;
    Found flare;
    {
        Source from;
        tell(0x8fcd50, &flare, "Flare_00", tell(0x8fc950, singleton(0x477680), &from), 1u);
    }
    in<void *>(self, FLARE) = flare.its;
    {
        const FilesHeld held;
        {
            Source made;
            sources.looks_in(0, (void *)call_in_place_fast(0xbdaa50, (uint32_t)(uintptr_t)&made, (uint32_t)(uintptr_t) "Rain\\Rain", sizeof(Source), source_given, &sources));
        }
        Source games_own;
        tell(0xbd9ba0, &games_own, (uint32_t)GAMES_OWN);
        sources.looks_in(1, &games_own);
    }
    static const int32_t BY_QUALITY[][7] = {
        {200, 250, 300, 400, 500, 600, 0}, {300, 400, 500, 600, 800, 1000, -1}, {300, 400, 600, 600, 1200, 1500, -1}, {300, 500, 700, 600, 1500, 2100, -1}, {300, 500, 700, 600, 2000, 2400, -1}};
    const uint32_t quality = singleton<uint32_t>(0x638f80);
    if (quality <= 4)
        for (uint32_t i = 0; i < 7; i++) at<int32_t>(AMOUNTS + i * 4) = BY_QUALITY[quality][i];
    return self;
}

// ---- 0x4ce150 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall seat_named(uint8_t *self, Block *to) {   // "train\car 1\seat 2\..."
    g_repeats_zzzze++;
    enum : uint32_t { ITS_TRAIN = 0x34, CAR_AT = 0x50, SEAT_AT = 0x54, LOOKS = 0x58, CAR_WORD = 0x12f8754, SEAT_WORD = 0x12f95a8 };
    static const uint32_t LOOKS_WORDS[] = {0x12fe728, 0x12fdd18, 0x12fc2d8};
    if (!of<uint8_t>(0x4cdf90, self - 4)) {
        *to = wide_text("");
        return to;
    }
    Text whole;
    {
        const auto in_words = [](const Block &from, Block *to, uint32_t word) { return tell<Block *>(0x4420e0, (void *)&from, to, at(word)); };
        Text seat, car;
        const Block *const seat_number = numbered(&seat.block, in<int32_t>(self, SEAT_AT) + 1), *const car_number = numbered(&car.block, in<int32_t>(self, CAR_AT) + 1);
        Text parts[6];
        const Block *text = joined(*of<Block *>(0x4c0850, other<TRAIN>(self, ITS_TRAIN)), &parts[5].block, "\\");
        text = in_words(*text, &parts[4].block, CAR_WORD);
        text = joined(*text, &parts[3].block, *car_number);
        text = joined(*text, &parts[2].block, "\\");
        text = in_words(*text, &parts[1].block, SEAT_WORD);
        text = joined(*text, &parts[0].block, *seat_number);
        joined(*text, &whole.block, "\\");
        for (Text &part : parts) let_go(part.handed_over());
    }
    const uint32_t looks = in(self, LOOKS);
    if (looks < 3) {
        const uint16_t *const word = at<const uint16_t *>(LOOKS_WORDS[looks]);
        uint32_t many = 0;
        while (word[many]) many++;
        added(whole.block, word, many);
    }
    *to = whole.shared();
    return to;
}

// ---- 0x7ff180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall stub_lacks_shape(uint8_t *self) {   // the library whose name it has, a shape by its other name
    g_repeats_zzzze++;
    enum : uint32_t { ENDING = 4 };
    Text stem;
    part_of_text(in<Block>(self, 8), &stem.block, 0, in<Block>(self, 8)->length - ENDING);
    const Bytes shape(stem.block), path(in<Block>(self, 0xc));
    return !stub_has(path, [&shape](Library &library) {
        Found found;
        return tell<uint8_t>(0xbd1420, tell<void *>(0x560c60, &found, &shape.block, &library, 1u), 0u) != 0;
    });
}

// ---- 0xc17070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Folder {   // of the game's own files: the disk's or an archive's
    uint32_t table, others[4];
    uint32_t unknown;
    void *lock;
};
struct Archives { struct Kind { Kind *next; uint32_t unknown; void *opens; } *first; };
uint8_t *file_opened(Folder *self, const Block *path, uint8_t *how) { return ask<uint8_t *>(self, 0, path, how); }
void file_closed(uint8_t *&file) { of(0xc54720, &file, 0u); }
Block *rest_of(const Text &text, Text &to, uint32_t from, int32_t count) { return tell<Block *>(0xbd0e90, (void *)&text.block, &to.block, from, count); }
uint8_t *__thiscall file_found(Folder *self, const Block *path, uint8_t *how) {   // in the folder, in one that is put over a part of it, or in an archive on the way
    g_repeats_zzzze++;
    enum : uint32_t { FLAGS = 0x10, IS_FOLDER = 2, IS_ARCHIVE = 0x2000, FROM = 0x38, ARCHIVES = 0x13e33a8, ENDINGS = 0x10f2f84 };
    const auto let_in = [self] { ask(self->lock, 4); };
    const auto looked_below = [how](void *folder, const Text &name, uint32_t from) {
        Text rest;
        return tell<uint8_t *>(0xc17070, folder, rest_of(name, rest, from, -1), how);
    };
    ask(self->lock, 8);
    (*path)->holders++;
    const Text name(*path);
    if (uint8_t *const over = tell<uint8_t *>(0xbe84f0, self->others, &name.block)) {
        const Block &its_name = in<Block>(over, 0x14);
        Text start;
        rest_of(name, start, 0, its_name->length);
        if (!of(0xc167c0, &its_name, &start.block)) {
            let_in();
            return looked_below(over, name, its_name->length);
        }
    }
    uint8_t *file = file_opened(self, &name.block, how);
    if (file) {
        of(0xc55050, file);
        const uint32_t flags = in(file, FLAGS);
        if (!(flags & (IS_FOLDER | IS_ARCHIVE))) {
            in<void *>(how, FROM) = self;
            let_in();
            return file;
        }
        file_closed(file);
    }
    if (at<void *>(ARCHIVES))
        for (int32_t i = (int32_t)name.block->length - 1; i >= 0; i--) {
            if ((uint32_t)i >= name.block->length || (name.block->bytes[i] != '\\' && name.block->bytes[i] != '/')) continue;
            Text folder, stem;
            rest_of(name, folder, 0, i + 1);
            rest_of(name, stem, 0, i);
            if (!stem.block->length) continue;
            for (const char *const *ending = (const char *const *)ENDINGS; *ending; ending++) {
                {
                    Text whole;
                    file = file_opened(self, tell<Block *>(0x403e10, &stem.block, &whole.block, *ending), how);
                }
                if (!file) continue;
                of(0xc55050, file);
                if (!(in(file, FLAGS) & IS_FOLDER)) {
                    const Archives::Kind *kind = at<Archives *>(ARCHIVES)->first;
                    while (kind->next && kind) {
                        if (void *const opened = ask<void *>(kind->opens, 0, self, file, &folder.block)) {
                            let_in();
                            return looked_below(opened, name, i + 1);
                        }
                        kind = kind->next;
                    }
                }
                file_closed(file);
            }
        }
    let_in();
    uint8_t *none = nullptr;
    of(0xc504c0, &none);
    return none;
}

// ---- 0x75abf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall person_drawn(uint8_t *self, float time) {   // how fast they move by what they do, and what they are blessed with
    g_repeats_zzzze++;
    enum : uint32_t { SPEED = 0x114, DOES = 0x190, STEP = 0x194, HOW = 0x304, OWN_SPEED = 0x418, IN_GROUP = 0x10, WAITS = 8, LIGHT = 0x12f4c64, LIGHT_OF = 0x55c, ARE_LIT = 0x1306550 };
    in<float>(self, SPEED) = (float)((Exact)in<float>(self, OWN_SPEED) + *(const float *)0xf27ca4);
    const auto in_group = [self](uint32_t step, uint32_t speed) {
        if (in(self, DOES) == IN_GROUP && in(self, STEP) == step) in<float>(self, SPEED) = tell<float>(speed, of<void *>(0x758b10, self), self);
    };
    in_group(2, 0x778e20);
    in_group(6, 0x773000);
    if (in(self, DOES) == WAITS)
        switch (in(self, HOW)) {
        case 0x11:
        case 0x14:
        case 0x15:
        case 0x18:
        case 0x19:
        case 0x1c: in<float>(self, SPEED) = 1;
        }
    if (!in(singleton<void *>(0x40da80), 0x3c)) tell(0x7cafc0, self, self + 0xb8);
    tell(0x7d63e0, self, time);
    if (!at<uint8_t>(ARE_LIT) || !other<LIGHT>(self, LIGHT_OF)) return;
    uint8_t *const light = other<LIGHT>(self, LIGHT_OF);
    const auto white = [] {
        uint32_t colour;
        return *tell<uint32_t *>(0x402c40, &colour, 1.0f, 1.0f, 1.0f, 1.0f);
    };
    const uint32_t from = white(), to = white();
    const Bits place = in<Bits>(self, 0x80);
    alignas(16) uint32_t seen[8];
    const uint32_t there = ask(light + 0x50, 0x14, seen, 0u);
    tell(0x481620, singleton(0x481560), &place, there, to, from);
}

// ---- 0x5db4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct LineWay {   // the way from an end of a line to a piece of another
    uint32_t table, table_too;
    void *line;
    uint8_t *ends;
    uint32_t unknown10;
    uint8_t *piece;
    uint8_t is_backwards;
    enum Tries : uint32_t { FIRST = 0, FOUND = 1, SECOND = 2 } tries;
    void *found;
    uint32_t unknown24;
};
LineWay *__thiscall line_way_made(LineWay *self, void *line, uint8_t *ends, uint8_t is_backwards, uint32_t is_whole) {   // looked for piece after piece, each tried both ways
    g_repeats_zzzze++;
    enum : uint32_t { FIRST_PIECE = 0x1c, LAST_PIECE = 0x20 };
    if (is_whole) self->table_too = 0xf3f774, self->unknown24 = 0;
    self->table = 0xf3f770;
    self->line = line;
    self->ends = ends;
    self->unknown10 = 0;
    self->is_backwards = is_backwards;
    self->tries = LineWay::FIRST;
    self->found = nullptr;
    const uint32_t from = is_backwards ? LAST_PIECE : FIRST_PIECE, last = is_backwards ? FIRST_PIECE : LAST_PIECE;
    const auto beyond = [is_backwards](uint8_t *piece) { return is_backwards ? piece_before(piece) : piece_after(piece); };
    for (self->piece = beyond(in<uint8_t *>(ends, from)); self->piece; self->piece = beyond(self->piece)) {
        if (self->piece == in<uint8_t *>(self->ends, last)) return self;
        self->tries = LineWay::FIRST;
        for (;;) {
            alignas(16) uint32_t place[0x10];
            of(0xbc51e0, place);
            uint32_t end;
            if (uint8_t *const next = beyond(self->piece)) {
                tell(0x847530, next + 0x40, (uint32_t)(is_backwards != 0), place);
                end = self->tries == LineWay::FIRST;
            } else {
                tell(0x847530, self->piece + 0x40, (uint32_t)(is_backwards == 0), place);
                end = self->tries == LineWay::FIRST ? 3 : 2;
            }
            uint8_t *const its_end = of<uint8_t *>(is_backwards ? 0x4efd40 : 0x4efd20, self->ends) + (is_backwards ? 0x50 : 0x90);
            self->found = nullptr;
            if (is_backwards) tell(0x5dad90, line, self, its_end, place, self->piece, 1u, end, self->piece);
            else tell(0x5dad90, line, self, place, its_end, self->piece, end, 1u, self->piece);
            if (self->found) {
                tell(0x5d0d60, self->ends, self->found, (uint32_t)self->is_backwards);
                in<uint8_t *>(self->ends, from) = self->piece;
                if (self->tries == LineWay::FIRST) {
                    self->tries = LineWay::FOUND;
                    return self;
                }
            }
            if (self->tries == LineWay::SECOND) break;
            self->tries = LineWay::SECOND;
        }
        if (!self->found) return self;
    }
    return self;
}

// ---- 0x4d0490 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall seat_looked_from(uint8_t *self, void *what) {   // the first seat of a train that can be looked from
    g_repeats_zzzze++;
    enum : uint32_t { ITS_TRAIN = 0x34, CAR_AT = 0x50, SEAT_AT = 0x54, LOOKS = 0x58, CARS = 0x6b0, KIND = 0x60, LEANS = 0x70, TRAIN_CLASS = 0xf2cd3c, KEPT = 0x4b52d0 };
    const auto train = [self] { return other<TRAIN>(self, ITS_TRAIN); };
    const auto car = [self] { return of<uint8_t *>(0x4ce0e0, self - 4); };
    const auto lights = [] { return the_one<uint8_t *>(0x13429a8, 0xa63450); };
    tell(0x501f80, self, what);
    kept_anew(self + ITS_TRAIN, TRAIN_CLASS, part_or_none(what, TRAIN), KEPT);
    if (!train() || in<int32_t>(train(), CARS) <= 0) {
        forget(self + ITS_TRAIN);
        refer(self + ITS_TRAIN, singleton<uint8_t *>(0x805750));
        return 0;
    }
    nothing_at(self, CAR_AT, LOOKS);
    self[0x5c] = self[0x5d] = 0;
    uint8_t *const first = train(), *its = car();
    const bool is_by_kind = ask<uint8_t>(first, 0x13c) != 0;
    const auto is_passed_over = [is_by_kind](uint8_t *seat) {
        const uint32_t kind = in(seat, KIND);
        if (is_by_kind) return kind <= 8 || (kind >= 0x16 && kind <= 0x1d);
        return !(__builtin_fabsl((Exact)in<float>(seat, LEANS)) > *(const float *)0xf3312c);
    };
    while (its && is_passed_over(its)) {
        const uint32_t before = in(self, CAR_AT);
        void *const train_before = train();
        tell(0x4cfc30, self - 4, 1u);
        its = car();
        if (!in(self, CAR_AT) && first == train()) break;   // (round again)
        if (before == in(self, CAR_AT) && train_before == train()) break;
    }
    const uint32_t kind = in(its, KIND);
    if (kind == 0x44 || kind == 0x33 || kind == 0x2d) return 0;
    in(self, LOOKS) = 1;
    if (tell<int32_t>(0x4cc470, self - 4, of(0x4cf440, self - 4), 1u) <= 0) ask(self, 0x24);
    tell(0xa62d60, lights(), 1u);
    in(self, 0x84) = 0;
    ask(self, 0x14);
    uint32_t looks[8];
    of(0xcdb780, looks);
    tell(0xcdb7b0, looks, 0u, 0u);
    ask(lights() + 0x40, 0, looks);
    return 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8b1690[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x08, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x0f};
REWRITE("RepeatsZZZZE::StyleWindowTurned", 0x8b1690, first_0x8b1690, (&style_window_turned), &g_repeats_zzzze);
static const uint8_t first_0x9c08b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3b, 0x37, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZE::EffectBegun", 0x9c08b0, first_0x9c08b0, (&effect_begun), &g_repeats_zzzze);
static const uint8_t first_0x6631c0[] = {0x6a, 0xff, 0x68, 0xd1, 0x69, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::LampEnded", 0x6631c0, first_0x6631c0, (&lamp_ended), &g_repeats_zzzze);
static const uint8_t first_0x7fcc30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x21, 0xb4, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZE::StubsRead", 0x7fcc30, first_0x7fcc30, (&stubs_read), &g_repeats_zzzze);
static const uint8_t first_0x9ec8b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa3, 0x72, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZE::LooksAtNext", 0x9ec8b0, first_0x9ec8b0, (&looks_at_next), &g_repeats_zzzze);
static const uint8_t first_0x849730[] = {0xa1, 0x70, 0xdc, 0x0e, 0x01, 0x83, 0xec, 0x08, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x74};
REWRITE("RepeatsZZZZE::MayStandAmong", 0x849730, first_0x849730, (&may_stand_among), &g_repeats_zzzze);
static const uint8_t first_0x5b4ff0[] = {0x6a, 0xff, 0x68, 0x3c, 0x42, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::TrainEnded", 0x5b4ff0, first_0x5b4ff0, (&train_ended), &g_repeats_zzzze);
static const uint8_t first_0xac1bf0[] = {0x6a, 0xff, 0x68, 0x2b, 0x87, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::PoolPut", 0xac1bf0, first_0xac1bf0, (&pool_put), &g_repeats_zzzze);
static const uint8_t first_0xb7aba0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc8, 0x7a, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZE::AnimalPutDown", 0xb7aba0, first_0xb7aba0, (&animal_put_down), &g_repeats_zzzze);
static const uint8_t first_0x7fc4a0[] = {0x6a, 0xff, 0x68, 0xde, 0xb2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::StubHasTrack", 0x7fc4a0, first_0x7fc4a0, (&stub_has_track), &g_repeats_zzzze);
static const uint8_t first_0x719710[] = {0x6a, 0xff, 0x68, 0x03, 0xbb, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::TipShown", 0x719710, first_0x719710, (&tip_shown), &g_repeats_zzzze);
static const uint8_t first_0x7bcb20[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x82, 0x74, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZE::StubShown", 0x7bcb20, first_0x7bcb20, (&stub_shown), &g_repeats_zzzze);
static const uint8_t first_0x8ee9c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xa1, 0x80};
REWRITE("RepeatsZZZZE::FireworksDrawn", 0x8ee9c0, first_0x8ee9c0, (&fireworks_drawn), &g_repeats_zzzze);
static const uint8_t first_0xa44140[] = {0x6a, 0xff, 0x68, 0x3e, 0xf2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::ScenariosListed", 0xa44140, first_0xa44140, (&scenarios_listed), &g_repeats_zzzze);
static const uint8_t first_0x9aec50[] = {0x6a, 0xff, 0x68, 0xb0, 0x1b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::ObjectNamed", 0x9aec50, first_0x9aec50, (&object_named), &g_repeats_zzzze);
static const uint8_t first_0xb49100[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x1a, 0x4c, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZE::CratesMeasured", 0xb49100, first_0xb49100, (&crates_measured), &g_repeats_zzzze);
static const uint8_t first_0x40d010[] = {0x6a, 0xff, 0x68, 0xa4, 0x53, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::BonesMove", 0x40d010, first_0x40d010, (&bones_move), &g_repeats_zzzze);
static const uint8_t first_0x5e3f00[] = {0x6a, 0xff, 0x68, 0xa8, 0x60, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::PiecesChanged", 0x5e3f00, first_0x5e3f00, (&pieces_changed), &g_repeats_zzzze);
static const uint8_t first_0x564af0[] = {0x6a, 0xff, 0x68, 0x8c, 0xf1, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::CarFound", 0x564af0, first_0x564af0, (&car_found), &g_repeats_zzzze);
static const uint8_t first_0x8368d0[] = {0x6a, 0xff, 0x68, 0x44, 0x00, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::StyleNameShown", 0x8368d0, first_0x8368d0, (&style_name_shown), &g_repeats_zzzze);
static const uint8_t first_0xb3b230[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc3, 0x3a, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZE::AnimalGrown", 0xb3b230, first_0xb3b230, (&animal_grown), &g_repeats_zzzze);
static const uint8_t first_0xa55200[] = {0x6a, 0xff, 0x68, 0xee, 0x19, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::ScoresWritten", 0xa55200, first_0xa55200, (&scores_written), &g_repeats_zzzze);
static const uint8_t first_0xa3aa10[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xd6, 0xe1, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZE::DesignsListed", 0xa3aa10, first_0xa3aa10, (&designs_listed), &g_repeats_zzzze);
static const uint8_t first_0x7b6790[] = {0x6a, 0xff, 0x68, 0xf6, 0x6f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::SwimwearGiven", 0x7b6790, first_0x7b6790, (&swimwear_given), &g_repeats_zzzze);
static const uint8_t first_0x9e2070[] = {0x6a, 0xff, 0x68, 0x19, 0x64, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::RainMade", 0x9e2070, first_0x9e2070, (&rain_made), &g_repeats_zzzze);
static const uint8_t first_0x4ce150[] = {0x6a, 0xff, 0x68, 0x0c, 0x3e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::SeatNamed", 0x4ce150, first_0x4ce150, (&seat_named), &g_repeats_zzzze);
static const uint8_t first_0x7ff180[] = {0x6a, 0xff, 0x68, 0x57, 0xb9, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::StubLacksShape", 0x7ff180, first_0x7ff180, (&stub_lacks_shape), &g_repeats_zzzze);
static const uint8_t first_0xc17070[] = {0x6a, 0xff, 0x68, 0xd8, 0xf8, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::FileFound", 0xc17070, first_0xc17070, (&file_found), &g_repeats_zzzze);
static const uint8_t first_0x75abf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0xd9};
REWRITE("RepeatsZZZZE::PersonDrawn", 0x75abf0, first_0x75abf0, (&person_drawn), &g_repeats_zzzze);
static const uint8_t first_0x5db4e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x45, 0x14, 0x53, 0x56};
REWRITE("RepeatsZZZZE::LineWayMade", 0x5db4e0, first_0x5db4e0, (&line_way_made), &g_repeats_zzzze);
static const uint8_t first_0x4d0490[] = {0x6a, 0xff, 0x68, 0x48, 0x3f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZE::SeatLookedFrom", 0x4d0490, first_0x4d0490, (&seat_looked_from), &g_repeats_zzzze);
