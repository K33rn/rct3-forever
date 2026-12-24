// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what is about to be built,
// drawn before it is there, and a piece of scenery made ready from its model.
#include "card_buffers.h"
#include "exact_math.h"
#include "game_text.h"
#include "repeats.h"
#include <stddef.h>

namespace {

volatile long g_repeats_w;

Exact chance() { return ((Exact(__cdecl *)())0x475180)(); }

uint8_t *the_ground() {   // its grid
    uint8_t *&its = at<uint8_t *>(0x1311650);
    const auto activated = [](uint8_t *object) {
        if (!(object[0x2c] & 1)) of(0x800860, object);
    };
    if (!its) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        activated(its);
        tell(0x8d41b0, its, 0x5au, 0x5au);
    }
    uint8_t *const ground = its;
    activated(ground);
    return field<uint8_t *>(ground, 0x54);
}
// ---- what is about to be built, drawn before it is there ---------------------------------------------------------------------------
// The squares it would cover are drawn on the ground (over the water where there is some), then each of its shapes see-through: as the
// park is lit, and once more with only its shadow's light unless that is not wanted.
struct Matrix { float m[16]; };
struct Lamp {   // a light as the device has it: its kind, three colours, and where it is
    enum : uint32_t { COLOURS = 8, EACH = 0x10 };
    uint32_t words[0x34];
    Lamp() { of(0x4548d0, this); }
    explicit Lamp(const Lamp &other) { tell(0x454930, this, &other); }
    float &part(uint32_t colour, uint32_t which) { return *(float *)((uint8_t *)this + COLOURS + colour * EACH + which * 4); }
    template <class F> void each_part(F f) {
        for (uint32_t colour = 3; colour--;)
            for (uint32_t which = 0; which < 3; which++) f(colour, part(colour, which));
    }
};
struct Device {
    void *it;
    void placed(uint32_t which, const void *matrix) const { ask(it, 0xb8, which, matrix); }
    void placed_nowhere() const { placed(0, (const void *)0x10f2fa0); }
    void lamp_read(Lamp &lamp) const { ask(it, 0x7c, &lamp, 0u); }
    void lit_by(const Lamp &lamp) const { ask(it, 0x88, 0u, &lamp); }
    void painted(void *picture, void *how) const { ask(it, 0xac, picture, how); }
    void shaded(void *shader, void *with) const { ask(it, 0xb0, shader, with); }
    static Device now() { return {at<void *>(0x13d0db8)}; }
};
// a way of painting made from pointers to its settings, as many as it has and then to nothing
template <class... S> void *way_to_paint(uint32_t maker, void *room, const S &...settings) {
    struct Settings { const void *each[16]; } all;
    uint8_t nothing;
    const void *const given[] = {&settings...};
    for (uint32_t i = 0; i < 16; i++) all.each[i] = i < sizeof...(S) ? given[i] : &nothing;
    return tell<void *>(maker, room, all);
}
struct Setting {   // a number a shader has by name: its kind, and where it is kept
    uint8_t *it;
    explicit Setting(const char *name) {
        const Text its_name(made_by(0xbcfb10, name));
        it = tell<uint8_t *>(0xbdf1a0, at<void *>(0x13d0e04), &its_name.block);
    }
    static void set(void *which, uint32_t kind, const void *to) { tell(0x4377e0, which, kind, to); }
    void set(int32_t to) const { set(it, 0x1d, &to); }
    uint32_t size() const {
        const uint8_t kind = it[8], many = it[9];
        const uint32_t each = at(0x10f2ba8 + kind * 4);
        return !many ? each : many == 1 ? 0x10 : many > 0x7f ? (many - 0x7f) * each + 4 : 0;
    }
    void restored(int32_t value) const { __builtin_memcpy(field<uint8_t *>(*(void **)it, 0x14) + field<uint16_t>(it, 0xa), &value, size()); }
};
void *first_frame(uint8_t *picture) {   // of a picture that may have several
    void **const frame = field<uint16_t>(picture, 0x30) ? *field<void ***>(picture, 0x34) : nullptr;
    return *(void **)*frame;
}

// a picture by its name, let go again
struct NamedPicture {
    uint32_t room[2];
    uint8_t *it;
    uint32_t room_too[13];
    explicit NamedPicture(const char *name) { tell(0x403f30, this, name, 0x13113f8u, 1u); }
    NamedPicture(const NamedPicture &) = delete;
    ~NamedPicture() { of(0xbd1880, this); }
};

struct Piece {   // of a shape's mesh
    enum : uint32_t { HAS_COLOURS = 0x1000, IS_ADVERT = 0x8000 };
    uint32_t unknown[3];
    int32_t sides;   // (1, 2: which of its sides are seen)
    uint32_t flags, paint;
};
struct Pieces { int32_t many; Piece **each; };
struct Shape {
    enum Kind : int32_t { MESH = 0, SKINNED = 3, BILLBOARD = 4 };
    int32_t kind;
    uint32_t unknown;
    uint8_t *mesh;   // {+0x24 its pieces}
    uint32_t unknown_too[2];
    uint8_t *skinned;   // {+0x38 the pieces that do not bend, +0x44 those that do}
    uint32_t unknown_last[2];
    float width, height, left, top, right, bottom;
    const Pieces &mesh_pieces() const { return field<Pieces>(mesh, 0x24); }
    const Pieces &stiff() const { return field<Pieces>(skinned, 0x38); }
    const Pieces &bending() const { return field<Pieces>(skinned, 0x44); }
};
struct Shown {   // one of the shapes, and how it is shown
    uint8_t is_there;
    Shape *shape;
    uint32_t unknown[6];
    Matrix place;
    uint32_t colour;
    uint8_t is_shown, has_common_colour, has_no_shadow;
    int32_t pose;
    void ***pictures;   // (one for each piece, or none)
    uint32_t unknown_next;
    int32_t advert;
    uint32_t unknown_last[2];
};
static_assert(sizeof(Shown) == 0x80);
struct Square { int32_t x; uint8_t y; uint32_t colour; };
struct Corner { float x, y, z; uint32_t colour; };

