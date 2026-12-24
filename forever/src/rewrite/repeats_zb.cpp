// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the crowd's murmur, the bar
// with the park's date, weather and money, and whether something can come down where it is.
#include "exact_math.h"
#include "park_sounds.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zb;

struct Place { float x, y, z; };

// ---- the crowd's murmur ----------------------------------------------------------------------------------------------------------------------
// Three recordings of a crowd go round for ever, each in one ear a little faster than in the other. Two of them are heard at a time, the
// share of each wandering, to the left and the right of where the camera looks: the louder the more guests are near.
struct Murmur {
    enum : uint32_t { LISTENER = 0x4c, SHARE = 0x50, SHARE_WANTED = 0x54, SOUNDS = 0x58, FIRST = 0x70, SECOND = 0x74, RECORDINGS = 3 };
    struct Heard {   // what the camera hears, kept by the game
        Place from;
        uint32_t unknown;
        Place looked_at;
        uint32_t others;
        Place lowest;
        uint32_t more;
        Place highest;
        uint32_t rest[2];
        float nearness, half_width;
        int32_t guests;
    };
    static_assert(__builtin_offsetof(Heard, guests) == 0x4c);
    static constexpr uint32_t HEARD = 0x1306ce0;
    uint8_t *const self;

    template <class T> T &its(uint32_t at) const { return field<T>(self, at); }
    static Heard &heard() { return ::at<Heard>(HEARD); }
    Sound *&sound(uint32_t recording, uint32_t ear) const { return its<Sound *[2]>(SOUNDS + recording * 8)[ear]; }
    static bool is_wanted() {
        const auto state = [] { return field<uint32_t>(singleton<void *>(0x440fd0), 0x70); };
        return (state() == 6 || state() == 4 || state() == 7) && !field<uint8_t>(singleton<void *>(0x440fd0), 0x6c);
    }
    static void loud(Sound *sound, Exact loudness) {
        const uint32_t kind = sound->kind;
        sound->loudness = kept(loudness);
        field<float>(sound->settings, 0x58) = ::at<const uint32_t[1]>(0x12f0168)[kind] ? 0 : kept(loudness * ::at<const float[1]>(0x10edd40)[kind]);
    }
    void begin() const {
        static constexpr uint32_t CROWDS[RECORDINGS] = {0x1305028, 0x1301aac, 0x12fdc70};
        static const char *const NAMES[RECORDINGS][2] = {{"Murmur1L", "Murmur1R"}, {"Murmur2L", "Murmur2R"}, {"Murmur3L", "Murmur3R"}};
        for (uint32_t i = 0; i < RECORDINGS; i++)
            for (uint32_t ear = 0; ear < 2; ear++) {
                Sound *&made = sound(i, ear);
                if (made || !::at(CROWDS[i])) continue;
                float nowhere[3] = {0, 0, 0};
                made = sound_made(0x64, 0x47d160, ::at(CROWDS[i]), nowhere);
                sound_named(made, NAMES[i][ear]);
                if (ear == 0) sound_goes_on(made, 1.01f, 0.990099f);
                else sound_goes_on(made, 0.99f, 1.010101f);
                heard_from(made, 900000, 1000000);
                loud(made, 0);
            }
    }
    void wander(float time) const {   // (the share goes to the one wanted, then another is)
        float &share = its<float>(SHARE), &wanted = its<float>(SHARE_WANTED);
        const Exact step = (Exact)time * 0.1f;
        const bool rises = share < wanted;
        const Exact now = rises ? step + share : share - step;
        share = kept(now);
        if (rises ? !(now > wanted) : !(now < wanted)) return;
        share = wanted;
        wanted = ((float(__cdecl *)())0x475180)();
    }
    void listen(Place &left, Place &right, float &loudness) const;
    void heard_at(const Place &left, const Place &right, float loudness) const;
};

Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}

