// More game functions written by hand, one at a time (each from what it does: see its comment). Tests in
// tools/equiv/tests/hand3.inc.
#include "wave.h"

// ---- UpdateListMember::UpdateListMember(list, first) (0x443EE0): joins one of the four global update lists -------------------
// The table 0xF28E74, +0xC = the object itself, and the link at +4 (next +4, previous +8) goes into list 0-3: first in it
// when first is set (the lists' heads are what 0x10EC778, 0x10EC790, 0x10EC7A8, 0x10EC7C0 point to), else last (heads
// 0x10EC768, 0x10EC780, 0x10EC798, 0x10EC7B0). Another list number joins nothing. Gives the object.
static volatile long g_update_members;
static uint8_t *__thiscall updatelistmember_ctor(uint8_t *self, uint32_t list, uint8_t first) {
    g_update_members++;
    static const uintptr_t front[4] = {0x10ec778, 0x10ec790, 0x10ec7a8, 0x10ec7c0}, back[4] = {0x10ec768, 0x10ec780, 0x10ec798, 0x10ec7b0};
    *(uint32_t *)self = 0xf28e74;
    *(uint8_t **)(self + 0xc) = self;
    if (list > 3) return self;
    uint8_t **const link = (uint8_t **)(self + 4);
    if (first) {   // after the head: link.next = head.next, that one's previous = link
        uint8_t **const head = *(uint8_t ***)front[list];
        link[0] = head[0];
        ((uint8_t **)head[0])[1] = (uint8_t *)link;
        link[1] = (uint8_t *)head;
        head[0] = (uint8_t *)link;
    } else {   // before the head: link.previous = head.previous, that one's next = link
        uint8_t **const head = *(uint8_t ***)back[list];
        link[1] = head[1];
        *(uint8_t **)head[1] = (uint8_t *)link;
        link[0] = (uint8_t *)head;
        head[1] = (uint8_t *)link;
    }
    return self;
}
static const uint8_t updatelistmember_ctor_original[] = {0x8b, 0xc1, 0x8a, 0x4c, 0x24, 0x08, 0xc7, 0x00, 0x74, 0x8e, 0xf2, 0x00};
REWRITE("UpdateListMember::UpdateListMember", 0x443ee0, updatelistmember_ctor_original, &updatelistmember_ctor, &g_update_members);

// ---- AttractionDetails::TabAvailable(tab) (0x631D30): whether a details tab applies to the attraction --------------------
// Tabs 0-11 each have a flag (2, 0x4000, 0x8000, 8, 0x20, 0x40, 0x10000, 0x80000, 0x20000, 0x10, 4, 0x100) asked of
// 0x631C50 (the attraction's flags); any other tab is always there (al = 1, the rest of eax the tab number).
static volatile long g_details_tabs;
static uint32_t __thiscall attractiondetails_tabavailable(void *self, uint32_t tab) {
    g_details_tabs++;
    static const uint32_t flags[12] = {2, 0x4000, 0x8000, 8, 0x20, 0x40, 0x10000, 0x80000, 0x20000, 0x10, 4, 0x100};
    if (tab > 11) return (tab & ~0xffu) | 1;
    return ((uint32_t(__thiscall *)(void *, uint32_t))0x631c50)(self, flags[tab]);
}
static const uint8_t attractiondetails_tabavailable_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0x0b, 0x0f, 0x87, 0xa3, 0x00, 0x00, 0x00};
REWRITE("AttractionDetails::TabAvailable", 0x631d30, attractiondetails_tabavailable_original, &attractiondetails_tabavailable, &g_details_tabs);

