// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the guests whose names do
// something, a name made fit for a file, a ride's window and what it saves, the game's files opened, a pool's tiles told of those
// around them, a piece let go from between two others, an effect put with those of its kind, and how many people a pool has in words.
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"
#include "streams.h"

namespace {
namespace ways {   // (streams.h brings others by some of these names)
using ::ask;
using ::field;
using ::forget;
using ::refer;

volatile long g_repeats_g;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
Block narrowed(const Block &from) {   // in bytes
    Block made;
    tell(0xbd01c0, &made, (const void *)&from);
    return made;
}
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block *joined(const char *first, Block *to, const Block &second) { return ((Block * (__fastcall *)(Block *, const char *, const Block *))0x403ce0)(to, first, &second); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }
void said_anew(Block &text, const char *words) {   // (what it said is let go first)
    let_go(text);
    text = wide_text(words);
}
void put_for(Block &text, const char *what, const Block &with) {   // `with` in the text where it has `what`
    const Text name(wide_text(what));
    ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text, &name.block, &with);
}
// a node put first in a list
void put_first(Node *head, Node *node) {
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}

// ---- guests whose names do something -------------------------------------------------------------------------------------------
void __thiscall name_noticed(uint8_t *self, uint8_t *guest, bool if_it_may) {
    g_repeats_g++;
    if (guest[0x120] > 2) return;
    const auto in_one_case = [](Block *to, const Block &from) { return ((const Block *(__fastcall *)(Block *, const Block *))0xcd27d0)(to, &from); };
    Text name;
    {
        Text given;
        in_one_case(&name.block, *tell<const Block *>(0x7c8700, guest, &given.block));
    }
    static const struct { uint32_t what; const char *name; } NAMES[] = {   // (of the others by the game's texts)
        {0x11, "David Braben"},   {0x12, "Andrew Thomas"},     {0x13, "Andrew Gillett"},      {0x14, "FPS"},       {0x15, "Ghost Town"},       {0x16, "Isambard Kingdom Brunel"}, {0x17, "Rick Griffiths"},
        {0x1f, "Alvin Swazonegger"}, {0x19, "Mornington Crescent"}, {0x18, "M Brookes"}, {0x1a, "Alistair Lindsay"}, {0x1b, "David Walsh"},         {0x1d, "Rabbit"}};
    uint8_t **const all = field<uint8_t **>(self, 4);
    for (uint32_t i = 0; i < 0x20; i++) {
        Text its_name(no_wide_text());
        const char *own = nullptr;
        for (const auto &one : NAMES)
            if (one.what == field(all[i], 0x50)) own = one.name;
        if (own) said_anew(its_name.block, own);
        else {
            const uint16_t *const words = field<const uint16_t *>(all[i], 0xc);
            let_go(its_name.block);
            its_name.block = wide_or_none(words);
        }
        const auto is_it = [&] {
            Text other;
            return tell(0xbce970, &name.block, in_one_case(&other.block, its_name.block)) == 0;
        };
        if (!is_it()) continue;
        if (!if_it_may || !tell<uint8_t>(0x410a10, all[i], guest)) put_first(field<Node *>(all[i], 0x48), (Node *)(guest + 0x3c8));
        return;
    }
}

// ---- a name for a file ---------------------------------------------------------------------------------------------------------
void add_letters(Block &to, const char *from) {
    uint32_t count = 0;
    while (from[count]) count++;
    tell(0xbcffe0, &to, to->length + count + 1);
    uint16_t *const end = to->wide + to->length;
    for (uint32_t i = 0; i <= count; i++) end[i] = (uint8_t)from[i];
    to->length += count;
}
// what a design is called without the spaces and stops it starts with; when that is nothing or no name for a file, "Design" and its
// letters' numbers (in sixteens)
Block *__thiscall file_name(Block *to, Block given) {
    g_repeats_g++;
    Text name(given);
    Block &text = name.block;
    while (text->length && (own_letter(text, 0) == ' ' || own_letter(text, 0) == '.')) {
        Text rest;
        text_shared(text, *tell<Block *>(0xbd0810, &text, &rest.block, 1u, text->length - 1));
    }
    if (text->length && !((uint8_t(__stdcall *)(Block))0x401310)(name.shared())) {
        *to = name.shared();
        return to;
    }
    Text made;
    tell(0xbd05b0, &made.block, text->length * 5 + 8);
    for (uint32_t i = 0; i < 7; i++) own_letter(made.block, i) = (uint8_t)"Design("[i];
    for (uint32_t i = 0; i < text->length; i++) {
        char number[12];
        print(number, "%X", (uint32_t)own_letter(text, i));
        add_letters(made.block, number);
        if (i < text->length - 1) add_letters(made.block, ",");
    }
    add_letters(made.block, ")");
    *to = made.shared();
    return to;
}

// ---- a ride's window -----------------------------------------------------------------------------------------------------------
Block *park_folder(uint32_t function, Block *to) { return ((Block * (__fastcall *)(Block *))function)(to); }
// a design's file: in the player's own folder for such designs, by a name that isn't there yet nor among those that come with the game
struct DesignFile {
    Text folder, shipped, ending;
    DesignFile(const Block &name, const char *own_place, const char *shipped_place, const char *first_ending, const char *next_endings) {
        {
            Text last, first, start, middle, whole;
            const Block *const its_last = park_folder(0x458150, &last.block), *const its_first = park_folder(0x458130, &first.block);
            joined(*joined(*joined(*joined(*its_first, &start.block, "\\"), &middle.block, *its_last), &whole.block, own_place), &folder.block, name);
        }
        joined(shipped_place, &shipped.block, name);
        ending.block = no_wide_text();
        for (int32_t number = 1;; number++) {
            char now[52];
            if (number < 2) for (uint32_t i = 0; (now[i] = first_ending[i]); i++) {}
            else print(now, next_endings, number);
            said_anew(ending.block, now);
            const auto there = [this](const Block &start, auto or_else) {
                Text whole;
                const Text file(narrowed(*joined(start, &whole.block, ending.block)));
                return tell<uint8_t>(0xbe45e0, (void *)&file.block) || or_else();
            };
            if (!there(folder.block, [&] { return there(shipped.block, [] { return false; }); })) return;
        }
    }
};
void told_saved(const char *in_words, const Block &name, const Block &ending) {
    Text message(wide_or_none(GameTextRef(in_words).chars));
    {
        const Text key(wide_text("%FILENAME%"));
        Text whole;
        const Block *const its = joined(name, &whole.block, ending);
        ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&message.block, &key.block, its);
    }
    void *const room = memory(0x98);
    void *const box = room ? tell<void *>(0x6a5e20, room, 0u, 1u, 0u) : nullptr;
    const Block start = wide_text(""), title = wide_text("");
    tell(0x6a6ac0, box, message.shared(), title, 0u, 1u, start, 0x1eu);
}
void made_fit(Block &text, const Block &from) {
    Text fit;
    ++from->holders;
    text_shared(text, *tell<Block *>(0x4014b0, &fit.block, from));
}
void pool_saved(void *pool) {
    Text name;
    name.block = *tell<Block *>(0xa89bf0, tell<void *>(0xa7c440, pool));
    ++name.block->holders;
    if (!name.block->length) {
        const uint16_t *const words = at<const uint16_t *>(0x12fdc8c);
        let_go(name.block);
        name.block = wide_or_none(words);
    }
    made_fit(name.block, name.block);
    const DesignFile file(name.block, "\\Pools\\", "Pool Designs\\", ".pool", " (%d).pool");
    Text whole;
    joined(file.folder.block, &whole.block, file.ending.block);
    if (tell<uint8_t>(0xa7c510, pool, whole.shared())) told_saved("PoolComplexSavedSuccessfully", name.block, file.ending.block);
}
void coaster_saved(uint8_t *coaster, void *ride, void *scenery) {
    const auto called = [ride] { return tell<Block *>(0x4c0850, ride); };
    if (!(*called())->length) return;
    Text kind;
    tell(0x5a3ab0, coaster, &kind.block);
    Text name;
    {
        const Block given = *called();
        ++given->holders;
        tell(0x4014b0, &name.block, given);
    }
    {   // "[kind]name"
        Text start, end, both;
        text_shared(name.block, *joined(*joined(*joined("[", &start.block, kind.block), &end.block, "]"), &both.block, name.block));
    }
    const DesignFile file(name.block, "\\Coasters\\", "Coaster Designs\\", ".trk", " (%d).trk");
    Text whole;
    joined(file.folder.block, &whole.block, file.ending.block);
    uint32_t place[8];
    tell(0x843900, (uint32_t *)place);
    ask(coaster + 0x40, 0x1c, (uint32_t *)place);
    uint32_t items;
    {
        const Text list(wide_text("CoasterSceneryItems"));
        items = tell(0xa04d50, scenery, &list.block, (uint32_t *)place, coaster);
    }
    if (tell<uint8_t>(0x5b5c50, coaster, &whole.block, items, ~0u, 0u, ~0u)) told_saved("TrackDesignSavedSuccessfully", name.block, file.ending.block);
}
bool __thiscall ride_window_told(uint8_t *self, uint32_t what, void *button) {
    g_repeats_g++;
    const uint32_t PRESSED = 0x11;
    if (!button || what != PRESSED) return false;
    uint8_t *const ride = field<uint8_t *>(self, 0x114), *const coaster = field<uint8_t *>(self, 0x11c);
    void *const track = field<void *>(self, 0x118), *const pool = field<void *>(self, 0x120), *const scenery = field<void *>(self, 0x12c);
    const auto is = [=](uint32_t which) { return button == field<void *>(self, which); };
    const auto opened = [](uint32_t size, uint32_t maker, auto... with) {
        if (void *const room = memory(size)) tell(maker, room, with...);
    };
    if (is(0x174)) {
        if (track)
            if (void *const room = memory(0xe4)) tell(0x4ec380, room, 0u, tell(0x436660, ride));
    } else if (is(0x13c)) {   // the camera taken there
        uint32_t place[16];
        place[3] = 0x7f7fffff;
        tell(0x843c30, ride + 0x40, (uint32_t *)place);
        void *const camera = at<void *>(0x13429a8) ? at<void *>(0x13429a8) : singleton(0xa63450);
        tell(0xa62ef0, camera, (uint32_t *)place);
    } else if (is(0x140)) {
        if (void *const tool = singleton(0x4edc10))
            if (field<void *>(tool, 0x5c4) == ride) tell(0x4edc20, tool);
        if (void *const park = at<void *>(0x12f4620))
            if (!field(park, 0x58)) tell(0x4842e0, park, ride);
    } else if (is(0x158)) {
        if (pool) pool_saved(pool);
        else if (coaster) coaster_saved(coaster, ride, scenery);
    } else if (is(0x138)) tell(0x8e5910, scenery);
    else if (is(0x134)) {   // what stands around it saved with it, or not
        const bool chosen = !self[0x130];
        self[0x130] = chosen;
        ask(scenery, chosen ? 0xf8 : 0xfc);
        const auto its = [self] { return field<uint8_t *>(self, 0x134); };
        tell(0x67a8c0, its(), 0x3fbb13b1u);   // (its colours)
        tell(0x67a8a0, its(), 0x3f2f286cu);
        tell(0x67b4b0, its(), chosen ? 0x12fb7fcu : 0x1301c9cu, 1u);
        tell(0x67b800, its(), at(0x13038dc), 1u);
        uint32_t reference[16];
        void *const tip = tell<void *>(0x4040f0, (uint32_t *)reference, chosen ? "SavedSelection_Coaster_DisableButton_TT" : "SavedSelection_Coaster_Button_TT", 0x1303cfcu, 1u);
        tell(0xbd14e0, its() + 0x9c, tip);
        tell(0xbd1880, (uint32_t *)reference);
    } else if (is(0x168) && pool) tell(0xa7e7f0, pool);
    else if (is(0x164)) opened(0x224, 0xa857e0, 0u, 2u);
    else if (is(0x15c) && track) opened(0xf0, 0x661ab0, 0u, track);
    else if (is(0x160) && track) opened(0xf0, 0x661b80, 0u, track);
    else if (is(0x184)) tell(0x534800, track);
    else if (is(0x188)) {
        if (void *const its = tell<void *>(0x4d6430, ride)) tell(0x4c3670, its, 1u);
    } else if (is(0x194)) opened(0x114, 0x4d6730, ride);
    return true;
}

