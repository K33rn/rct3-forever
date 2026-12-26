// More of the same kind: windows made with all that is in them, a file opened by where it is, an objective said in words, a thing loaded from a
// file, what a train carries looked at again, a skeleton for a model.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzza;
const uint32_t REFERENCE_SIZE = 0x1c;

struct Listed { Listed *next, *prev; void *its; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
Block words_from(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }
// a window made as its kind: "its kind:the name", or the kind's own name when it has none
template <class F> void window_made(uint8_t *kind, Text *name, F makes) {
    if (name) {
        {
            const Text start(words_from(in<const char *>(kind, 8)));
            Text middle, whole;
            joined(start.block, &middle.block, ":");
            text_shared(name->block, *joined(middle.block, &whole.block, name->block));
            let_go(whole.handed_over());
            let_go(middle.handed_over());
        }
        makes(name);
    } else {
        Text own;
        makes(tell<Text *>(0x41c740, &own, kind));
    }
}
void is_in(void *part, uint32_t what, void *window) { tell(0x6b1330, part, what, window); }
void *picture_made(uint32_t size) {
    void *const room = memory(0x118);
    return room ? tell<void *>(0x6ab2a0, room, 0u, 0u, size) : nullptr;
}

// ---- 0x675be0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall goal_shown(uint8_t *self, uint8_t *maker, Text *name, void *scenario, uint32_t what) {   // a scenario's entry in a list, with the badge that was won
    g_repeats_zzzzza++;
    enum : uint32_t { KIND = 0x12f81e4, PLAN = 0x13412b8, GOALS = 0x12f0020, BADGES = 0x130ac28, BADGES_KNOWN = 0x130ac24, TEXTS = 0x1303cfc };
    enum : uint32_t { NODE = 0x118, CHOICE = 0x11c, WHAT = 0x128, ITS_SCENARIO = 0x12c, HOW_HARD = 0x140, PICTURE = 0x144, SECOND = 0x148, BADGE = 0x154, HEADING = 0xd4, LABEL = 0xd8, LABEL_TEXT = 0x114 };
    enum : uint32_t { HOW_HARD_IS_IT = 0x4d, CHOICES = 0x58, PICTURE_OF = 0xc, STEPS_WON = 0x18, STEPS = 0x1c };
    const int32_t BADGES_MANY = 2;
    window_made(at<uint8_t *>(KIND), name, [&](Text *its) { tell(0x672520, self, maker ? maker : at<uint8_t *>(KIND), its); });
    of(0x441030, self + 0x108);
    in(self, NODE) = 0xf3cf10;
    in<void *>(self, NODE + 0xc) = self + NODE;
    in(self, NODE + 4) = in(self, NODE + 8) = 0;
    in(self, WHAT) = what;
    static const uint32_t TABLES[][2] = {{0x108, 0xf50040}, {0, 0xf4ff20}, {4, 0xf4ff0c}, {NODE, 0xf4ff04}};
    tables_set(self, TABLES);
    in_place::reference_to(&in(self, ITS_SCENARIO), scenario);
    in<void *>(self, PICTURE) = picture_made(0x210);
    in<void *>(self, SECOND) = picture_made(0x210);
    in(self, 0x14c) = in(self, 0x150) = in(self, BADGE) = 0;
    if (!maker) at<uint8_t *>(KIND)[4] = 1;
    is_in(in<void *>(self, PICTURE), 6, self);
    is_in(in<void *>(self, SECOND), 6, self);
    uint8_t *const plan = part_in(scenario, PLAN), *const goals = part_in(scenario, GOALS);
    if (plan) {
        in(self, HOW_HARD) = plan[HOW_HARD_IS_IT];
        Node *const link = (Node *)(self + CHOICE), *const end = in<Node *>(plan, CHOICES);   // (last of them)
        link->prev = end->prev;
        end->prev->next = link;
        link->next = end;
        end->prev = link;
    }
    if (!goals) return self;
    if (ask(goals, PICTURE_OF, 0u)) tell(0x6b01e0, in<void *>(self, HEADING), ask(goals, PICTURE_OF, 0u), 0u);
    const int32_t won = ask<int32_t>(goals, STEPS_WON), steps = ask<int32_t>(goals, STEPS);
    const auto has_badge = [](int32_t which) {
        if (!at<uint8_t>(BADGES_KNOWN)) of(0x80a7f0, &at(BADGES));
        return (at(BADGES) >> which & 1) != 0;
    };
    const auto badge_shown = [self](int32_t which) {
        void *const room = memory(0xd4);
        void *&badge = in<void *>(self, BADGE);
        badge = room ? tell<void *>(0x6af7e0, room, 0u, 0u) : nullptr;
        Text path;
        {
            Text number;
            joined("ObjectSelectionWindow_AOPBadge_", &path.block, *numbered(&number.block, which));
        }
        {
            const Bytes its(path.block);
            Found found;
            tell(0x6b01e0, badge, in(tell<void *>(0x41cab0, &found, &its.block, (uint32_t)TEXTS, 1u), 8), 0u);
        }
        is_in(badge, 6, self);
    };
    if (won > 0) badge_shown(won - 1);
    else if (steps > 0)
        for (int32_t which = steps - 1; which < BADGES_MANY; which++)
            if (has_badge(which)) {
                badge_shown(which);
                break;
            }
    Text said;
    text_shared(in<Block>(in<void *>(self, LABEL), LABEL_TEXT), *ask<const Block *>(goals, 0, &said.block));
    return self;
}

