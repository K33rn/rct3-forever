// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a guest's way to a ride that is
// swum, a number put into words, what is shown of a guest, the water of a slide's end, the looks of people found and a park made ready.
#include "exact_math.h"
#include "repeats.h"
#include "trains.h"

namespace {

volatile long g_repeats_zh;

struct Point { float x, y, z; };

// ---- a guest's way to a ride that is swum -----------------------------------------------------------------------------------------------------
struct Swimming {
    enum : uint32_t { SEAT = 0xb8, PIECE = 0x100, WAY = 0x11c, GROUP = 0x120, IS_AT_PIECE = 0x124, STATE = 0x140, FLAGS = 0x144 };
    enum State : uint32_t { LOST, TO_PIECE, OFF_IT, SWIMS, GOES_IN, TURNS, CHANGES, TURNS_BACK, SETTLES, RESTS, COMES_OUT, TO_SEAT, BESIDE_SEAT };
    enum Flags : uint32_t { IS_IN = 1, IS_CHANGED = 2, IS_BUSY = 4 };
    static constexpr uint32_t THE_MODEL = 0x130b5c8;
    uint8_t *const self;
    const uint32_t with;   // (whatever the step is given, handed on)

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *piece() const { return (uint8_t *)ref_interface<THE_PIECE>(self + PIECE); }
    void *car() const { return ask<void *>(self, 0x68); }
    void ends() const { tell(0x4d2800, self, 0xdu, 0u); }
    void becomes(State state) const { its(STATE) = state; }
    bool is_there(const Point &to) const { return tell<uint8_t>(0x4d1c30, self, with, &to) != 0; }
    static const float *place_of(uint8_t *thing) { return &field<float>(ref_interface<THE_MODEL>(thing + 0x94), 0xf0); }

    static constexpr float NOTHING = 0, BESIDE = 2.1f;   // (the axes count for nothing at a seat, but the first one beside it)
    static float along(const float *m, uint32_t i) { return kept((((Exact)m[8 + i] + m[4 + i]) + m[i]) * NOTHING + m[12 + i]); }
    static float beside(const float *m, uint32_t i) { return kept((((Exact)m[8 + i] + m[4 + i]) * NOTHING - (Exact)m[i] * BESIDE) + m[12 + i]); }
    void to_seat(State state) const {
        const bool is_other = state == OFF_IT;
        const uint32_t found = is_other ? 0x531730 : 0x5316a0, let_go = is_other ? 0x5355e0 : 0x5355b0;
        if (!car() || !tell(found, car(), its(SEAT))) return ends();
        tell(let_go, car(), its(SEAT));
        const float *const m = place_of(tell<uint8_t *>(found, car(), its(SEAT)));
        Point to;
        if (state == TO_SEAT) to = {along(m, 0), along(m, 1), along(m, 2)};
        else to = {beside(m, 0), beside(m, 1), beside(m, 2)};
        if (state == BESIDE_SEAT) to.x = kept((((Exact)m[8] + m[4]) * NOTHING + m[12]) - (Exact)m[0] * BESIDE);   // (worked out the other way round)
        if (is_there(to)) ends();
    }
    void to_piece() const {
        const float *const at = place_of(piece()) + 12;
        if (!is_there({at[0], at[1], at[2]})) return;
        its<uint8_t>(IS_AT_PIECE) = 1;
        of(0x4ea3c0, self);
    }

