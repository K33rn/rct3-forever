// Letters put on a line and cut to its box, pictures made smaller, how far a thing's triangles reach, a camera behind a seat, and a dial's
// number given to the park, its weather or its clock.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zy;

// ---- 0x693460: the letters of a line, each a picture in a box, cut where the line's own box ends -------------------------------------------------------
enum Side { LEFT, TOP, RIGHT, BOTTOM };
struct Box { float at[4]; };
struct Letter {
    float moves, then_apart;
    uint8_t unknown[2];
    int16_t picture;
    Box in_picture;
    float along, across;
};
struct LineLook {
    Box box;
    uint32_t marks;
    uint8_t unknown[4];
    uint32_t colour;
    uint8_t unknown_two[8];
    float wide, tall;
    uint8_t unknown_three[0x14];
};
static_assert(sizeof(LineLook) == 0x40, "a line's look");
struct Line {
    float begins[4];
    int32_t look;
    const uint16_t *letters;
    int16_t most;
    uint16_t passed;
    float apart;
    int32_t first;
    int16_t shown;
};
struct LineStyle {
    float size;
    uint32_t unknown;
    float off;
};
struct LetterBox {
    Box to, from;
    uint32_t colour;
};

int32_t __fastcall letters_put(Line *self, const LineStyle *style, int32_t first) {
    g_repeats_zy++;
    enum : uint32_t { LOOKS = 0x12f84cc, BOXES = 0x12f8648, PICTURES = 0x12f8604, ROOM = 0x12f864c, GOES_DOWN = 0x4000 };
    const LineLook &look = at<const LineLook *>(LOOKS)[self->look];
    const Box &shown = look.box;
    const float tall = kept((Exact)style->size * look.tall), wide = kept((Exact)style->size * look.wide);
    const float pictures_tall = kept((Exact)256.0f * tall), pictures_wide = kept((Exact)256.0f * wide);
    self->first = first, self->passed = 0, self->shown = 0;
    const uint16_t *next = self->letters;
    uint32_t letter = *next++;

    const bool down = look.marks & GOES_DOWN;
    const float off = kept((Exact)style->off * look.wide);
    const float across = down ? kept((Exact)self->begins[2] - off) : kept((Exact)off + self->begins[1]);
    float begins = self->begins[down ? 1 : 0], ends, apart;
    const float line_begins = shown.at[down ? TOP : LEFT], line_ends = shown.at[down ? BOTTOM : RIGHT];
    const auto letter_for = [&](uint32_t which) { return ((const Letter *(__fastcall *)(uint32_t, const LineStyle *, uint32_t))0x690ee0)(letter, style, which); };
    const auto measure = [&] {
        const Letter *const its = letter_for(1);
        ends = its ? kept((Exact)look.tall * its->moves + begins) : begins;
        apart = its ? kept((Exact)look.tall * its->then_apart + self->apart) : 0;
    };
    const auto step = [&] {
        if (!letter) return;
        begins = kept((Exact)ends + apart);
        measure();
    };

    measure();
    while (letter && line_begins >= ends) {   // (those before the box)
        letter = *next++;
        self->passed++;
        step();
    }
    while (letter && line_ends > begins) {
        const Letter *const its = ends > begins ? letter_for(0) : nullptr;
        if (its) {
            const Box &in = its->in_picture;
            const float length = kept(((Exact)in.at[RIGHT] - in.at[LEFT]) * pictures_tall), height = kept(((Exact)in.at[BOTTOM] - in.at[TOP]) * pictures_wide);
            Box to, from;
            const float along = kept((Exact)its->along * tall + begins);
            if (down) {
                to.at[TOP] = along, to.at[RIGHT] = kept(across - (Exact)its->across * wide);
                to.at[BOTTOM] = kept((Exact)along + length), to.at[LEFT] = kept((Exact)to.at[RIGHT] - height);
                from = {{in.at[BOTTOM], in.at[LEFT], in.at[TOP], in.at[RIGHT]}};
            } else {
                to.at[LEFT] = along, to.at[TOP] = kept((Exact)its->across * wide + across);
                to.at[RIGHT] = kept((Exact)along + length), to.at[BOTTOM] = kept((Exact)to.at[TOP] + height);
                from = in;
            }
            if (shown.at[RIGHT] > to.at[LEFT] && shown.at[LEFT] < to.at[RIGHT] && shown.at[BOTTOM] > to.at[TOP] && shown.at[TOP] < to.at[BOTTOM]) {
                const int32_t number = self->shown++ + self->first;
                if (number == at<int32_t>(ROOM)) {
                    const int32_t room = at<int32_t>(ROOM) + 0x40;
                    tell(0x6931f0, (void *)BOXES, room);
                    tell(0x417c20, (void *)PICTURES, room);
                }
                at<int32_t *>(PICTURES)[number] = its->picture;
                LetterBox &box = at<LetterBox *>(BOXES)[number];
                box.colour = look.colour;
                if (shown.at[LEFT] > to.at[LEFT] || shown.at[RIGHT] < to.at[RIGHT] || shown.at[TOP] > to.at[TOP] || shown.at[BOTTOM] < to.at[BOTTOM]) {
                    const auto size = [](const Box &of, int way) { return kept((Exact)of.at[RIGHT + way] - of.at[LEFT + way]); };
                    for (int way = 0; way < 2; way++) {   // (across, then down: the part of it that is cut at each end)
                        const int one = LEFT + way, other = RIGHT + way;
                        const float full = size(to, way), full_from = size(from, way);
                        const float cut = shown.at[one] > to.at[one] ? kept(((Exact)shown.at[one] - to.at[one]) / full) : 0;
                        const float cut_after = shown.at[other] < to.at[other] ? kept(((Exact)to.at[other] - shown.at[other]) / full) : 0;
                        box.to.at[one] = kept((Exact)cut * full + to.at[one]), box.to.at[other] = kept(to.at[other] - (Exact)cut_after * full);
                        box.from.at[one] = kept((Exact)cut * full_from + from.at[one]), box.from.at[other] = kept(from.at[other] - (Exact)cut_after * full_from);
                    }
                } else {
                    box.to = to, box.from = from;
                }
            }
        }
        letter = *next++;
        if (next - self->letters > self->most) letter = 0;
        step();
    }
    return self->shown;
}

