// Larger ones, one by one: which shader lights a mesh, a tile's share of its edges, products divided, techniques put into code, what is near what sorted out,
// pool tiles turned, money spent and earned, a letter drawn by Windows, how closely two are related, a mesh's squares.
#include "made_and_ended.h"
#include "whereabouts.h"
#include <windows.h>

namespace {
volatile long g_repeats_zzzzzzzzzza;

// ---- 0xc8abc0 ----
// The vertex shader that a mesh is drawn with: what is asked of it told by bits, those made before kept by their bits, a new one made where
// there is none, and the card told when it is another than last. None where the mesh lacks what its material needs.
constexpr uint8_t LACKING = 0xff;
struct MeshHas {   // (the place of each in the mesh's vertices, or LACKING)
    uint8_t unknown[0x10], colour, second_colour, on_screen, normal, tangent, own_colour, own_shine, textures;   // (textures: a bit for each)
};
enum LightKind : int32_t { SPOT = 3 };
enum TextureFrom : int32_t { FROM_NORMAL = 0x10, FROM_PLACE = 0x11, FROM_REFLECTION = 0x12, FROM_NOTHING = 0xff };
struct Material {
    uint8_t unknown[0x18];
    uint32_t effect;
    uint8_t unknown_two, is_shiny_edge, has_fog, is_lit, has_shine, diffuse, ambient, glow, shine, mesh_diffuse, mesh_ambient, mesh_glow, mesh_shine, unknown_four[3];   // (its own colours, and the mesh's in their place)
    uint32_t shining;   // (a bit for each light)
    uint32_t textures;
    uint32_t unknown_five;
    int32_t texture_kind[3];
    int32_t texture_from[8];   // (the first of them is the one before the first)
};
static_assert(__builtin_offsetof(Material, is_lit) == 0x1f && __builtin_offsetof(Material, diffuse) == 0x21 && __builtin_offsetof(Material, mesh_shine) == 0x28 && __builtin_offsetof(Material, shining) == 0x2c &&
              __builtin_offsetof(Material, texture_kind) == 0x38 && __builtin_offsetof(Material, texture_from) == 0x44);
struct Lit {
    uint8_t unknown[0x24c];
    void *card;
    uint8_t unknown_two[0x1a00 - 0x250];
    uint32_t fog_kind;
    uint8_t fog_by_distance, unknown_three[0x3b];
    const Material *material;
    uint8_t unknown_four[0x20d4 - 0x1a44];
    uint32_t lights;
    int32_t light_kind[4];
    uint8_t has_diffuse[4], has_ambient[4], has_shine[4], maker[0x2480 - 0x20f4], kept[0x10];
    void *shader;
};
static_assert(__builtin_offsetof(Lit, fog_kind) == 0x1a00 && __builtin_offsetof(Lit, material) == 0x1a40 && __builtin_offsetof(Lit, lights) == 0x20d4 && __builtin_offsetof(Lit, maker) == 0x20f4 && __builtin_offsetof(Lit, shader) == 0x2490);
struct Asked {   // (256 bits)
    uint32_t words[8];
    void bit(uint32_t at) { words[at >> 5] |= 1u << (at & 31); }
};
struct AskedAs {   // (to look for it by)
    uint32_t room[0xb];
    explicit AskedAs(const Asked &asked) { tell(0xcb0e50, this, &asked); }
    AskedAs(const AskedAs &) = delete;
    ~AskedAs() { of(0xcb1020, this); }
};
void card_shader(void *card, void *shader) {
    enum : uint32_t { VERTEX_SHADER = 0x170 };
    ((int32_t(__stdcall *)(void *, void *))in(in<void *>(card, 0), VERTEX_SHADER))(card, shader);
}
void lights_asked(Asked &asked, const Lit &self, const Material &material) {
    enum : uint32_t { FIRST_LIGHT = 0x68, EACH_LIGHT = 8 };
    for (uint32_t i = 0; i < self.lights; i++) {
        const int32_t kind = self.light_kind[i];
        if (kind <= 0 || kind > SPOT) continue;
        const uint32_t its = FIRST_LIGHT + i * EACH_LIGHT;
        const bool is_spot = kind == SPOT;
        if (self.has_diffuse[i]) asked.bit(its);
        if (self.has_shine[i] && material.has_shine && material.shining & 1u << i) asked.bit(its + (is_spot ? 3 : 4));
        if (self.has_ambient[i]) asked.bit(its + (is_spot ? 1 : 2));
    }
}
void own_colours_asked(Asked &asked, const MeshHas &mesh, const Material &material) {   // the mesh's own, or the material's
    enum : uint32_t { ALL_SHINE = 0x18181818 };
    uint32_t &colours = asked.words[2], &lights = asked.words[3];
    const bool has_own = mesh.own_colour != LACKING, has_shine = mesh.own_shine != LACKING;
    const auto uses_own = [&] { asked.words[0] |= 0x20; };
    if (material.mesh_glow && has_own) uses_own(), colours |= 0x4040000;
    else if (material.glow) colours |= 0x4020000;
    const auto one_of_both = [&](uint8_t is_own, uint32_t own, uint32_t plain, uint8_t stays, uint32_t without) {
        if (is_own && has_own) {
            uses_own(), colours |= own;
            return;
        }
        colours |= plain;
        if (!stays) lights &= ~without;
    };
    one_of_both(material.mesh_diffuse, 0x200, 0x100, material.diffuse, 0x01010101);
    one_of_both(material.mesh_ambient, 0x1000, 0x800, material.ambient, 0x06060606);
    const auto shine_for_each = [&] { lights &= ~((lights & ALL_SHINE) >> 2); };
    if (!material.has_shine) lights &= ~ALL_SHINE;
    else if (material.mesh_shine && has_shine) {
        asked.words[0] |= 0x40, colours |= 0x10000;
        shine_for_each();
    } else if (!material.shine) lights &= ~ALL_SHINE;
    else {
        colours |= 0x4000;
        shine_for_each();
    }
}
bool textures_asked(Asked &asked, const Lit &self, const MeshHas &mesh, bool &uses_normal) {   // (false where the mesh lacks one)
    enum : uint32_t { FIRST_TEXTURE = 0xa8, EACH_TEXTURE = 0x10, MANY_TEXTURES = 4 };
    const Material &material = *self.material;
    const bool has_normal = mesh.normal != LACKING;
    for (uint32_t k = 0; k < material.textures; k++) {
        const uint32_t its = FIRST_TEXTURE + k * EACH_TEXTURE;
        const int32_t from = material.texture_from[k + 1];
        const bool is_as_before = k > 0 && from == material.texture_from[k];   // (found already)
        bool is_there = true, is_flat = false;
        if (from >= 0 && from < (int32_t)MANY_TEXTURES) {
            is_there = is_flat = mesh.textures >> from & 1;
            if (is_there && !is_as_before) asked.words[0] |= 0x80u << from, asked.bit(its + from);
        } else if (from == FROM_NORMAL || from == FROM_REFLECTION) {
            if (!has_normal) return false;
            uses_normal = true;
            if (!is_as_before) asked.bit(its + (from == FROM_NORMAL ? 4 : 6));
        } else if (from == FROM_PLACE) {
            if (!is_as_before) asked.bit(its + 5);
        } else if (from == FROM_NOTHING) is_there = false;
        else return false;
        if (!is_there) continue;
        const int32_t kind = material.texture_kind[k];
        if (kind == 0) asked.bit(its + 7);
        else if (kind == 1) asked.bit(its + (is_flat ? 8 : 9));
        else if (kind == 2) asked.bit(its + 10);
    }
    return true;
}
uint8_t __thiscall shader_chosen(Lit *self, const MeshHas *mesh, const uint8_t *drawn, const uint32_t *colours) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { FOUND = 0xbe82b0, KEPT = 0xbe8230, SHADER_SIZE = 0x2c, SHADER_MADE = 0xcb0e70, FOG_BY_KIND = 3, LOW_BYTE_SIX = 0xff00, HAS_WEIGHTS = 0x10 };
    if (mesh->on_screen != LACKING) {   // (placed on the screen already)
        if (self->shader) card_shader(self->card, nullptr);
        self->shader = nullptr;
        return true;
    }
    const Material &material = *self->material;
    const bool has_normal = mesh->normal != LACKING, has_tangent = mesh->tangent != LACKING;
    Asked asked = {{2}};
    uint32_t *const words = asked.words;
    bool uses_normal = false, uses_tangent = false, is_plain = true;
    if (material.is_lit) {
        lights_asked(asked, *self, material);
        words[2] |= 0x1000000, words[4] |= 0x4000;
        if (material.has_shine) words[2] |= 0x2000000, words[4] |= 0x8000;
        uses_normal = true;
        own_colours_asked(asked, *mesh, material);
    } else {
        if (mesh->own_colour != LACKING) words[0] |= 0x20, words[4] |= 0x1000;
        else words[4] |= 0x400;
        if (mesh->own_shine != LACKING) words[0] |= 0x40, words[4] |= 0x2000;
    }
    if (!has_normal && uses_normal) {
        words[3] &= 0xe1e1e1e1;
        uses_normal = false;
    }
    if (material.has_fog && self->fog_kind == FOG_BY_KIND) words[4] |= self->fog_by_distance ? 0x2000000 : 0x1000000;
    if (!textures_asked(asked, *self, *mesh, uses_normal)) return false;
    if (material.is_shiny_edge && has_normal) words[4] |= 0x800000, uses_normal = true;

