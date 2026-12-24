// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a piece of track's ways to
// walk, a sound's notes written back to its file, squares paved as the path that comes to them.
#include "exact_math.h"
#include "golf_paths.h"
#include "repeats.h"
#include "trains.h"

namespace {

volatile long g_repeats_ze;

struct Point { float x, y, z; };
void shows(const Block &message, const Block &title) { of(0x468450, &message, &title); }

// ---- the ways to walk on a piece of track ----------------------------------------------------------------------------------------------------
// Found by name in the piece's file: one on, one off, one for the strokes of each group (as many as there are), one that goes round.
struct WalkedPiece {
    enum : uint32_t { PIECE = 0x80, GROUPS = 0x9c, ROUND = 0xa4, ROUND_LENGTH = 0xac, WALKED = 0xb0, WALKED_LENGTH = 0xb8 };
    struct Row { const Path **paths; uint32_t count; float length; };
    uint8_t *const self;
    const uint32_t *file = nullptr;
    const Path *on = nullptr, *off = nullptr;

    uint8_t *piece() const { return (uint8_t *)ref_interface<THE_PIECE>(self + PIECE); }
    void *shape() const { return ask<void *>(piece() + 0x40, 0x94); }
    static float length_of(const Path *path) { return field<float>((void *)path, 0xc); }
    static void resize(void *row, uint32_t count) { tell(0x5f1630, row, count); }
    Row *&group(uint32_t which) const { return field<Row **>(self, GROUPS)[which]; }
    void room_for_group(uint32_t which) const { tell(0x5f2d10, self, which); }

    Animation found(const Block &name, const char *which) const {
        Text whole;
        return Animation(*joined(name, &whole.block, which), file);
    }
    bool on_and_off(const Block &name) {
        const Animation first = found(name, "WalkOn"), second = found(name, "WalkOff");
        const bool is_first = first.there();
        if (!is_first || !second.there()) {
            const Text message(wide_text(is_first ? "missing WalkOff spline" : "missing WalkOn spline"));
            shows(message.block, name);
            return false;
        }
        on = first.path, off = second.path;
        const void *const its_shape = shape();
        if (field((void *)its_shape, 0x18) & 0x400000 && field<int32_t>((void *)its_shape, 0xe4) >= 3) return true;
        if (is_other_way()) {
            const Path *const was = on;
            on = off, off = was;
        }
        return true;
    }
    // Whether the way off comes nearer to the middle of the piece than the way on.
    bool is_other_way() const {
        void *const its_shape = shape();
        const auto corner = [&](uint32_t at) -> const Point & { return *field<const Point *>(field<void *>(its_shape, at), 4); };
        const Point &a = corner(0x2c), &b = corner(0x28);
        const float middle_x = kept((Exact)kept((Exact)b.x + a.x) * 0.5f), middle_y = kept(((Exact)a.y + b.y) * 0.5f), middle_z = kept((Exact)kept((Exact)b.z + a.z) * 0.5f);
        const auto far_from = [&](const Path::Place &from, bool is_exact) {   // (squared)
            const Point &at = (const Point &)from;
            const float up_kept = kept((Exact)at.y - middle_y), z = kept((Exact)at.z - middle_z);
            const Exact x = (Exact)at.x - middle_x, up = is_exact ? (Exact)at.y - middle_y : up_kept;
            return x * x + up * up + (Exact)z * z;
        };
        Exact nearest = far_from(on->first(), false);
        const Exact last = far_from(on->last(), true);
        if (last < nearest) nearest = kept(last);
        return far_from(off->first(), false) < nearest || far_from(off->last(), false) < nearest;
    }
    void end_of(uint32_t which, const Path *path) const {
        resize(group(which), 1);
        group(which)->paths[0] = path;
        group(which)->length = length_of(path);
    }
    void strokes(const Block &name) const {
        for (uint32_t which = 1;; which++) {
            Row all{};
            for (uint32_t stroke = 1;; stroke++) {
                const Animation way = [&] {
                    char number[0x20];
                    print(number, "%02dStroke%02d", which, stroke);
                    Text walk, whole;
                    Block *const start = joined(name, &walk.block, "Walk");
                    return Animation(*joined(*start, &whole.block, number), file);
                }();
                if (!way.there()) break;
                resize(&all, stroke);
                all.paths[stroke - 1] = way.path;
                all.length = kept((Exact)length_of(way.path) + all.length);
            }
            if (!all.count) {
                if (all.paths) freed(all.paths);
                return;
            }
            room_for_group(which + 1);
            Row &its = *group(which + 1);
            its.length = all.length;
            const Path **const was = its.paths;
            its.paths = all.paths, its.count = all.count;
            if (was) freed(was);
        }
    }
    static void freed(void *room) { ((void(__cdecl *)(void *))0xbce010)(room); }
    void round(const Block &name) const {
        const Path *const path = found(name, "Loop").path;
        if (!path) return;
        static constexpr uint32_t ROUNDS[] = {WALKED, ROUND};
        for (const uint32_t at : ROUNDS) {
            resize(self + at, 1);
            field<const Path **>(self, at)[0] = path;
            field<float>(self, at + 8) = length_of(path);
        }
    }
};

// 0x5f2f00
void __thiscall ways_to_walk(uint8_t *self) {
    g_repeats_ze++;
    WalkedPiece its{self};
    if (!(its.piece()[0x2c] & 1)) of(0x800860, its.piece());
    void *const files = of<void *>(0x5d4940, of<void *>(0x5bffe0, its.piece()));
    Text path;
    ask(files, 0x40, &path.block);
    const OpenFile file(path.block);
    its.file = file.room;
    Text name;
    tell(0x4e63e0, its.piece(), &name.block);
    first_part_only(name.block);
    if (!its.on_and_off(name.block)) return;
    its.room_for_group(1);
    its.end_of(0, its.off);
    its.end_of(1, its.on);
    its.strokes(name.block);
    its.round(name.block);
}

// ---- a sound's notes written back to its file ------------------------------------------------------------------------------------------------
// Whoever makes sounds changes them as they play: how far they are heard, and at what times of an animation they go on, go off, or
// change. Each value knows the line of the file that it came from, and is written there again.
struct SoundNotes {
    enum : uint32_t { REACH = 0xd8, LINES = 0xd4, ON = 0xfc, OFF = 0x108, VOLUMES = 0x110, PITCHES = 0x11c };
    uint8_t *const self;

