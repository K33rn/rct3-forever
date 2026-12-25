// Near twins once more: the queue of things laid flat over the picture, drawn as many at a time as are alike.
#include "card_buffers.h"
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zn;

// ---- the flat drawing's queue ---------------------------------------------------------------------------------------------------------------
enum Kind : uint8_t { PLAIN, PICTURED, WORDS, LINES, FADED, CLEARED };
struct Flat {   // one thing to draw, 0x40 bytes of the pool they all come from
    float left, top, right, bottom;
    uint8_t kind, more[3];
    uint16_t place, next;   // its own place in the pool, and the one after it
    float depth;
    uint32_t last[9];       // (what they are is up to the kind)
    float number(int i) const { return ((const volatile float *)last)[i]; }
};
struct Row { uint16_t first, end; };   // a list of them by their places
constexpr uint16_t NONE = 0xffff;
Flat *flat_at(uint32_t place) { return *(Flat *volatile *)0x12f84cc + place; }

Flat *taken_from(Row &row) {
    if (row.first == NONE) return nullptr;
    Flat *const it = flat_at(row.first);
    row.first = it->next;
    if (it->place == row.end) row.end = NONE;
    return it;
}
void given_back(Flat *it) {
    volatile uint16_t &spare = *(volatile uint16_t *)0x10eedb4;
    it->next = spare;
    spare = it->place;
}

struct Corner { float x, y, depth, one; uint32_t colour; };
struct PictureCorner { float x, y, depth, one; uint32_t colour, across, down; };
struct Letter { float left, top, right, bottom; uint32_t from_across, from_down, to_across, to_down; float depth; };
struct Line { uint8_t box[0x10]; uint32_t whose; const uint16_t *words; uint16_t length, no; uint32_t still; uint32_t first; int16_t letters, no_more; };
struct Point { float x, y; };
struct Stroke { Point from, to; uint32_t colour; float depth; };
static_assert(sizeof(Flat) == 0x40 && sizeof(Letter) == 0x24 && sizeof(Line) == 0x28 && sizeof(Stroke) == 0x18, "as the game has them");
constexpr uint32_t PLAIN_CORNERS = 0x202, PICTURE_CORNERS = 0x1202, TELLER = 0x12f8620;
constexpr float HARDLY = 1e-6f;

inline Exact size_of(Exact v) { return __builtin_fabsl(v); }
inline float depth_of(float depth) { return depth >= 0 ? depth : 0.5f; }
inline Exact apart(const Point &a, const Point &b) {
    const Exact x = (Exact)a.x - b.x, y = (Exact)a.y - b.y;
    return size_of(root(x * x + y * y));
}

// Where a line that starts inside `box` leaves it.
Point way_out(const Flat &box, const Point &from, const Point &to) {
    const Exact x = (Exact)to.x - from.x, y = (Exact)to.y - from.y;
    const float rise = kept(y);
    Point out = {x > 0 ? box.right : box.left, y > 0 ? box.bottom : box.top};
    float by_x = 1, by_y = 1;
    if (size_of(x) > HARDLY) by_x = kept((out.x - (Exact)from.x) / x);
    if (size_of(rise) > HARDLY) by_y = kept((out.y - (Exact)from.y) / rise);
    if (by_x < by_y) out.y = kept((Exact)by_x * rise + from.y);
    else out.x = kept(by_y * x + from.x);
    return out;
}

// The part of a line between two points outside `box` that is in it: the two places it crosses, the further ones when it seems to be more.
struct Crossing {
    Point ends[2];
    int found = 0;
    void add(float x, float y) {
        const Point here = {x, y};
        if (found < 2) {
            ends[found++] = here;
            return;
        }
        const Exact first = apart(here, ends[0]);
        const float second = kept(apart(here, ends[1])), now = kept(apart(ends[1], ends[0]));
        const Exact both = second + first;
        const float round_by = kept(both);
        if (both > now + first && (Exact)now + second < round_by) ends[0] = here;
    }
    // whether the line gets to an edge before its end (`how_far`), and where it is then between two others
    static bool is_on_line(Exact how_far) { return how_far >= 0 && kept(how_far) <= 1; }
    static bool is_between(Exact v, float least, float most) { return v >= least && kept(v) <= most; }