void Murmur::listen(Place &left, Place &right, float &loudness) const {
    uint8_t *cameras = ::at<uint8_t *>(0x13429a8);
    if (!cameras) cameras = singleton<uint8_t *>(0xa63450);
    uint8_t *const own = field<uint8_t *>(cameras, 0x48), *const view = own ? own : cameras + 0x200;
    void *const all = (void *)HEARD;
    tell(0x7b2730, all, view + 0x160, 40.0f);
    if (void *const listener = its<void *>(LISTENER)) {
        uint32_t box[7];
        tell(0x7b90a0, listener, tell(0x7b2c10, box, &heard().lowest, &heard().highest, all));
    }
    of(0x7b3b20, all);

    // both ears are as far from the middle as the camera sees there, two steps ahead of it
    const Heard &now = heard();
    const Exact ahead_y = (Exact)now.looked_at.y - now.from.y, ahead_z = (Exact)now.looked_at.z - now.from.z;
    const float ahead_x = kept((Exact)now.looked_at.x - now.from.x), kept_z = kept(ahead_z);
    const Exact wide = ((Exact)now.half_width + now.half_width) / root(squared<210>(ahead_x, ahead_y, ahead_z));
    const float *const to_right = &field<float>(view, 0x120);
    const Place side = {kept(wide * to_right[0]), kept(wide * to_right[1]), kept(wide * to_right[2])};
    const Exact by = 2.0f / (root(squared<210>(ahead_x, ahead_y, kept_z)) + __FLT_MIN__);
    const float by_x = kept(by * ahead_x), by_y = kept(ahead_y * by);
    const Exact x = (Exact)by_x + now.from.x;
    const float y = kept((Exact)now.from.y + by_y), z = kept((Exact)now.from.z + by * kept_z);
    left = {kept(x - side.x), kept((Exact)y - side.y), kept((Exact)z - side.z)};
    right = {kept(x + side.x), kept((Exact)y + side.y), kept((Exact)z + side.z)};

    const float near_by = kept(raised(now.nearness, 0.5)), many = kept((Exact)now.guests * 0.04f);
    loudness = now.guests < 2 ? 0 : many > near_by ? near_by : many;
}

void Murmur::heard_at(const Place &left, const Place &right, float loudness) const {
    const uint32_t first = its<uint32_t>(FIRST), second = its<uint32_t>(SECOND);
    const auto placed = [&](uint32_t which, Exact share) {
        for (uint32_t ear = 0; ear < 2; ear++)
            if (Sound *const it = sound(which - 1, ear)) {
                field<Place>(it->settings, 0x60) = ear ? right : left;
                loud(it, share * loudness);
            }
    };
    placed(first, its<float>(SHARE));
    placed(second, (Exact)1.0f - its<float>(SHARE));
    uint32_t silent = 1;
    while ((silent == first || silent == second) && ++silent <= RECORDINGS) {}
    for (uint32_t ear = 0; ear < 2; ear++)
        if (Sound *const it = sound(silent - 1, ear)) loud(it, 0);
}

void crowd_murmurs(const Murmur &murmur, float time) {
    const bool is_wanted = Murmur::is_wanted();
    if (is_wanted) murmur.begin(), murmur.wander(time);
    Place left, right;
    float loudness;
    murmur.listen(left, right, loudness);
    if (is_wanted) murmur.heard_at(left, right, loudness);
}

// 0x7b9ee0
void __thiscall crowd_heard(uint8_t *self, float time) {
    g_repeats_zb++;
    crowd_murmurs({self}, time);
}

// ---- the bar with the park's date, weather and money ----------------------------------------------------------------------------------------------
struct PictureRef {   // (as GameTextRef, of the pictures)
    uint32_t room[16];
    const uint16_t *const chars;
    explicit PictureRef(const char *name) : chars(field<const uint16_t *>(tell<void *>(0x41cb90, room, name, 0x1303cfcu, 1u), 8)) {}
    PictureRef(const PictureRef &) = delete;
    ~PictureRef() { tell(0xbd1880, room); }
};
struct ParkBar {
    enum : uint32_t { SPEEDS = 0x1c, MONEY = 0x2c, GUESTS = 0x30, RATING = 0x38, WEATHER = 0x44, NEXT_ARROW = 0x48, NEXT_WEATHER = 0x4c, DATE = 0x50, DATE_SHOWN = 0x60 };
    enum : uint32_t { TIP = 0x9c, FLAGS = 0x94, FONT = 0xec, SCALE = 0xe4 };
    uint8_t *const self;