    static bool written(const void *value, const Text &line) { return ((uint8_t(__fastcall *)(const void *, const Block *))0xbdb620)(value, &line.block) != 0; }
    template <class T> T *part(uint32_t at) const { return field<T *>(self, at); }

    struct Reach { float nearest, furthest; int32_t category; };
    void reach() const {
        const Reach *const its = part<const Reach>(REACH);
        if (!its) return;
        const auto distance = [](const char *what, float much, Text &line) {
            char number[0x20];
            print(number, "%.1f", (double)much);
            const Text letters(wide_text(number));
            joined(what, &line.block, letters.block);
        };
        Text nearest, furthest;
        distance("MinDistance: ", its->nearest, nearest);
        distance("MaxDistance: ", its->furthest, furthest);
        Text failed(((Block(__fastcall *)(uint8_t))0xbd0490)(1)), category;
        if (!written(&its->nearest, nearest)) add_letters(failed.block, "MinDistance ");
        if (!written(&its->furthest, furthest)) add_letters(failed.block, "MaxDistance ");
        {
            Text number;
            joined("SoundCategory: ", &category.block, *numbered(&number.block, its->category));
        }
        if (!written(&its->category, category)) add_letters(failed.block, "SoundCategory ");
        if (failed.block->length) {
            const Text title(wide_text("Couldn't write file"));
            Text start, message;
            joined(*joined("Couldn't write: ", &start.block, failed.block), &message.block,
                   "\n\nWarning: If a SID file contains MinDistance, MaxDistance or SoundCategory for at least one soundtrack, all three of those items must be present for all soundtracks in the file. Speak to ARG for more info.");
            shows(message.block, title.block);
        }
    }

