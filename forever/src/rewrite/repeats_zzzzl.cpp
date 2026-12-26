// More of the same kind: animals written down in a log, a ride's stations looked over, people sat down, chairlift pieces chosen, paths
// marked, fireworks put to music, a card's states set.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzl;

enum : uint32_t { WORLD = 0x130625c, LAND = 0x1311650 };

void added_bytes(Block &text, const char *from) {   // (as they are counted first)
    uint32_t many = 0;
    while (from[many]) many++;
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = (uint8_t)from[i];
    to[i] = 0;
    text->length += many;
}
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
uint8_t *the_world() { return one_of<uint8_t>(WORLD, 0xd0, 0x7232c0); }
uint8_t *the_land() {   // (flat, when it is made only now)
    enum : uint32_t { SIDE = 90 };
    if (!at<uint8_t *>(LAND)) {
        one_of(LAND, 0x98, 0x8d63a0);
        tell(0x8d41b0, at<void *>(LAND), (uint32_t)SIDE, (uint32_t)SIDE);
    }
    uint8_t *const land = at<uint8_t *>(LAND);
    made_known(land);
    return land;
}
uint32_t next_place(uint32_t which, int32_t by) { return (uint32_t)((int32_t)(which + by) % 4); }

// ---- 0xb38740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_noted(uint8_t *self, Block what) {   // what one did, with the time and its name, in a log
    g_repeats_zzzzl++;
    enum : uint32_t { LOG = 0x13ce950, NAMED = 0xb8, CLOCK = 0x1106c54, TIME = 0x48, MOST_NAME = 0x50, MOST_SAID = 0x400 };
    Text said(what);
    if (!self) return;
    if (!at<void *>(LOG)) at<void *>(LOG) = ((void *(__cdecl *)(const char *, const char *))0xddd64e)("AnimalLog.txt", "wt");
    if (!at<void *>(LOG)) return;
    const auto in_bytes = [](Block &text, char *to, uint32_t most) {
        uint32_t i = 0;
        for (; i < text->length && i < most - 1; i++) to[i] = (char)own_letter(text, i);
        to[i] = 0;
    };
    Text name;
    ask(self + NAMED, 0, &name);
    char its_name[MOST_NAME], letters[MOST_SAID];
    in_bytes(name.block, its_name, MOST_NAME);
    in_bytes(said.block, letters, MOST_SAID);
    void *const clock = at<void *>(CLOCK) ? at<void *>(CLOCK) : called<void *>(0x444090);
    ((int(__cdecl *)(void *, const char *, ...))0xddd594)(at<void *>(LOG), "%4.2f: %12s: %s\n", (double)in<float>(clock, TIME), its_name, letters);
    ((int(__cdecl *)(void *))0xdddedc)(at<void *>(LOG));
}

// ---- 0xb719b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shown_one_forgotten(uint8_t *self, void *which) {   // wherever it is among those kept
    g_repeats_zzzzl++;
    enum : uint32_t { ALL = 0xb0, MANY = 0xb4, SHOWN = 0x13ce714 };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (in<Reference *>(self, ALL)[i].its<SHOWN>() != which) continue;
        in<Reference *>(self, ALL)[i].let_go();
        kept_where(0xf98100, nullptr, 0xb153b0, [self, i] { return &in<Reference *>(self, ALL)[i]; });
    }
}

// ---- 0x92d2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall looked_at_ended(uint8_t *self) {
    g_repeats_zzzzl++;
    enum : uint32_t { TOLD = 0x6c, LIBRARY = 0x84, ONLY = 0x133a174 };
    static const uint32_t TABLES[][2] = {{0, 0xf7d944}, {4, 0xf7d940}, {0x40, 0xf7d974}, {0x48, 0xf7d960}, {0x58, 0xf7d93c}, {0x5c, 0xf7d930}, {0x64, 0xf7d92c}};
    tables_set(self, TABLES);
    for (;;) {
        Node *const node = in<Node *>(self, TOLD);
        if (!node->next) break;
        if (void *const value = node->value) {
            reference_ended((uint32_t *)value);
            destroyed(value);
        }
        unlink(node);
        destroyed(node);
    }
    {
        const FilesHeld held;
        for (uint32_t place = 0; place < 2; place++) {
            Source none;
            void *const its = of<void *>(0xbd9ad0, &none);
            looks_in(self + LIBRARY, place, its);
        }
    }
    if (at<void *>(ONLY) == self) at<void *>(ONLY) = nullptr;
    freed_at(self, 0x368);
    freed_at(self, 0x350);
    for (uint32_t offset = 0x180; offset >= 0xbc; offset -= sizeof(Found)) of(0xbd1880, self + offset);
    of(0xbd99e0, self + LIBRARY);
    of(0x8fb110, self + 0x5c);
    of(0x946f80, self + 0x48);
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}

// ---- 0x4ee130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall stations_looked_over(uint8_t *self) {   // a message when one of them has no way in, or no way out
    g_repeats_zzzzl++;
    enum : uint32_t { TRACK = 0x5cc, TESTED = 0x5d4, OWNER = 0x5c8, IS_OPEN = 0x13c, MANY = 0x138, STATION = 0x532e30, NO_WAY_IN = 0x661ab0, NO_WAY_OUT = 0x661b80 };
    const auto track = [self] { return in<void *>(self, TRACK); };
    if (!track() || ask<uint8_t>(track(), IS_OPEN)) return;
    if (!in(self, TESTED) || !of<uint8_t>(0x5d9720, in<void *>(self, TESTED))) return;
    static const uint32_t LACKS[][2] = {{0x558f80, NO_WAY_IN}, {0x559040, NO_WAY_OUT}};
    for (const auto &lack : LACKS) {
        const auto many = [&track] { return ask<int32_t>(track(), MANY); };
        int32_t i = 0;
        while (i < many() && of(lack[0], tell<void *>(STATION, track(), i))) i++;
        if (i >= many()) continue;
        if (void *const room = memory(0x344)) tell(0x638790, room, 0u, track());
        if (void *const room = memory(0xf0)) tell(lack[1], room, 0u, in(self, OWNER));
        return;
    }
}