    Crossing(const Flat &box, const Point &a, const Point &b) {
        const float x = kept((Exact)b.x - a.x);
        const Exact y = (Exact)b.y - a.y;
        if (size_of(x) > HARDLY) {
            const Exact each = 1.0f / (Exact)x;
            const Exact to_left = ((Exact)box.left - a.x) * each;
            if (is_on_line(to_left)) {
                const Exact there = kept(to_left) * y + a.y;
                if (there >= box.top && there <= box.bottom) add(box.left, kept(there));
            }
            const float to_right = kept(((Exact)box.right - a.x) * each);
            if (is_on_line(to_right)) {
                const Exact there = to_right * y + a.y;
                if (is_between(there, box.top, box.bottom)) add(box.right, kept(there));
            }
        }
        if (size_of(y) > HARDLY) {
            const Exact each = 1.0f / y;
            const Exact to_top = ((Exact)box.top - a.y) * each;
            if (is_on_line(to_top)) {
                const Exact there = (Exact)kept(to_top) * x + a.x;
                if (is_between(there, box.left, box.right)) add(kept(there), box.top);
            }
            const float to_bottom = kept(((Exact)box.bottom - a.y) * each);
            if (is_on_line(to_bottom)) {
                const Exact there = (Exact)to_bottom * x + a.x;
                if (is_between(there, box.left, box.right)) add(kept(there), box.bottom);
            }
        }
    }
};

// The picture drawn on, and the flat things put on it by where they are in it.
struct Canvas {
    void *const device = at<void *>(0x13d0db8);
    float down, across, high;

    int32_t told(void *surface, uint32_t slot) const { return ask<int32_t>(surface, slot); }
    Canvas() {
        const uint8_t *const view = at<const uint8_t *>(0x12f83f0);
        const float *const edges = (const float *)(view + 0x7c);   // left, top, right, bottom
        void *const tall = ask<void *>(device, 0xcc), *const wide = ask<void *>(device, 0xcc);
        const float width = kept((Exact)edges[2] - edges[0]);
        down = kept(told(tall, 8) / ((Exact)edges[3] - edges[1]));
        across = kept(told(wide, 4) / (Exact)width);
        high = kept(told(ask<void *>(device, 0xcc), 8));
    }
    float x(float v) const { return kept((Exact)across * v - 0.5f); }
    float y(float v) const { return kept(high - (Exact)down * v - 0.5f); }   // (up is up)

    template <class F> static bool each_of(Flat *first, Row &row, F f) {
        Flat *it = first;
        do {
            f(*it);
            if (it != first) given_back(it);
            it = taken_from(row);
        } while (it);
        return true;
    }
    template <class C> static void put(C *&to, float x, float y, float depth, uint32_t colour) {
        to->x = x, to->y = y, to->depth = depth, to->one = 1, to->colour = colour;
        to++;
    }
    static void put(PictureCorner *&to, float x, float y, float depth, uint32_t colour, uint32_t across, uint32_t down) {
        to->across = across, to->down = down;
        put(to, x, y, depth, colour);
    }
    // four corners of a picture: `part` is left, top, right and bottom in it
    void put_picture(PictureCorner *&to, const float *box, float depth, const uint32_t (&colours)[4], const uint32_t (&part)[4]) const {
        const float left = x(box[0]), top = y(box[1]), right = x(box[2]), bottom = y(box[3]);
        put(to, left, top, depth, colours[0], part[0], part[1]);
        put(to, right, top, depth, colours[1], part[2], part[1]);
        put(to, left, bottom, depth, colours[2], part[0], part[3]);
        put(to, right, bottom, depth, colours[3], part[2], part[3]);
    }

