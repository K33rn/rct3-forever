// A famous guest's wish watched, the piece to be built shown again, a line of text drawn with pictures in it, files looked for beside and inside an
// archive, a new animal and a new person put in, a couple's dance gone on with, a shader's colours given (tested by tools/equiv/tests/repeats_zzzzzzzc.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzc;

void remark_to_all(void *guest, uint32_t what) {   // (about nothing)
    enum : uint32_t { REMARKS = 0xe0, BYTES = 0x2c, FIRST = 4, SECOND = 0x18 };
    call_in_place(in(*(void **)guest, REMARKS), guest, BYTES, [](uint8_t *area, void *its) {
        in_place::reference_null((uint32_t *)(area + SECOND));
        in_place::reference_null((uint32_t *)(area + FIRST));
        *(uint32_t *)area = *(const uint32_t *)its;
    }, &what);
}

// ---- 0x6f7ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall wish_watched(uint8_t *self, const float *time) {   // told of before the day comes; while the guest is there, each thing that they look at counted
    g_repeats_zzzzzzzc++;
    enum : uint32_t { ALL_WISHES = 0x13060fc, WHOLE = 0x64, LEVEL = 0x20, GUEST = 0x10, GUEST_KIND = 0x130abd4, IS_TOLD = 0x60, IS_TOLD_LATE = 0x61, WAITS = 0x68, WATCHES = 0x6c, LITTER_WEIGHT = 0x70, MEAN = 0x78, WEIGHT = 0x7c, HAS_SAT = 0x80, NEAR_BY = 0x84,
                      NEAR_MANY = 0x88, IS_NEAR = 0x8c, LEAST = 0x94, LATE_WEIGHT = 0xa0, HAS_EATEN = 0xa8, BINS_WEIGHT = 0xac, SEEN = 0xb0, MANY_SEEN = 0xb4, SEEKS = 0xb8, IS_OVER = 0xcc, DAY = 0xd8, PASSED = 0xc };
    enum Watches : uint32_t { LITTER = 1, MEANS = 2, SITS = 4, NEARS = 8, RIDES = 0x10, LATE = 0x20, EATS = 0x80, BROKEN = 0x100, SIGHTS = 0x200, ENTERS = 0x400 };
    enum Guest : uint32_t { PLACE = 0x80, DOES = 0x190, AT_WHAT = 0x1c0 };
    const float WEEK_BEFORE = 90, MONTH_BEFORE = 360, EACH = 5;
    uint8_t *const whole_wish = self - WHOLE;
    const auto now = [] { return in<float>(times(), 0x48); };
    const auto day = [self]() -> float & { return in<float>(self, DAY); };
    const auto told = [&](uint32_t name) { call_in_place_fast(0x620470, name, 0, 0x14, [](uint8_t *area, void *wish) { in_place::reference_to((uint32_t *)area, wish); }, whole_wish); };
    if (!at(ALL_WISHES))
        if (void *const room = memory(0x48)) tell(0x6ef4f0, room, 0u);
    if (in(self - LEVEL, 0) != of(0x6ef4a0, at<void *>(ALL_WISHES))) {
        if (!self[IS_OVER] && !(now() < day())) day() = kept((Exact)day() + MONTH_BEFORE);
        return;
    }
    const auto its_guest = [self] { return in<void *>(in<void *>(self, GUEST), 0xc); };
    if (!its_guest() && !self[IS_OVER]) {
        if (!self[IS_TOLD_LATE] && !(now() < (Exact)day() - WEEK_BEFORE)) {
            told((uint32_t)(uintptr_t) "VIPCondition_WeekNotice");
            self[IS_TOLD_LATE] = 1;
        }
        if (!self[IS_TOLD] && !self[IS_TOLD_LATE] && !(now() < (Exact)day() - MONTH_BEFORE)) {
            told((uint32_t)(uintptr_t) "VIPCondition_MonthNotice");
            self[IS_TOLD] = 1;
        }
        if (!(now() < day())) {
            of(0x6f7330, whole_wish);
            self[IS_TOLD] = self[IS_TOLD_LATE] = 0;
        }
    }
    uint8_t *const guest = part_of(self + GUEST, GUEST_KIND);
    if (!guest) return;
    const Exact waits = (Exact)in<float>(self, WAITS) - time[PASSED / 4];
    in<float>(self, WAITS) = kept(waits);
    if (!(waits < 0)) return;
    in<float>(self, WAITS) = kept(waits + EACH);
    tell(0x7f8620, guest, kept(ask<Exact>(guest, 0x34) * 0.02f));
    const auto watches = [self](uint32_t what) { return (in(self, WATCHES) & what) != 0; };
    const auto likes_less = [guest](Exact by) { tell(0x7f8660, guest, kept(1.0f / by)); };
    const auto does = [guest](uint32_t what) { return in(guest, DOES) == what; };
    const auto at_what = [guest] { return in<void *>(in<void *>(guest, AT_WHAT), 0xc); };
    struct Here { uint32_t x; float y, z; };   // (as numbers, but for the first)
    const auto here_is = [guest] { return Here{in(guest, PLACE), kept((Exact)in<float>(guest, PLACE + 4)), kept((Exact)in<float>(guest, PLACE + 8))}; };
    const auto litter_about = [&here_is](int32_t *kinds, float reach) {
        const Here here = here_is();
        return ((int32_t(__fastcall *)(const void *, int32_t *, float))0x79c0a0)(&here, kinds, reach);
    };
    if (watches(LITTER)) {
        const int32_t many = litter_about(nullptr, 2.5f);
        if (many > 0) {
            remark_to_all(guest, 0x6c);
            likes_less((Exact)(many < 4 ? 3.0f : 1.0f) * in<float>(self, LITTER_WEIGHT));
        }
    }
    if (watches(BROKEN)) {
        int32_t kinds[6] = {};
        litter_about(kinds, 6);
        const int32_t many = kinds[5] + kinds[4] + kinds[3];
        if (many > 0) {
            remark_to_all(guest, 0xd2);
            likes_less((Exact)(many < 8 ? 5.0f : 1.0f) * in<float>(self, BINS_WEIGHT));
        }
    }
    if (watches(SIGHTS)) {
        struct Sight { uint8_t unknown[4]; void *what; uint32_t unknown8[3]; };
        static_assert(sizeof(Sight) == 0x14);
        const auto last_is_found = [self] { return in(in<Sight *>(self, SEEN)[in<int32_t>(self, MANY_SEEN) - 1].what, 0xc) != 0; };
        if (!last_is_found()) {
            void *const ride = of<void *>(0x4bd9d0, at_what());
            const uint32_t at_ride = ride ? of(0xbaef20, ride) : (uint32_t)-2;
            const Here here = here_is();
            struct Search {
                uint32_t room[0xb];
                ~Search() { of(0x6f2640, this); }
            } search;
            tell(0x6f2490, &search, 30.0f, &here, self + SEEKS, self + SEEN, at_ride);
            tell(0xb6c2e0, at<void *>(0x13ceee8), &search);
            if (last_is_found()) remark_to_all(guest, 0xd3);
        }
    }
    if (watches(MEANS)) {   // (what was before counts less and less)
        float &mean = in<float>(self, MEAN), &weight = in<float>(self, WEIGHT);
        const float before = kept((Exact)weight * 0.99f);
        mean = kept(of<Exact>(0x7f8350, guest) * 0.01f + (Exact)before * mean);
        const Exact all = (Exact)before + 0.01f;
        weight = kept(all);
        mean = kept(mean / all);
    }
    if (watches(EATS) && does(0x103)) self[HAS_EATEN] = 1;
    if (watches(SITS) && does(0x13)) self[HAS_SAT] = 1;
    if (watches(NEARS)) {
        const uint32_t x = in(guest, PLACE), z = in(guest, PLACE + 8);
        uint8_t cell_x, cell_z;
        tell(0x8bcc90, grid_there(), x, z, &cell_x, &cell_z);
        const uint32_t what = in(self, NEAR_BY);
        const Exact found = tell<Exact>(0x840740, called<void *>(0x841750), (uint32_t)cell_x, (uint32_t)cell_z, what);
        if (!(found < (Exact)in<int32_t>(self, NEAR_MANY))) self[IS_NEAR] = 1;
    }
    if (watches(RIDES) && does(8) && at_what())
        if (uint8_t *const ride = of<uint8_t *>(0x448200, at_what())) {
            struct { float is; uint32_t unknown[6]; uint8_t is_known, more[0x17]; } rated;
            tell(0x6f0f60, &rated, ride + 0x230);
            if (rated.is_known && !(rated.is < in<float>(self, LEAST))) tell(0x6f7840, whole_wish, ride);
        }
    if (watches(ENTERS) && does(0xa) && at_what())
        if (void *const ride = of<void *>(0x4bd9d0, at_what())) tell(0x6f7900, whole_wish, ride);
    if (watches(LATE) && does(8) && at_what())
        if (uint8_t *const stall = of<uint8_t *>(0x436660, at_what())) {
            enum : uint32_t { OPENS = 0x140, IS_SHUT = 0x3c, IS_BROKEN = 0x5c };
            if (ask<uint8_t>(stall + OPENS, IS_SHUT) || ask<uint8_t>(stall + OPENS, IS_BROKEN)) likes_less(in<float>(self, LATE_WEIGHT));
        }
    of(0x7f86d0, guest);
}

