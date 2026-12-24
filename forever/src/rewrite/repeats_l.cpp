// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the game's own pictures and
// texts put in the language chosen, a line of a list of files read, folders searched for styles, where a campaign is kept, a train found
// by name, what an entrance's buttons say, a ride and an animal's things told of something, a file put where the last one was, copies
// made, what a guest or an animal is called, where a piece would be joined, a coaster's picture window, and two things let go.
#include "game_text.h"
#include "growing_text.h"
#include "in_place_call.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_l;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void ended(void *thing) { if (thing) ask(thing, 0, 1u); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block *joined(const char *first, Block *to, const Block &second) { return ((Block * (__fastcall *)(Block *, const char *, const Block *))0x403ce0)(to, first, &second); }
Block one_of_the_games(uint32_t address) { return wide_or_none(at<const uint16_t *>(address)); }
void put_for(Block &text, const Block &what, const Block &with) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text, &what, &with); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }
template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))function)(thing); }
void said_anew(Block &text, const char *words) {   // (what it said is let go first)
    let_go(text);
    text = wide_text(words);
}
bool says(const Block &text, const char *words) {
    const Text other(wide_text(words));
    return tell(0xbce970, (void *)&text, &other.block) == 0;
}
struct Bytes : Text {   // the same text in bytes
    explicit Bytes(const Block &from) { tell(0xbd01c0, &block, &from); }
};
uint8_t asked_of_file(uint32_t function, const Block &path) {
    const Bytes in_bytes(path);
    return of<uint8_t>(function, &in_bytes.block);
}
// something found by name in one of the game's tables
struct Found {
    uint32_t room[16];
    Found() {}
    Found(const char *name, uint32_t table) { tell(0x4040f0, this, name, table, 1u); }
    Found(const Found &) = delete;
    ~Found() { of(0xbd1880, room); }
    bool is_there() { return tell<uint8_t>(0xbd1420, room, 0u) != 0; }
};

// ---- the language's own files --------------------------------------------------------------------------------------------------
enum : uint32_t { TABLES = 0x1106d50 };
enum : uint32_t { GIVEN = 0x34 };   // (the size of one handed on; opening a file gives a word more)
struct Source { uint8_t room[0x38]; };   // where a table's things come from; it knows its own address
void source_let_go(Source &source) { of(0xbd99e0, &source); }
void table_from(uint32_t which, const void *source) { tell(0xbd9d20, tell<void *>(0xbdbe60, (void *)(uintptr_t)TABLES, which), source); }
void table_from_folder(uint32_t which, const Block &folder) {
    const Bytes path(folder);
    Source source;
    const auto now = [](uint8_t *area, void *) -> void { tell(0xbd9c10, area, (uint32_t)TABLES); };
    const uint32_t made = call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&source, (uint32_t)(uintptr_t)&path.block, GIVEN, now, nullptr);
    table_from(which, (const void *)(uintptr_t)made);
    source_let_go(source);
}
bool folder_is_there(const Block &folder) { return asked_of_file(0xbdac20, folder) != 0; }
// names numbered from 0, as many as there are, put in a list
void names_listed(const char *name, uint32_t list, uint32_t count) {
    char numbered[0x80];
    const auto number = [&](int32_t n) { print(numbered, "%s%04d", name, n); };
    ((void(__cdecl *)(void *))0xbce010)(at<void *>(list));
    int32_t n = 0;
    for (;; n++) {
        number(n);
        Found one(numbered, TABLES);
        if (!one.is_there()) break;
    }
    at(count) = n;
    at<void *>(list) = ((void *(__cdecl *)(uint32_t))0xbcdfd0)(n * 4);
    while (--n >= 0) {
        number(n);
        const Found one(numbered, TABLES);
        at<uint32_t *>(list)[n] = one.room[2];
    }
}
void __cdecl language_files() {
    g_repeats_l++;
    if (!at<uint8_t>(0x1106d30)) return;
    enum : uint32_t { CHOSEN = 0x453630, FALLBACK = 0x453340 };
    const auto in_gui = [](Block *to, uint32_t language) {   // (`to` made)
        Text its;
        const Block *const name = of<const Block *>(language, &its.block);
        const Text gui(wide_text("GUI\\"));
        joined(gui.block, to, *name);
    };
    const auto changed_to = [](Block &folder, uint32_t language) {
        Text its;
        const Block *const name = of<const Block *>(language, &its.block);
        const Text gui(wide_text("GUI\\"));
        Text whole;
        text_shared(folder, *joined(gui.block, &whole.block, *name));
    };
    Text folder;
    in_gui(&folder.block, CHOSEN);
    if (!folder_is_there(folder.block)) changed_to(folder.block, FALLBACK);
    singleton<uint32_t>(0xbdadc0);
    if (void *const screen = at<void *>(0x12f4618)) {   // pictures for a screen as wide as this
        GrowingWide sized(no_wide_text());
        const uint32_t wide = field(screen, 4);
        said_anew(sized.block, wide <= 640 ? "GUI\\640\\" : wide <= 800 ? "GUI\\800\\" : wide <= 1024 ? "GUI\\1024\\" : "GUI\\1280\\");
        {
            Text its;
            const Block language = *of<const Block *>(CHOSEN, &its.block);
            sized.add(language->wide, language->length);
        }
        if (folder_is_there(sized.block)) table_from_folder(1, sized.block);
        else {
            Source none;
            table_from(1, of<const void *>(0xbd9ad0, &none));
            source_let_go(none);
        }
    }
    table_from_folder(2, folder.block);
    Text texts(no_wide_text());
    if (at<uint8_t>(0x1106d3c)) changed_to(texts.block, FALLBACK);
    else text_shared(texts.block, folder.block);
    table_from_folder(3, texts.block);
    {
        Source own;
        tell(0xbd9ba0, &own, 0x13d0e0cu);
        table_from(4, &own);
        source_let_go(own);
    }
    singleton<uint32_t>(0xbd9fa0);
    names_listed("GuestName_Male", 0x1106d20, 0x1106d28);
    names_listed("GuestName_Female", 0x1106d34, 0x1106d2c);
    names_listed("GuestNameSuffix", 0x1106d38, 0x1106d24);
    singleton<uint32_t>(0x452e40);
}

