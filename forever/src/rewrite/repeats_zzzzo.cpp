// More of the same kind: pictures of tracks taken, a list of tracks named, meshes drawn together, windows and particles made, a wall let go
// of its neighbours, a model opened again.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzo;

enum : uint32_t { TOLD = 0x130ac18, ONE_PICTURE = 0x1306cd0 };

template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
Block words_from(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }
void refers_now(uint8_t *self, uint32_t offset, void *object) {
    forget(self + offset);
    refer(self + offset, of<uint8_t *>(0x805700, object));
}
void refers_to_none(uint8_t *self, uint32_t offset) {
    forget(self + offset);
    refer(self + offset, called<uint8_t *>(0x805750));
}
void in_front_of(Node *end, Node *node) {   // the last in a list from here on
    node->prev = end->prev;
    end->prev->next = node;
    node->next = end;
    end->prev = node;
}
void added_letters(Block &text, const uint16_t *from) {   // (as they are counted first)
    uint32_t many = 0;
    while (from[many]) many++;
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
void put_last(Node *list, void *value) {
    Node *const node = (Node *)memory(sizeof(Node));
    if (node) node->value = value;
    in_front_of(list, node);
}

// ---- 0x473f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pictures_taken(uint8_t *self) {   // of each track that waits for one, and nothing waits any longer
    g_repeats_zzzzo++;
    enum : uint32_t { WAITING = 4, MANY = 0xc, GAME = 0x13429a8, SHOWN = 0x48, OWN = 0x200, SCENERY = 0x1d8, SIZE = 0x1d0, CAMERA = 0x10, NAME = 0x1c0, WRITER = 0x13d2ebc, ALL = 0x12f5798 };
    const auto game = [] {
        void *const it = at<void *>(GAME);
        return it ? it : called<void *>(0xa63450);
    };
    uint8_t *before;
    {
        uint8_t *const it = (uint8_t *)game();
        before = in<uint8_t *>(it, SHOWN);
        if (!before) before = it + OWN;
    }
    struct Hidden { uint8_t *thing; uint8_t was_hidden, unknown5[3]; };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const auto one = [self, i] { return in<uint8_t **>(self, WAITING)[i]; };
        in<void *>(game(), SHOWN) = one() + CAMERA;
        uint8_t *hidden = nullptr;
        if (ask<uint8_t>(one(), 4)) {
            uint8_t *const it = one();
            if (in(it, SCENERY)) {
                hidden = (uint8_t *)made_in(0x118, 0x471180, in(it, SIZE));
                for (int32_t z = -1; z < 2; z++) {
                    const uint8_t *const where = in<const uint8_t *>(it, SCENERY);
                    const uint8_t by_x = where[0x88], by_z = where[0x89];
                    for (int32_t x = -1; x < 2; x++) {
                        if (!at(ONE_PICTURE)) made_in(0xe4, 0x7b6180, 0u);
                        tell(0x7bb530, at<void *>(ONE_PICTURE), by_x + x, by_z + z, hidden);
                    }
                }
                of(0x471370, hidden);
            }
        }
        {
            Text name;
            const uint32_t its = ask(one(), 8, &name);
            ask(at<void *>(WRITER), 0x14, its);
        }
        if (!at(ALL)) made_in(0x58, 0x61e450, 0u, 0u, 0u);
        void *const all = at<void *>(ALL);
        made_known(all);
        tell(0x61ffe0, all, of(0x4737b0, one()));
        if (hidden) {
            enum : uint32_t { EACH = 0x10c, EACH_MANY = 0x114, IS_SEEN = 0x2b0 };
            for (int32_t k = 0; k < in<int32_t>(hidden, EACH_MANY); k++) {
                const Hidden &its = in<const Hidden *>(hidden, EACH)[k];
                if (!its.was_hidden) its.thing[IS_SEEN] = 1;
            }
            if (void *const each = in<void *>(hidden, EACH)) {
                freed(each);
                in(hidden, EACH) = 0;
            }
            destroyed(hidden);
        }
        if (uint8_t *const it = one()) {
            let_go(in<Block>(it, NAME));
            in(it, CAMERA) = 0xf284e0;
            destroyed(it);
        }
    }
    if (in<int32_t>(self, MANY) <= 0) return;
    const bool is_own = before == (uint8_t *)game() + OWN;
    in<void *>(game(), SHOWN) = is_own ? nullptr : before;
    in(self, MANY) = 0;
}

