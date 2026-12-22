// Arrays of objects whose copying the compiler wrote out in place, one function for each kind of item (item_arrays.inc says
// what copying one takes). An array is {items, count}, the count also kept in front of the items; a list is
// {how many are used, room, growth, items}. Checked by tools/equiv/tests/item_arrays.inc.
#include "game_text.h"
#include "wave.h"

namespace {
enum StepKind : uint8_t { kWords, kBytes, kPart, kText, kReference };
struct Step {
    StepKind kind;
    uint8_t many;
    uint16_t at;
    uint32_t function;
};
struct ItemKind {
    uint32_t size, header, constructor, destructor, maker, destroyed_by;
    const Step *steps;
    uint32_t step_count;
};

// a reference pointed at what another one points at: out of its old object's list of references, into the new one's
void refer_to_same(uint8_t *to, const uint8_t *from) {
    uint8_t *const old_handle = *(uint8_t **)(to + 4);
    Node *const place = (Node *)(to + 8);
    unlink(place);
    ((void(__thiscall *)(void *, uint32_t))0x8055c0)(old_handle, 0);
    uint8_t *const handle = *(uint8_t *const *)(from + 4);
    ++*(int32_t *)(handle + 8);
    *(uint8_t **)(to + 4) = handle;
    Node *const first = *(Node **)(handle + 0x20);
    place->next = first->next;
    first->next->prev = place;
    place->prev = first;
    first->next = place;
    (**(void(__thiscall ***)(void *))to)(to);   // (told that it points at something else)
}

void copy_item(uint8_t *to, const uint8_t *from, const ItemKind &kind) {
    for (const Step *s = kind.steps; s != kind.steps + kind.step_count; s++) {
        uint8_t *const part = to + s->at;
        const uint8_t *const old = from + s->at;
        switch (s->kind) {
        case kWords:
            for (int i = 0; i < s->many; i++) ((uint32_t *)part)[i] = ((const uint32_t *)old)[i];
            break;
        case kBytes:
            for (int i = 0; i < s->many; i++) part[i] = old[i];
            break;
        case kPart: ((void(__thiscall *)(void *, const void *))(uintptr_t)s->function)(part, old); break;
        case kText: {
            TextBlock *&held = *(TextBlock **)part;
            TextBlock *const wanted = *(TextBlock *const *)old;
            if (held == wanted) break;
            let_go(held);
            held = wanted;
            wanted->holders++;
            break;
        }
        case kReference: refer_to_same(part, old); break;
        }
    }
}

// n new items (none without memory for them)
uint8_t *make_items(int32_t n, const ItemKind &kind) {
    uint8_t *const block = (uint8_t *)memory_alloc_aligned((uint32_t)n * kind.size + kind.header);
    if (!block) return nullptr;
    *(int32_t *)block = n;
    ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t, uint32_t))(uintptr_t)kind.maker)(block + kind.header, kind.size, n, kind.constructor, kind.destructor);
    return block + kind.header;
}

void destroy_items(uint8_t *items, const ItemKind &kind) {
    uint8_t *const block = items - kind.header;
    const int32_t count = *(int32_t *)block;
    if (kind.destroyed_by && count) {   // (all of them, and their memory)
        (*(void(__thiscall ***)(void *, uint32_t))items)[kind.destroyed_by - 1](items, 3);
        return;
    }
    if (!kind.destroyed_by) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0xddcf39)(items, kind.size, count, kind.destructor);
    memory_free_aligned(block);
}

struct ItemArray {
    uint8_t *items;
    int32_t count;
};
struct ItemList {
    uint32_t used, room, growth;
    uint8_t *items;
};