// ---- Object0FA5B08::Object0FA5B08(owner, value, desc) (0xBFCB60): joins its owner's list and sets its mode --------------------
// The first table 0xFA5AA8 with +4 = 1, +0x10 = itself, +0x14 = owner, +0x18 = value, +0x1C, +0x28, +0x30 = 0; its link (+8)
// goes first into the list the owner's +0x46C object holds at +0x14. Then the table 0xFA5B08, +0x48, +0x60, +0x78 = 0 and
// +0x5C, +0x74 = desc's +0x10. The mode (+0x7C): 0 when that is 0; else 6 (7 while the byte 0x13D3175 is 0), with 8 added
// when desc's byte +0x18 is set. Gives the object.
static volatile long g_fa5b08_ctors;
static uint8_t *__thiscall object_fa5b08_ctor(uint8_t *self, uint8_t *owner, uint32_t value, const uint8_t *desc) {
    g_fa5b08_ctors++;
    uint32_t *const s = (uint32_t *)self;
    s[0] = 0xfa5aa8, s[1] = 1;
    *(uint8_t **)(self + 0x10) = self;
    s[0x18 / 4] = value;
    *(uint8_t **)(self + 0x14) = owner;
    s[0x1c / 4] = s[0x28 / 4] = s[0x30 / 4] = 0;
    uint8_t **const head = *(uint8_t ***)(*(uint8_t **)(owner + 0x46c) + 0x14);
    uint8_t **const link = (uint8_t **)(self + 8);
    link[0] = head[0];
    ((uint8_t **)head[0])[1] = (uint8_t *)link;
    link[1] = (uint8_t *)head;
    head[0] = (uint8_t *)link;
    s[0] = 0xfa5b08;
    s[0x48 / 4] = s[0x60 / 4] = s[0x78 / 4] = 0;
    s[0x5c / 4] = *(const uint32_t *)(desc + 0x10);
    s[0x74 / 4] = *(const uint32_t *)(desc + 0x10);
    if (!*(const uint32_t *)(desc + 0x10)) {
        s[0x7c / 4] = 0;
        return self;
    }
    s[0x7c / 4] = *(const uint8_t *)0x13d3175 ? 6 : 7;
    if (desc[0x18]) s[0x7c / 4] |= 8;
    return self;
}
static const uint8_t object_fa5b08_ctor_original[] = {0x8b, 0x54, 0x24, 0x04, 0x8b, 0xc1, 0x8b, 0x4c, 0x24, 0x08, 0xc7, 0x00, 0xa8, 0x5a, 0xfa, 0x00};
REWRITE("Object0FA5B08::Object0FA5B08", 0xbfcb60, object_fa5b08_ctor_original, &object_fa5b08_ctor, &g_fa5b08_ctors);

// ---- Units::Speed49CA10(v) (0x49CA10): a value in the unit setting (0x10EE248) ----------------------------------------------
// Setting 0 and 2 give v, 1 gives v times the factor at 0xF30540, anything else the constant at 0xF264E0.
static volatile long g_unit_speeds;
static long double __stdcall units_speed_49ca10(float v) {
    g_unit_speeds++;
    const uint32_t setting = *(const uint32_t *)0x10ee248;
    if (setting == 0 || setting == 2) return v;
    if (setting == 1) return (long double)v * *(const float *)0xf30540;
    return *(const float *)0xf264e0;
}
static const uint8_t units_speed_49ca10_original[] = {0xa1, 0x48, 0xe2, 0x0e, 0x01, 0x83, 0xe8, 0x00};
REWRITE("Units::Speed49CA10", 0x49ca10, units_speed_49ca10_original, &units_speed_49ca10, &g_unit_speeds);

// ---- Units::Convert(kind, v) (0x49CAC0): a value converted for showing by its kind (kind in ecx) ---------------------------
// 0 and 1 unchanged, 2 / 3 / 4 by the unit setting (0x49CA10, 0x49CA40, 0x49CA80), 5 times the global factor 0x12F4AF4,
// anything else the constant at 0xF264E0.
static volatile long g_unit_converts;
static long double __fastcall units_convert(uint32_t kind, uint32_t, float v) {
    g_unit_converts++;
    typedef long double(__stdcall * Conv)(float);
    switch (kind) {
    case 0:
    case 1: return v;
    case 2: return ((Conv)0x49ca10)(v);
    case 3: return ((Conv)0x49ca40)(v);
    case 4: return ((Conv)0x49ca80)(v);
    case 5: return (long double)*(const float *)0x12f4af4 * v;
    default: return *(const float *)0xf264e0;
    }
}
static const uint8_t units_convert_original[] = {0x83, 0xf9, 0x05, 0x77, 0x2a, 0xff, 0x24, 0x8d};
REWRITE("Units::Convert", 0x49cac0, units_convert_original, &units_convert, &g_unit_converts);

// ---- PixelShader11::RegisterName(flags, n, out, extra) (0xCB1E50): writes a ps.1.1 register's name ---------------------------
// flags in cl, n in edx. Bit 0x10 swaps the two outputs. An extra output first gets "1-". Then each output given gets the
// register by flags' low four bits: 0 "v0", 1 "r0" (n not 0) or "v0", 2 "t" and the digit n, 3 "c0", 4 "v1", 5 "r1", with
// ".a" after when bit 0x20 is set, and a 0 after that. Any other register: the first output given gets a lone 0 and the
// answer is 0 (al); else 1.
static volatile long g_ps_register_names;
static uint8_t __fastcall pixelshader11_registername(uint32_t flags, uint32_t n, char *a, char *b) {
    g_ps_register_names++;
    if (flags & 0x10) {
        char *const t = a;
        a = b, b = t;
    }
    if (b) b[0] = '1', b[1] = '-', b += 2;
    char *outs[2] = {a, b};
    for (char *p : outs) {
        if (!p) continue;
        switch (flags & 0xf) {
        case 0: p[0] = 'v', p[1] = '0'; break;
        case 1: p[0] = n ? 'r' : 'v', p[1] = '0'; break;
        case 2: p[0] = 't', p[1] = (char)('0' + (uint8_t)n); break;
        case 3: p[0] = 'c', p[1] = '0'; break;
        case 4: p[0] = 'v', p[1] = '1'; break;
        case 5: p[0] = 'r', p[1] = '1'; break;
        default: p[0] = 0; return 0;
        }
        p += 2;
        if (flags & 0x20) p[0] = '.', p[1] = 'a', p += 2;
        p[0] = 0;
    }
    return 1;
}
static const uint8_t pixelshader11_registername_original[] = {0x51, 0xf6, 0xc1, 0x10, 0x88, 0x0c, 0x24, 0x74, 0x12};
REWRITE("PixelShader11::RegisterName", 0xcb1e50, pixelshader11_registername_original, &pixelshader11_registername, &g_ps_register_names);