// ---- 0x66b360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tracks_named(uint8_t *self) {   // the player's own first, unless a tutorial forbids it
    g_repeats_zzzzo++;
    enum : uint32_t { LIST = 0xd8, TRACKS = 0xdc, MANY = 0xe0, NAMES = 0x1c8, TUTORIAL = 0x1342708, IS_FIXED = 0xa4 };
    uint8_t is_fixed = 0;
    if (at(TUTORIAL) && of(0xa1f810, at<void *>(TUTORIAL))) is_fixed = of<const uint8_t *>(0xa1f810, at<void *>(TUTORIAL))[IS_FIXED];
    const auto list = [self] { return in<void *>(self, LIST); };
    tell(0x6a0b20, list(), is_fixed ? in(self, MANY) : in(self, MANY) + 1);
    const auto named = [&list](int32_t row, const Block &name) {
        void *const its = list();
        text_shared(in<Block *>(its, NAMES)[row], name);
        of(0x6a0560, its);
    };
    const uint32_t first = is_fixed ? 0 : 1;
    if (first) {
        GameTextRef ref("TrackBrowser_CustomTrack");
        const Text name(wide_or_none(ref.chars));
        named(0, name.block);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const auto track = [self, i] { return in<void **>(self, TRACKS)[i]; };
        Text name;
        tell(0x66ac40, track(), &name);
        if (of<uint8_t>(0x66a580, track())) {
            GameTextRef ref("TrackBrowser_LockedSuffix");
            added_letters(name.block, ref.chars);
        }
        named(first + i, name.block);
    }
    tell(0x6a0040, list(), 0u);
}

// ---- 0x618c70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall marks_made(uint8_t *self) {   // the kinds of thing that a mark is put on, and how large each is
    g_repeats_zzzzo++;
    enum : uint32_t { NAME = 4, PAIRS = 8, LAST = 0x14, KINDS = 0x1c, KINDS_MANY = 0x20, STATE = 0x24, SHOWS = 0x3c, WINDOW = 0x40, ITS_KIND = 0x12f5778, OWNER = 0xd4 };
    self[0] = 0;
    in<Block>(self, NAME) = no_wide_text();
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + PAIRS, 4, 2, 0x4027f0, 0x4012e0);
    in(self, 0x10) = 0;
    in(self, LAST) = 1;
    in(self, 0x18) = 0;
    in(self, KINDS) = in(self, KINDS_MANY) = 0;
    in<void *>(self, STATE) = memory(8);
    in<float>(self, 0x30) = in<float>(self, 0x34) = -1;
    in<void *>(self, SHOWS) = made_in(0x90, 0x617740);
    uint8_t *window = (uint8_t *)memory(0xd8);
    if (window) {
        {
            Text name;
            const uint32_t its = tell(0x41c740, &name, at(ITS_KIND));
            tell(0x6af7e0, window, at(ITS_KIND), its);
        }
        in(window, 0) = 0xf430c8;
        in(window, 4) = 0xf430b0;
        in<void *>(window, OWNER) = self;
    }
    in<uint8_t *>(self, WINDOW) = window;
    in<uint8_t *>(self, STATE)[4] = 0;
    struct Kind { uint32_t part; float size; };
    static const struct { Kind its; uint32_t place; } KINDS_KNOWN[] = {{{0x12f8e4c, 2}, 0x12f5764}, {{0x12f9f5c, 1.5f}, 0x12f5754}, {{0x12fb888, 3}, 0x12f576c}, {{0x12ff184, 2}, 0x12f575c}, {{0x12fb2d4, 3}, 0x12f5768}, {{0x12fc90c, 2}, 0x12f5758}, {{0x13034e4, 3}, 0x12f5760}};
    for (const auto &known : KINDS_KNOWN) {
        const uint32_t place = in(self, KINDS_MANY);
        tell(0x6173b0, self + KINDS, place + 1);
        in<Kind *>(self, KINDS)[place] = known.its;
        in(self, LAST) = place + 1;
        at(known.place) = place;
    }
    return self;
}

