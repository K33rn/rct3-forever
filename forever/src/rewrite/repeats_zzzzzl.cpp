// Larger ones of the same kind: a wall's pieces read back, a file of texts, a free square looked for further and further out, pairs of texts numbered, squares
// taken out of a plan, what a sound is made of, a mesh or the ground drawn, a search's pattern, a list sorted, a guest's moment, sprites drawn, a file looked up
// by name, models made anew.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "saved.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzl;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
Block wide_letters(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
enum : uint32_t { DEVICE = 0x13d0db8, DRAWN = 0x1408b88, DRAWS_WITH = 0xac, DRAWS = 0x44 };
struct Listed { Listed *next, *prev; uint8_t *thing; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
void after(Listed *place, Listed *one) {
    one->next = place->next;
    place->next->prev = one;
    one->prev = place;
    place->next = one;
}
void shared_less(void *its) {   // counted in it, sixteen bits; its second function ends it
    if (!--in<uint16_t>(its, 4)) ask(its, 4);
}
void shared_less_by(void *its) {   // (or its first)
    if (!--in<uint16_t>(its, 4)) ask(its, 0, 1u);
}
const char *ended(Text &bytes) {   // a text in bytes, with a zero after it
    const uint32_t length = bytes.block->length;
    if (bytes.block->room <= length || bytes.block->bytes[length]) {
        tell(0xbd02b0, &bytes, length);
        bytes.block->bytes[bytes.block->length] = 0;
    }
    return bytes.block->bytes;
}
bool are_same(const char *one, const char *other) {
    for (; *one == *other; one++, other++)
        if (!*one) return true;
    return false;
}

// ---- 0x946be0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall wall_read(const uint8_t *self, uint32_t from_object, Saved *from, uint32_t) {   // how wide and high it is, and which piece is on each half of each square
    g_repeats_zzzzzl++;
    enum : uint32_t { MOST = 0x12f468c, PIECE_SIZE = 0x9c, NUMBER = 0x3c };
    struct Half { uint8_t unknown[0x14]; uint32_t kind; };
    struct Wall { uint8_t unknown[0x58]; uint8_t wide, high; Half *halves; };
    static_assert(offsetof(Wall, halves) == 0x5c && sizeof(Half) == 0x18);
    Wall &its = *(Wall *)(in<uint8_t *>(in<void *>((void *)self, 4), 0x28) + from_object);
    from->next<uint32_t>();
    from->read(&its.wide, 1);
    from->read(&its.high, 1);
    uint8_t *const most = at<uint8_t *>(MOST) ? at<uint8_t *>(MOST) : called<uint8_t *>(0x494470);
    const int32_t wide = its.wide, high = its.high, most_wide = in<int32_t>(most, 8), most_high = in<int32_t>(most, 0xc);
    if (wide > most_wide || high > most_high) tell(0x494f10, most, wide > most_wide ? wide : most_wide, high > most_high ? high : most_high);
    its.halves = ((Half * (__fastcall *)(uint8_t, uint8_t))0x93d870)(its.wide, its.high);
    const int32_t many = from->next<int32_t>();
    for (int32_t i = 0; i < many; i++) {
        const uint32_t name = from->next<uint32_t>();
        const int32_t places = from->next<int32_t>();
        void *const room = memory(PIECE_SIZE);
        void *const piece = room ? tell<void *>(0x910100, room, name) : nullptr;
        in(piece, NUMBER) = i;
        tell(0x942320, &its, i);
        for (int32_t j = 0; j < places; j++) {
            const uint8_t x = from->next<uint8_t>(), z = from->next<uint8_t>(), half = from->next<uint8_t>(), kind = from->next<uint8_t>();
            Half &one = its.halves[(its.wide * z + x) * 2 + half];
            tell(0x93cd30, &one, piece);
            one.kind = kind;
        }
    }
}

// ---- 0xc39f50 ------------------------------------------------------------------------------------------------------------------------------------------------------
class TextFile {   // bytes of either order
    void *const file;
    const bool is_big;
public:
    TextFile(void *file, bool is_big) : file(file), is_big(is_big) {}
    void read(void *to, int32_t size) { tell(0xbe5020, file, to, size); }
    int16_t half() {
        uint16_t its;
        read(&its, 2);
        return is_big ? __builtin_bswap16(its) : its;
    }
    uint32_t word() {
        uint32_t its;
        read(&its, 4);
        return is_big ? __builtin_bswap32(its) : its;
    }
    char *letters() {
        const int32_t length = half();
        char *const its = (char *)room_for_many(length + 1);
        read(its, length);
        its[length] = 0;
        return its;
    }
};
void __thiscall texts_read(uint8_t *self, void *file, uint8_t is_big) {   // instead of those that it had; it is told of each change
    g_repeats_zzzzzl++;
    struct Texts { uint32_t holders; void *all; uint32_t many, room; Block name; };
    enum What : int8_t { NUMBER = 1, TEXT = 2, NAME = 3 };
    const uint32_t ROOM = 5;
    Texts *&texts = in<Texts *>(self, 4);
    --texts->holders;
    if (Texts *const was = texts; !was->holders && was) {
        of(0xc38170, was);
        destroyed(was);
    }
    Texts *const made = (Texts *)memory(sizeof(Texts));
    if (made) {
        made->holders = 1;
        made->all = room_for_many(ROOM * 4);
        made->many = 0, made->room = ROOM;
        made->name = no_wide_text();
    }
    texts = made;
    const auto to_be_changed = [self] { return of(0xc382d0, self); };
    const auto is_changed = [self] { ask(self, 0); };
    for (TextFile from(file, is_big != 0);;) {
        int8_t what;
        from.read(&what, 1);
        if (what == NUMBER) {
            const uint32_t number = from.word();
            to_be_changed();
            if (of(0xc37f00, self) == number) continue;
            tell(0xc37d70, texts, number);
            is_changed();
        } else if (what == TEXT || what == NAME) {
            char *const letters = from.letters();
            {
                const Text its(wide_letters(letters));
                to_be_changed();
                if (what == NAME) text_shared(texts->name, its.block);
                else {
                    Texts *const all = texts;
                    void *const room = memory(8);
                    tell(0xc377c0, all, room ? tell(0xc38ab0, room, 0u, &its) : 0u);
                }
                is_changed();
            }
            freed(letters);
        } else return;
    }
}

// ---- 0xbaba80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall way_out_looked_for(uint8_t *self, const void *place) {   // of triangles, further and further out; if there is none, that is said once
    g_repeats_zzzzzl++;
    enum : uint32_t { SHOWN = 0x12c, IS_LOOKED_FOR = 0x144, IS_SAID = 0x145, BOX = 0x148, NONE_FOUND = 0xf9da00 };
    const int32_t FURTHEST = 255;
    if (!self[IS_LOOKED_FOR] || !in(self, SHOWN)) return;
    uint8_t z, x, half;
    struct { uint32_t unknown[3]; float out; } where;
    where.out = 3.4028235e38f;
    if (!tell<uint8_t>(0xbaa5e0, self, place, &z, &x, &half, &where)) return;
    if (tell<uint8_t>(0xbab1b0, self, (uint32_t)z, (uint32_t)x, (uint32_t)half)) return;
    const auto is_out = [=](int32_t to_x, int32_t to_z) {   // (in halves of a square)
        const int32_t its_x = x * 2 + to_x + (half & 2 ? 1 : 0), its_z = z * 2 + to_z + (half & 1);
        return tell<uint8_t>(0xbab1b0, self, its_z / 2, its_x / 2, (uint32_t)((its_z & 1) | (its_x & 1) << 1)) != 0;
    };
    const auto is_way = [=](int32_t to_x, int32_t to_z) { return tell<uint8_t>(0xbab6f0, self, (uint32_t)z, (uint32_t)x, (uint32_t)half, to_x, to_z) != 0; };
    for (int32_t out = 1; out < FURTHEST; out++)
        for (int32_t i = 0; i < out; i++)
            if (is_out(i, out) || is_out(-out, i) || is_out(-i, -out) || is_out(out, -i) || is_way(out, -(i + 1)) || is_way(i + 1, out) || is_way(-out, i + 1) || is_way(-(i + 1), -out)) return;
    if (self[IS_SAID]) return;
    self[IS_SAID] = 1;
    of(0x6a65b0, self + BOX);
    box_says(self + BOX, (const char *)NONE_FOUND);
}

