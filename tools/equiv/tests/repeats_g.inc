// Long functions that say the same thing again and again, the seventh lot (forever/src/rewrite/repeats_g.cpp), on what the files before have.
#if EQUIV_PART == 1
static void *__cdecl rpg_alloc(U size) { return size >= 0x90 || size == 0x14 ? dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size) : re_alloc(size); }   // (at times none for the larger things)
template <U AT, class... A> static U **__thiscall rpg_says(void *self, U **to, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...), *to = re_text(re_one_of(RE_WORDS)); return to; }
template <U AT> static U **__thiscall rpg_text_of(void *self) { h6_note<AT>((U)(uintptr_t)self); *arena<U *>(0x1d200) = re_text(re_one_of(RE_WORDS)); return arena<U *>(0x1d200); }
static void __fastcall rpg_put_for(U **text, U **old, U **other) { nb_note(0xcd23a0, *text), nb_note(0xcd23a0, *old), nb_note(0xcd23a0, *other); if (dev_next() & 1) *text = re_text("changed"); }
static U *__thiscall rpg_found(U *ref, const char *name, U table, U one) {
    ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next();
    ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0;
    return ref;
}
template <U AT> static void __thiscall rpg_takes(void *self, const U *what) { h6_note<AT>((U)(uintptr_t)self), dev_note(AT, what[0]); }
template <U AT> static void __fastcall rpg_taken(const U *what) { dev_note(AT, what[0]); }
// names that do something
static const char *const RPG_NAMES[] = {"David Braben", "Andrew Thomas", "Andrew Gillett", "FPS", "Ghost Town", "Isambard Kingdom Brunel", "Rick Griffiths", "Alvin Swazonegger", "Mornington Crescent", "M Brookes", "Alistair Lindsay", "David Walsh", "Rabbit",
    "Own", "RiCk Griffiths", ""};