// ---- a line of a list of files -------------------------------------------------------------------------------------------------
// "file*other*y": a file, what goes with it, and whether to. True for a line to go on after without having done anything.
bool __thiscall file_line_read(uint8_t *self, const char *line, uint8_t *is_missing) {
    g_repeats_l++;
    enum { BEFORE, FILE, OTHER, HOW };
    Text file(no_wide_text()), other(no_wide_text());
    char word[0x400];
    char *end = word;
    int state = BEFORE;
    const auto word_kept = [&](Block &in) {
        *end = 0;
        const Text made(wide_text(word));
        text_shared(in, made.block);
        end = word;
    };
    for (; *line; line++) {
        const char c = *line;
        if (state == BEFORE) {
            if (((int(__cdecl *)(int))0xdde895)(c)) continue;
            if (c == '#') return false;
            *end++ = c;
            state = FILE;
        } else if (state == FILE) {
            if (c == '*') word_kept(file.block), state = OTHER;
            else *end++ = c;
        } else if (state == OTHER) {
            if (c == '*') word_kept(other.block), state = HOW;
            else *end++ = c;
        } else {
            const auto part = [&](Block *to, uint32_t from, uint32_t count) { tell(0xbd0810, &file.block, to, from, count); };
            const uint32_t cut = tell(0xbcef20, &file.block, (uint32_t)'\\', ~0u);
            Text folder, name, whole;
            part(&folder.block, 0, cut);
            part(&name.block, cut + 1, file.block->length);
            {
                Text half;
                joined(*joined(field<Block>(self, 0x2c), &half.block, "\\"), &whole.block, folder.block);
            }
            const auto is_there = [&](const Text &in) {
                Block const its_name = name.shared();
                return tell<uint8_t>(0x53d720, self, in.shared(), its_name) != 0;
            };
            bool own = false;
            if (is_there(whole)) own = true;
            else {
                Text games;
                {
                    Text root, place;
                    const Block *const its_place = of<const Block *>(0x458150, &root.block);
                    const Block *const its_root = of<const Block *>(0x458170, &place.block);
                    Text a, b, c;
                    joined(*joined(*joined(*joined(*its_root, &a.block, "\\"), &b.block, *its_place), &c.block, "\\"), &games.block, folder.block);
                }
                if (!is_there(games)) {
                    if (is_missing) *is_missing = 1;
                    return false;
                }
            }
            const auto put = [&](const Text &with) { tell(0x53eb40, self, &name.block, &with.block, &folder.block, (uint32_t)own); };
            if (c == 'y' || c == 'Y') put(other);
            else if (c == 'n' || c == 'N') put(Text(wide_text("")));
            else return true;
            return false;
        }
    }
    return state != BEFORE;
}

