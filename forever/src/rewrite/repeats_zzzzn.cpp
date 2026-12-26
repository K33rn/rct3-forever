// More of the same kind: pieces of a track built, scenery tried where it may stand, coasters and their vehicles found by name, people's
// animations listed, lists of a show's steps, things that end.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzn;

enum : uint32_t { STEP_PLACE = 0x13ce628, SHOW = 0x13ce5ec, STEP_FIREWORK = 0x13ce600, HERD = 0x13cdf10, TOLD = 0x130ac18, KIND = 0x1400128, HEARS = 0x10ec9e8, TEXTS = 0x1303cfc, FORBIDDEN = 0x1306194 };

template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
Block words_from(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }
void said(const Text &message, const Text &about) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &about); }
uint16_t letter_at(const Block &text, uint32_t i) { return i < text->length ? text->wide[i] : 0; }
void put(Block &text, uint16_t letter) {
    const uint32_t end = text->length;
    room_for(text, end + 2);
    text->wide[end] = letter;
    text->wide[end + 1] = 0;
    text->length = end + 1;
}
template <class T = void> T *or_made(uint32_t global, uint32_t maker) {   // (the only one, made when it is first asked for)
    T *const it = at<T *>(global);
    return it ? it : called<T *>(maker);
}
struct Counted { uint32_t table; int16_t holders; };
void freed_at(uint8_t *self, uint32_t offset) {
    if (void *const it = in<void *>(self, offset)) freed(it);
    in(self, offset) = 0;
}
void refers_now(uint8_t *self, uint32_t offset, void *object) {   // and is told so
    uint8_t *const reference = self + offset;
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, object));
}

// ---- 0xaa1ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall herds_told(uint8_t *self) {   // the animals without a herd are given one, new herds shown, those with nobody forgotten
    g_repeats_zzzzn++;
    enum : uint32_t { ANIMALS = 0x10f266c, ITS_HERD = 0x13c, IS_ALONE = 0x48, ROWS = 0x30, MANY = 0x34 };
    struct Row { int32_t many; uint8_t is_kept, is_new, unknown6[2]; void *members; uint32_t members_many; Reference herd; };
    static_assert(sizeof(Row) == 0x2c && offsetof(Row, herd) == 0x10);
    const auto rows = [self] { return in<Row *>(self, ROWS); };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    for (const Node *node = at<const Node *>(ANIMALS); node->next; node = node->next) {
        uint8_t *const animal = (uint8_t *)node->value;
        const int32_t its = in<int32_t>(animal, ITS_HERD);
        if (its >= 0 && !rows()[its].is_kept) continue;
        if (animal[IS_ALONE]) {
            tell(0xaae8d0, animal, -1);
            continue;
        }
        int32_t which;
        tell(0xaa1d90, self, &which, 1u);
        tell(0xa88320, made_in(0xe8, 0xa8afb0, 0u, 0u, 0u), which);
        rows()[which].is_new = 1;
        tell(0xaa0600, self, which, animal);
    }
    for (int32_t i = 0; i < many(); i++) {
        if (rows()[i].many <= 0 || !rows()[i].is_new) continue;
        rows()[i].is_new = 0;
        uint8_t *const herd = rows()[i].herd.its<HERD>();
        tell(0xa8a6c0, herd, &rows()[i].members);
    }
    int32_t last = -1;
    for (int32_t i = 0; i < many(); i++) {
        Row &row = rows()[i];
        if (row.many) {
            last = i;
            continue;
        }
        row.many = 0;
        row.is_kept = row.is_new = 0;
        if (row.members) {
            freed(row.members);
            row.members = nullptr;
        }
        row.members_many = 0;
        of(0xaa0a20, &row.herd);
    }
    tell(0xaa17a0, self + ROWS, last + 1);
    self[0x38] = 0;
    in(self, 0x3c) = 0;
}

// ---- 0x839660 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_shown(uint8_t *self, uint8_t *thing) {   // another, or none
    g_repeats_zzzzn++;
    enum : uint32_t { SOUND = 0x180, SHOWN = 0x158, HANDLE = 4, OBJECT = 0xc, MODEL = 0x16c, SEATS = 0x2cc };
    if (in<int32_t>(self, SOUND) != -1) {
        tell(0x87c330, called<void *>(0x87c930), in(self, SOUND));
        in(self, SOUND) = ~0u;
    }
    uint8_t *const handle = in<uint8_t *>(self, SHOWN + HANDLE);
    if (in(handle, OBJECT)) {
        in(self, MODEL) = 0;
        of(0x880f60, part_of(self + SHOWN + HANDLE, DISPLAY));
        reference(self, SHOWN).let_go();
    }
    deleted(in<void *>(self, SEATS));
    in(self, SEATS) = 0;
    if (!thing) return;
    tell(0x8826f0, thing, 1u);
    refers_now(self, SHOWN, thing);
    in(self, MODEL) = in(thing, 0xcc);
    in<void *>(self, SEATS) = made_in(0x120, 0x6c3050, 0u, 0u, 0u);
    in<float>(self, 0x2d0) = in<float>(self, 0x2d4) = -1;
    const uint32_t *const place = of<const uint32_t *>(0x87eec0, thing);
    for (uint32_t k = 0; k < 3; k++) in(self, 0x170 + k * 4) = place[k];
}

// ---- 0x5e7f50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Settings { uint32_t bank, bank_after, speed, colour; };
uint8_t *__thiscall piece_built(uint8_t *self, uint8_t is_last, uint8_t *between, uint32_t slope, const Settings *settings, uint8_t is_tried, uint8_t is_checked, uint32_t is_joined_by_hand, uint32_t height, uint32_t who, uint32_t why, uint8_t is_known, uint32_t from) {   // of a coaster's track, or nothing where it would not fit
    g_repeats_zzzzn++;
    enum : uint32_t { MODEL = 0x40, NEXT = 0x34, BEFORE = 0x3c, X = 0x64, Z = 0x68, Y = 0x6c, NEXT_KEPT = 0x158, BEFORE_KEPT = 0x174 };
    const auto slope_of = [](uint8_t *piece) { return tell(0x846a90, piece + MODEL, 0u); };
    const auto sloped = [](uint8_t *piece, uint32_t by) { tell(0x8499a0, piece + MODEL, 0u, by); };
    const auto next = [between] { return in<uint8_t *>(between, NEXT); };
    const auto before = [between] { return in<uint8_t *>(between, BEFORE); };
    if (!is_known) {
        if (uint8_t *const end = of<uint8_t *>(is_last ? 0x5d5030 : 0x5d4fd0, self)) sloped(end, slope);
        if (next()) sloped(next(), slope_of(next()));
        if (before()) sloped(before(), slope_of(before()));
    }
    uint8_t *const made = tell<uint8_t *>(0x5e6c30, self, between, slope, (uint32_t)is_last, is_joined_by_hand, 1u, from);
    if (!made) return nullptr;
    tell(0x5c95b0, made, settings->bank, 1u);
    tell(0x5c95e0, made, settings->bank_after, 1u);
    in(made, 0x198) = settings->speed;
    in(made, 0x1bc) = settings->colour;
    if (height) tell(0x846a50, made + MODEL, height);
    uint32_t turned = ask(made + MODEL, 0x24), y = in(made, Y);
    if (is_tried) {
        const auto clearance = [self]() -> uint32_t {   // (there is no end to it for who may build anywhere)
            if (called<uint8_t *>(0x40e0b0)[0x14]) return ~0u;
            void *const design = of<void *>(0x59acc0, of<void *>(0x5d48d0, self));
            return in(of<void *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(design, 0x6f4))), 0x34);
        };
        if (is_checked) {
            bool joins_next = false, joins_before = false;
            if (!(uint8_t)is_joined_by_hand) {
                if (next() && !other<PIECE>(made, NEXT_KEPT)) {
                    tell(0x5d78d0, made, next());
                    joins_next = true;
                }
                if (before() && !other<PIECE>(made, BEFORE_KEPT)) {
                    tell(0x5d7980, made, before());
                    joins_before = true;
                }
            }
            const uint32_t clear = clearance();
            if (!tell<uint8_t>(0x843b20, made + MODEL, in(made, X), in(made, Z), &y, &turned, 0u, 0xfu, clear, 0u, 0u, 0u, 0u)) {
                ask(made, 0, 1u);
                return nullptr;
            }
            if (joins_next) tell(0x5d78d0, made, 0u);
            if (joins_before) tell(0x5d7980, made, 0u);
        }
        const uint32_t clear = clearance();
        tell(0x843d60, made + MODEL, who, in(made, X), in(made, Z), &y, &turned, 0u, 0xfu, clear, 0u, why, 1u);
    }
    tell(0x5e63f0, self, made);
    return made;
}

