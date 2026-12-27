// The way there is from one place to another, and what stands over a square of the land. For the repeats_*.cpp files from
// repeats_zzzzzzj.cpp on.
#pragma once
#include "whereabouts.h"

namespace {
void *map_kept() {   // (none when there is no memory)
    if (!at(MAP)) {
        void *const made = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
        at<void *>(MAP) = made;
        made_known(made);
    }
    return at<void *>(MAP);
}
struct Way {
    uint8_t words[0xc];
    Way() { of(0x7e50e0, this); }
    Way(const Way &) = delete;
    ~Way() { of(0x7e5100, this); }
    int32_t length() const { return *(const int16_t *)(words + 6); }
};
struct Cell { uint8_t x, z; };
struct Ends {   // from a square of a path, or from a tile of the land where there is none
    union { const void *square; Cell cell; };
    const void *to;
    uint8_t is_cell, none, all, unused;
    uint16_t any_of, unused12;
    uint32_t unknown[2];
};
static_assert(sizeof(Ends) == 0x18);
class Near {   // what is so near to a place, and how far by the ways that there are
    void *map;
    const void *square;
    Cell here, least, most;

  public:
    enum : int32_t { FARTHEST = 99999999, TOO_FAR };
    Near(const Place *from, float reach) : here{} {
        uint8_t *const grid = grid_there();
        map = map_kept();
        const auto cell_at = [grid](float x, float z) {
            Cell its;
            tell(0x8bcc90, grid, x, z, &its.x, &its.z);
            return its;
        };
        square = tell<void *>(0x71b370, map, from, 0u);
        if (!square) here = cell_at(from->x, from->z);
        least = cell_at(kept((Exact)from->x - reach), kept((Exact)from->z - reach));
        most = cell_at(kept((Exact)from->x + reach), kept((Exact)from->z + reach));
    }
    const void *square_at(const void *place, void *where) const {   // none when it is too far off, or not in the area
        enum : uint32_t { X = 0x88, Z = 0x89 };
        const uint8_t *const its = tell<const uint8_t *>(0x71b370, map, place, 0u);
        if (!its) return nullptr;
        const uint8_t x = its[X], z = its[Z];
        if (x < least.x || x > most.x || z < least.z || z > most.z) return nullptr;
        return where && !tell<uint8_t>(0x7ae680, where, (uint32_t)x, (uint32_t)z) ? nullptr : its;
    }
    int32_t far_to(const void *its_square, uint32_t how, float a, float b) const {
        enum : uint32_t { WAYS = 0x1309e20 };
        const Way way;
        Ends ends = {{square}, its_square, 0, 0, 0xff, 0, 0xffff, 0, {}};
        if (!square) ends.cell = here, ends.is_cell = 2;
        if (!at(WAYS)) {
            void *const room = memory(0x10);
            void *const made = room ? of<void *>(0x7e6ea0, room) : nullptr;
            at<void *>(WAYS) = made;
        }
        return tell<uint8_t>(0x7e8ca0, at<void *>(WAYS), &ends, &way, how, a, b) ? way.length() : (int32_t)TOO_FAR;
    }
};

struct Overhead {   // the lowest thing over a square, of the kinds that are asked for
    enum : uint32_t { ROOM = 0x80, AS_HIGH = 0x477de800 };
    static constexpr float HIGHEST = 65000;
    uint32_t table, unknown04[9];
    uint8_t room[ROOM * 4];
    int32_t x, z;
    float lowest;
    uint8_t is_found;
    Overhead() {}
    Overhead(const Overhead &) = delete;
    ~Overhead() { of(0x4882d0, this); }
    void looked_for(const Place &least, const Place &most) { tell(0x48c5d0, looker(), &least, &most, this); }
};
static_assert(sizeof(Overhead) == 0x238);
}   // namespace