// ---- the game's files ----------------------------------------------------------------------------------------------------------
void *__fastcall game_opened(uint8_t *self) {
    g_repeats_g++;
    uint32_t screen[24];
    ask(at<void *>(0x13d0db8), 0xc0, (uint32_t *)screen);
    {
        uint32_t reference[16];
        ((void(__fastcall *)(void *))0xc09300)(tell<void *>(0x403f30, (uint32_t *)reference, "SystemFont", 0x1303cfcu, 1u));
        tell(0xbd1880, (uint32_t *)reference);
    }
    at(0x1103c64) = 0, at(0x10f2f78) = 0;
    ((void(__fastcall *)(uint8_t))0xcc24b0)(1);
    hold_files();
    // the kinds of things read from files, each a list of places looked in one after the other; last, for most, where all look
    enum : uint32_t { ALL = 0x1303cfc, RIDE_ICONS = 0x1302054, SHAPES = 0x130bb48, EVERYWHERE = 0x1103ad4 };
    const auto looks_in = [](uint32_t kind, uint32_t which, const void *stream) { tell(0xbd9d20, tell<void *>(0xbdbe60, (void *)(uintptr_t)kind, which), stream); };
    const auto as = [](uint32_t kind) -> const Stream & { return at<const Stream>(kind); };
    const auto everywhere = [&](uint32_t kind, uint32_t which) { looks_in(kind, which, (const void *)EVERYWHERE); };
    const auto looks_in_file = [&](uint32_t kind, uint32_t which, const char *path) {
        const NamedFileStream file(path, as(kind));
        looks_in(kind, which, &file);
    };
    everywhere(ALL, 0);
    const int32_t wide = (int32_t)screen[2];
    looks_in_file(ALL, 1, wide <= 640 ? "GUI\\640\\Resolution" : wide <= 800 ? "GUI\\800\\Resolution" : wide <= 1024 ? "GUI\\1024\\Resolution" : "GUI\\1280\\Resolution");
    const Text main_file(wide_text("main"));
    const auto looks_in_main = [&](uint32_t kind, uint32_t which) {
        const Text name(narrowed(main_file.block));
        const Stream file(name, as(ALL));
        looks_in(kind, which, &file);
    };
    looks_in_main(ALL, 2);
    looks_in_file(RIDE_ICONS, 0, "RideIcons\\RideIcons");
    everywhere(RIDE_ICONS, 1);
    for (const uint32_t kind : (const uint32_t[]){0x13113f8, 0x130b654, 0x12f4ff8, 0x12f4c04, 0x1310e1c}) looks_in_main(kind, 0), everywhere(kind, 1);
    looks_in_file(SHAPES, 0, "Test\\Shapes");
    looks_in_file(SHAPES, 1, "Test\\SceneryItemVisuals");
    looks_in_file(SHAPES, 2, "Test\\SceneryItems");
    everywhere(SHAPES, 3);
    let_files_go();
    void *const room = memory(0x368);
    at<void *>(0x1103c58) = room ? tell<void *>(0x43eb90, room, 0.01f, 0.125f) : nullptr;
    field(self, 0) = 0xf270d4, field(self, 4) = ~0u;
    return self;
}