// ---- 0x677f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall group_window_opened(uint8_t *self, uint32_t which) {   // the one there is, or a new one named for the group
    g_repeats_zzzzl++;
    enum : uint32_t { GROUPS = 0x1106e38, THEIR_NAMES = 0x84c, WINDOWS = 0xf0, ITS_GROUP = 0x130, GROUP_WINDOW = 0x12f81a8, SCOPE = 0x12f81ac, OWNER = 0x10c, COMES_UP = 0xf4, IS_DONE = 0xe4, IS_CHILD = 6 };
    uint8_t *const names = at<uint8_t *>(GROUPS) + THEIR_NAMES;
    if (tell<int32_t>(0x45ef10, names, which, 2u) < 0) return;
    Text name;
    tell(0x672380, names, &name, which);
    uint8_t *window = nullptr;
    for (const Node *node = &in<Node>(self, WINDOWS); node;) {
        uint8_t *const its = node->value ? part_in(node->value, GROUP_WINDOW) : nullptr;
        if (its && in(its, ITS_GROUP) == which) {
            window = its;
            break;
        }
        node = node->next;
        if (!node->next) break;
    }
    if (!window) {
        if (void *const room = memory(0x134)) {
            const Block its_name = name.shared();
            Text area, title;
            joined("Group_Containing_", &area.block, name.block);
            const void *const says = tell<const void *>(0x6a39d0, &title, &area, self, at(SCOPE));
            window = tell<uint8_t *>(0x6755a0, room, 0u, says, its_name, 0u, self, which);
            let_go(title.handed_over());
        }
        if (window) {
            tell(0x6728b0, window, self + WINDOWS);
            tell(0x6b1330, window, (uint32_t)IS_CHILD, in(self, OWNER));
            ask(window, COMES_UP);
        }
    }
    struct { uint32_t table; void *window, *from; } news = {0xf4f978, window, self};
    if (window) tell(0x87f320, called<void *>(0x8839b0), &news);
    ask(window, COMES_UP);
    ask(self, IS_DONE);
}

// ---- 0x6dc5a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall scenery_shop_named(uint8_t *self, Block *to) {   // "its kind: its name"
    g_repeats_zzzzl++;
    enum : uint32_t { KINDS = 0x130601c, WHICH = 0x70 };
    Text says(no_wide_text());
    {
        Text kind;
        added(says.block, *tell<Block *>(0x6dc430, &at(KINDS), &kind));
    }
    added_bytes(says.block, ": ");
    {
        Text name;
        added(says.block, *((Block *(__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&name.block, in(self, WHICH), 0));
    }
    *to = says.shared();
    return to;
}

// ---- 0x572320 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall riders_shown_how(uint8_t *self, uint8_t *who) {   // each of a train's seats told what the one it is about does
    g_repeats_zzzzl++;
    enum : uint32_t { TRAIN_AT = 0x40, MOOD = 0xe8, OFTEN = 0xf29640, HEARS = 0xe0, SITS = 0x50, SAYS = 0x28 };
    uint8_t *const train = self - TRAIN_AT;
    for (int32_t i = 0; i < of<int32_t>(0x5636a0, train); i++) {
        void *const seat = tell<void *>(0x56a0c0, train, i);
        if (!seat) continue;
        uint8_t *const its = of<uint8_t *>(0x4d1840, seat);
        if (!its) continue;
        struct Told { uint8_t *who; uint32_t what; bool is_plain; } told = {who, SITS, true};
        if (in(who, MOOD) && !(called<float>(0x475180) < at<const float>(OFTEN))) {
            const uint32_t mood = in(who, MOOD);
            told.what = mood <= 3 ? SITS + mood : SITS;
            told.is_plain = false;
        }
        call_in_place(in(in<void *>(its, 0), HEARS), its, 4 + 2 * 0x14, [](uint8_t *area, void *context) {
            const Told &news = *(const Told *)context;
            uint32_t *const about = (uint32_t *)(area + 4), *const none = (uint32_t *)(area + 0x18);
            if (news.is_plain) in_place::reference_null(none);
            else of(0x42e030, none);
            void *const placed = of<void *>(0x833850, news.who);
            if (news.is_plain) in_place::reference_to(about, placed);
            else tell(0x40f6e0, about, placed);
            in(area, 0) = news.what;
        }, &told);
    }
}

// ---- 0x9db8f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall menu_button_named(uint8_t *self, Block *to) {   // what a click does now
    g_repeats_zzzzl++;
    enum : uint32_t { CANCELS = 0x12c, CHOOSES = 0x128, IS_SHOWN = 1 << 5, FLAGS = 0x94, STARTED = 0xf0, CHOSEN = 0x104, ITS_FILE = 0x278, PAGE = 0x130, ATTRACTIONS = 2, NEW_NAME = 0x12fed48, OLD_NAME = 0x12ffc7c };
    const auto is_shown = [self](uint32_t which) { return (in(in<void *>(self, which), FLAGS) & IS_SHOWN) != 0; };
    const auto has_file = [self](uint32_t which) { return in(in<void *>(self, which), ITS_FILE) != 0; };
    if (is_shown(CANCELS)) *to = words_of(GameTextRef("SMB_Label_Cancel"));
    else if (!is_shown(CHOOSES)) *to = wide_text("");
    else if (!has_file(STARTED)) *to = wide_or_none(at<const uint16_t *>(NEW_NAME));
    else if (in(self, PAGE) == ATTRACTIONS && !has_file(CHOSEN)) *to = words_of(GameTextRef("Campaign_Select_Attraction"));
    else *to = wide_or_none(at<const uint16_t *>(OLD_NAME));
    return to;
}

