// Long functions that say the same thing again and again, the seventeenth lot (forever/src/rewrite/repeats_q.cpp), on what the files before have.
#if EQUIV_PART == 1
static void rpq_table(U object, U table, std::vector<std::pair<U, void *>> slots) {   // an object's own functions
    *arena<U>(object) = ic_p(table);
    for (const auto &s : slots) *arena<void *>(table + s.first) = s.second;
}
template <U AT, class... A> static void __thiscall rpq_with_text(void *self, U *text, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...), nb_note(AT, text), --text[0]; }   // (a text given for good)
template <U AT, U GIVES> static U __thiscall rpq_there(void *self) { h6_note<AT>((U)(uintptr_t)self); return *arena<U>(GIVES); }
template <U AT, U GIVES> static U __thiscall rpq_there_of(void *self, U a) { h6_note<AT>((U)(uintptr_t)self, a); return *arena<U>(GIVES); }
template <U AT, class... A> static U __thiscall rpq_yes(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return (dev_next() & ~0xffu) | (dev_next() % 2); }
// a window of files
static const char *const RPQ_NAMES[] = {"", "Rock", "rock", "My Park"};
static U **__thiscall rpq_typed(void *self, U **to) { h6_note<0x70000f4>((U)(uintptr_t)self), *to = re_text(re_one_of(RPQ_NAMES)); return to; }
static void __thiscall rpq_chosen(void *self, U **folder, U **name) { h6_note<0x7000114>((U)(uintptr_t)self), nb_note(0x7000114, *folder), nb_note(0x7000114, *name); }
static void rpq_window(Rng &r) {
    rpq_table(IC_SELF, 0x1e000, {{0x104, (void *)&h6tv<0x7000104>}, {0x114, (void *)rpq_chosen}, {0x118, (void *)&h6tv<0x7000118>}});
    for (U at : {0x1c600u, 0x1c640u}) rpq_table(at, 0x1e200, {{0xf4, (void *)rpq_typed}});
    rpp_text(r, 0x1c000, RPQ_NAMES), ic_self(0x194) = ic_p(0x1c000), *arena<U>(0x1c000) = (U)r.range(1, 2);
    ic_self(0x168) = ic_p(0x1c200), *arena<U>(0x1c378) = r.range(0, 4) ? ic_p(0x1c400) : 0, *arena<U>(0x1c4e0) = ic_p(0x1c640), ic_self(0x170) = ic_p(0x1c600);
    ic_self(0x164) = ic_p(0x1c800), *arena<U>(0x1c8d4) = ic_p(0x1ca00), *arena<U>(0x1cc78) = r.next(), ic_self(0x2d0) = r.range(0, 2) ? r.next() : *arena<U>(0x1cc78);
    *arena<uint8_t>(IC_SELF + 0x2e4) = (uint8_t)(r.range(0, 2) == 0);
    arena<U>(0x60)[0] = ic_one_of(r, 0x13u, 0x14u, 0x15u, 0x1au, 0x1au, 0x1au, 0x2e796fbfu, 0x2e796fc0u, 0x2e796fc1u, 0x2e796fbfu, 0x12u, 0x16u, 0x1bu, 0x2e796fc2u, 0x2e796fbeu);
    arena<U>(0x60)[1] = ic_p(ic_one_of(r, 0x1c600u, 0x1c640u, 0x1c640u, 0x1ca00u, 0x1ca00u, 0x1c680u));
}
// a picture of the screen
static int __cdecl rpq_digit(int c) { dev_note(0xdde81c, (U)c); return c >= '0' && c <= '9' ? 4 : 0; }
static U **__thiscall rpq_shot(void *self, U **to) {
    static const char *const SHOTS[] = {"Shot0001.bmp", "Shot0012.bmp", "Shot0907.bmp", "Shot1000.bmp", "Shot00x1.bmp", "Shot000.bmp", "Shot0a00.bmp", "Shotx001.bmp", "Shot000x.bmp", "a_b0044.bmp", "a_b0403.bmp", "a_b0403.bmpp", "0000.bmp", "0032.bmp"};
    h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(SHOTS[(*arena<U>(0x1c300) + dev_next() % 2) % 14], true), **to = 1 + dev_next() % 2;
    return to;
}
static U __thiscall rpq_goes_on(void *self) { h6_note<0x7000014>((U)(uintptr_t)self), *arena<U>(0x1c300) = dev_next(); return (dev_next() & ~0xffu) | (dev_next() % 6 != 0 && *arena<U>(0x2c) < 0x10000); }
static void __thiscall rpq_saved(void *self, const char *path) { h6_note<0x700001c>((U)(uintptr_t)self), ra_letters(0x700001c, path); }
static void rpq_screen(Rng &r) {
    static const char *const NAMES[] = {"a b", "a\tb", "", "Shot"};
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpq_shot, *arena<void *>(0x1c124) = (void *)rpq_goes_on, *arena<void *>(0x1c130) = (void *)&rpl_goes<0x7000010, 1>;
    if (r.range(0, 5)) *arena<void *>(0x1c130) = (void *)&rpq_there<0x7000010, 0x1c304>, *arena<U>(0x1c304) = 0xffffff00;
    rpq_table(0x1c200, 0x1e000, {{0xc8, (void *)&h6tv<0x70000c8, U>}, {0xcc, (void *)&rpq_there<0x70000cc, 0x1c308>}, {0x1c, (void *)rpq_saved}});
    *arena<U>(0x1c308) = ic_p(0x1c240), *arena<U>(0x1c240) = ic_p(0x1e000), *(U *)0x13d0db8 = ic_p(0x1c200);
    const char *const name = NAMES[r.range(0, 3)];
    for (int i = 0; i < 5; i++) if ((arena<char>(0x1c320)[i] = name[i]) == 0) break;
    arena<U>(0x60)[0] = r.range(0, 2) ? ic_p(0x1c320) : 0;
}
// an object of a group
static U __thiscall rpq_good(void *self, U *path, U *name) { h6_note<0x53d720>((U)(uintptr_t)self); for (U *t : {path, name}) nb_note(0x53d720, t), --t[0]; return (dev_next() & ~0xffu) | (dev_next() % 2); }
template <U AT, class... A> static U __thiscall rpq_object(void *self, U **path, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...), nb_note(AT, *path); return ic_p(0x1d400); }
static void rpq_group(Rng &r) {
    static const char *const NAMES[] = {"Rock", "Tree", "rock", ""};
    rc_noise(r, 0x1d400, 0x1d480), rpp_text(r, 0x1c000, NAMES), *arena<U>(0x1c040) = ic_p(0x1c000), rpp_text(r, 0x1c080, NAMES), ic_self(0x2c) = ic_p(0x1c080), rpp_text(r, 0x1c0c0, NAMES), *arena<U>(0x1d460) = ic_p(0x1c0c0);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1c040), a[1] = r.range(0, 1) ? r.next() | 1 : 0;
    for (int i = 2; i < 7; i++) a[i] = r.next();
    a[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    ic_self(0x30) = ic_p(0x1c100), ic_self(0x34) = (U)r.range(0, 3);
    U text = 0x1c800;
    for (U g = 0; g < 3; g++) {
        const U group = 0x1c140 + g * 0x10;
        *arena<U>(0x1c100 + g * 4) = ic_p(group), *arena<U>(group) = r.next();
        const U n = (U)r.range(0, 3);
        U before = group + 8;   // (so that the first has one before it)
        for (U i = 0; i <= n; i++) {
            const U node = 0x1c200 + g * 0x100 + i * 0x10, kind = 0x1c500 + g * 0x100 + i * 0x10;
            *arena<U>(i ? before : group + 4) = ic_p(node), *arena<U>(before) = ic_p(node), *arena<U>(node) = 0, *arena<U>(node + 4) = ic_p(before), before = node;
            *arena<U>(node + 8) = ic_p(kind), *arena<uint8_t>(kind + 4) = (uint8_t)(r.range(0, 2) == 0);
            for (U at : {0u, 8u}) rpp_text(r, text, NAMES), *arena<U>(text) = 2, *arena<U>(kind + at) = ic_p(text), text += 0x40;
        }
    }
    ic_self(0x48) = ic_p(0x1d300), *arena<U>(0x1d300) = ic_p(0x1d310), *arena<U>(0x1d314) = ic_p(0x1d300);
}
// an animal's own name
static U __cdecl rpq_any() { dev_note(0x4751e0, 1); return dev_next() % 5 ? dev_next() >> 1 : 81 * (dev_next() % 9) + dev_next() % 8; }
static U __thiscall rpq_species(void *self) { h6_note<0xb44ef0>((U)(uintptr_t)self); return ic_p(0x1c000); }
static U **__thiscall rpq_both(void *self, U **to, U *given, U *second) {
    h6_note<0xb3a0b0>((U)(uintptr_t)self);
    for (U *t : {given, second}) nb_note(0xb3a0b0, t), --t[0];
    *to = re_text(re_one_of(RE_WORDS));
    return to;
}
static U **__thiscall rpq_whole(void *self, U **to, U *both) { h6_note<0xb3c160>((U)(uintptr_t)self), nb_note(0xb3c160, both), --both[0], *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __thiscall rpq_known(void *all, U **name, U self) { h6_note<0xb70350>((U)(uintptr_t)all, self), nb_note(0xb70350, *name); return (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
static void rpq_animal(Rng &r) {
    static const char *const SPECIES[] = {"Lion", "Zebra", "zebra", "3rd", "", "Ape", "[x", "@a", "`b", "{c"}, *const NAMES[] = {"Leo", "Lily", "zed", "", "Arne", "3", "@", "Zoe", "[a"};
    rpp_text(r, 0x1c100, SPECIES), *arena<U>(0x1c03c) = r.range(0, 9) ? ic_p(0x1c110) : 0;
    ic_self(0xa4) = (U)r.range(0, 4);
    for (U i = 0; i < 24; i++) rpp_text(r, 0x1c400 + i * 0x20, NAMES), *arena<U>(0x1c200 + i * 4) = r.range(0, 9) ? ic_p(0x1c410 + i * 0x20) : 0;
    *(U *)0x1106d20 = ic_p(0x1c200), *(U *)0x1106d34 = ic_p(0x1c220), *(U *)0x1106d38 = ic_p(0x1c240), *(U *)0x1106d28 = (U)r.range(1, 8), *(U *)0x1106d2c = (U)r.range(1, 8), *(U *)0x1106d24 = (U)r.range(1, 4), *(U *)0x13ceee8 = r.next();
    for (U k : {0u, 1u}) re_text_at(r, 0x1c800 + k * 0x40, "own"), ic_self(k ? 0x104 : 0x10c) = ic_p(0x1c800 + k * 0x40);
}
// what is carried
static U __thiscall rpq_place_of(void *all, U which) { h6_note<0xbdbe60>((U)(uintptr_t)all, which); return ic_p(0x1d000 + which % 16 * 0x10); }
static U *__thiscall rpq_turned(void *self, U *to) { h6_note<0x982a10>((U)(uintptr_t)self), to[0] = dev_next(); return to; }
static void __thiscall rpq_area(U *to, const U *from) { dev_note(0xbd9c10, h6_at((void *)from)); for (U i = 0; i < 13; i++) to[i] = from[0] + i * 0x1003; }
static U **__thiscall rpq_carried(void *self, U **to) {
    static const char *const NAMES[] = {"Balloon.common.ovl", "x.common.ovl", ".common.ovl", "Map.common.ovl"};
    h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(re_one_of(NAMES), true);
    return to;
}
static void rpq_carries(Rng &r) {
    nt_handles(), rpl_folder(r);   // (the folder is where the handles' lists are: they go elsewhere)
    for (U k = 0; k < 3; k++) {
        const U head = 0x1d800 + k * 0x20;
        *arena<U>(0x1c020 + k * 0x40) = ic_p(head), *arena<U>(head) = ic_p(head + 0x10), *arena<U>(head + 0x10) = 0, *arena<U>(head + 0x14) = ic_p(head);
    }
    *arena<void *>(0x1c12c) = (void *)rpq_carried, *(U *)0x13412dc = r.next();
}
static U __cdecl rpq_no_handle() { dev_note(0x805750, 1); return ic_p(0x1c000 + dev_next() % 3 * 0x40); }
// buttons
static void __thiscall rpq_uses(void *self, U *flags) { h6_note<0x7000104>((U)(uintptr_t)self, flags[1]), flags[0] = ic_p(0x1d000); const U n = dev_next() % 6; if (n > flags[1]) flags[1] = n; }
static void __thiscall rpq_longer(U *flags, U n) { h6_note<0x671ab0>((U)(uintptr_t)flags, n, flags[1]), flags[0] = ic_p(0x1d100), flags[1] = n; }
static U *__thiscall rpq_picture(U *ref, U **name, U table, U one) { re_note_bytes(0x41cab0, *name), dev_note(0x41cab0, table), dev_note(0x41cab0, one), ref[0] = dev_next(), ref[2] = dev_next(); return ref; }
static U *__thiscall rpq_tip(U *ref, U **name, U table, U one) { re_note_bytes(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[0] = dev_next(); return ref; }
static U **__thiscall rpq_full_name(U **to, U **name, void *self, U of) { nb_note(0x6a39d0, *name), h6_note<0x6a39d0>((U)(uintptr_t)self, of), *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __thiscall rpq_button(void *self, U none, U **name, U a, U b) { h6_note<0x67be80>((U)(uintptr_t)self, none, a, b), nb_note(0x67be80, *name); return (U)(uintptr_t)self; }
static void __thiscall rpq_said(void *self, const U *ref) { h6_note<0xbd14e0>((U)(uintptr_t)self), dev_note(0xbd14e0, ref[0]); }
static void __thiscall rpq_is_on(void *self, U on) { h6_note<0x67a580>((U)(uintptr_t)self, on & 0xff); }
static void __thiscall rpq_named(void *self, U **name) { h6_note<0x6ae070>((U)(uintptr_t)self), nb_note(0x6ae070, *name); }
static void *__cdecl rpq_button_alloc(U size) { return size == 0x13c && dev_next() % 6 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void rpq_filters(Rng &r) {
    U before = IC_SELF + 0xf0;
    const int n = r.range(0, 3);
    for (int i = 0; i <= n; i++) *arena<U>(before) = ic_p(0x1c000 + (U)i * 0x10), before = 0x1c000 + (U)i * 0x10, *arena<U>(before) = 0, *arena<U>(before + 8) = ic_p(0x1c080 + (U)i * 0x10), rpq_table(0x1c080 + (U)i * 0x10, 0x1e000, {{0x104, (void *)rpq_uses}});
    for (U i = 0; i < 16; i++) *arena<uint8_t>(0x1d000 + i) = (uint8_t)(r.range(0, 3) ? r.range(1, 255) : 0), *arena<uint8_t>(0x1d100 + i) = (uint8_t)r.range(0, 1);
    *(U *)0x12f81bc = ic_p(0x1d100), *(U *)0x12f81c0 = (U)r.range(0, 6), *(U *)0x12f81ac = r.next(), *(U *)0x1342708 = ic_p(0x1c100), *arena<U>(0x1c100) = r.range(0, 3) ? ic_p(0x1c200) : 0, *arena<uint8_t>(0x1c2a4) = (uint8_t)r.range(0, 1), *(U *)0x10eed3c = r.next();
    ic_self(0x118) = r.range(0, 1) ? 3 : r.next(), ic_self(0x11c) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x124) = r.range(0, 1) ? r.next() | 1 : 0;
    *arena<U>(0x1c614) = (U)r.range(0, 4), *arena<U>(0x1c610) = ic_p(0x1c700);
    for (U i = 0; i < 4; i++) re_text_at(r, 0x1ca00 + i * 0x40, r.range(0, 3) ? "Style" : ""), *arena<U>(0x1c700 + i * 0x4c) = ic_p(0x1ca00 + i * 0x40);
}
// a scenario
static void rpq_scenario(Rng &r) {
    static const char *const PATHS[] = {"", "Rock", "A\\B"};
    rpm_table(0, (void *)&h6tv<0x7000000, U>), rc_noise(r, 0x1c200, 0x1c240);
    ic_keep(r, IC_SELF + 0x168, false), ic_self(0x184) = r.next(), ic_self(0x188) = ic_p(0x1c800), *arena<U>(0x1c93c) = r.next(), *arena<U>(0x1c3f0) = r.range(0, 2) ? ic_p(0x1c200) : 0, *arena<U>(0x1c21c) = (U)r.range(0, 3);
    for (int k = 0; k < 6; k++) rpp_text(r, 0x1cc00 + (U)k * 0x40, PATHS), ic_part(k, 0xb4) = ic_p(0x1cc00 + (U)k * 0x40);
    re_text_at(r, 0x1ca00, "Its Own"), *arena<U>(0x1c20c) = ic_p(0x1ca00);
    rpj_words(r, 0x12ff0e4, 0x1ca40, "Apprentice"), rpj_words(r, 0x12fbe40, 0x1ca80, "Tycoon"), rpj_words(r, 0x12fd570, 0x1cac0, "More"), *(U *)0x12f8084 = r.range(0, 1) ? r.next() | 1 : 0;
}
static void *__cdecl rpq_tool_alloc(U size) {
    if ((size == 0x98 || size == 0x54 || size == 0xac) && dev_next() % 5 == 0) return dev_note(0xbcdfc0, size), nullptr;
    uint8_t *const got = (uint8_t *)re_alloc(size);
    if (size == 0x880) got[0x48] = 0xa5;   // (what is there before is not nothing)
    return got;
}
// a flat ride
static void __thiscall rpq_its_area(void *self, U *to) { h6_note<0x700001c>((U)(uintptr_t)self); for (int i = 0; i < 4; i++) to[i] = arena<U>(0x1c540)[i]; }
static void __thiscall rpq_no_area(U *to) { dev_note(0x843900, 1); for (int i = 0; i < 4; i++) to[i] = 0; }
static void rpq_names(Rng &r, U first, U second) {
    static const char *const FILES[] = {"Rides\\Wheel", "A/B", "xDemo", "Demo", "emo", "", "x\\Demp", "Dema", "Deno", "Damo", "demo"}, *const KINDS[] = {"Wheel:trr", "CrazyGolf:trr", "Elevator:trr", "LauncherFreeFall:trr", "RotoDrop:trr", "four"};
    rpp_text(r, 0x1c800, FILES), rpp_text(r, 0x1c880, KINDS), ic_self(first) = ic_p(0x1c800), ic_self(second) = ic_p(0x1c880), *(U *)0x12f4b1c = r.next();
    *arena<U>(0x1c800) = (U)r.range(1, 2), *arena<U>(0x1c880) = 1;
}
static void rpq_flat(Rng &r) {
    nt_handles(), rc_same_ids(0x12f4b34, {0x130bbec}), rpm_table(0, (void *)&h6tv<0x7000000, U>), rpq_names(r, 0x3a0, 0x3a4);
    ic_keep(r, IC_SELF + 0xec, true), ic_keep(r, IC_SELF + 0x3b0, true);
    for (int k = 0; k < 6; k++) rpq_table(ic_part_at(k) + 0x40, 0x1e100, {{0x1c, (void *)rpq_its_area}, {0x80, (void *)&h6tv<0x7000080, U, U, U, U, U, U, U>}});
    *arena<U>(0x1c500) = r.range(0, 7) ? ic_p(0x1c600) : 0, *arena<U>(0x1c600) = ic_p(0x1ca00), *arena<U>(0x1c618) = ic_p(0x1cb00);
    for (U at : {0x1ca00u, 0x1cb00u}) {
        *arena<U>(at) = r.next(), *arena<U>(at + 0xd0) = (U)r.range(-1, 12);
        for (U k : {0x98u, 0xb8u, 0xc8u, 0xc4u}) *arena<U>(at + k) = r.range(0, 1) ? r.next() | 1 : 0;
    }
    ic_self(0x400) = r.range(0, 2) ? r.next() | 1u << 31 : (U)r.range(0, 5), ic_self(0xe4) = r.range(0, 1) ? r.next() : 0;
    const int x = r.range(-3, 3), y = r.range(-3, 3);
    int *const area = arena<int>(0x1c540);
    area[0] = x, area[1] = y, area[2] = x + r.range(0, 3), area[3] = y + r.range(0, 3);
    for (U k = 0; k < 2; k++) {
        const U door = 0x1cc00 + k * 0x100;
        rpq_table(door, 0x1e200, {{0, (void *)&h6tv<0x7000001, U>}}), *arena<int>(door + 0x64) = x + r.range(-2, 5), *arena<int>(door + 0x68) = y + r.range(-2, 5), *arena<U>(0x1c560 + k * 4) = r.range(0, 5) ? ic_p(door) : 0;
    }
}
// a ride on a track
static U __thiscall rpq_next_ride(void *self) { h6_note<0x4bf970>((U)(uintptr_t)self); const U k = dev_next() % 12; return k > 8 ? 0 : ic_p(k < 6 ? IC_OBJECTS + k * 0x800 : 0x7000 + (k - 6) * 0x20); }
static void __thiscall rpq_file_known(void *library, U **path, const U *file) { h6_note<0x4960d0>((U)(uintptr_t)library), re_note_bytes(0x4960d0, *path), dev_note(0x4960d0, file[0]); }
static U *__thiscall rpq_sound(U *ref, const char *name, const U *file, U one) { ra_letters(0x5a3350, name), dev_note(0x5a3350, file[0]), dev_note(0x5a3350, one), ref[0] = dev_next(); return ref; }
static U __thiscall rpq_car(void *self, U car) { h6_note<0x561240>((U)(uintptr_t)self, car); return ic_p(0x1d200 + car % 8 * 4); }
static void rpq_track(Rng &r) {
    static const char *const LOOKS[] = {"", "Wild"}, *const TRACKS[] = {"a/b", "..\\..\\c", "x\\..\\y\\..\\z", "w", ""};
    nt_handles(), rc_same_ids(0x12f4b34, {0x12f54e0, 0x12f5544, 0x12f537c}), rpm_table(0, (void *)&h6tv<0x7000000, U>), *arena<void *>(0x1f0d4) = (void *)&h6tv<0x70000d4>, rpq_names(r, 0x37c, 0x380);
    if (r.range(0, 1)) *arena<U>(0x1b60 + *(U *)0x12f4b34 * 4) = ic_p(0x1cc0), *arena<U>(0x1cd0) = IC_SELF - 0x7000;   // (one of the objects is the ride itself)
    ic_keep(r, IC_SELF + 0xec, true), ic_keep(r, IC_SELF + 0x364, true);
    if (r.range(0, 3) == 0) *arena<uint8_t>(IC_SELF + 0x100) = 1, ic_self(0xfc) = 0;
    const U on = *arena<U>(IC_SELF + 0x364);
    for (int k = 0; k < 6; k++) {
        const U at = ic_part_at(k) + 0x364;
        ic_keep(r, at, true), ic_part(k, 0xc4) = (U)r.range(0, 2);
        if (r.range(0, 5) == 0) *arena<U>(at) = on;
    }
    rpp_text(r, 0x1c900, LOOKS), ic_self(0x6b4) = ic_p(0x1c900), ic_self(0x104) = (U)r.range(-1, 2);
    *(U *)0x12f4e4c = ic_p(0x1c980), *arena<U>(0x1c9e4) = ic_p(0x1ca00), *arena<U>(0x1ca00) = r.range(0, 5) ? ic_p(0x1ca10) : 0, *arena<U>(0x1ca08) = ic_p(IC_OBJECTS + (U)r.range(0, 5) * 0x800);
    ic_self(0x6f4) = ic_p(0x1cb00), *arena<U>(0x1cb08) = (U)r.range(0, 4), ic_self(0x3cc) = (U)r.range(0, 4), arena<uint8_t>(0x1ce10)[1] = (uint8_t)r.range(0, 3), *arena<U>(0x1cc68) = (U)r.range(0, 2), *arena<U>(0x1cc6c) = ic_p(0x1cc80);
    for (U i = 0; i < 3; i++) {
        const char *const words = TRACKS[r.range(0, 4)];
        for (int c = 0; (arena<char>(0x1cd00 + i * 0x20)[c] = words[c]) != 0; c++) {}
        *arena<U>(i < 2 ? 0x1cc80 + i * 4 : 0x1cbd0) = ic_p(0x1cd00 + i * 0x20);
    }
    if (r.range(0, 3) == 0) *arena<U>(0x1cbd0) = 0;
    const U trains = (U)r.range(0, 3);
    ic_self(0x6b0) = trains, ic_self(0x6ac) = trains || r.range(0, 1) ? ic_p(0x1d000) : 0, *arena<U>(0x1cffc) = trains, ic_self(0x3d0) = ic_p(0x1dc00), ic_self(0x38c) = r.range(0, 1) ? ic_one_of(r, 9u, 10u, 13u, 15u) : (U)r.range(8, 16);
    for (U i = 0; i < 3; i++) ic_keep(r, 0x1d004 + i * 0x1c, false), *arena<U>(0x1d9b4 + i * 4) = (U)r.range(0, 3);
}
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const std::pair<uint32_t, void *> gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, files = {0xbe5570, (void *)rpl_files}, files_gone = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, own_name = {0x458150, (void *)&re_named<0x458150>},
            found = {0x4040f0, (void *)rpg_found}, asked = {0x6a6ac0, (void *)rpg_asked}, box = {0x6a5e20, (void *)&nc_same<0x6a5e20, U, U, U>}, put_for = {0xcd23a0, (void *)rpg_put_for}, is_file = {0xbe45e0, (void *)&rpl_bytes_ask<0xbe45e0, 2>},
            print = {0xddcdb5, (void *)rpm_print}, plain_gone = {0x40f730, (void *)nt_plain_gone}, looked_at = {0x49b9f0, (void *)rd_looked_at}, handle = {0x805700, (void *)nt_handle}, kind = {0x4ade80, (void *)ng_guest_of}, turned_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>},
            kept_kind = {0x4aa760, (void *)&ne_put<0x4aa760>}, kind_referred = {0x4ad680, (void *)&rb_reference<0x4ad680>}, themes = {0x8839b0, (void *)&rpl_one<0x8839b0, 0x1c600>}, given_path = {0x881f60, (void *)ng_text_given}, begun = {0xbdadc0, (void *)&ic_single<0xbdadc0>},
            ended = {0xbd9fa0, (void *)&ic_single<0xbd9fa0>};
        static const std::vector<NcCase> cases = {
            {{0x68a640, NONE, true, 2, {}, texts({{0xbcdfc0, (void *)rpp_track_alloc}, found, looked_at, gone, asked, put_for, is_file, IC_T(6b0990), {0x688230, (void *)&rpg_says<0x688230>}, {0x6873d0, (void *)&rpg_says<0x6873d0>}, {0x687d60, (void *)&rpg_says<0x687d60>}}), {}, rpq_window, 'b'}, 't', {}},
            {{0x626b90, NONE, true, 1, {}, texts({files, files_gone, print, own_name, {0x4583a0, (void *)&re_named<0x4583a0>}, {0xdde81c, (void *)rpq_digit}, {0xdde895, (void *)rpl_blank}}), {}, rpq_screen, 'v'}, 't', {0x13d0db8}},
            {{0x53e280, NONE, true, 7, {}, texts({{0xbcdfc0, (void *)rpo_save_alloc}, own_name, {0x458170, (void *)&re_named<0x458170>}, found, gone, asked, box, {0x53d720, (void *)rpq_good}, {0x53b530, (void *)&rpq_object<0x53b530, U, U, U, U>}, {0x53b5f0, (void *)&rpq_object<0x53b5f0, U, U, U, U, U>},
                IC_T(53cc60), IC_T(53ccf0), {0x65e590, (void *)&nc_same<0x65e590, U, U>}, IC_T(65d340, U), IC_T(642910, U, U, U, U, U, U), IC_T(475cb0, U)}), {}, rpq_group, 'w'}, 't', {}},
            {{0xb3d8b0, NONE, true, 0, {}, texts({{0xb44ef0, (void *)rpq_species}, {0x4751e0, (void *)rpq_any}, {0xb39c40, (void *)&rpq_yes<0xb39c40>}, {0xb3a1a0, (void *)&rpg_says<0xb3a1a0>}, {0xb3a0b0, (void *)rpq_both}, {0xb3c160, (void *)rpq_whole}, {0xb70350, (void *)rpq_known}, {0xcd29f0, (void *)&rpl_tidied<0xcd29f0>}}),
                {}, rpq_animal, 'v'}, 't', {0x1106d20, 0x1106d24, 0x1106d28, 0x1106d2c, 0x1106d34, 0x1106d38, 0x13ceee8}},
            {{0xa2ba10, NONE, true, 0, {}, texts({files, files_gone, {0xc03a80, (void *)rpj_own}, IC_T(441030), IC_T(bdbd90), {0x805750, (void *)rpq_no_handle}, begun, ended, {0x454800, (void *)&ic_single<0x454800>}, {0xbdbe60, (void *)rpq_place_of}, {0xbd9d20, (void *)rpl_table}, {0xbd9ba0, (void *)rpl_own_source}, turned_gone,
                {0x982a10, (void *)rpq_turned}, {0xbd9f00, (void *)rpl_source}, {0xbd9c10, (void *)rpq_area}}), {}, rpq_carries, 'w'}, 't', {0x13412dc}},
            {{0x674b70, NONE, true, 0, {}, texts({{0xbcdfc0, (void *)rpq_button_alloc}, IC_T(672080), {0x671ab0, (void *)rpq_longer}, {0x6743c0, (void *)&rh_wrote<0x6743c0, U>}, {0x41cab0, (void *)rpq_picture}, {0x410c90, (void *)rpq_tip}, {0xbd1420, (void *)&rpl_is_there<4>}, gone, {0x6a39d0, (void *)rpq_full_name},
                {0x67be80, (void *)rpq_button}, IC_T(6b1330, U, U), {0xbd14e0, (void *)rpq_said}, {0x67a580, (void *)rpq_is_on}, IC_T(67b710, U, U, U, U, U, U, U), themes, {0x672350, (void *)&rpg_says<0x672350, U>}, {0x6722d0, (void *)&rpg_says<0x6722d0, U>}, {0x6ae070, (void *)rpq_named}, IC_T(6742e0)}), {}, rpq_filters, 'v'},
                't', {0x12f81bc, 0x12f81c0, 0x12f81ac, 0x1342708, 0x10eed3c}},
            {{0x66bc30, 0x12f4b34, false, 0, {}, texts({{0xbcdfc0, (void *)rpq_tool_alloc}, {0x66a770, (void *)&rpq_there<0x66a770, 0x1c3f0>}, {0x66a580, (void *)&rpq_yes<0x66a580>}, found, gone, asked, box, put_for, {0xa51d90, (void *)&rh_wrote<0xa51d90, U, U>}, themes, given_path, {0x800460, (void *)&rpq_with_text<0x800460>},
                {0x5b0970, (void *)&nc_same<0x5b0970, U, U, U>}, IC_T(5ab770, U), IC_T(5b75a0, U), IC_T(4e30f0, U, U, U), {0x659770, (void *)rpo_tool}, {0x659630, (void *)&rpo_one<0x659630>}}), {}, rpq_scenario, 'v'}, 't', {0x12ff0e4, 0x12fbe40, 0x12fd570, 0x12f8084}},
            {{0x4b2660, 0x12f4b34, true, 0, {}, texts({kind, kept_kind, kind_referred, handle, plain_gone, IC_T(4a4950), IC_T(800860), {0x4a1800, (void *)&rpq_there<0x4a1800, 0x1c500>}, IC_T(bb5130), IC_T(530030, U), {0xbb5120, (void *)&rpq_yes<0xbb5120>}, {0x4a8990, (void *)&ic_small<0x4a8990, 9>}, {0x4a8a00, (void *)&ic_small<0x4a8a00, 5>},
                {0x84cae0, (void *)&ni_part<0x84cae0, U, U, U>}, {0x4ad6e0, (void *)&rb_reference<0x4ad6e0>}, {0x4aa7e0, (void *)&rb_put<0x4aa7e0>}, IC_T(84b150, U), IC_T(4b0bd0), IC_T(539090), {0x532f10, (void *)&ni_part<0x532f10>}, IC_T(4aa270, U), themes, given_path, {0x843900, (void *)rpq_no_area},
                {0x5316a0, (void *)&rpq_there_of<0x5316a0, 0x1c560>}, {0x531730, (void *)&rpq_there_of<0x531730, 0x1c564>}, IC_T(534970, U, U, U), IC_T(534c00, U, U, U)}), {}, rpq_flat, 'v'}, 't', {0x12f4b1c}},
            {{0x5b5d80, 0x12f4b34, true, 0, {}, texts({kind, kept_kind, kind_referred, handle, plain_gone, IC_T(4a4950), IC_T(800860), {0xbdac20, (void *)re_is_file}, {0xbd0080, (void *)ng_cut}, {0x4bf970, (void *)rpq_next_ride}, IC_T(5b0370), {0x5aa970, (void *)&rb_reference<0x5aa970>}, {0x5a3a30, (void *)&rb_put<0x5a3a30>},
                {0x4a1840, (void *)&nc_maybe<0x4a1840>}, IC_T(5a1660, U), IC_T(539090), IC_T(bb4280), {0xbb3e70, (void *)re_sides}, themes, given_path, {0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0x4960d0, (void *)rpq_file_known}, turned_gone, begun, ended, {0x5a3350, (void *)rpq_sound},
                {0xbd14e0, (void *)rpq_said}, gone, IC_T(5b5710, U), {0x5636a0, (void *)&ic_small<0x5636a0, 9>}, IC_T(5aeda0, U), {0x561240, (void *)rpq_car}, IC_T(5aaa50), {0xddcf39, (void *)rpm_array_gone}}), {}, rpq_track, 'v'}, 't', {0x12f4b1c, 0x12f4e4c}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x68a640 || n.c.at == 0x5b5d80 || n.c.at == 0x4b2660 ? 5000 : 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
