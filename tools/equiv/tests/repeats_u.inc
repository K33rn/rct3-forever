// Long functions that say the same thing again and again, the twenty-first lot (forever/src/rewrite/repeats_u.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- a ride's car: what is known by name in a model is there or not, as the case has it
static const U RPU_KIND = 0x1c300, RPU_BONES = 0x1c200, RPU_LEFT = 0x1cf80;
enum RpuLeft : U { RPU_TANKS = 0, RPU_SEATS = 4, RPU_MISSING = 8, RPU_SAME_PLACE = 0xc, RPU_NO_SHAPES = 0x10 };
static U &rpu_left(U which) { return *arena<U>(RPU_LEFT + which); }
static U rpu_bone(const U *name) {
    const char first = (char)((const uint16_t *)(uintptr_t)name[3])[0], second = (char)((const uint16_t *)(uintptr_t)name[3])[1];
    const U some = dev_next() % 30;
    if (first == 'T') return (int)rpu_left(RPU_TANKS)-- > 0 ? some : ~0u;
    if (first == 'P' && second == 'e') return (int)rpu_left(RPU_SEATS)-- > 0 ? some : ~0u;
    if (first == 'B') return some;   // (without it the game reads what is left on the stack)
    return dev_next() % 8 < rpu_left(RPU_MISSING) ? dev_next() % 5 ? ~0u : ~1u : some;
}
static U __thiscall rpu_find(void *bones, U **name) { h6_note<0x7000000>((U)(uintptr_t)bones), nb_note(0x7000000, *name); return rpu_bone(*name); }
static U __thiscall rpu_needed(void *self, U bones, U **name) { h6_note<0x5117e0>((U)(uintptr_t)self, bones), nb_note(0x5117e0, *name); return rpu_bone(*name); }
static U *__thiscall rpu_name_of(void *bones, U **to, U which, U none) {
    h6_note<0x7000004>((U)(uintptr_t)bones, which, none);
    static const char *const NAMES[] = {"ik_wheel_1lt25", "ik_wheel_2rb7", "ik_wheel_1rt", "ik_wheel_1lb0", "ik_wheel_xxt5", "ik_wheelBlx12", "ik_wheel_1lt3a9", "ik_wheel_1lb104", "Wheel", "ik_wheel_1r"};
    *to = re_text(re_one_of(NAMES));
    if (dev_next() % 3 == 0) ((uint16_t *)(uintptr_t)(*to)[3])[dev_next() % (*to)[1]] ^= 1 << dev_next() % 7;
    return (U *)to;
}
static float *__thiscall rpu_placed(void *bones, float *to, U which) {
    h6_note<0x7000008>((U)(uintptr_t)bones, which);
    for (int i = 0; i < 16; i++) to[i] = rpu_left(RPU_SAME_PLACE) ? 1.5f : (float)(int32_t)(dev_next() % 20001 - 10000) / 700.0f;
    return to;
}
static U __thiscall rpu_how_many(void *bones, U none) { h6_note<0x700000c>((U)(uintptr_t)bones, none); return dev_next() % 5; }
static U __thiscall rpu_shape_of(void *bones) { h6_note<0x7000010>((U)(uintptr_t)bones); return rpu_left(RPU_NO_SHAPES) ? 0 : ic_p(0x1ca00 + dev_next() % 3 * 0x10); }
static U __fastcall rpu_kind(void *, U, U place) { dev_note(0xbcd1f0, place); return ic_p(RPU_KIND); }
static U __thiscall rpu_model(U *self, U a, U b, U c, U d, U e, U f, U g) { h6_note<0x86d3a0>((U)(uintptr_t)self, a, b, c, d, e, f, g), self[2] = ic_p(RPU_BONES); return (U)(uintptr_t)self; }
static U __thiscall rpu_person(U *self) { h6_note<0xb82750>((U)(uintptr_t)self), self[0] = ic_p(RPU_BONES); return (U)(uintptr_t)self; }
static U **__thiscall rpu_called(void *self, U **to) { h6_note<0x510500>((U)(uintptr_t)self), *to = re_text(re_one_of(RE_WORDS)); return to; }
static void __thiscall rpu_dressed(void *self, U shape, U none, U **name) { h6_note<0xb84390>((U)(uintptr_t)self, shape, none), nb_note(0xb84390, *name); }
static void *__cdecl rpu_room(U size) {
    if (size == 0x190 && ic_self(0x418) == ic_p(0x8000) && dev_next() % 8 == 0) return dev_note(0xbcdfc0, size), nullptr;   // (the body's is there)
    return re_alloc(size);
}
static void __thiscall rpu_refers(U *ref, const U *to) { h6_note<0x510780>((U)(uintptr_t)ref), dev_note(0x510780, (U)(uintptr_t)to == ic_p(IC_SELF + 0x890) ? 1 : to[0]); }
static U __thiscall rpu_none_made(U *ref, U object) { dev_note(0x5127e0, object); for (int i = 0; i < 7; i++) ref[i] = i == 2 || i == 3 ? 0 : dev_next(); return (U)(uintptr_t)ref; }
static void __thiscall rpu_turned(void *self, const U *m) { h6_note<0x869400>((U)(uintptr_t)self); for (int i = 0; i < 16; i++) dev_note(0x869400, m[i]); }
static U __fastcall rpu_nothing_far(void *shape) { dev_note(0xce21f0, h6_v((U)(uintptr_t)shape)); return dev_next() % 4 || !*arena<U>(RPU_KIND) ? ~0u : dev_next() % 3; }   // (a kind with no name may have nothing wrong with its parts)
static void __thiscall rpu_wheel(void *self, U which, const char *name, U bones) {
    h6_note<0x510c50>((U)(uintptr_t)self, which, bones), ra_letters(0x510c50, name);
    if (bones && dev_next() % 3 && (int)ic_self(0x430 + which * 0x90) < 0) ic_self(0x430 + which * 0x90) = dev_next() % 30, ic_self(0x434 + which * 0x90) = bones;
}
static float __cdecl rpu_chance() { dev_note(0x475180, 1); return (float)(dev_next() & 0xffff) / 65536.0f; }
template <U AT> static void __thiscall rpu_sized(U *list, U n) { h6_note<AT>((U)(uintptr_t)list, n), list[1] = n; }
static void __fastcall rpu_measures(void *kind, U, const U *sizes) { dev_note(0xbbf9b0, h6_v((U)(uintptr_t)kind)); for (int i = 1; i < 7; i++) dev_note(0xbbf9b0, sizes[i]); }
static void __thiscall rpu_effect(void *self, U *to, U *name, U most) { h6_note<0x510990>((U)(uintptr_t)self, (U)(uintptr_t)to, most), nb_note(0x510990, name), --name[0], to[1] = dev_next() % 3 ? 0 : dev_next() % 4 ? 2 : ~0u; }
static void rpu_car(Rng &r, const IcCase &c) {
    rc_noise(r, 0x1c000, 0x1d000), nt_handles(), rpt_same_class(c, {0x12f515c});
    rpq_table(0x1ce00, RPU_BONES, {{0, (void *)rpu_find}, {4, (void *)rpu_name_of}, {8, (void *)rpu_placed}, {0xc, (void *)rpu_how_many}, {0x10, (void *)rpu_shape_of}, {0x18, (void *)&h6tv<0x7000018>}});
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 60) ? r.next() | 1 : 0, *arena<U>(0x1c908 + k * 0x10) = ic_p(RPU_BONES);
    // what it is made of
    U *const kind = arena<U>(RPU_KIND);
    const auto shape = [&r](int none) { return r.range(0, none) ? ic_p(0x1c480 + (U)r.range(0, 7) * 0x20) : 0; };
    kind[0] = r.range(0, 5) ? ic_p(0x1ca80) : 0, memcpy(arena<char>(0x1ca80), "Slug", 5), *arena<uint8_t>(RPU_KIND + 9) = (uint8_t)(r.range(0, 9) ? r.range(0, 4) : 0x83);
    for (U k = 0; k < 8; k++) *arena<U>(0x1c498 + k * 0x20) = ic_p(0x1c600 + k * 8), *arena<U>(0x1c600 + k * 8) = ic_p(0x1c680 + k * 0x40), *arena<U>(0x1c6bc + k * 0x40) = (U)(r.range(0, 1) ? 0 : r.range(-1, 2));
    for (U at : {0xcu, 0x128u}) kind[at / 4] = ic_p(0x1c480 + (U)r.range(0, 7) * 0x20);
    for (U at : {0x14u, 0xd8u, 0x12cu, 0x130u, 0x13cu}) kind[at / 4] = shape(2);
    for (U at : {0xa4u, 0xacu, 0xb4u, 0xbcu, 0xc4u, 0xc8u}) kind[at / 4] = shape(3);
    for (U k = 0; k < 3; k++) *arena<U>(0x1ca0c + k * 0x10) = k < 2 ? kind[0xc4 / 4 + k] : r.next();
    for (const auto &g : (const U[][2]){{0x4c, 4}, {0x5c, 3}, {0x6c, 3}, {0x7c, 3}, {0x88, 5}}) {
        const int how = r.range(0, 4);
        for (U i = 0; i < g[1]; i++) kind[g[0] / 4 + i] = (U)(how < 2 ? -1 : how < 4 ? r.range(0, 9) : r.range(-1, 1));
    }
    // and the car itself
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0) = ic_p(0x1c280), ic_part(k, 0xf4) = r.range(0, 3) ? ic_p(0x1c900 + (U)r.range(0, 2) * 0x10) : 0, ic_part(k, 0x290) = r.range(0, 1) ? 0 : r.next();
        *arena<uint8_t>(ic_part_at(k) + 0x1c1) = (uint8_t)r.range(0, 2);
    }
    *arena<void *>(0x1c280 + 0x28) = (void *)&h6tv<0x7000028, U>;
    ic_hold(r, IC_SELF + 0x894, r.range(0, 3) != 0), *arena<uint8_t>(IC_SELF + 0x8a8) = 0;
    ic_self(0x164) = (U)(kind[0] ? r.range(4, 6) : 4), ic_self(0x188) = r.range(0, 1) ? r.next() : 0, ic_self(0x418) = 0;
    for (U at : {0x390u, 0x394u, 0x398u}) ic_self(at) = (U)r.range(-2, 3);
    ic_self(0x8ac) = ic_p(0x1cb00), ic_self(0x8b0) = (U)r.range(0, 4), ic_self(0x8b4) = (U)r.range(0, (int)ic_self(0x8b0));
    ic_self(0x8c4) = ic_p(0x1cc00), ic_self(0x8c8) = (U)r.range(0, 4), ic_self(0x8c0) = (U)(r.range(0, 1) ? -1 : r.range(-2, 12));
    ic_self(0x7b0) = ic_p(0x1ce80), ic_self(0x7b8) = ic_p(0x1cf00);
    rpu_left(RPU_TANKS) = (U)(r.range(0, 3) ? r.range(0, 4) : r.range(8, 12)), rpu_left(RPU_SEATS) = (U)(r.range(0, 3) ? r.range(0, 4) : r.range(8, 12));
    rpu_left(RPU_MISSING) = (U)r.range(0, 4), rpu_left(RPU_SAME_PLACE) = r.range(0, 9) == 0, rpu_left(RPU_NO_SHAPES) = r.range(0, 5) == 0;
}
// ---- a park's view told what was pressed: itself at 0x15000 (it is 26 KB), what it speaks to from 0x1c000 (0x400 each)
static const U RPV_SELF = 0x15000, RPV_WINDOW = RPV_SELF - 0xd4, RPV_THINGS = 0x1c000, RPV_TABLE = 0x14000, RPV_SEEN = 0x1fc00;
enum RpvThing : U { RPV_CAMERA, RPV_VIEW, RPV_GAME, RPV_POINTER, RPV_RIDDEN, RPV_ALL, RPV_OVER, RPV_ANY, RPV_OTHER, RPV_LAST };
static U rpv_at(U thing) { return RPV_THINGS + thing * 0x400; }
static U &rpv(U thing, U at) { return *arena<U>(rpv_at(thing) + at); }
static U &rpv_self(U at) { return *arena<U>(RPV_SELF + at); }
static U &rpv_global(U at) { return *(U *)(uintptr_t)at; }
static const U RPV_COMMANDS[] = {0x3a0, 0x444, 0x4e8, 0x58c, 0x630, 0x6d4, 0x778, 0x81c, 0x8c0, 0x964, 0xa08, 0xaac, 0xb50, 0xc6c, 0xd10, 0xdb4, 0xe58, 0xefc, 0xfa0, 0x1044, 0x10e8, 0x118c, 0x1230, 0x12d4, 0x1378, 0x141c, 0x14c0, 0x1564, 0x1608,
    0x16ac, 0x1750, 0x17f4, 0x1898, 0x193c, 0x19e0, 0x1a84, 0x1b28, 0x1bcc, 0x1c70, 0x1d14, 0x1db8, 0x1e5c, 0x1f00, 0x2048, 0x20ec, 0x2234, 0x22d8, 0x237c, 0x2420, 0x24c4, 0x2568, 0x260c, 0x26b0, 0x2754, 0x27f8, 0x289c, 0x32dc, 0x3380, 0x3424, 0x34c8,
    0x356c, 0x3610, 0x36b4, 0x39e8, 0x3a8c, 0x3b30, 0x3bd4, 0x3c78, 0x3d1c, 0x3dc0, 0x3e64, 0x3f08, 0x3fac, 0x4050, 0x40f4, 0x4198, 0x423c, 0x42e0, 0x4384, 0x4428, 0x44cc, 0x4570, 0x4614, 0x46b8, 0x475c, 0x4800, 0x48a4, 0x4948, 0x49ec, 0x4a90, 0x4bd8,
    0x4c7c, 0x5054, 0x50f8, 0x519c, 0x5240, 0x52e4, 0x5388, 0x542c, 0x54d0, 0x5574, 0x5618, 0x56bc, 0x5760, 0x5804, 0x58a8, 0x594c, 0x59f0, 0x5a94, 0x5b38, 0x5bdc, 0x5c80, 0x5d24, 0x5dc8, 0x5e6c, 0x5f10, 0x5fb4, 0x6058, 0x60fc, 0x61a0, 0x6244, 0x62e8,
    0x638c, 0x6430, 0x65f4};