// ---- 0x4d7230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_view_opened(uint8_t *self) {   // of a train, or else of a ride
    g_repeats_zzzzn++;
    enum : uint32_t { IS_READY = 0x148, OF_RIDE = 0x14c, OF_TRAIN = 0x150, SIZE = 0x2c8, OWNER = 0x12f4f08, TRAINS = 0x12f4f48 };
    if (!self[IS_READY]) return;
    of(0x67a3b0, self);
    const auto opens = [self](void *room, void *of_what, uint32_t about) {
        const Text name(wide_text("RideCamWindowArea"));
        Text title;
        tell(0x503f60, room, 0u, tell(0x6a39d0, &title, &name, self, at(OWNER)), of_what, about);
    };
    if (void *const train = in<void *>(self, OF_TRAIN)) {
        void *const room = memory(SIZE);
        if (!room) return;
        const uint32_t trains = at(TRAINS);
        opens(room, train, trains ? trains + 0xc : 0);
    } else if (in(self, OF_RIDE)) {
        void *const room = memory(SIZE);
        if (!room) return;
        const Text name(wide_text("RideCamWindowArea"));
        Block title;
        const uint32_t its = tell(0x6a39d0, &title, &name, self, at(OWNER));
        void *const ride = in<void *>(self, OF_RIDE);
        const uint32_t about = of(0x5a20d0, ride);
        tell(0x503f60, room, 0u, its, in<void *>(self, OF_RIDE), about);
        of(0x41cd50, &title);
    }
}

// ---- 0x81abe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall music_shell_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // a place where music is played, with nothing chosen yet
    g_repeats_zzzzn++;
    enum : uint32_t { MAKER = 0x130b480, MUSIC = 0x60, SCENERY = 0x74, NOTICES = 0x78, STATE = 0xc8, NAMES = 0x130b464, ALL = 0x12f8084 };
    const uint8_t *const its_maker = maker ? maker : at<uint8_t *>(MAKER);
    tell(0x833a40, self, its_maker, a, b);
    in(self, 0x58) = 0xf75f2c;
    static const uint32_t TABLES[][2] = {{0, 0xf76008}, {4, 0xf76004}, {0x58, 0xf75ff8}};
    tables_set(self, TABLES);
    in(self, 0x5c) = ~0u;
    tell(0x81ab10, at<void *>(NAMES), self + MUSIC);
    in(self, 0x64) = 0;
    in<float>(self, 0x68) = 5;
    in<float>(self, 0x6c) = 25;
    in(self, 0x70) = 3;
    in<Block>(self, SCENERY) = wide_text("");
    if (!at(ALL)) made_in(0x54, 0x659770, 0u);
    uint8_t *const notices = self + NOTICES;
    tell(0x63c840, notices, 0u, in(at<void *>(ALL), 0x28));
    in<void *>(notices, 0x4c) = self;
    static const uint32_t ITS_TABLES[][2] = {{0, 0xf75fc4}, {4, 0xf75fb0}, {0x20, 0xf75f84}};
    tables_set(notices, ITS_TABLES);
    in(self, STATE) = 0;
    bool is_silent;
    {
        const Text none(wide_text(""));
        is_silent = tell(0xbce970, self + MUSIC, &none) == 0;
    }
    if (is_silent) in(self, STATE) = 1;
    const bool was_known = (maker ? maker : at<uint8_t *>(MAKER))[4] != 0;
    ::made_known(maker, MAKER, 0x130b46c, 0);
    if (was_known) return self;
    if (uint8_t *const told = part_in(maker ? maker : at<uint8_t *>(MAKER), TOLD)) {
        enum : uint32_t { OF_TEXT = 0xf29780, OF_NUMBER = 0xf28d2c };
        static const struct { const char *name, *kind; uint32_t size, offset, table; } MEMBERS[] = {{"MusicName", "string", 0, MUSIC, OF_TEXT}, {"ShellSetting", "int32", 4, 0x70, OF_NUMBER}, {"SceneryName", "string", 0, SCENERY, OF_TEXT}, {"State", "int32", 4, STATE, OF_NUMBER}};
        for (const auto &member : MEMBERS) {
            void *const made = memory(0x2c);
            if (made) {
                tell(0x8088c0, made, member.name, member.kind, member.size, member.offset);
                in(made, 0) = member.table;
            }
            tell(0x8087e0, told + 0x1c, made);
        }
    }
    return self;
}

// ---- 0x69a000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall line_cut(void *self, Block *to, const Block *text, uint32_t font, float room, const uint32_t *size) {   // to what fits, "..." after it
    g_repeats_zzzzn++;
    enum : uint32_t { ALL = 0x12f84c8 };
    Text says;
    says.block = *text;
    says.block->holders++;
    float dots_size[2];
    {
        const Text dots(wide_text("..."));
        if (size) tell(0x692710, self, dots_size, &dots, font, size[1], size[0], 0u);
        else tell(0x692710, self, dots_size, &dots, font, 0u, 0u, 0u);
    }
    uint32_t many = size[0];
    if (!at(ALL)) made_in(0x38, 0x699ea0);
    if (!tell<uint8_t>(0x6927f0, at<void *>(ALL), &says, font, size[0], room - dots_size[0], &many)) {
        Text start, whole;
        text_shared(says.block, *joined(*part_of_text(says.block, &start.block, 0, many), &whole.block, "..."));
        let_go(whole.handed_over());
        let_go(start.handed_over());
    }
    *to = says.shared();
    return to;
}