// ---- NumberField::Update() (0x6A8220): keeps the bound value inside the field's limits, then refreshes it ------------------
// By the kind (+0xF0), the value +0xF4 points to (none: left alone): 1 a float between +0xF8 and +0xFC (a value below the
// lowest becomes it, else one above the highest becomes that; NaN stays), 2 a signed whole number, 3 a byte (+0xF8 and
// +0xF9). Then Window::Mode6A7DF0 (0x6A7DF0), whose answer it gives.
static volatile long g_number_field_updates;
static uint32_t __thiscall numberfield_update(uint8_t *self) {
    g_number_field_updates++;
    void *const value = *(void **)(self + 0xf4);
    switch (*(const int32_t *)(self + 0xf0)) {
    case 1:
        if (value) {
            if (*(const float *)value < *(const float *)(self + 0xf8)) *(uint32_t *)value = *(const uint32_t *)(self + 0xf8);
            else if (*(const float *)value > *(const float *)(self + 0xfc)) *(uint32_t *)value = *(const uint32_t *)(self + 0xfc);
        }
        break;
    case 2:
        if (value) {
            if (*(const int32_t *)value < *(const int32_t *)(self + 0xf8)) *(int32_t *)value = *(const int32_t *)(self + 0xf8);
            else if (*(const int32_t *)value > *(const int32_t *)(self + 0xfc)) *(int32_t *)value = *(const int32_t *)(self + 0xfc);
        }
        break;
    case 3:
        if (value) {
            if (*(const uint8_t *)value < self[0xf8]) *(uint8_t *)value = self[0xf8];
            else if (*(const uint8_t *)value > self[0xf9]) *(uint8_t *)value = self[0xf9];
        }
        break;
    }
    return ((uint32_t(__thiscall *)(uint8_t *))0x6a7df0)(self);
}
static const uint8_t numberfield_update_original[] = {0x8b, 0x81, 0xf0, 0x00, 0x00, 0x00, 0x48, 0x56, 0x74, 0x5e};
REWRITE("NumberField::Update", 0x6a8220, numberfield_update_original, &numberfield_update, &g_number_field_updates);

// ---- VertexData::SetElement(n, from) (0xBE63B0): copies element n of a vertex into the record ------------------------------
// The layout (what +0 points to) has +0x20 elements, two bytes each from its start: {type, count}. An element's size: count 0
// the type's size (the table 0x10F2BA8), 1 sixteen bytes, above 0x7F (count - 0x7F) of the type's size plus 4, else none.
// Elements are laid out one after the other from +4 of the record; element n gets its size of bytes from what from's +4
// points to.
static volatile long g_vertex_elements;
static void __thiscall vertexdata_setelement(uint8_t *self, uint32_t n, const uint8_t *from) {
    g_vertex_elements++;
    const uint8_t *const layout = *(const uint8_t *const *)self;
    const uint32_t count = *(const uint32_t *)(layout + 0x20);
    uint32_t at = 4;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t type = layout[i * 2], times = layout[i * 2 + 1];
        const uint32_t *const sizes = (const uint32_t *)0x10f2ba8;
        const uint32_t size = times == 0 ? sizes[type] : times == 1 ? 16 : times > 0x7f ? (times - 0x7fu) * sizes[type] + 4 : 0;
        if (i == n) {
            memcpy(self + at, *(const uint8_t *const *)(from + 4), size);
            return;
        }
        at += size;
    }
}
static const uint8_t vertexdata_setelement_original[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x00, 0x56};
REWRITE("VertexData::SetElement", 0xbe63b0, vertexdata_setelement_original, &vertexdata_setelement, &g_vertex_elements);