    const auto bumps = [&](uint32_t how) {   // (from the first light, seen along the surface)
        words[1] |= (self->light_kind[0] == SPOT ? 0x2000000 : 0x4000000) | how;
        uses_normal = uses_tangent = true;
    };
    switch (material.effect) {
    case 1:
    case 2:
        if (!material.is_lit || !has_normal || !has_tangent) {
            words[1] |= 0x10000000;
            break;
        }
        words[3] &= ~LOW_BYTE_SIX;
        if (self->has_diffuse[0]) words[3] |= 0x100;
        bumps(0x8000000);
        break;
    case 3:
    case 4:
        if (!has_normal || !has_tangent) return false;
        words[3] = 0, words[4] &= ~LOW_BYTE_SIX;
        bumps(0x20000000);
        break;
    case 5:
        words[3] = 0, words[4] &= ~LOW_BYTE_SIX, words[2] |= 2;
        break;
    case 6:
        words[5] &= 0xff, words[6] &= 0xff, words[1] |= 0x40000;
        is_plain = false;
        break;
    }

    uint32_t coloured = 0;
    bool is_coloured = mesh->colour != LACKING;
    if (is_coloured) {
        words[0] |= 8;
        coloured = 1;
        if (mesh->second_colour != LACKING) words[0] |= 0x10, coloured = colours[1];
    }
    if (is_plain) asked.bit(0x20 + coloured);
    if (uses_normal) {
        words[0] |= 4;
        asked.bit((mesh->normal == 2 ? 0x2b : 0x2d) + is_coloured);
        if (in((void *)drawn, HAS_WEIGHTS)) words[1] |= 0x1000000;
    }
    if (uses_tangent) {
        words[0] |= 0x2000;
        asked.bit((mesh->tangent == 2 ? 0x25 : mesh->tangent == 3 ? 0x27 : 0x29) + is_coloured);
    }

    const AskedAs by(asked);
    void *its = tell<void *>(FOUND, self->kept, &by);
    if (!its) {
        void *const room = memory(SHADER_SIZE);
        its = room ? tell<void *>(SHADER_MADE, room, self->card, self->maker, &asked) : nullptr;
        tell(KEPT, self->kept, its, its);
    }
    void *const shader = in<void *>(its, 4);
    if (!shader) return false;
    if (self->shader != shader) {
        card_shader(self->card, shader);
        self->shader = shader;
    }
    return true;
}

