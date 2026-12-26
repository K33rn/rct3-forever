// More of the same kind: a land's outline kept, trains found on the pieces beside one, options set by how good the machine is, lists shown,
// menus answered, windows that end.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzp;

enum : uint32_t { LAND = 0x1311650, MONEY = 0x1305dd8, RULES = 0x1306194 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
template <class T = void> T *or_made(uint32_t global, uint32_t maker) {
    T *const it = at<T *>(global);
    return it ? it : called<T *>(maker);
}
void refers_now(uint8_t *reference, void *object) {
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, object));
}
void refers_to_none(uint8_t *reference) {
    forget(reference);
    refer(reference, called<uint8_t *>(0x805750));
}
void put_first(Node *list, Node *node) {
    node->next = list->next;
    list->next->prev = node;
    node->prev = list;
    list->next = node;
}
void unlinked(Node *link) {   // where it is in a list
    if (!link || !link->prev || !link->next || link->next->prev != link || link->prev->next != link) return;
    link->next->prev = link->prev;
    link->prev->next = link->next;
    link->next = link->prev = nullptr;
}
void window_none(uint8_t *window) {   // (a window without any within)
    uint8_t *const ends = window + 0xb0;
    in(ends, 4) = in(ends, 8) = in(ends, 0xc) = in(ends, 0x14) = 0;
    in<void *>(ends, 0x10) = ends;
    in<void *>(ends, 0) = ends + 0xc;
}
struct Colour { uint32_t all; };   // (given in place)

// ---- 0x7a0930 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall goes_to(uint8_t *self, uint8_t *wish) {   // an animal, to where a wish of its can be met
    g_repeats_zzzzp++;
    enum : uint32_t { HANDLE = 4, HOW = 0x28, IS_RUNNING = 2, WHAT = 0x2c, STATE = 0x30, GOES = 1, PLACE = 0x12f4f30, MEETS = 0x50c, AIM = 0x1bc };
    void *const place = part_of(wish + HANDLE, PLACE);
    refers_now(self + MEETS, ask<void *>(ask<void *>(place, 0x38, self, in(wish, WHAT)), 0x18));
    alignas(16) struct { float x, y, z, most; } where;
    where.most = 3.40282347e+38f;
    if (!ask<uint8_t>(place, 0x30, &where, 1u) || !tell<uint8_t>(0x7c9e60, self, &where)) {
        refers_to_none(self + MEETS);
        return false;
    }
    refers_as(self + AIM, wish);
    const bool is_running = in(wish, HOW) & IS_RUNNING;
    of(is_running ? 0x79df20 : 0x79df50, self);
    tell(0x7ec730, self, is_running ? 2u : 1u);
    in(wish, STATE) = GOES;
    return true;
}

// ---- 0xa03630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shape { int32_t left, top, right, bottom, how; };
uint8_t *__fastcall chosen_land_kept(const Block *name, const Shape *within, uint32_t a) {   // the squares that are chosen, by a name
    g_repeats_zzzzp++;
    struct Cell { uint8_t unknown0[0x12], how, unknown13[5]; };
    struct Ground { uint32_t unknown0; uint8_t wide, deep, unknown6[0x1e]; Cell *cells; };
    static_assert(sizeof(Cell) == 0x18 && offsetof(Ground, cells) == 0x24);
    enum : uint32_t { IS_CHOSEN = 8, NAME = 0x40, WIDE = 0x44, DEEP = 0x48, SQUARES = 0x60, HEIGHTS = 0x68 };
    if (!at(LAND)) {
        made_in(0x98, 0x8d63a0, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), 0x5au, 0x5au);
    }
    void *const land = at<void *>(LAND);
    made_known(land);
    Ground *const ground = in<Ground *>(land, 0x54);
    uint8_t left = ground->wide, top = ground->deep, right = 0, bottom = 0;
    for (uint32_t z = 0; z < ground->deep; z++)
        for (uint32_t x = 0; x < ground->wide; x++) {
            if (!(ground->cells[z * ground->wide + x].how & IS_CHOSEN)) continue;
            if (x < left) left = x;
            if (z < top) top = z;
            if (x > right) right = x;
            if (z > bottom) bottom = z;
        }
    if (left > right || top > bottom) return nullptr;
    const uint32_t nowhere[2] = {0, 0};
    uint8_t *const made = (uint8_t *)made_in(0x90, 0xa02e50, 0u, nowhere);
    text_shared(in<Block>(made, NAME), *name);
    in(made, WIDE) = right - left + 1;
    in(made, DEEP) = bottom - top + 1;
    if (within) {
        in(made, 0x50) = left - within->left;
        in(made, 0x54) = within->how;
        in(made, 0x4c) = top - within->top;
        in(made, 0x58) = (right < within->right ? within->right : right) - (left > within->left ? within->left : left);
        in(made, 0x5c) = (bottom < within->bottom ? within->bottom : bottom) - (top > within->top ? within->top : top);
    }
    tell(0x671ab0, made + SQUARES, in(made, WIDE) * in(made, DEEP));
    for (int32_t z = 0; z <= bottom - top; z++)
        for (int32_t x = 0; x <= right - left; x++) in<uint8_t *>(made, SQUARES)[z * in<int32_t>(made, WIDE) + x] = ground->cells[(top + z) * ground->wide + left + x].how >> 3 & 1;
    {
        struct { uint8_t finder[0x68]; void *found; uint8_t more[0x400]; } corners;
        void *const its = tell<void *>(0xa008f0, &corners, (uint32_t)left, (uint32_t)top, (uint32_t)right, (uint32_t)bottom, ground);
        tell(0xa02a00, its, made + HEIGHTS, a);
        if (corners.found) {
            freed(corners.found);
            corners.found = nullptr;
        }
        of(0x4882d0, &corners);
    }
    made_known(made);
    return made;
}

