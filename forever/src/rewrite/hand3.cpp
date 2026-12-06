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

// ---- Kept interfaces: a holder's reference {+4 handle, +0x14 kept, +0x18 flag} looked up once, then something of it ------
// (ref_interface, wave.h). Each names where its reference starts in the holder.
static volatile long g_kept_parts;
// Labels::Shared46D850 (0x46D850): the interface (id 0x1342768) of the shared object's (0x12F0028) reference at +0x44.
static void *__cdecl labels_shared_part() {
    g_kept_parts++;
    return ref_interface<0x1342768>(*(uint8_t **)0x12f0028 + 0x44);
}
// Stall::ItemValue4DF150 (0x4DF150): of the part (id 0x12F4B54, reference +0x40), +0x388 for kind 1 or +0x380 for kind 0
// (the kind at +0x25C); 0 for others or without a part.
static uint32_t __thiscall stall_item_value(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f4b54>(self + 0x40);
    const int32_t kind = *(const int32_t *)(self + 0x25c);
    if (!p) return 0;
    if (kind == 1) return *(const uint32_t *)(p + 0x388);
    if (kind == 0) return *(const uint32_t *)(p + 0x380);
    return 0;
}
// Attraction::EntryValue5317C0(n) (0x5317C0): the float +0x64 of entry n (0xE0 bytes each) of the table +0x40 of the
// part (id 0x12F5338, reference +0x204).
static long double __thiscall attraction_entry_value(uint8_t *self, uint32_t n) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f5338>(self + 0x204);
    return *(const float *)(*(const uint8_t *const *)(p + 0x40) + n * 0xe0 + 0x64);
}
// Attraction::IsKind12_5612C0 (0x5612C0): for kinds 0x2F to 0x31 (+0x60), whether the part (id 0x12F5544, reference +0x44)
// has 12 at +0x38C; 0 for other kinds (not looked up).
static uint32_t __thiscall attraction_is_kind12(uint8_t *self) {
    g_kept_parts++;
    const int32_t kind = *(const int32_t *)(self + 0x60);
    if (kind != 0x2f && kind != 0x30 && kind != 0x31) return 0;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f5544>(self + 0x44);
    return *(const int32_t *)(p + 0x38c) == 0xc;
}
// Holder::Offset5644E0 (0x5644E0): the part's (id 0x12F5638, reference +0xD8) +0x11C plus the holder's +0xBC.
static uint32_t __thiscall holder_offset_5644e0(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f5638>(self + 0xd8);
    return *(const uint32_t *)(p + 0x11c) + *(const uint32_t *)(self + 0xbc);
}
// Holder::Value5A5280(out) (0x5A5280): out gets the part's (id 0x12F54E0, reference +0x360) +0xB0; gives out.
static uint32_t *__thiscall holder_value_5a5280(uint8_t *self, uint32_t *out) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f54e0>(self + 0x360);
    *out = *(const uint32_t *)(p + 0xb0);
    return out;
}
// TrackPiece::Matrix5C0720(out) (0x5C0720): out gets the 16 dwords (a matrix) at +0xF0 of the part (id 0x130B5C8,
// reference +0x94); gives out.
static uint32_t *__thiscall track_piece_matrix(uint8_t *self, uint32_t *out) {
    g_kept_parts++;
    const uint32_t *const m = (const uint32_t *)((const uint8_t *)ref_interface<0x130b5c8>(self + 0x94) + 0xf0);
    for (int i = 0; i < 16; i++) out[i] = m[i];
    return out;
}
// AttractionPerson::Slot5EBEB0 (0x5EBEB0): the slot (+0x11C), mirrored (1 - slot) when the part (id 0x12F5608, reference
// +0x100) has its flag +0x190 set and the slot is below 2.
static int32_t __thiscall attraction_person_slot(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f5608>(self + 0x100);
    const int32_t slot = *(const int32_t *)(self + 0x11c);
    if (p[0x190] && slot < 2) return 1 - slot;
    return slot;
}
// Holder::Shared66BBB0(out) (0x66BBB0): out gets the part's (id 0x12F4B34, reference +0x164) shared object +0xB8, its
// count (+0) raised; gives out.
static uint32_t **__thiscall holder_shared_66bbb0(uint8_t *self, uint32_t **out) {
    g_kept_parts++;
    uint32_t *const o = *(uint32_t **)((uint8_t *)ref_interface<0x12f4b34>(self + 0x164) + 0xb8);
    *out = o;
    ++*o;
    return out;
}
// SceneryBehaviour::Entry81F4D0 (0x81F4D0): the interface (id 0x130B540) of the reference that is entry +0x88 (0x1C bytes
// each) of the table +0x48.
static void *__thiscall scenery_behaviour_entry(uint8_t *self) {
    g_kept_parts++;
    return ref_interface<0x130b540>(*(uint8_t **)(self + 0x48) + *(int32_t *)(self + 0x88) * 0x1c);
}
// Holder::OffsetAB1650 (0xAB1650): the part's (id 0x13CE028, reference +0x198) +0x6C plus the holder's +0x138.
static uint32_t __thiscall holder_offset_ab1650(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce028>(self + 0x198);
    return *(const uint32_t *)(p + 0x6c) + *(const uint32_t *)(self + 0x138);
}
// Interface44c::Get (0xB36E30): +0x2C of what +0x54 of the part (id 0x13CE94C, reference +0x40) points to.
static uint32_t __thiscall interface44c_get(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce94c>(self + 0x40);
    return *(const uint32_t *)(*(const uint8_t *const *)(p + 0x54) + 0x2c);
}
// WildAnimal::Interface60 (0xB448B0): the part (id 0x13D0168, reference +0x5C) plus 0x50.
static uint8_t *__thiscall wild_animal_interface60(uint8_t *self) {
    g_kept_parts++;
    return (uint8_t *)ref_interface<0x13d0168>(self + 0x5c) + 0x50;
}
// Interface44c::ByKindB44CD0 (0xB44CD0): of what +0x54 of the part (id 0x13CE94C, reference +0x40) points to, the dword
// +0x18, +0x1C, +0x20 or +0x24 for kinds 0-3 (+0xA4); 0 for others.
static uint32_t __thiscall interface44c_by_kind(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce94c>(self + 0x40);
    const uint8_t *const q = *(const uint8_t *const *)(p + 0x54);
    const uint32_t kind = *(const uint32_t *)(self + 0xa4);
    return kind <= 3 ? *(const uint32_t *)(q + 0x18 + kind * 4) : 0;
}
// Animal::CheckB58950 (0xB58950): null when already checked (+0x134); else marks it checked and gives the part (id
// 0x13CE864, reference +0x118).
static void *__thiscall animal_check(uint8_t *self) {
    g_kept_parts++;
    if (self[0x134]) return nullptr;
    self[0x134] = 1;
    return ref_interface<0x13ce864>(self + 0x118);
}
// Holder::HasBothBAD4D0 (0xBAD4D0): 1 when there is a part (id 0x13D05FC, reference +0x1B0) and +0x1D8 isn't 0.
static uint32_t __thiscall holder_has_both(uint8_t *self) {
    g_kept_parts++;
    return ref_interface<0x13d05fc>(self + 0x1b0) && *(const int32_t *)(self + 0x1d8) ? 1 : 0;
}
static const uint8_t labels_shared_part_original[] = {0x57, 0x8b, 0x3d, 0x28, 0x00, 0x2f, 0x01, 0x8a, 0x47, 0x5c};
REWRITE("Labels::Shared46D850", 0x46d850, labels_shared_part_original, &labels_shared_part, &g_kept_parts);
static const uint8_t stall_item_value_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x58, 0x84, 0xc0};
REWRITE("Stall::ItemValue4DF150", 0x4df150, stall_item_value_original, &stall_item_value, &g_kept_parts);
static const uint8_t attraction_entry_value_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x1c, 0x02, 0x00, 0x00};
REWRITE("Attraction::EntryValue5317C0", 0x5317c0, attraction_entry_value_original, &attraction_entry_value, &g_kept_parts);
static const uint8_t attraction_is_kind12_original[] = {0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x60, 0x83, 0xf8, 0x2f};
REWRITE("Attraction::IsKind12_5612C0", 0x5612c0, attraction_is_kind12_original, &attraction_is_kind12, &g_kept_parts);
static const uint8_t holder_offset_5644e0_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xf0, 0x00, 0x00, 0x00};
REWRITE("Holder::Offset5644E0", 0x5644e0, holder_offset_5644e0_original, &holder_offset_5644e0, &g_kept_parts);
static const uint8_t holder_value_5a5280_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x78, 0x03, 0x00, 0x00};
REWRITE("Holder::Value5A5280", 0x5a5280, holder_value_5a5280_original, &holder_value_5a5280, &g_kept_parts);
static const uint8_t track_piece_matrix_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xac, 0x00, 0x00, 0x00};
REWRITE("TrackPiece::Matrix5C0720", 0x5c0720, track_piece_matrix_original, &track_piece_matrix, &g_kept_parts);
static const uint8_t attraction_person_slot_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x18, 0x01, 0x00, 0x00};
REWRITE("AttractionPerson::Slot5EBEB0", 0x5ebeb0, attraction_person_slot_original, &attraction_person_slot, &g_kept_parts);
static const uint8_t holder_shared_66bbb0_original[] = {0x51, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x7c, 0x01, 0x00, 0x00};
REWRITE("Holder::Shared66BBB0", 0x66bbb0, holder_shared_66bbb0_original, &holder_shared_66bbb0, &g_kept_parts);
static const uint8_t scenery_behaviour_entry_original[] = {0x8b, 0x51, 0x48, 0x56, 0x8b, 0xb1, 0x88, 0x00, 0x00, 0x00};
REWRITE("SceneryBehaviour::Entry81F4D0", 0x81f4d0, scenery_behaviour_entry_original, &scenery_behaviour_entry, &g_kept_parts);
static const uint8_t holder_offset_ab1650_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xb0, 0x01, 0x00, 0x00};
REWRITE("Holder::OffsetAB1650", 0xab1650, holder_offset_ab1650_original, &holder_offset_ab1650, &g_kept_parts);
static const uint8_t interface44c_get_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0};
REWRITE("Interface44c::Get", 0xb36e30, interface44c_get_original, &interface44c_get, &g_kept_parts);
static const uint8_t wild_animal_interface60_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x74, 0x84, 0xc0};
REWRITE("WildAnimal::Interface60", 0xb448b0, wild_animal_interface60_original, &wild_animal_interface60, &g_kept_parts);
static const uint8_t interface44c_by_kind_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x58, 0x84, 0xc0};
REWRITE("Interface44c::ByKindB44CD0", 0xb44cd0, interface44c_by_kind_original, &interface44c_by_kind, &g_kept_parts);
static const uint8_t animal_check_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x34, 0x01, 0x00, 0x00};
REWRITE("Animal::CheckB58950", 0xb58950, animal_check_original, &animal_check, &g_kept_parts);
static const uint8_t holder_has_both_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xc8, 0x01, 0x00, 0x00};
REWRITE("Holder::HasBothBAD4D0", 0xbad4d0, holder_has_both_original, &holder_has_both, &g_kept_parts);