static U **__thiscall rpg_guest_name(void *self, U **to) { h6_note<0x7c8700>((U)(uintptr_t)self), *to = re_text(RPG_NAMES[*arena<U>(0x1d3f0)]); return to; }
static void rpg_guests(Rng &r) {
    rc_noise(r, 0x1c000, 0x1d400);
    arena<U>(0x60)[0] = ic_p(0x1d000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<uint8_t>(0x1d120) = (uint8_t)(r.range(0, 9) ? r.range(0, 2) : r.range(3, 255)), *arena<U>(0x1d3f0) = (U)r.range(0, 15);
    ic_self(4) = ic_p(0x1c000), re_text_at(r, 0x1cf00, "Own");
    const int turn = r.range(0, 31);
    for (int i = 0; i < 32; i++) {
        const U c = 0x1c080 + (U)((i + turn) % 32) * 0x60, head = 0x1ce00 + (U)(i % 4) * 0x20;
        *arena<U>(0x1c000 + (U)i * 4) = ic_p(c), *arena<U>(c + 0x50) = (U)i, *arena<U>(c + 0xc) = r.range(0, 3) ? ic_p(0x1cf10) : 0, *arena<U>(c + 0x48) = ic_p(head);
        *arena<U>(head) = ic_p(head + 0x10), *arena<U>(head + 0x14) = ic_p(head);
    }
}
static U __stdcall rpg_is_bad(U *text) { nb_note(0x401310, text), --text[0]; return (dev_next() & ~0xffu) | (dev_next() & 1); }
// a ride's window
static U **__thiscall rpg_fit(U **to, U *given) { nb_note(0x4014b0, given), --given[0], *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __thiscall rpg_is_there(U **text) { re_note_bytes(0xbe45e0, *text); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall rpg_pool_put(void *self, U *path) { h6_note<0xa7c510>((U)(uintptr_t)self), nb_note(0xa7c510, path), --path[0]; return (dev_next() & ~0xffu) | (dev_next() & 1); }
static void __thiscall rpg_place(U *to) { dev_note(0x843900, 1); for (int i = 0; i < 6; i++) to[i] = dev_next(); }
static void __thiscall rpg_placed(void *self, U *to) { h6_note<0x500001c>((U)(uintptr_t)self); for (int i = 0; i < 6; i++) dev_note(0x500001c, to[i]), to[i] = dev_next(); }
static U __thiscall rpg_items(void *self, U **key, const U *place, U of) { h6_note<0xa04d50>((U)(uintptr_t)self, of), nb_note(0xa04d50, *key); for (int i = 0; i < 6; i++) dev_note(0xa04d50, place[i]); return dev_next(); }
static U __thiscall rpg_coaster_put(void *self, U **path, U items, U a, U b, U c) { h6_note<0x5b5c50>((U)(uintptr_t)self, items, a, b, c), nb_note(0x5b5c50, *path); return (dev_next() & ~0xffu) | (dev_next() & 1); }
static void __thiscall rpg_asked(void *self, U *message, U *title, U a, U b, U *start, U most) { h6_note<0x6a6ac0>((U)(uintptr_t)self, a, b, most); for (U *t : {message, title, start}) nb_note(0x6a6ac0, t), --t[0]; }
static void __thiscall rpg_seen(void *self, U *to) { h6_note<0x843c30>((U)(uintptr_t)self, to[3]); for (int i = 0; i < 4; i++) to[i] = dev_next(); }
static void __thiscall rpg_gone_to(void *self, const U *to) { h6_note<0xa62ef0>((U)(uintptr_t)self, to[0], to[1], to[2], to[3]); }
static void rpg_window(Rng &r) {
    rc_noise(r, 0x1c000, 0x1d400);
    static const U BUTTONS[] = {0x174, 0x13c, 0x140, 0x158, 0x138, 0x134, 0x168, 0x164, 0x15c, 0x160, 0x184, 0x188, 0x194};
    for (U i = 0; i < 13; i++) ic_self(BUTTONS[i]) = ic_p(0x1c000 + i * 0x100);
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 15) ? 0x11 : (U)r.range(0x10, 0x12);
    a[1] = r.range(0, 1) ? ic_self(0x158) : r.range(0, 20) ? ic_self(BUTTONS[r.range(0, 12)]) : r.range(0, 1) * ic_p(0x1d000);
    for (U at : {0x188u, 0x194u}) if (r.range(0, 5) == 0) ic_self(at) = 0;
    const int ride = r.range(0, 5);
    ic_self(0x114) = ic_p(ic_part_at(ride)), ic_self(0x12c) = ic_p(ic_part_at(r.range(0, 5)));
    for (U at : {0x118u, 0x11cu, 0x120u}) ic_self(at) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    *arena<uint8_t>(IC_SELF + 0x130) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    for (int k = 0; k < 6; k++) ic_part(k, 0x5c4) = r.range(0, 1) ? ic_self(0x114) : r.next(), ic_part(k, 0x58) = (U)r.range(0, 1) * r.next();
    for (U g : {0x13429a8u, 0x12f4620u}) *(U *)(uintptr_t)g = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    *(U *)0x13038dc = r.next(), re_text_at(r, 0x1d100, "None"), *(U *)0x12fdc8c = r.range(0, 1) ? ic_p(0x1d110) : 0;
}
// the game's files
static void __thiscall rpg_screen(void *self, U *to) { h6_note<0x50000c0>((U)(uintptr_t)self); for (int i = 0; i < 4; i++) to[i] = dev_next(); static const U WIDE[] = {320, 640, 641, 800, 801, 1024, 1025, ~0u}; to[2] = WIDE[dev_next() % 8]; }
static NhStream *__fastcall rpg_opened(NhStream *to, U **path, NhStream as) { re_note_bytes(0xbd9f00, *path), dev_note(0xbd9f00, as.w[0]), to->w[0] = dev_next(), ((U *)to)[13] = 0xf11e; return to; }
static U *__thiscall rpg_place_of(void *kind, U which) { dev_note(0xbdbe60, (U)(uintptr_t)kind), dev_note(0xbdbe60, which); return arena<U>(0x1f80); }
static void __thiscall rpg_looks_in(void *, const NhStream *what) { dev_note(0xbd9d20, what == (const NhStream *)0x1103ad4 ? 1 : what->w[0]); }
static void __fastcall rpg_byte(U how) { dev_note(0xcc24b0, how & 0xff); }
static void __thiscall rpg_let(U *ref) {   // a reference of the function's own, or the piece's
    const U at = h6_at(ref);
    if (at == IC_SELF + 0x13c || at == IC_SELF + 0x120) dev_note(0x40f730, at);
    else nt_plain_gone(ref);
}
static void rpg_effect(Rng &r) {
    rc_noise(r, 0x1c200, 0x1c800), nt_handles();
    arena<U>(0x60)[0] = ic_p(0x1c200), *arena<U>(0x1c2cc) = ic_p(0x1c400), *arena<U>(0x1c448) = r.range(0, 9) ? (U)r.range(0, 0x2d) : 0x1a, *arena<U>(0x1c458) = (U)(r.range(0, 3) > 0) * r.next();
    if (!*arena<U>(0x1c458) && r.range(0, 1)) *arena<U>(0x1c448) = 0x1a;
    U n = 0;
    for (U at : {0xb4u, 0x84u, 0x9cu, 0xccu, 0xe4u}) {
        const U head = 0x1c500 + n++ * 0x20;
        ic_self(at) = ic_p(head), *arena<U>(head) = ic_p(head + 0x10), *arena<U>(head + 0x14) = ic_p(head);
    }
    ic_self(0xf4) = ic_p(0x1c700), ic_self(0xf8) = ic_p(0x1c720), *arena<U>(0x1c704) = *arena<U>(0x1c720) = ic_p(IC_SELF + 0xf4);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS)
                if (s.at == 0xbcdfc0) more.push_back({s.at, (void *)rpg_alloc});
                else more.push_back({s.at, s.stand_in});
            return more;
        };
        const Stubs references = {{0x805700, (void *)nt_handle}, IC_T(8055c0, U)};
        static const std::vector<NcCase> cases = {
            {{0x412ef0, NONE, true, 2, {}, texts({{0x7c8700, (void *)rpg_guest_name}, {0x410a10, (void *)&rb_once_in<0x410a10, 2, U>}}), {}, rpg_guests, 'v'}, 't', {}},
            {{0x4014b0, NONE, true, 1, {}, texts({{0x401310, (void *)rpg_is_bad}, {0xddcdb5, (void *)rf_print}}), {}, [](Rng &r) {
                static const char *const NAMES[] = {" .a", "Loop 2", "", "..", "Con", " ", "a.", ". b.c"};
                char any[48];   // (or one of any length: what room it is given goes by that)
                const int length = r.range(1, 40);
                for (int i = 0; i < length; i++) any[i] = (char)r.range('0', 'z');
                any[length] = 0;
                re_text_at(r, 0x1c000, r.range(0, 1) ? NAMES[r.range(0, 7)] : any), arena<U>(0x60)[0] = ic_p(0x1c000);
            }, 'w'}, 't', {}},
            {{0x4d8310, NONE, true, 2, {}, texts({{0x4014b0, (void *)rpg_fit}, {0xddcdb5, (void *)rf_print}, {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0xbe45e0, (void *)rpg_is_there}, {0xa7c510, (void *)rpg_pool_put},
                {0x843900, (void *)rpg_place}, {0xa04d50, (void *)rpg_items}, {0x5b5c50, (void *)rpg_coaster_put}, {0x4040f0, (void *)rpg_found}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xcd23a0, (void *)rpg_put_for}, {0x6a5e20, (void *)&nc_same<0x6a5e20, U, U, U>},
                {0x6a6ac0, (void *)rpg_asked}, {0xa89bf0, (void *)&rpg_text_of<0xa89bf0>}, {0xa7c440, (void *)&rb_one<0xa7c440>}, {0x4c0850, (void *)&rpg_text_of<0x4c0850>}, {0x5a3ab0, (void *)&rpg_says<0x5a3ab0>}, {0x843c30, (void *)rpg_seen},
                {0xa63450, (void *)&ic_single<0xa63450>}, {0xa62ef0, (void *)rpg_gone_to}, {0x436660, (void *)&nc_maybe<0x436660>}, IC_T(4ec380, U, U), {0x4edc10, (void *)rf_tool}, IC_T(4edc20), IC_T(4842e0, U), IC_T(8e5910), IC_T(67a8c0, U), IC_T(67a8a0, U),
                IC_T(67b4b0, U, U), IC_T(67b800, U, U), {0xbd14e0, (void *)&rpg_takes<0xbd14e0>}, IC_T(a7e7f0), IC_T(a857e0, U, U), IC_T(661ab0, U, U), IC_T(661b80, U, U), IC_T(534800), {0x4d6430, (void *)&nc_maybe<0x4d6430>}, IC_T(4c3670, U), IC_T(4d6730, U)}),
                {IC_V(0, 0xf8), IC_V(0, 0xfc), {0x40, 0x1c, (void *)rpg_placed}}, rpg_window, 'b'}, 't', {0x13429a8, 0x12f4620, 0x13038dc, 0x12fdc8c}},
            {{0x43f410, NONE, true, 0, {}, texts({{0x403f30, (void *)rpg_found}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xc09300, (void *)&rpg_taken<0xc09300>}, {0xcc24b0, (void *)rpg_byte}, {0xbdadc0, (void *)&h6cv<0xbdadc0>}, {0xbd9fa0, (void *)&h6cv<0xbd9fa0>},
                {0xbd9c10, (void *)nh_copied}, {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)rpg_opened}, {0xbd99e0, (void *)nh_closed}, {0xbdbe60, (void *)rpg_place_of}, {0xbd9d20, (void *)rpg_looks_in}, {0x43eb90, (void *)&nc_same<0x43eb90, U, U>}}),
                {{0, 0xc0, (void *)rpg_screen}}, [](Rng &r) { rf_device(r), *(U *)0x1103c64 = r.next(), *(U *)0x10f2f78 = r.next(), *(U *)0x1103c58 = r.next(); }, 'w'}, 't', {0x13d0db8, 0x1103c64, 0x10f2f78, 0x1103c58}},
            {{0xab8210, NONE, true, 0, {}, {references[0], references[1], IC_T(ab6050), IC_T(ab5e10, U), {0xa9f4e0, (void *)&nc_maybe<0xa9f4e0, U, U, U, U, U>}, {0x7cbf50, (void *)&ne_put<0x7cbf50>}}, {}, [](Rng &r) {
                rc_noise(r, 0x1c200, 0x1c800), nt_handles(), ic_self(0x108) = ic_p(0x1c400), ic_self(0x120) = (U)r.range(1, 3), *arena<uint8_t>(IC_SELF + 0xe8) = (uint8_t)r.range(0, 1), *(U *)0x13cdfe4 = r.next();
            }, 'v'}, 't', {0x13cdfe4}},
            {{0xa13d00, 0x1342680, true, 0, {ic_kept(0x140), ic_kept(0x124)}, {references[0], references[1], {0x40f730, (void *)rpg_let}, IC_T(a123b0), {0xa11350, (void *)&ne_put<0xa11350>}, IC_T(964b80, U), IC_T(a10810)}, {}, [](Rng &r) {
                nt_handles(), *arena<uint8_t>(IC_SELF + 0x15c) = (uint8_t)r.range(0, 1), ic_self(0x168) = r.range(0, 1) ? r.next() : 0, *(U *)0x133b4cc = r.next();
            }, 'v'}, 't', {0x133b4cc}},
            {{0x872210, NONE, true, 1, {}, {references[0], references[1], {0xbd1420, (void *)&rf_there<0xbd1420>}, IC_T(670910, U), {0xbcdfc0, (void *)rpg_alloc}, {0x40f6e0, (void *)&nc_same<0x40f6e0, U>}}, {IC_V(SELF + 0xec, 0)}, rpg_effect, 'v'}, 't', {}},
            {{0xa8a240, NONE, true, 0, {}, texts({{0x410c90, (void *)rf_said}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xddcdb5, (void *)rf_print}, {0xcd23a0, (void *)rpg_put_for}}), {}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = r.range(0, 9) ? (U)r.range(0, 7) : r.next();
            }, 'w'}, 'f', {}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x4d8310 ? 3000 : n.c.at == 0x872210 ? 2000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