    bool is_half_done() const { return ((float(__fastcall *)(void *))0x4e5ee0)(self) > 1.0f; }
    bool is_done() const { return of<uint8_t>(0x4e5f20, self) != 0; }
    void moves(uint32_t how) const { tell(0x4e5f00, self, how); }
    void swims() const {
        if (!tell<uint8_t>(0x4e7e00, self, with)) return;
        const int32_t way = its<int32_t>(WAY);
        of(way == 0 ? 0x4eb1f0 : way == -1 ? 0x4eb3d0 : 0x4ea320, self);
    }
    void swims_on() const {
        becomes(SWIMS);
        moves(0);
    }
    // A change that comes halfway through the move, or at its end.
    template <class F> bool at_half(bool is_to_come, F comes) const {
        if (is_to_come && is_half_done()) comes();
        return is_done();
    }
    void step() const {
        if (!piece()) return ends();
        if (its(FLAGS) & IS_BUSY && !tell<uint8_t>(0x4eb0a0, self, with)) its(FLAGS) &= ~IS_BUSY;
        const auto goes_in = [this] { of(0x4ea380, self); };
        const auto changes = [this] { its(FLAGS) |= IS_CHANGED | IS_BUSY; };
        const auto comes_out = [this] { of(0x4e5f80, self); };
        switch (const State state = its<State>(STATE)) {
        case LOST: return ends();
        case TO_PIECE: return to_piece();
        case OFF_IT: case TO_SEAT: case BESIDE_SEAT: return to_seat(state);
        case SWIMS: return swims();
        case GOES_IN:
            if (!at_half(!(its(FLAGS) & IS_IN), goes_in)) return;
            if (!(its(FLAGS) & IS_IN)) goes_in();
            return becomes(TURNS);
        case TURNS:
            if (!tell<uint8_t>(0x4e6ca0, self, with)) return;
            becomes(CHANGES);
            return moves(0x5a);
        case CHANGES:
            if (!at_half(!(its(FLAGS) & IS_CHANGED), changes)) return;
            if (!(its(FLAGS) & IS_CHANGED)) changes();
            its(FLAGS) &= ~IS_CHANGED;
            moves(0);
            return becomes(TURNS_BACK);
        case TURNS_BACK:
            if (!tell<uint8_t>(0x4e6670, self, with)) return;
            moves(0x23);
            return becomes(SETTLES);
        case SETTLES:
            if (its(FLAGS) & IS_BUSY) return;
            if (its(GROUP) != 1 || tell<uint8_t>(0x4e9e50, self, its(WAY), 2u)) return swims_on();
            becomes(RESTS);
            return moves(0x11);
        case RESTS:
            if (is_done()) swims_on();
            return;
        case COMES_OUT:
            if (!at_half(its(FLAGS) & IS_IN, comes_out)) return;
            if (its(FLAGS) & IS_IN) comes_out();
            of(0x4ea3c0, self);
        }
    }
};

// 0x4eb650
uint32_t __thiscall swimming_goes_on(uint8_t *self, uint32_t with) {
    g_repeats_zh++;
    Swimming{self, with}.step();
    return 0;
}

// ---- a number put into words -------------------------------------------------------------------------------------------------------------------
struct InWords {
    enum : uint32_t { FLAGS = 0xdc, LETTERS = 0x114, DIGITS = 0x148, AFTER_POINT = 0x14c, OWN = 0x150 };
    enum Kind : uint32_t {
        MONEY = 0x1000, MONEY_OR_NONE = 0x2000, LENGTH = 0x3000, SHARE = 0x4000, DIGITED = 0x5000, SPEED = 0x6000, OWN_WAY = 0x7000, TIME = 0x8000, HOURS = 0x9000, DATE = 0xa000, WEIGHT = 0xb000, TURNS = 0xc000, HEAT = 0xd000,
        FORCE = 0xe000, PARK_MONEY = 0xf000, MINUTES = 0x10000, DAYS = 0x11000, KINDS = 0x1f000, IS_FRACTION = 0x800
    };
    uint8_t *const self;
    Block *const to;
    const int32_t number;
    const uint32_t word;   // (of the fraction)

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    char *letters() const { return (char *)self + LETTERS; }
    float fraction() const { return *(const float *)&word; }
    void says(const char *what) const { *to = wide_text(what); }
    void money(int32_t of_it, uint32_t how) const { ((void(__fastcall *)(Block *, int32_t, uint32_t))0x6be770)(to, of_it, how); }
    template <class T> void as_real(uint32_t function, T value) const {
        static_assert(sizeof(T) == 4);
        tell(function, to, value);
    }
    template <class T> void as_speed(T value) const { ((void(__fastcall *)(Block *, uint8_t, uint32_t))0x444f10)(to, 1, *(const uint32_t *)&value); }
    template <class T> void own_way(uint32_t slot, T value) const {
        if (void *const own = its<void *>(OWN)) ask(own, slot, to, value);
        else says("???");
    }
    // the kinds that are the same for a whole number and a fraction: with a function for whole ones, or one for fractions
    static uint32_t whole_ones(uint32_t kind) { return kind == TIME ? 0x442c60 : kind == HOURS ? 0x443b70 : kind == DATE ? 0x443ae0 : kind == MINUTES ? 0x442fd0 : kind == DAYS ? 0x443340 : 0; }
    static uint32_t real_ones(uint32_t kind) { return kind == LENGTH ? 0x9ea1f0 : kind == WEIGHT ? 0x49dd30 : kind == TURNS ? 0x430be0 : kind == HEAT ? 0x49ddb0 : kind == FORCE ? 0x49de30 : 0; }