// ---- 0x907cc0 ----
// A square's weight given to the edges around it and to those across it: what it has before is taken from, what it has after is added to.
// The edges of a tile's own end are there only where another tile is beside it.
struct Edges {
    int32_t side, row;   // (row: how many across ones there are in a row)
    uint32_t unknown[6];
    uint32_t beside;   // (a bit for each tile around that there is)
    uint32_t unknown_two[5];
    float along, across;
    uint32_t unknown_three;
    float *rows, *columns, *falling, *rising;
};
static_assert(__builtin_offsetof(Edges, along) == 0x38 && __builtin_offsetof(Edges, rows) == 0x44);
enum Beside : uint32_t { BESIDE_LEFT = 1, BESIDE_RIGHT = 2, BESIDE_AFTER = 4, BESIDE_BEFORE = 8, BESIDE_FIRST = 0x10, BESIDE_RIGHT_BEFORE = 0x20, BESIDE_LEFT_AFTER = 0x40, BESIDE_LAST = 0x80 };
void __thiscall square_weighed(Edges *self, int32_t x, int32_t y, float weight) {
    g_repeats_zzzzzzzzzza++;
    const int32_t side = self->side;
    const float along = kept((Exact)weight * self->along), across = kept((Exact)weight * self->across);
    const auto has = [self](uint32_t which) { return (self->beside & which) != 0; };
    const auto is_edge = [=](int32_t at, uint32_t before, uint32_t after) { return at >= (has(before) ? 0 : 1) && at <= (has(after) ? side : side - 1); };
    const auto crosses = [&](int32_t at) { return is_edge(at, BESIDE_LEFT, BESIDE_RIGHT); };
    const auto passes = [&](int32_t at) { return is_edge(at, BESIDE_BEFORE, BESIDE_AFTER); };
    const auto corner = [&](int32_t cx, int32_t cy, bool is_rising) {   // (a tile's own corners have a tile of their own beyond)
        if (cx == (is_rising ? 0 : side) && cy == 0) return has(is_rising ? BESIDE_FIRST : BESIDE_RIGHT_BEFORE);
        if (cx == (is_rising ? side : 0) && cy == side) return has(is_rising ? BESIDE_LAST : BESIDE_LEFT_AFTER);
        return crosses(cx) && passes(cy);
    };
    const auto less = [](float &its, float by) { its = (float)((Exact)its - by); };
    const auto more = [](float &its, float by) { its = (float)((Exact)its + by); };
    if (x >= 0 && x < side) {
        if (passes(y)) less(self->rows[side * y + x], along);
        if (passes(y + 1)) more(self->rows[side * (y + 1) + x], along);
    }
    if (y >= 0 && y < side) {
        if (crosses(x)) less(self->columns[self->row * y + x], along);
        if (crosses(x + 1)) more(self->columns[self->row * y + x + 1], along);
    }
    if (corner(x + 1, y, false)) less(self->falling[self->row * y + x + 1], across);
    if (corner(x, y + 1, false)) more(self->falling[self->row * (y + 1) + x], across);
    if (corner(x, y, true)) less(self->rising[self->row * y + x], across);
    if (corner(x + 1, y + 1, true)) more(self->rising[self->row * (y + 1) + x + 1], across);
}

// ---- 0xbe30e0 ----
// A technique put into code: its two kinds of inputs, and for each of its states the first transition that the card can do.
struct ListNode { ListNode *next, *before; void *its; };
struct Coded {   // (what has been written of it, and the names known where it is)
    enum : uint32_t { DEEPEST = 0x40 };
    void *script, *given, *technique;
    uint32_t unknown[0x80], unknown_two;
    uint16_t code[0x400];
    uint32_t many, was_names[DEEPEST], was_numbers[DEEPEST], depth, names, most;
    uint32_t unknown_three[0x600];
    uint32_t numbers;
    uint8_t is_told;