// ---- 0xcc3470: a picture made `smaller` times smaller, its numbers looked up in its colours: three runs of them can be a chosen set's -------------------
struct Colour {
    float part[4];
    void add(const Colour &other) {
        for (int i = 0; i < 4; i++) part[i] = kept((Exact)part[i] + other.part[i]);
    }
};
void __fastcall made_smaller(uint32_t *to, uint32_t wide, uint32_t smaller, const uint8_t *numbers, const uint8_t *seen_through, const uint8_t (*own)[4], uint32_t set, uint32_t set_two,
                             uint32_t set_three, uint32_t chosen) {
    g_repeats_zy++;
    enum : uint32_t { RUN = 0x55 };
    Colour colours[1 + 3 * RUN];
    const auto colour_of = [](const uint8_t *from) { return Colour{{(float)from[2], (float)from[1], (float)from[0], 0}}; };
    colours[0] = colour_of(own[0]);
    const uint32_t sets[3] = {set, set_two, set_three};
    for (uint32_t run = 0; run < 3; run++) {
        const uint32_t first = 1 + run * RUN;
        const uint8_t(*const from)[4] = chosen >> run & 1 ? ((const uint8_t(*(__fastcall *)(uint32_t, uint32_t))[4])0xcc4d20)(run, sets[run]) : own + first;
        for (uint32_t i = 0; i < RUN; i++) colours[first + i] = colour_of(from[i]);
    }

    const float share = kept(1.0f / (Exact)(smaller * smaller));
    const uint32_t row = wide * smaller;
    for (const uint32_t *const end = to + wide * wide; to < end;) {
        for (uint32_t x = 0; x < wide; x++) {
            Colour sum = {{0, 0, 0, 0}};
            for (uint32_t down = 0; down < smaller; down++)
                for (uint32_t across = 0; across < smaller; across++) {
                    const uint32_t from = x * smaller + down * row + across;
                    sum.add(colours[numbers[from]]);
                    if (seen_through) sum.add({{0, 0, 0, (float)seen_through[from]}});
                }
            uint32_t whole_part[4];
            for (int i = 0; i < 4; i++) whole_part[i] = whole(kept((Exact)share * sum.part[i]));
            *to++ = whole_part[1] << 8 | whole_part[2] | whole_part[0] << 16 | (seen_through ? whole_part[3] << 24 : 0xff000000);
        }
        numbers += row * smaller;
        if (seen_through) seen_through += row * smaller;
    }
}