// ---- 0x5aa370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall cars_beside(uint8_t *self, void *car, uint8_t *to) {   // those that wait at a station's next pieces, listed; not when one has none
    g_repeats_zzzzp++;
    enum : uint32_t { RIDE_KEPT = 0x360, PIECE_AT = 0x14, X = 0x64, Z = 0x68, FLAGS = 0xe4, IS_LOOKED_AT = 2, CARS_MANY = 0x6b0, DOES = 0x60, LIST = 0x10 };
    enum Does : uint32_t { WAITS = 7, IS_SHUT = 0x3f, IS_STILL = 0x41 };
    uint8_t *const ride = other<RIDE>(self, RIDE_KEPT);
    uint8_t *const piece = in<uint8_t *>(tell<void *>(0x59e1f0, ride, of(0x5644e0, car)), PIECE_AT);
    struct { Node first, last; } beside;
    beside.first.next = &beside.last;
    beside.first.prev = nullptr;
    beside.first.value = nullptr;
    beside.last.next = nullptr;
    beside.last.prev = &beside.first;
    beside.last.value = nullptr;
    uint32_t finder[16];
    tell(0x5a2010, finder, in(piece, X), in(piece, Z), &beside.first, piece);
    static const int8_t WAYS[][2] = {{0, 0}, {-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const auto &way : WAYS) tell(0x5aa220, finder, (int32_t)way[0], (int32_t)way[1]);
    const auto waits_at = [](uint8_t *design, uint32_t place) -> uint8_t * {
        for (int32_t i = 0; i < in<int32_t>(design, CARS_MANY); i++) {
            uint8_t *const its = tell<uint8_t *>(0x5a7300, design, i);
            const uint32_t does = in(its, DOES);
            if ((does == WAITS || does == IS_SHUT || does == IS_STILL) && of(0x5644e0, its) == place) return its;
        }
        return nullptr;
    };
    bool is_all = true;
    for (const Node *node = beside.first.next; is_all && node->next; node = node->next) {
        void *const its_piece = node->value;
        if (!its_piece) continue;
        void *const track = of<void *>(0x5d48d0, of<void *>(0x5c0040, its_piece));
        uint8_t *const design = of<uint8_t *>(0x59acc0, track);
        if (!(in(design, FLAGS) & IS_LOOKED_AT)) {
            in(design, FLAGS) |= IS_LOOKED_AT;
            ask(design, 0x2c);
        }
        for (int32_t i = 0; i < of<int32_t>(0x59c8a0, track); i++) {
            if (in<void *>(tell<void *>(0x59c8d0, track, i), PIECE_AT) != its_piece) continue;
            uint8_t *const its_car = waits_at(design, i);
            if (!its_car) {
                is_all = false;
                break;
            }
            Node *const added = (Node *)memory(sizeof(Node));
            if (added) added->value = its_car;
            put_first(in<Node *>(to, LIST), added);
        }
    }
    while (beside.first.next->next) {
        Node *const node = beside.first.next;
        unlinked(node);
        destroyed(node);
    }
    of(0x4882d0, finder);
    return is_all;
}