    void of_number(uint32_t kind) const {
        char form[0x14];
        if (const uint32_t function = whole_ones(kind)) of(function, to, number);
        else if (const uint32_t function = real_ones(kind)) as_real(function, (float)number);
        else switch (kind) {
        case MONEY: return money(number, 0);
        case MONEY_OR_NONE: return number ? money(number, 0) : says("");
        case PARK_MONEY: return money(number, the_park()[0x68] & 1);
        case SPEED: return as_speed((float)number);
        case OWN_WAY: return own_way(0, number);
        case SHARE:
            print(letters(), "%d%%", number);
            return says(letters());
        case DIGITED:
            print(form, "%%%dd", its(DIGITS));
            print(letters(), form, number);
            return says(letters());
        default:
            print(letters(), "%d", number);
            return says(letters());
        }
    }
    void of_fraction(uint32_t kind) const {
        char form[0x14];
        const char *how = "%g";
        if (const uint32_t function = whole_ones(kind)) return (void)of(function, to, whole(fraction()));
        if (const uint32_t function = real_ones(kind)) return as_real(function, word);
        switch (kind) {
        case MONEY: return money(whole(below(fraction())), 0);
        case MONEY_OR_NONE: return fraction() == 0 ? says("") : money(number, 0);   // (the whole number that is given with it)
        case SPEED: return as_speed(word);
        case OWN_WAY: return own_way(4, word);
        case SHARE: how = "%.3g%%"; break;
        case DIGITED:
            print(form, "%%%d.%df", its(DIGITS), its(AFTER_POINT));
            how = form;
        }
        print(letters(), how, (double)fraction());
        of(0x49d480, letters());
        says(letters());
    }
};

// 0x6a1120
Block *__thiscall number_in_words(uint8_t *self, Block *to, int32_t number, uint32_t fraction) {
    g_repeats_zh++;
    const InWords its{self, to, number, fraction};
    const uint32_t flags = its.its(InWords::FLAGS), kind = flags & InWords::KINDS;
    if (flags & InWords::IS_FRACTION) its.of_fraction(kind);
    else its.of_number(kind);
    return to;
}

// ---- what is shown of a guest -----------------------------------------------------------------------------------------------------------------
struct Shown {
    enum : uint32_t { GUEST = 8, MIND = 0xc, SITS = 0x10, FIRST_LINE = 0x14 };
    enum Line : uint32_t { AGE, KIND, NAME, DOES, FROM, TO, WHY, NUMBERS, SITS_AT = 0xe };
    uint8_t *const self;