// Ride::Slot5F19C0(slot, limit) (0x5F19C0): whether the part (id 0x12F565C) of the slot's reference, +0x48 for slot -2,
// +0x64 for -1, else entry slot (0x1C bytes) of the table +0x40, has its float +0x128 at or above limit (1 without a part).
static uint32_t __thiscall ride_slot_at_least(uint8_t *self, int32_t slot, float limit) {
    g_kept_parts++;
    uint8_t *const ref = slot == -2 ? self + 0x48 : slot == -1 ? self + 0x64 : *(uint8_t **)(self + 0x40) + slot * 0x1c;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f565c>(ref);
    if (!p) return 1;
    return *(const float *)(p + 0x128) >= limit ? 1 : 0;
}
// SceneryBehaviour::Check81FAF0(from, to) (0x81FAF0): true when to is from or the next of four after it (C's remainder,
// so from -2 gives -1); else whether entry `to` (0x1C bytes from +0x6C) has a part (id 0x130B540).
static bool __thiscall scenery_behaviour_check(uint8_t *self, int32_t from, int32_t to) {
    g_kept_parts++;
    if (from == to || to == (int32_t)((uint32_t)from + 1) % 4) return true;   // (wrapping past the largest, as the game does)
    return ref_interface<0x130b540>(self + 0x6c + to * 0x1c) != nullptr;
}
// IndexedTable::Entry(n) (0xA9F090): for n from +0x1C to +0x20, the part (id 0x13CE3D8) of reference n - first (0x1C
// bytes each, from +0x24); null outside.
static void *__thiscall indexed_table_entry(uint8_t *self, int32_t n) {
    g_kept_parts++;
    const int32_t first = *(const int32_t *)(self + 0x1c);
    if (n < first || n > *(const int32_t *)(self + 0x20)) return nullptr;
    return ref_interface<0x13ce3d8>(*(uint8_t **)(self + 0x24) + (n - first) * 0x1c);
}
// Animal::EntryAE1090(n) (0xAE1090): the part (id 0x13CE570) of reference n (0x1C bytes each) of the table at +0.
static void *__thiscall animal_entry(uint8_t *self, int32_t n) {
    g_kept_parts++;
    return ref_interface<0x13ce570>(*(uint8_t **)self + n * 0x1c);
}
// WildAnimal::ValueB44EF0 (0xB44EF0): +0x54 of the part (id 0x13CE94C, reference +0x40).
static uint32_t __thiscall wild_animal_value(uint8_t *self) {
    g_kept_parts++;
    return *(const uint32_t *)((const uint8_t *)ref_interface<0x13ce94c>(self + 0x40) + 0x54);
}
// Track::CountBAD550 (0xBAD550): with two entries or more (+0x1D8), the part (id 0x130BBEC) of the reference +0x1D4 points
// to; null otherwise.
static void *__thiscall track_first_part(uint8_t *self) {
    g_kept_parts++;
    if (*(const int32_t *)(self + 0x1d8) <= 1) return nullptr;
    return ref_interface<0x130bbec>(*(uint8_t **)(self + 0x1d4));
}
// TrackPiece::Time5C17F0 (0x5C17F0): through the part (id 0x130B5C8, reference +0x94): its +0x84, that one's +0xF4, the
// list it points to: the float +4 of the first item's (+8) data, when all are there and the piece's +0x220 isn't
// negative; else 0xF268F0's.
static long double __thiscall track_piece_time(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x130b5c8>(self + 0x94);
    const uint8_t *const a = *(const uint8_t *const *)(p + 0x84);
    if (a && *(const int32_t *)(self + 0x220) >= 0) {
        const uint8_t *const *const list = *(const uint8_t *const *const *)(a + 0xf4);
        if (list) {
            const uint8_t *const first = *list;
            if (*(const uint32_t *)first && first) return *(const float *)(*(const uint8_t *const *)(first + 8) + 4);
        }
    }
    return *(const float *)0xf268f0;
}
static const uint8_t ride_slot_at_least_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0xfe, 0x56};
REWRITE("Ride::Slot5F19C0", 0x5f19c0, ride_slot_at_least_original, &ride_slot_at_least, &g_kept_parts);
static const uint8_t scenery_behaviour_check_original[] = {0x8b, 0x54, 0x24, 0x04, 0x8b, 0x44, 0x24, 0x08};
REWRITE("SceneryBehaviour::Check81FAF0", 0x81faf0, scenery_behaviour_check_original, &scenery_behaviour_check, &g_kept_parts);
static const uint8_t indexed_table_entry_original[] = {0x8b, 0x51, 0x1c, 0x8b, 0x44, 0x24, 0x04, 0x3b, 0xc2};
REWRITE("IndexedTable::Entry", 0xa9f090, indexed_table_entry_original, &indexed_table_entry, &g_kept_parts);
static const uint8_t animal_entry_original[] = {0x8b, 0x11, 0x56, 0x8b, 0x74, 0x24, 0x08, 0x6b, 0xf6, 0x1c};
REWRITE("Animal::EntryAE1090", 0xae1090, animal_entry_original, &animal_entry, &g_kept_parts);
static const uint8_t wild_animal_value_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0};
REWRITE("WildAnimal::ValueB44EF0", 0xb44ef0, wild_animal_value_original, &wild_animal_value, &g_kept_parts);
static const uint8_t track_first_part_original[] = {0x83, 0xb9, 0xd8, 0x01, 0x00, 0x00, 0x01, 0x7e, 0x57};
REWRITE("Track::CountBAD550", 0xbad550, track_first_part_original, &track_first_part, &g_kept_parts);
static const uint8_t track_piece_time_original[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xac, 0x00, 0x00, 0x00};
REWRITE("TrackPiece::Time5C17F0", 0x5c17f0, track_piece_time_original, &track_piece_time, &g_kept_parts);