// ---- 0x6fcf50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall target_named(uint8_t *self, Block *to) {   // what a message is about, by its kind
    g_repeats_zzzzl++;
    enum : uint32_t { ABOUT = 4, OBJECT = 0xc, KIND = 0x14, X = 0x88, Z = 0x89, DESIGN = 0x9c, DESIGN_NAME = 0x78 };
    enum Kind : uint32_t { RIDES = 1, A_TILE = 2, THE_PARK = 5, NO_ONE = 6, A_SHOP = 7, LAST = 9 };
    enum : uint32_t { TILE_NAME = 0x1304500, NO_ONES_NAME = 0x12f9dc0, PARKS_NAME = 0x12fe450, NOTHINGS_NAME = 0x13010d4 };
    const auto found = [self](uint32_t by) -> uint8_t * {
        void *const its = in<void *>(in<void *>(self, ABOUT), OBJECT);
        return its ? of<uint8_t *>(by, its) : nullptr;
    };
    const uint16_t *name = at<const uint16_t *>(NOTHINGS_NAME);
    switch (const uint32_t kind = in(self, KIND)) {
        case A_TILE:
            if (const uint8_t *const tile = found(0x6fc810)) {
                char place[0x38];
                print(place, " %d,%d", (uint32_t)tile[X], (uint32_t)tile[Z]);
                const Text start(wide_or_none(at<const uint16_t *>(TILE_NAME)));
                joined(start.block, to, place);
                return to;
            }
            break;
        case THE_PARK: name = at<const uint16_t *>(PARKS_NAME); break;
        case NO_ONE: name = at<const uint16_t *>(NO_ONES_NAME); break;
        case A_SHOP:
            if (uint8_t *const shop = found(0x41b040)) name = in<const uint16_t *>(in<void *>(shop, DESIGN), DESIGN_NAME);
            break;
        default:
            if (kind < RIDES || kind > LAST) break;
            if (uint8_t *const ride = found(0x483f00)) {
                *to = *of<Block *>(0x4c0850, ride);
                (*to)->holders++;
                return to;
            }
    }
    *to = wide_or_none(name);
    return to;
}

// ---- 0x8181b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Joint {   // a piece of path and which of its sides
    uint32_t words[7];
    int32_t which;
};
static_assert(sizeof(Joint) == 0x20);
void __thiscall edge_seen(uint8_t *self, Joint one, uint8_t *sides, Joint other, uint32_t side) {   // from the start both ways round, until all are seen
    g_repeats_zzzzl++;
    enum : uint32_t { LEFT = 0x70, OWNER = 0x48, FIRST = 0x74, SECOND = 0x94, MANY = 0x6c, PATH = 0x130b530, TABLE = 0xf75b08 };
    const auto goes_on = [self, sides](uint32_t to, uint32_t how, uint32_t is_back) { tell(0x817420, self, sides, to, how, is_back); };
    int32_t &left = in<int32_t>(self, LEFT);
    if (left == 1) {
        struct { uint32_t words[5]; void *object; uint8_t is_known; int32_t which; } none;
        in_place::reference_to(none.words, nullptr);
        none.words[0] = TABLE, none.object = nullptr, none.is_known = 1, none.which = -1;
        uint8_t *const its = sides + side * sizeof(Joint);
        if (tell<uint8_t>(0x815230, its, side, &none)) tell(0x8151c0, its, side, self, 0u);
        else {
            goes_on(next_place(side, 1), 1, 0);
            goes_on(next_place(side, 3), 3, 1);
            left = -in<int32_t>(reference(self, OWNER).its<PATH>(), MANY);
        }
        of(0x40f730, &none);
    } else if (!++left) ask(self, 0, 1u);
    else {
        uint32_t to = side, how = 0;
        bool is_back = true;
        if (tell<uint8_t>(0x8152a0, &other, self + FIRST)) to = next_place(side, 1), how = 3;
        else if (tell<uint8_t>(0x8152a0, &other, self + SECOND)) to = next_place(side, 3), how = 1, is_back = false;
        goes_on(to, how, is_back);
    }
    of(0x40f730, &one);
    of(0x40f730, &other);
}

// ---- 0x708f50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall thing_joins_path(uint8_t *self) {   // a path is laid under it when there is none
    g_repeats_zzzzl++;
    enum : uint32_t { PLACE = 0x120, WAY = 0xac, OF_QUEUE = 0xe8, TILES = 0x54, PATHS = 0x13063d8 };
    {
        const uint8_t *const placed = of<const uint8_t *>(0x833850, self);
        const float place[3] = {in<const float>((void *)placed, PLACE), in<const float>((void *)placed, PLACE + 4), in<const float>((void *)placed, PLACE + 8)};
        if (tell(0x71b370, the_world(), place, 0u)) {
            of(0x8338a0, self);
            return;
        }
    }
    uint8_t *const its = of<uint8_t *>(0x833850, self);
    const uint32_t x = in(its, PLACE), z = in(its, PLACE + 8);
    uint32_t tile_x, tile_z;
    tell(0x8bcc90, in<void *>(the_land(), TILES), x, z, &tile_x, &tile_z);
    static const uint8_t WAYS[] = {2, 1, 3, 0};
    const uint32_t turned = in(its, WAY);
    const uint32_t way = turned < 4 ? WAYS[turned] : z & 0xff;
    const auto path = [] {   // the kind that is laid
        if (!at<void *>(PATHS)) at<void *>(PATHS) = made_in(0xc, 0x7321c0);
        return of<void *>(0x730b30, at<void *>(PATHS));
    };
    uint32_t kind[5];
    if (!in(its, OF_QUEUE)) {
        in_place::reference_to(kind, path());
        tell(0x720e10, the_world(), tile_x, tile_z, kind, way, 0u, 0u);
    } else {
        const uint32_t queue = of(0x827930, its);
        in_place::reference_to(kind, path());
        tell(0x71e430, the_world(), tile_x, tile_z, kind, 0u, way, queue, 0u);
    }
    of(0x40f730, kind);
    of(0x8338a0, self);
}