    void write(uint16_t word) { code[many++] = word; }
    void entered() {
        was_names[depth] = names, was_numbers[depth] = numbers;
        depth++;
    }
    void left() {
        depth--;
        names = was_names[depth], numbers = was_numbers[depth];
    }
    uint16_t written(void *what) { return tell<uint16_t>(0xbe1bd0, this, what); }
};
static_assert(__builtin_offsetof(Coded, unknown_two) == 0x20c && __builtin_offsetof(Coded, many) == 0xa10 && __builtin_offsetof(Coded, depth) == 0xc14 && __builtin_offsetof(Coded, numbers) == 0x2420 && sizeof(Coded) == 0x2428);
struct Given { uint16_t unknown, kind; uint32_t unknown_two; void *usual; };
struct Inputs {
    uint16_t many, with_usual;
    uint16_t *kinds, *usual;   // (usual: those of the last ones, which have one)
};
struct Listed { Given **all; uint32_t many; };
struct State { uint8_t unknown[0x1c]; const ListNode *transitions; uint8_t unknown_two[0x20]; void *first; };
struct TechniqueGiven { uint32_t unknown; const char *name; Listed inputs[2]; uint32_t unknown_two; const ListNode *states; };
static_assert(__builtin_offsetof(State, first) == 0x40 && __builtin_offsetof(TechniqueGiven, states) == 0x1c);
struct Technique {
    uint16_t many, length, most, is_told;
    Block name;
    void *script;
    void **transitions;
    uint16_t *code;
    Inputs *inputs[2];
};
uint32_t how_many(const ListNode *list) {   // (a list ends with one that has nothing after)
    uint32_t many = 0;
    for (const ListNode *one = list; one && one->next; one = one->next) many++;
    return many;
}
void *listed(const ListNode *list, uint32_t which) {
    for (const ListNode *one = list; one && one->next; one = one->next)
        if (!which--) return one->its;
    return nullptr;
}
Inputs *inputs_coded(Coded &coded, const Listed &given) {
    const uint32_t many = given.many;
    if (!many) return nullptr;
    Inputs *const its = (Inputs *)memory(sizeof(Inputs));
    its->many = its->with_usual = (uint16_t)many;
    its->kinds = (uint16_t *)room_for_many(many * 2);
    its->usual = nullptr;
    for (uint32_t i = 0; i < many; i++) {
        its->kinds[i] = given.all[i]->kind;
        if (!given.all[i]->usual) its->with_usual = (uint16_t)(many - i - 1);
    }
    if (!its->with_usual) return its;
    its->usual = (uint16_t *)room_for_many(its->with_usual * 2u);
    for (uint32_t i = 0; i < its->with_usual; i++) its->usual[i] = coded.written(given.all[many - its->with_usual + i]->usual);
    return its;
}
Technique *__thiscall technique_coded(Technique *self, void *script, void *card, void *given, const TechniqueGiven *technique) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { NO_NAME = 0xbd0520, NAMED = 0xbcfb10, TRANSITION_MADE = 0xbe2fd0, TRANSITION_ENDED = 0xbdead0, CAN_DO = 0x124, CARD_KEEPS = 0x24 };
    enum Code : uint16_t { NOTHING = 0, SKIPS = 9, TAKES = 0xe };
    self->name = technique->name ? made_by(NAMED, technique->name) : of<Block>(NO_NAME, (void *)1);
    self->script = script;
    self->many = (uint16_t)how_many(technique->states);
    self->transitions = (void **)room_for_many(self->many * 4u);
    Coded coded;
    coded.script = script, coded.given = given, coded.technique = (void *)technique;
    coded.unknown_two = coded.many = coded.depth = coded.names = coded.most = coded.numbers = 0;
    coded.is_told = 0;
    for (uint32_t k = 0; k < 2; k++) self->inputs[k] = inputs_coded(coded, technique->inputs[k]);

    uint32_t names_known = 0;   // (where the transition taken was made)
    for (uint32_t s = 0; s < self->many; s++) {
        coded.entered();
        State *const state = (State *)listed(technique->states, s);
        uint32_t skips_at = 0;
        if (state->first) {
            coded.entered();
            const uint16_t first = coded.written(state->first);
            skips_at = coded.many;
            coded.write(SKIPS), coded.write(first), coded.write(NOTHING);   // (how far is not known yet)
            coded.left();
        }
        self->transitions[s] = nullptr;
        const uint32_t from = coded.many;
        for (uint32_t t = 0; t < how_many(state->transitions); t++) {
            coded.entered();
            void *const room = memory(8);
            void *const made = room ? tell<void *>(TRANSITION_MADE, room, &coded, listed(state->transitions, t)) : nullptr;
            names_known = coded.names;
            coded.left();
            struct { uint32_t unknown; uint32_t kept; Coded *coded; void *its; } asked = {0, in(self->script, CARD_KEEPS), &coded, made};
            if (ask<uint8_t>(card, CAN_DO, &asked)) {
                self->transitions[s] = made;
                break;
            }
            if (made) {
                of(TRANSITION_ENDED, made);
                destroyed(made);
            }
            coded.many = from;   // (what it wrote is taken back)
        }
        if (self->transitions[s]) coded.write(TAKES), coded.write((uint16_t)names_known), coded.write((uint16_t)s);
        else coded.write(NOTHING);
        if (state->first) coded.code[skips_at + 2] = (uint16_t)(coded.many - skips_at);
        coded.left();
    }
    coded.write(NOTHING);
    self->is_told = coded.is_told;
    self->length = (uint16_t)coded.many;
    self->code = (uint16_t *)room_for_many(self->length * 2u);
    memcpy(self->code, coded.code, self->length * 2u);
    self->most = (uint16_t)coded.most;
    return self;
}

// ---- 0x970040 ----
// Which may touch which: boxes sorted by where they begin along one way, each tried with those that begin before it ends, and the two groups'
// things put together for each that do.
struct Swept { float left, front, right, back, height; int32_t group; };
struct SweptGroup { uint8_t unknown[0x20]; void **all; int32_t many; uint8_t unknown_two[8]; };
struct Sweep {
    uint32_t unknown;
    SweptGroup *groups;
    uint32_t unknown_two, pairs;
    Swept *all;
    int32_t room, many;
};
static_assert(sizeof(SweptGroup) == 0x30 && __builtin_offsetof(Sweep, all) == 0x10);
void sifted(Swept *all, int32_t at, int32_t many) {   // one let down to where it belongs, the farthest on top
    const Swept its = all[at];
    int32_t below = at * 2 + 1;
    for (; below < many; below = at * 2 + 1) {
        if (below + 1 < many && !(all[below].left > all[below + 1].left)) below++;
        if (!(all[below].left > its.left)) break;
        all[at] = all[below];
        at = below;
    }
    all[at] = its;
}
uint32_t __fastcall swept(Sweep *self) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { PAIRS = 0x133b520, PAIRED = 0x9670d0, SIZED = 0x96f7f0, NEXT = 0x9653c0, GOES_ON = 0x9653a0 };
    for (int32_t i = self->many - 1; i >= 0; i--) sifted(self->all, i, self->many);
    for (int32_t last = self->many - 1; last > 0; last--) {
        const Swept first = self->all[0];
        self->all[0] = self->all[last];
        self->all[last] = first;
        sifted(self->all, 0, last);
    }

    const auto each_pair = [self](int32_t outer, int32_t inner, bool outer_first) {
        const SweptGroup &out = self->groups[outer], &in = self->groups[inner];
        for (int32_t i = 0; i < out.many; i++)
            for (int32_t k = 0; k < in.many; k++) tell(PAIRED, at<void *>(PAIRS), outer_first ? out.all[i] : in.all[k], outer_first ? in.all[k] : out.all[i]);
    };
    const int32_t many = self->many - 1;
    for (int32_t i = 0; i < many; i++) {
        const Swept one = self->all[i];
        for (int32_t k = i + 1; k < self->many; k++) {
            const Swept other = self->all[k];
            if (other.left >= one.right) break;
            if (!(other.front < one.back) || !(other.back > one.front)) continue;
            each_pair(one.group, other.group, !(one.height <= other.height));   // (the higher one first)
        }
    }
    self->pairs = 0;
    if (self->room < 0) tell(SIZED, &self->all, 0u);
    self->many = 0;
    return of(GOES_ON, called<void *>(NEXT));
}

