// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a course for golf or a tower's
// ride set up from its files, a stall or flat ride set up, an object of a group put in the park, an animal given a name of its own, the
// buttons that choose what a list shows, where a picture of the screen is kept, a window of files told what was pressed, and others.
#include "known_things.h"
#include "repeats.h"

namespace {

volatile long g_repeats_q;

uint8_t *part_in(uint8_t *object, uint32_t id) {   // (the object itself known, not its handle)
    const uint32_t handle[4] = {0, 0, 0, (uint32_t)(uintptr_t)object};
    return (uint8_t *)find_interface((uint8_t *)handle, (const int32_t *)id);
}
uint8_t *made_ready(uint8_t *part) {
    if (!(part[0x2c] & 1)) of(0x800860, part);
    return part;
}
void deleted_there(void *object) {
    if (object) ask(object, 0, 1u);
}
// ---- a window of files told what was pressed ----------------------------------------------------------------------------------
struct FilesWindow {
    uint8_t *self;
    Block &name() const { return field<Block>(self, 0x194); }
    void *files() const { return field<void *>(self, 0x168); }
    void name_is(uint32_t function) const {   // the name that `function` of the list of files gives
        Text its;
        text_shared(name(), *tell<Block *>(function, files(), &its.block));
    }
    bool is_there() const {
        Text folder, path;
        joined(*tell<Block *>(0x688230, files(), &folder.block), &path.block, name());
        return is_file(path.block);
    }
    void chosen() const {
        of(0x6b0990, self);
        Text folder;
        const Block *const its = tell<Block *>(0x688230, files(), &folder.block);
        ask(self, 0x114, its, &name());
    }
};
void put_for(Block &text, const char *mark, const Block &with) {
    const Text what(wide_text(mark));
    ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text, &what.block, &with);
}
uint8_t __fastcall files_window_told(uint8_t *self, void *, uint32_t what, uint8_t *who) {
    g_repeats_q++;
    enum : uint32_t { CHOSEN = 0x13, ENTERED = 0x14, LEFT = 0x15, CHANGED = 0x1a, TO_DELETE = 0x2e796fbf, PICKED, OPEN };
    const FilesWindow window = {self};
    switch (what) {
    case LEFT:
        of(0x6b0990, self);
        ask(self, 0x118);
        return 1;
    case ENTERED:
        if (field<uint8_t>(self, 0x2e4) || window.is_there()) window.chosen();
        return 1;
    case CHANGED: {
        uint8_t *const writes = field<uint8_t *>(self, 0x170);
        if (who == writes) {
            Text its;
            text_shared(window.name(), *ask<Block *>(writes, 0xf4, &its.block));
            return 1;
        }
        const auto renamed = [&window] { return field<uint8_t *>(window.files(), 0x178); };
        if (!renamed() || who != field<uint8_t *>(renamed(), 0xe0)) break;
        window.name()->holders++;
        const Text old(window.name());
        Text now;
        ask(field<void *>(renamed(), 0xe0), 0xf4, &now.block);
        if (!tell(0xbce970, (void *)&old.block, &now.block)) break;
        Text message(looked_up("FD_RenameFile"));
        put_for(message.block, "%OLDNAME%", old.block);
        put_for(message.block, "%NEWNAME%", now.block);
        const Block start = wide_text(""), title = wide_text("");
        box_asks(self + 0x234, message.shared(), title, self + 0x154, YES_OR_NO, start);
        return 1;
    }
    case CHOSEN: break;
    case OPEN: {
        window.name_is(0x6873d0);
        bool is_there;
        {
            Text path;
            is_there = is_file(*tell<Block *>(0x687d60, self, &path.block));
        }
        if (is_there) window.chosen();
        return 1;
    }
    case PICKED: window.name_is(0x6873d0); return 1;
    case TO_DELETE: {
        window.name_is(0x6873d0);
        if (!window.is_there()) return 1;
        const uint16_t *title;
        {
            const LookedAt asked("FD_ConfirmDelete");
            title = asked.ref.chars;
        }
        Text message(looked_up("FD_DeleteFile"));
        put_for(message.block, "%FILENAME%", window.name());
        const Block start = wide_text("");
        box_asks(self + 0x19c, message.shared(), wide_or_none(title), self + 0x154, YES_OR_NO, start);
        return 1;
    }
    default: return 0;
    }
    uint8_t *const kinds = field<uint8_t *>(field<void *>(self, 0x164), 0xd4);
    if (who != kinds) return 1;
    const uint32_t kind = field(kinds, 0x278);
    if (field(self, 0x2d0) == kind) return 1;
    field(self, 0x2d0) = kind;
    ask(self, 0x104);
    return 1;
}

