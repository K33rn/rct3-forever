// More game functions written by hand, one at a time (each from what it does: see its comment). Tests in
// tools/equiv/tests/hand4.inc.
#include "wave.h"

// A float moved through the FPU, as the game moves it (a signalling NaN comes out quiet).
static inline void fpu_move(float *to, const float *from) { __asm__("flds %1\n\tfstps %0" : "=m"(*to) : "m"(*from)); }
// a virtual function: slot `offset` (in bytes) of the object's table
template <class F> static F h4_slot(const void *object, uint32_t offset) { return *(F *)(*(const uint8_t *const *)object + offset); }

// ---- ManagedObject::Activate (0x800860): sets a managed object up the first time, then runs its slot 3 ---------------------
// Bit 1 of the flags (+0x2C) says it has been set up: when clear, the bit is set and slot 2 (set up) runs. Then bit 0 is set
// (the flags read again, after slot 2) and slot 3 runs; what it gives back is given back.
static volatile long g_activates;
static uint64_t __thiscall managedobject_activate(uint8_t *self) {
    g_activates++;
    uint32_t *const flags = (uint32_t *)(self + 0x2c);
    if (!(*flags & 2)) {
        *flags |= 2;
        h4_slot<void(__thiscall *)(void *)>(self, 8)(self);
    }
    *flags |= 1;
    return h4_slot<uint64_t(__thiscall *)(void *)>(self, 0xc)(self);
}
static const uint8_t managedobject_activate_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x2c, 0x8b, 0xc8, 0xd1, 0xe9, 0xf6, 0xc1};
REWRITE("ManagedObject::Activate", 0x800860, managedobject_activate_original, &managedobject_activate, &g_activates);

// ---- Window::HandleEvent(a, b) (0x6AD520): the window's own handler (slot 0x31), else its parent's HandleEvent (slot 0x30) --
// Gives what the last handler asked gave (the own one's whole eax when it handled the event, al set, or there is no parent at
// +0x3C).
static volatile long g_window_events;
static uint32_t __thiscall window_handleevent(uint8_t *self, uint32_t a, uint32_t b) {
    g_window_events++;
    const uint32_t handled = h4_slot<uint32_t(__thiscall *)(void *, uint32_t, uint32_t)>(self, 0xc4)(self, a, b);
    void *const parent = *(void **)(self + 0x3c);
    if ((uint8_t)handled || !parent) return handled;
    return h4_slot<uint32_t(__thiscall *)(void *, uint32_t, uint32_t)>(parent, 0xc0)(parent, a, b);
}
static const uint8_t window_handleevent_original[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x14, 0x8b};
REWRITE("Window::HandleEvent", 0x6ad520, window_handleevent_original, &window_handleevent, &g_window_events);

// ---- Window::SetRelationAndLayout(relation, to, rect) (0x6B1640): lays the window out in rect (0x6AFAF0), then sets its ------
// relation to another window (0x6B1330); gives what that gives.
static volatile long g_relation_layouts;
static uint32_t __thiscall window_setrelationandlayout(void *self, uint32_t relation, uint32_t to, uint32_t rect) {
    g_relation_layouts++;
    ((void(__thiscall *)(void *, uint32_t))0x6afaf0)(self, rect);
    return ((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))0x6b1330)(self, relation, to);
}
static const uint8_t window_setrelationandlayout_original[] = {0x8b, 0x44, 0x24, 0x0c, 0x56, 0x50, 0x8b, 0xf1, 0xe8, 0xa3, 0xe4, 0xff};
REWRITE("Window::SetRelationAndLayout", 0x6b1640, window_setrelationandlayout_original, &window_setrelationandlayout, &g_relation_layouts);

// ---- Window::ZeroPair(out) (0x6ACDA0): puts (0, 0) where asked and gives that place --------------------------------------
static volatile long g_zero_pairs;
static uint32_t *__thiscall window_zeropair(void *, uint32_t *out) {
    g_zero_pairs++;
    out[0] = 0, out[1] = 0;
    return out;
}
static const uint8_t window_zeropair_original[] = {0x8b, 0x44, 0x24, 0x04, 0xc7, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc7, 0x40};
REWRITE("Window::ZeroPair", 0x6acda0, window_zeropair_original, &window_zeropair, &g_zero_pairs);

// ---- Window::Thunk67B3C0(item, b) (0x67B4B0): 0x67B3C0 with the item's value at +8 and b ---------------------------------
static volatile long g_thunk_67b3c0;
static uint32_t __thiscall window_thunk_67b3c0(void *self, const uint8_t *item, uint32_t b) {
    g_thunk_67b3c0++;
    return ((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))0x67b3c0)(self, *(const uint32_t *)(item + 8), b);
}
static const uint8_t window_thunk_67b3c0_original[] = {0x8b, 0x54, 0x24, 0x04, 0x8b, 0x42, 0x08, 0x89, 0x44, 0x24, 0x04, 0xe9};
REWRITE("Window::Thunk67B3C0", 0x67b4b0, window_thunk_67b3c0_original, &window_thunk_67b3c0, &g_thunk_67b3c0);

