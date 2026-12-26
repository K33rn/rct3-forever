// More of the same kind: a sign, a menu and a title made, sounds chosen by chance, lines and triangles drawn from what was collected, a view of the
// ride ended, what is typed given to the system's own editor, pieces let go of, squares beside one another.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzw;

enum : uint32_t { LAND = 0x1311650, GROUND = 0x54, STYLES = 0x12f8084, STYLE_ROOT = 0x28, CARD = 0x13d0db8, MAKER_PART = 0x130ac18 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void ended_with(void *thing, uint32_t ender) {
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
void each_ended(uint32_t *all, uint32_t size, uint32_t ender) {   // (how many there are stands before them)
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, all[-1], ender);
    freed(all - 1);
}
void *ground() {   // the land's own, a land of 90 by 90 begun when there is none
    if (!at(LAND)) {
        made_in(0x98, 0x8d63a0, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), 90u, 90u);
    }
    void *const land = at<void *>(LAND);
    made_known(land);
    return in<void *>(land, GROUND);
}
void *styles() {   // (the root of what windows look like)
    if (!at(STYLES)) made_in(0x54, 0x659770, 0u);
    return in<void *>(at<void *>(STYLES), STYLE_ROOT);
}
void ended_too(void *thing) {   // (nothing where there is nothing)
    if (thing) ask(thing, 4, 1u);
}
struct Whose { uint32_t kind_of, part_at; };
template <uint32_t N> void kinds_told(uint8_t *known, const Whose (&parts)[N]) {   // what a class is, told to its maker
    for (const Whose &one : parts) {
        uint32_t kind[5];
        tell(0xbecc10, known, tell(0xbeca40, kind, one.kind_of, one.part_at));
        tell(0xbec5e0, kind);
    }
}
void list_begun(uint32_t *list) {   // (empty: its first is its end)
    list[1] = list[2] = list[3] = list[5] = 0;
    list[0] = (uint32_t)(uintptr_t)(list + 3);
    list[4] = (uint32_t)(uintptr_t)list;
}

// ---- 0x54c8b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall burst_heard(uint32_t kind, uint32_t where, uint32_t speed) {   // heard from ten to a hundred and fifty metres away, one of its kind's sounds by chance
    g_repeats_zzzzw++;
    static const uint32_t SPLASHES[8] = {0x1303cb0, 0x12fbe78, 0x1300b08, 0x12ff218, 0x12fcc94, 0x12fb1c4, 0x1303070, 0x12fe0d0}, FLAMES[2] = {0x12fcdc8, 0x1301d4c};
    static const uint32_t STEAMS[4] = {0x12fb874, 0x12ffb64, 0x13058cc, 0x12fbd44}, SPARKS[4] = {0x1300e34, 0x12fcfa4, 0x13003b4, 0x12feb50}, SMOKES[2] = {0x1303c94, 0x12ffad8};
    struct Settings { uint32_t unknown0[0x14], place[1]; uint8_t is_placed; uint32_t unknown58[10]; float near_by, far_away; };
    struct Played { uint32_t unknown0[3]; Settings *settings; uint8_t is_changed, is_told, is_waiting, is_once; float weight; uint32_t kind, unknown1c[5], begins, unknown34[4]; TextBlock *whose; };
    static_assert(offsetof(Settings, near_by) == 0x80 && offsetof(Settings, is_placed) == 0x54 && offsetof(Played, kind) == 0x18 && offsetof(Played, begins) == 0x30 && offsetof(Played, whose) == 0x44);
    const auto one_by_chance = [](const uint32_t *all, int32_t many) {
        const int32_t which = called<int32_t>(0xddedd7) % many;
        return at(all[which < 0 ? 0 : which]);
    };
    uint32_t sound = kind;
    switch (kind) {
    case 0: sound = one_by_chance(SPLASHES, 8); break;
    case 1: sound = one_by_chance(FLAMES, 2); break;
    case 2: sound = one_by_chance(STEAMS, 4); break;
    case 4: sound = one_by_chance(SPARKS, 4); break;
    case 5: sound = one_by_chance(SMOKES, 2); break;
    }
    Played *const its = (Played *)made_in(0x64, 0x47d160, 0u, 0u, sound, where, speed, 0u);
    {
        const Text whose(wide_text("RideParticleSound"));
        text_shared(its->whose, whose.block);
    }
    its->is_once = its->is_changed = 1;
    if (!its->kind) its->is_waiting = 1;
    else if (!its->is_told) {
        tell(0xce4770, its->settings, its->settings->place);
        its->is_told = 1;
        its->begins = 0;
    }
    its->settings->near_by = 10;
    its->settings->far_away = 150;
    its->settings->is_placed = 1;
}

// ---- 0x89c780 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall letters_shared(uint8_t *self, uint32_t which, uint32_t how, const uint32_t *size, uint32_t more) {   // one made before when there is one just like it
    g_repeats_zzzzw++;
    enum : uint32_t { ALL = 0x3d4, MANY = 0x3d8, ROOM = 0x3dc, ROOM_MORE = 0x20 };
    struct Shared { uint32_t which, how, size[3], more; void *its; uint32_t holders; };
    static_assert(sizeof(Shared) == 0x20);
    Shared *&all = in<Shared *>(self, ALL);
    int32_t &many = in<int32_t>(self, MANY), &room = in<int32_t>(self, ROOM);
    int32_t place;
    if (tell<uint8_t>(0x8915f0, self, which, how, size, more, &place)) {   // (they are in order: it says where)
        all[place].holders++;
        return all[place].its;
    }
    if (many >= room) {
        const int32_t larger = many + ROOM_MORE;
        Shared *const before = all;
        all = (Shared *)room_for_many(larger * sizeof(Shared));
        if (all) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0x402b90)(all, sizeof(Shared), larger, 0x88f740);
        for (int32_t i = 0; i < place; i++) all[i] = before[i];
        for (int32_t i = place; i < many; i++) all[i + 1] = before[i];
        freed(before);
        room = larger;
    } else
        for (int32_t i = many; i > place; i--) all[i] = all[i - 1];
    all[place].which = which;
    all[place].how = how;
    for (uint32_t i = 0; i < 3; i++) all[place].size[i] = size[i];
    all[place].more = more;
    void *const its = made_in(4, 0xcc1f30, which, how, size[0], size[1], size[2], more);
    all[place].its = its;
    all[place].holders = 1;
    many++;
    return all[place].its;
}

