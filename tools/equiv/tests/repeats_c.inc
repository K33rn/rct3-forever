// Long functions that say the same thing again and again, the third lot (forever/src/rewrite/repeats_c.cpp), on what the files before have.
#if EQUIV_PART == 1
static void rc_noise(Rng &r, U from, U to) { for (U at = from; at < to; at += 4) *arena<U>(at) = r.next(); }
static void *__cdecl rc_room(U size) { dev_note(0xbcdfc0, size); return dev_next() % 6 == 0 ? nullptr : nd_alloc(size); }   // (or none)
static void rc_same_ids(U as, std::vector<U> ids) { for (U id : ids) *(U *)(uintptr_t)id = *(U *)(uintptr_t)as; }   // (so what has no part of one kind has none of the others)
static void rc_chain(Rng &r, U at) {   // the objects one after the other by a reference `at` into their parts, the last with none
    for (int k = 0; k < 6; k++) {
        const U h = ic_part_at(k) + at;
        const bool known = r.range(0, 1);
        *arena<U>(h) = ic_p(IC_HANDLES + (k == 5 ? 6 + r.range(0, 3) : k + 1) * 0x10), *arena<uint8_t>(h + 0x14) = known;
        *arena<U>(h + 0x10) = !known ? r.next() : k == 5 ? 0 : ic_p(ic_part_at(k + 1));
    }
}
static U __cdecl rc_any() { dev_note(0x4751e0, 1); return dev_next(); }
static void __fastcall rc_put_for(U **text, U **old, U **other) { nb_note(0xcd23a0, *text), nb_note(0xcd23a0, *old), nb_note(0xcd23a0, *other); if (dev_next() & 1) *text = (U *)(uintptr_t)nb_text(); }
// the ground's squares
template <U AT> static void __thiscall rc_corners(void *self, U *to, U x, U z) {
    h6_note<AT>((U)(uintptr_t)self, x, z), dev_note(AT, (U)(uintptr_t)to & 15);
    for (int i = 0; i < 4; i++) { dev_note(AT, to[i * 4 + 3]); for (int k = 0; k < 3; k++) to[i * 4 + k] = dev_next(); }
}
template <U AT> static void __fastcall rc_pictures(U *to, U how) { dev_note(AT, how & 0xffff); for (int i = 0; i < 8; i++) to[i] = dev_next(); }
static void __fastcall rc_picture(U *to, U how, U which) { dev_note(0x727d30, how & 0xffff), dev_note(0x727d30, which); for (int i = 0; i < 8; i++) to[i] = dev_next(); }
template <U AT> static void __fastcall rc_middles(const U *corners, U *a, U *b, U *c, U *d, U *e) {
    for (int i = 0; i < 16; i++) if (i % 4 != 3) dev_note(AT, corners[i]);
    for (U *to : {a, b, c, d, e}) { if (AT == 0x727ea0) dev_note(AT, to[3]); for (int k = 0; k < 3; k++) to[k] = dev_next(); }
}
static void rc_square(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c200), rc_noise(r, 0x14000, 0x14600);
    U *const a = arena<U>(0x60);
    for (int i = 0; i < 3; i++) a[i] = ic_p(0x1f00 + i * 4), *arena<U>(0x1f00 + i * 4) = ic_p(0x14000 + i * 0x200);
    a[3] = ic_p(ic_part_at(r.range(0, 5)));
    ic_self(0x38) = r.range(0, 2) ? ic_p(0x1c000) : 0, ic_self(0x3c) = r.range(0, 2) ? ic_p(0x1c100) : 0;
    ic_self(0x34) = (r.next() & ~0xffu) | (U)(r.range(0, 4) == 0);
    *arena<uint16_t>(IC_SELF + 0x32) = (uint16_t)(r.range(0, 2) ? r.next() : (U)r.range(0, 9) * 0x1111 + (U)(r.range(0, 4) == 0));
    *arena<U>(0x1fac) = r.next();
}
// materials: what is given by address, noted, and that the rest is one and the same
struct RcRest { U v[15]; };
struct RcFew { U v[14]; };
static U __thiscall rc_plain(void *, const U *with, RcRest rest) { dev_note(0x8534a0, *with); for (U v : rest.v) dev_note(0x8534a0, v == rest.v[0]); return dev_next(); }
static U __thiscall rc_pictured(void *, const U *shown, const U *with, RcFew rest) { dev_note(0x85b290, *shown), dev_note(0x85b290, *with); for (U v : rest.v) dev_note(0x85b290, v == rest.v[0]); return dev_next(); }
static U __thiscall rc_known(void *self) { h6_note<0xcc1a20>((U)(uintptr_t)self); return dev_next() % 2 ? dev_next() | 1 : 0; }
static U __thiscall rc_frames(void *self) { h6_note<0xcc1c60>((U)(uintptr_t)self); return ic_p(0x1c600 + dev_next() % 2 * 0x40); }
static U *__thiscall rc_picture_made(U *self, U a, U b, U c, U d, U e, U f) { h6_note<0xcc1f30>((U)(uintptr_t)self, a, b, c, d, e, f), self[0] = dev_next(); return self; }
static void rc_drawn(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c700);
    arena<U>(0x60)[0] = ic_p(IC_SELF), arena<U>(0x60)[1] = r.next();
    *(U *)0x13d0db8 = ic_p(ic_part_at(r.range(0, 5))), *(U *)0x1310e60 = r.next(), *(U *)0x130bab0 = r.next(), *(U *)0x130bb88 = r.next(), *(U *)0x130bba4 = r.next();
    ic_self(0x44) = (U)r.range(-1, 3), ic_self(0x38) = (U)r.range(-1, 3), ic_self(0x48) = ic_p(0x1c000), ic_self(0x3c) = ic_p(0x1c020);
    for (U i = 0; i < 16; i++) {
        const U at = 0x1c100 + i * 0x20;
        *arena<U>(0x1c000 + i * 4) = ic_p(at), *arena<U>(at + 0xc) = (U)r.range(0, 3);
        if (r.range(0, 1)) *arena<U>(at + 4) = 0;
    }
    for (U i = 0; i < 2; i++) *arena<U>(0x1c634 + i * 0x40) = ic_p(0x1c680 + i * 8), *arena<U>(0x1c680 + i * 8) = ic_p(0x1c690 + i * 8), *arena<U>(0x1c690 + i * 8) = ic_p(0x1c6a0 + i * 8), *arena<uint16_t>(0x1c630 + i * 0x40) |= 1;
}
// ends that join
template <U AT> static U __thiscall rc_joins(void *self, U a, U b, U side) { h6_note<AT>((U)(uintptr_t)self, a, b, side & 0xff); return (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
template <U AT> static U __thiscall rc_joins_so(void *self, U a, U b, U side, U so) { h6_note<AT>((U)(uintptr_t)self, a, b, side & 0xff, so); return (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static U __thiscall rc_there(void *self, U *to) { h6_note<0x72f060>((U)(uintptr_t)self), *to = ic_p(0x1c000); return dev_next() % 5; }
static U __thiscall rc_end_kind(void *self) { h6_note<0x5000030>((U)(uintptr_t)self); return dev_next() % 9 == 0 ? 6 + dev_next() % 3 * 1000 : dev_next() % 6; }
static void rc_ends(Rng &r) {
    U *const a = arena<U>(0x60);
    a[0] = ic_p(ic_part_at(r.range(0, 5))), a[1] = r.range(0, 9) ? ic_p(0x1f00) : 0, a[2] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0xa4) = (U)r.range(0, 1);
        arena<uint8_t>(ic_part_at(k))[0xd0] = (uint8_t)r.range(0, 2), arena<uint8_t>(ic_part_at(k))[0xd1] = (uint8_t)r.range(0, 2);
    }
    for (int k = 0; k < 6; k++) arena<uint8_t>(IC_OBJECTS + k * 0x800)[0x8b] = (uint8_t)r.range(0, 3);
    for (U i = 0; i < 5; i++) *arena<U>(0x1c000 + i * 4) = ic_p(IC_OBJECTS + (U)r.range(0, 5) * 0x800);
}
// files and folders
static void __thiscall rc_file(void *self, U *file, U **name) { h6_note<0x496610>((U)(uintptr_t)self), nb_note(0x496610, *name); for (int i = 0; i < 13; i++) file[i] = dev_next(); }
template <U AT> static U __thiscall rc_found(U *ref, U **name, const U *file, U one) { nb_note(AT, *name), dev_note(AT, file[0]), dev_note(AT, file[12]), dev_note(AT, one), ref[2] = dev_next(); return dev_next(); }
static const char *__cdecl rc_folder() { dev_note(0xc03a80, 1); return dev_next() % 5 ? (const char *)arena<char>(0x1c000) : nullptr; }
static void __thiscall rc_looked_in(void *self, U **path, U first) { h6_note<0x4a49b0>((U)(uintptr_t)self, first), nb_note(0x4a49b0, *path); }
static U __stdcall rc_library(const char *name) { ra_letters(0xf260d0, name); return dev_next() % 5 ? dev_next() | 1 : 0; }
static U __stdcall rc_function(U library, const char *name) { dev_note(0xf260d4, library), ra_letters(0xf260d4, name); return dev_next(); }
static void __cdecl rc_control(U a, U b) {   // (and what the functions are then: not among the few words compared)
    dev_note(0xdde54d, a), dev_note(0xdde54d, b);
    for (U at = 0x1106de0; at <= 0x1106e38; at += 4) dev_note(at, *(U *)(uintptr_t)at), *(U *)(uintptr_t)at = 0xcdcdcdcd;
}
// a saved kind of thing
static U __thiscall rc_class(const U *self) { dev_note(0x1c1, h6_at((void *)self)); return self[2]; }
static void __thiscall rc_gives(void *self, const U *field) { h6_note<0x8087e0>((U)(uintptr_t)self), dev_note(0x8087e0, field ? field[0] : 0); }
static U __thiscall rc_kind(void *, U a, U b) { dev_note(0xbeca40, a), dev_note(0xbeca40, b); return dev_next(); }
static void __thiscall rc_kind_gone(void *) { dev_note(0xbec5e0, 1); }
static void rc_way_point(Rng &r) {
    nt_handles();
    static void *table[4] = {nullptr, (void *)rc_class, nullptr, nullptr};
    for (U at : {0x1c400u, 0x1c480u}) {
        *arena<U>(at) = (U)(uintptr_t)table, *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0), *arena<U>(at + 8) = r.range(0, 5) ? ic_p(IC_CLASSES + (U)r.range(0, 7) * 0x20) : 0;
    }
    *(U *)0x13068f4 = ic_p(0x1c400), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x1c480) : 0, arena<U>(0x60)[1] = r.next();
}
static void rc_design(Rng &r) {
    rc_noise(r, 0x1c000, 0x1d000);
    for (U at = 0x148; at <= 0x20c; at += 4) ic_self(at) = rb_maybe(r);
    for (U at : {0x148u, 0x14cu}) ic_self(at) = ic_p(ic_part_at(r.range(0, 5)));
    for (U at : {0x5b8u, 0x5bcu, 0x5c0u, 0x5c8u, 0x5ccu, 0x5d0u, 0x5d8u, 0x614u, 0x65cu, 0x740u}) ic_self(at) = rb_maybe(r);
    if (r.range(0, 1)) ic_self(0x7f8) = ~0u;
    *(U *)0x1106cf8 = r.next(), *(U *)0x1103b6c = ic_p(0x1c000), *(U *)0x1103c58 = r.range(0, 2) ? ic_p(0x1c100) : 0, *(U *)0x12f4fe4 = r.next(), *(U *)0x12f4fe0 = r.next(), *(U *)0x13ce668 = r.next(), *(U *)0x1313c88 = ic_p(0x1c900);
    *(U *)0x1342708 = r.range(0, 5) ? ic_p(0x1ca00) : 0, *arena<U>(0x1ca00) = r.range(0, 5) ? ic_p(0x1cb00) : 0, *arena<uint8_t>(0x1cba4) = (uint8_t)(r.range(0, 4) != 0), *(U *)0x12f4618 = ic_p(0x1cc00), *arena<U>(0x1cc04) = r.range(0, 1) ? (U)r.range(998, 1001) : r.next() >> r.range(0, 31);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        auto texts = [](Stubs more) {
            more.insert(more.end(), {{0xbcdfc0, (void *)nd_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty},
                {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}, {0xbd01c0, (void *)nc_copied}, {0xbce970, (void *)nc_compared}, {0x453630, (void *)nb_named_as_now}, {0x403be0, (void *)ra_with_letters}});
            return more;
        };
        const Stubs names = texts({{0x4751e0, (void *)rc_any}, {0xcd23a0, (void *)rc_put_for}, IC_T(412ef0, U, U)});
        const Stubs folders = texts({IC_T(be79b0, U, U), {0xc03a80, (void *)rc_folder}, {0x4a49b0, (void *)rc_looked_in}});
        const Stubs lines = texts({{0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)rc_file}, IC_T(bd14e0, U), {0xbd99e0, (void *)nk_nothing_gone}, {0x4a1800, (void *)&nc_maybe<0x4a1800>}, {0x4a1840, (void *)&nc_maybe<0x4a1840>},
            {0x4a1880, (void *)&nc_maybe<0x4a1880>}, {0x4a18b0, (void *)&nc_maybe<0x4a18b0>}, IC_T(bb5130), IC_T(bb4280), IC_T(bb5160), IC_T(bb5190), {0xbb3e70, (void *)&rb_below<0xbb3e70, 3>}, {0x4a1df0, (void *)&rc_found<0x4a1df0>},
            {0x4a2090, (void *)&rc_found<0x4a2090>}, {0x4a2db0, (void *)&rc_found<0x4a2db0>}, {0x4a25d0, (void *)&rc_found<0x4a25d0>}, {0x4a2b10, (void *)&rc_found<0x4a2b10>}, {0x4a2330, (void *)&rc_found<0x4a2330>},
            {0x4a2870, (void *)&rc_found<0x4a2870>}, {0x4a3050, (void *)&rc_found<0x4a3050>}, {0x4a32f0, (void *)&rc_found<0x4a32f0>}});
        const Stubs told = {IC_T(a12cf0, U), IC_T(a13070), IC_T(ad78f0, U), IC_T(52fa60), {0x59acc0, (void *)&rb_one<0x59acc0>}, IC_T(59c270, U, U), IC_T(82fc00, U), IC_T(40f730), IC_T(5f7b70)};
        const Stubs shown = {IC_T(880f60), IC_T(8826f0, U), IC_T(83f800, U, U), IC_T(6455c0, U), {0x532a80, (void *)&ne_put<0x532a80>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}};
        const Stubs squares = {{0x40a090, (void *)&ic_single<0x40a090>}, IC_T(800860), {0x727bb0, (void *)&rc_pictures<0x727bb0>}, {0x727cc0, (void *)&rc_pictures<0x727cc0>}, {0x727d30, (void *)rc_picture},
            {0x727de0, (void *)&rc_middles<0x727de0>}, {0x727ea0, (void *)&rc_middles<0x727ea0>}};
        const Stubs drawn = {{0xbcdfc0, (void *)nd_alloc}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0x8534a0, (void *)rc_plain}, {0x85b290, (void *)rc_pictured}, {0xcc1a20, (void *)rc_known}, {0xcc1c60, (void *)rc_frames}, IC_T(ce1390),
            {0xcc1f30, (void *)rc_picture_made}, IC_T(cd6480), IC_T(cc2090), IC_T(ccbbf0), IC_T(ccc250)};