void *shown_picture(void *picture) { return tell<void *>(0x465860, picture); }
void *own_picture(void *const *whose) { return tell<void *>(0xcc1c60, *whose); }

struct Planned {
    uint32_t unknown[3];
    Shown *shapes;
    uint32_t unknown_too;
    int32_t is_any, many;
    uint32_t unknown_next[7];
    void *shadow_shader;
    Square *squares;
    uint32_t unknown_last;
    int32_t squares_many;
    void *square_shader;
    uint32_t unknown_more, common_colour;

    // the water's height above the squares where the pointer is, when there is some
    static bool is_wet(float &height) {
        bool is = false;
        height = 0;
        void **const pointed = at<void **>(0x1342708);
        if (!pointed || !*pointed || !field<uint8_t>(*pointed, 0xa4)) return false;
        void *const area = tell<void *>(0xa1f810, pointed);
        uint8_t *const bounds = field<uint8_t *>(area, 0x84) ? field<uint8_t *>(field<uint8_t *>(area, 0x84), 8) : nullptr;
        if (!bounds) return false;
        const int32_t left = field<int32_t>(bounds, 0x48), top = field<int32_t>(bounds, 0x4c);
        if (left <= -1 || top <= -1) return false;
        int32_t right = tell<int32_t>(0x4eeef0, area), bottom = tell<int32_t>(0x4eef10, area);
        if (right == -1) right = left;
        if (bottom == -1) bottom = left;   // (the game's own slip: not the top)
        for (int32_t x = left; x <= right; x++)
            for (int32_t y = top; y <= bottom; y++) {
                uint8_t *&water = at<uint8_t *>(0x133a270);
                if (!water) {
                    if (void *const room = memory(0x178)) tell(0x947720, room, 0u, 0u, 0u);
                    if (!(water[0x2c] & 1)) of(0x800860, water);
                }
                uint32_t which;
                float level;
                if (!tell<uint8_t>(0x93da00, water, x, y, &which, &level)) continue;
                is = true;
                height = level + 0.2f;
            }
        return is;
    }
    void squares_drawn(const Device &device, void *grid) {
        if (squares_many <= 0) return;
        const uint32_t corners = squares_many * 4, numbers = squares_many * 6;
        void *const vertices = card_vertices(corners, 0x201);
        Corner *const corner = card_opened<Corner>(vertices, corners);
        if (corner) {
            struct { float x, y, z, unknown; } of_square[4];
            for (auto &each : of_square) each.unknown = 3.4028234663852886e38f;
            Corner *next = corner;
            for (int32_t i = 0; i < squares_many; i++) {
                float height;
                const bool wet = is_wet(height);
                ask(grid, 0x2c, of_square, squares[i].x & 0xff, (uint32_t)squares[i].y);
                for (const auto &each : of_square) *next++ = {each.x, wet ? height : each.y, each.z, squares[i].colour};
            }
            card_closed(vertices);
        }
        void *const triangles = card_numbers(numbers);
        uint16_t *const number = card_opened<uint16_t>(triangles, numbers);
        if (number) {
            static const uint8_t OF_SQUARE[6] = {0, 2, 1, 1, 2, 3};
            for (int32_t i = 0; i < squares_many; i++)
                for (uint32_t k = 0; k < 6; k++) number[i * 6 + k] = (uint16_t)(i * 4 + OF_SQUARE[k]);
            card_closed(triangles);
        }
        if (corner && number) {
            void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, triangles, numbers, 0, 0, 0, 0, 0, 0);
            device.shaded(square_shader, at<void *>(0x13d0e34));
            ask(Device::now().it, 0x44, drawn);
            if (!--field<uint16_t>(drawn, 4)) ask(drawn, 4);
        }
        card_dropped(vertices);
        card_dropped(triangles);
        squares_many = 0;
    }
};

// drawing one shape
struct Showing {
    const Planned &all;
    const Shown &shown;
    const Device device;
    const Lamp &daylight, &shadow;
    void *const horizon;
    uint32_t colour;
    Matrix paint_place;   // (an advert that moves has its own)

