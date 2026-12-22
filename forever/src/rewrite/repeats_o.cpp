// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a stroke of a game of golf
// begun, a scenario shown, folders of track looked through, the pieces a track can go on with, a save's name given, a language chosen,
// what is known told around, the sky made, and others.
#include "growing_text.h"
#include "known_things.h"
#include "repeats.h"

namespace {

volatile long g_repeats_o;

// ---- a stroke begun ------------------------------------------------------------------------------------------------------------
struct Path {   // the way an animation goes: places along it
    struct Place { uint32_t x, y, z; };   // (floats, only handed on here)
    uint32_t count;
    const struct Point { Place place; uint32_t rest[6]; } *points;
    const Place &first() const { return points[0].place; }
    const Place &last() const { return points[count - 1].place; }
};
struct Animation {   // one of a file's, by name
    uint32_t reference[2];
    const Path *path;
    uint32_t rest[4];
    Animation(const Block &name, const uint32_t *file) {
        const Bytes whole(name);
        tell(0x4e6490, (void *)this, &whole.block, file, 1u);
    }
    Animation(const Animation &) = delete;
    ~Animation() { tell(0xbd1880, (void *)this); }
    bool there() const { return tell<uint8_t>(0xbd1420, (void *)this, 0u); }
};
struct OpenFile {
    uint32_t room[13];
    explicit OpenFile(const Block &path) {
        const Bytes where(path);
        tell(0x496610, singleton(0x496040), (uint32_t *)room, &where.block);
    }
    ~OpenFile() { tell(0xbd99e0, (uint32_t *)room); }
};
// which way a golfer walks onto the hole or off it, or up to the ball for a stroke, and which way the ball goes: each path, and
// whether it is gone along backwards (from the end that is nearer)
uint8_t __thiscall stroke_begun(uint8_t *self, int32_t stroke, uint32_t which) {
    g_repeats_o++;
    enum : uint32_t { OFF_FIRST = 0x124, WALK = 0x128, WALK_BACK = 0x130, BALL = 0x134, BALL_BACK = 0x13c };
    field(self, WALK) = 0, self[WALK_BACK] = 0, field(self, 0x12c) = 0;
    field(self, BALL) = 0, self[BALL_BACK] = 0, field(self, 0x138) = 0;
    const auto golfer = [self] { return ask<void *>(self, 0x68); };
    const auto hole = [self] { return kept_part<0x12f5608>(self + 0x104); };
    if (!golfer() || !hole()) return 0;
    const auto farther = [self](Path::Place a, Path::Place b) { return tell<uint8_t>(0x4e84c0, self, &a, &b); };
    const auto backwards = [&](const Path *path) { return farther(path->last(), path->first()); };
    Text its_path;
    ask(golfer(), 0x40, &its_path.block);
    const OpenFile file(its_path.block);
    Text name;
    tell(0x4e63e0, hole(), &name.block);
    const int32_t end = tell<int32_t>(0xbcef20, &name.block, (uint32_t)':', -1);
    if (end != -1) {
        Text start;
        text_shared(name.block, *part_of_text(name.block, &start.block, 0, end));
    }
    if (!stroke) {
        const auto found = [&](const char *what) {
            Text whole;
            return Animation(*joined(name.block, &whole.block, what), file.room);
        };
        const Animation on(found("WalkOn")), off(found("WalkOff"));
        if (!on.there() || !off.there() || !on.path || !off.path) return 0;
        const uint8_t on_back = backwards(on.path), off_back = backwards(off.path);
        const bool by_on = farther(on_back ? on.path->last() : on.path->first(), off_back ? off.path->last() : off.path->first());
        field<const Path *>(self, WALK) = by_on ? on.path : off.path;
        self[WALK_BACK] = by_on ? on_back : off_back;
        self[OFF_FIRST] = !by_on;
        return 1;
    }
    if (stroke < 0) {   // (the other one than before)
        Text what(wide_text("WalkOff"));
        if (self[OFF_FIRST]) {
            let_go(what.block);
            what.block = wide_text("WalkOn");
        }
        const auto found = [&] {
            Text whole;
            return Animation(*joined(name.block, &whole.block, what.block), file.room);
        };
        const Animation walk(found());
        if (!walk.there()) return 0;
        field<const Path *>(self, WALK) = walk.path;
        if (!walk.path) return 0;
        self[WALK_BACK] = backwards(walk.path);
        return 1;
    }
    char number[40];
    print(number, "%02dStroke%02d", stroke, which);
    const auto found = [&](const char *what) {
        Text start, whole;
        return Animation(*joined(*joined(name.block, &start.block, what), &whole.block, number), file.room);
    };
    const Animation walk(found("Walk")), ball(found("Ball"));
    if (!walk.there() || !ball.there()) return 0;
    field<const Path *>(self, WALK) = walk.path, field<const Path *>(self, BALL) = ball.path;
    if (!walk.path || !ball.path) return 0;
    self[WALK_BACK] = backwards(walk.path);
    self[BALL_BACK] = backwards(ball.path);
    return 1;
}

// ---- a career's scenario shown -------------------------------------------------------------------------------------------------
void ended_by(void *thing) { if (thing) ask(thing, 4, 1u); }
void __fastcall scenario_shown(uint8_t *self) {
    g_repeats_o++;
    enum : uint32_t { WHICH = 0x248, PICTURE = 0x114, IN_FRONT = 0x118, CAREER = 0x134292c, PARK = 0x1103c58, PLAY_MOVIE = 0x278 };
    void *const career = at<void *>(CAREER);
    const auto two_digits = [](Block *to, int32_t number) { return of<Block *>(0xa415f0, to, number); };
    {
        Text folder, path;
        joined(*tell<Block *>(0xa53a90, career, &folder.block, field(self, WHICH)), &path.block, "\\");
        tell(0x9bead0, field<void *>(self, 0x238), &path.block);
    }
    Text name;
    {
        Text number;
        const Block *const its_number = two_digits(&number.block, field(self, WHICH) + 1);
        const Text start(wide_text("Scenario"));
        joined(start.block, &name.block, *its_number);
    }
    const auto says = [&](uint32_t where, const char *what) {
        Text whole;
        const Bytes in_bytes(*joined(name.block, &whole.block, what));
        const GameTextRef found(in_bytes);
        const Text words(words_of(found));
        text_shared(field<Block>(field<void *>(self, where), 0x114), words.block);
    };
    says(0x268, "_Text"), says(0x264, "_Title");
    tell(0x6b0990, field<void *>(self, PLAY_MOVIE));
    Text movie;
    tell(0xa53580, (uint8_t *)career + 0x14, &movie.block, field(self, WHICH));
    if (movie.block->length) {
        Text path;
        {
            Text folder, start;
            joined(*joined(*tell<Block *>(0xa53a90, career, &folder.block, field(self, WHICH)), &start.block, "\\"), &path.block, movie.block);
        }
        if (is_file(path.block)) {
            const uint32_t how = ((uint32_t(__fastcall *)(const Block *, uint32_t, uint32_t, uint32_t))0x802330)(&path.block, 0, 0, 0);
            if (how <= 1) tell(0x6afc20, field<void *>(self, PLAY_MOVIE));
        }
    }
    ended_by(field<void *>(self, PICTURE)), ended_by(field<void *>(self, IN_FRONT));
    const auto pictured = [&](uint32_t where, const char *start, auto number_of) {
        void *const room = memory(0x1c);
        if (!room) {
            field(self, where) = 0;
            return;
        }
        Text number, whole;
        const Bytes in_bytes(*joined(start, &whole.block, *number_of(&number.block, field(self, WHICH) + 1)));
        field(self, where) = tell(0x41cab0, room, &in_bytes.block, at(0x1342900) + 0x364, 1u);
    };
    if (field<int32_t>(at<void *>(CAREER), 0x28) == -1) {
        pictured(PICTURE, "CareerMap_LargeImage", numbered);
        pictured(IN_FRONT, "CareerMap_LargeImageForeground", numbered);
    } else {
        pictured(PICTURE, "CareerMap_LargeImage_", two_digits);
        pictured(IN_FRONT, "CareerMap_LargeImageFG_", two_digits);
    }
    const auto is_there = [self](uint32_t where) { return tell<uint8_t>(0xbd1420, field<void *>(self, where), 0u) != 0; };
    if (!is_there(PICTURE) || !is_there(IN_FRONT)) {   // (one that is always there)
        ended_by(field<void *>(self, PICTURE));
        void *const room = memory(0x1c);
        field(self, PICTURE) = room ? tell(0x41cb90, room, "FrontScreen_People", 0x1303cfcu, 1u) : 0;
        ended_by(field<void *>(self, IN_FRONT));
        field(self, IN_FRONT) = 0;
    }
    field(self, 0x11c) = 0;
    ask(self, 0xe4);
    tell(0x436d40, at<void *>(PARK));
    Text folder(wide_text(""));
    const int32_t campaign = field<int32_t>(at<void *>(CAREER), 0x28);
    if (campaign > -1) {   // (one that was added: its own folder)
        Text number;
        const Block *const its_number = numbered(&number.block, campaign);
        const Text start(wide_text("AOP_FSName_"));
        Text whole;
        const Bytes in_bytes(*joined(start.block, &whole.block, *its_number));
        const Text end(wide_text("\\"));
        const GameTextRef found(in_bytes);
        Text its_folder;
        text_shared(folder.block, *((Block * (__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&its_folder.block, found.chars, &end.block));
    }
    {
        Text number, slides, start, whole;
        const Block *const its_number = numbered(&number.block, field(self, WHICH) + 1);
        joined(*joined(*joined("\\Slideshow\\", &slides.block, folder.block), &start.block, "Scenario"), &whole.block, *its_number);
        Block given;
        joined(singleton<const char *>(0xc03a80), &given, whole.block);
        tell(0x43ef40, at<void *>(PARK), given);
    }
    tell(0x438040, at<void *>(PARK), field(self, WHICH) + 1);
}

// ---- folders of track looked through -------------------------------------------------------------------------------------------
bool same_as(const Block &name, const char *other) {   // (both in bytes)
    const Text its(made_by(0xbcfb10, other));
    return !tell(0xbcf040, (void *)&name, &its.block);
}
void __thiscall tracks_looked_for(uint8_t *self, Block *folder, uint8_t styles) {
    g_repeats_o++;
    const auto is = [](const Block &a, const Block &b) {
        const uint8_t compared_by = 0;
        return !tell(0xcd5640, (void *)&compared_by, &a, &b);
    };
    // (its path from the game's own folder on)
    const auto kept_from = [self](const Block &path, uint32_t start, const Block &own) {
        Block &kept = field<Block>(self, 0x18);
        {
            Text rest;
            text_shared(kept, *part_of_text(path, &rest.block, start + own->length, -1));
        }
        {
            const Bytes name(kept);
            of(0xbdae70, self, &name.block);
        }
        let_go(kept);
        kept = wide_text("");
    };
    const auto own_folder = [] {
        const char *const its = singleton<const char *>(0xc03a80);
        return its ? wide_text(its) : no_wide_text();
    };
    Files files(*folder, "*.*");
    if (!styles && of<uint8_t>(0xc21100, "*\\Tracks\\*\\track*", letters_of(*folder))) return;
    for (; files.more(); files.next()) {
        if (files.is_folder()) {
            const bool wanted = [&] {
                const FileName one(files);
                if (same_as(one.block, ".")) return false;
                const FileName again(files);
                return !same_as(again.block, "..");
            }();
            if (!wanted) continue;
            const FileName its_name(files);
            Text start, whole;
            tracks_looked_for(self, joined_bytes(*joined(*folder, &start.block, "\\"), &whole.block, its_name.block), styles);
            continue;
        }
        Text its_name;
        {
            const FileName in_bytes(files);
            tell(0xbcfef0, &its_name.block, &in_bytes.block);
        }
        if (styles) {
            Text wanted;
            {
                const Text style(wide_text("Style"));
                joined(style.block, &wanted.block, ".common.ovl");
            }
            if (!is(its_name.block, wanted.block)) continue;
            Text path;
            {
                Text start;
                joined(*joined(*folder, &start.block, "\\"), &path.block, "Style");
            }
            const Text own(own_folder());
            kept_from(path.block, tell(0xbcee60, &path.block, &own.block, 0u), own.block);
            continue;
        }
        const Text ending(wide_text(".unique.ovl"));
        const uint32_t length = its_name.block->length, its_end = ending.block->length;
        if (length < its_end + 1) continue;
        Text end;
        part_of_text(its_name.block, &end.block, length - its_end, its_end);
        if (!is(end.block, ending.block)) continue;
        Text stem, path;
        part_of_text(its_name.block, &stem.block, 0, its_name.block->length - ending.block->length);
        {
            Text start;
            joined(*joined(*folder, &start.block, "\\"), &path.block, stem.block);
        }
        Text own(own_folder());
        kept_from(path.block, tell(0xbd0960, &path.block, letters_of(own.block), 0u), own.block);
    }
}

// ---- the pieces a track can go on with -----------------------------------------------------------------------------------------
struct PieceRef {
    uint32_t table, unknown;
    void **piece;
    uint32_t rest[4];
    explicit PieceRef(void *from) {
        tell(0xbd1800, this, from);
        table = 0xf3d9f4;
    }
    ~PieceRef() { tell(0xbd1880, this); }
};
// every kind of piece that may come next is offered to `sink`, until it says it has enough; or, when there is a piece to go on from, tried
// there, until one does not fit. `more` is told whether all of them were offered
uint8_t __thiscall pieces_offered(uint8_t *self, void *sink, uint32_t at_end, uint8_t *more, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint8_t also_plain,
                                  void *wanted, uint32_t f, uint32_t also_slope, uint32_t g) {
    g_repeats_o++;
    const auto kinds = [self] { return kept_part<0x12f54e0>(self + 0x54); };
    uint8_t *const traits = field<uint8_t *>(of<void *>(0x59ac60, kinds()), 0x6f4);
    if (of<uint8_t>(0x5d9720, self)) return 0;
    uint8_t *const next_to = of<uint8_t *>(at_end & 0xff ? 0x5d4f70 : 0x5d4f10, self);
    int32_t first, last;
    tell(0x59d8c0, of<void *>(0x5d48d0, self), &first, &last);
    Text only(wide_text("")), only_start(wide_text(""));
    if (at(0x1103b9c)) {   // (for those who made the game: a piece named in the track's own name)
        const Text name(*of<Block *>(0x4c0850, of<void *>(0x59ac60, kinds())));
        name.block->holders++;
        const auto named = [&](const char *with, uint32_t length, Text &to) {
            const bool is_so = [&] {
                Text start;
                const Block *const its = part_of_text(name.block, &start.block, 0, length);
                const Text what(wide_text(with));
                return !tell(0xbce970, (void *)its, &what.block);
            }();
            if (!is_so) return;
            {
                Text rest;
                text_shared(to.block, *part_of_text(name.block, &rest.block, length, -1));
            }
            also_plain = 1;
        };
        named("ONLYTRACKSECTION ", 17, only);
        named("ONLYSTARTWITHTRACKSECTION ", 26, only_start);
    }
    const auto is_another = [](Text &name, void *const *piece) {   // (than the one named, if one is)
        if (!name.block->length) return false;
        void *const its = *piece;
        const uint8_t compared_by = 0;
        return tell(0xcd4880, (void *)&compared_by, letters_of(name.block), its) != 0;
    };
    if (next_to) {
        const auto fits = [&](void *piece, int32_t side) {
            uint8_t *const track = next_to + 0x40;
            const uint32_t place[] = {field(next_to, 0x64), field(next_to, 0x68), field(next_to, 0x6c), next_to[0x190]};
            const uint32_t turned = of(0x59a290, (void *)side), along = ask(track, 0x24), shape = ask(track, 0x94);
            return tell<uint8_t>(0x5e77c0, self, shape, along, place[0], place[1], place[2], place[3], at_end, piece, turned, sink, a, b, c, d, e, f, g) != 0;
        };
        for (int32_t i = first; i <= last; i++) {
            PieceRef piece(tell<void *>(0x59a550, kinds(), i));
            if (wanted && piece.piece != wanted) continue;
            if (is_another(only, piece.piece)) continue;
            if (!fits(&piece, 0) || !fits(&piece, 1) || !fits(&piece, 2) || !fits(&piece, 3)) break;
        }
        *more = 0;
        return 1;
    }
    const auto usual = [&]() -> void * {   // (the one a track goes on with by itself: another where it can be of two kinds)
        const bool of_two = kinds()[0xb4] && of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, traits))[1] >= 2;
        return field<void *>(traits, at_end & 0xff ? (of_two ? 0x140 : 0xe0) : (of_two ? 0x138 : 0xd8));
    };
    const auto offered = [&](int32_t i, uint32_t sloping) {   // whether that is enough
        void *made = nullptr;
        if (void *const room = memory(0xe0)) {
            void *const from = kinds();
            const uint32_t turned = of(0x59a290, nullptr), kind = tell(0x59a550, from, i);
            made = tell<void *>(0x5d08a0, room, 1u, kind, turned, 0u, 0u, 0u, sloping, 0u, 0u, 0u, 0u);
        }
        return ask(sink, 0, of(0x5d48d0, self), made) == 1;
    };
    for (int32_t i = first; i <= last; i++) {
        void **const piece = tell<void **>(0x59b230, kinds(), i);
        if (is_another(only, piece) || is_another(only_start, piece)) continue;
        if (wanted ? piece != wanted : piece == usual()) continue;
        const uint32_t how = field(piece, 0x18);
        if ((how & 1 || at(0x10edce0) || also_plain) && offered(i, 0)) return 1;
        if ((field(piece, 0x18) & 0x2000 || also_slope & 0xff) && offered(i, 1)) return 1;
    }
    *more = 1;
    return 1;
}

// ---- a campaign let go, with its files -----------------------------------------------------------------------------------------
void __fastcall campaign_deleted(uint8_t *self) {
    g_repeats_o++;
    const auto home = [self](Block *to) { return of<Block *>(0xa52740, to, field(self, 0x28)); };
    const Block &own = field<Block>(self, 0x2c);
    Text folder;
    {
        Text start, whole;
        joined(*joined(*home(&start.block), &whole.block, own), &folder.block, "\\");
    }
    Files files(folder.block, "*.*");
    for (; files.more(); files.next()) {
        if (!files.is_folder()) continue;
        Text inner;
        {
            const FileName name(files);
            Text whole;
            joined(*joined_bytes(folder.block, &whole.block, name.block), &inner.block, "\\");
        }
        Files its(inner.block, "*.dat");
        for (; its.more(); its.next()) {
            if (its.is_folder()) continue;
            const FileName name(its);
            Text path;
            of(0xbe5140, letters_of(*joined_bytes(inner.block, &path.block, name.block)));
        }
        Text unused;
        const FileName name(files);
        joined_bytes(folder.block, &unused.block, name.block);
    }
    Text path;
    {
        Text start;
        joined(*home(&start.block), &path.block, own);
    }
    {
        Text its_file;
        Block const given = own;
        given->holders++;
        const Bytes name(*((Block * (__fastcall *)(Block *, uint32_t, Block))0xa52b40)(&its_file.block, field(self, 0x28), given));
        of(0xbe4650, &name.block);
    }
    ask(self, 0, 1u);
}

// ---- a thing found by its name, or made ----------------------------------------------------------------------------------------
struct NamedThings {
    uint8_t *things;   // (each kept, 0x1c bytes)
    int32_t count;
    Block *names;
};
uint8_t *__thiscall thing_named(NamedThings *all, const Block *name) {
    g_repeats_o++;
    enum : uint32_t { KIND = 0x13ce570, SIZE = 0x1c };
    const auto kept = [all](int32_t i) { return kept_part<KIND>(all->things + i * SIZE + 4); };
    const auto keep = [all](int32_t i, void *thing) { kept_anew<true>(all->things + i * SIZE, 0xf956f4, thing, 0xae1620); };
    const auto is = [name](const Block &other) { return !tell(0xbce970, (void *)&other, name); };
    const auto nameless = [name] {
        const Text none(wide_text(""));
        return !tell(0xbce970, (void *)name, &none.block);
    };
    void *read = nullptr;   // (from its file)
    int32_t which = all->count;
    if (!nameless()) {
        uint32_t reference[7];
        read = part_of(of<uint8_t *>(0x803d30, reference, name) + 4, KIND);
        of(0x40f730, reference);
    }
    const int32_t count = which;
    bool found = false;
    for (int32_t i = 0; i < count; i++) {
        if (!nameless() && is(all->names[i])) {
            if (kept(i)) {
                if (read) ask(read, 0, 1u);
                return kept(i);
            }
            which = i, found = true;
            break;
        }
        if (read && kept(i) && tell<uint8_t>(0xae0980, kept(i), read)) {   // (the same but for its name)
            ask(read, 0, 1u);
            if (!nameless()) text_shared(all->names[i], *name);
            return kept(i);
        }
    }
    if (!found) {
        tell(0xae4fe0, all, count + 1);
        tell(0x460f20, &all->names, count + 1);
        keep(which, nullptr);
    }
    if (!nameless()) {
        keep(which, read);
        text_shared(all->names[which], *name);
    }
    if (!kept(which)) {
        void *const room = memory(0x80);
        keep(which, room ? tell<void *>(0xae0480, room, 0u, 0u, 0u) : nullptr);
    }
    return kept(which);
}

// ---- something known told around, and said ---------------------------------------------------------------------------------------
void __thiscall known_and_said(uint8_t *self, void *what, Reference about, Reference also) {
    g_repeats_o++;
    const FirstTold first = told_around(self, what, about, also);
    if (first.place >= 0 && self[0x29c]) {
        struct Said { uint32_t *entry; uint8_t *handle; void *self; } said = {(uint32_t *)(field<uint8_t *>(self, 0x278) + first.place * 0x34), about.handle, self};
        uint32_t reference[5];
        if (first.chosen) {
            in_place::reference_to(reference, first.chosen);
            said.handle = (uint8_t *)(uintptr_t)reference[1];
        }
        call_in_place_fast(0x7e1cf0, said.entry[0], said.entry[1], 0x1c, [](uint8_t *area, void *context) {
            const Said &s = *(const Said *)context;
            uint32_t *const words = (uint32_t *)area;
            words[6] = s.entry[2], words[5] = (uint32_t)(uintptr_t)s.self;
            reference_shared(words, s.handle);
        }, &said);
        if (first.chosen) of(0x40f730, reference);
    }
    told_no_more(about);
    told_no_more(also);
}

// ---- who of a group goes together ----------------------------------------------------------------------------------------------
void __fastcall group_paired(uint8_t *self) {
    g_repeats_o++;
    enum : uint32_t { HOLDS_LEFT = 1u << 27, HOLDS_RIGHT = 1u << 26 };
    enum How : uint32_t { WITH_CHILD_LEFT, WITH_CHILD_RIGHT, BOTH_WITH_CHILD, HANDS, ARMS };
    uint8_t *const kept = self + 0x144;
    if (void *const before = field<void *>(field<void *>(kept, 4), 0xc)) ask(before, 0, 1u);
    const auto is_walking = [](uint8_t *guest) { return state(guest) == 0x10 && step(guest) == 2; };
    const auto free_from = [](uint8_t *guest, uint32_t side) { return !(field(guest, 0x3ec) & side); };
    const auto together = [kept](uint8_t *one, uint8_t *between, uint8_t *other, How how) {
        void *const pair = ((void *(__fastcall *)(uint8_t *, uint8_t *, uint8_t *, uint32_t))0x776200)(one, between, other, how);
        forget(kept);
        refer(kept, tell<uint8_t *>(0x805700, pair));
    };
    const auto two = [&](How how) {
        if (field(self, 0x48) != 2) return;
        uint8_t *const one = tell<uint8_t *>(0x773710, self, 0u), *const other = tell<uint8_t *>(0x773710, self, 1u);
        if (!is_walking(one) || !is_walking(other)) return;
        if (free_from(one, HOLDS_LEFT) && free_from(other, HOLDS_RIGHT)) together(one, nullptr, other, how);
        else if (free_from(one, HOLDS_RIGHT) && free_from(other, HOLDS_LEFT)) together(other, nullptr, one, how);
    };
    switch (field(self, 0x44)) {
    case 2: return two(ARMS);
    case 3: return two(HANDS);
    case 6: case 10: break;
    default: return;
    }
    // a family: a grown-up on each side of a child, or one with a child
    uint8_t *left = nullptr, *right = nullptr, *child_left = nullptr, *child_right = nullptr, *child = nullptr;
    for (int32_t i = 0; i < field<int32_t>(self, 0x48); i++) {
        uint8_t *const guest = part_of(field<uint8_t *>(self, 0x60) + i * 0x14 + 4, 0x130654c);
        if (!is_walking(guest)) continue;
        if (guest[0x120] == 0) {
            if (!left && free_from(guest, HOLDS_LEFT)) left = guest;
            if ((!right || left == right) && free_from(guest, HOLDS_RIGHT)) right = guest;
        } else if (guest[0x120] == 2) {
            if (free_from(guest, HOLDS_LEFT)) child_left = guest;
            if (free_from(guest, HOLDS_RIGHT)) child_right = guest;
            if (child_left == child_right) child = child_left;
        }
    }
    if (child && right && left && left != right) together(left, child, right, BOTH_WITH_CHILD);
    else if (child_left && right) together(child_left, nullptr, right, WITH_CHILD_LEFT);
    else if (child_right && left) together(left, nullptr, child_right, WITH_CHILD_RIGHT);
}

// ---- the pictures of a billboard, of every size --------------------------------------------------------------------------------
struct Billboards { uint8_t unknown[0x14]; Block **all; int32_t count; };
uint8_t __thiscall billboards_added(Billboards *self, uint32_t is_static, int32_t number, uint8_t with_files) {
    g_repeats_o++;
    static const char *const SIZES[] = {"1x1", "1x2", "1x4", "1x8", "2x1", "4x1", "8x1"};
    struct Kinds {
        Block names[2] = {wide_text("RCT3Rotating"), wide_text("RCT3Static")};
        ~Kinds() { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(names, sizeof *names, 2, 0x4012e0); }
    } kinds;
    const Block &kind = kinds.names[is_static];
    const auto named = [&](const char *size, Block *to) {
        Text digits;
        const Block *const its_number = numbered(&digits.block, number);
        const Text its_size(wide_text(size));
        Text a, b, c;
        joined(*joined(*joined(*joined(kind, &a.block, "_"), &b.block, its_size.block), &c.block, "_"), to, *its_number);
    };
    Text a_name;
    named("2x1", &a_name.block);
    for (int32_t i = 0; i < self->count; i++) if (!tell(0xbce9d0, self->all[i], &a_name.block)) return 1;   // (there already)
    const int32_t before = self->count;
    tell(0x45ea10, &self->all, before + 7);
    for (uint32_t i = 0; i < 7; i++) {
        void *const room = memory(0x68);
        uint8_t *const board = room ? of<uint8_t *>(0x4613f0, room) : nullptr;
        Text name;
        named(SIZES[i], &name.block);
        self->all[before + i] = (Block *)board;
        text_shared(*(Block *)board, name.block);
        if (!with_files) continue;
        Text path;
        {
            Text own, documents, a, b, c, d;
            const Block *const its_own = of<Block *>(0x458150, &own.block);
            joined(*joined(*joined(*joined(*of<Block *>(0x458130, &documents.block), &a.block, "\\"), &b.block, *its_own), &c.block, "\\LiveContent\\"), &d.block, name.block);
            joined(d.block, &path.block, ".dat");
        }
        uint32_t about[7];
        if (((int(__stdcall *)(const char *, uint32_t *))0xcf3edb)(letters_of(path.block), about)) {
            field(board, 0x2c) = field(board, 0x28) = 0;
            continue;
        }
        field(board, 0x28) = about[0], field(board, 0x2c) = about[1];
        board[0x4d] = 1;
        tell(0x460e80, board + 0x40, 1u);
        text_shared(*field<Block *>(board, 0x40), path.block);
        board[0x35] = 1;
    }
    return 1;
}

// ---- the sky made --------------------------------------------------------------------------------------------------------------
struct Flare { float along, size; uint32_t kind, picture, colour; };   // of a lens: how far along the line through the middle, how large
const Flare FLARES[] = {{0, 0.3f, 1, 7, 0x7f999999},        {-0.3f, 0.3f, 1, 8, 0x7fdfe0fb}, {-0.7f, 0.3f, 1, 13, 0x4c2b4bac}, {-1.3f, 0.3f, 0, 15, 0x7f36251a}, {1.5f, 0.3f, 2, 0, 0x4c3b1b00},   {1.5f, 0.3f, 2, 1, 0x4c2c2b28},
                        {1.3f, 0.3f, 2, 2, 0x4c78725f},     {0.55f, 0.3f, 2, 3, 0x4c000d38}, {0.5f, 0.3f, 2, 4, 0x7f000d38},   {0.48f, 0.3f, 2, 5, 0x4c000d38},  {0.2f, 0.3f, 2, 6, 0x4c5e8500},   {-0.48f, 0.3f, 2, 9, 0x4cee8500},
                        {-0.5f, 0.3f, 2, 10, 0x4cee8500},   {-0.55f, 0.3f, 2, 11, 0x4cee8500}, {-0.71f, 0.3f, 2, 12, 0x4c2b4bac}, {-1.0f, 0.3f, 2, 14, 0x665c6e1a}};
struct SkyPart { uint32_t at; const char *name; };
uint8_t *__thiscall sky_made(uint8_t *self, uint8_t *maker, uint32_t b, uint32_t c) {
    g_repeats_o++;
    enum : uint32_t { OWN = 0x1341870, MODEL = 0x69ae70, PICTURE = 0x403f30, SCROLLS = 0x13d0e04, FLARE_PICTURES = 0x410, FLARES_AT = 0x430 };
    tell(0x800a80, self, maker ? maker : at<uint8_t *>(OWN), b, c);
    tell(0xcd2b30, self + 0x40, at(0x10ec9e4));
    of(0x441030, self + 0x48);
    field(self, 0x48) = 0xf85c80, field(self, 0) = 0xf85c90, field(self, 4) = 0xf85c8c, field(self, 0x40) = 0xf85c84;
    void *const file = self + 0x58;
    of(0xbdbd90, file);
    const auto found = [&](uint32_t kind, const SkyPart &part) { tell(kind, self + part.at, part.name, file, 1u); };
    static const SkyPart SPHERES[] = {{0x90, "SkySphere"}, {0xac, "StarSphere"}, {0xc8, "MilkyWay"}}, SKIES[] = {{0xe4, "SkyColour"}, {0x104, "Stars"}, {0x120, "Milkyway"}};
    static const SkyPart CLOUDS[] = {{0x15c, "Clouds"}, {0x178, "Clouds1"}, {0x198, "CloudsB"}};
    static const SkyPart GROUNDS[] = {{0x1e0, "BackgroundMountain1"}, {0x1fc, "BackgroundMountain2"}, {0x218, "BackgroundDesert1"}, {0x234, "BackgroundDesert2"}, {0x250, "BackgroundSnow1"},
                                      {0x26c, "BackgroundSnow2"},     {0x288, "BackgroundHill1"},     {0x2a4, "BackgroundHill2"},   {0x2c0, "BackgroundIsland1"}, {0x2dc, "BackgroundIsland2"},
                                      {0x2f8, "BackgroundSpooky1"},   {0x314, "BackgroundSpooky2"},   {0x330, "BackgroundSpace1"},  {0x34c, "BackgroundSpace2"},  {0x368, "BackgroundCity1"},
                                      {0x384, "BackgroundCity2"}};
    for (const auto &part : SPHERES) found(MODEL, part);
    for (const auto &part : SKIES) found(PICTURE, part);
    found(MODEL, {0x13c, "Clouds"});
    field(self, 0x158) = 0;
    for (const auto &part : CLOUDS) found(PICTURE, part);
    for (uint32_t i = 0x1b4; i < 0x1c4; i += 4) field(self, i) = 0;
    found(MODEL, {0x1c4, "Mountains"});
    for (const auto &part : GROUNDS) found(PICTURE, part);
    for (uint32_t i = 0; i < 16; i++) field<float>(self, 0x3a0 + i * 4) = i % 5 ? 0.0f : 1.0f;   // (nothing turned or moved)
    {
        const float from[2] = {0, 0}, to[2] = {1, 1};
        void *const room = memory(0x24);
        field(self, 0x3e0) = room ? tell(0x6a3b60, room, (const float *)from, (const float *)to, ~0u) : 0;
    }
    for (uint32_t i = 0x3e4; i < 0x408; i += 4) field(self, i) = 0;
    self[0x408] = 0;
    tell(0x9e48a0, self + 0x440, 0u);
    const bool own = !maker;
    if (own) maker = at<uint8_t *>(OWN);
    if (!maker[4]) {   // (what it is, told once)
        uint32_t kind[5];
        tell(0xbecc10, maker, tell(0xbeca40, (uint32_t *)kind, 0x1400128u, 0x40u));
        of(0xbec5e0, kind);
        void *handle[4] = {nullptr, nullptr, nullptr, maker};
        if (uint8_t *const saved = (uint8_t *)find_interface((uint8_t *)handle, (const int32_t *)0x130ac18)) {
            void *const one = memory(0x2c);
            if (one) {
                tell(0x8088c0, one, 0xf85cdcu, 0xf28db0u, 4u, 0x404u);
                field(one, 0) = 0xf28d2c;
            }
            tell(0x8087e0, saved + 0x1c, one);
        }
    }
    if (own) at<uint8_t *>(OWN)[4] = 1;
    const auto scroll = [](const char *name) {
        const Text its(made_by(0xbcfb10, name));
        return tell(0xbdf160, at<void *>(SCROLLS), &its.block);
    };
    field(self, 0x100) = scroll("SkyUVScroll");
    field(self, 0x194) = scroll("CloudsUVScroll");
    const auto several = [](uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); };
    at<uint8_t *>(0x1341864) = self;
    field<void *>(self, FLARES_AT) = several(sizeof FLARES);
    field<void *>(self, FLARE_PICTURES) = several(16 * 0x10);
    for (int32_t i = 0; i < 16; i++) {
        char number[32];
        print(number, i > 9 ? "_%d" : "_0%d", i);
        GrowingWide name(wide_text("LensFlares"));
        name.add_made(number);
        struct { uint32_t reference[2]; void *it; uint32_t rest[4]; } picture;
        {
            const Bytes in_bytes(name.block);
            uint32_t from[13];
            void *const pictures = tell<void *>(0x8fc950, singleton(0x477680), (uint32_t *)from);
            tell(0x9868d0, &picture, &in_bytes.block, pictures, 1u);
            tell(0xbd99e0, (uint32_t *)from);
        }
        tell(0xbe7450, field<uint8_t *>(self, FLARE_PICTURES) + i * 0x10, *field<uint32_t *>(picture.it, 4));
        field(self, 0x40c) = field(picture.it, 8);
        tell(0xbd1880, &picture);
    }
    field(self, 0x42c) = 0x3e981447;
    for (uint32_t i = 0; i < 16; i++) field<Flare *>(self, FLARES_AT)[i] = FLARES[i];
    static const struct { uint32_t at; float is; } NUMBERS[] = {{0x41c, 0.3f}, {0x414, -5.0f / 3}, {0x428, 0.15f}, {0x434, 0.2f}, {0x438, -5}, {0x43c, 1}};
    for (const auto &n : NUMBERS) field<float>(self, n.at) = n.is;
    field(self, 0x418) = 0x400aaaaa, field(self, 0x420) = 0x3faaaaab, field(self, 0x424) = 0xbe4cccce;
    return self;
}