// ---- 0xc4da10 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pair { Text name, what; };
int32_t __thiscall pair_numbered(uint8_t *self, const char *name, const char *what) {   // the first number is one; a name's text is set anew, one with no name is looked for
    g_repeats_zzzzzl++;
    enum : uint32_t { IS_SAME = 4, PAIRS = 0xc };
    struct Pairs { uint32_t many, room, unknown; Pair **all; } &pairs = in<Pairs>(self, PAIRS);
    const bool is_named = name && *name;
    for (uint32_t i = 1; i < pairs.many; i++) {
        if (is_named) {
            if (((int(__cdecl *)(const char *, const char *))0xde22df)(name, ended(pairs.all[i]->name))) continue;
            if (are_same(ended(pairs.all[i]->what), what)) return i;
            Text &its = pairs.all[i]->what;
            self[IS_SAME] = 0;
            let_go(its.block);
            its.block = byte_letters(what);
            return i;
        }
        if (are_same(ended(pairs.all[i]->what), what)) return i;
    }
    Pair *const pair = (Pair *)memory(sizeof(Pair));
    if (pair) {
        const Text its_what(byte_letters(what)), its_name(byte_letters(name));
        pair->name.block = its_name.block, its_name.block->holders++;
        pair->what.block = its_what.block, its_what.block->holders++;
        tell(0xc48bd0, &pairs, pairs.many + 1);
        pairs.all[pairs.many++] = pair;
    } else {
        tell(0xc48bd0, &pairs, pairs.many + 1);
        pairs.all[pairs.many++] = nullptr;
    }
    return pairs.many - 1;
}

// ---- 0xb9d240 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { int32_t x, z, to_x, to_z; };
void __thiscall plan_cleared(uint8_t *self, uint8_t *park, Listed *const *paths, uint8_t kind, Area in_area) {   // of whatever is not wholly in it: each that is taken out may leave another so
    g_repeats_zzzzzl++;
    enum : uint32_t { THINGS = 0x434, PLACE_OF = 0x40, SQUARES = 0x1c };
    struct Square { uint8_t unknown[0x15]; uint8_t kinds; uint8_t unknown16[2]; };
    struct Plan { uint8_t unknown[0x64]; int32_t wide; uint32_t unknown68; Square *all; } *const plan = (Plan *)self;
    static_assert(offsetof(Plan, all) == 0x6c && sizeof(Square) == 0x18);
    struct Path { uint32_t **all; uint32_t many, unknown[2], none, unknown14, first, end; };
    static_assert(offsetof(Path, end) == 0x1c);
    const auto square = [plan](int32_t x, int32_t z) -> uint8_t & { return plan->all[z * plan->wide + x].kinds; };
    const auto taken_out = [](Listed *one) {
        unlink((Node *)one);
        destroyed(one);
    };
    for (bool is_done = false; !is_done;) {
        is_done = true;
        for (Listed *one = or_none(in<Listed *>(park, THINGS)); one;) {
            Listed *const next = or_none(one->next);
            Area its;
            of(0x843900, &its);
            ask(one->thing + PLACE_OF, SQUARES, &its);
            bool is_out = its.x < in_area.x || its.to_x > in_area.to_x || its.z < in_area.z || its.to_z > in_area.to_z;
            for (int32_t x = its.x; !is_out && x <= its.to_x; x++)
                for (int32_t z = its.z; !is_out && z <= its.to_z; z++) is_out = !(square(x, z) & kind);
            if (is_out) {
                for (int32_t x = its.x; x <= its.to_x; x++)
                    for (int32_t z = its.z; z <= its.to_z; z++) square(x, z) &= ~kind;
                is_done = false;
                taken_out(one);
            }
            one = next;
        }
        for (Listed *one = or_none(*paths); one;) {
            Listed *const next = or_none(one->next);
            const Path *const path = (const Path *)one->thing;
            bool is_out = false;
            if (path && path->many != path->none)
                for (uint32_t **its = path->all + path->first; !is_out && its < path->all + path->end; its++) {
                    if (!*its) continue;
                    const int32_t x = **its & 0xff, z = **its >> 8 & 0xff;
                    is_out = x < in_area.x || x > in_area.to_x || z < in_area.z || z > in_area.to_z || !(square(x, z) & kind);
                }
            if (is_out) {
                for (uint32_t **its = path->all + path->first; its < path->all + path->end; its++)
                    if (*its) square(**its & 0xff, **its >> 8 & 0xff) &= ~kind;
                is_done = false;
                taken_out(one);
            }
            one = next;
        }
    }
}