// ---- 0x4f41c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Linked { Linked *next, *before; uint8_t *its; };
uint8_t *first_of(const Linked *all) { return all->next && all ? all->its : nullptr; }
uint8_t *last_of(const Linked *all) { return all->before && all ? all->its : nullptr; }
void __thiscall piece_shown_again(uint8_t *self, uint8_t is_told) {   // the ghost of what would be built next, turned and raised as it will be, and what may be chosen with it
    g_repeats_zzzzzzzc++;
    enum : uint32_t {
        OWN_LOOK = 0x12c, OWN_LINE = 0x13c, MODE = 0x144, VIEW = 0x148, EDGE = 0x1cc, HIGHEST = 0x1d8, CHAIN = 0x1e4, SLOPE = 0x1f4, BANK = 0x204, BUTTON = 0x214, RIDE_IS = 0x5cc, LINES = 0x5d0, LINE = 0x5d4, SHAPES = 0x5d8, WANTED = 0x5dc, WANTED_HOW = 0x5e0,
        ITS_WAY = 0x5e4, CHOSEN = 0x60c, IS_NEW = 0x610, CHOSEN_AT = 0x614, WHICH = 0x620, IS_SPLIT = 0x658, GHOST = 0x65c, IS_BACKWARDS = 0x668, FROM = 0x670, TO = 0x6b0, PIECES = 0x7c8
    };
    enum Mode : uint32_t { JOINS = 3, REPLACES = 4, MOVES = 6 };
    enum Looks : uint32_t { FREE = 1, JOINED = 2, BARRED = 3 };
    const auto view = [self] { return in<uint8_t *>(self, VIEW); };
    const auto ghost = [self] { return in<uint8_t *>(self, GHOST); };
    const auto ride = [self] { return in<uint8_t *>(self, RIDE_IS); };
    const auto chosen_is = [self](void *piece) { in<void *>(self, CHOSEN) = piece; };
    const auto looks = [&](uint32_t end, uint32_t how) { ask(ghost(), 0x14, end, how); };
    tell(0x4bb920, view(), 0u, -1);
    deleted(ghost());
    void *const its_view = view();
    in(self, GHOST) = 0;
    tell(0x4bbae0, its_view, 0u);
    if (in(self, WANTED)) {
        chosen_is(nullptr);
        for (const Linked *piece = in<const Linked *>(self, PIECES); piece->next && piece; piece = piece->next) {
            void *const its = piece->its;
            if (!tell<uint8_t>(0x5890f0, its, in(self, WANTED), in(self, WANTED_HOW), self + ITS_WAY)) continue;
            chosen_is(of<void *>(0x588f70, its));
            in(self, WHICH) = 0;
        }
        if (uint8_t *const found = in<uint8_t *>(self, CHOSEN)) {
            if (!self[IS_NEW]) tell(0x5d04a0, in<void *>(found, 0x18), self + ITS_WAY);
        } else in(self, WANTED) = 0;
    }
    if (!in(self, WANTED)) {
        if (!of<uint8_t>(0x5d1370, self + ITS_WAY)) chosen_is(nullptr);
        else {
            chosen_is(tell<void *>(0x5d1d30, in<void *>(self, SHAPES), self + ITS_WAY));
            in(self, WHICH) = 0;
        }
    }
    const uint32_t mode = in(self, MODE);
    uint8_t *const chosen = mode == MOVES ? *in<uint8_t **>(self, CHOSEN_AT) : in<uint8_t *>(self, CHOSEN);
    if (!chosen) {
        if (mode == JOINS || mode == FREE) tell(0x4f3cf0, self, (uint32_t)JOINED);
    } else {
        enum : uint32_t { TRACK = 0x6f4, TRACK_ENDS = 0x40, TRACK_FROM = 0x44, TRACK_RISE = 0x198, ITS_SHAPE = 0x18 };
        if (!in(self, WANTED)) self[IS_NEW] = 1;
        void *made = nullptr;
        if (void *const room = memory(0x44)) {
            uint8_t *const of_ride = ride(), *const track = of_ride ? in<uint8_t *>(of_ride, TRACK) : nullptr;
            const uint32_t from = track ? in(track, TRACK_FROM) : 0, has_ends = track && in(track, TRACK_ENDS);
            made = tell<void *>(0x844c40, room, chosen, has_ends, from, of_ride, 1u);
        }
        void *const of_ride = ride();
        in<void *>(self, GHOST) = made;
        tell(0x844760, made, of_ride);
        uint8_t *const seen_in = view();
        seen_in[0x3b3] = in(self, MODE) == MOVES;
        seen_in[0x3b2] = 1;
        tell(0x4ef0e0, self, chosen);
        void *const shape = in<void *>(chosen, ITS_SHAPE);
        struct Put { Place is; uint32_t w; } place, origin;
        place.w = NO_NUMBER;
        Turn turn = UNTURNED;
        const auto measured = [&](uint32_t to) {   // from the ghost's own middle, higher where the track says so
            origin.w = NO_NUMBER;
            tell(0x843c30, ghost(), &origin);
            place.is = {kept((Exact)place.is.x - origin.is.x), kept((Exact)place.is.y - origin.is.y), kept((Exact)place.is.z - origin.is.z)};
            void *const track = in<void *>(ride(), TRACK);
            const uint8_t rails = of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, track))[1];
            const Exact rise = rails >= 2 ? in<float>(track, TRACK_RISE) : 0.0f;
            place.is.y = kept(rise + place.is.y);
            in<Matrix>(self, to) = placed_at(turn, &place);
        };
        const float middle = kept(of<Exact>(0x5d03d0, shape) * 0.5f);
        tell(0x5d0420, shape, middle, &place, &turn);
        measured(FROM);
        place.is = *tell<const Place *>(0x5cfd40, shape, &origin, (uint32_t)self[IS_BACKWARDS]);
        Turn room;
        const Turn &at_end = *tell<const Turn *>(0x5d00f0, shape, &room, (uint32_t)self[IS_BACKWARDS]);
        for (uint32_t r = 0; r < 3; r++) memcpy(turn.rows[r], at_end.rows[r], sizeof(Bits));
        measured(TO);
        const uint32_t how_it_is = in(self, MODE);
        if (how_it_is == REPLACES) looks(0, BARRED), looks(1, BARRED);
        else if (how_it_is == JOINS) {
            enum : uint32_t { ONE_LOOK = 0x34, OTHER_LOOK = 0x3c, AFTER = 0x3c, AFTER_IS_LAST = 0x40, BEFORE = 0x34, BEFORE_IS_LAST = 0x38, LAST_ENDS = 0x10, RIDE_KEPT = 0x360 };
            tell(0x846a50, in<void *>(ghost(), ONE_LOOK), self + OWN_LOOK);
            if (void *const other = in<void *>(ghost(), OTHER_LOOK)) tell(0x846a50, other, self + OWN_LOOK);
            looks(0, JOINED);
            const uint8_t is_backwards = self[IS_BACKWARDS];
            uint8_t *const end = is_backwards ? last_of(in<const Linked *>(chosen, LAST_ENDS)) : first_of(in<const Linked *>(chosen, 0));
            void *joined = in<void *>((void *)end, is_backwards ? BEFORE : AFTER);
            uint8_t is_last = end[is_backwards ? BEFORE_IS_LAST : AFTER_IS_LAST];
            if (!joined) {
                uint8_t *const of_what = reference(ride(), RIDE_KEPT).its<RIDE>();
                if (void *const next = tell<void *>(0x5d1080, chosen, of_what)) {
                    const uint8_t is_before = self[IS_BACKWARDS];
                    const auto its_end = [&] { return is_before ? of<uint8_t *>(0x4efd40, next) : first_of(in<const Linked *>(next, 0)); };
                    joined = in<void *>(its_end(), is_before ? BEFORE : AFTER);
                    is_last = its_end()[is_before ? BEFORE_IS_LAST : AFTER_IS_LAST];
                }
            }
            looks(1, joined ? FREE : BARRED);
            if (joined) tell(0x5ea110, of<void *>(0x5bffe0, joined), (uint32_t)!is_last, self + OWN_LINE);
            else tell(0x59db10, in<void *>(self, LINES), in(self, LINE), (uint32_t)self[IS_BACKWARDS], self + OWN_LINE);
        }
        uint32_t shown_as = in(self, MODE);
        if (shown_as == MOVES) {
            looks(0, BARRED), looks(1, BARRED);
            shown_as = in(self, MODE);
        } else if (shown_as != REPLACES) shown_as = self[IS_SPLIT] ? FREE : BARRED;
        tell(0x4f3cf0, self, shown_as);
        if (is_told && in(self, MODE) != FREE) tell(0x4ee8f0, self, ghost());
    }
    bool has_bank = false, has_slope = false, has_chain = false;
    if (chosen) {
        enum : uint32_t { LOOK = 8, KIND = 0x10, FLAGS = 0x18, CAN_BANK = 0x1000000, CAN_SLOPE = 0x100, TRACK = 0x6f4, CHAINS = 0xb0 };
        void *const look = in<void *>(in<void *>(chosen, 0x18), LOOK);
        const uint32_t kind = in(look, KIND), flags = in(look, FLAGS);
        has_bank = kind == 1 || kind == 2 || (flags & CAN_BANK);
        has_slope = (flags & CAN_SLOPE) != 0;
        has_chain = ride() && in(in<void *>(ride(), TRACK), CHAINS);
    }
    float right = in<float>(child(self, HIGHEST), X0);
    const auto has_button = [&](bool is_there, uint32_t which) {   // (the window no wider than to the first of those that are there)
        if (!is_there) return hidden(child(self, which));
        shown(child(self, which));
        const float its = kept((Exact)in<float>(child(self, BUTTON), X0) + in<float>(child(self, which), X0));
        right = kept(its > right ? right : its);
    };
    has_button(has_bank, BANK);
    has_button(has_slope, SLOPE);
    has_button(has_chain, CHAIN);
    void *const edge = child(self, EDGE);
    const float left = in<float>(edge, X0), top = in<float>(edge, Y0);
    put(edge, left, top, ((Exact)right - left) + left, high(edge) + top);
    of(0x4f1050, self);
}