// ---- 0x69ccf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const uint32_t EDITOR_FILE = 0xf5df80;   // (what asks for memory says where it does)
void *editors_room(uint32_t size, uint32_t line) { return ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbce020)(size, EDITOR_FILE, line); }
void editors_freed(void *room) { of(0xbce060, room); }
uint16_t *words_apart(const Block &text, uint32_t line) {   // its letters in memory of their own
    uint16_t *const words = (uint16_t *)editors_room(text->length * 2 + 2, line);
    for (uint32_t i = 0; i < text->length; i++) words[i] = text->wide[i];
    words[text->length] = 0;
    return words;
}
void __thiscall being_typed_set(uint8_t *self, const Block &text) {   // what is being typed so far, for the system's own editor
    g_repeats_zzzzw++;
    enum : uint32_t { EDITED = 0x14, LETTERS = 9, LINE = 0x337 };
    const uint32_t size = text->length * 2 + 2;
    uint16_t *const words = words_apart(text, LINE);
    const Text reading(wide_text(""));   // (how it is read: never said)
    {
        const Text none(wide_text(""));
        tell(0xbce970, (void *)&reading, &none);
    }
    ((uint32_t(__stdcall *)(uint32_t, uint32_t, const void *, uint32_t, const void *, uint32_t))0xbb25a8)(in(self, EDITED), LETTERS, words, size, nullptr, 0);
    editors_freed(words);
}

// ---- 0x69d9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall readings_told(uint8_t *self, const Block &typed, void *to) {   // each way to write what was typed, as the system's editor has them
    g_repeats_zzzzw++;
    enum : uint32_t { EDITED = 0x14, HOW = 0x24, LINE = 0xd8, LINE_ALL = 0xe8, AS_TYPED = 1, LAYOUT_OF = 0xf2633c };
    struct Readings { uint32_t size, style, many, unknownc[3], at[1]; };
    static_assert(offsetof(Readings, at) == 0x18);
    void *const keys = (*(void *(__stdcall **)(uint32_t))LAYOUT_OF)(0);
    if (!in(self, EDITED) || !((uint32_t(__stdcall *)(void *))0xbb2572)(keys) || !tell<uint8_t>(0x69ba20, self, keys, self + HOW)) return;
    uint16_t *const words = words_apart(typed, LINE);
    const auto asked = [self, keys, words](void *room, uint32_t size) { return ((uint32_t(__stdcall *)(void *, uint32_t, const void *, void *, uint32_t, uint32_t))0xbb25a2)(keys, in(self, EDITED), words, room, size, AS_TYPED); };
    if (const uint32_t size = asked(nullptr, 0)) {
        Readings *const all = (Readings *)editors_room(size, LINE_ALL);
        memset(all, 0, size);
        if (asked(all, size))
            for (uint32_t i = 0; i < all->many; i++) {
                Text one(wide_text(""));
                for (const uint16_t *letter = (const uint16_t *)((const uint8_t *)all + all->at[i]); *letter; letter++) {
                    const uint32_t end = one.block->length;
                    room_for(one.block, end + 2);
                    one.block->wide[end] = *letter;
                    one.block->wide[end + 1] = 0;
                    one.block->length = end + 1;
                }
                if (to) ask(to, 0, &one.block);
            }
        editors_freed(all);
    }
    editors_freed(words);
}

// ---- 0xa33800 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall trick_begun(uint8_t *self, int32_t who) {   // one of those that they can do by chance; gives the one that it is about
    g_repeats_zzzzw++;
    enum : uint32_t { ABOUT = 0x70, ABOUT_PART = 0x1342768, DESIGN = 0x9c, TRICKS_MANY = 0x80, SKILLS = 0xa0, DOES = 0x6c, WHICH = 0xa8 };
    struct Skills { uint32_t unknown0; const uint8_t *can; uint32_t unknown8; };
    uint8_t *const about = part_of(self + ABOUT, ABOUT_PART);
    const auto design = [self] { return in<void *>(self, DESIGN); };
    const auto many = [&design] { return design() ? in<int32_t>(design(), TRICKS_MANY) : 0; };
    int32_t trick = -1, so_far = 0;
    for (int32_t i = 0; i < many(); i++)
        if (in<const Skills *>(self, SKILLS)[who].can[i] && !(called<int32_t>(0x4751e0) % ++so_far)) trick = i;
    if (tell<uint8_t>(0xa33650, self, about, trick)) {
        void *const act = made_in(0xb0, 0xa29230, 0u, 0u, 0u);
        in<int32_t>(act, WHICH) = trick;
        tell(0xa29e80, act, self, about);
        forget(self + DOES);
        refer(self + DOES, of<uint8_t *>(0x805700, act));
    }
    return part_of(self + ABOUT, ABOUT_PART);
}

// ---- 0x733b90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_shown_no_more(uint8_t *self) {   // with the pictures and sounds of it, and what it was shown on
    g_repeats_zzzzw++;
    enum : uint32_t { RIDE = 0x10, HANDLE = 4, OBJECT = 0xc, RIDE_PART = 0x130647c, PLACE = 0x40, PICTURES = 0x6c, MANY = 0x70, SOUNDS = 0x74, SHOWN_ON = 0x24, OWNER = 0x34 };
    if (has_object(self + RIDE + HANDLE)) {
        if (uint8_t *const ride = part_of(self + RIDE + HANDLE, RIDE_PART)) of(0x7381d0, ride);
        const uint32_t *const place = &in(self, PLACE);
        const uint32_t object = in(in<void *>(self, RIDE + HANDLE), OBJECT);
        tell(0x71cb80, called<void *>(0x40a010), object, place[0], place[1], place[2], place[3]);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (void *const picture = in<void **>(self, PICTURES)[i]) {
            in(picture, OWNER) = in(picture, OWNER + 4) = 0;
            deleted(in<void **>(self, PICTURES)[i]);
            in<void **>(self, PICTURES)[i] = nullptr;
        }
        if (void *const sound = in<void **>(self, SOUNDS)[i]) {
            deleted(sound);
            in<void **>(self, SOUNDS)[i] = nullptr;
        }
    }
    if (other<DISPLAY>(self, SHOWN_ON)) {
        of(0x880f60, other<DISPLAY>(self, SHOWN_ON));
        reference(self, SHOWN_ON).let_go();
    }
    reference(self, RIDE).let_go();
}