// ---- 0x5a43e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_goes_on(uint8_t *self, uint32_t) {   // when each of its cars is ready to
    g_repeats_zzzzn++;
    enum : uint32_t { CARS = 0x6ac, MANY = 0x6b0, DOES = 0x60, HOW = 0x38c, STOPPED = 4 };
    enum Does : uint32_t { WAITS = 6, IS_HELD = 0x1a, GOES = 0x1b };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto car = [self](int32_t i) { return in<Reference *>(self, CARS)[i].its<CAR>(); };
    bool is_waiting = true;
    for (int32_t i = 0; is_waiting && i < many(); i++) is_waiting = in(car(i), DOES) == WAITS;
    if (is_waiting) {
        if (in(self, HOW) == STOPPED) {
            self[0x3aa] = 1;
            self[0x3ab] = 0;
            in(self, 0x3ac) = ~0u;
        }
        for (int32_t i = 0; i < many(); i++) of(0x55fb10, car(i));
    }
    static const uint8_t BUSY[] = {0xa, 0xd, 0xf, 0x13, 0x16, 0x1e, 0x22, 0x24, 0x28, 0x2c, 0x2d, 0x34, 0x37, 0x3b, 0x3d, 0x45, 0x46};
    for (int32_t i = 0; i < many(); i++) {
        const uint32_t does = in(car(i), DOES);
        for (const uint8_t busy : BUSY)
            if (does == busy) return;
    }
    for (int32_t i = 0; i < many(); i++)
        if (in(car(i), DOES) == IS_HELD) ask(car(i), 0x34, (uint32_t)GOES);
}

// ---- 0x9a43b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall steps_listed(uint8_t *self, int32_t which) {   // of a show's track, a row each, and the fireworks after them
    g_repeats_zzzzn++;
    enum : uint32_t { ROWS = 0xe8, MANY = 0xec, CHOSEN = 0xf0, TRACK = 0xf4, WINDOW = 4, SHOWN = 0x18c, PLACE = 0x194, CHILD = 6, IN_ROW = 0x114 };
    enum Kind : uint32_t { SOUND, SIGN, LIGHT };
    const auto track = [self] { return in<void *>(self, TRACK); };
    const auto rows = [self] { return in<uint8_t **>(self, ROWS); };
    const auto step = [&track](int32_t i) { return tell<uint8_t *>(0x989090, track(), i); };
    const auto row_in = [](void *made, uint32_t place) { return made ? (uint8_t *)made + place : nullptr; };
    const auto placed = [&](int32_t i) {
        tell(0x6b1330, in<void *>(in<void *>(rows()[i], WINDOW), SHOWN), (uint32_t)CHILD, self);
        in(in<void *>(rows()[i], WINDOW), PLACE) = i;
        of(0x99c070, in<void *>(rows()[i], WINDOW));
        ask(in<void *>(in<void *>(rows()[i], WINDOW), SHOWN), 0xf8, 0u);
    };
    int32_t many = 0, chosen = -1;
    if (track() && (many = of<int32_t>(0x989080, track())) > 0) {
        const int32_t shown = tell<int32_t>(0x98deb0, track(), which < 0 ? 0 : which);
        if (which >= 0) chosen = shown;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        deleted(rows()[i]);
        rows()[i] = nullptr;
    }
    tell(0x99be90, self + ROWS, many);
    for (int32_t i = 0; i < many; i++) {
        switch (in(step(i), 0x34)) {
            case SOUND: rows()[i] = row_in(made_in(0x13c, 0x9a31d0, 0u, 0u, self), 0x12c); break;
            case SIGN: {
                void *const made = made_in(0x124, 0x9a3440, 0u, 0u, self);
                tell(0xad7780, made, of(0xadb340, in<void *>(step(i), 0x4c)));
                rows()[i] = row_in(made, IN_ROW);
                break;
            }
            case LIGHT: {
                void *const made = made_in(0x124, 0x9a36b0, 0u, 0u, self);
                tell(0xaf07c0, made, other<STEP_PLACE>(in<void *>(step(i), 0x50), 0xbc));
                rows()[i] = row_in(made, IN_ROW);
                break;
            }
        }
        placed(i);
    }
    if (track() && other<SHOW>(track(), 0x98)) {
        uint8_t *const show = other<SHOW>(track(), 0x98);
        enum : uint32_t { FIREWORKS = 0x4c, ITS_MANY = 0x50 };
        tell(0x99be90, self + ROWS, in<int32_t>(show, ITS_MANY) + many);
        for (int32_t i = 0; i < in<int32_t>(show, ITS_MANY); i++) {
            void *made = memory(0x124);
            if (made) made = tell<void *>(0x9a3920, made, 0u, 0u, self, in<Reference *>(show, FIREWORKS)[i].its<STEP_FIREWORK>());
            rows()[many + i] = row_in(made, IN_ROW);
            placed(many + i);
        }
    }
    in(self, CHOSEN) = 0;
    if (chosen >= 0 && chosen < in<int32_t>(self, MANY)) tell(0x9a3f10, self, rows()[chosen]);
    else in(self, CHOSEN) = 0;
    ask(self, 0xe4);
}

// ---- 0x4052a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall fade_out_made(uint8_t *self, uint8_t how) {   // the demo's pictures, four of them
    g_repeats_zzzzn++;
    enum : uint32_t { LIBRARY = 0x20, PICTURES = 0x5c, PLACES = 0x6c, MANY = 4 };
    tell(0xcd2b30, self, at(HEARS));
    in(self, 8) = 0xf264b4;
    in(self, 0) = 0xf26514;
    in(self, 8) = 0xf26508;
    for (uint32_t offset = 0xc; offset <= 0x18; offset += 4) in(self, offset) = 0;
    self[0x1c] = 0;
    of(0xbdbd90, self + LIBRARY);
    self[0x58] = how;
    of(0x403130, self);
    for (uint32_t i = 0; i < MANY; i++) {
        const float low[2] = {0, 0}, high[2] = {1, 1};
        in<void *[]>(self, PLACES)[i] = made_in(0x24, 0x6a3b60, low, high, -1);
        void *picture = memory(0x1c);
        if (picture) {
            Text number, name;
            joined("DemoOut_", &name.block, *numbered(&number.block, i));
            const Bytes key(name.block);
            picture = tell<void *>(0x403e50, picture, &key, self + LIBRARY, 1u);
        }
        in<void *[]>(self, PICTURES)[i] = picture;
    }
    return self;
}