// ---- Button::SetSingleImage(image, last) (0x67B800): Button::SetImages (0x67B710) with the same image for all six states ----
static volatile long g_single_images;
static uint32_t __thiscall button_setsingleimage(void *self, uint32_t image, uint32_t last) {
    g_single_images++;
    return ((uint32_t(__thiscall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x67b710)(
        self, image, image, image, image, image, image, last);
}
static const uint8_t button_setsingleimage_original[] = {0x8b, 0x44, 0x24, 0x08, 0x50, 0x8b, 0x44, 0x24, 0x08, 0x50, 0x50, 0x50};
REWRITE("Button::SetSingleImage", 0x67b800, button_setsingleimage_original, &button_setsingleimage, &g_single_images);

// ---- Window::SetValueEC(v) (0x67A8A0): keeps v at +0xEC and calls the window's slot 57 (what it gives is given back) ------
static volatile long g_values_ec;
static uint32_t __thiscall window_setvalueec(uint8_t *self, uint32_t v) {
    g_values_ec++;
    *(uint32_t *)(self + 0xec) = v;
    return h4_slot<uint32_t(__thiscall *)(void *)>(self, 0xe4)(self);
}
static const uint8_t window_setvalueec_original[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x11, 0x89, 0x81, 0xec, 0x00, 0x00, 0x00};
REWRITE("Window::SetValueEC", 0x67a8a0, window_setvalueec_original, &window_setvalueec, &g_values_ec);

// ---- RunUntilDone(a, b, c) (0xCD23A0, a in ecx, b in edx): Resource::FindCD21E0 again and again until it gives -1 ----------
// Each round is given the last round's answer (0 the first time) and b in registers, a and c on the stack. Gives -1.
static volatile long g_run_until_done;
static int32_t __fastcall rununtildone(int32_t a, int32_t b, int32_t c) {
    g_run_until_done++;
    int32_t last = 0;
    do last = ((int32_t(__fastcall *)(int32_t, int32_t, int32_t, int32_t))0xcd21e0)(last, b, a, c);
    while (last != -1);
    return last;
}
static const uint8_t rununtildone_original[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x56, 0x57, 0x8b, 0xf2, 0x8b, 0xf9, 0x33};
REWRITE("RunUntilDone", 0xcd23a0, rununtildone_original, &rununtildone, &g_run_until_done);

// ---- Table2C::Value(n) (0x40C380) and Effect::Entry40C3A0(n) (0x40C3A0): a value of entry n of the table at +0x2C ---------
// Entries are 36 bytes; the first gives the one at +8, the second the one at +0xC.
static volatile long g_table2c_values, g_table2c_entries;
static uint32_t table2c_field(const uint8_t *self, uint32_t n, uint32_t at) {
    return *(const uint32_t *)(*(const uint8_t *const *)(self + 0x2c) + n * 36 + at);
}
static uint32_t __thiscall table2c_value(const uint8_t *self, uint32_t n) {
    g_table2c_values++;
    return table2c_field(self, n, 8);
}
static uint32_t __thiscall table2c_entry_c(const uint8_t *self, uint32_t n) {
    g_table2c_entries++;
    return table2c_field(self, n, 0xc);
}
static const uint8_t table2c_value_original[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x49, 0x2c, 0x8d, 0x04, 0xc0, 0x8b, 0x44};
REWRITE("Table2C::Value", 0x40c380, table2c_value_original, &table2c_value, &g_table2c_values);
REWRITE("Effect::Entry40C3A0", 0x40c3a0, table2c_value_original, &table2c_entry_c, &g_table2c_entries);

// ---- Forwarder::Slot3(v) (0x4042D0): slot 3 of the object at +4 with v; gives v -------------------------------------------
static volatile long g_forward_slot3;
static uint32_t __thiscall forwarder_slot3(uint8_t *self, uint32_t v) {
    g_forward_slot3++;
    void *const to = *(void **)(self + 4);
    h4_slot<void(__thiscall *)(void *, uint32_t)>(to, 0xc)(to, v);
    return v;
}
static const uint8_t forwarder_slot3_original[] = {0x51, 0x8b, 0x49, 0x04, 0x8b, 0x01, 0x56, 0x8b, 0x74, 0x24, 0x0c, 0x56};
REWRITE("Forwarder::Slot3", 0x4042d0, forwarder_slot3_original, &forwarder_slot3, &g_forward_slot3);

// ---- Window::DeleteChild40(unused) (0x63ACB0): deletes the window kept at +0x40, if any (deleting destructor with 1), ------
// then 0x6A1E20 on this window; gives what that gives.
static volatile long g_delete_child40;
static uint32_t __thiscall window_deletechild40(uint8_t *self, uint32_t) {
    g_delete_child40++;
    void *const child = *(void **)(self + 0x40);
    if (child) h4_slot<void(__thiscall *)(void *, uint32_t)>(child, 0)(child, 1);
    return ((uint32_t(__thiscall *)(void *))0x6a1e20)(self);
}
static const uint8_t window_deletechild40_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x40, 0x85, 0xc9, 0x74, 0x06, 0x8b, 0x01};
REWRITE("Window::DeleteChild40", 0x63acb0, window_deletechild40_original, &window_deletechild40, &g_delete_child40);

// ---- Window::ChildrenSlot4ThenDelete (0x63AA90): passes slot 4 on to every child (0x6AFD90), then deletes the window ------
// (its deleting destructor with 1) unless it is null; gives what the last call gave.
static volatile long g_children_then_delete;
static uint32_t __thiscall window_childrenslot4thendelete(void *self) {
    g_children_then_delete++;
    const uint32_t r = ((uint32_t(__thiscall *)(void *))0x6afd90)(self);
    if (!self) return r;
    return h4_slot<uint32_t(__thiscall *)(void *, uint32_t)>(self, 0)(self, 1);
}
static const uint8_t window_childrenslot4thendelete_original[] = {0x56, 0x8b, 0xf1, 0xe8, 0xf8, 0x52, 0x07, 0x00, 0x85, 0xf6, 0x74, 0x08};
REWRITE("Window::ChildrenSlot4ThenDelete", 0x63aa90, window_childrenslot4thendelete_original, &window_childrenslot4thendelete, &g_children_then_delete);

// ---- String::~String (0xBEC5E0): frees the text (+0) when the string owns it (byte +8), with the aligned free 0xBCE010 ------
static volatile long g_string_dtors;
static void __thiscall string_dtor(uint8_t *self) {
    g_string_dtors++;
    if (self[8]) ((void(__cdecl *)(void *))0xbce010)(*(void **)self);
}
static const uint8_t string_dtor_original[] = {0x8a, 0x41, 0x08, 0x84, 0xc0, 0x74, 0x09, 0x8b, 0x01, 0x50, 0xe8, 0x21};
REWRITE("String::~String", 0xbec5e0, string_dtor_original, &string_dtor, &g_string_dtors);

// ---- Window::Set10C(v) (0x6A3120) and Window::SetPairE4(a, b) (0x6A2B80): keep values and clear flag 0x1000000 of +0x94 ---
// Set10C keeps v at +0x10C and gives it; SetPairE4 keeps a at +0xE4 and b at +0xE8 and gives the new flags.
static volatile long g_set_10c, g_set_pair_e4;
static uint32_t __thiscall window_set10c(uint8_t *self, uint32_t v) {
    g_set_10c++;
    *(uint32_t *)(self + 0x10c) = v;
    *(uint32_t *)(self + 0x94) &= ~0x1000000u;
    return v;
}
static uint32_t __thiscall window_setpaire4(uint8_t *self, uint32_t a, uint32_t b) {
    g_set_pair_e4++;
    *(uint32_t *)(self + 0xe4) = a;
    *(uint32_t *)(self + 0xe8) = b;
    return *(uint32_t *)(self + 0x94) &= ~0x1000000u;
}
static const uint8_t window_set10c_original[] = {0x8b, 0x44, 0x24, 0x04, 0x89, 0x81, 0x0c, 0x01, 0x00, 0x00, 0x81, 0xa1};
static const uint8_t window_setpaire4_original[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x54, 0x24, 0x08, 0x89, 0x81, 0xe4, 0x00};
REWRITE("Window::Set10C", 0x6a3120, window_set10c_original, &window_set10c, &g_set_10c);
REWRITE("Window::SetPairE4", 0x6a2b80, window_setpaire4_original, &window_setpaire4, &g_set_pair_e4);

// ---- Flags::Set20Clear21(unused) (0xCE4770): sets the byte at +0x20 and clears the one at +0x21 --------------------------
static volatile long g_set20_clear21;
static void __thiscall flags_set20clear21(uint8_t *self, uint32_t) {
    g_set20_clear21++;
    self[0x21] = 0;
    self[0x20] = 1;
}
static const uint8_t flags_set20clear21_original[] = {0xc6, 0x41, 0x21, 0x00, 0xc6, 0x41, 0x20, 0x01, 0xc2, 0x04, 0x00};
REWRITE("Flags::Set20Clear21", 0xce4770, flags_set20clear21_original, &flags_set20clear21, &g_set20_clear21);

// ---- Window::SetOffsets148(x, y) (0x6A7920): the window at +0xE4 gets x at +0x148 and y at +0x14C (each a signed byte) ------
// Gives that window.
static volatile long g_offsets_148;
static uint8_t *__thiscall window_setoffsets148(uint8_t *self, uint32_t x, uint32_t y) {
    g_offsets_148++;
    uint8_t *const inner = *(uint8_t **)(self + 0xe4);
    *(int32_t *)(inner + 0x148) = (int8_t)x;
    *(int32_t *)(inner + 0x14c) = (int8_t)y;
    return inner;
}
static const uint8_t window_setoffsets148_original[] = {0x8b, 0x81, 0xe4, 0x00, 0x00, 0x00, 0x0f, 0xbe, 0x4c, 0x24, 0x04, 0x0f};
REWRITE("Window::SetOffsets148", 0x6a7920, window_setoffsets148_original, &window_setoffsets148, &g_offsets_148);

// ---- Zero6 (0x843900) and Buffer16::Buffer16 (0x7E50E0): clear a header; give it ----------------------------------------
// Zero6 clears six dwords; Buffer16 clears its block pointer and the three 16-bit counts after it.
static volatile long g_zero6, g_buffer16;
static uint32_t *__thiscall zero6(uint32_t *self) {
    g_zero6++;
    for (int k = 0; k < 6; k++) self[k] = 0;
    return self;
}
static uint8_t *__thiscall buffer16_ctor(uint8_t *self) {
    g_buffer16++;
    *(uint32_t *)self = 0;
    *(uint16_t *)(self + 4) = 0, *(uint16_t *)(self + 6) = 0, *(uint16_t *)(self + 8) = 0;
    return self;
}
static const uint8_t zero6_original[] = {0x8b, 0xc1, 0x33, 0xc9, 0x89, 0x08, 0x89, 0x48, 0x04, 0x89, 0x48, 0x08};
static const uint8_t buffer16_ctor_original[] = {0x8b, 0xc1, 0x33, 0xc9, 0x89, 0x08, 0x66, 0x89, 0x48, 0x04, 0x66, 0x89};
REWRITE("Zero6", 0x843900, zero6_original, &zero6, &g_zero6);
REWRITE("Buffer16::Buffer16", 0x7e50e0, buffer16_ctor_original, &buffer16_ctor, &g_buffer16);

// ---- Sides::Rotate(sides, turns) (0x8438E0, both in registers): a 4-bit set of sides turned round ------------------------
// The four bits doubled up (sides | sides << 4), shifted right (arithmetically, by the low five bits of 4 - turns), low 4 kept.
static volatile long g_side_rotations;
static uint32_t __fastcall sides_rotate(uint32_t sides, uint32_t turns) {
    g_side_rotations++;
    const int32_t doubled = (int32_t)(sides << 4 | sides);
    return (uint32_t)(doubled >> ((4 - turns) & 31)) & 0xf;
}
static const uint8_t sides_rotate_original[] = {0x8b, 0xc1, 0xc1, 0xe0, 0x04, 0x0b, 0xc1, 0xb9, 0x04, 0x00, 0x00, 0x00};
REWRITE("Sides::Rotate", 0x8438e0, sides_rotate_original, &sides_rotate, &g_side_rotations);

// ---- Window::SetRectAndRefresh(rect) (0x6AFD40): lays the window out in rect (0x6AFAF0), then 0x6AFC20; gives what it gives --
static volatile long g_rect_refreshes;
static uint32_t __thiscall window_setrectandrefresh(void *self, uint32_t rect) {
    g_rect_refreshes++;
    ((void(__thiscall *)(void *, uint32_t))0x6afaf0)(self, rect);
    return ((uint32_t(__thiscall *)(void *))0x6afc20)(self);
}
static const uint8_t window_setrectandrefresh_original[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x50, 0x8b, 0xf1, 0xe8, 0xa3, 0xfd, 0xff};
REWRITE("Window::SetRectAndRefresh", 0x6afd40, window_setrectandrefresh_original, &window_setrectandrefresh, &g_rect_refreshes);

// ---- Window::Slot48Self (0x67A3B0): the window's slot 48 (HandleEvent) with its value at +0xE0 and itself ----------------
static volatile long g_slot48_self;
static uint32_t __thiscall window_slot48self(uint8_t *self) {
    g_slot48_self++;
    return h4_slot<uint32_t(__thiscall *)(void *, uint32_t, void *)>(self, 0xc0)(self, *(uint32_t *)(self + 0xe0), self);
}
static const uint8_t window_slot48self_original[] = {0x8b, 0x91, 0xe0, 0x00, 0x00, 0x00, 0x8b, 0x01, 0x51, 0x52, 0xff, 0x90};
REWRITE("Window::Slot48Self", 0x67a3b0, window_slot48self_original, &window_slot48self, &g_slot48_self);

// ---- Setters: +0xFC = v (0x860530, gives v), byte +0xC0 = v (0x9D4E40), +0x10C = 0 (0x6C2090) ---------------------------
static volatile long g_set_fc, g_set_c0, g_clear_10c;
static uint32_t __thiscall set_fc(uint8_t *self, uint32_t v) {
    g_set_fc++;
    return *(uint32_t *)(self + 0xfc) = v;
}
static void __thiscall set_c0(uint8_t *self, uint32_t v) {
    g_set_c0++;
    self[0xc0] = (uint8_t)v;
}
static void __thiscall clear_10c(uint8_t *self) {
    g_clear_10c++;
    *(uint32_t *)(self + 0x10c) = 0;
}
static const uint8_t set_fc_original[] = {0x8b, 0x44, 0x24, 0x04, 0x89, 0x81, 0xfc, 0x00, 0x00, 0x00, 0xc2, 0x04};
static const uint8_t set_c0_original[] = {0x8a, 0x44, 0x24, 0x04, 0x88, 0x81, 0xc0, 0x00, 0x00, 0x00, 0xc2, 0x04};
static const uint8_t clear_10c_original[] = {0xc7, 0x81, 0x0c, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc3};
REWRITE("Object::SetFC", 0x860530, set_fc_original, &set_fc, &g_set_fc);
REWRITE("Object::SetC0", 0x9d4e40, set_c0_original, &set_c0, &g_set_c0);
REWRITE("Object::Clear10C", 0x6c2090, clear_10c_original, &clear_10c, &g_clear_10c);

// ---- Thunks on a member: 0x4D7E70 on the object at +0xD8 (0x616260, one argument), Window::SetFlagsDC (0x6A9E50) on the --
// window at +0xE4 (0x6A7910, two arguments). Each gives what it calls gives.
static volatile long g_thunk_d8, g_thunk_e4_flags;
static uint64_t __thiscall thunk_d8(uint8_t *self, uint32_t a) {
    g_thunk_d8++;
    return ((uint64_t(__thiscall *)(void *, uint32_t))0x4d7e70)(*(void **)(self + 0xd8), a);
}
static uint64_t __thiscall thunk_e4_flags(uint8_t *self, uint32_t a, uint32_t b) {
    g_thunk_e4_flags++;
    return ((uint64_t(__thiscall *)(void *, uint32_t, uint32_t))0x6a9e50)(*(void **)(self + 0xe4), a, b);
}
static const uint8_t thunk_d8_original[] = {0x8b, 0x89, 0xd8, 0x00, 0x00, 0x00, 0xe9, 0x05, 0x1c, 0xec, 0xff};
static const uint8_t thunk_e4_flags_original[] = {0x8b, 0x89, 0xe4, 0x00, 0x00, 0x00, 0xe9, 0x35, 0x25, 0x00, 0x00};
REWRITE("Thunk616260", 0x616260, thunk_d8_original, &thunk_d8, &g_thunk_d8);
REWRITE("Thunk6A7910", 0x6a7910, thunk_e4_flags_original, &thunk_e4_flags, &g_thunk_e4_flags);

// ---- Span::Middle (0xBC78F0): the middle of the values at +0xC of the objects at +0x24 and +0x20 -------------------------
// (second + first) times the constant at 0xF2651C (a half), all in the FPU.
static volatile long g_span_middles;
static long double __thiscall span_middle(const uint8_t *self) {
    g_span_middles++;
    const uint8_t *const first = *(const uint8_t *const *)(self + 0x20), *const second = *(const uint8_t *const *)(self + 0x24);
    return ((long double)*(const float *)(second + 0xc) + *(const float *)(first + 0xc)) * *(const float *)0xf2651c;
}
static const uint8_t span_middle_original[] = {0x8b, 0x41, 0x20, 0x8b, 0x49, 0x24, 0xd9, 0x41, 0x0c, 0xd8, 0x40, 0x0c};
REWRITE("Span::Middle", 0xbc78f0, span_middle_original, &span_middle, &g_span_middles);

// ---- Random::Ran0Range(lo, hi) (0x475230): lo when it is not below hi; otherwise lo + (hi - lo) x Random::Unit (0x475180) ---
// (Unordered values, a NaN, take the random way, as the game's compare does.)
static volatile long g_ran0_ranges;
static long double __stdcall random_ran0range(float lo, float hi) {
    g_ran0_ranges++;
    if (lo >= hi) return lo;
    const long double unit = ((long double(__cdecl *)())0x475180)();
    return unit * ((long double)hi - lo) + lo;
}
static const uint8_t random_ran0range_original[] = {0xd9, 0x44, 0x24, 0x04, 0xd8, 0x5c, 0x24, 0x08, 0xdf, 0xe0, 0xf6, 0xc4};
REWRITE("Random::Ran0Range", 0x475230, random_ran0range_original, &random_ran0range, &g_ran0_ranges);

// ---- Entry::IsSet (0xBB5120): whether the entry's first value is not -1 ---------------------------------------------------
static volatile long g_entry_is_set;
static uint32_t __thiscall entry_isset(const int32_t *self) {
    g_entry_is_set++;
    return self[0] != -1;
}
static const uint8_t entry_isset_original[] = {0x8b, 0x11, 0x33, 0xc0, 0x83, 0xfa, 0xff, 0x0f, 0x95, 0xc0, 0xc3};
REWRITE("Entry::IsSet", 0xbb5120, entry_isset_original, &entry_isset, &g_entry_is_set);

// ---- Window::ValueE8CC (0x67AB30): the value at +0xCC of the object at +0xE8 ---------------------------------------------
static volatile long g_values_e8cc;
static uint32_t __thiscall window_valuee8cc(const uint8_t *self) {
    g_values_e8cc++;
    return *(const uint32_t *)(*(const uint8_t *const *)(self + 0xe8) + 0xcc);
}
static const uint8_t window_valuee8cc_original[] = {0x8b, 0x81, 0xe8, 0x00, 0x00, 0x00, 0x8b, 0x80, 0xcc, 0x00, 0x00, 0x00};
REWRITE("Window::ValueE8CC", 0x67ab30, window_valuee8cc_original, &window_valuee8cc, &g_values_e8cc);

// ---- AttractionInstance::FirstListed (0x4BF970): the value (+8) of the first entry of the list at +0xB0 ---------------------
// 0 when there is no list or its first entry's first value is 0.
static volatile long g_first_listed;
static uint32_t __thiscall attractioninstance_firstlisted(const uint8_t *self) {
    g_first_listed++;
    const uint32_t *const *const list = *(const uint32_t *const *const *)(self + 0xb0);
    if (!list) return 0;
    const uint32_t *const first = list[0];
    if (!first[0]) return 0;
    return first[2];
}
static const uint8_t attractioninstance_firstlisted_original[] = {0x8b, 0x81, 0xb0, 0x00, 0x00, 0x00, 0x85, 0xc0, 0x74, 0x0b, 0x8b, 0x00};
REWRITE("AttractionInstance::FirstListed", 0x4bf970, attractioninstance_firstlisted_original, &attractioninstance_firstlisted, &g_first_listed);

// ---- Node::TotalScale (0x484C70): the node's own scale (+0xC4) times its parent's total scale (+0x3C, up the chain) --------
// The parent's total comes back unrounded in the FPU and is multiplied by this node's float.
static volatile long g_total_scales;
static long double __thiscall node_totalscale(const uint8_t *self) {
    g_total_scales++;
    const void *const parent = *(const void *const *)(self + 0x3c);
    const float own = *(const float *)(self + 0xc4);
    if (!parent) return own;
    return ((long double(__thiscall *)(const void *))0x484c70)(parent) * own;
}
static const uint8_t node_totalscale_original[] = {0x51, 0x8b, 0xc1, 0x8b, 0x48, 0x3c, 0x85, 0xc9, 0x74, 0x13, 0x8b, 0x80};
REWRITE("Node::TotalScale", 0x484c70, node_totalscale_original, &node_totalscale, &g_total_scales);

// ---- Table104::Entry(n) (0x989090): entry n (88 bytes each) of the table at +0x104 (count +0x108), or null outside it -------
static volatile long g_table104_entries;
static uint8_t *__thiscall table104_entry(const uint8_t *self, int32_t n) {
    g_table104_entries++;
    if (n < 0 || n >= *(const int32_t *)(self + 0x108)) return nullptr;
    return *(uint8_t *const *)(self + 0x104) + (uint32_t)n * 0x58u;
}
static const uint8_t table104_entry_original[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x7c, 0x16, 0x3b, 0x81, 0x08, 0x01};
REWRITE("Table104::Entry", 0x989090, table104_entry_original, &table104_entry, &g_table104_entries);

// ---- MainCamera::UpdateMode(a) (0xA62EF0): slot 3 of the camera's current mode (mode n, n at +0x3B4, of the list at +0x3B8) --
static volatile long g_camera_modes;
static uint64_t __thiscall maincamera_updatemode(const uint8_t *self, uint32_t a) {
    g_camera_modes++;
    void *const mode = *(void *const *)(self + 0x3b8 + *(const uint32_t *)(self + 0x3b4) * 4);
    return h4_slot<uint64_t(__thiscall *)(void *, uint32_t)>(mode, 0xc)(mode, a);
}
static const uint8_t maincamera_updatemode_original[] = {0x8b, 0x81, 0xb4, 0x03, 0x00, 0x00, 0x8b, 0x8c, 0x81, 0xb8, 0x03, 0x00};
REWRITE("MainCamera::UpdateMode", 0xa62ef0, maincamera_updatemode_original, &maincamera_updatemode, &g_camera_modes);

// ======== batch 2 ========

// ---- ObjectRef::~ObjectRef (0x40F730): leaves its handle's list of references and lets go of the handle --------------------
// The reference class's table (0xF26AE0) goes back first. Its link at +8 ({next, previous}) is taken out of the list, both
// cleared; a broken list (no neighbour, or one not pointing back) stops at a breakpoint, as in the game. Then the handle (+4)
// is released (Handle::Release 0x8055C0 with 0), whose answer is given back.
static volatile long g_objectref_dtors;
static uint32_t __thiscall objectref_dtor(uint8_t *self) {
    g_objectref_dtors++;
    *(uint32_t *)self = 0xf26ae0;
    uint8_t **const link = (uint8_t **)(self + 8);
    uint8_t *const next = link[0], *const prev = link[1];
    if (!link || !prev || !next || *(uint8_t ***)(next + 4) != link || *(uint8_t ***)prev != link) {
        __builtin_debugtrap();
        __builtin_unreachable();
    }
    *(uint8_t **)(next + 4) = prev;
    *(uint8_t **)prev = next;
    link[0] = nullptr, link[1] = nullptr;
    return ((uint32_t(__thiscall *)(void *, uint32_t))0x8055c0)(*(void **)(self + 4), 0);
}
static const uint8_t objectref_dtor_original[] = {0x8d, 0x41, 0x08, 0x85, 0xc0, 0x56, 0xc7, 0x01, 0xe0, 0x6a, 0xf2, 0x00};
REWRITE("ObjectRef::~ObjectRef", 0x40f730, objectref_dtor_original, &objectref_dtor, &g_objectref_dtors);

// ---- Handle::For (0x805700): the handle of an object (null for none), by its id (+0x20, +0x24) through 0x805650 ------------
// When the handle didn't point at this object yet (+0xC), it does now, and every reference in its list (+0x10: nodes {next,
// ..., the reference at +8}, up to the node whose next is null) is told so (the reference's slot 0). Gives the handle.
static volatile long g_handles_for;
static uint8_t *__thiscall handle_for(uint8_t *object) {
    g_handles_for++;
    const uint32_t lo = object ? *(uint32_t *)(object + 0x20) : 0, hi = object ? *(uint32_t *)(object + 0x24) : 0;
    uint8_t *const handle = ((uint8_t * (__stdcall *)(uint32_t, uint32_t))0x805650)(lo, hi);
    if (*(uint8_t **)(handle + 0xc) == object) return handle;
    *(uint8_t **)(handle + 0xc) = object;
    for (uint8_t **node = *(uint8_t ***)(handle + 0x10); node[0]; node = (uint8_t **)node[0]) {
        void *const reference = node[2];
        h4_slot<void(__thiscall *)(void *)>(reference, 0)(reference);
    }
    return handle;
}
static const uint8_t handle_for_original[] = {0x56, 0x8b, 0xf1, 0x85, 0xf6, 0x57, 0x74, 0x08, 0x8b, 0x46, 0x20, 0x8b};
REWRITE("Handle::For", 0x805700, handle_for_original, &handle_for, &g_handles_for);

// ---- Window::SetHeight(unused) (0x6B0940): lays the window out at its place (+0x7C, +0x80) with its text's size ------------
// The size from 0x6ADCC0 (with 4.0): the rectangle {x, y, x + width, y + height} (sums rounded to float once, the place moved
// through the FPU) goes to 0x6AFAF0.
static volatile long g_set_heights;
static void __thiscall window_setheight(uint8_t *self, uint32_t) {
    g_set_heights++;
    float scratch[2], rect[4];
    const float *const size = ((const float *(__thiscall *)(void *, float *, float))0x6adcc0)(self, scratch, 4.0f);
    const float x = *(const float *)(self + 0x7c), y = *(const float *)(self + 0x80);
    fpu_move(&rect[0], (const float *)(self + 0x7c));
    fpu_move(&rect[1], (const float *)(self + 0x80));
    rect[2] = (float)((long double)x + size[0]);
    rect[3] = (float)((long double)y + size[1]);
    ((void(__thiscall *)(void *, float *))0x6afaf0)(self, rect);
}
static const uint8_t window_setheight_original[] = {0x83, 0xec, 0x18, 0x56, 0x68, 0x00, 0x00, 0x80, 0x40, 0x8d, 0x44, 0x24};
REWRITE("Window::SetHeight", 0x6b0940, window_setheight_original, &window_setheight, &g_set_heights);

// ---- Registry::Ensure (0x481560): the global at 0x12F4604, made the first time (36 bytes from 0xBCDFC0, all zero) ------------
// (Out of memory leaves it null.)
static volatile long g_registry_ensures;
static uint32_t *__cdecl registry_ensure() {
    g_registry_ensures++;
    uint32_t *&global = *(uint32_t **)0x12f4604;
    if (global) return global;
    uint32_t *const made = ((uint32_t * (__cdecl *)(uint32_t))0xbcdfc0)(0x24);
    if (made)
        for (int k = 0; k < 9; k++) made[k] = 0;
    return global = made;
}
static const uint8_t registry_ensure_original[] = {0xa1, 0x04, 0x46, 0x2f, 0x01, 0x56, 0x33, 0xf6, 0x3b, 0xc6, 0x75, 0x36};
REWRITE("Registry::Ensure", 0x481560, registry_ensure_original, &registry_ensure, &g_registry_ensures);

// ---- Label::SetText(text) (0x67B4F0): the text part (+0x114 of the window at +0xF0) shares the text given, then 0x6AFC20 ------
// Shared texts are {uses, ..., +0xC block}: unless it is the same one, the old text loses a use (and is freed, its block with
// the aligned free, when that was the last) and the new one gains one. Gives what 0x6AFC20 gives.
static volatile long g_label_texts;
static uint32_t __thiscall label_settext(uint8_t *self, int32_t **text) {
    g_label_texts++;
    int32_t **const held = (int32_t **)(*(uint8_t **)(self + 0xf0) + 0x114);
    if (*text != *held) {
        --**held;
        int32_t *const old = *held;
        if (!old[0]) {
            ((void(__cdecl *)(void *))0xbce010)(*(void **)(old + 3));
            ((void(__cdecl *)(void *))0xbce000)(old);
        }
        *held = *text;
        ++**text;
    }
    return ((uint32_t(__thiscall *)(void *))0x6afc20)(*(void **)(self + 0xf0));
}
static const uint8_t label_settext_original[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x8b, 0xd9, 0x8b, 0x4d, 0x00, 0x56};
REWRITE("Label::SetText", 0x67b4f0, label_settext_original, &label_settext, &g_label_texts);

// ---- NumberField::BindFloat(value) (0x6A8300) and BindInt(value) (0x6A8380): binds the field to a value, or unbinds it -------
// With a value: kept at +0xF4, the mode (+0xF0) 1 for a float (whose inner window, +0xE4, also gets Window::SetFlagsDC
// 0x6A9E50 with 0x800, 0x800) or 2 for an int, then the field is rebuilt (0x6A8220; its answer given back). Without one the mode
// becomes 0 (and 0 is given).
static volatile long g_bind_floats, g_bind_ints;
static uint32_t __thiscall numberfield_bindfloat(uint8_t *self, uint32_t value) {
    g_bind_floats++;
    if (!value) {
        *(uint32_t *)(self + 0xf0) = 0;
        return 0;
    }
    *(uint32_t *)(self + 0xf4) = value;
    *(uint32_t *)(self + 0xf0) = 1;
    ((void(__thiscall *)(void *, uint32_t, uint32_t))0x6a9e50)(*(void **)(self + 0xe4), 0x800, 0x800);
    return ((uint32_t(__thiscall *)(void *))0x6a8220)(self);
}
static uint32_t __thiscall numberfield_bindint(uint8_t *self, uint32_t value) {
    g_bind_ints++;
    if (!value) {
        *(uint32_t *)(self + 0xf0) = 0;
        return 0;
    }
    *(uint32_t *)(self + 0xf4) = value;
    *(uint32_t *)(self + 0xf0) = 2;
    return ((uint32_t(__thiscall *)(void *))0x6a8220)(self);
}
static const uint8_t numberfield_bindfloat_original[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x74, 0x30, 0x8b};
static const uint8_t numberfield_bindint_original[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x74, 0x18, 0x89, 0x81, 0xf4, 0x00};
REWRITE("NumberField::BindFloat", 0x6a8300, numberfield_bindfloat_original, &numberfield_bindfloat, &g_bind_floats);
REWRITE("NumberField::BindInt", 0x6a8380, numberfield_bindint_original, &numberfield_bindint, &g_bind_ints);

// ======== batch 3 ========

// ---- ListWindow::SetSelection(n) (0x6A0040): changes the selected entry (+0x174) and tells the window's children -----------
// Nothing when it is already n. Otherwise a request {table, the window, old, new} goes out through 0x6AE7C0 twice: first
// "going" (table 0xF5E5D0) while the old selection still stands, then "selected" (0xF5E5C0) once it is n.
static volatile long g_list_selections;
static void __thiscall listwindow_setselection(uint8_t *self, int32_t n) {
    g_list_selections++;
    const int32_t old = *(int32_t *)(self + 0x174);
    if (old == n) return;
    uint32_t request[4] = {0xf5e5d0, (uint32_t)(uintptr_t)self, (uint32_t)old, (uint32_t)n};
    ((void(__thiscall *)(void *, uint32_t *))0x6ae7c0)(self, request);
    *(int32_t *)(self + 0x174) = n;
    request[0] = 0xf5e5c0, request[1] = (uint32_t)(uintptr_t)self, request[2] = (uint32_t)old, request[3] = (uint32_t)n;
    ((void(__thiscall *)(void *, uint32_t *))0x6ae7c0)(self, request);
}
static const uint8_t listwindow_setselection_original[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x56, 0x8b, 0xf1, 0x57};
REWRITE("ListWindow::SetSelection", 0x6a0040, listwindow_setselection_original, &listwindow_setselection, &g_list_selections);

// ---- ListWindow::SetCount(n) (0x6A0B20): changes the number of entries (+0x170) ------------------------------------------
// Unless it is already n: the entries' array (+0x1C8) is resized (0x460F20), the count kept, the selection cleared
// (ListWindow::SetSelection -1) when it is not below n, and the list laid out again (0x6A0560, whose answer is given back).
// When nothing changes the count is given.
static volatile long g_list_counts;
static uint32_t __thiscall listwindow_setcount(uint8_t *self, int32_t n) {
    g_list_counts++;
    if (*(int32_t *)(self + 0x170) == n) return (uint32_t)n;
    ((void(__thiscall *)(void *, int32_t))0x460f20)(self + 0x1c8, n);
    *(int32_t *)(self + 0x170) = n;
    if (*(int32_t *)(self + 0x174) >= n) ((void(__thiscall *)(void *, int32_t))0x6a0040)(self, -1);
    return ((uint32_t(__thiscall *)(void *))0x6a0560)(self);
}
static const uint8_t listwindow_setcount_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x70, 0x01, 0x00, 0x00, 0x57, 0x8b, 0x7c};
REWRITE("ListWindow::SetCount", 0x6a0b20, listwindow_setcount_original, &listwindow_setcount, &g_list_counts);