    void *advert() const {
        uint8_t *const adverts = at<uint8_t *>(0x1106e38);
        const int32_t which = shown.advert;
        return shown_picture(which >= 0 && which < field<int32_t>(adverts, 0x18) ? field<void **>(adverts, 0x14)[which] : field<void *>(adverts, 0x1c));
    }
    void paint_placed() {
        paint_place = at<Matrix>(0x10f2fa0);
        if (shown.advert == -1) return;
        void *const thing = tell<void *>(0x463530, at<void *>(0x1106e38), shown.advert, 0u);
        if (!thing) return;
        void *const as_handle[4] = {nullptr, nullptr, nullptr, thing};   // (looked up from a handle elsewhere)
        uint8_t *const part = (uint8_t *)find_interface((uint8_t *)as_handle, (const int32_t *)0x1103b60);
        if (part) paint_place = *ask<const Matrix *>(part, 0);
    }
    void *picture_of(const Piece &piece, void *const *whose) const {
        if (whose) return own_picture(whose);
        if (piece.flags & Piece::HAS_COLOURS) {
            void *found;
            of(0x42d200, &found);
            tell(0x42dd30, at<void *>(0x1103be0), &found, piece.flags);
            return found;
        }
        return piece.flags & Piece::IS_ADVERT ? advert() : nullptr;
    }
    void painted(void *picture, const Piece &piece) const {
        const uint32_t yes = 1;
        uint32_t room[8];
        const Device now = Device::now();
        now.painted(picture, way_to_paint(0x5bab50, room, piece.paint, yes, yes, colour));
    }
    void painted_as_advert() const {
        const Device now = Device::now();
        now.painted(advert(), at<void *>(0x13d0e34));
    }
    void shadowed(void *picture, const Piece &piece) const {
        void *const frame = first_frame((uint8_t *)picture);
        const uint32_t solid = colour | 0xff000000, is_first = piece.sides == 1, is_second = piece.sides == 2;
        uint32_t room[8];
        device.shaded(all.shadow_shader, way_to_paint(0x87c6b0, room, frame, horizon, piece.paint, solid, is_second, is_first));
    }
    static void shown_shadowed(Piece *piece) { of(0xccbbf0, piece); }

    void mesh() const {
        const Shape &shape = *shown.shape;
        void *const drawn = tell<void *>(0xcec560, ((void *(__cdecl *)())0xcec500)(), shape.mesh, 0u, &paint_place);
        const Matrix place = shown.place;
        Device::now().placed(0, &place);
        for (int32_t i = 0; i < shape.mesh_pieces().many; i++) {
            const Piece &piece = *shape.mesh_pieces().each[i];
            void *const picture = picture_of(piece, shown.pictures[i]);
            if (!picture) continue;
            painted(picture, piece);
            tell(0xceff50, drawn, &place, i);
        }
        if (shown.has_no_shadow) return;
        device.lit_by(shadow);
        for (int32_t i = 0; i < shape.mesh_pieces().many; i++) {
            Piece &piece = *shape.mesh_pieces().each[i];
            void *const picture = picture_of(piece, shown.pictures[i]);
            if (!picture) continue;
            shadowed(picture, piece);
            shown_shadowed(&piece);
        }
        device.lit_by(daylight);
    }
    void stiff_shown(Piece *piece, int32_t which) const {
        if (shown.pose < 0) of(0xccc250, piece);
        else ((void(__fastcall *)(void *, int32_t))0xccc5d0)(tell<void *>(0x40c380, at<void *>(0x10ffa14), shown.pose), which);
    }
    void skinned_shadowed(const Piece &piece, void *const *whose) const {
        void *picture = own_picture(whose);
        if (piece.flags & Piece::IS_ADVERT) picture = advert();
        shadowed(picture, piece);
    }
    void skinned() const {
        const Shape &shape = *shown.shape;
        void *const drawn = tell<void *>(0xcec090, ((void *(__cdecl *)())0xcec500)(), shape.bending().each, shape.bending().many, 0u, &paint_place);
        const Matrix place = shown.place;
        Device::now().placed(0, &place);
        int32_t of_all = 0;   // (the pictures: first of those that bend)
        for (int32_t i = 0; i < shape.bending().many; i++, of_all++) {
            const Piece &piece = *shape.bending().each[i];
            void *const *const whose = shown.pictures[of_all];
            if (whose) painted(own_picture(whose), piece);
            if (piece.flags & Piece::IS_ADVERT) painted_as_advert();
            else if (!whose) continue;
            tell(0xceff50, drawn, &place, i);
        }
        if (shown.pose >= 0) {
            Device::now().placed_nowhere();
            tell(0x40c300, at<void *>(0x10ffa14), shown.pose);
        }
        for (int32_t i = 0; i < shape.stiff().many; i++, of_all++) {
            Piece *const piece = shape.stiff().each[i];
            void *const *const whose = shown.pictures[of_all];
            if (!whose) continue;
            painted(own_picture(whose), *piece);
            if (piece->flags & Piece::IS_ADVERT) painted_as_advert();
            stiff_shown(piece, i);
        }
        Device::now().placed(0, &place);
        if (shown.has_no_shadow) return;
        device.lit_by(shadow);
        of_all = 0;
        for (int32_t i = 0; i < shape.bending().many; i++, of_all++) {
            Piece *const piece = shape.bending().each[i];
            if (!shown.pictures[of_all]) continue;
            skinned_shadowed(*piece, shown.pictures[of_all]);
            shown_shadowed(piece);
        }
        if (shown.pose >= 0) Device::now().placed_nowhere();
        for (int32_t i = 0; i < shape.stiff().many; i++, of_all++) {
            Piece *const piece = shape.stiff().each[i];
            if (!shown.pictures[of_all]) continue;
            skinned_shadowed(*piece, shown.pictures[of_all]);
            stiff_shown(piece, i);
        }
        device.lit_by(daylight);
    }
    void billboard() const {
        const Shape &shape = *shown.shape;
        const float where[3] = {shown.place.m[12], shown.place.m[13], shown.place.m[14]};
        const uint32_t light = tell<uint32_t>(0x9fbf10, ((void *(__cdecl *)())0x425920)()), yes = 1;
        Matrix lit;
        tell(0x8bdf80, the_ground(), &lit);
        Setting::set(field<void *>(at<void *>(0x1103c58), 0x310), 0x1c, &lit);
        const Device now = Device::now();
        void *const picture = own_picture(*shown.pictures);
        uint32_t room[8];
        now.painted(picture, way_to_paint(0x87c800, room, light, yes));
        const float up[3] = {0, 1, 0}, of_picture[4] = {shape.left, shape.right, shape.top, shape.bottom};
        tell(0x4093d0, at<void *>(0x10ff9c4), where, shape.width, shape.height, colour, up, of_picture);
    }
};
void view_nearer(float by) {   // (what is drawn so is not lost in the ground)
    at<uint8_t>(0x1400304) |= 1;
    at<float>(0x14002fc) = by;
    of(0xcd75c0, (void *)0x1400160);
}
void __fastcall planned_drawn(Planned *self, void *, uint8_t with_squares) {
    g_repeats_w++;
    const Device device = Device::now();
    view_nearer(0.01f);
    device.placed(2, (const void *)0x1400240);
    Device::now().placed_nowhere();
    of(0x9fcaf0, ((void *(__cdecl *)())0x425920)());
    Lamp daylight;
    device.lamp_read(daylight);
    daylight.each_part([](uint32_t, float &part) { part += part; });
    device.lit_by(daylight);
    Lamp shadow(daylight);
    shadow.each_part([](uint32_t colour, float &part) { part = colour == 2 ? 1.0f : 0.0f; });
    void *const grid = the_ground();
    if (with_squares) self->squares_drawn(device, grid);
    if (self->is_any > 0) {
        const NamedPicture horizon("ShadowMapHorizon");
        void *const horizon_frame = first_frame(horizon.it);
        const Matrix turned = {{0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1}};
        Setting::set(field<void *>(at<void *>(0x1103c58), 0x318), 0x1c, &turned);
        const Setting least("AlphaRefSI"), least_low("AlphaRefSILow"), least_billboard("AlphaRefBillboard");
        const int32_t LEAST = 0xd0, LEAST_LOW = 0x64, LEAST_BILLBOARD = 0x80;
        for (int32_t i = 0; i < self->many; i++) {
            const Shown &shown = self->shapes[i];
            if (!shown.is_there || !shown.is_shown) continue;
            Showing showing = {*self, shown, device, daylight, shadow, horizon_frame};
            showing.paint_placed();
            showing.colour = shown.has_common_colour ? self->common_colour : shown.colour;
            const float solid = (float)(showing.colour >> 24);
            const auto as_solid = [solid](int32_t least) { return whole((Exact)least * solid * (1 / 255.0f)); };   // (what is less solid is left out)
            least.set(as_solid(LEAST));
            least_low.set(as_solid(LEAST_LOW));
            const int32_t kind = shown.shape->kind;
            if (kind == Shape::MESH) showing.mesh();
            else if (kind == Shape::SKINNED) showing.skinned();
            else if (kind == Shape::BILLBOARD && *shown.pictures) {
                least_billboard.set(as_solid(LEAST_BILLBOARD));
                showing.billboard();
            }
        }
        least_billboard.restored(LEAST_BILLBOARD);
        least.restored(LEAST);
        least_low.restored(LEAST_LOW);
    }
    const Device last = Device::now();
    view_nearer(0);
    last.placed(2, (const void *)0x1400240);
}