// ---- 0x43fbc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall big_view_ended(uint8_t *self) {   // with its sounds, its menus and all that is over it
    g_repeats_zzzzw++;
    enum : uint32_t { OVER = 0x1b0, FADING = 0x308, BOX = 0x1cc, PICTURE = 0x64, GROUPS = 0x1bc, GROUPS_MANY = 0x1c4, NAMES = 0x10, SOUND = 0x35c, KEEPS_SOUND = 0x54, SOUNDS = 0x350, SOUNDS_MANY = 0x354 };
    enum : uint32_t { LAST_SOUND = 0x360, OPENED = 0x12f4b0c, MENU = 0xc8, TITLE = 0x2e0, PLAN = 0x16c, SOUND_ENDER = 0x476930 };
    static const uint32_t TABLES[][2] = {{0, 0xf289b0}, {0x30, 0xf289ac}, {0x40, 0xf289d0}};
    tables_set(self, TABLES);
    const auto let_go_of = [self](uint32_t where) { deleted(in<void *>(self, where)); };
    const auto sound_ended = [](void *sound) { if (sound) of(SOUND_ENDER, sound); };
    if (in(self, OVER)) {
        let_go_of(OVER);
        in(self, OVER) = 0;
    }
    let_go_of(0x60);
    if (void *const fading = in<void *>(self, FADING)) {
        in(fading, 0) = 0xf284e0;
        destroyed(fading);
    }
    ended_with(in<void *>(self, BOX), 0x6a3bf0);
    ended_too(in<void *>(self, PICTURE));
    for (int32_t i = 0; i < in<int32_t>(self, GROUPS_MANY); i++) {
        void *const group = in<void **>(self, GROUPS)[i];
        if (!group) continue;
        if (uint32_t *const names = in<uint32_t *>(group, NAMES)) {
            each_ended(names, 4, 0x4012e0);
            in(group, NAMES) = 0;
        }
        destroyed(group);
    }
    let_go_of(0x1b8);
    let_go_of(OVER);
    let_go_of(0x2e4);
    if (in(self, SOUND)) {
        of(0x475d50, in<void *>(self, SOUND));
        tell(0x475d00, in<void *>(self, SOUND), 1u);
    }
    if (!self[KEEPS_SOUND]) sound_ended(in<void *>(self, SOUND));
    in(self, SOUND) = 0;
    for (int32_t i = 0; i < in<int32_t>(self, SOUNDS_MANY); i++) {
        sound_ended(in<void **>(self, SOUNDS)[i]);
        in<void **>(self, SOUNDS)[i] = nullptr;
    }
    freed(in<void *>(self, SOUNDS));
    sound_ended(in<void *>(self, LAST_SOUND));
    static const uint16_t OWN[] = {0x334, 0x6c, 0x68, 0x70, 0x348, 0x34c, 0x344};
    for (const uint16_t one : OWN) let_go_of(one);
    at(OPENED) = 0;
    let_go_of(MENU);
    called<void>(0x496b70);
    of(0xbd1880, self + 0x2ec);
    let_go(in<Block>(self, TITLE));
    if (in(self, GROUPS)) {
        freed(in<void *>(self, GROUPS));
        in(self, GROUPS) = 0;
    }
    in(self, PLAN) = 0xf264b0;
    of(0xbd36c0, self + PLAN);
    of(0xbd37e0, self + 0xd0);
    of(0xbd1880, self + 0xac);
    of(0xbd1880, self + 0x90);
    of(0xbd1880, self + 0x74);
    of(0xc07c20, self + 0x40);
    of(0x440ed0, self + 0x30);
    of(0xc02720, self);
}

// ---- 0x9c9fa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall flat_ride_ended(uint8_t *self) {   // its cars, the sounds of its parts, its names
    g_repeats_zzzzw++;
    enum : uint32_t { RIDERS = 0x54, RIDER_SIZE = 0x14, HANDLE = 4, CARS = 0xcc, CARS_MANY = 0xd0, PARTS = 0x94, PARTS_MANY = 0x9c, PART_SIZE = 0x90, PART_SOUND = 0x78, PARTS_FROM = 4 };
    enum : uint32_t { NAME = 0x5c, OTHER_NAME = 0xc8, RIDES_MANY = 0x13414f4, SOUNDS = 0x477680 };
    static const uint32_t TABLES[][2] = {{0, 0xf84ba4}, {4, 0xf84ba0}, {0x40, 0xf84b98}};
    tables_set(self, TABLES);
    for (int32_t i = 0; i < in<int32_t>(self, CARS_MANY); i++)
        if (has_object(in<uint8_t *>(self, RIDERS) + i * RIDER_SIZE + HANDLE)) of(0x9cbb40, in<void **>(self, CARS)[i]);
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) {
        const int32_t sound = in<int32_t>(in<uint8_t *>(self, PARTS) + i * PART_SIZE, PART_SOUND);
        if (sound != -1) tell(0x9ced80, called<void *>(SOUNDS), sound);
    }
    tell(0x9ceb20, called<void *>(SOUNDS), self);
    at(RIDES_MANY)--;
    if (in(self, CARS)) {
        freed(in<void *>(self, CARS));
        in(self, CARS) = 0;
    }
    let_go(in<Block>(self, OTHER_NAME));
    if (uint32_t *const parts = in<uint32_t *>(self, PARTS)) {   // (how many there are stands sixteen bytes before them)
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(parts, PART_SIZE, *(parts - PARTS_FROM), 0x9c6080);
        freed(parts - PARTS_FROM);
        in(self, PARTS) = 0;
    }
    let_go(in<Block>(self, NAME));
    if (uint32_t *const riders = in<uint32_t *>(self, RIDERS)) {
        each_ended(riders, RIDER_SIZE, 0x40f730);
        in(self, RIDERS) = 0;
    }
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}

