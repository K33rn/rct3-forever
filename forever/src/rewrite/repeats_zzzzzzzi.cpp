// The cheapest way looked for, a strip along an edge drawn, a guest made, where a hill is cut by the sea put with the others, arrows drawn, a worker who goes on, a
// ribbon between rows, a wanderer's next tile (tested by tools/equiv/tests/repeats_zzzzzzzi.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzi;

// What is drawn: its corners and the order of them, each held by so many.
struct Mesh {
    uint32_t *calls;
    uint16_t holders;
    enum : uint32_t { ENDS = 0, GONE = 4, OPENS = 8, CLOSES = 0xc };
    void *opened(int32_t many) { return ask<void *>(this, OPENS, 0u, many, 0u); }
    void closed() { ask(this, CLOSES); }
    void given_back() {
        if (!--holders) ask(this, ENDS, 1u);
    }
};
Mesh *corners_for(int32_t many, uint32_t parts, uint32_t how) { return ((Mesh * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(many, parts, how); }
Mesh *order_for(int32_t many, uint32_t how) { return ((Mesh * (__fastcall *)(int32_t, uint32_t))0xbffb60)(many, how); }
Mesh *triangles(Mesh *corners, Mesh *order, uint32_t many = 0x40000000, uint32_t from = 0, uint32_t of_corners = 0) {
    enum : uint32_t { TRIANGLES = 3 };
    return ((Mesh * (__fastcall *)(uint32_t, Mesh *, Mesh *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(TRIANGLES, corners, order, many, from, of_corners, 0, 0, 0, 0);
}
enum : uint32_t { PARTS_LIT = 0x1205, PARTS_PLAIN = 0x1201 };
struct Corner { Place is, faces; uint32_t colour; float u, v; };
static_assert(sizeof(Corner) == 0x24);

// ---- 0xaab280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Step {   // a place that can be come to, by what it costs to there and what it would from there
    uint32_t calls, reference, handle;
    void *next, *before, *owner;
    void *its;
    uint8_t is_known, unknown1d[3], by_way, by_which, unknown22[2];
    uint32_t from;
    float so_far, still;
    int32_t many;
    uint8_t is_done, unknown35[3];
    Exact costs() const { return (Exact)still + so_far; }
};
static_assert(sizeof(Step) == 0x38 && offsetof(Step, is_known) == 0x1c && offsetof(Step, by_way) == 0x20 && offsetof(Step, so_far) == 0x28 && offsetof(Step, is_done) == 0x34);
template <class T> struct Grown { T *all; int32_t room, many; };
struct Steps {   // all that were come to, and those still to be looked at with the cheapest first
    int32_t more_at_once;
    Grown<Step> steps;
    Grown<int32_t> open;
    Exact costs(int32_t which) const { return steps.all[which].costs(); }
    void put(int32_t which) {
        const int32_t last = open.many++;
        if (open.many > open.room) tell(0x417c20, &open, open.many);
        int32_t at = last;
        while (at > 0) {
            const int32_t over = (at - 1) >> 1;
            const Exact its = costs(which);
            if (!(costs(open.all[over]) > its)) break;
            open.all[at] = open.all[over];
            at = over;
        }
        open.all[at] = which;
    }
    int32_t cheapest() {   // (-1: there are no more)
        for (;;) {
            if (!open.many) return -1;
            int32_t *const all = open.all;
            const int32_t found = all[0], many = --open.many;
            if (many) {
                const int32_t moved = all[0] = all[many];
                int32_t at = 0;
                for (int32_t under = 1; under < many; under = at * 2 + 1) {
                    if (under + 1 < many) {
                        const Exact its = costs(all[under]);
                        if (!(costs(all[under + 1]) > its)) under++;
                    }
                    const Exact its = costs(all[under]);
                    if (!(costs(moved) > its)) break;
                    all[at] = all[under];
                    at = under;
                }
                all[at] = moved;
            }
            if (!steps.all[found].is_done) return found;
        }
    }
};
struct Given { uint32_t calls, reference[8]; };   // (where from)
bool __thiscall way_searched(uint8_t *self, uint8_t *to, Given from) {
    g_repeats_zzzzzzzi++;
    enum : uint32_t { TIMER = 0x13ce038, LOOKED = 0x13ce030, MAKER = 0x13cdfe4, MOST_LOOKED = 0x70000000, STEP_CALLS = 0xf70de0, ITS_REFERENCE = 0xf72040, IS_THERE = 0xc, MOST_STEPS = 0x10 };
    struct Search { Steps *steps; uint8_t *to; int32_t now; uint32_t unknownc; int32_t many; };
    Search &search = *(Search *)self;
    struct ReferenceEnds {
        Given &its;
        ~ReferenceEnds() { its.calls = STEP_CALLS, of(0x40f730, its.reference); }
    } const from_ends{from};
    struct Timer {
        uint32_t its = TIMER;
        Timer() {
            if (!(at<uint8_t>(its + Timed::IS_ON) & 1)) of(0x46fc00, &at(TIMER));
            at(Timed::NOW) = TIMER;
            at<uint64_t>(its + Timed::SINCE) = Timed::time();
        }
        ~Timer() { of(0x4364d0, this); }
    } const timer;
    search.to = to;
    search.many = 0;
    if (++at<int32_t>(LOOKED) > (int32_t)MOST_LOOKED) {
        of(0xa9f7e0, at<void *>(MAKER));
        at(LOOKED) = 0;
    }
    {
        Step first;
        struct Filled { Given *from; uint8_t *to; } filled = {&from, to};
        const Step &made = *(const Step *)call_in_place(0xaaa470, &first, sizeof(Given) + 4, [](uint8_t *area, void *with) {
            const Filled &its = *(const Filled *)with;
            tell(0x7cd120, area + 4, its.from);
            *(uint8_t **)area = its.to;
        }, &filled);
        Steps &steps = *search.steps;
        steps.steps.many = 0;
        if (steps.open.room < 0) {
            if (steps.open.all) freed(steps.open.all);
            steps.open.room = 0, steps.open.all = nullptr;
        }
        steps.open.many = 0;
        Grown<Step> &all = steps.steps;
        if (all.many >= all.room) {
            const int32_t room = all.many + steps.more_at_once;
            if (room > all.room) tell(0xaaabf0, &all, room);
        }
        const int32_t which = all.many++;
        Step &its = all.all[which];
        tell(0x7cbf50, &its.reference, &made.reference);
        its.by_way = made.by_way, its.by_which = made.by_which, its.from = made.from;
        its.so_far = made.so_far, its.still = made.still, its.many = made.many, its.is_done = made.is_done;
        steps.put(which);
        first.calls = STEP_CALLS;
        of(0x40f730, &first.reference);
    }
    for (search.now = search.steps->cheapest(); search.now >= 0;) {
        const Step &its = search.steps->steps.all[search.now];
        Step now;
        now.calls = STEP_CALLS, now.reference = 0xf26ae0, now.owner = &now.reference;
        uint8_t *const handle = (uint8_t *)(uintptr_t)its.handle;
        in(handle, 8)++;
        now.handle = its.handle;
        Node *const link = (Node *)&now.next, *const head = in<Node *>(handle, 0x20);
        link->next = head->next;
        head->next->prev = link;
        link->prev = head;
        head->next = link;
        now.reference = ITS_REFERENCE;
        now.its = its.its, now.is_known = its.is_known, now.by_way = its.by_way, now.by_which = its.by_which, now.from = its.from;
        now.so_far = its.so_far, now.still = its.still, now.many = its.many, now.is_done = its.is_done;
        search.many++;
        const bool is_there = ask<uint8_t>(search.to, IS_THERE, &now) != 0;
        if (is_there || now.many >= in<int32_t>(search.to, MOST_STEPS)) {
            now.calls = STEP_CALLS, of(0x40f730, &now.reference);
            return is_there;
        }
        tell(0xac5c40, &now, self);   // (what can be come to from there)
        search.now = search.steps->cheapest();
        forget((uint8_t *)&now.reference);
    }
    return false;
}

// ---- 0x938e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Mesh *__thiscall edge_strip(uint8_t *self, float wide) {   // along the edges of what has them, in two bands: a narrow one by it, that fades, and one as wide as is asked for
    g_repeats_zzzzzzzi++;
    enum : uint32_t { POINTS = 0x10, ENDS_OF = 0x40, MANY = 0x48, EDGES = 0x4c, CORNERS_EACH = 6, ORDER_EACH = 12, CLEAR = 0xffffff, WHITE = 0xffffffff };
    struct End { uint32_t unknown; uint16_t point; uint8_t how_many, unknown7; float x, z; };
    struct Edge { uint16_t ends[2]; float along[2]; };
    static_assert(sizeof(End) == 0x10 && sizeof(Edge) == 0xc);
    const float BY_IT = 0.200000003f;
    tell(0x938720, self, wide, wide);
    const int32_t &many = in<int32_t>(self, MANY);
    const int32_t many_corners = many * CORNERS_EACH, many_in_order = many * ORDER_EACH;
    if (!many_corners || !many_in_order) return nullptr;
    Mesh *const corners = corners_for(many_corners, PARTS_LIT, 0);
    Corner *to = (Corner *)corners->opened(many_corners);
    const float no_higher = kept((Exact)wide * 0.0f);
    for (int32_t i = 0; i < many; i++, to += CORNERS_EACH) {
        const Edge &edge = in<const Edge *>(self, EDGES)[i];
        const End *ends[2];
        Place at[2];
        for (uint32_t k = 0; k < 2; k++) {
            ends[k] = &in<const End *>(self, ENDS_OF)[edge.ends[k]];
            const Place &its = *(const Place *)(in<const uint8_t *>(self, POINTS) + ends[k]->point * 0x10);
            at[k] = {its.x, kept((Exact)its.y + 0.00100000005f), its.z};
        }
        const Place up = {0, 1, 0};
        for (uint32_t k = 0; k < 2; k++) {
            const End &its = *ends[k];
            to[k] = {at[k], up, CLEAR, edge.along[k], 0};
            to[2 + k] = {{kept((Exact)kept((Exact)its.x * BY_IT) + at[k].x), at[k].y, kept((Exact)its.z * BY_IT + at[k].z)}, up, its.how_many <= 1 ? CLEAR : WHITE, edge.along[k], BY_IT};
            to[4 + k] = {{kept((Exact)kept((Exact)its.x * wide) + at[k].x), kept((Exact)no_higher + at[k].y), kept((Exact)its.z * wide + at[k].z)}, up, CLEAR, edge.along[k], 1};
        }
    }
    corners->closed();
    Mesh *const order = order_for(many_in_order, 0);
    uint16_t *which = (uint16_t *)order->opened(many_in_order);
    static const uint8_t TWO_BANDS[ORDER_EACH] = {0, 1, 2, 2, 1, 3, 2, 3, 4, 4, 3, 5};
    for (int32_t i = 0; i < many; i++)
        for (const uint8_t corner : TWO_BANDS) *which++ = (uint16_t)(i * CORNERS_EACH + corner);
    order->closed();
    Mesh *const made = triangles(corners, order);
    corners->given_back();
    order->given_back();
    return made;
}

// ---- 0x7f4f10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall helper_made(int32_t kind, const Matrix *pose, void *whose) {   // where it is asked for, as somebody of any kind when none is given
    g_repeats_zzzzzzzi++;
    enum : uint32_t { SIZE = 0x550, MAKER = 0x7f4ac0, AGE = 8, LOOKS = 5, EACH_LOOK = 0x14, NUMBERS = 0x130ab74 };
    enum Guest : uint32_t { POSE = 0x50, LIKES = 0xc0, OFF_X = 0x100, OFF_Z = 0x108, FACES = 0x110, ITS_AGE = 0x120, LOOK = 0x121, FIRST_LOOK = 0x124, WAY = 0x198, BORN = 0x1b4, SIZE_Z = 0x4d8, SIZE_X = 0x4dc, NUMBER = 0x4fc, WHOSE = 0x500 };
    struct Path { Bits *all; uint32_t unknown; uint16_t now; };
    if (kind < 0 || kind >= 2) {
        const float any_kind = kept(luck() * 2);
        kind = whole(kept(below(any_kind)));
    }
    void *looks[LOOKS];
    if (!((uint8_t(__fastcall *)(uint8_t, uint8_t, void **))0x7c2ff0)(AGE, (uint8_t)kind, looks)) return nullptr;
    uint8_t *const guest = (uint8_t *)made_new(SIZE, MAKER, 0u, 0u, 0u);
    for (uint32_t i = 0; i < LOOKS; i++) refers_to(guest + FIRST_LOOK + i * EACH_LOOK, looks[i]);
    guest[ITS_AGE] = AGE, guest[LOOK] = (uint8_t)kind;
    in(guest, BORN) = in(times(), 0x48);
    const uint32_t number = at(NUMBERS)++;
    char letters[16];
    in(guest, NUMBER) = number;
    print(letters, " %d", number + 1);
    {
        const Text its_number(wide_text(letters));
        const Text its_kind(wide_text("%ME%"));
        Block full;
        joined(its_kind.block, &full, its_number.block);
        tell(0x7cd6e0, guest, full);
    }
    Path &way = in<Path>(guest, WAY);
    tell(0x7e5110, &way, 1u);
    const Bits from = *(const Bits *)&pose->all[12];
    tell(0x7e5110, &way, 1u);
    way.all[0] = from;
    way.now = 0;
    in(guest, OFF_X) = in(guest, OFF_Z) = 0;
    memcpy(guest + POSE, pose, sizeof(Matrix));
    in(guest, FACES) = 0;
    guest[LIKES + 1] = guest[LIKES + 2] = 0;
    guest[LIKES] = any() & 0xf;
    guest[LIKES + 3] = guest[LIKES + 4] = guest[LIKES + 5] = 0;
    const auto as_large = [] { return kept(luck() * 0.800000012f + 0.100000001f); };
    in<float>(guest, SIZE_X) = as_large();
    in<float>(guest, SIZE_Z) = as_large();
    refers_to(guest + WHOSE, whose);
    made_known(guest);
    return guest;
}

// ---- 0x90cf00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Outline { const struct Flat { float x, y; } *all; int32_t room, many; };
struct Outlines { Outline **all; int32_t room, many; };
void __thiscall hill_cut(uint8_t *self, uint8_t *hill) {   // where the water is across it: put with the others in their order, its corners and triangles among theirs
    g_repeats_zzzzzzzi++;
    enum : uint32_t { HIGH = 0x30, HILLS = 0x78, ROOM = 0x7c, MANY = 0x80, CORNERS = 0x84, ROOM_FOR_CORNERS = 0x88, MANY_CORNERS = 0x8c, ORDER = 0x90, ROOM_FOR_ORDER = 0x94, MANY_IN_ORDER = 0x98, AT_FIRST = 0x20 };
    enum Hill : uint32_t { SHAPE = 0xc, ACROSS = 0x60, UP = 0x70, ALONG = 0x80, FROM = 0x90, CUTS = 0x34, VERSION = 0xff000000, WITH_CUTS = 0x1000000 };
    struct Part { uint8_t *hill; int32_t corner, corners, order, in_order; };
    static_assert(sizeof(Part) == 0x14);
    int32_t &many = in<int32_t>(self, MANY);
    if (many >= in<int32_t>(self, ROOM)) tell(0x90c510, self + HILLS, many > 0 ? many * 2 : (int32_t)AT_FIRST);
    const auto part = [self](int32_t i) -> Part & { return in<Part *>(self, HILLS)[i]; };
    Part key;
    key.hill = hill;
    int32_t which;
    uint8_t is_known;
    ((void(__fastcall *)(const Part *, const void *, int32_t, int32_t *, uint8_t *))0x90c5c0)(&key, in<void *>(self, HILLS), many, &which, &is_known);
    for (int32_t i = many; i > which; i--) part(i) = part(i - 1);
    Part &its = part(which);
    its.hill = hill, its.corners = 0, its.in_order = 0;
    if (which > 0) {
        const Part &before = part(which - 1);
        its.corner = before.corners + before.corner;
        its.order = before.in_order + before.order;
    } else its.corner = 0, its.order = 0;
    const float high = kept((Exact)in<float>(self, HIGH) - in<float>(hill, FROM + 4));
    void *const shape = in<void *>(hill, SHAPE);
    void *const cuts = (int32_t)(in(shape, 0) & VERSION) >= (int32_t)WITH_CUTS ? in<void *>(shape, CUTS) : nullptr;
    const auto outlines_gone = [](Outlines *all) {
        of(0xce3ef0, all);
        ((void(__cdecl *)(void *))0xbce000)(all);
    };
    if (Outlines *const cut = tell<Outlines *>(0xce3f80, cuts, high)) {
        if (Outlines *const parts = of<Outlines *>(0xce3fe0, cut)) {
            for (int32_t i = 0; i < parts->many; i++) {
                const int32_t n = parts->all[i]->many;
                its.corners += n;
                its.in_order += n * 3 - 6;
            }
            int32_t &all_corners = in<int32_t>(self, MANY_CORNERS), &all_in_order = in<int32_t>(self, MANY_IN_ORDER);
            all_corners += its.corners;
            all_in_order += its.in_order;
            if (all_corners > in<int32_t>(self, ROOM_FOR_CORNERS)) tell(0x417a20, self + CORNERS, all_corners * 2);
            if (all_in_order > in<int32_t>(self, ROOM_FOR_ORDER)) tell(0x493860, self + ORDER, all_in_order * 2);
            struct Spot { Place is; uint32_t unknown; };
            const auto corner = [self](int32_t i) -> Spot & { return in<Spot *>(self, CORNERS)[i]; };
            const auto order = [self](int32_t i) -> uint16_t & { return in<uint16_t *>(self, ORDER)[i]; };
            for (int32_t i = many; i > which; i--) {   // (room made for it, from the last)
                Part &other = part(i);
                for (int32_t k = other.corner + other.corners - 1; k >= other.corner; k--) *(Bits *)&corner(k + its.corners).is = *(const Bits *)&corner(k).is;
                for (int32_t k = other.order + other.in_order - 1; k >= other.order; k--) order(k + its.in_order) = (uint16_t)(order(k) + its.corners);
                other.corner += its.corners;
                other.order += its.in_order;
            }
            int32_t first = its.corner, next = its.order;
            for (int32_t i = 0; i < parts->many; i++) {
                const Outline &one = *parts->all[i];
                const int32_t n = one.many;
                const auto turned = [&](uint32_t axis, float x, float z) {
                    const auto row = [&](uint32_t of) { return (Exact)in<float>(hill, of + axis * 4); };
                    const Exact up = (Exact)high * row(UP), along = (Exact)z * row(ALONG);
                    return up + along + (Exact)x * row(ACROSS) + row(FROM);
                };
                for (int32_t k = 0; k < n; k++) {
                    const float x = one.all[k].x, z = one.all[k].y;
                    corner(first + k).is = {kept(turned(0, x, z)), kept(turned(1, x, z)), kept(turned(2, x, z))};
                }
                for (int32_t k = 2; k < n; k++) {
                    order(next++) = (uint16_t)first;
                    order(next++) = (uint16_t)(first + k - 1);
                    order(next++) = (uint16_t)(first + k);
                }
                first += n;
            }
            outlines_gone(parts);
        }
        outlines_gone(cut);
    }
    many++;
}

// ---- 0x4351b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ArrowPart { Place at[4]; struct { float u, v; } picture[4]; };
struct Arrow { const ArrowPart *all; uint32_t unknown; int32_t many; uint8_t comes, goes; };
struct ArrowListed { ArrowListed *next; uint32_t unknown; const Arrow *its; };
static_assert(sizeof(ArrowPart) == 0x50 && offsetof(Arrow, comes) == 0xc);
void __thiscall arrows_drawn(ArrowListed *const *self, uint8_t which) {   // those round what is chosen, or round all the rest: what comes to it or goes from it fades towards the other
    g_repeats_zzzzzzzi++;
    enum : uint32_t { VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, PICTURES = 0x1303cfc, SETS_PICTURE = 0xac, DRAWS = 0x44, SAMPLER = 0x13d0e34, MOST_CORNERS = 0x8000, OFTEN_CHANGED = 3, WHITE = 0xffffff };
    struct Corner { Bits is; uint32_t colour; float u, v; };
    static_assert(sizeof(Corner) == 0x18);
    void *const device = at<void *>(SCREEN);
    if (at<uint8_t>(IS_OLD) & 1) of(0xcd75c0, &at(CAMERA));
    placed_as(device, OF_VIEW, &at(VIEW));
    {
        Found picture;
        void *const its = tell<Found *>(0x403f30, &picture, which ? "CircleArrowActive" : "CircleArrowDeActive", (uint32_t)PICTURES, 1u)->its;
        ask(device, SETS_PICTURE, its, at(SAMPLER));
    }
    const auto after = [](const ArrowListed *one) { return one->next->next ? one->next : nullptr; };
    const ArrowListed *now = *self;
    if (!now->next) return;
    while (now) {
        int32_t many = 0, parts = 0;   // (as many as one mesh has room for)
        for (const ArrowListed *one = now;; one = one->next) {
            const Arrow &its = *one->its;
            if (its.comes == which || its.goes == which) {
                const int32_t with_it = its.many + parts;
                if (with_it * 4 >= (int32_t)MOST_CORNERS) break;
                many++;
                parts = with_it;
            } else {
                if (many > 0) break;
                now = after(now);
            }
            if (!one->next->next) break;
        }
        if (many <= 0) return;
        const int32_t many_corners = parts * 4, many_in_order = parts * 6;
        if (many_corners <= 0) {
            for (; now && many > 0; many--) now = after(now);
            continue;
        }
        Mesh *const corners = corners_for(many_corners, PARTS_PLAIN, OFTEN_CHANGED);
        Corner *to = (Corner *)corners->opened(many_corners);
        Mesh *const order = order_for(many_in_order, OFTEN_CHANGED);
        uint16_t *in_order = (uint16_t *)order->opened(many_in_order);
        int32_t first = 0;
        for (; now && many > 0; many--) {
            const Arrow &its = *now->its;
            now = after(now);
            for (int32_t i = 0; i < its.many; i++) {
                for (uint32_t k = 0; k < 4; k++, to++) {
                    const ArrowPart &part = its.all[i];
                    const Exact along = (Exact)i / ((Exact)its.many - 1.0f);
                    const Exact seen = its.comes == which ? its.goes == which ? (Exact)1.0f : 1.0f - along : its.goes == which ? along : (Exact)0.0f;
                    to->is = *(const Bits *)&part.at[k];
                    to->colour = (uint32_t)whole(seen * 255.0f) << 24 | WHITE;
                    to->u = part.picture[k].u, to->v = part.picture[k].v;
                }
                static const uint8_t TWO[] = {0, 1, 2, 1, 2, 3};
                for (const uint8_t corner : TWO) *in_order++ = (uint16_t)(first + corner);
                first += 4;
            }
        }
        corners->closed();
        order->closed();
        Mesh *const made = triangles(corners, order);
        ask(device, DRAWS, made);
        corners->given_back();
        order->given_back();
        if (!--made->holders) ask(made, Mesh::GONE);
    }
}

// ---- 0x7fa020 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall worker_goes_on(uint8_t *self) {   // to the next that there is for them to do, or to it if they are not there yet
    g_repeats_zzzzzzzi++;
    enum : uint32_t { WHERE = 0x80, MOVE = 0xb8, MOVED_FOR = 0xbc, DOES = 0x190, GOES_TO = 0x1bc, GOES_AT = 0x2b8, NO_TIME = 0x2dc, HAS_GONE = 0x310, MOVE_AFTER = 0x318, IS_LEAVING = 0x404, IS_NEW = 0x444, WAITS_FOR = 0x494, PAY = 0x5bc, WORK = 0x5c0 };
    enum : uint32_t { LEAVES = 0x150, MOVES_ON = 0x13c, PAID_AT = 0x144, LIST = 0x4c };
    enum Ride : uint32_t { STATE = 0x70, IS_OPEN = 2, TROUBLE = 0xe4, IS_BROKEN = 1 << 2, IS_FULL = 1 << 4, ENTRANCE = 0x68, TAKES = 0x70 };
    enum Kind : uint32_t { RIDE = 1, SHOP, NOT_THESE, NOR_THESE, SPOT, SHOW, GATE, RIDE_TOO, RIDE_AS_WELL };
    enum Does : uint32_t { STANDS = 4, GOES_IN = 0xb, SITS = 0xe };
    if (!self[IS_NEW]) self[IS_NEW] = 1;
    const int32_t gone = in<int32_t>(self, HAS_GONE) * 4;
    if ((Exact)in<int32_t>(in<void *>(self, PAY), PAID_AT) < (Exact)gone * 0.00277777785f) of(0x75e740, self);
    if (self[IS_LEAVING]) {
        ask(self, LEAVES);
        return;
    }
    const auto work = [self] { return in<uint8_t *>(self, WORK); };
    const auto does = [self](uint32_t what, uint32_t step) { tell(0x7cd220, self, what, step); };
    const auto next_work = [&] { of(0x6fd190, work()); };
    const auto chooses = [self] {
        if (!in(self, DOES)) of(0x7632d0, self);
    };
    const auto has_work = [&] {
        struct Node { Node *next; };
        const Node *const first = work() ? in<const Node *>(work(), LIST) : nullptr;
        return first && first->next;
    };
    if (!work() || !has_work()) return chooses();
    const auto held = [self] { return in<void *>(in<void *>(self, GOES_TO + 4), 0xc); };
    refers_to(self + GOES_TO, of<void *>(0x6fde90, work()));
    const Place here = in<Place>(self, WHERE);
    const void *const square = tell<const void *>(0x71b370, called<void *>(0x40a010), &here, 0u);
    if (!held()) {
        of(0x6fd260, work());
        refers_to(self + GOES_TO, of<void *>(0x6fde90, work()));
        if (!held()) of(0x7632d0, self);
    }
    const auto is_at = [self](void *other) {
        Place room;
        return tell<uint8_t>(0x7c9e60, self, tell<const void *>(0x726930, other, &room)) != 0;
    };
    const auto is_on_its_way = [self](void *to) { return tell<uint8_t>(0x7597d0, self, to) != 0; };
    const auto stands = [self] {
        ask(self, MOVES_ON);
        in(self, MOVE) = in(self, MOVE_AFTER);
        in(self, MOVED_FOR) = 0;
    };
    const float A_MINUTE = 60;
    const auto grumbles = [&](uint32_t what, uint32_t as) { return tell<uint8_t>(0x7f9ee0, self, what, A_MINUTE, as, A_MINUTE) != 0; };
    const auto gives_up = [&](uint32_t what, uint32_t as) {
        if (grumbles(what, as)) {
            next_work();
            tell(0x7f92c0, self, 8u);
        }
        stands();
    };
    const auto not_found = [&] { gives_up(3, 7); };
    const auto goes_there = [&](void *to) {
        if (!is_on_its_way(to)) not_found();
    };
    const auto is_done = [&] {
        of(0x6fc880, work());
        next_work();
    };
    switch (of<uint32_t>(0x6fded0, work())) {
    case RIDE:
    case RIDE_TOO:
    case RIDE_AS_WELL: {
        uint8_t *const ride = of<uint8_t *>(0x483f00, held());
        if (!ride) break;
        const Place from = in<Place>(self, WHERE);
        const uint32_t which = tell(0x4bf1f0, ride, &from, 0u);
        void *const to = ask<void *>(ride, ENTRANCE, which);
        if (!to) return not_found();
        const bool is_there = is_at(to), is_elsewhere = to != square;
        const uint32_t kind = of(0x758b10, self);
        const bool may_go_in = ask<uint8_t>(ride, TAKES, which, kind) != 0;
        const uint32_t trouble = in(ride, TROUBLE);
        const bool is_shut = in(ride, STATE) != IS_OPEN;
        const bool is_closed = is_shut || trouble & IS_BROKEN || trouble & IS_FULL;
        if (!is_there) return goes_there(to);
        const uint32_t why = trouble & IS_FULL ? 2 : trouble & IS_BROKEN ? 1 : 0;
        if (is_elsewhere) {
            if (is_closed) {
                grumbles(why, why + 4);
                return does(STANDS, 0);
            }
        } else if (is_closed) return gives_up(why, why + 4);
        else if (!may_go_in) return stands();
        in(self, GOES_AT) = which;
        in(self, WAITS_FOR) = 0xc8;
        in(self, NO_TIME) = 0;
        return does(GOES_IN, 0);
    }
    case GATE: {
        void *const gate = of<void *>(0x41b040, held());
        if (!gate) break;
        void *const to = of<void *>(0x827f40, gate);
        if (!to) return not_found();
        if (!is_at(to)) return goes_there(to);
        if (to == square) return is_done();
        return does(STANDS, 0);
    }
    case SHOP: {
        void *const to = of<void *>(0x6fc810, held());
        if (!to) break;
        if (to == square) return is_done();
        if (!is_at(to)) return goes_there(to);
        return does(STANDS, 0);
    }
    case SHOW:
        if (!of(0x6f0c40, held())) break;
        if (self[IS_NEW]) return is_done();
        ask(self, LEAVES);
        return not_found();
    case SPOT:
        if (!of(0x6f0c40, held())) break;
        return does(SITS, 1);
    }
    next_work();
    chooses();
}

// ---- 0x91abb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Ribbon {   // rows of points that a strip is drawn between; it may have a second edge, set a little off its first
    struct Spot { Place is; uint32_t unknown; };
    struct Flat { float u, v; };
    struct Row { Spot *points; uint32_t unknown4; const Flat *picture; uint32_t unknown0c; const Flat *picture_at_ends; uint32_t unknown14; };
    static_assert(sizeof(Row) == 0x18);
    using Picture = const Flat *Row::*;   // (which of the two)
    enum : uint32_t { ALL = 0x14c, MANY = 0x154, IN_ROW = 0x158, WAY = 0xe0, LEFT_OUT = 0x10f0bec, HAS_EDGE = 0x10f0bda, EDGE_WIDE = 0x10f0bd4, LOOK = 0x310, CLEAR = 0xffffff, WHITE = 0xffffffff, ONCE = 1 };
    uint8_t *const its;
    const int32_t &many = in<int32_t>(its, MANY), &in_row = in<int32_t>(its, IN_ROW);
    const Row &row(int32_t i) const { return in<const Row *>(its, ALL)[i]; }
    static int32_t left_out() { return at<int32_t>(LEFT_OUT); }
    static bool has_edge() { return at<uint8_t>(HAS_EDGE) != 0; }
    static uint32_t edge_colour() { return in(called<void *>(0x624440), LOOK) != 1 ? CLEAR : WHITE; }
    template <Picture ITS> Corner corner(int32_t r, int32_t i, uint32_t colour) const {
        const Flat &picture = (row(r).*ITS)[i];
        return {row(r).points[i].is, {0, 1, 0}, colour, picture.u, picture.v};
    }
    // the second edge's corner by a row: nearer to the first in the middle of them all
    template <Picture ITS, int ORDER> Corner edge(int32_t r, uint32_t colour) const {
        const int32_t middle = many / 2;
        const Exact off = __builtin_fabsl((Exact)(r - middle)) / middle;
        const Exact wide = off * off * 0.600000024f + 0.400000006f;
        const auto by = [this](uint32_t axis) { return (Exact)at<float>(EDGE_WIDE) * in<float>(its, WAY + axis * 4); };
        const float x = kept(by(0) * wide), y = kept(by(1) * wide), high = kept(by(2));
        const Spot *const points = row(r).points;
        const Place first = points[0].is, next = points[1].is;
        const Exact across = root(squared<ORDER>((Exact)next.x - first.x, (Exact)next.y - first.y, (Exact)next.z - first.z));
        const Flat &picture = (row(r).*ITS)[0];
        return {{kept((Exact)first.x - x), kept((Exact)first.y - y), kept((Exact)first.z - (Exact)high * wide)}, {0, 1, 0}, colour, picture.u, kept(across * at<float>(EDGE_WIDE) * wide + picture.v)};
    }
    // a square in two triangles: its corners and those of the row after
    static void squared_off(uint16_t *&to, int32_t one, int32_t other, int32_t after, int32_t other_after) {
        const int32_t two[] = {one, other, after, other, other_after, after};
        for (const int32_t corner : two) *to++ = (uint16_t)corner;
    }
};
void __fastcall ribbon_made(uint8_t *self) {   // (but for the rows left out at its ends)
    g_repeats_zzzzzzzi++;
    enum : uint32_t { HAS_NONE = 0x40, MESH = 0x13c };
    const Ribbon its{self};
    const int32_t &in_row = its.in_row;
    if (its.many < 2 || in_row < 2 || self[0x40] & HAS_NONE) return;
    const int32_t rows = its.many - its.left_out() * 2;
    const bool has_edge = its.has_edge();
    const int32_t many_plain = in_row * rows, many_corners = many_plain + (has_edge ? rows : 0);
    const int32_t many_in_order = many_plain ? (in_row * 6 - 6) * (rows - 1) + (has_edge ? rows * 6 - 6 : 0) : 0;
    const auto end = [&its] { return its.many - its.left_out(); };
    Mesh *const corners = corners_for(many_corners, PARTS_LIT, its.ONCE);
    Corner *const all = (Corner *)corners->opened(many_corners);
    if (all) {
        Corner *to = all;
        for (int32_t r = its.left_out(); r < end(); r++)
            for (int32_t i = 0; i < in_row; i++) *to++ = its.corner<&Ribbon::Row::picture>(r, i, i == in_row - 1 ? its.CLEAR : its.WHITE);
        if (its.has_edge()) {
            const uint32_t colour = its.edge_colour();
            for (int32_t r = its.left_out(); r < end(); r++) *to++ = its.edge<&Ribbon::Row::picture, 210>(r, colour);
        }
        corners->closed();
    }
    Mesh *const order = order_for(many_in_order, its.ONCE);
    uint16_t *const which = (uint16_t *)order->opened(many_in_order);
    if (which) {
        uint16_t *to = which;
        int32_t first = 0;
        for (int32_t r = its.left_out(); r < end() - 1; r++, first++)
            for (int32_t i = 0; i < in_row - 1; i++, first++) its.squared_off(to, first, first + 1, first + in_row, first + in_row + 1);
        if (its.has_edge()) {
            first += in_row;
            for (int32_t i = 0; i < rows - 1; i++, first++) its.squared_off(to, first, in_row * i, first + 1, in_row * (i + 1));
        }
        order->closed();
    }
    if (all && which) in<Mesh *>(self, MESH) = triangles(corners, order, (uint32_t)many_in_order, 0, (uint32_t)many_corners);
    corners->given_back();
    order->given_back();
}

