// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the screens shown as the game starts
// and a walk along a way, square by square.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zj;

// ---- the screens shown as the game starts -----------------------------------------------------------------------------------------------------
struct Quad {
    float left, top, right, bottom;
    uint32_t of_picture[4];
    uint32_t colour;
};
uint32_t colour(float red, float green, float blue, float solid) {
    const auto part = [](float share) { return (uint32_t)whole((Exact)share * 255.0f); };
    return ((part(solid) << 8 | part(red)) << 8 | part(green)) << 8 | part(blue);
}
struct Startup {
    enum : uint32_t { SCREEN = 4, MOVIE_AT = 8, FADES = 0xc, SHARE = 0x10, QUAD = 0x18, COVER = 0x108, MOVIE = 0x10c, MOVIES = 0x100 };
    enum Screen : uint32_t { FIRST_LOGO = 1, BLACK_LOGO = 3, LEGAL, SECOND_LOGO, RED_LOGO, PUBLISHER, THIRD_LOGO, ONE_OF_THE_MOVIES, FADED_LOGO };
    enum Picture : uint32_t { RED_ONE = 0x60, PUBLISHERS = 0x7c, SECOND = 0x98, THIRD = 0xb4, FIRST = 0xd0, BLACK_ONE = 0xec };
    static constexpr uint32_t FADES_TO_COLOUR = 2;
    static constexpr float DARK_RED = 22.0f / 255.0f;   // (its blue)
    uint8_t *const self;
    void *const on;
    float middle_x, middle_y;
    int32_t size[4];
    uint32_t cover;   // (the colour that is laid over all at the end)

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    float share() const { return its<float>(SHARE); }
    Quad &quad() const { return *its<Quad *>(QUAD); }
    static void drawn(Quad &all) { of(0x6a3c00, &all); }
    void cleared(uint32_t to) const { ask(on, 0x3c, 0u, 0u, 1u, to, 1.0f, 0u); }
    void picture_is(void *picture) const { ask(on, 0xac, picture, at(0x13d0e34)); }
    void in_the_middle(float half_wide, float half_high) const {
        Quad &all = quad();
        all.left = kept((Exact)middle_x - half_wide), all.top = kept((Exact)middle_y - half_high);
        all.right = kept((Exact)middle_x + half_wide), all.bottom = kept((Exact)middle_y + half_high);
        drawn(all);
    }
    void over_all(uint8_t *film) const {   // (a film's own picture, over the whole screen)
        picture_is(field<void *>(film, 0x20));
        Quad &all = quad();
        all.colour = colour(1, 1, 1, share());
        for (uint32_t i = 0; i < 4; i++) all.of_picture[i] = field(film, 0x24 + i * 4);
        in_the_middle(middle_x, middle_y);
    }
    void in_its_size(void *picture) const {
        float room[2];
        const float *const its_size = tell<const float *>(0xbe68a0, picture, (float *)room);
        const float half_wide = kept((Exact)its_size[0] * 0.5f), half_high = kept((Exact)its_size[1] * 0.5f);
        in_the_middle(half_wide, half_high);
    }
    void logo(void *picture, uint32_t behind) const {
        cleared(behind);
        picture_is(picture);
        in_its_size(picture);
    }

