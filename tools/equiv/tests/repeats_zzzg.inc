// A page of a window laid out from the top down (forever/src/rewrite/repeats_zzzg.cpp).
#if EQUIV_PART == 1
enum : U { LAID_CONTROLS = 0x15000, LAID_TABLE = 0x12c00, LAID_ROWS = 0x12400 };   // (0x180 to each control; 64 of them)
static float *__thiscall laid_size(U self, float *to) {
    dev_note(0x7001010, self);
    float *const it = dev_next() & 1 ? to : arena<float>(0x12300);
    return it[0] = rpx_float(), it[1] = rpx_float(), it;
}
template <U AT> static float __thiscall laid_long(U self, U to) { return h6_note<AT>(self, to), rpx_float(); }
static float __fastcall laid_between(U self) { return dev_note(0x6cc710, self), dev_next() & 1 ? rpx_float() : 0; }
static void __thiscall laid_put(U *self, U how, U on, const float *where) {
    h6_note<0x6b1640>((U)(uintptr_t)self, how, on);
    for (int k = 0; k < 4; k++) dev_note(0x6b1641 + (U)k, where[k]), ((float *)self)[0x7c / 4 + k] = where[k];
}
static void __thiscall laid_resized(U *self, const float *where) {
    dev_note(0x6afaf0, (U)(uintptr_t)self);
    for (int k = 0; k < 4; k++) dev_note(0x6afaf1 + (U)k, where[k]), ((float *)self)[0x7c / 4 + k] = where[k];
}
static void __thiscall laid_whole(U self, const float *size) { dev_note(0x6acd70, self), dev_note(0x6acd71, size[0]), dev_note(0x6acd72, size[1]); }
static void __fastcall laid_number(U **text, U **mark, U **number) { nb_note(0xcd23a0, *text), nb_note(0xcd23a0, *mark), nb_note(0xcd23a0, *number); }
static void laid_scene(Rng &r) {
    wordy_fresh(r);
    static const uint16_t FORM[] = {'$', '#', 0};
    for (U k = 0; k < 3; k++) arena<uint16_t>(0x12100)[k] = FORM[k];
    rpq_table(LAID_CONTROLS, LAID_TABLE, {{0x20, (void *)laid_size}, {0x24, (void *)&laid_long<0x7001011>}, {0x28, (void *)&laid_long<0x7001012>}});
    U next = 0;
    const auto control = [&] {
        const U at = LAID_CONTROLS + next++ * 0x120;
        *arena<U>(at) = ic_p(LAID_TABLE), au_floats(r, at + 0x7c, at + 0x8c, 90), *arena<U>(at + 0x94) = r.range(0, 1) ? r.next() : r.next() & ~0x20u, *arena<U>(at + 0x114) = wordy_any();
        return ic_p(at);
    };
    au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 300);
    ic_self(0xdc) = (U)r.range(0, 2), ic_self(0xe0) = ic_p(LAID_ROWS), ic_self(0xe4) = (U)r.range(0, 3), ic_self(0xec) = r.range(0, 9) ? ic_p(AU_A) : 0;
    for (U at = 0xf0; at <= 0x120; at += 4) ic_self(at) = control();
    for (U k = 0; k < 3; k++) for (U at = 0; at < 0x50; at += 4) *arena<U>(LAID_ROWS + k * 0x50 + at) = at < 0xc || r.range(0, 5) == 0 ? control() : 0;
    *arena<float>(AU_A + 0x6c) = r.real(-900, 90000);
    rpv_global(0x12f9570) = r.next(), rpv_global(0x1302334) = r.range(0, 3) ? ic_p(0x12100) : 0, rpv_global(0x13043e8) = r.range(0, 1) ? ic_p(0x12100) : 0;
}
#else
    au_tests({
        {0x6ce2c0, laid_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         wordy_texts({{0x6acd70, (void *)laid_whole}, {0x6b1640, (void *)laid_put}, {0x6afaf0, (void *)laid_resized}, AU(6b0990, AuAny, AuW), {0x6c5d50, (void *)&wordy_in<0x6c5d50>}, {0x6cd750, (void *)&wordy_in<0x6cd750>}, {0x41bea0, (void *)&worded_told<0x41bea0>},
                      AU(bd14e0, AuAny, AuW, AuW), AU(6b0230, AuAny, AuW, AuW, AuW), {0x6cc710, (void *)laid_between}, {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0xcd23a0, (void *)laid_number}, {0x4040f0, (void *)rh_word}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                      AU(4d7e70, AuAny, AuW, AuW)}), {0x12f9570, 0x1302334, 0x13043e8}, 4000},
    });
#endif