// ---- the options' window told something ----------------------------------------------------------------------------------------
uint8_t __thiscall options_told(uint8_t *self, uint32_t what, uint8_t *which) {
    g_repeats_o++;
    enum : uint32_t { CHOSEN = 0x13, THE_WINDOW = 0x1311650, LANGUAGES = 0x124, NAMES = 0x2cc, HOW_MANY = 0x274, NOW = 0x278 };
    const auto is = [=](uint32_t place) { return which == field<uint8_t *>(self, place); };
    const auto option = [](uint32_t number, int32_t value) { ((void(__fastcall *)(uint32_t, int32_t))0x479630)(number, value); };
    if (what != CHOSEN) {
        if (is(0x128)) {
            const uint32_t before = at(0x1305be4);
            if (!before) singleton(0x436190);
            of(0x69b690, before == ~0u ? nullptr : at<void *>(0x1305be4));
            return 1;
        }
        if (is(0x130)) box_says(new_box(0x1662c66), "GameOptionsDialog_SettingWillTakeEffect");
        else if (is(0x140)) option(0x17, field(self, 0x144) ? 0 : -1);
        return 0;
    }
    if (is(0xf4)) {
        option(4, field(which, NOW));
        of(0x483d80, the_park() + 0x40);
        return 1;
    }
    if (is(0xfc)) {
        const uint32_t chosen = field(which, NOW);
        if (singleton<uint32_t>(0x49c9e0) == chosen) return 1;
        option(5, chosen);
        of(0x49cbe0, (void *)(uintptr_t)chosen);
        const auto window = [] { return at<uint8_t *>(THE_WINDOW); };
        if (!window()) {
            if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
            if (!(window()[0x2c] & 1)) of(0x800860, window());
            tell(0x8d41b0, window(), 90u, 90u);
        }
        const uint32_t was = window()[0x5d];
        window()[0x5e] = 1;
        tell(0x8d33d0, window(), was);
        return 1;
    }
    if (is(0x104)) {
        option(6, field(which, NOW));
        return 1;
    }
    if (!is(LANGUAGES)) return 1;
    const Text wanted(field<Block *>(which, NAMES)[field(which, NOW)]);
    wanted.block->holders++;
    struct Named {   // what a language's own name is looked for by
        Text start, whole, more;
        Bytes in_bytes;
        explicit Named(const Block &language, const Text *with = nullptr) : start(wide_text("Language_")), in_bytes(*made(language, with)) {}
        Block *made(const Block &language, const Text *with) {
            Block *const its = joined(start.block, &whole.block, language);
            return with ? joined(*its, &more.block, with->block) : its;
        }
    };
    const auto says = [](const Block &a, const Block &b) { return !tell(0xbce970, (void *)&a, &b); };
    Files files("GUI", "*.common.ovl");
    while (files.more()) {
        Text language;
        {
            const FileName name(files), again(files);
            Text start;
            tell(0xbcfef0, &language.block, tell<Block *>(0xbd0e90, (void *)&again.block, &start.block, 0u, name.block->length - 11));
        }
        const GameTextRef found(Named(language.block).in_bytes);
        const GameTextRef other = [&] {
            const Text with(wide_text("_Alternate"));
            return GameTextRef(Named(language.block, &with).in_bytes);
        }();
        const bool is_wanted = [&] {
            Text one, two;
            const auto is_it = [&](const GameTextRef &ref, Text &its) {   // (its own name where it has none)
                if (!tell<uint8_t>(0xbd1420, (void *)&ref, 0u)) return says(wanted.block, language.block);
                its.block = words_of(ref);
                return says(wanted.block, its.block);
            };
            return is_it(found, one) || is_it(other, two);
        }();
        if (!is_wanted) {
            files.next();
            continue;
        }
        of(0x4547b0, &language.block);
        const Text shown([] {   // the list then shows the one there is now
            Text now;
            const Block *const its = of<Block *>(0x453630, &now.block);
            const Named name(*its);
            const GameTextRef ref(name.in_bytes);
            return words_of(ref);
        }());
        const auto list = [=] { return field<uint8_t *>(self, LANGUAGES); };
        for (int32_t i = 0; i < field<int32_t>(list(), HOW_MANY); i++)
            if (says(field<Block *>(list(), NAMES)[i], shown.block)) {
                tell(0x6a0040, list() + 0x104, i);
                break;
            }
        break;
    }
    return 1;
}

