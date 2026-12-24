// A place in one of the game's pools (or beside it), as what guests do there is given it.
#pragma once
#include "repeats.h"

namespace {
struct Where {
    uint32_t table, reference[7];
    uint8_t is_shallow, side;
    enum Unmade { UNMADE };
    explicit Where(Unmade) {}   // (made by whoever has it)
    Where() { of(0xac67c0, this); }
    template <class P> explicit Where(const P &at) { tell(0xac6870, this, &at); }
    Where(const Where &) = delete;
    ~Where() {
        table = 0xf70de0;
        of(0x40f730, reference);
    }
    uint8_t *section() const { return of<uint8_t *>(0xac5fa0, this); }
    bool is_water() const { return of<uint8_t>(0xac5f40, this) != 0; }
};
static_assert(sizeof(Where) == 0x24);
}   // namespace