// ---- a picture of the screen kept ---------------------------------------------------------------------------------------------
char &own_byte(Text &&text, uint32_t at) {   // (as own_letter, of a text in bytes)
    Block &its = text.block;
    if (its->holders > 1) {
        --its->holders;
        void *const room = memory(0x10);
        its = room ? tell<Block>(0xbcfa40, room, its->bytes, its->length) : nullptr;
    }
    if (at >= its->length) {
        tell(0xbd02b0, &its, at + 1);
        its->length = at + 1;
    }
    return its->bytes[at];
}
int c_letter(uint32_t function, char letter) { return ((int(__cdecl *)(int))function)(letter); }
void __fastcall picture_kept(void *, void *, const char *name) {   // under the first number after those there are
    g_repeats_q++;
    void *const &screen = at<void *>(0x13d0db8);
    ask(screen, 0xc8, 0u);
    char called[0xf8], every[0x200], path[0x400];
    int32_t length = 4;
    if (name) {
        ((char *(__cdecl *)(char *, const char *, uint32_t))0xddef30)(called, name, 0xf7);
        for (length = 0; called[length]; length++) {}
        for (int32_t i = 0; i < length; i++)
            if (c_letter(0xdde895, called[i])) called[i] = '_';
    } else print(called, "Shot");
    print(every, "%s*.bmp", called);
    Text folder;
    {
        Text game, documents, start, both;
        const Block &its = *of<Block *>(0x458150, &game.block);
        joined(*joined(*joined(*of<Block *>(0x4583a0, &documents.block), &start.block, "\\"), &both.block, its), &folder.block, "\\");
    }
    int32_t last = -1;
    Files files(folder.block, every);
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        const auto is_digit = [&](Text &&its, int32_t i) { return c_letter(0xdde81c, own_byte((Text &&)its, length + i)) != 0; };
        if (!(FileName(files).block->length == (uint32_t)length + 8 && is_digit(FileName(files), 0) && is_digit(FileName(files), 1) && is_digit(FileName(files), 2) && is_digit(FileName(files), 3))) continue;
        FileName first(files), second(files), third(files), fourth(files);
        const auto digit = [&](Text &its, int32_t i) { return own_byte((Text &&)its, length + i) - '0'; };
        int32_t number = digit(first, 0);
        number = number * 10 + digit(second, 1);
        number = number * 10 + digit(third, 2);
        number = number * 10 + digit(fourth, 3);
        if (number > last) last = number;
    }
    print(path, "%s%s%04d.bmp", letters_of(folder.block), called, last + 1);
    ask(ask<void *>(screen, 0xcc), 0x1c, path);
}

// ---- one of a group's objects put in the park ---------------------------------------------------------------------------------
struct Kind { Block name; uint8_t is_plain; uint8_t unknown[3]; Block file; };
struct Listed { Listed *next, *prev; Kind *kind; };
struct Group { void *unknown; Listed *kinds; };
uint8_t *__fastcall kind_put_in(uint8_t *self, void *, const Block *name, void *first, void *second, uint32_t is_shown, uint32_t c, uint32_t d, uint32_t e) {
    g_repeats_q++;
    Group *group = nullptr;
    const auto found = [&]() -> Listed * {
        for (int32_t i = 0; i < field<int32_t>(self, 0x34); i++) {
            group = field<Group **>(self, 0x30)[i];
            for (Listed *one = group->kinds; one->next && one; one = one->next)
                if (!tell(0xbce970, one->kind, name)) return one;
        }
        return nullptr;
    };
    Listed *const one = found();
    if (!one) return nullptr;
    const auto is_good = [&](const Text &path) {
        Block &its = one->kind->name;
        its->holders++;
        return tell<uint8_t>(0x53d720, self, path.shared(), its) != 0;
    };
    const auto made = [&](const Block &folder) {
        void *const room = memory(0x70);
        if (!room) return (uint8_t *)nullptr;
        Text start, path;
        const Block *const its = joined(*joined(folder, &start.block, "\\"), &path.block, one->kind->name);
        return first ? tell<uint8_t *>(0x53b530, room, its, first, c, d, 0u) : tell<uint8_t *>(0x53b5f0, room, its, second, c, d, 0u, e);
    };
    Text path;
    {
        Text start;
        joined(*joined(field<Block>(self, 0x2c), &start.block, "\\"), &path.block, one->kind->file);
    }
    uint8_t *object;
    if (is_good(path)) object = made(path.block);
    else {
        Text other;
        {
            Text game, documents, start, both;
            const Block &its = *of<Block *>(0x458150, &game.block);
            joined(*joined(*joined(*of<Block *>(0x458170, &documents.block), &start.block, "\\"), &both.block, its), &other.block, one->kind->file);
        }
        if (!is_good(other)) {   // (it is gone: no longer listed)
            Kind *const kind = one->kind;
            unlink((Node *)one);
            if (kind) {
                of(0x53cc60, kind);
                ((void(__cdecl *)(void *))0xbce000)(kind);
            }
            ((void(__cdecl *)(void *))0xbce000)(one);
            of(0x53ccf0, self);
            void *const room = memory(0x98);
            box_says(room ? tell<void *>(0x6a5e20, room, 0u, 1u, 1u) : nullptr, (const char *)0xf38ccc);
            return nullptr;
        }
        object = made(other.block);
    }
    field<void *>(object, 0x5c) = group->unknown;
    text_shared(field<Block>(object, 0x60), one->kind->name);
    if ((uint8_t)is_shown && !one->kind->is_plain) {
        void *const room = memory(0x15c);
        uint8_t *const window = room ? tell<uint8_t *>(0x65e590, room, 0u, 0u) : nullptr;
        tell(0x65d340, field<void *>(window, 0x154), object);
        tell(0x642910, window, 1u, 1u, 3u, 3u, 0u, 0u);
    }
    Node *const link = (Node *)memory(0xc), *const head = field<Node *>(self, 0x48);
    if (link) link->value = object;
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    tell(0x475cb0, field<void *>(object, 0x10), 1u);
    return object;
}

