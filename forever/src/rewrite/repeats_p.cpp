// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a visitor let go, a part of a
// coaster made and joined to those beside it, a track put in from a file, the pictures a visitor's clothes can have, an animal's name,
// the texts of another language typed, a line of a file changed, and others.
#include "known_things.h"
#include "repeats.h"
#include "track_folders.h"

namespace {

volatile long g_repeats_p;

// ---- the pictures there are of what visitors wear ------------------------------------------------------------------------------
Block *numbered_from_one(const char *form, int32_t i, Block *to) {
    char words[40];
    print(words, form, i + 1);
    *to = wide_text(words);
    return to;
}
struct Worn { int32_t kind, picture; uint8_t is_top; };
void __fastcall pictures_counted(uint8_t *self) {
    g_repeats_p++;
    enum : uint32_t { KINDS = 0x1d4, HOW_MANY_KINDS = 0x1d8, ALL = 0x224, HOW_MANY = 0x228, ORDER = 0x22c, HOW_MANY_IN_ORDER = 0x230 };
    const auto found = [self](int32_t kind, bool top, int32_t i) {   // (negative: there is none of that number)
        Text name;
        const Block *const its = numbered_from_one(top ? "PeepTop%02d" : "PeepBottom%02d", i, &name.block);
        uint8_t *const looks = kept_part<0x130bbec>(field<uint8_t *>(self, KINDS) + kind * 0x1c + 4);
        void *const pictures = field<void *>(kept_part<0x130b5c8>(looks + 0x98), 0x84);
        return ask<int32_t>(pictures, 4, its, 0u);
    };
    const auto kinds = [self] { return field<int32_t>(self, HOW_MANY_KINDS); };
    const auto several = [](uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); };
    const auto none_kept = [self](uint32_t at) {
        if (!field(self, at)) return;
        ((void(__cdecl *)(void *))0xbce010)(field<void *>(self, at));
        field(self, at) = 0;
    };
    int32_t count = 0;
    for (int32_t kind = 0; kind < kinds(); kind++)
        for (int top = 0; top < 2; top++)
            for (int32_t i = 0; found(kind, top, i) >= 0; i++) count++;
    none_kept(ALL);
    if (count) field<void *>(self, ALL) = several(count * sizeof(Worn));
    field<int32_t>(self, HOW_MANY) = count;
    int32_t n = 0;
    for (int32_t kind = 0; kind < kinds(); kind++)
        for (int top = 0; top < 2; top++)
            for (int32_t i = 0; found(kind, top, i) >= 0; i++, n++) {
                field<Worn *>(self, ALL)[n].kind = kind;
                field<Worn *>(self, ALL)[n].is_top = top;
                const int32_t picture = found(kind, top, i);
                field<Worn *>(self, ALL)[n].picture = picture;
            }
    none_kept(ORDER);
    if (count) field<void *>(self, ORDER) = several(count * sizeof(int32_t));
    field<int32_t>(self, HOW_MANY_IN_ORDER) = count;
    for (int32_t i = 0; i < count; i++) field<int32_t *>(self, ORDER)[i] = count - 1 - i;   // (the last first)
    ask(self, 0xe0, 0u);
}

// ---- a group's name, if a file can have it -------------------------------------------------------------------------------------
Block *__thiscall name_for_a_file(uint8_t *self, Block *to) {
    g_repeats_p++;
    const Block &own = field<Block>(self, 0x40);
    const uint16_t *const not_allowed = (const uint16_t *)0xf2647c;   // (ten of them, the last an end)
    const auto is_allowed = [=](uint16_t letter) {
        if (letter < 0x20 || letter > 0xfe) return false;
        for (int i = 0; i < 10; i++)
            if (letter == not_allowed[i]) return false;
        return true;
    };
    const uint32_t length = own->length;
    uint32_t good = 0;
    while (good < length && is_allowed(own->wide[good])) good++;
    if (good == length) {
        *to = own;
        own->holders++;
        return to;
    }
    // another made for it, of capitals its letters come to
    Text made;
    tell(0xbd05b0, &made.block, length + 10);
    uint32_t at = 0;
    for (const char *start = "Peeps ( "; *start; start++) own_letter(made.block, at++) = (uint8_t)*start;
    for (uint32_t i = 0; i < own->length; i++) {
        const uint16_t letter = own->wide[i];
        own_letter(made.block, at++) = 'A' + letter % 26;
    }
    own_letter(made.block, at++) = ' ';
    own_letter(made.block, at) = ')';
    *to = made.handed_over();
    return to;
}

