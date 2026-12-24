// Functions in several nearly equal versions, the eighth lot (forever/src/rewrite/near_twins_h.cpp), on what the files before have.
#if EQUIV_PART == 1
struct NhStream { U w[13]; };
static void nh_path(U at, const char *path) { for (; *path; path++) dev_note(at, (uint8_t)*path); }
static int __cdecl nh_print(char *to, U format, U n) {
    dev_note(0xddcdb5, format), dev_note(0xddcdb5, n);
    const U left = dev_next();
    for (int i = 0; i < 6; i++) to[i] = (char)('a' + (left >> (i * 4) & 15));
    to[6] = (char)('0' + n), to[7] = 0;
    return 7;
}
static U *__thiscall nh_text(U *self, const char *from) { nh_path(0xbcfb10, from), self[0] = 1 + dev_next() % 2, self[1] = 7, self[3] = dev_next(); return self; }
static U __thiscall nh_is_file(U **text) { dev_note(0xbdac20, h6_at(*text)), dev_note(0xbdac20, (*text)[3]); return (dev_next() & ~0xffu) | (dev_next() % 3 ? 1 : 0); }
static NhStream *__thiscall nh_copied(NhStream *to, const NhStream *from) {
    const U was = from == (const NhStream *)0x1303cfc ? 1 : from->w[0];
    dev_note(0xbd9c10, was), to->w[0] = was ^ dev_next();
    return to;
}
static NhStream *__fastcall nh_opened(NhStream *to, const char *path, NhStream as) { nh_path(0xbdaa50, path), dev_note(0xbdaa50, as.w[0]), to->w[0] = dev_next(), ((U *)to)[13] = 0xf11e; return to; }
static void __thiscall nh_closed(NhStream *of) { dev_note(0xbd99e0, of->w[0]); }
template <U AT> static U __thiscall nh_made(void *self, const NhStream *from) { h6_note<AT>((U)(uintptr_t)self, from->w[0]); return (U)(uintptr_t)self; }
static void *__cdecl nh_alloc(U size) { dev_note(0xbcdfc0, size); return size == 0x58 && dev_next() % 5 == 0 ? nullptr : dev_take(size); }
static void *__cdecl nh_items(U size) {   // (with what was there before in it)
    dev_note(0xbcdfd0, size);
    U *const p = (U *)dev_take(size);
    for (U i = 0; i < size / 4; i++) p[i] = dev_next() | 1;
    return p;
}
#else
    {
        const std::vector<std::pair<uint32_t, void *>> files = {{0xddcdb5, (void *)nh_print}, {0xbcdfc0, (void *)nh_alloc}, {0xbcdfd0, (void *)nh_items}, {0xbcfb10, (void *)nh_text}, {0xbdac20, (void *)nh_is_file},
            {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbdadc0, (void *)&h6cv<0xbdadc0>}, {0xbd9fa0, (void *)&h6cv<0xbd9fa0>}, {0xbd9c10, (void *)nh_copied}, {0xbdaa50, (void *)nh_opened},
            {0xbd99e0, (void *)nh_closed}, {0x7577e0, (void *)&nh_made<0x7577e0>}, {0x7fa670, (void *)&nh_made<0x7fa670>}};
        static const std::vector<NcCase> cases = {
            {{0x757b40, 0x12f5544, true, 0, {}, files, {}, {}, 'w'}, 't', {0x1306530}},
            {{0x7fa7f0, 0x12f5544, true, 0, {}, files, {}, {}, 'w'}, 't', {0x1306530}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) { return nc_call(n, fn); }};
            t1.iterations = 400;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