// ---- an animal given a name of its own ----------------------------------------------------------------------------------------
// The names of a list are tried in an order that goes all over it: by steps of a prime, any of these.
struct Primes {
    int32_t all[81];
    constexpr Primes() : all() {
        int32_t n = 0;
        for (int32_t p = 601; p <= 1151; p += 2) {
            bool is_prime = true;
            for (int32_t by = 3; by * by <= p; by += 2)
                if (p % by == 0) is_prime = false;
            if (is_prime) all[n++] = p;
        }
    }
};
constexpr Primes PRIMES;
static_assert(PRIMES.all[80] == 1151);
void __fastcall animal_given_name(uint8_t *self) {
    g_repeats_q++;
    typedef const uint16_t *const *Names;
    const Text species(wide_or_none(field<const uint16_t *>(of<void *>(0xb44ef0, self), 0x3c)));
    if (!species.block->length) {
        Block &own = field<Block>(self, 0x104);
        let_go(own);
        own = wide_text("MISSING SPECIES STRING!");
        return;
    }
    const uint16_t letter = species.block->wide[0];
    const bool is_letter = (letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z');
    const uint32_t sex = field(self, 0xa4);
    const bool other = sex == 1 || sex == 3;
    const Names names = at<Names>(other ? 0x1106d34 : 0x1106d20);
    const int32_t count = at<int32_t>(other ? 0x1106d2c : 0x1106d28);
    const int32_t &more = at<int32_t>(0x1106d24);   // (how many second names)
    void *const known = at<void *>(0x13ceee8);
    const auto any = [] { return singleton<int32_t>(0x4751e0); };
    Text given(no_wide_text()), second(no_wide_text());
    const Text unused(no_wide_text());
    bool any_letter = !is_letter, is_begun = false, is_found = false;   // (its name begins as its kind's, if one does)
    int32_t tries = 0, next = 0;
    const bool is_alone = !of<uint8_t>(0xb39c40, self);   // (one name is all it has)
    const auto is_free = [&] {
        Text whole;
        Block both;
        tell(0xb3a0b0, self, &both, given.shared(), second.shared());
        return !tell<uint8_t>(0xb70350, known, tell<Block *>(0xb3c160, self, &whole.block, both), self);
    };
    while (!is_found) {
        tries++;
        if (!is_alone && !is_begun) {
            {
                Text its;
                text_shared(second.block, *tell<Block *>(0xb3a1a0, self, &its.block));
            }
            is_begun = true;
            next = any() % more;
        } else if (!is_alone) {
            if (tries > more) {
                if (any_letter) break;
                is_begun = false, tries = 0, any_letter = true;
                continue;
            }
            const uint16_t *const one = at<Names>(0x1106d38)[next % more];
            let_go(second.block);
            second.block = wide_or_none(one);
            next++;
        }
        int32_t which = any() % 81;
        if (which == count) which += which <= 0 ? 1 : -1;
        for (int32_t i = 1; i <= count && !is_found; i++) {
            const uint16_t *const one = names[PRIMES.all[which] * i % count];
            let_go(given.block);
            given.block = wide_or_none(one);
            if (given.block->length && (any_letter || own_letter(given.block, 0) == letter)) is_found = is_free();
        }
        if (is_alone) {
            if (any_letter) break;
            any_letter = true;
        }
    }
    if (!is_found) {
        {
            Text number;
            text_shared(given.block, *numbered(&number.block, count));
        }
        let_go(second.block);
        second.block = wide_text("Invalid");
    }
    Block &own = field<Block>(self, 0x10c);
    {
        Text both;
        text_shared(own, *tell<Block *>(0xb3a0b0, self, &both.block, given.shared(), second.shared()));
    }
    of(0xcd29f0, &own);
}

// ---- what is carried: the pictures of it kept ---------------------------------------------------------------------------------
struct Turned {   // a place and a way it is turned
    uint32_t room[16];
    explicit Turned(uint32_t from) { tell(0xbd9ba0, room, from); }
    Turned() {}
    ~Turned() { of(0xbd99e0, room); }
};
uint8_t *__fastcall carried_made(uint8_t *self) {
    g_repeats_q++;
    field(self, 0) = 0xf30758, field(self, 4) = 0xf89318;
    of(0x441030, self + 8);
    field(self, 0) = 0xf89308, field(self, 8) = 0xf89304;
    for (uint32_t i = 0x18; i < 0x24; i += 4) field(self, i) = 0;
    uint8_t *const places = self + 0x24, *const pictures = self + 0x5c;
    of(0xbdbd90, places), of(0xbdbd90, pictures);
    int32_t &count = field<int32_t>(self, 0x94);
    count = 0;
    for (uint32_t i = 0; i < 5; i++) in_place::reference_null((uint32_t *)(self + 0x98 + i * 0x14));
    singleton<>(0xbdadc0);
    const auto put = [](uint8_t *in, int32_t i, const void *what) { tell(0xbd9d20, tell<void *>(0xbdbe60, in, i), what); };
    put(places, 0, pictures);
    put(places, 1, singleton<>(0x454800));
    {
        const Turned its(0x13d0e0c);
        put(places, 2, its.room);
    }
    {
        Turned its;
        put(places, 3, tell<void *>(0x982a10, at<void *>(0x13412dc), its.room));
    }
    Text folder;
    {
        const char *const its = singleton<const char *>(0xc03a80);
        const Text own(its ? wide_text(its) : no_wide_text());
        joined(own.block, &folder.block, "CarriedItems");
    }
    Files files(folder.block, "*.common.ovl");
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        const FileName whole(files), again(files);
        Text stem, start, path;
        tell(0xbd0e90, (void *)&again.block, &stem.block, 0u, whole.block->length - 11);
        const Bytes name(*joined_bytes(*joined(folder.block, &start.block, "/"), &path.block, stem.block));
        Turned its;
        const uint32_t picture = call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)its.room, (uint32_t)(uintptr_t)&name.block, 0x34,
                                                    [](uint8_t *area, void *from) { tell(0xbd9c10, area, from); }, places);
        const int32_t i = count++;
        put(pictures, i, (const void *)(uintptr_t)picture);
    }
    singleton<>(0xbd9fa0);
    return self;
}