// ---- 0xbd82a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Glyph { float wide, more; uint16_t letter; int16_t page; Rect from; float left, above; };
static_assert(offsetof(Glyph, from) == 0xc && offsetof(Glyph, left) == 0x1c && sizeof(Glyph) == 0x24);
void __thiscall line_written(uint8_t *self, const float *place, const Block *text, int32_t many, uint8_t is_drawn, float between, float between_words, uint8_t is_plain) {   // {C1} is a colour, {name} a picture, {{ the sign itself
    g_repeats_zzzzzzzc++;
    enum : uint32_t { AT_X = 0x50, AT_Y = 0x54, FROM_X = 0x58, FROM_Y = 0x5c, REACH = 0x60, FONT_KEPT = 0x74, FONT = 0x7c, SIZE_Y = 0x90, SIZE_X = 0x94, COLOURS = 0x1cc, CLEAR = 0x1af, LETTER_TABLE = 0x68, FIRST_LETTER = 0xc, FONT_PICTURE = 0x14, EACH = 0x24 };
    enum : uint32_t { DRAWS = 4, IS_DRAWN = 8, TEXTURED = 0xac, LETTER = 0x78 };
    enum : uint32_t { SPACE = 0x20, BEGINS = '{', A_PICTURE = 'X' };
    enum : int32_t { NO_PAGE = -1 };
    int32_t page = NO_PAGE;
    const float x0 = kept((Exact)in<float>(self, FROM_X) + place[0]), y0 = kept((Exact)in<float>(self, FROM_Y) + place[1]);
    in<float>(self, AT_X) = x0, in<float>(self, AT_Y) = y0;
    if (!tell<uint8_t>(0xbd1420, self + FONT_KEPT, 0u)) return;
    void *const font = in<void *>(self, FONT);
    const uint32_t font_picture = in(font, FONT_PICTURE);
    const float down = in<float>(self, SIZE_Y), across = in<float>(self, SIZE_X) == 0 ? down : in<float>(self, SIZE_X);
    const float letter_across = kept((Exact)across * in<float>(font, 0)), letter_down = kept((Exact)down * in<float>(font, 0));
    float x = in<float>(self, AT_X);
    const float y = in<float>(self, AT_Y);
    const auto all_drawn = [&] { if (page != NO_PAGE) ask(self, IS_DRAWN); };
    for (int32_t i = 0; i < many; i++) {
        uint32_t letter = (uint32_t)i < (*text)->length ? (*text)->wide[i] : 0;
        const Glyph *glyph = ask<const Glyph *>(at<void *>(SCREEN), LETTER, letter, font, 0u);
        if (!glyph) continue;
        uint32_t picture = font_picture, is_letter = 1;
        float wide_is = kept(((Exact)glyph->from.right - glyph->from.left) * 256.0f), high_is = kept(((Exact)glyph->from.bottom - glyph->from.top) * 256.0f);
        float by_x = letter_across, by_y = letter_down;
        Text name;
        if (letter == BEGINS) {
            {
                Text rest;
                const Block *const its = part_of_text(*text, &rest.block, (uint32_t)i, -1);
                ((void(__fastcall *)(Block *, const Block *))0xbd77c0)(&name.block, its);
            }
            const char *const its = letters_of(name.block);
            by_x = across, by_y = down;
            if (!strcmp(its, "{")) i++;
            else {
                if (!*its) continue;
                const uint32_t length = (uint32_t)strlen(its);
                i += (int32_t)length + 1;
                if (length == 2 && its[0] == 'C' && its[1] >= '0' && its[1] <= '9') {
                    if (!is_plain) {
                        uint32_t colour = in(self, COLOURS + (uint32_t)(its[1] - '0') * 4);
                        tell(0x413cc0, &colour, kept((Exact)self[CLEAR] * 0.00392156886f));
                        tell(0xbd6b10, self, colour);
                    }
                    continue;
                }
                const Glyph *const found = tell<const Glyph *>(0xbd5110, self, its);
                void *const shows = found ? in<void *>((void *)found, 0x28) : nullptr;
                if (shows) {
                    const float size = in<float>((void *)found, 0x2c);
                    float room[2];
                    picture = (uint32_t)(uintptr_t)shows;
                    const float *const its_size = tell<const float *>(0xbe68a0, shows, room);
                    high_is = kept((Exact)size * its_size[1]), wide_is = kept((Exact)size * its_size[0]);
                    letter = A_PICTURE, is_letter = 0;
                    if (page != NO_PAGE) {
                        ask(self, IS_DRAWN);
                        page = NO_PAGE;
                    }
                    glyph = found;
                } else {
                    letter = SPACE;
                    glyph = (const Glyph *)(in<const uint8_t *>(font, LETTER_TABLE) + (SPACE - in(font, FIRST_LETTER)) * EACH);
                }
            }
        }
        const float aside = kept((Exact)glyph->left * by_x), left = kept((Exact)aside + x), top = kept((Exact)glyph->above * by_y + y);
        const float right = kept((Exact)wide_is * by_x + left), bottom = kept((Exact)high_is * by_y + top);
        if (name.block) let_go(name.handed_over());
        if (is_drawn && letter != SPACE) {
            if (page != glyph->page) {
                all_drawn();
                const int32_t its_page = glyph->page;
                const uint8_t nothing = 0;
                struct { const void *each[16]; } settings;
                for (const void *&one : settings.each) one = &nothing;
                settings.each[0] = &its_page;
                uint32_t room[0x10];
                void *const paint = tell<void *>(0xbd80a0, room, settings);
                ask(self, TEXTURED, picture, paint);
                page = glyph->page;
            }
            const Rect to = {left, top, right, bottom};
            ask(self, DRAWS, to, glyph->from, is_letter);
        }
        Rect &reach = in<Rect>(self, REACH);
        if (left < reach.left) reach.left = left;
        if (right > reach.right) reach.right = right;
        if (top < reach.top) reach.top = top;
        if (bottom > reach.bottom) reach.bottom = bottom;
        x = kept((((Exact)glyph->more + glyph->wide) * across + x) + between);
        if (letter == SPACE) x = kept((Exact)x + between_words);
    }
    in<float>(self, AT_X) = kept((Exact)x - in<float>(self, FROM_X));
    in<float>(self, AT_Y) = kept((Exact)y - in<float>(self, FROM_Y));
    if (is_drawn) all_drawn();
}