// ---- a piece of scenery made ready from its model ----------------------------------------------------------------------------------
// The model's bones say by their names what else is there: lights (lightstart%d to lightend%d with a radius, their colours as
// r%dg%db%d or by which of the park's flexible colours), and water where it is touched (trails, wakes, jets from start to end).
struct Colour { float red, green, blue, solid; };
struct Bone {   // where one is, and what kind of place that is
    void *place;
    uint8_t kind, unknown[3];
};
template <class T> struct Several {   // (the game's: room made for exactly as many)
    T *each;
    int32_t many;
    T &one_more(uint32_t made_longer) {
        const int32_t which = many;
        tell(made_longer, this, which + 1);
        return each[which];
    }
};
struct LightColour {
    Bone bone;
    uint32_t flexible;   // (none, or 1 more than which)
    Colour colour;
};
struct Light {
    enum Quality : uint32_t { SIMPLE, MEDIUM, NO_BEAM = 3, FULL };
    void *place;
    uint8_t kind, has_no_end, unknown[2];
    uint32_t flexible;
    Colour colour;
    float radius;
    Bone end;
    Several<LightColour> colours;
    int32_t shown;
    uint8_t is_still, unknown_too[3];
    uint32_t quality, flicker;
    uint32_t phase;
    float strength;
    Bone &start() { return *(Bone *)this; }
};
static_assert(sizeof(LightColour) == 0x1c && sizeof(Light) == 0x48);
struct Trail { Bone bone; uint32_t since; };
struct Jet {
    Bone start, end;
    int32_t kind;
    float strength;
    int32_t shown[2];
};

// a bone's name, in small letters
struct BoneName : Text {
    using Text::Text;
    int32_t find(char letter, int32_t from) { return tell<int32_t>(0xbced70, &block, (uint32_t)letter, from); }
    int32_t find(const char *words, int32_t from) { return tell<int32_t>(0xbd0960, &block, words, from); }
    void made_small() {
        for (uint32_t i = 0; i < block->length; i++) {
            uint16_t *const to = &own_letter(block, i);
            *to = ((uint16_t(__cdecl *)(uint32_t))0xdde005)(own_letter(block, i));
        }
    }
    int32_t digits_end(int32_t from) {
        while (own_letter(block, from) >= '0' && own_letter(block, from) <= '9') from++;
        return from;
    }
};
struct PartOfName : Text {
    PartOfName(const Block &whole, uint32_t from, int32_t count) { part_of_text(whole, &block, from, count); }
    int32_t number() { return ((int32_t(__cdecl *)(const char *))0xdde5eb)(letters_of(block)); }
};