// ---- 0xbe29e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t length_of(Listed *one) {
    int32_t many = 0;
    for (one = or_none(one); one; one = or_none(one->next)) many++;
    return many;
}
uint8_t *thing_at(Listed *one, int32_t which) {
    for (one = or_none(one); one; one = or_none(one->next))
        if (!which--) return one->thing;
    return nullptr;
}
void *__thiscall sound_group_made(uint8_t *self, uint8_t *maker, uint8_t *from) {   // of its parts, each with the number that its like has already or a new one
    g_repeats_zzzzzl++;
    enum : uint32_t { TABLE = 0xfa55e0, NUMBERS = 4, OF = 8, WORKROOM = 0x40, PARTS = 0x1c, WHOLE = 0x38, STEPS = 0x54, NAME = 0x78, HOW = 0x7c };
    struct Group { uint32_t unknown[4]; uint16_t name, parts, steps, how, many, unknown1a; void **all; } *const group = (Group *)self;
    static_assert(offsetof(Group, all) == 0x1c);
    struct Workroom {   // for as long as this is made
        uint8_t *const maker;
        uint32_t *const its;
        void *room() const { return in<void *>(in<void *>(maker, OF), WORKROOM); }
        Workroom(uint8_t *maker, uint32_t many) : maker(maker), its(tell<uint32_t *>(0xc09bb0, room(), many * 4)) {}
        ~Workroom() { tell(0xc09bd0, room(), its); }
        uint32_t &operator[](int32_t i) const { return its[i]; }
    };
    tell(0xbe2450, self, maker, or_none(in<Listed *>(from, WHOLE)));
    in(self, 0) = TABLE;
    group->name = group->parts = group->steps = group->how = group->many = 0;
    group->all = nullptr;
    void *const numbers = in<void *>(maker, NUMBERS);
    if (!numbers) return self;
    group->many = (uint16_t)length_of(in<Listed *>(from, PARTS));
    group->all = (void **)room_for_many(group->many * 4);
    {
        uint32_t *const kinds = tell<uint32_t *>(0xc09bb0, in<void *>(in<void *>(maker, OF), WORKROOM), group->many * 4u);
        uint32_t *const names = tell<uint32_t *>(0xc09bb0, in<void *>(in<void *>(maker, OF), WORKROOM), group->many * 4u);
        for (int32_t i = 0; i < group->many; i++) {
            uint8_t *const part = thing_at(in<Listed *>(from, PARTS), i);
            void *const room = memory(0x10);
            group->all[i] = room ? tell<void *>(0xbe28a0, room, maker, part) : nullptr;
            kinds[i] = in<uint16_t>(group->all[i], 2);
            names[i] = in(part, 4);
        }
        group->parts = (uint16_t)tell(0xc4ddb0, numbers, names, kinds, (uint32_t)group->many);
        tell(0xc09bd0, in<void *>(in<void *>(maker, OF), WORKROOM), kinds);
        tell(0xc09bd0, in<void *>(in<void *>(maker, OF), WORKROOM), names);
    }
    void *const name = in<void *>(from, NAME);
    group->name = (uint16_t)tell(0xc4da10, numbers, in(name, 0x10), in(name, 0x14));
    group->how = in<uint16_t>(from, HOW);
    const int32_t many = length_of(in<Listed *>(from, STEPS));
    const Workroom a(maker, many), b(maker, many), c(maker, many), d(maker, many);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const step = thing_at(in<Listed *>(from, STEPS), i);
        a[i] = in(step, 0x10), b[i] = in(step, 0x14), c[i] = in(step, 0x18), d[i] = in(step, 0x1c);
    }
    group->steps = (uint16_t)tell(0xc4e040, numbers, a.its, b.its, c.its, d.its, many);
    return self;
}