    // ---- the legal words
    void line(const char *name, float high, float lines, bool is_rounded_first) const {
        const auto says = [&](float x, float y, uint32_t is_shown) {
            const float from[] = {x, y};
            const GameTextRef found(name);
            tell(0x4042f0, on, (const float *)from, found.chars, is_shown, 0u, 0u, 0u);
        };
        says(0, 0, 0);   // (only to know how wide it is)
        const GameTextRef found(name);
        const Exact down = is_rounded_first ? (Exact)kept((Exact)high * lines) : (Exact)high * lines;
        const float y = kept(below(kept(middle_y + down))), x = kept(below(kept(middle_x - (Exact)field<float>(on, 0x50) * 0.5f)));
        const float from[] = {x, y};
        tell(0x4042f0, on, (const float *)from, found.chars, 1u, 0u, 0u, 0u);
    }
    static bool is_korean() {
        Text language;
        const Block &its = *of<const Block *>(0x453630, &language.block);
        const Text korean(wide_text("Korean"));
        return !tell(0xbce970, (void *)&its, &korean.block);
    }
    void legal() const {
        cleared(colour(1, 1, 1, 1));
        const bool is_other = is_korean();
        const uint32_t font = is_other ? 0x12fd54c : 0x12fc490;
        const float size_of_it = at<float>(is_other ? 0x12f93cc : 0x1302388);
        ask(on, 0xa4, 0x2bu, size_of_it);
        ask(on, 0xa4, 0x2cu, 0.0f);
        tell(0xbd76b0, on, font);
        tell(0xbd6b10, on, colour(0, 0, 0, its(FADES) == FADES_TO_COLOUR ? 1.0f : share()));
        const float *const heights = at<const float *>(font + 8);
        const float high = kept(((Exact)heights[2] + heights[1]) * size_of_it);
        line("Startup_Legal_1", high, 3.5f, true);
        line("Startup_Legal_2", high, 2.5f, false);
        line("Startup_Legal_3", high, 0.5f, false);
        line("Startup_Legal_4", high, -1.5f, false);
        line("Startup_Legal_5", high, -3.5f, true);
        line("Startup_Legal_6", high, -4.5f, false);
        if (!at<uint8_t>(0x130ac24)) of(0x80a7f0, (void *)0x130ac28);
        if (at<uint8_t>(0x130ac28) & 1) line("Startup_Legal_7", high, -6.0f, false);
    }

    // ---- the publisher's logo: it fades by its red when there is no film to come
    static bool is_old_windows() {   // (older than the second Windows 98)
        struct { uint32_t size, major, minor, build, platform; char pack[0x80]; } about;
        about.size = sizeof(about);
        at<int(__stdcall *)(void *)>(0xf26148)(&about);
        if (about.major != 4) return about.major < 4;
        return about.minor < 10 || (about.minor == 10 && !about.pack[1]);
    }
    static bool has_no_film() {
        if (is_old_windows()) return true;
        const Text name(wide_text("AtariLogo"));
        Text film;
        const Block &found = *of<const Block *>(0x404ba0, &film.block, &name.block);
        const Text none(wide_text(""));
        return !tell(0xbce970, (void *)&found, &none.block);
    }

    void shown() {
        const float left = kept(1.0f - (Exact)share());
        cover = colour(1, 1, 1, left);
        Quad &all = quad();
        all.colour = colour(1, 1, 1, its(FADES) == FADES_TO_COLOUR ? 1.0f : share());
        static constexpr uint32_t WHOLE[] = {0, 0, 0x3f800000, 0x3f800000};
        for (uint32_t i = 0; i < 4; i++) all.of_picture[i] = WHOLE[i];
        const uint32_t white = colour(1, 1, 1, 1);
        const auto logo_of = [this](uint32_t which, uint32_t behind) { logo(its<void *>(which), behind); };
        switch (its(SCREEN)) {
        case FIRST_LOGO: logo_of(FIRST, white); break;
        case BLACK_LOGO: logo_of(BLACK_ONE, colour(0, 0, 0, 1)); break;
        case LEGAL: legal(); break;
        case SECOND_LOGO: logo_of(SECOND, white); break;
        case RED_LOGO: logo_of(RED_ONE, colour(1, 0, DARK_RED, 1)); break;
        case PUBLISHER:
            logo_of(PUBLISHERS, white);
            if (has_no_film()) cover = colour(1, 0, DARK_RED, left);
            break;
        case THIRD_LOGO: logo_of(THIRD, white); break;
        case ONE_OF_THE_MOVIES: logo(field<void *>(its<void *>(MOVIES + its(MOVIE_AT) * 4), 8), white); break;
        case FADED_LOGO:
            cleared(colour(share(), share(), share(), 1));
            picture_is(nullptr);
            in_its_size(its<void *>(THIRD));
            cover = colour(0, 0, 0, left);
        }
        if (its(FADES) != FADES_TO_COLOUR) return;
        Quad over = {0, 0, (float)size[2], (float)size[3], {0, 0, 0x3f800000, 0x3f800000}, cover};
        picture_is(at<void *>(0x12f958c));
        drawn(over);
    }
    void step() {
        ask(on, 0xc0, (int32_t *)size);
        ask(on, 0x6c, (float)size[2], (float)size[3]);
        middle_x = kept((Exact)size[2] * 0.5f), middle_y = kept((Exact)size[3] * 0.5f);
        if (uint8_t *const film = its<uint8_t *>(MOVIE)) return over_all(film);
        if (uint8_t *const film = its<uint8_t *>(COVER)) {
            cleared(colour(1, 1, 1, 1));
            return over_all(film);
        }
        shown();
    }
};