// SceneryBehaviour::Part81FB70(n) (0x81FB70): the part (id 0x130B540) of reference n (0x1C bytes from +0x6C), unless it
// has 1 at +0x100 (then null).
static void *__thiscall scenery_behaviour_part(uint8_t *self, int32_t n) {
    g_kept_parts++;
    uint8_t *const p = (uint8_t *)ref_interface<0x130b540>(self + 0x6c + n * 0x1c);
    return p && *(const int32_t *)(p + 0x100) != 1 ? p : nullptr;
}
// Animal::SetADF440(v) (0xADF440): sets +0xB4 to v; when v is below 0, or above the limit (+0x44) of the part (id
// 0x13CE508, reference +0xC0, only looked up for v from 0), +0xB4 goes back to 0 and +0xB0 is cleared.
static void __thiscall animal_set(uint8_t *self, float v) {
    g_kept_parts++;
    *(float *)(self + 0xb4) = v;
    if (v < *(const float *)0xf264e0 || *(const float *)(self + 0xb4) > *(const float *)((const uint8_t *)ref_interface<0x13ce508>(self + 0xc0) + 0x44)) {
        *(uint32_t *)(self + 0xb4) = 0;
        self[0xb0] = 0;
    }
}
// The passes over a table of references (each looked up once): how many have a part, sums of their values, ...
// Animals::PassA893B0 (0xA893B0): how many of the references (+0xCC, 0x1C bytes, count +0xD0) have a part (id 0x13CDE74).
static int32_t __thiscall animals_count_parts(uint8_t *self) {
    g_kept_parts++;
    int32_t n = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0xd0); i++)
        if (ref_interface<0x13cde74>(*(uint8_t **)(self + 0xcc) + i * 0x1c)) n++;
    return n;
}
// Animal::CountAA08E0 (0xAA08E0): how many entries (+0x30, 0x2C bytes, count +0x34; the reference at +0x10 of each) have
// a part (id 0x13CDF10) and a positive first value.
static int32_t __thiscall animal_count_positive(uint8_t *self) {
    g_kept_parts++;
    int32_t n = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x34); i++) {
        if (!ref_interface<0x13cdf10>(*(uint8_t **)(self + 0x30) + i * 0x2c + 0x10)) continue;
        if (*(const int32_t *)(*(uint8_t **)(self + 0x30) + i * 0x2c) > 0) n++;
    }
    return n;
}
// Animals::PassAE17B0 (0xAE17B0): the sum (kept as a float) of the floats +0x54 of the parts (id 0x13CE570) of the
// references (+0x40, 0x1C bytes, count +0x4C).
static long double __thiscall animals_sum_54(uint8_t *self) {
    g_kept_parts++;
    volatile float sum = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x4c); i++)
        sum = (float)((long double)sum + *(const float *)((const uint8_t *)ref_interface<0x13ce570>(*(uint8_t **)(self + 0x40) + i * 0x1c) + 0x54));
    return sum;
}
// The animal's references (+0x60, 0x1C bytes, count +0x64) to parts with the id 0x13CE704:
// Animal::PassB89570 (0xB89570): whether every one has a part whose +0x94 equals its +0x90.
static bool __thiscall animal_all_full(uint8_t *self) {
    g_kept_parts++;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x64); i++) {
        const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce704>(*(uint8_t **)(self + 0x60) + i * 0x1c);
        if (!p || *(const int32_t *)(p + 0x94) != *(const int32_t *)(p + 0x90)) return false;
    }
    return true;
}
// Animals::PassB89610 (0xB89610): the sum of their +0x94 (those without a part adding nothing).
static int32_t __thiscall animal_sum_94(uint8_t *self) {
    g_kept_parts++;
    uint32_t sum = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x64); i++) {
        const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce704>(*(uint8_t **)(self + 0x60) + i * 0x1c);
        if (p) sum += *(const uint32_t *)(p + 0x94);
    }
    return (int32_t)sum;
}
// Animals::PassB896B0 (0xB896B0): the sum of their +0x90, 3 for each without a part.
static int32_t __thiscall animal_sum_90(uint8_t *self) {
    g_kept_parts++;
    uint32_t sum = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x64); i++) {
        const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce704>(*(uint8_t **)(self + 0x60) + i * 0x1c);
        sum += p ? *(const uint32_t *)(p + 0x90) : 3;
    }
    return (int32_t)sum;
}
static const uint8_t scenery_behaviour_part_original[] = {0x8b, 0x44, 0x24, 0x04, 0x6b, 0xc0, 0x1c, 0x57};
REWRITE("SceneryBehaviour::Part81FB70", 0x81fb70, scenery_behaviour_part_original, &scenery_behaviour_part, &g_kept_parts);
static const uint8_t animal_set_original[] = {0xd9, 0x44, 0x24, 0x04, 0x8b, 0x44, 0x24, 0x04};
REWRITE("Animal::SetADF440", 0xadf440, animal_set_original, &animal_set, &g_kept_parts);
static const uint8_t animals_count_parts_original[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x8d, 0xd0, 0x00, 0x00, 0x00};
REWRITE("Animals::PassA893B0", 0xa893b0, animals_count_parts_original, &animals_count_parts, &g_kept_parts);
static const uint8_t animal_count_positive_original[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x4d, 0x34};
REWRITE("Animal::CountAA08E0", 0xaa08e0, animal_count_positive_original, &animal_count_positive, &g_kept_parts);
static const uint8_t animals_sum_54_original[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x4c};
REWRITE("Animals::PassAE17B0", 0xae17b0, animals_sum_54_original, &animals_sum_54, &g_kept_parts);
static const uint8_t animal_all_full_original[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x64};
REWRITE("Animal::PassB89570", 0xb89570, animal_all_full_original, &animal_all_full, &g_kept_parts);
static const uint8_t animal_sum_94_original[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x4d, 0x64};
REWRITE("Animals::PassB89610", 0xb89610, animal_sum_94_original, &animal_sum_94, &g_kept_parts);
static const uint8_t animal_sum_90_original[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x4d, 0x64};
REWRITE("Animals::PassB896B0", 0xb896b0, animal_sum_90_original, &animal_sum_90, &g_kept_parts);