    uint8_t *control(uint32_t at) const { return field<uint8_t *>(self, at); }
    void says(uint32_t which, const Block *text) const { tell(0x6ae070, control(which), text); }
    static uint8_t *known_or(uint32_t kept_at, uint32_t get) {
        uint8_t *const known = ::at<uint8_t *>(kept_at);
        return known ? known : singleton<uint8_t *>(get);
    }
    static uint8_t *clock() { return known_or(0x1106c54, 0x444090); }
    static uint8_t *scenario() { return known_or(0x1306194, 0x708520); }
    static uint8_t *weather() { return known_or(0x1341930, 0x9ead70); }
    void speeds() const;
    void date() const;
    void forecast() const;
    void rating() const;
    void money() const;
    void guests() const;
};

// The four buttons for how fast the game goes, the one in use lit.
void ParkBar::speeds() const {
    static const char *const NAMES[4][2] = {
        {"Top_Pause", "Top_PauseSelected"}, {"Top_Play", "Top_PlaySelected"}, {"Top_FastForward", "Top_FastForwardSelected"}, {"Top_SuperFastForward", "Top_SuperFastForwardSelected"}};
    enum : uint32_t { STANDS_STILL = 1, IS_LEFT = 2, SLOWEST = 0x17 };
    uint32_t lit = 0;
    if ((field<uint32_t>(::at<void *>(0x1103c58), 0x2dc) & (STANDS_STILL | IS_LEFT)) != STANDS_STILL) lit = SLOWEST - field<uint32_t>(singleton<void *>(0x440fd0), 0x74);
    if (lit > 3) return;
    for (uint32_t i = 0; i < 4; i++) {
        const PictureRef picture(NAMES[i][i == lit]);
        tell(0x67b800, control(SPEEDS + i * 4), picture.chars, 0u);
    }
}

// The time and the date; and the date alone, only when it is another one.
void ParkBar::date() const {
    struct Season { uint32_t unknown[2]; const uint16_t *name; };
    const int32_t minutes = whole((Exact)1440.0f * field<float>(clock(), 0x4c));
    uint8_t *const now = clock();
    const int32_t quarter = whole(kept(below(kept(((Exact)field<float>(now, 0x48) - field<float>(now, 0x54)) * (1 / 90.0f)))));
    const Text season(wide_or_none(::at<const Season *const[1]>(0x10eee50)[quarter / 4 % 8]->name));
    const uint8_t is_short = season.block->length > 6;   // (a long name leaves less for the date)
    Text time(no_wide_text());
    {
        Text made;
        text_shared(time.block, *((Block * (__fastcall *)(Block *, int32_t))0x444b10)(&made.block, minutes));
    }
    const auto date_of = [](Text &to, uint8_t how) { return ((Block * (__fastcall *)(Block *, uint8_t, float))0x444f10)(&to.block, how, field<float>(clock(), 0x48)); };
    {
        Text day, spaced, whole_one;
        tell(0x41bea0, control(DATE), joined(*joined(*date_of(day, is_short), &spaced.block, "  "), &whole_one.block, time.block));
    }
    Text day;
    date_of(day, 0);
    Block &shown = field<Block>(self, DATE_SHOWN);
    if (tell(0xbce970, &day.block, &shown)) {
        text_shared(shown, day.block);
        says(DATE, &shown);
    }
}

// The weather, and the one that comes when that is known.
void ParkBar::forecast() const {
    enum : uint32_t { IS_SEEN = 1, STATES = 0x18 };
    if (!(field<uint8_t>(control(WEATHER), FLAGS) & IS_SEEN)) return;
    const auto shown = [&](uint32_t which, uint32_t picture_of, uint32_t words_of_it) {
        const uint32_t picture = of(picture_of, weather());
        tell(0x6b0230, control(which), picture, 0u);
        {
            Text words;
            says(which, tell<const Block *>(words_of_it, weather(), &words.block));
        }
        field<uint32_t>(control(which), FLAGS) &= ~STATES;
    };
    shown(WEATHER, 0x9e8df0, 0x9eaf10);
    const bool is_known = of<uint8_t>(0x9e8e10, weather()) != 0;
    const uint32_t arrow = is_known ? 0x6afc20 : 0x6b0990;
    of(arrow, control(NEXT_ARROW));
    of(arrow, control(NEXT_WEATHER));
    if (is_known) shown(NEXT_WEATHER, 0x9e8e00, 0x9eaf30);
}