// ---- 0xaa4180 ----
// A pool's piece turned by the player to the next side that it can have: one of four where it stands by itself, one of two where a slide
// or steps are that go the same way, which are told of it.
struct SideNumbers { uint8_t is_there, unknown[3]; uint32_t number; uint32_t unknown_two; };
struct Turned {
    uint8_t has_sides, unknown[3];
    uint32_t reference;
    void *handle;
    uint32_t unknown_four[3];
    uint32_t column, row, side;
    uint32_t unknown_two;
    uint8_t how, unknown_three[7];
    SideNumbers sides[4], all;
};
static_assert(__builtin_offsetof(Turned, column) == 0x18 && __builtin_offsetof(Turned, how) == 0x28 && __builtin_offsetof(Turned, sides) == 0x30 && __builtin_offsetof(Turned, all) == 0x60);
constexpr uint32_t SIDES_IN_ORDER[] = {1, 4, 2, 8};
uint32_t side_turned(uint32_t side, uint32_t times) { return ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(side, times); }
const SideNumbers &numbers_of(const Turned *self, uint32_t side) {
    if (self->has_sides)
        for (uint32_t k = 0; k < 4; k++)
            if (SIDES_IN_ORDER[k] == side) return self->sides[k];
    return self->all;
}
uint32_t sides_taken(const Turned *self, uint32_t side) {
    enum : uint32_t { POOLS = 0x13cdfe4, TAKEN = 0xaa0ce0 };
    const uint32_t number = numbers_of(self, side).number;
    return tell(TAKEN, at<void *>(POOLS), self->column, self->row, number, 0u);
}
void __thiscall piece_turned(Turned *self, uint32_t times) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { KIND = 0x120, SIDE = 0x130, STEPS = 6, SLIDE = 8, LADDER = 9, SIDES_FOUND = 0xaa3100, TOLD = 0xabbab0, SHOWN = 0xaa3f80, TRIES = 3 };
    if (!self->has_sides) return;
    uint8_t *const its = part_of(&self->handle, POOL_TILE);
    uint32_t across = 0;   // (how many quarters its other end is from it)
    if (its) {
        for (uint32_t k = 0; k < 4; k++) tell(SIDES_FOUND, &self->sides[k], its, SIDES_IN_ORDER[k], (uint32_t)self->how);
        const uint32_t kind = in(its, KIND);
        across = kind == STEPS ? 2 : kind == SLIDE ? 1 : kind == LADDER ? 3 : 0;
    }
    if (!across) {
        uint32_t taken = 0;
        for (const uint32_t side : SIDES_IN_ORDER) taken |= sides_taken(self, side) & side;
        uint32_t side = self->side;
        for (uint32_t i = 0; i < TRIES; i++) {
            side = side_turned(side, times);
            if (!numbers_of(self, side).is_there || taken & side) continue;
            self->side = side;
            return;
        }
        return;
    }
    const uint32_t one = in(its, SIDE), beyond = side_turned(one, across);
    const bool is_by_one = self->side == one;
    const uint32_t there = sides_taken(self, self->side), elsewhere = sides_taken(self, is_by_one ? beyond : one);
    const uint32_t taken = is_by_one ? (there & one) | (elsewhere & beyond) : (there & beyond) | (elsewhere & one);
    uint32_t side = self->side;
    for (uint32_t i = 0;; i++) {
        if (i == TRIES) return;
        side = side_turned(side, times);
        if (!(taken & side)) break;
    }
    self->side = side;
    const uint32_t from = is_by_one ? beyond : one;
    if (side != from) {
        const uint32_t quarters[3][2] = {{2, STEPS}, {1, is_by_one ? LADDER : SLIDE}, {3, is_by_one ? SLIDE : LADDER}};
        for (const auto &one_way : quarters) {
            if (side_turned(from, one_way[0]) != side) continue;
            tell(TOLD, its, (uint32_t)one_way[1], is_by_one ? side : one);
            break;
        }
    }
    tell(SHOWN, self, its, side, (uint32_t)self->how);
}