// ---- styles looked for in a folder and those in it -----------------------------------------------------------------------------
void __thiscall styles_found(uint8_t *self, const Block *folder) {
    g_repeats_l++;
    struct { uint32_t unknown; void *it; } files;
    {
        const Text every(made_by(0xbcfb10, "*.*"));
        const Bytes in(*folder);
        tell(0xbe5570, &files, &in.block, &every.block);
    }
    enum { NEXT = 8, MORE = 4, IS_FOLDER = 0x10 };
    const auto looked_in = [&](const Text &name) {
        if (ask<uint8_t>(files.it, IS_FOLDER)) {
            if (says(name.block, ".") || says(name.block, "..")) return;
            Text half, inner;
            tell(0x8821a0, self, joined(*joined(*folder, &half.block, "\\"), &inner.block, name.block));
            return;
        }
        Text style;
        {
            const Text first(wide_text("Style"));
            joined(first.block, &style.block, ".common.ovl");
        }
        uint8_t compared = 0;
        if (tell(0xcd5640, &compared, &name.block, &style.block)) return;
        Text half, whole;
        tell(0x881ee0, self, joined(*joined(*folder, &half.block, "\\"), &whole.block, "Style"));
    };
    while (ask<uint8_t>(files.it, MORE)) {
        Text name;
        {
            Text its;
            tell(0xbcfef0, &name.block, tell(0x4042d0, &files, &its.block));
        }
        looked_in(name);
        ask(files.it, NEXT);
    }
    of(0xbe47b0, &files);
}

// ---- where a campaign is kept --------------------------------------------------------------------------------------------------
Block *__fastcall campaign_folder(Block *to, uint32_t number) {
    g_repeats_l++;
    struct Campaigns {   // the folder all are in
        Text user, root, a, b;
        void put(Block *in) {
            const Block *const its_user = of<const Block *>(0x458150, &user.block);
            const Block *const its_root = of<const Block *>(0x458130, &root.block);
            joined(*joined(*joined(*its_root, &a.block, "\\"), &b.block, *its_user), in, "\\Campaigns\\");
        }
    };
    if (number == ~0u) {
        Campaigns().put(to);
        return to;
    }
    Text digits, named;
    const Block *const its_digits = ((const Block *(__fastcall *)(Block *, uint32_t))0xcd23d0)(&digits.block, number);
    const Bytes name(*joined("AOP_FSName_", &named.block, *its_digits));
    const GameTextRef found(name);
    Campaigns campaigns;
    Text all, whole;
    campaigns.put(&all.block);
    joined(*tell<Block *>(0x4420e0, &all.block, &whole.block, found.chars), to, "\\");
    return to;
}

// ---- a train by its name -------------------------------------------------------------------------------------------------------
void *__fastcall train_by_name(uint8_t *self, const Block *name, const Block *ride, const Block *folder) {
    g_repeats_l++;
    Found train;
    const auto in = [name](const Text &where, void *to) { return ((const void *(__fastcall *)(const Block *, const Block *, void *))0x5a6bd0)(&where.block, name, to); };
    in(Text(wide_text("Cars")), train.room);
    for (const char *const where : (const char *const[]){"Cars\\CoasterCars", "Cars\\TrackedRideCars"}) {
        if (train.is_there()) continue;
        const Text place(wide_text(where));
        Found other;
        tell(0xbd14e0, train.room, in(place, other.room));
    }
    if (!train.is_there()) {   // in the ride's own folder
        const Bytes place(*folder), its_name(*name);
        Source source;
        const uint32_t table = tell(0x496610, singleton(0x496040), &source, &place.block);
        {
            Found other;
            tell(0xbd14e0, train.room, tell(0x560c60, other.room, &its_name.block, table, 1u));
        }
        source_let_go(source);
    }
    if (at(0x1103b9c) && !train.is_there()) {
        Text words;
        {
            Text a, b;
            joined(*joined(*joined("TrackedRide: ", &a.block, *ride), &b.block, ", Unresolved RideTrain: "), &words.block, *name);
        }
        const Text title(wide_text("Unresolved RideTrain (DebugAids message)"));
        ((void(__fastcall *)(const Block *, const Block *))0x468450)(&words.block, &title.block);
    }
    tell(0xbd1800, self, train.room);
    field(self, 0) = 0xf2e03c;
    return self;
}