// ---- 0xc55910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Step {   // something that is read or heard while the rest goes on
    uint32_t unknown[2];
    int32_t rank;
    float needs;
    uint32_t flags, state, unknown18[2];
    int32_t until;
    float since;
    void *lock;
    bool is_taken() const { return flags >> 13 & 1; }
};
static_assert(offsetof(Step, flags) == 0x10 && offsetof(Step, until) == 0x20 && offsetof(Step, lock) == 0x28);
enum Lock : uint32_t { LEFT_IT = 4, TAKES_IT = 8 };
void all_steps_go_on() {   // the most pressing one first, then each in turn
    enum : uint32_t { STEPS = 0x13e6bb8, LOCK_OF_ALL = 0x13e6cd8, BUSY = 0x13e6c38, TIMES_CALLED = 0x13e6c54, BEFORE = 0x13e6ce0, COUNT_OF = 0x13e6ce8, TENTHS = 0x13e6cec, BEGAN = 0x13e6cf0, IS_BEGUN = 0x13e6cf4, NOW = 0x10f3204, HURRIES = 0x10f31fc, ONE_ONLY = 0x10f32bc, ROUNDS = 0x10f32c0 };
    enum : uint32_t { NONE = 0xff, MOST = 0x20, READS = 5, MICRO = 1000000 };
    const float A_MICRO = 1e-6f, TENTH = 0.1f;
    const auto goes_on = [](uint32_t which) { ((void(__fastcall *)(uint32_t))0xc52570)(which & 0xff); };
    if (!(at<uint8_t>(IS_BEGUN) & 1)) at(IS_BEGUN) |= 1, at(BEGAN) = 0;
    ask(at<void *>(LOCK_OF_ALL), TAKES_IT);
    at(TIMES_CALLED)++;
    const uint64_t is = called<uint64_t>(0xc1a8c0);
    const uint32_t since = (uint32_t)is - at(BEFORE);
    at<uint64_t>(BEFORE) = is;
    at(NOW) += since;
    if (!at(NOW)) at(NOW) = 1;
    at(BEGAN) = at(NOW);
    for (int32_t rounds = at<int32_t>(ROUNDS); rounds; rounds--) {
        float soonest = 0, needs = 0, age = 0;
        int32_t rank = 0;
        uint32_t last = 0, first = NONE, late = NONE;
        for (uint32_t i = 0; i < MOST; i++) {
            const Step &step = *at<const Step *const[]>(STEPS)[i];
            if (step.is_taken()) continue;
            last = i;
            if (step.state != READS || step.flags >> 5 & 1) continue;
            const float its_needs = step.needs, its_age = step.since;
            if (first == NONE || step.rank > rank || (step.rank == rank && (its_needs > needs || (its_needs == needs && its_age < age)))) needs = its_needs, age = its_age, rank = step.rank, first = i;
            const float left = kept((Exact)(int32_t)((uint32_t)step.until - at(NOW)) * A_MICRO);
            if (step.flags >> 20 & 1 && left > 0 && (late == NONE || left < soonest)) soonest = left, late = i;
        }
        at(BUSY) = 0;
        if (at(ONE_ONLY) != NONE) goes_on(at(ONE_ONLY));
        else if (late != NONE && soonest < at<float>(HURRIES)) goes_on(late);
        else if (first != NONE) goes_on(first);
        for (uint32_t i = 0; i <= last; i++) goes_on(i);
    }
    ask(at<void *>(LOCK_OF_ALL), LEFT_IT);
    Exact passed = (Exact)(int32_t)(at(NOW) - at(BEGAN)) * A_MICRO + at<float>(TENTHS);
    at<float>(TENTHS) = kept(passed);
    if (!(passed > TENTH)) return;
    uint32_t count = at(COUNT_OF);
    do {
        passed -= TENTH;
        count++;
    } while (passed > TENTH);
    at<float>(TENTHS) = kept(passed);
    at(COUNT_OF) = count;
    ((int(__cdecl *)(const char *, uint32_t))0xde073a)("BLOCK %ds\n", count);
}
void now_its(Block &text, const Block &with) { text_shared(text, with); }
struct Beside {   // a file to be opened: by its own name, else inside an archive that is named like one of its folders
    uint32_t unknown;
    Block path;
    uint32_t is_final, unknownc[4], state, folder_is;
    uint32_t kind;
    int32_t cut;
    uint8_t *listing;
    Block name;
    Step *step;
    void *opener;
};
static_assert(offsetof(Beside, state) == 0x1c && offsetof(Beside, kind) == 0x24 && offsetof(Beside, opener) == 0x38);
void __thiscall file_looked_for(Beside *self) {
    g_repeats_zzzzzzzc++;
    enum State : uint32_t { BEGINS, OPENS, WAITS, ARCHIVES, TRIES, WAITS_FOR_IT, LISTS, IS_OVER };
    enum Flags : uint32_t { HAS_FAILED = 1, IS_LET_GO = 17 };
    enum : uint32_t { LET_GO_MANY = 0x13e6c3c, KINDS = 0xfb72b4 };
    struct Kind { const char *ending; uint32_t lists; };
    const auto kind = [](uint32_t which) -> const Kind & { return at<const Kind[]>(KINDS)[which]; };
    const auto is_over = [self] {
        if (self->step) __debugbreak();
        self->state = IS_OVER;
    };
    const auto let_go_of = [](Step *step) {   // (it ends when it next goes on)
        if (step->is_taken()) return;
        ask(step->lock, TAKES_IT);
        if (!(step->flags >> IS_LET_GO & 1)) at(LET_GO_MANY)++;
        step->flags |= 1u << IS_LET_GO;
        ask(step->lock, LEFT_IT);
    };
    const auto is_at = [self](uint32_t i, char letter) { return i < self->path->length && self->path->bytes[i] == letter; };
    const auto cut_shorter = [self, &is_at] {   // to the folder that it is in; no more where there is none
        do self->cut--;
        while (self->cut > 0 && !is_at((uint32_t)self->cut, '/') && !is_at((uint32_t)self->cut, '\\'));
        return self->cut != 0 && !is_at((uint32_t)self->cut - 1, ':');
    };
    const auto part = [](const Block &of_what, Block *to, int32_t from, int32_t many) { return tell<Block *>(0xbd0e90, (void *)&of_what, to, from, many); };
    for (;;) switch (self->state) {
    case BEGINS:
        now_its(self->name, self->path);
        self->opener = of<void *>(0xc192e0, &self->name);
        if (!self->opener) __debugbreak();
        [[fallthrough]];
    case OPENS:
        self->step = ask<Step *>(self->opener, 0, &self->name, self);
        if (!self->step) {
            self->state = self->is_final ? IS_OVER : ARCHIVES;
            return;
        }
        self->state = WAITS;
        [[fallthrough]];
    case WAITS:
        all_steps_go_on();
        if (self->step->state) return;
        if (!(self->step->flags >> HAS_FAILED & 1)) {
            self->state = IS_OVER;
            return;
        }
        let_go_of(self->step);
        self->step = nullptr;
        if (self->is_final) {
            self->state = IS_OVER;
            return;
        }
        [[fallthrough]];
    case ARCHIVES:
        self->kind = 0;
        self->cut = (int32_t)self->path->length;
        self->state = TRIES;
        if (!cut_shorter()) return is_over();
        [[fallthrough]];
    case TRIES: {
        if (!kind(self->kind).ending) {
            self->kind = 0;
            if (!cut_shorter()) return is_over();
        }
        Block &archive = *(Block *)&self->folder_is;
        {
            Text folder, named;
            const Block *const its = part(self->path, &folder.block, 0, self->cut);
            now_its(archive, *tell<const Block *>(0x403e10, (void *)its, &named.block, kind(self->kind).ending));
        }
        struct Opening {
            uint32_t room[0xf];
            Opening(const Block &what) { tell(0xc51580, this, &what, 0u, 1u); }
            ~Opening() { of(0xc51600, this); }
        };
        {
            const Opening how(archive);
            self->step = ask<Step *>(self->opener, 0, &archive, &how);
        }
        if (!self->step) {
            self->kind++;
            return;
        }
        self->state = WAITS_FOR_IT;
        [[fallthrough]];
    }
    case WAITS_FOR_IT: {
        all_steps_go_on();
        if (self->step->state) return;
        if (self->step->flags >> HAS_FAILED & 1) {
            let_go_of(self->step);
            self->step = nullptr;
            self->state = TRIES;
            self->kind++;
            return;
        }
        {
            Text folder;
            const Block *const its = part(self->path, &folder.block, 0, self->cut + 1);
            self->listing = ((uint8_t * (__fastcall *)(void *, const Block *, Step *)) kind(self->kind).lists)(self->opener, its, self->step);
        }
        self->step = nullptr;
        self->state = LISTS;
        [[fallthrough]];
    }
    case LISTS: {
        ask(self->listing, TAKES_IT);
        if (!self->listing[0x10]) return;
        self->opener = ask<void *>(self->listing, LEFT_IT);
        if (!self->opener) return is_over();
        Text rest;
        now_its(self->name, *part(self->name, &rest.block, self->cut + 1, -1));
        let_go(rest.handed_over());
        self->state = self->name->length ? OPENS : IS_OVER;
        break;
    }
    default: return;
    }
}