// ---- 0x91b0c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ribbon_ends_made(uint8_t *self) {   // the rows at its two ends that the ribbon between them leaves out, fading away
    g_repeats_zzzzzzzi++;
    enum : uint32_t { HAS_NONE = 0x40, MESH = 0x140 };
    const Ribbon its{self};
    const int32_t &in_row = its.in_row, left_out = its.left_out(), rows = left_out * 2 + 2;
    const bool is_short = self[0x40] & HAS_NONE;   // (nothing between: the second end begins where the first does)
    const int32_t over = is_short ? 1 : its.many - rows + 1;
    if (is_short)
        for (int32_t i = 0; i < in_row; i++) its.row(left_out + 1).points[i].is = its.row(left_out).points[i].is;
    const auto after = [&](int32_t r) { return r < left_out || r >= its.many - left_out - 1 ? r + 1 : r + over; };
    const bool has_edge = its.has_edge();
    const int32_t many_corners = (left_out + 1) * in_row * 2 + (has_edge ? rows : 0), many_in_order = (in_row - 1) * left_out * 12 + (has_edge ? left_out * 12 : 0);
    Mesh *const corners = corners_for(many_corners, PARTS_LIT, its.ONCE);
    Corner *const all = (Corner *)corners->opened(many_corners);
    if (all) {
        Corner *to = all;
        for (int32_t r = 0; r < its.many; r = after(r))
            for (int32_t i = 0; i < in_row; i++) {
                const bool is_last = r == 0 || r == its.many - 1;
                *to++ = its.corner<&Ribbon::Row::picture_at_ends>(r, i, i == in_row - 1 || (is_last && i == in_row - 2) ? its.CLEAR : its.WHITE);
            }
        if (its.has_edge()) {
            const uint32_t colour = its.edge_colour();
            for (int32_t r = 0; r < its.many; r = after(r)) *to++ = its.edge<&Ribbon::Row::picture_at_ends, 21>(r, colour);
        }
        corners->closed();
    }
    Mesh *const order = order_for(many_in_order, its.ONCE);
    uint16_t *const which = (uint16_t *)order->opened(many_in_order);
    if (which) {
        uint16_t *to = which;
        int32_t first = 0;
        for (int32_t r = 0; r < its.many - 1; r = after(r), first++) {
            if (r == left_out) {   // (the first end's last)
                first += in_row - 1;
                continue;
            }
            for (int32_t i = 0; i < in_row - 1; i++, first++) its.squared_off(to, first, first + 1, first + in_row, first + in_row + 1);
        }
        if (its.has_edge()) {
            first += in_row;
            for (int32_t i = 0; i < rows - 1; i++, first++)
                if (i != left_out) its.squared_off(to, first, in_row * i, first + 1, in_row * (i + 1));
        }
        order->closed();
    }
    if (all && which) in<Mesh *>(self, MESH) = triangles(corners, order, (uint32_t)many_in_order, 0, (uint32_t)many_corners);
    corners->given_back();
    order->given_back();
}

