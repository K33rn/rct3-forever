// What lies under the pointer: the ray from the camera through it, the tile of the land it meets and what stands over that tile. For the
// repeats_*.cpp files that hold something over the park.
#pragma once
#include "ways_there.h"

namespace {
struct Ray { float x, y, z; uint32_t none = NO_NUMBER; };
struct Pointed {   // from the camera through the pointer
    uint8_t *grid;
    Ray from, way;
    explicit Pointed(const float *pointer) {
        uint8_t *const camera = camera_now();
        grid = grid_there();
        void *const page = at<void *>(PAGE);
        const float tall = kept(high(page)), broad = kept(wide(page));
        const float y = kept((Exact)kept((Exact)pointer[1] + pointer[1] - tall) / tall), x = kept(((Exact)pointer[0] + pointer[0] - broad) / broad);
        tell(0xcd79c0, camera, x, y, &from, &way);
    }
};
struct Tile {   // the square of the land under a place
    uint8_t column, row;
    Tile() {}
    Tile(uint8_t *grid, float x, float z) { tell(0x8bcc90, grid, x, z, &column, &row); }
    bool is_free(uint8_t *grid) const {
        enum : uint32_t { SQUARES = 0x24, FLAGS = 0x12, MAY_BE_BUILT = 2 };
        return in<uint8_t *>(grid, SQUARES)[(row * grid[ACROSS] + column) * 0x18 + FLAGS] & MAY_BE_BUILT;
    }
    int32_t path() const {   // (-1 for none, and out of the park)
        uint8_t *const park = called<uint8_t *>(0x491140);
        const int32_t across = in<int32_t>(park, 0x64);
        return column >= across || row >= in<int32_t>(park, 0x68) ? -1 : in<int32_t *>(park, 0x6c)[(across * row + column) * 6];
    }
};
struct Room {   // over a tile, half a step in from its sides
    Place least, most;
    Room(const uint8_t *grid, const Tile &tile, float y, float high) {
        const Exact INWARD = 0.5f;
        const auto number = [grid](uint32_t which) { return *(const float *)(grid + which); };
        least = {kept((Exact)tile.column * number(WIDE) + number(LEFT) + INWARD), y, kept((Exact)tile.row * number(DEEP) + number(FRONT) + INWARD)};
        most = {kept((Exact)(tile.column + 1) * number(WIDE) + number(LEFT) - INWARD), kept((Exact)y + high), kept((Exact)(tile.row + 1) * number(DEEP) + number(FRONT) - INWARD)};
    }
};
struct Standing {   // what stands on a square between two heights
    uint32_t words[0xf];
    uint8_t is_found, unknown[3];
    Standing(const Tile &tile, const Room &room) {
        tell(0x7b03e0, this, (uint32_t)tile.column, (uint32_t)tile.row, room.least.y, room.most.y);
        tell(0x48c5d0, looker(), &room.least, &room.most, this);
    }
    Standing(const Standing &) = delete;
    ~Standing() { of(0x4882d0, this); }
};
}   // namespace
