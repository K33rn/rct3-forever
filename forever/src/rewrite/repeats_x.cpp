// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a buggy made ready to drive,
// and a guest in a pool, on their way and in all that they do there.
#include "exact_math.h"
#include "game_text.h"
#include "in_place_call.h"
#include "park_sounds.h"
#include "pool_places.h"
#include "repeats.h"
#include <stddef.h>

namespace {

volatile long g_repeats_x;

Exact angle_of(Exact y, Exact x) {
    Exact its;
    __asm__("fpatan" : "=t"(its) : "0"(x), "u"(y) : "st(1)");
    return its;
}

// ---- a buggy made ready to drive ---------------------------------------------------------------------------------------------------
// It is a hull and four wheels, each a soft body of its own in the game's world of them, held together by springs: every wheel's axle
// to the hull and to the wheels beside it. What is seen of it are five shapes from its own file, and it is heard three ways.
struct Place { float across[4], up[4], along[4], at[4]; };
struct SoftBody {
    struct Point;
    uint8_t unknown[0xc];
    Point **points;
    int32_t points_many;
    uint8_t unknown_too[8];
    SoftBody *part_of;
    uint8_t unknown_next[8];
    float weight;
    uint8_t unknown_last[0x18];
    uint32_t flags;

    enum Shape : uint32_t { A_BOX = 1, A_WHEEL = 3 };
    static SoftBody *made(const Place &place, Shape shape, const float *size, float weight) {
        void *const room = memory(0xb0);
        SoftBody *const body = room ? tell<SoftBody *>(0xa77740, room, &place, (uint32_t)shape, size, 0.001f) : nullptr;
        tell(0xa6c960, body, 0.999f);
        tell(0xa6c9a0, body, 0.95f);
        tell(0xa6c9e0, body, 2.0f);
        body->flags |= 0x100;
        body->flags |= 0x200;
        body->weight = weight;
        return body;
    }
    void joins_the_world() { tell(0xa7a000, this, 0u); }
};
struct Stream {   // of what is in the game's files; it knows its own address
    uint32_t room[14];   // (opening a file fills all of it; one handed on is a word less)
    Stream() {}
    Stream(const Stream &) = delete;
    ~Stream() { of(0xbd99e0, room); }
};
struct SharedStream : Stream {
    SharedStream() { tell(0xbd9ba0, room, 0x13d0e0cu); }
};
struct FileStream : Stream {   // a file's, opened as another was (whose copy is made where it is given)
    FileStream(const Text &path, void *as) {
        call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)room, (uint32_t)(uintptr_t)&path.block, 0x34, [](uint8_t *area, void *other) { tell(0xbd9c10, area, other); }, as);
    }
};
struct InputFile {
    uint32_t room[14];
    void reads(uint32_t which, const Stream &from) { tell(0xbd9d20, tell<void *>(0xbdbe60, room, which), from.room); }
};
struct Spring { uint32_t unknown[2], length; };
struct Shape;   // what is seen of a part
struct ShapeModel {
    struct Mesh { uint32_t unknown[2]; const float *box; };
    uint8_t unknown[0x18];
    Mesh **meshes;
};
struct InBuggyFile {   // one of the shapes in the buggy's file
    uint32_t unknown[2];
    ShapeModel *model;
    uint32_t unknown_too[4];
    InBuggyFile(const Text &name, const InputFile &file) {
        const Bytes its(name.block);
        tell(0xa65670, this, &its.block, &file, 1u);
    }
    InBuggyFile(const InBuggyFile &) = delete;
    ~InBuggyFile() { of(0xbd1880, this); }
};
struct Buggy {
    enum : uint32_t { KIND = 0x13429d0, THE_ONE = 0x13429b4 };
    const void *kind_of;
    uint32_t link[3], part[9], other_kind_of, listener[4], pushed_by;
    SoftBody *hull, *wheels[4];
    uint32_t unknown;
    Spring **springs;
    int32_t springs_many, measured;
    uint32_t length_at_rest, unknown_too;
    float unknown_size;
    uint32_t steering[4], unknown_next;
    InputFile file;
    uint32_t unknown_file[2];
    float middle[3], unknown_middle;
    Shape *hull_shape, *wheel_shapes[4];
    int32_t rider;
    Sound *idle, *revving, *gears;
    uint32_t unknown_sound;
    float loudness;

