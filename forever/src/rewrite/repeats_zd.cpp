// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a car's sounds, a train
// made of its cars, a piece of scenery made ready to be drawn.
#include "exact_math.h"
#include "repeats.h"
#include "trains.h"

namespace {

volatile long g_repeats_zd;

// ---- a car's sounds --------------------------------------------------------------------------------------------------------------------------
// What a car is heard to do changes with its state: a sound for its chain, one for its motor and one for its rolling, each going on
// until another takes its place.
struct CarSounds {
    enum : uint32_t { PLACE = 0x160, STATE = 0x384, CHAIN = 0x390, MOTOR = 0x394, ROLLING = 0x398, FLAGS = 0x39c, SETTINGS = 0x414, PLAYER = 0x42c, HAS_CHAIN = 0x7c4, HAS_MOTOR = 0x7c8, LIFTS = 0x7d0, SWINGS = 0x7d4, SWUNG = 0x7d8 };
    enum Setting : uint32_t { AT_REST = 0x4c, IN_MOTION = 0x50, ROLLS = 0x58, STARTS = 0x7c };
    uint8_t *const self;

    template <class T = int32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    int32_t setting(uint32_t which) const { return field<int32_t>(its<void *>(SETTINGS), which); }
    void *player() const { return its<void *>(PLAYER); }
    static int32_t only() { return at<int32_t>(0x10ee438); }   // (one sound for everything, when there is one)
    bool slows() const { return its<uint32_t>(FLAGS) >> 4 & 1; }
    void play(int32_t sound) const {
        tell(0x869890, player(), sound, 1u);
        tell(0x860530, player(), self + PLACE);
    }
    void stop(int32_t sound) const { tell(0x865610, player(), sound); }
    void change(uint32_t playing, int32_t to) const {   // (to another, or on with the first)
        const int32_t now = its(playing);
        if (now >= 0) tell(0x869950, player(), now, to);
        else play(to);
        its(playing) = to;
    }

    // the states with a sound of the chain's or the motor's: those of a car without either go to the next
    struct Heard { uint32_t needs, sound, playing; bool has_next; };
    void sound_of(uint32_t state) const {
        static constexpr Heard HEARD[] = {{HAS_CHAIN, 0x64, CHAIN, true}, {0, 0x68, CHAIN, false}, {HAS_MOTOR, 0x74, MOTOR, true}, {0, 0x78, MOTOR, false},
                                          {HAS_CHAIN, 0x5c, CHAIN, true}, {HAS_CHAIN, 0x60, CHAIN, false}, {HAS_MOTOR, 0x6c, MOTOR, true}, {0, 0x70, MOTOR, false}};
        const Heard &now = HEARD[state - 8];
        if (now.needs && !its(now.needs)) {
            if (now.has_next) goes_to(state + 1);
            return;
        }
        if (!player()) return;
        if (only() >= 0) return play(only());
        const int32_t sound = setting(now.sound);
        if (sound >= 0) return change(now.playing, sound);
        if (its(now.playing) >= 0) stop(its(now.playing));
        its(now.playing) = sound;
    }
    void rolls() const {
        if (!player()) return;
        if (only() >= 0) return play(only());
        const int32_t sound = setting(ROLLS), now = its(ROLLING);
        if (sound >= 0) return change(ROLLING, sound);
        if (now < 0 || its(LIFTS) || its(SWINGS)) return;
        stop(now);
        its(ROLLING) = sound;
    }
    void lifts_begin() const {
        if (player()) {
            const int32_t sound = setting(STARTS);
            if (only() >= 0) play(only());
            else if (sound >= 0) {
                play(sound);
                its(ROLLING) = sound;
            }
        }
        tell(0x50b450, self, 1u);
        of(0x51bad0, self);
    }
    void moves(uint32_t how) const { tell(0x50e980, self, how); }