// Lists of references: nodes {+0 next, +8 the reference}, the list ending at a node whose next is null (not visited).
template <typename F> static inline uint8_t **kept_list_find(uint8_t **node, F f) {
    for (; *node; node = (uint8_t **)*node)
        if (f(node)) return node;
    return nullptr;
}
// Ride::List54C380(key) (0x54C380): marks (bit 2 of +0x40) the parts (id 0x12F5264) of the list +0x48 whose +0x48 is key's
// +4.
static void __thiscall ride_mark_matching(uint8_t *self, const uint8_t *key) {
    g_kept_parts++;
    kept_list_find(*(uint8_t ***)(self + 0x48), [&](uint8_t **n) {
        uint8_t *const p = (uint8_t *)ref_interface<0x12f5264>(n[2]);
        if (p && *(const uint32_t *)(p + 0x48) == *(const uint32_t *)(key + 4)) *(uint32_t *)(p + 0x40) |= 2;
        return false;
    });
}
// Ride::LookUp54DE70(list, unused) (0x54DE70, this unused): looks up the parts (id 0x12F5294) of all the list's
// references.
static void __thiscall ride_look_up_all(void *, uint8_t ***list, uint32_t) {
    g_kept_parts++;
    kept_list_find(*list, [](uint8_t **n) {
        ref_interface<0x12f5294>(n[2]);
        return false;
    });
}
// Ride::List591C20(part) (0x591C20): the node of the list +0x208 whose part (id 0x134288C) is the one given, or null.
static uint8_t **__thiscall ride_node_of(uint8_t *self, void *part) {
    g_kept_parts++;
    return kept_list_find(*(uint8_t ***)(self + 0x208), [&](uint8_t **n) { return ref_interface<0x134288c>(n[2]) == part; });
}
// Ride::List5924D0 (0x5924D0): how many in the list +0x220 have a part (id 0x13427CC) of kind 5 (+0x54).
static int32_t __thiscall ride_count_kind5(uint8_t *self) {
    g_kept_parts++;
    int32_t count = 0;
    kept_list_find(*(uint8_t ***)(self + 0x220), [&](uint8_t **n) {
        if (*(const int32_t *)((const uint8_t *)ref_interface<0x13427cc>(n[2]) + 0x54) == 5) count++;
        return false;
    });
    return count;
}
// Scenery::Check8B2170(object) (0x8B2170): for an object that is on (+0x544), the reference in the list +0x64 whose part
// (id 0x130654C) it is (null references skipped); null otherwise.
static uint8_t *__thiscall scenery_reference_of(uint8_t *self, uint8_t *object) {
    g_kept_parts++;
    if (!object[0x544]) return nullptr;
    uint8_t **const n = kept_list_find(*(uint8_t ***)(self + 0x64), [&](uint8_t **n) { return n[2] && ref_interface<0x130654c>(n[2]) == object; });
    return n ? n[2] : nullptr;
}
// Path::ClearMarks92BE40 (0x92BE40): clears bit 0x10 of +0x40 of the parts (id 0x133A158) of the list +0x6C.
static void __thiscall path_clear_marks(uint8_t *self) {
    g_kept_parts++;
    kept_list_find(*(uint8_t ***)(self + 0x6c), [](uint8_t **n) {
        *(uint32_t *)((uint8_t *)ref_interface<0x133a158>(n[2]) + 0x40) &= ~0x10u;
        return false;
    });
}
// Record::Shared98AE10(any) (0x98AE10, any in cl): whether one of the records of the shared list (0x10F0CE8) that are on
// (+0xFC) is found: any one when `any`, else one without a part (id 0x13CE5EC, reference +0x98).
static bool __fastcall record_shared_any(uint32_t any) {
    g_kept_parts++;
    return kept_list_find(*(uint8_t ***)0x10f0ce8, [&](uint8_t **n) {
               uint8_t *const o = n[2];
               return o[0xfc] && ((uint8_t)any || !ref_interface<0x13ce5ec>(o + 0x98));
           }) != nullptr;
}
// Animal::PlaceAC5CA0 / PlaceAC5D10 (0xAC5CA0, 0xAC5D10): from the part (id 0x13CE3BC, reference +4) and the animal's number
// (byte +0x21): 3 x +0x128 plus the number's remainder by 3, and 3 x +0x12C less a third of the number plus 2.
static int32_t __thiscall animal_place_ac5ca0(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce3bc>(self + 4);
    return (int32_t)(*(const uint32_t *)(p + 0x128) * 3 + self[0x21] % 3);
}
static int32_t __thiscall animal_place_ac5d10(uint8_t *self) {
    g_kept_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce3bc>(self + 4);
    return (int32_t)(*(const uint32_t *)(p + 0x12c) * 3 - self[0x21] / 3 + 2);
}
static const uint8_t ride_mark_matching_original[] = {0x8b, 0x41, 0x48, 0x83, 0x38, 0x00, 0x74, 0x77};
REWRITE("Ride::List54C380", 0x54c380, ride_mark_matching_original, &ride_mark_matching, &g_kept_parts);
static const uint8_t ride_look_up_all_original[] = {0x8b, 0x44, 0x24, 0x04, 0x55, 0x8b, 0x28, 0x83, 0x7d, 0x00, 0x00};
REWRITE("Ride::LookUp54DE70", 0x54de70, ride_look_up_all_original, &ride_look_up_all, &g_kept_parts);
static const uint8_t ride_node_of_original[] = {0x8b, 0x81, 0x08, 0x02, 0x00, 0x00, 0x83, 0x38, 0x00};
REWRITE("Ride::List591C20", 0x591c20, ride_node_of_original, &ride_node_of, &g_kept_parts);
static const uint8_t ride_count_kind5_original[] = {0x8b, 0x81, 0x20, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("Ride::List5924D0", 0x5924d0, ride_count_kind5_original, &ride_count_kind5, &g_kept_parts);
static const uint8_t scenery_reference_of_original[] = {0x8b, 0x44, 0x24, 0x04, 0x8a, 0x90, 0x44, 0x05, 0x00, 0x00};
REWRITE("Scenery::Check8B2170", 0x8b2170, scenery_reference_of_original, &scenery_reference_of, &g_kept_parts);
static const uint8_t path_clear_marks_original[] = {0x55, 0x8b, 0x69, 0x6c, 0x83, 0x7d, 0x00, 0x00};
REWRITE("Path::ClearMarks92BE40", 0x92be40, path_clear_marks_original, &path_clear_marks, &g_kept_parts);
static const uint8_t record_shared_any_original[] = {0xa1, 0xe8, 0x0c, 0x0f, 0x01, 0x53, 0x55, 0x8a, 0xd9};
REWRITE("Record::Shared98AE10", 0x98ae10, record_shared_any_original, &record_shared_any, &g_kept_parts);
static const uint8_t animal_place_ac5ca0_original[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0};
REWRITE("Animal::PlaceAC5CA0", 0xac5ca0, animal_place_ac5ca0_original, &animal_place_ac5ca0, &g_kept_parts);
static const uint8_t animal_place_ac5d10_original[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0};
REWRITE("Animal::PlaceAC5D10", 0xac5d10, animal_place_ac5d10_original, &animal_place_ac5d10, &g_kept_parts);

// ---- Parts of parts: a part found (through a handle, or kept) and then the part of that one ----------------------------
// The interface by the id in the global at `id` of an object itself (its class from virtual slot 1, as find_interface).
static inline void *object_part(uint8_t *object, const int32_t *id) {
    if (!object) return nullptr;
    ClassInterfaces *c = ((ClassInterfaces * (__fastcall *)(void *))(*(void ***)object)[1])(object);
    if (!c || *id >= c->count || !c->by_id[*id]) return nullptr;
    return object + c->by_id[*id]->offset;
}
static volatile long g_part_parts;
// Ride::Part552850 (0x552850): the part (id 0x12F5544) of the part (id 0x12F51B4) of the object the handle +0x44 holds.
static void *__thiscall ride_part_of_part(uint8_t *self) {
    g_part_parts++;
    return object_part((uint8_t *)find_interface(*(uint8_t **)(self + 0x44), (const int32_t *)0x12f51b4), (const int32_t *)0x12f5544);
}
// Scenery::Part8752E0(unused, object) (0x8752E0, this unused): false when the object's handle +0xBC leads to a part (id
// 0x130BBEC) that has a part of its own (id 0x12F561C); true otherwise.
static bool __thiscall scenery_lacks_part(void *, uint32_t, uint8_t *object) {
    g_part_parts++;
    return !object_part((uint8_t *)find_interface(*(uint8_t **)(object + 0xbc), (const int32_t *)0x130bbec), (const int32_t *)0x12f561c);
}
// Animals::UpdateB1ED30 (0xB1ED30): marks (+0xDA) the part (id 0x13CE810) of the kept part (id 0x13CEE84, reference
// +0x114), when both are there.
static void __thiscall animals_mark_part(uint8_t *self) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)object_part((uint8_t *)ref_interface<0x13cee84>(self + 0x114), (const int32_t *)0x13ce810);
    if (p) p[0xda] = 1;
}
// WildAnimal::SlotB44FF0 (0xB44FF0): with a slot (+0x78 not negative), the part (id 0x13D0138) of the kept part (id
// 0x13D0058) of the reference +0x7C points to; null otherwise.
static void *__thiscall wild_animal_slot_part(uint8_t *self) {
    g_part_parts++;
    if (*(const int32_t *)(self + 0x78) < 0) return nullptr;
    return object_part((uint8_t *)ref_interface<0x13d0058>(*(uint8_t **)(self + 0x7c)), (const int32_t *)0x13d0138);
}
// WildAnimal::CachedB451C0 / UpdateB45270(on) (0xB451C0, 0xB45270): the flag +0x90 of the kept part (id 0x13D0168,
// reference +0x5C): whether it is set (0 without a part), and setting it.
static uint32_t __thiscall wild_animal_flag90(uint8_t *self) {
    g_part_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x13d0168>(self + 0x5c);
    return p && p[0x90] ? 1 : 0;
}
static void __thiscall wild_animal_set_flag90(uint8_t *self, uint32_t on) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)ref_interface<0x13d0168>(self + 0x5c);
    if (p) p[0x90] = (uint8_t)on;
}
// Ride::Time561180 (0x561180): the kept part (id 0x12F5608) of the reference +0x80 while the time +0x70 is from 0, else
// (below 0, or NaN) of the reference +0x9C.
static void *__thiscall ride_part_by_time(uint8_t *self) {
    g_part_parts++;
    if (!(*(const float *)(self + 0x70) >= *(const float *)0xf264e0)) return ref_interface<0x12f5608>(self + 0x9c);
    return ref_interface<0x12f5608>(self + 0x80);
}
// SceneryBehaviour::Check8152A0(other) (0x8152A0): whether two references (both kept, id 0x130B540) give the same part
// and have the same +0x1C.
static uint32_t __thiscall scenery_behaviour_same(uint8_t *self, uint8_t *other) {
    g_part_parts++;
    void *const a = ref_interface<0x130b540>(self);
    return a == ref_interface<0x130b540>(other) && *(const uint32_t *)(self + 0x1c) == *(const uint32_t *)(other + 0x1c) ? 1 : 0;
}
// Animal::PartB12D40(out) (0xB12D40): with a part (id 0x13CE74C) of the handle +0x84's object, out gets the 16 dwords (a
// matrix) its virtual slot 1 gives (handed a 16-byte aligned place to make them in); false without one.
static bool __thiscall animal_part_matrix(uint8_t *self, uint32_t *out) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)find_interface(*(uint8_t **)(self + 0x84), (const int32_t *)0x13ce74c);
    if (!p) return false;
    alignas(16) uint32_t room[16];
    const uint32_t *const m = ((const uint32_t *(__thiscall *)(void *, uint32_t *))(*(void ***)p)[1])(p, room);
    for (int i = 0; i < 16; i++) out[i] = m[i];
    return true;
}
// Window::Check9C1A20 (0x9C1A20): a tenth (rounded toward 0) of +0xC4 of the kept part (id 0x1341524, reference +0x110);
// 0 without one.
static int32_t __thiscall window_tenth(uint8_t *self) {
    g_part_parts++;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x1341524>(self + 0x110);
    return p ? *(const int32_t *)(p + 0xc4) / 10 : 0;
}
// Ride::Check4DF670 (0x4DF670): by the kind +0x250 and the kept part (id 0x12F4B54, reference +0x34): kind 1, 0x12F8A2C's
// value when the part's +0x380 is positive, else 0x12FAAA8's; kind 0, 0x13056F0's when its +0x388 is positive, else
// 0x12FA2C8's; 0 for other kinds.
static uint32_t __thiscall ride_kind_value(uint8_t *self) {
    g_part_parts++;
    const int32_t kind = *(const int32_t *)(self + 0x250);
    if (kind != 0 && kind != 1) return 0;
    const uint8_t *const p = (const uint8_t *)ref_interface<0x12f4b54>(self + 0x34);
    if (kind == 1) return p && *(const int32_t *)(p + 0x380) > 0 ? *(const uint32_t *)0x12f8a2c : *(const uint32_t *)0x12faaa8;
    return p && *(const int32_t *)(p + 0x388) > 0 ? *(const uint32_t *)0x13056f0 : *(const uint32_t *)0x12fa2c8;
}
// GuestGroup::Part783DA0(value) (0x783DA0): hands each of its seven listeners (+0xE8, null ones skipped) the kept part (id
// 0x1309020, reference +0x104, looked up when the first is called) and the value (their virtual slot 1).
static uint32_t __thiscall guest_group_tell(uint8_t *self, uint32_t value) {
    g_part_parts++;
    for (int i = 0; i < 7; i++) {
        uint8_t *const l = ((uint8_t **)(self + 0xe8))[i];
        if (!l) continue;
        void *const part = ref_interface<0x1309020>(self + 0x104);
        ((void(__thiscall *)(void *, void *, uint32_t))(*(void ***)l)[1])(l, part, value);
    }
    return 0;
}
static const uint8_t ride_part_of_part_original[] = {0x8b, 0x41, 0x44, 0x56, 0x57, 0x8b, 0x78, 0x0c};
REWRITE("Ride::Part552850", 0x552850, ride_part_of_part_original, &ride_part_of_part, &g_part_parts);
static const uint8_t scenery_lacks_part_original[] = {0x8b, 0x44, 0x24, 0x08, 0x8b, 0x88, 0xbc, 0x00, 0x00, 0x00};
REWRITE("Scenery::Part8752E0", 0x8752e0, scenery_lacks_part_original, &scenery_lacks_part, &g_part_parts);
static const uint8_t animals_mark_part_original[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x2c, 0x01, 0x00, 0x00};
REWRITE("Animals::UpdateB1ED30", 0xb1ed30, animals_mark_part_original, &animals_mark_part, &g_part_parts);
static const uint8_t wild_animal_slot_part_original[] = {0x8b, 0x41, 0x78, 0x85, 0xc0, 0x7c, 0x7a, 0x56};
REWRITE("WildAnimal::SlotB44FF0", 0xb44ff0, wild_animal_slot_part_original, &wild_animal_slot_part, &g_part_parts);
static const uint8_t wild_animal_flag90_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x74, 0x84, 0xc0};
REWRITE("WildAnimal::CachedB451C0", 0xb451c0, wild_animal_flag90_original, &wild_animal_flag90, &g_part_parts);
static const uint8_t wild_animal_set_flag90_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x74, 0x84, 0xc0};
REWRITE("WildAnimal::UpdateB45270", 0xb45270, wild_animal_set_flag90_original, &wild_animal_set_flag90, &g_part_parts);
static const uint8_t ride_part_by_time_original[] = {0x56, 0x57, 0x8b, 0xf9, 0xd9, 0x47, 0x70, 0xd8, 0x1d, 0xe0, 0x64, 0xf2, 0x00};
REWRITE("Ride::Time561180", 0x561180, ride_part_by_time_original, &ride_part_by_time, &g_part_parts);
static const uint8_t scenery_behaviour_same_original[] = {0x55, 0x8b, 0xe9, 0x8a, 0x45, 0x18, 0x84, 0xc0};
REWRITE("SceneryBehaviour::Check8152A0", 0x8152a0, scenery_behaviour_same_original, &scenery_behaviour_same, &g_part_parts);
static const uint8_t animal_part_matrix_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c};
REWRITE("Animal::PartB12D40", 0xb12d40, animal_part_matrix_original, &animal_part_matrix, &g_part_parts);
static const uint8_t window_tenth_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x28, 0x01, 0x00, 0x00};
REWRITE("Window::Check9C1A20", 0x9c1a20, window_tenth_original, &window_tenth, &g_part_parts);
static const uint8_t ride_kind_value_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x50, 0x02, 0x00, 0x00};
REWRITE("Ride::Check4DF670", 0x4df670, ride_kind_value_original, &ride_kind_value, &g_part_parts);
static const uint8_t guest_group_tell_original[] = {0x51, 0x53, 0x8b, 0x5c, 0x24, 0x0c, 0x55, 0x56};
REWRITE("GuestGroup::Part783DA0", 0x783da0, guest_group_tell_original, &guest_group_tell, &g_part_parts);

