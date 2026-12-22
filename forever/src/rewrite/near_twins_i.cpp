// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): who near someone is of the kind
// they look for, the shown things about a coaster's stations, a sign turned to stand beside its window, a table's lines filled in,
// the piece of track a train is to start from, windows filled with the files there are.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"

namespace {

volatile long g_near_twins_i;

void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }

// ---- two who may take to each other ----------------------------------------------------------------------------------------------------
// a square of the park's land, and what is known of each: worked out when first asked, each answer beside a mark that it is known
struct Squares { uint32_t words[2]; uint32_t wide, word0c; uint16_t *known; uint32_t more[7]; float *depth; };
enum Known { DEEP_KNOWN = 0x100, LAND = 0x200, LAND_KNOWN = 0x400, FREE_KNOWN = 0x40, FREE = 0x80 };
bool may_stand(uint32_t column, uint32_t row, uint32_t area) {
    Squares *squares = *(Squares *volatile *)0x12f468c;
    if (!squares) squares = singleton<Squares *>(0x494470);
    uint16_t &known = squares->known[squares->wide * row + column];
    if (!(known & LAND_KNOWN)) known |= tell<uint8_t>(0x494920, squares, column, row) ? LAND_KNOWN | LAND : LAND_KNOWN;
    if (!(known & LAND) || tell(0x4948d0, squares, column, row) != area) return false;
    if (!(known & DEEP_KNOWN)) {
        known |= DEEP_KNOWN;
        float &depth = squares->depth[squares->wide * row + column];
        depth = tell<float>(0x492ed0, squares, column, row);
    }
    if (squares->depth[squares->wide * row + column] > 0.0f) return false;
    if (!(known & FREE_KNOWN)) known |= tell<uint8_t>(0x492730, squares, column, row) ? FREE_KNOWN | FREE : FREE_KNOWN;
    return known & FREE;
}
uint8_t *land() {   // (made when there is none)
    const auto now = [] { return *(uint8_t *volatile *)0x1311650; };
    const auto ready = [](uint8_t *it) { if (!(it[0x2c] & 1)) tell(0x800860, it); };
    if (!now()) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        ready(now());
        tell(0x8d41b0, now(), 0x5au, 0x5au);
    }
    uint8_t *const it = now();
    ready(it);
    return it;
}
const float *place_of(void *who) { return (const float *)(tell<uint8_t *>(0xb448b0, who) + 0x30); }
bool has_part(void *object, uint32_t id) {   // (find_interface wants what holds one)
    void *holder[4] = {nullptr, nullptr, nullptr, object};
    return find_interface((uint8_t *)holder, (const int32_t *)(uintptr_t)id) != nullptr;
}
struct Names { int32_t count; const char *const *names; };
// whether `who` is of one of the kinds `other` looks for
bool looked_for_by(void *other, void *who) {
    const auto wanted = [other] { return tell<const Names *>(0xb36e30, other); };
    const auto text = [](const char *of) { return of ? wide_text(of) : no_wide_text(); };
    for (int32_t i = 0; i < wanted()->count; i++) {
        const Text own(text(tell<const char *const *>(0xb44ef0, who)[1]));
        const Text one(text(wanted()->names[i]));
        if (!tell<int32_t>(0xbce9d0, (void *)&one, &own)) return true;
    }
    return false;
}
// one found: told to a third as well when TOLD, or only said to be there. {class, `who` and `third`, or a flag and `who`}
template <bool TOLD> void __thiscall maybe_met(uint8_t *self, uint8_t *other) {
    g_near_twins_i++;
    const uint32_t WHO = TOLD ? 4 : 8;
    void *const areas = singleton(0x491140);
    const uint32_t area = tell(0xb9aae0, areas, field<void *>(self, WHO));
    void *const map = field<void *>(land(), 0x54);
    const float z = place_of(other)[2], x = place_of(other)[0];
    uint8_t column, row;
    tell(0x8bcc90, map, x, z, &column, &row);
    const bool stands = may_stand(column, row, area);
    uint8_t *const who = field<uint8_t *>(self, WHO);
    if (other == who || tell(0xb9aae0, areas, other) != area) return;
    if (has_part(tell<void *>(0xb44da0, other), 0x13d0084)) return;
    if (tell(0xb12ad0, tell<void *>(0xb44da0, other)) || !stands) return;
    const float *const from = place_of(field<void *>(self, WHO));
    const float from_x = from[0], from_y = from[1], from_z = from[2];
    const float *const to = place_of(other);
    const float dz = kept((Exact)to[2] - from_z);
    const Exact dy = (Exact)to[1] - from_y, dx = (Exact)to[0] - from_x;
    const float distance = kept((dx * dx + dy * dy) + (Exact)dz * dz);
    const auto met = [&](uint32_t to_third, uint32_t to_other) {
        if (!TOLD) {
            self[4] = 1;
            return;
        }
        uint8_t *const ear = other + 0xd4;
        if (to_third == 5 && !tell<uint8_t>(0xb13700, field<void *>(self, 8), 5u, ear)) return;
        if (to_third == 2) tell(0xb13700, field<void *>(self, 8), 2u, ear);
        ask(ear, 0xc, to_other, field<void *>(self, 4));
    };
    if (distance < 2500.0f && other[0xfc] && looked_for_by(other, field<void *>(self, WHO))) return met(5, 2);
    if (distance < 1296.0f && field<uint8_t *>(self, WHO)[0xfc] && looked_for_by(field<void *>(self, WHO), other)) return met(2, 5);
}