// 0x4057a0
void __fastcall startup_drawn(uint8_t *self) {
    g_repeats_zj++;
    Startup{self, field<void *>(at<void *>(0x1103c58), 0x50), 0, 0, {}, 0}.step();
}

// ---- a walk along a way, square by square -----------------------------------------------------------------------------------------------------
struct Point { float x, y, z; };
Exact length(Exact x, Exact z) { return root(x * x + z * z); }
Exact apart(const Point &a, const Point &b) { return length((Exact)a.x - b.x, (Exact)a.z - b.z); }
Point from_to(const Point &from, const Point &to) { return {kept((Exact)to.x - from.x), kept((Exact)to.y - from.y), kept((Exact)to.z - from.z)}; }
Point to_flat(const Point &from, const Point &to) { return {kept((Exact)to.x - from.x), -from.y, kept((Exact)to.z - from.z)}; }   // (to one at no height)

struct Step {   // one square of the way
    enum : uint32_t { SQUARE_X = 0xc, SQUARE_Z = 0x10, IS_KNOWN = 0x20, COMES_IN = 0x24, GOES_OUT = 0x2c, MIDDLE = 0x40, FURTHEST = 0x4c, RADIUS = 0x50, IS_ROUND = 0x58, NOTHING = 0x5c, OWN = 0x64, SIZE = 0x70 };
    uint8_t all[SIZE];

    Step() {
        all[IS_KNOWN] = 0;
        its<uint32_t>(FURTHEST) = 0x7f7fffff;
        its<uint32_t>(NOTHING) = its<uint32_t>(NOTHING + 4) = 0;
        its<uint8_t *>(OWN) = all;
    }
    template <class T = float> T &its(uint32_t at) { return field<T>(all, at); }
    void is(uint8_t *other) {
        const auto words = [&](uint32_t from, uint32_t to) {
            for (uint32_t i = from; i < to; i += 4) its<uint32_t>(i) = field(other, i);
        };
        words(0, IS_KNOWN), words(COMES_IN, 0x38), words(MIDDLE, FURTHEST), words(RADIUS, IS_ROUND);
        all[IS_KNOWN] = other[IS_KNOWN], all[IS_ROUND] = other[IS_ROUND];
    }
    static Point flat(uint8_t *step, uint32_t which) { return {field<float>(step, which), 0, field<float>(step, which + 4)}; }
    static Point middle(uint8_t *step) {   // (of its square)
        Point to = {0, 0, 0};
        ((void(__fastcall *)(uint32_t, uint32_t, float *, float *))0xb66910)(field(step, SQUARE_X), field(step, SQUARE_Z), &to.x, &to.z);
        return to;
    }
};