    // The changes in the order that they happen, on the line of the part of the animation that they are in.
    enum Change : uint32_t { NOTHING, GOES_ON, GOES_OFF, VOLUME, PITCH };
    struct Written {
        Text line{wide_text("AnimSounds:")};
        int32_t lines = 0, done[5] = {};
        float last = -1, start = 0;
        void begin_again() {
            let_go(line.handed_over());
            line.block = wide_text("AnimSounds:");
        }
    };
    const uint32_t *lines() const { return part<const uint32_t>(LINES); }
    const void *place_of(int32_t line) const { return (const uint32_t *)(uintptr_t)lines()[3] + line; }
    Change next(const Written &now, float &time) const {
        const uint8_t *const on = part<uint8_t>(ON);
        time = field<float>((void *)on, 0xdc);
        Change found = NOTHING;
        if (field<int32_t>((void *)on, 0xf4) > now.done[GOES_ON]) time = field<const float *>((void *)on, 0xfc)[now.done[GOES_ON]], found = GOES_ON;
        const auto also = [&](Change kind, uint32_t at, uint32_t count, uint32_t times, uint32_t apart) {
            void *const its = part<void>(at);
            const int32_t done = now.done[kind];
            if (field<int32_t>(its, count) <= done) return;
            const float when = field<const float *>(its, times)[done * apart];
            if (when <= time) time = when, found = kind;
        };
        also(GOES_OFF, OFF, 0xf4, 0xfc, 1);
        also(VOLUME, VOLUMES, 0xf8, 0x100, 2);
        also(PITCH, PITCHES, 0xf8, 0x100, 2);
        return found;
    }
    int32_t line_at(float time) const {
        void *const on = part<void>(ON);
        const int32_t parts = field<int32_t>(on, 0xe0);
        const float *const lengths = field<const float *>(on, 0xe8);
        int32_t i = 0;
        for (Exact end = 0.0f; i < parts; i++) {
            end += lengths[i];
            if (time < end) break;
        }
        const int32_t many = (int32_t)lines()[2];
        return i < many ? i : many - 1;
    }
    void up_to(Written &now, int32_t line) const {
        for (; now.lines < line; now.lines++) {
            if (!written(place_of(now.lines), now.line)) {
                const Text title(wide_text("Couldn't write file")), message(wide_text("Couldn't write animsounds line"));
                shows(message.block, title.block);
            }
            now.begin_again();
            const float *const lengths = field<const float *>(part<void>(ON), 0xe8);
            Exact start = 0.0f;
            for (int32_t i = 0; i <= now.lines; i++) start += lengths[i];
            now.start = kept(start);
        }
    }
    void changes() const {
        Written now;
        float time;
        while (const Change change = next(now, time)) {
            up_to(now, line_at(time));
            char letters[0x40];
            if (!(time == now.last)) {
                add_letters(now.line.block, " time=");
                print(letters, "%g", (double)((Exact)time - now.start));
                add_letters(now.line.block, letters);
                now.last = time;
            }
            const int32_t which = now.done[change]++;
            const auto value = [&](uint32_t at) { return (double)field<const float *>(part<void>(at), 0x100)[which * 2 + 1]; };
            if (change == GOES_ON) add_letters(now.line.block, " On");
            else if (change == GOES_OFF) add_letters(now.line.block, " Off");
            else {
                if (change == VOLUME) print(letters, " Volume=%g", value(VOLUMES));
                else print(letters, " Pitch=%g", value(PITCHES));
                add_letters(now.line.block, letters);
            }
        }
        for (int32_t i = now.lines; i < (int32_t)lines()[2]; i++) {
            written(place_of(i), now.line);
            now.begin_again();
        }
    }
};

// 0x886eb0
void __thiscall sound_notes_written(uint8_t *self) {
    g_repeats_ze++;
    const SoundNotes its{self};
    its.reach();
    its.changes();
}

// ---- squares paved as the path that comes to them --------------------------------------------------------------------------------------------
// A platform is paved with the slabs of the path at its entrance, or of the queue there. Where the ground is as high as it, only the
// ground's edges are drawn over; elsewhere each square gets a slab of its own.
void activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
}
uint8_t *all_paths() {
    uint8_t *&its = at<uint8_t *>(0x130625c);
    if (!its) {
        void *const room = memory(0xd0);
        its = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        activated(its);
    }
    return its;
}
uint8_t *the_land() {   // its squares
    if (!at(0x1311650)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        activated(at<uint8_t *>(0x1311650));
        tell(0x8d41b0, at<void *>(0x1311650), 0x5au, 0x5au);
    }
    uint8_t *const ground = at<uint8_t *>(0x1311650);
    activated(ground);
    return field<uint8_t *>(ground, 0x54);
}
struct Paving {
    enum : uint32_t {
        OWNER = 4, TAKES_QUEUES = 8, IS_QUEUE = 9, LOOK = 0xc, KIND = 0x10, SLABS = 0x24, FROM_X = 0x40, FROM_Z = 0x44, TO_X = 0x48, TO_Z = 0x4c, HEIGHT = 0x50, ENTRANCE_X = 0x58, ENTRANCE_Z = 0x5c, IS_BESIDE = 0x60, DOORS = 0x64,
        DOOR_COUNT = 0x68, DRAWN = 0x6c, EDGES = 0x74, GROUND = 0x7c
    };
    // the parts of a path's kind, of its slabs and of the ground
    static constexpr uint32_t THE_KIND = 0x130647c, THE_SLABS = 0x1310f90, THE_GROUND = 0x130b5c8;
    uint8_t *const self;
    uint8_t *const land = the_land();
    uint32_t tint[3] = {};
    bool is_tinted = false, is_queue = false, is_new = false, is_changed = false;
    uint8_t look = 0;
    uint8_t *kind = nullptr;
    void *slabs = nullptr;