volatile long g_item_arrays;
// the count set to n, keeping the items there is still room for; gives n
int32_t set_count(ItemArray *array, int32_t n, const ItemKind &kind) {
    g_item_arrays++;
    if (n == array->count) return n;
    uint8_t *items = nullptr;
    if (n) {
        items = make_items(n, kind);
        const int32_t kept = n > array->count ? array->count : n;
        for (int32_t i = 0; i < kept; i++) copy_item(items + i * kind.size, array->items + i * kind.size, kind);
    }
    if (array->items) destroy_items(array->items, kind);
    array->items = items;
    array->count = n;
    return n;
}
// a list's room set to n, keeping the used items there is still room for; gives how many those are
uint32_t set_room(ItemList *list, uint32_t n, const ItemKind &kind) {
    g_item_arrays++;
    if (n == list->room) return n;
    uint8_t *const items = n ? make_items((int32_t)n, kind) : nullptr;
    const uint32_t kept = list->used > n ? n : list->used;
    for (uint32_t i = 0; i < kept; i++) copy_item(items + i * kind.size, list->items + i * kind.size, kind);
    if (list->items) destroy_items(list->items, kind);
    list->used = kept;
    list->room = n;
    list->items = items;
    return kept;
}
// n new items in place of whatever there was; gives n
int32_t make_anew(ItemArray *array, int32_t n, const ItemKind &kind) {
    g_item_arrays++;
    if (array->items) {
        destroy_items(array->items, kind);
        array->items = nullptr;
    }
    if (n) array->items = make_items(n, kind);
    array->count = n;
    return n;
}
// made the same as another array; gives this one
ItemArray *copy_array(ItemArray *array, const ItemArray *from, const ItemKind &kind) {
    g_item_arrays++;
    if (array->items) destroy_items(array->items, kind);
    array->count = from->count;
    array->items = make_items(from->count, kind);
    for (int32_t i = 0; i < array->count; i++) copy_item(array->items + i * kind.size, from->items + i * kind.size, kind);
    return array;
}

template <const ItemKind &KIND> int32_t __thiscall set_count_of(ItemArray *array, int32_t n) { return set_count(array, n, KIND); }
template <const ItemKind &KIND> uint32_t __thiscall set_room_of(ItemList *list, uint32_t n) { return set_room(list, n, KIND); }
template <const ItemKind &KIND> int32_t __thiscall make_anew_of(ItemArray *array, int32_t n) { return make_anew(array, n, KIND); }
template <const ItemKind &KIND> ItemArray *__thiscall copy_array_of(ItemArray *array, const ItemArray *from) { return copy_array(array, from, KIND); }

#define WORDS(at, many) {kWords, many, at, 0}
#define BYTES(at, many) {kBytes, many, at, 0}
#define PART(at, function) {kPart, 0, at, function}
#define SHARED_TEXT(at) {kText, 0, at, 0}
#define REFERENCE(at) {kReference, 0, at, 0}
#define LISTED(...) __VA_ARGS__
#define ITEM_KIND(at, size, header, ctor, dtor, maker, by, first, steps, count) \
    constexpr ItemKind REWRITE_CAT(kind_, at) = {size, header, ctor, dtor, maker, by, steps, count}; \
    const uint8_t REWRITE_CAT(first_, at)[] = {LISTED first};
#define ITEM_ROW(at, size, header, ctor, dtor, maker, by, first, ...) \
    constexpr Step REWRITE_CAT(steps_, at)[] = {__VA_ARGS__}; \
    ITEM_KIND(at, size, header, ctor, dtor, maker, by, first, REWRITE_CAT(steps_, at), sizeof REWRITE_CAT(steps_, at) / sizeof(Step))