struct Walk {
    enum : uint32_t {
        SPEED = 0x74, GOAL_SQUARE = 0xb8, TURNS = 0xbd, IS_LEFT = 0xbe, IS_SLOWED = 0xc0, IS_QUICK = 0xc2, NEARLY = 0xdc, IS_TURNED = 0xfd, GOAL = 0x110, NEAR_GOAL = 0x150, AT_STEP = 0x158, TARGET = 0x160,
        IS_STRAIGHT = 0x170, WAY = 0x17c, STATE = 0x180, GOES_BY_ITSELF = 0x184, HOW = 0x1a4, SPEED_BEFORE = 0x1a8
    };
    enum State : uint32_t { FACES, GOES, GOES_ROUND, FACES_NEXT, GOES_TO_GOAL, TURNS_TO_NEXT, IS_LOST };
    enum Gives : uint32_t { GOES_ON, IS_THERE, HAS_NO_WAY };
    struct Way { uint32_t unknown; uint8_t *steps; uint32_t unknown_8; int32_t count; };
    struct Body {
        enum : uint32_t { PLACE = 0x50, SHAPE = 0xe4 };
    };
    uint8_t *const self;
    uint8_t *const body;
    const float time;
    uint32_t gives = GOES_ON;
    uint32_t place[16];
    Point at;
    float turned[12];   // (its axes, four numbers each)
    Point size;
    float most, own_speed;
    Step step;

    template <class T = float> T &its(uint32_t at) const { return field<T>(self, at); }
    void set(uint32_t flag, bool is) const { its<uint8_t>(flag) = is; }
    void becomes(State state) const { its<uint32_t>(STATE) = state; }
    Point &target() const { return its<Point>(TARGET); }
    Point &goal() const { return its<Point>(GOAL); }
    const Point &ahead() const { return *(const Point *)(turned + 8); }
    const Way &way() const { return *its<const Way *>(WAY); }
    int32_t &index() const { return its<int32_t>(AT_STEP); }
    uint8_t *step_at(int32_t i) const { return way().steps + i * Step::SIZE; }
    bool has_next() const { return index() + 1 < way().count; }
    void goal_is_target() const {
        for (uint32_t i = 0; i < 12; i += 4) its<uint32_t>(TARGET + i) = its<uint32_t>(GOAL + i);
    }
    void on_to(int32_t steps) const {
        index() += steps;
        target() = Step::flat(step_at(index()), Step::COMES_IN);
    }

    // ---- what the game's others say
    bool reaches(const Point &to) { return ask<uint8_t>(self, 0x54, &at, &to, its(SPEED), time, &size, most) != 0; }   // (and steps there)
    bool turns_at(uint8_t *other) const { return tell<uint8_t>(0xb668d0, self, other) != 0; }
    bool is_at_middle() { return tell<uint8_t>(0xb67560, self, step.all, &target()) != 0; }
    void speed_found() { tell(0xb67700, self, body, step.all, (uint32_t)its<uint8_t>(HOW)); }
    void moves(const Point &to, uint32_t how) { gives = tell(0xb66ad0, self, time, body, &to, how); }
    static bool is_left_of(const Point &from, const Point &to) { return ((int32_t(__fastcall *)(const Point *, const Point *))0xb2e900)(&from, &to) < 0; }
    float angle_to(const Point &to) const { return ((float(__fastcall *)(const Point *, const Point *))0xb615b0)(&to, &ahead()); }
    bool faces(const Point &to) const {   // (or turns towards it)
        const uint32_t so = tell(0xb64800, self, &to, time, body);
        return so == 2 || __builtin_fabsl((Exact)angle_to(to)) < its(NEARLY);
    }