#define RC_J(at) {0x##at, (void *)&rc_joins<0x##at>}
        const Stubs joins = {{0x72f060, (void *)rc_there}, RC_J(71d0a0), RC_J(71d0f0), RC_J(71d140), RC_J(71d190), RC_J(71d1e0), RC_J(71d250), RC_J(71d520), RC_J(71d590), RC_J(71d2c0), RC_J(71d670), RC_J(71d600), RC_J(71ea30), RC_J(71ea70),
            RC_J(71eae0), RC_J(71cfa0), RC_J(71eb50), RC_J(71ebc0), {0x71d330, (void *)&rc_joins_so<0x71d330>}, {0x71d3d0, (void *)&rc_joins_so<0x71d3d0>}, {0x71d480, (void *)&rc_joins_so<0x71d480>}};
#undef RC_J
#define RC_P(at) {0x##at, (void *)&nc_same<0x##at>}
        const Stubs made = {{0xbcdfc0, (void *)rc_room}, RC_P(9680e0), RC_P(974060), RC_P(9685d0), RC_P(968570), RC_P(96c470), RC_P(97ad80), RC_P(97ab70), RC_P(970c60), RC_P(969b40), RC_P(969af0), RC_P(968de0), RC_P(968d90)};
#undef RC_P
        const Stubs saved = {{0xbcdfc0, (void *)rc_room}, IC_T(7e4ce0, U, U), IC_T(7e50e0), {0x805750, (void *)ra_no_handle}, {0xbeca40, (void *)rc_kind}, IC_T(becc10, U), {0xbec5e0, (void *)rc_kind_gone}, IC_T(8088c0, U, U, U, U), {0x8087e0, (void *)rc_gives}};
        const Stubs ends = {{0xbcdfc0, (void *)rc_room}, {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(5b56c0, U), IC_T(44a690, U), IC_T(4f6200, U), IC_T(59c9d0, U), IC_T(59da80, U), IC_T(59ab70, U), IC_T(8450f0, U), IC_T(827790), IC_T(5a0000), IC_T(4f1df0),
            IC_T(afd100, U), IC_T(8e4070), IC_T(6377d0, U, U), IC_T(6af760), IC_T(4b85c0), IC_T(440f50), IC_T(440ed0), IC_T(cd2b50), IC_T(6b0150), IC_T(6b0ea0)};
        static const std::vector<NcCase> cases = {
            {{0x6c4b30, NONE, true, 2, {}, names, {}, [](Rng &r) { ra_empty(r), arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = r.range(0, 7) ? (U)r.range(0, 4) : r.next(); }, 'w'}, 'f', {}},
            {{0xb3a1a0, NONE, true, 1, {}, names, {}, [](Rng &r) {
                ra_empty(r), rc_noise(r, 0x1c000, 0x1c200), arena<U>(0x60)[0] = ic_p(0x1f00), *(U *)0x1106d24 = (U)r.range(1, 6), *(U *)0x1106d38 = ic_p(0x1c100);
                for (U at = 0x1c000; at < 0x1c200; at += 4) if (r.range(0, 3) == 0) *arena<U>(at) = 0;
            }, 'w'}, 't', {0x1106d24, 0x1106d38}},
            {{0x7cd6e0, NONE, true, 1, {}, names, {}, [](Rng &r) {
                ra_empty(r), ra_text(r, 0x1c800), ra_text(r, 0x1c900), ra_linked(r, 0x3c8);
                arena<U>(0x60)[0] = ic_p(0x1c800), ic_self(0x1b0) = r.range(0, 4) ? ic_p(0x1c900) : ic_p(0x1c800), *arena<U>(0x1c800) = (U)r.range(2, 4), *arena<U>(0x1c900) = (U)r.range(1, 3);
                ic_self(0x200) = r.range(0, 2) ? ic_p(0x1c000) : 0, *arena<U>(0x1c008) = r.range(0, 3) ? r.next() : 0, *(U *)0x1103a88 = r.next();
                if (r.range(0, 3) == 0) ic_self(0x3c8 + 4 * (U)r.range(0, 1)) = 0;
                if (r.range(0, 3) == 0) *arena<U>(r.range(0, 1) ? 0x1c304 : 0x1c308) = r.next();
            }, 'v'}, 't', {0x1103a88}},
            {{0x4aa3e0, 0x1310f90, true, 0, {ic_kept(0x1ec), ic_kept(0x1d0)}, {}, {}, {}, 'w'}, 't', {}},
            {{0xa12ee0, 0x1342680, true, 1, {ic_kept(0x124), ic_kept(0x140)}, told, {}, [](Rng &r) { rc_chain(r, 0x124), rc_chain(r, 0x140), arena<U>(0x60)[0] = r.next(); }, 'v'}, 't', {}},
            {{0xa131c0, 0x1342680, true, 0, {ic_kept(0x124), ic_kept(0x140)}, told, {}, [](Rng &r) { rc_chain(r, 0x124), rc_chain(r, 0x140); }, 'v'}, 't', {}},
            {{0xad86a0, 0x13ce450, true, 0, {ic_kept(0x60), ic_kept(0x7c), ic_kept(0x98), ic_kept(0xb4)}, told, {}, {}, 'v'}, 't', {}},
            {{0x5a7fa0, 0x12f54e0, true, 0, {ic_kept(0x364)}, told, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x6f4) = r.range(0, 1) * r.next(); }, 'v'}, 't', {}},
            {{0x558da0, 0x130bbec, true, 0, {ic_kept(4), ic_handle(0x54)}, {}, {}, [](Rng &r) {
                rc_same_ids(0x130bbec, {0x1306444});
                for (int k = 0; k < 6; k++) ic_part(k, 0x44) = ic_p(0x1c000), *arena<U>(0x1c000) = (U)r.range(0, 2), *arena<U>(0x1c008) = (U)r.range(0, 2);
            }, 'v'}, 't', {0x1306444}},
            {{0x825bd0, 0x130bbec, true, 0, {ic_handle(0x120), ic_handle(0x134)}, told, {}, [](Rng &r) { rc_same_ids(0x130bbec, {0x130b5c8}); for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, true); }, 'v'}, 't', {0x130b5c8}},
            {{0x663cf0, 0x1310f90, true, 1, {ic_kept(0x18)}, shown, {}, [](Rng &r) { nt_handles(), arena<U>(0x60)[0] = rb_maybe(r), ic_self(0x4c) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0xfffffffc) = r.next(); }, 'v'}, 't', {}},
            {{0x72a4d0, NONE, true, 4, {}, squares, {{0, 0x2c, (void *)&rc_corners<0x500002c>}, {0, 0x30, (void *)&rc_corners<0x5000030>}}, rc_square, 'v'}, 't', {}},
            {{0xccce30, NONE, true, 0, {}, drawn, {IC_V(0, 0xb8, U, U), IC_V(0, 0xac, U, U)}, rc_drawn, 'v'}, 'f', {0x13d0db8, 0x1310e60, 0x130bab0, 0x130bb88, 0x130bba4}},
            {{0x7227f0, 0x13063a0, false, 3, {}, joins, {{0, 0x30, (void *)rc_end_kind}}, [](Rng &r) { rc_ends(r), ra_ids(r, {0x130638c}); }, 'w'}, 't', {0x130638c}},
            {{0x4a3820, NONE, true, 0, {}, lines, {}, [](Rng &r) {
                ra_empty(r), ra_text(r, 0x1c800), ra_text(r, 0x1c900), rc_noise(r, 0x1c000, 0x1c100), ic_self(0xb4) = ic_p(0x1c800), ic_self(0xb8) = ic_p(0x1c900), ic_self(0xbc) = r.range(0, 9) ? (U)r.range(0, 10) : r.next();
                for (U at : {0xe4u, 0x11cu, 0x154u, 0x18cu, 0x1a8u}) ic_self(at) = r.range(0, 3) ? ic_p(0x1c000 + (at & 0xfc)) : 0;
                for (U at = 0x1c000; at < 0x1c100; at += 4) if (r.range(0, 3) == 0) *arena<U>(at) = 0;
            }, 'b'}, 't', {}},
            {{0x4a5a40, NONE, true, 0, {}, folders, {}, [](Rng &r) { ra_empty(r); for (int i = 0; i < 6; i++) arena<char>(0x1c000)[i] = i < 5 ? (char)('a' + r.range(0, 25)) : 0; }, 'w'}, 't', {}},
            {{0x45df00, NONE, true, 0, {}, {{0xdde54d, (void *)rc_control}}, {}, [](Rng &r) {
                for (U at = 0x1106de0; at <= 0x1106e38; at += 4) *(U *)(uintptr_t)at = 0xcdcdcdcd;
                ic_self(0x888) = r.range(0, 7) ? 0 : r.next(), *(U *)0x10f2f6c = r.next(), *(U *)0xf260d0 = (U)(uintptr_t)rc_library, *(U *)0xf260d4 = (U)(uintptr_t)rc_function;
            }, 'v'}, 't', {0x10f2f6c, 0xf260d0, 0xf260d4}},
            {{0x970650, NONE, true, 1, {}, made, {}, [](Rng &r) { arena<U>(0x60)[0] = r.range(0, 15) ? (U)r.range(0, 13) : r.next(); }, 'w'}, 'O', {}},
            {{0x4bb990, NONE, true, 5, {}, {IC_T(4bb920, U, U)}, {}, [](Rng &r) { rc_noise(r, 0x1c000, 0x1c200); for (int i = 0; i < 5; i++) arena<U>(0x60)[i] = i == 1 || i == 2 ? ic_p(0x1c000 + i * 0x80) : r.next(); }, 'v'}, 't', {}},
            {{0x7753d0, 0x130ac18, true, 2, {}, saved, {}, rc_way_point, 'w'}, 't', {0x13068f4}},
            {{0x4f78f0, NONE, true, 0, {}, ends, {IC_V(0, 0, U), IC_V(0, 4, U)}, rc_design, 'v'}, 't', {0x1106cf8, 0x1103b6c, 0x1103c58, 0x12f4fe4, 0x12f4fe0, 0x13ce668, 0x1313c88, 0x1342708, 0x12f4618}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
