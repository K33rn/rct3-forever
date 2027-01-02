// More of the larger ones: a piece of the paths put together to be drawn, the head of an archive read, where a way goes on to, a letter put on its
// font's page, the lights along the edges of the land strung anew.
#include "repeats.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzi;

// ---- what some of the below share ----
struct Corner { float x, y, z; uint32_t no_number = NO_NUMBER; };
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}

// ---- 0x725150 ----
// A piece of all the paths of a kind made into what is drawn: counted, then the corners put one after another, then cards of them or kept as they are.
struct Quads { void *its; int32_t room, many; };   // (kept as they are)
struct PathPiece {
    uint32_t unknown0, kind, unknown8[3];
    uint8_t x0, z0, x1, z1;
    uint32_t unknown18;
    void *cards[3];
    Quads kept[3];
};
static_assert(offsetof(PathPiece, x0) == 0x14 && offsetof(PathPiece, cards) == 0x1c && offsetof(PathPiece, kept) == 0x28 && sizeof(PathPiece) == 0x4c);
void __fastcall paths_drawn(PathPiece *self) {
    g_repeats_zzzzzzzzzzi++;
    enum : uint32_t { PATHS = 0x40a010, PATHS_WIDE = 0x54, PATHS_ALL = 0x58, QUAD = 0x80, CORNERS = 0x1306334, ROOM = 4, ROOM_MADE = 0x7250a0, COUNTED = 0x727b00, WRITTEN = 0x72a4d0, CORNER_WRITTEN = 0x728120, CARD_MADE = 0x724e60 };
    enum Of : uint32_t { KIND = 0x78, IS_ALONE = 0x8c, LOOKS = 0x94, OTHER_LOOKS = 4, OTHER_KIND = 0x1c, SQUARE_OTHER = 0xc, HAS_MANY = 6, MEETS = 0x4c };
    uint8_t *const paths = called<uint8_t *>(PATHS), *const grid = grid_known();
    const uint8_t last_x = (uint8_t)(grid[ACROSS] - 1), last_z = (uint8_t)(grid[ALONG] - 1);
    for (void *&card : self->cards) {
        if (card && !--in<uint16_t>(card, 4)) ask(card, 4);
        card = nullptr;
    }
    const auto square_at = [&](uint32_t x, uint32_t z) { return in<uint8_t **>(paths, PATHS_ALL)[z * paths[PATHS_WIDE] + x]; };
    const auto path_of = [](uint8_t *square) { return square && square[HAS_MANY] ? **(uint8_t ***)square : nullptr; };
    uint32_t many[6] = {};   // (counted in words)
    const auto words_of = [&](uint32_t i) { return (uint32_t)(uint16_t)many[i]; };
    // whether the path cornerwise from a square meets it
    const auto meets = [&](uint8_t x, uint8_t z, uint32_t corner) {
        const bool to_right = corner & 1, to_back = corner & 2;
        if (to_right ? x >= last_x : (uint8_t)(x + 1) <= 1) return false;
        if (to_back ? z >= last_z : z == 0) return false;
        uint8_t *const path = path_of(square_at((uint8_t)(x + (to_right ? 1 : -1)), (uint8_t)(z + (to_back ? 1 : -1))));
        return path && in(path, KIND) == self->kind && (uint8_t)ask(path, MEETS, 3 - corner);
    };
    const auto each_square = [&](const auto &done) {
        for (uint8_t z = self->z0; z <= self->z1; z++)
            for (uint8_t x = self->x0; x <= self->x1; x++) done(x, z);
    };
    each_square([&](uint8_t x, uint8_t z) {
        uint8_t *const square = square_at(x, z);
        uint8_t *path = nullptr;
        if (square) {
            path = path_of(square);
            if (uint8_t *const other = in<uint8_t *>(square, SQUARE_OTHER); other && in(other, OTHER_KIND) == self->kind) tell(COUNTED, in<void *>(other, OTHER_LOOKS), &many[0], &many[1], &many[2]);
        }
        if (path) {
            uint32_t *const to = &many[path[IS_ALONE] ? 3 : 0];
            if (in(path, KIND) == self->kind) tell(COUNTED, in<void *>(path, LOOKS), to, to + 1, to + 2);
            return;
        }
        for (uint32_t corner = 0; corner < 4; corner++) if (meets(x, z, corner)) many[0]++;
    });
    uint32_t all = 0;
    for (uint32_t i = 0; i < 3; i++) {
        Quads &its = self->kept[i];
        const int32_t needs = (int32_t)words_of(3 + i);
        if (needs > its.room) {
            freed(its.its);
            its.room = needs;
            its.its = room_for_many(needs * QUAD);
        }
        its.many = needs;
    }
    for (uint32_t i = 0; i < 6; i++) all += words_of(i);
    if (!all) return;
    if ((int32_t)(all * 4) > at<int32_t>(CORNERS + ROOM)) tell(ROOM_MADE, (void *)CORNERS, all * 4);
    uint8_t *to[6];
    to[0] = at<uint8_t *>(CORNERS);
    for (uint32_t i = 1; i < 6; i++) to[i] = to[i - 1] + words_of(i - 1) * QUAD;
    each_square([&](uint8_t x, uint8_t z) {
        uint8_t *const square = square_at(x, z);
        if (!square) return;
        uint8_t *const path = path_of(square), *const other = in<uint8_t *>(square, SQUARE_OTHER);
        if (other && in(other, OTHER_KIND) == self->kind) tell(WRITTEN, in<void *>(other, OTHER_LOOKS), &to[0], &to[1], &to[2], grid);
        if (!path || in(path, KIND) != self->kind) return;
        uint8_t **const its = &to[path[IS_ALONE] ? 3 : 0];
        tell(WRITTEN, in<void *>(path, LOOKS), its, its + 1, its + 2, grid);
    });
    if (words_of(0)) each_square([&](uint8_t x, uint8_t z) {
        if (path_of(square_at(x, z))) return;
        for (uint32_t corner = 0; corner < 4; corner++)
            if (meets(x, z, corner)) ((void(__fastcall *)(uint32_t, uint32_t, uint32_t, void *, uint8_t **))CORNER_WRITTEN)(x, z, corner, grid, &to[0]);
    });
    uint8_t *from = at<uint8_t *>(CORNERS);
    for (uint32_t i = 0; i < 3; i++) {
        if (!words_of(i)) continue;
        self->cards[i] = ((void *(__stdcall *)(uint32_t, void *))CARD_MADE)(words_of(i), from);
        from += words_of(i) * QUAD;
    }
    for (uint32_t i = 0; i < 3; i++) {
        if (!words_of(3 + i)) continue;
        memcpy(self->kept[i].its, from, self->kept[i].many * QUAD);
        from += words_of(3 + i) * QUAD;
    }
}