static const U RPV_AMOUNTS[] = {0xbe8, 0x293c, 0x29e0, 0x2a84, 0x2b28, 0x2bcc, 0x2c70, 0x2d14, 0x2db8, 0x2e5c, 0x2f00, 0x2fa4, 0x3048, 0x30ec, 0x3190, 0x647c, 0x6480, 0x6484, 0x648c};
static const U RPV_HELD[] = {0x2198, 0x3240, 0x49f4, 0x4a98, 0x4b3c, 0x4d28, 0x4dcc, 0x4e70, 0x4f14, 0x4fb8};
static const U RPV_MADE[] = {0x133a174, 0x133a270, 0x133a1d8, 0x1313c60, 0x133a25c, 0x1306cd0, 0x1341850, 0x12f5798, 0x1306c68, 0x1311650};   // (those made when first asked for)
static const U RPV_FOUND[] = {0x13429a8, 0x1341930, 0x1306194, 0x1106c54, 0x12f468c, 0x1305dd8};                                                              // (those another function finds)
static const U RPV_FLAGS[] = {0x10ec70c, 0x10f0c68, 0x10f2f78, 0x1103b9c, 0x1103ba0, 0x1103c5c, 0x1103c60, 0x1103c64, 0x1103c78, 0x1103c80, 0x12f0164, 0x12f552c, 0x12f57fc, 0x12f5800, 0x12f5804, 0x12f841c, 0x1305c90, 0x1305e1c, 0x1306550, 0x1313c64,
    0x133a26c, 0x13d316c, 0x13fe0f4, 0x10edcf8, 0x10edc28, 0x10edc40, 0x10edc50};
