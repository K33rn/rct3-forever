// Functions in several nearly equal versions, the ninth lot (forever/src/rewrite/near_twins_i.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT, class... A> static U __thiscall ni_part(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return ic_p(ic_part_at(dev_next() % 6)); }   // (never none)
template <U AT, class... A> static U *__thiscall ni_text_of(void *self, U *to, A... a) {   // a text of its own, given or kept, or one of those there are
    h6_note<AT>((U)(uintptr_t)self, (U)a...);
    if (dev_next() % 3) return nb_given(to);
    U *const t = arena<U>(0x1c800 + dev_next() % 4 * 0x40);
    ++t[0], *to = (U)(uintptr_t)t;
    return to;
}
static U *__thiscall ni_text(U *self, U from) { dev_note(0xbcf850, from), self[0] = 1 + dev_next() % 2, self[1] = 3, self[3] = dev_next(); return self; }
static U __fastcall ni_no_text(U how) { dev_note(0xbd0490, how & 0xff); ++*arena<U>(0x1c800); return ic_p(0x1c800); }
static void ni_texts(Rng &r) {
    for (int k = 0; k < 4; k++) { U *const t = arena<U>(0x1c800 + k * 0x40); t[0] = (U)r.range(1, 3), t[1] = 2, t[3] = ic_p(0x1c820 + k * 0x40); }
}
// two people and the land between
static void __thiscall ni_square(void *self, U x, U z, uint8_t *column, uint8_t *row) { h6_note<0x8bcc90>((U)(uintptr_t)self, x, z), *column = (uint8_t)(dev_next() % 8), *row = (uint8_t)(dev_next() % 8); }
static float __thiscall ni_depth(void *self, U column, U row) { h6_note<0x492ed0>((U)(uintptr_t)self, column, row); return dev_next() % 3 ? -1.5f : dev_next() % 2 ? 0.0f : 2.0f; }
template <U AT, U N> static U __thiscall ni_mostly(void *self, U a, U b) { h6_note<AT>((U)(uintptr_t)self, a, b); return (dev_next() & ~0xffu) | (dev_next() % N ? 1 + dev_next() % 3 : 0); }
static U __cdecl ni_squares() { dev_note(0x494470, 1); return ic_p(0x1d000); }
static U __thiscall ni_land(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), *(U *)0x1311650 = (U)(uintptr_t)self; return dev_next(); }
template <U AT> static U __thiscall ni_itself(void *self) { h6_note<AT>((U)(uintptr_t)self); return (U)(uintptr_t)self; }
static U __thiscall ni_holder(void *self) { h6_note<0xb44da0>((U)(uintptr_t)self); const U k = dev_next() % 12; return k == 0 ? ic_p(IC_OBJECTS) : k < 5 ? 0 : ic_p(0x7000 + k % 3 * 0x20); }
static U __thiscall ni_rarely(void *self) { h6_note<0xb12ad0>((U)(uintptr_t)self); return dev_next() % 8 == 0; }
static U __thiscall ni_kind(void *self) { h6_note<0xb44ef0>((U)(uintptr_t)self); *arena<U>(0x1d304) = dev_next() % 4 ? dev_next() : 0; return ic_p(0x1d300); }
static U __thiscall ni_kinds(void *self) { h6_note<0xb36e30>((U)(uintptr_t)self); return ic_p(0x1d320 + ((U)(uintptr_t)self >> 11 & 1) * 0x20); }
static U __thiscall ni_same_text(U **one, U **other) { dev_note(0xbce9d0, (*one)[3]), dev_note(0xbce9d0, (*other)[3]); return dev_next() % 4; }
static void ni_people(Rng &r, U who) {
    ni_texts(r);
    U *const squares = arena<U>(0x1d000);
    squares[2] = 8, squares[4] = ic_p(0x1d100), squares[12] = ic_p(0x1d200);
    for (int i = 0; i < 64; i++) {
        arena<uint16_t>(0x1d100)[i] = (uint16_t)(r.range(0, 1) ? r.next() : r.next() | 0x680), arena<float>(0x1d200)[i] = (float)r.range(-3, 1);
    }
    *(U *)0x12f468c = r.range(0, 1) ? ic_p(0x1d000) : 0, *(U *)0x1311650 = r.range(0, 1) ? ic_p(ic_part_at(5)) : 0;
    for (int k = 0; k < 6; k++) {
        for (U at : {0x30u, 0x34u, 0x38u}) *(float *)&ic_part(k, at) = nt_real(r) * 0.3f;
        ic_part(k, 0x2c) = r.next(), ic_part(k, 0xfc) = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0);
    }
    for (U k = 0; k < 2; k++) {
        *arena<U>(0x1d320 + k * 0x20) = (U)r.range(-1, 3), *arena<U>(0x1d324 + k * 0x20) = ic_p(0x1d380 + k * 0x20);
        for (U i = 0; i < 4; i++) *arena<U>(0x1d380 + k * 0x20 + i * 4) = r.range(0, 3) ? r.next() : 0;
    }
    ic_self(4) = r.next(), ic_self(8) = ic_p(ic_part_at(4)), ic_self(who) = ic_p(ic_part_at(r.range(0, 5))), arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 5)));
}
// what stations are shown as
static U *__fastcall ni_with(U *to, U with, U **text) { dev_note(0x403ce0, with), nb_note(0x403ce0, *text), *to = nb_text(); return to; }
static void __fastcall ni_after(U **to, U **text) { nb_note(0x468450, *to), dev_note(0x468450, (*text)[3]); }
static U *__thiscall ni_model(void *self, U *to, U **text) { h6_note<0x5ab230>((U)(uintptr_t)self), dev_note(0x5ab230, (*text)[3]), to[0] = dev_next(), to[2] = ic_p(0x1d700); return to; }
static U __thiscall ni_shown(U *self, U a, U b, U c) { h6_note<0x56bf80>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(0x7400), *(float *)(self + 0x1b) = ne_real(dev_next()); return (U)(uintptr_t)self; }
static U __thiscall ni_set_up(void *self, U *model, U ride, U of, U kind, U i, U a, U b) { h6_note<0x56dc80>((U)(uintptr_t)self, model[0], ride, of, kind, i, a, b); return dev_next(); }
static void __thiscall ni_model_gone(U *model) { dev_note(0xbd1880, model[0]); }
static void ni_stations(Rng &r, U count) {
    nt_handles(), ni_texts(r);
    for (int k = 0; k < 6; k++) ic_part(k, 0x6f4) = ic_p(0x1d600 + (U)r.range(0, 1) * 0x20);
    const bool none = r.range(0, 3) == 0;
    for (U k = 0; k < 2; k++) *arena<U>(0x1d610 + k * 0x20) = none || (k && r.range(0, 3) == 0) ? 0 : r.next();
    *arena<U>(0x1d728) = r.next();
    ic_self(count) = (U)(r.range(0, 7) ? -r.range(0, 1) : 1), ic_self(count + 0x40) = (U)r.range(-1, 3), ic_self(count - 4) = ic_p(0x1d800), ic_self(count + 0x3c) = ic_p(0x1d900);
    for (U i = 0; i < 15; i++) *arena<float>(0x1d900 + i * 4) = nt_real(r);
}
// a sign
static void ni_box(U *window) { float *const b = (float *)(window + 0x1f); for (int i = 0; i < 2; i++) b[i] = ne_real(dev_next()), b[i + 2] = b[i] + (float)(dev_next() >> 8) * 3e-6f; }
template <U AT, class... A> static U __thiscall ni_sign(U *self, U none, U **text, A... a) { h6_note<AT>((U)(uintptr_t)self, none, (U)a...), nb_note(AT, *text), ni_box(self); return (U)(uintptr_t)self; }
static U *__thiscall ni_joined(U *to, U **start, U window, U name) { h6_note<0x6a39d0>(0, window, name), dev_note(0x6a39d0, (*start)[3]); return nb_given(to); }
static const float *__thiscall ni_origin(void *self, float *room) {
    h6_note<0x6ad560>((U)(uintptr_t)self);
    float *const to = dev_next() & 1 ? room : arena<float>(0x1d780);
    for (int i = 0; i < 4; i++) to[i] = ne_real(dev_next());
    return to;
}
static void __thiscall ni_put(void *self, U how, U on, const U *box) { h6_note<0x6b1640>((U)(uintptr_t)self, how, on, box[0], box[1], box[2], box[3]); }
static void ni_window(Rng &r) {
    for (int k = 0; k < 6; k++) {
        float *const b = (float *)&ic_part(k, 0x7c);
        for (int i = 0; i < 2; i++) b[i] = nt_real(r), b[i + 2] = b[i] + (float)(r.next() >> 8) * (k == 5 ? 2e-5f : 3e-6f), b[i + 4] = nt_real(r) * (r.range(0, 1) ? 1.0f : 0.2f);
    }
    *(U *)0x12f83f0 = ic_p(ic_part_at(5)), ic_self(0x20) = r.range(0, 9) ? 0 : r.next(), arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 4)));
    *(float *)&ic_self(0x1c) = r.range(0, 7) ? nt_real(r) * 0.05f : 0.0f;
}
// lines of a table
static const float *__thiscall ni_size(void *self, float *room) { h6_note<0x20>((U)(uintptr_t)self); float *const to = dev_next() & 1 ? room : arena<float>(0x1d780); to[0] = ne_real(dev_next()), to[1] = ne_real(dev_next()); return to; }
static void __thiscall ni_sized(void *self, const U *box) { h6_note<0x6afaf0>((U)(uintptr_t)self, box[0], box[1], box[2], box[3]); }
template <U AT> static void __thiscall ni_told(void *self, U **text) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, *text); }
static void __thiscall ni_book(void *self, U a) { h6_note<0x6e9d70>((U)(uintptr_t)self, a), *(U *)0x13060b8 = ic_p(ic_part_at(1)); }
static void ni_lines(Rng &r, U lines) {
    ni_texts(r);
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0x114) = ic_p(0x1c800 + (U)r.range(0, 3) * 0x40), ic_part(k, 0x54) = r.range(0, 1) ? r.next() : r.next() & ~0xff00u;
        for (U at : {0x7cu, 0x80u}) *(float *)&ic_part(k, at) = nt_real(r);
    }
    for (U i = 0; i < 3 * 0x14; i++) *arena<U>(0x1d000 + i * 4) = i % 20 == 19 && r.range(0, 3) == 0 ? 0 : ic_p(ic_part_at(r.range(0, 5)));
    ic_self(0xec) = r.range(0, 7) ? ic_p(ic_part_at(r.range(0, 5))) : 0, ic_self(lines) = ic_p(0x1d000), ic_self(lines + 4) = (U)r.range(-1, 3);
    *(U *)0x13060b8 = r.range(0, 1) ? ic_p(ic_part_at(1)) : 0, *(U *)0x1305e20 = r.next();
}
// pieces of track: things 0-2, each placed by one of 3-5 and after another or none
static void ni_refer(Rng &r, U at, int low, int high, bool none) {   // a reference to one of those
    const int k = r.range(low, high);
    const bool there = !none || r.range(0, 3);
    *arena<U>(at) = ic_p(IC_HANDLES + (there ? k : 6 + r.range(0, 3)) * 0x10), *arena<U>(at + 0x10) = there ? ic_p(ic_part_at(k)) : 0, *arena<U>(at + 0x14) = (U)r.range(0, 1) * 0x101;
}
template <U AT, class... A> static U __thiscall ni_piece(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return ic_p(ic_part_at(dev_next() % 3)); }
static void ni_track(Rng &r) {
    nt_handles();
    *(U *)0x130b5c8 = *(U *)0x12f54e0 = *(U *)0x12f5608;
    for (int k = 0; k < 3; k++) ni_refer(r, ic_part_at(k) + 0x98, 3, 5, false), ni_refer(r, ic_part_at(k) + 0x15c, 0, 2, true), ni_refer(r, ic_part_at(k) + 0x364, 0, 2, false);
    for (int k = 3; k < 6; k++) { for (U at : {0xa0u, 0xa4u, 0xa8u}) ic_part(k, at) = (U)r.range(0, 1); ic_part(k, 0xac) = (U)r.range(0, 5); }
    ni_refer(r, IC_SELF + 0x104, 0, 2, true);
    for (U at = 0x11c; at < 0x144; at += 4) ic_self(at) = r.next();
}
// files
static uint8_t ni_answer(U at, void *self, U of) { h6_note<4>((U)(uintptr_t)self, at); return dev_next() % of != 0; }
static U __thiscall ni_there_is(void *self) { return (dev_next() & ~0xffu) | (ni_answer(4, self, 3) && *arena<U>(0x2c) < 0x18000); }
static U __thiscall ni_folder(void *self) { return (dev_next() & ~0xffu) | !ni_answer(0x10, self, 4); }
static U *__fastcall ni_folder_of(U *to) { dev_note(0xa52ac0, 1); return nb_given(to); }
static U *__fastcall ni_kind_of(U *to, U kind) { dev_note(0xa52740, kind); return nb_given(to); }
static void __thiscall ni_look(U *self, U **pattern, U **path) { nb_note(0xbe5570, *pattern), nb_note(0xbe5570, *path), self[1] = ic_p(0x1d000); }
static U *__thiscall ni_file(U *self, U *to) { dev_note(0x4042d0, self[1]); return nb_given(to); }
static U *__thiscall ni_cut(U **text, U *to, U from, U count) { nb_note(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, count); return nb_given(to); }
static U *__thiscall ni_wide(U *to, U **from) { nb_note(0xbcfef0, *from), *to = nb_text(); return to; }
static U __thiscall ni_row(void *self, U a, U b, U *text, U of) { h6_note<0xa56cc0>((U)(uintptr_t)self, a, b, of), nb_note(0xa56cc0, text), --text[0]; return dev_next(); }
static void __thiscall ni_listed(void *self, U *text) { h6_note<0xa53de0>((U)(uintptr_t)self), nb_note(0xa53de0, text), --text[0]; }
static void __thiscall ni_looked(U *self) { dev_note(0xbe47b0, self[1]); }
static void *__cdecl ni_some(U size) { dev_note(0xbcdfc0, size); return size == 0x118 && dev_next() % 4 == 0 ? nullptr : nd_alloc(size); }
static void ni_files(Rng &r) {
    *arena<U>(0x1d000) = ic_p(0x1d040);
    U *const table = arena<U>(0x1d040);
    table[1] = (U)(uintptr_t)ni_there_is, table[2] = (U)(uintptr_t)&h6tv<8>, table[4] = (U)(uintptr_t)ni_folder;
    ic_self(0x1d4) = arena<U>(0x60)[0] = r.next(), ic_self(0xe0) = ic_p(0x1d100), ic_self(0xf8) = r.next(), ic_self(0x100) = r.range(0, 2) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    *arena<U>(0x1d100) = r.range(0, 3) ? r.next() | 1 : 0, *arena<U>(0x1d108) = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        const std::vector<std::pair<uint32_t, void *>> texts = {{0xbcdfc0, (void *)nd_alloc}, {0xbcf850, (void *)ni_text}, {0xbd0490, (void *)ni_no_text}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}};
        auto with_texts = [&](std::vector<std::pair<uint32_t, void *>> v) { v.insert(v.end(), texts.begin(), texts.end()); return v; };
        const auto people = with_texts({{0x491140, (void *)&ic_single<0x491140>}, {0xb9aae0, (void *)&ic_small<0xb9aae0, 2, U>}, {0x8bcc90, (void *)ni_square}, {0x494470, (void *)ni_squares}, {0x494920, (void *)&ni_mostly<0x494920, 8>},
            {0x4948d0, (void *)&ic_small<0x4948d0, 2, U, U>}, {0x492ed0, (void *)ni_depth}, {0x492730, (void *)&ni_mostly<0x492730, 8>}, {0x8d63a0, (void *)ni_land}, IC_T(800860), IC_T(8d41b0, U, U), {0xb448b0, (void *)&ni_itself<0xb448b0>},
            {0xb44da0, (void *)ni_holder}, {0xb12ad0, (void *)ni_rarely}, {0xb44ef0, (void *)ni_kind}, {0xb36e30, (void *)ni_kinds}, {0xbce9d0, (void *)ni_same_text}, {0xb13700, (void *)&ni_mostly<0xb13700, 3>}});
        const auto stations = with_texts({IC_T(5aec30, U), {0x5d48d0, (void *)&ni_part<0x5d48d0>}, {0x5d4870, (void *)&ni_part<0x5d4870>}, {0x59acc0, (void *)&ni_part<0x59acc0>}, {0x403ce0, (void *)ni_with}, {0x468450, (void *)ni_after},
            {0x5ab230, (void *)ni_model}, {0x56bf80, (void *)ni_shown}, {0x56dc80, (void *)ni_set_up}, IC_T(563420, U, U), IC_T(55f4f0, U), {0xbd1880, (void *)ni_model_gone}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone},
            {0x510800, (void *)&ne_put<0x510800>}});
        const auto signs = with_texts({{0x6a39d0, (void *)ni_joined}, {0x63d4e0, (void *)&ni_sign<0x63d4e0, U, U, U>}, {0x65c1a0, (void *)&ni_sign<0x65c1a0, U, U>}, {0x6ad560, (void *)ni_origin}, {0x6b1640, (void *)ni_put}, IC_T(6a1e20)});
        const auto lines = with_texts({IC_T(6b0230, U, U), {0x6afaf0, (void *)ni_sized}, {0x67b4f0, (void *)&ni_told<0x67b4f0>}, {0x6ae070, (void *)&ni_told<0x6ae070>}, IC_T(67a8c0, U), IC_T(67a8a0, U), IC_T(67a7a0, U), IC_T(67b3c0, U, U),
            {0x6e9d70, (void *)ni_book}, {0x6e9a40, (void *)&ni_part<0x6e9a40, U, U, U>}, {0x6c8180, (void *)&ni_part<0x6c8180, U, U>}});
        const std::vector<IcSlot> shown = {{0, 0x3c, (void *)&ni_text_of<0x3c>}, IC_V(0, 0x34, U), IC_V(0, 0x20, U), IC_V(0, 0x24, U)}, sides = {IC_V(SELF, 0x18), IC_V(SELF, 0x14), IC_V(0, 4)},
            items = {{0, 0x20, (void *)ni_size}, {0, 0x24, (void *)&h6tb<0x24>}, {0, 0x28, (void *)&ni_text_of<0x28>}, {0, 0x2c, (void *)&ic_small<0x2c, 4>}, {0, 0x30, (void *)&ni_text_of<0x30, U>}, {0, 0x40, (void *)&ic_small<0x40, 3>},
                {0, 0x44, (void *)&ni_text_of<0x44>}};
        const std::vector<std::pair<uint32_t, void *>> pieces = {{0x5316a0, (void *)&ni_piece<0x5316a0, U>}, {0x59b030, (void *)&ni_piece<0x59b030>}, {0x5d4fd0, (void *)&ni_piece<0x5d4fd0>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone},
                {0x4e6410, (void *)&ne_put<0x4e6410>}, IC_T(8055c0, U), IC_T(5ec260), IC_T(5f21a0, U), IC_T(4d29d0)},
            files = {{0xbcdfc0, (void *)ni_some}, {0xbcf850, (void *)nb_text_from}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(a55e00), {0xa52ac0, (void *)ni_folder_of}, {0xa52740, (void *)ni_kind_of},
                {0x403bb0, (void *)nc_with_text}, {0xbd01c0, (void *)nc_copied}, {0xbe5570, (void *)ni_look}, {0x4042d0, (void *)ni_file}, {0xbd0e90, (void *)ni_cut}, {0xbcfef0, (void *)ni_wide}, {0xa56cc0, (void *)ni_row}, {0xa53de0, (void *)ni_listed},
                {0xbe47b0, (void *)ni_looked}, IC_T(6b0230, U, U)};
        const std::vector<IcSlot> track = {{SELF, 0x68, (void *)&ni_piece<0x68>}};
        static const std::vector<NcCase> cases = {
            {{0x5ed1f0, 0x12f5608, true, 0, {}, pieces, track, ni_track, 'v'}, 't', {0x130b5c8, 0x12f54e0}},
            {{0x4ea9c0, 0x12f5608, true, 0, {}, pieces, track, ni_track, 'v'}, 't', {0x130b5c8, 0x12f54e0}},
            {{0xa58310, NONE, true, 0, {}, files, {IC_V(SELF, 0xe4)}, ni_files, 'v'}, 't', {}},
            {{0xa53f00, NONE, true, 1, {}, files, {}, ni_files, 'v'}, 't', {}},
            {{0xb13f60, 0x13d0084, true, 1, {}, people, {IC_V(0xd4, 0xc, U, U)}, [](Rng &r) { ni_people(r, 4); }, 'v'}, 't', {0x12f468c, 0x1311650}},
            {{0xb130b0, 0x13d0084, true, 1, {}, people, {}, [](Rng &r) { ni_people(r, 8); }, 'v'}, 't', {0x12f468c, 0x1311650}},
            {{0x5defd0, NONE, true, 0, {}, stations, shown, [](Rng &r) { ni_stations(r, 0xf8); }, 'v'}, 't', {}},
            {{0x5deb00, NONE, true, 0, {}, stations, shown, [](Rng &r) { ni_stations(r, 0xf0); }, 'v'}, 't', {}},
            {{0x63db00, NONE, true, 1, {}, signs, sides, ni_window, 'v'}, 't', {0x12f83f0}},
            {{0x65cc40, NONE, true, 1, {}, signs, sides, ni_window, 'v'}, 't', {0x12f83f0}},
            {{0x6ed990, NONE, true, 0, {}, lines, items, [](Rng &r) { ni_lines(r, 0x104); }, 'v'}, 't', {0x13060b8, 0x1305e20}},
            {{0x6cca80, NONE, true, 0, {}, lines, items, [](Rng &r) { ni_lines(r, 0xe0); }, 'v'}, 't', {0x13060b8, 0x1305e20}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) { return nc_call(n, fn), Result{}; }};
            t1.iterations = 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