// ---- 0x7875d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall page_shown(uint8_t *self, uint32_t page) {   // of three; the third is another kind of list
    g_repeats_zzzzw++;
    enum : uint32_t { LIST = 0x16c, OTHER_LIST = 0x170, PAGE = 0x174, HEADING = 0x15c, HEADING_TEXT = 0x114, HELP = 0x100, INSIDE = 6 };
    enum Page : uint32_t { FIRST, SECOND, THIRD };
    struct About { const uint16_t *title; uint32_t unknown4[6]; };
    static_assert(sizeof(About) == 0x1c);
    enum : uint32_t { TITLES = 0x13069c0, HELPS = 0x1306a10 };
    if (page == in(self, PAGE)) return;
    deleted(in<void *>(self, LIST));
    in(self, LIST) = 0;
    deleted(in<void *>(self, OTHER_LIST));
    in(self, OTHER_LIST) = 0;
    in(self, PAGE) = page;
    if (page == THIRD) in<void *>(self, OTHER_LIST) = made_in(0x24c, 0x7a5a20, 0u, 0u);
    else if (page <= SECOND) in<void *>(self, LIST) = made_in(0x154, 0x770820, page, 0u, 0u);
    {
        const Text title(wide_or_none(at<About[]>(TITLES)[in<int32_t>(self, PAGE)].title));
        text_shared(in<Block>(in<void *>(self, HEADING), HEADING_TEXT), title.block);
    }
    ask(self, HELP, &at<About[]>(HELPS)[in<int32_t>(self, PAGE)]);
    const auto put = [self](uint32_t which, uint32_t begun) {
        if (!in(self, which)) return;
        tell(0x6b1330, in<void *>(self, which), (uint32_t)INSIDE, self);
        of(begun, in<void *>(self, which));
    };
    put(LIST, 0x7705f0);
    put(OTHER_LIST, 0x7a4a90);
}

// ---- 0xa40080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall shading_found(uint8_t *self, uint8_t is_second, uint32_t flags) {   // which of the ways to draw is for this material; none is -1
    g_repeats_zzzzw++;
    enum : uint32_t { SURFACES = 8, CUT = 0x10, TURNED = 0x14, FLAGS = 0x18, LAYERS = 0x38, LAYER_SIZE = 0x1c, IS_MIRRORED = 1, ALL_MANY = 255, ALL = 0xf8b738, CUT_ALL = 3, WHOLE = 4 };
    enum Bits : uint32_t { TWO_SIDED = 2, SEE_THROUGH = 8, CUT_OUT = 0x40, IS_LEFT = 0x400000, IS_RIGHT = 0x800000, IS_LIT = 0x10000000 };
    struct Layer { uint32_t unknown0[4], kind, colours, unknown18; };
    struct Way { uint32_t surface, cut, kinds[2], colours[2], bits; uint8_t is_second, is_used, unknown1e[2]; };
    static_assert(sizeof(Layer) == LAYER_SIZE && sizeof(Way) == 0x20);
    const Layer *const layers = in<const Layer[2]>(self, LAYERS);
    const Layer &own = layers[is_second != 0], &beside = layers[!is_second];
    const uint32_t surface = ((uint32_t(__stdcall *)(uint32_t, uint32_t))0xa3fb60)(in<uint32_t[2]>(self, SURFACES)[is_second != 0], (flags >> 1) & 0xffffff01);
    const uint32_t cut = in(self, CUT);
    uint32_t turned = in(self, TURNED), colours = own.colours, colours_beside = beside.colours, bits = 0;
    if (is_second && cut && turned && !(!colours && colours_beside == WHOLE) && !(colours == WHOLE && !colours_beside)) {
        if (turned == 1) turned = 2;
        else if (turned == 2) turned = 1;
    }
    if (flags & IS_MIRRORED) {
        static const uint32_t MIRRORED[] = {4, 5, 6, 7, 0, 1, 2, 3};
        colours = MIRRORED[colours];
        colours_beside = MIRRORED[colours_beside];
    }
    if (turned == 1) bits = IS_RIGHT;
    else if (turned == 2) bits = IS_LEFT;
    if (cut == CUT_ALL || self[FLAGS] & CUT_OUT) bits |= CUT_OUT;
    bits |= in(self, FLAGS) & (SEE_THROUGH | TWO_SIDED);
    if (tell<uint8_t>(0xbc8a30, self, 0u) && tell<uint8_t>(0xbc8a30, self, 1u)) bits |= IS_LIT;
    const Way *const all = (const Way *)(uintptr_t)ALL;
    for (uint32_t i = 0; i < ALL_MANY; i++) {
        const Way &way = all[i];
        if (way.surface == surface && way.cut == cut && way.kinds[0] == own.kind && way.kinds[1] == beside.kind && way.colours[0] == colours && way.colours[1] == colours_beside &&
            way.bits == bits && way.is_second == is_second && way.is_used == 1)
            return (int32_t)i;
    }
    return -1;
}

// ---- 0xa1bfe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall line_written(void *self, void *file, Block line) {   // on one line: what would end it is written as "\n"; the text is given for good
    g_repeats_zzzzw++;
    Text its(line);
    const auto each_written = [self, &its](const char *from, const char *to) {   // (both given for good)
        const Block before = wide_text(from), after = wide_text(to);
        tell(0xa1be00, self, &its.block, after, before);
    };
    each_written("\\\\", "\\");
    each_written("\\n", "\n");
    add_letters(its.block, "\r\n");
    const uint32_t many = its.block->length;
    tell(0xbe4060, file, letters_of(its.block), many);
}