// ---- 0x5c79a0: how far the triangles of a thing's shape reach where it stands, and those of what is joined to it --------------------------------------
struct Point {
    float at[3];
    void at_most(const Point &other) {
        for (int i = 0; i < 3; i++) at[i] = other.at[i] > at[i] ? at[i] : other.at[i];
    }
    void at_least(const Point &other) {
        for (int i = 0; i < 3; i++) at[i] = other.at[i] >= at[i] ? other.at[i] : at[i];
    }
};
struct Shape {
    uint8_t unknown[8];
    uint8_t is_there;
    uint8_t unknown_two[0x17];
    int32_t corners[3];
    const float (*places[3])[4];
    const uint16_t *numbers[3];
};
static_assert(__builtin_offsetof(Shape, corners) == 0x20 && __builtin_offsetof(Shape, numbers) == 0x38, "a shape");

uint8_t *kind_in(void *object, uint32_t id) {
    void *const held[4] = {nullptr, nullptr, nullptr, object};
    return (uint8_t *)find_interface((uint8_t *)held, (const int32_t *)id);
}
uint8_t __thiscall reaches(uint8_t *self, Point *least, Point *most, int32_t which, uint8_t and_joined) {
    g_repeats_zy++;
    enum : uint32_t { TRACKED = 0x12f5544, RIDE = 0x12f54e0, PLACED = 0x130b5c8 };
    uint8_t *const piece = self + 0x40;
    void *const on = ask<void *>(piece, 0x48);
    if (!on) return 0;
    uint8_t *whose = kind_in(on, TRACKED);
    if (!whose) {
        uint8_t *const ride = kind_in(on, RIDE);
        if (!ride) return 0;
        whose = of<uint8_t *>(0x59acc0, ride);
    }
    const uint32_t looks = field(whose, 0x6f4);
    *least = {{2e8f, 2e8f, 2e8f}}, *most = {{-2e8f, -2e8f, -2e8f}};
    const uint32_t track = ask(piece, 0x94);
    const Shape &shape = *tell<const Shape *>(0xcdeb10, singleton(0x5bd2f0), looks, track);
    if (!shape.is_there) return 0;
    uint8_t *const placed = (uint8_t *)ref_interface<PLACED>(self + 0x94);
    if (!placed) return 0;

    bool any = false;
    const Matrix4 turned = field<Matrix4>(placed, 0xf0);
    for (int part = 0; part < 3; part++) {
        if (!(which >> part & 1)) continue;
        const uint16_t *number = shape.numbers[part];
        for (int32_t left = shape.corners[part] / 3; left > 0; left--) {
            any = true;
            Point corners[3];
            for (Point &corner : corners) {
                const float *const from = shape.places[part][*number++], row[4] = {from[0], from[1], from[2], 1};
                corner = {{kept(row_by(row, turned, 0, "0213")), kept(row_by(row, turned, 1, "2103")), kept(row_by(row, turned, 2, "2103"))}};
            }
            for (const Point &corner : corners) least->at_most(corner), most->at_least(corner);
        }
    }
    uint8_t *const joined_to = and_joined ? of<uint8_t *>(0x5c6e30, self) : nullptr;
    Point its_least, its_most;
    if (joined_to && reaches(joined_to, &its_least, &its_most, which, 0)) {
        least->at_most(its_least), most->at_least(its_most);
        any = true;
    }
    return any;
}

// ---- 0x553060: the camera of one who sits in a car: put by the car's matrix, beside it; farther up where nothing carries the seat ----------------------
void __fastcall seen_from_seat(uint8_t *self) {
    g_repeats_zy++;
    enum : uint32_t { PLACE = 0x70, SEATS = 0x12f51b4 };
    const auto seats = [&] { return (uint8_t *)part_of(self + 0x44, SEATS); };
    const auto seat = [&] { return ask<int32_t>(self, 0x58); };
    if (!seats()) return;
    uint8_t *const all = seats();
    const int32_t number = seat();
    if (number < of<int32_t>(0x532ea0, all)) {
        uint8_t *const in = seats();
        void *const its = tell<void *>(0x532e30, in, seat());
        Matrix4 stands;
        tell(0x559d10, its, &stands, self + PLACE);
        const bool is_carried = of(0x558fe0, its) != 0;
        const float up = is_carried ? 0.5f : 2.5f, aside = is_carried ? 2.1f : 0.1f;
        const Matrix4 beside = {{{0, 0, 1, 0}, {0, 1, 0, 0}, {-1, 0, 0, 0}, {-aside, up, 0, 1}}};
        static constexpr const char *ANY = "1023";
        static constexpr Orders4 ORDERS = {{ANY, ANY, ANY, ANY}, {ANY, ANY, ANY, ANY}, {ANY, ANY, ANY, ANY}, {ANY, ANY, ANY, ANY}};
        field<Matrix4>(self, PLACE) = multiplied(beside, stands, ORDERS);
    }
    of(0x552bc0, self);
    tell(0x4d2800, self, 0x100u, 0u);
}