    template <class T = int32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *its_slabs() const { return (uint8_t *)ref_interface<THE_SLABS>(self + SLABS); }
    uint8_t *ground() const { return (uint8_t *)ref_interface<THE_GROUND>(self + GROUND); }
    uint8_t *kind_now() const { return field<uint8_t *>(its<void *>(KIND + 4), 0xc); }
    static void deleted(void *object) { ask(object, 0, 1u); }

    // the path at the entrance, no more than one above or below it: in that square, or in one beside it that has a kind
    uint8_t *path_at(const Point &place, bool is_strict) const {
        float height;
        uint8_t *const found = tell<uint8_t *>(0x71b370, all_paths(), &place, &height);
        if (!found) return nullptr;
        if (is_strict) return (Exact)place.y - height > 1.0f ? nullptr : (Exact)height - place.y > 1.0f ? nullptr : found;
        return (Exact)place.y - 1.0f > height || (Exact)place.y + 1.0f < height ? nullptr : found;
    }
    uint8_t *entrance() const {
        const float *const size = &field<float>(land, 0xc);   // {where it begins, how large a square is}, two of each
        const Point here = {kept(((Exact)its(ENTRANCE_X) + 0.5f) * size[2] + size[0]), kept((Exact)its(HEIGHT)), kept(((Exact)its(ENTRANCE_Z) + 0.5f) * size[3] + size[1])};
        if (!its<uint8_t>(IS_BESIDE)) return path_at(here, true);
        constexpr float SQUARE = 4;
        const Point beside[] = {{kept((Exact)here.x + SQUARE), here.y, here.z}, {kept((Exact)here.x - SQUARE), here.y, here.z}, {here.x, here.y, kept((Exact)here.z + SQUARE)}, {here.x, here.y, kept((Exact)here.z - SQUARE)}};
        uint8_t *found[4];
        for (uint32_t i = 0; i < 4; i++) found[i] = path_at(beside[i], false);
        for (uint8_t *const path : found)
            if (path && (ask(path, 0x34) || (its<uint8_t>(TAKES_QUEUES) && ask(path, 0x38)))) return path;
        return nullptr;
    }
    void find_kind() {
        uint8_t *plain = nullptr, *queue = nullptr;
        if (uint8_t *const path = entrance()) {
            is_tinted = ask<uint8_t>(path, 0x3c, (uint32_t *)tint) != 0;
            plain = ask<uint8_t *>(path, 0x34);
            if (!plain && its<uint8_t>(TAKES_QUEUES)) queue = ask<uint8_t *>(path, 0x38);
        }
        if (queue) {
            is_queue = true;
            slabs = tell<void *>(0x738270, queue, 0u);
            look = its<uint8_t>(LOOK);
            kind = is_tinted ? tell<uint8_t *>(0x73a5e0, queue, (uint32_t *)tint) : of<uint8_t *>(0x73ab50, queue);
            return;
        }
        if (!plain) {   // (the usual one)
            void *&kinds = at<void *>(0x13063d8);
            if (!kinds) {
                void *const room = memory(0xc);
                kinds = room ? of<void *>(0x7321c0, room) : nullptr;
            }
            plain = of<uint8_t *>(0x730b30, kinds);
        }
        if (plain) slabs = of<void *>(0x7307c0, plain), kind = plain;
    }