// ---- 0x91f600 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall person_look_ended(uint8_t *self) {
    g_repeats_zzzzn++;
    enum : uint32_t { FLAGS = 0x2c, IS_KNOWN = 1, ALL = 0x133a174, LOOKS = 0x133a380, HOW = 0x70, IS_ENDING = 0x10 };
    in(self, 0) = 0xf7d3f0;
    in(self, 4) = 0xf7d3ec;
    if (self[FLAGS] & IS_KNOWN) {
        tell(0x92c5c0, one_of(ALL, 0x3f0, 0x9288f0), self);
        void *const looks = at<void *>(LOOKS);
        static const uint32_t THEIRS[] = {0x11c, 0x124};
        for (const uint32_t list : THEIRS)
            for (int32_t i = 0; i < in<int32_t>(self, list + 4); i++) tell(0x94ef60, looks, in<uint32_t *>(self, list)[i]);
        if (in(called<void *>(0x440fd0), HOW) != IS_ENDING) of(0x91e410, self);
    }
    for (uint32_t offset = 0x13c; offset <= 0x148; offset += 4) {
        Counted *const it = in<Counted *>(self, offset);
        if (it && !--it->holders) ask(it, 4);
        in(self, offset) = 0;
    }
    deleted(in<void *>(self, 0x32c));
    in(self, 0x32c) = 0;
    static const uint16_t LISTS[] = {0x3ac, 0x3a4, 0x39c, 0x394, 0x388, 0x37c, 0x370, 0x310, 0x1b0}, LAST[] = {0x130, 0x124, 0x11c, 0x110};
    for (const uint32_t offset : LISTS) freed_at(self, offset);
    static const struct { uint32_t offset, size, ended; } PARTS[] = {{0x15c, 0x10, 0x91ca60}, {0x14c, 0x18, 0x91c9c0}};
    for (const auto &part : PARTS) {   // (how many is before the first)
        if (uint8_t *const all = in<uint8_t *>(self, part.offset)) {
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, part.size, in(all - 4, 0), part.ended);
            freed(all - 4);
        }
        in(self, part.offset) = 0;
    }
    for (const uint32_t offset : LAST) freed_at(self, offset);
    of(0x800940, self);
}

// ---- 0x7085b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall default_path_chosen(uint8_t *self, uint32_t what, uint32_t) {   // when it is clicked: the plainest of them, with every filter cleared
    g_repeats_zzzzn++;
    enum : uint32_t { CLICKED = 0x11, CHOSEN = 0x154, HANDLE = 4, TOOL = 0x190, WINDOW = 0x40, LISTENER = 0x10, ALL = 0x1306cd0 };
    if (what != CLICKED) return;
    uint8_t *chosen = part_of(self + CHOSEN + HANDLE, DISPLAY);
    if (!chosen) {
        {
            const Text name(wide_text("Standard2Chain")), style(wide_text("Style\\Vanilla"));
            chosen = tell<uint8_t *>(0x661660, called<void *>(0x8839b0), &style, &name);
        }
        refers_now(self, CHOSEN, chosen);
    }
    tell(0x709e10, in<void *>(or_made(FORBIDDEN, 0x708520), TOOL), chosen);
    static const uint8_t FILTERS[] = {0x20, 0x34, 0x70, 0x5c, 0x48};
    for (const uint32_t offset : FILTERS) in<uint32_t *>(self, offset)[in<int32_t>(self, offset + 4)] = 0;
    uint8_t *const listener = (uintptr_t)self != WINDOW ? self + LISTENER : nullptr;
    if (!at(ALL)) made_in(0xe4, 0x7b6180, 0u);
    tell(0x7b5010, at<void *>(ALL), listener);
}

// ---- 0x5c2220 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall station_ends_shown(uint8_t *self, uint32_t at_start, uint32_t at_end) {   // the entrance and the exit of a platform, and the arrow between
    g_repeats_zzzzn++;
    enum : uint32_t { MODEL = 0x40, DESIGN = 0x94, PATHS = 0x328, ARROW = 0x334, FLAGS = 0x18, IS_STATION = 0x400000, VERSION = 0xe4, HOW = 0x128, HAS_ENDS = 1 << 4, HAS_ARROW = 1 << 3, X = 0x64, Z = 0x68 };
    of(0x52edd0, self + PATHS);
    void *const pieces = called<void *>(0x47dbd0);
    if (in<int32_t>(self, ARROW) >= 0) {
        tell(0x734360, pieces, in(self, ARROW));
        in(self, ARROW) = ~0u;
    }
    uint8_t *const station = of<uint8_t *>(0x5d4940, of<void *>(0x5bffe0, self));
    uint8_t *const design = other<ATTRACTION>(self, DESIGN);
    if (!design || !station) return;
    const auto has = [self](uint32_t what) {
        const uint8_t *const its = ask<const uint8_t *>(self + MODEL, 0x94);
        return in(((void *)its), FLAGS) & IS_STATION && in<int32_t>((void *)its, VERSION) >= 2 && in((void *)its, HOW) & what;
    };
    const auto entrance = [station] { return tell<uint8_t *>(0x5316a0, station, 0u); };
    const auto exit = [station] { return tell<uint8_t *>(0x531730, station, 0u); };
    if (at_start && has(HAS_ENDS)) {
        struct { uint32_t x, z; } one = {~0u, ~0u}, two = one;
        if (uint8_t *const its = entrance()) one = {in(its, X), in(its, Z)};
        if (uint8_t *const its = exit()) two = {in(its, X), in(its, Z)};
        tell(0x52ee80, self + PATHS, design + 0x9c, at_start, at_end, station + 0x1b0, one.x, one.z, two.x, two.z);
    }
    if (!has(HAS_ARROW)) return;
    struct Placed { uint32_t x, z, more[4]; } placed;
    of(0x843900, &placed);
    ask(self + MODEL, 0x1c, &placed);
    if (ask<int32_t>(station, 0x138) <= 0) return;
    struct Given { const Placed *placed; uint32_t x, z; void *design; } given = {&placed, placed.x, placed.z, design};
    const auto side = [station](uint32_t which) { return in<int32_t>(tell<void *>(0x532e30, station, 0u), which); };
    const auto of_side = [&](uint32_t which) {
        uint32_t room[2];
        const uint32_t *const its = tell<const uint32_t *>(0x7338d0, pieces, room, side(which));
        given.x = its[0], given.z = its[1];
    };
    if (side(0x84) >= 0) of_side(0x84);
    else if (side(0x80) >= 0) of_side(0x80);
    in(self, ARROW) = call_in_place(0x735d20, pieces, 0x2c, [](uint8_t *area, void *context) {
        const Given &its = *(const Given *)context;
        in(area, 0x18) = its.x;
        in(area, 0x1c) = its.z;
        in<void *>(area, 0x20) = its.design;
        in(area, 0x24) = ~0u;
        in(area, 0x28) = 0;
        tell(0x8439b0, area, its.placed);
    }, &given);
    const auto pointed = [&](const auto &end) {
        if (!end()) return;
        const uint32_t z = in(end(), Z);
        const uint32_t arrow_x = in(end(), X);
        tell(0x7359a0, pieces, in(self, ARROW), arrow_x, z);
    };
    pointed(entrance);
    pointed(exit);
}