// ---- 0xc40730 ----
// The head of an archive read: how much there is of each of its nine sections and where, as each version of it has that, with what must be there at once.
struct ArchiveRoom { uint32_t size, place; void *its; uint32_t from; };
struct ArchiveSection { uint32_t many, shared; uint32_t *of_each; ArchiveRoom *rooms; uint32_t place, size; };
struct ArchiveLinks { uint32_t which; uint16_t a, b, many, unknowna; uint16_t *from, *to; };
static_assert(sizeof(ArchiveSection) == 0x18 && sizeof(ArchiveLinks) == 0x14);
void __thiscall head_read(uint8_t *self, void *places) {
    g_repeats_zzzzzzzzzzi++;
    enum At : uint32_t { NAME = 0x24, READER = 0x28, MANY = 0x2c, NUMBERS_MANY = 0x3c, NUMBERS = 0x40, LINKS_MANY = 0x48, LINKS = 0x4c, VERSION = 0x60, IS_SMALL = 0x64, IS_OPEN = 0x65, BEGINS = 0x68, SECTIONS = 0x6c, HAS_SHARED = 0x84, CHECK = 0x90, FOUND_MANY = 0xa8, FOUND = 0xb0 };
    enum : uint32_t { SECTIONS_MANY = 9, FIRST_VERSION = 1, WITH_ENDS = 5, FOUND_IN = 2, IS_AT = 0x40, OTHER_WAY_ROUND = 0x13d0df2, WARNS = 0x10f3058 };
    enum : uint32_t { IS_READY = 0xc3e840, GONE_TO = 0xc50b70, PLACE_OF = 0xc3b0b0, NEXT_NUMBER = 0xc3b860, READ_AT = 0xc51360, READ = 0xc53340, AFTER_READ = 0xc569b0, EACH_MADE = 0xddcf99, ROOM_BEGUN = 0xc3aac0, ROOM_ENDED = 0xc3b960, ROOMS = 0xbce1d0, ROOM_MADE = 8, NO_ROOM = 0xfb0ce8 };
    struct Found { uint32_t from, many, first; };
    const auto reader = [self] { return in<uint8_t *>(in<void *>(self, READER), 8); };
    const auto read = [&](void *to, uint32_t size) {
        void *const its = reader();
        tell(READ, its, of(READ_AT, its), to, size, 0u, 0u, 0u);
        of(AFTER_READ, in<void *>(self, READER));
    };
    const auto is_turned = [] { return at<uint8_t>(OTHER_WAY_ROUND) != 0; };
    const auto number = [&] {
        uint32_t its;
        read(&its, sizeof(its));
        return is_turned() ? __builtin_bswap32(its) : its;
    };
    const auto small_number = [&] {
        uint16_t its;
        read(&its, sizeof(its));
        return is_turned() ? __builtin_bswap16(its) : its;
    };
    const auto version = [self] { return in<int32_t>(self, VERSION); };
    const auto section = [self](uint32_t s) -> ArchiveSection & { return in<ArchiveSection *>(self, SECTIONS)[s]; };
    if (self[IS_OPEN] && tell<uint8_t>(IS_READY, self, -1)) {
        tell(GONE_TO, reader(), in(self, BEGINS));
        self[IS_OPEN] = 0;
    }
    self[HAS_SHARED] = 0;
    uint32_t place = 0;
    if (places) tell(PLACE_OF, places, &places, &place);
    if (version() == FIRST_VERSION)
        for (uint32_t s = 0; s < SECTIONS_MANY; s++) {
            ArchiveSection &its = section(s);
            its.many = its.shared = of(NEXT_NUMBER, self);
        }
    for (uint32_t s = 0; s < SECTIONS_MANY; s++) {
        ArchiveSection &its = section(s);
        if (version() > (int32_t)FIRST_VERSION) {
            its.many = number();
            its.shared = number();
            if (its.many != its.shared) self[HAS_SHARED] = 1;
        }
        if (version() == WITH_ENDS) {
            if (its.of_each) freed(its.of_each);
            if (in(self, MANY)) its.of_each = (uint32_t *)room_for_many(in(self, MANY) * sizeof(uint32_t));
            for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
                const uint32_t many = number();
                its.of_each[i] = many;
            }
        }
        its.place = place;
        its.size = 0;
        if (!its.many) {
            its.rooms = nullptr;
            continue;
        }
        const uint32_t many = its.many;
        uint32_t *const room = (uint32_t *)room_for_many(many * sizeof(ArchiveRoom) + sizeof(uint32_t));
        if (room) {
            *room = many;
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))EACH_MADE)(room + 1, sizeof(ArchiveRoom), many, ROOM_BEGUN, ROOM_ENDED);
        }
        its.rooms = room ? (ArchiveRoom *)(room + 1) : nullptr;
        for (uint32_t i = 0; i < its.many; i++) {
            ArchiveRoom &one = its.rooms[i];
            one.place = place;
            one.size = number();
            if (version() == FIRST_VERSION) {   // (what is in it comes at once)
                one.its = one.size ? ask<void *>(called<void *>(ROOMS), ROOM_MADE, 1u << s, one.size) : nullptr;
                one.from = in(reader(), IS_AT);
                if (one.size && !one.its && at<uint8_t>(WARNS)) {
                    Block &name = in<Block>(self, NAME);
                    if (name->room <= name->length || name->bytes[name->length]) {
                        tell(0xbd02b0, &name, name->length);
                        name->bytes[name->length] = 0;
                    }
                    ((void(__cdecl *)(const char *, const char *))0xc34850)(words(NO_ROOM), name->bytes);
                }
                if (one.its) read(one.its, one.size);
            } else one.its = nullptr, one.from = 0;
            place += one.size;
            its.size += one.size;
        }
    }
    if (version() == WITH_ENDS) {
        const uint32_t from = in(reader(), IS_AT), size = number();
        if (size) {
            const uint32_t links = of(NEXT_NUMBER, self);
            in(self, LINKS_MANY) = links;
            if (links) in<void *>(self, LINKS) = room_for_many(links * sizeof(ArchiveLinks));
            const auto link = [&](uint32_t i) -> ArchiveLinks & { return in<ArchiveLinks *>(self, LINKS)[i]; };
            for (uint32_t i = 0; i < in(self, LINKS_MANY); i++) {
                const uint32_t which = number();
                link(i).which = which;
                const uint16_t a = small_number();
                link(i).a = a;
                const uint16_t b = small_number();
                link(i).b = b;
                const uint16_t many = small_number();
                link(i).many = many;
                const auto room = [many] { return many ? (uint16_t *)room_for_many(many * sizeof(uint16_t)) : nullptr; };
                link(i).from = room();
                link(i).to = room();
                for (int32_t k = 0; k < many; k++) {
                    const uint16_t to = small_number();
                    link(i).to[k] = to;
                    const uint16_t its = small_number();
                    link(i).from[k] = its;
                }
            }
        }
        if (in(reader(), IS_AT) != from + size) tell(GONE_TO, reader(), from + size);
    }
    in(self, NUMBERS) = 0;
    if (version() > (int32_t)FIRST_VERSION) {
        in(self, CHECK) = number();
        const uint32_t many = number();
        in(self, NUMBERS_MANY) = many;
        if (many) {
            void *const numbers = room_for_many(many * sizeof(uint32_t));
            in<void *>(self, NUMBERS) = numbers;
            read(numbers, in(self, NUMBERS_MANY) * sizeof(uint32_t));
        }
    } else in(self, CHECK) = in(self, NUMBERS_MANY) = 0;
    if (version() != WITH_ENDS || section(FOUND_IN).many <= 1 || !in(self, FOUND)) return;
    const uint32_t size = section(FOUND_IN).rooms[0].size, which = in(self, FOUND_MANY);
    Found *const all = in<Found *>(self, FOUND);
    Found &its = all[which];
    its.first = which ? all[which - 1].many + all[which - 1].first : 0;
    its.many = (self[IS_SMALL] ? size / 16 : size / 12) - its.first;
    its.from = 0;
}