// ---- Node::Unlink(node) (0xBD28A0): takes a node out of its list and clears its totals, and its children's links -----------
// The node's link (+4: next +4, previous +8) leaves its list; a link that isn't properly in a list (none on either side, or
// its neighbours not pointing back) stops at a breakpoint, as in the game, and is left alone. +0x40 (a byte), +0x30, +0x34
// and +0x38 become 0. Then for each entry of the list the node's +0x14 points to (entries until one whose next is 0; the
// child at +8), the child's link at +0x14 leaves its list the same way.
static volatile long g_node_unlinks;
static void __stdcall node_unlink(uint8_t *node) {
    g_node_unlinks++;
    unlink((Node *)(node + 4));
    node[0x40] = 0;
    *(uint32_t *)(node + 0x34) = *(uint32_t *)(node + 0x30) = *(uint32_t *)(node + 0x38) = 0;
    for (uint8_t **entry = *(uint8_t ***)(node + 0x14); *entry; entry = (uint8_t **)*entry)
        unlink((Node *)(entry[2] + 0x14));
}
static const uint8_t node_unlink_original[] = {0x8b, 0x54, 0x24, 0x04, 0x53, 0x8d, 0x42, 0x04, 0x33, 0xdb};
REWRITE("Node::Unlink", 0xbd28a0, node_unlink_original, &node_unlink, &g_node_unlinks);

// ---- Parser::Allocate(size, align) (0xCA1EB0): takes a block from the parser's free list, first fit ------------------------
// The free list starts at +0x28 (a {size, next} entry of its own), blocks {size, next} in address order. size is at least
// 4; with align the room asked is (size + align - 1) rounded down by ~(size - 1), else size. A block fits when its size
// is at least that room and at least what it takes with the answer (its address + size + 3, rounded down by ~(size - 1))
// in it. A fitting block 0x18 bytes or more over what it takes is split (the rest stays free in its place), else it
// leaves the list whole. The bytes in use (+0) grow by the block's size; an answer past the block's +4 gets the block's
// address with bit 0 set just before it; the count of blocks out (0x13E6EFC) goes up and the most bytes ever in use (+0x38)
// is kept. 0 when nothing fits.
static volatile long g_parser_allocs;
static uint8_t *__thiscall parser_allocate(uint8_t *self, uint32_t size, uint32_t align) {
    g_parser_allocs++;
    if (size < 4) size = 4;
    const uint32_t mask = ~(size - 1);
    const uint32_t room = align ? (size + align - 1) & mask : size;
    uint8_t *prev = self + 0x28;
    uint8_t *b;
    uint32_t takes = 0;
    uint8_t *answer = nullptr;
    for (b = *(uint8_t **)(self + 0x2c); b; prev = b, b = *(uint8_t **)(b + 4)) {
        if (*(const uint32_t *)b < room) continue;
        answer = (uint8_t *)((uintptr_t)(b + size + 3) & mask);
        takes = (uint32_t)(answer - b) + room;
        if (*(const uint32_t *)b >= takes) break;
    }
    if (!b) return nullptr;
    if (*(const uint32_t *)b >= takes + 0x18) {
        uint8_t *const rest = b + takes;
        *(uint32_t *)(rest + 4) = *(const uint32_t *)(b + 4);
        *(uint32_t *)rest = *(const uint32_t *)b - takes;
        *(uint8_t **)(prev + 4) = rest;
        *(uint32_t *)b = takes;
    } else {
        *(uint32_t *)(prev + 4) = *(const uint32_t *)(b + 4);
    }
    *(uint32_t *)self += *(const uint32_t *)b;
    if (answer > b + 4) *(uint32_t *)(answer - 4) = (uint32_t)(uintptr_t)b | 1;
    ++*(int32_t *)0x13e6efc;
    if (*(const int32_t *)self > *(const int32_t *)(self + 0x38)) *(uint32_t *)(self + 0x38) = *(const uint32_t *)self;
    return answer;
}
static const uint8_t parser_allocate_original[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x83, 0xff, 0x04};
REWRITE("Parser::Allocate", 0xca1eb0, parser_allocate_original, &parser_allocate, &g_parser_allocs);