// ---- 0xc6be00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall choices_made(uint8_t *self, uint32_t of_what, uint32_t) {   // the list that a box opens
    g_repeats_zzzzp++;
    enum : uint32_t { FADES = 0xc8, SCALE = 0xd8, SHADE = 0xe0, LIST = 0x100, OWNER = 0x104 };
    {
        const Text name(wide_text("DDHelper"));
        tell(0xc65f20, self, &name, 0x53u);
        window_none(self);
        in<float>(self, FADES) = 0.04f;
        in(self, 0xd0) = in(self, 0xd4) = 0;
        in<float>(self, SCALE) = 1;
        in(self, 0xdc) = 0;
        in(self, SHADE) = 0xff202020;
        in(self, 0xe4) = 0;
        in(self, 0xf0) = in(self, 0xf4) = 0;
        self[0xf8] = 0;
    }
    in(self, 0) = 0xfb8b38;
    in(self, OWNER) = of_what;
    void *list = memory(0x100);
    if (list) {
        const Text name(wide_text("DDListBox"));
        list = tell<void *>(0xc6ba50, list, &name, 0u, 0u, 0x18010u, 0u, 0.016f, Colour{0xfff0f0f0});
    }
    in<void *>(self, LIST) = list;
    tell(0xc67710, self, list);
    return self;
}

// ---- 0x9d26f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_added(uint8_t *self, uint32_t a, uint32_t b, uint32_t, uint32_t) {   // to those that a model has
    g_repeats_zzzzp++;
    enum : uint32_t { OF_WHAT = 4, ALL = 8, ROOM = 0xc, MANY = 0x10, MORE = 0x14, HOW_LOUD = 0x12f0168, LOUD = 0x10edd40 };
    if (in<int32_t>(self, MANY) >= in<int32_t>(self, ROOM)) tell(0x9ce5e0, self + ALL, in(self, MANY) + MORE);
    void *const made = made_in(0x64, 0x47d160, 0u, 0u, in(self, OF_WHAT), a, b, 0u);
    const auto it = [self]() -> uint8_t *& { return in<uint8_t **>(self, ALL)[in(self, MANY)]; };
    it() = (uint8_t *)made;
    {
        Text number, name;
        joined("PMSoundData", &name.block, *numbered(&number.block, in(self, MANY)));
        text_shared(in<Block>(it(), 0x44), name.block);
        let_go(name.handed_over());
        let_go(number.handed_over());
    }
    uint8_t *const its = it();
    const uint32_t kind = in(its, 0x18);
    in<float>(its, 0x14) = 0.5f;
    float &loud = in<float>(in<void *>(its, 0xc), 0x58);
    if (at<uint32_t[]>(HOW_LOUD)[kind]) loud = at<const float>(0xf264e0);
    else loud = (float)((Exact)at<const float[]>(LOUD)[kind] * at<const float>(0xf2651c));
    uint8_t *const sound = in<uint8_t *>(its, 0xc);
    in<float>(sound, 0x80) = 60;
    in<float>(sound, 0x84) = 1000;
    in<float>(its, 0x1c) = 1100;
    sound[0x54] = 1;
    its[0x10] = 1;
    if (!in(its, 0x18)) {
        its[0x12] = 1;
    } else if (!its[0x11]) {
        uint8_t *const now = in<uint8_t *>(its, 0xc);
        tell(0xce4770, now, now + 0x50);
        its[0x11] = 1;
        in(its, 0x30) = 0;
    }
    in(self, MANY)++;
}

// ---- 0x482b70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall distortion_made(uint8_t *self, uint8_t *maker) {   // of the picture: chance in every one of its places
    g_repeats_zzzzp++;
    enum : uint32_t { LISTENS = 4, WIDE = 0x24, HIGH = 0x28, CHANCES = 0x2c, LOOK = 0x30, MAKER = 0x12f4614, KIND = 0x1400128, HEARS = 0x10ec9e4, LOOKS = 0x13d0e04, CARD = 0x13d3184, IS_ON = 0x12f460c, DISTORTS = 0x1d };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + LISTENS, at(HEARS));
    in(self, 0) = 0xf2dfac;
    in(self, 4) = 0xf2dfa4;
    in(self, 0xc) = in(self, 0x10) = 0;
    in(self, 0x14) = 1;
    in(self, 0x18) = in(self, 0x1c) = in(self, 0x20) = 0;
    in(self, WIDE) = 20;
    in(self, HIGH) = 16;
    in(self, CHANCES) = 0;
    {
        const Text name(made_by(0xbcfb10, "ScreenDistortion"));
        in(self, LOOK) = tell(0xbdf160, at<void *>(LOOKS), &name);
    }
    ::made_known(maker, MAKER, KIND, LISTENS);
    const uint32_t is_on = at(CARD) != 1;
    at(IS_ON) = is_on;
    if (!is_on) ((void(__fastcall *)(uint32_t, uint32_t))0x4797b0)(DISTORTS, 0);
    in<void *>(self, CHANCES) = room_for_many(in(self, WIDE) * in(self, HIGH) * sizeof(float));
    for (int32_t y = 0; y < in<int32_t>(self, HIGH); y++)
        for (int32_t x = 0; x < in<int32_t>(self, WIDE); x++) {
            const float chance = called<float>(0x475180);
            in<float *>(self, CHANCES)[in<int32_t>(self, WIDE) * y + x] = chance;
        }
    return self;
}