// ---- 0x5dad90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_joined(uint8_t *self, uint32_t from, void *one, void *other_one, uint8_t *train, uint32_t a, uint32_t b, uint32_t c) {   // by each piece that fits both, the usual ones first
    g_repeats_zzzzl++;
    enum : uint32_t { OF_RIDE = 0x50, KIND_AT = 0x40, ITS_KIND = 0x94, PIECE_KIND = 8, FLAGS = 0x18, IS_NEWER = 1 << 22, VERSION = 0xe4, LIFTS = 0x170, ENDS = 0x16c, IS_SPECIAL = 1 << 2, IS_ALLOWED = 1 << 1, SHAPE = 0x10, FIRST_LEFT_OUT = 0x5b, LAST_LEFT_OUT = 0x5f, RULES = 0x6f4 };
    const auto newer = [](void *kind, uint32_t offset) { return in(kind, FLAGS) & IS_NEWER && in<int32_t>(kind, VERSION) >= 3 ? in(kind, offset) : 0; };
    const auto ride = [self] { return reference(self, OF_RIDE).its<RIDE>(); };
    int32_t first, last;
    tell(0x59d8c0, of<void *>(0x5d48d0, self), &first, &last);
    for (int32_t i = first; i <= last; i++) {
        uint8_t *const piece = tell<uint8_t *>(0x59a550, ride(), i);
        const auto kind = [piece] { return in<void *>(piece, PIECE_KIND); };
        const bool lifts = newer(ask<void *>(train + KIND_AT, ITS_KIND), LIFTS) != 0;
        if (lifts != (newer(kind(), LIFTS) != 0)) continue;
        for (uint32_t is_other_way = 0; is_other_way < 2; is_other_way++) {
            if (is_other_way && in(kind(), FLAGS) & IS_SPECIAL) {
                const uint32_t shape = in(kind(), SHAPE);
                if (shape >= FIRST_LEFT_OUT && shape <= LAST_LEFT_OUT) break;
                if (!(in(kind(), FLAGS) & IS_ALLOWED)) break;
                if (!tell<uint8_t>(0xbb4190, in<void *>(of<void *>(0x59acc0, ride()), RULES), 2u)) break;
            }
            uint32_t ends = newer(kind(), ENDS);
            if (is_other_way) ends = of(0xbc60c0, (void *)(uintptr_t)ends);
            const bool fits_one = of(0xbc6ec0, one) == ends, fits_other = of(0xbc6ec0, other_one) == ends;
            if (!fits_one || !fits_other) continue;
            for (uint32_t turned = 0; turned < 4; turned++)
                if (!tell<uint8_t>(0x5d8610, self, one, other_one, piece, turned, is_other_way, a, b, from, c)) return;
        }
    }
}

// ---- 0x97dc80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall chosen_one_shown(uint8_t *self) {   // its name, picture and what it is, or nothing
    g_repeats_zzzzl++;
    enum : uint32_t { CHOSEN = 0xd8, ITS_THING = 0xf8, NAME = 0x128, ABOUT = 0x12c, PICTURE = 0x130, SAYS = 0x114, OBJECT = 0x48, WHICH = 0x44, PICTURED = 0x12f0020 };
    const auto each = [self](uint32_t function) {
        for (uint32_t offset = NAME; offset <= PICTURE; offset += 4) of(function, in<void *>(self, offset));
    };
    if (!in(self, CHOSEN)) return each(0x6b0990);
    each(0x6afc20);
    uint8_t *const its = in<uint8_t *>(in<void *>(self, CHOSEN), ITS_THING);
    void *const object = in<void *>(its, OBJECT);
    if (uint8_t *const pictured = object ? part_in(object, PICTURED) : nullptr)
        if (ask(pictured, 0xc, 0u)) {
            const uint32_t picture = ask(pictured, 0xc, 0u);
            tell(0x6b01e0, in<void *>(self, PICTURE), picture, 1u);
        }
    {
        Text name;
        const uint32_t says = ask(its, 8, &name);
        tell(0x41bea0, in<void *>(self, NAME), says);
    }
    Found found;
    const uint16_t *const words = in<const uint16_t *>(((void *(__fastcall *)(Found *, uint32_t))0x984ec0)(&found, in(its, WHICH)), 8);
    const Text about(wide_or_none(words));
    text_shared(in<Block>(in<void *>(self, ABOUT), SAYS), about.block);
}