// ---- 0x5fa250: a number turned up or down, in steps that suit it, and given to what it is of ---------------------------------------------------------------
struct Dial {
    uint8_t unknown[0xf0];
    uint32_t of;
    int32_t was;
    float was_part;
};
int32_t between(int32_t least, int32_t value, int32_t most) { return value < least ? least : value > most ? most : value; }
uint8_t *the_weather() {
    uint8_t *const weather = at<uint8_t *>(0x1306194);
    return weather ? weather : singleton<uint8_t *>(0x708520);
}
struct Clock {   // degrees left of the park's years: 90 to a month's quarter, 8 months to a year
    static uint8_t *known() { return at<uint8_t *>(0x1106c54); }
    static uint8_t *it() { return known() ? known() : singleton<uint8_t *>(0x444090); }
    static float &begun(uint8_t *clock) { return field<float>(clock, 0x54); }
    static int32_t quarters() {
        uint8_t *const clock = it();
        return whole(kept(below(kept(((Exact)field<float>(clock, 0x48) - begun(clock)) * (1 / 90.0f)))));
    }
    static int32_t month() { return quarters() / 4 % 8; }
    static void later(int32_t by, Exact degrees) {
        uint8_t *const clock = known();
        const float to = kept((clock ? begun(clock) : 0.0f) - by * degrees);
        begun(it()) = to;
    }
};