    void goes_to(uint32_t state) const {
        enum : uint32_t { RESTS, MOVES, SLOWS, WAITS, ROLLS_ON, ENDS = 6 };
        for (;;) {
            if (its<uint32_t>(STATE) == MOVES && state == RESTS) return;
            its<uint32_t>(STATE) = state;
            if (state == ENDS) of(0x5242e0, self);
            else if (state >= 8 && state <= 0xf) sound_of(state);

            const bool is_heard = its(ROLLING) >= 0;
            switch (its<uint32_t>(STATE)) {
            case RESTS:
                if (setting(AT_REST) >= 0) {
                    if (!is_heard || its(ROLLING) == setting(ROLLS)) moves(0);
                    return;
                }
                if (its(LIFTS) && !is_heard) lifts_begin();
                if (its(SWINGS)) {
                    tell(0x51de90, self, 5u);
                    its<uint32_t>(FLAGS) &= ~0x40u;
                }
                state = MOVES;
                continue;
            case MOVES:
                if (setting(IN_MOTION) >= 0) moves(slows() ? 2 : 1);
                return;
            case SLOWS:
                if (setting(IN_MOTION) >= 0) {
                    if (!is_heard && !slows()) moves(1);
                } else if (its(LIFTS)) {
                    if (is_heard) tell(0x50b450, self, 4u);
                } else if (its(SWINGS) && is_heard && its(SWUNG)) tell(0x51de90, self, 4u);
                return;
            case WAITS:
                if (is_heard) return;
                state = ROLLS_ON;
                continue;
            }
            return rolls();
        }
    }
};

// 0x525a50
void __thiscall car_heard(uint8_t *self, uint32_t state) {
    g_repeats_zd++;
    CarSounds{self}.goes_to(state);
}

// ---- a train made of its cars ----------------------------------------------------------------------------------------------------------------
void complains(const Text &message, const char *title) {   // (to whoever makes rides)
    const Text heading(wide_text(title));
    of(0x468450, &message.block, &heading.block);
}
struct TrainMade {
    enum Which : uint32_t { FRONT, SECOND, MIDDLE, PENULTIMATE, REAR, LINK, KINDS };
    enum : uint32_t { NAME = 0xd0, NO_NAME = 0xd4, NAME_FOUND = 0x294, NAME_LETTERS = 0x2ac, IS_DARK = 0x290, WEIGHT = 0x124, SOUGHT = 0x120, STARTED_AT = 0xfc, TRACK = 0xd8, HEARD = 0x20c };
    struct Sizes { float unknown, length, more, before, behind, link_before, link_behind; };   // of a kind of car
    uint8_t *const self;
    uint8_t *const ride;
    uint32_t count;
    const bool is_measured_only;
    void *settings = nullptr;   // (there once they are found by the train's name)

    template <class T = float> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *kind(uint32_t which) const { return tell<uint8_t *>(0xbcd1f0, settings, which); }
    static const Sizes &sizes(uint8_t *kind) { return *field<const Sizes *>(kind, 0xd4); }
    uint8_t *place_of(uint32_t car) const { return its<uint8_t *>(Train::CARS) + car * 0x1c; }
    void named(uint32_t at, const Block &letters) const {
        Text name;
        tell(0xbcfef0, &name.block, &letters);
        text_shared(its<Block>(at), name.block);
    }

    // What is missing of a kind of car's shapes is told.
    void looked_over(uint32_t which) const {
        uint8_t *const its_kind = kind(which);
        if (!its_kind || (its_kind[9] >= 3 && field(its_kind, 0x13c))) return;
        Text label;
        {
            const char *const letters = field<const char *>(its_kind, 0);
            const Text name(letters ? wide_text(letters) : no_wide_text());
            Text opened, with_kind;
            Block *const start = joined(name.block, &opened.block, " (");
            joined(*joined(*start, &with_kind.block, ((const char *(__fastcall *)(uint32_t))0xbcd250)(which)), &label.block, ") ");
        }
        void *const shapes = field<void *>(its_kind, its<uint32_t>(IS_DARK) ? 0x128 : 0xc);
        if (!shapes) {
            Text message;
            {
                const Text start(wide_text("no SVD for car "));
                joined(start.block, &message.block, label.block);
            }
            complains(message, "no .svd for car");
        }
        const int32_t missing = of<int32_t>(0xce21f0, shapes);
        if (missing < 0) return;
        Text number, message;
        numbered(&number.block, missing);
        {
            const Text start(wide_text("missing .shp/.shs for LOD "));
            Text with_number, on_car;
            Block *const first = joined(start.block, &with_number.block, number.block);
            joined(*joined(*first, &on_car.block, " on car "), &message.block, label.block);
        }
        complains(message, "no .shp/.shs for car");
    }

