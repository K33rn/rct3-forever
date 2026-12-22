// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): pieces of a model put into the
// card's memory together, triangles put in order from three sides, files' places looked for by their folders, a guest followed.
#include "card_buffers.h"
#include "exact_math.h"
#include "game_text.h"

namespace {

volatile long g_near_twins_f;

// ---- pieces moved to where they are and shown as one mesh --------------------------------------------------------------------
struct ModelVertex { float at[3], normal[3]; uint32_t colour; float u, v; };
struct Model { uint32_t words[4]; uint32_t how; uint32_t word14; int32_t vertex_count, number_count; const ModelVertex *vertices; const uint32_t *numbers; };
static_assert(sizeof(ModelVertex) == 0x24, "as the card has it");
using Matrix = const float (*)[4];

// NORMAL: the orders in which its three sums are added (exact_math.h)
template <int X, int Y, int Z> struct Order {
    static void turn(const ModelVertex &from, Matrix m, ModelVertex &to) {
        const auto axis = [&](int i, int c) { return (Exact)from.normal[i] * m[i][c]; };
        const Exact none = 0.0f;
        const float x = kept(summed<X>(axis(0, 0), axis(1, 0), axis(2, 0)) + m[3][0] * none), y = kept(summed<Y>(axis(0, 1), axis(1, 1), axis(2, 1)) + m[3][1] * none),
                    z = kept(summed<Z>(axis(0, 2), axis(1, 2), axis(2, 2)) + m[3][2] * none);
        to.normal[0] = x, to.normal[1] = y, to.normal[2] = z;
    }
};
// where the vertex comes to; how far along the third axis is given before it is rounded
Exact vertex_moved(const ModelVertex &from, Matrix m, ModelVertex &to) {
    const auto along = [&](int c) { return (((Exact)from.at[2] * m[2][c] + (Exact)from.at[1] * m[1][c]) + (Exact)from.at[0] * m[0][c]) + m[3][c]; };
    const Exact z = along(2);
    to.at[0] = kept(along(0)), to.at[1] = kept(along(1)), to.at[2] = kept(z);
    return z;
}
uint32_t opaque_bits(float opaque) {   // (never quite all)
    const uint32_t level = opaque <= 0.0f ? 0 : opaque >= 1.0f ? 0xfe : (uint32_t)whole((Exact)opaque * 254.0f);
    return level << 24;
}
// the numbers of each model's triangles, after those of the models before
template <class MODEL_OF> bool numbers_copied(void *numbers, uint32_t count, const int32_t &pieces, MODEL_OF model_of) {
    uint16_t *to = card_opened<uint16_t>(numbers, count);
    if (!to) return false;
    uint16_t before = 0;
    for (int32_t i = 0; i < pieces; i++) {
        const Model *const model = model_of(i);
        for (int32_t k = 0; k < model->number_count; k++) *to++ = (uint16_t)(model->numbers[k] + before);
        before = (uint16_t)(before + model->vertex_count);
    }
    card_closed(numbers);
    return true;
}

struct Piece { uint8_t before[0x20]; float where[4][4]; uint8_t between[0xc]; const Model *model; uint8_t more[0x1c]; float opaque; };
void drawn_from_both_sides(bool on) {   // (when the player's settings say so)
    if (field<uint8_t>(field<void *>(*(void **)0x12f018c, 0x24), 2)) ask(*(void **)0x13d0db8, 0xa4, 5u, on ? 2u : 3u);
}
template <uint32_t COUNTS> void __thiscall pieces_shown(uint8_t *self, Piece *const *pieces, int32_t count) {
    g_near_twins_f++;
    const uint32_t &vertex_count = field(self, COUNTS), &number_count = field(self, COUNTS + 4);
    drawn_from_both_sides(true);
    void *const vertices = card_vertices(vertex_count);
    ModelVertex *to = card_opened<ModelVertex>(vertices, vertex_count);
    const bool written = to;
    if (to) {
        for (int32_t i = 0; i < count; i++) {
            const Piece &piece = *pieces[i];
            const uint32_t colour = opaque_bits(piece.opaque) | 0xffffff;
            for (int32_t k = 0; k < piece.model->vertex_count; k++, to++) {
                const ModelVertex &from = piece.model->vertices[k];
                vertex_moved(from, piece.where, *to);
                Order<102, 12, 201>::turn(from, piece.where, *to);
                to->colour = colour;
                __builtin_memcpy(&to->u, &from.u, 8);
            }
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(number_count);
    if (numbers_copied(numbers, number_count, count, [&](int32_t i) { return pieces[i]->model; }) && written) card_shown(vertices, numbers, number_count, 0x1408b88);
    card_dropped(vertices);
    card_dropped(numbers);
    drawn_from_both_sides(false);
}

// ---- the same for what is waiting to be shown, with its picture's part ------------------------------------------------------
struct Waiting { const Model *model; uint32_t words[3]; float where[4][4]; uint32_t in_picture, picture; const float (*moved)[4][4]; float opaque; };
struct Placed { uint32_t word0; float x, z, times_u, times_v; };   // where a picture lies on the ground
enum How : uint32_t { ANIMATED = 0xa, FIRST = 0x10, SECOND = 0x20, THIRD = 0x40, ON_GROUND = 0x1000, UP_WALLS = 0x4000 };
template <class NORMAL, bool CLEAR> Exact vertex_put(const ModelVertex &from, const Waiting &piece, uint32_t opaque, ModelVertex &to) {
    const Exact z = vertex_moved(from, piece.where, to);
    NORMAL::turn(from, piece.where, to);
    to.colour = CLEAR ? (from.colour & 0xffffff) | opaque : from.colour;
    return z;
}
// a wall's picture is laid along it, by the way it looks most
void laid_on_ground(ModelVertex &to, Exact z, const Placed &p, bool up_walls) {
    if (!up_walls || to.normal[1] > 0.7070000171661377f || to.normal[1] < -0.7070000171661377f) {
        to.u = kept(((Exact)to.at[0] - p.x) * p.times_u), to.v = kept((z - p.z) * p.times_v);
        return;
    }
    const float nx = to.normal[0], nz = to.normal[2];
    if (__builtin_fabsf(nz) < __builtin_fabsf(nx)) to.u = kept((nx > 0.0f ? z - p.z : p.z - z) * p.times_u);
    else to.u = kept((nz > 0.0f ? (Exact)to.at[0] - p.x : (Exact)p.x - to.at[0]) * p.times_u);
    to.v = kept((Exact)p.times_v * to.at[1]);
}
// PIECES: where the list and, 0xc after it, how many there are and the two counts; CLEAR: how much is seen through each is its own
template <uint32_t PIECES, bool CLEAR, class PLAIN, class MOVING> void __stdcall waiting_shown(uint8_t *self) {
    g_near_twins_f++;
    const int32_t &count = field<int32_t>(self, PIECES + 0xc);
    const uint32_t &vertex_count = field(self, PIECES + 0x10), &number_count = field(self, PIECES + 0x14);
    const auto piece_of = [self](int32_t i) -> const Waiting & { return field<const Waiting *>(self, PIECES)[i]; };
    void *const vertices = card_vertices(vertex_count);
    ModelVertex *to = card_opened<ModelVertex>(vertices, vertex_count);
    const bool written = to;
    if (to) {
        for (int32_t i = 0; i < count; i++) {
            const Waiting &piece = piece_of(i);
            const Model &model = *piece.model;
            const uint32_t opaque = CLEAR ? opaque_bits(piece.opaque) : 0;
            const ModelVertex *from = model.vertices;
            if (model.how & ANIMATED) {
                float times[2], plus[2];
                tell(0x498840, *(void **)0x12f46a4, piece.in_picture, (float *)times, (float *)plus);
                for (int32_t k = 0; k < model.vertex_count; k++, from++, to++) {
                    vertex_put<MOVING, CLEAR>(*from, piece, opaque, *to);
                    to->u = kept((Exact)times[0] * from->u + plus[0]), to->v = kept((Exact)times[1] * from->v + plus[1]);
                }
            } else if (model.how & ON_GROUND) {
                Placed placed;
                tell(0x42d200, &placed);
                tell(0x42dea0, *(void **)0x1103be0, &placed, piece.picture, model.how);
                for (int32_t k = 0; k < model.vertex_count; k++, from++, to++) laid_on_ground(*to, vertex_put<Order<21, 210, 21>, CLEAR>(*from, piece, opaque, *to), placed, model.how & UP_WALLS);
            } else {
                Matrix m = (Matrix)0x10f2fa0;
                if (piece.moved && model.how & (FIRST | SECOND | THIRD)) m = piece.moved[model.how & FIRST ? 0 : model.how & SECOND ? 1 : 2];
                for (int32_t k = 0; k < model.vertex_count; k++, from++, to++) {
                    vertex_put<PLAIN, CLEAR>(*from, piece, opaque, *to);
                    const Exact u = from->u, v = from->v;
                    to->u = kept((u * m[0][0] + v * m[1][0]) + m[2][0]), to->v = kept((v * m[1][1] + u * m[0][1]) + m[2][1]);
                }
            }
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(number_count);
    if (numbers_copied(numbers, number_count, count, [&](int32_t i) { return piece_of(i).model; }) && written) card_shown(vertices, numbers, number_count, 0x1408b88);
    card_dropped(vertices);
    card_dropped(numbers);
    for (uint32_t at = 0xc; at <= 0x14; at += 4) field(self, PIECES + at) = 0;
}

// ---- triangles in the order to draw them from three sides --------------------------------------------------------------------
struct Corner { float at[3], far_off; };
struct Triangle { int32_t corners[3]; uint32_t word; float normal[4]; };
struct Shape { uint8_t before[0x18]; int32_t vertex_count, number_count; const uint8_t *vertices; uint16_t *numbers; };   // (a vertex: 0x2c bytes)
void *of_many(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(size); }
void many_gone(void *what) { ((void(__cdecl *)(void *))0xbce010)(what); }
void normal_of(Triangle &triangle, const Corner *corners) {
    const float *const a = corners[triangle.corners[0]].at, *const b = corners[triangle.corners[1]].at, *const c = corners[triangle.corners[2]].at;
    const float bx = kept((Exact)b[0] - a[0]), bz = kept((Exact)b[2] - a[2]), cx = kept((Exact)c[0] - a[0]), cy = kept((Exact)c[1] - a[1]);
    const Exact by = (Exact)b[1] - a[1], cz = (Exact)c[2] - a[2];
    triangle.normal[0] = kept(cz * by - (Exact)cy * bz);
    triangle.normal[1] = kept((Exact)bz * cx - (Exact)kept(cz) * bx);
    triangle.normal[2] = kept((Exact)cy * bx - by * cx);
}
template <bool ANEW> void __thiscall triangles_in_order(Shape *self) {   // (three times the numbers: room is made for them, or was)
    g_near_twins_f++;
    const float FARTHEST = 3.4028234663852886e38f;
    Corner *const corners = (Corner *)of_many(self->vertex_count * sizeof(Corner));
    if (corners) for (int32_t i = 0; i < self->vertex_count; i++) corners[i].far_off = FARTHEST;
    for (int32_t i = 0; i < self->vertex_count; i++) __builtin_memcpy(corners[i].at, self->vertices + i * 0x2c, 12);
    const int32_t count = self->number_count / 3;
    Triangle *const triangles = (Triangle *)of_many(count * sizeof(Triangle));
    if (triangles) for (int32_t i = 0; i < count; i++) triangles[i].normal[3] = FARTHEST;
    for (int32_t i = 0; i < count; i++) {
        for (int k = 0; k < 3; k++) triangles[i].corners[k] = self->numbers[i * 3 + k];
        normal_of(triangles[i], corners);
    }
    if (ANEW) {
        many_gone(self->numbers);
        self->numbers = (uint16_t *)of_many(self->number_count * 6);
    }
    int32_t at = 0;
    for (int side = 0; side < 3; side++) {
        float axis[3] = {};
        axis[side] = 1;
        ((void(__fastcall *)(int32_t, Triangle *, const Corner *, const float *))0xcdf690)(count, triangles, corners, (const float *)axis);
        for (int32_t i = 0; i < count; i++)
            for (int k = 0; k < 3; k++) self->numbers[at++] = (uint16_t)triangles[i].corners[k];
    }
    many_gone(triangles);
    many_gone(corners);
}

// ---- something done with a file, by whichever place has it ---------------------------------------------------------------------
// a place knows places inside it by name; what is not in one of them it looks for itself; and a folder on the way may be a file that
// opens as a place (an archive), which each of the ways there are of opening one is asked about
struct Way { Way *next, *prev; void *opener; };
template <class... MORE> using Does = uint8_t(__thiscall *)(void *, TextBlock **, MORE...);
template <uint32_t ITSELF, uint32_t OWN, bool EITHER_SLASH, bool ONLY_READY, class... MORE> uint8_t __thiscall file_done(uint8_t *self, TextBlock **path, MORE... more) {
    g_near_twins_f++;
    const auto locked = [self](bool on) { ask(field<void *>(self, 0x18), on ? 8 : 4); };
    const auto start = [path](TextBlock *&to, uint32_t length) { tell(0xbd0e90, path, &to, 0u, length); };
    locked(true);
    if (uint8_t *const inner = tell<uint8_t *>(0xbe84f0, self + 4, path)) {
        TextBlock *name;
        start(name, field(field<void *>(inner, 0x14), 4));
        const bool other = ((uint32_t(__fastcall *)(void *, TextBlock **))0xc167c0)(inner + 0x14, &name);
        uint8_t done = 0;
        if (!other) {
            locked(false);
            done = ((Does<MORE...>)ITSELF)(inner, path, more...);
        }
        let_go(name);
        if (!other) return done;
    }
    if (ask<uint8_t>(self, OWN, path, more...)) {
        locked(false);
        return true;
    }
    if (*(void **)0x13e33a8)
        for (int32_t i = (int32_t)field(*path, 4) - 1; i >= 0; i--) {
            if ((uint32_t)i >= field(*path, 4)) continue;
            const char letter = field<const char *>(*path, 0xc)[i];
            if (letter != '\\' && !(EITHER_SLASH && letter == '/')) continue;
            TextBlock *folder, *with_slash;
            start(folder, i);
            start(with_slash, i + 1);
            uint8_t *place = nullptr;
            if (field(folder, 4)) {
                uint32_t how[17];
                tell(0xc51580, how, &folder, 0u, 1u);
                if (uint8_t *file = ask<uint8_t *>(self, 0, &folder, (uint32_t *)how)) {
                    if (ONLY_READY) tell(0xc55050, file);
                    if (!ONLY_READY || !(field(file, 0x10) & 2))
                        for (Way *way = **(Way ***)0x13e33a8; way->next && !place; way = way->next) place = ask<uint8_t *>(way->opener, 0, self, file, &with_slash);
                    if (!place) ((void(__fastcall *)(uint8_t **, uint32_t))0xc54720)(&file, 0);
                }
                uint8_t done = 0;
                if (place) {
                    locked(false);
                    done = ((Does<MORE...>)ITSELF)(place, path, more...);
                }
                tell(0xc51600, how);
                if (place) {
                    let_go(with_slash);
                    let_go(folder);
                    return done;
                }
            }
            let_go(with_slash);
            let_go(folder);
        }
    locked(false);
    return false;
}

// ---- a window about a guest ----------------------------------------------------------------------------------------------------
void text_shared(TextBlock *&text, TextBlock *const &with) {
    if (with == text) return;
    let_go(text);
    text = with;
    text->holders++;
}
// SHOWN: where it keeps what shows the guest; WHAT: what it is told of, its texts 8 and 4 before; ONE: told in one way, or two
template <uint32_t WHAT, uint32_t SHOWN, uint32_t WORDS, bool ONE> void __thiscall about_guest(uint8_t *self, void *guest) {
    g_near_twins_f++;
    const auto guest_now = [self] { return kept_part<0x12f4b34>(self + 0xec); };
    const auto shown_by = [self] { return kept_part<0x130bbec>(self + SHOWN + 4) + 0x40; };
    kept_anew(self + 0xe8, 0xf30b38, guest, 0x4aa760);
    text_shared(field<TextBlock *>(self, WHAT - 8), field<TextBlock *>(guest_now(), 0xb4));
    TextBlock *whole_name;
    text_shared(field<TextBlock *>(self, WHAT - 4), *tell<TextBlock **>(0x403be0, guest_now() + 0xb8, &whole_name, WORDS));
    let_go(whole_name);
    if (!(self[0x2c] & 1)) tell(0x800860, self);
    if (!ONE) tell(0x597030, self);
    if (!kept_part<0x130bbec>(self + SHOWN + 4)) {
        void *const room = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x130);
        kept_anew(self + SHOWN, 0xf30b3c, room ? tell<void *>(0x84cae0, room, 0u, 0u, 0u) : nullptr, 0x4aa7e0);
        void *const what = field<void *>(self, WHAT);
        uint8_t *const by = shown_by();
        uint32_t from;
        if (ONE) from = tell<uint8_t>(0xbb5180, what) ? 0 : 8;
        else from = tell<const uint8_t *>(0xbb5160, what)[1] <= 1 ? 0 : 0x28;
        ask(by, 0x80, *field<const uint32_t *>(what, from), 0u, 0u, 0u, 0u, 0u, 1u);
        tell(0x84b150, shown_by(), self);
    }
    if (ONE && *tell<const uint8_t *>(0xbb5190, field<void *>(self, WHAT)) == 0xb) field(self, 0x1f0) = 0;
    ask(self, 0x28);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9749c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xa1, 0x8c, 0x01, 0x2f, 0x01};
REWRITE("NearTwinsF::PiecesShown9749C0", 0x9749c0, first_0x9749c0, (&pieces_shown<0x7c>), &g_near_twins_f);
static const uint8_t first_0x979880[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xa1, 0x8c, 0x01, 0x2f, 0x01};
REWRITE("NearTwinsF::PiecesShown979880", 0x979880, first_0x979880, (&pieces_shown<0x40>), &g_near_twins_f);
static const uint8_t first_0x8595a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsF::WaitingShown8595A0", 0x8595a0, first_0x8595a0, (&waiting_shown<0xd4, true, Order<102, 12, 210>, Order<120, 12, 210>>), &g_near_twins_f);
static const uint8_t first_0x858e50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsF::WaitingShown858E50", 0x858e50, first_0x858e50, (&waiting_shown<0xb4, false, Order<120, 210, 210>, Order<12, 12, 210>>), &g_near_twins_f);
static const uint8_t first_0xce0670[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("NearTwinsF::TrianglesInOrderCE0670", 0xce0670, first_0xce0670, (&triangles_in_order<true>), &g_near_twins_f);
static const uint8_t first_0xce0d10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("NearTwinsF::TrianglesInOrderCE0D10", 0xce0d10, first_0xce0d10, (&triangles_in_order<false>), &g_near_twins_f);
static const uint8_t first_0xc17890[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x40, 0xf9, 0xe9, 0x00, 0x50};
REWRITE("NearTwinsF::FileDoneC17890", 0xc17890, first_0xc17890, (&file_done<0xc17890, 0xc, false, true>), &g_near_twins_f);
static const uint8_t first_0xc17bb0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x70, 0xf9, 0xe9, 0x00, 0x50};
REWRITE("NearTwinsF::FileDoneC17BB0", 0xc17bb0, first_0xc17bb0, (&file_done<0xc17bb0, 0x10, false, false, uint32_t>), &g_near_twins_f);
static const uint8_t first_0xc17580[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x10, 0xf9, 0xe9, 0x00, 0x50};
REWRITE("NearTwinsF::FileDoneC17580", 0xc17580, first_0xc17580, (&file_done<0xc17580, 8, true, true>), &g_near_twins_f);
static const uint8_t first_0x587d00[] = {0x6a, 0xff, 0x68, 0x83, 0x0f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsF::AboutGuest587D00", 0x587d00, first_0x587d00, (&about_guest<0x1d0, 0x1d4, 0xf307d0, true>), &g_near_twins_f);
static const uint8_t first_0x597760[] = {0x6a, 0xff, 0x68, 0x53, 0x1c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsF::AboutGuest597760", 0x597760, first_0x597760, (&about_guest<0x1c8, 0x1ec, 0xf307b0, false>), &g_near_twins_f);