// ---- 0x83d1f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_stand(uint8_t *self, uint8_t *is_in_the_way) {   // whether scenery may be put where it is held, tile by tile
    g_repeats_zzzzn++;
    enum : uint32_t { SHAPE = 0x16c, IS_HELD = 0x184, IS_PLACED = 0x1e8, BY_LAND = 0x210, IS_FORCED = 0x214, IS_FORCED_TOO = 0x1d8, BY_HEIGHT = 0x1dc, SIDE = 0x20c, PATH = 0x13063bc, PATH_KEPT = 0x1ec, MAY = 0x304, X = 0x308, Z = 0x30c, LOW = 0x310, HIGH = 0x314, SPREADS = 0x120 };
    enum : uint32_t { FREE_BUILDING = 0x2a, SCENARIO = 7, IS_LOW = 0x10 };
    enum Class : uint32_t { WALL = 4, GATE = 0x22, FLYING = 0x2b };
    struct Tile { uint8_t is, unknown1[3]; int32_t low, high; uint32_t unknownc[2]; };
    struct Shape { uint32_t unknown0[2], kind, unknownc; int32_t wide, deep; Tile *tiles; uint32_t unknown1c[11]; uint32_t which; };
    static_assert(offsetof(Shape, which) == 0x48 && sizeof(Tile) == 0x14);
    struct Cell { uint8_t unknown0[0x12], how, unknown13[5]; };
    enum : uint8_t { IS_OWNED = 2, IS_KEPT_FREE = 4 };
    struct Ground { uint32_t unknown0; uint8_t wide, deep, unknown6[0x1e]; Cell *cells; };
    static_assert(sizeof(Cell) == 0x18 && offsetof(Ground, cells) == 0x24);
    const auto shape = [self] { return in<const Shape *>(self, SHAPE); };
    const auto game = [] { return called<void *>(0x440fd0); };
    const auto metres = [](int32_t height) { return of<float>(0x85cb20, (void *)(uintptr_t)height); };
    if (is_in_the_way) *is_in_the_way = 0;
    if (!shape() || !(self[IS_HELD] || self[IS_PLACED])) return 0;
    const bool is_free = tell<uint8_t>(0x43ffb0, game(), (uint32_t)FREE_BUILDING) != 0;
    const uint32_t kind = shape() ? shape()->kind & 0xffff : 0;
    const bool is_on_land = kind == 1 || kind == 2 || kind == 6 || kind == 8;
    const bool is_kept_low = in(game(), 0x70) != SCENARIO && in(or_made(FORBIDDEN, 0x708520), 0x5c) & 0x10;
    void *const land = called<void *>(0x40a090);
    made_known(land);
    const Ground &ground = *in<const Ground *>(land, 0x54);
    in(self, 0x300) = 0;
    self[MAY] = 1;
    const uint32_t from_x = of(0x838ac0, self), from_z = of(0x838b60, self);
    const int32_t highest = in<int32_t>(called<void *>(0x841750), 0x12c);
    const auto refused = [&] {
        self[MAY] = 0;
        if (is_in_the_way) *is_in_the_way = 1;
    };
    const auto tried = [&](int32_t tile_x, int32_t tile_z) {   // (the rest of a row is not looked at when one cannot be)
        const Shape &its = *shape();
        const Tile &tile = its.tiles[tile_z * its.wide + tile_x];
        if (!(tile.is & 1)) return true;
        uint32_t by_x, by_z;
        tell(0x838c00, self, tile_x, tile_z, &by_x, &by_z);
        const uint8_t x = (uint8_t)(from_x + by_x), z = (uint8_t)(from_z + by_z);
        const auto cell = [&] { return ground.cells[z * ground.wide + x].how; };
        if (z >= ground.deep || x >= ground.wide || (!is_free && !(cell() & IS_OWNED))) {
            refused();
            return false;
        }
        in(self, X) = x;
        in(self, Z) = z;
        const auto between = [&](uint32_t base) {
            in(self, LOW) = its.tiles[tile_z * its.wide + tile_x].low + in(self, base);
            in(self, HIGH) = its.tiles[tile_z * its.wide + tile_x].high + in(self, base);
        };
        if (is_on_land) {
            if (!is_free && cell() & IS_KEPT_FREE && !self[IS_FORCED]) self[MAY] = 0;
            between(BY_LAND);
        } else {
            if (!is_free && cell() & IS_KEPT_FREE && !in(self, IS_FORCED_TOO)) self[MAY] = 0;
            between(BY_HEIGHT);
            const auto is_above_path = [&] {
                const float high = metres(in(self, HIGH)), low = metres(in(self, LOW));
                return tell<uint8_t>(0x71be20, called<void *>(0x40a010), low, high, (uint32_t)x, (uint32_t)z) != 0;
            };
            const auto is_a_way_through = [&] {   // (a gate or a wall stands across one)
                const Shape &now = *shape();
                if ((now.which != GATE && now.which != WALL) || !called<uint8_t *>(0x40ea40)[0x14]) return false;
                if (!self[IS_PLACED]) return true;
                static const uint8_t SIDES[] = {0, 3, 1, 2};
                const uint32_t side = SIDES[in(self, SIDE) & 3];
                uint8_t *const path = other<PATH>(self, PATH_KEPT);
                return ((uint8_t(__fastcall *)(const Shape *, void *, uint32_t, uint32_t))0x838e00)(shape(), path, side, 1) != 0;
            };
            if (its.which != FLYING && is_above_path() && !is_a_way_through()) self[MAY] = 0;
            const float high = metres(in(self, HIGH)), low = metres(in(self, LOW));
            const Shape *const now = shape();
            if (!tell<uint8_t>(0xb9e4f0, called<void *>(0x491140), now, low, high, (uint32_t)x, (uint32_t)z, 0u, 0u)) self[MAY] = 0;
        }
        if (in<int32_t>(self, HIGH) > highest) {
            refused();
            return false;
        }
        if (is_kept_low && in<int32_t>(self, HIGH) > (int32_t)IS_LOW) refused();
        else tell(0x48c620, called<void *>(0x44cc40), (uint32_t)x, (uint32_t)z, self + SPREADS);
        return true;
    };
    for (int32_t z = 0; z < shape()->deep; z++)
        for (int32_t x = 0; x < shape()->wide && tried(x, z); x++) {}
    uint8_t may = 0;
    if (self[MAY] && tell<uint8_t>(0x83c520, self, &may)) self[MAY] = may;
    return self[MAY];
}

// ---- 0x66ac40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall design_named(uint8_t *self, Block *to) {   // as the game's texts call it, or as it was written in hexadecimal, or as it is
    g_repeats_zzzzn++;
    enum : uint32_t { NAME = 0x10 };
    static const char CODED[] = "Design(";
    enum : uint32_t { CODED_MANY = sizeof(CODED) - 1 };
    const Block &name = in<Block>(self, NAME);
    Text key(wide_text("TrackDesign_"));
    for (uint32_t i = 0; i < name->length; i++) {
        const uint16_t letter = letter_at(name, i);
        if (letter != ' ' && letter != '\'' && letter != '-') put(key.block, letter);
    }
    struct Word {   // (found by the text in bytes, which is not kept)
        Found found;
        explicit Word(const Block &from) {
            const Bytes its(from);
            tell(0x410c90, &found, &its, (uint32_t)TEXTS, 1u);
        }
    };
    Word word(key.block);
    if (word.found.is_there()) {
        *to = wide_or_none((const uint16_t *)word.found.its);
        return to;
    }
    bool is_coded;
    {
        Text start;
        const Block *const its = part_of_text(name, &start.block, 0, CODED_MANY);
        const Text coded(wide_text(CODED));
        is_coded = tell(0xbce970, (void *)its, &coded) == 0;
    }
    if (is_coded) {
        Text says(no_wide_text());
        for (uint32_t i = CODED_MANY; i < name->length && letter_at(name, i) != ')'; i++) {
            Text number(no_wide_text());
            for (; i < name->length && letter_at(name, i) != ')' && letter_at(name, i) != ','; i++) put(number.block, letter_at(name, i));
            uint32_t letter = 0;
            ((int(__cdecl *)(const char *, const char *, uint32_t *))0xddd661)(letters_of(number.block), "%x", &letter);
            put(says.block, (uint16_t)letter);
        }
        if (says.block->length) {
            *to = says.shared();
            return to;
        }
    }
    *to = name;
    name->holders++;
    return to;
}

