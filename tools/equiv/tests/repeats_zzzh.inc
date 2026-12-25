// The window of the game's makers (forever/src/rewrite/repeats_zzzh.cpp).
#if EQUIV_PART == 1
enum : U { MAKERS_TABLE = 0x12c00 };
static U *__thiscall makers_scope_name(U *to, U scope) { return dev_note(0x41c740, scope), *to = wordy_any(), to; }
static U __thiscall makers_named(void *self, U scope, U **name) { return h6_note<0x6af7e0>((U)(uintptr_t)self, scope), nb_note(0x6af7e0, *name), dev_next(); }
static float *__thiscall makers_size(U self, float *to) { return dev_note(0x7001013, self), to[0] = (float)(dev_next() % 700), to[1] = rpx_float(), to; }
static U *__thiscall makers_words(U *self, U a, U b, U c) {
    h6_note<0x6ab2a0>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(MAKERS_TABLE), self[0x114 / 4] = wordy_any();
    for (U k = 0; k < 4; k++) ((float *)self)[0x7c / 4 + k] = rpx_float();
    return self;
}
static float __cdecl makers_chance() { return dev_note(0x475180, 1), (float)(dev_next() % 1000) / 999; }
static U __thiscall makers_keys(void *self, U file, U line, U none, U page, const U *other, const U *one) {
    return h6_note<0x6b2ff0>((U)(uintptr_t)self, file, line, none, page), dev_note(other[0], other[4]), dev_note(one[0], one[4]), dev_next();
}
static U *__thiscall makers_event(U *room, U event, U part) { return dev_note(event, part), room[0] = dev_next(), room; }
static U __thiscall makers_listens(void *scope, const U *event) { return h6_note<0xbecc10>((U)(uintptr_t)scope, event[0]), dev_next(); }
static U *__thiscall makers_found(U *ref, U **name, U table, U one) {
    static const char *const SAID[] = {"Title|One Name|Another", "Somebody", "A|B", "||x|", "Many|a|b|c|d", ""};
    re_note_bytes(0x410c90, *name), dev_note(table, one);
    const U *const text = re_text(re_one_of(SAID));
    return ref[0] = dev_next(), ref[1] = dev_next() % 3 ? dev_next() | 1 : dev_next() & ~1u, ref[2] = dev_next() % 9 ? text[3] : 0, ref;
}
static void __fastcall makers_packs(U all) { dev_note(0x80a7f0, all), *(uint8_t *)0x130ac24 = 1; }
static void makers_scene(Rng &r) {
    wordy_fresh(r);
    au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 300);
    rpq_table(IC_SELF, WORDY_TABLES, {{0x20, (void *)laid_size}}), rpq_table(AU_D, MAKERS_TABLE, {{0x20, (void *)makers_size}});
    U *const a = arena<U>(0x60);
    static const char SCOPE[] = "Scope";
    for (U k = 0; k < sizeof SCOPE; k++) arena<char>(0x12200)[k] = SCOPE[k];
    for (U scope : {(U)AU_A, (U)AU_B}) *arena<U>(scope + 4) = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<U>(scope + 8) = r.range(0, 2) ? ic_p(0x12200) : 0;
    a[0] = r.range(0, 1) ? ic_p(AU_A) : 0, a[1] = r.range(0, 2) ? ic_p(AU_C) : 0, a[3] = ic_p(AU_C + 4);
    *arena<U>(AU_C) = wordy_any(), *arena<U>(AU_C + 4) = wordy_text("MAKERS_");
    rpv_global(0x12f57e8) = ic_p(AU_B), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x10eea80) = r.next();
    rpv_global(0x130ac24) = (r.next() & ~0xffu) | (U)(r.range(0, 2) != 0), rpv_global(0x130ac28) = r.next();
    for (U k = 0; k < 3; k++) rpv_global(0x130ac2c + k * 4) = wordy_any();
}
#else
    au_tests({
        {0x621bd0, makers_scene, [](void *fn) { const U *a = arena<U>(0x60); return h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3])); },
         wordy_texts({{0x41c740, (void *)makers_scope_name}, {0x6af7e0, (void *)makers_named}, AU(cd2b30, AuAny, AuW, AuW), {0x6b2ff0, (void *)makers_keys}, {0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>},
                      {0x6afaf0, (void *)laid_resized}, {0x80a7f0, (void *)makers_packs}, {0xddcdb5, (void *)rf_print}, {0x410c90, (void *)makers_found}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x475180, (void *)makers_chance}, {0x6ab2a0, (void *)makers_words},
                      {0x6b1640, (void *)laid_put}, {0x6acd70, (void *)laid_whole}}), {0x12f57e8, 0x10ec9e8, 0x10eea80, 0x130ac24, 0x130ac28, 0x130ac2c, 0x130ac30, 0x130ac34}, 1500},
    });
#endif
