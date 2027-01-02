// Pairs of functions that do the same for two kinds of things, the fifth lot found by likeness (tested by tools/equiv/tests/repeats_zzzzzzzzzk.inc).
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzk;

// ---- 0x67ec90 ----
struct Size { float wide, high; };
Size *__fastcall room_needed(uint8_t *self, uint32_t, Size *to) {   // (for one of two and what stands beside it)
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { INNER = 0xf0, ABOVE = 0xe8, BESIDE = 0xf4, PICTURE = 0xcc, SHOWN = 0xc, SIZE = 8, ITS_SIZE = 0x20 };
    Size inner;
    ask(in<void *>(self, INNER), ITS_SIZE, &inner);
    const auto size_of = [self](uint32_t at) { return in<Size>(in<void *>(in<void *>(in<void *>(self, at), PICTURE), SHOWN), SIZE); };
    const Size above = size_of(ABOVE), beside = size_of(BESIDE);
    const float one = kept((Exact)inner.wide + beside.wide);
    const Exact other = (Exact)above.wide + beside.wide;
    float high = beside.high;
    if (inner.high > high) high = inner.high;
    if (above.high > high) high = above.high;
    *to = {one > other ? one : kept(other), high};
    return to;
}

// ---- 0xbb5a60 ----
template <uint32_t NAME_OF, int32_t MANY> int32_t __fastcall which_named(Block *text) {   // (as many as there are when it is none)
    g_repeats_zzzzzzzzzk++;
    for (int32_t i = 0; i < MANY; i++) {
        const char *const letters = letters_of(*text);
        const char *const name = ((const char *(__fastcall *)(int32_t))NAME_OF)(i);
        if (((int(__cdecl *)(const char *, const char *))0xde22df)(letters, name) == 0) return i;
    }
    return MANY;
}

// ---- 0x4c3670 ----
// The next one in a queue told to go on, or the one before it asked to wait.
template <uint32_t QUEUED> uint8_t __fastcall queue_moved(uint8_t *self, uint32_t, uint8_t is_given_way) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { IS_TOLD = 0x3c, NOW_BEFORE = 0x54, IS_FREE = 0x79dff0, COUNTED = 0x79de70, FIRST_OF = 0x79f770, LEFT = 0x7a0b50, LOOKS = 0x7a2230, READY = 0x4de160, BEHIND = 1, AHEAD = 2 };
    uint8_t *const it = self + QUEUED;
    uint32_t way = BEHIND;
    if (ask<uint8_t>(it, IS_TOLD)) way = AHEAD;
    else of(READY, it);
    void *before = ask<void *>(it, NOW_BEFORE);
    if (before) {
        if ((is_given_way && of<uint8_t *>(FIRST_OF, before) == it) || !tell<uint8_t>(IS_FREE, before, 1u)) {
            tell(COUNTED, before, -1);
            return 1;
        }
        tell(LEFT, before, it);
    }
    ((void(__fastcall *)(void *, uint32_t, uint32_t))LOOKS)(it, way, 1);
    before = ask<void *>(it, NOW_BEFORE);
    if (!before) return 0;
    if (is_given_way) tell(COUNTED, before, -1);
    return 1;
}

// ---- 0xbd74d0 ----
// A table looked up by what its items come to: the first of each, the items, and the next of each.
struct Table { uint32_t unknown, many, used; uint32_t *first; void *items; uint16_t *next; };
void table_begun(Table &self, uint32_t many, uint32_t item) {
    self.many = many;
    self.used = 0;
    self.first = (uint32_t *)room_for_many(many * sizeof(uint32_t) + sizeof(uint32_t));
    self.items = room_for_many(self.many * item);
    self.next = (uint16_t *)room_for_many(self.many * sizeof(uint16_t));
    memset(self.first, 0, self.many * sizeof(uint32_t) + sizeof(uint32_t));
}
template <uint32_t SIZE_FOR, uint32_t ITEM> Table *__fastcall table_made(Table *self, uint32_t, const void *many) {
    g_repeats_zzzzzzzzzk++;
    table_begun(*self, of(SIZE_FOR, many), ITEM);
    return self;
}
template <uint32_t SIZE_FOR, uint32_t ITEM> void __fastcall table_anew(Table *self, uint32_t, const void *many) {
    g_repeats_zzzzzzzzzk++;
    freed(self->first);
    freed(self->items);
    freed(self->next);
    table_begun(*self, of(SIZE_FOR, many), ITEM);
}

// ---- 0xc183f0 ----
// Things by name that are all in one list, which is made with the first of them.
struct Listed { Listed *next, *before; void *its; };
struct Lists { Listed first, last; };
struct Named { uint32_t table; Block name; Listed link; uint32_t second_table; int32_t which; };
static_assert(__builtin_offsetof(Lists, last) == 0xc && __builtin_offsetof(Named, second_table) == 0x14);
void listed(Listed &link, uint32_t all_at) {
    Lists *&all = at<Lists *>(all_at);
    if (!all) {
        Lists *const made = (Lists *)memory(sizeof(Lists));
        if (made) {
            made->first = {&made->last, nullptr, nullptr};
            made->last = {nullptr, &made->first, nullptr};
        }
        all = made;
    }
    Listed *const before = all->last.before;
    link.next = before->next;
    before->next->before = &link;
    link.before = before;
    before->next = &link;
}
void named(Named &self, uint32_t table, const Text &name) {
    self.table = table;
    self.name = name.shared();
    self.link.its = &self;
}
Named *__fastcall named_made(Named *self, uint32_t, const Text *name) {
    g_repeats_zzzzzzzzzk++;
    named(*self, 0xfafc88, *name);
    listed(self->link, 0x13e33a8);
    return self;
}
Named *__fastcall named_choice_made(Named *self, uint32_t, const Text *name) {
    g_repeats_zzzzzzzzzk++;
    named(*self, 0xfafc8c, *name);
    self->second_table = 0xf270d4;
    self->which = -1;
    listed(self->link, 0x13e33a4);
    return self;
}