#define ITEM_SET(at, ...) ITEM_ROW(at, __VA_ARGS__)
#define ITEM_LIST(at, ...) ITEM_ROW(at, __VA_ARGS__)
#define ITEM_COPY(at, ...) ITEM_ROW(at, __VA_ARGS__)
#define ITEM_MAKE(at, size, header, ctor, dtor, maker, by, first) ITEM_KIND(at, size, header, ctor, dtor, maker, by, first, nullptr, 0)
#include "item_arrays.inc"
}   // namespace
REWRITE("ItemArray::SetCount", 0x53a080, first_0x53a080, &set_count_of<kind_0x53a080>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x9c71d0, first_0x9c71d0, &set_count_of<kind_0x9c71d0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x744f60, first_0x744f60, &set_count_of<kind_0x744f60>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x81dc30, first_0x81dc30, &set_count_of<kind_0x81dc30>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x5d7260, first_0x5d7260, &set_count_of<kind_0x5d7260>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x823d90, first_0x823d90, &set_count_of<kind_0x823d90>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xa32c00, first_0xa32c00, &set_count_of<kind_0xa32c00>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x991910, first_0x991910, &set_count_of<kind_0x991910>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xb959c0, first_0xb959c0, &set_count_of<kind_0xb959c0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xb0def0, first_0xb0def0, &set_count_of<kind_0xb0def0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xba3440, first_0xba3440, &set_count_of<kind_0xba3440>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x68f040, first_0x68f040, &set_count_of<kind_0x68f040>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x518790, first_0x518790, &set_count_of<kind_0x518790>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xa53c20, first_0xa53c20, &set_count_of<kind_0xa53c20>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xaaabf0, first_0xaaabf0, &set_count_of<kind_0xaaabf0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xba32c0, first_0xba32c0, &set_count_of<kind_0xba32c0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xaa17a0, first_0xaa17a0, &set_count_of<kind_0xaa17a0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x823040, first_0x823040, &set_count_of<kind_0x823040>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x991af0, first_0x991af0, &set_count_of<kind_0x991af0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x51be40, first_0x51be40, &set_count_of<kind_0x51be40>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xac6b90, first_0xac6b90, &set_count_of<kind_0xac6b90>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x818480, first_0x818480, &set_count_of<kind_0x818480>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x947540, first_0x947540, &set_count_of<kind_0x947540>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x4b6760, first_0x4b6760, &set_count_of<kind_0x4b6760>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x5aeda0, first_0x5aeda0, &set_count_of<kind_0x5aeda0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x513490, first_0x513490, &set_count_of<kind_0x513490>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x8cb5c0, first_0x8cb5c0, &set_count_of<kind_0x8cb5c0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x47e9d0, first_0x47e9d0, &set_count_of<kind_0x47e9d0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x8f8bf0, first_0x8f8bf0, &set_count_of<kind_0x8f8bf0>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0xb76170, first_0xb76170, &set_count_of<kind_0xb76170>, &g_item_arrays);
REWRITE("ItemArray::SetCount", 0x5501e0, first_0x5501e0, &set_count_of<kind_0x5501e0>, &g_item_arrays);
REWRITE("ItemList::SetRoom", 0xcbe1d0, first_0xcbe1d0, &set_room_of<kind_0xcbe1d0>, &g_item_arrays);
REWRITE("ItemList::SetRoom", 0xcbd900, first_0xcbd900, &set_room_of<kind_0xcbd900>, &g_item_arrays);
REWRITE("ItemArray::MakeAnew", 0x9c7130, first_0x9c7130, &make_anew_of<kind_0x9c7130>, &g_item_arrays);
REWRITE("ItemArray::MakeAnew", 0x5d71c0, first_0x5d71c0, &make_anew_of<kind_0x5d71c0>, &g_item_arrays);
REWRITE("ItemArray::MakeAnew", 0x9e30f0, first_0x9e30f0, &make_anew_of<kind_0x9e30f0>, &g_item_arrays);
REWRITE("ItemArray::MakeAnew", 0xaaa5f0, first_0xaaa5f0, &make_anew_of<kind_0xaaa5f0>, &g_item_arrays);
REWRITE("ItemArray::MakeAnew", 0x942510, first_0x942510, &make_anew_of<kind_0x942510>, &g_item_arrays);
REWRITE("ItemArray::CopyFrom", 0x455df0, first_0x455df0, &copy_array_of<kind_0x455df0>, &g_item_arrays);
REWRITE("ItemArray::CopyFrom", 0x6bf640, first_0x6bf640, &copy_array_of<kind_0x6bf640>, &g_item_arrays);
REWRITE("ItemArray::CopyFrom", 0x461080, first_0x461080, &copy_array_of<kind_0x461080>, &g_item_arrays);
REWRITE("ItemArray::CopyFrom", 0x823ea0, first_0x823ea0, &copy_array_of<kind_0x823ea0>, &g_item_arrays);
REWRITE("ItemArray::CopyFrom", 0x781c40, first_0x781c40, &copy_array_of<kind_0x781c40>, &g_item_arrays);