// ---- 0xab45d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Placed3 { uint32_t reference, handle, more[3], how; };
struct Tunnel {   // as a design has it
    uint32_t a, b;
    uint8_t is_c, unknown9[3];
    uint32_t c, d, e, f, g, h, look;
    uint8_t red, green, blue, unknown2b;
    Placed3 *parts;
    int32_t many;
    uint32_t wide, high;
    struct End { uint32_t reference, handle, more[3]; } ends[4];
};
static_assert(sizeof(Placed3) == 0x18 && offsetof(Tunnel, look) == 0x24 && offsetof(Tunnel, parts) == 0x2c && offsetof(Tunnel, ends) == 0x3c);
void __thiscall tunnel_shown(uint8_t *self, Tunnel *tunnel) {   // its look, what stands in it, and what stands on each side
    g_repeats_zzzzo++;
    enum : uint32_t { RIDER_KEPT = 0x160, LOOK = 0x17c, LOOKS = 0x13ce3dc, LOOK_PART = 0x13ce3f8, STANDING = 0x1dc, AT_SIDES = 0x1f4, MODEL = 0x40, SIDE_PART = 0x12f4b34 };
    kept_anew(self + RIDER_KEPT, 0xf91d50, nullptr, 0xa9a440);
    const auto looks = [] {
        if (!at(LOOKS)) at<void *>(LOOKS) = made_in(0xc, 0xac3e30);
        return at<void *>(LOOKS);
    };
    const auto looks_as = [self](void *look) { kept_anew(self + LOOK, 0xf911c4, look, 0xa85410); };
    looks_as(tell<void *>(0xac2bc0, looks(), &tunnel->look));
    if (!other<LOOK_PART>(self, LOOK)) looks_as(of<void *>(0xac2c50, looks()));
    in(self, 0x120) = tunnel->c;
    in(self, 0x130) = tunnel->e;
    in(self, 0x138) = tunnel->g;
    in(self, 0x134) = tunnel->f;
    in(self, 0x140) = tunnel->h;
    in(self, 0x118) = tunnel->b;
    in(self, 0x114) = tunnel->a;
    self[0x11c] = tunnel->is_c;
    in(self, 0x124) = tunnel->d;
    in(self, 0x128) = tunnel->wide;
    in(self, 0x12c) = tunnel->high;
    in(self, 0x1b4) = tunnel->red;
    in(self, 0x1b8) = tunnel->green;
    in(self, 0x1bc) = tunnel->blue;
    for (int32_t i = 0; i < tunnel->many; i++) {
        uint8_t *const part = part_of(&tunnel->parts[i].handle, DISPLAY);
        if (!part) continue;
        uint8_t *const made = (uint8_t *)made_in(0x130, 0x84cae0, 0u, 0u, 0u);
        ask(made + MODEL, 0x80, part, 0u, 0u, 0u, of(0xa96e10, (void *)(uintptr_t)tunnel->parts[i].how), 0u, 1u);
        put_last(in<Node *>(self, STANDING), made);
    }
    in(self, 0x210) = 0;
    static const struct { uint32_t x, z, turned; } SIDES[] = {{~0u, 0, 2}, {0, 1, 3}, {1, 0, 0}, {0, ~0u, 1}};
    for (uint32_t i = 0; i < 4; i++) {
        uint8_t *const part = part_of(&tunnel->ends[i].handle, SIDE_PART);
        if (!part) continue;
        uint8_t *const made = (uint8_t *)made_in(0x208, 0xa7d3a0, 0u, 0u, 0u);
        tell(0xa7d8a0, made, part);
        put_last(in<Node *>(self, AT_SIDES), made);
        uint32_t y = 0, turned = SIDES[i].turned;
        tell(0x843d60, made + MODEL, 1u, SIDES[i].x, SIDES[i].z, &y, &turned, 0u, 0xfu, ~0u, 0u, 0u, 1u);
    }
    made_known(self);
    self[0x20c] = self[0x20d] = 0;
}

// ---- 0xc6c590 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Colour { uint32_t all; };   // (given in place)
uint8_t *__thiscall list_window_made(uint8_t *self, void *title, uint8_t *more, uint32_t a, uint32_t b, uint32_t how, uint32_t c, uint32_t d, Colour behind, Colour within) {   // a frame, what fills it, and what it is moved by
    g_repeats_zzzzo++;
    enum : uint32_t { INNER = 0x100, CLIENT = 0x104, BAR = 0x108, TITLE = 0x10c, WITHIN = 0x128, FLAGS = 0x1c, HAS_BAR = 1 << 15, ADDS = 0xbc, LISTS = 0xb0, FADES = 0xc8 };
    const auto lists_none = [](uint8_t *window) {   // (its two ends)
        uint8_t *const ends = window + LISTS;
        in<void *>(ends, 0) = ends + 0xc;
        in(ends, 4) = 0;
        in(ends, 8) = 0;
        in(ends, 0xc) = 0;
        in<void *>(ends, 0x10) = ends;
        in(ends, 0x14) = 0;
    };
    tell(0xc69e20, self, title, 0u, a, b, how, c, d, behind, 0u);
    in(self, 0) = 0xfb8f40;
    in(self, INNER) = in(self, CLIENT) = in(self, BAR) = in(self, TITLE) = 0;
    self[0x110] = 0;
    in(self, 0x124) = 0;
    in<Colour>(self, WITHIN) = within;
    uint8_t *const frame = (uint8_t *)memory(0xe0);
    if (frame) {
        const Text name(wide_text("WC"));
        tell(0xc65f20, frame, &name, how | 0x180);
        lists_none(frame);
        in<float>(frame, FADES) = 0.04f;
        in(frame, 0) = 0xfb82a8;
        in(frame, 0xd0) = d;
    }
    in<void *>(self, TITLE) = made_in(0xf0, 0xc6a720, title, 0x90u);
    ask(frame, ADDS, in(self, TITLE));
    uint8_t *const client = (uint8_t *)memory(0xf0);
    if (client) {
        uint8_t *filler = (uint8_t *)memory(0xc0);
        Text filler_name;
        if (filler) {
            filler_name.block = wide_text("window filler");
            filler = tell<uint8_t *>(0xc66d30, filler, &filler_name, in<Colour>(self, WITHIN), 1.0f);
        }
        const Text name(wide_text("client"));
        tell(0xc65f20, client, &name, 0x1a0u);
        lists_none(client);
        in<float>(client, FADES) = 0.04f;
        in(client, 0) = 0xfb7ee0;
        in(client, 0xd0) = in(client, 0xd4) = 0;
        in(client, 0xd8) = c;
        in(client, 0xdc) = 0;
        in(client, 0xe0) = 0xff202020;
        in<void *>(client, 0xe4) = filler;
    }
    in<void *>(self, CLIENT) = in<void *>(self, INNER) = client;
    if (in(self, FLAGS) & HAS_BAR) {
        void *bar = memory(0xf0);
        if (bar) {
            const Text name(wide_text("scrollbar"));
            bar = tell<void *>(0xc69ab0, bar, &name, 0u, 0x8010u, 0u, 0.016f, Colour{0xffb0b0b0});
        }
        in<void *>(self, BAR) = bar;
        ask(in<void *>(self, CLIENT), ADDS, bar);
        in<void *>(self, INNER) = bar;
    }
    of(0xc674e0, self);
    ask(frame, ADDS, in(self, CLIENT));
    tell(0xc67710, self, frame);
    if (more) {
        if (void *const inner = in<void *>(self, INNER)) ask(inner, ADDS, more);
        else tell(0xc67710, self, more);
    }
    return self;
}