    // A car of each kind that counts by itself is one more; one between every two makes nearly twice as many.
    void count_own() {
        for (uint32_t which = FRONT; which < KINDS; which++) {
            uint8_t *const its_kind = kind(which);
            if (!its_kind || of(0x5601f0, its_kind)) continue;
            if (which == LINK) count = count * 2 - 1;
            else count++;
        }
    }

    struct Chosen { uint32_t which; uint8_t *kind; };
    Chosen first_of(const uint32_t *order, uint32_t many) const {
        Chosen last{};
        for (uint32_t i = 0; i < many && !last.kind; i++) last = {order[i], kind(order[i])};
        return last;
    }
    Chosen chosen(int32_t car) const {
        int32_t place = car, places = (int32_t)count;
        if (uint8_t *const link = kind(LINK)) {
            if (car & 1 && car != (int32_t)count - 1) return {LINK, link};
            place = car / 2, places = ((int32_t)count + 1) / 2;
        }
        const uint32_t own = place == places - 1 ? REAR : !place ? FRONT : place == 1 ? SECOND : place == places - 2 ? PENULTIMATE : MIDDLE;
        static constexpr uint32_t AT_FRONT[] = {FRONT, SECOND, MIDDLE}, BETWEEN[] = {MIDDLE, FRONT};
        const uint32_t others[] = {own, MIDDLE, FRONT};
        const Chosen found = own == FRONT ? first_of(AT_FRONT, 3) : own == MIDDLE ? first_of(BETWEEN, 2) : first_of(others, 3);
        if (!found.kind) none_for(car, place, places);
        return found;
    }
    void none_for(int32_t car, int32_t place, int32_t places) const {
        static constexpr const char *NAMES[] = {"Front ", "Second ", "Middle ", "Penultimate ", "Rear ", "Link "};
        const char *missing[KINDS];
        for (uint32_t which = KINDS; which--;) missing[which] = kind(which) ? "" : NAMES[which];
        Block &name = its<Block>(NAME_LETTERS);
        if (name->room <= name->length || name->bytes[name->length]) {
            tell(0xbd02b0, &name, name->length);
            name->bytes[name->length] = 0;
        }
        char told[0x400];
        print(told, "train %s: no car for %d of %d (%d of %d ignoring linkCar): undefined cars: %s%s%s%s%s%s", name->bytes, car, count, place, places, missing[FRONT], missing[SECOND], missing[MIDDLE], missing[PENULTIMATE], missing[REAR],
              missing[LINK]);
        const Text title(wide_text("Undefined ride car")), message(wide_text(told));
        of(0x468450, &message.block, &title.block);
    }