// ---- 0x6bce00 ----
// Money that the park earns or spends, put down to what it was for: false where there is too little.
struct Shop { uint32_t unknown[6]; };   // (what was earned by one kind of thing: its name first)
struct Accounts {
    uint32_t unknown, by_kind[0x1a];
    Shop *shops;
    int32_t shops_many;
};
static_assert(__builtin_offsetof(Accounts, shops) == 0x6c);
struct ByMonth { float *all; int32_t now; };   // (it is somewhere in a longer one)
enum MoneyFor : int32_t { FOR_LOANS = 0x12, FOR_RESEARCH = 0x13, FOR_SHOP = 0x14, FOR_GOODS = 0x16, FOR_REST = 0x18 };
uint8_t __thiscall money_moved(uint8_t *self, int32_t amount, int32_t what_for, uint8_t is_owed, void *shop) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { SETTINGS = 0x440fd0, IS_ON = 0x43ffb0, MONEY_COUNTS = 0x2d, HOW = 0x68, MONEY = 0x58, LOAN = 0x5c, ACCOUNTS = 0x118, SHOPS = 0x13ce934, SHOP_SEEN = 0xb329f0, IS_NAMED = 0x403c20, NAME = 4 };
    enum : uint32_t { WORTH = 0x88, THINGS = 0x9c, CASH = 0xb0, ALL_WORTH = 0xc4, SPENT = 0xec, EARNED = 0x100 };
    enum : int32_t { MOST_RESEARCH = 15000 };
    if (!tell<uint8_t>(IS_ON, called<void *>(SETTINGS), (uint32_t)MONEY_COUNTS) || self[HOW] & 1) return true;
    int32_t &money = in<int32_t>(self, MONEY);
    if (!is_owed && amount > 0 && money < amount) return false;
    const auto accounts = [self]() -> Accounts * { return in<Accounts *>(self, ACCOUNTS); };
    const auto month = [self](uint32_t which) -> float & { return in<float *>(self, which)[in<int32_t>(self, which + 4)]; };
    if (what_for == FOR_RESEARCH) {
        const int32_t before = (int32_t)in(accounts(), 0x50);
        if (before + amount < -MOST_RESEARCH) amount = -MOST_RESEARCH - before;
    }
    int32_t which = -1;
    if (what_for >= FOR_SHOP && shop) {
        tell(SHOP_SEEN, at<void *>(SHOPS), accounts());
        for (int32_t i = 0; i < accounts()->shops_many; i++)
            if (tell<uint8_t>(IS_NAMED, &accounts()->shops[i], in(shop, NAME))) which = i;
    }
    money -= amount;
    month(CASH) = (float)((Exact)month(CASH) - amount);
    if (amount < 0) month(SPENT) = (float)((Exact)month(SPENT) - amount);
    else month(EARNED) = (float)((Exact)month(EARNED) + amount);
    month(WORTH) = (float)(money - in<int32_t>(self, LOAN));
    month(ALL_WORTH) = (float)((Exact)month(THINGS) + month(WORTH));

    uint32_t line = 0x4c;   // (where it goes in the accounts)
    if (what_for >= 0 && what_for < FOR_LOANS) line = 4 + what_for * 4;
    else if (what_for == FOR_RESEARCH) line = 0x50;
    else if (what_for >= FOR_SHOP && what_for <= FOR_REST) {
        const int32_t k = what_for - FOR_SHOP;
        if (which == -1 && (k == 2 || k == 4)) line = k == 2 ? 0x60 : 0x68;
        else {
            in(&accounts()->shops[which], 4 + k * 4) += amount;
            return true;
        }
    }
    in(accounts(), line) += amount;
    return true;
}

// ---- 0xca1530 ----
// A letter drawn by Windows in a square of its own, cut out: how large it is, where it is from the middle, and its points from the last row up.
struct LetterRoom {
    uint32_t unknown;
    int32_t size;
    uint32_t unknown_two[4];
    uint32_t is_symbol;   // (a font with its letters under numbers of its own)
    int32_t border;
    uint32_t unknown_three[4];
    uint8_t *points;
    HDC on;
};
static_assert(__builtin_offsetof(LetterRoom, is_symbol) == 0x18 && __builtin_offsetof(LetterRoom, points) == 0x30);
uint32_t two_bytes(const uint8_t *from) { return from[0] << 8 | from[1]; }   // (the larger first, as fonts have them)
uint32_t glyph_of(uint8_t *table, uint32_t letter) {   // in a font's table of letters by runs (format 4); none: 0
    const int32_t runs = (int16_t)(table[6] << 7 | table[7] >> 1), length = (uint16_t)(table[2] << 7) | table[3] >> 1;
    uint16_t *const words = (uint16_t *)table;
    for (int32_t i = 0; i < length; i++) words[i] = (uint16_t)two_bytes(table + i * 2);
    const uint16_t *const until = words + 7, *const from = until + runs + 1, *const moved = from + runs, *const elsewhere = moved + runs;
    int32_t k = 0;
    while (k < runs && letter > until[k]) k++;
    if (letter < from[k]) return 0;
    if (!elsewhere[k]) return letter + moved[k];
    return elsewhere[(elsewhere[k] >> 1) - from[k] + letter + k];
}
bool symbol_drawn(const LetterRoom *self, uint32_t letter, int32_t middle) {
    enum : uint32_t { FONT_DATA = 0xf26074, TEXT_OUT_AS = 0xf26070, LETTERS = 0x70616d63 /* cmap */, FOR_WINDOWS = 3, UNICODE_LETTERS = 1, BY_RUNS = 4 };
    const auto font_data = [self](void *to, uint32_t size) { return ((DWORD(__stdcall *)(HDC, DWORD, DWORD, void *, DWORD))at(FONT_DATA))(self->on, LETTERS, 0, to, size); };
    const uint32_t size = font_data(nullptr, 0);
    uint8_t *const all = (uint8_t *)room_for_many(size);
    font_data(all, size);
    bool is_found = false;
    const int32_t many = (int32_t)two_bytes(all + 2);
    for (int32_t i = 0; i < many; i++) {
        const uint8_t *const one = all + 4 + i * 8;
        if (two_bytes(one) != FOR_WINDOWS || two_bytes(one + 2) != UNICODE_LETTERS) continue;
        uint8_t *const table = all + (two_bytes(one + 4) << 16 | two_bytes(one + 6));
        if (two_bytes(table) != BY_RUNS) break;
        is_found = true;
        if (const uint32_t glyph = glyph_of(table, letter))
            ((BOOL(__stdcall *)(HDC, int, int, UINT, const RECT *, const uint32_t *, UINT, const int *))at(TEXT_OUT_AS))(self->on, middle, middle, ETO_GLYPH_INDEX | ETO_OPAQUE, nullptr, &glyph, 1, nullptr);
        break;
    }
    freed(all);
    return is_found;
}
void __thiscall letter_drawn(LetterRoom *self, uint32_t letter, uint8_t **points, int32_t *wide, int32_t *high, float *from_middle, uint32_t page) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { TEXT_OUT = 0xf2606c };
    const int32_t side = self->size * 4, middle = side / 2;
    memset(self->points, 0, side * side * 4);
    if (self->is_symbol) {
        if (!symbol_drawn(self, (page & 0xff) << 8 | (letter & 0xff), middle)) return;
    } else {
        const char its = (char)letter;
        ((BOOL(__stdcall *)(HDC, int, int, const char *, int))at(TEXT_OUT))(self->on, middle, middle, &its, 1);
    }

    int32_t left = side, top = side, right = 0, bottom = 0;
    for (int32_t y = 0; y < side; y++)
        for (int32_t x = 0; x < side; x++) {
            const uint8_t *const point = self->points + (y * side + x) * 4;
            if (!point[0] && !point[1] && !point[2]) continue;
            if (x < left) left = x;
            if (x >= right) right = x + 1;
            if (y < top) top = y;
            if (y >= bottom) bottom = y + 1;
        }
    if (right >= left && bottom >= top) left -= self->border, top -= self->border, right += self->border, bottom += self->border;
    else left = top = right = bottom = middle;   // (nothing drawn)
    *wide = right - left;
    *high = bottom - top;
    if (from_middle) from_middle[0] = (float)(left - middle), from_middle[1] = (float)(top - middle);
    if (!points) return;
    uint8_t *to = (uint8_t *)room_for_many(*wide * *high * 4);
    *points = to;
    for (int32_t y = bottom - 1; y >= top; y--)
        for (int32_t x = left; x < right; x++, to += 4) {
            memcpy(to, self->points + (y * side + x) * 4, 3);
            to[3] = 0xff;
        }
}