// ---- a tile among others -------------------------------------------------------------------------------------------------------
// A tile of a pool keeps, for each of its layers, the tile next to it on each side and at each corner. Next to it is what is there of
// the first of three kinds that has something; at a corner, only when there is something on a side that leads there.
void __fastcall tiles_around(uint8_t *self) {
    g_repeats_g++;
    if (self[0xe8]) tell(0xab6050, self);
    const uint32_t layers = field(self, 0x120) == 2 ? 2 : 1;
    tell(0xab5e10, self + 0x108, layers == 2 ? 0x12u : 9u);
    const int32_t x = field<int32_t>(self, 0x128), z = field<int32_t>(self, 0x12c);
    for (uint32_t layer = 0; layer < layers; layer++) {
        const uint32_t height = field(self, 0x134) + (layer == 1 ? field(self, 0x124) : 0);
        const auto there = [=](int32_t to_x, int32_t to_z, uint32_t side, uint32_t shape) {
            return tell<void *>(0xa9f4e0, at<void *>(0x13cdfe4), x + to_x, z + to_z, side, height, field<int8_t>(self, shape));
        };
        const auto kept = [=](uint32_t which, void *tile) { kept_anew<true>(field<uint8_t *>(self, 0x108) + layer * 0xfc + which * 0x1c, 0xf72040, tile, 0x7cbf50); };
        const auto first = [](void *a, void *b, void *c) { return a ? a : b ? b : c; };
        void *const left = there(-1, 0, 2, 0xfd), *const left_too = there(-1, 0, 5, 0x100), *const left_down = there(-1, 0, 8, 0x103);
        kept(3, first(left, left_too, left_down));
        void *const right = there(1, 0, 0, 0xff), *const right_too = there(1, 0, 3, 0x102), *const right_down = there(1, 0, 6, 0x105);
        kept(5, first(right, right_too, right_down));
        void *const up = there(0, 1, 6, 0xfd), *const up_too = there(0, 1, 7, 0xfe), *const up_right = there(0, 1, 8, 0xff);
        kept(1, first(up, up_too, up_right));
        void *const down = there(0, -1, 0, 0x103), *const down_too = there(0, -1, 1, 0x104), *const down_right = there(0, -1, 2, 0x105);
        kept(7, first(down, down_too, down_right));
        kept(6, down || left_down ? there(-1, -1, 2, 0x103) : nullptr);
        kept(0, up || left ? there(-1, 1, 8, 0xfd) : nullptr);
        kept(8, down_right || right_down ? there(1, -1, 0, 0x105) : nullptr);
        kept(2, up_right || right ? there(1, 1, 6, 0xff) : nullptr);
        kept(4, nullptr);
    }
}