// ---- 0x761610 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall patterns_set(uint8_t *self, Block first, uint8_t is_first_lit, Block second, uint8_t is_second_lit) {   // the two that a flat thing shows
    g_repeats_zzzzl++;
    enum : uint32_t { ALL = 0x13070cc, IS_KNOWN = 0x2c, SHOWN = 0xa4, KEPT = 0x124, FROM = 3, PATTERN = 0x13070dc, ARE_LIT = 0xc3 };
    Text one(first), two(second);
    if (!at<void *>(ALL)) made_in(0x6c, 0x7be2f0);
    void *const all = at<void *>(ALL);
    void *patterns[2];
    for (uint32_t i = 0; i < 2; i++) {
        Text name((i ? two : one).shared());
        patterns[i] = tell<void *>(0x7bbde0, all, letters_of(name.block));
    }
    if (self[IS_KNOWN] & 1)
        for (uint32_t i = 0; i < 2; i++) {
            const uint32_t place = FROM + i;
            uint32_t &shown = in<uint32_t[]>(self, SHOWN)[place];
            if (shown) tell(0x7bc060, all, part_of(self + KEPT + 4 + place * 0x14, PATTERN));
            Found found;
            shown = in(tell<void *>(0x7bd4a0, all, &found, patterns[i]), 8);
        }
    for (uint32_t i = 0; i < 2; i++) {
        uint8_t *const kept = self + KEPT + (FROM + i) * 0x14;
        forget(kept);
        refer(kept, of<uint8_t *>(0x805700, patterns[i]));
    }
    self[ARE_LIT] = is_first_lit;
    self[ARE_LIT + 1] = is_second_lit;
    let_go(one.handed_over());
    let_go(two.handed_over());
}

// ---- 0x833d30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall setting_put_back(uint8_t *self) {   // as the kind's own settings have it, by its name
    g_repeats_zzzzl++;
    enum : uint32_t { KIND = 0x44, SETTINGS = 0x9c, MANY = 0x68, ALL = 0x6c, ITS_NAME = 0x1c, TAKES = 0x20 };
    struct Setting { const char *name, *value; };
    const auto words_from = [](const char *letters) { return letters ? wide_text(letters) : no_wide_text(); };
    made_known(part_of(self + KIND, ATTRACTION));
    Text name;
    ask(self, ITS_NAME, &name);
    uint8_t *const settings = in<uint8_t *>(part_of(self + KIND, ATTRACTION), SETTINGS);
    if (!settings) {
        ask(self, 0, 1u);
        return;
    }
    for (int32_t i = 0; i < in<int32_t>(settings, MANY); i++) {
        const Setting &setting = in<const Setting *>(settings, ALL)[i];
        const Text its_name(words_from(setting.name));
        uint8_t compares = 0;
        if (tell(0xcd5640, &compares, &its_name, &name)) continue;
        const Text value(words_from(setting.value));
        ask(self, TAKES, &value);
        break;
    }
}

// ---- 0x641e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl paths_marked() {   // where nothing may be built on the land, and who is told
    g_repeats_zzzzl++;
    struct Marks {   // an effect on many tiles
        uint32_t words[10], room[0x40];
        ~Marks() { of(0x4882d0, this); }
    };
    static_assert(sizeof(Marks) == 0x128);
    struct ThingMarks {   // and what it is shown by
        Marks marks;
        uint32_t shown[0x40][5];
        ~ThingMarks() { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(shown, 0x14, 0x40, 0x40f730); }
    };
    enum : uint32_t { WAYS = 0x12f4634, MAP = 0x54, TILES = 0x24, TILE_SIZE = 0x18, IS_BUILT = 0x12, NOT_HERE = 1 << 3, MESSAGES = 0x1305dd8, NEWS = 0x18 };
    called<void>(0x6c21f0);
    ThingMarks things;
    tell(0x641750, &things, 0x200000cu, 0xau, 0u, 0u);
    ThingMarks others;
    tell(0x641950, &others, 0xcu, 0u, 0u, 0u);
    Marks marks;
    const uint32_t from[2] = {0xc, 0}, to[2] = {8, 0};
    tell(0x488290, &marks, 0x40u, marks.room, from, to);
    marks.words[0] = 0xf4994c;
    const uint8_t *const map = in<const uint8_t *>(the_land(), MAP);
    if (!at<void *>(WAYS)) at<void *>(WAYS) = made_in(0x24, 0x48a400);
    void *const ways = at<void *>(WAYS);
    const int32_t wide = map[4], deep = map[5];
    for (int32_t z = 0; z < deep; z++)
        for (int32_t x = 0; x < wide; x++) {
            const uint8_t *const tile = in<const uint8_t *>((void *)map, TILES) + (map[4] * (z & 0xff) + (x & 0xff)) * TILE_SIZE;
            if (!(tile[IS_BUILT] & NOT_HERE)) continue;
            tell(0x48c620, ways, x, z, &things);
            tell(0x48c620, ways, x, z, &marks);
        }
    void *const player = of<void *>(0xba3030, called<void *>(0x491140));
    const auto messages = [] { return at<void *>(MESSAGES) ? at<void *>(MESSAGES) : called<void *>(0x6c1da0); };
    if (tell<uint8_t>(0x6bce00, messages(), player, (uint32_t)NEWS, 0u, 0u)) {
        of(0xba2fb0, called<void *>(0x491140));
        of(0x6c33c0, player);
    } else of(0x6bdf10, messages());
    called<void>(0x6c3570);
}