// ---- Parser::Free(p) (0xCA1F80): gives a block back to the parser's free list, merging it with its free neighbours ------------
// The block is just before p ({size, next}; or, when the dword before p has bit 0 set, the block it points to). The count
// of blocks out (0x13E6EFC) goes down, and the bytes in use (+0, when not 0) by the block's size. It goes into the list
// (from +0x28) before the first free block at or past it; joined to the one before when that ends where it starts, and the
// one after joined to it when it ends where that starts (each join also counts one fewer out).
static volatile long g_parser_frees;
static void __thiscall parser_free(uint8_t *self, uint8_t *p) {
    g_parser_frees++;
    --*(int32_t *)0x13e6efc;
    uint8_t *block = p - 4;
    if (*(const uint32_t *)block & 1) block = (uint8_t *)(uintptr_t)(*(const uint32_t *)block & ~1u);
    if (*(const uint32_t *)self) *(uint32_t *)self -= *(const uint32_t *)block;
    uint8_t *prev = self + 0x28, *next = *(uint8_t **)(self + 0x2c);
    while (next && next < block) prev = next, next = *(uint8_t **)(next + 4);
    if (prev + *(const uint32_t *)prev == block) {
        *(uint32_t *)prev += *(const uint32_t *)block;
        block = prev;
        --*(int32_t *)0x13e6efc;
    } else {
        *(uint8_t **)(prev + 4) = block;
    }
    if (block + *(const uint32_t *)block == next) {
        *(uint32_t *)(block + 4) = *(const uint32_t *)(next + 4);
        *(uint32_t *)block += *(const uint32_t *)next;
        --*(int32_t *)0x13e6efc;
    } else {
        *(uint8_t **)(block + 4) = next;
    }
}
static const uint8_t parser_free_original[] = {0x8b, 0x54, 0x24, 0x04, 0x56, 0x57, 0x8b, 0x3d, 0xfc, 0x6e, 0x3e, 0x01};
REWRITE("Parser::Free", 0xca1f80, parser_free_original, &parser_free, &g_parser_frees);

// ---- WideString::FromInt(value, digits, out, base) (0xBCE310): a whole number as wide text --------------------------------
// value in ecx, the most digits in edx (0: no limit). A negative value gets '-' first and is made positive. The digits
// (`0-9a-z`, the table 0xFA14A8) come from the largest power of the base not over the value down, stopping at the limit;
// a 0 ends the text. Gives out.
static volatile long g_wide_from_ints;
static uint16_t *__fastcall widestring_fromint(int32_t value, uint32_t digits, uint16_t *out, int32_t base) {
    g_wide_from_ints++;
    uint16_t *p = out;
    if (value < 0) *p++ = '-', value = -value;
    int32_t place = 1;
    if (base <= value) {
        int32_t next = base;
        do place = next, next = (int32_t)((uint32_t)next * (uint32_t)base);
        while (next <= value);
    }
    for (;;) {
        const int32_t digit = value / place;
        *p++ = (uint16_t)(int16_t)((const int8_t *)0xfa14a8)[digit];
        value -= digit * place;
        place /= base;
        if (place <= 0 || --digits == 0) break;
    }
    *p = 0;
    return out;
}
static const uint8_t widestring_fromint_original[] = {0x51, 0x85, 0xc9, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x10};
REWRITE("WideString::FromInt", 0xbce310, widestring_fromint_original, &widestring_fromint, &g_wide_from_ints);

// ---- Timers::CountDown(time) (0x90B410): counts each timer down, removing the ones that run out ----------------------------
// The step is time times the rate (+0), as a float. Each timer (20 bytes from what +4 points to, count +0xC) has its time
// (+0x10) lowered by it; one that goes below the limit (0.6, 0xF29658; a NaN stays) is replaced by the last timer and the
// count drops, that place then looked at again.
static volatile long g_timer_countdowns;
static void __thiscall timers_countdown(uint8_t *self, float time) {
    g_timer_countdowns++;
    const volatile float step = (float)((long double)time * *(const float *)self);   // (rounded to a float, as the game keeps it)
    for (int32_t i = 0; i < *(const int32_t *)(self + 0xc); i++) {
        uint32_t *const t = (uint32_t *)(*(uint8_t **)(self + 4) + i * 20);
        const long double left = (long double)*(const float *)(t + 4) - step;
        *(float *)(t + 4) = (float)left;
        if (left < *(const float *)0xf29658) {
            const uint32_t *const last = (const uint32_t *)(*(uint8_t **)(self + 4) + *(const int32_t *)(self + 0xc) * 20 - 20);
            for (int k = 0; k < 5; k++) t[k] = last[k];
            --*(int32_t *)(self + 0xc);
            i--;
        }
    }
}
static const uint8_t timers_countdown_original[] = {0xd9, 0x44, 0x24, 0x04, 0x8b, 0x41, 0x0c, 0xd8, 0x09};
REWRITE("Timers::CountDown", 0x90b410, timers_countdown_original, &timers_countdown, &g_timer_countdowns);