// ---- 0x4824b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lines_drawn(uint8_t *self) {   // those collected and the triangles, a little nearer than what they lie on; none is kept
    g_repeats_zzzzw++;
    enum : uint32_t { PLACED = 0xb8, DRAW = 0x44, VIEW = 0x1400160, VIEW_PLACE = 0x1400240, VIEW_FAR = 0x14002fc, VIEW_FLAGS = 0x1400304, KINDS = 0x201, NOT_KEPT = 3, FOR_LINES = 1, FOR_TRIANGLES = 3 };
    enum : uint32_t { OPEN = 8, CLOSED = 0xc, SET_MANY = 8, ENDED = 4, HOLDERS = 4, IS_DRAWN_ONCE = 0x40000000 };
    struct Place { float x, y, z; uint32_t unknownc; };
    struct Line { Place from, to; uint32_t colour, to_colour, unknown28[2]; };
    struct Triangle { Place corners[3]; uint32_t colour, unknown34[3]; };
    struct Corner { uint32_t x, y, z, colour; };
    struct All { void *unknown0; const Line *lines; int32_t lines_many, lines_room; void *shape, *corners; const Triangle *triangles; int32_t triangles_many; };
    static_assert(sizeof(Line) == 0x30 && sizeof(Triangle) == 0x40 && offsetof(All, triangles_many) == 0x1c);
    All &its = *(All *)self;
    const auto view_far = [](float far_end) {
        void *const on = at<void *>(CARD);
        at<uint8_t>(VIEW_FLAGS) |= 1;
        at<float>(VIEW_FAR) = far_end;
        of(0xcd75c0, &at(VIEW));
        ask(on, PLACED, 2u, &at(VIEW_PLACE));
    };
    const auto corners_for = [](int32_t many) { return ((void *(__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(many, KINDS, NOT_KEPT); };
    const auto shape_of = [](uint32_t what, void *corners) { return ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(what, corners, 0, IS_DRAWN_ONCE, 0, 0, 0, 0, 0, 0); };
    const auto is_last = [](void *thing) { return thing && !--in<uint16_t>(thing, HOLDERS); };
    const auto corners_let_go = [&is_last](void *corners) { if (is_last(corners)) ask(corners, 0, 1u); };
    const auto shape_let_go = [&is_last](void *shape) { if (is_last(shape)) ask(shape, ENDED); };
    const auto put = [](Corner *&to, const Place &at_it, uint32_t colour) {
        memcpy(to, &at_it, 12);
        to++->colour = colour;
    };
    const float unmoved[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    ask(at<void *>(CARD), PLACED, 0u, unmoved);
    of(0x4823c0, self);
    view_far(0.01f);
    const int32_t many = its.lines_room * 2;
    if (many > (its.corners ? in<int32_t>(its.corners, 0x10) : 0)) {
        corners_let_go(its.corners);
        shape_let_go(its.shape);
        its.corners = many > 0 ? corners_for(many) : nullptr;
        its.shape = many > 0 ? shape_of(FOR_LINES, its.corners) : nullptr;
    }
    if (its.shape) {
        ask(its.shape, SET_MANY, its.lines_many * 2);
        if (its.lines_many) {
            if (Corner *to = ask<Corner *>(its.corners, OPEN, 0u, its.lines_many * 2, 0u))
                for (int32_t i = 0; i < its.lines_many; i++) {
                    put(to, its.lines[i].from, its.lines[i].colour);
                    put(to, its.lines[i].to, its.lines[i].to_colour);
                }
            ask(its.corners, CLOSED);
            ask(at<void *>(CARD), DRAW, its.shape);
        }
    }
    if (its.triangles_many > 0) {
        const int32_t corners_many = its.triangles_many * 3;
        void *const corners = corners_for(corners_many);
        if (Corner *to = ask<Corner *>(corners, OPEN, 0u, corners_many, 0u)) {
            for (int32_t i = 0; i < its.triangles_many; i++)
                for (const Place &one : its.triangles[i].corners) put(to, one, its.triangles[i].colour);
            ask(corners, CLOSED);
            void *const shape = shape_of(FOR_TRIANGLES, corners);
            ask(at<void *>(CARD), DRAW, shape);
            shape_let_go(shape);
        }
        corners_let_go(corners);
        its.triangles_many = 0;
    }
    view_far(0);
    its.lines_many = 0;
}

// ---- 0x821ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_joined(uint8_t *self, uint8_t *piece, uint8_t is_looked_at) {   // kept with the others; the one furthest to each corner is remembered
    g_repeats_zzzzw++;
    enum : uint32_t { PIECES = 0x48, ROOM = 0x4c, MANY = 0x6c, ROWS = 0x70, CORNERS = 0x78, CORNERS_MANY = 4, KIND = 0x130b540, X = 0xf8, Z = 0xf9, HAS_KIND = 0xf75b08 };
    tell(0x820f70, piece, self);
    int32_t &many = in<int32_t>(self, MANY);
    if (many >= in<int32_t>(self, ROOM)) {
        const int32_t rows = ++in<int32_t>(self, ROWS);
        tell(0x821370, self + PIECES, rows * rows);
    }
    const auto pieces = [self] { return in<Reference *>(self, PIECES); };
    static const struct { uint8_t is_east, is_south; uint32_t sides[2]; } LOOK[CORNERS_MANY] = {{1, 0, {3, 2}}, {1, 1, {3, 0}}, {0, 1, {1, 0}}, {0, 0, {1, 2}}};   // (which way each corner is, and the sides that must be free there)
    const auto distance = [](int32_t a, int32_t b) { return a > b ? a - b : b - a; };
    bool is_corner = false;
    for (uint32_t i = 0; i < CORNERS_MANY; i++) {
        int32_t &corner = in<int32_t[CORNERS_MANY]>(self, CORNERS)[i];
        const auto &look = LOOK[i];
        if (corner != -1) {
            const uint8_t *const so_far = pieces()[corner].its<KIND>();
            const int32_t x = piece[X], z = piece[Z], its_x = so_far[X], its_z = so_far[Z];
            const bool is_as_far_x = look.is_east ? x >= its_x : its_x >= x, is_as_far_z = look.is_south ? z >= its_z : its_z >= z;
            if (!is_as_far_x && !is_as_far_z) continue;
            if (!is_as_far_z && distance(its_z, z) > distance(its_x, x)) continue;
            if (!is_as_far_x && distance(its_x, x) > distance(its_z, z)) continue;
        }
        if (tell(0x81fb70, piece, look.sides[0]) || tell(0x81fb70, piece, look.sides[1])) continue;
        corner = many;
        is_corner = true;
    }
    kept_where(HAS_KIND, piece, 0x8156c0, [&] { return pieces() + many++; });
    if (is_looked_at) tell(0x81f120, self, (uint32_t)is_corner, many - 1);
}

// ---- 0xc6a480 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void heading_begun(uint8_t *heading, uint32_t with) {   // (what every heading of a menu begins as)
    enum : uint32_t { LIST = 0xb0, BETWEEN = 0xc8, WITH = 0xd0 };
    list_begun(&in(heading, LIST));
    in<float>(heading, BETWEEN) = 0.04f;
    in(heading, 0) = 0xfb82a8;
    in(heading, WITH) = with;
}
void *__thiscall menu_made(uint8_t *self, uint32_t name, void *first, uint32_t wide, uint32_t how, uint32_t scale, uint32_t style, uint32_t colour, uint32_t back_colour) {
    g_repeats_zzzzw++;
    enum : uint32_t { ADD = 0xbc, ITS_KIND = 0x180 };
    const uint32_t nowhere[2] = {};
    tell(0xc69e20, self, name, first, wide, nowhere, how, scale, style, colour, 0u);
    in(self, 0) = 0xfb84a0;
    in(self, 0x100) = in(self, 0x104) = in(self, 0x108) = 0;
    self[0x10c] = 0;
    {
        Text called_so;
        void *filler = memory(0xc0);
        if (filler) {
            called_so.block = wide_text("menu filler");
            filler = tell<void *>(0xc66d30, filler, &called_so.block, back_colour, 1.0f);
        }
        tell(0xc67710, self, filler);
    }
    uint8_t *const heading = (uint8_t *)memory(0xe0);
    if (heading) {
        const Text called_so(wide_text("Menu compositor"));
        tell(0xc65f20, heading, &called_so.block, how | ITS_KIND);
        heading_begun(heading, style);
    }
    tell(0xc67710, self, heading);
    if (first) ask(heading, ADD, first);
    return self;
}

// ---- 0xc6cb20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Heard { uint32_t table; int32_t holders; void *by; };   // what is told when a row is chosen
void heard_let_go(Heard *heard) {
    if (!--heard->holders && heard) ask(heard, 0, 1u);
}
void *__thiscall submenu_made(uint8_t *self, uint32_t name, void *what, uint32_t a, uint32_t b, uint32_t c, uint32_t colour, uint32_t d) {   // a row that opens a menu beside it
    g_repeats_zzzzw++;
    enum : uint32_t { ADD = 0xbc, MENU = 0x100, HEARD = 0xf4, IS_ABOVE = 0x70, OPENED_BY = 0x108, MENU_KIND = 0x10010 };
    Heard *const nobody = (Heard *)memory(8);
    if (nobody) nobody->table = 0xfb75dc, nobody->holders = 0;
    nobody->holders++;
    tell(0xc6caa0, self, name, 0u, &nobody, a, b, c, colour, d);
    heard_let_go(nobody);
    in(self, 0) = 0xfb9128;
    in(self, MENU) = 0;
    self[0x104] = self[0x105] = self[0x106] = 0;
    uint8_t *const heading = (uint8_t *)memory(0xe0);
    if (heading) {
        Text none;
        tell(0xbd05b0, &none.block, 0u);
        tell(0xc65f20, heading, &none.block, 0x84u);
        heading_begun(heading, 0);
    }
    ask(heading, ADD, what);
    {
        Text called_so;
        void *arrow = memory(0xf0);
        if (arrow) {
            called_so.block = wide_text(">");
            arrow = tell<void *>(0xc661d0, arrow, &called_so.block, 0xff000000u, 0x1000u);
        }
        ask(heading, ADD, arrow);
    }
    tell(0xc67710, self, heading);
    {
        Text called_so;
        void *menu = memory(0x110);
        if (menu) {
            const uint32_t nowhere[2] = {};
            called_so.block = wide_text("subm");
            menu = tell<void *>(0xc6a480, menu, &called_so.block, 0u, nowhere, (uint32_t)MENU_KIND, 1.0f, 0u, 0xff202020u, 0xffc0c0c0u);
        }
        in<void *>(self, MENU) = menu;
    }
    in<uint8_t>(in<void *>(self, MENU), IS_ABOVE) = 1;
    in<void *>(in<void *>(self, MENU), OPENED_BY) = self;
    Heard *const heard = (Heard *)memory(sizeof(Heard));
    if (heard) heard->holders = 0, heard->table = 0xfb75b4, heard->by = self;
    heard->holders++;
    heard_let_go(in<Heard *>(self, HEARD));
    in<Heard *>(self, HEARD) = heard;
    heard->holders++;
    heard_let_go(heard);
    return self;
}

// ---- 0x88c030 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall sign_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // something of the scenery that one can write on
    g_repeats_zzzzw++;
    enum : uint32_t { OWN_MAKER = 0x1310fd4, IS_TOLD = 4, KIND_OF = 0x1310fbc, WORDS = 0x5c, TYPE = 0x58, WINDOW = 0x64, OWNER = 0x4c, KEPT = 0x1c };
    const auto kept = [](uint32_t name, uint32_t type, uint32_t size, uint32_t where, uint32_t table) {   // (what is written of it with a park)
        void *const one = made_in(0x2c, 0x8088c0, name, type, size, where);
        if (one) in(one, 0) = table;
        return one;
    };
    tell(0x833a40, self, maker ? maker : at<uint8_t *>(OWN_MAKER), a, b);
    in(self, 0) = 0xf7a158;
    in(self, 4) = 0xf7a150;
    in(self, TYPE) = 0;
    in<Block>(self, WORDS) = wide_text("Sign");
    in(self, 0x60) = 0;
    tell(0x63c840, self + WINDOW, 0u, styles());
    in<void *>(self, WINDOW + OWNER) = self;
    in(self, WINDOW) = 0xf7a110;
    in(self, WINDOW + 4) = 0xf7a0fc;
    in(self, WINDOW + 0x20) = 0xf7a0d0;
    uint8_t *const known = maker ? maker : at<uint8_t *>(OWN_MAKER);
    if (!known[IS_TOLD]) {
        kinds_told(known, {{KIND_OF, 0}});
        if (uint8_t *const part = part_in(known, MAKER_PART)) {
            tell(0x8087e0, part + KEPT, kept(0xf7a13c, 0xf28db0, 4, TYPE, 0xf28d2c));   // ("SignType", "int32")
            tell(0x8087e0, part + KEPT, kept(0xf7a130, 0xf29794, 0, WORDS, 0xf29780));   // ("UserText", "string")
        }
    }
    if (!maker) at<uint8_t *>(OWN_MAKER)[IS_TOLD] = 1;
    const GameTextRef found("SceneryItem_Sign01");
    if (tell<uint8_t>(0xbd1420, (void *)&found, 0u)) {
        Block &words_on = in<Block>(self, WORDS);
        let_go(words_on);
        words_on = words_of(found);
    }
    return self;
}