// ---- the buttons that choose what a list shows --------------------------------------------------------------------------------
struct Picture {   // one of the game's pictures, by its name
    uint32_t room[7];
    Picture(const char *before, const Text &name) {
        const Text start(wide_text(before));
        Text whole;
        const Bytes its(*joined(start.block, &whole.block, name.block));
        found(its);
    }
    Picture(const Text &name, const char *before) {
        Text whole;
        const Bytes its(*joined(before, &whole.block, name.block));
        found(its);
    }
    ~Picture() { of(0xbd1880, room); }
    uint32_t its() const { return room[2]; }

private:
    void found(const Bytes &name) { tell(0x41cab0, room, &name.block, 0x1303cfcu, 1u); }
};
uint8_t *filter_button(uint8_t *self, const Text &name) {
    uint8_t *button = nullptr;
    if (void *const room = memory(0x13c)) {
        Text its;
        button = tell<uint8_t *>(0x67be80, room, 0u, tell<Block *>(0x6a39d0, &its.block, &name.block, self, at(0x12f81ac)), 7u, 2u);
    }
    tell(0x6b1330, button, 6u, self);
    return button;
}
void button_shows(uint8_t *button, uint32_t is_on, const Picture &on, const Picture &off) {
    tell(0x67a580, button, is_on);
    tell(0x67b710, button, off.its(), off.its(), on.its(), on.its(), on.its(), off.its(), 1u);
}
uint8_t **buttons_anew(uint8_t *self, uint32_t at_, int32_t count) {
    uint8_t **&all = field<uint8_t **>(self, at_);
    if (all) {
        ((void(__cdecl *)(void *))0xbce010)(all);
        all = nullptr;
    }
    if (count) all = ((uint8_t * *(__cdecl *)(uint32_t))0xbcdfd0)(count * 4);
    field<int32_t>(self, at_ + 4) = count;
    return all;
}
void __fastcall filters_made(uint8_t *self) {
    g_repeats_q++;
    enum : uint32_t { STYLES = 0x11c, COLOURS = 0x124 };
    struct Flags { uint8_t *all; int32_t count; };
    of(0x672080, self);
    Flags used = {nullptr, 0};
    for (Node *one = field<Node *>(self, 0xf0); one->next && one; one = one->next) ask((void *)one->value, 0x104, &used);
    Flags &wanted = at<Flags>(0x12f81bc);
    if (wanted.count < used.count) {
        int32_t i = wanted.count;
        tell(0x671ab0, &wanted, used.count);
        for (; i < wanted.count; i++) wanted.all[i] = 1;
    }
    int32_t how_many = 0;
    for (int32_t i = 0; i < used.count; i++) how_many += used.all[i] != 0;
    const uint8_t *const editor = *at<uint8_t **>(0x1342708);
    const bool all_on = editor && editor[0xa4];
    if ((field(self, 0x118) & 2) && how_many > 1) {
        buttons_anew(self, COLOURS, used.count);
        for (int32_t i = 0; i < used.count; i++) {
            const auto button_at = [self, i]() -> uint8_t *& { return field<uint8_t **>(self, COLOURS)[i]; };
            button_at() = nullptr;
            if (!used.all[i]) continue;
            Text name;
            of(0x6743c0, &name.block, i);
            const Picture colour("ObjectFilter_Colour_", name), grey("ObjectFilter_Grey_", name);
            const auto is_there = [](const Picture &one) { return tell<uint8_t>(0xbd1420, (void *)one.room, 0u) != 0; };
            if (!is_there(grey) || !is_there(colour)) continue;
            uint8_t *const button = filter_button(self, name);
            {
                const Text start(wide_text("ObjectFilter_TT_"));
                Text whole;
                const Bytes its(*joined(start.block, &whole.block, name.block));
                uint32_t room[16];
                tell(0xbd14e0, button + 0x9c, tell(0x410c90, room, &its.block, 0x1303cfcu, 1u));
                of(0xbd1880, room);
            }
            if (all_on) wanted.all[i] = 1;
            button_shows(button, wanted.all[i], colour, grey);
            button_at() = button;
        }
    }
    if (field(self, 0x118) & 1) {
        uint32_t &styles = at(0x10eed3c);
        if (all_on) styles = ~0u;
        const auto themes = [] { return singleton<uint8_t *>(0x8839b0); };
        buttons_anew(self, STYLES, field<int32_t>(themes(), 0x14));
        for (int32_t i = 0; i < field<int32_t>(self, STYLES + 4); i++) {
            const auto button_at = [self, i]() -> uint8_t *& { return field<uint8_t **>(self, STYLES)[i]; };
            if (!field<Block>(field<uint8_t *>(themes(), 0x10), i * 0x4c)->length) {   // (it has no name)
                button_at() = nullptr;
                continue;
            }
            Text name;
            tell(0x672350, themes(), &name.block, i);
            const Picture style(name, "StyleFilter_"), grey(name, "StyleFilter_Grey_");
            uint8_t *const button = filter_button(self, name);
            {
                Text its;
                tell(0x6ae070, button, tell(0x6722d0, themes(), &its.block, i));
            }
            button_shows(button, (styles & 1u << (i & 31)) != 0, style, grey);
            button_at() = button;
        }
    }
    of(0x6742e0, self);
    if (used.all) ((void(__cdecl *)(void *))0xbce010)(used.all);
}