// ---- 0x5e1f20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_taken_over(uint8_t *self, uint8_t *from) {   // those of another track, and its lists in exchange
    g_repeats_zzzzp++;
    enum : uint32_t { PIECES = 0xdc, ONE = 0x1c, ITS_TABLE = 0xf36f64, ENDED = 0x5ab1e0, KEEPS = 0x510800 };
    const int32_t many = in<int32_t>(from, 4);
    if (many > 0) {
        tell(0x5e1500, self + PIECES, many);
        for (int32_t i = 0; i < many; i++) {
            uint8_t *const its = in<uint8_t *>(from, 0) + i * ONE;
            tell(KEEPS, in<uint8_t *>(self, PIECES) + i * ONE, its);
            kept_where(ITS_TABLE, nullptr, KEEPS, [from, i] { return in<uint8_t *>(from, 0) + i * ONE; });
        }
        if (uint8_t *const all = in<uint8_t *>(from, 0)) {   // (how many is before the first)
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, ONE, in(all - 4, 0), ENDED);
            freed(all - 4);
        }
        in(from, 0) = 0;
        in(from, 4) = 0;
    }
    struct List { void *all; int32_t many; };
    const auto exchanged = [self, from](uint32_t its, uint32_t own) {
        List &theirs = in<List>(from, its), &here = in<List>(self, own);
        if (theirs.many <= 0) return;
        const List before = theirs;
        theirs = here;
        here = before;
    };
    exchanged(8, 0xe4);
    exchanged(0x10, 0xec);
    exchanged(0x18, 0xf4);
    exchanged(0x18, 0xf4);   // (and back)
}

// ---- 0x82bdd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_deleted(uint8_t *self) {   // when it may be
    g_repeats_zzzzp++;
    enum : uint32_t { STATE = 0x70, SCENARIO = 7, HELP = 0x5c, SAYS_SO = 4, PLACE = 0x120, MODEL = 0x40 };
    const auto says = [](uint32_t kind, const char *what) { box_says(made_in(0x98, 0x6a5e20, kind, 0u, 0u), what); };
    if (!tell<uint8_t>(0x828b90, self, 0u)) {
        says(0x182b294, "NotOwned");
        return;
    }
    const auto design = [self] { return of<uint8_t *>(0x8277a0, self); };
    if (in(called<void *>(0x440fd0), STATE) != SCENARIO && or_made<uint8_t>(RULES, 0x708520)[HELP] & SAYS_SO && !in(in<void *>(design(), 0xcc), 0x48)) {
        says(0x40718a1, "Scenery_CantDelete_TreeHelp");
        return;
    }
    if (!tell<uint8_t>(0x6b8a40, design() + MODEL, 0u)) {
        of(0x6bdf10, or_made(MONEY, 0x6c1da0));
        return;
    }
    uint8_t *const its = design();
    const uint32_t place[3] = {in(self, PLACE), in(self, PLACE + 4), in(self, PLACE + 8)};
    of(0x6c34e0, ask<const void *>(its + MODEL, 4), place);
    deleted(self);
}