// ---- 0x7aa730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall crossing_is_free(uint8_t *self) {   // no train or car stands where another one's way is; the first that does is told of
    g_repeats_zzzzw++;
    enum : uint32_t { ALL = 0x12f4e4c, TRAINS = 0x12f51b4, CARS = 0x12f5494, STATE = 0x70, IS_STANDING = 2, PLACE = 0x40, ITS_WAY = 0xa4, IN_THE_WAY = 0xe0, WRONG = 0x94, REFERENCE_SIZE = 0x14 };
    struct Place { float x, y, z, most; uint32_t unknown10[2]; };
    void *const all = at<void *>(ALL), *const land = ground();
    called<void>(0x841750);
    for (uint8_t *one = tell<uint8_t *>(0x4cce80, all, 0u); one; one = tell<uint8_t *>(0x4cce80, all, one)) {
        uint8_t *const train = part_in(one, TRAINS), *const car = part_in(one, CARS);
        if (!(train || car) || in(one, STATE) != IS_STANDING) continue;
        Place place;
        place.most = 3.4028234663852886e+38f;
        tell(0x843c30, one + PLACE, &place);
        uint8_t column, row;
        tell(0x8bcc90, land, place.x, place.z, &column, &row);
        uint32_t way = 0;
        float near_by = 0.2f;
        ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t *, float *))0x6b69e0)(column, row, &way, &near_by);
        const uint32_t its_way = ask(train ? train : car, ITS_WAY);
        if (!way || !its_way || way == its_way) continue;
        uint32_t reference[5];
        in_place::reference_to(reference, one);
        const bool is_free = tell<uint8_t>(0x7a8f30, self, reference, 0u) != 0;
        of(0x40f730, reference);
        if (is_free) continue;
        const auto told = [](uint8_t *area, void *who) {   // (the wrong, who is in the way, nobody else)
            of(0x42e030, area + 4 + REFERENCE_SIZE);
            tell(0x40f6e0, area + 4, who);
            *(uint32_t *)area = WRONG;
        };
        call_in_place(in(in<void *>(self, 0), IN_THE_WAY), self, 4 + 2 * REFERENCE_SIZE, told, one);
        return 0;
    }
    return 1;
}