// ---- 0x454b50 ----
struct Lamp { uint8_t unknown[0x80], is_near, unknown81, is_off, unknown83[0xd]; };
static_assert(sizeof(Lamp) == 0x90);
struct Lamps { const Lamp *all; int32_t many; };
template <bool IS_NEAR> void __fastcall lamps_shown(const Lamps *self) {   // (as many as the device can, the others off)
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { DEVICE = 0x13d0db8, MOST = 0x14, LAMP = 0x88, IS_ON = 0x8c };
    void *const device = at<void *>(DEVICE);
    const int32_t most = ask<int32_t>(device, MOST, 1u), many = self->many;
    int32_t shown = 0;
    for (int32_t i = 0; i < many; i++) {
        const Lamp &lamp = self->all[i];
        if (lamp.is_off || (lamp.is_near != 0) != IS_NEAR) continue;
        ask(device, LAMP, shown, &lamp);
        ask(device, IS_ON, shown, 1u);
        if (++shown >= most) return;
    }
    for (; shown < most; shown++) ask(device, IS_ON, shown, 0u);
}

// ---- 0xcd2470 ----
Block *__fastcall number_in_words(Block *to, uint32_t, float number) {
    g_repeats_zzzzzzzzzk++;
    char text[0x80];
    print(text, words(0xf30590), (double)number);
    *to = wide_text(text);
    return to;
}
Block *__fastcall number_in_form(Block *to, const char *form, float number) {
    g_repeats_zzzzzzzzzk++;
    char text[0x80];
    print(text, form, (double)number);
    *to = wide_text(text);
    return to;
}
template <uint32_t FORM> Block *__fastcall whole_number_in_words(Block *to, uint32_t number) {
    g_repeats_zzzzzzzzzk++;
    char text[0x20];
    print(text, words(FORM), number);
    *to = wide_text(text);
    return to;
}
template <class T> void __fastcall whole_setting_written(uint8_t *self, uint32_t, char *to, uint32_t room) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { ITS = 4, FORM = 0xf28e5c };
    char text[0x64];
    print(text, words(FORM), (int32_t)*in<const T *>(self, ITS));
    ((char *(__cdecl *)(char *, const char *, uint32_t))0xddef30)(to, text, room);
    to[room - 1] = 0;
}

// ---- 0xa1edc0 ----
template <uint32_t TOLD> void __fastcall choice_told(void *self, uint32_t, const uint8_t *chosen, uint8_t is_on, uint8_t is_new) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { NAME = 0x20, ENDED = 0xa1b2a0 };
    struct { Block name; uint8_t is_on, is_new; Listed link; } choice;
    choice.name = in<const Text>((void *)chosen, NAME).shared();
    choice.is_on = is_on, choice.is_new = is_new;
    choice.link = {nullptr, nullptr, &choice};
    tell(TOLD, self, &choice);
    of(ENDED, &choice);
}

// ---- 0x58abb0 ----
struct Corner { Place place; uint32_t unknown[6]; };
struct Corners { int32_t many; const Corner *all; };
Place *corner_placed(void *self, Place *to, int32_t which, uint32_t by) {   // (placed by where the piece is now)
    enum : uint32_t { PLACES = 0x58a7a0, CORNERS = 4, POSE = 0x10 };
    tell(PLACES, self, by);
    const Corners &corners = *in<const Corners *>(self, CORNERS);
    const Place &its = corners.all[which < 0 ? corners.many - 1 : which].place;
    const float(&m)[4][4] = in<const float[4][4]>(self, POSE);
    const Exact x = (((Exact)its.z * m[2][0] + (Exact)its.y * m[1][0]) + (Exact)its.x * m[0][0]) + m[3][0];
    const Exact y = (((Exact)its.z * m[2][1] + (Exact)its.x * m[0][1]) + (Exact)its.y * m[1][1]) + m[3][1];
    const Exact z = (((Exact)its.z * m[2][2] + (Exact)its.x * m[0][2]) + (Exact)its.y * m[1][2]) + m[3][2];
    *to = {kept(x), kept(y), kept(z)};
    return to;
}
Place *__fastcall a_corner_placed(void *self, uint32_t, Place *to, int32_t which, uint32_t by) {
    g_repeats_zzzzzzzzzk++;
    return corner_placed(self, to, which, by);
}
Place *__fastcall last_corner_placed(void *self, uint32_t, Place *to, uint32_t by) {
    g_repeats_zzzzzzzzzk++;
    return corner_placed(self, to, -1, by);
}