// ---- Window::SetContent(content, fit) (0x6B01E0): keeps the content (+0xCC); with fit (a byte) and a content, lays the --------
// window out at its place (+0x7C, +0x80) with the content's size (two floats at +8 of the content's +0xC object), as
// Window::SetHeight does. Gives the content when not laid out, else what 0x6AFAF0 gives.
static volatile long g_window_contents;
static uint32_t __thiscall window_setcontent(uint8_t *self, uint8_t *content, uint32_t fit) {
    g_window_contents++;
    *(uint8_t **)(self + 0xcc) = content;
    if (!(uint8_t)fit || !content) return (uint32_t)(uintptr_t)content;
    const float *const size = (const float *)(*(uint8_t **)(content + 0xc) + 8);
    float rect[4];
    fpu_move(&rect[0], (const float *)(self + 0x7c));
    fpu_move(&rect[1], (const float *)(self + 0x80));
    rect[2] = (float)((long double)*(const float *)(self + 0x7c) + size[0]);
    rect[3] = (float)((long double)*(const float *)(self + 0x80) + size[1]);
    return ((uint32_t(__thiscall *)(void *, float *))0x6afaf0)(self, rect);
}
static const uint8_t window_setcontent_original[] = {0x8a, 0x54, 0x24, 0x08, 0x8b, 0x44, 0x24, 0x04, 0x83, 0xec, 0x10, 0x84};
REWRITE("Window::SetContent", 0x6b01e0, window_setcontent_original, &window_setcontent, &g_window_contents);