// ---- 0x6392e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall options_set(int32_t level) {   // all as they are best for a machine as good as this
    g_repeats_zzzzp++;
    enum : uint32_t { LEVELS = 0xf488b0, LEVEL_SIZE = 0x8c, SCREENS = 0x12f4618, LIGHTS = 0x133a2bc, SHADOWS = 0x10edca0 };
    const uint8_t *const its = &at<const uint8_t>(LEVELS + level * LEVEL_SIZE);
    const auto word = [its](uint32_t offset) { return *(const uint32_t *)(its + offset); };
    const auto number_set = [](uint32_t option, uint32_t to) { ((void(__fastcall *)(uint32_t, uint32_t, uint32_t))0x4796f0)(option, 0, to); };
    const auto switched = [](uint32_t option, uint8_t to) { ((void(__fastcall *)(uint32_t, uint32_t))0x4797b0)(option, to); };
    const auto chosen_as = [](uint32_t option, uint32_t to) { ((void(__fastcall *)(uint32_t, uint32_t))0x479630)(option, to); };
    struct Size { uint32_t wide, high; };
    Size wanted = {word(4), word(8)};
    uint8_t *const screens = at<uint8_t *>(SCREENS);
    if ((int32_t)wanted.wide < 0x400 && level > 0 && called<uint8_t>(0x4533c0)) wanted = {0x400, 0x300};
    {   // that very size, or the largest within it
        int32_t chosen = -1;
        Size best = {0, 0};
        const Size *const sizes = in<const Size *>(screens, 0x14);
        for (int32_t i = 0; i < in<int32_t>(screens, 0x1c); i++) {
            const Size &size = sizes[i];
            if (size.wide == wanted.wide && size.high == wanted.high) {
                chosen = i;
                break;
            }
            if (size.wide > wanted.wide || size.high > wanted.high) continue;
            if (chosen >= 0 && size.wide <= best.wide && size.high <= best.high) continue;
            chosen = i;
            best = size;
        }
        tell(0x4839a0, screens, sizes[chosen].wide, sizes[chosen].high);
    }
    tell(0x483850, screens, (uint32_t)screens[0], (uint32_t)its[0xc]);
    if (in(screens, 0xc)) tell(0x483ad0, screens, 0u);
    const uint32_t how_far = word(0x10);
    at(0x10f45d0) = how_far;
    at(0x10f45d4) = its[0xd] != 0;
    number_set(0x17, how_far);
    switched(0x19, its[0x14]);
    static const uint8_t NUMBERS[][2] = {{0x19, 0x18}, {0x1a, 0x1c}, {3, 0x20}, {5, 0x24}, {7, 0x28}, {9, 0x2c}, {0xb, 0x30}, {0xd, 0x34}, {0xf, 0x38}, {0x11, 0x3c}, {0x13, 0x40}, {0x15, 0x44}, {4, 0x48}, {6, 0x4c}, {8, 0x50}, {0xa, 0x54}, {0xc, 0x58}, {0xe, 0x5c}, {0x10, 0x60}, {0x12, 0x64}, {0x14, 0x68}, {0x16, 0x6c}};
    for (const auto &number : NUMBERS) number_set(number[0], word(number[1]));
    chosen_as(0xd, word(0x70) != 0);
    static const uint8_t SWITCHES[][2] = {{0x10, 0x74}, {0x11, 0x75}, {0x12, 0x76}, {0x13, 0x7a}, {0x2e, 0x77}, {0x34, 0x78}}, MORE[][2] = {{0xa, 0x7f}, {0xb, 0x80}, {0xc, 0x81}, {0x4e, 0x82}, {0xd, 0x83}};
    for (const auto &one : SWITCHES) switched(one[0], its[one[1]]);
    of(0x9402f0, &at(LIGHTS));
    switched(7, its[0x7d]);
    switched(8, at(LIGHTS + 8) != 0);
    switched(9, 0);
    for (const auto &one : MORE) switched(one[0], its[one[1]]);
    number_set(0x1b, word(0x88));
    if (level < 3) switched(0x1c, 0);
    const bool has_shadows = at(SHADOWS) != 0;
    called(0x47b570);
    switched(0x3d, has_shadows);
    chosen_as(0x16, level);
}

// ---- 0x4c9260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall page_chosen(uint8_t *self, int32_t which) {   // of a window with several
    g_repeats_zzzzp++;
    enum : uint32_t { TITLE = 0x160, PAGE = 0x17c, WHICH = 0x180, HEADING = 0x114, NAMES = 0x12f4cb8, LOOKS = 0x12f4d78, EACH = 0x1c, CHILD = 6 };
    if (which == in<int32_t>(self, WHICH)) return;
    deleted(in<void *>(self, PAGE));
    in<int32_t>(self, WHICH) = which;
    static const struct { uint32_t kind, is_second; } PAGES[] = {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 1}, {5, 0}};
    if ((uint32_t)which <= 6) in<void *>(self, PAGE) = made_in(0x160, 0x4b7ad0, PAGES[which].kind, PAGES[which].is_second, 0u, 0u);
    tell(0x6b1330, in<void *>(self, PAGE), (uint32_t)CHILD, self);
    {
        const Text name(wide_or_none(at<const uint16_t *>(NAMES + in(self, WHICH) * EACH)));
        text_shared(in<Block>(in<void *>(self, TITLE), HEADING), name.block);
    }
    ask(self, 0x100, LOOKS + in(self, WHICH) * EACH);
}

