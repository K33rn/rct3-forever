// More texts put together: a date and a time in the language's order, a price put after a name, a path made whole, a name's text found, a file's design put on the list.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzd;

template <class T = uint32_t> T &in(const void *of, uint32_t at) { return *(T *)((uint8_t *)of + at); }
const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
struct Joined : Text {   // one text after another
    Joined(const Block &first, const Block &second) { joined(first, &block, second); }
    Joined(const Block &first, const char *second) { joined(first, &block, second); }
};
struct PartOf : Text {
    PartOf(const Text &text, uint32_t from, int32_t count) { part_of_text(text.block, &block, from, count); }
};
void become(Text &text, const Block &other) { text_shared(text.block, other); }
Block *given(Block *to, const Text &text) { return *to = text.shared(), to; }
bool is_empty(const Block &text) {
    const Text none(wide_text(words(0xf264ad)));
    return tell(0xbce970, (void *)&text, &none.block) == 0;
}
void put_together(Text &text, const Block &first, uint32_t between, const Block &second) {
    const Joined start(first, words(between));
    become(text, Joined(start.block, second).block);
}

// ---- 0x444c30, 0x444f10 ------------------------------------------------------------------------------------------------------------------------------------------
// Two texts in the order that the language has them in: each is made by what is given.
template <class Time, class Day> Block *in_its_order(Block *to, const Time &time, const Day &day) {
    Text all(no_wide_text());
    if (((uint8_t(__cdecl *)())0x4533c0)()) {
        Text its_time, its_day;
        const Block &the_time = *time(&its_time.block), &the_day = *day(&its_day.block);
        put_together(all, the_day, 0xf26494, the_time);
    } else {
        Text its_day, its_time;
        const Block &the_day = *day(&its_day.block), &the_time = *time(&its_time.block);
        put_together(all, the_time, 0xf28e90, the_day);
    }
    return given(to, all);
}
Block *__fastcall date_said(Block *to, uint32_t what, uint32_t first, uint32_t day, uint32_t last) {
    return in_its_order(
        to, [&](Block *its) { return ((Block * (__fastcall *)(Block *, uint32_t, uint32_t, uint32_t))0x444100)(its, what, first, last); }, [&](Block *its) { return of<Block *>(0x442af0, its, day); });
}
Block *__fastcall moment_said(Block *to, uint8_t how, float moment) {
    const uint8_t *const clock = at<const uint8_t *>(0x1106c54);
    const Exact start = clock ? in<float>(clock, 0x54) : at<float>(0xf264e0);
    const int32_t day = (int32_t)whole(kept(below(kept((moment - start) * at<float>(0xf28d28)))));
    return in_its_order(
        to, [&](Block *its) { return ((Block * (__fastcall *)(Block *, uint8_t, float))0x444780)(its, how, moment); }, [&](Block *its) { return of<Block *>(0x442af0, its, day + 1); });
}