// ---- what an entrance's buttons say --------------------------------------------------------------------------------------------
void __thiscall entrance_buttons(uint8_t *self, bool always) {
    g_repeats_l++;
    enum : uint32_t { CANNOT = 0x400000 };
    const auto set = [=](uint32_t place, bool can, const char *why_not) {
        const auto button = [=] { return field<uint8_t *>(self, place); };
        if (!(field(button(), 0x94) & CANNOT) == can && !always) return;
        if (can) {
            field(button(), 0x94) &= ~CANNOT;
            return;
        }
        Block words;
        {
            const GameTextRef found(why_not);
            words = wide_or_none(found.chars);
        }
        const Text why(words);
        field(button(), 0x94) |= CANNOT;
        text_shared(field<Block>(button(), 0x124), why.block);
    };
    const auto has_station = [self] { return ask<int32_t>(field<void *>(self, 0x118), 0x138) > 0; };
    if (field(self, 0x15c) && field(self, 0x118)) set(0x15c, has_station(), "CantPlaceEntranceAsRideHasNoStation");
    if (field(self, 0x160) && field(self, 0x118)) set(0x160, has_station(), "CantPlaceExitAsRideHasNoStation");
    if (field(self, 0x174) && field(self, 0x11c)) set(0x174, of<uint8_t>(0x5a3d60, field<void *>(self, 0x11c)) != 0, "CantChooseFenceAsRideIsNotPlaced");
}

// ---- a track's pieces and things told of something -----------------------------------------------------------------------------
void __thiscall track_told(uint8_t *self, void **what) {
    g_repeats_l++;
    tell(0x5e64f0, self, *what);
    uint8_t *piece = of<uint8_t *>(0x5d4fd0, self);
    while (piece) {
        tell(0x5cd4f0, piece, what);
        piece = kept_part<0x12f5608>(piece + 0x15c);
        if (piece == kept_part<0x12f5608>(self + 0x70)) break;   // (round again)
    }
    for (const uint32_t all : (const uint32_t[]){0xec, 0xf4, 0xfc})
        for (int32_t i = 0; i < field<int32_t>(self, all + 4); i++) ask(kept_part<0x12f537c>(field<uint8_t *>(self, all) + i * 0x1c + 4), 0x24, *what);
}

// ---- copies made ---------------------------------------------------------------------------------------------------------------
void *__thiscall four_copied(uint8_t *self, uint8_t *from) {
    g_repeats_l++;
    tell(0x800a80, self, at(0x13ce60c), 0u, 0u);
    field(self, 0) = 0xf968e8, field(self, 4) = 0xf968e4;
    field(self, 0x40) = field(from, 0x40);
    field<Block>(self, 0x44) = field<Block>(from, 0x44);
    field<Block>(self, 0x44)->holders++;
    for (uint32_t one = 0x48; one < 0x48 + 4 * 0x1c; one += 0x1c) {
        void *made = memory(0x58);
        if (made) made = tell<void *>(0x9d8210, made, kept_part<0x13ce450>(from + one + 4));
        uint8_t *const reference = self + one;
        in_place::reference_to((uint32_t *)reference, made);
        field(reference, 0) = 0xf7ff1c;
        field<void *>(reference, 0x14) = made;
        reference[0x18] = 1;
    }
    field(self, 0xb8) = field(from, 0xb8);
    return self;
}
void *__fastcall another_like_it(uint8_t *self) {
    g_repeats_l++;
    enum : uint32_t { ITS = 0x1341508 };
    uint8_t *made = (uint8_t *)memory(0xc8);
    if (made) made = tell<uint8_t *>(0x9ccb20, made, 0u, 0u, 0u);
    void *const of_what = of<void *>(0x9cb730, part_of(self + 0x48, ITS));
    uint8_t *const reference = made + 0x44;
    forget(reference);
    refer(reference, tell<uint8_t *>(0x805700, of_what));
    const auto same = [=](uint32_t from, uint32_t to) {
        for (; from < to; from += 4) field(made, from) = field(self, from);
    };
    same(0x58, 0xa0);
    uint8_t *const part = part_of(made + 0x48, ITS);
    field<uint8_t *>(made, 0xa0) = part;
    of(0x9c60a0, part);
    same(0xa8, 0xc4);
    return made;
}

