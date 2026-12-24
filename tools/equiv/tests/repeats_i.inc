// Long functions that say the same thing again and again, the ninth lot (forever/src/rewrite/repeats_i.cpp), on what the files before have.
#if EQUIV_PART == 1
// an object of its own with parts by the first ids of its class (those in `has`), each `0x80 + 0x10 * id` in; its table's first two: ended, its class
static void __thiscall rpi_ended(void *self, U how) { h6_note<0x7000000>((U)(uintptr_t)self, how); }
static U __fastcall rpi_class(U self) { return self + 0x20; }
static U rpi_thing(U at, U has, void *first = (void *)rpi_ended) {
    *arena<U>(at) = ic_p(at + 0x10), *arena<void *>(at + 0x10) = first, *arena<void *>(at + 0x14) = (void *)rpi_class;
    *arena<U>(at + 0x34) = ic_p(at + 0x40), *arena<U>(at + 0x38) = 3;
    for (U i = 0; i < 3; i++) *arena<U>(at + 0x40 + i * 4) = has >> i & 1 ? ic_p(at + 0x50 + i * 4) : 0, *arena<U>(at + 0x60 + i * 4) = 0x80 + i * 0x10;
    return ic_p(at);
}
static U *__thiscall rpi_name_made(U *to, U from, U size) { dev_note(0xbeca40, from), dev_note(0xbeca40, size); for (int i = 0; i < 5; i++) to[i] = dev_next(); return to; }   // (five words, as the game's own fills)
static void rpi_ids(std::vector<U> ids) { for (U i = 0; i < ids.size(); i++) *(U *)(uintptr_t)ids[i] = i; }
// a sound
static U __thiscall rpi_all(void *self) { h6_note<0x557b70>((U)(uintptr_t)self); return ic_p(0x1c000); }
static void rpi_sound(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c200), rc_same_ids(0x130bbec, {0x130b5c8, 0x1306444}), ic_hold(r, IC_SELF + 0x54, true);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, true), ic_part(k, 0xa8) = ic_p(ic_part_at(r.range(0, 5))), ic_part(k, 0xac) = r.range(0, 5) ? (U)r.range(0, 4) : r.next();   // (its kept flag and its kind are one place here)
    *arena<U>(0x1c044) = ic_p(0x1c080), *arena<U>(0x1c080) = (U)r.range(0, 2) * r.next(), *arena<U>(0x1c054) = ic_p(0x1c090), *arena<U>(0x1c098) = r.range(0, 2) ? ic_p(0x1c100) : 0;
    *arena<uint8_t>(0x1c1d0) = (uint8_t)r.range(0, 6);
}
// a saved list
static void __thiscall rpi_read(void *self, U *to, U size) {
    h6_note<0x809210>((U)(uintptr_t)self, size);
    if (size == 4) *to = dev_next() % 4;
    else *(uint8_t *)to = (uint8_t)dev_next();
}
static void rpi_saved(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c400), rc_noise(r, 0x1c800, 0x1cc00);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1c000), a[1] = ic_p(0x1c040), ic_self(4) = ic_p(0x1c020), *arena<U>(0x1c048) = 8, *arena<U>(0x1c008) = ic_p(0x1c010), *arena<U>(0x1c014) = ic_p(0x1c800);
    U *const from = arena<U>(0x1c100);
    a[1] = ic_p(0x1c100), from[2] = 100, from[1] = r.range(0, 9) ? 100 : 98, from[3] = 100 + (U)(r.range(0, 1) ? 0x200 : r.range(0, 60));
    U *const held = from + 5;
    held[0] = (U)r.range(0, 0x100), held[1] = (U)r.range(0, 2), held[2] = (U)r.range(-1, 4);
}
// a train
static U __thiscall rpi_about(void *self) { h6_note<0x5000094>((U)(uintptr_t)self); return ic_p(0x1c700); }
static U __thiscall rpi_on_it(void *self) { h6_note<0x5c1530>((U)(uintptr_t)self); const U n = dev_next() % 3; return n == 0 ? 0 : n == 1 ? ic_p(IC_SELF) : ic_p(ic_part_at(0)); }
static U *__thiscall rpi_joined(U *to, U from, U one) { dev_note(0x560460, from), dev_note(0x560460, one), to[5] = ic_p(ic_part_at((int)(dev_next() % 6))); return to; }
static void rpi_cars(Rng &r, int count, U at) {
    ic_self(0xc0) = ic_p(at), ic_self(0xc4) = (U)count;
    for (int i = 0; i < count; i++) ic_keep(r, at + (U)i * 0x1c + 4, false);
}
static void rpi_train(Rng &r) {
    rc_noise(r, 0x1c200, 0x1c800), rc_same_ids(0x12f5608, {0x12f5638, 0x12f50d4});
    ic_self(0x60) = r.range(0, 15) ? 0xd : r.next(), *arena<float>(IC_SELF + 0x68) = ne_real(r.next()), *arena<float>(IC_SELF + 0x70) = r.range(0, 4) ? 1.5f : -1.5f;
    *arena<U>(0x1c718) = r.next() | (r.range(0, 5) ? 0x100u : 0), *arena<U>(0x1c710) = (U)r.range(0x5b, 0x61);
    rpi_cars(r, r.range(0, 4), 0x1c200);
    for (int k = 0; k < 6; k++) ic_part(k, 0x21c) = (U)r.range(1, 2), *(float *)&ic_part(k, 0x1c0) = ne_real(r.next()), ic_part(k, 0x148) = (U)r.range(0, 5), ic_part(k, 0x144) = ic_p(0x1c300), ic_part(k, 0x154) = ic_p(0x1d000);
}
// a park's things
static U *__thiscall rpi_kind(U *to, const char *name, U own) {
    ra_letters(0xbec4b0, name), dev_note(0xbec4b0, own), to[0] = (U)(uintptr_t)name, to[1] = 0;
    for (; *name; name++) to[1] += (uint8_t)*name;
    return to;
}
static void __thiscall rpi_kind_gone(U *of) { ra_letters(0xbec5e0, (const char *)(uintptr_t)of[0]); }
static int __cdecl rpi_compared(const char *a, const char *b) { ra_letters(0xde22df, a), ra_letters(0xde22df, b); return strcmp(a, b); }
static void rpi_things(Rng &r) {
    static const char *const NAMES[] = {"QueueLine", "PathTile", "PathGround", "PathFlying", "PathQueue", "PathGroundVisual", "PathTypeDatabaseEntry", "QueueTypeDatabaseEntry", "QueueTypeGroundSurface", "GuestGroup", "Guest", "VIP", "ParkInspector",
        "Entertainer", "Handyman", "Mechanic", "SecurityGuard", "Vendor", "PPGDatabaseEntry", "AvatarDatabaseEntry", "SplinePathPersonInfo", "AnimatedRideInstance", "StallInstance", "SpecialAttractionInstance", "CarriedItemInstance", "ShopItemInstance",
        "ShopExtraInstance", "CIDDatabaseEntry", "CEDDatabaseEntry", "Litter", "TrackedRide", "tseuG", ""};
    const int count = r.range(-1, 6);
    arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = (U)count, *arena<U>(0x1c000) = ic_p(0x1c010);
    for (int i = 0; i < 6; i++) {
        const U holder = 0x1c100 + (U)i * 0x10, thing = 0x1c200 + (U)i * 0xc0;
        const char *const name = NAMES[r.range(0, 32)];
        *arena<U>(0x1c014 + (U)i * 0x14) = ic_p(holder), *arena<U>(holder + 0xc) = r.range(0, 7) ? rpi_thing(thing, 0) : 0;
        *arena<U>(thing + 0x28) = (U)(uintptr_t)name, *arena<U>(thing + 0x2c) = r.range(0, 9) ? 0 : 1;
        for (const char *c = name; *c; c++) *arena<U>(thing + 0x2c) += (uint8_t)*c;
    }
}
// cars
template <U AT> static float *__thiscall rpi_hook(void *self, float *to) { h6_note<AT>((U)(uintptr_t)self); for (int i = 0; i < 16; i++) to[i] = ne_real(dev_next()); return to; }
static void __thiscall rpi_joint(void *self, const float *a, const float *b) { h6_note<0x50e210>((U)(uintptr_t)self); for (int i = 0; i < 16; i++) dev_note(0x50e210, rh_bits(a[i])), dev_note(0x50e210, rh_bits(b[i])); }
static void rpi_joints(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c400), arena<U>(0x60)[1] = ic_p(0x1c000), rpi_cars(r, r.range(0, 5), 0x1c200);
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0x164) = (U)r.range(4, 5), *(uint8_t *)&ic_part(k, 0x250) = (uint8_t)(r.range(0, 3) ? r.range(1, 255) : 0), ic_part(k, 0x71c) = (U)r.range(-1, 1), ic_part(k, 0x718) = (U)r.range(-1, 1);
        for (U i = 0; i < 12; i++) *(float *)&ic_part(k, 0x1c0 + i * 4) = ne_real(r.next());
        if (r.range(0, 1)) *(float *)&ic_part(k, 0x1e4) = (float[]){0.05f, -0.05f, 0.06f, -0.06f, 0.04f, -0.055f, 0}[r.range(0, 6)];
    }
}
// the nearest end
template <U AT, int LESS> static long double __fastcall rpi_far(U self) { dev_note(AT, h6_at((void *)(uintptr_t)self)); return ((long double)(dev_next() % 3000) - LESS) / 7; }
static long double __thiscall rpi_between(void *self, float a, float b) { h6_note<0x5dbba0>((U)(uintptr_t)self, rh_bits(a), rh_bits(b)); return dev_next() % 8 ? (long double)(dev_next() % 3000) / 7 : 1000000.0L; }
static void __thiscall rpi_moved(void *self, float *at) { h6_note<0x5dbcd0>((U)(uintptr_t)self, rh_bits(*at)); *at = ne_real(dev_next()); }
static void rpi_near(Rng &r) {
    rc_same_ids(0x12f5608, {0x12f5638}), rc_noise(r, 0x1c700, 0x1c740), *arena<U>(0x1c710) = r.range(0, 1) ? 0x4c : r.next();
    *arena<float>(0x60) = (float)r.range(0, 9000) / 13, arena<U>(0x60)[1] = r.range(0, 3) ? ic_p(0x1c800) : 0, *arena<float>(IC_SELF + 0x1c0) = (float)r.range(-300, 3000) / 11;
    for (int k = 0; k < 6; k++) *(float *)&ic_part(k, 0x1c0) = (float)r.range(-300, 3000) / 11;
}
// a trouble
static const char *const RPI_NAMES[] = {"<missing data>", "Rock", "<missing data", "", "Big Shop"};
static U **__thiscall rpi_named(void *self, U **to) { h6_note<0x5004008>((U)(uintptr_t)self), *to = re_text(re_one_of(RPI_NAMES)); return to; }
// names typed
static void __thiscall rpi_renamed(void *self, U *name) { h6_note<0x7cd6e0>((U)(uintptr_t)self), nb_note(0x7cd6e0, name), --name[0]; }
static U __thiscall rpi_alone(void *self, U how) { h6_note<0x7b6180>((U)(uintptr_t)self, how), *(U *)0x1306cd0 = (U)(uintptr_t)self; return (U)(uintptr_t)self; }
static void rpi_typed(Rng &r) {
    static const char *const NAMES[] = {"Sound Aficionado", "Challenge Man", "No debug please", "I want to be alone", "Mono Man", "Stereo Dude", "Three Ears", "When Seagulls Attack", "When Seagulls Attack To The Max", "When Ducks Attack",
        "When Ducks Attack To The Max", "John", "mono man", ""};
    re_text_at(r, 0x1c000, NAMES[r.range(0, 13)]), ic_self(0x28) = ic_p(0x1c000), ic_self(0x30) = r.next(), rc_noise(r, 0x1c800, 0x1c880), *(U *)0x13422c0 = ic_p(0x1c800);
    for (U g : {0x12f0164u, 0x1305e1cu, 0x12f4e4cu}) *(U *)(uintptr_t)g = r.next();
    *(U *)0x1306cd0 = r.range(0, 1) * r.next();
}
// a message for the files' writer
static int __cdecl rpi_written(const char *how, ...) {
    char to[400];
    va_list all;
    va_start(all, how);
    const int n = vsnprintf(to, sizeof to, how, all);
    va_end(all);
    ra_letters(0xde073a, to);
    return n;
}
static U __cdecl rpi_listener() { dev_note(0xc41370, 1); return *arena<U>(0x1c0f0); }
static void __thiscall rpi_heard(void *self, const char *what) { h6_note<0x7000001>((U)(uintptr_t)self), ra_letters(0x7000001, what); }
static void rpi_told(Rng &r) {
    rpi_ids({0x13e6b44, 0x13e6b34});
    static const char *const WORDS[] = {"File.txt", "No such thing", "", "x"};
    *arena<U>(0x1c0f0) = r.range(0, 2) ? rpi_thing(0x1c100, 0, (void *)rpi_heard) : 0;
    re_text_at(r, 0x1c000, WORDS[r.range(0, 3)]), *arena<U>(0x1c0e0) = ic_p(0x1c000), arena<U>(0x60)[0] = ic_p(0x1c0e0), arena<U>(0x60)[1] = (U)r.range(-1, 6);
    ic_self(4) = ic_p(0x1c0c0), *arena<U>(0x1c0c4) = ic_p(0x1c0d0), *arena<U>(0x1c0c8) = (U)r.range(0, 4);
    for (U i = 0; i < 4; i++) {
        const U thing = 0x1c200 + i * 0x100, text = 0x1c600 + i * 0x80;
        *arena<U>(0x1c0d0 + i * 4) = r.range(0, 7) ? rpi_thing(thing, (U)r.range(0, 9) ? (U)r.range(1, 2) : 0) : 0;
        re_text_at(r, text, WORDS[r.range(0, 3)]), *arena<U>(thing + 0x80) = r.range(0, 5) ? (U)r.range(0, 999) : ~0u, *arena<U>(thing + 0x90) = ic_p(text);
    }
}
static void rpi_taken(Rng &r) {
    rc_noise(r, 0x1c200, 0x1c800), nt_handles(), rpi_ids({0x13417cc, 0x13ce53c, 0x13ce638});
    re_text_at(r, 0x1c200, "new"), re_text_at(r, 0x1c280, "old"), ic_self(0x18) = r.range(0, 5) ? ic_p(0x1c280) : ic_p(0x1c200);
    if (ic_self(0x18) == ic_p(0x1c200)) *arena<U>(0x1c200) = 2;
    arena<U>(0x60)[0] = ic_p(0x1c200), arena<U>(0x60)[1] = r.range(0, 7) ? rpi_thing(0x1c300, (U)r.range(0, 7)) : 0;
    for (U at : {0x48u, 0x4cu, 0x50u}) ic_self(at) = r.range(0, 2) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    ic_self(0x24) = ic_p(0x1c700), ic_self(0x28) = ic_p(0x1c720), *arena<U>(0x1c704) = *arena<U>(0x1c720) = ic_p(IC_SELF + 0x24);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.push_back({s.at, s.stand_in});
            return more;
        };
        static const std::vector<NcCase> cases = {
            {{0x559400, 0x130bbec, true, 0, {ic_kept(4)}, {{0x557b70, (void *)rpi_all}, {0x40a010, (void *)&ic_single<0x40a010>}, {0x71c730, (void *)&h6tv<0x71c730, U, U, U, U>}}, {}, rpi_sound, 'w'}, 't', {0x130b5c8, 0x1306444}},
            {{0xb0e7c0, NONE, true, 3, {}, {{0x809210, (void *)rpi_read}, IC_T(b0e0f0, U)}, {}, rpi_saved, 'v'}, 't', {}},
            {{0x5615d0, 0x12f5608, false, 1, {ic_kept(0x84), ic_kept(0xdc)}, {{0x5bf000, (void *)&rb_once_in<0x5bf000, 3, U, U>}, {0x5c1530, (void *)rpi_on_it}, IC_T(5c6560, U), IC_T(4e6410, U), {0x560460, (void *)rpi_joined}, IC_T(525a50, U)},
                {{0x40, 0x94, (void *)rpi_about}, IC_V(SELF, 0x34, U)}, rpi_train, 'v'}, 't', {0x12f5638, 0x12f50d4}},
            {{0x802410, NONE, true, 0, {}, {{0xbec4b0, (void *)rpi_kind}, {0xde22df, (void *)rpi_compared}, {0xbec5e0, (void *)rpi_kind_gone}, {0xddcf39, (void *)rh_each_gone}}, {}, rpi_things, 'v'}, 'f', {}},
            {{0x561d70, 0x12f50d4, false, 2, {}, {{0x50b370, (void *)&rpi_hook<0x50b370>}, {0x50b330, (void *)&rpi_hook<0x50b330>}, {0x50b350, (void *)&rpi_hook<0x50b350>}, {0x50b310, (void *)&rpi_hook<0x50b310>}, {0x50e210, (void *)rpi_joint}}, {}, rpi_joints, 'v'}, 't', {}},
            {{0x5c6610, 0x12f5608, true, 2, {ic_kept(0x15c), ic_kept(0x178)}, {{0x5c14d0, (void *)&rpi_far<0x5c14d0, 900>}, {0x5c1890, (void *)&rpi_far<0x5c1890, 0>}, {0xbc78f0, (void *)&rpi_far<0xbc78f0, 0>}, {0x5dbba0, (void *)rpi_between}, {0x5dbcd0, (void *)rpi_moved}},
                {{0x40, 0x94, (void *)rpi_about}, {SELF + 0x40, 0x94, (void *)rpi_about}}, [](Rng &r) { ic_keep(r, IC_SELF + 0x140, false), rpi_near(r); }, 'w'}, 't', {0x12f5638}},
            {{0x6e0140, 0x13427a0, true, 1, {ic_handle(0x80), ic_handle(0x94)}, texts({{0x6df940, (void *)&re_named<0x6df940>}}), {{0x40, 8, (void *)rpi_named}}, [](Rng &r) {
                rc_same_ids(0x13427a0, {0x12f4b34}), arena<U>(0x60)[0] = ic_p(0x1c000), ic_self(0x78) = (U)r.range(0, 3), ic_self(0x70) = (U)r.range(-5, 500);
                for (int k = 0; k < 6; k++) for (U at : {0xb4u, 0xb8u}) re_text_at(r, 0x1c100 + (U)k * 0x100 + (at & 8) * 8, at == 0xb4 ? "old item" : "old stall"), ic_part(k, at) = ic_p(0x1c100 + (U)k * 0x100 + (at & 8) * 8);
            }, 'w'}, 't', {0x12f4b34}},
            {{0x64a3c0, NONE, true, 1, {}, texts({{0x7c8700, (void *)&rpg_says<0x7c8700>}, {0x4712b0, (void *)&nc_maybe<0x4712b0>}, IC_T(758b10), {0x7b6180, (void *)rpi_alone}, IC_T(7b5100, U, U), IC_T(4ceed0, U, U), {0x7cd6e0, (void *)rpi_renamed}}), {}, rpi_typed, 'v'}, 't',
                {0x12f0164, 0x1305e1c, 0x12f4e4c, 0x1306cd0, 0x13422c0}},
            {{0x4405f0, NONE, true, 1, {}, texts({IC_T(cd2b30, U), {0xbeca40, (void *)rpi_name_made}, {0xbecc10, (void *)&rpg_takes<0xbecc10>}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}}), {}, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c100), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x1c000) : 0, *(U *)0x1106c50 = ic_p(0x1c040), *(U *)0x1106c48 = r.next(), *(U *)0x10ec9e8 = r.next();
                for (U at : {0x1c004u, 0x1c044u}) *arena<uint8_t>(at) = (uint8_t)r.range(0, 1);
            }, 'w'}, 't', {0x1106c50, 0x1106c48, 0x10ec9e8}},
            {{0xc38d50, NONE, true, 2, {}, texts({{0xc38500, (void *)&rpg_says<0xc38500>}, {0xde073a, (void *)rpi_written}, {0xdddedc, (void *)&h6cv<0xdddedc, U>}, {0xc41370, (void *)rpi_listener}, {0xddcdb5, (void *)rf_print}}), {}, rpi_told, 'v'}, 't', {0x13e6b44, 0x13e6b34}},
            {{0x98b4c0, NONE, true, 2, {}, texts({{0x805700, (void *)nt_handle}, IC_T(8055c0, U), IC_T(adfba0, U), IC_T(af5160, U)}), {IC_V(0, 0, U), IC_V(SELF + 0x1c, 0)}, rpi_taken, 'b'}, 't', {0x13417cc, 0x13ce53c, 0x13ce638}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                if (n.c.at == 0x5c6610) {
                    volatile float found = ((float(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF), arena<U>(0x60)[0], arena<U>(0x60)[1]);
                    return Result{rh_bits(found)};
                }
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x5c6610 || n.c.at == 0x5615d0 || n.c.at == 0xc38d50 ? 3000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
