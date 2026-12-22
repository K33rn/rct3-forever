// The arrays of objects resized (forever/src/rewrite/item_arrays.cpp, its kinds in item_arrays.inc). The array is at arena 0x100
// ({items, count}; a list {used, room, growth, items}), the one copied at 0x140; items at 0x3000 and 0x4000 with their count in
// front, full of noise. Making items is stood in for: every new item is filled with noise, its shared texts one of four
// (0x1800..., held once or more, at times the very text it is given next) and its references joined to one of three handles.
#if EQUIV_PART == 1
struct IaStep { char kind; uint32_t at, many, function; void *stand_in; };
struct IaKind { char what; uint32_t at, size, header, ctor, dtor, maker, by; std::vector<IaStep> steps; };
static uint32_t ia_at(const void *p) { return (uint32_t)((uintptr_t)p - (uintptr_t)arena<void>(0)); }
template <uint32_t AT> static void *__thiscall ia_part(uint32_t *to, const uint32_t *from) {
    dev_note(AT, ia_at(to)), dev_note(AT, ia_at(from)), dev_note(AT, from[0]);
    to[0] = from[0] + 7;
    return to;
}
#define WORDS(at, many) IaStep{'w', at, many, 0, nullptr}
#define BYTES(at, many) IaStep{'b', at, many, 0, nullptr}
#define PART(at, function) IaStep{'p', at, 0, function, (void *)&ia_part<function>}
#define SHARED_TEXT(at) IaStep{'t', at, 0, 0, nullptr}
#define REFERENCE(at) IaStep{'r', at, 0, 0, nullptr}
#define ITEM_SET(at, size, header, ctor, dtor, maker, by, first, ...) IaKind{'s', at, size, header, ctor, dtor, maker, by, {__VA_ARGS__}},
#define ITEM_LIST(at, size, header, ctor, dtor, maker, by, first, ...) IaKind{'l', at, size, header, ctor, dtor, maker, by, {__VA_ARGS__}},
#define ITEM_COPY(at, size, header, ctor, dtor, maker, by, first, ...) IaKind{'c', at, size, header, ctor, dtor, maker, by, {__VA_ARGS__}},
#define ITEM_MAKE(at, size, header, ctor, dtor, maker, by, first) IaKind{'m', at, size, header, ctor, dtor, maker, by, {}},
static const std::vector<IaKind> &ia_kinds() {
    static const std::vector<IaKind> kinds = {
#include "../../../forever/src/rewrite/item_arrays.inc"
    };
    return kinds;
}
#undef WORDS
#undef BYTES
#undef PART
#undef SHARED_TEXT
#undef REFERENCE
#undef ITEM_SET
#undef ITEM_LIST
#undef ITEM_COPY
#undef ITEM_MAKE
static const IaKind *g_ia_kind;
static void __thiscall ia_told(uint32_t *reference) { dev_note(0x70, ia_at(reference)), dev_note(0x70, ia_at((void *)(uintptr_t)reference[1])); }
template <int SLOT> static void __thiscall ia_destroyed(void *items, uint32_t flags) { dev_note(0x71 + SLOT, ia_at(items)), dev_note(0x71 + SLOT, flags); }
static uint32_t *ia_text() { return arena<uint32_t>(0x1800 + dev_next() % 4 * 0x20); }
// one item: noise, then what its fields must be
static void ia_fill(uint8_t *item) {
    for (uint32_t k = 0; k < g_ia_kind->size / 4; k++) ((uint32_t *)item)[k] = dev_next();
    for (const IaStep &s : g_ia_kind->steps) {
        if (s.kind == 't') *(uint32_t **)(item + s.at) = ia_text();
        if (s.kind == 'r') {
            uint8_t *const handle = arena<uint8_t>(0x1900 + dev_next() % 3 * 0x40);
            uint32_t *const r = (uint32_t *)(item + s.at), **const first = *(uint32_t ***)(handle + 0x20);
            r[0] = (uint32_t)(uintptr_t)arena<void>(0x1a80), r[1] = (uint32_t)(uintptr_t)handle, r[4] = (uint32_t)(uintptr_t)r;
            r[2] = (uint32_t)(uintptr_t)first[0], r[3] = (uint32_t)(uintptr_t)first;
            first[0][1] = (uint32_t)(uintptr_t)(r + 2), first[0] = r + 2;
        }
    }
    if (g_ia_kind->by) *(void **)item = arena<void>(0x1a90);
}
template <uint32_t AT> static void __stdcall ia_make(uint8_t *items, uint32_t size, int32_t count, uint32_t ctor, uint32_t dtor) {
    dev_note(AT, ia_at(items)), dev_note(AT, size), dev_note(AT, (uint32_t)count), dev_note(AT, ctor), dev_note(AT, dtor);
    for (int32_t i = 0; i < count; i++) ia_fill(items + i * size);
}
#else
    {
        auto ia_set_up = [=](Rng &r) {
            fresh(r);
            const IaKind &kind = *g_ia_kind;
            arena<uint32_t>(0x20)[0] = arena<uint32_t>(0x24)[0] = 0, arena<uint32_t>(0x28)[0] = r.next();
            *arena<uint32_t>(ALLOC_NEXT) = 0x5000;
            for (uint32_t k = 0; k < 0xc00; k++) arena<uint32_t>(0x5000)[k] = r.next();
            for (int k = 0; k < 4; k++) {
                uint32_t *const text = arena<uint32_t>(0x1800 + k * 0x20);
                text[0] = (uint32_t)r.range(1, 3), text[1] = r.next(), text[2] = r.next(), text[3] = r.next();
            }
            for (int k = 0; k < 3; k++) {
                uint8_t *const handle = arena<uint8_t>(0x1900 + k * 0x40);
                uint32_t *const first = arena<uint32_t>(0x19c0 + k * 0x20);
                for (int j = 0; j < 0x10; j++) ((uint32_t *)handle)[j] = r.next();
                first[0] = first[1] = *(uint32_t *)(handle + 0x20) = (uint32_t)(uintptr_t)first;
            }
            arena<void *>(0x1a80)[0] = (void *)ia_told;
            arena<void *>(0x1a90)[0] = (void *)&ia_destroyed<0>, arena<void *>(0x1a90)[1] = (void *)&ia_destroyed<1>;
            const bool some = r.range(0, 4) != 0;
            const int32_t count = r.range(0, 5);
            uint8_t *blocks[2] = {arena<uint8_t>(0x3000), arena<uint8_t>(0x4000)};
            int32_t counts[2] = {some ? count : 0, r.range(0, 5)};
            for (int b = 0; b < 2; b++) {
                for (int k = 0; k < 4; k++) ((uint32_t *)blocks[b])[k] = r.next();
                *(int32_t *)blocks[b] = counts[b];
                for (int i = 0; i < counts[b]; i++) ia_fill(blocks[b] + kind.header + i * kind.size);
                if (!counts[b] && kind.by) *(void **)(blocks[b] + kind.header) = arena<void>(0x1a90);
            }
            uint8_t *const items = some ? blocks[0] + kind.header : nullptr;
            const int32_t wanted = r.range(0, 5) ? r.range(0, 6) : counts[0];
            if (kind.what == 'l') {
                // (its room is what its block holds, some of it used)
                arena<int32_t>(0x100)[0] = r.range(0, counts[0]), arena<int32_t>(0x100)[1] = counts[0], arena<uint8_t *>(0x100)[3] = items;
            } else {
                arena<uint8_t *>(0x100)[0] = items, arena<int32_t>(0x100)[1] = counts[0];
            }
            arena<uint8_t *>(0x140)[0] = blocks[1] + kind.header, arena<int32_t>(0x140)[1] = counts[1];
            arena<uint32_t>(0x60)[0] = kind.what == 'c' ? (uint32_t)(uintptr_t)arena<void>(0x140) : (uint32_t)wanted;
        };
        auto ia_call = [](void *fn) {
            const uint32_t got = ((uint32_t(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0]);
            return Result{got};
        };
        for (uint32_t at : {0x53a080u, 0xcbe1d0u, 0x9c7130u, 0x455df0u}) {   // (one test for each of the four functions, run on all its copies)
            Test t1{at, ia_set_up, ia_call};
            t1.iterations = 300;
            t1.prepare = [](const rewrite::Entry *e) {
                for (const IaKind &k : ia_kinds()) if (k.at == e->at) g_ia_kind = &k;
                std::vector<std::pair<uint32_t, void *>> stubs = {{0xddcf99, (void *)&ia_make<0xddcf99>}, {0xddeecb, (void *)&ia_make<0xddeecb>}};
                for (const IaStep &s : g_ia_kind->steps)
                    if (s.kind == 'p' && std::none_of(stubs.begin(), stubs.end(), [&s](const std::pair<uint32_t, void *> &o) { return o.first == s.function; }))
                        stubs.push_back({s.function, s.stand_in});
                stubs_for_now(stubs);
            };
            t1.finish = [](const rewrite::Entry *) { unstub_many(); };
            quick(t1);
        }
    }
#endif