    void *line(uint32_t which) const { return field<void **>(self, FIRST_LINE + which * 4); }
    void says(uint32_t which, const Block &text) const { tell(0x615d70, line(which), &text); }
    void says(uint32_t which, const char *letters) const { tell(0x616260, line(which), letters); }
    template <class T> static Block printed(const char *form, T value) {
        char letters[0x100];
        print(letters, form, value);
        return wide_text(letters);
    }
    void guest(uint8_t *its) const {
        {
            const Text years(printed("%d", of(0x4bf100, its))), months(printed("%d", of(0x4bf0b0, its)));
            uint8_t *const kept_clock = at<uint8_t *>(0x1106c54), *const clock = kept_clock ? kept_clock : singleton<uint8_t *>(0x444090);
            const Text now(printed("%f", (double)field<float>(clock, 0x48))), born(printed("%f", (double)field<float>(its, 0x7c)));
            Text texts[6];
            const Block *whole = joined(born.block, &texts[0].block, ":now=");
            whole = joined(*whole, &texts[1].block, now.block);
            whole = joined(*whole, &texts[2].block, ", age: m=");
            whole = joined(*whole, &texts[3].block, months.block);
            whole = joined(*whole, &texts[4].block, ", y=");
            says(AGE, *joined(*whole, &texts[5].block, years.block));
        }
        says(KIND, of<const char *>(0x4bef70, field<void *>(its, 0x70)));
        Text name;
        says(NAME, *tell<Block *>(0x4c12a0, its, &name.block));
    }
    void mind(uint8_t *its) const {
        says(DOES, of<const char *>(0x4de1c0, field<void *>(its, 0x148)));
        const auto said = [&](uint32_t which, uint32_t words, uint32_t at) {
            Text text;
            says(which, *of<Block *>(words, &text.block, field(its, at)));
        };
        said(FROM, 0x532110, 0x258), said(TO, 0x532110, 0x25c), said(WHY, 0x4c3eb0, 0x260);
        static constexpr uint32_t ALL[] = {0x250, 0x14c, 0x158, 0x14c, 0x154, 0x268, 0x26c};
        for (uint32_t i = 0; i < 7; i++) tell(0x6162d0, line(NUMBERS + i), field(its, ALL[i]));
    }
    void seat(uint8_t *its) const {
        char letters[0x100];
        print(letters, "%d, train=%d, car=%d, seatIndex=%d", field(its, 0x3e0), field(its, 0x3e4), field(its, 0x3e8), field(its, 0x3ec));
        says(SITS_AT, letters);
    }
};

// 0x4b9d60
void __thiscall guest_shown(uint8_t *self, uint32_t) {
    g_repeats_zh++;
    const Shown its{self};
    if (uint8_t *const guest = field<uint8_t *>(self, Shown::GUEST)) its.guest(guest);
    if (uint8_t *const mind = field<uint8_t *>(self, Shown::MIND)) its.mind(mind);
    if (uint8_t *const seat = field<uint8_t *>(self, Shown::SITS)) its.seat(seat);
}

// ---- the end of a water slide -----------------------------------------------------------------------------------------------------------------
struct SlideEnd {
    enum : uint32_t { WHOLE = 0x40, MODEL = 0x54, STATE = 0x1dc, SPRAYS = 0x310, COUNT = 0x350 };   // (this is a part of the whole piece)
    static constexpr uint32_t THE_MODEL = 0x130b5c8;
    uint8_t *const self;
    uint8_t *const whole = self - WHOLE;

    void *bones() const { return field<uint8_t *>(ref_interface<THE_MODEL>(self + MODEL), 0x84) + 8; }
    void sprays() const {   // where water sprays: at bones of these names
        if (field(self, COUNT)) return;
        struct Spray { Point at; uint32_t unknown; };
        for (const char *const bone : (const char *const[]){"ParticleStart05_rsWaterSpray", "ParticleEnd05_rsWaterSpray", "ParticleStart11_rsWaterSpray", "ParticleEnd11_rsWaterSpray"}) {
            const int32_t which = [&] {
                const Text name(wide_text(bone));
                return ask<int32_t>(bones(), 0, &name.block);
            }();
            if (which < 0) continue;
            void *const all = bones();
            Point &at = ((Spray *)(self + SPRAYS))[field(self, COUNT)++].at;
            float room[16];
            const float *const place = ask<const float *>(all, 8, (float *)room, which);
            at = {place[12], place[13], place[14]};
        }
    }
    void *station() const { return of<void *>(0x5bffe0, whole); }
    void *ride() const { return of<void *>(0x5d4950, station()); }
    void guests_told() const {   // (those who stand around it, of the ride's own kind)
        if (!station() || !ride()) return;
        void *const its_ride = ride();
        const auto kind = [its_ride] { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, its_ride)); };
        if (kind()[1] < 3 || kind()[0] != 0x15) return;
        int32_t box[8];
        of(0x843900, box);
        ask(self, 0x1c, (int32_t *)box);
        tell(0xb98870, singleton(0x491140), box[0] - 1, box[1] - 1, box[2] + 1, box[3] + 1);
    }
};