struct Prepared {
    struct Model {
        enum : uint32_t { IS_PLAIN = 2, ANY_TURN = 4 };
        struct Mesh { enum : uint32_t { WRONG = 2, MOVES = 3, FLAT = 4 }; uint32_t kind; const char *name; uint32_t unknown[13]; int32_t moves; };
        uint32_t flags;
        float height, least, most, varies;
        int32_t many;
        Mesh **meshes;
    };
    struct Moving { int32_t which, part; float length; uint8_t is_started, unknown, is_off; };
    struct Node { Node *next, *previous; Moving *what; };
    uint8_t *it;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(it, at); }
    Model &model() const { return *its<Model *>(0xc); }
    enum : uint32_t { IS_PLACED = 8, HAS_MOVING = 0x10, IS_FLAT = 0x40 };
    uint32_t placed() const { return its(0x14) >> 3 & 1; }

    int32_t bone_named(const Text &name, uint32_t which = 0) const { return ask<int32_t>(it, 4, &name.block, which); }
    Block name_of(int32_t bone) const {
        const char *const letters = tell<const char *>(0x862480, it, bone);
        return letters ? wide_text(letters) : no_wide_text();
    }
    void bone_kept(int32_t bone, Bone &to) const {
        void *const place = tell<void *>(0x8619e0, it, bone, &to.kind);
        to.place = place;
    }
    template <class F> void each_moving(F f) const {
        for (Node *node = *its<Node **>(0xf4); node && node->next; node = node->next) f(*node->what);
    }

    void lighting_found() const {
        bool is_flat = false, is_solid = false;
        for (int32_t i = 0; i < model().many; i++) {
            const uint32_t kind = model().meshes[i]->kind;
            (kind == Model::Mesh::FLAT ? is_flat : is_solid) = true;
            if (kind == Model::Mesh::MOVES) tell(0xce24d0, &model(), i);
        }
        if (is_flat && model().height > 0) its(0x14) |= IS_FLAT;
        if (!is_solid) return;
        const auto fireworks = [] { return field<void *>(((void *(__cdecl *)())0x425920)(), 0x78); };
        its(0x100) = tell(0x9f9da0, fireworks(), 1u, 2u, 1u, (uint32_t)is_solid, it + 4);
        struct Point { float x, y, z, unknown = 3.4028234663852886e38f; } least, most;
        if (placed()) {
            Point from, to;
            ((void(__fastcall *)(void *, Point *, Point *))0x864150)(&model(), &from, &to);
            ((void(__fastcall *)(Point *, Point *, void *, Point *, Point *))0x85d2f0)(&from, &to, it + 0x60, &least, &most);
        } else ((void(__fastcall *)(void *, Point *, Point *, void *))0x864620)(&model(), &least, &most, it + 0x60);
        tell(0x9fb360, fireworks(), its(0x100), &least, &most);
    }
    void varied() const {
        const Model &m = model();
        const float most = m.most, least = m.least;
        its<float>(0xac) = (float)(chance() * ((Exact)most - least) + least);
        if (m.flags & Model::ANY_TURN) its<float>(0xb0) = (float)(chance() * 6.2831854820251465f);
        const float varies = model().varies;
        its<float>(0xb4) = (float)((chance() - 0.5f) * varies + 1.0f);
        its<float>(0xf0) = (float)chance();
        // when its lights go on and off, a little apart from the others'
        void *const known = at<void *>(0x1106c54);
        const float now = field<float>(known ? known : ((void *(__cdecl *)())0x444090)(), 0x4c);
        const auto of_day = [](uint32_t hours) { return kept(((Exact(__thiscall *)(void *))hours)(at<void *>(0x1103b6c)) * (1 / 24.0f)); };
        const float dusk = of_day(0x4261e0);
        its<float>(0x130) = (float)((chance() - 0.5f) * 0.02500000037252903f + dusk);
        const float dawn = of_day(0x4261d0);
        const Exact until = chance() * 0.014999999664723873f + dawn;
        its<float>(0x134) = (float)until;
        its<uint8_t>(0x138) = now < until || now > its<float>(0x130);
        its(0x13c) = its(0x140) = 0;
    }
    void moving_list_cleared() const {
        struct List { Node first, last; };
        List *&list = its<List *>(0xf4);
        if (!list) {
            list = (List *)memory(sizeof(List));
            if (list) list->first = {&list->last, nullptr, nullptr}, list->last = {nullptr, &list->first, nullptr};
            its<uint8_t>(0xf8) = 1;
            return;
        }
        each_moving([](Moving &moving) { moving.is_started = 0, moving.is_off = 0; });
    }
    void moving_begun(const void *place) const {
        if (model().many > 0) {
            Model::Mesh *const mesh = *model().meshes;
            if (mesh->kind == Model::Mesh::WRONG) __builtin_debugtrap();
            else if (mesh->kind == Model::Mesh::MOVES) {
                const uint32_t made = tell(0x40d840, at<void *>(0x10ffa14), place, its(0xac), mesh, it + 0x30, its(0x48), it, placed());
                its(0x18) = made;
                each_moving([made](Moving &moving) {
                    if (moving.is_off || moving.which < 0) return;
                    moving.length = (float)tell<Exact>(0x40d010, at<void *>(0x10ffa14), made, moving.which, moving.part);
                    moving.is_started = 1;
                });
                tell(0x40c2b0, at<void *>(0x10ffa14), its(0x18));
                its(0x14) |= HAS_MOVING;
            }
        }
        of(0x869bf0, it);
        uint32_t moving = 0;
        each_moving([&moving](Moving &) { moving++; });
        if (!moving && (*model().meshes)->moves > 0) tell(0x869890, it, 0u, 1u);
        else each_moving([this](Moving &each) { if (each.which >= 0) tell(0x8603c0, it, &each); });
    }
    void shown(const void *place) const {
        void *const drawn = field<void *>(at<void *>(0x12f018c), 0xbc);
        uint32_t lit_by = 0, lit_how = 0;
        if (its<int32_t>(0x100) != -1) {
            void *&all = at<void *>(0x1341d48);
            if (!all) {
                void *const room = memory(0xa0);
                all = room ? tell<void *>(0x9fe5a0, room, 0u) : nullptr;
            }
            uint8_t *const its_own = field<uint8_t *>(field<void *>(all, 0x78), 0x10) + its(0x100) * 0x90;
            lit_by = field(its_own, 0x10), lit_how = field(its_own, 0x14);
        }
        const uint32_t casts_shadow = at(0x13d3184) != 1 && model().height > 0.01f && at(0x10edc30);
        its(0x28) = tell(0x89fef0, drawn, it, &model(), its(0x10), place, it + 0x30, its(0x48), lit_by, lit_how, its(0xac), its(0x18), its(0x1c), its(0x20), its(0x24), its(0x144), its(0x14c), its(0x148), casts_shadow, placed());
    }

    // a light's colour from its name: one of the park's flexible ones, or its own
    void colour_read(BoneName &name, int32_t from, uint32_t &flexible, Colour &colour) const {
        const int32_t flexi = name.find("flexi", from);
        if (flexi != -1) {
            const uint32_t which = own_letter(name.block, flexi + 5) - '0';
            if (which < 3) flexible = which + 1, its(0x10c) |= 1 << which;
            return;
        }
        flexible = 0;
        int32_t red = name.find('r', from), green = name.find('g', from), blue = name.find('b', from);
        if (red == -1 || green == -1 || blue == -1) return;
        red++;
        const int32_t red_end = name.digits_end(red);
        green++;
        const int32_t green_end = name.digits_end(green);
        blue++;
        const int32_t blue_end = name.digits_end(blue);
        PartOfName reds(name.block, red, red_end - red), greens(name.block, green, green_end - green), blues(name.block, blue, blue_end - blue);
        const auto part = [](PartOfName &of_name) { return (float)((Exact)of_name.number() * (1 / 255.0f)); };
        const float its_red = part(reds), its_green = part(greens), its_blue = part(blues);
        colour = {its_red, its_green, its_blue, 1};
    }
    void flicker_read(BoneName &name, int32_t line, Light &light) const {
        Text rest(no_wide_text());
        const int32_t next = name.find('_', line + 1);
        {
            const PartOfName kind(name.block, line + 1, next == -1 ? -1 : next - line - 1);
            text_shared(rest.block, kind.block);
        }
        for (uint32_t i = 0; i < 4; i++) {
            const char *known = at<const char *>(0x10f09fc + i * 4), *its_kind = letters_of(rest.block);   // (none, lamp, streetlamp, torch)
            while (*its_kind && *its_kind == *known) its_kind++, known++;
            if (*its_kind == *known) light.flicker = i, light.strength = 1;
        }
    }
    void radius_read(BoneName &name, int32_t line, const Text &end_name, Light &light) const {
        light.has_no_end = 1;
        if (line == -1) {
            Text of_model, text, longer, whole;
            of<Block *>(0xbdb590, &of_model.block, &model());
            joined(*joined(*joined(name.block, &text.block, " has no matching "), &longer.block, end_name.block), &whole.block, " or _radius");
            of(0x468450, &whole.block, &of_model.block);
        }
        const int32_t radius = name.find("radius", line);
        const int32_t colours = tell<int32_t>(0xbcef20, &name.block, (uint32_t)'_', radius - 2) + 1;
        colour_read(name, colours, light.flexible, light.colour);
        const int32_t from = radius + 6, end = name.digits_end(from);
        const bool is_small = (uint32_t)(end + 1) < name.block->length && own_letter(name.block, end) == 'c' && own_letter(name.block, end + 1) == 'm';
        PartOfName number(name.block, from, end - from);
        light.radius = (float)number.number();
        if (is_small) light.radius = (float)((Exact)light.radius * 0.01f);
    }
    void colours_read(const Text &colour_name, Light &light) const {
        uint32_t many = 0;
        for (int32_t bone; (bone = bone_named(colour_name, many)) != -1; many++) {
            LightColour &one = light.colours.one_more(0x863a60);
            bone_kept(bone, one.bone);
            one.colour = {1, 1, 1, 1};
            BoneName name(name_of(bone));
            const int32_t line = name.find('_', 0);
            if (line == -1) continue;
            name.made_small();
            colour_read(name, line, one.flexible, one.colour);
        }
        if (!light.is_still || (int32_t)many <= 1) return;
        char message[0x400];
        print(message, "Static light for '%s' has %d colour bones!", (*model().meshes)->name, many);
        const Text title(wide_text("Too Many Colour Bones")), said(wide_text(message));
        of(0x468450, &said.block, &title.block);
    }
    static Text numbered_name(uint32_t i, const char *name, const char *short_name) {
        char letters[0x80];
        print(letters, i > 9 ? name : short_name, i);
        return Text(wide_text(letters));
    }
    void lights(bool only_cheap) const {
        const uint32_t first_kind = (*model().meshes)->kind;
        Several<Light> &all = its<Several<Light>>(0x104);
        for (uint32_t i = 1;; i++) {
            char letters[3][0x100];
            print(letters[0], i > 9 ? "lightstart%d" : "lightstart0%d", i);
            print(letters[1], i > 9 ? "lightend%d" : "lightend0%d", i);
            print(letters[2], i > 9 ? "lightcolour%d" : "lightcolour0%d", i);
            const Text start(wide_text(letters[0]));
            Text end(wide_text(letters[1]));
            const Text colour(wide_text(letters[2]));
            const int32_t bone = bone_named(start);
            if (bone == -1) return;
            BoneName name(name_of(bone));
            name.made_small();
            const int32_t own_name = tell<int32_t>(0xbcee60, &name.block, &start.block, 0u);
            const auto is_said = [&](const char *word) {
                const int32_t where = name.find(word, 0);
                return where != -1 && where < own_name;
            };
            uint32_t quality = Light::FULL;
            if (is_said("simple")) quality = Light::SIMPLE;
            else if (is_said("medium")) quality = Light::MEDIUM;
            else {
                if (is_said("nb")) quality = Light::NO_BEAM;
                if (only_cheap) continue;
            }
            const int32_t which = all.many;
            Light &light = all.one_more(0x869fc0);
            bone_kept(bone, light.start());
            light.has_no_end = 0, light.shown = -1, light.is_still = first_kind != Model::Mesh::WRONG && first_kind != Model::Mesh::MOVES;
            light.quality = quality, light.flicker = 0, light.phase = 0, light.strength = 0;
            const int32_t line = name.find('_', 0);
            if (line != -1) flicker_read(name, line, light);
            const int32_t end_bone = bone_named(end);
            if (end_bone == -1) radius_read(name, line, end, light);
            else {
                const char *const letters_there = tell<const char *>(0x862480, it, end_bone);
                let_go(end.handed_over());
                end.block = letters_there ? wide_text(letters_there) : no_wide_text();
                bone_kept(end_bone, light.end);
                colours_read(colour, light);
            }
            tell(0x8625d0, it, which);
        }
    }
    void water() const {
        for (uint32_t i = 1; model().many > 0; i++) {
            const Text name = numbered_name(i, "watertrail%d", "watertrail0%d");
            const int32_t bone = bone_named(name);
            if (bone == -1) break;
            Trail &trail = its<Several<Trail>>(0x110).one_more(0x860cf0);
            bone_kept(bone, trail.bone);
            trail.since = 0;
        }
        for (uint32_t i = 1; model().many > 0; i++) {
            const Text name = numbered_name(i, "waterwake%d", "waterwake0%d");
            const int32_t bone = bone_named(name);
            if (bone == -1) break;
            Several<Bone> &wakes = its<Several<Bone>>(0x128);
            if (wakes.many <= (int32_t)i - 1) tell(0x860e60, &wakes, i);
            bone_kept(bone, wakes.each[i - 1]);
        }
        for (uint32_t i = 1; model().many > 0; i++)
            if (!jet_read(i)) break;
    }
    bool jet_read(uint32_t i) const {
        char letters[2][0x80];
        print(letters[0], i > 9 ? "waterstart%d" : "waterstart0%d", i);
        print(letters[1], i > 9 ? "waterend%d" : "waterend0%d", i);
        BoneName start(wide_text(letters[0]));
        Text end(wide_text(letters[1]));
        const auto renamed = [this](Text &name, int32_t bone) {
            const char *const now = tell<const char *>(0x862480, it, bone);
            let_go(name.handed_over());
            name.block = now ? wide_text(now) : no_wide_text();
        };
        const int32_t bone = bone_named(start);
        if (bone == -1) return false;
        renamed(start, bone);
        const int32_t end_bone = bone_named(end);
        renamed(end, end_bone);
        const int32_t line = start.find('_', 0);
        if (line == -1) return true;
        BoneName rest;
        part_of_text(start.block, &rest.block, line + 1, -1);
        const int32_t next = rest.find('_', 0);
        if (next == -1) return true;
        const PartOfName kind(rest.block, 0, next);
        PartOfName number(rest.block, next + 1, -1);
        int32_t which = -1;
        for (uint32_t k = 0; k < 3; k++)
            if (!tell(0xbce970, (void *)&kind.block, 0x1310e88 + k * 4)) which = k;
        const float strength = number.block->length ? (float)((Exact)number.number() * 0.0010000000474974513f) : 0;
        if (which == -1) return true;
        Jet &jet = its<Several<Jet>>(0x118).one_more(0x860db0);
        bone_kept(bone, jet.start);
        bone_kept(end_bone, jet.end);
        jet.kind = which, jet.strength = strength, jet.shown[0] = jet.shown[1] = -1;
        return true;
    }
};
void __fastcall scenery_prepared(uint8_t *self, void *, uint8_t only_cheap_lights) {
    g_repeats_w++;
    const Prepared scenery = {self};
    for (uint32_t i = 0; i < 4; i++) field<int32_t>(self, 0x18 + i * 4) = -1;
    scenery.lighting_found();
    scenery.varied();
    scenery.moving_list_cleared();
    Matrix place;
    tell(0x860790, self, &place);
    scenery.moving_begun(&place);
    if (of<uint8_t>(0x8606e0, self)) {
        const Text none(wide_text(""));
        field(self, 0x144) = tell(0x499e40, at<void *>(0x12f46a4), &none.block);
    }
    of(0x867ec0, self);
    if (!field(self, 0x4c) && field<int32_t>(self, 0x28) < 0) scenery.shown(&place);
    if (scenery.model().many > 0) scenery.lights(only_cheap_lights != 0);
    scenery.water();
    if (!(scenery.model().flags & Prepared::Model::IS_PLAIN)) of(0x8656e0, self);
    float least[4], most[4];
    struct { void *each; uint32_t many; } sides = {};
    tell(0x863140, self, least, most, &sides);
    if (sides.each) ((void(__cdecl *)(void *))0xbce010)(sides.each);
}

