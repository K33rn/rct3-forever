// The animations of a course of golf, found by name in a file of the game's: ways to walk or for the ball to go.
#pragma once
#include "repeats.h"

namespace {
struct Path {   // the way an animation goes: places along it
    struct Place { uint32_t x, y, z; };   // (floats, only handed on here)
    uint32_t count;
    const struct Point { Place place; uint32_t rest[6]; } *points;
    const Place &first() const { return points[0].place; }
    const Place &last() const { return points[count - 1].place; }
};
struct Animation {   // one of a file's, by name
    uint32_t reference[2];
    const Path *path;
    uint32_t rest[4];
    Animation(const Block &name, const uint32_t *file) {
        const Bytes whole(name);
        tell(0x4e6490, (void *)this, &whole.block, file, 1u);
    }
    Animation(const Animation &) = delete;
    ~Animation() { tell(0xbd1880, (void *)this); }
    bool there() const { return tell<uint8_t>(0xbd1420, (void *)this, 0u); }
};
struct OpenFile {
    uint32_t room[13];
    explicit OpenFile(const Block &path) {
        const Bytes where(path);
        tell(0x496610, singleton(0x496040), (uint32_t *)room, &where.block);
    }
    ~OpenFile() { tell(0xbd99e0, (uint32_t *)room); }
};
inline void first_part_only(Block &name) {   // (of a piece's name, up to its colon)
    const int32_t end = tell<int32_t>(0xbcef20, &name, (uint32_t)':', -1);
    if (end == -1) return;
    Text start;
    text_shared(name, *part_of_text(name, &start.block, 0, end));
}
}   // namespace
