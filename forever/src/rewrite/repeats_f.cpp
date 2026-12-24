// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a vertex holds written as
// a shader's source, a golfer's stroke found, a tutorial's texts, what a piece of track looks like, an object copied, the drawing of two
// kinds of thing in their layers, and the words of an effect's source told apart.
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_f;
using Block = TextBlock *;
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
Block narrowed(const Block &from) {   // in bytes
    Block made;
    tell(0xbd01c0, &made, (const void *)&from);
    return made;
}
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }

// ---- a vertex as a shader's source has it --------------------------------------------------------------------------------------
struct Part { uint8_t type, use, which, unused; };   // of a vertex: how it is kept, what it is, and which of those
struct VertexParts {
    const Part *parts;
    const Block *names;   // (the caller's own, or none)
    uint32_t count;
};
const char *const *const HELD_AS = (const char *const *)0x10f3160, *const *const KEPT_AS = (const char *const *)0x10f3198, *const *const USE = (const char *const *)0x10f30a8,
                  *const *const MEANS = (const char *const *)0x10f30e0, *const *const KIND = (const char *const *)0x10f3118;
void __thiscall vertex_source(const VertexParts *vertex, void *device, GrowingBytes *source, const char *name, bool as_input) {
    g_repeats_f++;
    const auto number = [](GrowingBytes &to, uint32_t n) {
        char digits[40];
        add_c_text(to, ((const char *(__cdecl *)(uint32_t, char *, int))0xde07de)(n, digits, 10));
    };
    const auto called = [&](GrowingBytes &to, uint32_t i) {
        if (vertex->names) return to.add(vertex->names[i]->bytes, vertex->names[i]->length);
        add_c_text(to, USE[vertex->parts[i].use]);
        number(to, vertex->parts[i].which);
    };
    const auto say = [source](const char *words) { add_c_text(*source, words); };
    say("struct "), say(name), say("\n{\n");
    for (uint32_t i = 0; i < vertex->count; i++) {
        const Part &part = vertex->parts[i];
        say("\t"), say(as_input ? HELD_AS[part.use] : KEPT_AS[part.type]), say(" ");
        called(*source, i);
        if (part.use < 14) {   // (what it is, in the words of the language; or the register it comes in)
            if (as_input && ask<uint8_t>(device, 0x10)) say(" : register(v"), number(*source, i), say(")");
            else say(" : "), say(MEANS[part.use]), number(*source, part.which);
        }
        say(";\n");
    }
    say("};\n\n");
    for (uint32_t i = 0; i < vertex->count; i++) {   // "NAME_PART" there at all, and of what kind
        GrowingBytes both(((Block(__fastcall *)(uint8_t))0xbd0520)(1));
        add_c_text(both, name), add_c_text(both, "_");
        called(both, i);
        for (uint32_t k = 0; k < both.length(); k++) both.block->bytes[k] = (char)((int(__cdecl *)(int))0xdded5c)(both.block->bytes[k]);
        say("#define "), source->add(both), say("\n"), say("#define "), source->add(both), say("_"), say(KIND[vertex->parts[i].type]), say("\n");
    }
    say("\n");
}