// ---- a piece of track put where it goes ----------------------------------------------------------------------------------------
struct PiecePlace {
    uint8_t unknown[0x1c];
    uint32_t slope, unknown20, x, y, z;   // +0x1c
    uint8_t turned;                       // +0x30
    void *before;
    uint8_t before_is;        // +0x38
    void *after;
    uint8_t after_is;         // +0x40
};
static_assert(sizeof(PiecePlace) == 0x44);
uint8_t *__thiscall piece_put(uint8_t *self, const PiecePlace *place, uint32_t shape, uint8_t at_start, uint8_t joins, uint32_t a, uint32_t how) {
    g_repeats_p++;
    enum : uint32_t { FIRSTS = 0x6c, LASTS = 0x88, BEFORE = 0x158, AFTER = 0x174 };
    if (of<uint8_t>(0x5d9720, self)) return nullptr;
    void *const room = memory(0x3a0);
    uint8_t *const piece = room ? tell<uint8_t *>(0x5c2c30, room, 0u, 0u, 0u) : nullptr;
    const auto keep = [](void *in, uint32_t at, void *what) { kept_anew((uint8_t *)in + at, 0xf35618, what, 0x4e6410); };
    const auto first = [self] { return of<uint8_t *>(0x5d4fd0, self); };
    const auto last = [self] { return of<uint8_t *>(0x5d5030, self); };
    tell(0x5cdb00, piece, self, place, place->x, place->y, place->z, place->slope, (uint32_t)place->turned, 0xff000000u, a, how);
    if (how & 0xff) ask(piece + 0x40, 0x10, 0u, shape);
    uint8_t *const was_first = first(), *const was_last = last();
    if (at_start || !last()) keep(self, LASTS, piece);
    if (!at_start || !first()) keep(self, FIRSTS, piece);
    tell(0x5c45e0, piece, self);
    if (at_start) {
        if (was_last) keep(piece, AFTER, was_last), keep(was_last, BEFORE, piece);
    } else if (was_first) keep(piece, BEFORE, was_first), keep(was_first, AFTER, piece);
    const auto join = [&](void *const &other, uint8_t is, uint32_t its_side, uint32_t other_side, uint32_t which) {
        if (!other || !joins) return;
        if (of<uint8_t *>(0x5bffe0, other) == self) keep(piece, its_side, other), keep(other, other_side, piece);
        else tell(0x5e67d0, self, which, other, (uint32_t)is);
    };
    join(place->before, place->before_is, BEFORE, AFTER, 1);
    join(place->after, place->after_is, AFTER, BEFORE, 0);
    return piece;
}

// ---- tracks looked for in folders ----------------------------------------------------------------------------------------------
void __thiscall unique_tracks_looked_for(uint8_t *self, Block *folder) {
    g_repeats_p++;
    Files files(*folder, "*.*");
    for (; files.more(); files.next()) {
        if (files.is_folder()) {
            if (!is_folder_inside(files)) continue;
            const FileName its_name(files);
            Text start, whole;
            unique_tracks_looked_for(self, joined_bytes(*joined(*folder, &start.block, "\\"), &whole.block, its_name.block));
            continue;
        }
        Text its_name;
        {
            const FileName in_bytes(files);
            tell(0xbcfef0, &its_name.block, &in_bytes.block);
        }
        unique_track_kept(self, *folder, its_name.block);
    }
}

// ---- a line of a file changed --------------------------------------------------------------------------------------------------
struct OpenStream {
    uint32_t room[4];
    OpenStream(const Block &path, uint32_t how) {
        const Bytes name(path);
        tell(0xbe5fd0, (uint32_t *)room, &name.block, how);
    }
    ~OpenStream() { of(0xbe4f30, room); }
    bool is_open() { return of<uint8_t>(0xbe40d0, room) != 0; }
};
bool deleted(const Block &path) {
    const Bytes name(path);
    return of<uint8_t>(0xbe4650, &name.block) != 0;
}
// the line of a text's file that it is on made another: the file written again beside the old one, which it then takes the place of
uint8_t __fastcall line_changed(uint32_t key, Block *line) {
    g_repeats_p++;
    struct Found {
        uint8_t *it;
        uint32_t rest[3];
        explicit Found(uint32_t of_key) { ((void(__fastcall *)(Found *, uint32_t, uint32_t))0xc43660)(this, of_key, LIST); }
        ~Found() { of(0xc425c0, this); }
        enum : uint32_t { LIST = 0x13e6b0c };
    } found(key);
    if (field(found.it, 8) != Found::LIST) return 0;   // (it is of another list, or none)
    void *handle[4] = {nullptr, nullptr, nullptr, found.it};
    void *const from_file = find_interface((uint8_t *)handle, (const int32_t *)0x13e6b08);
    if (!from_file) return 0;
    uint8_t *const place = ask<uint8_t *>(from_file, 0);
    if (!place) return 0;
    Text path;
    tell(0xc38440, field<void *>(place, 8), &path.block);
    const int32_t wanted = of<int32_t>(0xc37f00, field<void *>(place, 8));
    const auto beside = [&path](Text &to) -> const Block & { return *joined(path.block, &to.block, ".tmp"); };
    {
        OpenStream from(path.block, 0);
        if (!from.is_open()) return 0;
        struct Beside {
            Text name;
            OpenStream file;
            explicit Beside(const Block &path) : file(*joined(path, &name.block, ".tmp"), 3) { let_go(name.handed_over()); }
        } to(path.block);
        if (!to.file.is_open()) return 0;
        const auto write = [&to](const char *bytes, uint32_t count) { tell(0xbe4060, (uint32_t *)to.file.room, bytes, count); };
        enum { WORDS, RETURN, NEW_LINE } before = WORDS;
        for (int32_t at = 1; of<int32_t>(0xbe40b0, from.room) < of<int32_t>(0xbe4030, from.room);) {
            char letter;
            tell(0xbe5020, (uint32_t *)from.room, &letter, 1u);
            const auto is = letter == '\n' ? NEW_LINE : letter == '\r' ? RETURN : WORDS;
            if (is == NEW_LINE ? before == NEW_LINE : before != WORDS)   // (a line begun)
                if (++at == wanted) {
                    const uint32_t length = (*line)->length;
                    write(letters_of(*line), length);
                }
            if (is != WORDS || at != wanted) write(&letter, 1);
            before = is;
        }
        of(0xbe5360, to.file.room);
    }
    if (!deleted(path.block)) {
        Text name;
        deleted(beside(name));
        return 0;
    }
    const Bytes to(path.block);
    Text name;
    const Bytes from(beside(name));
    return ((uint8_t(__fastcall *)(const Block *, const Block *))0xbe46c0)(&from.block, &to.block);
}