// ---- 0x741280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Newcomer { uint32_t size, maker, numbers, number_shown; uint8_t rows; };   // (the number in its name is so much more than its own)
uint8_t *newcomer(const Newcomer &what, bool is_any) {   // named by its kind and a number, turned anyhow
    enum Animal : uint32_t { TURNED = 0x50, KIND = 0xc0, AT_X = 0x100, AT_Z = 0x108, ANGLE = 0x110, HEARS = 0x120, OF_ROWS = 0x124, EACH_ROW = 0x14, ROWS = 5, BORN = 0x1b4, SIZE_Z = 0x4d8, SIZE_X = 0x4dc, NUMBER = 0x4fc };
    void *rows[ROWS];
    if (!((uint8_t(__fastcall *)(uint32_t, uint32_t, void *))0x7c2ff0)(what.rows, 0, rows)) return nullptr;
    uint8_t *const animal = (uint8_t *)made_new(what.size, what.maker, 0u, 0u, 0u);
    for (uint32_t i = 0; i < ROWS; i++) refers_to(animal + OF_ROWS + i * EACH_ROW, rows[i]);
    animal[HEARS] = what.rows, animal[HEARS + 1] = 0;
    in(animal, BORN) = in(times(), 0x48);
    const uint32_t number = at(what.numbers);
    char letters[16];
    at(what.numbers) = number + 1;
    in(animal, NUMBER) = number;
    print(letters, " %d", number + what.number_shown);
    {
        const Text its_number(wide_text(letters)), its_kind(wide_text("%ME%"));
        Block full;
        joined(its_kind.block, &full, its_number.block);
        tell(0x7cd6e0, animal, full);
    }
    const auto anywhere = [] { return kept(luck() * 2.5f - 1.25f); };
    in<float>(animal, AT_X) = anywhere();
    in<float>(animal, AT_Z) = anywhere();
    in<Matrix>(animal, TURNED) = UNMOVED;
    in<float>(animal, ANGLE) = kept(luck() * 6.28318548f);
    for (uint32_t i = 0; i < 6; i++) animal[KIND + i] = 0;
    if (is_any) animal[KIND] = any() & 0xf;
    const auto as_large = [] { return kept(luck() * 0.8f + 0.1f); };
    in<float>(animal, SIZE_X) = as_large();
    in<float>(animal, SIZE_Z) = as_large();
    made_known(animal);
    return animal;
}
uint8_t *__cdecl animal_put_in() {   // (none without an enclosure to be in)
    g_repeats_zzzzzzzc++;
    enum : uint32_t { NO_BOX_NAME = 0xead8c3d };
    land_there();
    if (of<int32_t>(0xb99d60, called<void *>(0x491140)) == -1) {
        void *const box = new_box(NO_BOX_NAME);
        box_says(box, "EnclosureNeeded_Message");
        return nullptr;
    }
    return newcomer({0x610, 0x7406b0, 0x1306488, 1, 9}, true);
}