// ---- Arrays::Compact() (0x85AAD0): removes the empty entries of a set of parallel arrays, renumbering the references ------
// count +0x18. Entries of +0 that aren't 0 move down (with those of +4 and +0xC) in order; the global table 0x130CDB0 gets
// each old entry's new place (-1 when removed). Then each reference (+0x14, count +0x18 as it was) to an entry kept is
// written again, in order, with its entry's +4 into +8 and its +0xC into +0x10 at the same place. The count becomes the
// number of references kept.
static volatile long g_array_compacts;
static void __thiscall arrays_compact(uint8_t *self) {
    g_array_compacts++;
    uint32_t **const a = (uint32_t **)self;
    int32_t *const place = (int32_t *)0x130cdb0;
    int32_t kept = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x18); i++) {
        if (a[0][i]) {
            a[0][kept] = a[0][i];
            a[1][kept] = a[1][i];
            a[3][kept] = a[3][i];
            place[i] = kept++;
        } else {
            place[i] = -1;
        }
    }
    int32_t refs = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x18); i++) {
        const int32_t to = place[a[5][i]];
        if (to == -1) continue;
        a[2][refs] = a[1][to];
        a[4][refs] = a[3][to];
        a[5][refs] = to;
        refs++;
    }
    *(int32_t *)(self + 0x18) = refs;
}
static const uint8_t arrays_compact_original[] = {0x56, 0x8b, 0x71, 0x18, 0x33, 0xd2, 0x33, 0xc0, 0x85, 0xf6};
REWRITE("Arrays::Compact", 0x85aad0, arrays_compact_original, &arrays_compact, &g_array_compacts);

// ---- GuestGroup: values over the group's members -----------------------------------------------------------------------
// Members: +8 of them, 20 bytes each from what +0x20 points to, the member's handle at +4. Each member's part is its
// object's interface by the id in 0x130654C (find_interface: none gives a null part, which the game then reads anyway).
static inline uint8_t *guestgroup_member_part(uint8_t *self, int32_t i) {
    return (uint8_t *)find_interface(*(uint8_t **)(*(uint8_t **)(self + 0x20) + i * 0x14 + 4), (const int32_t *)0x130654c);
}
// GuestGroup::AverageOfMembers4B0 (0x7749E0, slot 18): the average of the members' floats at +0x4B0 (summed as a float),
// or 1 (0xF264DC) when there are none.
static volatile long g_group_averages;
static long double __thiscall guestgroup_average_4b0(uint8_t *self) {
    g_group_averages++;
    volatile float sum = 0;   // (kept as a float between members, as the game does)
    for (int32_t i = 0; i < *(const int32_t *)(self + 8); i++) sum = (float)((long double)sum + *(const float *)(guestgroup_member_part(self, i) + 0x4b0));
    const int32_t n = *(const int32_t *)(self + 8);
    if (n > 0) return (long double)sum / (long double)n;
    return *(const float *)0xf264dc;
}
static const uint8_t guestgroup_average_4b0_original[] = {0x83, 0xec, 0x08, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08};
REWRITE("GuestGroup::AverageOfMembers4B0", 0x7749e0, guestgroup_average_4b0_original, &guestgroup_average_4b0, &g_group_averages);

// GuestGroup::AverageOfMembersSlot20 / 21 (0x774A80, 0x774B20, slots 20 and 21): the average of what virtual slot 20 / 21
// (+0x50 / +0x54) of each member part's +0x400 object gives (summed as a float), or 0.5 (0xF2651C) / 0 (0xF264E0) when
// there are none.
template <uint32_t SLOT, uintptr_t NONE> static long double __thiscall guestgroup_average_slot(uint8_t *self) {
    g_group_averages++;
    volatile float sum = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 8); i++) {
        uint8_t *const part = guestgroup_member_part(self, i) + 0x400;
        const long double v = ((long double(__thiscall *)(uint8_t *))(*(void ***)part)[SLOT / 4])(part);
        sum = (float)(v + sum);
    }
    const int32_t n = *(const int32_t *)(self + 8);
    if (n > 0) return (long double)sum / (long double)n;
    return *(const float *)NONE;
}
static const uint8_t guestgroup_average_slot20_original[] = {0x83, 0xec, 0x08, 0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08};
REWRITE("GuestGroup::AverageOfMembersSlot20", 0x774a80, guestgroup_average_slot20_original, (&guestgroup_average_slot<0x50, 0xf2651c>), &g_group_averages);
REWRITE("GuestGroup::AverageOfMembersSlot21", 0x774b20, guestgroup_average_slot20_original, (&guestgroup_average_slot<0x54, 0xf264e0>), &g_group_averages);

// GuestGroup::MostOfMembers (0x774940, slot 17): the largest of what virtual slot 17 (+0x44) of each member part's +0x400
// object gives, starting from 0 (signed).
static int32_t __thiscall guestgroup_most_of_members(uint8_t *self) {
    g_group_averages++;
    int32_t most = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 8); i++) {
        uint8_t *const part = guestgroup_member_part(self, i) + 0x400;
        const int32_t v = ((int32_t(__thiscall *)(uint8_t *))(*(void ***)part)[0x44 / 4])(part);
        if (most < v) most = v;
    }
    return most;
}
static const uint8_t guestgroup_most_of_members_original[] = {0x83, 0xec, 0x0c, 0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x08};
REWRITE("GuestGroup::MostOfMembers", 0x774940, guestgroup_most_of_members_original, &guestgroup_most_of_members, &g_group_averages);