// ---- an animal named -----------------------------------------------------------------------------------------------------------
// The name given is kept as it is to be shown when its kind is another: its kind's name and the ending for its age as marks, and
// what is its own by itself. Where the kind's name comes in the language's way of saying both tells which side its own is on.
void __thiscall animal_named(uint8_t *self, Block name) {
    g_repeats_p++;
    const Text given(name);
    Block &whole = field<Block>(self, 0x104), &own = field<Block>(self, 0x10c);
    const char *const NAME = "%NAME%", *const SPECIES = "%SPECIES%", *const SUFFIX = "%SUFFIX%";
    const auto put_for = [](Block &in, const Block &old, const Block &other) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&in, &old, &other); };
    const auto where = [](const Block &in, const char *what) { return tell<int32_t>(0xbd0960, (void *)&in, what, 0u); };
    const auto only_name = [&] {
        let_go(whole);
        whole = wide_text(NAME);
    };
    const bool is_known = [&] {
        Text plain;
        const Block *const its = ((Block * (__fastcall *)(Block *, const Block *))0xcd27d0)(&plain.block, &given.block);
        const Text sad(wide_text("sad panda"));
        return !tell(0xbce970, (void *)its, &sad.block);
    }();
    if (is_known) {
        text_shared(own, given.block);
        only_name();
        return;
    }
    text_shared(whole, given.block);
    {
        const Text mark(wide_text(SPECIES));
        const Text its_kind(wide_or_none(field<const uint16_t *>(field<void *>(of<void *>(0xb449d0, self), 0x54), 0x3c)));
        put_for(whole, its_kind.block, mark.block);
    }
    {
        const Text mark(wide_text(SUFFIX));
        Text suffix;
        put_for(whole, *tell<Block *>(0xb38560, self, &suffix.block), mark.block);
    }
    let_go(own);
    own = wide_text("");
    if (where(whole, SPECIES) == -1 && where(whole, SUFFIX) == -1) {   // (nothing of its kind's)
        text_shared(own, whole);
        only_name();
        return;
    }
    const auto own_put_for_mark = [&] {
        const Text mark(wide_text(NAME));
        put_for(whole, own, mark.block);
    };
    Text way;
    tell(0xb393e0, self, &way.block);
    const int32_t its_name = where(way.block, NAME), its_species = where(way.block, SPECIES);
    if (its_name < its_species) {   // its own name first: all before the first mark
        int32_t end = tell<int32_t>(0xbced70, &whole, (uint32_t)'%', 0u);
        if (end <= 0) return;
        if (own_letter(whole, end - 1) == ' ') end--;
        {
            Text start;
            text_shared(own, *part_of_text(whole, &start.block, 0, end));
        }
        own_put_for_mark();
    } else if (its_name > its_species) {   // or after its kind's, up to the next mark
        int32_t at = where(whole, SPECIES);
        if (at == -1) return;
        at += Text(wide_text(SPECIES)).block->length;
        if (at == -1 || (uint32_t)at >= whole->length) return;
        if (own_letter(whole, at) == ' ') at++;
        for (; (uint32_t)at < whole->length; at++) {
            const uint16_t letter = own_letter(whole, at);
            if (letter == '%') break;
            const uint32_t length = own->length;
            room_for(own, length + 2);
            own->wide[length] = letter;
            own->wide[length + 1] = 0;
            own->length = length + 1;
        }
        if (own->length) own_put_for_mark();
    }
}