    static void car_begun(void *room) { tell(0x51bf70, room, 0u, 0u, 0u); }
    void car_set(void *car, const Chosen &as, int32_t at) const { tell(0x519b30, car, as.kind, as.which, self, count, at); }
    void add(const Chosen &as, int32_t at) const {
        void *car = nullptr;
        if (!is_measured_only) {
            if (void *const room = memory(0x980)) car = tell<void *>(0x51bf70, room, 0u, 0u, 0u);
            car_set(car, as, at);
            if (!at) field(car, 0x39c) |= 8;
        } else if (!field(as.kind, 0xd4)) {   // (its sizes are found as one is made)
            uint32_t room[0x980 / 4];
            car_begun(room);
            car_set(room, as, at);
            of(0x5230f0, room);
        }
        kept_anew<true>(place_of(at), 0xf36c18, car, 0x5068d0);
        if (car) its(WEIGHT) = kept((Exact)field<float>(car, 0x194) + its(WEIGHT));
    }
    // A link's two ends lie inside the cars that it joins.
    void overlap(uint8_t *before, uint8_t *now, int32_t at) const {
        constexpr float LEAST = -999;   // (what stands for none)
        if (!(sizes(before).link_behind > LEAST) || !(sizes(now).link_before > LEAST)) return;
        const float less = kept((Exact)sizes(now).link_before + sizes(before).link_behind);
        its(Train::LENGTH) = kept((Exact)its(Train::LENGTH) - less);
        if (is_measured_only) return;
        const auto link = [&] { return (uint8_t *)ref_interface<THE_CAR>(place_of(at - 1)); };
        const float gap = field<float>(link(), 0x190);
        field<float>(link(), 0x190) = kept((Exact)gap - less);
    }
    void cars_made() {
        Chosen last{};
        uint8_t *before = nullptr;
        for (int32_t i = 0; i < (int32_t)count; i++) {
            const Chosen now = chosen(i);
            add(now, i);
            float &length = its(Train::LENGTH);
            const Exact longer = (Exact)sizes(now.kind).length + length;
            length = kept(longer);
            if (!i) length = kept(longer + sizes(now.kind).before);
            if (i == (int32_t)count - 1) length = kept((Exact)sizes(now.kind).behind + length);
            if (last.kind && before && last.which == LINK) overlap(before, now.kind, i);
            before = last.kind;
            last = now;
        }
    }
};

// 0x56dc80
void __thiscall train_made_up(uint8_t *self, const void *name, uint8_t *ride, void *track, uint32_t count, uint32_t sought, uint8_t is_counted_anew, uint8_t is_measured_only) {
    g_repeats_zd++;
    TrainMade train{self, ride, count, is_measured_only != 0};
    tell(0xbd14e0, self + TrainMade::NAME_FOUND, name);
    train.named(TrainMade::NAME, train.its<Block>(TrainMade::NAME_LETTERS));
    const Text empty(((Block(__fastcall *)(uint8_t))0xbd0520)(1));
    tell(0xbd1430, self + TrainMade::NAME_FOUND, &empty.block);
    train.named(TrainMade::NO_NAME, empty.block);
    kept_anew(self + 0x44, 0xf2cd3c, ride, 0x4b52d0);
    kept_anew(self + TrainMade::TRACK, 0xf3b08c, track, 0x560f00);
    train.its<uint32_t>(TrainMade::SOUGHT) = sought;
    train.settings = train.its<void *>(Train::SETTINGS);
    const void *const its_ride = of<void *>(0x564420, self), *const station = its_ride ? of<void *>(0x5d4f10, its_ride) : nullptr;
    train.its<uint32_t>(TrainMade::IS_DARK) = station && of(0x5be0c0, station) == 1;
    for (uint32_t which = 0; which < TrainMade::KINDS; which++) train.looked_over(which);

    train.its<uint32_t>(Train::STICKS) = field(train.settings, 0x30);
    train.its<uint32_t>(Train::SLOWS) = field(train.settings, 0x2c);
    train.its(TrainMade::WEIGHT) = train.its(Train::LENGTH) = 0;
    if (is_counted_anew) train.count_own();
    tell(0x56bee0, self + Train::CARS, train.count);
    train.cars_made();

    train.its(TrainMade::STARTED_AT) = train.its(Train::PLACE);
    train.its(Train::SPEED) = train.its(Train::GAINS) = 0;
    if (is_measured_only) return;
    if (!(self[0x2c] & 1)) of(0x800860, self);
    const void *const kind = of<void *>(0xbb3e70, of<void *>(0xbb4280, field<void *>(ride, 0x6f4)));
    if (field((void *)kind, 0x30) & 0x800) tell(0x57a0d0, self + TrainMade::HEARD, self);
}

// ---- a piece of scenery made ready to be drawn -----------------------------------------------------------------------------------------------
// Its shape has several levels of detail, each of parts: plain ones, ones that move with bones, or one flat picture that turns to the
// camera. A thing to draw is made for each part, then the way it is painted.
struct Tint { uint32_t colours[3]; };
struct Skin {
    uint32_t unknown[4], tinted;   // (which of the three colours it takes)
    Tint only_its(Tint given) const {
        for (uint32_t i = 0; i < 3; i++)
            if (!(tinted >> i & 1)) given.colours[i] = 0;
        return given;
    }
};
struct Part {
    uint32_t unknown;
    const Skin *skin;
    uint8_t *picture;
    uint32_t blend;   // (2: see-through)
    uint32_t flags, mesh;
};
struct PlainShape { uint32_t unknown[9]; int32_t count; Part *const *parts; };
struct BoneShape {
    uint32_t unknown[14];
    int32_t still;             // how many parts do not move
    Part *const *still_parts;
    uint32_t more;
    int32_t moving;
    Part *const *moving_parts;
};
static_assert(__builtin_offsetof(BoneShape, moving) == 0x44 && __builtin_offsetof(BoneShape, still) == 0x38);
struct Level {   // of detail
    enum Kind : uint32_t { PLAIN, BONES = 3, BILLBOARD = 4 } kind;
    const char *name;
    const PlainShape *plain;
    uint32_t unknown[2];
    const BoneShape *bones;
    const Skin *skin;
    uint8_t *picture;
    float width, height;
    uint32_t box[4];
};
struct Shape { uint32_t unknown[5]; int32_t count; const Level *const *levels; };
struct Piece {
    enum Flags : uint32_t { SEE_THROUGH = 1, LIT = 2, IS_SHADE = 4, IS_REFLECTED = 8, IS_MIRROR = 0x20 };
    enum : uint32_t { MIRROR_AT = 0x134, WHERE = 0x130, HEIGHT = 0x64, ANIMATIONS = 0x70, BILLBOARD = 0xf4, BILLBOARD_BOX = 0x108 };
    uint32_t flags, number, *object;
    const Shape *shape;
    uint32_t rest[0x1c];
    // what is made of each level's parts
    uint32_t *drawn[4], drawn_at[4], *moved[4], moved_at[4], *painted[4], painted_at[4];
    uint32_t colour, own_animation[4];
};
static_assert(__builtin_offsetof(Piece, drawn) == 0x80 && __builtin_offsetof(Piece, own_animation) == 0xe4);

struct SceneryMade {
    uint8_t *const self;
    Piece *const piece;
    const Tint tint;
    const uint32_t shine, paint, paint_more;
    const bool is_shade;
    const uint32_t usual;   // (when in a picture's turn most things are drawn)
    void *const scene = at<void *>(0x130bbf8);