// ---- 0x9ac3b0 ----------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ware_named(uint8_t *self) {   // what is sold there, by its name and price
    const auto ware = [self] { return in<uint8_t *>(self, 0xe8); };
    if (!ware()) return;
    tell(0x6b1330, ware(), 6u, self);
    in(ware(), 0x94) |= 0x18;
    Text name;
    ask(self, 0x30, &name.block);
    const auto its_own = [&](Block *to) { return ask<Block *>(ware(), 0x100, to); };
    const auto has_own = [&] {
        Text own;
        return (*its_own(&own.block))->length != 0;
    };
    const bool is_own = has_own();
    if (is_own) {
        Text own;
        become(name, *its_own(&own.block));
    }
    if (is_own || tell<int32_t>(0xbced70, &name.block, (uint32_t)':', 0u) == -1) {
        tell(0x41bea0, in<void *>(self, 0xec), &name.block);
        const uint32_t cost = ask(ware(), 0x104);
        Text price;
        const Block &its_price = *((Block * (__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&price.block, cost, 0);
        put_together(name, name.block, 0xf2cba4, its_price);
    }
    tell(0x6ae070, self, &name.block);
    in<float>(self, 0xf8) = kept(ask<Exact>(ware(), 0xf4));
    uint32_t &colour = in(self, 0xf0);
    const uint32_t its_colour = ware() ? in(ware(), 0xf0) : colour;
    if (its_colour != colour) {
        colour = its_colour;
        of(0x9aa0a0, in<void *>(self, 0xe0));
    }
    ask(self, 0xe4);
}

// ---- 0x45fe30 ----------------------------------------------------------------------------------------------------------------------------------------------------
void put_after(Block &text, const Block &more) {
    const uint32_t length = more->length;
    tell(0xbcffe0, &text, text->length + length + 1);
    const uint16_t *const from = more->wide;
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += length;
}
void __stdcall path_made_whole(const Block *path, Block *to) {   // from the user's folder on, and with each .. gone back from
    Text all(no_wide_text());
    if (tell<int32_t>(0xbd0960, (void *)path, words(0xf2738c), 0u) != -1) become(all, *path);   // (whole already)
    else {
        Text documents;
        put_together(all, *of<Block *>(0x458130, &documents.block), 0xf265e4, *path);
    }
    let_go(*to);
    *to = wide_text(words(0xf264ad));
    for (uint32_t at = 0; at < all.block->length;) {
        const PartOf part(all, at, tell<int32_t>(0xbd0960, &all.block, words(0xf265e4), at) + 1 - at);
        const auto is_back = [&] {
            const Text back(wide_text(words(0xf2a7c4)));
            return tell(0xbce970, (void *)&part.block, &back.block) == 0;
        };
        if (is_back()) {
            const int32_t end = tell<int32_t>(0xbd0ab0, to, words(0xf265e4), (*to)->length - 2) + 1;
            Text rest;
            text_shared(*to, *part_of_text(*to, &rest.block, 0, end));
        } else put_after(*to, part.block);
        at += part.block->length;
    }
}

// ---- 0x5a7380 ----------------------------------------------------------------------------------------------------------------------------------------------------
struct Looked {   // one of the game's texts by its name, or by another when there is none
    uint32_t room[7];
    explicit Looked(const char *name) { tell(0x4040f0, room, name, 0x1303cfcu, 1u); }
    ~Looked() { of(0xbd1880, room); }
    bool is_there() { return tell<uint8_t>(0xbd1420, room, 0u) != 0; }
    const uint16_t *its() const { return *(const uint16_t *const volatile *)&room[2]; }
    void look(const char *name, uint32_t ending) {
        const Text start(wide_text(name));
        const Joined full(start.block, words(ending));
        const Bytes bytes(full.block);
        uint32_t other[7];
        tell(0xbd14e0, room, tell<void *>(0x410c90, other, &bytes.block, 0x1303cfcu, 1u));
        of(0xbd1880, other);
    }
};
struct Named { int32_t name; uint8_t unknown[0xb8]; uint32_t is_its_own; const char *kind; };
static_assert(__builtin_offsetof(Named, kind) == 0xc0);
Block *__fastcall name_said(Block *to, const Named *it) {
    const char *const name = it->name != -1 || it->is_its_own == 1 ? (const char *)(uintptr_t)it->name : it->kind;
    if (!name) return *to = wide_text(words(0xf3e088)), to;
    Looked found(name);
    if (!found.is_there()) found.look(name, 0xf2a894);
    if (!found.is_there()) found.look(name, 0xf3e080);
    Text said(no_wide_text());
    const bool is_there = found.is_there();
    let_go(said.block);
    said.block = is_there ? wide_or_none(found.its()) : wide_text(name);   // (its name itself at the worst)
    return given(to, said);
}

// ---- 0x66ddd0 ----------------------------------------------------------------------------------------------------------------------------------------------------
struct Listed {   // a design by its file
    uint32_t unknown[2];
    Listed *self;
    Block path, name, group;
    int32_t kind, first, second;
};
static_assert(sizeof(Listed) == 0x24);
Listed *new_listed(const Text &path, const Text &name, const Block &group) {
    Listed *const it = (Listed *)memory(sizeof(Listed));
    if (it) it->self = it, it->path = path.shared(), it->name = name.shared(), it->group = group, ++group->holders;
    return it;
}
uint8_t *design_of(void *thing) {
    struct { uint8_t unknown[0xc]; void *thing; } handle;
    handle.thing = thing;
    return (uint8_t *)find_interface((uint8_t *)&handle, (const int32_t *)0x12f5564);
}
void __fastcall design_file_listed(const Block *folder, const Block *file) {   // "[Group]Name.its"
    int32_t dot = tell<int32_t>(0xbd0ab0, (void *)file, words(0xf27994), -1);
    if (dot == -1) dot = (int32_t)(*file)->length;
    Text group(no_wide_text()), name;
    part_of_text(*file, &name.block, 0, dot);
    if (own_letter(name.block, 0) == '[') {
        const int32_t end = tell<int32_t>(0xbced70, &name.block, (uint32_t)']', 0u);
        if (end != -1) {
            become(group, PartOf(name, 1, end - 1).block);
            become(name, PartOf(name, end + 1, name.block->length - end - 1).block);
        }
    }
    const Joined path(*folder, *file);
    const auto read = [&] {
        const Text kind(made_by(0xbcfb10, words(0xf3ee20)));
        return ((void *(__fastcall *)(const Block *, const Block *))0x803040)(&path.block, &kind.block);
    };
    Listed *it;
    void *const thing = read();
    uint8_t *const design = thing ? design_of(thing) : nullptr;
    if (design) {
        it = new_listed(path, name, in<Block>(design, 0x11c));
        if (it) it->kind = in<int32_t>(design, 0x124), it->first = in<int32_t>(design, 0x128), it->second = in<int32_t>(design, 0x12c);
        design[0x13c] = 1;
        ask(design, 0, 1u);
    } else {
        if (thing) ask(thing, 0, 1u);
        if (is_empty(name.block) || is_empty(group.block)) return;
        it = (Listed *)memory(sizeof(Listed));
        if (it) {
            const Joined its_group(group.block, words(0xf307e0));
            it->self = it, it->path = path.shared(), it->name = name.shared(), it->group = its_group.shared();
            it->kind = -1, it->first = 0, it->second = -1;
        }
    }
    uint8_t *const was = tell<uint8_t *>(0xbe8230, (void *)0x12f815c, (uint8_t *)it + 0xc, it);
    if (was) {
        of(0x66c5d0, was);
        ((void(__cdecl *)(void *))0xbce000)(was);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x444c30[] = {0x6a, 0xff, 0x68, 0x41, 0x9c, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZD::DateSaid", 0x444c30, first_0x444c30, (&date_said), &g_repeats_zzzd);
static const uint8_t first_0x444f10[] = {0x6a, 0xff, 0x68, 0xb1, 0x9c, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZD::MomentSaid", 0x444f10, first_0x444f10, (&moment_said), &g_repeats_zzzd);
static const uint8_t first_0x9ac3b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x90, 0x18, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZD::WareNamed", 0x9ac3b0, first_0x9ac3b0, (&ware_named), &g_repeats_zzzd);
static const uint8_t first_0x45fe30[] = {0x6a, 0xff, 0x68, 0x9e, 0xb9, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZD::PathMadeWhole", 0x45fe30, first_0x45fe30, (&path_made_whole), &g_repeats_zzzd);
static const uint8_t first_0x5a7380[] = {0x6a, 0xff, 0x68, 0x20, 0x2e, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZD::NameSaid", 0x5a7380, first_0x5a7380, (&name_said), &g_repeats_zzzd);
static const uint8_t first_0x66ddd0[] = {0x6a, 0xff, 0x68, 0xe7, 0x7b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZD::DesignFileListed", 0x66ddd0, first_0x66ddd0, (&design_file_listed), &g_repeats_zzzd);