// ---- 0xcf0da0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mesh_drawn_less(uint8_t *self, uint32_t stands, int32_t which, uint32_t way, int32_t level, uint8_t is_faint, float seen) {   // with fewer triangles: three levels, and the same three from behind
    g_repeats_zzzzzl++;
    enum : uint32_t { MESHES = 8, STANDS = 0xb8, LOCKS = 8, UNLOCKS = 0xc, CORNERS = 0x10 };
    struct Look { uint32_t unknown[5], colour, unknown18, many, unknown20, *indices; };
    static_assert(offsetof(Look, indices) == 0x24);
    if (!way) return;
    void *const device = at<void *>(DEVICE);
    const auto look = [=] { return in<const Look **>(self, 0)[which]; };
    const auto mesh = [=] { return in<void **>(self, MESHES)[which]; };
    ask(device, STANDS, 0u, stands);
    const Look *const its = look();
    uint32_t state[8], begun;
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t colour = its->colour;
    if (is_faint) {
        uint32_t made[4];
        const uint32_t light = *tell<const uint32_t *>(0x402c40, made, 1.0f, 1.0f, 1.0f, seen), one = 1, two = 1;
        begun = tell(0x5bab50, state, &colour, &one, &two, &light, u, u, u, u, u, u, u, u, u, u, u, u);
    } else begun = tell(0x8534a0, state, &colour, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, DRAWS_WITH, way, begun);
    of(0xcd6480, (void *)DRAWN);
    void *const triangles = of<void *>(0xbffb60, (void *)(uintptr_t)its->many, 3);
    if (uint16_t *to = ask<uint16_t *>(triangles, LOCKS, 0u, its->many, 0u)) {
        const bool is_behind = level >= 3;
        const uint32_t *from = its->indices + (int32_t)its->many * (is_behind ? level - 3 : level);
        if (is_behind) {   // (the last triangle first)
            from += (int32_t)its->many - 3;
            for (int32_t i = 0; i < (int32_t)its->many / 3; i++, from -= 3)
                for (uint32_t k = 0; k < 3; k++) *to++ = (uint16_t)from[k];
        } else
            for (int32_t i = 0; i < (int32_t)its->many; i++) *to++ = (uint16_t)from[i];
        ask(triangles, UNLOCKS);
        const uint32_t many = look()->many;
        void *const corners = ask<void *>(mesh(), CORNERS, 0u);
        void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, triangles, many, 0, 0, 0, 0, 0, 0);
        ask(device, DRAWS, drawn);
        shared_less(drawn);
    }
    shared_less_by(triangles);
    tell(0xcd63a0, (void *)DRAWN, mesh(), 0u);
}

// ---- 0x853af0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ground_drawn_far(uint8_t *self, uint8_t *to) {   // all at once in one colour, or each of its parts that has anything to draw
    g_repeats_zzzzzl++;
    enum : uint32_t { SHAPE = 0xc, WAY = 0x10, HOW = 0x14, LOOK = 0x18, FROM = 0x1c, IS_LIT = 0x24, PARTS = 0x28, MANY = 0x2c, EMPTY = 0x34, ALL = 0x4c, PART_SIZE = 0x130 };
    enum : uint32_t { TO_PICTURE = 0x10, TO_COLOUR = 0x20, TO_WAY = 0x28, TO_KIND = 0x2c, TO_LOOK = 0x30, TO_PLACE = 0x40, PLACE = 8, PLACES = 0x78 };
    static const struct { uint32_t many, draws; } KINDS[] = {{0x18, 0x858300}, {0x30, 0x858380}, {0x80, 0x858970}, {0xc0, 0x858e50}, {0x100, 0x859d60}};
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    uint32_t state[8];
    const auto is_told = [to](uint32_t way, uint32_t kind, uint32_t look) {   // whether it is drawn so already
        if (way == in(to, TO_WAY) && in(to, TO_KIND) == kind && in(to, TO_LOOK) == look) return true;
        in(to, TO_LOOK) = look, in(to, TO_WAY) = way, in(to, TO_KIND) = kind;
        return false;
    };
    const auto drawn_with = [to](uint32_t begun) {
        ask(at<void *>(DEVICE), DRAWS_WITH, in(to, TO_WAY), begun);
        of(0xcd6480, (void *)DRAWN);
    };
    if (in(self, HOW) != 2) in(self, WAY) = of(0xcc1c60, in<void *>(self, SHAPE));
    tell(0x84d3a0, to, in(self, FROM), in(self, FROM + 4));
    tell(0x84d470, to, (uint32_t)self[IS_LIT]);
    if (!in(self, HOW)) {
        if (in<int32_t>(self, ALL) <= 0) return;
        if (!is_told(in(self, WAY), 1, ~0u)) {
            const uint32_t colour = in(to, TO_COLOUR);
            drawn_with(tell(0x431070, state, &colour, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u));
        }
        tell(0x857be0, self, to, to + TO_PICTURE);
        return;
    }
    const int32_t most = in<int32_t>(self, MANY) - in<int32_t>(self, EMPTY);
    int32_t drawn = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const part = in<uint8_t *>(self, PARTS) + i * PART_SIZE;
        if (*(int32_t *)part <= 0) continue;
        int32_t all = 0;
        for (const auto &kind : KINDS) all += in<int32_t>(part, kind.many);
        if (all > 0) {
            if (memcmp(part + PLACE, to + TO_PLACE, 8)) {
                memcpy(to + TO_PLACE, part + PLACE, 8);
                void *const drawing = called<void *>(0x425920);
                tell(0x9f8b40, in<void *>(drawing, PLACES), in(to, TO_PLACE), in(to, TO_PLACE + 4));
            }
            const uint32_t look = in(self, LOOK);
            if (!is_told(in(self, WAY), 2, look)) drawn_with(tell(0x8534a0, state, &look, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u));
            for (const auto &kind : KINDS)
                if (in<int32_t>(part, kind.many) > 0) tell(kind.draws, self, part);
        }
        if (++drawn >= most) return;
    }
}

// ---- 0xc59ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall search_made(uint8_t *self, uint32_t in_what, const Text *folder, const Text *pattern) {   // for files: all of them unless it is said which; one folder is named as another is, with /
    g_repeats_zzzzzl++;
    enum : uint32_t { TABLE = 0xfb7564, EVERY = 0xf27998, ALL = 0xf2e7a4 };
    Text &its_folder = in<Text>(self, 8), &its_pattern = in<Text>(self, 0xc), &its_way = in<Text>(self, 0x10);
    in(self, 0) = TABLE;
    in(self, 4) = in_what;
    its_folder.block = byte_letters(nullptr);
    its_pattern.block = pattern->block;
    pattern->block->holders++;
    its_way.block = byte_letters(nullptr);
    self[0x14] = 0;
    bool is_every;
    {
        const Text every(byte_letters((const char *)EVERY));
        is_every = !tell(0xbcf040, &its_pattern, &every);
    }
    if (is_every) {
        let_go(its_pattern.block);
        its_pattern.block = byte_letters((const char *)ALL);
    }
    {
        void *const room = memory(0x10);
        const Text way(room ? tell<Block>(0xbcfbf0, room, 2u) : nullptr);
        way.block->bytes[0] = '0', way.block->bytes[1] = 0;
        way.block->length = 1;
        text_shared(its_way.block, way.block);
    }
    if (folder->block->length) {
        if (folder->block->bytes[0] == '\\') {
            Text rest;
            text_shared(its_folder.block, *tell<const Block *>(0xbd0e90, (void *)folder, &rest, 1u, -1));
        } else text_shared(its_folder.block, folder->block);
    }
    for (uint32_t i = 0; i < its_folder.block->length; i++)
        if (own_byte((Text &&)its_folder, i) == '\\') own_byte((Text &&)its_folder, i) = '/';
    of(0xc59170, self);
    return self;
}