void ParkBar::rating() const {
    Text tip;
    {
        uint8_t *const all = scenario();
        char digits[16];
        print(digits, "%d", whole(field<const float *>(all, 0x128)[field<uint32_t>(all, 0x12c)]));
        const Text number(wide_text(digits));
        const GameTextRef found("Toolbar_TT_ParkRating");
        const Text label(words_of(found));
        Text spaced, with_number, line;
        const Block &first = *joined(*joined(*joined(label.block, &spaced.block, " "), &with_number.block, number.block), &line.block, "\n");
        joined(first, &tip.block, field<Block>(scenario(), 0x1e8));
    }
    says(RATING, &tip.block);
}

// The money in the font that it fits in.
void ParkBar::money() const {
    enum : uint32_t { FONTS = 0x12f84c8, USUAL_SIZE = 0x1302bd8, SMALL_SIZE = 0x12fec4c, USUAL_FONT = 0x13037d8, SMALL_FONT = 0x1304744 };
    float size[2];
    {
        Text amount;
        const Block *const its = ask<const Block *>(control(MONEY), 0xf4, &amount.block);
        const uint32_t scale = ::at(USUAL_SIZE), font = ::at(USUAL_FONT + 8);
        if (!::at(FONTS))
            if (void *const room = memory(0x38)) of(0x699ea0, room);
        tell(0x692710, ::at<void *>(FONTS), size, its, font, scale, scale, 0u);
    }
    uint8_t *const box = control(MONEY);
    const bool fits = !((Exact)field<float>(box, 0x84) - field<float>(box, 0x7c) < size[0]);
    tell(0xbd14e0, box + FONT, fits ? USUAL_FONT : SMALL_FONT);
    const uint32_t scale = ::at(fits ? USUAL_SIZE : SMALL_SIZE);
    for (uint32_t i = 0; i < 2; i++) field<uint32_t>(control(MONEY), SCALE + i * 4) = scale;
}