// ---- Person::SetAnimation(animation, force) (0x7C31E0): starts an animation ---------------------------------------------
// Unless forced (a byte), the person's slot 51 must allow it (al set), else its answer is given. Then the animation (+0xB8),
// its time 0 (+0xBC) and the byte +0x1E0 set; animation 0x2A also clears the byte +0x398. Gives al = 1.
static volatile long g_person_animations;
static uint32_t __thiscall person_setanimation(uint8_t *self, uint32_t animation, uint32_t force) {
    g_person_animations++;
    uint32_t answer = force;
    if (!(uint8_t)force) {
        answer = h4_slot<uint32_t(__thiscall *)(void *, uint32_t)>(self, 0xcc)(self, animation);
        if (!(uint8_t)answer) return answer;
    }
    *(uint32_t *)(self + 0xb8) = animation;
    *(uint32_t *)(self + 0xbc) = 0;
    self[0x1e0] = 1;
    if (animation == 0x2a) self[0x398] = 0;
    return (answer & ~0xffu) | 1;
}
static const uint8_t person_setanimation_original[] = {0x8a, 0x44, 0x24, 0x08, 0x84, 0xc0, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c};
REWRITE("Person::SetAnimation", 0x7c31e0, person_setanimation_original, &person_setanimation, &g_person_animations);