// ---- 0x7fbb50 ----
// A thing read by its number, and then by each that reads a part of it.
struct Stream { uint32_t unknown; int32_t at, from, to; uint32_t unknown10; uint8_t bytes[4]; };
struct Readers { uint8_t *its; void **all; int32_t many; };
uint64_t number_read(Stream &from) {
    uint64_t number;
    const int32_t at = from.at, size = sizeof(number);
    if (at >= from.from && at + size <= from.to) {
        memcpy(&number, from.bytes + (at - from.from), size);
        from.at = at + size;
    } else tell(0x809210, &from, &number, size);
    return number;
}
template <class F> uint32_t thing_read(const Readers &self, Stream *from, void *by, F made) {
    enum : uint32_t { KNOWN_BY = 0x808840, READS = 4 };
    const uint64_t number = number_read(*from);
    uint32_t thing = 0;
    if (self.its) thing = made(self.its, tell<uint64_t>(KNOWN_BY, by, number));
    for (int32_t i = 0; i < self.many; i++) ask(self.all[i], READS, thing, from, by);
    return thing;
}
uint32_t __fastcall thing_read_by(const Readers *self, uint32_t, Stream *from, void *by, uint32_t how) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { MAKES = 0x1c };
    return thing_read(*self, from, by, [how](uint8_t *its, uint64_t known) { return ((uint32_t(__fastcall *)(uint32_t, uint32_t))in(its, MAKES))((uint32_t)known, how); });
}
uint32_t __fastcall thing_read_whole(const Readers *self, uint32_t, Stream *from, void *by) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { MAKES = 0x38 };
    return thing_read(*self, from, by, [](uint8_t *its, uint64_t known) { return tell(in(its, MAKES), its, known); });
}

// ---- 0x6d83c0 ----
void class_begun(uint8_t *maker, uint32_t own) {   // (told once)
    uint8_t *const its = maker ? maker : at<uint8_t *>(own);
    if (!its[4]) ask(its, 4);
    if (!maker) at<uint8_t *>(own)[4] = 1;
}
void *__fastcall window_made(uint8_t *self, uint32_t, uint8_t *maker, uint32_t a, uint32_t b) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { OWN = 0x1305fbc };
    tell(0x6d68c0, self, maker ? maker : at<uint8_t *>(OWN), a, b);
    in(self, 0) = 0xf64730, in(self, 4) = 0xf64728, in(self, 0x40) = 0xf64708;
    class_begun(maker, OWN);
    return self;
}
void *__fastcall window_made_other(uint8_t *self, uint32_t, uint8_t *maker, uint32_t a, uint32_t b) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { OWN = 0x130606c };
    tell(0x6d7450, self, maker ? maker : at<uint8_t *>(OWN), a, b, 0u);
    in(self, 0) = 0xf64c90, in(self, 4) = 0xf64c8c, in(self, 0x40) = 0xf64c6c;
    class_begun(maker, OWN);
    return self;
}

// ---- 0xc0dc80 ----
// What was said of an effect by name, let go: its values when nothing else has them, its name.
void to_pool(void *room) { tell(0xca1f80, at<uint8_t *>(0x13e3318) + 4, room); }
void value_gone(uint16_t *value) {
    if (!value || --*value) return;
    of(0xc09bf0, value);
    to_pool(value);
}
template <uint32_t TABLE, uint32_t VALUES, uint32_t UNLISTED> void __fastcall said_gone(uint8_t *self) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { LINK = 4, NAME = 0x10, VALUE = 0x14 };
    in(self, 0) = TABLE;
    for (uint32_t i = 0; i < VALUES; i++) value_gone(in<uint16_t *>(self, VALUE + i * sizeof(void *)));
    of(UNLISTED, self + LINK);
    if (void *const name = in<void *>(self, NAME)) to_pool(name);
}

// ---- 0x401110 ----
uint16_t *__fastcall letter_to_change(Block *self, uint32_t, int32_t which) {
    g_repeats_zzzzzzzzzk++;
    if (which < 0) __debugbreak();
    return &own_letter(*self, which);
}
char *__fastcall byte_to_change(Text *self, uint32_t, int32_t which) {
    g_repeats_zzzzzzzzzk++;
    if (which < 0) __debugbreak();
    return &own_byte((Text &&)*self, which);
}

// ---- 0xc6b2a0 ----
// A pose given to a shape: how strongly each of its movements is to show.
int32_t movements_of(uint8_t *self) {
    enum : uint32_t { MOVES = 0xe0, MOVEMENTS = 0xb0 };
    int32_t many = 0;
    for (const Listed *one = in<const Listed *>(in<void *>(self, MOVES), MOVEMENTS); one && one->next; one = one->next) many++;
    return many;
}
void strengths_given(uint8_t *self, uint8_t *to) {
    enum : uint32_t { MOVES = 0xe0, ROOM = 0xc6adb0, STRENGTH = 0xc637c0, SET = 0xc64ce0, POSED_BY = 0xf4 };
    tell(ROOM, to, movements_of(self));
    for (int32_t i = 0; i < movements_of(self); i++) tell(SET, to, i, kept(tell<Exact>(STRENGTH, in<void *>(self, MOVES), i)));
    in<void *>(to, POSED_BY) = self;
}
enum : uint32_t { POSES = 0xe4 };
void __fastcall pose_given(uint8_t *self, uint32_t, uint8_t *to) {
    g_repeats_zzzzzzzzzk++;
    ask(in<void *>(self, POSES), 0xbc, to);
    strengths_given(self, to);
}
void __fastcall pose_given_by(uint8_t *self, uint32_t, uint32_t by, uint8_t *to) {
    g_repeats_zzzzzzzzzk++;
    tell(0xc679e0, in<void *>(self, POSES), by, to);
    strengths_given(self, to);
}