// A float moved through the FPU, as the game moves it (a signalling NaN comes out quiet).
static inline void fpu_move(float *to, const float *from) { __asm__("flds %1\n\tfstps %0" : "=m"(*to) : "m"(*from)); }
// Bird::CheckA11570 / CheckA11680 (0xA11570, 0xA11680): with the kept part (id 0x1342680, reference +0x120 / +0x13C), sets
// the state (+0x68 0x200, +0x6C 4 / 3, +0x70 0) and takes the part's point (+0xB0, +0xB4 floats, +0xB8) into +0xF0; gives
// the part's +0x80 (0 without one).
template <uint32_t REF, int32_t KIND> static uint8_t *__thiscall bird_take_point(uint8_t *self) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)ref_interface<0x1342680>(self + REF);
    if (!p) return nullptr;
    *(uint32_t *)(self + 0x68) = 0x200, *(int32_t *)(self + 0x6c) = KIND, *(uint32_t *)(self + 0x70) = 0;
    fpu_move((float *)(self + 0xf0), (const float *)(p + 0xb0));
    *(uint32_t *)(self + 0xf8) = *(const uint32_t *)(p + 0xb8);
    fpu_move((float *)(self + 0xf4), (const float *)(p + 0xb4));
    return p + 0x80;
}
// Animal::CountA896B0 / CountA897D0 (0xA896B0, 0xA897D0): the average (rounded toward 0) of +0x80 / +0x84 of the parts (id
// 0x13CDE74) of the references (+0xCC, 0x1C bytes, count +0xD0), over those with a part; 0 when none has one.
template <uint32_t FIELD> static int32_t __thiscall animal_average(uint8_t *self) {
    g_part_parts++;
    int32_t sum = 0, n = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0xd0); i++) {
        const uint8_t *const p = (const uint8_t *)ref_interface<0x13cde74>(*(uint8_t **)(self + 0xcc) + i * 0x1c);
        if (!p) continue;
        sum = (int32_t)((uint32_t)sum + *(const uint32_t *)(p + FIELD));
        n++;
    }
    return n > 0 ? sum / n : sum;
}
// Animal::CheckA8A150 (0xA8A150): whether one of the same references has a part with 2 at +0x70.
static bool __thiscall animal_any_kind2(uint8_t *self) {
    g_part_parts++;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0xd0); i++) {
        const uint8_t *const p = (const uint8_t *)ref_interface<0x13cde74>(*(uint8_t **)(self + 0xcc) + i * 0x1c);
        if (p && *(const int32_t *)(p + 0x70) == 2) return true;
    }
    return false;
}
// Graph::UpdateACAFE0 (0xACAFE0): the kept part's (id 0x13CE468, reference +0xE8) colour +0x40 becomes the bytes +0x114,
// +0x108, +0x10C, +0x110 (from the top; all of +0x114 shifted in).
static void __thiscall graph_set_colour(uint8_t *self) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)ref_interface<0x13ce468>(self + 0xe8);
    if (!p) return;
    uint32_t c = (*(const uint32_t *)(self + 0x108) & 0xff) | *(const uint32_t *)(self + 0x114) << 8;
    c = c << 8 | (*(const uint32_t *)(self + 0x10c) & 0xff);
    c = c << 8 | (*(const uint32_t *)(self + 0x110) & 0xff);
    *(uint32_t *)(p + 0x40) = c;
}
// Animal::ValueAF11A0 (0xAF11A0): the sum (kept as a float) of the floats +0xBC of the parts (id 0x13CE600) of the
// references (+0x4C, 0x1C bytes, count +0x50), those without one skipped.
static long double __thiscall animal_sum_bc(uint8_t *self) {
    g_part_parts++;
    volatile float sum = 0;
    for (int32_t i = 0; i < *(const int32_t *)(self + 0x50); i++) {
        const uint8_t *const p = (const uint8_t *)ref_interface<0x13ce600>(*(uint8_t **)(self + 0x4c) + i * 0x1c);
        if (p) sum = (float)((long double)sum + *(const float *)(p + 0xbc));
    }
    return sum;
}
static const uint8_t bird_take_point_a_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x38, 0x01};
static const uint8_t bird_take_point_b_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x54, 0x01};
REWRITE("Bird::CheckA11570", 0xa11570, bird_take_point_a_original, (&bird_take_point<0x120, 4>), &g_part_parts);
REWRITE("Bird::CheckA11680", 0xa11680, bird_take_point_b_original, (&bird_take_point<0x13c, 3>), &g_part_parts);
static const uint8_t animal_average_original[] = {0x83, 0xec, 0x0c, 0x55, 0x33, 0xc0, 0x8b, 0xe9, 0x39, 0x85, 0xd0, 0x00, 0x00, 0x00};
REWRITE("Animal::CountA896B0", 0xa896b0, animal_average_original, (&animal_average<0x80>), &g_part_parts);
REWRITE("Animal::CountA897D0", 0xa897d0, animal_average_original, (&animal_average<0x84>), &g_part_parts);
static const uint8_t animal_any_kind2_original[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xd0, 0x00, 0x00, 0x00};
REWRITE("Animal::CheckA8A150", 0xa8a150, animal_any_kind2_original, &animal_any_kind2, &g_part_parts);
static const uint8_t graph_set_colour_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00};
REWRITE("Graph::UpdateACAFE0", 0xacafe0, graph_set_colour_original, &graph_set_colour, &g_part_parts);
static const uint8_t animal_sum_bc_original[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x50};
REWRITE("Animal::ValueAF11A0", 0xaf11a0, animal_sum_bc_original, &animal_sum_bc, &g_part_parts);