// ---- a piece between two others ------------------------------------------------------------------------------------------------
void __fastcall piece_gone(uint8_t *self) {
    g_repeats_g++;
    field(self, 0) = 0xf87ce4, field(self, 4) = 0xf87ce0, field(self, 0x40) = 0xf87cc4, field(self, 0x48) = 0xf87cb8;
    if (self[0x15c]) tell(0xa123b0, self);
    const auto next = [self] { return kept_part<0x1342680>(self + 0x140); };
    const auto before = [self] { return kept_part<0x1342680>(self + 0x124); };
    if (next()) kept_anew(next() + 0x120, 0xf87c90, before(), 0xa11350);   // (the two put together)
    if (before()) kept_anew(before() + 0x13c, 0xf87c90, next(), 0xa11350);
    const int32_t sound = field<int32_t>(self, 0x168);
    if (sound >= 0) tell(0x964b80, at<void *>(0x133b4cc), sound);
    tell(0x40f730, self + 0x13c);
    tell(0x40f730, self + 0x120);
    tell(0xa10810, self);
}

// ---- an effect with those of its kind ------------------------------------------------------------------------------------------
void __thiscall effect_sorted(uint8_t *self, uint8_t *effect) {
    g_repeats_g++;
    if (!tell<uint8_t>(0xbd1420, effect + 0xc4, 0u)) return;
    const auto about = [effect] { return field<uint8_t *>(effect, 0xcc); };
    const uint32_t kind = field(about(), 0x48);
    if (!field(about(), 0x58)) {
        if (kind != 0x1a) return;
        uint8_t *const only = self + 0xec;
        forget(only);
        refer(only, tell<uint8_t *>(0x805700, effect));
        return;
    }
    const auto with = [=](uint32_t which) { tell(0x670910, field<void *>(self, which), effect); };
    const auto listed = [=](uint32_t which) {   // (by a reference of the list's own)
        Node *const node = (Node *)memory(0xc);
        void *const room = memory(0x14);
        node->value = room ? tell<decltype(node->value)>(0x40f6e0, room, effect) : nullptr;
        put_first(field<Node *>(self, which), node);
    };
    if (field(about(), 4) >> 25 & 1) with(0x6c);
    switch (kind) {
    case 0: case 1: case 2: case 3: with(0x14); break;
    case 4: with(0x1c), listed(0xb4); break;
    case 5: case 0x22: case 0x23: case 0x24: with(0x24); break;
    case 6: case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x25: with(0x2c); break;
    case 7: case 8: case 9: case 0xa: case 0x2c: with(0x34); break;
    case 0x14: case 0x16: with(0x4c); break;
    case 0x18: listed(0x84); break;
    case 0x19: listed(0x9c); break;
    case 0x1c: with(0x3c); break;
    case 0x1d: case 0x29: case 0x2a: with(0x44), listed(0xcc); break;
    case 0x27: listed(0xe4); break;
    case 0x2b: with(0x64); break;
    default: break;
    }
}