// ---- what a golfer does --------------------------------------------------------------------------------------------------------
struct Animation {   // one of a file's, by name
    uint32_t reference[2], found, rest[4];
    Animation(const Block &name, const uint32_t *file) {
        Text whole(narrowed(name));
        tell(0x4e6490, (void *)this, &whole.block, file, 1u);
    }
    Animation(const Animation &) = delete;
    ~Animation() { tell(0xbd1880, (void *)this); }
    bool there() const { return tell<uint8_t>(0xbd1420, (void *)this, 0u); }
};
struct File {
    uint32_t room[14];
    explicit File(const Block &path) {
        Text where(narrowed(path));
        tell(0x496610, singleton(0x496040), (uint32_t *)room, &where.block);
    }
    ~File() { tell(0xbd99e0, (uint32_t *)room); }
};
// how the golfer goes onto the hole or off it again, or, once playing, walks up to the ball for this stroke and what the ball does
void __fastcall stroke_found(uint8_t *self) {
    g_repeats_f++;
    const auto golfer = [self] { return ask<void *>(self, 0x68); };
    const auto hole = [self] { return kept_part<0x12f5608>(self + 0x104); };
    if (!golfer() || !hole()) return;
    Text path;
    ask(golfer(), 0x40, &path.block);
    const File file(path.block);
    Text name;
    tell(0x4e63e0, hole(), &name.block);
    const int32_t end = tell<int32_t>(0xbcef20, &name.block, (uint32_t)':', -1);
    if (end != -1) {
        Text start;
        text_shared(name.block, *tell<Block *>(0xbd0810, &name.block, &start.block, 0u, end));
    }
    const auto found = [&](const char *what) {
        Text whole;
        return Animation(*joined(name.block, &whole.block, what), file.room);
    };
    const Animation on(found("WalkOn")), off(found("WalkOff"));
    if (!on.there() || !off.there() || !on.found || !off.found) return;
    const int32_t stroke = field<int32_t>(self, 0x11c);
    uint32_t &chosen = field(self, 0x128);
    const bool other_side = self[0x124];
    if (stroke <= 0) {
        chosen = (stroke == 0) != other_side ? on.found : off.found;
        return;
    }
    char which[40];
    print(which, "%02dStroke%02d", stroke, field(self, 0x120));
    const auto found_for_it = [&](const char *what) {
        Text start, whole;
        return Animation(*joined(*joined(name.block, &start.block, what), &whole.block, which), file.room);
    };
    const Animation walk(found_for_it("Walk")), ball(found_for_it("Ball"));
    if (!walk.there() || !ball.there()) return;
    chosen = walk.found, field(self, 0x134) = ball.found;
}

// ---- a tutorial's texts --------------------------------------------------------------------------------------------------------
struct Said {   // one of the game's texts, by name
    Text whole;
    uint32_t reference[2];
    const uint16_t *words;
    uint32_t rest[13];
    explicit Said(const Block &name) : whole(narrowed(name)) {
        tell(0x410c90, (uint32_t *)reference, &whole.block, singleton<uint32_t>(0x454800), 1u);
    }
    Said(const Said &) = delete;
    ~Said() { tell(0xbd1880, (uint32_t *)reference); }
    bool there() const { return tell<uint8_t>(0xbd1420, (void *)reference, 0u); }
};
void said_so(Block &text, const Said &said) {   // (what it said is let go first)
    const uint16_t *const words = said.words;
    let_go(text);
    text = wide_or_none(words);
}
void __fastcall tutorial_texts(uint8_t *self) {
    g_repeats_f++;
    const Block &called = field<Block>(self, 0x78);
    const auto start_of = [&called](Text &start, Block *to) { return start.block = wide_text("TutorialText_"), joined(start.block, to, called); };
    const auto with_title = [&](auto then) {
        Text start, named, whole;
        then(*joined(*start_of(start, &named.block), &whole.block, "_Title"));
    };
    bool known;
    with_title([&](const Block &title) { known = Said(title).there(); });
    if (!known) tell(0xa1f8d0, at<void *>(0x1342708));
    with_title([&](const Block &title) { said_so(field<Block>(self, 0x7c), Said(title)); });
    uint32_t number = 1;
    each_value(field<Node *>(self, 0x60), [&](uint8_t *step) {
        char which[32];
        print(which, "_Step%d_", number++);
        Text its_start;
        {
            Text start, named;
            joined(*start_of(start, &named.block), &its_start.block, which);
        }
        const auto say = [&](uint32_t which_text, const char *what) {
            Text whole;
            said_so(field<Block>(step, which_text), Said(*joined(its_start.block, &whole.block, what)));
        };
        say(0, "StepTitle"), say(4, "Text");
    });
}