// ---- a save's name given -------------------------------------------------------------------------------------------------------
const char ENDING[] = ".dat";
void name_put_in(Text &words, const Block &name) {
    const Text mark(wide_text("%FILENAME%"));
    ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&words.block, &mark.block, &name);
}
void box_asks_over(void *box, const Text &question, const Text &words, void *over) {   // whether a file is to be written over
    Block const start = wide_text("");
    Block const title = question.shared();
    box_asks(box, words.shared(), title, over, YES_OR_NO, start);
}
// a name that starts as none may: said, and that is all
bool starts_badly(const Block &name) {
    if (!name->length) return false;
    const char *const why = name->wide[0] == '.' ? "SGD_NameCannotStartWithDot" : name->wide[0] == ' ' ? "SGD_NameCannotStartWithSpace" : nullptr;
    if (why) box_says(new_box(0), why);
    return why != nullptr;
}
bool has_ending(const Block &path) { return tell<uint8_t>(0x402550, (void *)&path, wide_text(ENDING)) != 0; }
void with_ending(Block &to, const Block &name) {
    Text whole;
    text_shared(to, *joined(name, &whole.block, ENDING));
}
void __thiscall save_named(uint8_t *self, const Block *folder, const Block *name) {
    g_repeats_o++;
    enum : uint32_t { BOX = 0x2fc, PATH = 0x2f8, NAME = 0x194, HAS_SAVED = 0x394 };
    void *const box = self + BOX;
    tell(0x6a65b0, box);
    void *const over = self ? self + 0x154 : nullptr;
    const auto as_before = [=] { tell(0x62b290, self, folder); };
    if (!(*name)->length) {
        box_says(box, "SGD_NeedANameTitle", "SGD_NeedAName", over);
        return as_before();
    }
    Block &path = field<Block>(self, PATH);
    {
        Text whole;
        text_shared(path, *joined(*folder, &whole.block, *name));
    }
    if (!has_ending(path)) {
        add_letters(path, ENDING);
        with_ending(field<Block>(self, NAME), *name);
    }
    if (starts_badly(*name)) return as_before();
    if (is_file(path)) {
        const auto said = [](const char *what) {   // (looked at first)
            const GameTextRef found(what);
            const void *looked_at = &found;
            of(0x49b9f0, &looked_at);
            return words_of(found);
        };
        const Text question(said("SGD_ConfirmSave"));
        Text words(said("SGD_Save"));
        name_put_in(words, *name);
        box_asks_over(box, question, words, over);
        return;
    }
    const uint32_t saves = 0xf285a0;   // (all there is of what saves a game)
    if (tell<uint8_t>(0x7fafa0, (void *)&saves, &path) && self[HAS_SAVED]) {
        const Text words([] {
            const GameTextRef found("SGD_SaveSuccessful");
            return words_of(found);
        }());
        Block const start = wide_text(""), title = wide_text("");
        box_asks(box, words.shared(), title, nullptr, ONE_BUTTON, start);
    }
    self[HAS_SAVED] = 1;
}
void __thiscall building_named(uint8_t *self, const Block *folder, const Block *name) {
    g_repeats_o++;
    enum : uint32_t { SAVES = 0x2fc, NAME = 0x194, THE_TOOL = 0x12f8084 };
    if (!self[SAVES]) {
        Text start;
        Block given;
        joined(*joined(*folder, &start.block, "\\"), &given, *name);
        tell(0x800460, self + 0x2e8, given);
        return;
    }
    Block &its_name = field<Block>(self, NAME);
    void *const over = self + 0x154;
    if (!(*name)->length) {
        box_says(new_box(0xe17fb9d), "SGD_NeedAName", "SGD_NeedANameTitle", over);
        char file[0x100];
        for (int32_t i = 1; i < 9999999; i++) {   // (the first there is no file of)
            print(file, "MyBuilding%d.dat", i);
            Text path;
            if (!is_file(*joined(*folder, &path.block, file))) break;
        }
        let_go(its_name);
        its_name = wide_text(file);
        return;
    }
    if (!has_ending(*name)) with_ending(its_name, *name);
    if (starts_badly(*name)) return;
    const bool there = [&] {
        Text path;
        return is_file(*joined(*folder, &path.block, its_name));
    }();
    if (there) {
        const auto said = [](const char *what) {
            const GameTextRef found(what);
            return words_of(found);
        };
        const Text question(said("SGD_ConfirmSave"));
        Text words(said("SGD_SaveOverFile"));
        name_put_in(words, its_name);
        box_asks_over(new_box(0xe17fb9e), question, words, over);
        return;
    }
    {
        Text stem;
        ask(field<void *>(self, 0x2f8), 0x110, part_of_text(its_name, &stem.block, 0, its_name->length - 4));
    }
    if (!at(THE_TOOL)) if (void *const room = memory(0x54)) tell(0x659770, room, 0u);
    tell(0x6595d0, at<void *>(THE_TOOL), 2u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4e9060[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x50, 0x69, 0xe1, 0x00, 0x64};
REWRITE("RepeatsO::StrokeBegun", 0x4e9060, first_0x4e9060, (&stroke_begun), &g_repeats_o);
static const uint8_t first_0xa432a0[] = {0x6a, 0xff, 0x68, 0xdf, 0xf1, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::ScenarioShown", 0xa432a0, first_0xa432a0, (&scenario_shown), &g_repeats_o);
static const uint8_t first_0x4a49b0[] = {0x6a, 0xff, 0x68, 0x72, 0x0b, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::TracksLookedFor", 0x4a49b0, first_0x4a49b0, (&tracks_looked_for), &g_repeats_o);
static const uint8_t first_0x5e8480[] = {0x6a, 0xff, 0x68, 0xd2, 0x62, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::PiecesOffered", 0x5e8480, first_0x5e8480, (&pieces_offered), &g_repeats_o);
static const uint8_t first_0xa52cb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x06, 0x15, 0xe8, 0x00, 0x64};
REWRITE("RepeatsO::CampaignDeleted", 0xa52cb0, first_0xa52cb0, (&campaign_deleted), &g_repeats_o);
static const uint8_t first_0xae5400[] = {0x6a, 0xff, 0x68, 0x47, 0xc0, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::ThingNamed", 0xae5400, first_0xae5400, (&thing_named), &g_repeats_o);
static const uint8_t first_0x7c9f50[] = {0x6a, 0xff, 0x68, 0xf9, 0x7f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::KnownAndSaid", 0x7c9f50, first_0x7c9f50, (&known_and_said), &g_repeats_o);
static const uint8_t first_0x7790f0[] = {0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x48, 0x01, 0x00, 0x00, 0x8b};
REWRITE("RepeatsO::GroupPaired", 0x7790f0, first_0x7790f0, (&group_paired), &g_repeats_o);
static const uint8_t first_0x461a50[] = {0x6a, 0xff, 0x68, 0x3e, 0xbc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::BillboardsAdded", 0x461a50, first_0x461a50, (&billboards_added), &g_repeats_o);
static const uint8_t first_0x9e51d0[] = {0x6a, 0xff, 0x68, 0x24, 0x6a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::SkyMade", 0x9e51d0, first_0x9e51d0, (&sky_made), &g_repeats_o);
static const uint8_t first_0x5fd5c0[] = {0x6a, 0xff, 0x68, 0xd2, 0x81, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::OptionsTold", 0x5fd5c0, first_0x5fd5c0, (&options_told), &g_repeats_o);
static const uint8_t first_0x62ba60[] = {0x6a, 0xff, 0x68, 0x01, 0xeb, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::SaveNamed", 0x62ba60, first_0x62ba60, (&save_named), &g_repeats_o);
static const uint8_t first_0xa07350[] = {0x6a, 0xff, 0x68, 0x7a, 0x8f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsO::BuildingNamed", 0xa07350, first_0xa07350, (&building_named), &g_repeats_o);