// ---- 0xa0f190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Piece3 { uint8_t *thing; int32_t next; };
struct Alike { uint32_t unknown0[2]; int32_t next, first; uint32_t unknown10[2]; };
struct Look { uint32_t look; int32_t first; };
static_assert(sizeof(Alike) == 0x18);
void __fastcall pieces_drawn(uint8_t *self) {   // each look once, as many at a time as one mesh holds
    g_repeats_zzzzo++;
    enum : uint32_t { PIECES = 0, PIECES_MANY = 8, ALIKE = 0xc, ALIKE_MANY = 0x14, LOOKS = 0x18, LOOKS_MANY = 0x20, HOW = 0x13d0e34, LISTED = 0x1342638, WAYS = 0x10f1f78 };
    enum : uint32_t { MOST = 0x4000, MOST_INDICES = 0x8000, LODS = 0xdc, LOD = 0xe0, TINT = 0xc4, FADED = 0xc8, WAY = 0xc0, PLACE = 0x80 };
    struct Shape { int32_t points, indices; };
    struct Point { uint8_t all[0x20]; };
    const auto shape_of = [](const Piece3 &one) { return in<Shape **>(one.thing, LODS)[in(one.thing, LOD)]; };
    const auto pieces = [self] { return in<const Piece3 *>(self, PIECES); };
    const auto given_up = [](uint8_t *buffer) { if (!--in<int16_t>(buffer, 4)) ask(buffer, 0, 1u); };
    void *const device = at<void *>(SCREEN);
    not_moved();
    for (int32_t i = 0; i < in<int32_t>(self, LOOKS_MANY); i++) {
        const Look &look = in<const Look *>(self, LOOKS)[i];
        ask(device, 0xac, look.look, at(HOW));
        of(0xcd6480, &at(LISTED));
        for (int32_t k = look.first; k >= 0;) {
            const Alike &alike = in<const Alike *>(self, ALIKE)[k];
            for (int32_t next = alike.first; next >= 0;) {
                int32_t many = 0, points = 0, indices = 0;
                for (int32_t piece = next; piece >= 0; piece = pieces()[piece].next) {
                    const Shape &shape = *shape_of(pieces()[piece]);
                    if (shape.points + points > (int32_t)MOST || shape.indices + indices > (int32_t)MOST_INDICES) break;
                    many++;
                    points += shape.points;
                    indices += shape.indices;
                }
                uint8_t *const its_points = ((uint8_t *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(points, 0x1005, 3);
                uint8_t *const its_indices = ((uint8_t *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(indices, 3);
                uint8_t *const mesh = ((uint8_t *(__fastcall *)(uint32_t, void *, void *, float, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, its_points, its_indices, 2, 0, 0, 0, 0, 0, 0);
                given_up(its_points);
                given_up(its_indices);
                Point *to = ask<Point *>(its_points, 8, 0u, points, 0u);
                uint16_t *to_index = ask<uint16_t *>(its_indices, 8, 0u, indices, 0u);
                for (int32_t from = 0; many; many--) {
                    const Piece3 &one = pieces()[next];
                    next = one.next;
                    struct { uint32_t tint, faded; uint8_t is_lit; } lit = {in(one.thing, TINT), in(one.thing, FADED), 1};
                    Shape *const shape = shape_of(one);
                    tell(0xcd1450, shape, &lit, one.thing + PLACE, WAYS + (in(one.thing, WAY) & 3) * 8, to);
                    tell(0xcd0490, shape, from, to_index);
                    to += shape->points;
                    to_index += shape->indices;
                    from += shape->points;
                }
                ask(its_points, 0xc);
                ask(its_indices, 0xc);
                ask(device, 0x44, mesh);
                tell(0xcd63a0, &at(LISTED), mesh, 1u);
                if (!--in<int16_t>(mesh, 4)) ask(mesh, 4);
            }
            k = alike.next;
        }
    }
    in(self, PIECES_MANY) = 0;
    in(self, ALIKE_MANY) = 0;
    in(self, LOOKS_MANY) = 0;
}

// ---- 0x6fc5d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall style_menu_hears(uint8_t *self, uint32_t, uint32_t from) {   // a size, or a style by its name
    g_repeats_zzzzo++;
    enum : uint32_t { SIZES = 0x164, STYLES = 0x168, SIZE = 0x16c, SHOWS = 0xf8, HOW_LARGE = 0x114, STYLE = 0x11c, CHOSEN = 0x104 };
    if (from == in(self, SIZES)) {
        tell(0x6f5f30, in<uint8_t *>(self, SHOWS) + HOW_LARGE, in(self, SIZE));
        return false;
    }
    if (from != in(self, STYLES)) return false;
    struct Row { uint32_t unknown0; const char *file; const uint16_t *name; };
    struct { uint32_t unknown0; Row **rows; int32_t many; } all;
    of(0x6c3be0, &all);
    for (int32_t i = 0; i < all.many; i++) {
        bool is_it;
        {
            Text chosen;
            void *const its = tell<void *>(0x53b850, in<uint8_t *>(self, STYLES) + CHOSEN, &chosen);
            const Text name(wide_or_none(all.rows[i]->name));
            is_it = tell(0xbce970, its, &name) == 0;
        }
        if (!is_it) continue;
        void *const shows = in<void *>(self, SHOWS);
        const char *const file = all.rows[i]->file;
        let_go(in<Block>(shows, STYLE));
        in<Block>(shows, STYLE) = words_from(file);
        break;
    }
    if (all.rows) freed(all.rows);
    return false;
}

// ---- 0xb47040 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall next_step(uint8_t *self, uint32_t, uint8_t is_kept) {   // of a queue of jobs: the one asked for, or whatever comes by itself
    g_repeats_zzzzo++;
    enum : uint32_t { JOBS = 0x7c, LAST = 0x78, ASKED = 0x84, JOB = 0x13d0058, WALKS = 0x13d0084, IS_WALK = 0x13d0138, ITS_TABLE = 0xf992ec };
    const auto job = [self](int32_t i) { return in<Reference *>(self, JOBS) + i; };
    const auto added_last = [&](uint32_t *reference) {
        const int32_t place = ++in<int32_t>(self, LAST);
        tell(0xb37d60, job(place), reference);
        of(0x40f730, reference);
    };
    const auto put = [&](void *it) {
        struct { uint32_t words[5]; void *object; uint8_t is_known; } reference;
        in_place::reference_to(reference.words, it);
        reference.words[0] = ITS_TABLE;
        reference.object = it;
        reference.is_known = 1;
        added_last(reference.words);
    };
    const auto put_as_made = [&](void *it) {
        uint32_t reference[7];
        tell(0xb3a6d0, reference, it);
        added_last(reference);
    };
    uint8_t *const asked = other<JOB>(self, ASKED);
    if (!asked) {
        if (in<int32_t>(self, LAST) >= 0) of(0xb46530, self);
        else put_as_made(ask<void *>(self, 0x34));
        return;
    }
    uint8_t *const first = job(0)->its<JOB>();
    if (first && part_in(first, WALKS)) {
        in(self, LAST)--;
        if (!part_in(asked, IS_WALK)) {
            void *const walk = made_in(0xd8, 0xb7cd30, 0u, 0u, 0u);
            put_as_made(walk);
            tell(0xb7aa10, walk, ask(self, 0x28));
            of(0xb7bc40, walk);
            of(0xb7a480, walk);
        }
    } else if (!is_kept) {
        in(self, LAST)--;
    }
    put(asked);
    tell(0xb7aa10, asked, ask(self, 0x28));
    refers_to_none(self, ASKED);
}

// ---- 0xa33350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall section_set(uint8_t *self, void *thing, uint8_t *of_what, uint32_t which) {   // as a tutorial's step is about it
    g_repeats_zzzzo++;
    enum : uint32_t { ABOUT = 0x44, THING = 0x80, WHICH = 0x58, NAME = 0x64, HOW = 0x68, MODEL = 0x9c, TURNS = 0xa0, OF_WHAT = 0x6c, MANY = 0x80 };
    refers_now(self, ABOUT, in<void *>(of_what, OF_WHAT));
    made_known(self);
    kept_anew(self + THING, 0xf893b4, thing, 0xa30900);
    in(self, WHICH) = which;
    let_go(in<Block>(self, NAME));
    in<Block>(self, NAME) = wide_text("%ME%");
    for (uint32_t i = 0; i < 4; i++) self[HOW + i] = in<const uint8_t *>(self, MODEL)[0x58 + i];
    if (in<int32_t>(of_what, MANY) <= 0) return;
    struct Turn { uint32_t is_last; struct { uint8_t *is_on; int32_t many; } does; };
    static_assert(sizeof(Turn) == 0xc);
    const auto turns = [self] { return in<Turn *>(self, TURNS); };
    tell(0xa32c00, self + TURNS, 2u);
    turns()[0].is_last = 0;
    tell(0x671ab0, &turns()[0].does, in(of_what, MANY));
    turns()[1].is_last = 1;
    tell(0x671ab0, &turns()[1].does, in(of_what, MANY));
    for (int32_t i = 0; i < turns()[0].does.many; i++) {
        const uint8_t is_first = i == 0;
        turns()[0].does.is_on[i] = is_first;
        turns()[1].does.is_on[i] = is_first;
    }
}

// ---- 0x490880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall way_point_added(uint8_t *self) {   // the next of a camera's way, named by its number
    g_repeats_zzzzo++;
    enum : uint32_t { POINTS = 0x40, MANY = 0x44, NAME = 0x74 };
    uint8_t *const made = (uint8_t *)made_in(0x80, 0x48e800, 0u, 0u, 0u);
    static const uint8_t NOTHING[] = {0x40, 0x44, 0x48, 0x54, 0x58, 0x60, 0x64};
    for (const uint32_t offset : NOTHING) in(made, offset) = 0;
    in<float>(made, 0x50) = 10;
    in<float>(made, 0x68) = 10;
    in<float>(made, 0x70) = 3.5f;
    {
        Text number, name;
        joined("Way Point ", &name.block, *numbered(&number.block, in(self, MANY)));
        text_shared(in<Block>(made, NAME), name.block);
        let_go(name.handed_over());
        let_go(number.handed_over());
    }
    tell(0x490420, self + POINTS, in(self, MANY) + 1);
    kept_anew(in<uint8_t *>(self, POINTS) + (in<int32_t>(self, MANY) - 1) * sizeof(Reference), 0xf2e7a8, made, 0x48f5c0);
    return made;
}

// ---- 0x72d2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Link { Link *next, *prev; uint8_t *value; };
void __fastcall wall_parted(uint8_t *self) {   // from the others on its edge: those after it stand on one of their own
    g_repeats_zzzzo++;
    enum : uint32_t { EDGE = 0xd4, HANDLE = 0xd8, IN_EDGE = 0xe8, OBJECT = 0xc, EDGE_PART = 0x1306424, IS_ROUND = 0x40, WALLS = 0x130625c, X = 0x88, Z = 0x89, UNUSED = 0x10ef72c };
    if (!in(in<void *>(self, HANDLE), OBJECT)) return;
    const uint32_t x = self[X], z = self[Z];
    if (!at(WALLS)) {
        at<void *>(WALLS) = made_in(0xd0, 0x7232c0, 0u, 0u, 0u);
        made_known(at<void *>(WALLS));
    }
    tell(0x71bfe0, at<void *>(WALLS), x, z);
    Link *const link = (Link *)(self + IN_EDGE);
    bool has_before = false;
    Link *after = nullptr;
    if (link->prev && link->next && link->next->prev == link && link->prev->next == link) {
        has_before = link->prev->prev != nullptr;
        after = link->next->next ? link->next : nullptr;
    }
    const auto edge_of = [](uint8_t *wall) { return part_of(wall + HANDLE, EDGE_PART); };
    uint8_t *const edge = edge_of(self);
    const bool is_round = edge[IS_ROUND] != 0;
    tell(0x7366d0, edge, link);
    refers_to_none(self, EDGE);
    if (after && (is_round || has_before)) {
        uint8_t *const made = (uint8_t *)made_in(0x88, 0x7372c0, 0u, 0u, 0u);
        made_known(made);
        while (after) {
            uint8_t *const wall = after->value;
            after = after->next->next ? after->next : nullptr;
            tell(0x7366d0, edge_of(wall), wall + IN_EDGE);
            ask(made, 0x20, wall + IN_EDGE);
            refers_now(wall, EDGE, made);
        }
    }
    Link *const unused = at<Link *>(UNUSED);
    link->next = unused->next;
    unused->next->prev = link;
    link->prev = unused;
    unused->next = link;
}

// ---- 0x9c0e10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_opened(uint8_t *self, Block *path) {   // another, by its path (from the game's own folder when it is there)
    g_repeats_zzzzo++;
    enum : uint32_t { BOX = 4, LIST = 8, OTHER_LIST = 0xc, BONES = 0x2c, SHOWS = 0x30, REFERS = 0x4c, MODEL = 0x60, TREE = 0x64, CHOSEN = 0x68, IS_PLAIN = 0x6c, IN_WINDOW = 0xdc, PARTS = 0xcc };
    const auto cleared = [self](uint32_t offset) { of(0x6b0990, in<void *>(self, offset)); };
    const auto model = [self] { return in<uint8_t *>(self, MODEL); };
    const auto tree = [self] { return in<uint8_t *>(self, TREE); };
    cleared(LIST);
    cleared(OTHER_LIST);
    tell(0x9bb8e0, in<void *>(in<void *>(self, BOX), 0x154), 0u);
    tell(0x9bb9f0, in<void *>(in<void *>(self, BOX), 0x154), 0u);
    cleared(BOX);
    uint8_t *const window = self - IN_WINDOW;
    of(0x9bce00, window);
    if (uint8_t *const old = tree()) {
        of(0x9bfc80, old);
        destroyed(old);
    }
    deleted(model());
    const char *const letters = letters_of(*path);
    const char *const folder = called<const char *>(0xc03a80);
    const auto small = [](char letter) { return ((uint32_t(__cdecl *)(int32_t))0xdde005)(letter); };
    const auto is_slash = [](char letter) { return letter == '\\' || letter == '/'; };
    uint32_t same = 0;
    while (folder[same] && (small(letters[same]) == small(folder[same]) || (is_slash(letters[same]) && is_slash(folder[same])))) same++;
    {
        const Text name(words_from(letters + (folder[same] ? 0 : same)));
        in<void *>(self, MODEL) = tell<void *>(0x9c5d50, called<void *>(0x9c5560), &name);
    }
    refers_now(self, REFERS, model());
    void *const parts = in<void *>(model(), PARTS);
    tell(0x9c6b40, parts, 0u);
    in(self, CHOSEN) = 0;
    void *made = memory(0x54);
    if (made) made = tell<void *>(0x9be5e0, made, in(self, BONES), 0u);
    in<void *>(self, TREE) = made;
    tell(0x9be910, made, 0u);
    tell(0x9c08b0, tree(), parts, in(self, BONES));
    tell(0x9c7a10, parts, 1u);
    if (self[IS_PLAIN]) {
        tell(0x9d4e40, model(), 1u);
        tell(0x9d4e50, model(), 0u, 0u);
    } else {
        tell(0x9af1b0, in<void *>(self, SHOWS), model());
        of(0x9ac930, in<void *>(self, SHOWS));
    }
    enum : uint32_t { SHOWN_TREE = 0x144, TREE_LIST = 0xe0, SHOWN_MODEL = 0x13c, FROM = 0x120, TO = 0x124, FIRST = 0xc4, SECOND = 0xc8 };
    uint8_t *const before = in<uint8_t *>(window, SHOWN_TREE), *const now = tree();
    if (before) tell(0x9bcf80, before, 0u);
    in<uint8_t *>(window, SHOWN_TREE) = now;
    if (now) {
        tell(0x9bcf80, now, 1u);
        tell(0x9bd0a0, in<void *>(window, SHOWN_TREE), in(window, TREE_LIST));
    } else {
        of(0x6b0990, in<void *>(window, TREE_LIST));
    }
    uint8_t *const shown = in<uint8_t *>(window, SHOWN_MODEL);
    uint8_t *const its = shown ? in<uint8_t *>(shown, PARTS) : nullptr;
    tell(0x6a8380, in<void *>(window, TO), its ? its + FIRST : nullptr);
    in<void *>(in<void *>(window, FROM), 0x124) = its ? its + SECOND : nullptr;
    of(0x9be500, window);
}

// ---- 0x550470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall steam_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // the smoke of a train: many puffs, none yet
    g_repeats_zzzzo++;
    enum : uint32_t { MAKER = 0x12f52cc, KIND = 0x12f5258, MANY = 0x10ee888, FLAGS = 0x40, RIDE_KEPT = 0x44, PUFFS = 0x58, TIMES = 0x60, WHICH = 0x68, DUST = 0x70, BURNS = 0x84, REFERENCE_SIZE = 0x14 };
    const auto its_maker = [maker] { return maker ? maker : at<uint8_t *>(MAKER); };
    tell(0x800a80, self, its_maker(), a, b);
    in(self, FLAGS) = 0;
    in(self, 0) = 0xf39894;
    in(self, 4) = 0xf39890;
    in_place::reference_null(&in(self, RIDE_KEPT));
    for (uint32_t offset = PUFFS; offset < DUST; offset += 4) in(self, offset) = 0;
    in_place::reference_null(&in(self, DUST));
    in_place::reference_null(&in(self, BURNS));
    tell(0x5501e0, self + PUFFS, at(MANY));
    tell(0x423de0, self + TIMES, at(MANY));
    tell(0x417c20, self + WHICH, at(MANY));
    for (int32_t i = 0; i < in<int32_t>(self, PUFFS + 4); i++) {
        refers_to_none(in<uint8_t *>(self, PUFFS), i * REFERENCE_SIZE);
        in<float *>(self, TIMES)[i] = -1;
        in<uint32_t *>(self, WHICH)[i] = 0;
    }
    uint8_t *const known = its_maker();
    const bool was_known = known[4] != 0;
    ::made_known(maker, MAKER, KIND, 0);
    uint8_t *const told = was_known ? nullptr : part_in(known, TOLD);
    if (!told) return self;
    enum : uint32_t { OF_NUMBER = 0xf28d2c, OF_REFERENCE = 0xf31ea0, OF_FLOAT = 0xf27b04, INSIDE = 4 };
    static const struct Field { const char *name, *kind; uint32_t size, offset, table; const char *each, *each_kind; uint32_t each_size, each_table; } FIELDS[] = {
        {"Flags", "int32", 4, FLAGS, OF_NUMBER},
        {"Ride", "reference", 8, RIDE_KEPT, OF_REFERENCE},
        {"SteamParticles", "array", 0, PUFFS, 0xf39514, "SteamParticlesElement", "reference", 8, OF_REFERENCE},
        {"SteamPosTime", "array", 0, TIMES, 0xf30a54, "SteamPosTimeElement", "float32", 4, OF_FLOAT},
        {"SteamIndex", "array", 0, WHICH, 0xf30a40, "SteamIndexElement", "int32", 4, OF_NUMBER},
        {"DustParticles", "reference", 8, DUST, OF_REFERENCE},
        {"BurnParticles", "reference", 8, BURNS, OF_REFERENCE},
    };
    const auto field = [](const char *name, const char *kind, uint32_t size, uint32_t offset, uint32_t table) {
        void *const made = memory(0x2c);
        if (made) {
            tell(0x8088c0, made, name, kind, size, offset);
            in(made, 0) = table;
        }
        return (uint8_t *)made;
    };
    for (const Field &its : FIELDS) {
        uint8_t *const made = field(its.name, its.kind, its.size, its.offset, its.table);
        tell(0x8087e0, told + 0x1c, made);
        if (!its.each) continue;
        uint8_t *const each = field(its.each, its.each_kind, its.each_size, 0, its.each_table);
        tell(0x8087e0, made ? made + INSIDE : told + 0x1c, each);
        ask(made, 0);
    }
    return self;
}