// ---- Park::CountBelow(skip_marked, limit) (0x79C1A0): counts the objects of the park's ring whose value is below limit -----
// skip_marked in cl. The ring at 0x1306BC8 (nothing when 0x1306BCC equals 0x1306BD8), its entries from index 0x1306BE0 up to
// 0x1306BE4 (not wrapping). An entry counts when it isn't null, its float +0xB0 is below limit (NaN doesn't), and, with
// skip_marked, bit 0x20 of its +0xB4 isn't set.
static volatile long g_park_counts;
static int32_t __fastcall park_count_below(uint32_t skip_marked, uint32_t, float limit) {
    g_park_counts++;
    if (*(const uint32_t *)0x1306bcc == *(const uint32_t *)0x1306bd8) return 0;
    uint8_t *const *const ring = *(uint8_t *const *const *)0x1306bc8;
    uint8_t *const *const end = ring + *(const int32_t *)0x1306be4;
    int32_t n = 0;
    for (uint8_t *const *p = ring + *(const int32_t *)0x1306be0; p < end; p++) {
        const uint8_t *const o = *p;
        if (o && *(const float *)(o + 0xb0) < limit && (!(uint8_t)skip_marked || !(o[0xb4] & 0x20))) n++;
    }
    return n;
}
static const uint8_t park_count_below_original[] = {0x51, 0xa1, 0xcc, 0x6b, 0x30, 0x01, 0x8b, 0x15, 0xd8, 0x6b, 0x30, 0x01};
REWRITE("Park::CountBelow", 0x79c1a0, park_count_below_original, &park_count_below, &g_park_counts);

// ---- The flex scanners' state machine steps -------------------------------------------------------------------------------
// Two flex-generated scanners (the shader preprocessor's, 251 states, and the script scanner's, 1,527 states), each with
// its tables in the game's data: yy_ec (character classes, dwords), yy_meta (dwords), yy_base, yy_def, yy_chk, yy_nxt
// (16-bit). One step from a state on a class: while yy_chk[yy_base[s] + c] isn't s, s = yy_def[s] and, for a template
// state (s at or past LAST), c = yy_meta[c] (kept as a byte); then the next state is yy_nxt[yy_base[s] + c]. Both keep
// every state they reach in a state buffer (REJECT), its write pointer in a global.
template <uintptr_t META, uintptr_t BASE, uintptr_t DEF, uintptr_t CHK, uintptr_t NXT, int32_t LAST>
static inline int32_t flex_step(int32_t s, uint8_t c) {
    const int16_t *const base = (const int16_t *)BASE, *const def = (const int16_t *)DEF, *const chk = (const int16_t *)CHK;
    while (chk[base[s] + c] != s) {
        s = def[s];
        if (s >= LAST) c = (uint8_t)((const uint32_t *)META)[c];
    }
    return ((const int16_t *)NXT)[base[s] + c];
}
// yy_get_previous_state: the state reached from the start state over the text matched so far (yytext_ptr up to
// yy_c_buf_p), a NUL taking the class NULC; the start state is put first in the state buffer, then each state reached.
template <uintptr_t EC, uintptr_t META, uintptr_t BASE, uintptr_t DEF, uintptr_t CHK, uintptr_t NXT, int32_t LAST, uint8_t NULC,
          uintptr_t TEXT, uintptr_t BUF_P, uintptr_t STATES, uintptr_t STATE_P>