    static void kinds_known(uint8_t *maker) {
        const bool own = !maker;
        if (own) maker = at<uint8_t *>(KIND);
        if (!maker[4]) {
            const auto known = [maker](uint32_t kind, uint32_t where) {
                uint32_t its[5];
                tell(0xbecc10, maker, tell(0xbeca40, its, kind, where));
                of(0xbec5e0, its);
            };
            known(0x13429bc, 0);
            known(0x12f4640, offsetof(Buggy, part));
            known(0x12f007c, offsetof(Buggy, other_kind_of));
        }
        if (own) at<uint8_t *>(KIND)[4] = 1;
    }
    static Shape *shape_of(ShapeModel *model) {
        void *const room = memory(0x190);
        return room ? tell<Shape *>(0x86d3a0, room, model, 0x17u, 0u, 0u, 1u, 0u, 0u) : nullptr;
    }
    static void shape_put(Shape *shape) {
        const Place nowhere = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
        tell(0x869400, shape, &nowhere);
        tell(0x868000, shape, 0.1f);
    }
    void file_opened(const Text &folder) {
        singleton<>(0xbdadc0);
        {
            const Bytes path(folder.block);
            file.reads(0, FileStream(path, file.room));
        }
        file.reads(1, SharedStream());
        singleton<>(0xbd9fa0);
    }
    void wheel_place(const char *bone, float *to) const {   // where the hull's model has it
        const Text name(wide_text(bone));
        void *const bones = (uint8_t *)hull_shape + 8;
        Place its;
        const uint32_t which = ask<uint32_t>(bones, 0, &name.block);
        const Place &found = *ask<const Place *>(bones, 8, &its, which);
        for (int i = 0; i < 3; i++) to[i] = found.at[i];
    }
    void bodies_made(const Place &place, const float *hull_size, const float *hull_middle, const float *wheel_size) {
        Place its = place;
        for (int i = 0; i < 3; i++) its.at[i] = kept((Exact)place.at[i] + hull_middle[i]);
        hull = SoftBody::made(its, SoftBody::A_BOX, hull_size, 0.1f);
        hull->joins_the_world();
        float places[4][3];
        wheel_place("wheelfl", places[0]);
        wheel_place("wheelfr", places[1]);
        wheel_place("wheelbl", places[3]);
        wheel_place("wheelbr", places[2]);
        for (int i = 0; i < 4; i++) {   // (a wheel's own way up is across the buggy)
            Place turned = place;
            for (int k = 0; k < 3; k++) turned.across[k] = place.up[k], turned.up[k] = -place.across[k], turned.at[k] = kept((Exact)place.at[k] + places[i][k]);
            wheels[i] = SoftBody::made(turned, SoftBody::A_WHEEL, wheel_size, 1);
            wheels[i]->part_of = hull;
        }
    }
    void springs_made(void *world) {
        enum : int32_t { MANY = 30 };
        const int32_t axle = wheels[0]->points_many - 2;   // (a wheel's last two points are its axle's ends)
        springs = ((Spring **(__cdecl *)(uint32_t))0xbcdfd0)(MANY * 4);
        springs_many = MANY;
        int32_t made = 0;
        const auto between = [&](SoftBody *a, int32_t point_a, SoftBody *b, int32_t point_b) {
            void *const room = memory(0x20);
            springs[made] = room ? tell<Spring *>(0xa6b310, room, a->points[point_a], b->points[point_b], 1.0f, 0u, 0xcu) : nullptr;
            made++;
        };
        const auto both_ends = [&](int wheel, int32_t corner) { between(wheels[wheel], axle, hull, corner), between(wheels[wheel], axle + 1, hull, corner); };
        static const uint8_t CORNERS[4][3] = {{4, 6, 0}, {5, 7, 1}, {1, 3, 5}, {0, 2, 4}};   // (of the hull, those nearest a wheel first)
        for (int i = 0; i < 4; i++) both_ends(i, CORNERS[i][0]), both_ends(i, CORNERS[i][1]);
        between(wheels[0], axle + 1, wheels[1], axle);
        between(wheels[3], axle + 1, wheels[2], axle);
        for (int i = 0; i < 4; i++) both_ends(i ^ i >> 1, CORNERS[i ^ i >> 1][2]);   // (0, 1, 3, 2: round the buggy)
        measured = made;   // (one from a front wheel to the back one on its side)
        for (int end = 0; end < 2; end++) between(wheels[0], axle + end, wheels[3], axle + end);
        for (int end = 0; end < 2; end++) between(wheels[1], axle + end, wheels[2], axle + end);
        length_at_rest = springs[measured]->length;
        for (int32_t i = 0; i < springs_many; i++) tell(0xa6bd00, world, springs[i]);
    }
    static Sound *heard(uint32_t what, const float *place, const char *name) {
        Sound *const sound = sound_made(0x64, 0x47d160, at(what), (void *)place);
        sound_named(sound, name);
        sound_goes_on(sound);
        heard_from(sound, 10, 200);
        sound->loudness = 0;
        field<float>(sound->settings, 0x58) = loudness_of(sound->kind, 0);
        return sound;
    }
};
static_assert(offsetof(Buggy, hull) == 0x4c && offsetof(Buggy, file) == 0x90 && offsetof(Buggy, middle) == 0xd0 && offsetof(Buggy, loudness) == 0x108);
static_assert(offsetof(SoftBody, part_of) == 0x1c && offsetof(SoftBody, weight) == 0x28 && offsetof(SoftBody, flags) == 0x44);

Buggy *__fastcall buggy_made(Buggy *self, void *, uint8_t *maker, const Place *place) {
    g_repeats_x++;
    const auto is_a = [](void *part, uint32_t kind) { *(uint32_t *)part = kind; };
    is_a(self, 0xf2694c);
    tell(0xcd2b30, self->link, at(0x10ec9e4));
    const uint32_t nobody[2] = {};
    tell(0x48c9c0, self->part, self, nobody);
    of(0x4749d0, &self->other_kind_of);
    of(0x441030, self->listener);
    is_a(self, 0xf8f934), is_a(self->link, 0xf8f92c), is_a(self->part, 0xf8f920), is_a(&self->other_kind_of, 0xf8f904), is_a(self->listener, 0xf8f900), is_a(&self->pushed_by, 0xf8f8fc);
    self->unknown = 0, self->springs = nullptr, self->springs_many = 0;
    for (uint32_t &its : self->steering) its = 0;
    of(0xbdbd90, &self->file);
    self->rider = -1;
    self->unknown_sound = 0;
    self->loudness = 1;
    Buggy::kinds_known(maker);

    const Text folder(wide_text("ACAM\\Buggy")), hull_name(wide_text("BuggyHull")), wheel_name(wide_text("BuggyWHeel"));
    self->unknown_size = 0.3f;
    self->file_opened(folder);
    const InBuggyFile hull(hull_name, self->file);
    self->hull_shape = Buggy::shape_of(hull.model);
    Buggy::shape_put(self->hull_shape);
    const InBuggyFile wheel(wheel_name, self->file);
    for (Shape *&shape : self->wheel_shapes) shape = Buggy::shape_of(wheel.model), Buggy::shape_put(shape);

    // the bodies are as big as the shapes (the hull's a little less)
    const float *box = (*hull.model->meshes)->box;
    const Exact middle_x = (Exact)kept((Exact)box[3] + box[0]) * 0.5f, middle_y = ((Exact)box[4] + box[1]) * 0.5f;
    const float middle[3] = {kept(middle_x), kept(middle_y), kept((Exact)kept((Exact)box[5] + box[2]) * 0.5f)};
    const float hull_size[3] = {kept((Exact)kept(box[3] - middle_x) * 0.75f), kept((Exact)kept(box[4] - middle_y) * 0.75f), kept(((Exact)box[5] - middle[2]) * 0.75f)};
    for (int i = 0; i < 3; i++) self->middle[i] = -middle[i];
    box = (*wheel.model->meshes)->box;
    const float across = kept(((Exact)box[4] - box[1]) * 0.5f), wheel_size[3] = {across, kept(((Exact)box[3] - box[0]) * 0.5f), across};

    void *const world = singleton<void *>(0x477b20);
    self->bodies_made(*place, hull_size, middle, wheel_size);
    self->springs_made(world);
    for (SoftBody *body : self->wheels) body->joins_the_world();
    tell(0xa6bde0, world, &self->pushed_by);

    const float where[3] = {place->at[0], place->at[1], place->at[2]};
    self->idle = Buggy::heard(0x1300130, where, "BuggyIdle");
    self->revving = Buggy::heard(0x12fd458, where, "BuggyRev");
    self->gears = Buggy::heard(0x12f9228, where, "BuggyGear");
    at<Buggy *>(Buggy::THE_ONE) = self;
    return self;
}