// ---- how a piece of track looks ------------------------------------------------------------------------------------------------
struct Shape { uint8_t *of; const uint8_t *traits() const { return ask<const uint8_t *>(of + 0x40, 0x94); } };
// the piece's look made again when what it depends on is no longer as it was made for: what kinds of piece are next to it, whether
// there are any (the end a new piece is about to go on is as if there was), and what is asked for
void __thiscall piece_looks(uint8_t *self, uint8_t at_start, uint8_t at_end, uint8_t anew) {
    g_repeats_f++;
    uint8_t *const look = self + 0x19c;
    const auto own = [self] { return Shape{self}.traits(); };
    const auto is_plain = [](uint8_t *piece) {   // (a kind that has ends of its own)
        const uint8_t *const traits = Shape{piece}.traits();
        return field((void *)traits, 0x10) == 3 || traits[0x18] & 0x40;
    };
    if (!is_plain(self)) {
        tell(0x5c2590, look);
        return;
    }
    if (self[0x190]) {   // the other way round
        const uint8_t kept = at_start;
        at_start = at_end, at_end = kept;
    }
    const auto next = [self] { return kept_part<0x12f5608>(self + 0x178); };
    const auto before = [self] { return kept_part<0x12f5608>(self + 0x15c); };
    const auto open = [&](auto neighbour) -> uint8_t { return !(neighbour() && is_plain(neighbour()) && !(own()[0x18] & 0x80)); };
    const uint8_t open_after = open(next), open_before = open(before);
    uint8_t last = !next(), first = !before();
    if (void *const tool = singleton(0x4edc10)) {
        const uint32_t track = field(tool, 0x5d4), doing = field(tool, 0x144);
        if (track == tell(0x5bffe0, self) && (doing == 3 || doing == 5 || doing == 6)) (field<uint8_t>(tool, 0x668) ? first : last) = 0;
    }
    const auto now = [self] { return kept_part<0x12f561c>(self + 0x1a0); };
    const auto as_it_was = [&] {
        if (!now()) return false;
        const uint8_t wanted[] = {open_after, open_before, at_start, at_end, last, first};
        for (uint32_t i = 0; i < 6; i++)
            if ((field(now(), 0x150) >> i & 1) != wanted[i]) return false;
        return true;
    };
    if (!anew && as_it_was()) return;
    tell(0x5c2590, look);
    void *const made = ((void *(__fastcall *)(void *, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x5cf730)(self, open_after, open_before, at_start, at_end, last, first, 1);
    kept_anew(look, 0xf3f0dc, made, 0x5bff60);
    if (now()) {
        uint8_t *const part = now() + 0x40;
        const uint32_t place = tell(0x846a90, self + 0x40, 0u);
        ask(part, 0x10, 0u, place);
    }
}

// ---- an object copied ----------------------------------------------------------------------------------------------------------
void refers_from_now(uint8_t *reference, uint32_t table, void *object) {   // (a reference where there was nothing yet)
    field(reference, 0) = 0xf26ae0, field<void *>(reference, 0x10) = reference;
    uint8_t *const handle = field<uint8_t *>(reference, 4) = tell<uint8_t *>(0x805700, object);
    Node *const link = (Node *)(reference + 8), *const head = field<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    field(reference, 0) = table, field<void *>(reference, 0x14) = object, reference[0x18] = 1;
}
void *__thiscall copied(uint8_t *self, uint8_t *other) {
    g_repeats_f++;
    tell(0x800a80, self, at(0x13ce51c), 0u, 0u);
    field(self, 0) = 0xf95334, field(self, 4) = 0xf95330;
    for (uint32_t i = 0x40; i <= 0x54; i += 4) field(self, i) = field(other, i);
    ++*field<int32_t *>(self, 0x54);   // (shared)
    field(self, 0x58) = field(other, 0x58);
    for (uint32_t i = 0x5c; i <= 0xb0; i += 0x1c) {
        void *const room = memory(0x58);
        refers_from_now(self + i, 0xf7ff1c, room ? tell<void *>(0x9d8210, room, kept_part<0x13ce450>(other + i + 4)) : nullptr);
    }
    field(self, 0xcc) = field(other, 0xcc);
    void *const room = memory(0x68);
    refers_from_now(self + 0xd0, 0xf95388, room ? tell<void *>(0xae6130, room, kept_part<0x13ce55c>(other + 0xd4)) : nullptr);
    return self;
}

// ---- things drawn in layers ----------------------------------------------------------------------------------------------------
// Each layer has its shader told what it is to draw with: a list of things by their addresses, and the rest of the shader's settings
// as they are (each there by its type only).
struct AsItIs {};
void *device() { return at<void *>(0x13d0db8); }
uint32_t texture(void *of, uint32_t which) { return *tell<uint32_t **>(0x4258f0, field<void *>(of, which), 0u)[0]; }
uint32_t first_texture(void *of, uint32_t which) {
    uint8_t *const set = field<uint8_t *>(of, which);
    return ***(field<uint16_t>(set, 0x30) ? field<uint32_t ***>(set, 0x34) : nullptr);
}
template <int REST, class... A> void draws_with(uint32_t shader, uint32_t maker, const A *...with) {
    uint32_t settings[0x40];
    static const AsItIs same;
    const void *const rest = &same;
    void *made;
    if constexpr (REST == 10) made = tell<void *>(maker, (void *)settings, with..., rest, rest, rest, rest, rest, rest, rest, rest, rest, rest);
    else if constexpr (REST == 11) made = tell<void *>(maker, (void *)settings, with..., rest, rest, rest, rest, rest, rest, rest, rest, rest, rest, rest);
    else made = tell<void *>(maker, (void *)settings, with..., rest, rest, rest, rest, rest, rest, rest, rest, rest, rest, rest, rest);
    ask(device(), 0xb0, shader, made);
}
void __thiscall layer_set_up(uint8_t *self, uint8_t *thing, uint32_t layer) {
    g_repeats_f++;
    uint8_t *ride;
    {
        uint32_t reference[7];
        ride = part_of(tell<uint32_t *>(0x92ecd0, thing, (uint32_t *)reference) + 1, 0x12f54e0);
        tell(0x40f730, (uint32_t *)reference);
    }
    if (!ride) return;
    const bool lit = thing[0] & 1;
    const uint32_t shadows = at(0x10edb50) != 0;
    const int32_t detail = field<int32_t>(self, 0x1a8);
    if (detail == 2) {
        ask(device(), 0xb0, field(self, 0x1ac), at(0x13d0e34));
        ask(device(), 0xa4, 5u, 2u);
        return;
    }
    if (detail < 0 || detail > 2 || layer > 6) return;
    const auto place = [thing](uint32_t which) { return (const uint32_t *)(thing + which); };
    const auto shader = [self](uint32_t which) { return field(self, which); };
    const auto plain = [&](uint32_t to_view, uint32_t to_world, uint32_t second, uint32_t first, uint32_t which, uint32_t shadowed) {
        const uint32_t b = texture(self, second), a = texture(self, first);
        draws_with<11>(shader(which), 0x930c20, &a, &b, place(to_world), place(to_view), &shadowed);
    };
    if (layer == 0) {
        float fade;
        {
            uint32_t reference[7];
            tell(0x40f6e0, (uint32_t *)reference, ride);
            fade = tell<float>(0x92e510, self, (uint32_t *)reference);
            tell(0x40f730, (uint32_t *)reference);
        }
        uint32_t colour;
        tell(0x402c40, &colour, at(0x10f0c2c), at(0x10f0c30), at(0x10f0c34), at<float>(0x10f0c38) * fade);
        const uint32_t b = texture(self, lit ? 0xd0 : 0x108), a = texture(self, lit ? 0xb4 : 0xec);
        if (lit) draws_with<10>(shader(0x18c), 0x930ac0, &a, &b, &colour, place(0x70), place(0xb0), &shadows);
        else draws_with<11>(shader(0x194), 0x92bfd0, &a, &b, &colour, place(0x70), place(0xb0));
    } else if (layer == 1 && !lit) {
        const uint32_t b = texture(self, 0x108), a = texture(self, 0xec);
        draws_with<12>(shader(0x198), 0x92c130, &a, &b, place(0x70), place(0xb0));
    } else if (layer == 1 || layer == 6) {
        if (lit) plain(0xb0, 0x70, 0xd0, 0xb4, 0x190, shadows);
        else plain(0xb0, 0x70, 0x108, 0xec, 0x198, 0);
    } else {
        const bool higher = layer >= 4, other = layer & 1;
        plain(higher ? 0x1b0 : 0x130, higher ? 0x170 : 0xf0, other ? 0x178 : 0x140, other ? 0x15c : 0x124, 0x190, shadows);
    }
}
void __fastcall all_layers_drawn(uint8_t *self) {
    g_repeats_f++;
    void *const screen = device();
    static const uint32_t A_LITTLE_ASIDE[16] = {0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0x3a83126f, 0, 0x3a83126f, 0x3f800000};   // (by .001)
    ask(screen, 0xb8, 0u, (const uint32_t *)A_LITTLE_ASIDE);
    const auto simple = [self] { return field(self, 0x310) == 1; };
    const auto unshaded = [screen] {
        tell(0x4823c0, singleton(0x481560));
        ask(screen, 0xa4, 5u, 2u);
    };
    const auto place = [self](uint32_t which) { return (const uint32_t *)(self + which); };
    const auto each = [self](auto f) {
        each_value(field<Node *>(self, 0x6c), [&f](uint8_t *one) { f([one] { return kept_part<0x133a158>(one + 4); }); });
    };
    const auto near_layer = [&](uint32_t first, uint32_t second, uint32_t to_world, uint32_t to_view) {
        if (simple()) return unshaded();
        const uint32_t a = first_texture(self, first), b = first_texture(self, second), white = ~0u;
        draws_with<11>(field(self, 0x19c), 0x92bfd0, &a, &b, &white, place(to_world), place(to_view));
    };
    const auto far_layer = [&](uint32_t first, uint32_t second, uint32_t to_view, uint32_t shader) {
        if (simple()) return unshaded();
        const uint32_t a = first_texture(self, first), b = first_texture(self, second);
        draws_with<12>(field(self, shader), 0x92c130, &a, &b, place(0x240), place(to_view));
    };
    const auto seen_from = [](float nearest) {   // the camera's own way of seeing made again
        at<uint16_t>(0x1400304) |= 1;
        at<float>(0x14002fc) = nearest;
        tell(0xcd75c0, (void *)0x1400160);
        ask(device(), 0xb8, 2u, 0x1400240u);
    };
    near_layer(0xc4, 0xe0, 0x1b0, 0x1f0);
    each([self](auto part) {
        if (!part()) return;
        tell(0x919a50, part());
        if (self[0x315]) tell(0x919b10, part());
    });
    near_layer(0xfc, 0x118, 0x1b0, 0x1f0);
    each([](auto part) {
        if (part()) tell(0x919a80, part());
    });
    seen_from(at<float>(0x10f0c08) - 1.0f);
    far_layer(0x134, 0x150, 0x280, 0x1a0);
    each([](auto part) { tell(0x919ab0, part()); });
    far_layer(0x16c, 0x188, 0x2d0, 0x1a4);
    each([](auto part) { tell(0x919ae0, part()); });
    seen_from(0);
    if (simple()) ask(screen, 0xa4, 5u, 3u);
    tell(0x926780, self);
    tell(0x929700, self);
}

// ---- the words of an effect's source -------------------------------------------------------------------------------------------
// A scanner made by flex: a table-driven machine takes in letters as long as it can go on, goes back to the last place where a rule was
// met in full, and does what the rule says. Its tables are the game's own.
const int32_t NO_WAY_ON = 0x6ee, SHARED_WAYS = 0x5f8, NOWHERE = 0x5f7, A_ZERO = 0x3a;
int32_t table(uint32_t which, int32_t i) { return ((const int16_t *)(uintptr_t)which)[i]; }
int32_t first_way(int32_t state) { return table(0xfa81a8, state); }
int32_t after(int32_t state, uint8_t kind) {
    while (table(0xfaa810, first_way(state) + kind) != state) {
        state = table(0xfa8db0, state);   // (as another state does it)
        if (state >= SHARED_WAYS) kind = ((const uint8_t *)0xfa80b8)[kind * 4];
    }
    return table(0xfa99b8, first_way(state) + kind);
}
// the rules that are words of the language: from each of these rules on, tokens from this one on
struct Run { uint8_t rule; uint16_t token; };
const Run WORDS[] = {
    {0x01, 0x10f}, {0x02, 0x111}, {0x05, 0x119}, {0x06, 0x120}, {0x0a, 0x126}, {0x0b, 0x128}, {0x0c, 0x12a}, {0x0f, 0x125}, {0x10, 0x12f}, {0x11, 0x131}, {0x12, 0x136}, {0x13, 0x139}, {0x2b, 0x153}, {0x2e, 0x15a}, {0x30, 0x15e},
    {0x32, 0x164}, {0x34, 0x184}, {0x36, 0x157}, {0x38, 0x16d}, {0x39, 0x173}, {0x3a, 0x17c}, {0x42, 0x186}, {0x43, 0x189}, {0x4a, 0x191}, {0x51, 0x190}, {0x52, 0x198}, {0x55, 0x19c}, {0x56, 0x1a1}, {0x5a, 0x1b6}, {0x5b, 0x1be},
    {0x5d, 0x1c1}, {0x5e, 0x1c5}, {0x5f, 0x1ca}, {0x60, 0x1cc}, {0x62, 0x1cf}, {0x65, 0x1d6}, {0x6c, 0x1de}, {0x6d, 0x102}, {0x6e, 0x106}, {0x71, 0x114}, {0x76, 0x11d}, {0x78, 0x135}, {0x79, 0x156}, {0x7a, 0x174}, {0x82, 0x19d},
    {0x83, 0x1b5}, {0x84, 0x1c4}, {0x85, 0x132}, {0x87, 0x15c}, {0x89, 0x160}, {0x8d, 0x166}, {0x93, 0x1b7}, {0x95, 0x1c9}, {0x96, 0x1cb}, {0x97, 0x1d4}, {0x99, 0x12d}, {0x9b, 0x1c6}, {0x9d, 0x103}, {0xa0, 0x10c}, {0xa1, 0x11b},
    {0xa3, 0x11f}, {0xa4, 0x16e}, {0xa9, 0x19e}, {0xaa, 0x109}, {0xab, 0x134}, {0xac, 0x138}, {0xad, 0x1a0}, {0xae, 0x1d2}, {0xb0, 0x10a}, {0xb2, 0x10d}, {0xb4, 0x110}, {0xb5, 0x127}, {0xb6, 0x129}, {0xb7, 0x130}, {0xb8, 0x132},
    {0xb9, 0x137}, {0xba, 0x151}, {0xbc, 0x159}, {0xbd, 0x1b7}, {0xbe, 0x1b9}, {0xc3, 0x1c0}, {0xc4, 0x1ce}, {0xc5, 0x1dd}, {0xc6, 0x187}, {0xc8, 0x1c2}, {0xc9, 0x19b}, {0xca, 0x1a5}, {0xda, 0x1c3}, {0xdb, 0x1c8}, {0xdc, 0x11a},
    {0xdd, 0x16c}, {0xde, 0x19f},
};
enum : uint32_t {   // the rules past the words
    COMMENT_STARTS = 0xe0, COMMENT_ENDS = 0xe3, LINE_ENDS, NUMBER = 0xf1, NUMBER_IN_ANY_BASE, NUMBER_WITH_POINT, NAME, QUOTED, OTHER_LETTER, PUNCTUATION, PASSED_ON = 0x103, OUT_OF_LETTERS, AT_THE_END
};
[[noreturn]] void given_up(const char *why) {
    ((int(__cdecl *)(uint32_t, uint32_t, const char *))0xddd594)(0x10fe718, 0xfaf974, why);
    ((void(__cdecl *)(int))0xddf1f9)(2);
    __builtin_unreachable();
}
int __cdecl effect_word() {
    g_repeats_f++;
    struct Letters {   // what is read from
        uint32_t file;
        char *all, *from;
        uint32_t room, count, own[4], state;   // (new until its first letters are taken)
    };
    uint32_t &is_new = at(0x10f2f7c), &start = at(0x13e3300), &file = at(0x13e3304), &out = at(0x13e3308), &count = at(0x13e32e8), &length = at(0x13e32e0), &depth = at(0x13e330c), &value = at(0x13e32dc);
    Letters *&letters = at<Letters *>(0x13e32f8);
    char *&text = at<char *>(0x13e32e4), *&here = at<char *>(0x13e32fc), &held = at<char>(0x13d32c0);   // (the letter after the word, where a zero is meanwhile)
    int32_t *&top = at<int32_t *>(0x13e32d8), &rules = at<int32_t>(0x13e32d4);                        // the states gone through
    int32_t *const states = (int32_t *)0x13d32c8;
    const auto file_and_place = [&] { count = letters->count, text = letters->from, file = letters->file; };
    const auto started_with = [&](uint32_t condition) { ((void(__thiscall *)(uint32_t, uint32_t))0xc0ae30)(0, condition); };
    char *from = here;
    if (is_new) {
        is_new = 0;
        if (!start) start = 1;
        if (!file) file = 0x10fe6d8;
        if (!out) out = 0x10fe6f8;
        if (!letters) letters = ((Letters * (__fastcall *)(uint32_t, uint32_t))0xc0be40)(file, 0x4000);
        file_and_place();
        from = text, held = *from;
    }
    const auto back_to = [&](char *place) {   // gone on from the word's start to here once more
        here = place;
        return ((int32_t(__cdecl *)())0xc095a0)();
    };
    for (;; from = here) {
        *from = held;
        char *to = from;
        int32_t state = states[0] = start, *last = states + 1;
        bool goes_on = true;
        const auto next_word = [&] {   // what the scanner does with the next letters; the rule's number
            for (;;) {
                if (goes_on)
                    do *last++ = state = after(state, ((const uint8_t *)0xfa7cb8)[(uint8_t)*to++ * 4]);
                    while (first_way(state) != NO_WAY_ON);
                const auto met = [&] { return table(0xfa70c0, state = *--last); };
                int32_t rule = met();
                for (; !rule || rule >= table(0xfa70c2, state); rule = met()) to--;
                rules = rule, top = last, text = from, length = to - from, held = *to, *to = 0, here = to, at<char *>(0x13d32c4) = to;
                const uint32_t does = table(0xfa6298, rule);
                if (does != OUT_OF_LETTERS) {
                    for (int32_t i = 0; i < (int32_t)length; i++) at(0x10f2f80) += text[i] == '\n';
                    return does;
                }
                // a zero: one of the text's own, or where the letters taken so far end
                const int32_t taken = to - text - 1;
                *to = held;
                if (!letters->state) count = letters->count, letters->file = file, letters->state = 1;
                goes_on = true;
                if (here <= letters->all + count) {
                    state = back_to(text + taken);
                    const int32_t next = after(state, A_ZERO);
                    if (next != NOWHERE) *top++ = next, state = next, to = here + 1;
                    else goes_on = false, to = here;
                    from = text, last = top;
                    continue;
                }
                const uint32_t more = ((uint32_t(__cdecl *)())0xc10d20)();
                if (more == 1) {
                    at(0x13e32f0) = 0, here = text;
                    return (uint32_t)((int32_t)(start - 1) / 2 + AT_THE_END);
                }
                if (more > 2) return (uint32_t)COMMENT_STARTS - 1;   // (nothing to do)
                state = back_to(more ? letters->all + count : text + taken);
                goes_on = more == 0;
                to = here, from = text, last = top;
            }
        };
        const uint32_t rule = next_word();
        if (rule - 1 >= 0x110) given_up("fatal flex scanner internal error--no action found");
        if (rule >= AT_THE_END) return 0;
        if (rule < COMMENT_STARTS - 1) {
            const Run *run = WORDS;
            while (run + 1 < WORDS + sizeof(WORDS) / sizeof(*WORDS) && run[1].rule <= rule) run++;
            return run->token + (rule - run->rule);
        }
        if (rule >= PUNCTUATION && rule < PUNCTUATION + 9) return ":=(){}[],"[rule - PUNCTUATION];
        switch (rule) {
        case COMMENT_STARTS: started_with(1); break;
        case COMMENT_ENDS: case LINE_ENDS:
            if ((int32_t)--depth < 0) given_up("start-condition stack underflow");
            start = at<const uint32_t *>(0x13e3314)[depth] * 2 + 1;
            break;
        case 0xe5: case 0xe6: case 0xe7: case 0xe9: case 0xea: case 0xeb: case 0xed: started_with(2); break;   // (";", "//", and what is for the other machines: the line left out)
        case NUMBER: value = ((uint32_t(__cdecl *)(const char *))0xdde5eb)(text); return 0x1e1;
        case NUMBER_IN_ANY_BASE: value = ((uint32_t(__cdecl *)(const char *, char **, int))0xde065d)(text, nullptr, 0); return 0x1e1;
        case NUMBER_WITH_POINT: at<float>(0x13e32dc) = (float)((double(__cdecl *)(const char *))0xde0466)(text); return 0x1e2;
        case NAME: {   // kept with the others
            struct Names { uint32_t head[4]; char all[0x1000]; uint32_t used; } *const names = at<Names *>(0x13e32f4);
            char *const kept = names->all + names->used;
            uint32_t size = 0;
            do kept[size] = text[size];
            while (text[size++]);
            names->used += size;
            value = (uint32_t)(uintptr_t)kept;
            return 0x1df;
        }
        case QUOTED: {   // without what is around it
            value = (uint32_t)(uintptr_t)(text + 2);
            uint32_t size = 0;
            while (text[size]) size++;
            text[size - 2] = 0;
            return 0x1e0;
        }
        case OTHER_LETTER: return 0x1e3;
        case PASSED_ON: ((uint32_t(__cdecl *)(const char *, uint32_t, uint32_t, uint32_t))0xdde2f1)(text, length, 1, out); break;
        default: break;
        }
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc49300[] = {0x6a, 0xff, 0x68, 0x4e, 0x19, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsF::VertexSource", 0xc49300, first_0xc49300, (&vertex_source), &g_repeats_f);
static const uint8_t first_0x4e8730[] = {0x6a, 0xff, 0x68, 0x2b, 0x68, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsF::StrokeFound", 0x4e8730, first_0x4e8730, (&stroke_found), &g_repeats_f);
static const uint8_t first_0xa1c6b0[] = {0x6a, 0xff, 0x68, 0x8a, 0xa7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsF::TutorialTexts", 0xa1c6b0, first_0xa1c6b0, (&tutorial_texts), &g_repeats_f);
static const uint8_t first_0x5c4740[] = {0x6a, 0xff, 0x68, 0x28, 0x50, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsF::PieceLooks", 0x5c4740, first_0x5c4740, (&piece_looks), &g_repeats_f);
static const uint8_t first_0xad95a0[] = {0x6a, 0xff, 0x68, 0xcc, 0xb4, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsF::Copied", 0xad95a0, first_0xad95a0, (&copied), &g_repeats_f);
static const uint8_t first_0x932ac0[] = {0x6a, 0xff, 0x68, 0x56, 0xa6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsF::LayerSetUp", 0x932ac0, first_0x932ac0, (&layer_set_up), &g_repeats_f);
static const uint8_t first_0x92c990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsF::AllLayersDrawn", 0x92c990, first_0x92c990, (&all_layers_drawn), &g_repeats_f);
static const uint8_t first_0xc11160[] = {0x51, 0xa1, 0x7c, 0x2f, 0x0f, 0x01, 0x85, 0xc0, 0x0f, 0x84, 0x80, 0x00, 0x00, 0x00};
REWRITE("RepeatsF::EffectWord", 0xc11160, first_0xc11160, (&effect_word), &g_repeats_f);
