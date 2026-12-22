// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): lists read from the numbered
// files there are.
#include "streams.h"
#include <new>

namespace {

volatile long g_near_twins_h;

struct ReadList { int32_t room; void **items; int32_t count; };
struct StreamCopy {
    uint32_t words[kStreamSize / 4];
    explicit StreamCopy(const Stream &of) { call<void, const Stream *>(0xbd9c10, this, &of); }
    StreamCopy(const StreamCopy &) = delete;
    ~StreamCopy() { call<void>(0xbd99e0, this); }
};
bool is_there(const char *path) {
    void *const p = memory(0x10);
    const Text file(p ? call<TextBlock *, const char *>(0xbcfb10, p, path) : nullptr);
    return call<uint8_t>(0xbdac20, (void *)&file);
}
void *read_from(const char *path, uint32_t maker) {
    hold_files();
    alignas(StreamCopy) uint8_t room[sizeof(StreamCopy)];
    StreamCopy *file;
    {
        const NamedFileStream named(path, *(const Stream *)0x1303cfc);
        file = new (room) StreamCopy(named.stream());
    }
    let_files_go();
    void *const p = memory(0x58);
    void *const made = p ? call<void *, const StreamCopy *>(maker, p, file) : nullptr;
    file->~StreamCopy();
    return made;
}
// seven of them, NAMED by their numbers from FIRST on; the list itself kept at KEPT_AT, if anywhere
template <int FIRST, uint32_t NAMED, uint32_t MAKER, uint32_t KEPT_AT> ReadList *__thiscall list_read(ReadList *self) {
    g_near_twins_h++;
    self->items = nullptr, self->count = 0;
    if (KEPT_AT) *(ReadList *volatile *)KEPT_AT = self;
    self->room = 7;
    self->items = ((void **(__cdecl *)(uint32_t))0xbcdfd0)(7 * sizeof(void *));
    for (int32_t i = FIRST; i < self->room; i++) {
        char path[0x100];
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(path, name_at(NAMED), i);
        if (!is_there(path)) {
            self->items[i] = nullptr;
            continue;
        }
        void *const made = read_from(path, MAKER);
        self->items[i] = made;
        self->count++;
    }
    if (FIRST) self->items[0] = nullptr;
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x757b40[] = {0x6a, 0xff, 0x68, 0x4d, 0x02, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsH::ListRead757B40", 0x757b40, first_0x757b40, (&list_read<0, 0xf6c534, 0x7577e0, 0x1306530>), &g_near_twins_h);
static const uint8_t first_0x7fa7f0[] = {0x6a, 0xff, 0x68, 0xdd, 0xb0, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsH::ListRead7FA7F0", 0x7fa7f0, first_0x7fa7f0, (&list_read<1, 0xf7511c, 0x7fa670, 0>), &g_near_twins_h);