// ---- 0x98e070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall music_let_go(uint8_t *self) {   // of a firework show; a message when it can not be gone through
    g_repeats_zzzzl++;
    enum : uint32_t { IS_STOPPED = 0xfc, IS_PLAYED = 0x80, SHOWN = 0xd0, MUSIC = 0x114, SOUND = 0x10, IS_ENDING = 0x4c, IS_HEARD = 0x41, LINE_AT = 0x94, IS_MOVED = 0x11c, TIME = 0x100, IS_TOLD = 0x90, PLACE = 0x40 };
    const auto music = [self] { return in<uint8_t *>(self, MUSIC); };
    const auto sound = [&music] { return in<void *>(music(), SOUND); };
    const auto goes_to_time = [&] { tell(0x4767d0, sound(), in(self, TIME)); };
    self[IS_STOPPED] = 1;
    self[IS_PLAYED] = 0;
    kept_anew(self + SHOWN, 0xf7ff20, nullptr, 0x98a6e0);
    if (music() && music()[IS_ENDING]) {
        of(0x475ba0, sound());
        uint8_t *const its = music();
        tell(0x53dcc0, called<void *>(0x5435a0), its);
        in(self, MUSIC) = 0;
    }
    if (music()) {
        if (void *const line = in<void *>(self, LINE_AT))
            if (self[IS_MOVED]) {
                self[IS_MOVED] = 0;
                tell(0x99c800, line, 0u);
            }
        tell(0x475cb0, sound(), 1u);
        goes_to_time();
        music()[IS_HEARD] = 0;
    } else {
        of(0x9891e0, self);
        if (music()) goes_to_time();
    }
    if (music() && !self[IS_TOLD] && !of<uint8_t>(0x4756d0, sound())) {
        self[IS_TOLD] = 1;
        box_says(new_box(0x31a219), "Fireworks_MixMaster_MusicNoScrub");
    }
    if (music() && in(self, LINE_AT)) tell(0x476320, sound(), self + PLACE);
}

// ---- 0x9bcb60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall folder_opened(uint8_t *self, Block *path) {   // and shown by what is after the game's own folder
    g_repeats_zzzzl++;
    enum : uint32_t { ONE = 8, OTHER = 0xc, WINDOW = 0x60, PAGE = 0xcc, SAYS = 0xdc, SOUNDS = 0x1341408 };
    const auto window = [self] { return in<uint8_t *>(self, WINDOW); };
    of(0x6b0990, in<void *>(self, ONE));
    of(0x6b0990, in<void *>(self, OTHER));
    void *page = in<void *>(window(), PAGE);
    tell(0x9d5510, window(), 0u);
    tell(0x9c7a10, page, 1u);
    call_in_place(0x804d50, path, 0x14, [](uint8_t *area, void *context) { in_place::reference_to((uint32_t *)area, *(void **)context); }, &page);
    tell(0x9d5510, window(), page);
    const char *const letters = letters_of(*path), *const start = called<const char *>(0xc03a80);
    const auto small = [](char letter) { return ((int(__cdecl *)(int))0xdde005)(letter); };
    const auto is_slash = [](char letter) { return letter == '\\' || letter == '/'; };
    uint32_t same = 0;
    for (; start[same]; same++) {
        const int one = small(letters[same]);
        if (one != small(start[same]) && !(is_slash(letters[same]) && is_slash(start[same]))) break;
    }
    if (start[same]) same = 0;
    if (in(window(), SAYS)) {
        const auto says = [&window](const char *what) {
            const Text its(wide_text(what));
            tell(0x9c5fb0, in<void *>(window(), SAYS), &its);
        };
        says(letters + same);
        says("*!*!*");
    }
    tell(0x9b0890, at<void *>(SOUNDS), 1u, 0u);
}

// ---- 0xc93570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { CARD_AT = 0x24c, SETS_STATE = 0xe4 };
template <class... A> void card_told(uint8_t *self, uint32_t slot, A... a) {
    void *const card = in<void *>(self, CARD_AT);
    ((uint32_t(__stdcall *)(void *, A...))in(in<void *>(card, 0), slot))(card, a...);
}
void __thiscall textures_as_at_first(uint8_t *self, uint32_t how) {
    g_repeats_zzzzl++;
    enum : uint32_t { SETS_TEXTURE = 0x104, SETS_STAGE = 0x10c, SETS_SAMPLER = 0x114, STAGES = 8, SAMPLERS = 16, STATES = 0x226c };
    struct Sampler { uint32_t texture; uint8_t across, down, big, small, between, unknown9[3]; };
    static_assert(sizeof(Sampler) == 0xc);
    tell(0xc056c0, self, how);
    static const uint16_t NONE[] = {0x1cac, 0x1cb0, 0x1cb4, 0x2128, 0x212c, 0x2130, 0x2140, 0x2144, 0x2148}, NOT_KNOWN[] = {0x1ca0, 0x1ca4, 0x1ca8, 0x1cb8, 0x1cbc, 0x1cc0, 0x1cc4};
    in<void *>(self, 0x2134) = self + 0x6f8;
    in<void *>(self, 0x2138) = self + 0x740;
    in<void *>(self, 0x213c) = self + 0x1810;
    for (const uint32_t offset : NONE) in(self, offset) = 0;
    for (const uint32_t offset : NOT_KNOWN) in(self, offset) = ~0u;
    for (uint32_t i = 0; i < 16; i++) in(self, 0x214c + i * 4) = 0;
    static const uint8_t SAMPLED[][2] = {{1, 1}, {2, 1}, {6, 2}, {5, 2}, {7, 2}, {9, 0}, {8, 0}};
    for (uint32_t i = 0; i < SAMPLERS; i++) {
        in<Sampler>(self, 0x21ac + i * sizeof(Sampler)) = {0, 1, 1, 2, 2, 2, {0, 0, 0}};
        card_told(self, SETS_TEXTURE, i, 0u);
        for (const auto &its : SAMPLED) card_told(self, SETS_SAMPLER, i, (uint32_t)its[0], (uint32_t)its[1]);
        if (i < STAGES) card_told(self, SETS_STAGE, i, 0x18u, 0u);
    }
    static const uint8_t DRAWS[][2] = {{0x16, 1}, {0x1b, 0}, {0x13, 2}, {0x14, 2}, {0xf, 0}, {0x19, 8}, {0x18, 0}, {7, 0}, {0x17, 8}, {0xe, 0}};   // {state, its value}
    in(self, STATES) = 0;
    for (uint32_t i = 0; i < 10; i++) in(self, STATES + 4 + i * 4) = DRAWS[i][1];
    for (uint32_t i = 0; i < 10; i++) card_told(self, SETS_STATE, (uint32_t)DRAWS[i][0], in(self, STATES + 4 + i * 4));
}