// ---- the window that chooses what a laser writes -------------------------------------------------------------------------------
struct NamedIn { uint32_t unknown; uint8_t is_known; uint8_t pad[3]; const char *name; };   // what a kind of window is called in
template <class F> void full_name(uint32_t own, Block *name, F made) {   // (its kind's name before its own)
    const NamedIn *const its = at<const NamedIn *>(own);
    if (!name) {
        Text whole;
        made(tell<const Block *>(0x41c740, &whole.block, its));
        return;
    }
    {
        const Text kind(its->name ? wide_text(its->name) : no_wide_text());
        Text start, whole;
        text_shared(*name, *joined(*joined(kind.block, &start.block, ":"), &whole.block, *name));
    }
    made(name);
}
struct TextsKept { Block *all; int32_t count; };
void files_listed(TextsKept &kept, Files &files, const Block &folder) {
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        tell(0x460f20, &kept, kept.count + 1);
        const FileName name(files);
        Text start, whole;
        const Block &path = *joined_bytes(*joined(folder, &start.block, "\\"), &whole.block, name.block);
        text_shared(kept.all[kept.count - 1], path);
    }
}
uint8_t *__thiscall writing_chooser_made(uint8_t *self, uint8_t *maker, Block *name, uint32_t whose) {
    g_repeats_p++;
    enum : uint32_t { OWN = 0x13ce578, LISTENS = 0xd4, FILES = 0xdc };
    full_name(OWN, name, [&](const Block *full) { tell(0x6af7e0, self, maker ? maker : at<uint8_t *>(OWN), full); });
    tell(0xcd2b30, self + LISTENS, at(0x10ec9e8));
    field(self, 0) = 0xf95950, field(self, 4) = 0xf9593c, field(self, LISTENS) = 0xf95934;
    for (uint32_t i = FILES; i < 0xf0; i += 4) field(self, i) = 0;
    field(self, 0xf0) = whose;
    made_known(maker, OWN, 0x1400128, LISTENS);
    TextsKept &kept = field<TextsKept>(self, FILES);
    {
        const Text folder(wide_text("LaserWriting"));
        Files files(folder.block, "*.lwr");
        if (Block *const old = kept.all) {
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(old, sizeof *old, ((uint32_t *)old)[-1], 0x4012e0);
            ((void(__cdecl *)(void *))0xbce010)((uint32_t *)old - 1);
            kept.all = nullptr;
        }
        kept.count = 0;
        files_listed(kept, files, folder.block);
    }
    Text folder;
    {
        Text its_own, documents, start, both;
        const Block *const own = of<Block *>(0x458150, &its_own.block);
        joined(*joined(*joined(*of<Block *>(0x458130, &documents.block), &start.block, "\\"), &both.block, *own), &folder.block, "\\LaserWriting");
    }
    Files files(folder.block, "*.lwr");
    files_listed(kept, files, folder.block);
    return self;
}

// ---- a track put in from a file ------------------------------------------------------------------------------------------------
struct LookedAt {   // one of the game's texts, looked at first
    const GameTextRef ref;
    explicit LookedAt(const char *name) : ref(name) {
        const void *looked_at = &ref;
        of(0x49b9f0, &looked_at);
    }
};
void __thiscall track_put_in(uint8_t *self, uint32_t chosen) {
    g_repeats_p++;
    enum : uint32_t { TOOL = 0x12f8084, TRACK = 0x12f5544 };
    tell(0x672dd0, self, chosen);
    Text path;
    {
        Text its_name, its_own, documents, a, b, c;
        const Block *const name = tell<Block *>(0xa39f60, field<void *>(self, 0x158), &its_name.block);
        const Block *const own = of<Block *>(0x458150, &its_own.block);
        joined(*joined(*joined(*joined(*of<Block *>(0x458130, &documents.block), &a.block, "\\"), &b.block, *own), &c.block, "\\Coasters\\"), &path.block, *name);
    }
    uint32_t made[5];
    in_place::reference_null(made);
    const uint32_t wrong = ((uint32_t(__fastcall *)(const char *, uint32_t *))0xa3dc00)(letters_of(path.block), made);
    if (!wrong) {
        if (!at(TOOL))
            if (void *const room = memory(0x54)) tell(0x659770, room, 0u);
        of(0x659630, at<void *>(TOOL));
        void *const handle = (void *)(uintptr_t)made[1];
        if (uint8_t *const track = part_of(&made[1], TRACK)) {
            uint32_t x = 0, y = 0;
            tell(0x843d60, track + 0x40, 1u, 0u, 0u, &x, &y, 0u, 0xfu, 0u, 0u, 0u, 1u);
            field(track, 0x6c0) = 0x3e99999a;   // (0.3)
            if (void *const room = memory(0xa8)) tell(0x4e1ca0, room, 0u, track, 0u);
        } else if (void *const object = field<void *>(handle, 0xc)) ask(object, 0, 1u);
    } else {
        static const char *const WHY[] = {"TrackImporter_Error_FileNotFound", "TrackImporter_Error_UnknownFileFormat", "TrackImporter_Error_UnsupportedRideType", "TrackImporter_Error_UnsupportedRidePart",
                                          "TrackImporter_Error_MisfitRidePart"};
        Text message(no_wide_text());
        if (wrong <= 5) {
            const LookedAt found(WHY[wrong - 1]);
            let_go(message.block);
            message.block = words_of(found.ref);
        } else {
            let_go(message.block);
            message.block = wide_text("Unknown error");
        }
        void *const box = new_box(0);
        const Block start = wide_text("");
        const LookedAt found("TrackImporter_Error_Title");
        const Block title = words_of(found.ref);
        box_asks(box, message.shared(), title, nullptr, ONE_BUTTON, start);
    }
    of(0x40f730, made);
}