// ---- a scenario chosen --------------------------------------------------------------------------------------------------------
void __fastcall scenario_chosen(uint8_t *self) {
    g_repeats_q++;
    uint8_t *scenario = of<uint8_t *>(0x66a770, field<void *>(self, 0x184));
    if (scenario && of<uint8_t>(0x66a580, scenario)) {   // (it is not to be played yet)
        Text message, name;
        {
            const GameTextRef found((const char *)0xf4f59c);
            message.block = words_of(found);
        }
        ((void(__fastcall *)(Block *, uint32_t, uint32_t))0xa51d90)(&name.block, field(scenario, 0x20), field(scenario, 0x18));
        Text level(wide_text("Error"));
        static const uint32_t LEVELS[] = {0x12ff0e4, 0x12fbe40, 0x12fd570};
        const uint32_t its = field(scenario, 0x1c);
        if (its < 3) {
            let_go(level.block);
            level.block = wide_or_none(at<const uint16_t *>(LEVELS[its]));
        }
        put_for(message.block, "%SCENARIO%", name.block);
        put_for(message.block, "%LEVEL%", level.block);
        void *const box = new_box(0);
        const Block start = wide_text(""), title = wide_text("");
        box_asks(box, message.shared(), title, nullptr, ONE_BUTTON, start);
        return;
    }
    const auto its_file = [self] { return kept_part<0x12f4b34>(self + 0x168); };
    const Bytes path(*(const Block *)inside(its_file(), 0xb4));
    if (!path.block->length) return;
    Block wide;
    tell(0xbcfef0, &wide, &path.block);
    tell(0x881f60, singleton<>(0x8839b0), wide);
    if (scenario) {
        Block &its = field<Block>(scenario, 0xc);
        its->holders++;
        tell(0x800460, self + 0x154, its);
        return;
    }
    if (void *const room = memory(0x880)) scenario = tell<uint8_t *>(0x5b0970, room, 0u, 0u, 0u);
    scenario[0x48] = 0;
    tell(0x5ab770, scenario, its_file());
    tell(0x5b75a0, scenario, field(field<void *>(self, 0x188), 0x13c));
    if (void *const room = memory(0xac)) tell(0x4e30f0, room, 0u, scenario, 0u);
    void *&tool = at<void *>(0x12f8084);
    if (!tool)
        if (void *const room = memory(0x54)) tell(0x659770, room, 0u);
    of(0x659630, tool);
    ask(self, 0, 1u);
}