// ---- 0x7469d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animations_listed(uint8_t *self) {   // those that all who are shown can do, by name
    g_repeats_zzzzn++;
    enum : uint32_t { ALL = 0x2b0, MANY = 0xd90, SHAPES = 0xd94, FIRST_SHAPE = 0xd9c, SHAPES_MANY = 5, CHOSEN = 0xde4, LASTS = 0xdec, IS_REPEATED = 0xdf0, MODELS = 0xe68, IS_MODEL = 0xe49, IS_ALL = 0xef0, IS_SHOWN = 0xf8, KINDS = 0x15c, LENGTHS = 0xfc35d8, REPEATS = 0xfc3b48 };
    struct One { int32_t which; Block name; };
    One *const all = in<One[]>(self, ALL);
    int32_t &many = in<int32_t>(self, MANY), &chosen = in<int32_t>(self, CHOSEN);
    const int32_t before = many && chosen < many ? all[chosen].which : -1;
    uint8_t can[KINDS];
    for (uint8_t &its : can) its = 0xff;
    many = 0;
    const uint32_t asked = self[IS_ALL] ? 0x19 : 7;
    for (uint32_t i = 0; i < SHAPES_MANY; i++) {
        if (!(asked >> i & 1) || !in(self, IS_SHOWN)) continue;
        void *shape;
        if (self[IS_MODEL]) shape = in<void *>(self, MODELS + i * 0x1c);
        else if (!in(self, FIRST_SHAPE)) continue;
        else shape = in<void *>(in<void *>(self, SHAPES + i * 0x10), 0x14);
        if (!shape) continue;
        uint8_t its[KINDS] = {};
        tell(0x7bed40, shape, its, (uint32_t)self[IS_ALL]);
        for (uint32_t k = 0; k < KINDS; k++) can[k] = can[k] && its[k];
    }
    for (uint32_t k = 0; k < KINDS; k++) {
        if (!can[k]) continue;
        One &one = all[many++];
        char name[KINDS];
        print(name, "PeopleAnim_Name_%d", k);
        one.which = k;
        const LookedAt found(name);
        const uint16_t *const words = found.ref.chars;
        let_go(one.name);
        one.name = wide_or_none(words);
    }
    if (many) {
        for (int32_t i = 0; i < many; i++)
            for (int32_t k = i + 1; k < many; k++) {
                if (tell<int32_t>(0xbce970, &all[i].name, &all[k].name) <= 0) continue;
                const int32_t which = all[i].which;
                Text name;
                name.block = all[i].name;
                name.block->holders++;
                all[i].which = all[k].which;
                text_shared(all[i].name, all[k].name);
                all[k].which = which;
                text_shared(all[k].name, name.block);
            }
        int32_t first = 0, same = -1;
        for (int32_t i = 0; i < many; i++) {
            if (all[i].which == before) same = i;
            if (all[i].which < all[first].which) first = i;
        }
        chosen = same >= 0 ? same : first;
    } else {
        many = 1;
        all[0].which = 0;
        const Text none(wide_text(""));
        text_shared(all[0].name, none.block);
        chosen = 0;
    }
    in(self, LASTS) = at<uint32_t[]>(LENGTHS)[all[chosen].which];
    self[IS_REPEATED] = at<uint8_t[]>(REPEATS)[all[chosen].which];
}

// ---- 0xa255b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall tutorial_menu_hears(uint8_t *self, uint32_t what, uint32_t) {   // the editor's own: a new one, none, one opened, one saved
    g_repeats_zzzzn++;
    enum What : uint32_t { NEW_ONE = 0x15301a3d, CLOSED, OPENED, SAVED };
    enum : uint32_t { ALL = 0x1342708, WINDOW = 0xd4, SHOWN = 0x3c, CHOSEN = 0xe8, PICTURE = 0xf3bd9c };
    const auto asks = [self](const char *says, uint32_t is_saving) {
        void *box = memory(0x304);
        if (box) {
            const Text title(wide_text(says));
            void *const owner = self ? self + WINDOW : nullptr;
            const Text kind(wide_text("tut")), folder(wide_text("\\Tutorials"));
            Found picture;
            const uint32_t its = tell(0x41cb90, &picture, "File_LoadGame", (uint32_t)TEXTS, 1u);
            box = tell<void *>(0x45bb70, box, 0u, 0u, &folder, &kind, owner, is_saving, &title, its);
        }
        tell(0x642910, box, 0u, 1u, 3u, 3u, 0u, 0u);
    };
    switch (what) {
        case NEW_ONE: {
            void *const made = made_in(0xc0, 0xa1b380, 0u, 0u, 0u);
            made_known(made);
            tell(0xa24e00, self, of(0xa1a7d0, made));
            return true;
        }
        case CLOSED:
            if (void *const tutorial = of<void *>(0xa1f810, at<void *>(ALL))) deleted(tutorial);
            else return true;
            in(self, CHOSEN) = 0;
            if (void *const shown = in<void *>(self, SHOWN)) ask(shown, 0xec, self);
            ask(self, 0xe4);
            return true;
        case OPENED: asks("Load Tutorial", 0); return true;
        case SAVED: asks("Save Tutorial", 1); return true;
        default: return false;
    }
}

