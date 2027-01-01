// Shadows kept of what stands on the land, a car held back by its track, an animal that goes up to a thing (forever/src/rewrite/repeats_zzzzzzzt.cpp).
#if EQUIV_PART == 1
// shadows
template <U AT> static void skirret_turn() { for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(AT, ic_self(0xe0 + k * 4)); }
static U __fastcall skirret_placed(U its) {   // (where its shadow falls changes with the turn)
    dev_note(0x8ea3c0, its), skirret_turn<0x8ea3c0>();
    float *const box = (float *)(uintptr_t)its;
    if (dev_next() % 3) for (U k = 0; k < 3; k++) box[0x20 + k] = rpx_float() / 9, box[0x24 + k] = box[0x20 + k] + (float)(dev_next() % 50) / 9;
    return dev_next();
}
static U __thiscall skirret_box(U *to, const U *from) { for (U k = 0; k < 12; k++) if (k % 4 != 3) dev_note(0x8e62b0, from[k]), to[k] = from[k]; else to[k] = 0; return dev_next(); }
static U __thiscall skirret_box_back(U *to, const U *from) { dev_note(0x8e62f0, (U)(uintptr_t)to); for (U k = 0; k < 12; k++) if (k % 4 != 3) dev_note(0x8e62f0, from[k]); return to[0] ^= 1, dev_next(); }
static U __thiscall skirret_state(U *to, const U *from) { for (U k = 0; k < 16; k++) to[k] = from[k]; return dev_note(0x84d220, from[3]), dev_next(); }
static U __thiscall skirret_together(U looks, const U *list, U many, U colours, U mask) {
    h6_note<0x8ec9d0>(looks, (U)(uintptr_t)list, many, colours, mask);
    for (U k = 0; k < many && k < 16; k++) dev_note(0x8ec9d0, list[k]);
    return dev_next();
}
static U __thiscall skirret_coloured(U self, U bit) { return h6_note<0x70040f4>(self, bit), skirret_turn<0x70040f4>(), dev_next(); }
static void skirret_shadows(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), rpv_global(0x10ed780) = r.range(0, 19) != 0, rpv_global(0x1103b6c) = ic_p(0x14000), rpv_global(0x1103c58) = ic_p(0x14300), rpv_global(0x13d0db8) = ic_p(0x14700), rpv_global(0x13d0e34) = r.next();
    rpv_global(0x1311650) = aspen_or_none(r, 0x15800), *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900), apt_set(0x15904, (uint8_t)r.range(1, 9)), apt_set(0x15905, (uint8_t)r.range(1, 9));
    *arena<float>(0x1590c) = r.real(-9, 0), *arena<float>(0x15910) = r.real(-9, 0), *arena<float>(0x15914) = r.real(1, 3), *arena<float>(0x15918) = r.real(1, 3);
    *arena<float>(0x14020) = r.real(0, 5), *arena<float>(0x14200) = *arena<float>(0x14020) + r.real(1, 9), *arena<float>(0x14110) = *arena<float>(0x14020) + r.real(0, 10);
    rpq_table(0x14700, swift_table(1), {AUV(0x34, 70040f5, AuAny, AuW), AUV(0x44, 70040f6, AuAny, AuW, AuW), AUV(0x50, 70040f7, AuAny, AuW), AUV(0x90, 70040f8, AuAny, AuW, AuOutW<16>), AUV(0x94, 70040f9, AuAny, AuW, AuIn<16>), AUV(0xa4, 70040fa, AuAny, AuW, AuW, AuW), AUV(0xb0, 70040fb, AuAny, AuW, AuW, AuW), AUV(0xc8, 70040fc, AuAny, AuW, AuW)});
    for (U look : {0x14a00u, 0x14b00u}) {
        rpq_table(look, swift_table(2), {AUV(4, 70040fd, AuAny, AuW), {8, (void *)skirret_coloured}, AUV(0xc, 70040fe, AuAny, AuW)});
        *arena<U>(look + 0x10) = ic_p(look + 0x40), *arena<U>(look + 0x58) = ic_p(look + 0x80), *arena<U>(look + 0x80) = ic_p(look + 0xc0), *arena<U>(look + 0xc4) = aspen_or_none(r, look + 0xe0), strcpy(arena<char>(look + 0xe0), look == 0x14a00 ? "tree" : "wall");
    }
    const U many = (U)r.range(0, 6);
    U there = 0, drawn = 0, marked = 0;
    for (U k = 0; k < many; k++) {
        const U its = 0x15000 + k * 0x130;
        const bool is_there = r.range(0, 5) != 0, is_away = r.range(0, 5) == 0, is_drawn = r.range(0, 1), is_marked = is_there && !is_away && r.range(0, 2) == 0;
        apt_set(its, (uint8_t)is_there), apt_set(its + 1, (uint8_t)is_away), apt_set(its + 0xad, (uint8_t)is_drawn), apt_set(its + 0xac, (uint8_t)is_marked);
        if (is_there && !is_away) there++, drawn += is_drawn, marked += is_marked;
        au_floats(r, its + 0x80, its + 0x8c, 15);
        for (U at = 0; at < 12; at += 4) *arena<float>(its + 0x90 + at) = *arena<float>(its + 0x80 + at) + r.real(0, 5);
        *arena<U>(its + 0xa0) = ic_p(0x14c00 + k * 4), *arena<U>(0x14c00 + k * 4) = ic_p(r.range(0, 1) ? 0x14a00 : 0x14b00), *arena<U>(0x14800 + k * 4) = k;
    }
    for (U k = 1; k < many; k++) std::swap(*arena<U>(0x14800 + k * 4), *arena<U>(0x14800 + (U)r.range(0, (int)k) * 4));
    for (U k = 0; k < 8; k++) rpv_global(0x1337fe8 + k * 4) = r.next();
    ic_self(0x118) = ic_p(0x15000), ic_self(0x124) = many, ic_self(0x12c) = ic_p(0x14800), ic_self(0x128) = (U)r.range(0, 2), ic_self(0x120) = there + (r.range(0, 1) ? ic_self(0x128) : 0), ic_self(0x1bc) = drawn, ic_self(0x18c) = marked;
    for (U at : {0x11u, 0x134u, 0x17cu, 0x17du, 0x1a4u}) apt_set(self + at, (uint8_t)r.range(0, 1));
    for (U at : {0x180u, 0x184u, 0x188u}) ic_self(at) = (U)(r.range(0, 9) ? r.range(0, 2) : r.range(-1, 4));
    ic_self(0x170) = (U)r.range(0, 7), ic_self(0x1b8) = (U)r.range(0, 3), ic_self(0x1c0) = r.range(0, 2) ? ic_p(r.range(0, 1) ? 0x14a00 : 0x14b00) : 0;
    au_floats(r, self + 0x190, self + 0x198, 12);
    for (U at = 0; at < 8; at += 4) *arena<float>(self + 0x198 + at) = *arena<float>(self + 0x190 + at) + r.real(-2, 9);
    rpq_table(0x16800, swift_table(3), {AUV(0, 70040ff, AuAny, AuW, AuW), AUV(8, 7004100, AuMaybe<0x16a00>, AuW, AuW, AuW, AuW), AUV(0xc, 7004101, AuAny, AuW)}), rpq_table(0x16900, swift_table(4), {AUV(4, 7004102, AuAny, AuW)});
    for (U at : {0x16804u, 0x16904u}) *arena<U>(at) = (r.next() & 0xffff0000) | (U)r.range(1, 2);
}
// a car
struct SkirretWanted { template <U AT> static void in(U v) { dev_note(AT, *(const U *)(uintptr_t)v), dev_note(AT, ((const uint8_t *)(uintptr_t)v)[4]); } };
static U __thiscall skirret_piece(U *slot, const U *ref) {   // (another piece from here on, mostly)
    h6_note<0x4e6410>((U)(uintptr_t)slot, ref[0], ref[5], ref[6] & 0xff);
    const U which = dev_next() % 8;
    return slot[5] = which == 0 && *arena<U>(0x14060) != 0xd ? 0 : ic_p(which < 3 ? 0x15200 : 0x15600), slot[6] = 1, dev_next();
}
static float __thiscall skirret_far(U self, float a, float b) {
    static const float FAR_OFF[] = {0, 0.0005f, 0.001f, 0.2f, 0.9f, 1, 2, 4.9f, 5, 7, 10, 15};
    return h6_note<0x5dbba0>(self, *(U *)&a, *(U *)&b), FAR_OFF[dev_next() % 12];
}
static float __thiscall skirret_high(U self, U a, U b) { return h6_note<0xbc5be0>(self, a, b), (float)(dev_next() % 9) * 0.025f; }
static U __thiscall skirret_next_one(U self, U car, U one, const U *wanted) {
    h6_note<0x5dab20>(self, car, one), SkirretWanted::in<0x5dab20>((U)(uintptr_t)wanted);
    return dev_next() % 3 || *arena<U>(0x14060) == 0x16 ? ic_p(0x15c00) : 0;
}
static void skirret_car(Rng &r) {
    const U self = IC_SELF;
    static const U DOES[] = {0xd, 0xd, 0xd, 0x16, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46, 0, 1, 0x12, 0x44};
    strewn_args(r, 3), nt_handles(), *arena<float>(0x60) = r.real(0, 1), *arena<U>(0x64) = ic_p(0x14000), *arena<U>(0x68) = ic_p(0x14c00), *arena<float>(0x14c00) = r.range(0, 2) ? r.real(0, 8) : r.range(0, 1) ? 0 : r.real(-1, 0.2f);
    rpq_table(0x14000, swift_table(1), {AUV(0x34, 7004103, AuAny, AuW, AuW)}), *arena<U>(0x14060) = DOES[r.range(0, 23)], *arena<U>(0x1429c) = ic_p(0x14300), au_floats(r, 0x143a8, 0x143b0, 3);
    rpv_global(0x12f5608) = 1, rpv_global(0x12f54e0) = 1, bugle_object(r, 0x15000, 0x15100, 0, 1, 0x100, true), *arena<U>(0x1511c) = 6;
    *arena<U>(0x14764) = ic_p(0x15000), apt_set(0x14778, (uint8_t)r.range(0, 1)), apt_set(0x147ab, (uint8_t)r.range(0, 1)), *arena<float>(0x147b0) = r.range(0, 1) ? r.real(5, 70) : r.range(0, 1) ? 10 : 60.0f;
    for (U piece : {0x15200u, 0x15600u}) rpq_table(piece + 0x40, swift_table(2), {AUV(0x94, 7004104, AuAt<0x15900>, AuW)}), *arena<U>(piece + 0x15c) = ic_p(0x15000), *arena<U>(piece + 0x16c) = r.range(0, 3) ? ic_p(0x15200) : 0, apt_set(piece + 0x170, (uint8_t)(r.range(0, 3) != 0));
    *arena<U>(0x15910) = (U)r.range(2, 4), *arena<U>(0x15918) = r.next(), *arena<U>(0x15964) = (U)r.range(6, 7);
    quick_link(0x24, 1), ic_self(0x28) = ic_p(0x15000), apt_set(self + 0x3c, (uint8_t)r.range(0, 1)), ic_self(0x38) = ic_p(r.range(0, 1) ? 0x15200 : 0x15600);
    apt_set(self, (uint8_t)(r.range(0, 19) != 0)), ic_self(4) = (U)r.range(0, 3), *arena<float>(self + 8) = r.range(0, 4) ? r.real(0, 1) : (float)r.range(0, 1), *arena<float>(self + 0xc) = r.real(0, 6), *arena<float>(self + 0x10) = r.real(0, 3), *arena<float>(self + 0x14) = r.real(0, 3);
    *arena<float>(self + 0x18) = r.real(0, 2), *arena<float>(self + 0x1c) = r.real(0, 1), *arena<float>(self + 0x20) = r.real(0, 4), *arena<float>(self + 0x40) = r.range(0, 2) ? r.real(0, 1) : 0, apt_set(self + 0x44, (uint8_t)r.range(0, 1)), apt_set(self + 0x45, (uint8_t)r.range(0, 1)), *arena<float>(self + 0x48) = r.real(0, 7);
    *arena<U>(0x15c60) = DOES[r.range(0, 23)], *arena<float>(0x15c70) = r.real(0, 6), *arena<U>(0x15dc4) = (U)r.range(0, 3);
}
// an animal
static U __thiscall skirret_square(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 2), *row = (uint8_t)(dev_next() % 2), dev_next(); }
static U __thiscall skirret_its_square(U self, uint8_t *column, uint8_t *row) { return h6_note<0xb55fd0>(self), *column = (uint8_t)(dev_next() % 2), *row = (uint8_t)(dev_next() % 2), dev_next(); }
static U __thiscall skirret_spot(U self, float *to, const U *from) {
    h6_note<0xb567f0>(self);
    if (from) for (U k = 0; k < 3; k++) dev_note(0xb567f0, from[k]);
    const float off = (float[]){0.1f, 0.2f, 0.3f, 2}[dev_next() % 4];
    const U by = dev_next() & 1 ? IC_SELF + 0xb0 : 0x14530;
    for (U k = 0; k < 3; k++) to[k] = *arena<float>(by + k * 4) + rpx_float() / 143 * off;
    if (dev_next() % 8 == 0) to[1] = *arena<float>(0x14534) + (dev_next() & 1 ? 1.0f : -1.0f);
    return dev_next();
}
static float __thiscall skirret_reach(U self, U animal) { return h6_note<0xb23a50>(self, animal), (float)(dev_next() % 100) / 90; }
static float __thiscall skirret_leap(U self, U animal) { return h6_note<0xb23a10>(self, animal), dev_next() % 3 ? (float)(dev_next() % 100) / 60 : dev_next() & 1 ? 0 : -1.0f; }
static U *__thiscall skirret_made(U *to, U its) { dev_note(0xb24850, its); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to; }
static U __thiscall skirret_taken(U self, const U *from) { dev_note(0xb246c0, self); for (U k = 0; k < 7; k++) dev_note(0xb246c0, from[k]); return dev_next(); }
static void skirret_animal(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), nt_handles(), quick_link(0xc8, 1), ic_self(0xcc) = ic_p(0x1c000), rpv_global(0x13ceabc) = 1, bugle_object(r, 0x15000, 0x15100, 0, 1, 0x100, true), *arena<U>(0x1511c) = 6, ic_self(0x7c) = ic_p(0x15000);
    if (r.range(0, 19) == 0) *arena<U>(0x1500c) = 0;
    const bool is_known = r.range(0, 1);
    apt_set(self + 0x90, (uint8_t)is_known), ic_self(0x8c) = r.range(0, 19) ? ic_p(0x14000) : 0;
    ic_self(0x94) = (U)(r.range(0, 29) ? r.range(0, 9) < 7 ? r.range(0, 2) == 0 ? 0 : r.range(0, 1) ? 1 : r.range(0, 1) ? 2 : 7 : r.range(3, 6) : 8);
    for (U at : {self + 0xb0, self + 0xf0, 0x14530u}) for (U k = 0; k < 3; k++) *arena<float>(at + k * 4) = k == 1 ? 1.0f : r.real(0, 12);
    for (U at : {self + 0xf0, 0x14530u}) if (r.range(0, 2)) for (U k = 0; k < 3; k++) *arena<float>(at + k * 4) = *arena<float>(self + 0xb0 + k * 4) + r.real(-0.15f, 0.15f);
    if (r.range(0, 1)) *arena<float>(0x14534) = 1;
    ic_self(0xc4) = (U)r.range(0, 1), apt_set(self + 0xe4, (uint8_t)(r.range(0, 2) == 0)), ic_self(0xe8) = (U)(r.range(0, 3) ? r.range(0, 9) : r.range(9, 12)), *arena<uint16_t>(self + 0xc0) = (uint16_t)(r.range(0, 1) | r.range(0, 1) << 8);
    au_floats(r, 0x14500, 0x14530, 1), rpv_global(0x13d0038) = aspen_or_none(r, 0x14700), rpq_table(0x14700, swift_table(1), {AUV(0, 7004105, AuYes, AuW, AuB, AuB, AuW, AuW, AuW), AUV(0xc, 7004106, AuAny, AuW, AuB, AuB), AUV(0x18, 7004107, AuAny, AuW, AuW), AUV(0x1c, 7004108, AuAny, AuW, AuW)});
    *arena<U>(0x14650) = r.range(0, 2) ? r.next() : r.next() & ~3u, *arena<U>(0x14684) = ic_p(0x14800), *arena<U>(0x14808) = (U)r.range(2, 5), *arena<U>(0x1480c) = ic_p(0x14840), *arena<U>(0x1484c) = (U)r.range(0, 2), apt_set(0x145d0, (uint8_t)(r.range(0, 2) == 0));
    rpv_global(0x1311650) = aspen_or_none(r, 0x15800), *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900), apt_set(0x15904, (uint8_t)r.range(3, 6)), apt_set(0x15905, (uint8_t)r.range(3, 6));
    *arena<float>(0x1590c) = r.real(-1, 2), *arena<float>(0x15910) = r.real(-1, 2), *arena<float>(0x1591c) = r.real(0.2f, 0.6f), *arena<float>(0x15920) = r.real(0.2f, 0.6f), *arena<U>(0x15924) = ic_p(0x15a00), au_floats(r, 0x15a00, 0x15d60, 9);
}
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
            {0x8ed250, skirret_shadows, nothing, wordy_texts({{0xbcdfc0, (void *)bistort_room}, known, {0x8d63a0, (void *)tormentil_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0xbcf850, (void *)nb_text_from}, {0xbd0490, (void *)nb_empty}, AU(8e6150, AuAny, AuW, AuW), AU(8e7130, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), {0x84d220, (void *)skirret_state},
              AU(4377e0, AuAny, AuW, AuH, AuIn<16>), AU(8ea140, AuAny, AuW, AuW, AuW), {0x8ec9d0, (void *)skirret_together}, {0x8ea3c0, (void *)skirret_placed}, AU(8e9e40, AuAny, AuW), AU(8e6330, AuAny, AuW, AuIn<4>), AUF(bec340, AuAt<0x16800>, AuW, AuW, AuW), AUF(be8fe0, AuAt<0x16900>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW),
              {0x8e62b0, (void *)skirret_box}, {0x8e62f0, (void *)skirret_box_back}, AU(8e8870, AuAny, AuW), AU(8ec360, AuAny, AuW, AuW, AuW, AuW)}),
             {0x10ed780, 0x1103b6c, 0x1103c58, 0x13d0db8, 0x13d0e34, 0x1311650, 0x1337fe8, 0x1337fec, 0x1337ff0, 0x1337ff4, 0x1337ff8, 0x1337ffc, 0x1338000, 0x1338004}, 100000},
            {0x576d40, skirret_car, given_three, {handle, along, odds, {0x4e6410, (void *)skirret_piece}, {0x40f730, (void *)escallonia_unlinked}, AU(560f80, AuAt<0x14400>, AuW), AU(564420, AuAt<0x14900>, AuW), AU(5610c0, AuAt<0x15600>, AuW), AU(55f590, AuFloat, AuW), AU(5657b0, AuFloat, AuW), AU(5dbcd0, AuAny, AuW, AuInOut<1>), AU(5daa80, AuMaybe<0x15a00>, AuW, AuW, AuW),
              AU(5dbbf0, AuUpTo<2>, AuW, AuW, AuW, AuW), {0x5dab20, (void *)skirret_next_one}, {0x5dbba0, (void *)skirret_far}, {0xbc5be0, (void *)skirret_high}}, {0x12f5608, 0x12f54e0}, 200000},
            {0xb25e60, skirret_animal, given, {{0xbcdfc0, (void *)bistort_room}, known, odds, let_go, no_handle, {0x8d63a0, (void *)tormentil_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(b7a5a0, AuAt<0x14400>, AuW), AU(b7aad0, AuAny, AuW, AuW), AUC(b79110, AuAt<0x14700>), AU(b354d0, AuAny, AuW, AuW), {0xb55fd0, (void *)skirret_its_square}, {0x8bcc90, (void *)skirret_square},
              AU(b448b0, AuAt<0x14500>, AuW), {0xb567f0, (void *)skirret_spot}, AU(b55f90, AuUpTo<2>, AuW), AU(b55b40, AuAt<0x14600>, AuW), AU(b44cd0, AuAt<0x14680>, AuW), AU(b12e10, AuAt<0x14900>, AuW, AuW, AuW, AuW), AU(b13680, AuAny, AuW, AuW), AU(b47380, AuAny, AuW, AuW), AU(b7e920, AuAt<0x14900>, AuW), {0xb24850, (void *)skirret_made}, {0xb246c0, (void *)skirret_taken},
              {0x40f730, (void *)&re_struct_gone<0x40f730>}, {0xb23a50, (void *)skirret_reach}, {0xb23a10, (void *)skirret_leap}, AU(b7e8a0, AuAt<0x14900>, AuIn<3>, AuW), AU(b1f6e0, AuAny, AuW, AuIn<3>), AUF(b7e830, AuAt<0x14900>, AuW, AuB), AUF(b2f490, AuMaybe<0x14900>, AuW, AuIn<3>), AU(b14c80, AuAt<0x14900>, AuW, AuW, AuW, AuW),
              AU(b14a70, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AUF(b25c60, AuAt<0x14900>, AuW, AuIn<3>, AuIn<3>, AuW, AuW), AU(b23990, AuAny, AuW, AuW), AU(b589c0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), AU(b55f70, AuAny, AuW)}, {0x13ceabc, 0x13d0038, 0x1311650}, 120000},
        });
    }
#endif