// ---- what a ride is made from: its kind found, or read -------------------------------------------------------------------------
struct Given {   // a reference to be kept somewhere, made by its class
    uint32_t room[7];
    ~Given() { of(0x40f730, room); }
};
uint8_t *kind_of(uint8_t *self) { return kept_part<0x12f4b34>(self + 0xec); }
bool is_kind_found(uint8_t *self, Block &path, Block &name) {
    void *const &kinds = at<void *>(0x12f4b1c);
    const auto found = [&](Text &its) { return tell<void *>(0x4ade80, kinds, &path, part_of_text(name, &its.block, 0, name->length - 4)); };
    if (kind_of(self)) return true;
    {
        Text its;
        kept_anew(self + 0xe8, 0xf30b38, found(its), 0x4aa760);
    }
    if (kind_of(self)) return true;
    of(0x4a4950, kinds);
    {
        Text its;
        void *const kind = found(its);
        Given kept;
        tell(0x4aa760, self + 0xe8, tell<void *>(0x4ad680, kept.room, kind));
    }
    return kind_of(self) != nullptr;
}

// ---- a flat ride set up -------------------------------------------------------------------------------------------------------
struct Area { int32_t x, y, to_x, to_y; };
bool is_beside(const Area &all, int32_t x, int32_t y) {   // or on it
    if (x < all.x) return x == all.x - 1 && y >= all.y && y <= all.to_y;
    if (x > all.to_x) return x == all.to_x + 1 && y >= all.y && y <= all.to_y;
    if (y < all.y) return y == all.y - 1;
    return y <= all.to_y || y == all.to_y + 1;
}
void __fastcall flat_ride_set_up(uint8_t *self) {
    g_repeats_q++;
    Block &file = field<Block>(self, 0x3a0);
    const auto looks = [self] { return kept_part<0x130bbec>(self + 0x3b0); };
    void *&its = field<void *>(self, 0x3a8);
    const auto its_kind = [&its] {   // (what it is told by, one of two ways)
        void *const all = its;
        return field<uint32_t *>(all, of<uint8_t>(0xbb5120, all) ? 0 : 0x18);
    };
    if (!is_kind_found(self, file, field<Block>(self, 0x3a4))) return deleted_there(self);
    made_ready(kind_of(self));
    if (!of(0x4a1800, kind_of(self))) return deleted_there(self);
    its = of<void *>(0x4a1800, kind_of(self));
    tell(0x530030, self, of(0xbb5130, its));
    int32_t &how_many = field<int32_t>(self, 0x400);
    if (how_many < 0) {
        how_many = (int32_t)its_kind()[0xd0 / 4];
        if (how_many <= 0) how_many = 1;
        if (how_many > of<int32_t>(0x4a8990, self)) how_many = of<int32_t>(0x4a8990, self);
        if (how_many < of<int32_t>(0x4a8a00, self)) how_many = of<int32_t>(0x4a8a00, self);
    }
    if (looks()) {
        made_ready(looks());
        of(0x4b0bd0, self);
    } else {
        void *const room = memory(0x130);
        void *const made = room ? tell<void *>(0x84cae0, room, 0u, 0u, 0u) : nullptr;
        {
            Given kept;
            tell(0x4aa7e0, self + 0x3ac, tell<void *>(0x4ad6e0, kept.room, made));
        }
        void *const shape = inside(looks(), 0x40);
        ask(shape, 0x80, its_kind()[0], 0u, 0u, 0u, 0u, 0u, 1u);
        tell(0x84b150, inside(looks(), 0x40), self);
    }
    of(0x539090, self);
    tell(0x4aa270, of<uint8_t *>(0x532f10, self) + 0x40, 1u);
    file->holders++;
    const Block path = file;
    tell(0x881f60, singleton<>(0x8839b0), path);
    uint32_t &has = field(self, 0xe4);
    if (its_kind()[0x98 / 4]) has |= 0x400;
    if (its_kind()[0xb8 / 4]) has |= 0x800;
    if (its_kind()[0xc8 / 4]) {
        has |= 0x4000;
        if (its_kind()[0xc4 / 4]) has |= 0x1000;
    }
    if (!looks()) return;
    Area area;
    of(0x843900, &area);
    ask(looks() + 0x40, 0x1c, &area);
    // the way in and the way out: another put there for one that is no longer beside it
    static const struct { uint32_t first, made; } DOORS[] = {{0x5316a0, 0x534970}, {0x531730, 0x534c00}};
    for (const auto &door : DOORS) {
        const auto its_door = [&] { return tell<uint8_t *>(door.first, self, 0u); };
        if (!its_door()) continue;
        const int32_t x = field<int32_t>(its_door(), 0x64), y = field<int32_t>(its_door(), 0x68);
        if (is_beside(area, x, y)) continue;
        deleted_there(its_door());
        tell(door.made, self, 0u, 0u, 1u);
    }
}