// ---- 0xc547e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *bytes_part(const Block &text, Block *to, uint32_t from, int32_t count) { return tell<Block *>(0xbd0e90, (void *)&text, to, from, count); }
void __thiscall held_within(uint8_t *self, uint8_t *archive) {   // opened as a file in the folder of the archive's name
    g_repeats_zzzzza++;
    enum : uint32_t { KIND = 4, NAME = 0x38, FILE = 0xe8, ARCHIVE = 0xec, KINDS = 0x10f3208, KINDS_MANY = 15, MADE_MANY = 0x13e6c3c, HOLDERS = 0x34, ITS_FILE = 0x20, FLAGS = 0x10, HELD = 0x28, USES = 0x2c };
    struct Kind { uint8_t is_kept, is_later, unknown2[0xa]; };
    enum Flags : uint32_t { IS_WRONG = 2, IS_ENDED = 0x40, IS_OPEN = 0x2000, IS_COUNTED = 0x20000 };
    enum : uint32_t { ENDING = 4, DRIVE = 7 };
    in<uint8_t *>(self, ARCHIVE) = archive;
    in(archive, HOLDERS)++;
    const auto its_kind = [self]() -> const Kind & {
        const int32_t kind = in<int32_t>(self, KIND);
        if (kind <= -1) __builtin_debugtrap();
        if (kind >= (int32_t)KINDS_MANY) __builtin_debugtrap();
        return at<Kind[KINDS_MANY]>(KINDS)[kind];
    };
    uint8_t *&file = in<uint8_t *>(self, FILE);
    if (!its_kind().is_kept || !its_kind().is_later) {
        file = nullptr;
        return;
    }
    if (file) __builtin_debugtrap();
    Text name(in<Block>(in<void *>(in<void *>(self, ARCHIVE), ITS_FILE), NAME));
    name.shared();
    tell(0xbd0350, &name.block, name.block->length - ENDING);
    {
        const Text folder(made_by(0xbcfb10, ".dir/"));
        Text whole;
        const Block &more = *tell<const Block *>(0x7fbff0, (void *)&folder.block, &whole.block, self + NAME);
        const uint32_t many = more->length;
        tell(0xbd02b0, &name.block, name.block->length + many + 1);
        const char *const from = more->bytes;
        char *const to = name.block->bytes + name.block->length;
        uint32_t i = 0;
        for (; i < many && from[i]; i++) to[i] = from[i];
        to[i] = 0;
        name.block->length += many;
        let_go(whole.handed_over());
    }
    const auto only_from = [&name](uint32_t from) {
        Text part;
        text_shared(name.block, *bytes_part(name.block, &part.block, from, -1));
    };
    bool is_on_disc;
    {
        Text start;
        const Block &its = *bytes_part(name.block, &start.block, 0, DRIVE);
        const Text drive(made_by(0xbcfb10, "cdrom0:"));
        is_on_disc = tell<int32_t>(0xbcf040, (void *)&its, &drive.block) == 0;
    }
    if (is_on_disc) {
        only_from(DRIVE);
        const auto first = [&name] { return own_byte((Text &&)name, 0); };
        if (first() == '\\' || first() == '/') only_from(1);
        const Text host(wide_text("host1:"));
        Text whole;
        const Bytes narrow(*joined_bytes(host.block, &whole.block, name.block));
        text_shared(name.block, narrow.block);
    }
    ((uint32_t(__fastcall *)(void *, const void *, uint32_t))0xc539c0)(&file, &name.block, 0);
    uint8_t *const opened = file;
    uint32_t &flags = in(opened, FLAGS);
    if (!(flags & IS_WRONG)) return;
    if (!(flags & IS_OPEN)) {
        ask(in<void *>(opened, HELD), 8);
        if (!(flags & IS_COUNTED)) at(MADE_MANY)++;
        flags |= IS_COUNTED;
        ask(in<void *>(opened, HELD), 4);
    }
    in(file, FLAGS) |= IS_ENDED;
    of(0xc51760, file + USES);
    if (file) ask(file, 4, 1u);
    file = nullptr;
}

// ---- 0x6d6ca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall when_said(uint8_t *self, Block *to, uint32_t is_short) {   // of an objective: at any time, or for how many months and from which
    g_repeats_zzzzza++;
    enum : uint32_t { MONTHS = 0x60, FROM = 0x68, HOW = 0x6c, HAS_FROM = 4, IS_TIMED = 0x60 };
    const auto month = [self](Block *said, uint8_t is_long) { return ((Block * (__fastcall *)(Block *, uint8_t, uint32_t))0x444780)(said, is_long, in(self, FROM)); };
    if (is_short || !ask<uint8_t>(self, IS_TIMED)) {
        *to = wide_text("");
        return to;
    }
    const uint32_t months = in(self, MONTHS);
    if (!months) {
        if (self[HOW] & HAS_FROM) month(to, 0);
        else *to = words_of(GameTextRef("ObjectiveCondition_AtAnyTime"));
        return to;
    }
    Text said(no_wide_text());
    const auto says = [&said](const char *name) {
        const GameTextRef found(name);
        let_go(said.block);
        said.block = words_of(found);
    };
    const auto then = [&said](const char *name) {
        const GameTextRef found(name);
        const uint16_t *const from = found.chars;
        uint32_t many = 0;
        while (from[many]) many++;
        room_for(said.block, said.block->length + many + 1);
        uint16_t *const its = said.block->wide + said.block->length;
        for (uint32_t i = 0; i < many; i++) its[i] = from[i];
        its[many] = 0;
        said.block->length += many;
    };
    if (months == 1) says("ObjectiveCondition_For1Month");
    else if (months == 2) says("ObjectiveCondition_For2Months");
    else if (months == 3) says("ObjectiveCondition_For3Months");
    else {
        char number[0x20];
        print(number, " %d ", months);
        says("ObjectiveCondition_ForManyMonths0");
        add_letters(said.block, number);
        then("ObjectiveCondition_ForManyMonths1");
    }
    if (self[HOW] & HAS_FROM) {
        add_letters(said.block, " ");
        then("ObjectiveCondition_TestedFrom0");
        {
            Text its;
            added(said.block, *month(&its.block, 1));
        }
        then("ObjectiveCondition_TestedFrom1");
    }
    *to = said.handed_over();
    return to;
}