// ---- 0xc056c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall states_as_at_first(uint8_t *self, uint32_t) {   // fog and stencil; and the game's own pointer in place of the system's
    g_repeats_zzzzl++;
    enum : uint32_t { STATES = 0x404, SHOWS_POINTER = 0xf26400, SETS_POINTER = 0xf26378, HAS_OWN = 0x3a0 };
    static const struct { uint32_t state; int32_t value; } ALL[] = {{0x1c, 0}, {0x88, 1}, {0x8b, 0}, {0x9a, 0}, {8, 3}, {0x8e, 1}, {0x8f, 0}, {0xa8, 0xf}, {0xe, 0}, {0x34, 0}, {0x35, 1}, {0x36, 1}, {0x37, 1}, {0x38, 8}, {0x39, 0}, {0x3a, -1}, {0x3b, -1}};
    static const uint8_t ORDER[] = {0, 2, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    in(self, 0x3c8) = in(self, 0x3cc) = in(self, 0x400) = 0;
    for (const uint32_t i : ORDER) {
        in<int32_t>(self, STATES + i * 4) = ALL[i].value;
        card_told(self, SETS_STATE, ALL[i].state, ALL[i].value);
    }
    for (uint32_t i = 0; i < 12; i++) in(self, 0x3d0 + i * 4) = 0;
    in(self, 0x4c0) = 0;
    static const uint32_t PARTS[] = {0xbfa8e0, 0xc2f250, 0xbfc7b0, 0xc5c180};
    for (uint32_t i = 0; i < 4; i++) of(PARTS[i], in<void *>(self, 0x464 + i * 4));
    if (!in(self, HAS_OWN)) {
        const auto shows = [](int is_shown) { return at<int(__stdcall *)(int)>(SHOWS_POINTER)(is_shown); };
        int many;
        do many = shows(0); while (many > 0);
        if (many < 0)
            while (shows(1) < 0) {}
        at<void *(__stdcall *)(void *)>(SETS_POINTER)(called<void *>(0xc08130));
    }
    ask(self, 0xc8, in(self, 0x454));
}

