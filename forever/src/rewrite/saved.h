// What a park is read back from: a part of the file at a time, whatever is in that part copied here, the rest asked for.
#pragma once
#include "made_and_ended.h"
#include <stddef.h>
#include <string.h>

namespace {
struct Saved {
    uint32_t unknown;
    int32_t at, first, end;
    uint32_t more;
    uint8_t held[1];
    void read(void *to, int32_t size) {
        if (at >= first && at + size <= end) {
            memcpy(to, held + (at - first), size);
            at += size;
        } else tell(0x809210, this, to, size);
    }
    template <class T> T next() {
        T its;
        read(&its, sizeof(its));
        return its;
    }
};
static_assert(offsetof(Saved, held) == 0x14);
}   // namespace