// ---- GuestGroup::Member(n) (0x773710): the guest interface of member n's object, or null ---------------------------------
// Member n is entry n (20 bytes) of the array at +0x60: its +4 reference's object (+0xC). The interface is the one with the
// id in 0x130654C, asked of the object's class (slot 1): the class's table (+0x14, count +0x18) gives an entry whose +0x10 is
// the interface's offset in the object.
static volatile long g_group_members;
static uint8_t *__thiscall guestgroup_member(const uint8_t *self, uint32_t n) {
    g_group_members++;
    const uint8_t *const entry = *(const uint8_t *const *)(self + 0x60) + n * 20;
    uint8_t *const object = *(uint8_t **)(*(const uint8_t *const *)(entry + 4) + 0xc);
    if (!object) return nullptr;
    const uint8_t *const cls = h4_slot<const uint8_t *(__thiscall *)(void *)>(object, 4)(object);
    if (!cls) return nullptr;
    const int32_t id = *(const int32_t *)0x130654c;
    if (id >= *(const int32_t *)(cls + 0x18)) return nullptr;
    const uint8_t *const found = (*(const uint8_t *const *const *)(cls + 0x14))[id];
    if (!found) return nullptr;
    return object + *(const uint32_t *)(found + 0x10);
}
static const uint8_t guestgroup_member_original[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x49, 0x60, 0x8d, 0x04, 0x80, 0x8b, 0x54};
REWRITE("GuestGroup::Member", 0x773710, guestgroup_member_original, &guestgroup_member, &g_group_members);