    // the kind that is let go and the one that is taken are told, and that the paths there have changed
    void told(uint32_t how) const {
        if (uint8_t *const part = part_of(self + KIND + 4, THE_KIND)) of(how, part);
        const int32_t from_x = its(FROM_X), from_z = its(FROM_Z), to_x = its(TO_X), to_z = its(TO_Z);
        void *const now = kind_now();
        tell(0x71cb80, all_paths(), now, from_x, from_z, to_x, to_z);
    }
    void take_kind() {
        if (its<uint8_t>(IS_QUEUE) == (is_queue ? 1 : 0) && slabs == its_slabs() && kind == kind_now()) return;
        its<uint8_t>(IS_QUEUE) = is_queue;
        is_new = true;
        if (kind != kind_now()) {
            if (kind_now()) told(0x7381d0);
            forget(self + KIND);
            refer(self + KIND, tell<uint8_t *>(0x805700, kind));
            if (kind_now()) told(0x7381c0);
        }
        if (slabs == its_slabs()) return;
        if (uint8_t *const old = its_slabs()) of(0x880f60, old);
        kept_anew<true>(self + SLABS, 0xf3815c, slabs, 0x532a80);
        if (uint8_t *const now = its_slabs()) tell(0x8826f0, now, 1u);
    }

    void *&drawn(uint32_t square) const { return its<void **>(DRAWN)[square]; }
    void *&edge(uint32_t square) const { return its<void **>(EDGES)[square]; }
    void drop_drawn(uint32_t square) const {
        field(drawn(square), 0x34) = field(drawn(square), 0x38) = 0;
        if (drawn(square)) deleted(drawn(square));
        drawn(square) = nullptr;
    }
    void drop_edge(uint32_t square) const {
        deleted(edge(square));
        edge(square) = nullptr;
    }
    bool is_dug(int32_t x, int32_t z) const {   // (nothing is drawn there)
        if (!ground()) return false;
        if (!field<void *>(ground(), 0x9c) || !(field(field<void *>(ground(), 0x9c), 4) >> 0x15 & 1)) return false;
        uint8_t *const holes = ground() + 0x9c;
        int32_t column, row;
        if (!tell<uint8_t>(0x827530, holes, x, z, &column, &row)) return true;
        struct Hole { uint8_t is_there, unknown[3]; int32_t depth; uint32_t rest[3]; };
        const Hole &its_hole = field<const Hole *>(field<void *>(holes, 0), 0x18)[field<int32_t>(field<void *>(holes, 0), 0x10) * row + column];
        return !(its_hole.is_there & 1) || !((Exact)its_hole.depth < 0.01f);
    }
    // Which of a square's eight sides and corners its edge has: none at the ends of the platform, but where a door is.
    uint32_t sides(int32_t x, int32_t z) const {
        if (its<uint8_t>(IS_QUEUE)) return its<uint32_t>(LOOK);
        uint32_t which = 0xff;
        if (x == its(FROM_X)) which = 0xb6;
        if (x == its(TO_X)) which &= 0x5b | ~0xffu;
        if (z == its(FROM_Z)) which &= 0xc7 | ~0xffu;
        if (z == its(TO_Z)) which &= 0xf8 | ~0xffu;
        struct Door { int32_t x, z; };
        const Door *door = its<const Door *>(DOORS);
        for (int32_t i = 0; i < its(DOOR_COUNT); i++, door++) {
            if (door->x == x) which |= door->z == z + 1 ? 2 : door->z == z - 1 ? 0x10 : 0;
            if (door->z == z) which |= door->x == x + 1 ? 0x80 : door->x == x - 1 ? 0x40 : 0;
        }
        return which;
    }
    void on_ground(uint32_t square, int32_t x, int32_t z) {
        if (drawn(square)) {
            drop_drawn(square);
            is_changed = true;
        }
        if (!kind_now()) return;
        const uint32_t which = sides(x, z);
        if (!edge(square)) {
            void *const room = memory(0x2c);
            edge(square) = room ? tell<void *>(0x733d90, room, 0u, x, z, self + KIND, (uint32_t)its<uint8_t>(IS_QUEUE)) : nullptr;
        } else if (field(edge(square), 0x14) == which) return;
        tell(0x733320, edge(square), which);
        is_changed = true;
    }
    void above_ground(uint32_t square, int32_t x, int32_t z) {
        if (edge(square)) {
            drop_edge(square);
            is_changed = true;
        }
        if (drawn(square) || !its_slabs()) return;
        const auto model = [&] { return field<void *>(its_slabs(), 0xcc); };
        void *thing = nullptr;
        if (void *const room = memory(0x190)) {
            const uint32_t shape = field(model(), 0x48);
            thing = tell<void *>(0x86d3a0, room, *field<const uint32_t *>(model(), 0x54), shape, 1u, 0u, 0u, 0u, 0u);
        }
        float place[16];
        ((void(__fastcall *)(float *, void *, int32_t, int32_t, int32_t, uint32_t, uint32_t))0x85cc50)(place, model(), x, z, its(HEIGHT), look, 0);
        tell(0x869400, thing, (const float *)place);
        if (!(field<uint8_t>(thing, 0x14) & 1)) tell(0x861050, thing, 1u);
        tell(0x869860, thing, (uint32_t)look);
        if (is_tinted) tell(0x86d0a0, thing, 0u, (const uint32_t *)tint);
        void *const room = memory(0x48);
        drawn(square) = room ? tell<void *>(0x86df00, room, thing, 0u, 0u) : nullptr;
        field(drawn(square), 0x34) = 0x733b50;
        field(drawn(square), 0x38) = its<uint32_t>(OWNER);
        is_changed = true;
    }
    void pave() {
        uint32_t square = 0;
        for (int32_t x = its(FROM_X); x <= its(TO_X); x++)
            for (int32_t z = its(FROM_Z); z <= its(TO_Z); z++, square++) {
                if (is_new) {
                    if (drawn(square)) drop_drawn(square);
                    if (edge(square)) drop_edge(square);
                }
                if (is_dug(x, z)) continue;
                float lowest, highest;
                tell(0x8bcf80, land, x, z, &lowest, &highest);
                constexpr float LITTLE = 0.001f;
                const int32_t height = its(HEIGHT);
                if ((Exact)height - LITTLE < lowest && (Exact)height + LITTLE > highest) on_ground(square, x, z);
                else above_ground(square, x, z);
            }
        if (!ground() || !(is_new || is_changed)) return;
        const uint32_t covers = its_slabs() ? field(field<void *>(its_slabs(), 0xcc), 0x4c) : 0;
        tell(0x829b40, ground(), covers);
        tell(0x874cf0, at<void *>(0x1310ef8), its(FROM_X), its(FROM_Z), its(TO_X) + 1, its(TO_Z) + 1);
    }
};

// 0x734400
void __thiscall squares_paved(uint8_t *self) {
    g_repeats_ze++;
    Paving its{self};
    its.find_kind();
    its.take_kind();
    its.pave();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5f2f00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x7d, 0x6b, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZE::WaysToWalk", 0x5f2f00, first_0x5f2f00, (&ways_to_walk), &g_repeats_ze);
static const uint8_t first_0x886eb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x7f, 0x46, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZE::SoundNotesWritten", 0x886eb0, first_0x886eb0, (&sound_notes_written), &g_repeats_ze);
static const uint8_t first_0x734400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x23, 0xd1, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZE::SquaresPaved", 0x734400, first_0x734400, (&squares_paved), &g_repeats_ze);