// ---- 0x596e10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall stock_bought(uint8_t *self, int32_t which, uint32_t how) {   // a kind of goods for a stall, no more than it may have, by tens
    g_repeats_zzzzp++;
    struct Goods { uint8_t *kind; int32_t many; };
    struct Stock { uint32_t unknown0; int32_t many; Goods *all; };
    enum : uint32_t { STOCK = 0x1cc, FIRST = 0x44, SECOND = 0x48, THIRD = 0x4c, LINE_MOST = 0x400 };
    const auto goods = [self, which]() -> const Goods * {
        const Stock &stock = *in<const Stock *>(self, STOCK);
        return which < stock.many ? &stock.all[which] : nullptr;
    };
    if (which < 0 || which >= in<const Stock *>(self, STOCK)->many) return 0;
    uint8_t *const kind = goods()->kind;
    if (!kind) {
        char line[LINE_MOST];
        print(line, "Missing CID '%d' for stall '%s'", which, in(called<void *>(0xbb5160), 4));
        const Text title(wide_text("Missing CID")), message(wide_text(line));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title);
    }
    const int32_t many = goods()->many;
    int32_t least = in<int32_t>(kind, FIRST);
    if (least > in<int32_t>(kind, THIRD)) least = in<int32_t>(kind, THIRD);
    if (least > in<int32_t>(kind, SECOND)) least = in<int32_t>(kind, SECOND);
    return tell(0x595dd0, self, kind, many <= least ? many : whole((Exact)least * at<const float>(0xf28420)) / 10 * 10, how);
}

// ---- 0xae3470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall listed_by_name(uint8_t *self) {   // things, each with its name
    g_repeats_zzzzp++;
    enum : uint32_t { THINGS = 0, MANY = 4, NAMES = 8, THING = 0x13ce570, ITS_TABLE = 0xf956f4, KEEPS = 0xae1620 };
    const auto things = [self](int32_t i) { return in<Reference *>(self, THINGS) + i; };
    const auto names = [self](int32_t i) -> Block & { return in<Block *>(self, NAMES)[i]; };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        for (int32_t k = 0; k < i; k++) {
            uint8_t way = 0;
            if (tell<int32_t>(0xcd5640, &way, &names(i), &names(k)) <= 0) continue;
            Text name;
            name.block = names(i);
            name.block->holders++;
            text_shared(names(i), names(k));
            text_shared(names(k), name.block);
            uint8_t *const thing = things(i)->its<THING>();
            tell(KEEPS, things(i), things(k));
            kept_where(ITS_TABLE, thing, KEEPS, [&] { return things(k); });
        }
}

// ---- 0xa38860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall steps_window_ended(uint8_t *self) {
    g_repeats_zzzzp++;
    enum : uint32_t { ROWS = 0x138, MANY = 0x13c, NAMES = 0x164, LINK = 0xe8 };
    static const uint32_t TABLES[][2] = {{0, 0xf89d78}, {4, 0xf89d60}, {0xd4, 0xf89d58}, {0xdc, 0xf89d44}, {0xe4, 0xf89d3c}, {0xf4, 0xf89d38}, {0xf8, 0xf89d0c}, {0x118, 0xf89d00}};
    tables_set(self, TABLES);
    of(0xa36b40, self);
    struct Row { void *it; Node *link; };
    const auto rows = [self] { return in<Row *>(self, ROWS); };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        unlinked(rows()[i].link);
        deleted(rows()[i].it);
        destroyed(rows()[i].link);
    }
    if (rows()) {
        freed(rows());
        in(self, ROWS) = 0;
        in(self, MANY) = 0;
    }
    deleted(in<void *>(self, 0x130));
    deleted(in<void *>(self, 0x128));
    deleted(in<void *>(self, 0x140));
    static const uint16_t LISTS[] = {NAMES, ROWS};
    for (const uint32_t list : LISTS)
        if (void *const its = in<void *>(self, list)) {
            freed(its);
            in(self, list) = 0;
        }
    of(0x6b0150, self + 0xf8);
    in(self, 0xe4) = 0xf3cf10;
    unlinked((Node *)(self + LINK));
    of(0x6835a0, self + 0xdc);
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0x9dca50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall rides_named(uint8_t *self, const Block *none) {   // all that may be chosen, after what stands for none of them
    g_repeats_zzzzp++;
    enum : uint32_t { ALL = 0x12f4e4c, RULES_KEPT = 0x68, IS_ONLY_FIRST = 1 << 2, BOX = 0x104, LIST = 0x104, CHOICES = 0x108, REFERENCE_SIZE = 0x14, NAMES = 0x1c8 };
    enum Which : uint32_t { TRACKED = 0x12f5494, ENCLOSED = 0x13cde74, SHOP = 0x12f51b4, SHOW = 0x13d0680 };
    const bool is_only_first = in(or_made(MONEY, 0x6c1da0), RULES_KEPT) & IS_ONLY_FIRST;
    uint8_t *const list = in<uint8_t *>(self, BOX) + LIST;
    const auto next = [](void *it) { return tell<void *>(0x4cce80, at<void *>(ALL), it); };
    const auto may_be = [is_only_first](void *it) { return part_in(it, TRACKED) || (!is_only_first && (part_in(it, ENCLOSED) || part_in(it, SHOP) || part_in(it, SHOW))); };
    const auto named = [list](int32_t row, const Block &name) {
        text_shared(in<Block *>(list, NAMES)[row], name);
        of(0x6a0560, list);
    };
    int32_t many = 1;
    for (void *it = next(nullptr); it; it = next(it)) many += may_be(it);
    tell(0x5501e0, self + CHOICES, many);
    tell(0x6a0b20, list, many);
    named(0, *none);
    refers_to_none(in<uint8_t *>(self, CHOICES));
    int32_t row = 1;
    for (void *it = next(nullptr); it; it = next(it)) {
        if (!may_be(it)) continue;
        named(row, *of<const Block *>(0x4c0850, it));
        refers_now(in<uint8_t *>(self, CHOICES) + row * REFERENCE_SIZE, it);
        row++;
    }
    tell(0x6a0040, list, 0u);
}