// ---- a file put where the last one was -----------------------------------------------------------------------------------------
void __thiscall last_one_kept(const Block *folder, const Block *name) {
    g_repeats_l++;
    const auto path = [=](Block *to, const char *kind) {
        Text half;
        joined(*joined(*folder, &half.block, *name), to, kind);
    };
    Text now, before;
    path(&now.block, ".dat"), path(&before.block, ".bak");
    enum : uint32_t { IS_THERE = 0xbe45e0, REMOVE = 0xbe4650 };
    if (!asked_of_file(IS_THERE, now.block)) return;
    if (asked_of_file(IS_THERE, before.block)) asked_of_file(REMOVE, before.block);
    const Bytes to(before.block), from(now.block);
    ((void(__fastcall *)(const Block *, const Block *))0xbe46c0)(&from.block, &to.block);
}

// ---- what a keeper looks for next ----------------------------------------------------------------------------------------------
void __fastcall next_looked_for(uint8_t *self) {
    g_repeats_l++;
    enum { FIRST = 1, SECOND = 2, THIRD = 4 };
    const float FAR_AWAY = 40.0f;
    uint32_t from[4];
    const auto here = [&] {
        for (uint32_t i = 0; i < 3; i++) from[i] = field(self, 0x80 + i * 4);
        return from;
    };
    const auto wanted = [self] { return field(self, 0x4e0); };
    const auto goes_to = [self](void *found, uint32_t state, uint32_t how) {
        uint8_t *const aim = self + 0x1bc;
        forget(aim);
        refer(aim, tell<uint8_t *>(0x805700, found));
        field(self, 0x190) = state, field(self, 0x194) = 0;
        tell(0x7ec730, self, how);
    };
    if (self[0x408] & FIRST)
        if (void *const found = ((void *(__fastcall *)(uint32_t *, uint32_t, float, uint32_t, uint32_t))0x79b5d0)(here(), wanted(), FAR_AWAY, 0x10, 0)) {
            field(found, 0xa8) = 1;
            return goes_to(found, 0xe, 1);
        }
    if (self[0x408] & THIRD)
        if (void *const found = ((void *(__fastcall *)(uint32_t *, uint8_t, float, uint32_t, uint32_t))0x8195d0)(here(), 1, FAR_AWAY, 0, wanted())) {
            field(found, 0x5c) = 2;
            return goes_to(found, 0xf, 3);
        }
    if (self[0x408] & SECOND)
        if (void *const found = ((void *(__fastcall *)(uint32_t *, uint32_t, float))0x8b4b70)(here(), wanted(), FAR_AWAY)) {
            field(found, 0x64) = 1;
            return goes_to(found, 0x10, 2);
        }
    if (!field(self, 0x190)) of(0x7ec830, self);
}

// ---- let go --------------------------------------------------------------------------------------------------------------------
void __fastcall ground_tool_gone(uint8_t *self) {
    g_repeats_l++;
    enum : uint32_t { TERRAIN = 0x1311650 };
    static const struct { uint32_t place, table; } TABLES_[] = {{0, 0xf68b78}, {4, 0xf68b74}, {0x40, 0xf68b70}, {0x50, 0xf68b68}};
    for (const auto &one : TABLES_) field(self, one.place) = one.table;
    ended(field<void *>(self, 0x190));
    if (self[0x2c] & 1) {
        if (!at(TERRAIN)) {   // (made when there is none)
            if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
            if (!(at<uint8_t *>(TERRAIN)[0x2c] & 1)) of(0x800860, at<void *>(TERRAIN));
            tell(0x8d41b0, at<void *>(TERRAIN), 0x5au, 0x5au);
        }
        --field(at<void *>(TERRAIN), 0x58);
    }
    at(0x1306194) = 0;
    for (const uint32_t text : (const uint32_t[]){0x1e8, 0x1e0, 0x1dc, 0x1d8}) let_go(field<Block>(self, text));
    of(0x443fe0, self + 0x1c4);
    of(0x40f730, self + 0x194);
    let_go(field<Block>(self, 0x164));
    for (uint32_t one = 0x150; one >= 0x60; one -= 0x14) of(0x611ae0, self + one);
    field(self, 0x50) = 0xf304f0;
    of(0x440ed0, self + 0x40);
    of(0x800940, self);
}
void __fastcall four_let_go(uint8_t *self) {
    g_repeats_l++;
    field(self, 0) = 0xf95334, field(self, 4) = 0xf95330;
    ended(kept_part<0x13ce450>(self + 0x60)), ended(kept_part<0x13ce450>(self + 0x7c));
    ended(kept_part<0x13ce450>(self + 0x98)), ended(kept_part<0x13ce450>(self + 0xb4));
    ended(kept_part<0x13ce55c>(self + 0xd4));
    for (const uint32_t one : (const uint32_t[]){0xd0, 0xb0, 0x94, 0x78, 0x5c}) of(0x40f730, self + one);
    let_go(field<Block>(self, 0x54));
    of(0x800940, self);
}