// Bird::ValueA14D90 / ValueA14EF0 (0xA14D90, 0xA14EF0): with the kept part (id 0x134269C, reference +0x110 / +0x12C),
// takes its state (+0x68; +0x6C and +0x70 cleared) and its point (+0xB0, +0xB4 floats, +0xB8) into +0xF0; gives the
// part's +0x80 (0 without one).
template <uint32_t REF> static uint8_t *__thiscall bird_follow(uint8_t *self) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)ref_interface<0x134269c>(self + REF);
    if (!p) return nullptr;
    *(uint32_t *)(self + 0x68) = *(const uint32_t *)(p + 0x68), *(uint32_t *)(self + 0x6c) = 0, *(uint32_t *)(self + 0x70) = 0;
    fpu_move((float *)(self + 0xf0), (const float *)(p + 0xb0));
    *(uint32_t *)(self + 0xf8) = *(const uint32_t *)(p + 0xb8);
    fpu_move((float *)(self + 0xf4), (const float *)(p + 0xb4));
    return p + 0x80;
}
// WildAnimal::SlotB45080 / SlotB45520 (0xB45080, 0xB45520): the first of the slots 0 to +0x78 (references +0x7C, 0x1C
// bytes) whose kept part (id 0x13D0058) has a part of its own (id 0x13D00C0 / 0x13CE834); then the reference +0x84. The
// first gives the slot found (the one past the last for +0x84's, 0 with no slots) or -1; the second whether one was found.
template <uint32_t ID2> static int32_t wild_animal_find_slot(uint8_t *self) {
    int32_t i = 0;
    if (*(const int32_t *)(self + 0x78) >= 0)
        for (; i <= *(const int32_t *)(self + 0x78); i++)
            if (object_part((uint8_t *)ref_interface<0x13d0058>(*(uint8_t **)(self + 0x7c) + i * 0x1c), (const int32_t *)ID2)) return i;
    return object_part((uint8_t *)ref_interface<0x13d0058>(self + 0x84), (const int32_t *)ID2) ? i : -1;
}
static int32_t __thiscall wild_animal_slot_b45080(uint8_t *self) {
    g_part_parts++;
    return wild_animal_find_slot<0x13d00c0>(self);
}
static bool __thiscall wild_animal_slot_b45520(uint8_t *self) {
    g_part_parts++;
    return wild_animal_find_slot<0x13ce834>(self) != -1;
}
// Animal::CheckA7C6A0(out, unused) (0xA7C6A0): through the kept part (id 0x130BBEC, reference +0x6C) and that one's kept
// part (id 0x130B5C8, reference +0x94 of it): out gets, for each axis, (+0x110 + +0x100) x 0xF264E0's - +0xF0 x
// 0xF2784C's + +0x120 (as the FPU works it); false without the second part.
static bool __thiscall animal_track_point(uint8_t *self, float *out, uint32_t) {
    g_part_parts++;
    uint8_t *const p = (uint8_t *)ref_interface<0x130bbec>(self + 0x6c);
    const uint8_t *const q = (const uint8_t *)ref_interface<0x130b5c8>(p + 0x94);
    if (!q) return false;
    const long double k0 = *(const float *)0xf264e0, k1 = *(const float *)0xf2784c;
    long double v[3];
    for (int a = 0; a < 3; a++) {
        const float *const f = (const float *)q;
        const long double t = ((long double)f[(0x110 >> 2) + a] + f[(0x100 >> 2) + a]) * k0;
        v[a] = t - (long double)f[(0xf0 >> 2) + a] * k1 + f[(0x120 >> 2) + a];
    }
    for (int a = 0; a < 3; a++) out[a] = (float)v[a];
    return true;
}
// TrackPiece::Step5D6410(piece, forward) (0x5D6410, this unused): from the piece, follows the kept next (forward: id
// 0x12F5608, reference +0x158) or previous (reference +0x174) piece until one marked (+0x234), which it gives; null at an
// end or back at the start.
static uint8_t *__thiscall track_piece_find_marked(void *, uint8_t *piece, uint32_t forward) {
    g_part_parts++;
    if (!piece) return nullptr;
    uint8_t *p = piece;
    for (;;) {
        p = (uint8_t *)ref_interface<0x12f5608>(p + ((uint8_t)forward ? 0x158 : 0x174));
        if (!p) return nullptr;
        if (p[0x234]) return p;
        if (p == piece) return nullptr;
    }
}
static const uint8_t bird_follow_a_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x28, 0x01};
static const uint8_t bird_follow_b_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x44, 0x01};
REWRITE("Bird::ValueA14D90", 0xa14d90, bird_follow_a_original, (&bird_follow<0x110>), &g_part_parts);
REWRITE("Bird::ValueA14EF0", 0xa14ef0, bird_follow_b_original, (&bird_follow<0x12c>), &g_part_parts);
static const uint8_t wild_animal_slot_b45080_original[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x45, 0x78};
REWRITE("WildAnimal::SlotB45080", 0xb45080, wild_animal_slot_b45080_original, &wild_animal_slot_b45080, &g_part_parts);
static const uint8_t wild_animal_slot_b45520_original[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x78};
REWRITE("WildAnimal::SlotB45520", 0xb45520, wild_animal_slot_b45520_original, &wild_animal_slot_b45520, &g_part_parts);
static const uint8_t animal_track_point_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x08};
REWRITE("Animal::CheckA7C6A0", 0xa7c6a0, animal_track_point_original, &animal_track_point, &g_part_parts);
static const uint8_t track_piece_find_marked_original[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x85, 0xed};
REWRITE("TrackPiece::Step5D6410", 0x5d6410, track_piece_find_marked_original, &track_piece_find_marked, &g_part_parts);