// ---- 0x7489d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall person_view_made(uint8_t *self, uint8_t *maker, Text *name) {   // where a person is looked at, on a shadow
    g_repeats_zzzzn++;
    enum : uint32_t { MAKER = 0x13064e0, LISTENS = 0xdc, MODEL = 0x100, ANIMATIONS = 0x2b0, SHAPES = 0xd94, MODELS = 0xe54, SHADOW = 0xe40, SHADOW_LOOK = 0xe44, CAMERA = 0x120, FLAGS = 0x1a4 };
    const auto base = [&](Text *its) { tell(0x6ac730, self, maker ? maker : at<uint8_t *>(MAKER), its); };
    if (name) {   // "its kind:the name"
        {
            const Text start(words_from(in<const char *>(at<void *>(MAKER), 8)));
            Text middle, whole;
            joined(start.block, &middle.block, ":");
            text_shared(name->block, *joined(middle.block, &whole.block, name->block));
            let_go(whole.handed_over());
            let_go(middle.handed_over());
        }
        base(name);
    } else {
        Text own;
        base(tell<Text *>(0x41c740, &own, at<void *>(MAKER)));
    }
    tell(0xcd2b30, self + LISTENS, at(HEARS));
    static const uint32_t TABLES[][2] = {{0, 0xf6b6f8}, {4, 0xf6b6e0}, {LISTENS, 0xf6b7f4}, {0xe4, 0xf6b6dc}, {0xe8, 0xf6b6c8}};
    tables_set(self, TABLES);
    in(self, 0xec) = 0;
    in(self, 0xf0) = 0;
    in(self, 0xf4) = 1;
    in(self, 0xf8) = 0;
    of(0xcd7bb0, self + MODEL);
    const auto each_made = [self](uint32_t offset, uint32_t size, uint32_t many, uint32_t made, uint32_t ended) {
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + offset, size, many, made, ended);
    };
    each_made(ANIMATIONS, 8, 0x15c, 0x7464e0, 0x746500);
    in(self, 0xd90) = 0;
    each_made(SHAPES, 0x10, 5, 0x746f10, 0x746f20);
    in(self, 0xde8) = in(self, 0xdf4) = in(self, 0xdf8) = 0;
    of(0xcc0f00, self + 0xe10);
    in(self, SHADOW) = 0;
    {
        Found shadow;
        const uint8_t *const its = tell<const uint8_t *>(0x403f30, &shadow, "PersonPreviewShadowBlob", (uint32_t)TEXTS, 1u);
        const void *looked_at = its;
        of(0x696130, &looked_at);
        in(self, SHADOW_LOOK) = in((void *)its, 8);
    }
    self[0xe48] = self[0xe49] = 0;
    each_made(MODELS, 0x1c, 5, 0x746550, 0x746580);
    in(self, 0xee4) = in(self, 0xeec) = 0;
    in<void *>(self, 0xee8) = room_for_many(0);
    self[0xef0] = 0;
    in(self, 0xef4) = ~0u;
    ::made_known(maker, MAKER, KIND, LISTENS);
    of(0x7469d0, self);
    for (uint32_t i = 0; i < 5; i++) in(self, SHAPES + 8 + i * 0x10) = in(self, SHAPES + 0xc + i * 0x10) = 0;
    uint8_t *const model = self + MODEL;
    const uint32_t way[3] = {0, 0xbdfe0610, 0x3f7e05ee};   // (a little downwards)
    const float up[3] = {0, 1, 0};
    tell(0xbedac0, model + CAMERA, way, up);
    in(model, 0x150) = 0;
    in<uint16_t>(model, FLAGS) |= 3;
    in<float>(model, 0x188) = 0.1f;
    in<float>(model, 0x18c) = 10;
    in<float>(model, 0x190) = 0.8f;
    in<float>(model, 0x194) = 1;
    Counted *const points = ((Counted *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(4, 0x1001, 0);
    struct Point { float x, y, z, u, v; };
    if (Point *const to = ask<Point *>(points, 8, 0u, 0u, 0u))
        for (uint32_t i = 0; i < 4; i++) {
            const float u = i >> 1, v = i & 1;
            to[i] = {u - 0.5f, 0, v - 0.5f, u, v};
        }
    ask(points, 0xc);
    in(self, SHADOW) = ((uint32_t(__fastcall *)(uint32_t, void *, uint32_t, float, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(4, points, 0, 2, 0, 0, 0, 0, 0, 0);
    if (!--points->holders) ask(points, 0, 1u);
    return self;
}

// ---- 0xa3efe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall coaster_named(Block *track, Block *vehicle) {   // a coaster of a track by its name, with the vehicle of another; what is missing is written down
    g_repeats_zzzzn++;
    enum : uint32_t { DESIGNS = 0x12f4b1c, TRACK_DESIGN = 0x12f4b34, ITS_NAME = 0xb4, LOG = 0x13428d4, VEHICLE = 0x700, LINE_MOST = 0x400 };
    struct Asked { uint32_t table; Block *name; Reference found; } asked;
    asked.table = 0xf8b5cc;
    asked.name = track;
    in_place::reference_null((uint32_t *)&asked.found);
    asked.found.kind = 0xf30b38;
    asked.found.part = nullptr;
    asked.found.is_known = 1;
    tell(0x4a1950, at<void *>(DESIGNS), &asked);
    const auto design = [&asked] { return asked.found.its<TRACK_DESIGN>(); };
    const auto done = [&asked](uint8_t *made) {
        reference_ended((uint32_t *)&asked.found);
        return made;
    };
    const auto log = [] { return at<void *>(LOG); };
    char line[LINE_MOST];
    if (!design()) {
        if (log()) {
            print(line, "Couldn't find track '%s'", letters_of(*track));
            tell(0xa3e960, log(), line);
        }
        return done(nullptr);
    }
    uint8_t *made = nullptr;
    {
        const Bytes style(in<Block>(design(), ITS_NAME));
        if (style.block->length) {
            Block given;   // (for good)
            tell(0xbcfef0, &given, &style);
            tell(0x881f60, called<void *>(0x8839b0), given);
            made = (uint8_t *)made_in(0x880, 0x5b0970, 0u, 0u, 0u);
            tell(0x5ab770, made, design());
        }
    }
    if (!made) return done(nullptr);
    struct Vehicle { const char *name; uint32_t unknown4[0x2e]; uint32_t names; const char *more; };
    static_assert(offsetof(Vehicle, names) == 0xbc);
    const auto its_vehicle = [made] { return in<const Vehicle *>(made, VEHICLE); };
    const auto name_of = [](const Vehicle &its) { return its.name == (const char *)~0u && its.names != 1 ? its.more : its.name; };
    const auto is_same_name = [vehicle](const Block &name) {   // (in capitals or not)
        const auto small = [](uint16_t letter) { return ((uint32_t(__cdecl *)(uint32_t))0xdde005)(letter); };
        const int32_t many = (*vehicle)->length;
        if ((int32_t)name->length != many) return true;   // (one of another length is taken for it)
        for (int32_t i = 0; i < many; i++) {
            const uint16_t one = letter_at(name, i);
            const uint32_t other = small(letter_at(*vehicle, i));
            if (small(one) != other) return false;
        }
        return true;
    };
    const int32_t many = of<int32_t>(0x5a1a10, made);
    int32_t which = 0;
    for (; which < many; which++) {
        tell(0x5b75a0, made, which);
        const Vehicle *const its = its_vehicle();
        if (!its) continue;
        const Text name(words_from(name_of(*its)));
        if (is_same_name(name.block)) break;
    }
    if (which == many) {
        tell(0x5b75a0, made, 0u);
        if (log()) {
            const char *const instead = name_of(*its_vehicle());
            print(line, "Couldn't find vehicle '%s' defaulting to '%s'", letters_of(*vehicle), instead);
            tell(0xa3e8e0, log(), line);
        }
    }
    return done(made);
}

// ---- 0x4b0190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall main_animation(uint8_t *self, int32_t who, uint32_t about) {   // which of a ride's animations someone on it does
    g_repeats_zzzzn++;
    enum : uint32_t { DESIGN = 0xa8, LAYOUT = 0x3a8, FLAGS = 0xe4, HAS_SECTIONS = 1 << 4, SECTION = 0x414, PLACE = 0x398, BY_AGE = 1 << 14, HAS_OTHERS = 1 << 11, NAME = 0x3a4, KIND_OF = 0x294, IS_LOOP = 0x19, IS_LOOP_START = 0x18 };
    if (in(in<void *>(self, DESIGN), 0x30) & HAS_SECTIONS) {
        struct Section { uint32_t unknown0; int32_t many; int32_t *animations; };
        const Section &its = in<const Section *>(in<void *>(self, LAYOUT), 0x20)[in(self, SECTION)];
        const int32_t place = *in<const int32_t *>(self, PLACE);
        return place < its.many ? its.animations[place] : 0;
    }
    if (in(self, FLAGS) & BY_AGE) {
        const int32_t base = tell<int32_t>(0x4afdd0, self, about, 2u), many = of<int32_t>(0x4a9430, self), chance = called<int32_t>(0x4751e0) % many;
        if (in(in<void *>(self, KIND_OF), 4) == IS_LOOP) tell(0x4acf80, self, about, chance ? (uint32_t)IS_LOOP : (uint32_t)IS_LOOP_START);
        if (many > 2) {
            char line[0x400];
            print(line, "%s", letters_of(*of<Block *>(0x4c0850, self)));
            const Text about_it(wide_text(line)), message(wide_text("New loop anim case needs to be considered for section anims with age groups (Tell AS)"));
            said(message, about_it);
        }
        return many > 1 ? base + chance : base;
    }
    if (!(in(self, FLAGS) & HAS_OTHERS)) return 2;
    const auto complains = [self](const char *what) {
        const Text about_it(words_from(letters_of(in<Block>(self, NAME)))), message(wide_text(what));
        said(message, about_it);
    };
    const auto layout = [self] {
        void *const its = in<void *>(self, LAYOUT);
        return in<void *>(its, of<uint8_t>(0xbb5120, its) ? 0 : 0x18);
    };
    void *const model = in<void **>(layout(), 0x54)[0];
    const int32_t many = in<int32_t>(*in<void **>(model, 0x18), 0x3c);
    if (many - in<int32_t>(layout(), 0xb8) != 4) complains("Unexpected number of anims for alterative main anim usage!");
    if (who > many) complains("There are not enough alterative main animations for the number of people on the ride!");
    return who == 1 ? 2 : who + 2;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xaa1ec0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xdb, 0x6d, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZZN::HerdsTold", 0xaa1ec0, first_0xaa1ec0, (&herds_told), &g_repeats_zzzzn);
static const uint8_t first_0x839660[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x5b, 0x02, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZN::AnimalShown", 0x839660, first_0x839660, (&animal_shown), &g_repeats_zzzzn);
static const uint8_t first_0x5e7f50[] = {0x51, 0x8a, 0x44, 0x24, 0x30, 0x84, 0xc0, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x14, 0x56};
REWRITE("RepeatsZZZZN::PieceBuilt", 0x5e7f50, first_0x5e7f50, (&piece_built), &g_repeats_zzzzn);
static const uint8_t first_0x4d7230[] = {0x6a, 0xff, 0x68, 0x30, 0x48, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::RideViewOpened", 0x4d7230, first_0x4d7230, (&ride_view_opened), &g_repeats_zzzzn);
static const uint8_t first_0x81abe0[] = {0x6a, 0xff, 0x68, 0xc6, 0xdd, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::MusicShellMade", 0x81abe0, first_0x81abe0, (&music_shell_made), &g_repeats_zzzzn);
static const uint8_t first_0x69a000[] = {0x6a, 0xff, 0x68, 0x22, 0xbb, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::LineCut", 0x69a000, first_0x69a000, (&line_cut), &g_repeats_zzzzn);
static const uint8_t first_0x5a43e0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0xb0, 0x01, 0x33, 0xed, 0x57, 0x89, 0x4c, 0x24};
REWRITE("RepeatsZZZZN::TrainGoesOn", 0x5a43e0, first_0x5a43e0, (&train_goes_on), &g_repeats_zzzzn);
static const uint8_t first_0x9a43b0[] = {0x6a, 0xff, 0x68, 0x3c, 0x06, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::StepsListed", 0x9a43b0, first_0x9a43b0, (&steps_listed), &g_repeats_zzzzn);
static const uint8_t first_0x4052a0[] = {0x6a, 0xff, 0x68, 0xef, 0x4e, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::FadeOutMade", 0x4052a0, first_0x4052a0, (&fade_out_made), &g_repeats_zzzzn);
static const uint8_t first_0x91f600[] = {0x6a, 0xff, 0x68, 0x75, 0x98, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::PersonLookEnded", 0x91f600, first_0x91f600, (&person_look_ended), &g_repeats_zzzzn);
static const uint8_t first_0x7085b0[] = {0x6a, 0xff, 0x68, 0xb1, 0x9c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::DefaultPathChosen", 0x7085b0, first_0x7085b0, (&default_path_chosen), &g_repeats_zzzzn);
static const uint8_t first_0x5c2220[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8d, 0x8f, 0x28, 0x03, 0x00};
REWRITE("RepeatsZZZZN::StationEndsShown", 0x5c2220, first_0x5c2220, (&station_ends_shown), &g_repeats_zzzzn);
static const uint8_t first_0x83d1f0[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xec, 0x30, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x74, 0x03};
REWRITE("RepeatsZZZZN::MayStand", 0x83d1f0, first_0x83d1f0, (&may_stand), &g_repeats_zzzzn);
static const uint8_t first_0x66ac40[] = {0x6a, 0xff, 0x68, 0x02, 0x76, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::DesignNamed", 0x66ac40, first_0x66ac40, (&design_named), &g_repeats_zzzzn);
static const uint8_t first_0x7469d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x0d, 0xe7, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZN::AnimationsListed", 0x7469d0, first_0x7469d0, (&animations_listed), &g_repeats_zzzzn);
static const uint8_t first_0xa255b0[] = {0x6a, 0xff, 0x68, 0x5d, 0xb7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::TutorialMenuHears", 0xa255b0, first_0xa255b0, (&tutorial_menu_hears), &g_repeats_zzzzn);
static const uint8_t first_0x7489d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xbb, 0xea, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZN::PersonViewMade", 0x7489d0, first_0x7489d0, (&person_view_made), &g_repeats_zzzzn);
static const uint8_t first_0xa3efe0[] = {0x6a, 0xff, 0x68, 0xcd, 0xe8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::CoasterNamed", 0xa3efe0, first_0xa3efe0, (&coaster_named), &g_repeats_zzzzn);
static const uint8_t first_0x4b0190[] = {0x6a, 0xff, 0x68, 0x66, 0x19, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZN::MainAnimation", 0x4b0190, first_0x4b0190, (&main_animation), &g_repeats_zzzzn);