// ---- the people in a pool ------------------------------------------------------------------------------------------------------
Block *__fastcall people_in_pool(Block *to, uint32_t count) {
    g_repeats_g++;
    static const char *const NAMES[] = {"PeopleInPoolComplex0", "PeopleInPoolComplex1", "PeopleInPoolComplex2", "PeopleInPoolComplex3", "PeopleInPoolComplex4", "PeopleInPoolComplexX"};
    Text name(no_wide_text());
    said_anew(name.block, NAMES[count < 5 ? count : 5]);
    Text words;
    {
        const Text file_name(narrowed(name.block));
        words.block = wide_or_none(GameTextRef(file_name).chars);
    }
    {
        char digits[16];
        print(digits, "%d", count);
        const Text number(wide_text(digits));
        put_for(words.block, "#", number.block);
    }
    *to = words.shared();
    return to;
}

}   // namespace ways
using namespace ways;
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x412ef0[] = {0x6a, 0xff, 0x68, 0xfb, 0x61, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsG::NameNoticed", 0x412ef0, first_0x412ef0, (&name_noticed), &g_repeats_g);
static const uint8_t first_0x4014b0[] = {0x6a, 0xff, 0x68, 0x3f, 0x47, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsG::FileName", 0x4014b0, first_0x4014b0, (&file_name), &g_repeats_g);
static const uint8_t first_0x4d8310[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb8, 0x4d, 0xe1, 0x00, 0x64};
REWRITE("RepeatsG::RideWindowTold", 0x4d8310, first_0x4d8310, (&ride_window_told), &g_repeats_g);
static const uint8_t first_0x43f410[] = {0x6a, 0xff, 0x68, 0x6b, 0x91, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsG::GameOpened", 0x43f410, first_0x43f410, (&game_opened), &g_repeats_g);
static const uint8_t first_0xab8210[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6a, 0x81, 0xe8, 0x00, 0x50};
REWRITE("RepeatsG::TilesAround", 0xab8210, first_0xab8210, (&tiles_around), &g_repeats_g);
static const uint8_t first_0xa13d00[] = {0x6a, 0xff, 0x68, 0x24, 0x9e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsG::PieceGone", 0xa13d00, first_0xa13d00, (&piece_gone), &g_repeats_g);
static const uint8_t first_0x872210[] = {0x6a, 0xff, 0x68, 0xee, 0x2b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsG::EffectSorted", 0x872210, first_0x872210, (&effect_sorted), &g_repeats_g);
static const uint8_t first_0xa8a240[] = {0x6a, 0xff, 0x68, 0x7c, 0x50, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsG::PeopleInPool", 0xa8a240, first_0xa8a240, (&people_in_pool), &g_repeats_g);