// 0x5cc010
void __thiscall slide_end_ready(uint8_t *self, uint8_t is_only_told) {
    g_repeats_zh++;
    const SlideEnd its{self};
    uint8_t *const whole = its.whole;
    tell(0x5c9640, whole, field(self, SlideEnd::STATE));
    of(0x5c1070, whole);
    of(0x5c7450, whole);
    if (!is_only_told) {
        of(0x5cb500, whole);
        its.sprays();
        its.guests_told();
    }
    tell(0x5c83a0, whole, 1u, whole + 0x2f4);
    tell(0x5c83a0, whole, 0u, whole + 0x2f8);
}

// ---- how far the loading is -------------------------------------------------------------------------------------------------------------------
void loaded(float share) {
    const Text none(wide_text(""));
    tell(0x617eb0, at<void *>(0x12f5770), &none.block, share, 1u);
}

// ---- the looks of people, found in a folder and those in it -----------------------------------------------------------------------------------
Block bytes_or_none(const char *letters) { return letters ? made_by(0xbcfb10, letters) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
struct Found {   // (as Files, but the folder may be none)
    uint32_t files[2];
    Found(const char *folder, const char *kind) {
        const Text every(made_by(0xbcfb10, kind)), in(bytes_or_none(folder));
        tell(0xbe5570, (uint32_t *)files, &in.block, &every.block);
    }
    ~Found() { of(0xbe47b0, files); }
    Files &all() { return *(Files *)files; }
};
const char *ended(Block &text) {   // a text in bytes, with an end
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
struct Looks {
    enum : uint32_t { COUNT = 0x64, DONE = 0x68 };
    uint8_t *const self;
    const char *const folder;
    const bool is_counting;

    void in_folder(Text &path, const Block &name) const { ((void(__fastcall *)(Block *, const char *, const Block *))0x438960)(&path.block, folder, &name); }
    int32_t &its(uint32_t at) const { return field<int32_t>(self, at); }
    void taken(Files &files) const {
        if (is_counting) {
            its(COUNT)++;
            return;
        }
        {
            FileName name(files), again(files);
            Text start, path;
            const int32_t end = tell<int32_t>(0xbcf540, &name.block, (uint32_t)'_', -1);
            tell(0xbd0e90, &again.block, &start.block, 0u, end);
            in_folder(path, start.block);
            tell(0x7bcb20, self, ended(path.block));
        }
        loaded(kept((Exact)its(DONE) / its(COUNT) * 0.2f + 0.3f));
        its(DONE)++;
    }
    static bool is_named(FileName &&file, const char *name) {
        const Text other(made_by(0xbcfb10, name));
        return !tell(0xbcf040, &file.block, &other.block);
    }
    static void all_found(uint8_t *self, const char *folder, bool is_counting) {
        const Looks its{self, folder, is_counting};
        if (is_counting && !((int32_t(__cdecl *)(const char *, const char *))0xde22df)(folder, "Characters\\")) its.its(COUNT) = its.its(DONE) = 0;
        {
            Found stubs(folder, "*_Stub.common.ovl");
            for (; stubs.all().more(); stubs.all().next())
                if (!stubs.all().is_folder()) its.taken(stubs.all());
        }
        Found all(folder, "*");
        for (Files &files = all.all(); files.more(); files.next()) {
            if (!files.is_folder()) continue;
            const bool is_itself = is_named(FileName(files), ".") || is_named(FileName(files), "..");
            if (is_itself) continue;
            const FileName name(files);
            Text path, whole;
            its.in_folder(path, name.block);
            tell(0x403e10, &path.block, &whole.block, "\\");
            all_found(self, ended(whole.block), is_counting);
        }
    }
};

// 0x7bd760
void __thiscall looks_found(uint8_t *self, const char *folder, uint8_t is_counting) {
    g_repeats_zh++;
    Looks::all_found(self, folder, is_counting);
}

// ---- a park made ready to be loaded -----------------------------------------------------------------------------------------------------------
void activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
}
void ground_ready() {
    if (!at(0x1311650)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        activated(at<uint8_t *>(0x1311650));
        tell(0x8d41b0, at<void *>(0x1311650), 0x5au, 0x5au);
    }
    activated(at<uint8_t *>(0x1311650));
}
void paths_ready() {
    uint8_t *&its = at<uint8_t *>(0x130625c);
    if (!its) {
        void *const room = memory(0xd0);
        its = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        activated(its);
    }
    activated(its);
}

// 0x809be0
void __cdecl park_made_ready() {
    g_repeats_zh++;
    const auto done = [](uint32_t function) { singleton(function); };
    const auto its_done = [](uint32_t function, uint32_t object) { of(function, at<void *>(object)); };
    const auto shows = [](uint32_t what) { tell(0x617e40, at<void *>(0x12f5770), at(what), 1u); };
    shows(0x12f575c);
    tell(0x9b0890, at<void *>(0x1341408), 1u, 1u);
    loaded(0.1f);
    done(0x733270), done(0x73b7c0);
    loaded(0.2f);
    done(0xac4980), done(0xba68d0);
    uint8_t *const all = at<uint8_t *>(0x1106e38);
    tell(0x4632e0, all, all + 0xc);
    loaded(0.3f);
    done(0x7bea50), its_done(0x744a90, 0x13064a4);
    loaded(0.7f);
    ground_ready();
    loaded(0.8f);
    paths_ready();
    uint8_t *const pieces = at<uint8_t *>(0x130aad8);
    activated(pieces ? pieces : singleton<uint8_t *>(0x7f0060));
    of(0x87f2b0, singleton(0x8839b0));
    loaded(0.9f);
    its_done(0x4a4950, 0x12f4b1c), its_done(0xb935a0, 0x13d0200), its_done(0xb329c0, 0x13ce934), its_done(0xb11320, 0x13ce71c), its_done(0x875e40, 0x1310ef8), its_done(0xa2aef0, 0x1342788);
    loaded(0.95f);
    its_done(0xa2a200, 0x134276c);
    shows(0x12f5768);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4eb650[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZH::SwimmingGoesOn", 0x4eb650, first_0x4eb650, (&swimming_goes_on), &g_repeats_zh);
static const uint8_t first_0x6a1120[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x43, 0xcd, 0xe3, 0x00, 0x64};
REWRITE("RepeatsZH::NumberInWords", 0x6a1120, first_0x6a1120, (&number_in_words), &g_repeats_zh);
static const uint8_t first_0x4b9d60[] = {0x6a, 0xff, 0x68, 0x1a, 0x25, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZH::GuestShown", 0x4b9d60, first_0x4b9d60, (&guest_shown), &g_repeats_zh);
static const uint8_t first_0x5cc010[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x5c, 0x52, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZH::SlideEndReady", 0x5cc010, first_0x5cc010, (&slide_end_ready), &g_repeats_zh);
static const uint8_t first_0x7bd760[] = {0x6a, 0xff, 0x68, 0xef, 0x76, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZH::LooksFound", 0x7bd760, first_0x7bd760, (&looks_found), &g_repeats_zh);
static const uint8_t first_0x809be0[] = {0x6a, 0xff, 0x68, 0x1b, 0xcb, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZH::ParkMadeReady", 0x809be0, first_0x809be0, (&park_made_ready), &g_repeats_zh);