// ---- 0x9673f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Run {   // a list with its two ends
    Listed first, last;
    void empty() { first.next = &last, first.prev = nullptr, last.next = nullptr, last.prev = &first; }
    void add(Listed *one) { after(last.prev, one); }
};
static_assert(sizeof(Run) == 0x18);
typedef int32_t(__fastcall *Order)(const void *, const void *);
void __thiscall list_sorted(uint8_t *self, Run *list, Order order, int32_t many) {   // two at a time first, then those by twos
    g_repeats_zzzzzl++;
    enum : uint32_t { ROOM = 0x1106d98 };
    struct Room { Run *all; int32_t room; } &room = at<Room>(ROOM);
    Run *&runs = in<Run *>(self, 4);
    if (many < 2) return;
    if (many == 2) {
        Listed *const one = or_none(list->first.next), *const other = or_none(one->next);
        if (order(one->thing, other->thing) <= 0) return;
        of(0x9659a0, one);
        list->add(one);
        return;
    }
    many = (many + 1) >> 1;
    int32_t level = 0;
    for (int32_t its = many; its > 2; its = (its + 1) >> 1) level++;
    if (room.room < many + level) tell(0x967360, &room, (many + level) * 2);
    runs = room.all;
    int32_t at_run = level;
    for (Listed *one = or_none(list->first.next); one; at_run++) {
        runs[at_run].empty();
        Listed *const other = one->next, *const rest = or_none(other->next);
        if (!or_none(other)) {
            runs[at_run].add(one);
            break;
        }
        const bool is_after = order(one->thing, other->thing) > 0;
        runs[at_run].add(is_after ? other : one);
        runs[at_run].add(is_after ? one : other);
        one = rest;
    }
    for (; many > 2; level--) {   // (the runs of each time begin one before those of the last)
        int32_t made = 0, from = level;
        for (; from - level + 1 < many; from += 2, made++) tell(0x966da0, self, runs + from, runs + from + 1, runs + level - 1 + made, order);
        if (from - level < many) tell(0x966e40, self, runs + level - 1 + made++, runs + from);
        many = made;
    }
    tell(0x966da0, self, runs, runs + 1, list, order);
}

// ---- 0x5766d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_one_of(uint32_t which, const uint8_t *all, uint32_t many) {
    for (uint32_t i = 0; i < many; i++)
        if (all[i] == which) return true;
    return false;
}
void __thiscall guest_moves(uint8_t *self, const float *time) {   // for a moment, by what it does
    g_repeats_zzzzzl++;
    enum : uint32_t { DOES = 0x60, PLACE = 0x70, ON = 0x80, SEAT_OF = 0x12f5608, HEALTH = 0xc4, LOOKS_AT = 0x1c0, HEARS = 0x20c, WAITS_FOR = 0x230, BECOMES = 0x34, SHAPE = 0x6f4, FLAGS = 0x30, IS_SMALL = 0x2000 };
    static const uint8_t RIDES[] = {0x0d, 0x16, 0x0f, 0x34, 0x0a, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46}, FALLS[] = {0x2e, 0x2f, 0x30, 0x31, 0x44};
    static const struct { uint8_t does; uint32_t moves; } ON_RIDE[] = {{0x24, 0x56f710}, {0x45, 0x56f8a0}, {0x3d, 0x567c60}, {0x1e, 0x567e40}, {0x22, 0x567fa0}};
    static const struct { uint8_t does; uint32_t moves; } OTHERS[] = {{0x28, 0x56f930}, {0x2c, 0x56fa10}, {0x27, 0x55f9a0}, {0x2a, 0x55f9d0}, {0x29, 0x568860}, {0x32, 0x568860}, {0x2b, 0x568860}};
    const auto does = [self] { return in(self, DOES); };
    const auto moves = [=](uint32_t function) { tell(function, self, time); };
    const auto all_move = [&](auto... functions) { (moves(functions), ...); };
    const auto falls = [&] { return is_one_of(does(), FALLS, sizeof(FALLS)); };
    all_move(0x56f080, 0x5613a0, 0x561420);
    if (is_one_of(does(), RIDES, sizeof(RIDES)) && other<SEAT_OF>(self, ON) && *time > 0) {
        moves(0x565a60);
        if (does() == 0x16) moves(0x574740);
        in(self, WAITS_FOR) = ~0u;
        all_move(0x56f5c0, 0x566cd0, 0x561b80);
        if (does() == 0x0d) moves(0x574950);
        const uint32_t now = does();
        for (const auto &one : ON_RIDE)
            if (one.does == now) moves(one.moves);
        moves(0x568350);
        if (does() == 0x3b) moves(0x568150);
        moves(0x568670);
    }
    if (falls()) tell(0x576270, self, *time);
    else {
        const uint32_t now = does();
        for (const auto &one : OTHERS)
            if (one.does == now) moves(one.moves);
    }
    struct { int32_t harm; uint32_t unknown[2]; float by[3]; uint32_t unknown18[2]; } felt = {};
    const auto feels = [&](uint32_t function) { tell(function, self, time, &felt); };
    feels(0x56fb20), feels(0x5703e0), feels(0x561d70);
    if (felt.harm >= in<int32_t>(self, HEALTH)) {
        void *const look = of<void *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(of<void *>(0x560f80, self), SHAPE)));
        ask(self, BECOMES, in(look, FLAGS) & IS_SMALL ? 0x44u : 0x33u);
        return;
    }
    if (!falls()) moves(0x5706d0);
    if (does() == 0x0a || does() == 0x37) moves(0x570b40);
    if (does() == 0x13) feels(0x5665f0);
    else if (does() == 0x14) ask(self, BECOMES, 0x15u);
    moves(0x566e00);
    feels(0x567390);
    tell(0x576d40, self + LOOKS_AT, *(const uint32_t *)time, self, self + PLACE);
    tell(0x57a640, self + HEARS, *(const uint32_t *)time, self, self + PLACE);
    feels(0x567720);
    moves(0x55f940);
}