// ---- a ride on a track set up -------------------------------------------------------------------------------------------------
// The files of a few kinds are where the game has them, whatever is said.
struct Looked { uint32_t room[16]; ~Looked() { of(0xbd99e0, room); } };
void *files_kept() { return singleton<>(0x496040); }
template <class F> void track_file_known(const Block &folder, F name) {   // one of a kind's tracks: its file found from the folder, and read
    Text path;
    {
        Text start;
        const Block &up = *joined(folder, &start.block, "\\..\\");
        joined(up, &path.block, name());
    }
    Block &its = path.block;
    for (uint32_t i = 0; i < its->length; i++)
        if (own_letter(its, i) == '/') own_letter(its, i) = '\\';
    for (int32_t up; (up = tell<int32_t>(0xbd0960, &its, "\\..\\", 0u)) != -1;) {   // (each folder left again, taken out)
        int32_t before = up - 1;
        while (before >= 0 && own_letter(its, before) != '\\') before--;
        Text rest, start, whole;
        part_of_text(its, &rest.block, up + 4, -1);
        text_shared(its, *joined(*part_of_text(its, &start.block, 0, before + 1), &whole.block, rest.block));
    }
    const Block given = path.shared();
    tell(0x881f60, singleton<>(0x8839b0), given);
    const Bytes its_name(its), its_folder(folder);
    Looked found;
    const void *const one = tell<void *>(0x496610, files_kept(), found.room, &its_name.block);
    tell(0x4960d0, files_kept(), &its_folder.block, one);
}
void __fastcall track_ride_set_up(uint8_t *self) {
    g_repeats_q++;
    Block &file = field<Block>(self, 0x37c), &name = field<Block>(self, 0x380);
    if (!kind_of(self)) {
        const auto letter = [&file](int32_t from_end) { return ((int(__cdecl *)(int))0xdde005)(own_letter(file, file->length - from_end)); };
        bool is_demo;
        {
            const Bytes its(file);
            is_demo = !of<uint8_t>(0xbdac20, &its.block) && file->length >= 4 && letter(4) == 'D' && letter(3) == 'e' && letter(2) == 'm' && letter(1) == 'o';
        }
        if (is_demo) tell(0xbd0080, &file, file->length - 4);
        static const struct { const char *name, *file; } OWN[] = {{"CrazyGolf:trr", "Tracks\\TrackedRides\\CrazyGolf\\CrazyGolf"},
                                                                  {"Elevator:trr", "Tracks\\TrackedRides\\Elevator\\Elevator"},
                                                                  {"LauncherFreeFall:trr", "Tracks\\TrackedRides\\LauncherFreeFall\\LauncherFreeFall"},
                                                                  {"RotoDrop:trr", "Tracks\\TrackedRides\\RotoDrop\\RotoDrop"}};
        for (const auto &one : OWN) {
            const uint8_t compared_by = 0;
            if (tell(0xcd5370, (void *)&compared_by, &name, one.name)) continue;
            let_go(file);
            file = wide_text(one.file);
            break;
        }
        if (!is_kind_found(self, file, name)) return deleted_there(self);
    }
    made_ready(kind_of(self));
    Block &look = field<Block>(self, 0x6b4);
    if (!look->length) {
        let_go(look);
        look = wide_text("Vanilla");
    }
    if (field<int32_t>(self, 0x104) < 1) {   // (there is one like it, on the same: it goes)
        const auto stands_on = [](uint8_t *ride) { return kept_part<0x12f54e0>(ride + 0x364); };
        if (stands_on(self)) {
            Node *const all = field<Node *>(at<void *>(0x12f4e4c), 0x64);
            for (uint8_t *one = all->next && all ? (uint8_t *)all->value : nullptr; one; one = of<uint8_t *>(0x4bf970, one)) {
                uint8_t *const ride = part_in(one, 0x12f5544);
                if (!ride || ride == self) continue;
                if (stands_on(ride) != stands_on(self)) continue;
                of(0x5b0370, self);
                {
                    Given nothing;
                    tell(0x5aa970, nothing.room, 0u);
                    tell(0x5a3a30, self + 0x360, nothing.room);
                }
                ask(self, 0, 1u);
                return;
            }
        }
    }
    if (of(0x4a1840, kind_of(self))) {
        tell(0x5a1660, self, of(0x4a1840, kind_of(self)));
        of(0x539090, self);
        uint8_t *const &its = field<uint8_t *>(self, 0x6f4);
        const auto has_many = [&its] { return of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, its))[1] >= 2; };
        const auto how_many = [&] { return has_many() ? field<int32_t>(its, 0x168) : field(its, 0xd0) != 0; };
        for (int32_t i = 0; i < how_many(); i++) {
            track_file_known(file, [&] { return has_many() ? field<const char **>(its, 0x16c)[i] : field<const char *>(its, 0xd0); });
        }
        singleton<>(0xbdadc0);
        {
            Looked sounds;
            {
                const Bytes path(file);
                tell(0x496610, files_kept(), sounds.room, &path.block);
            }
            static const struct { const char *name; uint32_t at; } SOUNDS[] = {{"Slow", 0x714}, {"Med", 0x730}, {"Fast", 0x74c}, {"Chain", 0x784}, {"Stop", 0x7bc}, {"Start", 0x7f4}, {"WaterPlume", 0x82c}};
            for (const auto &one : SOUNDS) {
                uint32_t room[7];
                tell(0xbd14e0, self + one.at, tell(0x5a3350, room, one.name, sounds.room, 1u));
                of(0xbd1880, room);
            }
            singleton<>(0xbd9fa0);
            int32_t &way = field<int32_t>(self, 0x3cc);
            if (way >= field<int32_t>(its, 8)) way = 0;
            tell(0x5b5710, self, way);
        }
    } else ask(self, 0, 1u);
    // the trains there are, and the places in each
    int32_t &trains = field<int32_t>(self, 0x6b0);
    const auto train_at = [self](int32_t i) { return field<uint8_t *>(self, 0x6ac) + i * 0x1c; };
    const auto train = [&](int32_t i) { return kept_part<0x12f537c>(train_at(i) + 4); };
    int32_t places = 0;
    for (int32_t i = 0; i < trains; i++) {
        made_ready(train(i));
        places += of<int32_t>(0x5636a0, train(i));
    }
    struct Place { int32_t train, car, seat; uint32_t unknown[7]; };
    tell(0x5aeda0, self + 0x3d0, places);
    int32_t n = 0;
    for (int32_t i = 0; i < trains; i++)
        for (int32_t car = 0; car < field<int32_t>(train(i), 0xc4); car++)
            for (int32_t seat = 0; seat < field<int32_t>(tell<void *>(0x561240, train(i), car), 0x7b4); seat++) {
                Place &place = field<Place *>(self, 0x3d0)[n++];
                place.train = i, place.car = car, place.seat = seat;
            }
    ask(self, 0xd4);
    const uint32_t state_ = field(self, 0x38c);
    if (state_ != 9 && state_ != 10 && state_ != 13 && state_ != 15) return;
    for (int32_t i = 0; i < trains; i++)
        if (train(i)) of(0x5aaa50, train_at(i));
    if (trains) {
        uint8_t *&all = field<uint8_t *>(self, 0x6ac);
        if (all) {
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, 0x1c, field(all - 4, 0), 0x510700);
            ((void(__cdecl *)(void *))0xbce010)(all - 4);
        }
        all = nullptr;
        trains = 0;
    }
    field(self, 0x3dc) = 0;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x68a640[] = {0x6a, 0xff, 0x68, 0x70, 0xaf, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsQ::FilesWindowTold", 0x68a640, first_0x68a640, (&files_window_told), &g_repeats_q);
static const uint8_t first_0x626b90[] = {0x6a, 0xff, 0x68, 0x3c, 0xe3, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsQ::PictureKept", 0x626b90, first_0x626b90, (&picture_kept), &g_repeats_q);
static const uint8_t first_0x53e280[] = {0x6a, 0xff, 0x68, 0x6d, 0xc0, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsQ::KindPutIn", 0x53e280, first_0x53e280, (&kind_put_in), &g_repeats_q);
static const uint8_t first_0xb3d8b0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x2c, 0x3e, 0xe9, 0x00, 0x50};
REWRITE("RepeatsQ::AnimalGivenName", 0xb3d8b0, first_0xb3d8b0, (&animal_given_name), &g_repeats_q);
static const uint8_t first_0xa2ba10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x65, 0xc5, 0xe7, 0x00, 0x64};
REWRITE("RepeatsQ::CarriedMade", 0xa2ba10, first_0xa2ba10, (&carried_made), &g_repeats_q);
static const uint8_t first_0x674b70[] = {0x6a, 0xff, 0x68, 0x2c, 0x88, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsQ::FiltersMade", 0x674b70, first_0x674b70, (&filters_made), &g_repeats_q);
static const uint8_t first_0x66bc30[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x17, 0x78, 0xe3, 0x00, 0x50};
REWRITE("RepeatsQ::ScenarioChosen", 0x66bc30, first_0x66bc30, (&scenario_chosen), &g_repeats_q);
static const uint8_t first_0x4b2660[] = {0x6a, 0xff, 0x68, 0xbb, 0x1a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsQ::FlatRideSetUp", 0x4b2660, first_0x4b2660, (&flat_ride_set_up), &g_repeats_q);
static const uint8_t first_0x5b5d80[] = {0x6a, 0xff, 0x68, 0x91, 0x44, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsQ::TrackRideSetUp", 0x5b5d80, first_0x5b5d80, (&track_ride_set_up), &g_repeats_q);