void ParkBar::guests() const {
    if (!::at(0x1103b9c)) {
        const GameTextRef found("Toolbar_TT_GuestsInPark");
        tell(0xbd14e0, control(GUESTS) + TIP, &found);
        return;
    }
    char wanted[28];   // (the makers' own: how many guests the park should have)
    print(wanted, "%.0f", (double)field<float>(scenario(), 0x18c));
    const Text heading(wide_text("\nDebug ideal guests: "));
    const GameTextRef found("Toolbar_TT_GuestsInPark");
    Text start, tip;
    const Block &first = *((Block * (__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&start.block, found.chars, &heading.block);
    says(GUESTS, joined(first, &tip.block, wanted));
}

// 0x6575b0: everything on the bar, when it is there.
void __thiscall park_bar_filled(uint8_t *self, uint32_t) {
    g_repeats_zb++;
    if (!(self[-0x60] & 1)) return;
    const ParkBar bar{self};
    bar.speeds();
    bar.date();
    bar.forecast();
    bar.rating();
    bar.money();
    bar.guests();
}

// ---- whether something can come down where it is ---------------------------------------------------------------------------------------------------
void activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
}
template <class F> uint8_t *manager(uint32_t address, uint32_t size, uint32_t make, F when_made) {   // (it makes itself known at `address`)
    if (!at(address)) {
        if (void *const room = memory(size)) tell(make, room, 0u, 0u, 0u);
        activated(at<uint8_t *>(address));
        when_made(at<uint8_t *>(address));
    }
    return at<uint8_t *>(address);
}
uint8_t *terrain() {
    return manager(0x1311650, 0x98, 0x8d63a0, [](uint8_t *made) { tell(0x8d41b0, made, 0x5au, 0x5au); });
}

// 0xb49e90: its four feet, the places half way between them and the one in the middle must be dry, level and in the same path or none.
struct Landing {
    enum : uint32_t { MODEL = 0xa8, FEET = 4, AROUND = 8, PLACES = 9 };
    struct Foot { float x, z; };
    struct Square { uint8_t x, z; };
    uint8_t *const model;
    Foot feet[FEET];
    Square squares[PLACES];   // (the feet's, those between, the middle's)

    bool find_feet() {
        static const char *const NAMES[FEET] = {"bottom01", "bottom02", "bottom03", "bottom04"};
        int32_t bones[FEET];
        for (uint32_t i = 0; i < FEET; i++) {
            const Text name(wide_text(NAMES[i]));
            bones[i] = ask<int32_t>(model, 4, &name.block, 0u);
        }
        for (const int32_t bone : bones)
            if (bone == -1) return false;
        uint8_t is_placed = 0;   // (as the last foot has it)
        for (uint32_t i = 0; i < FEET; i++) {
            const float *const at = tell<const float *>(0x8619e0, model, bones[i], &is_placed);
            feet[i] = {at[12], at[14]};
        }
        if (is_placed) return true;
        for (Foot &foot : feet) foot = {kept((Exact)foot.x + field<float>(model, 0x90)), kept((Exact)foot.z + field<float>(model, 0x98))};
        return true;
    }
    bool is_level() const {
        void *const ground = field<void *>(terrain(), 0x7c);
        float slope[4], lowest = 0, highest = 0;
        slope[3] = __FLT_MAX__;
        float heights[FEET];
        for (uint32_t i = 0; i < FEET; i++) heights[i] = kept(tell<Exact>(0x8f6760, ground, feet[i].x, feet[i].z, slope));
        lowest = highest = heights[FEET - 1];
        for (int i = FEET - 2; i >= 0; i--) {
            if (highest < heights[i]) highest = heights[i];
            if (lowest > heights[i]) lowest = heights[i];
        }
        return !((Exact)highest - lowest > 0.5f);
    }
    void find_squares() {
        uint8_t *const ground = terrain();
        activated(ground);
        void *const land = field<void *>(ground, 0x54);
        const auto square_at = [&](uint32_t which, float x, float z) { tell(0x8bcc90, land, x, z, &squares[which].x, &squares[which].z); };
        const auto between = [&](uint32_t which, const Foot &a, const Foot &b) { square_at(which, kept(((Exact)a.x + b.x) * 0.5f), kept(((Exact)a.z + b.z) * 0.5f)); };
        for (uint32_t i = 0; i < FEET; i++) square_at(i, feet[i].x, feet[i].z);
        for (uint32_t i = 0; i < FEET; i++) between(FEET + i, feet[i], feet[(i + 1) % FEET]);
        between(AROUND, feet[0], feet[2]);
    }
    bool is_dry() const {
        uint32_t depth = 0;
        uint8_t what = 0;
        for (uint32_t i = 0; i < AROUND; i++)
            if (tell(0x93dbf0, manager(0x133a270, 0x178, 0x947720, [](uint8_t *) {}), (uint32_t)squares[i].x, (uint32_t)squares[i].z, &depth, &what)) return false;
        return true;
    }
    bool is_all_one() const {
        struct Paths {
            uint8_t unknown[0x64];
            int32_t columns, rows;
            struct { int32_t path; uint32_t more[5]; } *squares;
        };
        const Paths *const paths = singleton<const Paths *>(0x491140);
        const auto path_at = [&](const Square &at) { return at.x < paths->columns && at.z < paths->rows ? paths->squares[at.z * paths->columns + at.x].path : -1; };
        for (uint32_t i = 1; i < PLACES; i++)
            if (path_at(squares[i]) != path_at(squares[0])) return false;
        return true;
    }
};
uint8_t __fastcall can_come_down(uint8_t *self) {
    g_repeats_zb++;
    uint8_t *const model = field<uint8_t *>(self, Landing::MODEL);
    if (!model) return 0;
    Landing landing{model, {}, {}};
    if (!landing.find_feet() || !landing.is_level()) return 0;
    landing.find_squares();
    return landing.is_dry() && landing.is_all_one();
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7b9ee0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x64, 0x71, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZB::CrowdHeard", 0x7b9ee0, first_0x7b9ee0, (&crowd_heard), &g_repeats_zb);
static const uint8_t first_0x6575b0[] = {0x6a, 0xff, 0x68, 0xd6, 0x53, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZB::ParkBarFilled", 0x6575b0, first_0x6575b0, (&park_bar_filled), &g_repeats_zb);
static const uint8_t first_0xb49e90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x7a, 0x4d, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZB::CanComeDown", 0xb49e90, first_0xb49e90, (&can_come_down), &g_repeats_zb);