// ---- 0x71ec30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __stdcall piece_of_set(uint8_t *wall, uint8_t *turned) {   // the piece of a set that a wall is, and how it is turned
    g_repeats_zzzzo++;
    enum : uint32_t { DESIGN = 0x78, SET = 0x130646c, HAS_SET = 0x130647c, FACES = 0x8d, FROM = 0xd0, TO = 0xd1, CORNERS = 0xf6a3e8, NONE = 4 };
    uint8_t *set = part_of(wall + DESIGN, SET);
    if (!set) {
        uint8_t *const has = part_of(wall + DESIGN, HAS_SET);
        if (!has || !(set = of<uint8_t *>(0x71df50, has))) return 0;
    }
    const auto piece = [set](uint32_t which) { return tell(0x738270, set, which); };
    const uint32_t shape = ask(wall, 0x30);
    if (shape > 5) return 0;
    if (shape == 0 || shape == 3) {   // (by the two edges that it joins; where there is only one, straight on)
        uint32_t from = wall[FROM], to = wall[TO];
        if (from >= NONE) from = (to < NONE ? to : wall[FACES]) ^ 1;
        if (to >= NONE) to = (uint8_t)from ^ 1;
        const uint8_t its = at<uint8_t[]>(CORNERS)[from << 2 | to];
        *turned = its >> 6;
        return piece(its & 0x3f);
    }
    struct Ends { uint8_t which, turned[4]; };
    static const Ends ENDS[] = {{}, {3, {2, 0, 1, 3}}, {4, {0, 2, 3, 1}}, {}, {5, {2, 0, 1, 3}}, {6, {0, 2, 3, 1}}};
    const uint8_t faces = wall[FACES];
    if (faces <= 3) *turned = ENDS[shape].turned[faces];
    return piece(ENDS[shape].which);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x473f30[] = {0x6a, 0xff, 0x68, 0x54, 0xd2, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::PicturesTaken", 0x473f30, first_0x473f30, (&pictures_taken), &g_repeats_zzzzo);
static const uint8_t first_0x66b360[] = {0x6a, 0xff, 0x68, 0x5b, 0x76, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::TracksNamed", 0x66b360, first_0x66b360, (&tracks_named), &g_repeats_zzzzo);
static const uint8_t first_0x618c70[] = {0x6a, 0xff, 0x68, 0x33, 0xb5, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::MarksMade", 0x618c70, first_0x618c70, (&marks_made), &g_repeats_zzzzo);
static const uint8_t first_0xab45d0[] = {0x6a, 0xff, 0x68, 0xf4, 0x7f, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::TunnelShown", 0xab45d0, first_0xab45d0, (&tunnel_shown), &g_repeats_zzzzo);
static const uint8_t first_0xc6c590[] = {0x6a, 0xff, 0x68, 0xff, 0x33, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::ListWindowMade", 0xc6c590, first_0xc6c590, (&list_window_made), &g_repeats_zzzzo);
static const uint8_t first_0xa0f190[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZO::PiecesDrawn", 0xa0f190, first_0xa0f190, (&pieces_drawn), &g_repeats_zzzzo);
static const uint8_t first_0x6fc5d0[] = {0x6a, 0xff, 0x68, 0x6e, 0x88, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::StyleMenuHears", 0x6fc5d0, first_0x6fc5d0, (&style_menu_hears), &g_repeats_zzzzo);
static const uint8_t first_0xb47040[] = {0x6a, 0xff, 0x68, 0xf3, 0x4a, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::NextStep", 0xb47040, first_0xb47040, (&next_step), &g_repeats_zzzzo);
static const uint8_t first_0xa33350[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc3, 0xd1, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZO::SectionSet", 0xa33350, first_0xa33350, (&section_set), &g_repeats_zzzzo);
static const uint8_t first_0x490880[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x43, 0xee, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZO::WayPointAdded", 0x490880, first_0x490880, (&way_point_added), &g_repeats_zzzzo);
static const uint8_t first_0x72d2d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd6, 0xc5, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZO::WallParted", 0x72d2d0, first_0x72d2d0, (&wall_parted), &g_repeats_zzzzo);
static const uint8_t first_0x9c0e10[] = {0x6a, 0xff, 0x68, 0xde, 0x37, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::ModelOpened", 0x9c0e10, first_0x9c0e10, (&model_opened), &g_repeats_zzzzo);
static const uint8_t first_0x550470[] = {0x6a, 0xff, 0x68, 0xa3, 0xd9, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZO::SteamMade", 0x550470, first_0x550470, (&steam_made), &g_repeats_zzzzo);
static const uint8_t first_0x71ec30[] = {0x53, 0x56, 0x8b, 0x74, 0x24, 0x0c, 0x8b, 0x46, 0x78, 0x57, 0x8b, 0x78, 0x0c, 0x85};
REWRITE("RepeatsZZZZO::PieceOfSet", 0x71ec30, first_0x71ec30, (&piece_of_set), &g_repeats_zzzzo);