// ---- a shape's box and its flat sides ----------------------------------------------------------------------------------------------
// Worked out once from the pieces of its first mesh that are marked for it: how far their corners reach, and which ways their
// triangles face (none that is nearly another's).
struct Point { float x, y, z; };
struct Facing : Point { float unknown; };
struct Facings {
    Facing *each;
    int32_t many;
    void made_for(int32_t count) { tell(0x7e5350, this, count); }
};
struct Boxed {
    uint32_t unknown[3];
    Prepared::Model *model;
    uint32_t unknown_too, flags;
    uint8_t unknown_next[0x160 - 0x18];
    Facing least, most;
    Facings sides;
    uint8_t is_known;

    enum : uint32_t { HAS_BOX = 0x100 };
    struct Marked {   // a piece of a mesh, its corners and its triangles of them
        enum : uint32_t { FOR_THE_BOX = 0x8000 };
        uint32_t unknown[4], flags, unknown_too;
        int32_t corners_many, numbers_many;
        uint8_t *corners;
        void *numbers;
    };
    struct AllMarked { int32_t many; Marked **each; };

    void reaches(const Point &at, bool &has_any) {
        if (has_any) {
            const auto nearest = [](float now, float to) { return now > to ? to : now; };
            const auto furthest = [](float now, float to) { return now < to ? to : now; };
            least.x = nearest(least.x, at.x), least.y = nearest(least.y, at.y), least.z = nearest(least.z, at.z);
            most.x = furthest(most.x, at.x), most.y = furthest(most.y, at.y), most.z = furthest(most.z, at.z);
        } else (Point &)least = (Point &)most = at;
        flags |= HAS_BOX;
        has_any = true;
    }
    template <int ORDER> void faces(const Point &a, const Point &b, const Point &c) {
        const float along_x = kept((Exact)c.x - b.x), along_y = kept((Exact)c.y - b.y), along_z = kept((Exact)c.z - b.z), to_x = kept((Exact)a.x - b.x);
        const Exact to_y = (Exact)a.y - b.y, to_z = (Exact)a.z - b.z;
        const float across_x = kept(to_y * along_z - to_z * along_y), across_y = kept(to_z * along_x - (Exact)along_z * to_x);
        const Exact across_z = (Exact)along_y * to_x - to_y * along_x, length = root(squared<ORDER>(across_x, across_y, across_z));
        Point way = {0, 0, 1};
        if (length != 0) {
            const Exact scale = 1.0f / length;
            way.x = kept(across_x * scale), way.y = kept(across_y * scale), way.z = kept(across_z * scale);
        }
        for (int32_t i = 0; i < sides.many; i++) {
            const Facing &known = sides.each[i];
            if (summed<210>((Exact)way.x * known.x, (Exact)way.y * known.y, (Exact)way.z * known.z) > 0.8999999761581421f) return;
        }
        tell(0x417a20, &sides, sides.many + 1);
        (Point &)sides.each[sides.many - 1] = way;
    }
    template <class Number, int ORDER> void looked_over(const AllMarked &all, uint32_t corner_size, bool &has_any) {
        const int32_t many = all.many;
        for (int32_t i = 0; i < many; i++) {
            const Marked &piece = *all.each[i];
            if (!(piece.flags & Marked::FOR_THE_BOX)) continue;
            const auto corner = [&](int32_t which) -> const Point & { return *(const Point *)(piece.corners + which * corner_size); };
            for (int32_t k = 0; k < piece.corners_many; k++) reaches(corner(k), has_any);
            const Number *const numbers = (const Number *)piece.numbers;
            for (int32_t k = 0; k < piece.numbers_many; k += 3) faces<ORDER>(corner(numbers[k]), corner(numbers[k + 1]), corner(numbers[k + 2]));
        }
    }
};
void __fastcall box_known(Boxed *self, void *, Point *least, Point *most, Facings *sides) {
    g_repeats_w++;
    if (!self->is_known) {
        self->is_known = 1;
        const Point nowhere = {};
        (Point &)self->least = (Point &)self->most = nowhere;
        self->sides.made_for(0);
        Prepared::Model::Mesh *const mesh = *self->model->meshes;
        bool has_any = false;
        if (mesh->kind == 0 || mesh->kind == Prepared::Model::Mesh::MOVES) {
            if (uint8_t *const plain = field<uint8_t *>(mesh, 8)) self->looked_over<uint32_t, 21>(field<Boxed::AllMarked>(plain, 0x24), 0x24, has_any);
            if (uint8_t *const bending = field<uint8_t *>(mesh, 0x14)) self->looked_over<uint16_t, 210>(field<Boxed::AllMarked>(bending, 0x38), 0x2c, has_any);
        }
    }
    *least = self->least;
    *most = self->most;
    sides->made_for(self->sides.many);
    for (int32_t i = 0; i < self->sides.many; i++) (Point &)sides->each[i] = self->sides.each[i];
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x87cf90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc0, 0x38, 0xe6, 0x00, 0x64};
REWRITE("RepeatsW::PlannedDrawn", 0x87cf90, first_0x87cf90, (&planned_drawn), &g_repeats_w);
static const uint8_t first_0x86a430[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x26, 0x22, 0xe6, 0x00, 0x64};
REWRITE("RepeatsW::SceneryPrepared", 0x86a430, first_0x86a430, (&scenery_prepared), &g_repeats_w);
static const uint8_t first_0x863140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsW::BoxKnown", 0x863140, first_0x863140, (&box_known), &g_repeats_w);