// ---- 0x501fc0 ----
void window_over(void *over, const void *size) {
    enum : uint32_t { KEYS = 0xbd1940, MAKER = 0x683060, MOVES = 0x4000000 };
    void *const room = memory(0x268);
    if (!room) return;
    uint32_t none[5], moves[5];
    tell(KEYS, none, 0u, 0u, 0u, 0u);
    tell(KEYS, moves, (uint32_t)MOVES, 0u, 0u, 0u);
    tell(MAKER, room, 0u, 0u, over, size, 1u, moves, none);
}
void __fastcall window_opened(uint8_t *self, uint32_t, const void *size) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { IS_OPEN = 0x1c, OWNER = 0x18, HAS_WINDOW = 0x2c0 };
    window_over(self, size);
    in<uint8_t>(self, IS_OPEN) = 1;
    if (void *const owner = in<void *>(self, OWNER)) in<uint8_t>(owner, HAS_WINDOW) = 1;
}
void __fastcall window_opened_only(uint8_t *self, uint32_t, const void *size) {
    g_repeats_zzzzzzzzzk++;
    window_over(self, size);
}

// ---- 0x642d00 ----
template <int32_t LEFT, int32_t TOP, int32_t LESS_WIDE, int32_t LESS_HIGH> void __fastcall backing_drawn(uint8_t *self) {   // (its pattern 16 across)
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { WHERE = 0x7c, PATTERN = 0x12fa7b4, DRAWN = 0x6950b0, WHITE = 0xffffffff };
    const float each = 0.0625f;
    const Rect &its = in<const Rect>(self, WHERE);
    const Rect where = {(float)LEFT, (float)TOP, kept(((Exact)its.right - its.left) - (float)LESS_WIDE), kept(((Exact)its.bottom - its.top) - (float)LESS_HIGH)};
    const Rect of_it = {LEFT * each, TOP * each, kept((Exact)where.right * each), kept((Exact)where.bottom * each)};
    const uint32_t colour = WHITE;
    void *const drawer = singleton(0x402f70);
    tell(DRAWN, drawer, &where, at(PATTERN), &of_it, &colour, 0u);
}

// ---- 0x5137f0 ----
template <uint32_t TABLE, uint32_t ASSIGN, uint32_t SLOT> void __fastcall kept_no_more(uint8_t *self) {   // (what was kept there)
    g_repeats_zzzzzzzzzk++;
    kept_anew(self + SLOT, TABLE, nullptr, ASSIGN);
}

// ---- 0xe01d50 ----
// Items in a list one after another, whose links are used again.
struct Links {
    struct Link { Link *next, *before; uint32_t its; } *first, *last;
    int32_t many;
    uint32_t unknown;
    int32_t unused;
    Link *first_unused;
};
using Link = Links::Link;
static_assert(__builtin_offsetof(Links, first_unused) == 0x14);
enum : uint32_t { ADDED_LAST = 0xe01c40, ADDED_FIRST = 0xe01bd0 };
Link *link_for(Links &self, uint32_t its) {
    Link *link = self.first_unused;
    if (link) {
        self.first_unused = link->before;
        self.unused--;
    } else link = (Link *)memory(sizeof(Link));
    if (link) link->its = its;
    return link;
}
void between(Links &self, Link *link, Link *before, Link *next) {
    link->next = next;
    link->before = before;
    before->next = link;
    next->before = link;
    self.many++;
}
void __fastcall item_before(Links *self, uint32_t, Link *next, uint32_t its) {
    g_repeats_zzzzzzzzzk++;
    if (!next) tell(ADDED_LAST, self, its);
    else if (next == self->last) tell(ADDED_FIRST, self, its);
    else if (Link *const link = link_for(*self, its)) between(*self, link, next->before, next);
}
void __fastcall item_after(Links *self, uint32_t, Link *before, uint32_t its) {
    g_repeats_zzzzzzzzzk++;
    if (!before) tell(ADDED_FIRST, self, its);
    else if (before == self->first) tell(ADDED_LAST, self, its);
    else if (Link *const link = link_for(*self, its)) between(*self, link, before, before->next);
}

// ---- 0x49dd30 ----
enum Units : uint32_t { METRIC, IMPERIAL, AS_IT_IS };
void *__fastcall speed_shown(void *self, uint32_t, float speed) {   // (from metres a second)
    g_repeats_zzzzzzzzzk++;
    const uint32_t units = at(0x10ee248);
    tell(0x49d7d0, self, units == METRIC ? kept((Exact)speed * 3.6f) : units == IMPERIAL ? kept((Exact)speed * 2.23693633f) : units == AS_IT_IS ? speed : 0.0f);
    return self;
}
void *__fastcall weight_shown(void *self, uint32_t, float weight) {   // (from kilograms)
    g_repeats_zzzzzzzzzk++;
    const uint32_t units = at(0x10ee248);
    tell(0x49d950, self, units == IMPERIAL ? kept((Exact)weight * 2.20462251f) : units == METRIC || units == AS_IT_IS ? weight : 0.0f);
    return self;
}