// ---- 0xc54dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall texture_made(uint8_t *self, const Block &name, uint32_t how, int32_t kind) {   // made at once where its kind says so
    g_repeats_zzzzw++;
    struct Half { uint8_t is_there; uint32_t unknown4[4], more[2]; uint32_t unknown1c; };
    enum : uint32_t { KIND = 4, HELD = 0x28, ITSELF = 0x34, NAME = 0x38, HOW = 0x3c, HALVES = 0x4c, LIST = 0xcc, IS_LARGE = 0xb8, SURFACE = 0xe8, KINDS = 0x10f3208, KINDS_MANY = 15, MADE_MANY = 0x13e6c3c };
    struct Kind { uint8_t is_kept, is_later, unknown2[0xa]; };
    static_assert(sizeof(Half) == 0x20);
    enum Flags : uint32_t { HAS_SHAPE = 2, IS_KEPT = 0x40, IS_OPEN = 0x2000, IS_COUNTED = 0x20000 };
    const auto nought = [self](uint32_t from, uint32_t to) { for (uint32_t i = from; i <= to; i += 4) in(self, i) = 0; };
    in(self, 0) = 0xfb73d8;
    in<int32_t>(self, KIND) = kind;
    nought(8, 0x20);
    in(self, HELD) = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0xca24f0)(1, 1);
    in<void *>(self, ITSELF) = self;
    in<Block>(self, NAME) = ((Block(__fastcall *)(uint8_t))0xbd0520)(1);
    in(self, HOW) = how;
    in(self, 0x40) = in(self, 0x48) = 0;
    in(self, 0x44) = ~0u;
    for (uint32_t i = 0; i < 3; i++) {
        Half &half = in<Half[3]>(self, HALVES)[i];
        half.is_there = 0;
        for (uint32_t &one : half.unknown4) one = 0;
        half.more[0] = half.more[1] = 0;
        half.unknown1c = 0;
    }
    nought(0xac, 0xb0);
    in(self, 0xbc) = 0;
    in(self, 0xc4) = ~0u;
    in(self, 0xc8) = 0;
    list_begun(&in(self, LIST));
    in(self, 0xe4) = 0;
    nought(0xec, 0xf4);
    if (kind == -1) __builtin_debugtrap();
    nought(0x2c, 0x30);
    text_shared(in<Block>(self, NAME), name);
    self[IS_LARGE] = of<uint8_t>(0xc505b0, self);
    if (in<int32_t>(self, KIND) <= -1) __builtin_debugtrap();
    if (in<int32_t>(self, KIND) >= (int32_t)KINDS_MANY) __builtin_debugtrap();
    const Kind &its = at<Kind[KINDS_MANY]>(KINDS)[in<int32_t>(self, KIND)];
    void *&surface = in<void *>(self, SURFACE);
    if (!its.is_kept || its.is_later) {
        surface = nullptr;
        return self;
    }
    ((uint32_t(__fastcall *)(void *, void *, uint32_t))0xc539c0)(&surface, self + NAME, 0);
    ask(surface, 0, 1u);
    void *const one = surface;
    uint32_t &flags = in(one, 0x10);
    if (!(flags & HAS_SHAPE)) return self;
    if (!(flags & IS_OPEN)) {
        ask(in<void *>(one, 0x28), 8);
        if (!(flags & IS_COUNTED)) {
            at(MADE_MANY)++;
            flags |= IS_COUNTED;
        }
        ask(in<void *>(one, 0x28), 4);
    }
    in(surface, 0x10) |= IS_KEPT;
    of(0xc51760, (uint8_t *)surface + 0x2c);
    ended_too(surface);
    surface = nullptr;
    return self;
}

