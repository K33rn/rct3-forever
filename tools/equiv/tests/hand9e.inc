// Hand-written batch 9e (forever/src/rewrite/hand9e.cpp): the game options' other pages, with hand9c.inc's texts and
// hand9d.inc's controls.
#if EQUIV_PART == 1
static void __thiscall h10_c_text(void *self, const char *t) { dev_note(0x4d7e70, h6_at(self)), h9c_note(0x4d7e70, t); }
// a photo box, with room for others that go on and off with it, at times full
static void *__thiscall h10_photo_box(U *self, U a, U b) {
    h9d_made<0x5fc4f0, U, U>(self, a, b);
    self[0x148 / 4] = (U)(uintptr_t)dev_take(0x20), self[0x14c / 4] = 1 + dev_next() % 3, self[0x150 / 4] = dev_next() % (self[0x14c / 4] + 1);
    return self;
}
static void __thiscall h10_more_room(U *held, U n) {
    dev_note(0x5fc2e0, h6_at(held)), dev_note(0x5fc2e0, n);
    U *now = (U *)dev_take(0x20);
    for (U k = 0; k < held[2]; k++) now[k] = ((U *)(uintptr_t)held[0])[k];
    held[0] = (U)(uintptr_t)now, held[1] = n;
}
static void __thiscall h10_shown_again(void *self) { dev_note(0xe7, h6_at(self)); }
static H9cText **__thiscall h10_part(H9cText **from, H9cText **out, U at, U n) {
    h9d_note_bytes(0xbd0e90, from), dev_note(0xbd0e90, at), dev_note(0xbd0e90, n);
    *out = h9c_new(false);
    return out;
}
static uint8_t __thiscall h10_known(H9cText **name) { h9c_note(0x453430, *name); return dev_next() % 3 != 0; }
static U __thiscall h10_there(U *ref, U flag) { dev_note(0xbd1420, ref[2]), dev_note(0xbd1420, flag); return dev_next() % 3 != 0; }
static U __cdecl h10_currencies() { dev_note(0x6bd2a0, 0); return arena<U>(0x60)[8]; }
static uint8_t __cdecl h10_languages() { dev_note(0x452d70, 0); return dev_next() % 3 != 0; }
static U __cdecl h10_unit() { dev_note(0x49c9e0, 0); return dev_next(); }
static void __cdecl h10_extra() { dev_note(0x436190, 0); *(U *)0x1305be4 = (U)(uintptr_t)arena<void>(0x580); }
static const std::vector<uint32_t> h10_camera_globals = {0x1103b9c, 0x1305ac4, 0x10eea28};
static const std::vector<uint32_t> h10_sound_globals = {0x10eea24, 0x12f4618, 0x10ed6e0, 0x10ed6b8, 0x1305be4};
#else
    {
        // GameOptionsDialog::BuildGraphicsDetails: every control one at 0x700 to 0x1a00 (the rows for water there or not)
        Test details{0x609310,
                     [](Rng &r) {
                         h6_fresh(r);
                         U *self = arena<U>(0x100);
                         h9d_window(self);
                         for (U at = 0xe8; at < 0x3dc; at += 4) self[at / 4] = (U)(uintptr_t)arena<void>(0x800 + at * 4);
                         for (U at : {0x398, 0x39c, 0x3a0, 0x3a4, 0x3a8, 0x3b0})
                             if (r.range(0, 1)) self[at / 4] = 0;
                         for (U at : {0x364, 0x36c}) {
                             U *list = (U *)h9d_alloc(0x300);
                             h9d_listed(list);
                             list[0x274 / 4] = r.range(0, 7);
                             self[at / 4] = (U)(uintptr_t)list;
                         }
                         g_h9d_calls[57] = (void *)h10_shown_again;
                     },
                     [](void *fn) {
                         ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                         return Result{0};
                     }};
        h6_with(details,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf7d0, (void *)h9c_wide_copy},
                 {0xbd0490, (void *)h9c_none}, {0xbcffe0, (void *)&h9c_room<0xbcffe0>}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref},
                 {0xddcdb5, (void *)h9c_print}, {0xbd14e0, (void *)h9d_tooltip}, {0x49b9f0, (void *)h9d_missing}, {0x6a0560, (void *)&h6t<0x6a0560>},
                 {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x6ae070, (void *)&h9d_text<0x6ae070>}, {0x9402f0, (void *)&h6t<0x9402f0>}});
        quick(details);

        // GameOptionsDialog::BuildCamera: the dialog at 0x100 with some controls of before, the makers' sliders there or not
        Test camera{0x603660,
                    [](Rng &r) {
                        h6_fresh(r);
                        U *self = arena<U>(0x100);
                        h9d_window(self);
                        for (U at = 0xd8; at < 0x154; at += 4) self[at / 4] = r.range(0, 1) ? (U)(uintptr_t)arena<void>(0x700) : 0;
                        h9d_window(arena<U>(0x700));
                        const uint16_t said[] = {'P', 'h', 'o', 't', 'o', 0};
                        memcpy(arena<void>(0x580), said, sizeof said);
                        U *g = arena<U>(0x60);
                        g[0] = r.range(0, 1), g[1] = r.range(0, 2) ? (U)(uintptr_t)arena<void>(0x580) : 0, g[2] = r.next();
                    },
                    [](void *fn) {
                        for (int k = 0; k < 3; k++) *(U *)(uintptr_t)h10_camera_globals[k] = arena<U>(0x60)[k];
                        ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                        return Result{0};
                    }};
        h6_with(camera,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf7d0, (void *)h9c_wide_copy},
                 {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref}, {0x6ab4e0, (void *)h9d_title},
                 {0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>}, {0x6abd90, (void *)&h9d_made<0x6abd90, U, U>}, {0x5fc4f0, (void *)h10_photo_box},
                 {0x69f710, (void *)&h9d_made<0x69f710, U, U>}, {0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>}, {0x4d7e70, (void *)h10_c_text},
                 {0x5fc2e0, (void *)h10_more_room}, {0xbd14e0, (void *)&h6t<0xbd14e0, U>}, {0x6a0b20, (void *)h9d_count}, {0x6a0560, (void *)&h6t<0x6a0560>},
                 {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x4797c0, (void *)&h6f<0x4797c0>}, {0x4796b0, (void *)&h6f<0x4796b0>},
                 {0x6a8350, (void *)&h6t<0x6a8350, U, U, U>}, {0x6b1640, (void *)h9d_put}, {0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>},
                 {0x6a7920, (void *)&h6t<0x6a7920, U, U>}, {0x6a8300, (void *)&h6t<0x6a8300, U>}, {0x6afaf0, (void *)&h9d_rect<0x6afaf0>}},
                h10_camera_globals);
        quick(camera);

        // GameOptionsDialog::BuildSound: the same, with up to 12 currencies, up to 3 languages, and the part some machines have
        Test sound{0x5fe8a0,
                   [](Rng &r) {
                       h6_fresh(r);
                       U *self = arena<U>(0x100);
                       h9d_window(self);
                       for (U at = 0xf0; at < 0x158; at += 4) self[at / 4] = r.range(0, 1) ? (U)(uintptr_t)arena<void>(0x700) : 0;
                       h9d_window(arena<U>(0x700));
                       ((float *)arena<U>(0x500))[4] = (float)r.range(0, 1000) / 7.0f;
                       if (r.range(0, 1)) arena<uint8_t>(0x5a0)[0] = 0;
                       U *g = arena<U>(0x60);
                       g[0] = r.next(), g[1] = (U)(uintptr_t)arena<void>(0x500), g[2] = r.range(0, 1), g[3] = r.range(0, 11);
                       g[4] = r.range(0, 1) ? (U)(uintptr_t)arena<void>(0x580) : 0, g[8] = r.range(0, 12);
                   },
                   [](void *fn) {
                       for (int k = 0; k < 5; k++) *(U *)(uintptr_t)h10_sound_globals[k] = arena<U>(0x60)[k];
                       ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                       return Result{0};
                   }};
        h6_with(sound,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbcfb10, (void *)h9d_bytes}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end},
                 {0x4040f0, (void *)h9c_ref}, {0x410c90, (void *)h9c_ref_text}, {0xbd1420, (void *)h10_there}, {0x453630, (void *)h9d_language},
                 {0xbce970, (void *)h9c_compare}, {0x403bb0, (void *)h9d_joined}, {0xbd01c0, (void *)h9c_narrowed}, {0xbcfef0, (void *)h9d_wide},
                 {0xbd0e90, (void *)h10_part}, {0x4042d0, (void *)h9d_file_name}, {0x453430, (void *)h10_known}, {0xbe5570, (void *)h9d_find},
                 {0xbe47b0, (void *)&h6t<0xbe47b0>}, {0x53bf80, (void *)&h9d_made<0x53bf80, U, U, U>}, {0x6ab4e0, (void *)h9d_title},
                 {0x6abd90, (void *)&h9d_made<0x6abd90, U, U>}, {0x69f710, (void *)&h9d_made<0x69f710, U, U>}, {0x6a3540, (void *)&h9d_made<0x6a3540, U, U, U, U>},
                 {0x68f1c0, (void *)&h9d_made<0x68f1c0, U, U>}, {0xbd14e0, (void *)h9d_tooltip}, {0x6a0b20, (void *)h9d_count}, {0x6a0040, (void *)&h6t<0x6a0040, U>},
                 {0x6a0560, (void *)&h6t<0x6a0560>}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x6ae070, (void *)&h9d_text<0x6ae070>},
                 {0x4797c0, (void *)&h6f<0x4797c0>}, {0x479630, (void *)&h6f<0x479630>}, {0x6abd60, (void *)&h6t<0x6abd60, U, U>}, {0x6b1640, (void *)h9d_put},
                 {0x6b0990, (void *)&h6t<0x6b0990>}, {0x6a2b80, (void *)&h6t<0x6a2b80, U, U>}, {0x6a3120, (void *)&h6t<0x6a3120, U>}, {0x6bd2a0, (void *)h10_currencies},
                 {0x6be770, (void *)h9d_money}, {0x436190, (void *)h10_extra}, {0x452d70, (void *)h10_languages}, {0x49c9e0, (void *)h10_unit}, {0x6abbd0, (void *)&h9d_size<0xda>},   // (the last: a tick box's size)
                 {0x6afaf0, (void *)&h9d_rect<0x6afaf0>}},
                h10_sound_globals);
        quick(sound);
    }
#endif