// ---- KeyState::Held(code) (0x43FFB0): whether bit (code - 0x1A) is set in either of two masks of the table at +0x84 ----------
// The masks are the table's entries numbered by +0x70 and +0x74 (the shift by the low five bits, as the processor does).
static volatile long g_keys_held;
static uint32_t __thiscall keystate_held(const uint8_t *self, uint32_t code) {
    g_keys_held++;
    const uint32_t bit = 1u << ((code - 0x1a) & 31);
    const uint32_t *const table = *(const uint32_t *const *)(self + 0x84);
    if (table[*(const uint32_t *)(self + 0x70)] & bit) return 1;
    if (table[*(const uint32_t *)(self + 0x74)] & bit) return 1;
    return 0;
}
static const uint8_t keystate_held_original[] = {0x8b, 0xc1, 0x8b, 0x4c, 0x24, 0x04, 0x83, 0xc1, 0xe6, 0xba, 0x01, 0x00};
REWRITE("KeyState::Held", 0x43ffb0, keystate_held_original, &keystate_held, &g_keys_held);

// ---- Grid3::RotateIndex (0xAAD5A0; the cell in edi, the direction in esi, the answer in eax) ---------------------------------
// A cell of a 3x3 grid (0-8) as x = cell % 3 - 1 and y = cell / 3 - 1 (division as the processor's, towards 0), turned by a
// direction: 0 or 8 keeps it (x + 3y + 4), 1 or 0x40 gives 3x - y + 4, 2 or 0x80 gives 4 - 3y - x, 4 or 0xC0 gives y - 3x + 4.
// Any other direction gives the cell as it is.
static volatile long g_grid_rotations;
extern "C" int32_t __cdecl forever_grid3_rotateindex(int32_t cell, uint32_t direction) {
    g_grid_rotations++;
    // (sums in 32-bit unsigned arithmetic, wrapping as the processor's do)
    const uint32_t x = (uint32_t)(cell % 3) - 1, y = (uint32_t)(cell / 3) - 1;
    switch (direction) {
    case 0: case 8: return (int32_t)(x + 3 * y + 4);
    case 1: case 0x40: return (int32_t)(3 * x - y + 4);
    case 2: case 0x80: return (int32_t)(4 - 3 * y - x);
    case 4: case 0xc0: return (int32_t)(y - 3 * x + 4);
    default: return cell;
    }
}
extern "C" __attribute__((naked)) void forever_grid3_rotateindex_regs() {
    __asm__("pushl %esi\n\tpushl %edi\n\tcalll _forever_grid3_rotateindex\n\taddl $8, %esp\n\tret");
}
static const uint8_t grid3_rotateindex_original[] = {0x8b, 0xc7, 0x99, 0xb9, 0x03, 0x00, 0x00, 0x00, 0xf7, 0xf9, 0x81, 0xfe};
REWRITE("Grid3::RotateIndex", 0xaad5a0, grid3_rotateindex_original, (void *)&forever_grid3_rotateindex_regs, &g_grid_rotations);