// ---- 0x7b6180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall cheers_made(uint8_t *self, uint8_t *maker) {   // the only one: the one before it is ended
    g_repeats_zzzzw++;
    enum : uint32_t { OWN_MAKER = 0x1306d5c, IS_TOLD = 4, THE_ONE = 0x1306cd0, HEARS = 4, HEARS_TOO = 0x10, SMALL = 0x30, LARGER = 0x34 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + HEARS, at(0x10ec9e4));
    of(0x8fb150, self + HEARS_TOO);
    static const uint32_t TABLES[][2] = {{0, 0xf718b8}, {HEARS, 0xf718b0}, {HEARS_TOO, 0xf718a4}};
    tables_set(self, TABLES);
    tell(0xcded30, self + 0x1c, 0u, 0x80u);
    in(self, 0x3c) = in(self, 0x40) = 0;
    in(self, 0x44) = 1;
    for (uint32_t i = 0x4c; i <= 0x6c; i += 4) in(self, i) = 0;
    in(self, 0x70) = 1;
    in(self, 0x74) = 2;
    const auto sound = [](uint32_t from, uint32_t to, const char *first, const char *then) -> void * {   // (the texts are given for good)
        void *const room = memory(SMALL);
        if (!room) return nullptr;
        const Block fades = wide_text(first), goes_on = wide_text(then);
        return tell<void *>(0x40fb70, room, 0u, from, to, goes_on, fades);
    };
    in<void *>(self, 0x78) = sound(1, 0x11, "CheatBonusCheer1Fade", "CheatBonusCheer1Lp");
    in<void *>(self, 0x7c) = sound(4, 0x18, "CheatBonusCheer1Fade", "CheatBonusCheer1Lp");
    in<void *>(self, 0x80) = sound(0xa, 0x2a, "", "");
    in<void *>(self, 0x84) = made_in(LARGER, 0x40fb30, 2u, 7u);
    in<void *>(self, 0x88) = made_in(SMALL, 0x40fb00);
    in<void *>(self, 0x8c) = made_in(LARGER, 0x40fb30, 3u, 8u);
    in<void *>(self, 0x90) = made_in(SMALL, 0x40fa80);
    in<void *>(self, 0x94) = made_in(0x40, 0x410420, 0u);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + 0x98, 0xc, 6, 0x7b4e10, 0x7b4e80);
    self[0xe0] = 0;
    uint8_t *const known = maker ? maker : at<uint8_t *>(OWN_MAKER);
    if (!known[IS_TOLD]) kinds_told(known, {{0x1400128, HEARS}, {0x1339fc4, HEARS_TOO}});
    if (!maker) at<uint8_t *>(OWN_MAKER)[IS_TOLD] = 1;
    deleted(at<void *>(THE_ONE));
    at<void *>(THE_ONE) = self;
    in<void *>(self, 0x18) = made_in(SMALL, 0x7c0b40);
    in<void *>(self, 0x48) = made_in(0x180, 0x7b1930, 0u, 0u);
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x54c8b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6e, 0xd6, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZW::BurstHeard", 0x54c8b0, first_0x54c8b0, (&burst_heard), &g_repeats_zzzzw);
static const uint8_t first_0x89c780[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x54, 0x24, 0x08, 0x6a, 0xff, 0x68, 0x16};
REWRITE("RepeatsZZZZW::LettersShared", 0x89c780, first_0x89c780, (&letters_shared), &g_repeats_zzzzw);
static const uint8_t first_0x69ccf0[] = {0x6a, 0xff, 0x68, 0x81, 0xc5, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::BeingTypedSet", 0x69ccf0, first_0x69ccf0, (&being_typed_set), &g_repeats_zzzzw);
static const uint8_t first_0x69d9d0[] = {0x6a, 0xff, 0x68, 0x03, 0xc7, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::ReadingsTold", 0x69d9d0, first_0x69d9d0, (&readings_told), &g_repeats_zzzzw);
static const uint8_t first_0xa33800[] = {0x6a, 0xff, 0x68, 0x6b, 0xd2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::TrickBegun", 0xa33800, first_0xa33800, (&trick_begun), &g_repeats_zzzzw);
static const uint8_t first_0x733b90[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x14, 0x8b, 0x70, 0x0c, 0x33, 0xdb};
REWRITE("RepeatsZZZZW::RideShownNoMore", 0x733b90, first_0x733b90, (&ride_shown_no_more), &g_repeats_zzzzw);
static const uint8_t first_0x43fbc0[] = {0x6a, 0xff, 0x68, 0x43, 0x92, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::BigViewEnded", 0x43fbc0, first_0x43fbc0, (&big_view_ended), &g_repeats_zzzzw);
static const uint8_t first_0x9c9fa0[] = {0x6a, 0xff, 0x68, 0x2f, 0x44, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::FlatRideEnded", 0x9c9fa0, first_0x9c9fa0, (&flat_ride_ended), &g_repeats_zzzzw);
static const uint8_t first_0x7875d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x74, 0x25, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZW::PageShown", 0x7875d0, first_0x7875d0, (&page_shown), &g_repeats_zzzzw);
static const uint8_t first_0xa40080[] = {0x83, 0xec, 0x48, 0x53, 0x8a, 0xda, 0x84, 0xdb, 0x56, 0x88, 0x5c, 0x24, 0x08, 0x8b};
REWRITE("RepeatsZZZZW::ShadingFound", 0xa40080, first_0xa40080, (&shading_found), &g_repeats_zzzzw);
static const uint8_t first_0xa1bfe0[] = {0x6a, 0xff, 0x68, 0x14, 0xa6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::LineWritten", 0xa1bfe0, first_0xa1bfe0, (&line_written), &g_repeats_zzzzw);
static const uint8_t first_0x4824b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8d, 0x54};
REWRITE("RepeatsZZZZW::LinesDrawn", 0x4824b0, first_0x4824b0, (&lines_drawn), &g_repeats_zzzzw);
static const uint8_t first_0x821ae0[] = {0x6a, 0xff, 0x68, 0x48, 0xe7, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::PieceJoined", 0x821ae0, first_0x821ae0, (&piece_joined), &g_repeats_zzzzw);
static const uint8_t first_0xc6a480[] = {0x6a, 0xff, 0x68, 0xbe, 0x2d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::MenuMade", 0xc6a480, first_0xc6a480, (&menu_made), &g_repeats_zzzzw);
static const uint8_t first_0xc6cb20[] = {0x6a, 0xff, 0x68, 0xb2, 0x34, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::SubmenuMade", 0xc6cb20, first_0xc6cb20, (&submenu_made), &g_repeats_zzzzw);
static const uint8_t first_0x88c030[] = {0x6a, 0xff, 0x68, 0x85, 0x4d, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::SignMade", 0x88c030, first_0x88c030, (&sign_made), &g_repeats_zzzzw);
static const uint8_t first_0x7aa730[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x63, 0x66, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZW::CrossingIsFree", 0x7aa730, first_0x7aa730, (&crossing_is_free), &g_repeats_zzzzw);
static const uint8_t first_0xc54dc0[] = {0x6a, 0xff, 0x68, 0xc6, 0x20, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::TextureMade", 0xc54dc0, first_0xc54dc0, (&texture_made), &g_repeats_zzzzw);
static const uint8_t first_0x7b6180[] = {0x6a, 0xff, 0x68, 0x99, 0x6f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZW::CheersMade", 0x7b6180, first_0x7b6180, (&cheers_made), &g_repeats_zzzzw);