    void body_placed() const {
        for (uint32_t i = 0; i < 16; i++) field(body, Body::PLACE + i * 4) = place[i];
        field<Point>(body, Body::PLACE + 0x30) = at;
    }
    void size_found() {
        uint8_t *const shape = field<uint8_t *>(body, Body::SHAPE);
        size = {field<float>(shape, 8), field<float>(shape, 0xc), field<float>(shape, 0x10)};
        if (!::at(0x12f468c)) singleton(0x494470);
        const float third = kept((Exact)field<float>(shape, 0x10) * 0.33333f);
        const float some = 0 >= third ? 0 : third;
        most = 1.5f > some ? some : 1.5f;
        own_speed = field<float *>(field<void *>(shape, 4), 0x14)[its<uint8_t>(IS_QUICK) ? 1 : 0];
    }
    struct Square {
        uint8_t x, z;
        bool operator==(const Square &other) const { return x == other.x && z == other.z; }
    };
    static Square square_of(void *ground, const Point &of_it) {
        Square to;
        tell(0x8bcc90, ground, of_it.x, of_it.z, &to.x, &to.z);
        return to;
    }
    static uint32_t what_is_on(Square square) {
        uint8_t *const all = singleton<uint8_t *>(0x491140);
        const int32_t wide = field<int32_t>(all, 0x64);
        if (square.x >= wide || square.z >= field<int32_t>(all, 0x68)) return ~0u;
        return field(field<void *>(all, 0x6c), (square.z * wide + square.x) * 0x18);
    }
    Gives arrives() const {
        set(IS_STRAIGHT, false);
        becomes(IS_LOST);
        return IS_THERE;
    }
    void step_found(bool is_same_square) {
        const int32_t count = way().count;
        if (count > 0 && (its<uint8_t>(GOES_BY_ITSELF) || is_same_square)) {   // straight to the goal
            index() = count - 1;
            step.is(step_at(index()));
            goal_is_target();
            becomes(GOES_TO_GOAL);
            if (!(angle_to(from_to(at, goal())) > 0.2f)) return;
            becomes(FACES);
            step.its(Step::COMES_IN) = goal().x, step.its(Step::COMES_IN + 4) = goal().z;
        } else if (count > 0 && index() >= 0 && index() < count) step.is(step_at(index()));
        else becomes(IS_LOST);
    }

    // ---- the states
    void lost() {
        gives = tell(0xb67960, self, time, body);
        if (gives != HAS_NO_WAY) becomes(FACES);
    }
    void faces_step() {
        set(IS_TURNED, true), set(TURNS, true);
        target() = Step::flat(step.all, Step::COMES_IN);
        if (has_next()) {
            const Point next = Step::middle(step_at(index() + 1));
            const Exact from_there = apart(next, target());
            const Point to = from_to(at, next);
            if (length(to.x, to.z) < from_there) {   // it is past the way in already
                target() = Step::middle(step.all);
                set(IS_SLOWED, false);
            }
        }
        if (faces(from_to(at, target()))) becomes(GOES);
    }
    void goes() {
        if (!has_next()) {
            becomes(GOES_TO_GOAL);
            return goal_is_target();
        }
        if (apart(Step::middle(step.all), target()) >= 5.0f) return becomes(IS_LOST);
        const Point to = from_to(at, target());
        const Point out = to_flat(target(), Step::middle(step_at(index() + 1))), in = to_flat(at, Step::middle(step.all));
        if (is_at_middle()) its(SPEED) = own_speed;
        else speed_found();
        if (!reaches(target())) {
            moves(to, 1);
            set(TURNS, false), set(IS_TURNED, false);
            return;
        }
        body_placed();
        set(IS_STRAIGHT, false);
        if (turns_at(step.all)) return on_to(1);
        const bool turns_here = is_at_middle();
        if (!turns_here) target() = Step::flat(step.all, Step::GOES_OUT);
        set(IS_LEFT, is_left_of(in, out));
        set(TURNS, true);
        becomes(turns_here ? TURNS_TO_NEXT : after_the_bend());
    }
    State after_the_bend() const { return step.all[Step::IS_ROUND] ? GOES_ROUND : FACES_NEXT; }