// ---- a guest on their way through a pool -------------------------------------------------------------------------------------------
// Their way is a list of places, one step after another: over the ground beside the water, into it, through it, and out again (up a
// ladder, or over the edge where there is one near), or up and down the steps of a slide. How a step is done is decided when it is begun.
struct Point { float x, y, z; };
struct Swimmer {
    enum Does : int32_t { NOTHING, WALKS, SWIMS, GOES_TO_EDGE, GETS_IN, GOES_TO_GET_OUT, GETS_OUT, GOES_UP, GOES_DOWN, GOES_TO_LADDER, GOES_DOWN_LADDER };
    enum Goes : uint32_t { ON, LOST, THERE };
    // animations, those of the other set (some guests have it) further on
    enum Moves : uint32_t { WALKING = 0, NO_OTHER = 0xa6, SWIM_ENDS = 0x117, SWIM_STARTS = 0x118, SWIMMING = 0x119, SWIM_TO_FLOAT = 0x11a, DIVING = 0x11d, OUT_OVER_EDGE = 0x122, UP_LADDER = 0x125, DIVING_OTHER = 0x141, OUT_OTHER = 0x142, SWIMMING_OUT_OTHER = 0x143 };
    enum : uint32_t { ROWS = 0x50, PLACE = 0x80, MOVE = 0xb8, MOVE_TIME = 0xbc, IS_DETAILED = 0xc7, HEADING = 0x110, MOVE_SPEED = 0x114, SPEED = 0x118, SIZE = 0x120, OF_SIZE = 0x121, WAY = 0x208, IN_WATER = 0x224, RIPPLES = 0x22c };
    struct Step {   // a place on the way
        uint32_t room[9];
        uint8_t *section() { return of<uint8_t *>(0xac5fa0, this); }
        bool is_water() { return of<uint8_t>(0xac5f40, this) != 0; }
        bool has_ladder() { return tell(0xac64e0, this, 2u) != 0; }
        bool leads_up_to(Step *other) { return tell<uint8_t>(0xac54e0, this, other) != 0; }
        const Point &middle(Point *to) { return *tell<const Point *>(0xac6250, this, to); }
        const Point &ladder(Point *to) { return *tell<const Point *>(0xac62c0, this, to); }
        const Point &under_water(Point *to) { return *tell<const Point *>(0xac6320, this, to); }
        const Point &section_middle(Point *to) { return *tell<const Point *>(0xaae430, section(), to); }
    };
    struct Way {
        uint8_t unknown[0x40];
        Step *steps;
        int32_t many;
        uint32_t unknown_too;
        int32_t at, next;
        Does doing;
        void went() { at = next, doing = NOTHING; }
    };
    static_assert(offsetof(Way, doing) == 0x54);
    uint8_t *self;
    float time;
    uint8_t *water;   // (what is seen on it)
    Step *was = nullptr, *to = nullptr;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    Way *way() const { return (Way *)kept_part<0x13ce41c>(self + WAY + 4); }
    bool is_other() const { return ask<uint8_t>(self, 0x144) != 0; }
    void moves(uint32_t how, uint32_t other_further, uint32_t if_not_detailed = NO_OTHER) const { its(MOVE) = !its<uint8_t>(IS_DETAILED) ? if_not_detailed : is_other() ? how + other_further : how; }
    void walks() const { moves(WALKING, 0x140, WALKING); }
    void swims() const { moves(SWIMMING, 0x26); }
    void moves_anew(uint32_t how) const { its(MOVE) = how, its<float>(MOVE_TIME) = 0; }
    static float lasts(uint32_t move) { return at<const float[1]>(0xfc35d8)[move]; }
    bool move_is_over() const { return its<float>(MOVE_TIME) > lasts(its(MOVE)); }
    Exact far_as() const { return (Exact)time * its<float>(SPEED); }   // (in this time)
    bool walks_on(const Point &towards, const Point &faces) const { return tell<uint8_t>(0x7c2f40, self, &towards, &faces, kept(far_as())) != 0; }
    static Point between(const Point &a, const Point &b) { return {kept((Exact)a.x - b.x), kept((Exact)a.y - b.y), kept((Exact)a.z - b.z)}; }
    const Point &how_far(uint32_t which, Point *to) const {   // a move takes somebody of their size
        return *((const Point *(__fastcall *)(Point *, uint32_t, uint32_t, uint32_t))0xa87e00)(to, which, its<uint8_t>(SIZE), its<uint8_t>(OF_SIZE));
    }
    template <int ORDER> Exact turned(const Point &by, uint32_t axis) const { return summed<ORDER>((Exact)by.x * its<float>(ROWS + axis), (Exact)by.y * its<float>(ROWS + 0x10 + axis), (Exact)by.z * its<float>(ROWS + 0x20 + axis)); }
    template <int X, int YZ> Point moved_by(const Point &by) const {
        return {kept(turned<X>(by, 0) + its<float>(PLACE)), kept(turned<YZ>(by, 4) + its<float>(PLACE + 4)), kept(turned<YZ>(by, 8) + its<float>(PLACE + 8))};
    }

    struct Carried { Exact x, y, z; };   // how far a move takes somebody who faces some way
    Carried carried_along(const Point &along, uint32_t which) const;

    bool decided();
    void starts();
    bool swims_past(Step *step, const Point &from) const;
    Goes walks_there();
    Goes gets_in();
    Goes goes_to_get_out();
    Goes gets_out();
    Goes goes_along_steps(bool up);
    Goes goes_to_ladder();
    Goes goes();
};