// ---- 0xb54ae0 ----
// Whether two animals may have young together: they live in the same place, neither comes from the other, and they share less than half.
struct Ancestor { uint8_t *who; int32_t how_far; };
struct Ancestors {   // (one before the first, one after the last)
    Node first, last;
    Ancestors() : first{&last, nullptr, nullptr}, last{nullptr, &first, nullptr} {}
    Ancestors(const Ancestors &) = delete;
    void found_of(uint8_t *who) { tell(0xb539b0, who, this, 0u); }
    Node *begins() { return first.next->next ? first.next : nullptr; }
};
Node *after(const Node *one) { return one->next->next ? one->next : nullptr; }
void ended(Node *one) {
    destroyed(one->value);
    destroyed(one);
}
uint8_t __fastcall may_pair(uint8_t *one, uint8_t *two) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { HOME = 0xac, HOUSE = 0x13cea88 };
    uint8_t *const home = other<HOUSE>(one, HOME);
    if (home != other<HOUSE>(two, HOME)) return 1;
    Ancestors of_one, of_two, shared;
    of_one.found_of(one);
    of_two.found_of(two);
    const auto who = [](const Node *its) { return ((Ancestor *)its->value)->who; };
    bool is_own = false;   // (one of them comes from the other)
    if (!of_one.begins())
        for (Node *its = of_two.begins(); its; its = after(its)) is_own |= who(its) == one;
    for (Node *its = of_one.begins(), *next; its; its = next) {
        next = after(its);
        is_own |= who(its) == two;
        Node *same = of_two.begins();
        for (; same && who(same) != who(its); same = after(same)) is_own |= who(same) == one;
        unlink(its);
        if (!same) {
            ended(its);
            continue;
        }
        int32_t &how_far = ((Ancestor *)its->value)->how_far;   // (the nearer of both ways)
        const int32_t by_two = ((Ancestor *)same->value)->how_far;
        if (by_two < how_far) how_far = by_two;
        Node *const last = shared.last.prev;
        its->next = last->next, its->prev = last;
        last->next->prev = its, last->next = its;
        unlink(same);
        ended(same);
    }
    for (Node *its = of_two.begins(), *next; its; its = next) {
        next = after(its);
        unlink(its);
        ended(its);
    }
    float share = 0;
    for (Node *its = shared.begins(), *next; its; its = next) {
        next = after(its);
        share = kept(raised(0.5, ((Ancestor *)its->value)->how_far) + share);
        unlink(its);
        ended(its);
    }
    return !is_own && share < 0.5;
}