    // Card memory filled by `fill`; false when there is none to be had.
    template <class T, class F> static bool filled(void *buffer, uint32_t count, F fill) {
        T *const to = card_opened<T>(buffer, count);
        if (to) fill(to);
        card_closed(buffer);
        return to != nullptr;
    }
    // shown once `look` has said what with
    template <class F> void show(uint32_t shape, void *corners, void *order, F look) const {
        void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(
            shape, corners, order, 0x40000000, 0, 0, 0, 0, 0, 0);
        look();
        tell(0xcd6480, (void *)TELLER);
        ask(device, 0x44, drawn);
        tell(0xcd63a0, (void *)TELLER, drawn, 1u);
        if (!--field<uint16_t>(drawn, 4)) ask(drawn, 4);
    }
    // `count` squares of two triangles: their corners by `fill`
    template <class C, class F, class D> void show_squares(int32_t count, uint32_t format, F fill, D draw) const {
        void *const corners = card_vertices(count * 4, format);
        bool is_ready = filled<C>(corners, count * 4, fill);
        void *const order = card_numbers(count * 6);
        is_ready &= filled<uint16_t>(order, count * 6, [count](uint16_t *to) {
            for (int32_t i = 0; i < count; i++, to += 6) {
                const uint16_t corner = (uint16_t)(i * 4);
                to[0] = corner, to[1] = to[4] = corner + 2, to[2] = to[3] = corner + 1, to[5] = corner + 3;
            }
        });
        if (is_ready) draw(corners, order);
        card_dropped(corners), card_dropped(order);
    }
    void look_like(uint32_t material, uint32_t with) const { ask(device, 0xac, material, with); }

    void plain(Flat *first, Row &row, int32_t count) const {
        show_squares<Corner>(count, PLAIN_CORNERS, [&](Corner *to) {
            each_of(first, row, [&](const Flat &it) {
                const float left = x(it.left), top = y(it.top), right = x(it.right), bottom = y(it.bottom), depth = depth_of(it.depth);
                put(to, left, top, depth, it.last[0]), put(to, right, top, depth, it.last[1]);
                put(to, left, bottom, depth, it.last[2]), put(to, right, bottom, depth, it.last[3]);
            });
        }, [&](void *corners, void *order) { show(3, corners, order, [&] { look_like(at<uint32_t>(0x12f84b0), at<uint32_t>(0x13d0e34)); }); });
    }
    void pictured(Flat *first, Row &row, int32_t count) const {
        show_squares<PictureCorner>(count, PICTURE_CORNERS, [&](PictureCorner *to) {
            each_of(first, row, [&](const Flat &it) {
                put_picture(to, &it.left, depth_of(it.depth), {it.last[4], it.last[5], it.last[6], it.last[7]}, {it.last[0], it.last[1], it.last[2], it.last[3]});
            });
        }, [&](void *corners, void *order) { show(3, corners, order, [&] { look_like(first->last[8], at<uint32_t>(0x13d0e34)); }); });
    }