// ---- 0x7e55d0 ----
// Where a way goes on to from a step of it: out of a ride, along a path, through a ride's gate, or over the land.
struct WayStep {
    union { uint8_t *its; uint8_t square[2]; };
    uint32_t unknown4[2];
    uint16_t steps;
    uint8_t way, how;
    int32_t so_far;
};
static_assert(offsetof(WayStep, how) == 0xf && offsetof(WayStep, so_far) == 0x10);
bool __thiscall way_goes_on(const WayStep *step, uint8_t **to, uint8_t *is_land, uint8_t *is_ride, uint8_t *way, uint8_t *grid, void *within, uint32_t is_any_way, int32_t most, uint32_t is_sure) {
    g_repeats_zzzzzzzzzzi++;
    enum How : uint8_t { ON = 6, ON_LAND = 0, ON_RIDE = 4, THROUGH = 6 };
    enum Of : uint32_t { TILE_WAYS = 0x64, TILE_X = 0x88, TILE_Z = 0x89, TILE_KIND = 0x8b, IS_SHUT = 0x8c, FACES = 0x8d, SHUT_WAYS = 0x8e, HIGH = 0xa4, IS_A_RIDE = 0x70, GATE = 0x140 };
    enum : uint32_t { LEAVES = 0x531ba0, IS_WITHIN = 0x7ae680, RULES = 0x10f05f8, DEEPEST = 0x10f0604, WET = 4, WATERS = 0x12f468c, WATERS_MADE = 0x494470, IS_WATER = 0x494590, IS_FREE = 0x492350 };
    enum : uint32_t { PATHS = 0x40a010, PATHS_WIDE = 0x54, PATHS_ALL = 0x58, HAS_MANY = 6, LIST_OF = 0x72f060, PATH_OF = 0x712f80, MEETS = 0x71d6e0, NO_LEVEL = 0xeeeeeeee };
    enum : uint32_t { AREAS = 0x491140, TILES = 0x12f4e4c, TILE_AT = 0x4cc880, RIDE_OF = 0x436660, GATE_OF = 0x4bf3f0, TO_LEVELS = 0x1106d08, SQUARES = 0x24, SQUARE_SIZE = 0x18, SQUARE_HAS = 0x12, SQUARE_JOINS = 0x13, HAS_GATE = 0x20 };
    const auto goes = [&](uint8_t *its, bool ride) {
        *to = its;
        *is_land = 0;
        *is_ride = ride;
        return true;
    };
    const uint8_t how = step->how & ON;
    if (how == ON_RIDE) {
        const int32_t so_far = step->so_far, more = ask<int32_t>(step->its, 0x84);
        if ((more > 0 ? more : 0) + so_far > most || *way == step->way) return false;
        return goes(step->its, true);
    }
    if (how == THROUGH) {
        uint8_t *const next = tell<uint8_t *>(LEAVES, step->its, (uint32_t)step->way);
        return next && goes(next, false);
    }
    const auto area_at = [](uint32_t x, uint32_t z) {
        const uint8_t *const areas = called<const uint8_t *>(AREAS);
        const int32_t across = *(const int32_t *)(areas + 0x64);
        if ((int32_t)x >= across || (int32_t)z >= *(const int32_t *)(areas + 0x68)) return -1;
        return (*(const int32_t (*const *)[6])(areas + 0x6c))[z * across + x][0];
    };
    enum : int32_t { ANY_AREA = -2 };
    int32_t area = ANY_AREA;
    uint8_t x, z;
    if (how == ON_LAND) {
        x = step->square[0], z = step->square[1];
        area = area_at(x, z);
    } else x = step->its[TILE_X], z = step->its[TILE_Z];
    static const int8_t BY_X[] = {-1, 1, 0, 0, -1, 1, -1, 1}, BY_Z[] = {0, 0, -1, 1, 1, 1, -1, -1};
    if (*way < 8) x = (uint8_t)(x + BY_X[*way]), z = (uint8_t)(z + BY_Z[*way]);
    if (grid && (x >= grid[ACROSS] || z >= grid[ALONG])) return false;
    if (within && !tell<uint8_t>(IS_WITHIN, within, (uint32_t)x, (uint32_t)z)) return false;
    struct Waters { uint32_t unknown[2]; int32_t across; uint32_t unknownc; uint16_t *known; uint32_t unknown14[11]; const float *deep; };
    static_assert(offsetof(Waters, deep) == 0x40);
    const auto waters = [] { return at(WATERS) ? at<Waters *>(WATERS) : called<Waters *>(WATERS_MADE); };
    const auto is_land_there = [&](Waters *its, uint32_t asks, uint16_t is_known) {   // (asked once for each square, and kept)
        uint16_t &known = its->known[its->across * z + x];
        if (!(known & is_known)) known |= (tell<uint8_t>(asks, its, (uint32_t)x, (uint32_t)z) ? is_known << 1 : 0) | is_known;
        return (known & is_known << 1) != 0;
    };
    const auto land = [&] {
        ((uint8_t *)to)[0] = x, ((uint8_t *)to)[1] = z;
        *is_land = 1;
        return true;
    };
    if (at<uint8_t>(RULES) == WET) {
        Waters *const its = waters();
        const float deepest = at<float>(DEEPEST);
        return is_land_there(its, IS_WATER, 4) && its->deep[its->across * z + x] >= deepest && land();
    }
    uint8_t *tile = nullptr, *ride = nullptr;
    int32_t gate = -1;
    bool is_met = false;
    if (how == ON_LAND) {
        uint8_t *const paths = called<uint8_t *>(PATHS), *const square = in<uint8_t **>(paths, PATHS_ALL)[z * paths[PATHS_WIDE] + x];
        if (square) {
            tile = square[HAS_MANY] ? **(uint8_t ***)square : nullptr;
            if (!tile) {
                uint8_t *const *list;
                const int32_t many = tell<int32_t>(LIST_OF, square, &list);
                for (int32_t i = 0; i < many; i++) {
                    uint8_t *const one = of<uint8_t *>(PATH_OF, list[i]);
                    uint32_t level = in(one, HIGH);
                    const uint32_t bends = ask(one, 0x30) - 1;
                    enum Bend : uint32_t { DOWN, UP, FLAT, HALF_DOWN, HALF_UP };
                    static const int8_t RISES[] = {2, -2, 0, 1, -1};
                    bool is_found = bends == FLAT;
                    if (!is_found) {
                        if (bends <= HALF_UP) {
                            if (one[FACES] == (*way ^ 1)) level += RISES[bends];
                            else if (one[FACES] != *way) break;
                        }
                        if (level == NO_LEVEL) break;
                        is_found = tell<uint8_t>(MEETS, paths, (uint32_t)step->square[0], (uint32_t)step->square[1], (uint32_t)*way, level);
                    }
                    if (is_found) {
                        tile = one;
                        is_met = true;
                        break;
                    }
                }
            }
        }
    } else {
        uint8_t *const from = step->its;
        tile = *way <= 4 ? in<uint8_t *>(from, TILE_WAYS + *way * 4) : nullptr;
        if (*is_ride && !tile && grid && in<uint8_t *>(grid, SQUARES)[(from[TILE_Z] * grid[ACROSS] + from[TILE_X]) * SQUARE_SIZE + SQUARE_HAS] & HAS_GATE) {
            Corner corners[4];
            ask(from, 0x24, corners, grid);
            static const uint8_t ENDS[][3] = {{0, 2, 0}, {1, 3, 2}, {0, 1, 3}, {2, 3, 1}};
            if (*way < 4) {
                const uint8_t *const its = ENDS[*way];
                const float level = kept(((Exact)corners[its[0]].y + corners[its[1]].y) * 0.5f * at<float>(TO_LEVELS));
                void *const piece = tell<void *>(TILE_AT, at<void *>(TILES), 2u, (uint32_t)x, (uint32_t)z, whole(kept(above(level))), (uint32_t)its[2]);
                if (piece) ride = of<uint8_t *>(RIDE_OF, piece);
                if (ride) gate = tell<int32_t>(GATE_OF, ride, from);
            }
        } else if (*is_ride && tile && tile[TILE_KIND] == 2) {
            void *const line = of<void *>(0x7291a0, of<void *>(0x52f2f0, tile));
            if (line) {
                ride = of<uint8_t *>(0x735fd0, line);
                gate = in<int32_t>(line, HIGH);
                if (ride && ask<uint8_t *>(ride, 0x68, gate) != from) ride = nullptr;
            }
        }
        if (!tile && !ride && from[TILE_KIND]) return false;
    }
    if (tile && tile[IS_SHUT]) return false;
    if (ride) {
        if (!(uint8_t)ask(ride, 0x38) || in(ride, IS_A_RIDE) != 2) return false;
        void *const gates = ride + GATE;
        if ((uint8_t)ask(gates, 0x3c) || (uint8_t)ask(gates, 0x5c) || gate < 0) return false;
        if (step->steps < 3 && !(uint8_t)is_sure && !(uint8_t)ask(ride, 0x70, gate, 0u)) return false;
    } else if (!tile && !*is_land) return false;
    if (grid && !(how != ON_LAND && (tile || ride)) && !is_met) {
        static const uint8_t JOINS[] = {2, 1, 8, 4};
        if (*way > 3 || !(in<uint8_t *>(grid, SQUARES)[(grid[ACROSS] * z + x) * SQUARE_SIZE + SQUARE_JOINS] & JOINS[*way])) return false;
    }
    if (!(uint8_t)is_any_way && tile && (uint8_t)(1u << ((*way ^ 1) & 31)) & tile[SHUT_WAYS]) return false;
    if (area != ANY_AREA && area_at(x, z) != area) return false;
    if (ride) {
        goes(ride, true);
        *way = (uint8_t)gate;
        return true;
    }
    if (tile) return goes(tile, false);
    if (!is_land_there(waters(), IS_FREE, 1)) return false;
    *is_ride = 0;
    return land();
}