// ---- what is typed in another language -----------------------------------------------------------------------------------------
enum Message : uint32_t { LETTER = 0x102, TYPING_BEGUN = 0x10d, TYPING_ENDED = 0x10e, TYPED = 0x10f, TOLD = 0x282 };
void typing_box_says(uint32_t name, const char *what, void *over) {
    void *const box = new_box(name);
    const Block start = wide_text(""), title = wide_text("");
    const GameTextRef found(what);
    box_asks(box, words_of(found), title, over, (Buttons)3, start);
}
// what the system tells a window of typing with an input method: whether that is all there is to do with it
uint8_t __thiscall typing_told(uint8_t *self, uint32_t what, uint32_t which, uint32_t more) {
    g_repeats_p++;
    const auto numbers_kept = [](uint32_t is, uint32_t of_them) { return ((uint32_t(__cdecl *)(uint32_t, uint32_t))0xdde54d)(is, of_them); };
    if (((numbers_kept(0, 0) & 0x30000) | 0x300) != at(0x10f2f6c)) numbers_kept(at(0x10f2f6c), 0x30300);
    const bool is_fit = tell<uint8_t>(0x69ba20, self, at<uint32_t(__stdcall *)(uint32_t)>(0xf2633c)(0), 0u) != 0;
    const uint32_t is_used = at(0x10edbb0);
    if (what != TOLD && what != LETTER) {
        if (!is_used) {
            if (self[0x20] && is_fit) typing_box_says(0x4fc7416, "IMEMessage_SwitchOnIME", self);
            return 1;
        }
        if (!is_fit) {
            typing_box_says(0x4fc7417, "IMEMessage_LangInvalid", self);
            return 1;
        }
    }
    uint8_t *const windows = at<uint8_t *>(0x12f8420);
    void *const window = field<void *>(self, 0x14);
    void *const shown = windows ? field<void *>(windows, 0x144) : nullptr;   // where what is typed shows
    const auto speaks = [self](const char *language) {
        const Text its(wide_text(language));
        return !tell(0xbce970, self + 0x24, &its.block);
    };
    const auto room_for_it = [](uint32_t bytes, uint32_t line) {
        return ((uint8_t * (__fastcall *)(uint32_t, const char *, uint32_t))0xbce020)(bytes, (const char *)0xf5df80, line);   // (who asks for it)
    };
    const auto close = [&] { of(0x68eda0, shown); };
    switch (what) {
    case TYPING_BEGUN:
        if (shown) {
            self[0x2a] = 1;
            of(0x68d620, shown);
        } else ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xbb257e)(window, 0x15, 1, 0);
        return 1;
    case TYPING_ENDED:
        if (shown) close(), of(0x68d750, shown);
        return 1;
    case TYPED:
        if (!shown) return 1;
        if (!speaks("Jp")) {
            if (speaks("Ko")) {
                tell(0x69b160, self, which, more, shown);
                return 1;
            }
            speaks("Ch");   // (asked, and the same either way)
        }
        tell(0x69d460, self, which, more, shown);
        return 1;
    case TOLD: break;
    default: return 0;
    }
    switch (which) {
    case 3: case 5: {   // the words to choose from
        struct Choices { uint32_t size, style, count, chosen, first, on_page, at[1]; };
        const auto asked = [window](void *to, uint32_t bytes) { return ((uint32_t(__stdcall *)(void *, uint32_t, void *, uint32_t))0xbb25ba)(window, 0, to, bytes); };
        if (!shown || !is_used) return 1;
        const uint32_t size = asked(nullptr, 0);
        if (!size) return 1;
        Choices *const all = (Choices *)room_for_it(size, 0x2b8);
        for (uint32_t i = 0; i < size; i++) ((volatile uint8_t *)all)[i] = 0;
        if (asked(all, size)) {
            tell(0x68ed50, shown, all->first, all->on_page, all->chosen);
            for (uint32_t i = 0; i < all->count; i++) {
                const Text one(wide_or_none((const uint16_t *)((uint32_t)(uintptr_t)all + all->at[i])));
                ask((uint8_t *)shown + 0xd4, 0, &one.block);
            }
        }
        of(0xbce060, all);
        return 1;
    }
    case 4:
        if (shown) close();
        return 1;
    case 6:
        if (windows) ask(windows, 0xe4);
        return 1;
    case 9: case 10: case 11: return 1;
    case 13: {   // what is wrong, in the system's words
        const auto asked = [window](void *to, uint32_t bytes) { return ((uint32_t(__stdcall *)(void *, uint32_t, void *, uint32_t))0xbb25b4)(window, 3, to, bytes); };
        const uint32_t room = asked(nullptr, 0) + 2;
        uint16_t *const words = (uint16_t *)room_for_it(room, 0x2de);
        words[asked(words, room) >> 1] = 0;
        void *const box = new_box(0x4fc7418);
        const Block start = wide_text(""), title = wide_text("");
        box_asks(box, wide_or_none(words), title, nullptr, ONE_BUTTON, start);
        of(0xbce060, words);
        return 1;
    }
    case 14:
        if (more == 0x13 && shown) close();
        if (speaks("Ch") && shown) tell(0x69d5a0, self, shown);
        return 1;
    default: return 0;
    }
}