// ---- 0x79a6b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall person_put_in(int32_t kind) {   // (of which kind is not asked any more: one by chance is thought of, and forgotten)
    g_repeats_zzzzzzzc++;
    land_there();
    if (kind < 0 || kind >= 2) luck();
    return newcomer({0x530, 0x79a440, 0x1306b94, 0, 0xc}, false);
}

// ---- 0x77faf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall dance_goes_on(uint8_t *self, uint8_t *guest, float time) {   // the two who lead, and those who stand about them and clap
    g_repeats_zzzzzzzc++;
    enum : uint32_t { MANY = 0x48, MIDDLE = 0xf0, DANCE = 0xe4, PHASE = 0xe8, MUSIC_OF = 0x104, FIRST = 0x118, SECOND = 0x12c, BEGINS_WITH = 0x158, ARRIVED = 0x168, SPARKS = 0x16c, IS_LIT = 0x180, LASTS = 0x184, BURST = 0x190 };
    enum Guest : uint32_t { MOVE = 0xb8, MOVED_FOR = 0xbc, IS_HELD = 0xec, MOVE_AFTER = 0x318, HAS_ARRIVED = 0x500 };
    enum : uint32_t { MOVES_BLEND = 0xfc4c78, MOVES_LAST = 0xfc35d8, SOUNDS = 0x10edbc0, SOUNDS_TOO = 0x10edbd0 };
    enum Phase : uint32_t { NOBODY, ONE, FIRST_IS_THERE, SECOND_IS_THERE, WAITS = 4, IS_ALONE = 5, ENDS = 6 };
    enum Who : int32_t { OTHERS = -1, LEADS, FOLLOWS };
    const auto held = [self](uint32_t which) { return in<void *>(in<void *>(self, which), 0xc); };
    const int32_t who = guest == held(FIRST) ? LEADS : guest == held(SECOND) ? FOLLOWS : OTHERS;
    uint32_t &phase = in(self, PHASE), &move = in(guest, MOVE);
    const auto next_is = [self](uint32_t how) { tell(0x77c090, self, how); };
    const auto moves_on = [self](uint32_t how) { tell(0x778fc0, self, how); };
    const auto stands = [self, guest] { tell(0x772fb0, self, guest); };
    const float blends = in(guest, IS_HELD) && at<const uint8_t[]>(MOVES_BLEND)[move] ? 0.5f : 0.0f;
    if (!tell<uint8_t>(0x7c6280, guest, self + MIDDLE, kept((Exact)time * 3.0f), blends)) {
        const uint32_t its = in(self, DANCE);
        const auto comes = [&](uint32_t other_is_there, uint32_t now) {   // (on with it when both are there)
            if (its == ONE) return;
            if (phase == other_is_there) next_is(1);
            else if (phase == ONE) {
                stands();
                phase = now;
            }
        };
        if (who == LEADS) comes(SECOND_IS_THERE, FIRST_IS_THERE);
        else if (who == FOLLOWS) comes(FIRST_IS_THERE, SECOND_IS_THERE);
        else if (its == WAITS) {
            if (!guest[HAS_ARRIVED]) {
                guest[HAS_ARRIVED] = 1;
                in(self, ARRIVED)++;
                stands();
            }
            if (in(self, ARRIVED) == in(self, MANY) - 1) {
                if (phase == FIRST_IS_THERE) next_is(1);
                else if (phase == ONE) phase = SECOND_IS_THERE;
            }
        } else if (its == ONE && !held(FIRST)) next_is(1);
    }
    of(0x7c2f90, guest);
    const float lasts = at<const float[]>(MOVES_LAST)[move];
    float &moved_for = in<float>(guest, MOVED_FOR);
    if (in(self, DANCE) == WAITS && who == LEADS) {
        const Exact left = (Exact)in<float>(self, LASTS) - time;
        const uint32_t its = phase;
        in<float>(self, LASTS) = kept(left);
        if (its == ENDS && left <= 0) next_is(0);
        else if (its == NOBODY && self[IS_LIT] && !(moved_for < 0.75f)) {
            const bool is_loud = at(SOUNDS) && at(SOUNDS_TOO);
            void *const sparks = of<void *>(0x471be0, held(SPARKS + 4));
            if (is_loud || !sparks) {
                const auto look = [self] { return of<void *>(0x772b50, self); };
                Matrix room;
                tell(0x7ce320, look(), &room, 2u);
                void *const its_look = look();
                const float high_up = kept((Exact)in<float>(its_look, 0x84) + in<float>(its_look, 0x64));
                const Bits place = {room.all[12], *(const uint32_t *)&high_up, room.all[14]};
                void *const music = of<void *>(0x6fc810, held(MUSIC_OF));
                tell(0x473e60, called<void *>(0x471d10), &place, self + BURST, self, sparks, music, 1u);
                self[IS_LIT] = 0;
            }
        }
    }
    if (moved_for < lasts) return;
    const uint32_t was = move;
    moved_for = kept((Exact)moved_for - lasts);
    const auto goes_on_to = [&](uint32_t which) { if (who >= 0 || luck() < 0.5f) move = which; };
    switch (was) {
    case 0x20: move = 0x21; return;
    case 0x21: return goes_on_to(0x22);
    case 0xaf: move = 0xb0; return;
    case 0xb0: return goes_on_to(0xb1);
    }
    if (who == OTHERS) return stands();
    const float SELDOM = 0.2f;
    if (who == FOLLOWS) {
        if (in(self, DANCE) != 3 || phase != IS_ALONE) return;
        return luck() < SELDOM ? next_is(0) : moves_on(1);
    }
    switch (in(self, DANCE)) {
    case 1: {
        const uint32_t begins = in(self, BEGINS_WITH);
        if (was != begins && was != 0x2b && was != 0x22 && was != 0xb1) {
            move = begins;
            return;
        }
        stands();
        return next_is(0);
    }
    case 2: return luck() < SELDOM ? next_is(0) : moves_on(0);
    case 3:
        if (phase == WAITS) next_is(0);
        return;
    case 4:
        move = 0x23;
        if (phase) return;
        if (held(SPARKS + 4)) {
            uint8_t *const sparks = of<uint8_t *>(0x471be0, held(SPARKS + 4));
            sparks[0x154] = 0;
            forget(self + SPARKS);
            refer(self + SPARKS, called<uint8_t *>(0x805750));
        }
        move = in(guest, MOVE_AFTER);
        return moves_on(1);
    case 5: return moves_on(0);
    }
}