// ---- 0xc06910 ----
// A letter of a font as it is on one of the font's pages: measured the first time, and drawn there when it isn't, in the place of one not used lately
// when there is no more room.
struct Glyph { float wide, high; uint16_t used, page; Rect at; uint32_t unknown1c[2]; };
struct GlyphFound { GlyphFound *next; uint8_t is_one, unknown5[3]; int32_t letter; int32_t *which; };
struct GlyphPages { void **all; int32_t many; };
struct Font {
    float scale;
    uint32_t unknown4[2];
    int32_t many, used;
    uint8_t *pages;
    int16_t weight, unknown1a;
    uint32_t flags;
    uint8_t *maker;
    int16_t is_slanted, is_underlined;
    char name[0x40];
    Glyph *glyphs;
    GlyphFound *found;
};
static_assert(sizeof(Glyph) == 0x24 && offsetof(Font, flags) == 0x1c && offsetof(Font, name) == 0x28 && offsetof(Font, glyphs) == 0x68 && offsetof(Glyph, at) == 0xc);
Glyph *__thiscall glyph_of(uint8_t *self, int32_t letter, Font *font, uint32_t is_measured) {
    g_repeats_zzzzzzzzzzi++;
    enum At : uint32_t { NOW = 0x664, LATELY = 0x666, FONT_LOST = 0x78 };
    enum Is : uint32_t { LOST = 1, BEGUN = 2 };
    enum : uint32_t { LOST_GLYPH = 0xbd51c0, MAKER_MADE = 0xca1b10, MAKER_ENDED = 0xca14f0, IS_MADE = 0x3c, FOUND_MANY = 0x500, PAGES_MANY = 0x30, PAGES = 0x34, PAGES_READY = 0xbe6730, PAGE_KEPT = 0xbe6780, PAGE_MADE = 0xbfacb0, MEASURED = 0xca1940, DRAWN = 0xca1530, RECT_PUT = 0xbe7450 };
    enum : uint32_t { EACH_BEGUN = 0x402b90, EACH_MADE = 0xddcf99, FOUND_BEGUN = 0xc05fe0, FOUND_ENDED = 0xc05a50, GLYPH_BEGUN = 0xbd5080, FIND = 0xc05aa0, ADD = 0xc05a80, NO_PAGE = 0xffff };
    const auto each_begun = [](void *all, uint32_t size, int32_t many) { ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))EACH_BEGUN)(all, size, many, GLYPH_BEGUN); };
    const auto page_made = [](uint32_t a, uint32_t wide, uint32_t high, uint32_t b, uint32_t kind) { return ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))PAGE_MADE)(a, wide, high, b, kind, 1); };
    const auto pages = [font]() -> GlyphPages * { return in<uint16_t>(font->pages, PAGES_MANY) ? *in<GlyphPages **>(font->pages, PAGES) : nullptr; };
    if (font->flags & LOST) return tell<Glyph *>(LOST_GLYPH, self, letter, font, is_measured);
    if (!(font->flags & BEGUN)) {
        if (!font->maker) {
            struct { uint32_t unknown; int32_t size; uint32_t none[2]; int32_t is_slanted, is_underlined, weight; uint32_t no_more; } looks;
            looks.size = whole(1.0f / (Exact)font->scale);
            looks.none[0] = looks.none[1] = looks.no_more = 0;
            looks.is_slanted = font->is_slanted, looks.is_underlined = font->is_underlined, looks.weight = font->weight;
            uint8_t *maker = nullptr;
            if (void *const room = memory(0x40)) {
                const Text name(wide_text(font->name));
                maker = tell<uint8_t *>(MAKER_MADE, room, &name.block, &looks);
                font->maker = maker;
            } else font->maker = nullptr;
            if (in(font->maker, IS_MADE) != 1) {
                if (font->maker) {
                    void *const maker = font->maker;
                    of(MAKER_ENDED, maker);
                    destroyed(maker);
                }
                font->maker = nullptr;
                font->flags |= LOST;
                return ask<Glyph *>(self, FONT_LOST, letter, font, is_measured);
            }
        }
        font->many = font->used = 0;
        uint32_t *const found = (uint32_t *)room_for_many(FOUND_MANY * sizeof(GlyphFound) + 4);
        if (found) {
            *found = FOUND_MANY;
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))EACH_MADE)(found + 1, sizeof(GlyphFound), FOUND_MANY, FOUND_BEGUN, FOUND_ENDED);
        }
        font->found = found ? (GlyphFound *)(found + 1) : nullptr;
        Glyph *const first = (Glyph *)room_for_many(sizeof(Glyph));
        if (first) each_begun(first, sizeof(Glyph), 1);
        font->glyphs = first;
        font->flags |= BEGUN;
        GlyphPages *const its = pages();
        struct { uint32_t wide, high, unknown, kind, unknown10[3]; } looks;
        ask(*(void **)its->all, 0x44, &looks);
        of(PAGES_READY, its);
        for (int32_t i = 0; i < (its->many > 1 ? its->many : 1); i++) {
            void *const page = page_made(2, looks.wide, looks.high, 1, looks.kind);
            tell(PAGE_KEPT, its, i, page);
            if (page) ask(page, 0x4c);
        }
    }
    GlyphFound &slot = font->found[letter % (int32_t)FOUND_MANY];
    int32_t *which = slot.letter == letter ? slot.which : slot.next ? tell<int32_t *>(FIND, slot.next, letter) : nullptr;
    const bool is_new = !which;
    if (is_new) {
        const int32_t many = font->many;
        Glyph *const before = font->glyphs;
        font->many = many + 1;
        Glyph *const all = (Glyph *)room_for_many((many + 1) * sizeof(Glyph));
        if (all) each_begun(all, sizeof(Glyph), many + 1);
        font->glyphs = all;
        for (int32_t i = 0; i < many; i++) {
            Glyph &to = font->glyphs[i], &from = before[i];
            in(&to, 0) = in(&from, 0), in(&to, 4) = in(&from, 4), to.used = from.used, to.page = from.page;
            tell(RECT_PUT, &to.at, &from.at);
            to.unknown1c[0] = from.unknown1c[0], to.unknown1c[1] = from.unknown1c[1];
        }
        freed(before);
        which = (int32_t *)memory(sizeof(int32_t));
        if (which) *which = many;
        GlyphFound *const found = (GlyphFound *)memory(sizeof(GlyphFound));
        if (found) found->next = nullptr, found->is_one = 1, found->letter = letter, found->which = which;
        if (slot.next) tell(ADD, slot.next, found);
        else slot.next = found;
    }
    Glyph *const glyph = &font->glyphs[*which];
    if (is_new) {
        uint32_t unknown[16];
        struct { uint32_t before, wide; int32_t high; uint32_t unknown[5]; } size;
        tell(MEASURED, font->maker, unknown, &size, letter);
        glyph->wide = kept((Exact)(size.wide + size.before) * font->scale);
        glyph->page = NO_PAGE;
        glyph->high = kept((Exact)size.high * font->scale);
    }
    if ((uint8_t)is_measured) return glyph;
    const auto now = [self] { return in<uint16_t>(self, NOW); };
    if (glyph->page != NO_PAGE) {
        glyph->used = now();
        return glyph;
    }
    const uint8_t *dots = nullptr;
    int32_t wide, high;
    uint32_t spaces[2];
    tell(DRAWN, font->maker, letter, &dots, &wide, &high, spaces, letter >> 8);
    const int32_t page_size = ask<int32_t>(*pages()->all, 0x34), pages_many = pages()->many;
    const int32_t square = whole(2.0f / (Exact)font->scale), across = page_size / square, each = across * across;
    int32_t at_square = font->used, page, x, y;
    Glyph *old = nullptr;
    if (at_square > each * 4)
        for (int32_t i = 0; i < font->many && !old; i++) {
            Glyph &its = font->glyphs[i];
            int32_t since = now() - its.used;
            if (since < 0) since += 0xffff;
            if (since > in<uint16_t>(self, LATELY) && its.page != NO_PAGE) old = &its;
        }
    if (old) {
        page = (int16_t)old->page;
        x = whole((Exact)page_size * old->at.left + 0.5f), y = whole((Exact)page_size * old->at.top + 0.5f);
        at_square = (y / square * across + page * each) + x / square;
        old->page = NO_PAGE;
    } else {
        page = at_square / each;
        x = at_square % across * square, y = (at_square - page * each) / across * square;
        if (page >= pages_many) {
            void *const like = *pages()->all;
            const uint32_t kind = ask(like, 0x30), b = ask(like, 0x3c), high_too = ask(like, 0x38), its_wide = ask(like, 0x34);
            void *const made = page_made(ask(like, 0x40), its_wide, high_too, b, kind);
            tell(PAGE_KEPT, pages(), page, made);
            if (made) ask(made, 0x4c);
        }
    }
    const struct { int32_t left, top, right, bottom; } place = {x, y, wide + x, high + y};
    void *const sheet = pages()->all[page];
    if (wide && high) {
        struct { uint32_t row; uint32_t *dots; } open;
        ask(sheet, 0x18, &open, 0u, &place, 2u);
        for (int32_t row = 0; row < high; row++)
            for (int32_t i = 0; i < wide; i++) open.dots[open.row * row / 4 + i] = (uint32_t)dots[((high - row - 1) * wide + i) * 4] << 24 | 0xffffff;
        ask(sheet, 0x1c);
    }
    freed((void *)dots);
    glyph->unknown1c[0] = spaces[0], glyph->unknown1c[1] = spaces[1];
    glyph->used = now();
    glyph->page = (uint16_t)page;
    const Exact size = page_size;
    const Rect there = {kept(place.left / size), kept(place.top / size), kept(place.right / size), kept(place.bottom / size)};
    tell(RECT_PUT, &glyph->at, &there);
    if (font->used < at_square + 1) font->used = at_square + 1;
    return glyph;
}