// ---- 0x977a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall still_ones_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // many small things that look alike, joined into one
    g_repeats_zzzzl++;
    enum : uint32_t { SETTINGS = 0x12f018c, CARD = 0x24, HAS_BIAS = 2, SET_STATE = 0xa4, BIAS = 5, FRAME = 0x14002e8, LOOK = 0x14, POINTS = 0x44, CORNERS = 0x48, SHADER = 0x4c };
    struct Look {
        uint32_t skin, bones, is[3], texture;
        uint8_t is_clear, unknown19[3];
        uint32_t how, drawn_by, unknown24, is2[2];
        bool operator==(const Look &other) const {
            return skin == other.skin && bones == other.bones && is[0] == other.is[0] && is[1] == other.is[1] && is[2] == other.is[2] && texture == other.texture && is_clear == other.is_clear && how == other.how && drawn_by == other.drawn_by && is2[0] == other.is2[0] && is2[1] == other.is2[1];
        }
        void none() {
            skin = bones = is[0] = is[1] = is[2] = how = 0;
            is_clear = 0;
            texture = is2[0] = is2[1] = ~0u;
            drawn_by = 3;
        }
    };
    static_assert(sizeof(Look) == 0x30);
    struct Mesh { uint32_t unknown0, skin, bones, unknownc[2], drawn_by; int32_t points, corners; };
    const auto biased = [](uint32_t how) {
        if (in<uint8_t *>(at<void *>(SETTINGS), CARD)[HAS_BIAS]) ask(at<void *>(SCREEN), SET_STATE, (uint32_t)BIAS, how);
    };
    biased(2);
    in(self, 0xc) = at(FRAME);
    not_moved();
    Look &shown = in<Look>(self, LOOK), look;
    shown.none();
    look.none();
    in(self, SHADER) = 0;
    int32_t &points = in<int32_t>(self, POINTS), &corners = in<int32_t>(self, CORNERS);
    points = corners = 0;
    Meshes meshes = {self - 4, all, 0, 0};
    const auto draws = [self, &shown](uint8_t *const *from, int32_t count) { tell(0x977370, self - 4, from, count, (uint32_t)shown.is_clear); };
    for (; meshes.i < many; meshes.i++) {
        uint8_t *const one = all[meshes.i];
        const Mesh &mesh = *in<const Mesh *>(one, 0x24);
        look.skin = mesh.skin;
        look.bones = mesh.bones;
        for (uint32_t k = 0; k < 3; k++) look.is[k] = in(one, 0x28 + k * 4);
        look.texture = in(one, 0x34);
        look.is_clear = one[0x38];
        look.how = in(one, 0x40);
        look.drawn_by = mesh.drawn_by;
        look.is2[0] = in(one, 0x48);
        look.is2[1] = in(one, 0x4c);
        const int32_t its_points = mesh.points, its_corners = mesh.corners;
        if (its_points + points <= MOST_POINTS && its_corners + corners <= MOST_CORNERS && look == shown) {
            points += its_points;
            corners += its_corners;
            continue;
        }
        meshes.drawn(draws);
        tell(0x977770, self - 4, &shown, &look);
        shown = look;
        points = its_points;
        corners = its_corners;
    }
    meshes.drawn(draws);
    if (void *const shader = in<void *>(self, SHADER)) {
        of(0xcc2090, shader);
        destroyed(shader);
        in(self, SHADER) = 0;
    }
    of(0x9fcaf0, called<void *>(0x425920));
    view_as_before(1);
    biased(3);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb38740[] = {0x6a, 0xff, 0x68, 0xbf, 0x36, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::AnimalNoted", 0xb38740, first_0xb38740, (&animal_noted), &g_repeats_zzzzl);
static const uint8_t first_0xb719b0[] = {0x6a, 0xff, 0x68, 0xd8, 0x73, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::ShownOneForgotten", 0xb719b0, first_0xb719b0, (&shown_one_forgotten), &g_repeats_zzzzl);
static const uint8_t first_0x92d2d0[] = {0x6a, 0xff, 0x68, 0x27, 0xa3, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::LookedAtEnded", 0x92d2d0, first_0x92d2d0, (&looked_at_ended), &g_repeats_zzzzl);
static const uint8_t first_0x4ee130[] = {0x6a, 0xff, 0x68, 0xdc, 0x6e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::StationsLookedOver", 0x4ee130, first_0x4ee130, (&stations_looked_over), &g_repeats_zzzzl);
static const uint8_t first_0x677f30[] = {0x6a, 0xff, 0x68, 0xbd, 0x90, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::GroupWindowOpened", 0x677f30, first_0x677f30, (&group_window_opened), &g_repeats_zzzzl);
static const uint8_t first_0x6dc5a0[] = {0x6a, 0xff, 0x68, 0xe1, 0x3d, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::SceneryShopNamed", 0x6dc5a0, first_0x6dc5a0, (&scenery_shop_named), &g_repeats_zzzzl);
static const uint8_t first_0x572320[] = {0x6a, 0xff, 0x68, 0x58, 0xfa, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::RidersShownHow", 0x572320, first_0x572320, (&riders_shown_how), &g_repeats_zzzzl);
static const uint8_t first_0x9db8f0[] = {0x6a, 0xff, 0x68, 0x37, 0x59, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::MenuButtonNamed", 0x9db8f0, first_0x9db8f0, (&menu_button_named), &g_repeats_zzzzl);
static const uint8_t first_0x6fcf50[] = {0x6a, 0xff, 0x68, 0x7f, 0x89, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::TargetNamed", 0x6fcf50, first_0x6fcf50, (&target_named), &g_repeats_zzzzl);
static const uint8_t first_0x8181b0[] = {0x6a, 0xff, 0x68, 0x08, 0xd8, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::EdgeSeen", 0x8181b0, first_0x8181b0, (&edge_seen), &g_repeats_zzzzl);
static const uint8_t first_0x708f50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe2, 0x9d, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZL::ThingJoinsPath", 0x708f50, first_0x708f50, (&thing_joins_path), &g_repeats_zzzzl);
static const uint8_t first_0x5dad90[] = {0x83, 0xec, 0x10, 0x55, 0x57, 0x8b, 0xf9, 0x8d, 0x44, 0x24, 0x0c, 0x50, 0x8d, 0x4c};
REWRITE("RepeatsZZZZL::TrackJoined", 0x5dad90, first_0x5dad90, (&track_joined), &g_repeats_zzzzl);
static const uint8_t first_0x97dc80[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc3, 0xca, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZL::ChosenOneShown", 0x97dc80, first_0x97dc80, (&chosen_one_shown), &g_repeats_zzzzl);
static const uint8_t first_0x761610[] = {0x6a, 0xff, 0x68, 0x03, 0x08, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::PatternsSet", 0x761610, first_0x761610, (&patterns_set), &g_repeats_zzzzl);
static const uint8_t first_0x833d30[] = {0x6a, 0xff, 0x68, 0xee, 0xfb, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::SettingPutBack", 0x833d30, first_0x833d30, (&setting_put_back), &g_repeats_zzzzl);
static const uint8_t first_0x641e40[] = {0x6a, 0xff, 0x68, 0xb3, 0x1c, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::PathsMarked", 0x641e40, first_0x641e40, (&paths_marked), &g_repeats_zzzzl);
static const uint8_t first_0x98e070[] = {0x6a, 0xff, 0x68, 0x0c, 0xe1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::MusicLetGo", 0x98e070, first_0x98e070, (&music_let_go), &g_repeats_zzzzl);
static const uint8_t first_0x9bcb60[] = {0x6a, 0xff, 0x68, 0x76, 0x31, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZL::FolderOpened", 0x9bcb60, first_0x9bcb60, (&folder_opened), &g_repeats_zzzzl);
static const uint8_t first_0xc93570[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x55, 0x56, 0x57, 0x50, 0x8b, 0xf1, 0xe8, 0x40, 0x21};
REWRITE("RepeatsZZZZL::TexturesAsAtFirst", 0xc93570, first_0xc93570, (&textures_as_at_first), &g_repeats_zzzzl);
static const uint8_t first_0xc056c0[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x4c, 0x02, 0x00, 0x00, 0x33, 0xdb, 0x57};
REWRITE("RepeatsZZZZL::StatesAsAtFirst", 0xc056c0, first_0xc056c0, (&states_as_at_first), &g_repeats_zzzzl);
static const uint8_t first_0x977a30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xa1, 0x8c};
REWRITE("RepeatsZZZZL::StillOnesDrawn", 0x977a30, first_0x977a30, (&still_ones_drawn), &g_repeats_zzzzl);
