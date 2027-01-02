// Larger ones on their own (forever/src/rewrite/repeats_zzzzzzzzzr.cpp).
#if EQUIV_PART == 1
enum : U { LUNGWORT_A = 0x14000, LUNGWORT_B = 0x15000, LUNGWORT_C = 0x15800, LUNGWORT_D = 0x16000, LUNGWORT_E = 0x16800, LUNGWORT_F = 0x17000, LUNGWORT_G = 0x18000 };
static void *__cdecl lungwort_alloc(U size) { return size == 0x10 || size == 0xcc ? re_alloc(size) : tutsan_alloc(size); }   // (always a text, and what the shaders are)
// shown by a model
static U __fastcall lungwort_base(U *self) { dev_note(0xc2c730, h6_at(self)); for (U k = 0; k < 0x140 / 4; k++) self[k] = dev_next(); return self[2] = dev_next() % 2, dev_next(); }
static U __thiscall lungwort_upright(U *one, U *two, U *three) { for (U *row : {one, two, three}) for (U k = 0; k < 4; k++) dev_note(0xbedac0, row[k]), row[k] = k < 3 ? dev_next() : row[k]; return dev_next(); }
static U *__thiscall lungwort_name(U *room, U name, U where) { dev_note(0xbeca40, name), dev_note(0xbeca40, where); for (U k = 0; k < 5; k++) room[k] = dev_next(); return room; }
static U __thiscall lungwort_named(U names, const U *name) { return h6_note<0xbecc10>(names, name[0], name[4]), dev_next(); }
static U *__thiscall lungwort_letters(U **to, U letters) { return h6_note<0xbcfef0>(letters), *to = re_text(re_one_of(RE_WORDS)), *to; }
static U __thiscall lungwort_finds(U **text, const char *what, U from) { return re_note_bytes(0xbd0960, *text), ra_letters(0xbd0960, what), dev_note(0xbd0960, from), dev_next() % 2 ? ~0u : dev_next() % 9; }
static void lungwort_model(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x8000, 0x9800);
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? ic_p(LUNGWORT_A) : 0, a[1] = r.next(), a[2] = r.range(0, 7) ? ic_p(LUNGWORT_B) : 0, a[3] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x1400340) = ic_p(LUNGWORT_A + 0x40), *arena<uint8_t>(LUNGWORT_A + 4) = (uint8_t)r.range(0, 1), *arena<uint8_t>(LUNGWORT_A + 0x44) = (uint8_t)r.range(0, 1);
    *arena<U>(LUNGWORT_B + 0x10) = ic_p(LUNGWORT_C), *arena<U>(LUNGWORT_C + 0x30) = (U)r.range(0, 4), *arena<U>(LUNGWORT_C + 0x34) = ic_p(LUNGWORT_D);
}
// the shaders
template <U AT> static U __stdcall lungwort_says(U device) { return h6_note<AT>(device), dev_next(); }
static U __thiscall lungwort_slot(U self, const char **name, const U *kind, const U *parts, const U *none, U one) { return h6_note<0xc4e040>(self, *kind, *parts, *none, one), ra_letters(0xc4e040, *name), dev_next(); }
static U __thiscall lungwort_look(U self, U **name) { return h6_note<0xbdf180>(self), re_note_bytes(0xbdf180, *name), dev_next(); }
static void lungwort_shaders(Rng &r) {
    strewn_args(r, 4), rc_noise(r, 0x400, 0x2600), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x8000, 0x9800), ic_self(0x318) = (U)r.range(1, 99) * (U)r.range(1, 6), ic_self(0x31c) = (r.next() & ~0xffffu) | (const U[]){0x1ff, 0x200, 0x2ff, 0x300, 0x101, 0x104}[r.range(0, 5)], ic_self(0x478) = r.next(), ic_self(0x4ec) = ic_p(LUNGWORT_A);
    for (U its : {0x13d0e04u, 0x13d0e34u}) rpv_global(its) = r.next();
    rc_noise(r, LUNGWORT_A, LUNGWORT_A + 0x100), *arena<U>(LUNGWORT_A) = (U)r.range(0x10, 0x40), *arena<U>(LUNGWORT_A + 0xc) = ic_p(LUNGWORT_B), *arena<U>(LUNGWORT_B) = ic_p(LUNGWORT_C), *arena<U>(LUNGWORT_C) = r.next();
}
// the sky
static U __thiscall lungwort_value(U where, U which, const U *to) { dev_note(0x4377e0, where), dev_note(0x4377e0, which & 0xffff); if ((U)(uintptr_t)to == 0x10f2fa0) return dev_note(0x4377e0, 1), dev_next(); for (U k = 0; k < 16; k++) dev_note(0x4377e0, to[k]); return dev_next(); }
template <U AT, bool HAS_NO> struct LungwortPick { static U *__thiscall picks(U *room, const U *picture, const U *yes, const U *no, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(AT, *picture), dev_note(AT, *yes), dev_note(AT, HAS_NO ? *no : 2), room[0] = dev_next(), room; } };
static U __thiscall lungwort_looks(U screen, U shown, const U *look) { return h6_note<7004387>(screen, shown, look[0]), dev_next(); }
static U __thiscall lungwort_turned(float *pose, float by) { dev_note(0xc208c0, h6_v(by)); for (U k = 0; k < 16; k++) dev_note(0xc208c0, h6_v(pose[k])), pose[k] = rpx_float(); return dev_next(); }
static void lungwort_sky(Rng &r) {
    strewn_args(r, 0);
    for (U its : {0x10edb40u, 0x10edb30u, 0x10edb38u}) rpv_global(its) = its == 0x10edb40 ? (U)(r.range(0, 9) != 0) : r.range(0, 1) ? r.next() : 0;
    rpv_global(0x13d0db8) = ic_p(LUNGWORT_A), rpv_global(0x12f018c) = ic_p(LUNGWORT_B), *arena<U>(LUNGWORT_B + 0x24) = ic_p(LUNGWORT_B + 0x40), *arena<uint8_t>(LUNGWORT_B + 0x4c) = (uint8_t)r.range(0, 1), rpv_global(0x1106dc0) = (r.next() & ~0xff00u) | (U)r.range(0, 2) << 8;
    rpv_global(0x1103c58) = ic_p(LUNGWORT_F), rc_noise(r, LUNGWORT_F, LUNGWORT_F + 0x400);
    rpq_table(LUNGWORT_A, swift_table(0), {AUV(0xa4, 7004388, AuAny, AuW, AuW, AuW), {0xb0, (void *)lungwort_looks}});
    U *const a = arena<U>(0x60);
    a[0] = r.next(), *(float *)&a[1] = r.real(0, 1), *(float *)&a[2] = r.real(0, 2), *arena<float>(0x100 + 0x74) = r.real(0, 1);
    ic_self(0xec) = ic_p(LUNGWORT_C), *arena<U>(LUNGWORT_C + 0x30) = (r.next() & ~0xffffu) | (U)r.range(1, 3), *arena<U>(LUNGWORT_C + 0x34) = ic_p(LUNGWORT_C + 0x40), *arena<U>(LUNGWORT_C + 0x40) = ic_p(LUNGWORT_C + 0x80), *arena<U>(LUNGWORT_C + 0x80) = ic_p(LUNGWORT_C + 0xc0), *arena<U>(LUNGWORT_C + 0xc0) = r.next();
    au_floats(r, IC_SELF + 0x3a0, IC_SELF + 0x3e0, 5), *arena<uint8_t>(IC_SELF + 0x408) = (uint8_t)r.range(0, 1), au_floats(r, IC_SELF + 0x434, IC_SELF + 0x440, 1);
}
// keys
static U *__thiscall lungwort_opened(U *read, const char *path) { ra_letters(0x446530, path); for (U k = 0; k < 4; k++) read[k] = k ? dev_next() : 0; return read[0] = dev_next() % 4 ? ic_p(LUNGWORT_B) : 0, read; }
static U __thiscall lungwort_word(const U *read, char *to, U most, U *what) {
    h6_note<0x4467d0>(read[0], most), *what = dev_next();
    U &step = *arena<U>(0x54), &many = *arena<U>(0x58);
    if (++many > 60 || !(dev_next() % 50)) return 0;
    U what_now = step++ % 13;
    if (!(dev_next() % 12)) what_now = dev_next() % 13;
    if (!(dev_next() % 20)) step = dev_next() % 13;
    const char *word = what_now == 0 ? (const char *)0xf29000 : what_now == 2 ? (const char *)0xf28ff4 : what_now == 5 ? (const char *)0xf28fe8 : nullptr;
    U length = 0;
    if (word) while (word[length]) to[length] = word[length], length++;
    else if (what_now == 8) {
        for (const char *part = (const char *)0xf28fe4; length < 3; length++) to[length] = part[length];
        for (U parts = dev_next() % 4; parts; parts--) {
            to[length++] = ':';
            const U which = dev_next() % 5;
            for (const char *part = which == 4 ? "xy" : (const char *)(0xf28fc4 + which * 8); *part; part++) to[length++] = *part;
        }
    } else if (what_now == 9) for (const char *part = (const char *)(uintptr_t)arena<U>(0x120)[dev_next() % 5]; *part; part++) to[length++] = *part;
    else for (const U want = what_now == 10 ? 1 + dev_next() % 3 : (what_now == 6 || what_now == 7 ? 16 : 4) + (dev_next() % 8 ? 0 : 1); length < want; length++) to[length] = (char)('0' + dev_next() % 10);
    return length;
}
static int32_t lungwort_differ(const char *one, const char *other, U most = ~0u) { for (; most; most--, one++, other++) { const int a = *one | 0x20, b = *other | 0x20; if (a != b || !*one) return a - b; } return 0; }
static U __thiscall lungwort_same(U, const char *one, const char *other) { return ra_letters(0xcd4880, one), ra_letters(0xcd4880, other), (U)lungwort_differ(one, other); }
static U __cdecl lungwort_same_start(const char *one, const char *other, U most) { return ra_letters(0xdf49cd, one), ra_letters(0xdf49cd, other), dev_note(0xdf49cd, most), (U)lungwort_differ(one, other, most); }
static U __cdecl lungwort_same_case(const char *one, const char *other) { return ra_letters(0xde22df, one), ra_letters(0xde22df, other), (U)lungwort_differ(one, other); }
static char *__cdecl lungwort_at(char *text, int letter) { for (; *text; text++) if (*text == letter) return text; return nullptr; }
static U __cdecl lungwort_scanned(const char *from, const char *as, U *one, U *two) { ra_letters(0xddd661, from), ra_letters(0xddd661, as), *one = dev_next(); if ((U)(uintptr_t)as == 0xf28fb8) *two = dev_next(); return dev_next(); }
static U __thiscall lungwort_longer(U *keys, U room) { return h6_note<0x446710>(room), keys[0] = ic_p(LUNGWORT_G), keys[1] = room > 0x40 ? 0x40 : room, dev_next(); }
static void lungwort_keys(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x54) = (U)r.range(0, 12), *arena<U>(0x58) = 0, *arena<U>(0x60) = (U)r.range(-1, 4);
    for (U k = 0; k < 5; k++) { char *const name = arena<char>(0x140 + k * 0x10); arena<U>(0x120)[k] = ic_p(0x140 + k * 0x10); for (U i = 0; i < 4; i++) name[i] = (char)('a' + r.range(0, 1) + k); name[4] = 0; }
    arena<char>(0x100)[0] = 'a', arena<char>(0x100)[1] = 0;
}
// walked
static U __thiscall lungwort_steps(U its, U does, float time) { return h6_note<0xb84800>(its, does, h6_v(time)), dev_next() % 4 - 1; }
static U __thiscall lungwort_inside(U grid, const U *at) { return h6_note<0x493930>(grid, at[0], at[1]), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static U __thiscall lungwort_square(U grid, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(grid, x, z), *column = (uint8_t)(dev_next() % 5), *row = (uint8_t)(dev_next() % 5), dev_next(); }
static void lungwort_walks(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<float>(0x60) = r.real(0, 3), *arena<U>(LUNGWORT_B + 0x64) = (U)r.range(3, 5), *arena<U>(LUNGWORT_B + 0x68) = (U)r.range(3, 5), *arena<U>(LUNGWORT_B + 0x6c) = ic_p(LUNGWORT_C);
    for (U k = 0; k < 25; k++) *arena<U>(LUNGWORT_C + k * 0x18) = (U)r.range(-1, 1);
    au_floats(r, IC_SELF + 0x40, IC_SELF + 0x48, 50), ic_self(0x60) = (U)r.range(0, 5), au_floats(r, LUNGWORT_A + 0x50, LUNGWORT_A + 0x90, 20);
    *arena<U>(LUNGWORT_A + 0xe4) = ic_p(LUNGWORT_D), *arena<U>(LUNGWORT_D + 4) = ic_p(LUNGWORT_D + 0x40), *arena<U>(LUNGWORT_D + 0x50) = ic_p(LUNGWORT_D + 0x100), *arena<U>(LUNGWORT_D + 0x54) = ic_p(LUNGWORT_D + 0x140), au_floats(r, LUNGWORT_D + 0x140, LUNGWORT_D + 0x160, 3);
}
// a movement goes on
static U **__fastcall lungwort_called(U **to, U what) { return h6_note<0xbdb590>(what), *to = re_text(re_one_of(RE_WORDS)), to; }
static U __cdecl lungwort_written(char *to, const char *as, const char *what) { ra_letters(0xddcdb5, as), ra_letters(0xddcdb5, what); for (U k = 0; k < 4; k++) to[k] = (char)('a' + dev_next() % 9); return to[4] = 0, dev_next(); }
static U __fastcall lungwort_warned(U *const *says, U *const *title) { return re_note_bytes(0x468450, *says), re_note_bytes(0x468450, *title), dev_next(); }
static float __thiscall lungwort_moved(U all, U part, U which, float at) { return h6_note<0x40d010>(all, part, which, h6_v(at)), rpx_float(); }
static void lungwort_moving(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x10ffa14) = r.next(), rpq_table(LUNGWORT_B, swift_table(0), {AUV(4, 7004389, AuAny, AuW, AuW, AuW), AUV(8, 7004390, AuAny, AuW, AuW, AuW)}), ic_self(0xfc) = r.range(0, 4) ? ic_p(LUNGWORT_B) : 0, ic_self(0xc) = ic_p(LUNGWORT_C);
    *arena<U>(LUNGWORT_C + 0x14) = (U)r.range(-1, 4), *arena<U>(LUNGWORT_C + 0x18) = ic_p(LUNGWORT_C + 0x40);
    for (U k = 0; k < 4; k++) *arena<U>(LUNGWORT_C + 0x40 + k * 4) = ic_p(LUNGWORT_C + 0x80 + k * 4), *arena<U>(LUNGWORT_C + 0x80 + k * 4) = (const U[]){3, 3, 1, 4}[r.range(0, 3)], ic_self(0x18 + k * 4) = (U)r.range(-1, 2);
    U *const its = arena<U>(0x100);
    its[0] = (U)r.range(-1, 6), *(float *)&its[1] = r.real(-1, 9), *(float *)&its[2] = r.range(0, 4) ? r.real(0.1f, 6) : r.range(0, 1) ? 0 : r.real(-3, 0), its[3] = (r.next() & 0xffff0000u) | (U)(r.range(0, 4) != 0) | (U)(r.range(0, 3) != 0) << 8, *arena<float>(0x60) = r.range(0, 3) ? r.real(0, 9) : r.real(-9, 99);
}
// a movement made
static U *__fastcall lungwort_first(const U *keeps, U its) { return h6_note<0x401030>(keeps[0], its), dev_next() % 3 ? arena<U>(LUNGWORT_E) : nullptr; }
static U __thiscall lungwort_joins(U mover, U *self) { h6_note<0xbf64e0>(mover), dev_note(0xbf64e0, h6_at(self)); self[0xa0 / 4] = dev_next() % 2 ? 0x3f800000 : dev_next(); if (dev_next() % 2) self[0xbc / 4] = dev_next(), self[0xd8 / 4] = dev_next(); return dev_next(); }
static void lungwort_made(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x8000, 0x9800), rpv_global(0x13e4904) = 1, betony_class<0x10e00>(r, LUNGWORT_A, 0, {}, r.range(0, 4) ? 2 : 0), arena<U>(0x100)[1] = r.range(0, 5) ? ic_p(LUNGWORT_A) : 0, rc_noise(r, IC_SELF, IC_SELF + 0x120);
    rc_noise(r, LUNGWORT_B, LUNGWORT_B + 0x40), *arena<U>(LUNGWORT_B + 0x18) = (U)r.range(-1, 1), rc_noise(r, LUNGWORT_C, LUNGWORT_C + 0x20), *arena<U>(LUNGWORT_C) = (r.next() & 0xff0000ffu) | (U)r.range(0, 9) << 8 | (U)r.range(0, 3) << 16, au_floats(r, LUNGWORT_C + 4, LUNGWORT_C + 0xc, 9), *arena<U>(LUNGWORT_C + 0xc) = (U)r.range(0, 20);
}
static U __fastcall lungwort_has(const char *path) { return ra_letters(0x438a70, path), (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); };
        const auto row_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]); };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; };
        const auto says_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)broom_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, turned = {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}, listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>}, unlistened = AU(cd2b50, AuAny, AuW), number = {0xcd23d0, (void *)&re_number<0xcd23d0>},
                                      lookup = {0xbdf160, (void *)&h6_lookup<0xbdf160>}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found},
                       streams = {AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)spelt_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const std::pair<U, void *> gone_any = {0x40f730, (void *)reed_gone}, narrows = {0xbd01c0, (void *)quick_narrowed}, hides = AU(6b0990, AuAny, AuW), shows = AU(6afc20, AuAny, AuW), ends = AU(bd1880, AuAny, AuW), source_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, prints = {0xddcdb5, (void *)rf_print}, says_so = {0x468450, (void *)swift_said}, file_is = {0xbdac20, (void *)re_is_file},
                                   lights = AUC(a63450, AuAt<AU_A>), search = {0xbe5570, (void *)wordy_search}, searched = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, file_name = {0x4042d0, (void *)re_file_name}, train_leaves = AU(5b0370, AuAny, AuW), called = {0x4040f0, (void *)moss_style};
        const RprStubs libraries = {{0xbdbd90, (void *)reed_library}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9ad0, (void *)spelt_none}, {0xbdaa50, (void *)reed_file}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)reed_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbdbe60, (void *)reed_place}, {0xbd9ba0, (void *)dawn_stream_from}, source_gone, {0xbd9a90, (void *)reed_told}, narrows, file_is, ref_gone, is_there};
        const auto given_six = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; };
        const auto given_eleven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto inside = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)((uint8_t *)AU_SELF + 0xd4, a[0], a[1]) & 0xff; };
        const auto cornered = [](void *fn) { return call_in_place((uintptr_t)fn, AU_SELF, 0x48, flax_corners, nullptr), 0u; };
        const std::pair<U, void *> all_there = {0xbcdfc0, (void *)re_alloc}, some_there = {0xbcdfc0, (void *)flax_alloc}, array = {0xddcf99, (void *)flax_array}, starts = AU(441030, AuAny, AuW);
        const auto sixteen = [](void *fn) { const U a = ic_p(AU_A), n = 0x1234; return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a, a + 4, a + 8, a + 12, n, n, n, n, n, n, n, n, n, n, n, n); };
        const auto read_two = [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4)); };
        const auto pair_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); };
        const auto row_with = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); };
        const auto given_five = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; };
        const RprStubs rows = with(joins, {alloc, AUC(ddc870, AuAny, AuW), narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, ref_gone, handle, {0x4d14b0, (void *)rpr_sign}, AU(6159a0, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuB, AuW, AuW)});
        const std::pair<U, void *> window_title = {0x6a39d0, (void *)moss_titled}, child = AU(6b1330, AuAny, AuW, AuW, AuW), puts = {0xcd23a0, (void *)flax_put}, no_bytes = {0xbd0520, (void *)rf_empty};
        const auto thinks = [](void *fn) { return ((void(__fastcall *)(U, U))fn)(*arena<U>(0x60), ic_p(AU_A)), 0u; };
        const auto message = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; };
        const auto answers_five = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); };
        const auto says_twelve = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]) & 0xff; };
        const auto by_itself = [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; };
        const std::pair<U, void *> tip = {0x6ae070, (void *)rpq_named}, pictured = {0x41cb90, (void *)brief_picture}, icon = AU(67b4b0, AuAny, AuW, AuW, AuW), looked_at = {0x49b9f0, (void *)rd_looked_at}, packs = AU(80a7f0, AuAny, AuW), arrays = {0xddcf39, (void *)keen_each_ended}, part_gone = AU(6835a0, AuAny, AuW), tipped = AU(bd14e0, AuAny, AuW, AuW), part = {0xbd0810, (void *)due_part}, bytes_room = {0xbd02b0, (void *)whin_bytes_room};
        const std::pair<U, void *> odds = {0x475180, (void *)broom_chance}, way = {0x48c620, (void *)broom_way}, finds = {0x488290, (void *)broom_finder}, found_gone = {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, ways_made = AU(48a400, AuFirst, AuW), ground = {0x8d63a0, (void *)gorse_land}, ground_ready = AU(8d41b0, AuAny, AuW, AuW, AuW), over = AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>), paths_made = AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), path_free = AU(71be20, AuYes, AuW, AuW, AuW, AuW, AuW),
                                   time = {0x4363d0, (void *)broom_time}, camera = AU(cd75c0, AuAny, AuW), kept_part = {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, number_read = {0xdde5eb, (void *)broom_number}, asked = {0x6a6ac0, (void *)rpg_asked}, box = AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), framed = {0xc699c0, (void *)gorse_framed}, compares = {0xde22df, (void *)broom_compared};
        const auto shown_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x32) = 0; return 0u; };
        const auto boards_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x6f) = 0; return 0u; };
        const auto glows_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x1e) = 0; return 0u; };
        const auto given_seven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; };
        const auto from_part = [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(0x10d78)), 0u; };
        const auto both_fast = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); };
        const auto four_said = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; };
        const auto four_done = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; };
        au_tests({
            {0xcd8a60, lungwort_model, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {{0xc2c730, (void *)lungwort_base}, {0xbedac0, (void *)lungwort_upright}, AU(cd2b30, AuAny, AuW, AuW), AU(c2b840, AuAny, AuW), AU(bf6330, AuAny, AuW), {0xbeca40, (void *)lungwort_name}, {0xbecc10, (void *)lungwort_named}, AU(bec5e0, AuAny, AuIn<1>), AU(c2e9c0, AuAny, AuW, AuW), AU(c2bac0, AuAny, AuW, AuW), {0xbcdfd0, (void *)re_alloc}, {0xbcfef0, (void *)lungwort_letters}, {0xbd0960, (void *)lungwort_finds}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1400340}, 20000},
            {0xc96960, lungwort_shaders, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {AU(c07350, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c96450, AuAny, AuW), AU(c09090, AuAny, AuW, AuW, AuW, AuW, AuW), {0xbcdfd0, (void *)re_alloc}, {0xbcdfc0, (void *)lungwort_alloc}, AU(cb2ba0, AuFirst, AuW, AuW), AU(c4f590, AuFirst, AuW), AU(be2030, AuFirst, AuW, AuW), {0xcf6a04, (void *)&lungwort_says<0xcf6a04>}, {0xcf6954, (void *)&lungwort_says<0xcf6954>}, AU(c47160, AuAny, AuW), AU(c47120, AuAny, AuW), AU(c4f0c0, AuAny, AuW, AuW), AU(c061d0, AuAny, AuW), AU(c907d0, AuAny, AuW, AuW), {0xc4e040, (void *)lungwort_slot}, AU(c90590, AuAny, AuW, AuW), {0xbcfb10, (void *)hogweed_bytes}, {0xbdf180, (void *)lungwort_look}, AU(c05080, AuAny, AuW, AuW, AuW), AU(bdce30, AuAny, AuW, AuW, AuW), AU(c93570, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13d0e04, 0x13d0e34}, 8000},
            {0x9e6d60, lungwort_sky, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, void *))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(0x100)), 0u; }, {AUC(440fd0, AuAny), AU(43ffb0, AuUpTo<2>, AuW, AuW), {0x4377e0, (void *)lungwort_value}, AUC(425920, AuAny), AU(9fbb70, AuAny, AuW, AuIn<4>), AUC(cec500, AuAny), AU(cec560, AuAny, AuW, AuW, AuW, AuW), {0xc208c0, (void *)lungwort_turned}, {0x85b290, (void *)&LungwortPick<0x85b290, false>::picks}, {0x9e6500, (void *)&LungwortPick<0x9e6500, true>::picks}, AU(ceff50, AuAny, AuW, AuIn<16>, AuW), AU(cf0c00, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x10edb40, 0x10edb30, 0x10edb38, 0x13d0db8, 0x12f018c, 0x1106dc0, 0x1103c58}, 20000},
            {0x446b80, lungwort_keys, [](void *fn) { return ((U(__thiscall *)(void *, void *, U, void *))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60), arena<void>(0x120)); }, {{0x438a70, (void *)lungwort_has}, {0x446530, (void *)lungwort_opened}, {0x4467d0, (void *)lungwort_word}, {0xcd4880, (void *)lungwort_same}, {0xdf49cd, (void *)lungwort_same_start}, {0xde22df, (void *)lungwort_same_case}, {0xddd6b0, (void *)lungwort_at}, {0xddd661, (void *)lungwort_scanned}, {0x446710, (void *)lungwort_longer}, AU(be5360, AuAny, AuW), AU(be4f30, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 20000},
            {0xb60f50, lungwort_walks, [](void *fn) { return ((U(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(LUNGWORT_A)); }, {{0xb84800, (void *)lungwort_steps}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x493930, (void *)lungwort_inside}, {0x8bcc90, (void *)lungwort_square}, AUC(491140, AuAt<LUNGWORT_B>), AU(b83aa0, AuAny, AuW, AuW, AuW)}, {0x1311650}, 20000},
            {0x864a40, lungwort_moving, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)), 0u; }, {{0xbdb590, (void *)lungwort_called}, {0xbcffe0, (void *)nb_room}, {0xddcdb5, (void *)lungwort_written}, {0xbcdfc0, (void *)re_alloc}, {0xbcf850, (void *)nb_text_from}, {0x468450, (void *)lungwort_warned}, {0x40d010, (void *)lungwort_moved}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x10ffa14}, 20000},
            {0xbf68e0, lungwort_made, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(LUNGWORT_B), arena<void>(LUNGWORT_C)); }, {AU(bec8a0, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}, {0xbf64e0, (void *)lungwort_joins}, {0x401030, (void *)lungwort_first}, AU(bf52f0, AuAny, AuW), AU(bf4b60, AuAny, AuW), AU(bf5280, AuAny, AuW)}, {0x13e4904}, 20000},
        });
    }
#endif