// ---- something shown for each of a ride's stations --------------------------------------------------------------------------------------
// COUNT: where it keeps how many are shown; before and after it, where they are kept and what is known of each; AS: what they are
template <uint32_t COUNT, uint32_t AS, bool RAISED> void __thiscall stations_shown(uint8_t *self) {
    g_near_twins_i++;
    if (field<int32_t>(self, COUNT) > 0) return;
    const int32_t count = field<int32_t>(self, COUNT + 0x40);
    if (!count) return;
    tell(0x5aec30, self + COUNT - 4, count);
    const auto look = [self] { return field<uint8_t *>(tell<uint8_t *>(0x59acc0, tell<void *>(0x5d48d0, self)), 0x6f4); };
    const auto ride = [self] { return tell<uint8_t *>(0x59acc0, tell<void *>(0x5d4870, self)); };
    if (!field(look(), 0x10)) {   // (nothing to show them as: said so)
        Text name, message;
        const auto *const named = ask<TextBlock *const *>(ride(), 0x3c, &name);
        ((void(__fastcall *)(Text *, uint32_t, const void *))0x403ce0)(&message, 0xf3f798, named);
        let_go(name.handed_over());
        const Text after(wide_text((const char *)0xf3f784));
        ((void(__fastcall *)(Text *, const Text *))0x468450)(&message, &after);
        return;
    }
    const char *const name = field<const char *>(look(), 0x10);
    uint32_t model[16];
    {
        const Text text(name ? wide_text(name) : no_wide_text());
        tell(0x5ab230, ride(), model, &text);
    }
    for (int32_t i = 0; i < count; i++) {
        void *const room = memory(0x3f0);
        uint8_t *const one = room ? tell<uint8_t *>(0x56bf80, room, 0u, 0u, 0u) : nullptr;
        ask(one, 0x34, AS);
        const uint32_t kind = *(uint32_t *)(uintptr_t)(((volatile uint32_t *)model)[2] + 0x28);
        tell(0x56dc80, one, model, ride(), self, kind, i, 0u, 0u);
        tell(0x563420, one, 0u, ride() + 0x3b4);
        tell(0x563420, one, 1u, ride() + 0x3c0);
        const float height = *(float *)(field<uint8_t *>(self, COUNT + 0x3c) + i * 0x14 + 4);
        tell(0x55f4f0, one, RAISED ? kept((Exact)field<float>(one, 0x6c) + height) : height);
        ask(one, 0x20, 0.00001f), ask(one, 0x24, 0.00001f);
        kept_anew(field<uint8_t *>(self, COUNT - 4) + i * 0x1c, 0xf36f64, one, 0x510800);
    }
    tell(0xbd1880, model);
}