// ---- a visitor let go ----------------------------------------------------------------------------------------------------------
void refers_to_nothing(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}
void gone_for_good(uint8_t *reference) { told_no_more(*(Reference *)reference); }
uint8_t *made_once(uint32_t global, uint32_t size, uint32_t maker) {   // (the one there is of a thing that keeps itself there)
    if (!at(global))
        if (void *const room = memory(size)) tell(maker, room, 0u);
    return at<uint8_t *>(global);
}
void __fastcall visitor_gone(uint8_t *self) {
    g_repeats_p++;
    enum : uint32_t { RIDE = 0x13417cc, HEARS = 0x12f4c64, HAS_PLACE = 0x13070dc, THING = 0x130694c, PLACES = 0x13070cc, SOUNDS = 0x133a270 };
    field(self, 0) = 0xf72160, field(self, 4) = 0xf7215c, field(self, 0x40) = 0xf72140, field(self, 0x48) = 0xf72120;
    uint8_t *const on = self + 0x37c, *const holds = self + 0x31c;
    if (uint8_t *const ride = kept_part<RIDE>(on + 4)) {
        of(0x9d5970, ride);
        refers_to_nothing(on);
    }
    // what it knows, unknown to those it is known by
    for (int32_t i = 0; i < field<int32_t>(self, 0x27c); i++) {
        struct Told { uint8_t *self; int32_t i; uint8_t *entry() const { return field<uint8_t *>(self, 0x278) + i * 0x34; } } told = {self, i};
        if (!field(told.entry(), 0)) continue;
        uint8_t *const by = part_of(told.entry() + 0x10, HEARS);
        if (!by) continue;
        call_in_place(0x49c740, by + 0x108, 0x18, [](uint8_t *area, void *context) {
            const Told &it = *(const Told *)context;
            in_place::reference_to((uint32_t *)area + 1, it.self);
            *(uint32_t *)area = field(it.entry(), 0);
        }, &told);
    }
    tell(0x9fb280, field<void *>(singleton(0x425920), 0x78), field(self, 0xc8));
    tell(0x7b4fa0, made_once(0x1306cd0, 0xe4, 0x7b6180), self);
    if (self[0x2c] & 1)
        for (uint32_t k = 0; k < 5; k++) {
            void *const holder = self + 0x128 + k * 0x14;
            if (!has_object(holder)) continue;
            uint8_t *const its = part_of(holder, HAS_PLACE);
            if (!at(PLACES))
                if (void *const room = memory(0x6c)) of(0x7be2f0, room);
            tell(0x7bc060, at<void *>(PLACES), its);
        }
    if (field(self, 0x1a8) != ~0u) tell(0x8eb6c0, singleton(0x8ea330), field(self, 0x1a8));
    of(0x7ce720, self);
    for (;;) {   // each thing it kept a reference to
        Node *const first = field<Node *>(self, 0x2ec);
        if (!first->next) break;
        unlink(first);
        refers_to_nothing((uint8_t *)first->value);
        if (uint8_t *const reference = (uint8_t *)first->value) {
            gone_for_good(reference);
            ((void(__cdecl *)(void *))0xbce000)(reference);
        }
        ((void(__cdecl *)(void *))0xbce000)(first);
    }
    of(0x7622d0, self + 0x2bc);
    if (uint8_t *const thing = kept_part<THING>(holds + 4)) ask(thing, 0, 1u);
    refers_to_nothing(holds);
    Node *const among = (Node *)(self + 0x3c8);   // (it may be in no list)
    if (among->prev && among->next && among->next->prev == among && among->prev->next == among) unlink(among);
    if (void *const thought = field<void *>(self, 0x3dc)) {
        of(0xa7a100, thought);
        if (void *const still = field<void *>(self, 0x3dc)) {
            of(0xa79ee0, still);
            ((void(__cdecl *)(void *))0xbce000)(still);
        }
    }
    if (field<int32_t>(self, 0x22c) >= 0) {
        if (!at(SOUNDS)) {
            if (void *const room = memory(0x178)) tell(0x947720, room, 0u, 0u, 0u);
            if (!(at<uint8_t *>(SOUNDS)[0x2c] & 1)) of(0x800860, at<void *>(SOUNDS));
        }
        tell(0x8fffe0, field<void *>(at<void *>(SOUNDS), 0x154), field(self, 0x22c));
        field(self, 0x22c) = ~0u;
    }
    if (field<int32_t>(self, 0x3f8) >= 0) tell(0x964b80, at<void *>(0x133b4cc), field(self, 0x3f8));
    of(0x7a9550, self + 0x208);
    // then what it is made of, the last first
    gone_for_good(on);
    gone_for_good(self + 0x354);
    of(0x7d4140, self + 0x338);
    gone_for_good(holds);
    gone_for_good(self + 0x2bc);
    let_go(field<Block>(self, 0x2a0));
    of(0x4c2370, self + 0x278);
    const auto each_gone = [](void *all, uint32_t size, uint32_t count, uint32_t gone) { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, count, gone); };
    const auto memory_gone = [](void *it) { ((void(__cdecl *)(void *))0xbce010)(it); };
    if (uint32_t *const all = field<uint32_t *>(self, 0x270)) {
        each_gone(all, 0x1c, all[-1], 0x6fd630);
        memory_gone(all - 1);
        field(self, 0x270) = 0;
    }
    gone_for_good(self + 0x208), gone_for_good(self + 0x1ec), gone_for_good(self + 0x1bc);
    let_go(field<Block>(self, 0x1b0));
    of(0x7e5100, self + 0x198);
    each_gone(self + 0x124, 0x14, 5, 0x40f730);
    if (void *const it = field<void *>(self, 0xe8)) {
        memory_gone(it);
        field(self, 0xe8) = 0;
    }
    of(0x4749e0, self + 0x40);
    of(0x800940, self);
}