    void goes_round() {
        if (its(SPEED_BEFORE) <= 1e-5f) speed_found();
        else its(SPEED) = its(SPEED_BEFORE);
        if (!reaches(target())) return round_the_bend();
        body_placed();
        on_to(1);
        const auto goes_straight = [this] {
            set(TURNS, false), set(IS_STRAIGHT, true);
            becomes(GOES);
        };
        if (!has_next()) {
            goes_straight();
            its(SPEED) = its(SPEED_BEFORE);
            return;
        }
        const Point next = Step::middle(step_at(index() + 1));
        const Exact from_there = apart(next, target());
        const Point to = from_to(at, next);
        if (length(to.z, to.x) < from_there) {
            const Point here = Step::middle(step_at(index()));
            if (reaches(here)) {
                body_placed();
                set(IS_LEFT, is_left_of(ahead(), to_flat(here, next)));
                set(TURNS, true);
                return becomes(TURNS_TO_NEXT);
            }
            target() = here;
            set(IS_SLOWED, false);
        }
        goes_straight();
    }
    void round_the_bend() {   // about the bend's middle, always as far from it
        set(TURNS, true);
        const Exact long_ = length(ahead().x, ahead().z);
        Point way_on = {ahead().x, 0, 1.0f};
        if (long_ != 0) {
            const Exact share = 1.0f / long_;
            way_on = {kept(ahead().x * share), kept(kept(0) * share), kept(ahead().z * share)};
        }
        const float speed = its(SPEED);
        const Exact x = (Exact)way_on.x * speed * time, y = (Exact)kept((Exact)way_on.y * speed) * time;
        const float z = kept((Exact)kept((Exact)way_on.z * speed) * time);
        const Point middle = {step.its(Step::MIDDLE), 0, step.its(Step::MIDDLE + 8)};
        const Point moved = {kept(at.x + x), kept(y + at.y), kept((Exact)z + at.z)};
        Point out = {kept((Exact)moved.x - middle.x), 0, kept((Exact)moved.z - middle.z)};
        const Point back = {kept((Exact)out.x * kept(-1)), -0.0f, kept((Exact)out.z * kept(-1))};
        tell(0xbed820, (float *)turned, 0x10f2ea0u, its<uint8_t>(IS_LEFT) ? &out : &back);
        const Exact share = step.its(Step::RADIUS) / (root((Exact)out.z * out.z + (Exact)out.y * out.y + (Exact)out.x * out.x) + 1.17549435e-38f);
        out = {kept(out.x * share), kept(out.y * share), kept(out.z * share)};
        const Exact to_x = (Exact)out.x + middle.x;
        const Point to = {kept(to_x), out.y, kept((Exact)out.z + middle.z)};
        size.x = kept((Exact)size.x * 0.33333334f);
        if (length(to_x - at.x, (Exact)to.z - at.z) > 12.0f) return becomes(IS_LOST);
        if (tell<uint8_t>(0xb621b0, self, &at, &to, &size, &ahead(), most)) {
            becomes(IS_LOST);
            gives = HAS_NO_WAY;
            return;
        }
        float *const m = &field<float>(body, Body::PLACE);
        for (uint32_t row = 0; row < 12; row += 4) {
            for (uint32_t i = 0; i < 3; i++) ((uint32_t *)m)[row + i] = ((const uint32_t *)turned)[row + i];
            m[row + 3] = 0;
        }
        m[12] = to.x, m[13] = to.y, m[14] = to.z, m[15] = 1.0f;
    }
    void faces_next() {
        target() = Step::flat(step.all, Step::COMES_IN);
        set(TURNS, true), set(IS_TURNED, true);
        if (!faces(from_to(at, target()))) return;
        on_to(1);
        goes_on();
    }
    void goes_on() const {
        becomes(GOES);
        set(TURNS, false), set(IS_TURNED, false);
    }
    void to_the_last() const {
        becomes(GOES_TO_GOAL);
        goal_is_target();
        index() = way().count - 1;
    }
    void turns_to_next() {
        if (!has_next()) return to_the_last();
        const Point next = Step::middle(step_at(index() + 1));
        set(TURNS, true), set(IS_TURNED, true);
        if (!faces(to_flat(at, next))) return;
        uint8_t *const following = step_at(index() + 1);
        if (turns_at(following) && index() + 2 < way().count) {
            on_to(2);
            return goes_on();
        }
        if (turns_at(following)) return to_the_last();
        index()++;
        step.is(step_at(index()));
        const Point middle = Step::middle(step.all), in = Step::flat(step.all, Step::COMES_IN);
        const bool is_there = reaches(in);
        const Exact x = (Exact)middle.x - at.x, z = (Exact)middle.z - at.z;
        const Point to_in = from_to(at, in);
        const Exact to_it = length(to_in.x, to_in.z);
        const auto goes_to = [this](const Point &to) {
            target() = to;
            goes_on();
        };
        if (!is_there && to_it < length(x, z)) return goes_to(in);
        if (!is_there) {
            if (to_it > length(x, kept(z))) goes_to(middle);
            return;
        }
        body_placed();
        Step after;
        after.is(step_at(index() + 1));
        const Point its_middle = Step::middle(after.all), on = {kept((Exact)its_middle.x - middle.x), 0, kept((Exact)its_middle.z - middle.z)};
        target() = Step::flat(step_at(index()), Step::GOES_OUT);
        set(IS_LEFT, is_left_of(to_flat(at, middle), on));
        set(TURNS, true), set(IS_TURNED, false);
        becomes(after_the_bend());
    }
    void goes_to_goal() {
        set(TURNS, false), set(IS_TURNED, false);
        const Point to = from_to(at, target());
        speed_found();
        moves(to, length(to.x, to.z) <= size.z ? 0 : 1);
    }