void __thiscall dial_turned(Dial *self, float by) {
    g_repeats_zy++;
    enum : uint32_t { CASH = 0x58, BORROWED = 0x5c, CAN_BORROW = 0x60, ENTRY_PART = 0x64 };
    enum : int32_t { LOAN_STEP = 100000, MOST_BORROWED = 100000000, DAY_MINUTES = 1440 };
    const auto can_go_on = [&](bool up, uint32_t it_can) { tell(up ? 0x6a7cb0 : 0x6a7c70, self, it_can); };
    const auto moved = [&](float step) { return whole((Exact)self->was + (Exact)by * step); };
    const auto park = [](uint32_t what) -> int32_t & { return field<int32_t>(the_park(), what); };
    const auto rounded = [&](float step, int32_t most, int32_t to) { return between(0, moved(step), most) / to * to; };
    const auto loan = [&] {
        const int32_t to = moved(LOAN_STEP);
        return (int32_t)((uint32_t)((to < 0 ? to : (int32_t)(to + (LOAN_STEP - 1u))) / LOAN_STEP) * LOAN_STEP);
    };
    const auto borrow = [&](int32_t all) {
        const int32_t more = (int32_t)((uint32_t)all - (uint32_t)park(BORROWED));
        tell(0x6bc4d0, the_park(), more);
    };
    const auto part_of_weather = [&](uint32_t what, int32_t percent, int32_t most) {
        const int32_t its = between(0, percent, most);
        field<float>(the_weather(), what) = kept(its * (Exact)0.01f);
    };
    const auto left = [&] { return (int32_t)(100u - (uint32_t)moved(1)); };
    const auto minutes = [&] { return (int32_t)((uint32_t)whole(by) * 15 + (uint32_t)self->was); };
    const auto counted = [&] { return (int32_t)((uint32_t)whole(by) + (uint32_t)self->was); };

    switch (self->of) {
        case 0: {
            can_go_on(true, 1), can_go_on(false, 1);
            const int32_t change = whole((Exact)by * 10000.0f);
            int32_t cash = (int32_t)((uint32_t)self->was + (uint32_t)change);
            if (cash < 0) can_go_on(false, 0), cash = 0;
            if (change <= 0) cash = (int32_t)(cash + 9999u);   // (down: to the next step above)
            park(CASH) = cash / 10000 * 10000;
            break;
        }
        case 1: {
            can_go_on(true, 1), can_go_on(false, 1);
            int32_t all = loan();
            if (all < 0) all = 0;
            if (all > park(CAN_BORROW)) all = park(CAN_BORROW);
            if (all < LOAN_STEP) can_go_on(false, 0);
            if (all + LOAN_STEP > park(CAN_BORROW)) can_go_on(true, 0);
            borrow(all);
            break;
        }
        case 2: {
            const int32_t most = between(0, loan(), MOST_BORROWED);
            park(CAN_BORROW) = most;
            if (park(BORROWED) > most) borrow(most);
            break;
        }
        case 3: { const int32_t to = rounded(100, 10000, 100); park(0x114) = to; break; }
        case 4: {
            const float half_up = kept((((Exact)by * 0.1f + self->was_part) * 10.0f) + 0.5f);
            const Exact exact = (Exact)kept(below(half_up)) * 0.1f;
            float to = kept(exact);
            if (exact < 0) to = 0;
            else if (to > 30) to = 30;
            field<float>(the_park(), ENTRY_PART) = to;
            break;
        }
        case 5: case 6: {
            const uint32_t pair = self->of == 5 ? 0x6c : 0x74;   // (as much below as above)
            const int32_t to = rounded(10, 20000, 10);
            park(pair) = to;
            park(pair + 4) = -to;
            break;
        }
        case 7: case 8: { const int32_t to = rounded(100, 100000, 100); park(self->of == 7 ? 0x7c : 0x80) = to; break; }
        case 9: part_of_weather(0x168, moved(1), 100); break;
        case 10: part_of_weather(0x16c, left(), 100); break;
        case 11: part_of_weather(0x170, left(), 100); break;
        case 12: part_of_weather(0x174, moved(1), 100); break;
        case 13: part_of_weather(0x178, moved(1), 200); break;
        case 14: {
            const int32_t to = minutes();
            tell(0x704c50, the_weather(), to < 0 ? 0 : to >= DAY_MINUTES ? DAY_MINUTES - 15 : to);
            break;
        }
        case 15: {
            const int32_t to = between(0, minutes(), DAY_MINUTES);
            tell(0x704c70, the_weather(), to);
            break;
        }
        case 16: {
            const int32_t day = counted();
            const int32_t days = (&at<int32_t>(0x10ec748))[Clock::month()];
            const int32_t to = day < 1 ? 1 : day > days ? days : day;
            const int32_t today = of<int32_t>(0x4414f0, Clock::it());
            Clock::later(to - today, 360.0f / (Exact)days);
            break;
        }
        case 17: {
            const int32_t to = between(0, counted(), 7);
            Clock::later((to - Clock::month()) * 360, 1);
            break;
        }
        case 18: {
            const int32_t to = between(1, counted(), 100);
            Clock::later((to - Clock::quarters() / 32 - 1) * 2880, 1);
            break;
        }
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x693460[] = {0x55, 0x8b, 0xec, 0x81, 0xec, 0xb8, 0x01, 0x00, 0x00, 0x89, 0x95, 0xa0, 0xfe, 0xff};
REWRITE("RepeatsZY::LettersPut", 0x693460, first_0x693460, (&letters_put), &g_repeats_zy);
static const uint8_t first_0xcc3470[] = {0x53, 0x8b, 0xdc, 0x83, 0xec, 0x08, 0x83, 0xe4, 0xf0, 0x83, 0xc4, 0x04, 0x55, 0x8b};
REWRITE("RepeatsZY::MadeSmaller", 0xcc3470, first_0xcc3470, (&made_smaller), &g_repeats_zy);
static const uint8_t first_0x5c79a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x01, 0x00, 0x00, 0x8b, 0x41};
REWRITE("RepeatsZY::Reaches", 0x5c79a0, first_0x5c79a0, (&reaches), &g_repeats_zy);
static const uint8_t first_0x553060[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZY::SeenFromSeat", 0x553060, first_0x553060, (&seen_from_seat), &g_repeats_zy);
static const uint8_t first_0x5fa250[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x0c, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZY::DialTurned", 0x5fa250, first_0x5fa250, (&dial_turned), &g_repeats_zy);