    // the first of the parts something kept has, if any
    static uint8_t *first_part(uint32_t of) { return field<uint16_t>((void *)(uintptr_t)of, 0x30) ? **(uint8_t ***)inside((uint8_t *)(uintptr_t)of, 0x34) : nullptr; }
    // (how a picture is drawn; the game gives fourteen or so further numbers that are never read)
    static uint32_t material(uint32_t made_by, uint32_t *room, uint32_t *picture, uint32_t *with) {
        uint8_t unsaid = 0;
        uint8_t *const u = &unsaid;
        return tell(made_by, room, picture, with, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    }

    // Words: laid out into lines of letters first, then the letters shown a page of their font's pictures at a time.
    static int32_t laid_out(Flat *it, int32_t lines_before) {   // (0x6942a0 takes the thing in ebx)
        int32_t lines = lines_before;
        uint32_t function = 0x6942a0;
        __asm__ volatile("pushl %%eax\n\tcalll *%%ecx" : "+a"(lines), "+b"(it), "+c"(function) : : "edx", "memory", "cc", "st", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
        return lines;
    }
    void words(Flat *first, Row &row) const {
        *(volatile uint32_t *)0x12f84c4 = 0;
        uint8_t *const font = (uint8_t *)(uintptr_t)first->last[1];
        int32_t lines = 0;
        each_of(first, row, [&](Flat &it) { lines += laid_out(&it, lines); });
        const auto pages = [font] { return first_part(field(font, 0x14)); };
        const int32_t page_count = *(int32_t *)inside(pages(), 4);
        const auto each_letter = [&](int32_t page, auto f) {
            for (int32_t i = 0; i < lines; i++) {
                const Line &line = at<const Line *>(0x12f84d4)[i];
                const uint32_t colour = line.letters > 0 ? flat_at(line.whose)->last[4] : 0;
                for (int32_t k = 0; k < line.letters; k++)
                    if (at<const int32_t *>(0x12f8604)[line.first + k] == page) f(line.first + k, colour);
            }
        };
        for (int32_t page = 0; page < page_count; page++) {
            int32_t count = 0;
            each_letter(page, [&](uint32_t, uint32_t) { count++; });
            if (!count) continue;
            show_squares<PictureCorner>(count, PICTURE_CORNERS, [&](PictureCorner *to) {
                each_letter(page, [&](uint32_t i, uint32_t colour) {
                    const Letter &it = at<const Letter *>(0x12f8648)[i];
                    put_picture(to, &it.left, depth_of(it.depth), {colour, colour, colour, colour}, {it.from_across, it.from_down, it.to_across, it.to_down});
                });
            }, [&](void *corners, void *order) {
                show(3, corners, order, [&] {
                    uint32_t picture = (*(const uint32_t **)pages())[page], room[8];
                    look_like(at<uint32_t>(0x12f84b4), material(0x431070, room, &picture, nullptr));
                });
            });
        }
    }

    // Lines through points, only what is inside each one's box.
    void lines(Flat *first, Row &row) const {
        int32_t count = 0;
        const auto add = [&count](const Point &from, const Point &to, const Flat &it) {
            if (count >= at<int32_t>(0x12f85e8)) tell(0x6919a0, (void *)0x12f85e4, count + 0x400);
            Stroke &made = at<Stroke *>(0x12f85e4)[count++];
            made.from = from, made.to = to, made.colour = it.last[6], made.depth = it.depth;
        };
        each_of(first, row, [&](Flat &it) {
            const Point *const points = at<const Point *>(0x12f85ec) + it.last[5];
            const auto placed = [&](const Point &p) { return Point{kept((Exact)p.x * it.number(2) + it.number(0)), kept((Exact)p.y * it.number(3) + it.number(1))}; };
            const auto is_inside = [&](const Point &p) { return tell<uint8_t>(0xbe7780, &it, &p) != 0; };
            Point a = placed(points[0]);
            bool was_inside = is_inside(a);
            for (int32_t i = 1; i < (int32_t)it.last[4]; i++) {
                const Point b = placed(points[i]);
                const bool now_inside = is_inside(b);
                if (was_inside) add(a, now_inside ? b : way_out(it, a, b), it);
                else if (now_inside) add(way_out(it, b, a), b, it);
                else if (!(a.x < it.left && b.x < it.left) && !(a.x > it.right && b.x > it.right) && !(a.y < it.top && b.y < it.top) && !(a.y > it.bottom && b.y > it.bottom)) {
                    const Crossing cut(it, a, b);
                    if (cut.found == 2) add(cut.ends[0], cut.ends[1], it);
                }
                a = b, was_inside = now_inside;
            }
        });
        if (!count) return;
        void *const corners = card_vertices(count * 2, PLAIN_CORNERS);
        if (filled<Corner>(corners, count * 2, [&](Corner *to) {
                for (int32_t i = 0; i < count; i++) {
                    const Stroke &it = at<const Stroke *>(0x12f85e4)[i];
                    const float depth = depth_of(it.depth);
                    put(to, x(it.from.x), y(it.from.y), depth, it.colour), put(to, x(it.to.x), y(it.to.y), depth, it.colour);
                }
            }))
            show(1, corners, nullptr, [&] { look_like(at<uint32_t>(0x12f84b0), at<uint32_t>(0x13d0e34)); });
        card_dropped(corners);
    }

    // Pictures in front of everything, whose device setting 9 is off meanwhile.
    void faded(Flat *first, Row &row, int32_t count) const {
        show_squares<PictureCorner>(count, PICTURE_CORNERS, [&](PictureCorner *to) {
            each_of(first, row, [&](const Flat &it) {
                const uint32_t colour = it.last[5];
                put_picture(to, &it.left, 0.01f, {colour, colour, colour, colour}, {it.last[0], it.last[1], it.last[2], it.last[3]});
            });
        }, [&](void *corners, void *order) {
            const uint32_t before = ask(device, 0xa0, 9u);
            ask(device, 0xa4, 9u, 0u);
            show(3, corners, order, [&] {
                uint32_t picture = (uint32_t)(uintptr_t)first_part(first->last[4]), with = first->last[6], room[8];
                look_like(at<uint32_t>(0x12f84b8), material(0x696000, room, &picture, &with));
            });
            ask(device, 0xa4, 9u, before);
        });
    }

    // Boxes of the picture made one colour, in whole dots.
    void cleared(Flat *first, Row &row, int32_t count) const {
        if (at<int32_t>(0x12f85f8) < count) tell(0x691710, (void *)0x12f85f4, count);
        const auto up_from = [](float v) {
            Exact r = v;
            __asm__("frndint" : "+t"(r));
            return !((Exact)v > r) ? r : r + 1.0f;
        };
        int32_t i = 0;
        each_of(first, row, [&](const Flat &it) {
            int32_t *const box = at<int32_t *>(0x12f85f4) + 4 * i++;
            box[0] = whole(kept(below(kept((Exact)it.left * across)))), box[1] = whole(kept(below(kept(high - (Exact)it.bottom * down))));
            box[2] = whole(kept(up_from(kept((Exact)it.right * across)))), box[3] = whole(kept(up_from(kept(high - (Exact)it.top * down))));
        });
        ask(device, 0x50);
        ask(device, 0x3c, count, at<uint32_t>(0x12f85f4), 2u, 0u, first->last[0], 0u);
        ask(device, 0x34);
    }
};

// 0x696220: the things in `row`, `count` of them and all alike, drawn at once
inline void drawn_at_once(Row &row, int32_t count) {
    const Canvas canvas;
    Flat *const first = taken_from(row);
    switch (first->kind) {
    case PLAIN: canvas.plain(first, row, count); break;
    case PICTURED: canvas.pictured(first, row, count); break;
    case WORDS: canvas.words(first, row); break;
    case LINES: canvas.lines(first, row); break;
    case FADED: canvas.faded(first, row, count); break;
    case CLEARED: canvas.cleared(first, row, count); break;
    }
    given_back(first);
}
void __stdcall row_drawn(Row *row, int32_t count) {
    g_repeats_zn++;
    drawn_at_once(*row, count);
}

bool is_alike(const Flat &a, const Flat &b) {
    if (a.kind != b.kind) return false;
    switch (a.kind) {
    case PICTURED: return a.last[8] == b.last[8];
    case WORDS: return a.last[1] == b.last[1];
    case FADED: return a.last[4] == b.last[4] && a.last[6] == b.last[6];
    case CLEARED: return a.number(0) == b.number(0);
    default: return true;
    }
}
// 0x697f90
void __cdecl queue_drawn() {
    g_repeats_zn++;
    Row &waiting = *(Row *)0x10eedcc;
    while (Flat *const first = taken_from(waiting)) {
        first->next = NONE;
        Row alike = {first->place, first->place};
        int32_t count = 1;
        while (waiting.first != NONE && is_alike(*flat_at(waiting.first), *first)) {
            Flat *const it = taken_from(waiting);
            if (alike.first == NONE) alike.first = it->place;
            else flat_at(alike.end)->next = it->place;
            alike.end = it->place;
            it->next = NONE;
            count++;
        }
        drawn_at_once(alike, count);
    }
    *(volatile uint32_t *)0x12f84c0 = 0, *(volatile uint32_t *)0x12f84bc = 0;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x696220[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0xfc, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZN::RowDrawn", 0x696220, first_0x696220, (&row_drawn), &g_repeats_zn);
static const uint8_t first_0x697f90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0x28, 0x01, 0x00, 0x00, 0x66, 0xa1};
REWRITE("RepeatsZN::QueueDrawn", 0x697f90, first_0x697f90, (&queue_drawn), &g_repeats_zn);