// ---- 0x9ddc20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall options_made(uint8_t *self, uint8_t *maker, Text *name) {   // a window of pictures and sliders, six of the game's texts with them
    g_repeats_zzzzza++;
    enum : uint32_t { KIND = 0x134182c, OWN_KIND = 0x1341834, COLOUR = 0x10f0e58, SLIDES = 0x12f87c4, WINDOWS = 0x134180c, SHADES = 0x12fd300 };
    enum : uint32_t { BACK = 0xd4, PICTURES = 0xd8, FRONT = 0xe8, SLIDERS = 0xec, LISTS = 0xf8, TEXTS = 0x100, SCROLLS = 0x104, ITS_COLOUR = 0xe0, OF_WINDOW = 0x114, TEXTS_MANY = 6 };
    window_made(at<uint8_t *>(KIND), name, [&](Text *its) { tell(0x6af7e0, self, maker ? maker : at<uint8_t *>(KIND), its); });
    static const uint32_t TABLES[][2] = {{0, 0xf85640}, {4, 0xf8562c}};
    tables_set(self, TABLES);
    in<void *>(self, BACK) = picture_made(0x210);
    void *const front = memory(0x118);
    if (front) {
        {
            Text own;
            const Block *const its = tell<const Block *>(0x41c740, &own, at(OWN_KIND));
            tell(0x6aae60, front, at(OWN_KIND), its, 0x210u);
        }
        static const uint32_t FRONT_TABLES[][2] = {{0, 0xf85748}, {4, 0xf85734}};
        tables_set(front, FRONT_TABLES);
        in<void *>(front, OF_WINDOW) = self;
    }
    in<void *>(self, FRONT) = front;
    for (uint32_t i = 0; i < 2; i++) {
        void *const room = memory(0xd4);
        in<void *[2]>(self, LISTS)[i] = room ? tell<void *>(0x69a280, room, 0u, 0u, (uint32_t)SHADES, 0u) : nullptr;
    }
    void *const scrolls = memory(0x138);
    in<void *>(self, SCROLLS) = scrolls ? tell<void *>(0x9dc0d0, scrolls, 0u, 0u) : nullptr;
    if (!maker) at<uint8_t *>(KIND)[4] = 1;
    const auto coloured = [self](uint32_t which) {
        is_in(in<void *>(self, which), 6, self);
        in(in<void *>(self, which), ITS_COLOUR) = at(COLOUR);
    };
    coloured(BACK);
    for (uint32_t i = 0; i < 4; i++) is_in(in<void *[4]>(self, PICTURES)[i] = picture_made(8), 6, self);
    coloured(FRONT);
    for (int32_t i = 0; i < 3; i++) {
        void *const room = memory(0x13c);
        void *&slider = in<void *[3]>(self, SLIDERS)[i];
        slider = room ? tell<void *>(0x67be80, room, 0u, 0u, 0x14u, 1u) : nullptr;
        tell(0x67b3c0, slider, ((uint32_t(__fastcall *)(int32_t))0x9da3a0)(i), 0u);
        tell(0x67a7a0, slider, 1u);
        tell(0x67b800, slider, at(SLIDES), 1u);
        is_in(slider, 6, self);
    }
    is_in(in<void *[2]>(self, LISTS)[1], 7, self);
    is_in(in<void *[2]>(self, LISTS)[0], 7, self);
    void *const texts = memory(0xac);
    if (texts) {
        in(texts, 0) = 0xf7289c;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)((uint8_t *)texts + 4, REFERENCE_SIZE, TEXTS_MANY, 0x53b7d0, 0x402bd0);
    }
    in<void *>(self, TEXTS) = texts;
    static const uint32_t FROM[] = {0x12ff4b0, 0x12fb914, 0x12f86dc, 0x1305464, 0x12fc404, 0x12fa988};
    for (uint32_t i = 0; i < TEXTS_MANY; i++) {
        struct Given { uint32_t which, from; } given = {i, FROM[i]};
        const auto filled = [](uint8_t *area, void *about) {
            const Given &its = *(const Given *)about;
            in(area, 0) = its.which;
            tell(0xbd1800, area + 4, its.from);
            in(area, 4) = 0xf26530;
        };
        call_in_place(0x48cb60, in<void *>(self, TEXTS), 4 + REFERENCE_SIZE, filled, &given);
    }
    tell(0x9dab80, at<void *>(WINDOWS), self);
    return self;
}