// ---- 0xc912c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Given { uint16_t what, light, first, many; };   // where a shader has a colour
struct AllGiven { uint32_t unknown[4]; uint32_t many; const Given *all; uint16_t own_first, own_end; };
void __thiscall colours_given(uint8_t *self, uint8_t is_all) {   // those of the lights, or one for all; only what has changed is sent to the card
    g_repeats_zzzzzzzc++;
    enum : uint32_t { DEVICE = 0x24c, TIME = 0x44c, HAS_OWN = 0x4e8, OWN = 0x4ec, LIGHTS_CHANGED = 0x1cb4, CHANGED = 0x1cbc, GIVEN = 0x1ccc, LIGHTS = 0x2100, SETTINGS = 0x2140, ONE_FOR_ALL = 0x2144, COLOUR = 0x14c, NUMBERS = 0x21a0, IS_SENT = 0x1b4 };
    enum What : uint16_t { PLAIN, TWICE, THIRD };
    struct Colour { float red, green, blue, clear; };
    if (!is_all && !self[HAS_OWN] && !(self[CHANGED] & 8) && !in(self, LIGHTS_CHANGED)) return;
    uint32_t first = ~0u, end = 0;
    const auto numbers = [self](uint32_t which) { return in<Colour *>(self, NUMBERS) + which; };
    const auto sent = [&](uint32_t from, uint32_t to) { first = from < first ? from : first, end = to > end ? to : end; };
    const auto table = [self] { return in<uint8_t *>(self, GIVEN); };
    const auto many = [&] { return in(table(), 0x10); };
    const auto given = [&](uint32_t i) -> const Given & { return in<const Given *>(table(), 0x14)[i]; };
    if (in(self, ONE_FOR_ALL)) {
        for (uint32_t i = 0; i < many(); i++) {
            const Given &its = given(i);
            if (its.what > TWICE || (!is_all && !in(self, CHANGED))) continue;
            const uint32_t colour = in(in<void *>(self, ONE_FOR_ALL), COLOUR);
            const auto part = [colour](uint32_t shift) { return (Exact)(int32_t)(colour >> shift & 0xff) * 0.00392156886f; };
            const Exact red = part(16), green = part(8);
            const float blue = kept(part(0)), clear = kept(part(24));
            Colour &to = *numbers(its.first);
            if (its.what == PLAIN) to = {kept(red), kept(green), blue, clear};
            else {
                const auto doubled = [](Exact v) { return kept((Exact)kept(v + v) - 1.0f); };   // (from -1 to 1)
                to = {doubled(red), doubled(green), doubled(blue), doubled(clear)};
            }
            sent(its.first, its.first + its.many);
        }
    } else {
        for (uint32_t i = 0; i < many(); i++) {
            const Given &its = given(i);
            static const uint32_t WHERE[] = {0x28, 8, 0x18};
            if (its.what > THIRD || (!is_all && !in(self, LIGHTS_CHANGED))) continue;
            *numbers(its.first) = in<Colour>(in<void *>(self, LIGHTS + its.light * 4), WHERE[its.what]);
            sent(its.first, its.first + its.many);
        }
        if (self[HAS_OWN]) {
            const uint16_t *const own = (const uint16_t *)(table() + 0x18);
            tell(0xbddc00, in<void *>(in<void *>(self, SETTINGS), 0x2c), in(self, TIME), own, in(self, OWN), numbers(0));
            sent(own[0], own[1]);
        }
    }
    if (first >= end) return;
    void *const device = in<void *>(self, DEVICE);
    ((uint32_t(__stdcall *)(void *, uint32_t, const void *, uint32_t))in(*(void **)device, IS_SENT))(device, first, numbers(first), end - first);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6f7ac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd6, 0x82, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZC::WishWatched", 0x6f7ac0, first_0x6f7ac0, (&wish_watched), &g_repeats_zzzzzzzc);
static const uint8_t first_0x4f41c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfe, 0x74, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZC::PieceShownAgain", 0x4f41c0, first_0x4f41c0, (&piece_shown_again), &g_repeats_zzzzzzzc);
static const uint8_t first_0xbd82a0[] = {0x6a, 0xff, 0x68, 0x53, 0xda, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZC::LineWritten", 0xbd82a0, first_0xbd82a0, (&line_written), &g_repeats_zzzzzzzc);
static const uint8_t first_0xc55910[] = {0x6a, 0xff, 0x68, 0xd4, 0x21, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZC::FileLookedFor", 0xc55910, first_0xc55910, (&file_looked_for), &g_repeats_zzzzzzzc);
static const uint8_t first_0x741280[] = {0x6a, 0xff, 0x68, 0x70, 0xde, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZC::AnimalPutIn", 0x741280, first_0x741280, (&animal_put_in), &g_repeats_zzzzzzzc);
static const uint8_t first_0x79a6b0[] = {0x6a, 0xff, 0x68, 0x6c, 0x52, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZC::PersonPutIn", 0x79a6b0, first_0x79a6b0, (&person_put_in), &g_repeats_zzzzzzzc);
static const uint8_t first_0x77faf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x8b, 0x5d, 0x08, 0x56};
REWRITE("RepeatsZZZZZZZC::DanceGoesOn", 0x77faf0, first_0x77faf0, (&dance_goes_on), &g_repeats_zzzzzzzc);
static const uint8_t first_0xc912c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x8a, 0x45, 0x08, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZZC::ColoursGiven", 0xc912c0, first_0xc912c0, (&colours_given), &g_repeats_zzzzzzzc);