// ---- what speeds are in --------------------------------------------------------------------------------------------------------
Block *__fastcall speeds_in(Block *to) {
    g_repeats_l++;
    enum { KILOMETRES, MILES, METRES };
    switch (at(0x10ee248)) {
    case KILOMETRES: {
        Text language;
        of(0x453630, &language.block);
        *to = wide_text(says(language.block, "Danish") || says(language.block, "Norwegian") ? "km/t" : "km/h");
        break;
    }
    case MILES: *to = wide_text("mph"); break;
    case METRES: *to = wide_text("m/s"); break;
    default: *to = wide_text("???"); break;
    }
    return to;
}

// ---- what an animal is called --------------------------------------------------------------------------------------------------
Block *__thiscall animal_called(uint8_t *self, Block *to, Block given) {   // (the name given is let go here)
    g_repeats_l++;
    Text name(given), whole;
    const auto tidied = [](Text &text) { of(0xcd28c0, &text.block), of(0xcd29f0, &text.block); };
    tidied(name);
    tell(0xb393e0, self, &whole.block);
    {
        const Text what(wide_text("%NAME%"));
        put_for(whole.block, what.block, name.block);
    }
    {
        const Text species(wide_or_none(field<const uint16_t *>(of<void *>(0xb44ef0, self), 0x3c))), what(wide_text("%SPECIES%"));
        put_for(whole.block, what.block, species.block);
    }
    {
        const Text what(wide_text("%SUFFIX%"));
        Text suffix;
        put_for(whole.block, what.block, *tell<const Block *>(0xb38560, self, &suffix.block));
    }
    tidied(whole);
    *to = whole.shared();
    return to;
}

// ---- where a piece would be joined ---------------------------------------------------------------------------------------------
void __thiscall piece_joined(uint8_t *self, uint32_t backwards, uint32_t how) {
    g_repeats_l++;
    const auto cars = [self] { return kept_part<0x12f54e0>(self + 0x54); };
    uint8_t *const kind = field<uint8_t *>(of<void *>(0x59acc0, cars()), 0x6f4);
    const auto slope = [&](uint32_t of_one, uint32_t of_two) {   // (two abreast, when its kind has them)
        return field(kind, cars()[0xb4] && of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, kind))[1] >= 2 ? of_two : of_one);
    };
    const bool is_back = (uint8_t)backwards;
    const auto end = [&] { return slope(0xdc, 0x13c); };
    const auto start = [&] { return slope(0xd4, 0x134); };
    const uint32_t near_one = is_back ? end() : start();
    const uint32_t other = is_back ? start() : end();
    const uint32_t beyond = is_back ? slope(0xe0, 0x140) : slope(0xd8, 0x138);
    const auto last = [self] { return of<uint8_t *>(0x5d5030, self); };
    const auto is_only_one = [&] {   // (the one piece there is, and it the other way round)
        if (!last()) return false;
        uint8_t *const one = last();
        return one == of<uint8_t *>(0x5d4fd0, self) && other && ask(last() + 0x40, 0x94) == other;
    };
    if (is_only_one()) {
        if (last()[0x190] == !is_back) of(0x5c6160, last());
    } else tell(0x5e9d60, self, backwards, near_one, beyond, how, 1u);
    tell(0x59c270, cars(), 0u, 0u);
}