static const U RPV_OTHERS[] = {0x10ef8b8, 0x10f1f0c, 0x10eeecc, 0x10ffa14, 0x1103c58, 0x12f4618, 0x12f4e4c, 0x12f503c, 0x12f56d4, 0x12f57f8, 0x12f7190, 0x12f83f0, 0x133a0f4, 0x1341c50, 0x1341cfc, 0x13422c0, 0x1342708, 0x13428dc, 0x134292c,
    0x13429b4, 0x13ceee8, 0x13d0e04, 0x10ec82c, 0x10ec830, 0x10ec834, 0x10ec838, 0x10ec83c, 0x10ec840, 0x10ec844, 0x10ec848};
static std::vector<U> rpv_globals() {
    std::vector<U> all;
    for (U g : RPV_MADE) all.push_back(g);
    for (U g : RPV_FOUND) all.push_back(g);
    for (U g : RPV_FLAGS) all.push_back(g);
    for (U g : RPV_OTHERS) all.push_back(g);
    return all;
}
static float rpv_number(U from) { return (float)(int32_t)(from % 4001 - 2000) / 350.0f; }
static U rpv_word(float f) { U w; return memcpy(&w, &f, 4), w; }
static void *__cdecl rpv_room(U size) {
    const bool may_fail = size == 0x160 || size == 0x120 || size == 0x18c || size == 0x2c8 || size == 0xf0 || size == 0x38;   // (without the others the game stops)
    return may_fail && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size);
}
template <U AT, U GLOBAL, U SIZE, class... A> static U __thiscall rpv_new(U *self, A... a) {   // a new thing, that makes itself known
    h6_note<AT>((U)(uintptr_t)self, (U)a...);
    for (U i = 0; i < SIZE / 4; i++) self[i] = dev_next();
    self[0] = ic_p(RPV_TABLE);
    if (SIZE > 0x88) for (U i = 0x7c / 4; i < 0x8c / 4; i++) self[i] = rpv_word(rpv_number(dev_next()));
    if (SIZE > 0x154) self[0x154 / 4] = ic_p(rpv_at(RPV_OTHER));
    if (AT == 0x7b6180) self[0x3c / 4] = dev_next() % 4, self[0x44 / 4] &= -(dev_next() % 2);
    if (AT == 0x8d63a0) self[0x54 / 4] = ic_p(rpv_at(RPV_LAST));
    if (GLOBAL) rpv_global(GLOBAL) = (U)(uintptr_t)self;
    return (U)(uintptr_t)self;
}
template <U AT, U GLOBAL, U THING, bool MAY_FAIL = false> static U __cdecl rpv_found() {
    dev_note(AT, 1);
    const U it = MAY_FAIL && rpv(RPV_ANY, 0x3fc) % 3 == 0 ? 0 : ic_p(rpv_at(THING));
    if (GLOBAL && dev_next() % 4) rpv_global(GLOBAL) = it;
    return it;
}
template <U AT, U ONE_IN> static U __cdecl rpv_yes() { dev_note(AT, 1); return (dev_next() & ~0xffu) | (dev_next() % ONE_IN == 0); }
template <U AT, class... A> static U __thiscall rpv_flag(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, ((U)a & 0xff)...); return dev_next(); }   // (told yes or no: only the byte counts)
static U __thiscall rpv_allowed(void *self, U what) { h6_note<0x43ffb0>((U)(uintptr_t)self, what); return (dev_next() & ~0xffu) | (what == 0x2e ? dev_next() % 2 : dev_next() % 12 != 0); }
static void __fastcall rpv_option(U which, U on) { dev_note(0x4797b0, which), dev_note(0x4797b0, on & 0xff), rpv_global(0x10edab8 + which * 8) = (on & 0xff) != 0; }
static void __fastcall rpv_pointed(U window, U yes, U x, U y) { h6_note<0x6af460>(window, yes & 0xff, x, y); }
static void __thiscall rpv_placed(void *made, U how, U over, const U *area) { h6_note<0x6b1640>((U)(uintptr_t)made, how, over, area[0], area[1], area[2], area[3]); }
static U **__thiscall rpv_name_for(U **to, U **name, U window, U what) { nb_note(0x6a39d0, *name), h6_note<0x6a39d0>(window, what), *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __thiscall rpv_ride_camera(void *self, U none, U **name, U what, U from) { h6_note<0x503f60>((U)(uintptr_t)self, none, what, from), nb_note(0x503f60, *name); return (U)(uintptr_t)self; }
static void __thiscall rpv_nothing(void *self, const U *what) { h6_note<0x7b5010>((U)(uintptr_t)self, what[0], what[1], what[2]); }
static void __thiscall rpv_file(void *, U flags) { dev_note(0xc0bed0, flags); }
static void __thiscall rpv_file_named(void *, const char *name) { ra_letters(0xc161e0, name); }
static void __fastcall rpv_file_gone(void *) { dev_note(0xc0fdb0, 1); }
static U __cdecl rpv_chosen() { dev_note(0x4751e0, 1); return dev_next() & 0x7fffffff; }
static void __fastcall rpv_balloons(U count, const U *from) { dev_note(0xa11f70, count); for (int i = 0; i < 3; i++) dev_note(0xa11f70, from[i]); }
static U *__thiscall rpv_sound(U *ref, const char *name, U table, U one) {
    ra_letters(0x5a3350, name), dev_note(0x5a3350, table), dev_note(0x5a3350, one & 0xff), ref[0] = dev_next(), ref[1] = 7, ref[2] = dev_next() % 3 ? dev_next() | 1 : 0;
    return ref;
}
static void __fastcall rpv_sound_gone(const U *ref) { dev_note(0xbd1880, ref[0]); }
static U __thiscall rpv_heard(U *self, U a, U b, U sound, U c) {
    h6_note<0x47cee0>((U)(uintptr_t)self, a, b, sound, c);
    for (U i = 0; i < 0x64 / 4; i++) self[i] = dev_next();
    self[0xc / 4] = ic_p(rpv_at(RPV_ANY)), self[0x18 / 4] &= -(dev_next() % 2), self[0x44 / 4] = (U)(uintptr_t)re_text(re_one_of(RE_WORDS));
    if (dev_next() % 2) ((uint8_t *)self)[0x11] = 0;
    return (U)(uintptr_t)self;
}
static U **__fastcall rpv_code(U **to) { dev_note(0x6248d0, 1), *to = re_text("aBA"); return to; }
static void __thiscall rpv_way_put(void *self, U a, const U *place, U then, U whom) { h6_note<0xa5f2c0>((U)(uintptr_t)self, a, place[0], place[1], then, whom); }
template <U AT> static void __thiscall rpv_point(void *self, const U *place) { h6_note<AT>((U)(uintptr_t)self, place[0], place[1]); }
static void __thiscall rpv_says(void *self, U **text) { h6_note<0x6ae070>((U)(uintptr_t)self), nb_note(0x6ae070, *text); }
static void __thiscall rpv_through(void *view, U x, U y, U *from, U *way) {
    h6_note<0xcd79c0>((U)(uintptr_t)view, x, y);
    for (int i = 0; i < 3; i++) from[i] = rpv_word(rpv_number(dev_next())), way[i] = rpv_word(rpv_number(dev_next()));
}
static U __thiscall rpv_pond(void *self, const U *from, const U *way, U *distance) {
    h6_note<0x944250>((U)(uintptr_t)self);
    for (int i = 0; i < 4; i++) dev_note(0x944250, from[i]), dev_note(0x944250, way[i]);
    *distance = rpv_word(rpv_number(dev_next()));
    return dev_next() % 4 ? ic_p(rpv_at(RPV_ANY)) : 0;
}
static void __thiscall rpv_ring(void *pond, const U *place, U wide, U strong) { h6_note<0x90f6f0>((U)(uintptr_t)pond, place[0], place[1], place[2], wide, strong); }
static U __thiscall rpv_few_rides(void *self) { h6_note<0x7000118>((U)(uintptr_t)self); return dev_next() % 4 ? 1 + dev_next() % 3 : (U)-(int32_t)(dev_next() % 2); }
static void rpv_view(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x8000, 0x8800);
    // whom it speaks to: numbers are small, every table the same but for a few
    for (U k = 0; k < 9; k++) {
        rc_noise(r, rpv_at(k), rpv_at(k) + 0x400), rpv(k, 0) = ic_p(RPV_TABLE);
        for (U at : {0x7cu, 0x80u, 0x84u, 0x88u, 0xd4u, 0xd8u}) rpv(k, at) = rpv_word((float)r.range(-3000, 3000) / 8.0f);
    }
    struct Slot { U at; void *stand_in; };
    for (const Slot &s : {Slot{0, (void *)&h6tv<0x7000000, U>}, {0x8, (void *)&rpv_point<0x7000008>}, {0xc, (void *)&h6tv<0x700000c, U, U, U, U, U>}, {0x10, (void *)&h6tv<0x7000010>}, {0x18, (void *)&h6tv<0x7000018, U>}, {0x20, (void *)&h6tv<0x7000020>},
             {0x24, (void *)&h6tv<0x7000024>}, {0x28, (void *)&h6tv<0x7000028>}, {0x2c, (void *)&h6tv<0x700002c>}, {0x30, (void *)&h6tv<0x7000030>}, {0x34, (void *)&h6tv<0x7000034>}, {0xf8, (void *)&h6tv<0x70000f8>}, {0xfc, (void *)&h6tv<0x70000fc>},
             {0x10c, (void *)&h6tv<0x700010c>}})
        *arena<void *>(RPV_TABLE + s.at) = s.stand_in;
    *arena<void *>(RPV_TABLE + 0x218) = (void *)rpv_few_rides;
    rpv(RPV_ALL, 0) = ic_p(RPV_TABLE + 0x200), rpv(RPV_ALL, 4) = ic_p(RPV_TABLE);
    // the view itself
    for (U at = RPV_WINDOW & ~3u; at < RPV_SELF + 0x6640; at += 4) *arena<U>(at) = 0;
    rpv_self(-0x40) = r.next();
    if (r.range(0, 3)) rpv_self(-0x40) |= 0x200;
    for (U at = 0; at < 4; at++) rpv_self(at * 4 - 0x58) = rpv_word((float)(at < 2 ? r.range(-40, 40) : r.range(60, 400)));
    if (r.range(0, 1))   // (the pointer at an edge, or just off it)
        for (U at = 0; at < 2; at++) {
            const float from = (float)r.range(0, 50), size = *arena<float>(RPV_SELF + at * 4 - 0x50) - *arena<float>(RPV_SELF + at * 4 - 0x58);
            rpv(RPV_POINTER, 0xd4 + at * 4) = rpv_word(from), rpv(RPV_POINTER, 0x7c + at * 4) = rpv_word(from + (r.range(0, 1) ? 2 : size - 2) + (float)r.range(-1, 1));
        }
    rpv_self(8) = ic_p(rpv_at(RPV_POINTER)), rpv_self(0x6478) = ic_p(rpv_at(RPV_ANY));
    const int how = r.range(0, 5), one = r.range(0, (int)(sizeof RPV_COMMANDS / 4) - 1);
    for (U i = 0; i < sizeof RPV_COMMANDS / 4; i++) rpv_self(RPV_COMMANDS[i]) = (how == 0 ? r.range(0, 7) == 0 : how == 1 ? r.range(0, 40) == 0 : (int)i == one || (how == 2 && r.range(0, 60) == 0)) ? r.next() | 0x100 : 0;
    const int held = r.range(0, 2), moved = r.range(0, 2);
    for (U at : RPV_HELD) rpv_self(at) = (r.next() & ~0xffu) | (U)(r.range(0, 3) < held ? r.range(1, 255) : 0);
    for (U at : RPV_AMOUNTS) rpv_self(at) = rpv_word(r.range(0, 3) < moved ? (float)r.range(-1000, 1000) / 777.0f : r.range(0, 6) ? 0.0f : (float)r.range(-3, 3) * 0.00005f);
    if (r.range(0, 1)) rpv_self(0x648c) = rpv_self(0xbe8);
    const int keys = r.range(0, 2) ? r.range(0, 5) : r.range(0, 20), first = r.range(0, 31);
    for (int i = 0; i < 32; i++) rpv_self(0x2b4 + i * 4) = r.range(0, 9) ? (U)(r.range(0, 1) ? 'a' : r.range(0, 1) ? 'B' : 'A') : (U)r.range(0, 'c');
    if (r.range(0, 1)) for (int i = 0; i < keys; i++) rpv_self(0x2b4 + (first + i) % 32 * 4) = (U)"aBA"[i % 3];
    rpv_self(0x334) = (U)first, rpv_self(0x338) = (U)((first + keys) % 32), rpv_self(0x340) = (U)(r.range(0, 1) ? 0 : r.range(0, 4));
    re_text_at(r, 0x14600, "said"), rpv_self(0x6614) = ic_p(0x14600);
    *arena<float>(0x64) = (float)(r.range(0, 9) ? r.range(1, 120) : r.range(500, 1500)) / 1000.0f, arena<U>(0x60)[0] = ic_p(0x64);
    // the camera
    const U camera = RPV_CAMERA;
    rpv(camera, 0x48) = r.range(0, 1) ? ic_p(rpv_at(RPV_VIEW)) : 0, rpv(camera, 0x3b4) = (U)r.range(0, 3), rpv(camera, 0x3b8) = ic_p(rpv_at(RPV_ANY)), rpv(camera, 0x3cc) = r.range(0, 2) ? 0 : r.next();
    const bool still = r.range(0, 3) == 0;
    for (U i = 0; i < 3; i++) {
        const float at = (float)r.range(-9000, 9000) / 16.0f, off = still ? (float)r.range(-8, 8) / 1000.0f : (float)r.range(-500, 500);
        rpv(camera, 0x360 + i * 4) = rpv(RPV_VIEW, 0x160 + i * 4) = rpv_word(at), rpv_self(0x649c + i * 4) = rpv_word(at + off);
    }
    // the globals
    for (U g : RPV_MADE) rpv_global(g) = r.range(0, 1) ? ic_p(rpv_at(RPV_OTHER)) : 0;
    rpv(RPV_OTHER, 0x154) = ic_p(rpv_at(RPV_ANY)), rpv(RPV_OTHER, 0x54) = ic_p(rpv_at(RPV_LAST));
    rpv(RPV_OTHER, 0x3c) = (U)r.range(0, 3);
    if (r.range(0, 1)) rpv(RPV_OTHER, 0x44) = 0;
    for (U g : RPV_FOUND) rpv_global(g) = r.range(0, 1) ? ic_p(rpv_at(g == 0x13429a8 ? camera : RPV_ANY)) : 0;
    for (U g : RPV_FLAGS) rpv_global(g) = r.range(0, 1) ? 0 : r.range(0, 1) ? r.next() : (U)r.range(0, 6) * 0x1010101;
    rpv_global(0x12f5800) &= 0x7ffffff;   // (it counts up from 0: the game waits for ever on one below)
    if (r.range(0, 7)) rpv_global(0x12f841c) = 0;
    if (r.range(0, 5)) rpv_global(0x1305c90) = 0;
    if (r.range(0, 1)) rpv_global(0x1103b9c) = 1;
    if (r.range(0, 1)) rpv_global(0x1103c80) = (U)r.range(3, 6);
    for (U g : RPV_OTHERS) rpv_global(g) = r.next();
    for (U g : {0x10ffa14u, 0x1341c50u, 0x13422c0u, 0x13d0e04u, 0x12f4e4cu, 0x1341cfcu, 0x1103c58u, 0x133a0f4u, 0x10eeeccu, 0x12f83f0u}) rpv_global(g) = ic_p(rpv_at(RPV_ANY));
    rpv_global(0x12f4e4c) = ic_p(rpv_at(RPV_ALL)), rpv_global(0x12f83f0) = ic_p(rpv_at(RPV_OVER));
    rpv(RPV_ANY, 0x34c) = ic_p(rpv_at(RPV_OTHER)), rpv(RPV_ANY, 0x2c) = r.range(0, 1) ? (U)r.range(-1, 3) : r.next(), rpv(RPV_ANY, 8) = r.range(0, 2) ? r.next() : 0;
    rpv(RPV_OVER, 0xdc) = ic_p(rpv_at(RPV_POINTER));
    for (U g : {0x13428dcu, 0x134292cu, 0x13ceee8u, 0x13429b4u, 0x1342708u, 0x12f56d4u}) rpv_global(g) = r.range(0, 1) ? ic_p(rpv_at(RPV_ANY)) : 0;
    if (rpv_global(0x1342708)) rpv_global(0x1342708) = ic_p(0x14700), *arena<U>(0x14700) = r.range(0, 1) ? ic_p(0x14710) : 0, *arena<U>(0x147b4) = (r.next() & ~0xffu) | (U)(r.range(0, 2) == 0);
    rpv_global(0x12f4618) = ic_p(0x14800), *arena<uint8_t>(0x14800) = (uint8_t)r.range(0, 2);
    const int ridden = r.range(0, 3);
    rpv_global(0x12f503c) = ridden < 2 ? 0 : ridden == 2 ? ic_p(rpv_at(RPV_ALL) + 4) : ic_p(rpv_at(RPV_RIDDEN));
    for (U at : {rpv_at(RPV_ALL) + 4, rpv_at(RPV_RIDDEN)}) *arena<U>(at + 0x18) = r.range(0, 1) ? ic_p(rpv_at(RPV_ANY)) : 0;
    if (r.range(0, 1)) rpv(RPV_ANY, 0x94) &= ~0x200u;
    for (U g = 0x10ec82c; g <= 0x10ec848; g += 4)
        if (r.range(0, 5) == 0) rpv(RPV_POINTER, 0xe0) = rpv_global(g);
    rpv_global(0x12f57f8) = rpv_word((float)r.range(-10, 60) / 1000.0f), rpv_global(0x10ef8b8) = rpv_word((float)r.range(0, 3) / 2);
    // the game's own state, and the ground
    rpv(RPV_GAME, 0x70) = (U)(r.range(0, 1) ? 3 : r.range(0, 8)), rpv(RPV_GAME, 0x74) = (U)r.range(0x12, 0x19), rpv(RPV_GAME, 0x14) = ic_one_of(r, 0, 1, 0x100, 0x100);
    const U ground = rpv_at(RPV_LAST);
    rc_noise(r, ground, ground + 0x500), *arena<U>(ground) = ic_p(RPV_TABLE), *arena<uint8_t>(ground + 4) = (uint8_t)r.range(1, 6), *arena<uint8_t>(ground + 5) = (uint8_t)r.range(1, 5), *arena<U>(ground + 0x24) = ic_p(ground + 0x40);
}
static Result rpv_call(void *fn) {   // (what the globals are after it: noted, and as they were again)
    static const std::vector<U> all = rpv_globals();
    U was[128];
    for (size_t i = 0; i < all.size(); i++) was[i] = rpv_global(all[i]);
    ((void(__thiscall *)(void *, const float *))fn)(arena<void>(RPV_SELF), arena<float>(0x64));
    for (size_t i = 0; i < all.size(); i++) arena<U>(RPV_SEEN)[i] = rpv_global(all[i]), rpv_global(all[i]) = was[i];
    return Result{};
}
#else
    {
        const auto texts = [](RprStubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        static std::vector<NcCase> cases;
        cases = {
            {{0x51ee60, 0x12f537c, false, 0, {ic_kept(0x16c), ic_keeps(0x310, 0x314, 0x1c, 4)}, texts({{0xbcdfc0, (void *)rpu_room}, IC_T(506320), {0x805700, (void *)nt_handle}, IC_T(800860), {0x40f730, (void *)rpt_link_gone}, {0xbcd1f0, (void *)rpu_kind}, IC_T(518650, U), {0x510780, (void *)rpu_refers},
                {0x5127e0, (void *)rpu_none_made}, IC_T(519540), {0x86d3a0, (void *)rpu_model}, IC_T(560fe0, U), IC_T(507950, U), {0x869400, (void *)rpu_turned}, IC_T(868000, U), {0xbdadc0, (void *)&ic_single<0xbdadc0>}, {0xbd9fa0, (void *)&ic_single<0xbd9fa0>}, {0xb82750, (void *)rpu_person},
                {0x510500, (void *)rpu_called}, {0xb84390, (void *)rpu_dressed}, IC_T(b83510), IC_T(506360, U), IC_T(508330), {0x468450, (void *)rps_both_said}, {0x5117e0, (void *)rpu_needed}, IC_T(51dbd0), {0x513490, (void *)&rpu_sized<0x513490>}, {0xce21f0, (void *)rpu_nothing_far},
                {0x510c50, (void *)rpu_wheel}, {0x867c80, (void *)&rpq_yes<0x867c80, U, U, U, U, U>}, {0x50c9f0, (void *)&rpu_sized<0x50c9f0>}, {0x475180, (void *)rpu_chance}, IC_T(581750, U), {0x417c20, (void *)&rpu_sized<0x417c20>}, {0x423de0, (void *)&rpu_sized<0x423de0>},
                {0x5189a0, (void *)&nc_same<0x5189a0, U>}, IC_T(865580, U, U), IC_T(869890, U, U), IC_T(860530, U), IC_T(51de90, U), IC_T(50e980, U), {0x560f80, (void *)&ic_a_part<0x560f80>}, IC_T(511d40, U, U), {0xbbf9b0, (void *)rpu_measures}, {0x510990, (void *)rpu_effect}}),
                {}, [](Rng &r) { rpu_car(r, cases[0].c); }, 'v'}, 't', {0x12f515c}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 5000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
    {
        std::vector<std::pair<uint32_t, void *>> all;
        for (const auto &s : RE_TEXTS) all.push_back({s.at, s.stand_in});
        for (const auto &s : std::vector<std::pair<uint32_t, void *>>{{0xbcdfc0, (void *)rpv_room}, IC_T(6820f0, U), {0xa63450, (void *)&rpv_found<0xa63450, 0x13429a8, RPV_CAMERA>}, {0x6af460, (void *)rpv_pointed}, {0x440fd0, (void *)&rpv_found<0x440fd0, 0, RPV_GAME>},
                 {0x43ffb0, (void *)rpv_allowed}, {0x6245e0, (void *)&rpv_yes<0x6245e0, 3>}, {0x624610, (void *)&rpv_yes<0x624610, 3>}, {0x5f4000, (void *)&ic_single<0x5f4000>}, {0xa450d0, (void *)&ic_single<0xa450d0>}, {0xa50330, (void *)&ic_single<0xa50330>},
                 {0x4797b0, (void *)rpv_option}, {0x40e730, (void *)&rpv_found<0x40e730, 0, RPV_GAME>}, {0x40ed50, (void *)&rpv_found<0x40ed50, 0, RPV_GAME>}, {0x88aa10, (void *)&rpv_new<0x88aa10, 0, 0x174, U, U>}, {0x6b1640, (void *)rpv_placed}, IC_T(440bf0, U, U),
                 IC_T(a1f8e0), {0x9ead70, (void *)&rpv_found<0x9ead70, 0x1341930, RPV_ANY>}, IC_T(9ea5d0), IC_T(9ec740), IC_T(9ebc70), IC_T(a518f0), IC_T(a44140), {0x708520, (void *)&rpv_found<0x708520, 0x1306194, RPV_ANY, true>},
                 {0x9e2070, (void *)&rpv_new<0x9e2070, 0, 0xf0, U>}, IC_T(9e3210), IC_T(9e0d50), IC_T(9e0d70, U), IC_T(9e3240, U), {0x9288f0, (void *)&rpv_new<0x9288f0, 0x133a174, 0x3f0, U, U, U>}, IC_T(800860), IC_T(929ab0), IC_T(92d1e0), IC_T(929b20),
                 IC_T(624520), IC_T(624540), {0x481560, (void *)&rpv_found<0x481560, 0, RPV_VIEW>}, {0x93c390, (void *)&rpv_new<0x93c390, 0x133a25c, 0x38, U>}, IC_T(624560), IC_T(93c9b0), IC_T(624580), IC_T(93c200), IC_T(93c9e0),
                 {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, IC_T(9164f0), {0x6a39d0, (void *)rpv_name_for}, IC_T(4ccfb0, U), {0x503f60, (void *)rpv_ride_camera}, {0x50d0a0, (void *)&ic_single<0x50d0a0>}, {0x50d0c0, (void *)&ic_single<0x50d0c0>},
                 {0x50d080, (void *)&ic_single<0x50d080>}, {0x50d060, (void *)&ic_single<0x50d060>}, {0x50b240, (void *)&ic_single<0x50b240>}, {0x50b260, (void *)&ic_single<0x50b260>}, {0x50d0e0, (void *)&ic_single<0x50d0e0>}, IC_T(6247f0),
                 {0x61e450, (void *)&rpv_new<0x61e450, 0x12f5798, 0x58, U, U, U>}, IC_T(61fc00), {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, IC_T(7b50d0), IC_T(781da0), {0x7a70a0, (void *)&rpv_new<0x7a70a0, 0x1306c68, 0x58, U, U, U>}, IC_T(7a9a80),
                 {0x6c1da0, (void *)&rpv_found<0x6c1da0, 0x1305dd8, RPV_ANY>}, {0x490e80, (void *)&rpv_new<0x490e80, 0, 0x160, U, U>}, IC_T(4cdc10), {0x491140, (void *)&ic_single<0x491140>}, IC_T(b9c5f0), IC_T(4cdcb0),
                 {0x8d63a0, (void *)&rpv_new<0x8d63a0, 0x1311650, 0x98, U, U, U>}, IC_T(8d41b0, U, U), {0x494470, (void *)&rpv_found<0x494470, 0x12f468c, RPV_ANY>}, IC_T(4944d0, U, U, U, U), {0x79d3a0, (void *)&ic_single<0x79d3a0>}, {0x79c010, (void *)&ic_single<0x79c010>},
                 {0x7b5010, (void *)rpv_nothing}, {0x444090, (void *)&rpv_found<0x444090, 0x1106c54, RPV_ANY>}, {0x841750, (void *)&ic_single<0x841750>}, IC_T(83fca0), IC_T(4cdbd0), IC_T(b9f4e0), {0xaac350, (void *)&rpv_new<0xaac350, 0, 0x18c, U, U>},
                 {0x4366e0, (void *)&ic_single<0x4366e0>}, IC_T(985050), {0x4e5910, (void *)&ic_single<0x4e5910>}, {0x59a190, (void *)&ic_single<0x59a190>}, {0x59a170, (void *)&ic_single<0x59a170>}, {0x59a1b0, (void *)&ic_single<0x59a1b0>}, IC_T(9eb340), IC_T(7b5070),
                 {0x477680, (void *)&ic_single<0x477680>}, {0x9d0ac0, (void *)&rpv_flag<0x9d0ac0, U>}, {0x9bfb70, (void *)&rpq_with_text<0x9bfb70>}, IC_T(6afc20), IC_T(6b0990), IC_T(9401d0), {0xb80690, (void *)&rpv_new<0xb80690, 0, 0x120, U, U>},
                 {0x425920, (void *)&ic_single<0x425920>}, IC_T(9fba30), IC_T(9ff490), {0xa5b9f0, (void *)&ic_single<0xa5b9f0>}, {0x9db100, (void *)&ic_single<0x9db100>}, {0xa189c0, (void *)&rpv_new<0xa189c0, 0, 0x140, U, U, U>}, IC_T(a0d670), IC_T(b6c320), IC_T(b6c360),
                 {0x4751e0, (void *)rpv_chosen}, {0xa11f70, (void *)rpv_balloons}, {0x40c4e0, (void *)&rpv_flag<0x40c4e0, U>}, IC_T(83ff60), IC_T(842710), IC_T(8424d0, U), {0x92f800, (void *)&rpv_new<0x92f800, 0x133a1d8, 0x1b8, U, U, U>}, IC_T(9373c0), IC_T(936f90),
                 {0xc0bed0, (void *)rpv_file}, {0xc161e0, (void *)rpv_file_named}, IC_T(be3820, U, U), {0xc0fdb0, (void *)rpv_file_gone}, IC_T(b6cf00), {0x477b20, (void *)&ic_single<0x477b20>}, IC_T(a6c0e0), IC_T(a637b0, U), IC_T(a637c0, U), {0xa637d0, (void *)&rpv_flag<0xa637d0, U>},
                 {0x8dd190, (void *)&rpv_new<0x8dd190, 0x1313c60, 0x88, U, U, U>}, IC_T(8dd380, U), IC_T(8dd710), {0x6248d0, (void *)rpv_code}, {0x5a3350, (void *)rpv_sound}, {0xbd1880, (void *)rpv_sound_gone}, {0x47cee0, (void *)rpv_heard}, IC_T(ce4770, U),
                 {0xbd31f0, (void *)&rpv_flag<0xbd31f0, U>}, IC_T(502070, U), IC_T(a62eb0, U), {0x8b0410, (void *)&rpv_found<0x8b0410, 0, RPV_ANY>}, IC_T(8b0470, U), IC_T(a62c90), {0xa5f2c0, (void *)rpv_way_put}, {0x6ae070, (void *)rpv_says}, {0xcd79c0, (void *)rpv_through},
                 {0x944250, (void *)rpv_pond}, {0x475180, (void *)rpu_chance}, {0x90f6f0, (void *)rpv_ring}})
            all.push_back(s);
        Test t1{0x6279d0, rpv_view, rpv_call};
        t1.iterations = 20000;
        h6_with(t1, all, rpv_globals());
        quick(t1);
    }
#endif