// ---- 0x41a090 ----
// The lights along the edges of some squares of the land strung anew: the strings through them cut there, or done away with, and then strung along what
// the edges are now.
struct Spot3 { float x, y, z; uint32_t unknown; };
struct LightString;
struct StringNode { StringNode *next, *before; LightString *its; };
struct LightString {
    StringNode as_one;
    int32_t many;
    const uint32_t *edges;
    uint32_t unknown14;
    Spot3 *places;
    uint32_t unknown1c[4], kind, unknown30[2];
    int32_t last_row, first_row, last_column, first_column;
};
struct StringKind { uint32_t kind, shared[3]; StringNode first, end; };
static_assert(offsetof(LightString, kind) == 0x2c && offsetof(LightString, last_row) == 0x38 && offsetof(StringKind, first) == 0x10 && sizeof(StringKind) == 0x28);
void added_last(StringNode &end, StringNode *its) {
    StringNode *const before = end.before;
    its->next = before->next;
    before->next->before = its;
    its->before = before;
    before->next = its;
}
void taken_out(StringNode *its) {
    its->next->before = its->before;
    its->before->next = its->next;
    its->next = its->before = nullptr;
}
void __thiscall lights_strung_anew(uint8_t *self, int32_t from_column, int32_t to_column, int32_t from_row, int32_t to_row, uint32_t) {
    g_repeats_zzzzzzzzzzi++;
    enum At : uint32_t { STRINGS = 0x20, STRINGS_END = 0x2c, LAND_IT_IS_ON = 0x50 };
    enum : uint32_t { STRING_ENDED = 0x4188f0, STRING_MADE = 0x417d70, EDGE_ADDED = 0x417e40, KIND_ENDED = 0x419410, TABLE_MADE = 0xbe79b0, TABLE_ENDED = 0xbe88b0, FIND = 0xbe82b0, PUT = 0xbe8230, TIDIED = 0xbe83b0, FIRST_KIND = 0xbe8400 };
    enum : uint32_t { BY_KIND = 0x417640, BY_PLACE = 0x416ea0, CORNERS_OF = 0x2c, LEVEL_EDGES = 0x419bb0, EDGES_ACROSS = 0x419d90, EDGES_ALONG = 0x419f10, STRUNG = 0x4189a0 };
    to_column++, to_row++;
    const auto string_gone = [](LightString *its) {
        if (!its) return;
        of(STRING_ENDED, its);
        destroyed(its);
    };
    StringNode cut, cut_end = {nullptr, &cut, nullptr};
    cut = {&cut_end, nullptr, nullptr};
    StringNode &strings_end = in<StringNode>(self, STRINGS_END);
    for (StringNode *one = in<StringNode *>(self, STRINGS); one && one->next;) {
        StringNode *const next = one->next->next ? one->next : nullptr;
        const LightString &its = *one->its;
        if (to_row > its.last_row && from_row < its.first_row && to_column > its.last_column && from_column < its.first_column) {
            taken_out(one);
            if (from_row <= its.last_row && to_row >= its.first_row && from_column <= its.last_column && to_column >= its.first_column) string_gone(one->its);
            else added_last(cut_end, one);
        }
        one = next;
    }
    uint32_t kinds[3];
    tell(TABLE_MADE, kinds, (uint32_t)BY_KIND, 0u);
    while (cut.next->next) {
        StringNode *const one = cut.next;
        taken_out(one);
        const LightString &its = *one->its;
        // what is left of it from one edge to another
        const auto left = [&](int32_t from, int32_t to) {
            if (from >= to) return;
            LightString *const part = (LightString *)made_new(0x48, STRING_MADE, its.kind);
            StringKind *kind = tell<StringKind *>(FIND, kinds, &part->kind);
            if (!kind) {
                kind = (StringKind *)memory(sizeof(StringKind));
                if (kind) {
                    kind->kind = part->kind;
                    tell(TABLE_MADE, kind->shared, (uint32_t)BY_PLACE, 0u);
                    kind->first = {&kind->end, nullptr, nullptr};
                    kind->end = {nullptr, &kind->first, nullptr};
                }
                tell(PUT, kinds, kind, kind);
            }
            for (int32_t i = from; i < to; i++) {
                tell(EDGE_ADDED, part, its.edges[i]);
                *(Bits *)&part->places[part->many - 1] = *(const Bits *)&its.places[i];
            }
            tell(EDGE_ADDED, part, its.edges[to]);
            added_last(kind->end, &part->as_one);
        };
        int32_t last = -1;
        for (int32_t i = 0; i < its.many; i++) {
            const uint32_t edge = its.edges[i];
            const int32_t kind = (int32_t)edge >> 16, column = edge & 0xff, row = edge >> 8 & 0xff;
            if (kind < 1 || kind > 8) continue;
            const bool is_past_column = kind == 6 || kind == 7, is_past_row = kind == 6 || kind == 8;   // (on the far side of its square)
            if (from_column > column || to_column + is_past_column <= column || from_row > row || to_row + is_past_row <= row) continue;
            left(last + 1, i - 1);
            last = i;
        }
        if (last == -1) added_last(strings_end, one);
        else {
            left(last + 1, its.many - 1);
            string_gone(one->its);
        }
    }
    const auto land = [self]() -> uint8_t * {
        void *const its = in<void *>(self, LAND_IT_IS_ON);
        if (!its) return nullptr;
        made_known(its);
        return in<uint8_t *>(its, ITS_GRID);
    };
    const int32_t along = land()[ALONG], across = land()[ACROSS];
    const auto with_corners = [&](int32_t column, int32_t row, const auto &done) {
        Corner corners[4];
        ask(land(), CORNERS_OF, corners, column, row);
        done([&](uint32_t edges) { tell(edges, self, corners, column, row, kinds); });
    };
    for (int32_t row = from_row; row < to_row; row++)
        for (int32_t column = from_column; column < to_column; column++)
            with_corners(column, row, [](const auto &strung) { strung(LEVEL_EDGES), strung(EDGES_ACROSS), strung(EDGES_ALONG); });
    if (to_row < along) for (int32_t column = from_column; column < to_column; column++) with_corners(column, to_row, [](const auto &strung) { strung(EDGES_ACROSS); });
    if (to_column < across) for (int32_t row = from_row; row < to_row; row++) with_corners(to_column, row, [](const auto &strung) { strung(EDGES_ALONG); });
    tell(TIDIED, kinds, self);
    while (void *const kind = of<void *>(FIRST_KIND, kinds)) {
        tell(PUT, kinds, kind, 0u);
        of(KIND_ENDED, kind);
        destroyed(kind);
    }
    of(STRUNG, self);
    of(TABLE_ENDED, kinds);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x725150[] = {0x83, 0xec, 0x3c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x89, 0x7c, 0x24, 0x14, 0xe8};
REWRITE("RepeatsZZZZZZZZZZI::PathsDrawn", 0x725150, first_0x725150, (&paths_drawn), &g_repeats_zzzzzzzzzzi);
static const uint8_t first_0xc40730[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xeb, 0x15, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZI::HeadRead", 0xc40730, first_0xc40730, (&head_read), &g_repeats_zzzzzzzzzzi);
static const uint8_t first_0x7e55d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZZI::WayGoesOn", 0x7e55d0, first_0x7e55d0, (&way_goes_on), &g_repeats_zzzzzzzzzzi);
static const uint8_t first_0xc06910[] = {0x6a, 0xff, 0x68, 0x55, 0xee, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZI::GlyphOf", 0xc06910, first_0xc06910, (&glyph_of), &g_repeats_zzzzzzzzzzi);
static const uint8_t first_0x41a090[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x14, 0x65, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZI::LightsStrungAnew", 0x41a090, first_0x41a090, (&lights_strung_anew), &g_repeats_zzzzzzzzzzi);