// ---- a picture's window --------------------------------------------------------------------------------------------------------
void *__thiscall picture_window(uint8_t *self, uint8_t *maker, Block *label, uint8_t *about, uint32_t a, uint32_t b) {
    g_repeats_l++;
    enum : uint32_t { KNOWN = 0x1310ed0 };
    const auto made = [&](const Block *its_label) { tell(0x675be0, self, maker ? maker : at<uint8_t *>(KNOWN), its_label, about, a); };
    if (label) {
        {
            const char *const kind = field<const char *>(at<void *>(KNOWN), 8);
            const Text first(kind ? wide_text(kind) : no_wide_text());
            Text half, whole;
            text_shared(*label, *joined(*joined(first.block, &half.block, ":"), &whole.block, *label));
        }
        made(label);
    } else {
        Text its;
        made(tell<const Block *>(0x41c740, &its.block, at(KNOWN)));
    }
    uint8_t *park = at<uint8_t *>(0x1305dd8);
    if (!park) park = singleton<uint8_t *>(0x6c1da0);
    uint8_t *const listener = self + 0x158;
    tell(0x483db0, listener, park ? park + 0x40 : nullptr);
    static const struct { uint32_t place, table; } TABLES_[] = {{0, 0xf786c8}, {4, 0xf786b0}, {0x108, 0xf786ac}, {0x118, 0xf786a4}, {0x158, 0xf786a0}};
    for (const auto &one : TABLES_) field(self, one.place) = one.table;
    field(self, 0x16c) = 0;
    field(self, 0x170) = b;
    if (!maker) at<uint8_t *>(KNOWN)[4] = 1;
    uint8_t *const picture = field<uint8_t *>(about, 0xcc);
    field<uint8_t *>(self, 0x168) = picture;
    field(self, 0x14c) = field(about, 0xc0);
    field(self, 0x150) = field(picture, 0x48) + 0x16;
    static const uint32_t NAMES[] = {0x12f99ec, 0x12ffa84, 0x12fdbc8, 0x12ffbb8, 0x12fd324, 0x1304a08, 0x12fdc00, 0x13004e8};
    const uint32_t size = (field(picture, 8) & 0xffff) - 1;
    if (size < sizeof NAMES / sizeof *NAMES) {
        const Text name(one_of_the_games(NAMES[size]));
        tell(0x41bea0, field<void *>(self, 0x148), &name.block);
    } else {
        char words[0x20];
        print(words, "%d x %d", field(picture, 0x10), field(picture, 0x14));
        tell(0x4d7e70, field<void *>(self, 0x148), words);
    }
    of(0x870010, listener);
    return self;
}