// ---- whether a visitor may touch a thing on the course -------------------------------------------------------------------------
// what a golfer's stroke, or a walk to the hole, passes through: the pieces it is on, those after them, and what goes that way
uint8_t __thiscall is_passed_through(uint8_t *self, uint8_t *piece_of, uint8_t *thing) {
    g_repeats_p++;
    enum : uint32_t { LOOKS = 0x130bbec, KIND = 0x130b5c8 };
    uint8_t *const its_ride = part_of(piece_of + 0xbc, LOOKS);
    if (at(0x10edc78)) {
        if ((its_ride ? its_ride + 0x40 : nullptr) == thing) return 1;
        if (its_ride && ask(its_ride + 0x40, 0x48) == field(self, 0x4a0)) return 1;
    }
    void *const course = field<void *>(self, 0x4a8);
    if (field(self, 0x18) != 3 || !course || !field(self, 0x530)) return 0;
    const auto is_one_of = [=](uint32_t a, uint32_t b) {
        uint8_t *const ends = field<uint8_t *>(self, 0x530);
        return thing == field<uint8_t *>(ends, a) || thing == field<uint8_t *>(ends, b);
    };
    const auto is_its = [=](uint8_t *piece) { return kept_part<KIND>(piece + 0x98) == piece_of; };
    const auto after = [](uint8_t *piece) { return of<uint8_t *>(0x5c6e30, piece); };
    if (is_one_of(0x34, 0x3c)) {
        const uint8_t *const now = field<uint8_t *>(field<void *>(self, 0x4e0), 0x18);
        const uint32_t turned = now[0x30];
        void *const way = field<void *>((void *)now, 8);
        const bool backwards = self[0x53c] != 0;
        const auto crosses = [&](uint8_t *piece) {
            const auto its_way = [piece] { return ask<void *>(piece + 0x40, 0x94); };
            const auto goes = [](void *along, uint32_t how) { return tell<uint8_t>(0xbc9460, along, how) != 0; };
            const uint32_t its_turn = piece[0x190];
            if (goes(its_way(), backwards ? its_turn : its_turn ^ 1) && goes(way, backwards ? turned ^ 1 : turned)) return true;
            return of<uint8_t>(0xbc5eb0, its_way(), way) != 0;
        };
        if (uint8_t *const piece = of<uint8_t *>(backwards ? 0x5d5030 : 0x5d4fd0, course)) {
            if (is_its(piece) && crosses(piece)) return 1;
            uint8_t *const next = after(piece);
            if (next && is_its(next) && crosses(next)) return 1;
        }
    }
    if (is_one_of(0x38, 0x40))
        for (uint32_t end = 0x34; end <= 0x3c; end += 8) {
            uint8_t *const piece = field<uint8_t *>(of<void *>(0x4efd40, field<void *>(self, 0x4e0)), end);
            if (!piece) continue;
            if (is_its(piece)) return 1;
            uint8_t *const next = after(piece);
            if (next && is_its(next)) return 1;
        }
    if (!its_ride) return 0;
    uint8_t *const moving = of<uint8_t *>(0x4eda80, its_ride);
    return moving && !ask(moving + 0x40, 0x84);
}

// ---- the effects on a car listed -----------------------------------------------------------------------------------------------
void __fastcall car_effects_listed(uint8_t *self) {
    g_repeats_p++;
    enum : uint32_t { CAR = 0x15c, BONE = 0x160, PARTICLE = 0x164, LIST = 0x198 };
    of(0x643030, self);
    static const struct { uint32_t what, shown_by; const char *none; } LABELS[] = {{PARTICLE, 0x184, "<Particle Name>"}, {BONE, 0x180, "<Bone Name>"}, {CAR, 0x17c, "<Car Name>"}};
    for (const auto &label : LABELS) {
        const Block &its = field<Block>(self, label.what);
        const bool is_none = [&] {
            const Text nothing(wide_text(""));
            return !tell(0xbce970, (void *)&its, &nothing.block);
        }();
        const Text instead(is_none ? wide_text(label.none) : nullptr);
        text_shared(field<Block>(field<void *>(self, label.shown_by), 0x114), is_none ? instead.block : its);
    }
    struct Effect { Block particle, car, bone; uint32_t rest[2]; };   // (each on a bone of a car)
    struct Effects { uint8_t unknown[0x40]; Effect *all; int32_t count; } *const effects = of<Effects *>(0x9d4c70, singleton(0x477680));
    const auto is_on_it = [&](int32_t i) { return !tell(0xbce9d0, &effects->all[i].car, self + CAR); };
    int32_t count = 0;
    for (int32_t i = 0; i < effects->count; i++) count += is_on_it(i);
    tell(0x6a0b20, field<void *>(self, LIST), count);
    int32_t line = 0;
    for (int32_t i = 0; i < effects->count; i++) {
        if (!is_on_it(i)) continue;
        const Effect &one = effects->all[i];
        Text a, b, c, whole;
        joined(*joined(*joined(*joined(one.car, &a.block, " : "), &b.block, one.bone), &c.block, " : "), &whole.block, one.particle);
        void *const list = field<void *>(self, LIST);
        text_shared(field<Block *>(list, 0x1c8)[line++], whole.block);
        of(0x6a0560, list);
    }
}