// ---- 0x803d30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t *__fastcall loaded_from(uint32_t *to, const Block *path) {   // the first thing in a file, all of its things made known; what is wrong is said in a box
    g_repeats_zzzzza++;
    enum : int32_t { ALL_READ = 1, CANNOT_BE_READ = 2 };
    enum : uint32_t { CANNOT_OPEN = 0x3a6a855, ENDER = 0x40f730 };
    struct Kept { uint32_t words[5]; };   // a reference
    struct FileRead {
        void *file;
        int32_t at;
        uint32_t unknown[2];
        int32_t size;
        uint8_t read[0x8000];
        explicit FileRead(const Block &path) { tell(0x809430, this, &path); }
        ~FileRead() { of(0x809410, this); }
    };
    struct Things {
        Kept *all = nullptr;
        int32_t many = 0;
    } things;
    Kept *ended = nullptr;
    const auto its_thing = [](Kept &one) { return in<void *>((void *)(uintptr_t)one.words[1], 0xc); };
    const auto read = [&] {
        FileRead file(*path);
        if (file.at >= file.size) {
            Text said(words_of(GameTextRef("FD_FailedToOpenFileToRead")));
            {
                Text start, whole;
                joined(": \"", &start.block, *path);
                added(said.block, *joined(start.block, &whole.block, "\""));
                let_go(whole.handed_over());
            }
            void *const room = memory(0x98), *const box = room ? tell<void *>(0x6a5e20, room, (uint32_t)CANNOT_OPEN, 0u, 0u) : nullptr;
            const Block start = wide_text(""), title = wide_text("");
            box_asks(box, said.shared(), title, nullptr, ONE_BUTTON, start);
            in_place::reference_null(to);
            return;
        }
        const int32_t how = ((int32_t(__fastcall *)(void *, uint8_t, uint32_t, uint32_t, uint32_t))0x801fe0)(&file, 0, 0, 0, 0);
        if (how == CANNOT_BE_READ) {
            Text said(words_of(GameTextRef("ManagedObject_Unloadable")));
            {
                const Text mark(wide_text("%NAME%"));
                ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&said.block, &mark.block, path);
            }
            void *const box = new_box(0);
            const Block start = wide_text(""), title = wide_text("");
            box_asks(box, said.shared(), title, nullptr, ONE_BUTTON, start);
            in_place::reference_null(to);
            return;
        }
        struct Read {   // what the file has in it
            uint32_t room[2];
            explicit Read(FileRead &from) { tell(0x801a00, this, &from, 0u); }
            ~Read() { of(0x8029a0, this); }
        } all(file);
        int32_t many = 0;
        struct Names {
            uint32_t room[4];
            Names() { of(0x807d00, this); }
            ~Names() { of(0x807d20, this); }
        } names;
        tell(0x803400, &all, &file, &things, &many, &names);
        ended = things.all;
        if (how == ALL_READ && many > 0) {
            const char *const kind = in<const char *>(ask<void *>(its_thing(ended[0]), 4), 8);
            if (!((int(__cdecl *)(const char *, const char *))0xde22df)(kind, "TrackedRideInstanceSaveHeader")) of(0x802410, &things, many);
        }
        for (int32_t i = 0; i < many; i++)
            if (void *const thing = its_thing(ended[i])) made_known(thing);
        if (things.many) in_place::reference_to(to, its_thing(ended[0]));
        else {
            box_says(new_box(0), "FD_NoObjectsInFile");
            in_place::reference_null(to);
        }
    };
    read();
    if (ended) {
        uint32_t *const room = (uint32_t *)ended - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(ended, sizeof(Kept), room[0], ENDER);
        freed(room);
    }
    return to;
}

// ---- 0x597030 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall carried_looked_at(uint8_t *self) {   // what a train's cars carry, after a change: what is sold out goes, and where the rest is gets listed by its side
    g_repeats_zzzzza++;
    enum : uint32_t { CARRIED = 0x208, CAR_KINDS = 0x1c8, CARS = 0x1cc, ROWS = 0x248, PLACES = 0x24c, PLACES_ROOM = 0x250, CAR_PART = 0x134288c, CARRIES = 0x9c, STOCK = 0x6c, IS_ASKED = 0x40, SEATS = 0x80, NAME = 0xb4 };
    enum : int32_t { SIDES = 3, NOWHERE = -1 };
    const uint32_t ENDING = 6;
    struct Cars { uint32_t unknown; int32_t many; struct { uint8_t *its; uint32_t more; } *all; };
    const auto cars = [self]() -> const Cars & { return *in<const Cars *>(self, CARS); };
    const auto stock_of = [&cars](int32_t i) { return in<uint8_t *>(cars().all[i].its, STOCK); };
    const auto is_gone = [](uint8_t *stock) { return of<uint8_t>(0x981700, stock + IS_ASKED) != 0; };
    for (int32_t i = 0; i < cars().many; i++) {
        uint8_t *const stock = stock_of(i);
        stock[0x8d] = stock[0x8e] = 1;
        of(0x9817b0, stock + IS_ASKED);
    }
    const auto taken_away = [](Listed *one) {
        unlink((Node *)one);
        if (one->its) {
            of(0x5937e0, one->its);
            reference_ended((uint32_t *)one->its);
            destroyed(one->its);
        }
        destroyed(one);
    };
    const auto first = [self] { return or_none(in<Listed *>(self, CARRIED)); };
    for (Listed *one = first(); one;) {
        Listed *const next = or_none(one->next);
        const auto its = [one] { return other<CAR_PART>(one->its, 0); };
        if (its()) made_known(its());
        if (!its() || !is_gone(in<uint8_t *>(in<void *>(its(), CARRIES), STOCK))) taken_away(one);
        one = next;
    }
    const auto many_carried = [&first] {
        int32_t many = 0;
        for (Listed *one = first(); one; one = or_none(one->next)) many++;
        return many;
    };
    const Cars &kinds = *in<const Cars *>(self, CAR_KINDS);
    if (kinds.many > 0 && in<int32_t>(kinds.all[0].its, SEATS) > 0 && many_carried() != kinds.many)
        while (Listed *const one = first()) taken_away(one);
    if (!many_carried())
        for (int32_t i = 0; i < cars().many; i++)
            if (is_gone(stock_of(i))) tell(0x596e10, self, i, -1);
    of(0x5956c0, self);
    in(self, ROWS) = 0;
    int32_t *&places = in<int32_t *>(self, PLACES);
    int32_t &room = in<int32_t>(self, PLACES_ROOM);
    if (room) {
        if (places) freed(places);
        places = nullptr;
        room = 0;
    }
    int32_t in_row = 0;
    for (int32_t i = 0; i < cars().many; i++) {
        uint8_t *const car = tell<uint8_t *>(0x591dd0, self, i);
        if (!car || of<int32_t>(0xa301e0, car) <= 0) continue;
        Text name(in<Block>(in<void *>(in<void *>(car, CARRIES), STOCK), NAME));
        name.shared();
        Text ending;
        part_of_text(name.block, &ending.block, name.block->length - ENDING, ENDING);
        static const char *const ENDINGS[SIDES] = {"_C:cid", "_T:cid", "_A:cid"};
        int32_t side = NOWHERE;
        for (int32_t k = 0; k < SIDES && side == NOWHERE; k++)
            if (is_same(ending, Text(wide_text(ENDINGS[k])))) side = k;
        if (side != NOWHERE) in_row++;
        int32_t &rows = in<int32_t>(self, ROWS);
        const int32_t place = side + rows * SIDES;
        if (in_row >= SIDES) in_row = 0, rows++;
        if (place >= room) tell(0x417c20, &places, place + SIDES);
        places[place] = i;
        let_go(ending.handed_over());
    }
    tell(0x417c20, &places, in<int32_t>(self, ROWS) * SIDES);
}