    enum Way : uint32_t { STILL = 2, MOVED = 3, STILL_MOVED = 4 };
    uint32_t where() const { return piece->flags & Piece::IS_REFLECTED ? 0 : field(piece, Piece::WHERE); }
    static uint32_t of_piece(const void *drawn) { return (uint32_t)(uintptr_t)drawn; }
    uint32_t *room_in(uint32_t count, uint32_t *kept_at) const { return tell<uint32_t *>(0x891680, self + 0x10 + count * 0x1c, kept_at); }
    uint32_t painted(const Skin *skin, uint8_t *picture) const {
        const Tint own = skin->only_its(tint);
        return *tell<uint32_t *>(0x89c780, self, skin, picture, &own, shine);
    }
    uint32_t painted(const Part &part) const { return painted(part.skin ? part.skin : at<const Skin *>(0x1310e60), part.picture); }
    static void drawn_late(uint32_t drawn) { of(0x853ad0, (void *)(uintptr_t)drawn); }
    uint32_t paint_of(uint32_t drawn, uint32_t way) const { return tell(0x854a20, (void *)(uintptr_t)drawn, paint, paint_more, way); }
    uint32_t turn(const Part &part) const {
        uint32_t its = usual;
        if (is_shade) {
            const Text fills(made_by(0xbcfb10, "SIFillZ"));
            if (!tell(0xbcf040, part.picture + 8, &fills.block)) its = 2;
        }
        return part.blend == 2 ? 1 : its;
    }