// ---- a firework display's name given -------------------------------------------------------------------------------------------
void __thiscall display_named(uint8_t *self, const Block *folder, const Block *name) {
    g_repeats_p++;
    enum : uint32_t { PATH = 0x384, BOX = 0x2ec };
    const auto done = [self] { tell(0x6b0990, self); };
    if (!field(self, 0x2e8)) return done();
    Block &path = field<Block>(self, PATH);
    {
        Text whole;
        text_shared(path, *joined(*folder, &whole.block, *name));
    }
    if (!tell<uint8_t>(0x402550, &path, wide_text(".fwd"))) add_letters(path, ".fwd");
    const auto refused = [&](const char *why) {
        void *const box = new_box(0);
        const Block start = wide_text(""), title = wide_text("");
        const GameTextRef found(why);
        box_asks(box, words_of(found), title, nullptr, ONE_BUTTON, start);
    };
    const char *const why = !(*name)->length            ? "SGD_NeedANameTitle"
                            : (*name)->wide[0] == '.' ? "SGD_NameCannotStartWithDot"
                            : (*name)->wide[0] == ' ' ? "SGD_NameCannotStartWithSpace"
                                                      : nullptr;
    if (why) refused(why);
    else if (is_file(path)) {   // whether it is to be written over
        const auto its = [](const char *what) {
            const GameTextRef found(what);
            return words_of(found);
        };
        const Text question(its("SGD_ConfirmSave"));
        Text words(its("SGD_SaveOverFile"));
        {
            const Text mark(wide_text("%FILENAME%"));
            ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&words.block, &mark.block, name);
        }
        const Block start = wide_text("");
        box_asks(self + BOX, words.shared(), question.shared(), self + 0x154, YES_OR_NO, start);
    } else tell(0x9a62b0, self, &path);
    done();
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbadef0[] = {0x6a, 0xff, 0x68, 0x60, 0xbf, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::PicturesCounted", 0xbadef0, first_0xbadef0, (&pictures_counted), &g_repeats_p);
static const uint8_t first_0x742780[] = {0x6a, 0xff, 0x68, 0x3a, 0xe0, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::NameForAFile", 0x742780, first_0x742780, (&name_for_a_file), &g_repeats_p);
static const uint8_t first_0x5e6c30[] = {0x6a, 0xff, 0x68, 0xcb, 0x61, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::PiecePut", 0x5e6c30, first_0x5e6c30, (&piece_put), &g_repeats_p);
static const uint8_t first_0xb936d0[] = {0x6a, 0xff, 0x68, 0x24, 0x9d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::UniqueTracksLookedFor", 0xb936d0, first_0xb936d0, (&unique_tracks_looked_for), &g_repeats_p);
static const uint8_t first_0xbdb620[] = {0x6a, 0xff, 0x68, 0x28, 0xdd, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::LineChanged", 0xbdb620, first_0xbdb620, (&line_changed), &g_repeats_p);
static const uint8_t first_0xb3b700[] = {0x6a, 0xff, 0x68, 0x22, 0x3c, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::AnimalNamed", 0xb3b700, first_0xb3b700, (&animal_named), &g_repeats_p);
static const uint8_t first_0xae6e40[] = {0x6a, 0xff, 0x68, 0x37, 0xc3, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::WritingChooserMade", 0xae6e40, first_0xae6e40, (&writing_chooser_made), &g_repeats_p);
static const uint8_t first_0xa3cb60[] = {0x6a, 0xff, 0x68, 0x1e, 0xe7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::TrackPutIn", 0xa3cb60, first_0xa3cb60, (&track_put_in), &g_repeats_p);
static const uint8_t first_0x69dc10[] = {0x6a, 0xff, 0x68, 0x33, 0xc8, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::TypingTold", 0x69dc10, first_0x69dc10, (&typing_told), &g_repeats_p);
static const uint8_t first_0x7dc940[] = {0x6a, 0xff, 0x68, 0xd5, 0x88, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::VisitorGone", 0x7dc940, first_0x7dc940, (&visitor_gone), &g_repeats_p);
static const uint8_t first_0x4f26a0[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x88, 0xbc};
REWRITE("RepeatsP::IsPassedThrough", 0x4f26a0, first_0x4f26a0, (&is_passed_through), &g_repeats_p);
static const uint8_t first_0x57bc40[] = {0x6a, 0xff, 0x68, 0x65, 0xff, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::CarEffectsListed", 0x57bc40, first_0x57bc40, (&car_effects_listed), &g_repeats_p);
static const uint8_t first_0x9a7100[] = {0x6a, 0xff, 0x68, 0x5b, 0x0e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsP::DisplayNamed", 0x9a7100, first_0x9a7100, (&display_named), &g_repeats_p);