static int32_t flex_previous_state(int32_t s) {
    ((int32_t *)STATES)[0] = s;
    int32_t *p = (int32_t *)STATES + 1;
    *(int32_t **)STATE_P = p;
    for (const uint8_t *cp = *(const uint8_t *const *)TEXT; cp < *(const uint8_t *const *)BUF_P; cp++) {
        const uint8_t c = *cp ? (uint8_t)((const uint32_t *)EC)[*cp] : NULC;
        s = flex_step<META, BASE, DEF, CHK, NXT, LAST>(s, c);
        *p++ = s;
        *(int32_t **)STATE_P = p;
    }
    return s;
}
// yy_try_NUL_trans: the state reached from s on a NUL (class NULC); JAM (the jam state) gives 0, else the state, also put
// in the state buffer.
template <uintptr_t META, uintptr_t BASE, uintptr_t DEF, uintptr_t CHK, uintptr_t NXT, int32_t LAST, uint8_t NULC, int32_t JAM, uintptr_t STATE_P>
static int32_t flex_try_nul(int32_t s) {
    s = flex_step<META, BASE, DEF, CHK, NXT, LAST>(s, NULC);
    if (s == JAM) return 0;
    int32_t *const p = *(int32_t **)STATE_P;
    *p = s;
    *(int32_t **)STATE_P = p + 1;
    return s;
}
static volatile long g_flex_steps;
// ShaderPreprocessorLexer::PreviousState (0xCBBBC0): from yy_start (0x13F701C) plus the buffer's at-start-of-line (+0x1C of
// the buffer 0x13F7014 points to); the text 0x13F6FFC to 0x13F7018; the state buffer 0x13E6FF0 (pointer 0x13F7000).
static int32_t __cdecl shader_lexer_previous_state() {
    g_flex_steps++;
    const int32_t s = *(const int32_t *)(*(const uint8_t *const *)0x13f7014 + 0x1c) + *(const int32_t *)0x13f701c;
    return flex_previous_state<0xfc1808, 0xfc1c08, 0xfc1c98, 0xfc1ee0, 0xfc2788, 0xfc2128, 0xfc, 1, 0x13f6ffc, 0x13f7018, 0x13e6ff0, 0x13f7000>(s);
}
static const uint8_t shader_lexer_previous_state_original[] = {0xa1, 0x14, 0x70, 0x3f, 0x01, 0x8b, 0x40, 0x1c};
REWRITE("ShaderPreprocessorLexer::PreviousState", 0xcbbbc0, shader_lexer_previous_state_original, &shader_lexer_previous_state, &g_flex_steps);
// ScannerLexer::PreviousState (0xC095A0): from yy_start (0x13E3300); the text 0x13E32E4 to 0x13E32FC; the state buffer
// 0x13D32C8 (pointer 0x13E32D8); a NUL is class 0x3A.
static int32_t __cdecl scanner_lexer_previous_state() {
    g_flex_steps++;
    return flex_previous_state<0xfa7cb8, 0xfa80b8, 0xfa81a8, 0xfa8db0, 0xfaa810, 0xfa99b8, 0x5f8, 0x3a, 0x13e32e4, 0x13e32fc, 0x13d32c8, 0x13e32d8>(
        *(const int32_t *)0x13e3300);
}
static const uint8_t scanner_lexer_previous_state_original[] = {0x8b, 0x0d, 0xfc, 0x32, 0x3e, 0x01, 0xa1, 0x00, 0x33, 0x3e, 0x01};
REWRITE("ScannerLexer::PreviousState", 0xc095a0, scanner_lexer_previous_state_original, &scanner_lexer_previous_state, &g_flex_steps);
// ShaderPreprocessorLexer::TryNulTransition (0xCBBCA0) and ScannerLexer::TryNulTransition (0xC09670): the state in eax,
// the answer in eax (jam states 0xFB and 0x5F7).
extern "C" int32_t __stdcall forever_shader_lexer_try_nul(int32_t s) {
    g_flex_steps++;
    return flex_try_nul<0xfc1c08, 0xfc1c98, 0xfc1ee0, 0xfc2788, 0xfc2128, 0xfc, 1, 0xfb, 0x13f7000>(s);
}
extern "C" int32_t __stdcall forever_scanner_lexer_try_nul(int32_t s) {
    g_flex_steps++;
    return flex_try_nul<0xfa80b8, 0xfa81a8, 0xfa8db0, 0xfaa810, 0xfa99b8, 0x5f8, 0x3a, 0x5f7, 0x13e32d8>(s);
}
extern "C" __attribute__((naked)) void forever_shader_lexer_try_nul_regs() {
    __asm__("pushl %eax\n\tcalll _forever_shader_lexer_try_nul@4\n\tret");
}
extern "C" __attribute__((naked)) void forever_scanner_lexer_try_nul_regs() {
    __asm__("pushl %eax\n\tcalll _forever_scanner_lexer_try_nul@4\n\tret");
}
static const uint8_t shader_lexer_try_nul_original[] = {0x56, 0x8d, 0x0c, 0x00, 0x0f, 0xbf, 0xb1, 0x98, 0x1c, 0xfc, 0x00};
REWRITE("ShaderPreprocessorLexer::TryNulTransition", 0xcbbca0, shader_lexer_try_nul_original, (void *)&forever_shader_lexer_try_nul_regs, &g_flex_steps);
static const uint8_t scanner_lexer_try_nul_original[] = {0x56, 0x8d, 0x0c, 0x00, 0x0f, 0xbf, 0xb1, 0xa8, 0x81, 0xfa, 0x00};
REWRITE("ScannerLexer::TryNulTransition", 0xc09670, scanner_lexer_try_nul_original, (void *)&forever_scanner_lexer_try_nul_regs, &g_flex_steps);
