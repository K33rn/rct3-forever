// Forty-one functions: windows ended, seats, meshes, pictures, buttons, programs, paths, grids, names, lights, clothes, cars described, materials, screens, fences, flows, animals reached, fonts,
// models, ways, caches, sprites, files read in parts, pools, food, questions, files unpacked, sounds listed, riders told, kinds read, waters painted (forever/src/rewrite/repeats_zzzzzy.cpp).
#if EQUIV_PART == 1
static void borage_letters(U at, const char *words) { char *const to = arena<char>(at); U n = 0; do to[n] = words[n]; while (words[n++]); }
static void borage_note(U at, const char *words) { U n = 0; do dev_note(at, (uint8_t)words[n]); while (words[n++]); }
static void borage_particles(Rng &r) {
    static const uint16_t WINDOWS[] = {0xec, 0xf0, 0x104, 0x11c, 0x120, 0x110, 0x128, 0x12c, 0x124, 0x134};
    strewn_args(r, 0), ic_self(0x114) = aspen_or_none(r, 0x14800), ic_self(0x108) = aspen_or_none(r, 0x14904), *arena<U>(0x14900) = (U)r.range(0, 5);
    for (U k = 0; k < 10; k++) ic_self(WINDOWS[k]) = comfrey_thing(r, 0x14000 + k * 0x10);
}
// the next seat
static void borage_seat(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x12f5544) = 0, ic_self(0x38) = ic_p(0x1c000), *arena<U>(0x1c00c) = ic_p(0x14000), tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 9) ? 1 : 0, 0);
    ic_self(0x58) = (U)r.range(-1, 2), *arena<U>(0x150c4) = (U)r.range(1, 4), rpq_table(0x14800, swift_table(1), {AUV(0x30, 7003207, AuAny, AuW, AuW, AuW)}), rpq_table(IC_SELF, swift_table(2), {AUV(0x14, 7003208, AuAny, AuW)});
}
// a mesh
static void borage_mesh(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x15000), ic_self(0x20) = ic_p(0x14800), *arena<U>(0x14000) = ic_p(0x14100), *arena<U>(0x14004) = (U)r.range(0, 3), *arena<U>(0x14008) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) {
        const U row = 0x14100 + k * 0x40, room = 0x15800 + k * 0x200;
        *arena<U>(row + 4) = ic_p(room), *arena<U>(row + 0x10) = ic_p(room + 0x80), *arena<U>(row + 0x18) = ic_p(room + 0x100), *arena<U>(row + 0x20) = ic_p(room + 0x180), lovage_ref(row + 0x28, 0x1c000 + r.range(0, 2) * 0x40, k);
    }
    *arena<U>(0x14800) = (U)r.range(-1, 5), *arena<U>(0x1480c) = (U)r.range(-1, 9), *arena<U>(0x14804) = ic_p(0x14900), *arena<U>(0x14810) = ic_p(0x14a00), *arena<U>(0x14818) = ic_p(0x14b00), *arena<U>(0x14820) = ic_p(0x14c00);
}
static void borage_picture(Rng &r) { strewn_args(r, 1), apt_byte(r, IC_SELF + 0xc, 5), ic_self(0x10) = aspen_or_none(r, 0x14000), ic_self(0x20) = aspen_or_none(r, 0x14100); }
static void borage_button(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 12) ? 0x1ed8c00 + (U)r.range(0, 33) : 0, ic_self(0x614) = r.range(0, 2) ? 0 : r.next(), ic_self(0x144) = (U)r.range(0, 5), ic_self(0x5f0) = r.range(0, 1) ? 0 : r.next();
    for (U k = 0; k < 0x20; k++) ic_self(0x748 + k * 4) = 0x1ed8c00 + k;
}
static void borage_listener(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13ce94c) = 0, ic_self(0x44) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x14000), tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 5) ? 1 : 0, 0);
    ic_self(0x7c) = aspen_or_none(r, 0x14904), *arena<U>(0x14900) = (U)r.range(0, 5);
}
// programs
static U __thiscall borage_shader(U self, U what, U *how) { return h6_note<7003209>(self, what), *how ^= dev_next(), dev_next() % 6 ? dev_next() | 1 : 0; }
static U __thiscall borage_known(U all, U what) { return h6_note<0xc477d0>(all, what), *arena<uint16_t>(0x13f80) = (uint16_t)(dev_next() % 4), dev_next() % 4 ? 0 : ic_p(0x13f80); }
static void borage_alike(U at) { *arena<U>(at) = ic_p(swift_table(6)), *arena<U>(at + 0x24) = 2, *arena<U>(at + 0x28) = ic_p(0x14300 + dev_next() % 5 / 4 * 0x10), *arena<uint16_t>(at + 0x2c) = 7, *arena<uint16_t>(at + 0x2e) = (uint16_t)(dev_next() % 4 ? 3 : 4); }
static U __thiscall borage_program(U self, U whose, U its, U what, U how) { return h6_note<0xc4ea20>(self, whose, its, what, how), borage_alike(h6_at((void *)(uintptr_t)self)), self; }
static U __thiscall borage_put(U all, U what, const U *number) { return h6_note<0xc47660>(all, what, *number & 0xffff), dev_next(); }
static void borage_programs(Rng &r) {
    strewn_args(r, 1), comfrey_ended(0x14800, swift_table(6)), ic_self(8) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x20, (void *)borage_shader}}), ic_self(0x6c) = (U)r.range(r.range(0, 9) ? 1 : 0, 5), ic_self(0x78) = ic_p(0x14200);
    for (U k = 0; k < 6; k++) {
        const U at = 0x15000 + k * 0x40;
        *arena<U>(0x14200 + k * 4) = ic_p(at), *arena<U>(at) = ic_p(swift_table(6)), *arena<U>(at + 0x24) = r.range(0, 9) ? 2 : 1, *arena<U>(at + 0x28) = ic_p(0x14300 + (r.range(0, 4) == 0) * 0x10), *arena<uint16_t>(at + 0x2c) = r.range(0, 6) ? 7 : 8, *arena<uint16_t>(at + 0x2e) = r.range(0, 3) ? 3 : 4;
    }
}
static void borage_path(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), *arena<U>(0x14100) = wordy_text((const char *[]){"a/b\\c/d", "", "/", "Style\\Main", "Own/Rides//My"}[r.range(0, 4)], true);
}
// grids
static void borage_grid(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(-1, 4) : 0xfe, apt_set(IC_SELF + 0x58, (uint8_t)r.range(1, 3)), apt_set(IC_SELF + 0x59, (uint8_t)r.range(1, 4)), ic_self(0x5c) = ic_p(0x14104), *arena<U>(0x14100) = (U)r.range(0, 24);
    for (U k = 0; k < 24; k++) *arena<U>(0x14108 + k * 0x18) = r.range(0, 1) ? r.next() | 1 : 0;
}
// texts by their many
static void __stdcall borage_texts(U all, U size, U many, U make, U unmake) {
    h6_note<0xddcf99>(all, size, many, make, unmake);
    for (U k = 0; k < many && k < 0x40; k++) *(U *)(uintptr_t)(all + k * size + (size == 0x18 ? 4 : 0)) = wordy_text("");
}
static void borage_names(Rng &r) {
    static const char *const WORDS[] = {"Tangent", "", "World"};
    strewn_args(r, 3), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), arena<U>(0x60)[1] = aspen_or_none(r, 0x14100), arena<U>(0x60)[2] = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) borage_letters(0x14200 + k * 0x20, WORDS[k]);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = r.range(0, 4) ? ic_p(0x14200 + r.range(0, 2) * 0x20) : 0;
}
static void borage_inputs(Rng &r) {
    strewn_args(r, 5), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), arena<U>(0x60)[4] = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) arena<U>(0x60)[1 + k] = ic_p(0x14100 + k * 0x40);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = wordy_any();
}
static void borage_mover(Rng &r) {
    strewn_args(r, 0), nt_handles(), lovage_ref(IC_SELF + 0x134, 0x1c000, 0), ic_self(0x130) = comfrey_thing(r, 0x14000), ic_self(0x14c) = r.range(0, 2) ? 0 : comfrey_thing(r, 0x14200), ic_self(0x150) = r.range(0, 1) ? ~0u : r.next();
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = comfrey_thing(r, 0x14300 + k * 0x10);
}
static void borage_lights(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = 0x1ed8c00, ic_self(0x390) = ic_p(0x14000), ic_self(0x394) = (U)r.range(-1, 2), ic_self(0x3c4) = ic_p(0x15000), ic_self(0x3c8) = (U)r.range(-1, 3);
    for (U k = 0; k < 2; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14010 + k * 0x10), *arena<U>(0x14010 + k * 0x10) = (U)r.range(0, 2), *arena<U>(0x14014 + k * 0x10) = (U)r.range(0, 2), *arena<U>(0x14018 + k * 0x10) = ic_p(0x14100 + k * 0x100);
    for (U k = 0; k < 8; k++) for (U i = 0; i < 4; i++) *arena<U>(0x14100 + k * 0x40 + i * 4) = r.range(0, 1) ? ic_p(0x14400 + r.range(0, 3) * 0x20) : 0;
    for (U k = 0; k < 4; k++) *arena<U>(0x14414 + k * 0x20) = ic_p(0x15000 + (k * 2 + 1) * 0x150), *arena<U>(0x14418 + k * 0x20) = (U)r.range(0, 2);
    for (U k = 0; k < 9; k++) *arena<U>(0x15000 + k * 0x150) = r.range(0, 3) ? r.next() | 0x10 : r.next() & ~0x10u, *arena<U>(0x15130 + k * 0x150) = r.range(0, 3) ? 0x1ed8c00 : r.next();
}
// clothes
struct BorageHalf { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(0x15000 + dev_next() % 4 * 0x100) : 0; } };
static void borage_clothes(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x130abd8) = r.next(), *arena<U>(0x1410c) = (U)r.range(-1, 6), *arena<U>(0x14110) = ic_p(0x14200), ic_self(0x5b4) = r.range(0, 1) ? r.next() | 0x80000000 : r.next() & 0x7fffffff, ic_self(0x5bc) = aspen_id(r);
    for (U k = 0; k < 5; k++) lovage_ref(IC_SELF + 0x124 + k * 0x14, 0x1c000 + r.range(0, 2) * 0x40, k);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? 0 : r.next() | 1;
}
static void borage_car(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), *arena<U>(0x14104) = aspen_or_none(r, 0x14200), borage_letters(0x14200, r.range(0, 1) ? "OwnCar" : "x"); }
static void borage_shapes(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 3), *arena<U>(0x14118) = ic_p(0x15000);
    for (U k = 0; k < 4; k++) apt_byte(r, 0x15001 + k * 0x130, 1);
    for (U at : {8u, 0x14u}) ic_self(at) = (U)r.range(0, 5), ic_self(at + 4) = ic_self(at) + (U)(r.range(0, 1) * r.range(1, 3)), ic_self(at + 8) = ic_p(0x14400 + at * 0x10);
    ic_self(0x20) = ic_p(0x14600);
}
static void borage_materials(Rng &r) {
    const U which = (U)r.range(0, 1), model = 0x14000 + which * 0x150;
    strewn_args(r, 1), arena<U>(0x60)[0] = which, ic_self(0x14) = ic_p(0x14000), rpv_global(0x10ffa14) = r.next(), *arena<U>(model + 8) = ic_p(0x14800), *arena<U>(model + 0xc) = ic_p(0x14400), *arena<U>(0x1480c) = ic_p(0x14880);
    *arena<U>(0x14414) = (U)r.range(0, 3), *arena<U>(0x14418) = ic_p(0x14480), *arena<U>(0x14624) = (U)r.range(0, 3), *arena<U>(0x14628) = ic_p(0x14680), *arena<U>(0x147c4) = (U)r.range(0, 3), *arena<U>(0x148b4) = (U)r.range(0, 1), *arena<U>(0x14a08) = ic_p(0x15000);
    if (r.range(0, 1)) *arena<U>(0x14880) &= 0xffffff;
    for (U k = 0; k < 3; k++) *arena<U>(0x14480 + k * 4) = ic_p(0x14500 + k * 0x20), *arena<U>(0x14500 + k * 0x20) = (U)(r.range(0, 4) ? r.range(0, 1) * 3 : r.range(1, 5)), *arena<U>(0x14508 + k * 0x20) = ic_p(0x14600), *arena<U>(0x14514 + k * 0x20) = ic_p(0x14780), *arena<U>(0x14680 + k * 4) = ic_p(0x14700 + k * 0x10), *arena<U>(0x1470c + k * 0x10) = (U)r.range(1, 3),
        *arena<U>(model + 0x70 + k * 4) = (U)r.range(0, 3), *arena<U>(model + 0xa0 + k * 4) = ic_p(0x14900 + k * 0x20);
    for (U k = 0; k < 4; k++) *arena<U>(0x15060 + k * 0x70) = ic_p(0x15400 + k * 0x40);
}
// screens
static U __stdcall borage_modes(U self, U which, U format) { return dev_note(7003210, self - ic_p(0)), dev_note(7003210, which), dev_note(7003210, format), dev_next() % 3 ? (U)-(int)(dev_next() % 2) : 1 + dev_next() % 5; }
static U __stdcall borage_mode(U self, U which, U format, U i, U *mode) {
    static const U WIDE[] = {640, 800, 1024, 1280}, HIGH[] = {480, 600, 768, 1024};
    for (U v : {self - ic_p(0), which, format, i}) dev_note(7003211, v);
    return mode[0] = WIDE[dev_next() % 4], mode[1] = HIGH[dev_next() % 4], mode[2] = dev_next(), mode[3] = dev_next(), dev_next();
}
struct BorageFormat { typedef U T; static U out(U) { return 0x13 + dev_next() % 8; } };
static void borage_screens(Rng &r) {
    static const U WIDE[] = {640, 800, 1024, 1680}, HIGH[] = {480, 600, 768, 1050};
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14100), arena<U>(0x60)[1] = ic_p(0x14200), ic_self(4) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x18, (void *)borage_modes}, {0x1c, (void *)borage_mode}}), *arena<U>(0x14100) = WIDE[r.range(0, 3)], *arena<U>(0x14104) = HIGH[r.range(0, 3)];
}
static void borage_fence(Rng &r) {
    strewn_args(r, 5), arena<U>(0x60)[0] = r.range(0, 7) ? ic_p(0x14000) : 0, arena<U>(0x60)[1] = r.range(0, 7) ? ic_p(r.range(0, 7) ? 0x14100 : 0x14000) : 0, arena<U>(0x60)[2] = ic_p(0x14200), arena<U>(0x60)[3] = ic_p(0x14210), arena<U>(0x60)[4] = (r.next() & ~0xffu) | (U)(r.range(0, 1) * r.range(1, 255));
    rpv_global(0x12f56d4) = aspen_or_none(r, 0x15000), rpv_global(0x133a170) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, r.range(0, 5) ? 1 : 0, 0);
    au_floats(r, 0x14200, 0x1421c, 300), *arena<float>(0x14204) = *arena<float>(0x14214) + (r.range(0, 4) ? (float)r.range(0, 1600) / 100 : 7.999f);
    ic_self(0x328) = ic_p(0x14300), ic_self(0x32c) = ic_p(0x14400), *arena<U>(0x14320) = ic_p(0x14500), *arena<U>(0x14420) = ic_p(0x14540);
}
// cars marked
static U __thiscall borage_place(U design, U *x, U *z) { return h6_note<0x8386a0>(design), *x = dev_next(), *z = dev_next(), dev_next(); }
static void borage_cars(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 4), rpv_global(0x130b5c8) = 0, rpv_global(0x130bbec) = 0, rpv_global(0x12f5608) = 1;
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 9) ? 1 : 0, 0), tarn_class<0x10f00>(r, 0x15000, swift_table(1), {}, r.range(0, 3) ? 1 : 0, 2);
    for (U k = 0; k < 4; k++) {
        const U car = 0x14000 + k * 0x200;
        ic_self(0x30 + k * 4) = aspen_or_none(r, car), *arena<U>(car) = ic_p(swift_table(0)), *arena<U>(car + 0x9c) = ic_p(0x15800 + k * 0x80), *arena<U>(car + 0xbc) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<U>(0x15848 + k * 0x80) = (U)r.range(-1, 0x2f);
    }
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? ic_p(0x15000) : 0;
}
static U __cdecl borage_line(U self, U line, U one, const char *how, const char *name, U a, U b, U c, U d, U e, U f) { return h6_note<0xc092e0>(self, line, one), borage_note(0xc092e1, how), borage_note(0xc092e2, name), h6_note<0xc092e3>(a, b, c, d, e, f), dev_next(); }
static void borage_draws(Rng &r) {
    strewn_args(r, 0), rpv_global(0x140013c) = aspen_or_none(r, 0x14000), sumac_nodes(0x14000, 0x14010, (U)r.range(0, 4), 0x14200, 0x20);
    for (U k = 0; k < 5; k++) { for (U i = 0; i < 6; i++) *arena<U>(0x14200 + k * 0x20 + i * 4) = (U)r.range(-20, 5000); *arena<U>(0x14218 + k * 0x20) = ic_p(0x14400 + k * 0x10), borage_letters(0x14400 + k * 0x10, r.range(0, 1) ? "Water" : "Sky"); }
}
static void borage_flows(Rng &r) {
    const U many = 6, which = (U)r.range(0, 5);
    strewn_args(r, 1), arena<U>(0x60)[0] = which, ic_self(8) = ic_p(0x14000), ic_self(0x14) = ic_p(0x14100), ic_self(0x20) = ic_p(0x14300), ic_self(0x24) = (U)r.range(1, 6), ic_self(0x28) = (U)r.range(0, 4), ic_self(0x2c) = (U)r.range(0, 3), ic_self(0x30) = (U)r.range(0, 3), *arena<U>(AU_A + 0x54) = ic_p(0x15000), *arena<U>(AU_A + 0x2c) = r.next(), *arena<U>(0x15028) = ic_p(0x15100), *arena<U>(0x15034) = ic_p(0x15200);
    for (U k = 0; k < many; k++) {
        const U at = 0x14100 + k * 0x2c;
        *arena<U>(at + 8) = (U)r.range(-1, (int)k - 1), *arena<U>(at + 0xc) = k + 1 < many && r.range(0, 3) ? (U)r.range((int)k + 1, 5) : ~0u, *arena<U>(at + 0x28) = (U)r.range(-1, 5);
        for (U i = 0; i < 4; i++) *arena<U>(at + 0x14 + i * 4) = (U)r.range(0, 9);
    }
}
// an animal reached
static U __thiscall borage_animal_at(U animal, float *where) { h6_note<0x740390>(animal); for (U k = 0; k < 3; k++) where[k] = rpx_float(); return dev_next(); }
static void borage_keeper(Rng &r) {
    strewn_args(r, 1), ic_self(0x10) = r.range(0, 9) ? *arena<U>(0x1452c) : r.next(), apt_set(0x14408, (uint8_t)(r.range(0, 9) ? r.next() | 2 : r.next() & ~2u)), *arena<U>(0x14518) = (U)r.range(0, 9), *arena<U>(0x144e0) = aspen_id(r), ic_self(0x2c) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x24) = aspen_id(r), apt_byte(r, IC_SELF + 0x28, 1), ic_self(0x14) = (U)r.range(0, 90);
    rpv_global(0x13d0038) = aspen_or_none(r, 0x15000), *arena<U>(0x1510c) = (U)r.range(0, 20), rpq_table(0x15000, swift_table(0), {AUV(0, 7003212, BasilMostly, AuW, AuB, AuB, AuW, AuW, AuB), AUV(0x18, 7003213, AuAny, AuW, AuIn<3>), AUV(0x1c, 7003214, AuAny, AuW, AuW), AUV(0xc, 7003215, AuAny, AuW, AuB, AuB)});
}
static U __fastcall borage_font_at(U a, U b, const U *key, U d, U *at) { return h6_note<0xe03cd0>(a, b, key[0], key[1], key[2], d), *at = dev_next() % (rpv_global(0x141dcdc) + 1), dev_next() % 2; }
static void borage_fonts(Rng &r) { strewn_args(r, 4), arena<U>(0x60)[2] = ic_p(0x14800), rpv_global(0x141dce4) = ic_p(0x14000), rpv_global(0x141dcdc) = (U)r.range(0, 5), rpv_global(0x141dce8) = (U)r.range(0, 6); }
static void borage_model(Rng &r) {
    static const uint8_t FIELDS[] = {0xa0, 0xa4, 0xa8, 0xac, 0xb0, 0xb4};
    strewn_args(r, 6), rpv_global(0x1310ef8) = r.next(), *arena<float>(0x74) = (float)r.range(-90, 90) / 7;
    for (U k = 0; k < 6; k++) ic_self(FIELDS[k]) = r.range(0, 3) ? arena<U>(0x60)[k] : k == 5 ? 0x3fc00000 : r.next();
}
static void borage_placed(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 4), ic_self(0x34) = (U)r.range(0, 3), ic_self(0x38) = ic_self(0x34) ? ic_p(0x14000) : 0; }
static void borage_way(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14004) = ic_p(0x14100), *arena<U>(0x1400c) = (U)r.range(-1, 3), ic_self(0x17c) = ic_p(0x15000), *arena<U>(0x15004) = ic_p(0x15100), *arena<U>(AU_A + 0x54) = r.next(), *arena<U>(AU_A + 0x2c) = r.next();
    rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7003216, AuAny, AuW, AuB, AuB, AuW)});
}
static U __thiscall borage_field(U *self, const char *name, const char *as, U size, U place) { return h6_note<0x8088c0>((U)(uintptr_t)self, size, place), borage_note(0x8088c1, name), borage_note(0x8088c2, as), (U)(uintptr_t)self; }
static void borage_caches(Rng &r) { strewn_args(r, 3), burdock_maker(r, 0x130ac54), rpv_global(0x130ac18) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(7), {}, r.range(0, 1), 0), rpv_global(0x130ac4c) = comfrey_thing(r, 0x14000); }
// sprites
static U __thiscall borage_look(U self, const U *now, const U *look, U view) { return h6_note<0x976940>(self, *now, *look, view), dev_next(); }
static void borage_sprites(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14400), arena<U>(0x60)[1] = (U)r.range(-1, 5), rpv_global(0x12f018c) = ic_p(0x14000), *arena<U>(0x14024) = ic_p(0x14100), apt_byte(r, 0x14102, 1), rpv_global(0x13d0db8) = ic_p(0x14200), rpv_global(0x1103c58) = ic_p(0x14600), *arena<U>(AU_A + 0x54) = r.next(), *arena<U>(AU_A + 0x2c) = r.next();
    rpq_table(0x14200, swift_table(0), {AUV(0xa4, 7003217, AuAny, AuW, AuW, AuW), AUV(0xb8, 7003218, AuAny, AuW, AuW, AuW)});
    for (U k = 0; k < 5; k++) *arena<U>(0x14400 + k * 4) = ic_p(0x15000 + k * 0x40), *arena<U>(0x15020 + k * 0x40) = ic_p(0x15400 + r.range(0, 3) * 0x40), *arena<U>(0x1501c + k * 0x40) = r.range(0, 1) ? r.next() | 1 : 0, *arena<U>(0x1541c + k * 0x40) = (U)r.range(0, 2);
}
// a file read in parts
static void __cdecl borage_error(const char *how, const char *name) { borage_note(0xc34850, how), borage_note(0xc34851, name); }
static void borage_chunk(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[2] = (U)r.range(-1, 40), ic_self(0x44) = r.range(0, 2) ? r.range(0, 1) ? r.next() : arena<U>(0x60)[2] : ~0u, rpv_global(0x10f3058) = (rpv_global(0x10f3058) & ~0xffu) | (U)(r.range(0, 5) != 0), ic_self(0x24) = wordy_text(r.range(0, 1) ? "main" : "Style\\x", true);
    ic_self(0x90) = (U)r.range(0, 3), ic_self(0x94) = aspen_or_none(r, 0x14000), ic_self(0x60) = (U)(r.range(0, 1) ? 5 : r.range(-1, 6)), ic_self(0x2c) = (U)r.range(0, 45), ic_self(0x88) = ic_p(0x14300), *arena<uint16_t>(0x14208) = (uint16_t)r.range(0, 3), *arena<U>(0x14210) = ic_p(0x14240);
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 8) = ic_p(0x14100 + k * 0x10), rpq_table(0x14100 + k * 0x10, swift_table(0), {AUV(0x14, 7003219, AuAny, AuW, AuW, AuW), AUV(0x1c, 7003220, AuAny, AuW, AuW)});
}
// pools
static U __thiscall borage_more(U self, U many) { return h6_note<0xce7450>(self, many), *(U *)(uintptr_t)(self + 0x28) = many, dev_next(); }
static void borage_pools(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = (U)r.range(0, 1), ic_self(0x20) = ic_p(0x14000), ic_self(0x28) = (U)r.range(0, 3), ic_self(0x30) = (U)r.range(-1, 3), *arena<U>(0x14a08) = ic_p(0x15000);
    for (U k = 0; k < 4; k++) rpv_global(0x10f4688 + k * 4) = 100 * (k + 1), *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x40), *arena<U>(0x14100 + k * 0x40) = (U)r.range(0, 3), apt_byte(r, 0x14104 + k * 0x40, 1), *arena<U>(0x14108 + k * 0x40) = (U)(r.range(0, 1) ? -1 : r.range(0, 9)), *arena<U>(0x1410c + k * 0x40) = (U)r.range(0, 400), *arena<U>(0x14110 + k * 0x40) = (U)r.range(0, 150);
    for (U k = 0; k < 2; k++) for (U i = 0; i < 2; i++) *arena<U>(0x15060 + k * 0x70) = ic_p(0x15400 + k * 0x40), *arena<U>(0x15400 + k * 0x40 + i * 0x10) = ic_p(0x15600 + (k * 2 + i) * 0x40), *arena<U>(0x15618 + (k * 2 + i) * 0x40) = (U)r.range(1, 300);
}
static U __thiscall borage_food(U self, U a, U b, U c, U where, U *name) { return h6_note<0xb0fd40>(self, a, b, c, where), nb_note(0xb0fd40, name), --name[0], self; }
static void borage_kind(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(-1, 3); }
static void borage_question(Rng &r) { strewn_args(r, 0), ic_self(0x1b8) = aspen_id(r), rpv_global(0x12fd650) = aspen_or_none(r, 0x14000), rpv_global(0x1302f20) = aspen_or_none(r, 0x14100), spelt_words(0x14000, "Sure"), spelt_words(0x14100, "Delete"); }
// choices
static U __thiscall borage_leaves(U self, U how) { return h6_note<7003221>(self, how), ic_self(0xd8) = *(U *)(uintptr_t)ic_self(0xd8), dev_next(); }
static void borage_choices(Rng &r) {
    static const uint16_t WINDOWS[] = {0x108, 0x10c, 0x118, 0x110, 0x11c, 0x114, 0x120, 0x124, 0x128, 0x12c, 0xf4, 0xf8, 0xfc, 0x100, 0x104};
    strewn_args(r, 0), sumac_nodes(IC_SELF + 0xd8, 0x14800, (U)r.range(0, 4), 0x14900, 0x10);
    for (U k = 0; k < 4; k++) rpq_table(0x14900 + k * 0x10, swift_table(0), {{0, (void *)borage_leaves}});
    for (U k = 0; k < 15; k++) ic_self(WINDOWS[k]) = comfrey_thing(r, 0x14000 + k * 0x10);
}
// a file unpacked
static U __thiscall borage_opened(U *, const char *name, U how) { return borage_note(0xbe5b20, name), dev_note(0xbe5b20, how), dev_next(); }
static U __thiscall borage_read(U *, uint8_t *to, U size) {
    dev_note(0xbe5020, size);
    if (dev_next() % 16 == 0) return 0;
    for (U k = 0; k < size && k < 0x100; k++) to[k] = (uint8_t)((int)(dev_next() % 13) - 6);
    return dev_next() | 1;
}
static U __thiscall borage_roomier(U *self, U room) { return dev_note(0xa3d440, room), self[0] = ic_p(0x14000), self[1] = room, dev_next(); }
template <U AT, U MOST> static U __thiscall borage_told(U *) { return dev_note(AT, 1), dev_next() % MOST; }
static void borage_unpacked(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14800), borage_letters(0x14800, "Track.dat"); }
static void borage_moved(Rng &r) {
    strewn_args(r, 4), rpv_global(0x130638c) = 0, arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), *arena<U>(0x14000) = ic_p(0x14200), apt_byte(r, 0x14006, 1), *arena<uint16_t>(0x1400a) = (uint16_t)r.range(0, 3), *arena<U>(0x1400c) = aspen_or_none(r, 0x14400);
    *arena<U>(0x14100) = ic_p(0x14300), *arena<uint16_t>(0x1410a) = (uint16_t)r.range(0, 2), *arena<uint16_t>(0x14108) = (uint16_t)(*arena<uint16_t>(0x1410a) + r.range(1, 4)), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7;
    for (U k = 0; k < 4; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x15000 + k * 0x100), *arena<U>(0x15000 + k * 0x100) = ic_p(swift_table(0));
    if (r.range(0, 5) == 0 && *arena<uint8_t>(0x14006) == 0) *arena<U>(0x14200) = 0;
}
// sounds listed
static U __cdecl borage_said(U line, U column, const char *how, U number, const char *name, double loud, const char *a, const char *b) { return h6_note<0x496c60>(line, column, number), borage_note(0x496c61, how), borage_note(0x496c62, name), dev_note(0x496c63, ((const U *)&loud)[0]), dev_note(0x496c63, ((const U *)&loud)[1]), borage_note(0x496c64, a), borage_note(0x496c65, b), dev_next(); }
static void borage_sounds(Rng &r) {
    const U kind = (U)r.range(0, 3);
    strewn_args(r, 4), arena<U>(0x60)[0] = kind;
    for (U k = 1; k < 4; k++) arena<U>(0x60)[k] = ic_p(0x14000 + k * 4);
    *arena<U>(0x14008) = (U)r.range(33, 41), sumac_nodes(0x14010, 0x14020, (U)r.range(0, 5), 0x14800, 0x80), rpv_global(0x10edda8 + kind * 0x18) = *arena<U>(0x14010);
    for (U k = 0; k < 6; k++) *arena<float>(0x14814 + k * 0x80) = (float)r.range(-900, 900) / 70, *arena<U>(0x14844 + k * 0x80) = wordy_any(), apt_byte(r, 0x14810 + k * 0x80, 1), apt_byte(r, 0x14811 + k * 0x80, 1);
}
// riders told
struct BorageRef { U w[5]; };
static void borage_unlinked(const U *ref) { ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3]; }
static U __thiscall borage_rider(U self, U what, BorageRef whom, BorageRef nothing) {
    h6_note<7003222>(self, what);
    for (const BorageRef *ref : {&whom, &nothing}) dev_note(7003223, h6_at((void *)(uintptr_t)ref->w[1])), dev_note(7003223, ref->w[4] == (U)(uintptr_t)ref), borage_unlinked(ref->w);
    return dev_next();
}
static void borage_given(uint8_t *area, void *) { ((U *)area)[0] = *arena<U>(0x60), feels_joined((U *)area + 1, ic_p(0x1c000)); }
static void borage_riders(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130654c) = 0, ic_self(0x48) = (U)r.range(-1, 3), ic_self(0x60) = ic_p(0x14000), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {{0xe0, (void *)borage_rider}}, 1, 0), *arena<U>(0x10e18) = 7;
    for (U k = 0; k < 3; k++) *arena<U>(0x14004 + k * 0x14) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000);
}
// kinds read by name
static U __cdecl borage_alike_names(const char *a, const char *b) { return borage_note(0xde22df, a), borage_note(0xde22df, b), (U)strcmp(a, b); }
static U __thiscall borage_read_more(U *reader, U *to, U size) { return h6_note<0x809210>((U)(uintptr_t)reader, size), *to = dev_next() % 5, dev_next(); }
static U __thiscall borage_state(U *state) { dev_note(0x807d00, 1); for (U k = 0; k < 3; k++) state[k] = dev_next(); return dev_next(); }
static U __thiscall borage_state_gone(const U *state) { dev_note(0x807d20, 1); for (U k = 0; k < 3; k++) dev_note(0x807d20, state[k]); return dev_next(); }
static void borage_kinds(Rng &r) {
    static const char *const NAMES[] = {"Walls", "Paths", "Rides"};
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14800), arena<U>(0x60)[1] = ic_p(0x14810), borage_letters(0x14810, NAMES[r.range(0, 2)]), *arena<U>(0x14800) = ic_p(0x14900), ic_self(0) = ic_p(0x14000), ic_self(4) = (U)r.range(-1, 4);
    for (U k = 0; k < 8; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14040 + k * 0x10), *arena<U>(0x14040 + k * 0x10) = aspen_or_none(r, 0x14100 + k * 0x40), *arena<U>(0x14134 + k * 0x40) = ic_p(0x14400 + k * 0x10), borage_letters(0x14400 + k * 0x10, NAMES[r.range(0, 2)]), *arena<U>(0x14914 + k * 4) = (U)r.range(0, 4);
    const U first = (U)r.range(0, 99);
    *arena<U>(0x14908) = first, *arena<U>(0x14904) = first + (U)(r.range(0, 7) ? r.range(0, 3) * 4 : -4), *arena<U>(0x1490c) = first + (U)r.range(0, 32);
}
static void borage_named(Rng &r) {
    const int room = r.range(0, 4);
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 7), ic_self(0) = room ? ic_p(0x14004) : 0, *arena<U>(0x14000) = (U)room, ic_self(4) = room ? ic_p(0x14200) : 0, ic_self(8) = (U)r.range(0, room), ic_self(0xc) = (U)room;
    for (U k = 0; k < 4; k++) *arena<U>(0x14008 + k * 0x18) = wordy_any();
}
static void borage_waters(Rng &r) {
    strewn_args(r, 4), ic_self(0x64) = (U)r.range(0, 4), ic_self(0x68) = (U)r.range(0, 4), ic_self(0x6c) = ic_p(0x14000), rpv_global(0x12f468c) = aspen_or_none(r, 0x14400), rpv_global(0x10f0a18) = r.next(), *arena<U>(0x14408) = 4, *arena<U>(0x14410) = ic_p(0x14500), *arena<U>(0x14430) = ic_p(0x14600);
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (U)r.range(k < 2 ? 1 : 0, 3);
    for (U k = 0; k < 16; k++) *arena<U>(0x14000 + k * 0x18) = (U)r.range(-1, 2), *arena<float>(0x14600 + k * 4) = (float)r.range(-3, 3);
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
            {0x9dc8f0, borage_particles, nothing, {{0xddcf39, (void *)moor_each_gone}, AU(659b40, AuAny, AuW)}, {}, 20000},
            {0x4cf580, borage_seat, nothing, {AU(4ce0e0, AuMaybe<0x15000>, AuW), AU(561240, AuAt<0x14800>, AuW, AuW), AU(50e6d0, AuUpTo<5>, AuW), AU(4cdf90, AuAt<0x15001>, AuW), AU(5a7300, AuAt<0x15000>, AuW, AuW), AU(503860, AuAny, AuW)}, {0x12f5544}, 20000},
            {0x934360, borage_mesh, given_two, {handle, let_go, unlinked, AU(933450, AuAny, AuW, AuW), AU(92e7f0, AuAny, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0xa3e3e0, borage_picture, answers_of, {all_there, AU(a402b0, AuFirst, AuW, AuW), AU(a40300, AuAny, AuW, AuW)}, {}, 20000},
            {0x4f8830, borage_button, given, {AU(4f6200, AuAny, AuW, AuW), AU(4f65f0, AuAny, AuW, AuW), AU(4f6670, AuAny, AuW, AuW), AU(4f66f0, AuAny, AuW, AuW), AU(4f1740, AuAny, AuW, AuW), AU(4f5530, AuAny, AuW, AuW, AuW, AuW, AuW), AU(4f67c0, AuAny, AuW), AU(4f6810, AuAny, AuW), AU(4f6860, AuAny, AuW), AU(4f68b0, AuAny, AuW), AU(4f6900, AuAny, AuW), AU(4f52a0, AuAny, AuW), AU(4f6940, AuAny, AuW), AU(4f6c10, AuAny, AuW), AU(4f3cb0, AuAny, AuW)}, {}, 40000},
            {0xb46ef0, borage_listener, nothing, {{0xddcf39, (void *)moor_each_gone}, AU(40f730, AuAny, AuW), AU(b33390, AuAny, AuW), AU(b45700, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x13ce94c}, 20000},
            {0xc4f0e0, borage_programs, answers_of, {all_there, {0xc477d0, (void *)borage_known}, {0xc4ea20, (void *)borage_program}, AU(c46ce0, BasilMostly, AuW, AuW), AU(c48db0, AuAny, AuW, AuW), {0xc47660, (void *)borage_put}, AU(c484a0, AuAny, AuW), AU(c48640, AuAny, AuW)}, {}, 20000},
            {0xcaddf0, borage_path, both_fast, wordy_texts({{0xbcfa40, (void *)h9c_byte_copy}, bytes_room}), {}, 10000},
            {0x94c610, borage_grid, says_of, {AUF(93d870, AuAt<0x15004>, AuB, AuB), AU(93cd30, AuAny, AuW, AuW), AU(93cbe0, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(93d990, AuAny, AuW), AU(94ad30, AuAny, AuW)}, {}, 20000},
            {0x94c160, borage_grid, says_of, {AUF(93d870, AuAt<0x15004>, AuB, AuB), AU(93cd30, AuAny, AuW, AuW), AU(93cbe0, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(93d990, AuAny, AuW), AU(94ad30, AuAny, AuW), AU(93d7b0, AuAny, AuW, AuB, AuB, AuB, AuB)}, {}, 20000},
            {0xc4c320, borage_names, answers_three, wordy_texts({{0xddcf99, (void *)borage_texts}, no_bytes}), {}, 10000},
            {0xc49180, borage_inputs, answers_five, wordy_texts({{0xddcf99, (void *)borage_texts}}), {}, 10000},
            {0xb52b70, borage_mover, nothing, {let_go, no_handle, AU(b47f20, AuAny, AuW, AuW), AU(b529b0, AuAny, AuW), AU(5f7710, AuAny, AuW)}, {}, 20000},
            {0x88e0b0, borage_lights, given, {AU(90d380, AuAny, AuW, AuW)}, {}, 20000},
            {0x7f8d60, borage_clothes, nothing, {handle, let_go, unlinked, AU(7fa730, AuMaybe<0x14100>, AuW, AuB), AUC(741e60, AuAny), AU(7bbde0, BorageHalf, AuW, AuW), AUC(4751e0, AuAny), AU(762a10, AuAny, AuW), AU(6f1010, AuUpTo<3>, AuW), AU(6f13c0, AuFloat, AuW)}, {0x130abd8}, 20000},
            {0x5a7740, borage_car, both_fast, wordy_texts({called, is_there, ref_gone}), {}, 5000},
            {0x8ea430, borage_shapes, given, {AUC(8ea330, AuAt<0x14000>), {0xbcdfd0, (void *)re_alloc}}, {}, 20000},
            {0x891df0, borage_materials, given, {AUC(ce7cc0, AuAt<0x14a00>), AU(40c3a0, AuUpTo<4>, AuW, AuW)}, {0x10ffa14}, 40000},
            {0xc042a0, borage_screens, given_three, {AU(bd3c60, BorageFormat, AuW), AU(bd3dc0, AuAny, AuW)}, {}, 40000},
            {0x929420, borage_fence, given_five, {AU(925dd0, AuAny, AuW, AuW, AuW, AuW), AU(927630, AuAny, AuW, AuW, AuW), AU(923f60, AuAny, AuW, AuW, AuW)}, {0x12f56d4, 0x133a170}, 40000},
            {0x500250, borage_cars, given, {{0x8386a0, (void *)borage_place}, AU(4ffe20, AuAny, AuW, AuW, AuW, AuW), AU(5000e0, AuAny, AuW, AuW, AuW, AuW), AU(500160, AuAny, AuW, AuW, AuW, AuW)}, {0x130b5c8, 0x130bbec, 0x12f5608}, 40000},
            {0xcd65a0, borage_draws, nothing, {{0xc092e0, (void *)borage_line}}, {0x140013c}, 20000},
            {0xafa2e0, borage_flows, given, {known, AUC(40a090, AuAt<AU_A>), AU(8bfef0, AuAny, AuW, AuW, AuW), AU(417c20, AuAny, AuW, AuW)}, {}, 40000},
            {0xb84f90, borage_keeper, given, {AU(7a6670, AuMaybe<0x14000>, AuW), {0x740390, (void *)borage_animal_at}, {0x8bcc90, (void *)mugwort_where}, AU(7ae680, BasilSo, AuW, AuB, AuB), AUC(b79110, AuAt<0x15000>), AUC(b0e190, AuAt<0x15100>), AUF(73cb50, AuAny, AuW, AuW, AuB, AuB), AU(b0e0d0, AuAny, AuW)}, {0x13d0038}, 40000},
            {0xe03e90, borage_fonts, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {alloc, {0xe03cd0, (void *)borage_font_at}, AU(e03da0, AuAny, AuW, AuW), AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x141dce4, 0x141dce8, 0x141dcdc}, 20000},
            {0x82ef60, borage_model, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {AU(82b350, AuAny, AuW), AU(876740, AuAny, AuW, AuW), AUC(841750, AuAny), AU(840660, AuAny, AuW, AuW), AU(82b060, AuAny, AuW, AuW, AuW), AU(82b140, AuAny, AuW, AuW, AuW), AU(82b220, AuAny, AuW, AuW), AU(829b70, AuAny, AuW), AU(82b5c0, AuAny, AuW)}, {0x1310ef8}, 40000},
            {0x838530, borage_placed, given, {{0xbcdfd0, (void *)re_alloc}}, {}, 20000},
            {0xb69dc0, borage_way, given, {known, AUC(40a090, AuAt<AU_A>), AU(b0e0f0, AuAny, AuW, AuW), {0x8bcc90, (void *)mugwort_where}}, {}, 20000},
            {0x80d930, borage_caches, answers_three, {alloc, AU(800a80, AuAny, AuW, AuW, AuW, AuW), AU(be79b0, AuFirst, AuW, AuW, AuW), {0x8088c0, (void *)borage_field}, {0x8087e0, (void *)rpk_put}}, {0x130ac54, 0x130ac18, 0x130ac4c}, 20000},
            {0x9769e0, borage_sprites, given_two, {known, AUC(40a090, AuAt<AU_A>), AU(8bdf80, AuAny, AuW, AuOutW<12>), AU(4377e0, AuAny, AuW, AuH, AuIn<12>), AUC(425920, AuAny), AU(9fbf10, AuAny, AuW), {0x976940, (void *)borage_look}, AU(9686a0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x12f018c, 0x13d0db8, 0x1103c58}, 20000},
            {0xc40280, borage_chunk, given_three, wordy_texts({bytes_room, {0xc34850, (void *)borage_error}, AU(c3c850, AuAny, AuW, AuW, AuW), AU(c3b2c0, AuMaybe<0x14200>, AuW, AuW, AuW), AU(c3b9e0, AuAny, AuW, AuW)}), {0x10f3058}, 20000},
            {0xce7ef0, borage_pools, given_two, {AUC(ce7cc0, AuAt<0x14a00>), AU(ce7370, AuAny, AuW, AuW, AuW, AuW), AU(ce6820, AuAny, AuW, AuW), {0xce7450, (void *)borage_more}, AUC(cefbb0, AuAny), AU(cefc40, AuAny, AuW, AuW), AU(cefdd0, AuAny, AuW, AuW)}, {0x10f4688, 0x10f468c, 0x10f4690, 0x10f4694}, 40000},
            {0xb10430, borage_kind, both_fast, wordy_texts({{0xbcdfc0, (void *)&lovage_alloc<0xb0>}, {0xb0fd40, (void *)borage_food}}), {}, 5000},
            {0xa4ad40, borage_question, nothing, wordy_texts({box, asked, AU(6a65b0, AuAny, AuW)}), {0x12fd650, 0x1302f20}, 5000},
            {0x9b9d40, borage_choices, nothing, {AU(6b0ea0, AuAny, AuW)}, {}, 20000},
            {0xa3d4c0, borage_unpacked, answers_of, {{0xbe5b20, (void *)borage_opened}, AU(be40d0, BasilMostly, AuX), {0xbe4030, (void *)&borage_told<0xbe4030, 40>}, {0xbe40b0, (void *)&borage_told<0xbe40b0, 40>}, {0xbe5020, (void *)borage_read}, {0xa3d440, (void *)borage_roomier}, AU(be5360, AuAny, AuX), AU(be4f30, AuAny, AuX)}, {}, 20000},
            {0x72f480, borage_moved, four_done, {{0xbcdfd0, (void *)re_alloc}}, {0x130638c}, 20000},
            {0x47c6e0, borage_sounds, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; }, wordy_texts({narrow, {0x496c60, (void *)borage_said}}), {0x10edda8, 0x10eddc0, 0x10eddd8, 0x10eddf0}, 10000},
            {0x779b60, borage_riders, [](void *fn) { return call_in_place((uintptr_t)fn, AU_SELF, 0x18, borage_given, nullptr), 0u; }, {no_handle, let_go}, {0x130654c}, 20000},
            {0x801ae0, borage_kinds, answers_two, {{0xde22df, (void *)borage_alike_names}, {0x809210, (void *)borage_read_more}, {0x807d00, (void *)borage_state}, {0x807d20, (void *)borage_state_gone}, AU(8018e0, AuAny, AuW, AuW, AuW), AU(801980, AuAny, AuW, AuW, AuW)}, {}, 40000},
            {0x499720, borage_named, given, wordy_texts({{0xddcf99, (void *)borage_texts}, {0xddcf39, (void *)moor_each_gone}}), {}, 10000},
            {0xb9a520, borage_waters, given_four, {AUC(87c930, AuAny), AUC(494470, AuAt<0x14400>), AU(494920, BasilSo, AuW, AuW, AuW), AU(4948d0, AuUpTo<3>, AuW, AuW, AuW), AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, BasilSo, AuW, AuW, AuW), AU(87c460, AuAny, AuW, AuW, AuW, AuIn<1>)}, {0x12f468c, 0x10f0a18}, 20000},
        });
    }
#endif