// ---- 0x8fd290 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall sprites_drawn(const uint32_t (*all)[4], int32_t many, uint32_t colour) {   // flat, two triangles each, as many at a time as can be numbered
    g_repeats_zzzzzl++;
    enum : uint32_t { LOCKS = 8, UNLOCKS = 0xc, MANY_CORNERS = 0x40000000 };
    const int32_t MOST = 0x3fff;
    struct Corner { uint32_t across, colour, down; };
    int32_t from = 0, to = many < MOST ? many : MOST;
    while (to > from) {
        const int32_t its = to - from;
        void *const corners = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(its * 4, 1, 3);
        Corner *corner = ask<Corner *>(corners, LOCKS, 0u, its * 4, 0u);
        const bool has_corners = corner;
        if (corner) {
            for (int32_t i = from; i < to; i++) {
                const uint32_t *const one = all[i];
                *corner++ = {one[0], colour, one[3]};
                *corner++ = {one[2], colour, one[3]};
                *corner++ = {one[0], colour, one[1]};
                *corner++ = {one[2], colour, one[1]};
            }
            ask(corners, UNLOCKS);
        }
        void *const triangles = of<void *>(0xbffb60, (void *)(uintptr_t)(its * 6), 3);
        uint16_t *index = ask<uint16_t *>(triangles, LOCKS, 0u, its * 6, 0u);
        const bool has_triangles = index;
        if (index) {
            static const uint8_t CORNERS[] = {0, 1, 2, 2, 1, 3};
            for (int32_t i = 0; i < its; i++)
                for (uint32_t k = 0; k < 6; k++) *index++ = (uint16_t)(i * 4 + CORNERS[k]);
            ask(triangles, UNLOCKS);
        }
        if (has_corners && has_triangles) {
            void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, triangles, MANY_CORNERS, 0, 0, 0, 0, 0, 0);
            ask(at<void *>(DEVICE), DRAWS, drawn);
            shared_less(drawn);
        }
        shared_less_by(corners);
        shared_less_by(triangles);
        from = to;
        to = to + MOST < many ? to + MOST : many;
    }
}

// ---- 0xc3bb50 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Name { const char *name; uint32_t place; uint16_t unknown, number; };
struct HashedName : Name { uint32_t hash; };
static_assert(sizeof(Name) == 0xc && sizeof(HashedName) == 0x10);
struct NamesOf { uint8_t *const *kind; int32_t many; uint32_t first; };   // of one kind, among all
struct Archive {
    uint8_t unknown[0x24];
    Block path;
    uint8_t unknown28[4];
    int32_t numbers;
    uint8_t unknown30[0x30];
    uint32_t version;
    uint8_t is_hashed;
    uint8_t unknown65[7];
    struct Part { uint32_t unknown[12]; uint32_t many; uint32_t unknown34[2]; const struct Index { uint32_t size, unknown; const uint8_t *all; } *index; } *part;
    uint8_t unknown70[0x14];
    uint8_t is_numbered;
    uint8_t unknown85[3];
    const uint8_t *are_packed;
    uint8_t unknown8c[0x14];
    uint8_t is_plain;
    uint8_t unknowna1[7];
    uint32_t kinds;
    uint32_t unknownac;
    const NamesOf *kind;
};
static_assert(offsetof(Archive, version) == 0x60 && offsetof(Archive, part) == 0x6c && offsetof(Archive, is_numbered) == 0x84 && offsetof(Archive, are_packed) == 0x88);
static_assert(offsetof(Archive, is_plain) == 0xa0 && offsetof(Archive, kinds) == 0xa8 && offsetof(Archive, kind) == 0xb0 && offsetof(Archive::Part, index) == 0x3c);
template <class F> int32_t halved(uint32_t first, uint32_t last, F compared) {   // where it is among sorted ones (-1: nowhere)
    for (;;) {
        const uint32_t which = (first + last) >> 1;
        const int32_t its = compared(which);
        if (!its) return which;
        if (its < 0) {
            if (first >= which) return -1;
            last = which - 1;
        } else {
            if (which >= last) return -1;
            first = which + 1;
        }
    }
}
const uint32_t *__thiscall file_in_archive(Archive *self, const char *name, Block *path, uint32_t *how, uint32_t *kept_hash, uint32_t *length) {
    g_repeats_zzzzzl++;
    enum How : uint32_t { IS_SHARED = 1, IS_PACKED = 2 };
    const uint16_t NO_NUMBER = 0xffff;
    if (self->part->many < 1) return nullptr;
    const Archive::Part::Index *const index = self->part->index;
    int32_t many = -1;
    uint32_t first = 0;
    const auto ordered = [name](const char *other) { return ((int(__cdecl *)(const char *, const char *))0xde22df)(name, other); };
    if (self->version == 5) {   // (the names of a kind are together; its kind is after the last colon)
        uint32_t its_length = length ? *length : 0;
        if (!its_length) {
            its_length = strlen(name);
            if (length) *length = its_length;
        }
        if (self->kinds) {
            const char *kind = name + its_length;
            if (*kind != ':')
                while (kind != name && *--kind != ':') {}
            kind++;
            const int32_t which = halved(0, self->kinds - 1, [=](uint32_t i) { return -tell<int32_t>(0xbcec90, *self->kind[i].kind + 0x10, kind); });
            const NamesOf &its = self->kind[which < 0 ? self->kinds : (uint32_t)which];
            many = its.many, first = its.first;
        }
    }
    const auto found = [&](const Name &its, const Name &numbered) {
        if (path) text_shared(*path, self->path);
        if (how) {
            *how = 0;
            bool is_known = true, is_packed = false;
            if (self->version == 5) {
                if (self->is_numbered && numbered.number != NO_NUMBER) *how = IS_SHARED;
                is_packed = tell<uint8_t>(0xc3ace0, self, numbered.number == NO_NUMBER ? ~0u : (uint32_t)numbered.number) != 0;
            } else if (self->version == 4) {
                if (self->is_numbered && numbered.number) *how = IS_SHARED;
                is_packed = self->numbers > 0 ? self->are_packed[0] & 1 : !self->is_plain;
            } else is_known = false;
            if (is_known && is_packed) *how |= IS_PACKED;
        }
        return &its.place;
    };
    if (!self->is_hashed) {
        const Name *const all = (const Name *)index->all + first;
        const uint32_t its_many = many != -1 ? (uint32_t)many : index->size / sizeof(Name);
        if (!its_many) return nullptr;
        const int32_t which = halved(0, its_many - 1, [&](uint32_t i) { return ordered(all[i].name); });
        return which < 0 ? nullptr : found(all[which], all[which]);
    }
    uint32_t hash = kept_hash ? *kept_hash : 0;
    if (!hash) {
        hash = of(0xbda9c0, (void *)name);
        if (kept_hash) *kept_hash = hash;
    }
    const uint32_t its_many = many != -1 ? (uint32_t)many : index->size / sizeof(HashedName);
    const HashedName *const all = (const HashedName *)index->all + first;
    if (!its_many) return nullptr;
    const int32_t like = halved(0, its_many - 1, [&](uint32_t i) { return hash < all[i].hash ? -1 : hash > all[i].hash; });
    if (like < 0) return nullptr;
    int32_t from = like, to = like;   // (those of the same hash)
    while (all[from - 1].hash == hash) from--;
    while ((uint32_t)to + 1 < its_many && all[to + 1].hash == hash) to++;
    if (from == to) return ordered(all[like].name) ? nullptr : found(all[like], all[like]);
    const int32_t which = halved(from, to, [&](uint32_t i) { return ordered(all[i].name); });
    return which < 0 ? nullptr : found(all[which], all[like]);
}