// ---- 0xbdbfd0 ----
const char *bytes_ended(Block &text) {
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
uint8_t __fastcall is_same_name(const void *, uint32_t, Block *one, Block *other) {
    g_repeats_zzzzzzzzzk++;
    const char *const second = bytes_ended(*other), *const first = bytes_ended(*one);
    return ((int(__cdecl *)(const char *, const char *))0xde22df)(first, second) == 0;
}

// ---- 0xbe97a0 ----
template <bool IS_FAULT_KEPT> void *__fastcall buffer_held(uint8_t *self, uint32_t, int32_t from, int32_t to, int32_t each, void *how) {   // (how: what is written where; its room is the result's)
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { ITS = 4, HOLDS = 0xc, LET_GO_DUE = 0xe, IS_CHANGED_OFTEN = 0x24, LOCK = 0x2c, WHOLE = 2, NO_OVERWRITE = 0x1000, DISCARD = 0x2000, FAULT = 0x88760827, HAS_FAULT = 0x13d321c };
    void *const its = in<void *>(self, ITS);
    const uint32_t flags = !in<uint8_t>(self, IS_CHANGED_OFTEN) ? 0 : (uint32_t)(uintptr_t)how & WHOLE ? DISCARD : NO_OVERWRITE;
    const uint32_t result = ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, void **, uint32_t))in(*(void **)its, LOCK))(its, from * each, (to - from) * each, &how, flags);
    if (!result) {
        in<uint16_t>(self, HOLDS)++;
        in<uint16_t>(self, LET_GO_DUE)++;
        return how;
    }
    if (IS_FAULT_KEPT && result == FAULT) at(HAS_FAULT) = 1;
    return nullptr;
}

// ---- 0xbc5200 ----
template <bool HAS_FIRST> uint8_t __fastcall is_drawn_alike(uint8_t *self, uint32_t, uint8_t *other) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { FIRST = 0x10, SECOND = 0x20, THIRD = 0x30, KIND = 0x10, FLAGS = 0x18, NO_THIRD = 0x2000000, FIRST_SAME = 0xbc3fe0, SAME = 0xbc40a0 };
    uint8_t *const how = in<uint8_t *>(self, 0), *const its = in<uint8_t *>(other, 0);
    if (HAS_FIRST && !tell<uint8_t>(FIRST_SAME, how, self + FIRST, other + FIRST, its)) return 0;
    if (!tell<uint8_t>(SAME, how, self + SECOND, other + SECOND, its)) return 0;
    const uint32_t kind = in(how, KIND);
    return in(how, FLAGS) & NO_THIRD || kind == 0x1e || kind == 0x1f || tell<uint8_t>(SAME, how, self + THIRD, other + THIRD, its);
}

// ---- 0x82edd0 ----
template <uint32_t WHERE, uint32_t SET> void __fastcall set_on_path(uint8_t *self, uint32_t, uint32_t path, float along) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { ALONG = 0xb4, FLAGS = 0x7c, IS_CHANGING = 8, LEAVES = 0x82b350, ALL = 0x1310ef8, LEFT = 0x876740, MAPPED = 0x840660, SETTLES = 0x82b5c0 };
    if (path == in(self, WHERE) && along == in<float>(self, ALONG)) return;
    if (!(in(self, FLAGS) & IS_CHANGING)) {
        of(LEAVES, self);
        tell(LEFT, at<void *>(ALL), self);
        tell(MAPPED, singleton(0x841750), self);
    }
    tell(SET, self, path, along);
    of(SETTLES, self);
}

// ---- 0x46c170 ----
void *__fastcall land_under(void *self) {
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { POSE_OF = 0x833850, PLACE = 0x120, AT = 0x71b370 };
    const Bits place = in<const Bits>(of<void *>(POSE_OF, self), PLACE);
    return tell<void *>(AT, singleton(0x40a010), &place, 0u);
}

// ---- 0xacd5a0 ----
void __fastcall window_sized(uint8_t *self) {   // (to what is in it)
    g_repeats_zzzzzzzzzk++;
    enum : uint32_t { INNER = 0x158, ITS_SIZE = 0x20, WHERE = 0x7c, MOVED = 0x6afaf0, SHOWN = 0x642700 };
    const float heading = 70;
    Size room;
    const Size &inner = *ask<const Size *>(in<void *>(self, INNER), ITS_SIZE, &room);
    const Exact high = (Exact)inner.high + heading;
    const Place corner = in<const Place>(self, WHERE);
    const Rect where = {corner.x, corner.y, kept((Exact)corner.x + inner.wide), kept(corner.y + high)};
    tell(MOVED, self, &where);
    of(SHOWN, self);
}