// ---- 0xcde660 ----
// What of a mesh is in each of its squares: its faces near one place put together in up to three levels, all of them listed for every square to begin with.
struct Level { uint8_t unknown[0x10]; int32_t across, along; };
struct MeshUsed { uint8_t unknown[4]; Level *level; uint32_t unknown_two[4]; uint32_t how, unknown_four; float *place; float *other; };
struct MeshFrom { uint8_t unknown[0x114]; void *faces, *own_faces; void *walls; int32_t *bottom; };
static_assert(__builtin_offsetof(MeshUsed, place) == 0x20 && __builtin_offsetof(MeshFrom, bottom) == 0x120);
struct Piece { uint32_t words[8]; };
constexpr int32_t MOST_NEAR = 128;
void __thiscall squares_listed(uint8_t *self, const MeshFrom *from, const MeshUsed *used) {
    g_repeats_zzzzzzzzzza++;
    enum : uint32_t { IS_MADE = 8, LEAST = 0xc, MOST = 0x10, WHAT = 0x14, EACH = 0xc, MANY_WHAT = 6, LOWS = 0x44, HIGHS = 0x50, HAS_BOTTOM = 0x5c, MANY = 0x60, PIECES = 0x6c, SQUARES = 0x78, MANY_IN = 0x7c, LISTS = 0x88 };
    enum : uint32_t { FACES_LISTED = 0xcdbbf0, PIECES_MADE = 0xcdcf50, HAS_OWN = 0x200000, POSE = 0x85cb30, LEVELS = 3, BOTTOM = 2 };
    in<const MeshFrom *>(self, 0) = from, in<const MeshUsed *>(self, 4) = used;
    Level *const level = used->level;
    float *const place = used->place, *const second = used->other;
    if (!level || !place || !second) return;
    const float size = kept(((Exact)second[3] + place[3]) * 0.5f * 0.5f);
    Exact up = size;
    __asm__("frndint" : "+t"(up));
    if ((Exact)size > up) up += 1;
    const int32_t near_by = whole(kept(up)) > MOST_NEAR ? MOST_NEAR : whole(kept(up));
    void *const faces = used->how & HAS_OWN && from->own_faces ? from->own_faces : from->faces;
    void *const walls = from->walls;
    int32_t *const bottom = from->bottom;
    if (!faces || !walls) return;

    int32_t corners[0x420], corners_many;
    Piece pieces[0x800];
    const auto level_made = [&](uint32_t k, void *of_what, int32_t how_many) {
        int32_t many = 0;
        const auto what = [=](uint32_t i) { return self + WHAT + i * EACH + k * 4; };
        tell(PIECES_MADE, self, place, second, of_what, near_by, what(0), what(1), what(2), what(3), what(4), what(5), corners, how_many, pieces, &many);
        in(self, MANY + k * 4) = many;
        Piece *const all = (Piece *)room_for_many(many << 5);
        in<Piece *>(self, PIECES + k * 4) = all;
        for (int32_t i = 0; i < many; i++) all[i] = pieces[i];
    };
    corners_many = 0;
    tell(FACES_LISTED, self, faces, corners, &corners_many);
    level_made(0, faces, corners_many);
    corners_many = 0;
    tell(FACES_LISTED, self, walls, corners, &corners_many);
    level_made(1, walls, corners_many);
    if (bottom) {   // (a single face of all its corners)
        corners[0] = *bottom;
        for (int32_t i = 0; i < corners[0]; i++) corners[1 + i] = i;
        level_made(BOTTOM, bottom, 1);
        self[HAS_BOTTOM] = 1;
    } else {   // (the same as the walls')
        for (uint32_t i = 0; i < MANY_WHAT; i++) in(self, WHAT + i * EACH + 8) = in(self, WHAT + i * EACH + 4);
        for (uint32_t at : (const uint32_t[]){MANY, PIECES}) in(self, at + 8) = in(self, at + 4);
    }
    float &least = in<float>(self, LEAST), &most = in<float>(self, MOST);
    in(self, LEAST) = in(self, LOWS), in(self, MOST) = in(self, HIGHS);
    for (uint32_t k = 4; k < LEVELS * 4; k += 4) {
        if (in<float>(self, LOWS + k) < least) in(self, LEAST) = in(self, LOWS + k);
        if (in<float>(self, HIGHS + k) > most) in(self, MOST) = in(self, HIGHS + k);
    }

    made_known(called<void *>(0x40a090));
    Matrix unused;
    of(POSE, &unused, 0u);
    const int32_t squares = level->along * level->across;
    in<int32_t>(self, SQUARES) = squares;
    for (uint32_t k = 0; k < LEVELS; k++) {
        if (k == BOTTOM && !self[HAS_BOTTOM]) continue;
        int32_t *&many_in = in<int32_t *>(self, MANY_IN + k * 4);
        int32_t **&lists = in<int32_t **>(self, LISTS + k * 4);
        many_in = (int32_t *)room_for_many(in(self, SQUARES) * 4);
        lists = (int32_t **)room_for_many(in(self, SQUARES) * 4);
        for (int32_t z = 0; z < level->along; z++)
            for (int32_t x = 0; x < level->across; x++) {
                const int32_t i = level->across * z + x;
                many_in[i] = in<int32_t>(self, MANY + k * 4);
                lists[i] = (int32_t *)room_for_many(many_in[i] * 4);
                for (int32_t n = 0; n < many_in[i]; n++) lists[i][n] = n;
            }
    }
    if (!self[HAS_BOTTOM]) in(self, MANY_IN + 8) = in(self, MANY_IN + 4), in(self, LISTS + 8) = in(self, LISTS + 4);
    self[IS_MADE] = 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc8abc0[] = {0x6a, 0xff, 0x68, 0x83, 0x43, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZA::ShaderChosen", 0xc8abc0, first_0xc8abc0, (&shader_chosen), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0x907cc0[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x41, 0x20, 0xd9, 0x44, 0x24, 0x2c};
REWRITE("RepeatsZZZZZZZZZZA::SquareWeighed", 0x907cc0, first_0x907cc0, (&square_weighed), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0xbe30e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xda, 0xdf, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZA::TechniqueCoded", 0xbe30e0, first_0xbe30e0, (&technique_coded), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0x970040[] = {0x83, 0xec, 0x4c, 0x53, 0x55, 0x56, 0x8b, 0x71, 0x18, 0x8d, 0x69, 0x10, 0x4e, 0x57};
REWRITE("RepeatsZZZZZZZZZZA::Swept", 0x970040, first_0x970040, (&swept), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0xaa4180[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x80, 0x3e, 0x00, 0x0f, 0x84, 0x4a, 0x03, 0x00};
REWRITE("RepeatsZZZZZZZZZZA::PieceTurned", 0xaa4180, first_0xaa4180, (&piece_turned), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0x6bce00[] = {0x56, 0x57, 0x6a, 0x2d, 0x8b, 0xf1, 0xe8, 0xc5, 0x41, 0xd8, 0xff, 0x8b, 0xc8, 0xe8};
REWRITE("RepeatsZZZZZZZZZZA::MoneyMoved", 0x6bce00, first_0x6bce00, (&money_moved), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0xca1530[] = {0x83, 0xec, 0x18, 0x53, 0x8b, 0xd9, 0x55, 0x8b, 0x6b, 0x04, 0xc1, 0xe5, 0x02, 0x8b};
REWRITE("RepeatsZZZZZZZZZZA::LetterDrawn", 0xca1530, first_0xca1530, (&letter_drawn), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0xb54ae0[] = {0x83, 0xec, 0x58, 0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0xc4, 0x00, 0x00, 0x00, 0x33};
REWRITE("RepeatsZZZZZZZZZZA::MayPair", 0xb54ae0, first_0xb54ae0, (&may_pair), &g_repeats_zzzzzzzzzza);
static const uint8_t first_0xcde660[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0xe4, 0x10, 0x01, 0x00, 0xe8, 0x00, 0xf1};
REWRITE("RepeatsZZZZZZZZZZA::SquaresListed", 0xcde660, first_0xcde660, (&squares_listed), &g_repeats_zzzzzzzzzza);