// ---- 0xa21490 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall triggers_shown(uint8_t *self) {   // each of a step's: what it is, and of what
    g_repeats_zzzzp++;
    enum : uint32_t { CHOSEN = 0xf0, LIST = 0xf4, STEP = 0x84, TRIGGERS = 0x24, NAMES = 0x1c8 };
    const auto list = [self] { return in<void *>(self, LIST); };
    tell(0x6a0b20, list(), 0u);
    const Node *const step = in<const Node *>(in<void *>(self, CHOSEN), STEP);
    if (!step) return;
    const auto first = [step] { return in<const Node *>(step->value, TRIGGERS); };
    int32_t many = 0;
    for (const Node *node = first(); node->next; node = node->next) many++;
    tell(0x6a0b20, list(), many);
    int32_t row = 0;
    for (const Node *node = first(); node && node->next; node = node->next, row++) {
        struct Trigger { uint32_t kind; Block about; };
        const Trigger &its = *(const Trigger *)node->value;
        Text name;
        ((void(__fastcall *)(Text *, uint32_t, uint32_t))0xa20c50)(&name, its.kind, 1);
        {
            Text about;
            added(name.block, *joined(" - ", &about.block, ((const Trigger *)node->value)->about));
            let_go(about.handed_over());
        }
        void *const shows = list();
        text_shared(in<Block *>(shows, NAMES)[row], name.block);
        of(0x6a0560, shows);
    }
}