// ---- 0xc2fd20 ----
// The only ones of their kinds, made when first asked for and ended with the game.
template <uint32_t THE_ONE, uint32_t IS_MADE, uint32_t ENDED, class F> uint32_t the_only_one(F made) {
    g_repeats_zzzzzzzzzk++;
    if (!(at(IS_MADE) & 1)) {
        at(IS_MADE) |= 1;
        made((void *)(uintptr_t)THE_ONE);
        ((int(__cdecl *)(uint32_t))0xddc870)(ENDED);
    }
    return THE_ONE;
}
uint32_t __cdecl the_names() {
    return the_only_one<0x13e6974, 0x13e6990, 0xf250a0>([](void *its) { tell(0xc2f910, its, 0x4000u, 0x200u, 1u, 1u); });
}
uint32_t __cdecl the_shaders() {
    return the_only_one<0x13e6a30, 0x13e6ae8, 0xf25120>([](void *its) { of(0xc365a0, its); });
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x67ec90[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xf0, 0x00, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZZZZZZZK::RoomNeeded", 0x67ec90, first_0x67ec90, (&room_needed), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x6abbd0[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xf0, 0x00, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZZZZZZZK::RoomNeededOther", 0x6abbd0, first_0x6abbd0, (&room_needed), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbb5a60[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xdb, 0x8b, 0x0e, 0x8b, 0x41, 0x04, 0x39};
REWRITE("RepeatsZZZZZZZZZK::WhichNamed", 0xbb5a60, first_0xbb5a60, (&which_named<0xbb5600, 0x24>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbc6940[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xdb, 0x8b, 0x0e, 0x8b, 0x41, 0x04, 0x39};
REWRITE("RepeatsZZZZZZZZZK::WhichNamedOther", 0xbc6940, first_0xbc6940, (&which_named<0xbc4da0, 0xb>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x4c3670[] = {0x8b, 0x81, 0x40, 0x01, 0x00, 0x00, 0x53, 0x55, 0x56, 0x8d, 0xb1, 0x40, 0x01, 0x00};
REWRITE("RepeatsZZZZZZZZZK::QueueMoved", 0x4c3670, first_0x4c3670, (&queue_moved<0x140>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xba9390[] = {0x8b, 0x41, 0x40, 0x53, 0x55, 0x56, 0x8d, 0x71, 0x40, 0x57, 0x8b, 0xce, 0xbd, 0x01};
REWRITE("RepeatsZZZZZZZZZK::QueueMovedOther", 0xba9390, first_0xba9390, (&queue_moved<0x40>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbd74d0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0x57, 0xe8, 0x43, 0xf1, 0xff, 0xff, 0x89};
REWRITE("RepeatsZZZZZZZZZK::TableMade", 0xbd74d0, first_0xbd74d0, (&table_made<0xbd6620, 4>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc48950[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0x57, 0xe8, 0x73, 0xef, 0xff, 0xff, 0x89};
REWRITE("RepeatsZZZZZZZZZK::TableMadeSecond", 0xc48950, first_0xc48950, (&table_made<0xc478d0, 0x14>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc48a50[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0x57, 0xe8, 0xc3, 0xee, 0xff, 0xff, 0x89};
REWRITE("RepeatsZZZZZZZZZK::TableMadeThird", 0xc48a50, first_0xc48a50, (&table_made<0xc47920, 0x30>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc489c0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x0c, 0x57, 0x50, 0xe8, 0x43, 0x56, 0xf8, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZZZZK::TableAnew", 0xc489c0, first_0xc489c0, (&table_anew<0xc478d0, 0x14>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc48ac0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x0c, 0x57, 0x50, 0xe8, 0x43, 0x55, 0xf8, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZZZZK::TableAnewOther", 0xc48ac0, first_0xc48ac0, (&table_anew<0xc47920, 0x30>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc183f0[] = {0x6a, 0xff, 0x68, 0x1b, 0xfa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::NamedMade", 0xc183f0, first_0xc183f0, (&named_made), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc18550[] = {0x6a, 0xff, 0x68, 0x5b, 0xfa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::NamedChoiceMade", 0xc18550, first_0xc18550, (&named_choice_made), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x454b50[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0x35, 0xb8, 0x0d, 0x3d, 0x01, 0x8b, 0x06};
REWRITE("RepeatsZZZZZZZZZK::LampsShown", 0x454b50, first_0x454b50, (&lamps_shown<true>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x454c00[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0x35, 0xb8, 0x0d, 0x3d, 0x01, 0x8b, 0x06};
REWRITE("RepeatsZZZZZZZZZK::LampsShownOther", 0x454c00, first_0x454c00, (&lamps_shown<false>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xcd2470[] = {0x6a, 0xff, 0x68, 0x8e, 0x6c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::NumberInWords", 0xcd2470, first_0xcd2470, (&number_in_words), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xcd2520[] = {0x6a, 0xff, 0x68, 0xae, 0x6c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::NumberInForm", 0xcd2520, first_0xcd2520, (&number_in_form), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbd9c90[] = {0x6a, 0xff, 0x68, 0x3b, 0xdb, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::WholeNumberInWords", 0xbd9c90, first_0xbd9c90, (&whole_number_in_words<0xfa5394>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc3c100[] = {0x6a, 0xff, 0x68, 0x6b, 0x11, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::WholeNumberInWordsOther", 0xc3c100, first_0xc3c100, (&whole_number_in_words<0xf28e5c>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xca7140[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x89, 0x44, 0x24, 0x64, 0x8b, 0x41};
REWRITE("RepeatsZZZZZZZZZK::WholeSettingWritten", 0xca7140, first_0xca7140, (&whole_setting_written<int8_t>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xca7260[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x89, 0x44, 0x24, 0x64, 0x8b, 0x41};
REWRITE("RepeatsZZZZZZZZZK::WholeSettingWrittenSecond", 0xca7260, first_0xca7260, (&whole_setting_written<int16_t>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xca72f0[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x89, 0x44, 0x24, 0x64, 0x8b, 0x41};
REWRITE("RepeatsZZZZZZZZZK::WholeSettingWrittenThird", 0xca72f0, first_0xca72f0, (&whole_setting_written<uint16_t>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xa1edc0[] = {0x6a, 0xff, 0x68, 0xf8, 0xa9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::ChoiceTold", 0xa1edc0, first_0xa1edc0, (&choice_told<0xa1e8b0>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xa1ee70[] = {0x6a, 0xff, 0x68, 0x18, 0xaa, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::ChoiceToldOther", 0xa1ee70, first_0xa1ee70, (&choice_told<0xa1e9b0>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x58abb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x8b, 0x45, 0x10, 0x56, 0x50};
REWRITE("RepeatsZZZZZZZZZK::ACornerPlaced", 0x58abb0, first_0x58abb0, (&a_corner_placed), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x58aef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x8b, 0x45, 0x0c, 0x56, 0x50};
REWRITE("RepeatsZZZZZZZZZK::LastCornerPlaced", 0x58aef0, first_0x58aef0, (&last_corner_placed), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x7fbb50[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x8b, 0x43, 0x04, 0x55, 0x56, 0x57};
REWRITE("RepeatsZZZZZZZZZK::ThingReadBy", 0x7fbb50, first_0x7fbb50, (&thing_read_by), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x8018e0[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x8b, 0x43, 0x04, 0x55, 0x56, 0x57};
REWRITE("RepeatsZZZZZZZZZK::ThingReadWhole", 0x8018e0, first_0x8018e0, (&thing_read_whole), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x6d83c0[] = {0x6a, 0xff, 0x68, 0xd8, 0x35, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::WindowMade", 0x6d83c0, first_0x6d83c0, (&window_made), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x6d8da0[] = {0x6a, 0xff, 0x68, 0x08, 0x37, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::WindowMadeOther", 0x6d8da0, first_0x6d8da0, (&window_made_other), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc0dc80[] = {0x6a, 0xff, 0x68, 0xbb, 0xf0, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::SaidOfTwoGone", 0xc0dc80, first_0xc0dc80, (&said_gone<0xfafaac, 2, 0xc0dd30>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc0dde0[] = {0x6a, 0xff, 0x68, 0xdb, 0xf0, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::SaidGone", 0xc0dde0, first_0xc0dde0, (&said_gone<0xfaf9c0, 1, 0xc0de70>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x401110[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6b, 0x46, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::LetterToChange", 0x401110, first_0x401110, (&letter_to_change), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x468590[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xcb, 0xc3, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::ByteToChange", 0x468590, first_0x468590, (&byte_to_change), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc6b2a0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x8f, 0xe4, 0x00};
REWRITE("RepeatsZZZZZZZZZK::PoseGiven", 0xc6b2a0, first_0xc6b2a0, (&pose_given), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc6b340[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x8b, 0x5c, 0x24, 0x0c, 0x55, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZK::PoseGivenBy", 0xc6b340, first_0xc6b340, (&pose_given_by), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x501fc0[] = {0x6a, 0xff, 0x68, 0x6b, 0x8e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::WindowOpened", 0x501fc0, first_0x501fc0, (&window_opened), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x8b04c0[] = {0x6a, 0xff, 0x68, 0x1b, 0x52, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::WindowOpenedOnly", 0x8b04c0, first_0x8b04c0, (&window_opened_only), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x642d00[] = {0x83, 0xec, 0x24, 0xd9, 0x81, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x15, 0xb4, 0xa7, 0x2f};
REWRITE("RepeatsZZZZZZZZZK::BackingDrawn", 0x642d00, first_0x642d00, (&backing_drawn<1, 4, 4, 10>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x659c70[] = {0x83, 0xec, 0x24, 0xd9, 0x81, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x15, 0xb4, 0xa7, 0x2f};
REWRITE("RepeatsZZZZZZZZZK::BackingDrawnOther", 0x659c70, first_0x659c70, (&backing_drawn<1, 4, 4, 10>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x668cc0[] = {0x83, 0xec, 0x24, 0xd9, 0x81, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x15, 0xb4, 0xa7, 0x2f};
REWRITE("RepeatsZZZZZZZZZK::BackingDrawnWhole", 0x668cc0, first_0x668cc0, (&backing_drawn<0, 0, 0, 0>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x6ba1e0[] = {0x83, 0xec, 0x24, 0xd9, 0x81, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x15, 0xb4, 0xa7, 0x2f};
REWRITE("RepeatsZZZZZZZZZK::BackingDrawnWholeOther", 0x6ba1e0, first_0x6ba1e0, (&backing_drawn<0, 0, 0, 0>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x5137f0[] = {0x6a, 0xff, 0x68, 0xe8, 0x99, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::KeptNoMore", 0x5137f0, first_0x5137f0, (&kept_no_more<0xf35618, 0x4e6410, 0x138>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x7ce810[] = {0x6a, 0xff, 0x68, 0xd8, 0x82, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZK::KeptNoMoreOther", 0x7ce810, first_0x7ce810, (&kept_no_more<0xf6c748, 0x75cd70, 0x2bc>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xe01d50[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x8b, 0xf1, 0x85, 0xff, 0x75, 0x0f, 0x8b, 0x44};
REWRITE("RepeatsZZZZZZZZZK::ItemBefore", 0xe01d50, first_0xe01d50, (&item_before), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xe01e30[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x8b, 0xf1, 0x85, 0xff, 0x75, 0x0f, 0x8b, 0x44};
REWRITE("RepeatsZZZZZZZZZK::ItemAfter", 0xe01e30, first_0xe01e30, (&item_after), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x49dd30[] = {0x51, 0xa1, 0x48, 0xe2, 0x0e, 0x01, 0x83, 0xe8, 0x00, 0x56, 0x8b, 0xf1, 0xc7, 0x44};
REWRITE("RepeatsZZZZZZZZZK::SpeedShown", 0x49dd30, first_0x49dd30, (&speed_shown), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x49ddb0[] = {0x51, 0xa1, 0x48, 0xe2, 0x0e, 0x01, 0x83, 0xe8, 0x00, 0x56, 0x8b, 0xf1, 0xc7, 0x44};
REWRITE("RepeatsZZZZZZZZZK::WeightShown", 0x49ddb0, first_0x49ddb0, (&weight_shown), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbdbfd0[] = {0x56, 0x8b, 0x74, 0x24, 0x0c, 0x8b, 0x06, 0x8b, 0x48, 0x04, 0x39, 0x48, 0x08, 0x57};
REWRITE("RepeatsZZZZZZZZZK::IsSameName", 0xbdbfd0, first_0xbdbfd0, (&is_same_name), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbe97a0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x24, 0x84, 0xc0, 0x74, 0x16, 0x8a, 0x44, 0x24, 0x14};
REWRITE("RepeatsZZZZZZZZZK::BufferHeld", 0xbe97a0, first_0xbe97a0, (&buffer_held<true>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbfd560[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x24, 0x84, 0xc0, 0x74, 0x16, 0x8a, 0x44, 0x24, 0x14};
REWRITE("RepeatsZZZZZZZZZK::BufferHeldOther", 0xbfd560, first_0xbfd560, (&buffer_held<false>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbc5200[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x8b, 0x2b, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x37};
REWRITE("RepeatsZZZZZZZZZK::IsDrawnAlike", 0xbc5200, first_0xbc5200, (&is_drawn_alike<true>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xbc52a0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x8b, 0x2b, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x37};
REWRITE("RepeatsZZZZZZZZZK::IsDrawnAlikeOther", 0xbc52a0, first_0xbc52a0, (&is_drawn_alike<false>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x82edd0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa8, 0x00, 0x00, 0x00, 0x57, 0x8b, 0x7c, 0x24, 0x0c};
REWRITE("RepeatsZZZZZZZZZK::SetOnPath", 0x82edd0, first_0x82edd0, (&set_on_path<0xa8, 0x82b140>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x82ee40[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe8, 0x00, 0x00, 0x00, 0x57, 0x8b, 0x7c, 0x24, 0x0c};
REWRITE("RepeatsZZZZZZZZZK::SetOnPathOther", 0x82ee40, first_0x82ee40, (&set_on_path<0xe8, 0x82b1b0>), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x46c170[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x10, 0xe8, 0xd2, 0x76, 0x3c, 0x00};
REWRITE("RepeatsZZZZZZZZZK::LandUnder", 0x46c170, first_0x46c170, (&land_under), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x818fb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x10, 0xe8, 0x92, 0xa8, 0x01, 0x00};
REWRITE("RepeatsZZZZZZZZZK::LandUnderSecond", 0x818fb0, first_0x818fb0, (&land_under), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0x81ca60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x10, 0xe8, 0xe2, 0x6d, 0x01, 0x00};
REWRITE("RepeatsZZZZZZZZZK::LandUnderThird", 0x81ca60, first_0x81ca60, (&land_under), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xacd5a0[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x58, 0x01, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZZZZZZZK::WindowSized", 0xacd5a0, first_0xacd5a0, (&window_sized), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xae9580[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x58, 0x01, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZZZZZZZK::WindowSizedOther", 0xae9580, first_0xae9580, (&window_sized), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc2fd20[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8a, 0x0d, 0x90, 0x69, 0x3e, 0x01, 0x6a, 0xff};
REWRITE("RepeatsZZZZZZZZZK::TheNames", 0xc2fd20, first_0xc2fd20, (&the_names), &g_repeats_zzzzzzzzzk);
static const uint8_t first_0xc374c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8a, 0x0d, 0xe8, 0x6a, 0x3e, 0x01, 0x6a, 0xff};
REWRITE("RepeatsZZZZZZZZZK::TheShaders", 0xc374c0, first_0xc374c0, (&the_shaders), &g_repeats_zzzzzzzzzk);