    // some parts show a picture of the game's own: of a sign, of flowing water, of a video
    enum Special : uint32_t { NONE = 0, WATER = 4, ON_WATER = 8, SCREEN = 0x1000, SIGN = 0x8000 };
    static Special special(const Part &part) { return part.flags & SIGN ? SIGN : part.flags & WATER ? WATER : part.flags & SCREEN ? SCREEN : NONE; }
    uint32_t special_drawn(const Part &part, Special kind, uint32_t depth) const {
        const uint32_t its_turn = turn(part);
        uint32_t picture, last = 0;
        if (kind == SIGN) {
            void *const signs = at<void *>(0x1106e38);
            const int32_t found = tell<int32_t>(0x45e4f0, signs, piece->object);
            const bool is_there = found >= 0 && found < field<int32_t>(signs, 0x18);
            picture = of(0x465860, is_there ? field<void **>(signs, 0x14)[found] : field<void *>(signs, 0x1c));
        } else if (kind == SCREEN) {
            uint32_t shown;
            of(0x42d200, &shown);
            tell(0x42dea0, at<void *>(0x1103be0), &shown, field(piece, 0x138), part.flags);
            picture = shown;
        } else if (part.flags & ON_WATER) {
            picture = tell(0x4983b0, at<void *>(0x12f46a4), field(piece, Piece::MIRROR_AT), part.picture);
            last = 2;
        } else {
            picture = of(0xcc1c60, (void *)(uintptr_t)painted(part));
            last = 1;
        }
        return tell(0x8563b0, scene, its_turn, where(), picture, part.mesh, depth, last);
    }
    uint32_t common_drawn(const Part &part, uint32_t its_turn, uint32_t picture, uint32_t depth, bool is_lit) const { return tell(0x856350, scene, its_turn, where(), picture, part.mesh, depth, 0u, (uint32_t)is_lit); }
    bool is_lit() const { return piece->flags & Piece::LIT; }

    bool is_mirror(const Part &part) const {
        if (part.blend != 2 || !(piece->flags & Piece::IS_REFLECTED)) return false;
        const uint32_t *const kind = (const uint32_t *)(uintptr_t)piece->object[3];
        return (int32_t)(kind[0] & 0xff000000) >= 0x1000000 && kind[0xd];
    }
    void mirror(uint32_t level, int32_t at, const Part &part, uint32_t its_turn, uint32_t picture, uint32_t depth) const {
        piece->flags |= Piece::SEE_THROUGH | Piece::IS_MIRROR;
        void *const place = field<void *>(piece, Piece::WHERE);
        uint32_t &made = piece->drawn[level][at];
        made = tell(0x856350, scene, its_turn, place, picture, part.mesh, depth, 0u, (uint32_t)is_lit());
        drawn_late(made);
        of(0x856440, (void *)(uintptr_t)made);
        drawn_late(field((void *)(uintptr_t)made, 0x6c));
        const float above = kept((Exact)field<float>(place, 0x30) - field<float>(piece, Piece::HEIGHT));
        field<float>(piece, Piece::MIRROR_AT) = above;
        piece->moved[level][at] = tell(0x87b250, field<void *>(self, 0x3d0), &part, above);
    }
    // the animation of a part, by the number of its level's (none for a shade): when there is none, the level gets one of its own
    template <class F> bool animated(uint32_t level, int32_t at, uint32_t animation, F own) const {
        struct Row { uint32_t unknown[2], first, rest; };
        uint32_t &moved = piece->moved[level][at];
        moved = is_shade ? ~0u : field<const Row *>(field<uint8_t *>(singleton<void *>(0xce7cc0), 8) + animation * 0x70, 0x60)[at].first;
        if (moved == ~0u && !piece->own_animation[level]) piece->own_animation[level] = own(singleton<void *>(0xcec500));
        return moved != ~0u;
    }
    void finish(uint32_t level, int32_t at, const Part &part, uint32_t way) const {
        if (part.blend == 2) {
            piece->flags |= Piece::SEE_THROUGH;
            drawn_late(piece->drawn[level][at]);
        } else piece->painted[level][at] = paint_of(piece->drawn[level][at], way);
    }

