// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the path of a track's piece
// mended, a piece taken out of its track, who someone is in words, the pages a menu's buttons open, a folder's files read, and what a
// piece of track may have on it.
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"
#include "language_text.h"

namespace {

volatile long g_repeats_e;
using Block = TextBlock *;
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
// what a function gives its text to made what a text says (shared, unless it already is)
void made_same(Block &text, const Block &with) {
    if (with == text) return;
    let_go(text);
    text = with;
    ++text->holders;
}
Block narrowed(const Block &from) {   // in bytes
    Block made;
    tell(0xbd01c0, &made, (const void *)&from);
    return made;
}
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block *cut(const Block &from, Block *to, uint32_t start, uint32_t count) { return tell<Block *>(0xbd0810, (void *)&from, to, start, count); }
int32_t found_in(const Block &text, const char *what) { return tell<int32_t>(0xbd0960, (void *)&text, what, 0u); }
void said_anew(Block &text, const char *words) {   // (what it said is let go first)
    let_go(text);
    text = wide_text(words);
}

// ---- the path of a track's piece -----------------------------------------------------------------------------------------------
int32_t as_compared(uint32_t letter) { return ((int32_t(__cdecl *)(uint32_t))0xdde005)(letter); }
uint16_t letter_at(const Block &text, uint32_t at) { return at < text->length ? text->wide[at] : 0; }
bool has_at(const Block &text, uint32_t at, const char *what) {
    uint32_t count = 0;
    while (what[count]) count++;
    if (text->length < at + count) return false;
    for (uint32_t i = 0; i < count; i++)
        if (as_compared(letter_at(text, at + i)) != as_compared((uint32_t)(int32_t)what[i])) return false;
    return true;
}
bool reads(const Block &text, const char *what) {
    char how = 0;
    return tell<int32_t>(0xcd5370, &how, &text, what) == 0;
}
template <int N> bool reads_any(const Block &text, const char *const (&names)[N]) {
    for (const char *const name : names)
        if (reads(text, name)) return true;
    return false;
}
// a piece's path as older parks have it made what it is now: of a custom track the file its folder leads to, of the rides whose pieces
// were kept with the ride's own style the folder of their track, and of a station's platforms the kind the piece's name starts with
void __fastcall piece_path_mended(uint8_t *self) {
    g_repeats_e++;
    Text rest(no_wide_text());
    Block &path = field<Block>(self, 0xb8), &name = field<Block>(self, 0xbc);
    const auto known = [](uint32_t *file, Text &where) { return tell<void *>(0x496610, singleton(0x496040), file, &where.block); };
    const auto rest_from = [&rest](const Block &from, uint32_t start) {
        Text part;
        made_same(rest.block, *cut(from, &part.block, start, ~0u));
    };
    const auto own_track = [&] {   // (a folder of its own among the tracks, not one of the game's)
        uint32_t after;
        if (has_at(path, 0, "Tracks\\Coasters")) after = 15;
        else if (has_at(path, 0, "Tracks\\TrackedRides")) after = 19;
        else return false;
        if (has_at(path, after, "\\Track")) return false;
        rest_from(path, after + 1);
        const int32_t end = found_in(rest.block, "\\");
        if (end == -1) return false;
        rest_from(rest.block, end + 1);
        return true;
    };
    if (own_track()) {
        uint32_t file[13], folder[13], track[7];
        {
            Text where(narrowed(path));
            known(file, where);
        }
        {
            Text where(narrowed(path)), what(narrowed(rest.block));
            tell(0x4a2db0, (uint32_t *)track, &what.block, known(folder, where), 1u);
            tell(0xbd99e0, (uint32_t *)folder);
        }
        if (tell<uint8_t>(0xbd1420, (uint32_t *)track, 0u)) {
            Text whole;
            {
                Text start;
                const Block *const begun = joined(path, &start.block, "\\..\\");
                uint8_t *const shape = (uint8_t *)(uintptr_t)track[2];
                const uint8_t sides = tell<uint8_t *>(0xbb3e70, tell<void *>(0xbb4280, shape))[1];
                joined(*begun, &whole.block, sides >= 2 ? *field<const char **>(shape, 0x16c) : field<const char *>(shape, 0xd0));
            }
            for (uint32_t i = 0; i < whole.block->length; i++)
                if (own_letter(whole.block, i) == '/') own_letter(whole.block, i) = '\\';
            for (int32_t at; (at = found_in(whole.block, "\\..\\")) != -1;) {   // a folder and the way out of it again left out
                const uint32_t after = at + 4;
                do at--;
                while (at >= 0 && own_letter(whole.block, at) != '\\');
                Text end, start, both;
                const Block *const its_end = cut(whole.block, &end.block, after, ~0u), *const its_start = cut(whole.block, &start.block, 0, at + 1);
                made_same(whole.block, *joined(*its_start, &both.block, *its_end));
            }
            made_same(path, whole.block);
        }
        tell(0xbd1880, (uint32_t *)track);
        tell(0xbd99e0, (uint32_t *)file);
    }
    static const char *const WITH_STYLE[] = {"Style\\Vanilla\\Rides\\CrazyGolf\\CrazyGolf", "Style\\Vanilla\\Rides\\Elevator\\Elevator", "Style\\Vanilla\\Rides\\LauncherFreeFall\\LauncherFreeFall",
                                             "Style\\Vanilla\\Rides\\RotoDrop\\RotoDrop", "Style\\Vanilla"};
    static const char *const GOLF[] = {"Station", "Straight", "PathCorner", "StraightTo1mSlope", "2mSlope", "1mSlopetoStraight", "Hole01", "Hole02", "Hole03", "Hole04", "Hole05", "Hole06"};
    static const char *const ELEVATOR[] = {"ElevatorBaseSec", "ElevatorMidSec", "ElevatorTopSec"}, *const LAUNCHER[] = {"LauncherFFBaseSec", "LauncherFFMidSec", "LauncherFFTopSec"},
                      *const ROTO_DROP[] = {"RotoDropBase", "RotoDropMidSec", "RotoDropTop"};
    if (reads_any(path, WITH_STYLE)) {
        if (reads_any(name, GOLF)) said_anew(path, "Tracks\\TrackedRides\\TrackBased15\\TrackBased15");
        if (reads_any(name, ELEVATOR)) said_anew(path, "Tracks\\TrackedRides\\TrackBased16\\TrackBased16");
        if (reads_any(name, LAUNCHER)) said_anew(path, "Tracks\\TrackedRides\\TrackBased17\\TrackBased17");
        if (reads_any(name, ROTO_DROP)) said_anew(path, "Tracks\\TrackedRides\\TrackBased18\\TrackBased18");
    }
    const auto of_demo = [&path] {   // ("Demo" at the end of what is no file)
        Text where(narrowed(path));
        if (tell<uint8_t>(0xbdac20, &where.block) || path->length < 4) return false;
        for (uint32_t i = 0; i < 4; i++)
            if (as_compared(letter_at(path, path->length - 4 + i)) != "Demo"[i]) return false;
        return true;
    };
    if (of_demo()) tell(0xbd0080, &path, path->length - 4);
    Text platform;
    {
        const Text set(wide_text("\\Vanilla\\StationSet01"));
        Text platforms(wide_text("Tracks\\Platforms"));
        joined(platforms.block, &platform.block, set.block);
    }
    char how = 0;
    if (tell<int32_t>(0xcd5640, &how, &path, &platform.block) == 0) {
        Text kind(no_wide_text());
        for (const char *const one : (const char *const[]){"CableCar", "GoKart", "Inverted", "NoPlatform", "Standard", "Wooden"})
            if (has_at(name, 0, one)) said_anew(kind.block, one);
        const Text style(wide_text("\\Vanilla\\")), platforms(wide_text("Tracks\\Platforms"));
        Text start, all;
        made_same(path, *joined(*joined(platforms.block, &start.block, style.block), &all.block, kind.block));
    }
    uint32_t file[13], piece[7];
    {
        Text where(narrowed(path));
        known(file, where);
    }
    tell(0xbd14e0, self + 0xc4, tell<void *>(0x5cdf30, (uint32_t *)piece, &name, (uint32_t *)file));
    tell(0xbd1880, (uint32_t *)piece);
    self[0xf4] = 1;
    tell(0xbd99e0, (uint32_t *)file);
}

// ---- a track's pieces ----------------------------------------------------------------------------------------------------------
// a piece taken out of its track: the ends made the pieces next to it, those let go of it, and what is left behind it a track of its own
void __thiscall piece_out(uint8_t *self, uint8_t *piece, bool ride_may_end) {
    g_repeats_e++;
    const uint32_t CLASS = 0xf35618, KEEP = 0x4e6410, TRACK_END = 0x1d;
    const auto next = [piece] { return kept_part<0x12f5608>(piece + 0x178); };
    const auto before = [](uint8_t *of) { return kept_part<0x12f5608>(of + 0x15c); };
    const auto ride = [self] { return kept_part<0x12f54e0>(self + 0x54); };
    const bool closed = tell<uint8_t>(0x5d9720, self);
    void *const shape = piece + 0x40;
    if (ask(shape, 0x94) && field(ask<void *>(shape, 0x94), 0x10) == TRACK_END && next()) {
        uint32_t which = 0xf3f730, what = 0xf3f72c;   // (two ways of asking, by their classes)
        tell(0x5e3f00, self, next(), &what, &which, 0u);
    }
    if (piece == tell<uint8_t *>(0x5d5030, self) || closed) kept_anew(self + 0x88, CLASS, next(), KEEP);
    if (piece == tell<uint8_t *>(0x5d4fd0, self) || closed) kept_anew(self + 0x6c, CLASS, before(piece), KEEP);
    if (next()) kept_anew(next() + 0x158, CLASS, nullptr, KEEP);
    if (before(piece)) kept_anew(before(piece) + 0x174, CLASS, nullptr, KEEP);
    if (!closed && before(piece) && next()) {
        uint32_t first[7];
        tell(0x4ea450, (uint32_t *)first, next());
        tell(KEEP, self + 0x88, (uint32_t *)first);
        tell(0x40f730, (uint32_t *)first);
        void *const track = tell<void *>(0x59dc60, ride(), self);
        for (uint8_t *one = before(piece); one; one = before(one)) tell(0x5d89c0, track, one, (uint32_t)!before(one), 0u);
    }
    kept_anew<true>(piece + 0x174, CLASS, nullptr, KEEP);
    kept_anew<true>(piece + 0x158, CLASS, nullptr, KEEP);
    tell(0x5c45e0, piece, 0u);
    if (!self[0x104] && ride_may_end && !tell(0x5d4f10, self)) tell(0x59a050, ride(), self);
}

// ---- who someone is ------------------------------------------------------------------------------------------------------------
void __fastcall someone_named(Block *text, int32_t which, uint32_t what) {
    g_repeats_e++;
    static const char *const KINDS[] = {"Child ",         "Teenage ",     "Adult ", "VIP ",          "Handyman",  "Mechanic",
                                        "Security Guard", "Entertainer ", "Vendor", "Animal Keeper", "Paramedic", "ParkInspector"};
    said_anew(*text, what < 12 ? KINDS[what] : "<unknown type>");
    GrowingWide &all = *(GrowingWide *)text;
    const auto named_in = [&](uint32_t list_at, uint32_t find) {   // by the name the list has for them, or by number
        void *const list = *(void **)(uintptr_t)list_at;
        const void *const entry = which < field<int32_t>(list, 0) ? tell<const void *>(find, list, which) : nullptr;
        if (entry) {
            const char *const name = field<const char *>((void *)entry, 0x14);
            all.add(Text(name ? wide_text(name) : no_wide_text()));
        } else {
            Text number;
            all.add(*(const Text *)((Block * (__fastcall *)(Block *, int32_t))0xcd23d0)(&number.block, which));
        }
    };
    if (what < 3) {
        const char *const kind = which == 0 ? "Male" : which == 1 ? "Female" : "<unknown Guest>";
        uint32_t count = 0;
        while (kind[count]) count++;
        const uint32_t room = all.length() + count + 1;
        tell(0xbcffe0, text, room);
        uint16_t *const to = (*text)->wide + (*text)->length;
        for (uint32_t i = 0; i <= count; i++) to[i] = (uint8_t)kind[i];
        (*text)->length += count;
    } else if (what == 3) named_in(0x130abd8, 0x7fa730);
    else if (what == 7) named_in(0x1306530, 0x7578c0);
}

// ---- a menu's pages ------------------------------------------------------------------------------------------------------------
void *&global(uint32_t at) { return *(void **)(uintptr_t)at; }
void *made_once(uint32_t at, uint32_t size, uint32_t maker) {   // (its maker puts it there)
    if (!global(at))
        if (void *const room = memory(size)) tell(maker, room, 0u);
    return global(at);
}
void *there_or(uint32_t at, uint32_t made_by_function) { return global(at) ? global(at) : singleton(made_by_function); }
Block *__fastcall park_folder(uint32_t function, Block *to) { return ((Block * (__fastcall *)(Block *))function)(to); }
bool __thiscall menu_chosen(uint8_t *self, uint32_t button, void *who) {
    g_repeats_e++;
    enum : uint32_t { NEW_SCENARIO = 0x3afb4c73, NEW_SANDBOX, BACK, FORWARD, COASTER_DESIGNER = 0x3afb4c78, OTHER_DESIGNER };
    for (int32_t i = 0; i < field<int32_t>(self, 0x22c); i++)
        if (tell<uint8_t>(0xa590d0, field<void **>(self, 0x228)[i], button, who)) return true;
    const auto game = [] { return singleton(0x440fd0); };
    const auto set = [&](uint32_t what, uint32_t to) { tell(0x440bf0, game(), what, to); };
    const auto started = [&](Text &path, const char *park, uint32_t how) {   // a park of the game's own started from
        {
            const char *const folder = singleton<const char *>(0xc03a80);
            const Text base(folder ? wide_text(folder) : no_wide_text());
            joined(base.block, &path.block, park);
        }
        field(game(), 0x7c) = how;
        tell(0x440e70, game());
        uint32_t start = 0xf285a0;   // (a way of starting, by its class)
        tell(0x7faf90, &start, &path.block);
    };
    const auto saved_as = [self](const char *name) {
        const Block its_name = wide_text(name);
        tell(0x57ac20, field<void *>(self, 0x188), its_name);
    };
    const auto maps = [] { return there_or(0x134297c, 0xa5de40); };
    const auto closed = [] { tell(0x7b50d0, made_once(0x1306cd0, 0xe4, 0x7b6180)); };
    const char *const BLANK = "Campaigns\\Base\\BlankLandscape.dat", *const DESIGNER = "Campaigns\\Base\\CoasterDesigner.dat";
    if (button == NEW_SCENARIO) {
        Text path;
        started(path, BLANK, 2);
        saved_as("New Scenario.dat");
        set(0x11, 1);
        tell(0x4371d0, global(0x1103c58), 7u, 0x17u);
        tell(0x707530, there_or(0x1306194, 0x708520));
        tell(0x985050, singleton(0x4366e0));
        closed();
        tell(0xa5c1a0, maps());
        tell(0xa5a640, maps());
        Text folder;
        {
            Text last, first, start, both;
            const Block *const its_last = park_folder(0x458150, &last.block), *const its_first = park_folder(0x458130, &first.block);
            joined(*joined(*joined(*its_first, &start.block, "\\"), &both.block, *its_last), &folder.block, "\\");
        }
        for (const uint32_t at : (const uint32_t[]){0x188, 0x184}) {   // the lists of files to save as and to open: in the folder, and of these kinds
            uint8_t *const list = field<uint8_t *>(self, at);
            made_same(field<Block>(list, 0x188), folder.block);
            if (uint32_t *const kinds = field<uint32_t *>(list, 0x18c)) {
                ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(kinds, 4, kinds[-1], 0x4012e0);
                ((void(__cdecl *)(void *))0xbce010)(kinds - 1);
                field(list, 0x18c) = 0;
            }
            field(list, 0x190) = 0, field(list, 0x2d0) = 0;
            for (const char *const kind : (const char *const[]){"Start New Scenarios", "Scenarios", "Parks"}) {
                const Text its_name(wide_text(kind));
                uint8_t *const now = field<uint8_t *>(self, at);
                tell(0x460f20, now + 0x18c, field(now, 0x190) + 1);
                made_same(field<Block *>(now, 0x18c)[field(now, 0x190) - 1], its_name.block);
            }
        }
        return true;
    }
    if (button == NEW_SANDBOX || button == COASTER_DESIGNER || button == OTHER_DESIGNER) {
        const auto by_first = [=] { return who == field<void *>(self, 0x2b8); };
        const uint32_t sound = by_first() ? 0x2fc : 0x298;
        if (field(self, sound)) {
            tell(0x9bead0, field<void *>(self, sound), self + sound + 8);
            tell(0x9bead0, field<void *>(self, sound + 4), self + sound + 8);
        }
        const bool sandbox = button == NEW_SANDBOX;
        Text path;
        started(path, sandbox ? BLANK : DESIGNER, 1);
        if (sandbox) saved_as("New Sandbox.dat");
        set(0x11, 1);
        if (sandbox) set(6, 1), set(0x16, 0), set(0x13, 1);
        else tell(0x4371d0, global(0x1103c58), button == COASTER_DESIGNER ? 9u : 10u, 0x16u);
        tell(0xa5c1a0, maps());
        if (sandbox) tell(0xa5a640, maps());
        else ask(field<void *>(made_once(0x12f8084, 0x54, 0x659770), 0x24), 0xe4);
        if (!by_first()) {
            closed();
            field(there_or(0x1341930, 0x9ead70), 0x58) = 5;
        }
        return true;
    }
    if (button == BACK) return tell(0xa4ad40, self), true;
    if (button == FORWARD) {
        void *const page = global(0x13428fc);
        field(page, 0xd8) = 0;
        if (void *const next = field<void *>(page, 0xd4)) {
            field(next, 0xd8) = 1;
            global(0x13428fc) = next;
            tell(0xa479d0, self);
            ((void(__fastcall *)(uint32_t))0x642c50)(1);
            singleton<void>(0xa459e0);
            ask(field<uint8_t *>(self, 0x18c) + 4, 8, 0u);
        } else field(page, 0xd8) = 1;
        return true;
    }
    return false;
}

// ---- the user's own music ------------------------------------------------------------------------------------------------------
struct Search {   // the files and folders of a folder, one at a time
    uint32_t head;
    void *each;
    uint32_t rest[2];
    Search(const Block &folder, const char *pattern) {
        const Text which(made_by(0xbcfb10, pattern));
        Text where(narrowed(folder));
        tell(0xbe5570, &head, &where.block, &which.block);
    }
    ~Search() { tell(0xbe47b0, &head); }
    bool any() const { return ask<uint8_t>(each, 4); }
    bool folder() const { return ask<uint8_t>(each, 0x10); }
    void next() const { ask(each, 8); }
    Block *name(Block *to) { return tell<Block *>(0x4042d0, &head, to); }
};
const char *zero_ended(Block &text) {   // its characters, with a zero after them
    const uint32_t end = text->length;
    char *chars = (char *)text->bytes;
    if (text->room <= end || chars[end]) {
        tell(0xbd02b0, &text, end);
        chars = (char *)text->bytes;
        chars[text->length] = 0;
    }
    return chars;
}
void __thiscall music_found(uint8_t *self, Block given) {
    g_repeats_e++;
    const Text folder(given);
    const auto at_top = [&folder] { return same_text(folder.block, ""); };
    // the folder for music, in the user's own
    const auto own_folder = [](auto then) {
        Text name, documents, start, whole;
        const Block *const its_name = park_folder(0x458150, &name.block), *const its_documents = park_folder(0x458170, &documents.block);
        then(*joined(*joined(*its_documents, &start.block, "\\"), &whole.block, *its_name));
    };
    Text here(no_wide_text());
    if (at_top()) own_folder([&](const Block &its) { made_same(here.block, its); });
    else made_same(here.block, folder.block);
    {
        Search files(here.block, "*");
        for (; files.any(); files.next()) {
            if (files.folder()) {
                Text up, same;
                const auto called = [](Block *name, const char *what) {
                    const Text other(made_by(0xbcfb10, what));
                    return tell<int32_t>(0xbcf040, name, &other.block) == 0;
                };
                const bool goes_on = !called(files.name(&up.block), "..") && !called(files.name(&same.block), ".");
                if (same.block) let_go(same.handed_over());
                let_go(up.handed_over());
                if (!goes_on) continue;
                Text name, start;
                Block *const its = files.name(&name.block);
                Block *const begun = joined(here.block, &start.block, "\\");
                Block inner;
                tell(0xbd12c0, begun, &inner, its);
                tell(0x53eea0, self, inner);
                continue;
            }
            const auto is_sound = [&files] {
                for (const char *const kind : (const char *const[]){"*.wav", "*.snd", "*.au", "*.aif", "*.aifc", "*.wma", "*.mp3"}) {
                    Text name;
                    if (((uint8_t(__fastcall *)(const char *, const char *))0xc21100)(kind, zero_ended(*files.name(&name.block)))) return true;
                }
                return false;
            };
            if (!is_sound()) continue;
            Text inside(wide_text(""));
            if (!at_top()) {   // where it is in the folder for music
                Text with(wide_text(""));
                own_folder([&](const Block &its) {
                    Text left;
                    made_same(inside.block, *((Block * (__fastcall *)(Block *, const Block *, const Block *, const Block *))0xcd25c0)(&left.block, &here.block, &its, &with.block));
                });
            }
            Text whole;
            {
                Text name, start;
                Block *const its = files.name(&name.block);
                tell(0xbd12c0, joined(inside.block, &start.block, "\\"), &whole.block, its);
            }
            const int32_t last = tell<int32_t>(0xbcef20, &whole.block, (uint32_t)'\\', -1);
            said_anew(inside.block, "");
            Text name(whole.shared());
            if (last != -1) {
                {
                    Text part;
                    made_same(inside.block, *cut(whole.block, &part.block, 0, last));
                }
                Text part;
                made_same(name.block, *cut(whole.block, &part.block, last + 1, whole.block->length));
            }
            const Text title(wide_text(""));
            tell(0x53eb40, self, &name.block, &title.block, &inside.block, 0u);
        }
        if (at_top() && field(self, 0x10) != field(self, 0x1c))
            for (void **one = field<void **>(self, 0xc) + field(self, 0x24); one < field<void **>(self, 0xc) + field(self, 0x28); one++)
                if (*one) ask(*one, 0);
    }
}

// ---- what a piece of track may have on it --------------------------------------------------------------------------------------
struct Pair { uint32_t a, b; };
bool __thiscall options_offered(void *self, uint32_t which, uint32_t of, const Pair *from, const Pair *to) {
    g_repeats_e++;
    bool has[129] = {};
    const auto offered = [&](Text &option, uint32_t what, uint32_t how, int32_t place) {   // (its picture found by the option's name)
        Text picture;
        const Block *const its = tell<const Block *>(0x6a39d0, &picture.block, &option.block, self, *(const uint32_t *)0x12f4ff0);
        return tell<uint8_t>(0x4f1c50, self, what, how, place, which, of, *from, *to, 0u, its) != 0;
    };
    const auto known = [&](const char *name, uint32_t what, int32_t place) {
        Text option(wide_text(name));
        if (offered(option, what, 0, place)) has[what] = true;
        return has[what];
    };
    known("StationMiddle", 3, 0);
    if (!known("PhotoSection", 4, 1)) known("VerticalMiddle", 0x2f, 1);
    known("StraightBrakes", 1, 2), known("StraightBlockBrakes", 2, 3);
    bool special = false;
    for (uint32_t what = 5; what <= 128; what++) {
        if (has[what]) continue;
        for (uint32_t how = 0; how < 3; how++) {
            const auto number = [](Text &to, uint32_t n) { return ((const Block *(__fastcall *)(Block *, uint32_t))0xcd23d0)(&to.block, n); };
            Text second, first, start, middle, option;
            const Block *const its_second = number(second, how), *const its_first = number(first, what);
            const Block *const begun = ((const Block *(__fastcall *)(Block *, const char *, const Block *))0x403ce0)(&start.block, "SpecialOptButton", its_first);
            Block *const name = joined(*joined(*begun, &middle.block, ":"), &option.block, *its_second);
            {
                Text picture;
                const Block *const its = tell<const Block *>(0x6a39d0, &picture.block, name, self, *(const uint32_t *)0x12f4ff0);
                if (tell<uint8_t>(0x4f1c50, self, what, how, -1, which, of, *from, *to, 0u, its)) special = true;
            }
        }
    }
    return special;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x87fd50[] = {0x6a, 0xff, 0x68, 0xd8, 0x3c, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsE::PiecePathMended", 0x87fd50, first_0x87fd50, (&piece_path_mended), &g_repeats_e);
static const uint8_t first_0x5e5a90[] = {0x6a, 0xff, 0x68, 0x58, 0x61, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsE::PieceOut", 0x5e5a90, first_0x5e5a90, (&piece_out), &g_repeats_e);
static const uint8_t first_0x7c7de0[] = {0x6a, 0xff, 0x68, 0xd9, 0x7b, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsE::SomeoneNamed", 0x7c7de0, first_0x7c7de0, (&someone_named), &g_repeats_e);
static const uint8_t first_0xa50640[] = {0x6a, 0xff, 0x68, 0x8e, 0x0f, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsE::MenuChosen", 0xa50640, first_0xa50640, (&menu_chosen), &g_repeats_e);
static const uint8_t first_0x53eea0[] = {0x6a, 0xff, 0x68, 0x9b, 0xc2, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsE::MusicFound", 0x53eea0, first_0x53eea0, (&music_found), &g_repeats_e);
static const uint8_t first_0x4f1e60[] = {0x6a, 0xff, 0x68, 0x36, 0x74, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsE::OptionsOffered", 0x4f1e60, first_0x4f1e60, (&options_offered), &g_repeats_e);