// ---- Call10IfReady(a, b, eight more) (0xBE8FE0, a and b in registers): when 0xBE8E40 (given 0x50) gives an object, ----------
// 0xBE8EA0 on it with all ten arguments; otherwise 0.
static volatile long g_call10;
static uint32_t __fastcall call10ifready(uint32_t a, uint32_t b, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5, uint32_t s6,
                                         uint32_t s7, uint32_t s8) {
    g_call10++;
    void *const object = ((void *(__fastcall *)(uint32_t))0xbe8e40)(0x50);
    if (!object) return 0;
    return ((uint32_t(__thiscall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8ea0)(
        object, a, b, s1, s2, s3, s4, s5, s6, s7, s8);
}
static const uint8_t call10ifready_original[] = {0x56, 0x57, 0x8b, 0xf9, 0xb9, 0x50, 0x00, 0x00, 0x00, 0x8b, 0xf2, 0xe8};
REWRITE("Call10IfReady", 0xbe8fe0, call10ifready_original, &call10ifready, &g_call10);

// ---- Reference::ToObject(object) (0x40F6E0): makes this a reference (class 0xF26AE0) to the object ------------------------
// +0x10 = itself, +4 = the object's handle (Handle::For 0x805700), and the link at +8 joins the front of the handle's list of
// references (the head the handle keeps at +0x20). Gives this.
static volatile long g_references_to;
static uint8_t *__thiscall reference_toobject(uint8_t *self, void *object) {
    g_references_to++;
    *(uint32_t *)self = 0xf26ae0;
    *(uint8_t **)(self + 0x10) = self;
    uint8_t *const handle = ((uint8_t * (__thiscall *)(void *))0x805700)(object);
    *(uint8_t **)(self + 4) = handle;
    uint8_t **const head = *(uint8_t ***)(handle + 0x20);
    uint8_t **const link = (uint8_t **)(self + 8);
    link[0] = head[0];
    ((uint8_t **)head[0])[1] = (uint8_t *)link;
    link[1] = (uint8_t *)head;
    head[0] = (uint8_t *)link;
    return self;
}
static const uint8_t reference_toobject_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0xc7, 0x06, 0xe0, 0x6a, 0xf2};
REWRITE("Reference::ToObject", 0x40f6e0, reference_toobject_original, &reference_toobject, &g_references_to);