// ---- what a guest is up to -----------------------------------------------------------------------------------------------------
Block *__thiscall staff_up_to(uint8_t *self, Block *to) {
    g_repeats_l++;
    enum : uint32_t { NAMED = 0x12f4c64, GROUP = 0x130aba4 };
    Text name(no_wide_text()), about(no_wide_text());
    // (it goes to: the first it has chosen, or the thing it is at, or what that is in)
    const auto whose = [self]() -> uint8_t * {
        if (void *const chosen = *field<void **>(self, 0x540))
            if (uint8_t *const part = part_of((uint8_t *)field<void *>(field<void *>(self, 0x540), 8) + 0x18, NAMED)) return part;
        void *const at_it = &field<void *>(self, 0x510);
        if (uint8_t *const part = part_of(at_it, NAMED)) return part;
        uint8_t *const group = part_of(at_it, GROUP);
        if (!group) return nullptr;
        struct { uint8_t unknown[0xc]; void *object; } holder;
        holder.object = of<void *>(0x7f5fc0, group);
        return holder.object ? (uint8_t *)find_interface((uint8_t *)&holder, (const int32_t *)(uintptr_t)NAMED) : nullptr;
    };
    if (uint8_t *const part = whose()) {
        text_shared(name.block, *of<const Block *>(0x4c0850, part));
        const Text close(wide_text(")")), open(wide_text(" ("));
        Text half, whole;
        text_shared(about.block, *joined(*joined(open.block, &half.block, name.block), &whole.block, close.block));
    }
    static const uint32_t DOING[] = {0x12fa728, 0x12fa728, 0x13051e8, 0x1301534, 0x1301534, 0x12fa2e4, 0x12fa2e4, 0x13051e8, 0x12faa00, 0x12faa00, 0x12f8690};
    const uint32_t state = field(self, 0x190) - 0xe;
    if (state < sizeof DOING / sizeof *DOING) ((void(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(to, at<const uint16_t *>(DOING[state]), &about.block);
    else tell(0x7c8b10, self, to);
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x453f30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3d, 0xa9, 0xe0, 0x00, 0x50};
REWRITE("RepeatsL::LanguageFiles", 0x453f30, first_0x453f30, (&language_files), &g_repeats_l);
static const uint8_t first_0x53fbd0[] = {0x6a, 0xff, 0x68, 0x7f, 0xc3, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::FileLineRead", 0x53fbd0, first_0x53fbd0, (&file_line_read), &g_repeats_l);
static const uint8_t first_0x8821a0[] = {0x6a, 0xff, 0x68, 0x14, 0x3f, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::StylesFound", 0x8821a0, first_0x8821a0, (&styles_found), &g_repeats_l);
static const uint8_t first_0xa52740[] = {0x6a, 0xff, 0x68, 0xc9, 0x13, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::CampaignFolder", 0xa52740, first_0xa52740, (&campaign_folder), &g_repeats_l);
static const uint8_t first_0x5a6db0[] = {0x6a, 0xff, 0x68, 0x6f, 0x2d, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::TrainByName", 0x5a6db0, first_0x5a6db0, (&train_by_name), &g_repeats_l);
static const uint8_t first_0x4d9b10[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x71, 0x4e, 0xe1, 0x00, 0x50};
REWRITE("RepeatsL::EntranceButtons", 0x4d9b10, first_0x4d9b10, (&entrance_buttons), &g_repeats_l);
static const uint8_t first_0x5e7520[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x08, 0x57, 0x51};
REWRITE("RepeatsL::TrackTold", 0x5e7520, first_0x5e7520, (&track_told), &g_repeats_l);
static const uint8_t first_0xaf6480[] = {0x6a, 0xff, 0x68, 0x93, 0xe1, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::FourCopied", 0xaf6480, first_0xaf6480, (&four_copied), &g_repeats_l);
static const uint8_t first_0x9cd440[] = {0x6a, 0xff, 0x68, 0x1b, 0x49, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::AnotherLikeIt", 0x9cd440, first_0x9cd440, (&another_like_it), &g_repeats_l);
static const uint8_t first_0xa04010[] = {0x6a, 0xff, 0x68, 0x58, 0x88, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::LastOneKept", 0xa04010, first_0xa04010, (&last_one_kept), &g_repeats_l);
static const uint8_t first_0x798370[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0xf6};
REWRITE("RepeatsL::NextLookedFor", 0x798370, first_0x798370, (&next_looked_for), &g_repeats_l);
static const uint8_t first_0x704e70[] = {0x6a, 0xff, 0x68, 0xf3, 0x94, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::GroundToolGone", 0x704e70, first_0x704e70, (&ground_tool_gone), &g_repeats_l);
static const uint8_t first_0xad8400[] = {0x6a, 0xff, 0x68, 0x53, 0xb2, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::FourLetGo", 0xad8400, first_0xad8400, (&four_let_go), &g_repeats_l);
static const uint8_t first_0x49cfb0[] = {0x6a, 0xff, 0x68, 0xf5, 0xfc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::SpeedsIn", 0x49cfb0, first_0x49cfb0, (&speeds_in), &g_repeats_l);
static const uint8_t first_0xb3c160[] = {0x6a, 0xff, 0x68, 0xcd, 0x3c, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::AnimalCalled", 0xb3c160, first_0xb3c160, (&animal_called), &g_repeats_l);
static const uint8_t first_0x5ea110[] = {0x51, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x68, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46};
REWRITE("RepeatsL::PieceJoined", 0x5ea110, first_0x5ea110, (&piece_joined), &g_repeats_l);
static const uint8_t first_0x870210[] = {0x6a, 0xff, 0x68, 0x5a, 0x28, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::PictureWindow", 0x870210, first_0x870210, (&picture_window), &g_repeats_l);
static const uint8_t first_0x79f040[] = {0x6a, 0xff, 0x68, 0x7f, 0x58, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsL::StaffUpTo", 0x79f040, first_0x79f040, (&staff_up_to), &g_repeats_l);