// ---- 0x9d8740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_begun(uint8_t *self, uint8_t *model) {   // as one of the game's models: its look, its parts with the bone that each is on, and how far it reaches
    g_repeats_zzzzza++;
    enum : uint32_t { ITS_SHAPE = 0x84, SHAPE_PART = 0x12f7ecc, ITS_LOOK = 0x50, MESHES = 0x40, MESHES_MANY = 0x4c, MESH_THING = 0x13ce47c, SKINNED = 0x1341344, PARTS = 0x6c, BONES = 0x74, SHAPE_NAME = 0x40, SHAPE_HOW = 0x58, REACH_ASKED = 0x18 };
    struct Part { int32_t bone; uint32_t what; Block name; uint8_t shown[0x14]; float size; uint32_t how; };
    struct Bone { uint8_t its[0x14]; uint32_t place[3], more[5]; };
    static_assert(sizeof(Part) == 0x28 && sizeof(Bone) == 0x34);
    struct Bones { void **all = nullptr; int32_t many = 0; } bones;
    const auto shape = [self] { return other<SHAPE_PART>(self, ITS_SHAPE); };
    deleted(shape());
    void *room = memory(0x70);
    kept_anew(self + ITS_SHAPE, 0xf85128, room ? tell<void *>(0x6404d0, room, 0u, 0u, 0u) : nullptr, 0x9d7430);
    const auto its_name = [model]() -> const Block & { return *of<const Block *>(0x98da70, model); };
    uint8_t *its = shape();
    text_shared(in<Block>(its, SHAPE_NAME), its_name());
    its = shape();
    in(its, SHAPE_HOW) = 2;
    text_shared(in<Block>(self, 0x40), its_name());
    text_shared(in<Block>(self, 0x44), in<const Block>(model, 0xf0));
    in(self, 0x48) = in(model, 0xf4);
    in(self, 0x4c) = in(model, 0xf8);
    room = memory(0x58);
    kept_anew(self + ITS_LOOK, 0xf7ff1c, room ? tell<void *>(0x9d8210, room, of(0x98afa0, model)) : nullptr, 0x98a770);
    const auto parts_many = [model] { return of<int32_t>(0x989080, model); };
    for (int32_t i = 0; i < parts_many(); i++) {
        uint8_t *const from = tell<uint8_t *>(0x989090, model, i);
        void *const bone = of<void *>(0x9888f0, from);
        if (!bone) continue;
        int32_t which = 0;
        while (which < bones.many && bones.all[which] != bone) which++;
        if (which == bones.many) {
            tell(0x9d65f0, &bones, which + 1);
            bones.all[which] = bone;
        }
        Part *&parts = in<Part *>(self, PARTS);
        const int32_t number = in<int32_t>(self, PARTS + 4);
        tell(0x9d8060, &parts, number + 1);
        parts[number].bone = which;
        parts[number].what = in(from, 0x14);
        {
            Text name;
            text_shared(parts[number].name, *tell<const Block *>(0x99cc10, from, &name.block));
        }
        void *const shown = in<void *>(in<void *>(from, 0x20), 0xc);
        forget(parts[number].shown);
        refer(parts[number].shown, of<uint8_t *>(0x805700, shown));
        parts[number].size = in<float>(from, 0x30);
        parts[number].how = in(from, 0x3c);
    }
    tell(0x9d8170, self + BONES, bones.many);
    for (int32_t i = 0; i < in<int32_t>(self, BONES + 4); i++) {
        void *const bone = bones.all[i];
        Bone &to = in<Bone *>(self, BONES)[i];
        void *const thing = of<void *>(0x827eb0, bone);
        forget(to.its);
        refer(to.its, of<uint8_t *>(0x805700, thing));
        static const uint32_t PLACE[] = {0xa0, 0xa4, 0xac}, MORE[] = {0xb0, 0xe8, 0xcc, 0xd0, 0xd4};
        for (uint32_t k = 0; k < 3; k++) to.place[k] = in(bone, PLACE[k]);
        for (uint32_t k = 0; k < 5; k++) to.more[k] = in(bone, MORE[k]);
    }
    const auto look = [self] { return other<MESH>(self, ITS_LOOK); };
    for (int32_t i = 0; i < in<int32_t>(look(), MESHES_MANY); i++) {
        void *const mesh = other<MESH_THING>(in<uint8_t *>(look(), MESHES) + i * 0x20 + 4, 0);
        if (uint8_t *const skinned = part_in(mesh, SKINNED)) tell(0x98fa60, skinned, &bones);
    }
    float reach[6];
    of(0x80a5d0, reach);
    ask(self, REACH_ASKED, reach);
    tell(0x640b20, shape(), reach);
    if (bones.all) freed(bones.all);
}
// ---- 0x47a790 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall keys_said(Block *to, uint32_t, const char *heading, uint32_t) {   // the commands that are on other keys than at first, each with its own: " Name Ctrl+K"
    g_repeats_zzzzza++;
    enum : uint32_t { COMMANDS = 0x1305d54, COMMANDS_MANY = 0x1305d58, NAME = 0xc, FIRST_KEYS = 0x10, KEYS = 0x24, KEYS_MANY = 0x34, IS_SAME = 0xbd19c0, KEY_NAMES = 0x10eef0c, KEY_NAME = 0x18, WIDENED = 0xbcfef0 };
    enum Key : int32_t { OF_KEYBOARD = 0x2000000, LEFT_CTRL = 0x200001d, LEFT_SHIFT = 0x200002a, RIGHT_SHIFT = 0x2000036, LEFT_ALT = 0x2000038, RIGHT_CTRL = 0x200006b, RIGHT_ALT = 0x2000076 };
    const uint32_t BEFORE = 4, AROUND = 8;   // (of a key's name)
    Text said(no_wide_text());
    for (int32_t i = 0; i < at<int32_t>(COMMANDS_MANY); i++) {
        const auto command = [i] { return at<uint8_t **>(COMMANDS)[i]; };
        if (tell<uint8_t>(IS_SAME, command() + FIRST_KEYS, command() + KEYS)) continue;
        {
            const Text space(wide_text(" "));
            Text start, whole;
            joined(space.block, &start.block, in<const char *>(command(), NAME));
            added(said.block, *joined(start.block, &whole.block, " "));
            let_go(whole.handed_over());
        }
        const uint8_t *const its = command();
        bool has_ctrl = false, has_shift = false, has_alt = false;
        int32_t key = -1;
        for (int32_t k = 0; k < in<int32_t>((void *)its, KEYS_MANY); k++) {
            const int32_t one = in<int32_t[4]>((void *)its, KEYS)[k];
            switch (one) {
            case LEFT_CTRL: case RIGHT_CTRL: has_ctrl = true; break;
            case LEFT_SHIFT: case RIGHT_SHIFT: has_shift = true; break;
            case LEFT_ALT: case RIGHT_ALT: has_alt = true; break;
            default: key = one;
            }
        }
        if (in<int32_t>((void *)its, KEYS_MANY) > 0) {
            if (has_ctrl) add_letters(said.block, "Ctrl+");
            if (has_shift) add_letters(said.block, "Shift+");
            if (has_alt) add_letters(said.block, "Alt+");
        }
        if (key <= 0) {
            add_letters(said.block, "-");
            continue;
        }
        Text name;
        tell(WIDENED, &name.block, at<uint8_t *>(KEY_NAMES + (uint32_t)(key - OF_KEYBOARD) * 4) + KEY_NAME);
        Text its_letters;
        added(said.block, *part_of_text(name.block, &its_letters.block, BEFORE, name.block->length - AROUND));
        let_go(its_letters.handed_over());
    }
    if (!said.block->length) {
        *to = wide_text("");
        return to;
    }
    const Text start(words_from(heading));
    Text whole;
    *to = *joined(start.block, &whole.block, said.block);
    (*to)->holders++;
    let_go(whole.handed_over());
    return to;
}