bool Swimmer::decided() {   // the step they are on: not when the way cannot be followed any more
    if (way()->at < 0) way()->at = 0, way()->doing = NOTHING;
    if (way()->next <= way()->at) {
        way()->next = way()->at + 1;
        if (way()->next < way()->many && !of<uint8_t>(0xac6b10, way())) return false;
    }
    return true;
}
bool Swimmer::swims_past(Step *step, const Point &from) const {   // is nothing between here and there?
    float reach = 0;
    uint32_t nothing[2] = {}, looked_for[2] = {0xd, 0};
    Point room;
    const Point towards = between(step->under_water(&room), from);
    if (!tell(0x48c300, singleton<void *>(0x44cc40), &from, &towards, &reach, looked_for, nothing)) return true;
    const Point &there = step->under_water(&room);
    return root(squared<21>((Exact)there.x - from.x, (Exact)there.y - from.y, (Exact)there.z - from.z)) < reach;
}
void Swimmer::starts() {
    const auto after = [this]() -> Step * {   // the step after the next one, when that is water too
        if (way()->next + 1 >= way()->many) return nullptr;
        Step *const step = way()->steps + (way()->next + 1);
        return step->section() && step->is_water() ? step : nullptr;
    };
    const bool in_water = its<uint8_t>(IN_WATER) != 0;
    if (!in_water && to->is_water()) {
        if (was->has_ladder() && !is_other()) {
            way()->doing = GOES_TO_LADDER;
            return;
        }
        if (its<uint8_t>(SIZE) || (!its<uint8_t>(OF_SIZE) && is_other()))   // (they jump further)
            if (Step *const step = after()) to = step, way()->next++;
        way()->doing = GOES_TO_EDGE;
    } else if (in_water && !to->is_water()) way()->doing = GOES_TO_GET_OUT;
    else if (was->leads_up_to(to)) way()->doing = GOES_UP;
    else if (to->leads_up_to(was)) way()->doing = GOES_DOWN;
    else if (in_water) {   // straight to the furthest place there is nothing before
        Point from;
        was->under_water(&from);
        for (int i = 0; i < 5; i++) {
            Step *const step = after();
            if (!step || !swims_past(step, from)) break;
            to = step;
            way()->next++;
        }
        way()->doing = SWIMS;
    } else way()->doing = WALKS;
}
Swimmer::Goes Swimmer::walks_there() {
    if (!its<uint8_t>(IN_WATER)) walks();
    else if (its(MOVE) == SWIMMING) moves_anew(SWIM_TO_FLOAT);
    else if (its(MOVE) != SWIM_TO_FLOAT) moves(SWIM_ENDS, 0x2c);
    else if (move_is_over()) moves_anew(SWIM_ENDS);
    Point there, room;
    to->middle(&there);
    const Point &from = was->middle(&room);
    const Exact x = (Exact)there.x - from.x, y = (Exact)there.y - from.y;
    const Point ahead = {kept(x * 0.1f), kept(y * 0.1f), kept((Exact)kept((Exact)there.z - from.z) * 0.1f)};
    if (!walks_on(between(there, ahead), ahead)) way()->went();
    of(0x7c3ec0, self);
    return ON;
}
Swimmer::Goes Swimmer::gets_in() {
    Point there;
    to->middle(&there);
    there.y = kept(tell<Exact>(0xaae330, to->section(), &there));
    const auto is_diving = [this] { return its(MOVE) == DIVING || its(MOVE) == DIVING_OTHER; };
    if (!is_diving()) swims();
    else {
        Point by;
        how_far(is_other() ? 9 : 3, &by);
        const bool is_low = !(is_other() && its<float>(MOVE_TIME) < 1.5f);
        const bool is_in = !(((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0xa88180)(0, its<uint8_t>(SIZE), its<uint8_t>(OF_SIZE)) > its<float>(MOVE_TIME));
        if (its<float>(MOVE_TIME) > 1.0f && its<float>(MOVE_TIME) - (Exact)time * its<float>(MOVE_SPEED) < 1.0f) {   // the water is reached
            const Point splash = moved_by<210, 21>(by);
            tell(0x9024b0, water, field(to->section(), 0x134), splash.x, splash.z, 0.6f, 1.0f, 0u);
            tell(0x9d6110, at<void *>(0x13417d0), &splash, 1.0f);
            tell(0x7cbfd0, self, 0.5f);
        }
        if (move_is_over()) {
            swims();
            its<float>(MOVE_TIME) = 0;
            its<Point>(PLACE) = moved_by<210, 210>(by);
        } else {   // (the move itself takes them that far)
            const auto part = [&](int axis, int k) { return (Exact)(&by.x)[axis] * its<float>(ROWS + axis * 0x10 + k * 4); };
            const float x = kept((Exact)kept(part(0, 0)) + kept(part(1, 0))), y = kept(part(0, 1) + kept(part(1, 1)));
            const Exact z = part(0, 2) + kept(part(1, 2));
            there.x = kept(there.x - ((Exact)x + kept(part(2, 0))));
            there.y = kept((Exact)there.y - kept((Exact)y + kept(part(2, 1))));
            there.z = kept((Exact)there.z - kept(z + kept(part(2, 2))));
        }
        if (!is_in) return ON;
        if (!is_low) there.y = its<float>(PLACE + 4);
    }
    if (tell<uint8_t>(0x7c2970, self, &there, kept(far_as()), 0u) || is_diving()) return ON;
    way()->went();
    its<uint8_t>(IN_WATER) = 1;
    tell(0x7c3ff0, self, 0x13d29c0u, field(to->section(), 0x134));
    return ON;
}
Swimmer::Carried Swimmer::carried_along(const Point &along, uint32_t which) const {
    float rows[3][4];
    const Point up = {0, 1, 0};
    tell(0xbed6e0, rows, &up, &along);
    Point room;
    const Point &by = how_far(which, &room);
    const auto part = [&](int axis, int k) { return (Exact)(&by.x)[axis] * rows[axis][k]; };
    const auto whole_part = [&](int k) { return (Exact)kept((Exact)kept(part(0, k)) + kept(part(1, k))) + kept(part(2, k)); };
    return {(kept(part(0, 0)) + part(1, 0)) + part(2, 0), whole_part(1), whole_part(2)};
}
Swimmer::Goes Swimmer::goes_to_get_out() {
    bool is_ladder = false;
    const bool by_other = is_other();
    if (by_other) its(MOVE) = SWIMMING_OUT_OTHER;
    else {
        if (its(MOVE) == SWIM_ENDS) moves_anew(SWIM_STARTS);
        else if (its(MOVE) != SWIM_STARTS) swims();
        else if (move_is_over()) moves_anew(SWIMMING);
        is_ladder = to->has_ladder();
    }
    Point there, room;
    to->middle(&there);
    if (uint8_t *const pools = of<uint8_t *>(0xaae2b0, to->section())) {
        Point edge;
        if (is_ladder) edge = to->ladder(&room);
        else {   // the nearest place on the pool's edge, and as far before it as they need
            const Point inside = between(there, to->section_middle(&room));
            Point other_room;
            const Point &middle = to->section_middle(&room);
            const Point from = between(was->middle(&other_room), middle);
            tell(0xa914b0, pools, &from, &inside, &edge);
            const Point &again = to->section_middle(&room);
            edge = {kept((Exact)edge.x + again.x), kept((Exact)edge.y + again.y), kept((Exact)edge.z + again.z)};
            const int32_t level = field<int32_t>(to->section(), 0x134);
            uint8_t *const kind = of<uint8_t *>(0xaaf3c0, to->section());
            edge.y = kept((Exact)level + field<float>(field<void *>(kind, 0xc0), 0x1bc));
            const Carried by = carried_along(between(there, edge), by_other ? 8 : 4);
            edge = {kept(edge.x - by.x), kept(edge.y - by.y), kept((Exact)edge.z - kept(by.z))};
        }
        if (walks_on(edge, between(there, edge))) return ON;
    }
    way()->doing = GETS_OUT;
    const uint32_t ripples = its(RIPPLES);
    its<uint8_t>(IN_WATER) = 0;
    tell(0x8fffe0, water, ripples);
    its(RIPPLES) = ~0u;
    moves_anew(!its<uint8_t>(IS_DETAILED) ? NO_OTHER : by_other ? OUT_OTHER : is_ladder ? UP_LADDER : OUT_OVER_EDGE);
    return ON;
}
Swimmer::Goes Swimmer::gets_out() {
    if (!move_is_over()) return ON;
    Point room;
    switch (its(MOVE)) {
    case OUT_OVER_EDGE: its<Point>(PLACE) = moved_by<120, 102>(how_far(4, &room)); break;
    case UP_LADDER: its<Point>(PLACE) = moved_by<210, 201>(how_far(5, &room)); break;
    case OUT_OTHER: its<Point>(PLACE) = moved_by<120, 102>(how_far(7, &room)); break;
    }
    walks();
    its<float>(MOVE_TIME) = 0;
    way()->went();
    return ON;
}
Swimmer::Goes Swimmer::goes_along_steps(bool up) {
    if (field(to->section(), 0x120) != 2) return LOST;
    walks();
    const Exact far_up = far_as() * 0.5f, height = its<float>(PLACE + 4);
    float now = kept(up ? far_up + height : height - far_up);
    Point there;
    to->middle(&there);
    if (up ? !(now < there.y) : now <= there.y) {
        now = there.y;
        way()->went();
        its<float>(HEADING) = kept(tell<Exact>(0xaae350, to->section(), (uint32_t)up));
    }
    tell(0xab2d00, to->section(), self + ROWS, now, (uint32_t)up);
    return ON;
}
Swimmer::Goes Swimmer::goes_to_ladder() {   // which they go down backwards
    its(MOVE) = WALKING;
    Point there, room;
    to->middle(&there);
    const Point along = between(was->middle(&room), there);
    const Carried by = carried_along(along, 5);
    const Point off = {kept(by.x), kept(by.y), kept(by.z)};
    const Point &top = was->ladder(&room);
    const Point at = {kept((Exact)off.x + top.x), kept((Exact)off.y + top.y), kept((Exact)off.z + top.z)};
    if (walks_on(at, between(at, there))) return ON;
    its<Point>(PLACE) = was->ladder(&room);
    way()->doing = GOES_DOWN_LADDER;
    its(MOVE) = UP_LADDER;
    its<float>(MOVE_TIME) = lasts(UP_LADDER);
    return ON;
}
Swimmer::Goes Swimmer::goes() {
    if (!way()) return LOST;
    if (!decided()) return LOST;
    if (way()->next >= way()->many) {
        of(0x7a9550, self + WAY);
        return THERE;
    }
    was = way()->steps + way()->at;
    to = way()->steps + way()->next;
    if (!to->section()) to = nullptr;
    if (!was->section()) was = nullptr;
    if (!to || !was) return LOST;
    if (way()->doing == NOTHING) starts();
    switch (way()->doing) {
    case WALKS:
    case SWIMS: return walks_there();
    case GOES_TO_EDGE: {
        walks();
        Point room;
        if (tell<uint8_t>(0x7c6280, self, &to->middle(&room), kept(far_as() * 2), 0u)) return ON;
        moves(DIVING, 0x24);
        its<float>(MOVE_TIME) = 0;
        way()->doing = GETS_IN;
        return ON;
    }
    case GETS_IN: return gets_in();
    case GOES_TO_GET_OUT: return goes_to_get_out();
    case GETS_OUT: return gets_out();
    case GOES_UP: return goes_along_steps(true);
    case GOES_DOWN: return goes_along_steps(false);
    case GOES_TO_LADDER: return goes_to_ladder();
    case GOES_DOWN_LADDER: {
        const Exact left = its<float>(MOVE_TIME) - (Exact)time * its<float>(MOVE_SPEED) * 2;
        its<float>(MOVE_TIME) = kept(left);
        if (!(left < 0)) return ON;
        moves_anew(SWIMMING);
        way()->went();
        its<uint8_t>(IN_WATER) = 1;
        return ON;
    }
    default: return ON;
    }
}
uint32_t __fastcall swimmer_goes(uint8_t *self, void *, float time) {
    g_repeats_x++;
    uint8_t *const all_water = singleton<uint8_t *>(0x436770);
    return Swimmer{self, time, field<uint8_t *>(all_water, 0x154)}.goes();
}

// ---- a guest in a pool ---------------------------------------------------------------------------------------------------------------
// Moved about by the water while they are in it, and doing one thing at a time: wandering about till they think of something, going there,
// waiting for a slide, having a shower or two other things there are for them, or splashing a friend.
struct InPool : Swimmer {
    enum : uint32_t { MODE = 0x190, STEP = 0x194, TIME_LEFT = 0x1a4, GOAL = 0x1bc, ENERGY = 0x228, AHEAD = 0x230, SUNK = 0x234, SPREAD = 0x238, IS_SPLASHED = 0x23c, RIDE_PLACE = 0x2b4, PLACE_AT = 0x2b8, HEADED_FOR = 0x2bc, IN_QUEUE = 0x30c, QUIET = 0x3e0 };
    enum : uint32_t { OF_POOLS = 0x103 };   // (the mode)
    enum Doing : int32_t { BEGINS, WANDERS, GOES_THERE, QUEUES, SHOWERS, SITS_DOWN, SLEEPS, SPLASHES, STEPS };
    enum : uint32_t {
        STANDING = 0x23, STANDING_OTHER = 0x144, SHOWERING = 0x24, LYING_DOWN = 0x10e, LYING = 0x10f, SITTING_UP = 0x110, SPLASHING = 0x11c, SPLASHED = 0x121, SINKING = 0x133, SINKS = 0x134
    };
    struct Fitting {   // a thing by the pools, for one or for some
        enum : uint32_t { TO_SIT_DOWN = 1, SHOWER = 3, TO_LIE_ON = 4 };
        uint8_t *it;
        InPool &by;
        uint32_t kind() const { return field(it, 0x8c); }
        bool takes_them() const { return tell<uint8_t>(0xa97860, it, by.its(PLACE_AT), by.self) != 0; }
        struct Spot { float across[4], up[4]; Point faces; float unknown; Point at; float unknown_too; };
        Spot spot() const {
            Spot to;
            tell(0xa973b0, it, by.its(PLACE_AT), &to);
            return to;
        }
    };
    struct Node { Node *next, *previous; uint8_t *who; };   // (of a queue: the first and the last are nobody)

    int32_t &step() const { return its<int32_t>(STEP); }
    bool is_there() const { return its(MODE) == OF_POOLS; }
    bool does(Doing what) const { return is_there() && step() == what; }
    Point place() const { return its<Point>(PLACE); }
    uint8_t *headed_for() const { return field<uint8_t *>(its<void *>(GOAL + 4), 0xc); }
    void wanders_for(float seconds) const { step() = WANDERS, its<float>(TIME_LEFT) = seconds; }
    void stands() const { moves(STANDING, STANDING_OTHER - STANDING, STANDING); }
    void floats_or_stands() const {
        if (its<uint8_t>(IN_WATER)) swims();
        else stands();
    }
    Goes goes_on() const { return tell<Goes>(0x7d0520, self, time); }
    bool time_is_up() const {   // (that less of it)
        const Exact left = (Exact)its<float>(TIME_LEFT) - time;
        its<float>(TIME_LEFT) = kept(left);
        return left < 0;
    }
    void on_a_way(void *way) const {
        uint32_t reference[7];
        tell(0x7a94f0, reference, way);
        tell(0x7a8670, self + WAY, reference);
        of(0x40f730, reference);
    }
    uint8_t *of_ride() const { return kept_part<0x12f4e84>(self + HEADED_FOR + 4); }
    void headed_for_part_of(void *ride) const {
        of(0x7622d0, self + HEADED_FOR);
        uint32_t reference[7];
        tell(0x762270, reference, ask(ride, 0x5c));
        tell(0x75cd70, self + HEADED_FOR, reference);
        of(0x40f730, reference);
    }
    void water_let_go() const {
        tell(0x8fffe0, water, its(RIPPLES));
        its(RIPPLES) = ~0u;
    }
    bool touches(uint32_t what) const { return tell<uint8_t>(0x8fe2a0, water, its(RIPPLES), what) != 0; }
    Point before_them() const {   // where they push the water, from them
        const float far_off = its<float>(AHEAD);
        return {kept((Exact)its<float>(ROWS + 0x20) * far_off), kept((Exact)its<float>(ROWS + 0x24) * far_off), kept((Exact)its<float>(ROWS + 0x28) * far_off)};
    }

    void begins();
    bool carried();
    void is_splashed();
    void looks_where_they_are(Where &here);
    void wanders(bool is_carried);
    void goes_there();
    void takes_ride(uint8_t *ride);
    bool takes_place(uint8_t *slide) const;
    uint8_t *one_before(uint8_t *slide) const;
    void follows(uint8_t *other, uint8_t *slide) const;
    void queues();
    void queues_at(uint8_t *slide);
    void showers();
    void sits_down();
    void sleeps();
    void splashes();
    void lives();
};

void InPool::begins() {
    tell(0x7d3fb0, self, 1u);
    wanders_for(-1);
    its<uint8_t>(IS_SPLASHED) = 0;
    const Where here(place());
    if (here.section()) its<uint8_t>(IN_WATER) = here.is_water();
    its<float>(HEADING) = kept(-angle_of(its<float>(ROWS + 0x20), its<float>(ROWS + 0x28)));
}
bool InPool::carried() {   // where the water has them now; is that against a wall?
    float &spread = its<float>(SPREAD), &ahead = its<float>(AHEAD), &sunk = its<float>(SUNK);
    Point now;
    tell(0x8fe240, water, &now, its(RIPPLES), spread);
    const Point before = before_them();
    now = {kept(now.x - (Exact)its<float>(ROWS + 0x20) * ahead), kept((Exact)now.y - before.y), kept((Exact)now.z - before.z)};
    const uint32_t move = its(MOVE);
    const Exact step = (Exact)time * 0.5f;
    if (move == SWIM_ENDS || move == SWIM_TO_FLOAT) {
        const Exact less = spread - step;
        spread = kept(less);
        if (less < 0.3f) {
            spread = kept(less + step);
            if (less + step > 0.3f) spread = 0.3f;
        }
        const Exact more = step + ahead;
        ahead = more > 0.9f ? 0.9f : kept(more);
    } else {
        const Exact more = step + spread, less = ahead - step;
        spread = more > 1.0f ? 1.0f : kept(more);
        ahead = less < 0 ? 0 : kept(less);
    }
    const Exact deeper = (Exact)time * 2;
    if (move == SINKING) sunk = deeper + sunk > 0.5f ? 0.5f : kept(deeper + sunk);
    else sunk = sunk - deeper < 0 ? 0 : kept(sunk - deeper);
    its<Point>(PLACE) = now;
    const bool is_carried = touches(2);
    if (is_carried) {
        of(0x7ce720, self);
        wanders_for(2);
        if (its<float>(QUIET) <= 0) {
            tell(0x7cc220, self, 1u, 0u);
            its<float>(QUIET) = 8;
        }
    }
    if (touches(8)) its<uint8_t>(IS_SPLASHED) = 1;
    return is_carried;
}
void InPool::is_splashed() {
    switch (its(MOVE)) {
    case SWIM_ENDS: moves_anew(SWIM_STARTS); break;
    case SWIM_STARTS:
        if (move_is_over()) moves_anew(SPLASHED);
        break;
    case SPLASHED:
        if (!move_is_over()) break;
        moves_anew(SWIMMING);
        its<uint8_t>(IS_SPLASHED) = 0;
        break;
    default: moves_anew(SPLASHED);
    }
}
void InPool::looks_where_they_are(Where &here) {   // (they may not be where they were)
    enum : uint32_t { FALLS_OUT = 2 };
    if (!here.section()) {
        tell(0x7cd220, self, (uint32_t)FALLS_OUT, 0u);
        its<uint8_t>(IN_WATER) = 0;
    }
    if (!does(WANDERS)) return;
    const auto pools = [&here] { return of<uint8_t *>(0xaae2b0, here.section()); };
    const auto from_middle = [&] {
        const Point at = place();
        Point room;
        return between(at, *tell<const Point *>(0xaae430, here.section(), &room));
    };
    if (its<uint8_t>(IN_WATER)) {
        if (pools()) {
            const Point off = from_middle();
            if (!tell<uint8_t>(0x7c2120, pools(), &off)) return;
        }
        its<uint8_t>(IN_WATER) = 0;
        of(0x7c3ec0, self);
        stands();
    } else if (pools()) {
        const Point off = from_middle();
        uint8_t *const those = pools();
        if (tell<uint8_t>(0xa906c0, those, those + 0x38, &off)) tell(0x7cd220, self, (uint32_t)FALLS_OUT, 0u);
    }
}
void InPool::wanders(bool is_carried) {
    if (way() && (of<uint8_t>(0xac5540, way()) || goes_on() != ON)) of(0x7a9550, self + WAY);
    if (way()) return;
    if (time_is_up()) {
        ask(self, 0xd4);
        return;
    }
    Where here(place());
    if (!is_carried) looks_where_they_are(here);
    if (!does(WANDERS)) return;
    if (!is_carried && !its<uint8_t>(IN_WATER)) {
        stands();
        return;
    }
    if (is_carried && (is_other() || !its<uint8_t>(IS_DETAILED))) {
        swims();
        return;
    }
    const auto then = [this](uint32_t next) { if (move_is_over()) moves_anew(next); };
    switch (its(MOVE)) {
    case SWIM_ENDS: moves_anew(SWIM_STARTS); return;
    case SWIM_STARTS: then(SWIMMING); return;
    case SINKING:
        if (!is_carried) moves_anew(SINKS);
        return;
    case SINKS: {
        if (!is_carried) {
            then(SWIMMING);
            return;
        }
        const Exact left = its<float>(MOVE_TIME) - (Exact)time * its<float>(MOVE_SPEED) * 2;   // (that one backwards)
        its<float>(MOVE_TIME) = kept(left);
        if (left < 0) moves_anew(SINKING);
        return;
    }
    case SWIMMING:
        if (is_carried) {
            its(MOVE) = SINKS;
            its<float>(MOVE_TIME) = lasts(SINKS);
            return;
        }
    }
    if (is_carried) its(MOVE) = SINKING;
    else swims();
}
void InPool::takes_ride(uint8_t *ride) {   // the way out of the pools
    tell(0x7cd220, self, 0xau, 6u);
    headed_for_part_of(ride);
    tell(0x4d2540, of_ride(), self, ride, 1u, 0u);
    ask(of_ride(), 0x44);
    its<uint8_t>(IN_WATER) = 0;
    tell(0x4bf110, ride, whole(ask<Exact>(self, 0x34) * 100.0f));
}
void InPool::goes_there() {
    enum : uint32_t { KIND = 0x120, SEAT = 3, LOUNGER = 4 };
    const auto section = [this] { return of<uint8_t *>(0x7c1e00, headed_for()); };
    if (headed_for()) {
        if (uint8_t *const it = of<uint8_t *>(0x7c2190, headed_for())) Fitting{it, *this}.takes_them();
        uint8_t *const its_section = section();
        if (its_section && (field(its_section, KIND) == LOUNGER || field(its_section, KIND) == SEAT)) tell(0xab3a80, its_section, its(PLACE_AT), self);
    }
    const Goes now = goes_on();
    if (now == LOST) wanders_for(5);
    if (now != THERE) return;
    wanders_for(3);
    if (!headed_for()) return;
    if (uint8_t *const ride = of<uint8_t *>(0x49ac80, headed_for())) takes_ride(ride);
    if (uint8_t *const it = of<uint8_t *>(0x7c2190, headed_for())) {
        const auto then = [this](Doing what) { step() = what, its<float>(TIME_LEFT) = -1; };
        switch (Fitting{it, *this}.kind()) {
        case Fitting::SHOWER: then(SHOWERS); break;
        case Fitting::TO_LIE_ON: then(SLEEPS); break;
        case Fitting::TO_SIT_DOWN:
            on_a_way(of<void *>(0xa98c60, it));
            if (way()) then(SITS_DOWN);
        }
    }
    uint8_t *const its_section = section();
    if (!its_section) return;
    if (field(its_section, KIND) == SEAT) tell(0x7cd220, self, 0x104u, 0u);
    if (field(its_section, KIND) == LOUNGER) tell(0x7cd220, self, 0x105u, 0u);
}

// ---- in the queue of a slide
bool InPool::takes_place(uint8_t *slide) const {
    uint8_t is_first;
    if (!tell<uint8_t>(0x535cc0, slide, self, its(PLACE_AT), &is_first)) return false;
    its(RIDE_PLACE) = ~0u;
    return true;
}
uint8_t *InPool::one_before(uint8_t *slide) const {
    const auto of_node = [](Node *node) { return kept_part<0x1309020>(node->who + 4); };
    const Node *const own = its<Node *>(IN_QUEUE);
    Node *before;
    if (own) before = own->previous;
    else {
        void *const queue = tell<void *>(0x532e30, slide, its(PLACE_AT));
        const auto last = [queue] { return field<Node *>(of<void *>(0x557bb0, queue), 0x10); };
        before = last();
        if (before->previous) before = last();
    }
    if (!before->previous) return nullptr;
    uint8_t *const other = of_node(before);
    if (other && own && own->next->next) of_node(own->next);
    return other;
}
void InPool::follows(uint8_t *other, uint8_t *slide) const {   // on the way they are on, or to where they are
    const auto way_of = [](uint8_t *whose) { return (Way *)kept_part<0x13ce41c>(whose + WAY + 4); };
    Where there;
    if (const Way *const theirs = way_of(other)) tell(0x7d04f0, &there, theirs->steps + theirs->at);
    else {
        const Where at(field<Point>(other, PLACE));
        tell(0x7d04f0, &there, &at);
    }
    if (there.section()) {
        if (way() && !tell<uint8_t>(0xac5a00, way(), &there) && of<uint8_t>(0xac5540, way())) of(0x7a9550, self + WAY);
        const Where here(place());
        if (here.section() && !way()) {
            uint32_t plan[20];
            const auto begun = [&](uint32_t make) { on_a_way(tell<void *>(make, plan, &here, ask(self, 0x144))); };
            const uint32_t most = at(0x10efc7c);
            if (Way *const theirs = way_of(other)) {
                tell(0x7d4370, plan, most, theirs);
                begun(0xaabd70);
                of(0x7cd1d0, plan);
            } else {
                const auto given = [](uint8_t *area, void *to) {
                    uint32_t *const words = (uint32_t *)area;
                    tell(0x7cd120, words + 1, to);
                    words[0] = ::at(0x10efc7c);
                    *(float *)&words[10] = 1;
                };
                call_in_place(0x7d4190, plan, 11 * 4, given, &there);
                begun(0xaabd40);
                of(0x7cd180, plan);
            }
        }
    }
    const Goes now = goes_on();
    if (now == LOST) wanders_for(5);
    else if (now == THERE && !its(IN_QUEUE)) takes_place(slide);
}
void InPool::queues_at(uint8_t *slide) {
    if (uint8_t *const other = one_before(slide)) {
        const uint32_t move = its(MOVE);
        const float close = move == WALKING || move == SWIM_ENDS || move == SWIMMING_OUT_OTHER || move == NO_OTHER ? 0.8f : 1.0f;
        const Point theirs = field<Point>(other, PLACE), own = place();
        const Exact x = (Exact)theirs.x - own.x, y = (Exact)theirs.y - own.y, z = kept((Exact)theirs.z - own.z);
        if ((x * x + y * y) + z * z < close) {
            if (!its(IN_QUEUE) && !takes_place(slide)) step() = WANDERS;
            floats_or_stands();
            return;
        }
        follows(other, slide);
        return;
    }
    if (!way()) {
        const Where here(place());
        if (here.section()) {
            uint32_t plan[10];
            tell(0x7c1f70, plan, 100u, slide);
            on_a_way(tell<void *>(0xaabc60, plan, &here, ask(self, 0x144)));
        }
    }
    const Goes now = goes_on();
    if (now == LOST) wanders_for(5);
    if (now != THERE) return;
    if (!its(IN_QUEUE) && !takes_place(slide)) step() = WANDERS;
    const int32_t seat = ask<int32_t>(slide, 0x74, its(PLACE_AT));
    if (seat < 0) {
        floats_or_stands();
        return;
    }
    const Point at = place();
    tell(0x4bf020, slide, 1u, 1u, &at);
    tell(0x4bf150, slide, 1u);
    tell(0x7cd220, self, 8u, ~0u);
    ask(self, 0x130, slide);
    headed_for_part_of(slide);
    tell(0x4d2540, of_ride(), self, slide, its(PLACE_AT), seat);
    ask(of_ride(), 0x40);
    its<uint8_t>(IN_WATER) = 0;
}
void InPool::queues() {
    enum : uint32_t { STATE = 0x70, OPEN = 2, OWN_PART = 0x140 };
    if (way() && !of<uint8_t>(0xac5510, way())) goes_on();
    else {
        uint8_t *const slide = headed_for() ? of<uint8_t *>(0x436660, headed_for()) : nullptr;
        if (slide && field(slide, STATE) == OPEN && !ask<uint8_t>(slide + OWN_PART, 0x3c) && !ask<uint8_t>(slide + OWN_PART, 0x5c)) queues_at(slide);
        else wanders_for(5);
    }
    if (!does(QUEUES)) of(0x7ce720, self);
}

// ---- at one of the things by the pools
void InPool::showers() {
    uint8_t *const it = headed_for() ? of<uint8_t *>(0x7c2190, headed_for()) : nullptr;
    const Fitting shower = {it, *this};
    if (!it || shower.kind() != Fitting::SHOWER || !shower.takes_them()) {
        wanders_for(5);
        return;
    }
    if (!(its<float>(TIME_LEFT) < 0)) {
        its(MOVE) = SHOWERING;
        if (time_is_up()) step() = WANDERS;
        return;
    }
    const Fitting::Spot spot = shower.spot();
    its(MOVE) = WALKING;
    if (walks_on(spot.at, spot.faces)) return;
    tell(0xa971b0, it, its(PLACE_AT));
    const Exact lasting = tell<Exact>(0xa971d0, it, its(PLACE_AT));
    its<float>(TIME_LEFT) = lasting < 1.0f ? 1 : kept(lasting);
    const uint32_t what = at(0x12ffe04);
    if (!what) return;
    Point from = place();
    struct Fader { uint32_t unknown[3]; Sound *sound; float loudness, rates[2], lasts; uint32_t unknown_too; uint8_t is_on; };
    static_assert(offsetof(Fader, is_on) == 0x24);
    Fader *const fader = (Fader *)sound_made(0x2c, 0x47d570, what, &from, 4);
    Sound *const sound = fader->sound;
    fader->is_on = 1;
    fader->loudness = 0.8f;
    fader->lasts = its<float>(TIME_LEFT);
    fader->rates[0] = fader->rates[1] = 1;
    sound_named(sound, "ShowerLoopFader");
    heard_from(sound, 5, 25);
}
void InPool::sits_down() {
    uint8_t *const it = headed_for() ? of<uint8_t *>(0x7c2190, headed_for()) : nullptr;
    const Fitting seat = {it, *this};
    if (!it || seat.kind() != Fitting::TO_SIT_DOWN || !seat.takes_them()) {
        wanders_for(5);
        return;
    }
    const Point there = seat.spot().at;
    its<float>(PLACE + 4) = there.y;
    its(MOVE) = WALKING;
    if (tell<uint8_t>(0x7c2ac0, self, &there, kept(far_as()))) return;
    forget(self + GOAL);
    refer(self + GOAL, singleton<uint8_t *>(0x805750));
    step() = GOES_THERE;
    if (void *const guest = of<void *>(0x4712b0, self)) tell(0x759690, guest, 0.02f, 0u);
}
void InPool::sleeps() {
    uint8_t *const it = headed_for() ? of<uint8_t *>(0x7c2190, headed_for()) : nullptr;
    const Fitting lounger = {it, *this};
    if (!it || lounger.kind() != Fitting::TO_LIE_ON || !lounger.takes_them()) {
        wanders_for(5);
        return;
    }
    if (its<float>(TIME_LEFT) < 0) {
        const Fitting::Spot spot = lounger.spot();
        its(MOVE) = WALKING;
        if (walks_on(spot.at, spot.faces)) return;
        its<float>(TIME_LEFT) = 100;
        moves_anew(LYING_DOWN);
        return;
    }
    switch (its(MOVE)) {
    case LYING_DOWN:
        if (move_is_over()) moves_anew(LYING);
        break;
    case LYING:
        if (!time_is_up()) break;
        moves_anew(SITTING_UP);
        its<float>(TIME_LEFT) = 1;
        break;
    case SITTING_UP:
        if (move_is_over()) wanders_for(0);
        break;
    default: its(MOVE) = LYING;
    }
}
void InPool::splashes() {
    uint8_t *const other = headed_for() ? of<uint8_t *>(0x40da20, headed_for()) : nullptr;
    const bool can = !is_other() && other && field(other, MODE) == OF_POOLS && field<uint8_t>(other, IN_WATER);
    if (can && its(MOVE) == SPLASHING) {
        if (!move_is_over()) return;
    } else if (can && its<float>(TIME_LEFT) < 0) {
        its(MOVE) = SWIMMING;
        const Point there = field<Point>(other, PLACE);
        if (tell<uint8_t>(0x7c6280, self, &there, kept((Exact)time * 2), 0u)) return;
        field<uint8_t>(other, IS_SPLASHED) = 1;
        moves_anew(SPLASHING);
        its<float>(TIME_LEFT) = 1;
        return;
    }
    wanders_for(1);
}
void InPool::lives() {
    if (its<float>(QUIET) > 0) its<float>(QUIET) = kept((Exact)its<float>(QUIET) - time);
    its<float>(ENERGY) = kept((Exact)its<float>(ENERGY) - time);
    if (does(BEGINS)) begins();
    water = field<uint8_t *>(singleton<void *>(0x436770), 0x154);
    const auto has_ripples = [this] { return its<int32_t>(RIPPLES) >= 0; };
    if (its<uint8_t>(IN_WATER)) {
        if (!has_ripples()) tell(0x7c3ff0, self, 0x13d29c0u, 0xeeeeeeeeu);
    } else if (has_ripples()) water_let_go();
    const bool is_carried = has_ripples() && carried();
    if (!ask<uint8_t>(self, 0xec)) its<uint8_t>(IS_SPLASHED) = 0;
    if (its<uint8_t>(IS_SPLASHED)) is_splashed();
    else {
        if (does(WANDERS)) wanders(is_carried);
        if (does(GOES_THERE)) goes_there();
        if (does(QUEUES)) queues();
        if (does(SHOWERS)) showers();
        if (does(SITS_DOWN)) sits_down();
        if (does(SLEEPS)) sleeps();
        if (does(SPLASHES)) splashes();
    }
    if (is_there() && step() >= STEPS) step() = BEGINS;
    if (!its<uint8_t>(IN_WATER) && has_ripples()) water_let_go();
    if (!has_ripples()) return;
    const Point before = before_them();
    const float x = kept((Exact)before.x + its<float>(PLACE)), z = kept((Exact)before.z + its<float>(PLACE + 8));
    tell(0x8fe1e0, water, its(RIPPLES), x, z);
    its<float>(PLACE + 4) = kept((Exact)tell<const Point *>(0x8fe220, water, its(RIPPLES))->y - its<float>(SUNK));
}
void __fastcall pool_guest_lives(uint8_t *self, void *, float time) {
    g_repeats_x++;
    InPool guest;
    guest.self = self, guest.time = time;
    guest.lives();
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa65730[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe2, 0x32, 0xe8, 0x00, 0x64};
REWRITE("RepeatsX::BuggyMade", 0xa65730, first_0xa65730, (&buggy_made), &g_repeats_x);
static const uint8_t first_0x7d0520[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsX::SwimmerGoes", 0x7d0520, first_0x7d0520, (&swimmer_goes), &g_repeats_x);
static const uint8_t first_0x7d89e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x94, 0x85, 0xe5, 0x00, 0x64};
REWRITE("RepeatsX::PoolGuestLives", 0x7d89e0, first_0x7d89e0, (&pool_guest_lives), &g_repeats_x);