    uint32_t goes_one_step() {
        for (uint32_t i = 0; i < 16; i++) place[i] = field(body, Body::PLACE + i * 4);
        at = *(const Point *)(place + 12);
        uint8_t *const world = singleton<uint8_t *>(0x40a090);
        if (!(world[0x2c] & 1)) of(0x800860, world);
        void *const ground = field<void *>(world, 0x54);
        for (uint32_t i = 0; i < 12; i++)
            if (i % 4 != 3) ((uint32_t *)turned)[i] = place[i];
        size_found();
        const Square here = square_of(ground, at);
        if (reaches(goal())) {
            body_placed();
            return arrives();
        }
        if (apart(at, goal()) <= its(NEAR_GOAL)) return arrives();
        const Square there = square_of(ground, goal());
        const uint32_t what = what_is_on(there);
        if (its<uint32_t>(STATE) != IS_LOST && what != its<uint32_t>(GOAL_SQUARE)) return HAS_NO_WAY;
        step_found(here == there);
        switch (its<uint32_t>(STATE)) {
        case FACES: faces_step(); break;
        case GOES: goes(); break;
        case GOES_ROUND: goes_round(); break;
        case FACES_NEXT: faces_next(); break;
        case GOES_TO_GOAL: goes_to_goal(); break;
        case TURNS_TO_NEXT: turns_to_next(); break;
        case IS_LOST: lost(); break;
        default: becomes(IS_LOST);
        }
        return gives;
    }
};

// 0xb67c50
uint32_t __thiscall walk_goes_on(uint8_t *self, float time, uint8_t *body) {
    g_repeats_zj++;
    Walk its{self, body, time};
    return its.goes_one_step();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4057a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x84, 0x50, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZJ::StartupDrawn", 0x4057a0, first_0x4057a0, (&startup_drawn), &g_repeats_zj);
static const uint8_t first_0xb67c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZJ::WalkGoesOn", 0xb67c50, first_0xb67c50, (&walk_goes_on), &g_repeats_zj);