    void plain(uint32_t level, const PlainShape &shape, uint32_t depth) const {
        const int32_t count = shape.count;
        piece->drawn[level] = room_in(count, &piece->drawn_at[level]);
        piece->moved[level] = room_in(count, &piece->moved_at[level]);
        piece->painted[level] = room_in(count, &piece->painted_at[level]);
        piece->own_animation[level] = 0;
        for (int32_t i = 0; i < count; i++) {
            const Part &part = *shape.parts[i];
            if (const Special kind = special(part)) {
                piece->drawn[level][i] = special_drawn(part, kind, depth);
                piece->moved[level][i] = ~0u;
                if (kind == SCREEN) piece->painted[level][i] = paint_of(piece->drawn[level][i], MOVED);
                else finish(level, i, part, MOVED);
                continue;
            }
            const uint32_t its_turn = turn(part), picture = painted(part);
            if (is_mirror(part)) {
                mirror(level, i, part, its_turn, picture, depth);
                continue;
            }
            const bool moves = animated(level, i, field(piece, Piece::ANIMATIONS + level * 4), [&](void *all) { return tell(0xcec560, all, &shape, 0u, 0x10f2fa0u); });
            piece->drawn[level][i] = common_drawn(part, its_turn, picture, depth, is_lit());
            finish(level, i, part, !moves);
        }
    }

    void with_bones(uint32_t level, const BoneShape &shape, uint32_t depth) const {
        const int32_t moving = shape.moving, still = shape.still;
        piece->drawn[level] = room_in(moving + still, &piece->drawn_at[level]);
        piece->moved[level] = room_in(moving, &piece->moved_at[level]);
        piece->painted[level] = room_in(moving + still, &piece->painted_at[level]);
        piece->own_animation[level] = 0;
        const uint32_t animation = tell(0x40c3a0, at<void *>(0x10ffa14), field(piece, Piece::ANIMATIONS + level * 4));
        int32_t to = 0;
        for (; to < moving; to++) {
            const Part &part = *shape.moving_parts[to];
            if (const Special kind = special(part)) {
                piece->drawn[level][to] = special_drawn(part, kind, depth);
                piece->painted[level][to] = paint_of(piece->drawn[level][to], MOVED);
                piece->moved[level][to] = ~0u;
                continue;
            }
            const uint32_t its_turn = turn(part), picture = painted(part);
            const bool moves = animated(level, to, animation, [&](void *all) { return tell(0xcec090, all, shape.moving_parts, shape.moving, 0u, 0x10f2fa0u); });
            piece->drawn[level][to] = common_drawn(part, its_turn, picture, depth, is_lit());
            finish(level, to, part, !moves);
        }
        for (int32_t i = 0; i < still; i++, to++) {
            const Part &part = *shape.still_parts[i];
            if (const Special kind = special(part)) {
                const int32_t place = kind == SCREEN ? i : to;   // (the game's: a video on a part that does not move takes a moving one's place)
                piece->drawn[level][place] = special_drawn(part, kind, depth);
                piece->painted[level][place] = paint_of(piece->drawn[level][place], STILL_MOVED);
                continue;
            }
            const uint32_t its_turn = turn(part), picture = painted(part);
            piece->drawn[level][to] = common_drawn(part, its_turn, picture, depth, false);
            finish(level, to, part, STILL);
        }
    }