// ---- 0x6cd410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall research_hears(uint8_t *self, uint32_t what, uint32_t from) {   // less or more spent, one bought, a row chosen
    g_repeats_zzzzp++;
    enum : uint32_t { CLICKED = 0x14, SHOWN = 0xec, LESS = 0x118, ALL_OF_IT = 0x11c, BUYS = 0x120, ROWS = 0xe0, ROWS_MANY = 0xe4, BUTTON = 0x4c, ROW_SIZE = 0x50, WINDOW = 0x1305e20, SPENT = 0xd0, SHOWS = 0xd4, COSTS = 0x78, HAS = 0x10ef3b4, TOO_LITTLE = 0x130068c };
    const auto shown = [self] { return in<void *>(self, SHOWN); };
    if (!shown() || what != CLICKED) return false;
    const auto shown_anew = [] { ask(in<void *>(at<void *>(WINDOW), SHOWS), 8, 0u); };
    const auto new_message = [] { return made_in(0x98, 0x6a5e20, 0u, 1u, 0u); };
    if (from == in(self, LESS)) {
        tell(0x6c3870, shown(), 2u);
        Text says;
        tell(0x6c5f50, shown(), &says);
        if (says.block->length) {
            void *const box = new_message();
            const Block start = wide_text(""), title = wide_text("");
            box_asks(box, says.shared(), title, nullptr, ONE_BUTTON, start);
        }
        shown_anew();
    } else if (from == in(self, ALL_OF_IT)) {
        tell(0x6c3870, shown(), 6u);
        in<float>(at<void *>(WINDOW), SPENT) = 100;
        shown_anew();
    } else if (from == in(self, BUYS)) {
        void *const it = shown();
        if (in<int32_t>(it, COSTS) < at<int32_t>(HAS)) {
            of(0x6c3970, it);
            shown_anew();
        } else {
            void *const box = new_message();
            const Block start = wide_text(""), title = wide_text("");
            box_asks(box, wide_or_none(at<const uint16_t *>(TOO_LITTLE)), title, nullptr, ONE_BUTTON, start);
        }
    } else {
        for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) {
            if (in(in<uint8_t *>(self, ROWS) + i * ROW_SIZE, BUTTON) != from) continue;
            ask(tell<void *>(0x6c8180, at<void *>(WINDOW), in(shown(), 0x58), i), 0x48);
            break;
        }
    }
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7a0930[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x8b, 0x45, 0x08, 0x53, 0x56};
REWRITE("RepeatsZZZZP::GoesTo", 0x7a0930, first_0x7a0930, (&goes_to), &g_repeats_zzzzp);
static const uint8_t first_0xa03630[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x62, 0x87, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZP::ChosenLandKept", 0xa03630, first_0xa03630, (&chosen_land_kept), &g_repeats_zzzzp);
static const uint8_t first_0x5aa370[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x88, 0x30, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZP::CarsBeside", 0x5aa370, first_0x5aa370, (&cars_beside), &g_repeats_zzzzp);
static const uint8_t first_0xc6be00[] = {0x6a, 0xff, 0x68, 0x32, 0x32, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::ChoicesMade", 0xc6be00, first_0xc6be00, (&choices_made), &g_repeats_zzzzp);
static const uint8_t first_0x9d26f0[] = {0x6a, 0xff, 0x68, 0x4b, 0x4a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::SoundAdded", 0x9d26f0, first_0x9d26f0, (&sound_added), &g_repeats_zzzzp);
static const uint8_t first_0x482b70[] = {0x6a, 0xff, 0x68, 0xde, 0xe2, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::DistortionMade", 0x482b70, first_0x482b70, (&distortion_made), &g_repeats_zzzzp);
static const uint8_t first_0x5e1f20[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0x5f, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZP::PiecesTakenOver", 0x5e1f20, first_0x5e1f20, (&pieces_taken_over), &g_repeats_zzzzp);
static const uint8_t first_0x82bdd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb8, 0xf3, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZP::SceneryDeleted", 0x82bdd0, first_0x82bdd0, (&scenery_deleted), &g_repeats_zzzzp);
static const uint8_t first_0x6392e0[] = {0x83, 0xec, 0x18, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0xf5, 0x69, 0xf6, 0x8c, 0x00};
REWRITE("RepeatsZZZZP::OptionsSet", 0x6392e0, first_0x6392e0, (&options_set), &g_repeats_zzzzp);
static const uint8_t first_0x4c9260[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x80, 0x37, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZP::PageChosen", 0x4c9260, first_0x4c9260, (&page_chosen), &g_repeats_zzzzp);
static const uint8_t first_0x596e10[] = {0x6a, 0xff, 0x68, 0xb2, 0x1b, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::StockBought", 0x596e10, first_0x596e10, (&stock_bought), &g_repeats_zzzzp);
static const uint8_t first_0xae3470[] = {0x6a, 0xff, 0x68, 0x70, 0xbb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::ListedByName", 0xae3470, first_0xae3470, (&listed_by_name), &g_repeats_zzzzp);
static const uint8_t first_0xa38860[] = {0x6a, 0xff, 0x68, 0x38, 0xdc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::StepsWindowEnded", 0xa38860, first_0xa38860, (&steps_window_ended), &g_repeats_zzzzp);
static const uint8_t first_0x9dca50[] = {0xa1, 0xd8, 0x5d, 0x30, 0x01, 0x83, 0xec, 0x10, 0x85, 0xc0, 0x53, 0x55, 0x56, 0x57};
REWRITE("RepeatsZZZZP::RidesNamed", 0x9dca50, first_0x9dca50, (&rides_named), &g_repeats_zzzzp);
static const uint8_t first_0xa21490[] = {0x6a, 0xff, 0x68, 0x30, 0xad, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::TriggersShown", 0xa21490, first_0xa21490, (&triggers_shown), &g_repeats_zzzzp);
static const uint8_t first_0x6cd410[] = {0x6a, 0xff, 0x68, 0x1d, 0x1e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZP::ResearchHears", 0x6cd410, first_0x6cd410, (&research_hears), &g_repeats_zzzzp);