// ---- 0xa8fcb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall coaster_kept(uint8_t *self, uint8_t *ride) {   // as a thing to be put down again: its track, trains and the ground that it takes
    g_repeats_zzzzza++;
    enum : uint32_t { ITS_LINE = 0x44, ITS_TRACK = 0x60, TRAINS = 0x7c, HEIGHT = 0x84, WIDE = 0x88, HIGH = 0x8c, KIND = 0x90, COLOURS = 0x94, HOW = 0x9c, NUMBERS = 0xa0, TRACK_PART = 0x13cdf50, LINE_PART = 0x12f55bc };
    enum : uint32_t { RIDE_TRAINS = 0xd4, RIDE_TRAINS_MANY = 0xd8, RIDE_START = 0x48, TRAIN_ENDED = 0x471cf0, MESH_OF = 0x40, REACH = 0x1c };
    const auto made = [](uint32_t size, uint32_t maker) {
        void *const room = memory(size);
        return room ? tell<uint8_t *>(maker, room, 0u, 0u, 0u) : nullptr;
    };
    kept_anew(self + ITS_TRACK, 0xf91838, made(0x58, 0xa8d080), 0xa8ef10);
    tell(0xa8e970, other<TRACK_PART>(self, ITS_TRACK), ride);
    in(self, KIND) = in(ride, 0x6c);
    const auto copied = [self](uint32_t place, const uint32_t *from, uint32_t many) {
        uint32_t *&all = in<uint32_t *>(self, place);
        if (all) {
            freed(all);
            all = nullptr;
        }
        all = (uint32_t *)room_for_many(many * 4);
        in(self, place + 4) = many;
        for (uint32_t i = 0; i < many; i++) all[i] = from[i];
    };
    copied(COLOURS, &in(ride, 0x70), 10);
    in(self, HOW) = in(ride, 0x98);
    copied(NUMBERS, &in(ride, 0x9c), 8);
    uint8_t *&trains = in<uint8_t *>(self, TRAINS);
    int32_t &trains_many = in<int32_t>(self, TRAINS + 4);
    if (trains) {
        uint32_t *const room = (uint32_t *)trains - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(trains, REFERENCE_SIZE, room[0], TRAIN_ENDED);
        freed(room);
        trains = nullptr;
    }
    trains_many = 0;
    const auto each_train = [ride](auto f) {
        for (int32_t i = 0; i < in<int32_t>(ride, RIDE_TRAINS_MANY); i++)
            if (uint8_t *const train = part_of(in<uint8_t *>(ride, RIDE_TRAINS) + i * 0x14 + 4, TRAIN)) f(train);
    };
    each_train([&](uint8_t *train) {
        uint8_t *const its = made(0x880, 0x5b0970);
        tell(0x5ab390, its, train);
        tell(0xa8f5e0, &trains, trains_many + 1);
        kept_anew<true>(trains + (trains_many - 1) * REFERENCE_SIZE, 0xf2cd3c, its, 0x4b52d0);
    });
    uint8_t *const line = made(0x80, 0xa8be70);
    tell(0xa8c250, line, in(ride, RIDE_START));
    each_train([line](uint8_t *train) { tell(0xa8c210, line, train); });
    kept_anew<true>(self + ITS_LINE, 0xf3ed7c, made(0x60, 0x5ba2d0), 0x5b7b50);
    tell(0x5b9c60, other<LINE_PART>(self, ITS_LINE), 0u, line);
    struct { int32_t low[2], high[2], more[4]; } takes;
    of(0x843900, &takes);
    ask(line + MESH_OF, REACH, &takes);
    in<int32_t>(self, WIDE) = takes.high[0] - takes.low[0] + 1;
    in<int32_t>(self, HIGH) = takes.high[1] - takes.low[1] + 1;
    in(self, HEIGHT) = of(0xa8c170, line);
    of(0xa8c2c0, line);
    of(0xa8c320, line);
    ask(line, 0, 1u);
    made_known(self);
}