// ---- 0x73c310 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t area_at(int32_t x, int32_t z) {   // (which of the keepers' areas it is in)
    struct Areas { uint8_t unknown[0x64]; int32_t across, along; const uint8_t *all; };
    enum : uint32_t { EACH_AREA = 0x18 };
    const Areas &its = *called<const Areas *>(0x491140);
    if (x < 0 || z < 0 || x >= its.across || z >= its.along) return -1;
    return *(const int32_t *)(its.all + (its.across * z + x) * EACH_AREA);
}
bool may_walk(int32_t x, int32_t z, int32_t area) {   // (what was found out about a tile is kept with it)
    enum : uint32_t { MAP = 0x12f468c, ACROSS_MAP = 8, TILES = 0x10, HOW_STEEP = 0x30 };
    enum : uint16_t { IS_GOOD = 0x80, GOOD_IS_KNOWN = 0x40, STEEP_IS_KNOWN = 0x100, IS_IN_ONE = 0x200, IN_ONE_IS_KNOWN = 0x400 };
    void *const map = at<void *>(MAP) ? at<void *>(MAP) : called<void *>(0x494470);
    const auto which = [&] { return in<int32_t>(map, ACROSS_MAP) * z + x; };
    uint16_t &tile = in<uint16_t *>(map, TILES)[which()];
    if (!(tile & IN_ONE_IS_KNOWN)) tile |= tell<uint8_t>(0x494920, map, x, z) ? IN_ONE_IS_KNOWN | IS_IN_ONE : IN_ONE_IS_KNOWN;
    if (!(tile & IS_IN_ONE) || tell<int32_t>(0x4948d0, map, x, z) != area) return false;
    if (!(tile & STEEP_IS_KNOWN)) {
        tile |= STEEP_IS_KNOWN;
        float &steep = in<float *>(map, HOW_STEEP)[which()];
        steep = kept(tell<Exact>(0x492ed0, map, x, z));
    }
    if (in<const float *>(map, HOW_STEEP)[which()] > 1.5f) return false;
    if (!(tile & GOOD_IS_KNOWN)) tile |= tell<uint8_t>(0x492730, map, x, z) ? GOOD_IS_KNOWN | IS_GOOD : GOOD_IS_KNOWN;
    return tile & IS_GOOD;
}
void __fastcall wanders_on(uint8_t *self) {   // on to the next tile that way, or stands and looks when there is no going there
    g_repeats_zzzzzzzi++;
    enum : uint32_t { WHERE = 0x80, MOVE = 0xb8, MOVED_FOR = 0xbc, FACES = 0x110, STEP = 0x194, WAY = 0x198, WAY_AT = 0x1a0, WAY_TO = 0x1a2, WAITS_FOR = 0x1a4, PLACE_KEPT = 0x4e0, IS_HELD = 0x518, KIND = 0x51c, AREA = 0x52c, CORNERS = 0x24, STOPS = 7, WALKS = 8 };
    if (in<int32_t>(self, IS_HELD) > 0) {
        tell(0x7cd220, self, 0u, 0u);
        in<float>(self, WAITS_FOR) = 1;
        return;
    }
    const Place here = in<Place>(self, WHERE);
    Cell now = {0, 0}, next = {0, 0};
    tell(0x8bcc90, grid_known(), here.x, here.z, &now.x, &now.z);
    int32_t way = ((uint8_t(__stdcall *)(uint32_t))0x7c3080)(in(self, FACES));
    if (!(luck() < 0.600000024f)) way = (int32_t)any() % 4;
    switch (way) {
    case 0: next = {(uint8_t)(now.x + 1), now.z}; break;
    case 1: next = {(uint8_t)(now.x - 1), now.z}; break;
    case 2: next = {now.x, (uint8_t)(now.z - 1)}; break;
    case 3: next = {now.x, (uint8_t)(now.z + 1)}; break;
    }
    void *const place = in<void *>(self, PLACE_KEPT);
    const int32_t area = in<int32_t>(self, AREA);
    const bool may = !(place && !tell<uint8_t>(0x7ae680, place, (uint32_t)next.x, (uint32_t)next.z)) && area_at(next.x, next.z) == area && may_walk(next.x, next.z, area);
    uint8_t *const grid = grid_known();
    const auto corners = [grid](const Cell &cell) { return in<const float *>(grid, CORNERS) + (grid[ACROSS] * cell.z + cell.x) * 6; };
    const auto is_even = [&] {   // (the two tiles are as high as each other where they meet)
        static const uint8_t FIRST[] = {3, 0, 1, 2}, OVER[] = {2, 0, 3, 1};
        const uint32_t one = (uint32_t)way <= 3 ? FIRST[way] : 0, two = OVER[one], three = OVER[two], four = OVER[three];
        const float *const mine = corners(now), *const its = corners(next);
        const auto differ = [](float a, float b) { return __builtin_fabsl((Exact)a - b) > 0.100000001f; };
        return !differ(mine[one], its[four]) && !differ(mine[two], its[three]);
    };
    const auto moves = [self](uint32_t step, uint32_t one, uint32_t other) {
        const uint32_t kind = in(self, KIND), move = kind == 1 ? one : kind == 2 ? other : 0;
        in(self, STEP) = step;
        if (in(self, MOVE) == move) return;
        in(self, MOVE) = move;
        in(self, MOVED_FOR) = 0;
    };
    if (!may || !is_even()) return moves(STOPS, 0x14d, 0x157);
    tell(0x7e5110, self + WAY, 2u);
    in<uint16_t>(self, WAY_AT) = 0;
    in<uint16_t>(self, WAY_TO) = 1;
    const auto middle = [&](const Cell &cell) {
        const float *const its = corners(cell);
        return Place{kept(((Exact)cell.x + 0.5f) * in<float>(grid, WIDE) + in<float>(grid, LEFT)), kept(((Exact)its[2] + its[1]) * 0.5f), kept(((Exact)cell.z + 0.5f) * in<float>(grid, DEEP) + in<float>(grid, FRONT))};
    };
    for (uint32_t i = 0; i < 2; i++) *(Place *)(in<uint8_t *>(self, WAY) + i * 0x10) = middle(i ? next : now);
    moves(WALKS, 0x14e, 0x158);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xaab280[] = {0x6a, 0xff, 0x68, 0xf0, 0x7c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZI::WaySearched", 0xaab280, first_0xaab280, (&way_searched), &g_repeats_zzzzzzzi);
static const uint8_t first_0x938e90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZI::EdgeStrip", 0x938e90, first_0x938e90, (&edge_strip), &g_repeats_zzzzzzzi);
static const uint8_t first_0x7f4f10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb1, 0xab, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZI::HelperMade", 0x7f4f10, first_0x7f4f10, (&helper_made), &g_repeats_zzzzzzzi);
static const uint8_t first_0x90cf00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZI::HillCut", 0x90cf00, first_0x90cf00, (&hill_cut), &g_repeats_zzzzzzzi);
static const uint8_t first_0x4351b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd0, 0x81, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZI::ArrowsDrawn", 0x4351b0, first_0x4351b0, (&arrows_drawn), &g_repeats_zzzzzzzi);
static const uint8_t first_0x7fa020[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZZZZI::WorkerGoesOn", 0x7fa020, first_0x7fa020, (&worker_goes_on), &g_repeats_zzzzzzzi);
static const uint8_t first_0x91abb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZI::RibbonMade", 0x91abb0, first_0x91abb0, (&ribbon_made), &g_repeats_zzzzzzzi);
static const uint8_t first_0x73c310[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZI::WandersOn", 0x73c310, first_0x73c310, (&wanders_on), &g_repeats_zzzzzzzi);
static const uint8_t first_0x91b0c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZI::RibbonEndsMade", 0x91b0c0, first_0x91b0c0, (&ribbon_ends_made), &g_repeats_zzzzzzzi);