// ---- a sign beside a window ----------------------------------------------------------------------------------------------------------------
struct Box { float left, top, right, bottom; };
Box &box_of(void *window) { return field<Box>(window, 0x7c); }
Exact wide(const Box &b) { return (Exact)b.right - b.left; }
Exact tall(const Box &b) { return (Exact)b.bottom - b.top; }
Exact sine(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
Exact cosine(Exact v) { __asm__("fcos" : "+t"(v)); return v; }
Exact size_of(Exact v) { return __builtin_fabsl(v); }
// it is made when there is none, `turned` from the window's middle, just clear of it, and moved in from the screen's edges
template <uint32_t SIZE, uint32_t MAKER, bool TWO> void __thiscall sign_shown(uint8_t *self, void *window) {
    g_near_twins_i++;
    void *&sign = field<void *>(self, 0x20);
    if (sign) return;
    void *made = memory(SIZE);
    if (made) {
        const Text start(wide_text((const char *)0xf4964c));
        Text whole;
        const void *const name = tell<const void *>(0x6a39d0, &whole, &start, window, ask(window, 4));
        const uint32_t about = ask(self, 0x18);
        if (TWO) {
            const uint32_t more = ask(self, 0x14);
            made = tell<void *>(MAKER, made, 0u, name, more, about, self);
        } else made = tell<void *>(MAKER, made, 0u, name, about, self);
    }
    sign = made;
    const Box &own = box_of(sign), &by = box_of(window);
    const float own_wide = kept(wide(own)), own_tall = kept(tall(own));
    const float turned = field<float>(self, 0x1c), up = kept(sine(turned));
    const Exact along = cosine(turned);
    const float along_kept = kept(along), both_wide = kept(wide(own) + wide(by));
    const Exact both_tall = tall(own) + tall(by);
    // how far its middle is from the window's: to the side first met on the way out
    Exact dx;
    float dy;
    if (size_of(along) * both_tall < size_of(up) * both_wide) {
        dy = kept((up < 0.0f ? -0.5f : 0.5f) * both_tall);
        dx = (Exact)dy / up * along;
    } else {
        dx = (along < 0.0f ? -0.5f : 0.5f) * (Exact)both_wide;
        dy = kept(dx / along_kept * up);
    }
    const float half_own = kept(wide(own) * 0.5f), half_by = kept(wide(by) * 0.5f);
    const float in = kept((Exact)half_by - half_own), left = kept(dx + in);
    const Exact down = (tall(by) * 0.5f - tall(own) * 0.5f) + dy;
    const float on_x = kept((Exact)left + field<float>(window, 0x8c)), on_y = kept(down + field<float>(window, 0x90));
    float room[4];
    const float *const origin = tell<const float *>(0x6ad560, window, room);
    float x = kept((Exact)on_x + origin[0]);
    Exact y = kept((Exact)on_y + origin[1]);
    void *const screen = *(void *volatile *)0x12f83f0;
    const Box &all = box_of(screen);
    if (x < 0.0f) x = 0;
    if (wide(all) < (Exact)own_wide + x) x = kept(wide(all) - own_wide);
    if (y < 0.0f) y = 0;
    if (tall(all) < own_tall + y) y = tall(all) - own_tall;
    const Box &now = box_of(sign);
    const Box to = {x, kept(y), kept(wide(now) + x), kept(tall(now) + y)};
    tell(0x6b1640, sign, 4u, screen, &to);
    tell(0x6a1e20, self);
}

// ---- a table's lines ---------------------------------------------------------------------------------------------------------------------------
struct Line { uint32_t word0; void *button, *name; void *columns[16]; void *last; };
static_assert(sizeof(Line) == 0x50, "as the game's");
enum Item { NAME = 0x28, COLUMNS = 0x2c, COLUMN = 0x30, IS_PICTURE = 0x40, LAST = 0x44 };
void sized(void *window, Exact w, Exact h) {
    const Box &now = box_of(window);
    const Box to = {now.left, now.top, kept(w + now.left), kept(h + now.top)};
    tell(0x6afaf0, window, &to);
}
template <class W> void as_large_as_shown(W window) {
    float room[2];
    const float *const size = ask<const float *>(window(), 0x20, room);
    sized(window(), size[0], size[1]);
}
template <class W, class... A> void label_from(W window, void *item, uint32_t what, A... which) {
    Text room;
    TextBlock *const *const text = ask<TextBlock *const *>(item, what, &room, which...);
    text_shared(field<TextBlock *>(window(), 0x114), *text);
    let_go(room.handed_over());
    as_large_as_shown(window);
}
template <class W> void given_text(W window, void *item, uint32_t how) {
    Text room;
    const void *const text = ask<const void *>(item, LAST, &room);
    tell(how, window(), text);
    let_go(room.handed_over());
}
// LINES: where the lines are kept, their count after them; `item_at` what is on each, `is_open` how it is asked which picture its button has
template <uint32_t LINES, class AT, class OPEN> void lines_filled(uint8_t *self, AT item_at, OPEN is_open) {
    for (int32_t i = 0; i < field<int32_t>(self, LINES + 4); i++) {
        const auto line = [self, i]() -> Line & { return field<Line *>(self, LINES)[i]; };
        void *const item = item_at(i);
        const uint32_t picture = is_open(item) ? 0x1304878 : 0x12fa368;
        tell(0x6b0230, line().button, picture, 0u);
        label_from([&] { return line().name; }, item, NAME);
        for (int32_t k = 0; k < ask<int32_t>(item, COLUMNS); k++) label_from([&] { return line().columns[k]; }, item, COLUMN, k);
        if (!line().last) continue;
        const auto last = [&] { return line().last; };
        if (!ask(item, IS_PICTURE)) {
            given_text(last, item, 0x67b4f0);
            as_large_as_shown(last);
            continue;
        }
        given_text(last, item, 0x6ae070);
        tell(0x67a8c0, last(), 0x3fbb13b1u), tell(0x67a8a0, last(), 0x3f2f286cu);
        given_text(last, item, 0x6ae070);
        tell(0x67a7a0, last(), 1u);
        const uint32_t which = ask(item, IS_PICTURE);
        tell(0x67b3c0, last(), which, 1u);
        sized(last(), 32.0f, 32.0f);
    }
}
void __thiscall all_lines_filled(uint8_t *self) {
    g_near_twins_i++;
    const auto book = [] { return *(void *volatile *)0x13060b8; };
    lines_filled<0x104>(self, [&](int32_t i) {
        if (!book())
            if (void *const room = memory(0x88)) tell(0x6e9d70, room, 0u);
        return tell<void *>(0x6e9a40, book(), field(self, 0x100), 0u, i);
    }, [](void *item) { return field<uint8_t>(item, 0x55); });
}
void __thiscall lines_filled_of(uint8_t *self) {
    g_near_twins_i++;
    void *const of = field<void *>(self, 0xec);
    if (!of) return;
    const uint32_t kind = field(of, 0x58);
    lines_filled<0xe0>(self, [&](int32_t i) { return tell<void *>(0x6c8180, *(void *volatile *)0x1305e20, kind, i); }, [](void *item) { return ask<uint8_t>(item, 0x24); });
}

// ---- the piece of track to start from -------------------------------------------------------------------------------------------------------
struct Square { int32_t x, z, level; uint32_t way; };   // (at 0xa0 of a placement)
const Square &square_of(uint8_t *thing) { return field<Square>(kept_part<0x130b5c8>(thing + 0x98), 0xa0); }
uint8_t *first_piece(uint8_t *self) { return tell<uint8_t *>(0x5d4fd0, tell<void *>(0x59b030, kept_part<0x12f54e0>(ask<uint8_t *>(self, 0x68) + 0x364))); }
// from the piece kept at 0x100 back to the one next to where the station begins; none when it has gone all the way round
void to_station(uint8_t *self) {
    const auto now = [self] { return kept_part<0x12f5608>(self + 0x104); };
    Square to = square_of(tell<uint8_t *>(0x5316a0, ask<void *>(self, 0x68), field(self, 0xb8)));
    switch (to.way) {
    case 0: to.x--; break;
    case 1: to.z++; break;
    case 2: to.x++; break;
    case 3: to.z--; break;
    }
    while (now()) {
        if (square_of(now()).x == to.x && square_of(now()).level == to.level && square_of(now()).z == to.z) return;
        kept_anew<true>(self + 0x100, 0xf35618, kept_part<0x12f5608>(now() + 0x15c), 0x4e6410);
        uint8_t *const next = now();
        if (next == first_piece(self)) kept_anew<true>(self + 0x100, 0xf35618, nullptr, 0x4e6410);
    }
}
void __thiscall started(uint8_t *self) {
    g_near_twins_i++;
    to_station(self);
    field(self, 0x11c) = 1;
    field(self, 0x120) = field(self, 0x128) = field(self, 0x124) = 0;
    self[0x12e] = 0;
    tell(0x5f21a0, tell<void *>(0x5ec260, self), self);
    field(self, 0x134) = 1;
}
void __thiscall started_from_first(uint8_t *self) {
    g_near_twins_i++;
    tell(0x4d29d0, self);
    field(self, 0x11c) = field(self, 0x120) = 0;
    field(self, 0x140) = 1;
    kept_anew(self + 0x100, 0xf35618, first_piece(self), 0x4e6410);
    to_station(self);
}

// ---- the files of a kind in a folder ---------------------------------------------------------------------------------------------------------------
using Give = TextBlock *const *;
struct Files {
    uint32_t word0;
    void *found;
    uint32_t words[14];
    explicit Files(uint32_t kind) {
        Text folder;
        const Give in = ((Give(__fastcall *)(Text *))0xa52ac0)(&folder);
        const Text start(wide_text((const char *)0xf2a0a4));
        Text whole, path, ending, pattern;
        tell(0xbd01c0, &path, tell<Give>(0x403bb0, (void *)&start, &whole, in));
        tell(0xbd01c0, &pattern, ((Give(__fastcall *)(Text *, uint32_t))0xa52740)(&ending, kind));
        tell(0xbe5570, this, &pattern, &path);
        let_go(pattern.handed_over()), let_go(ending.handed_over()), let_go(path.handed_over()), let_go(whole.handed_over());
    }
    Files(const Files &) = delete;
    ~Files() { tell(0xbe47b0, this); }
    // `each` with every one's name, less the four letters of its kind
    template <class F> void each_name(F each) {
        for (; ask<uint8_t>(found, 4); ask(found, 8)) {
            if (ask<uint8_t>(found, 0x10)) continue;   // (a folder)
            Text name;
            {
                Text full, same, cut;
                const Give one = tell<Give>(0x4042d0, this, &full), other = tell<Give>(0x4042d0, this, &same);
                tell(0xbcfef0, &name, tell<Give>(0xbd0e90, (void *)other, &cut, 0u, (*one)->length - 4));
                let_go(cut.handed_over()), let_go(same.handed_over()), let_go(full.handed_over());
            }
            each(name);
        }
    }
};
void __thiscall files_listed(uint8_t *self, uint32_t kind) {
    g_near_twins_i++;
    Files(kind).each_name([self](const Text &name) { tell(0xa53de0, self, name.shared()); });
}
struct Rows { uint32_t any, word4; uint8_t *first; };
void row_marked(uint8_t *row, uint32_t how) { tell(0x6b0230, field<void *>(row, 0xec), how, 0u); }
void __thiscall file_rows_made(uint8_t *self) {
    g_near_twins_i++;
    tell(0xa55e00, self);
    Files files(field(self, 0x1d4));
    files.each_name([self](const Text &name) {
        if (void *const room = memory(0x118)) tell(0xa56cc0, room, 0u, 0u, name.shared(), self);
    });
    const auto rows = [self] { return field<const Rows *>(self, 0xe0); };
    if (rows()->any) {   // the first one chosen
        uint8_t *const first = rows()->first, *&chosen = field<uint8_t *>(self, 0x100);
        if (chosen) row_marked(chosen, 0x12fb590);
        chosen = first;
        if (first) row_marked(first, 0x1304d48);
        field<uint8_t *>(self, 0xf8) = rows()->first;
    }
    ask(self, 0xe4);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb13f60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x27, 0x0e, 0xe9, 0x00, 0x64};
REWRITE("NearTwinsI::MaybeMetB13F60", 0xb13f60, first_0xb13f60, (&maybe_met<true>), &g_near_twins_i);
static const uint8_t first_0xb130b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x37, 0x0d, 0xe9, 0x00, 0x64};
REWRITE("NearTwinsI::MaybeMetB130B0", 0xb130b0, first_0xb130b0, (&maybe_met<false>), &g_near_twins_i);
static const uint8_t first_0x5defd0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe1, 0x5b, 0xe2, 0x00, 0x50};
REWRITE("NearTwinsI::StationsShown5DEFD0", 0x5defd0, first_0x5defd0, (&stations_shown<0xf8, 0x3a, true>), &g_near_twins_i);
static const uint8_t first_0x5deb00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x81, 0x5b, 0xe2, 0x00, 0x50};
REWRITE("NearTwinsI::StationsShown5DEB00", 0x5deb00, first_0x5deb00, (&stations_shown<0xf0, 0x21, false>), &g_near_twins_i);
static const uint8_t first_0x63db00[] = {0x6a, 0xff, 0x68, 0xa8, 0x15, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsI::SignShown63DB00", 0x63db00, first_0x63db00, (&sign_shown<0xe8, 0x63d4e0, true>), &g_near_twins_i);
static const uint8_t first_0x65cc40[] = {0x6a, 0xff, 0x68, 0x28, 0x5b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsI::SignShown65CC40", 0x65cc40, first_0x65cc40, (&sign_shown<0xf4, 0x65c1a0, false>), &g_near_twins_i);
static const uint8_t first_0x6ed990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x19, 0x6f, 0xe4, 0x00, 0x64};
REWRITE("NearTwinsI::AllLinesFilled", 0x6ed990, first_0x6ed990, (&all_lines_filled), &g_near_twins_i);
static const uint8_t first_0x6cca80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x4b, 0x1d, 0xe4, 0x00, 0x64};
REWRITE("NearTwinsI::LinesFilledOf", 0x6cca80, first_0x6cca80, (&lines_filled_of), &g_near_twins_i);
static const uint8_t first_0x5ed1f0[] = {0x6a, 0xff, 0x68, 0x10, 0x66, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsI::Started", 0x5ed1f0, first_0x5ed1f0, (&started), &g_near_twins_i);
static const uint8_t first_0x4ea9c0[] = {0x6a, 0xff, 0x68, 0x98, 0x6a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsI::StartedFromFirst", 0x4ea9c0, first_0x4ea9c0, (&started_from_first), &g_near_twins_i);
static const uint8_t first_0xa58310[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xfe, 0x20, 0xe8, 0x00, 0x64};
REWRITE("NearTwinsI::FileRowsMade", 0xa58310, first_0xa58310, (&file_rows_made), &g_near_twins_i);
static const uint8_t first_0xa53f00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xc3, 0x16, 0xe8, 0x00, 0x64};
REWRITE("NearTwinsI::FilesListed", 0xa53f00, first_0xa53f00, (&files_listed), &g_near_twins_i);