// ---- 0x7ab810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall can_be_reached(uint8_t *self, uint8_t *ride) {   // by who looks after rides: its ways in and out, from the paths near where they stand; they think what is wrong
    g_repeats_zzzzza++;
    enum Answer : int32_t { CAN = 1, CANNOT = 2 };
    enum Thought : uint32_t { NO_WAY_OUT = 0x86, NO_WAY_IN = 0x87, WAY_IN_CUT = 0x88, WAY_OUT_CUT = 0x89, IS_BROKEN = 0x8b };
    enum : uint32_t { THINKS = 0xe0, HAS_WAY_IN = 0x148, HAS_WAY_OUT = 0x14c, IS_REACHED = 0x13c, NEEDS_WAY_IN = 0x158, NEEDS_WAY_OUT = 0x15c, WAYS_IN = 0x138, WAYS_OUT = 0x134, WAY_IN = 0x68, IS_CLOSED = 0x24c };
    enum : uint32_t { PLACE = 0x80, PATHS = 0x130625c, WAYS = 0x1309e20, STEPS_MOST = 10000, STEP_ENDED = 0x6fd630 };
    enum : int32_t { NEAR_MANY = 3 };
    const auto thinks = [self, ride](Thought what, bool is_called) {   // (the references made one way or by the game's own)
        struct Given { uint8_t *ride; uint32_t what; bool is_called; } given = {ride, what, is_called};
        const auto filled = [](uint8_t *area, void *about) {
            const Given &its = *(const Given *)about;
            uint32_t *const none = (uint32_t *)(area + 0x18), *const of_ride = (uint32_t *)(area + 4);
            if (its.is_called) {
                of(0x42e030, none);
                tell(0x40f6e0, of_ride, its.ride);
            } else {
                in_place::reference_null(none);
                in_place::reference_to(of_ride, its.ride);
            }
            in(area, 0) = its.what;
        };
        call_in_place(in(*(void **)self, THINKS), self, 0x2c, filled, &given);
    };
    if (!ask<uint8_t>(ride, HAS_WAY_IN)) return thinks(NO_WAY_IN, false), CANNOT;
    if (!ask<uint8_t>(ride, HAS_WAY_OUT)) return thinks(NO_WAY_OUT, false), CANNOT;
    if (!ask<uint8_t>(ride, IS_REACHED)) {
        const uint32_t place[3] = {in(self, PLACE), in(self, PLACE + 4), in(self, PLACE + 8)};
        void *near_ones[NEAR_MANY] = {};
        void *&paths = at<void *>(PATHS);
        if (!paths) {
            void *const room = memory(0xd0);
            paths = room ? tell<void *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
            made_known(paths);
        }
        near_ones[0] = tell<void *>(0x71b370, paths, place, 0u);
        void *const second = tell<void *>(0x7a6a40, self, &near_ones[1], 0u);
        void *const third = tell<void *>(0x7a6a40, self, &near_ones[2], second);
        const int32_t many = 1 + (second != nullptr) + (third != nullptr), others = many - 1, needed = others > 1 ? others : 1;
        if (!near_ones[0] && !near_ones[1] && !near_ones[2]) return CANNOT;
        const auto is_way = [](void *from, void *to) {
            const struct { void *from, *to; uint8_t is_one, is_other, most, unused; uint16_t all; } asked = {from, to, 0, 0, 0xff, 0, 0xffff};
            struct { uint32_t *all = nullptr; int32_t many = 0; } steps;
            void *&ways = at<void *>(WAYS);
            if (!ways) {
                void *const room = memory(0x10);
                ways = room ? of<void *>(0x7e6ea0, room) : nullptr;
            }
            const bool is_found = tell<uint8_t>(0x7e8e40, ways, &asked, &steps, 0u, (uint32_t)STEPS_MOST, 1.0f, 0.5f, 1u) != 0;
            if (steps.all) {
                uint32_t *const room = steps.all - 1;
                ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(steps.all, REFERENCE_SIZE, room[0], STEP_ENDED);
                freed(room);
            }
            return is_found;
        };
        const auto is_joined = [&](uint32_t needs, uint32_t many_there, auto way_at, bool is_in) {
            if (!ask<uint8_t>(ride, needs)) return true;
            int32_t found = 0;
            for (int32_t i = 0; i < ask<int32_t>(ride, many_there); i++)
                if (void *const way = way_at(i))
                    for (void *const one : near_ones)
                        if (one) found += is_in ? is_way(one, way) : is_way(way, one);
            return found >= needed;
        };
        const bool is_in = is_joined(NEEDS_WAY_IN, WAYS_IN, [ride](int32_t i) { return ask<void *>(ride, WAY_IN, i); }, true);
        if (!is_in) thinks(WAY_IN_CUT, true);
        const bool is_out = is_joined(NEEDS_WAY_OUT, WAYS_OUT, [ride](int32_t i) { return tell<void *>(0x531ba0, ride, i); }, false);
        if (!is_out) thinks(WAY_OUT_CUT, false);
        if (!is_in || !is_out) return CANNOT;
    }
    if (ride[IS_CLOSED]) return CAN;
    uint8_t *const train = part_in(ride, TRAIN);
    if (!train || of<uint8_t>(0x5a1920, train)) thinks(IS_BROKEN, true);
    return CAN;
}