    void billboard(const Level &level) const {
        const Skin *const skin = level.skin;
        if (!skin) {   // (the game goes on without one all the same, and stops there)
            char told[0x400];
            print(told, "Missing billboard texture for '%s'", level.name);
            const Text title(wide_text("Broken Billboard")), message(wide_text(told));
            of(0x468450, &message.block, &title.block);
        }
        const uint32_t picture = painted(skin, level.picture);
        const uint32_t made = tell(0x856300, scene, usual, where(), picture);
        field(piece, Piece::BILLBOARD) = made;
        of(0x853ab0, (void *)(uintptr_t)made);
        const float half = kept((Exact)level.width * 0.5f);
        float *const corners = &field<float>(piece, Piece::BILLBOARD + 4);
        corners[0] = -half, corners[1] = 0, corners[2] = half, corners[3] = level.height;
        const uint32_t box[] = {level.box[0], level.box[2], level.box[1], level.box[3]};
        tell(0xbe7450, &field(piece, Piece::BILLBOARD_BOX), box);
    }
};

// 0x89d190
void __thiscall scenery_ready(uint8_t *self, Piece *piece, uint32_t number, const Shape *shape, uint32_t kind, const uint32_t *place, const Tint *tint, uint32_t shine, uint32_t paint, uint32_t paint_more, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                              uint32_t e, uint32_t mirror_at, uint32_t screen, uint32_t f, uint8_t is_lit, uint8_t is_shade) {
    g_repeats_zd++;
    const auto set = [piece](uint32_t at, uint32_t value) { field(piece, at) = value; };
    piece->flags = (is_lit ? Piece::LIT : 0) | (is_shade ? Piece::IS_SHADE : 0);
    piece->number = number, piece->shape = shape;
    field<Tint>(piece, 0x10) = *tint;
    set(0x1c, shine), set(0x20, paint), set(0x24, paint_more), set(0x28, kind);
    for (uint32_t i = 0; i < 16; i++) set(0x30 + i * 4, place[i]);
    set(0x70, b), set(0x74, c), set(0x78, d), set(0x7c, e);
    set(Piece::MIRROR_AT, mirror_at), set(0x138, screen), set(0x13c, f), set(0x118, a);
    piece->colour = 0xffffff;
    set(Piece::BILLBOARD, 0), set(0x120, 0), set(0x124, 0x3f800000), set(0x128, 0);
    tell(0x88dea0, self, piece);

    const SceneryMade made{self, piece, *tint, shine, paint, paint_more, is_shade != 0, kind != 0x13};
    for (int32_t i = 0; i < shape->count; i++) {
        const Level &level = *shape->levels[i];
        const uint32_t depth = shape->count - i - 1;
        if (level.kind == Level::PLAIN) made.plain(i, *level.plain, depth);
        else if (level.kind == Level::BONES) made.with_bones(i, *level.bones, depth);
        else if (level.kind == Level::BILLBOARD) made.billboard(level);
    }
    const bool is_listed = piece->object[5] >> 2 & 1;
    set(0x140, is_listed ? tell(0x813e00, singleton(0x436030), piece->object) : ~0u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x525a50[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x57, 0x8b, 0xf1, 0xeb, 0x06, 0x8d, 0x9b, 0x00, 0x00};
REWRITE("RepeatsZD::CarHeard", 0x525a50, first_0x525a50, (&car_heard), &g_repeats_zd);
static const uint8_t first_0x56dc80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xad, 0xf8, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZD::TrainMadeUp", 0x56dc80, first_0x56dc80, (&train_made_up), &g_repeats_zd);
static const uint8_t first_0x89d190[] = {0x6a, 0xff, 0x68, 0x9d, 0x50, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZD::SceneryReady", 0x89d190, first_0x89d190, (&scenery_ready), &g_repeats_zd);