// ---- 0x88d700 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Models {   // of a thing: the shapes of each of its parts, how each stands, and what is drawn of it
    uint32_t flags, unknown4;
    uint8_t *drawn_by, *plan;
    uint32_t unknown10[4], from[2], unknown28[22];
    uint8_t **shapes[8];
    int32_t *ways[8];
    uint32_t *drawn[8];
    uint32_t unknowne0[5];
    uint8_t *whole;
    uint32_t unknownf8[14];
    uint32_t colours;
};
static_assert(offsetof(Models, from) == 0x20 && offsetof(Models, shapes) == 0x80 && offsetof(Models, whole) == 0xf4 && offsetof(Models, colours) == 0x130);
struct ShapeMade {   // one that is made instead of another
    enum : uint32_t { ALL = 0x130bbf8, IS_PLAIN = 8 };
    Models *const its;
    uint8_t *const factory, *const old;
    uint8_t *made = nullptr;
    ShapeMade(Models *its, uint8_t *factory, uint8_t *old) : its(its), factory(factory), old(old) {}
    ~ShapeMade() { tell(0x8536c0, factory, old); }
    bool is_plain() const { return its->flags & IS_PLAIN; }
    uint8_t *make(uint8_t *&kept) { return kept = made = tell<uint8_t *>(0x856400, factory, old, is_plain() ? 0u : its->colours); }
    void drawn_no_more(uint32_t drawn, uint32_t how) { tell(0x855a20, old, drawn, how); }
    uint32_t drawn(uint32_t how) { return tell(0x854a20, made, its->from[0], its->from[1], how); }
    void taken_over() { of(0x853ae0, old), of(0x853ad0, made); }
};
void __stdcall models_made_anew(Models *self) {
    g_repeats_zzzzzl++;
    enum : uint32_t { PARTS = 0x14, PART = 0x18, WAY = 0x10, KIND = 0xc, IS_OWN = 0x9000, IS_KEPT = 4, IS_WHOLE = 2, UNDER = 0x6c };
    uint8_t *const factory = at<uint8_t *>(ShapeMade::ALL);
    const auto kind_of = [](uint8_t *shape) { return in(shape, KIND); };
    for (int32_t i = 0; i < in<int32_t>(self->plan, PARTS); i++) {
        uint8_t *const part = in<uint8_t **>(self->plan, PART)[i];
        const auto anew = [&](int32_t j, uint32_t how) {
            ShapeMade one(self, factory, self->shapes[i][j]);
            one.drawn_no_more(self->drawn[i][j], how);
            one.make(self->shapes[i][j]);
            self->drawn[i][j] = one.drawn(how);
        };
        const auto otherwise = [&](int32_t j, uint8_t *shape, int32_t how) {   // (-1: by the way that it stands)
            ShapeMade one(self, factory, self->shapes[i][j]);
            one.make(self->shapes[i][j]);
            if (kind_of(shape) == IS_WHOLE) {
                one.taken_over();
                return;
            }
            const auto its_way = [&] { return how >= 0 ? (uint32_t)how : (uint32_t)(self->ways[i][j] == -1); };
            one.drawn_no_more(self->drawn[i][j], its_way());
            self->drawn[i][j] = one.drawn(its_way());
        };
        if (*(uint32_t *)part == 0) {
            const int32_t many = in<int32_t>(in<void *>(part, 8), 0x24);
            for (int32_t j = 0; j < many; j++) {
                uint8_t *const shape = in<uint8_t **>(in<void *>(part, 8), 0x28)[j];
                const uint32_t way = in(shape, WAY);
                if (way & IS_OWN) anew(j, 3);
                else if (way & IS_KEPT) otherwise(j, shape, 3);
                else {
                    uint8_t *const by = kind_of(shape) == IS_WHOLE && self->flags & ShapeMade::IS_PLAIN ? in<uint8_t *>(self->drawn_by, 0xc) : nullptr;
                    if (by && (*(int32_t *)by & (int32_t)0xff000000) >= 0x1000000 && in(by, 0x34)) {   // (what is under it is taken over as well)
                        ShapeMade one(self, factory, self->shapes[i][j]);
                        of(0x853ae0, in<void *>(one.old, UNDER));
                        of(0x853ae0, one.old);
                        self->shapes[i][j] = one.made = tell<uint8_t *>(0x856400, factory, one.old, self->colours);
                        of(0x853ad0, one.made);
                        of(0x856440, self->shapes[i][j]);
                        of(0x853ad0, in<void *>(self->shapes[i][j], UNDER));
                    } else otherwise(j, shape, -1);
                }
            }
        } else if (*(uint32_t *)part == 3) {
            const int32_t many = in<int32_t>(in<void *>(part, 0x14), 0x44), more = in<int32_t>(in<void *>(part, 0x14), 0x38);
            int32_t j = 0;
            for (; j < many; j++) {
                uint8_t *const shape = in<uint8_t **>(in<void *>(part, 0x14), 0x48)[j];
                if (in(shape, WAY) & (IS_OWN | IS_KEPT)) anew(j, 3);
                else otherwise(j, shape, -1);
            }
            for (int32_t k = 0; k < more; k++) {
                uint8_t *const shape = in<uint8_t **>(in<void *>(part, 0x14), 0x3c)[k];
                if (in(shape, WAY) & (IS_OWN | IS_KEPT)) anew(j + k, 4);
                else otherwise(j + k, shape, 2);
            }
        } else if (*(uint32_t *)part == 4) {
            ShapeMade one(self, factory, self->whole);
            of(0x853ac0, one.old);
            one.make(self->whole);
            of(0x853ab0, one.made);
        }
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x946be0[] = {0x6a, 0xff, 0x68, 0xab, 0xad, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZL::WallRead", 0x946be0, first_0x946be0, (&wall_read), &g_repeats_zzzzzl);
static const uint8_t first_0xc39f50[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x0c, 0x10, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZL::TextsRead", 0xc39f50, first_0xc39f50, (&texts_read), &g_repeats_zzzzzl);
static const uint8_t first_0xbaba80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc9, 0xbc, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZL::WayOutLookedFor", 0xbaba80, first_0xbaba80, (&way_out_looked_for), &g_repeats_zzzzzl);
static const uint8_t first_0xc4da10[] = {0x6a, 0xff, 0x68, 0x1e, 0x1c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZL::PairNumbered", 0xc4da10, first_0xc4da10, (&pair_numbered), &g_repeats_zzzzzl);
static const uint8_t first_0xb9d240[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x8d, 0xa4, 0x24, 0x00, 0x00};
REWRITE("RepeatsZZZZZL::PlanCleared", 0xb9d240, first_0xb9d240, (&plan_cleared), &g_repeats_zzzzzl);
static const uint8_t first_0xbe29e0[] = {0x6a, 0xff, 0x68, 0x63, 0xdf, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZL::SoundGroupMade", 0xbe29e0, first_0xbe29e0, (&sound_group_made), &g_repeats_zzzzzl);
static const uint8_t first_0xcf0da0[] = {0x83, 0xec, 0x2c, 0x53, 0x8b, 0x1d, 0xb8, 0x0d, 0x3d, 0x01, 0x56, 0x8b, 0x74, 0x24};
REWRITE("RepeatsZZZZZL::MeshDrawnLess", 0xcf0da0, first_0xcf0da0, (&mesh_drawn_less), &g_repeats_zzzzzl);
static const uint8_t first_0x853af0[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x8b, 0xd9, 0x83, 0x7b, 0x14, 0x02, 0x56, 0x57, 0x74};
REWRITE("RepeatsZZZZZL::GroundDrawnFar", 0x853af0, first_0x853af0, (&ground_drawn_far), &g_repeats_zzzzzl);
static const uint8_t first_0xc59ab0[] = {0x6a, 0xff, 0x68, 0x48, 0x26, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZL::SearchMade", 0xc59ab0, first_0xc59ab0, (&search_made), &g_repeats_zzzzzl);
static const uint8_t first_0x9673f0[] = {0x83, 0xec, 0x1c, 0x53, 0x8b, 0x5c, 0x24, 0x2c, 0x83, 0xfb, 0x02, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZL::ListSorted", 0x9673f0, first_0x9673f0, (&list_sorted), &g_repeats_zzzzzl);
static const uint8_t first_0x5766d0[] = {0x83, 0xec, 0x20, 0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x30, 0x57, 0x8b, 0xf1, 0xe8};
REWRITE("RepeatsZZZZZL::GuestMoves", 0x5766d0, first_0x5766d0, (&guest_moves), &g_repeats_zzzzzl);
static const uint8_t first_0x8fd290[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x8b, 0x45, 0x0c, 0x53, 0x56};
REWRITE("RepeatsZZZZZL::SpritesDrawn", 0x8fd290, first_0x8fd290, (&sprites_drawn), &g_repeats_zzzzzl);
static const uint8_t first_0xc3bb50[] = {0x83, 0xec, 0x0c, 0x8b, 0x41, 0x6c, 0x83, 0x78, 0x30, 0x01, 0x89, 0x0c, 0x24, 0x73};
REWRITE("RepeatsZZZZZL::FileInArchive", 0xc3bb50, first_0xc3bb50, (&file_in_archive), &g_repeats_zzzzzl);
static const uint8_t first_0x88d700[] = {0x83, 0xec, 0x18, 0x55, 0x8b, 0x2d, 0xf8, 0xbb, 0x30, 0x01, 0x57, 0x8b, 0x7c, 0x24};
REWRITE("RepeatsZZZZZL::ModelsMadeAnew", 0x88d700, first_0x88d700, (&models_made_anew), &g_repeats_zzzzzl);