// ---- 0xbdae70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall archive_read(void *self, const Block *name) {   // all that a library's archive holds: in one file, or in two (what is common and what is its own)
    g_repeats_zzzzza++;
    enum : uint32_t { IS_ONE_FILE = 0x13d0df1, HOLDS = 8, HEAD_SIZE = 0x24, OLD_KIND = 1, SIZE = 0xc, MORE_WHEN_WIDE = 4 };
    struct File {   // (none until it is opened)
        void *its = nullptr;
        void ends() {
            if (!its) return;
            of(0xbe4f30, its);
            destroyed(its);
        }
        void opens(const Text &path) {
            void *const room = memory(0x10);
            its = room ? tell<void *>(0xbe5fd0, room, &path, 0u) : nullptr;
        }
        bool is_well() { return of<uint8_t>(0xbe40d0, its) != 0; }
        void reads(void *to, uint32_t many) { tell(0xbe5020, its, to, many); }
        void skips(int32_t many) { tell(0xbe4090, its, of<int32_t>(0xbe40b0, its) + many); }
    };
    struct Head {
        uint32_t kind;
        uint8_t is_turned, is_wide = 0;   // (with its bytes the other way round)
        uint32_t about = 0;
        bool is_read(File &from) { return ((uint8_t(__fastcall *)(uint32_t *, uint8_t *, uint8_t *, uint32_t *, void *))0xbda190)(&kind, &is_turned, &is_wide, &about, from.its) != 0; }
        uint32_t number(uint32_t its) const { return is_turned ? __builtin_bswap32(its) : its; }
        uint32_t number(File &from) const {
            uint32_t its;
            from.reads(&its, 4);
            return number(its);
        }
    } head, second_head;
    const auto found = [](const Block &from, Text &path) { ((Block * (__fastcall *)(Block *, const Block *))0xc3c260)(&path.block, &from); };
    File second, first;
    if (at<uint8_t>(IS_ONE_FILE)) {
        Text path;
        found(*name, path);
        first.opens(path);
        if (!first.is_well() || !head.is_read(first)) return first.ends();
    } else {
        Text common, own;
        {
            Text its;
            found(*tell<const Block *>(0x403e10, (void *)name, &its.block, ".common"), common);
        }
        {
            Text its;
            found(*tell<const Block *>(0x403e10, (void *)name, &its.block, ".unique"), own);
        }
        first.opens(common);
        if (!first.is_well() || !head.is_read(first)) return first.ends();
        second.opens(own);
        const bool is_same = second.is_well() && second_head.is_read(second) && head.is_turned == second_head.is_turned && head.is_wide == second_head.is_wide && head.kind == second_head.kind && head.about == second_head.about;
        if (!is_same) {
            first.ends();
            return second.ends();
        }
    }
    uint8_t *data = nullptr;
    if (head.kind == OLD_KIND) {
        File *const files[] = {&first, &second};
        for (File *const file : files) {
            if (!file->its) break;
            uint32_t starts[HEAD_SIZE / 4];
            file->reads(starts, HEAD_SIZE);
            if (file == &first) {
                const uint32_t many = head.number(*file);
                data = (uint8_t *)room_for_many(many);
                file->reads(data, many);
            }
            const int32_t before = (int32_t)head.number(starts[0]);
            for (int32_t i = 1; i < before; i++) file->skips((int32_t)head.number(*file));
            const int32_t after = (int32_t)head.number(starts[1]);
            for (int32_t i = 0; i < after; i++) file->skips((int32_t)head.number(*file));
            if (!starts[2]) continue;
            const int32_t size = SIZE + (head.is_wide ? MORE_WHEN_WIDE : 0);
            for (int32_t left = (int32_t)head.number(*file); left > 0; left -= size) {
                const uint32_t place = head.number(*file);
                ask(self, HOLDS, data + place);
                file->skips(size - 4);
            }
        }
    } else {
        const auto read = [&](File &file, const Head &its, uint32_t is_first) {
            if (file.its) ((void(__fastcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t **, void *))0xbda5c0)(file.its, its.kind, its.is_turned, its.is_wide, its.about, is_first, &data, self);
        };
        read(first, head, 1);
        read(second, second_head, 0);
    }
    freed(data);
    second.ends();
    first.ends();
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x675be0[] = {0x6a, 0xff, 0x68, 0x07, 0x8a, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::GoalShown", 0x675be0, first_0x675be0, (&goal_shown), &g_repeats_zzzzza);
static const uint8_t first_0xc547e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x97, 0x20, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::HeldWithin", 0xc547e0, first_0xc547e0, (&held_within), &g_repeats_zzzzza);
static const uint8_t first_0x6d6ca0[] = {0x6a, 0xff, 0x68, 0xec, 0x33, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::WhenSaid", 0x6d6ca0, first_0x6d6ca0, (&when_said), &g_repeats_zzzzza);
static const uint8_t first_0x9ddc20[] = {0x6a, 0xff, 0x68, 0xad, 0x5d, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::OptionsMade", 0x9ddc20, first_0x9ddc20, (&options_made), &g_repeats_zzzzza);
static const uint8_t first_0x803d30[] = {0x6a, 0xff, 0x68, 0xb8, 0xc3, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::LoadedFrom", 0x803d30, first_0x803d30, (&loaded_from), &g_repeats_zzzzza);
static const uint8_t first_0x597030[] = {0x6a, 0xff, 0x68, 0x19, 0x1c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::CarriedLookedAt", 0x597030, first_0x597030, (&carried_looked_at), &g_repeats_zzzzza);
static const uint8_t first_0x9d8740[] = {0x6a, 0xff, 0x68, 0xd6, 0x53, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::ModelBegun", 0x9d8740, first_0x9d8740, (&model_begun), &g_repeats_zzzzza);
static const uint8_t first_0x47a790[] = {0x6a, 0xff, 0x68, 0xec, 0xd9, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::KeysSaid", 0x47a790, first_0x47a790, (&keys_said), &g_repeats_zzzzza);
static const uint8_t first_0xa8fcb0[] = {0x6a, 0xff, 0x68, 0x34, 0x59, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::CoasterKept", 0xa8fcb0, first_0xa8fcb0, (&coaster_kept), &g_repeats_zzzzza);
static const uint8_t first_0x7ab810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb9, 0x67, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZA::CanBeReached", 0x7ab810, first_0x7ab810, (&can_be_reached), &g_repeats_zzzzza);
static const uint8_t first_0xbdae70[] = {0x6a, 0xff, 0x68, 0x79, 0xdc, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZA::ArchiveRead", 0xbdae70, first_0xbdae70, (&archive_read), &g_repeats_zzzzza);
