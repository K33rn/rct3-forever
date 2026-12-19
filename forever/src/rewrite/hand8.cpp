// Hand-written rewrites, batch 8: larger game functions written from what they do. Tests in tools/equiv/tests/hand8.inc
// (with hand6.inc's generic stand-ins).
#include "rewrite.h"
#include <initializer_list>

namespace {
typedef void *(__cdecl *Alloc8)(uint32_t);
typedef void(__cdecl *Free8)(void *);
const Alloc8 h8_alloc = (Alloc8)0xbcdfc0;
// A shared text let go of: its count down, and at 0 its characters (+0xC) and itself freed.
inline void h8_drop(int32_t *t) {
    if (--*t == 0) {
        ((Free8)0xbce010)((void *)(uintptr_t)t[3]);
        ((Free8)0xbce000)(t);
    }
}
// A shared text made from a C text (16 bytes from the game's memory, 0xBCF850), or none without memory.
inline int32_t *h8_text(uint32_t name) {
    void *p = h8_alloc(0x10);
    return p ? (int32_t *)((void *(__thiscall *)(void *, uint32_t))0xbcf850)(p, name) : nullptr;
}
}   // namespace

// ---- RideCar::ReadCameraSettings(this, values) (0x5189A0): a ride car's on-ride camera settings ---------------------------
// this: a count +0 and two flag bytes +4, +5 cleared; at +8 a list of 13 settings (made by 0x518790), each {name, value,
// scale, value again} (16 bytes). Each setting gets its name (a new shared text: the names below), its value from values[k]
// and its scale; the old name let go of when it was another. The new name is held while it is put in, then let go of twice
// (the maker's hold and that one). Gives this.
static volatile long g_camera_settings;
static void *__fastcall read_camera_settings(uint8_t *self, void *, const uint32_t *values) {
    g_camera_settings++;
    static const uint32_t names[13] = {
        0xf3714c,   // "Lookahead"
        0xf37140,   // "G disp mult"
        0xf37134,   // "G disp max"
        0xf37120,   // "G disp smoothing"
        0xf37110,   // "Shake min speed"
        0xf37100,   // "Shake factor"
        0xf370f4,   // "Shake H max"
        0xf370e8,   // "Shake V max"
        0xf370d4,   // "Shake factor chain"
        0xf370c0,   // "Shake H max chain"
        0xf370ac,   // "Shake V max chain"
        0xf37098,   // "Camera Smoothing"
        0xf37088,   // "L/A Tilt factor"
    };
    static const uint32_t scales[13] = {0x3f800000, 0x3dcccccd, 0x3dcccccd, 0x3e4ccccd, 0x3f000000, 0x358637bd, 0x3c23d70a,
                                        0x3c23d70a, 0x3983126f, 0x3983126f, 0x3983126f, 0x3c23d70a, 0x3dcccccd};   // (as floats: 1, 0.1, ...)
    *(uint32_t *)self = 0;
    self[4] = 0, self[5] = 0;
    uint32_t *const list = (uint32_t *)(self + 8);
    list[0] = 0, list[1] = 0;
    ((void(__thiscall *)(void *, uint32_t))0x518790)(list, 13);
    for (int k = 0; k < 13; k++) {
        int32_t *t = h8_text(names[k]);
        const uint32_t v = values[k];
        ++*t;
        uint32_t *e = (uint32_t *)(uintptr_t)list[0] + 4 * k;
        if ((int32_t *)(uintptr_t)e[0] != t) {
            int32_t *old = (int32_t *)(uintptr_t)e[0];
            if (--*old == 0 && old) {
                ((Free8)0xbce010)((void *)(uintptr_t)old[3]);
                ((Free8)0xbce000)(old);
            }
            e[0] = (uint32_t)(uintptr_t)t;
            ++*t;
        }
        e[1] = v, e[2] = scales[k], e[3] = v;
        h8_drop(t);
        h8_drop(t);
    }
    return self;
}
static const uint8_t camera_settings_original[] = {0x6a, 0xff, 0x68, 0xaa, 0x9c, 0xe1, 0x00};
REWRITE("RideCar::ReadCameraSettings", 0x5189a0, camera_settings_original, &read_camera_settings, &g_camera_settings);

// ---- VertexDeclaration::CopyBDDC00(this, a, list, bases, out) (0xBDDC00): effect values put into float4 registers ---------
// thiscall, 4 more: a (its table at +0x38, indexed by this's word +0xC, gives the kinds: a pair of bytes per value at +4),
// list (a count +4 and items +8 of 4 words: the value, an index into it, the first register, the registers wanted), bases
// (dwords; a value's place is a word in this's table +8: its low 14 bits an offset from bases[1 + its top 2 bits]) and the
// registers out (16 bytes each). A value's second kind byte, when not 0, moves its place: past 0x7F 4 bytes on, else to the
// pointer 4 bytes in. By the first kind byte (less 2):
//   0: a bool, each component 1.0 or 0; 2: a colour, its red, green, blue and alpha bytes times the game's 1/255 (0xF270F0);
//   6: a float, in all four; 27 and 35: an integer as a float in all four;
//   7, 11 and 8-26 (as below): R rows by C columns of floats (element index times R*C*4 on), column c into register c with
//     row r as its component r and the components past R 0; the first column always, the others as far as wanted;
//   any other: nothing.
// A column's first component is copied as it is, the others through the FPU (so a signalling NaN comes out quiet).
static volatile long g_vdecl_copies;
static void __fastcall vdecl_copy(uint8_t *self, void *, const uint8_t *a, const uint8_t *list, const uint32_t *bases, uint8_t *out) {
    g_vdecl_copies++;
    // rows and columns of the matrix kinds, by kind less 2 (0: not one)
    static const uint8_t shape[36][2] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {1, 1},
                                         {1, 2}, {1, 3}, {1, 4}, {2, 1}, {2, 2}, {2, 3}, {2, 4}, {3, 1}, {3, 2}, {3, 3}, {3, 4}, {4, 1},
                                         {4, 2}, {4, 3}, {4, 4}};
    const uint8_t *const kinds = *(const uint8_t *const *)((*(const uint8_t *const *const *)(a + 0x38))[*(const uint16_t *)(self + 0xc)] + 4);
    for (uint32_t i = 0; i < *(const uint32_t *)(list + 4); i++) {
        const uint16_t *item = (const uint16_t *)(*(const uint8_t *const *)(list + 8) + 8 * i);
        const uint16_t value = item[0], index = item[1], reg = item[2], wanted = item[3];
        const uint16_t place = (*(const uint16_t *const *)(self + 8))[value];
        const uint8_t *src = (const uint8_t *)(uintptr_t)((place & 0x3fff) + bases[(place >> 14) + 1]);
        const uint8_t *kind = kinds + 2 * value;
        if (kind[1]) src = kind[1] > 0x7f ? src + 4 : *(const uint8_t *const *)(src + 4);
        uint32_t *const o = (uint32_t *)(out + 16 * reg);
        const uint32_t k = (uint32_t)kind[0] - 2;
        auto fpu_copy = [](uint32_t *to, const uint32_t *from) { *(volatile float *)to = *(const volatile float *)from; };
        if (k == 0) {
            const uint32_t v = ((const uint32_t *)src)[index] ? 0x3f800000 : 0;
            o[0] = o[1] = o[2] = o[3] = v;
        } else if (k == 2) {
            const uint32_t c = ((const uint32_t *)src)[index];
            const long double scale = *(const float *)0xf270f0;
            *(volatile float *)&o[0] = (float)((long double)(int32_t)((c >> 16) & 0xff) * scale);
            *(volatile float *)&o[1] = (float)((long double)(int32_t)((c >> 8) & 0xff) * scale);
            *(volatile float *)&o[2] = (float)((long double)(int32_t)(c & 0xff) * scale);
            *(volatile float *)&o[3] = (float)((long double)(int32_t)(c >> 24) * scale);
        } else if (k == 6) {
            const uint32_t *v = (const uint32_t *)src + index;
            o[0] = *v;
            fpu_copy(&o[1], v), fpu_copy(&o[2], v), fpu_copy(&o[3], v);
        } else if (k == 27 || k == 35) {
            const long double v = (long double)((const int32_t *)src)[index];
            for (int j = 0; j < 4; j++) *(volatile float *)&o[j] = (float)v;
        } else if (k < 36 && shape[k][0]) {
            const uint32_t rows = shape[k][0], cols = shape[k][1];
            const uint32_t *m = (const uint32_t *)src + index * rows * cols;
            for (uint32_t c = 0; c < cols && (c == 0 || c < wanted); c++) {
                uint32_t *r4 = o + 4 * c;
                r4[0] = m[c];
                for (uint32_t r = 1; r < 4; r++) {
                    if (r < rows)
                        fpu_copy(&r4[r], &m[r * cols + c]);
                    else
                        r4[r] = 0;
                }
            }
        }
    }
}
static const uint8_t vdecl_copy_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x0f, 0xb7, 0x41, 0x0c};
REWRITE("VertexDeclaration::CopyBDDC00", 0xbddc00, vdecl_copy_original, &vdecl_copy, &g_vdecl_copies);

// ---- Language::Index(out) (0xB393E0): the order of an animal's name parts for the game's language -------------------------
// The game's language name (0x453630, into a holder) compared (WideString::Compare) in turn with each language's (a new
// shared text each time, let go of after): English, Dutch, Finnish, French, Italian, German, Swedish, Brazilian Portuguese
// and Norwegian put the name first ("%NAME% %SPECIES% %SUFFIX%"), Danish, Spanish, Chinese, Korean, simplified Chinese and
// Japanese the species ("%SPECIES% %NAME% %SUFFIX%"); any other the name. That order as a new shared text in out (its
// holder), the language name let go of; gives out.
static volatile long g_name_orders;
static int32_t **__fastcall name_order(void *, void *, int32_t **out) {
    g_name_orders++;
    static const uint32_t languages[15] = {
        0xf28e94,   // "English"
        0xf296e0,   // "Dutch"
        0xf296c0,   // "Finnish"
        0xf296f0,   // "French"
        0xf296d8,   // "Italian"
        0xf296e8,   // "German"
        0xf296c8,   // "Swedish"
        0xf296ac,   // "BrazilianPortuguese"
        0xf28e7c,   // "Norwegian"
        0xf28e88,   // "Danish"
        0xf296d0,   // "Spanish"
        0xf26584,   // "Chinese"
        0xf26694,   // "Korean"
        0xf26564,   // "SChinese"
        0xf28e30,   // "Japanese"
    };
    int32_t *name;
    ((void(__thiscall *)(int32_t **))0x453630)(&name);
    uint32_t order = 0xf992bc;   // "%NAME% %SPECIES% %SUFFIX%"
    for (int k = 0; k < 15; k++) {
        int32_t *held = h8_text(languages[k]);
        const bool same = ((int32_t(__thiscall *)(int32_t **, int32_t **))0xbce970)(&name, &held) == 0;
        h8_drop(held);
        if (same) {
            if (k >= 9) order = 0xf992a0;   // "%SPECIES% %NAME% %SUFFIX%"
            break;
        }
    }
    *out = h8_text(order);
    h8_drop(name);
    return out;
}
static const uint8_t name_order_original[] = {0x6a, 0xff, 0x68, 0xaf, 0x38, 0xe9, 0x00};
REWRITE("Language::Index", 0xb393e0, name_order_original, &name_order, &g_name_orders);

// ---- VertexDeclaration::FillBDE860(this, a, bases, out) (0xBDE860): packs the values of this's kinds into a record ---------
// thiscall, 3 more: a (its table at +0x38, indexed by this's word +0xC, gives the kinds), bases (as for
// VertexDeclaration::CopyBDDC00: a value's place word, its low 14 bits an offset from bases[1 + its top 2 bits]) and the
// record out. out's words +0 and +2 from this's +0x10 and +0x12; the values written at out's pointer +0x10 plus its word
// +0xE:
//   first, of the kinds' first list (+4, count +0x14; places this +8), each with second byte 1 as a byte (its dword, at most
//   0xFF);
//   then the second list (+0, count +0x10; places this +4) in runs of one kind: bools (2) as bits from the lowest, 8 to a
//   byte and a part byte after the run; bytes (0x25); dwords (0x1D), from a 4-byte boundary (0 bytes before). A value with a
//   second byte not 0 is a list: a count n and a pointer to dwords, n + 1 of them taken (one when n is not above 0). Any
//   other kind is never got past (the game loops there for ever, and so does this).
// Then 0 bytes up to a 4-byte boundary; out's word +0xC from this's +0xC and its word +0xE moved on by the kinds' word +0x18.
// Gives out.
static volatile long g_vdecl_fills;
static uint8_t *__fastcall vdecl_fill(uint8_t *self, void *, const uint8_t *a, const uint32_t *bases, uint8_t *out) {
    g_vdecl_fills++;
    *(uint16_t *)out = *(const uint16_t *)(self + 0x10);
    *(uint16_t *)(out + 2) = *(const uint16_t *)(self + 0x12);
    const uint8_t *const kinds = (*(const uint8_t *const *const *)(a + 0x38))[*(const uint16_t *)(self + 0xc)];
    uint8_t *p = *(uint8_t **)(out + 0x10) + *(const uint16_t *)(out + 0xe);
    auto value = [bases](uint16_t place) { return (const uint32_t *)(uintptr_t)((place & 0x3fff) + bases[(place >> 14) + 1]); };
    {
        const uint8_t *k = *(const uint8_t *const *)(kinds + 4);
        const uint16_t *places = *(const uint16_t *const *)(self + 8);
        for (uint32_t n = *(const uint32_t *)(kinds + 0x14); n; n--, k += 2, places++) {
            if (k[1] != 1) continue;
            const uint32_t v = *value(*places);
            *p++ = (uint8_t)(v < 0xff ? v : 0xff);
        }
    }
    const uint8_t *k = *(const uint8_t *const *)kinds;
    const uint16_t *places = *(const uint16_t *const *)(self + 4);
    uint32_t left = *(const uint32_t *)(kinds + 0x10);
    // each value's dwords in turn (a list's n + 1)
    auto each = [&](auto put) {
        const uint32_t *v = value(*places++);
        if (!k[1]) {
            put(v);
            return;
        }
        int32_t n = (int32_t)v[0];
        const uint32_t *d = (const uint32_t *)(uintptr_t)v[1];
        do put(d++);
        while (n-- > 0);
    };
    while (left) {
        const uint8_t kind = k[0];
        if (kind == 2) {
            uint8_t bits = 0, bit = 1;
            for (;;) {
                each([&](const uint32_t *v) {
                    if (*v) bits |= bit;
                    bit = (uint8_t)(bit << 1);
                    if (!bit) {
                        *p++ = bits;
                        bits = 0, bit = 1;
                    }
                });
                if (--left == 0 || (k += 2)[0] != 2) break;
            }
            if (bit != 1) *p++ = bits;
        } else if (kind == 0x25) {
            for (;;) {
                each([&](const uint32_t *v) { *p++ = *(const uint8_t *)v; });
                if (--left == 0 || (k += 2)[0] != 0x25) break;
            }
        } else if (kind == 0x1d) {
            while ((uintptr_t)p & 3) *p++ = 0;
            for (;;) {
                each([&](const uint32_t *v) {
                    *(uint32_t *)p = *v;
                    p += 4;
                });
                if (--left == 0 || (k += 2)[0] != 0x1d) break;
            }
        } else {
            __asm__ volatile("" ::: "memory");   // (never past it, as in the game)
        }
    }
    if ((uintptr_t)p & 1) *p++ = 0;
    if ((uintptr_t)p & 2) *(uint16_t *)p = 0;
    *(uint16_t *)(out + 0xc) = *(const uint16_t *)(self + 0xc);
    *(uint16_t *)(out + 0xe) += *(const uint16_t *)(kinds + 0x18);
    return out;
}
static const uint8_t vdecl_fill_original[] = {0x83, 0xec, 0x10, 0x8b, 0x44, 0x24, 0x1c, 0x53, 0x8b, 0xd9};
REWRITE("VertexDeclaration::FillBDE860", 0xbde860, vdecl_fill_original, &vdecl_fill, &g_vdecl_fills);

// ---- Ride::Range5D1840(this, mask, visitor) (0x5D1840): every setting combination a ride's kind allows ---------------------
// this: 10 settings (dwords). Each one whose bit is set in mask runs over all its values (0 to 6, 6, 7, then 1 for the next
// six and 2 for the last), the others keep theirs; every combination in turn (the first setting the slowest) is put in this
// and handed to the visitor (its first virtual function, thiscall with this), stopping when that gives 0. The settings are
// left at the last combination tried.
static volatile long g_ride_ranges;
static void __fastcall ride_range(int32_t *self, void *, uint32_t mask, void **visitor) {
    g_ride_ranges++;
    static const int32_t most[10] = {6, 6, 7, 1, 1, 1, 1, 1, 1, 2};
    int32_t lo[10], hi[10];
    for (int f = 0; f < 10; f++) {
        if (mask >> f & 1)
            lo[f] = 0, hi[f] = most[f];
        else
            lo[f] = hi[f] = self[f];
    }
    typedef int32_t(__thiscall * Visit)(void **, int32_t *);
    auto walk = [&](auto &&walk, int f) -> bool {
        for (int32_t v = lo[f]; v <= hi[f]; v++) {
            self[f] = v;
            if (f == 9 ? !((Visit)(*(void ***)visitor)[0])(visitor, self) : !walk(walk, f + 1)) return false;
        }
        return true;
    };
    walk(walk, 0);
}
static const uint8_t ride_range_original[] = {0x83, 0xec, 0x64, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("Ride::Range5D1840", 0x5d1840, ride_range_original, &ride_range, &g_ride_ranges);

// A save stream's write of n bytes (SaveWriter::Write, 0xBE4060), each byte then added to the stream's running checksum:
// the byte coded with the check word's high byte, the word moved on (0x58BF less the coded byte and word times 0x3193) and
// the coded byte added to the sum +0x10.
namespace {
void h8_write_checked(uint8_t *s, const void *p, uint32_t n) {
    ((void(__thiscall *)(void *, const void *, uint32_t))0xbe4060)(s, p, n);
    for (uint32_t i = 0; i < n; i++) {
        const uint16_t check = *(uint16_t *)(s + 0x14);
        const uint8_t coded = (uint8_t)(check >> 8) ^ ((const uint8_t *)p)[i];
        *(uint16_t *)(s + 0x14) = (uint16_t)(0x58bf - (uint16_t)(coded + check) * 0x3193);
        *(uint32_t *)(s + 0x10) += coded;
    }
}
}   // namespace

// ---- Save::Write470560(this, record) (0x470560): a record's six dwords written to this's save stream (+4) -----------------
// Each with the running checksum, the stream read again for each; a field whose place is 0 is skipped (only the first can be).
static volatile long g_save_writes6;
static void __fastcall save_write6(uint8_t *self, void *, uintptr_t record) {
    g_save_writes6++;
    for (uintptr_t k = 0; k < 6; k++) {
        const uintptr_t field = record + 4 * k;
        if (field) h8_write_checked(*(uint8_t **)(self + 4), (const void *)field, 4);
    }
}
static const uint8_t save_write6_original[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x85, 0xdb, 0x55, 0x56, 0x8b, 0xe9};
REWRITE("Save::Write470560", 0x470560, save_write6_original, &save_write6, &g_save_writes6);

// ---- Save::Write7C14D0(this, offset, s) (0x7C14D0): a list of 12-byte points saved, each write with the running checksum ----
// The list at this's store (+0x28) plus offset: entries +0 (16 bytes each, the first 12 saved), a count word +6 and two more
// words +8, +0xA. Written to the save stream s: the size (12 per entry and 8), the three words (each skipped when its place
// is 0), the word 0xFFFF, then each entry's three dwords (copied out first).
static volatile long g_point_saves;
static void __fastcall save_points(uint8_t *self, void *, int32_t offset, uint8_t *s) {
    g_point_saves++;
    const uintptr_t store = *(uintptr_t *)(self + 0x28) + (uint32_t)offset;
    uint32_t size = (uint32_t)(*(const int16_t *)(store + 6) * 12 + 8);
    h8_write_checked(s, &size, 4);
    for (uintptr_t at = 6; at <= 0xa; at += 2)
        if (store + at) h8_write_checked(s, (const void *)(store + at), 2);
    uint32_t end = 0xffff;
    h8_write_checked(s, &end, 2);
    for (int16_t i = 0; i < *(const int16_t *)(store + 6); i++) {
        const uint32_t *e = (const uint32_t *)(*(const uintptr_t *)store + 16 * (int32_t)i);
        uint32_t copy[3] = {e[0], e[1], e[2]};
        for (int k = 0; k < 3; k++) h8_write_checked(s, &copy[k], 4);
    }
}
static const uint8_t save_points_original[] = {0x83, 0xec, 0x0c, 0x8b, 0x54, 0x24, 0x10, 0x53, 0x8b, 0x59, 0x28};
REWRITE("Save::Write7C14D0", 0x7c14d0, save_points_original, &save_points, &g_point_saves);

// ---- Grid::Refresh7036E0(this, x0, y0, x1, y1) (0x7036E0): marks a rectangle of a grid to be redrawn -----------------------
// The rectangle clipped to the grid (starts at least 0, ends at most its width +0x6C and height +0x70); nothing when that
// leaves it empty. The grid's dirty rectangle (+0x84 to +0x90: x0, y0, x1, y1) grows to take it in; then each of its four
// layers (+0x98 to +0xA4, when there) as bytes: its first and last rows dirty (+0x14, +0x15) widened to y0 and y1 - 1, and
// each of those rows' first and last columns (+0x16 and +0x116 on, by row) widened to x0 and x1 - 1. (A 256-row span has a
// count of 0 as a byte, which the game, and so this, takes as 2^32 rows.)
static volatile long g_grid_refreshes;
static void __fastcall grid_refresh(uint8_t *self, void *, int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
    g_grid_refreshes++;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > *(int32_t *)(self + 0x6c)) x1 = *(int32_t *)(self + 0x6c);
    if (y1 > *(int32_t *)(self + 0x70)) y1 = *(int32_t *)(self + 0x70);
    if (x0 >= x1 || y0 >= y1) return;
    int32_t *const dirty = (int32_t *)(self + 0x84);
    if (x0 < dirty[0]) dirty[0] = x0;
    if (y0 < dirty[1]) dirty[1] = y0;
    if (x1 > dirty[2]) dirty[2] = x1;
    if (y1 > dirty[3]) dirty[3] = y1;
    const uint8_t first = (uint8_t)y0, last = (uint8_t)(y1 - 1), left = (uint8_t)x0, right = (uint8_t)(x1 - 1);
    for (int k = 0; k < 4; k++) {
        uint8_t *layer = *(uint8_t **)(self + 0x98 + 4 * k);
        if (!layer) continue;
        if (layer[0x14] >= first) layer[0x14] = first;
        if (layer[0x15] <= last) layer[0x15] = last;
        if (first > last) continue;
        uint8_t *row = layer + 0x116 + first;
        uint32_t n = (uint8_t)(last - first + 1);
        do {
            if (row[-0x100] >= left) row[-0x100] = left;
            if (row[0] <= right) row[0] = right;
            row++;
        } while (--n);
    }
}
static const uint8_t grid_refresh_original[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x85, 0xc0, 0x53, 0x57, 0x8b, 0xf9};
REWRITE("Grid::Refresh7036E0", 0x7036e0, grid_refresh_original, &grid_refresh, &g_grid_refreshes);

// ---- Entries::SortB782A0(this, i, n, unused) (0xB782A0): heapsort's sift-down over 0x70-byte entries, smallest on top ------
// this: the entries (+0). Entry i taken out; while it has two children (2i + 1, 2i + 2 below n), the smaller by their float
// at +8 (the second when not clearly less) moves up into the gap if it is less than the one taken out, else that goes there;
// with one child left, the same for it alone. An entry moves as its fields only: dwords +0 to +0x1C, the byte +0x20, dwords
// +0x24 to +0x34, +0x40 to +0x48, +0x50 and +0x54 and the byte +0x58 (the rest of the 0x70 bytes stay as they were).
static volatile long g_sift_downs;
namespace {
struct SiftEntry {
    uint32_t a[8];
    uint8_t b20, pad21[3];
    uint32_t c[5];
    uint32_t pad38[2];
    uint32_t d[3];
    uint32_t pad4c;
    uint32_t e[2];
    uint8_t b58, pad59[0x17];
};
inline void sift_move(SiftEntry &to, const SiftEntry &from) {
    for (int k = 0; k < 8; k++) to.a[k] = from.a[k];
    to.b20 = from.b20;
    for (int k = 0; k < 5; k++) to.c[k] = from.c[k];
    for (int k = 0; k < 3; k++) to.d[k] = from.d[k];
    to.e[0] = from.e[0], to.e[1] = from.e[1];
    to.b58 = from.b58;
}
inline float sift_key(const SiftEntry &e) { return *(const float *)&e.a[2]; }
}   // namespace
static void __fastcall sift_down(SiftEntry **self, void *, int32_t i, int32_t n, uint32_t) {
    g_sift_downs++;
    static_assert(sizeof(SiftEntry) == 0x70, "an entry is 0x70 bytes");
    SiftEntry taken;
    sift_move(taken, (*self)[i]);
    int32_t child = 2 * i + 1;
    for (; child + 1 < n; child = 2 * i + 1) {
        SiftEntry *const e = *self;
        const int32_t pick = sift_key(e[child]) < sift_key(e[child + 1]) ? child : child + 1;
        if (!(sift_key(e[pick]) < sift_key(taken))) goto done;
        sift_move(e[i], e[pick]);
        i = pick;
    }
    if (child < n && sift_key((*self)[child]) < sift_key(taken)) {
        sift_move((*self)[i], (*self)[child]);
        i = child;
    }
done:
    sift_move((*self)[i], taken);
}
static const uint8_t sift_down_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00};
REWRITE("Entries::SortB782A0", 0xb782a0, sift_down_original, &sift_down, &g_sift_downs);

// ---- Record::Make933570(this, owner) (0x933570): sets up a record with cleared values and handles --------------------------
// +0 to +0x3C cleared; a member at +0x40 (table 0xF26AE0) that knows itself (+0x50), holds owner's +4 (its count +8 up)
// and is linked by +0x48 (next, previous) in after the head of that one's list (+0x20); +0x54 to +0x68 cleared; six 4x4
// identity matrices from +0x70 on; +0x1F0 to +0x230 and +0x238 to +0x240 cleared; the largest float at +0x25C, +0x26C and
// +0x27C; +0x280 to +0x28C cleared. Then seven handles +4 to +0x1C, each 0x14 bytes from the game's memory with its first
// three dwords cleared (0 without memory), and at +0x20 a part of 0x40 bytes made by 0x92ED10 (0 without memory). Gives this.
static volatile long g_record_makes;
static uint32_t *__fastcall record_make(uint32_t *self, void *, const uint8_t *owner) {
    g_record_makes++;
    for (int k = 0; k < 16; k++) self[k] = 0;
    uint32_t *const member = self + 0x10, *const link = self + 0x12;
    member[0] = 0xf26ae0;
    member[4] = (uint32_t)(uintptr_t)member;
    uint32_t *held = *(uint32_t *const *)(owner + 4);
    held[2]++;
    member[1] = (uint32_t)(uintptr_t)held;
    uint32_t *head = (uint32_t *)(uintptr_t)held[8];
    link[0] = head[0];
    ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)link;
    link[1] = (uint32_t)(uintptr_t)head;
    head[0] = (uint32_t)(uintptr_t)link;
    for (int k = 0x54 / 4; k <= 0x68 / 4; k++) self[k] = 0;
    for (int m = 0; m < 6; m++)
        for (int k = 0; k < 16; k++) self[0x70 / 4 + 16 * m + k] = k % 5 == 0 ? 0x3f800000 : 0;
    for (int k = 0x1f0 / 4; k <= 0x230 / 4; k++) self[k] = 0;
    for (int k = 0x238 / 4; k <= 0x240 / 4; k++) self[k] = 0;
    self[0x25c / 4] = self[0x26c / 4] = self[0x27c / 4] = 0x7f7fffff;
    for (int k = 0x280 / 4; k <= 0x28c / 4; k++) self[k] = 0;
    for (int k = 1; k <= 7; k++) {
        uint32_t *h = (uint32_t *)h8_alloc(0x14);
        if (h) h[0] = h[1] = h[2] = 0;
        self[k] = (uint32_t)(uintptr_t)h;
    }
    void *part = h8_alloc(0x40);
    self[8] = part ? (uint32_t)(uintptr_t)((void *(__thiscall *)(void *))0x92ed10)(part) : 0;
    return self;
}
static const uint8_t record_make_original[] = {0x6a, 0xff, 0x68, 0x11, 0xa7, 0xe6, 0x00};
REWRITE("Record::Make933570", 0x933570, record_make_original, &record_make, &g_record_makes);

// ---- Mesh::SetFormatC31770(this, base, flags) (0xC31770): a vertex layout from its format flags --------------------------
// this: the vertex size so far +0, two numbers for the blend kind (flags & 0x1C0) at +4 and +8, the base +0xC, and for each
// part its place (base plus the size before it) at +0x10 on and its size at +0x58 on (all cleared first). In order: the
// position (flags & 3: 12 or 16 bytes; place +0x18, size +0x60), normal (4: 12, +0x1C/+0x64), a second normal (8: 12,
// +0x20/+0x68), colour (0x30: 0x10 gives 12, 0x20 16; +0x24/+0x6C), the blend weights (by kind: 0x40 one of 4, 0x80 another
// of 4, 0xC0 two of 2, 0x100 two of 4; +0x10, +0x14 / +0x58, +0x5C), two 4-byte parts (0x200, 0x400: +0x28/+0x70,
// +0x2C/+0x74), up to 15 texture coordinate pairs ((flags >> 12) & 0xF: 8 each, places from +0x30, their sizes summed at
// +0x78) and two more 4-byte parts (0x10000, 0x20000: +0x50/+0x7C, +0x54/+0x80). Gives this.
static volatile long g_mesh_formats;
static uint32_t *__fastcall mesh_format(uint32_t *self, void *, uint32_t base, uint32_t flags) {
    g_mesh_formats++;
    const uint32_t blend = flags & 0x1c0;
    self[0] = 0;
    self[1] = blend == 0x40 ? 1 : blend == 0xc0 ? 2 : blend == 0x100 ? 4 : 0;
    self[2] = blend == 0x80 || blend == 0x100 ? 4 : blend == 0xc0 ? 2 : 0;
    for (int k = 4; k <= 0x2c / 4; k++) self[k] = 0;
    for (int k = 0x50 / 4; k <= 0x80 / 4; k++) self[k] = 0;
    self[3] = base;
    // a part of n bytes: its place and size, and the vertex grows by it
    auto part = [&](uint32_t place, uint32_t size_at, uint32_t n) {
        self[place / 4] = self[0] + base;
        self[size_at / 4] = n;
        self[0] += n;
    };
    if ((flags & 3) == 1) part(0x18, 0x60, 0xc);
    if ((flags & 3) == 2) part(0x18, 0x60, 0x10);
    if (flags & 4) part(0x1c, 0x64, 0xc);
    if (flags & 8) part(0x20, 0x68, 0xc);
    if ((flags & 0x30) == 0x10) part(0x24, 0x6c, 0xc);
    if ((flags & 0x30) == 0x20) part(0x24, 0x6c, 0x10);
    if (blend == 0x40) part(0x10, 0x58, 4);
    if (blend == 0x80) part(0x14, 0x5c, 4);
    if (blend == 0xc0) {
        self[0x10 / 4] = self[0] + base, self[0x14 / 4] = self[0] + base + 2;
        self[0x58 / 4] = self[0x5c / 4] = 2;
        self[0] += 4;
    }
    if (blend == 0x100) {
        self[0x10 / 4] = self[0] + base, self[0x14 / 4] = self[0] + base + 4;
        self[0x58 / 4] = self[0x5c / 4] = 4;
        self[0] += 8;
    }
    if (flags & 0x200) part(0x28, 0x70, 4);
    if (flags & 0x400) part(0x2c, 0x74, 4);
    for (int k = 0x30 / 4; k <= 0x4c / 4; k++) self[k] = 0;
    for (uint32_t k = 0, n = (flags >> 12) & 0xf; k < n; k++) {
        self[0x30 / 4 + k] = self[0] + self[3];
        self[0x78 / 4] += 8;
        self[0] += 8;
    }
    if (flags & 0x10000) part(0x50, 0x7c, 4);
    if (flags & 0x20000) part(0x54, 0x80, 4);
    return self;
}
static const uint8_t mesh_format_original[] = {0x53, 0x8b, 0x5c, 0x24, 0x0c, 0x8b, 0xd3, 0x81, 0xe2, 0xc0, 0x01, 0x00, 0x00};
REWRITE("Mesh::SetFormatC31770", 0xc31770, mesh_format_original, &mesh_format, &g_mesh_formats);

// ---- Shapes::SetCount97B040(this, n) (0x97B040): resizes the five per-point lists of every shape in use -------------------
// this: the point count +0x48, the shapes +0x4C (0x58 bytes each, +0x50 of them; in use when their first dword is above 0)
// and each shape's five lists +0x10 to +0x20, the first two holding owned blocks. Nothing when n is the count. n of 0 or less:
// each shape's blocks freed (the first list's then the second's, point by point), then its five lists, all cleared. More: five
// new lists of n (in order), the old points copied, the new cleared, and the old lists freed but for the fifth, which the
// game drops. Fewer: five new lists of n with the points kept, the blocks of the points dropped freed, the old lists freed
// (the fifth again kept). Then the count is n.
static volatile long g_shape_counts;
using Alloc8d = void *(__cdecl *)(uint32_t);
using Free8 = void(__cdecl *)(void *);
static void __fastcall shapes_set_count(uint8_t *self, void *, int32_t n) {
    g_shape_counts++;
    int32_t &count = *(int32_t *)(self + 0x48);
    if (n == count) return;
    const Alloc8d take = (Alloc8d)0xbcdfd0;
    const Free8 drop = (Free8)0xbce010;
    for (int32_t s = 0; s < *(int32_t *)(self + 0x50); s++) {
        uint8_t *shape = *(uint8_t **)(self + 0x4c) + 0x58 * s;
        if (*(int32_t *)shape <= 0) continue;
        uint32_t **lists = (uint32_t **)(shape + 0x10);
        if (n <= 0) {
            for (int32_t i = 0; i < count; i++) drop((void *)(uintptr_t)lists[0][i]), drop((void *)(uintptr_t)lists[1][i]);
            for (int k = 0; k < 5; k++) drop(lists[k]);
            for (int k = 0; k < 5; k++) lists[k] = nullptr;
            continue;
        }
        uint32_t *old[5];
        for (int k = 0; k < 5; k++) old[k] = lists[k];
        for (int k = 0; k < 5; k++) lists[k] = (uint32_t *)take(4 * (uint32_t)n);
        if (n > count) {
            for (int32_t i = 0; i < count; i++)
                for (int k = 0; k < 5; k++) lists[k][i] = old[k][i];
            for (int32_t i = count; i < n; i++)
                for (int k = 0; k < 5; k++) lists[k][i] = 0;
        } else {
            for (int32_t i = 0; i < n; i++)
                for (int k = 0; k < 5; k++) lists[k][i] = old[k][i];
            for (int32_t i = n; i < count; i++) drop((void *)(uintptr_t)old[0][i]), drop((void *)(uintptr_t)old[1][i]);
        }
        for (int k = 0; k < 4; k++) drop(old[k]);
    }
    count = n;
}
static const uint8_t shapes_set_count_original[] = {0x83, 0xec, 0x28, 0x8b, 0x44, 0x24, 0x2c, 0x55, 0x8b, 0xe9};
REWRITE("Shapes::SetCount97B040", 0x97b040, shapes_set_count_original, &shapes_set_count, &g_shape_counts);

// ---- Mesh::FillC31C70(to, to_flags, from, from_flags, n) (0xC31C70): copies n vertices from one layout to another ---------
// Both layouts made by Mesh::SetFormatC31770 (above, called through the game); for each vertex, each of the eleven parts
// (the two blend parts, position, the normals, colour, the two 4-byte parts, the texture coordinates as one, the last two
// parts) copied as the smaller of its two sizes (forward, four bytes at a time then one), then on by each layout's size.
// ecx and edx carry the first two; the rest on the stack (ret 0xC).
namespace {
struct Layout8 {
    int32_t size, blend[2], base;
    uint32_t place[18];
    int32_t part[11];
};
inline void copy8(uint8_t *to, const uint8_t *from, uint32_t n) {
    uint32_t dwords = n >> 2, bytes = n & 3;
    asm volatile("rep movsl" : "+D"(to), "+S"(from), "+c"(dwords) : : "memory");
    asm volatile("rep movsb" : "+D"(to), "+S"(from), "+c"(bytes) : : "memory");
}
}   // namespace
static volatile long g_mesh_fills;
static void __fastcall mesh_fill(uint32_t to, uint32_t to_flags, uint32_t from, uint32_t from_flags, int32_t n) {
    g_mesh_fills++;
    static_assert(sizeof(Layout8) == 0x84, "a layout is 0x84 bytes");
    using Format = void *(__thiscall *)(Layout8 *, uint32_t, uint32_t);
    Layout8 src, dst;
    ((Format)0xc31770)(&src, from, from_flags);
    ((Format)0xc31770)(&dst, to, to_flags);
    static const uint8_t places[11] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 16, 17};
    for (int32_t v = 0; v < n; v++)
        for (int k = 0; k < 11; k++) {
            const int32_t size = src.part[k] > dst.part[k] ? dst.part[k] : src.part[k];
            copy8((uint8_t *)(uintptr_t)(dst.place[places[k]] + v * dst.size), (const uint8_t *)(uintptr_t)(src.place[places[k]] + v * src.size),
                  (uint32_t)size);
        }
}
static const uint8_t mesh_fill_original[] = {0x8b, 0x44, 0x24, 0x08, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00};
REWRITE("Mesh::FillC31C70", 0xc31c70, mesh_fill_original, &mesh_fill, &g_mesh_fills);

// ---- Draw::Line481910(this, lo, hi, colour) (0x481910): draws the twelve edges of a box between two corners --------------
// Each edge goes to the shared line drawer (0x481620: this, from, to, colour twice) as two points of three numbers and the
// largest float as a fourth. A corner takes each of x, y, z from lo or hi; the edges in the game's order: the three from the
// lo corner, the three from the hi corner, then from (lo, hi, lo) to x and z, from (hi, lo, hi) to z and x, from
// (hi, lo, lo) to y and from (lo, lo, hi) to y.
static volatile long g_box_draws;
static void __fastcall draw_box(void *self, void *, const uint32_t *lo, const uint32_t *hi, uint32_t colour) {
    g_box_draws++;
    using Line = void(__thiscall *)(void *, const uint32_t *, const uint32_t *, uint32_t, uint32_t);
    // corners as bits: 4 takes x from hi, 2 y, 1 z
    static const uint8_t edges[12][2] = {{0, 4}, {0, 2}, {0, 1}, {7, 3}, {7, 5}, {7, 6}, {2, 6}, {2, 3}, {5, 4}, {5, 1}, {4, 6}, {1, 3}};
    for (const auto &e : edges) {
        uint32_t ends[2][4];
        for (int k = 0; k < 2; k++) {
            ends[k][0] = (e[k] & 4 ? hi : lo)[0];
            ends[k][1] = (e[k] & 2 ? hi : lo)[1];
            ends[k][2] = (e[k] & 1 ? hi : lo)[2];
            ends[k][3] = 0x7f7fffff;
        }
        ((Line)0x481620)(self, ends[0], ends[1], colour, colour);
    }
}
static const uint8_t draw_box_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x57};
REWRITE("Draw::Line481910", 0x481910, draw_box_original, &draw_box, &g_box_draws);

// ---- Record::Init516CE0(this) (0x516CE0): sets up a record of placements and two empty references -----------------------
// +0 and +4 cleared; a cleared point at +0x20 and the three axes of no turn as rows of four floats (first three written) at
// +0x30, +0x60 cleared; the largest float at +0x7C and the axes again at +0x80, +0xB0 cleared; cleared flags at +0xC0, +0xF0
// and +0x130 and cleared points at +0xD0, +0xE0, +0x100, +0x110 and +0x120; then two references to no object at +0x138 and
// +0x154 (the reference table 0xF26AE0 while joining their handle's list, then 0xF35618, +0x14 cleared and the byte +0x18
// set), and +0x170 to +0x178 cleared. Gives this.
namespace {
// a reference joining the list of the handle that refers to nothing: table 0xF26AE0 while it joins, its self at +0x10
uint32_t *join_reference(uint32_t *ref, uint32_t *handle) {
    ref[1] = (uint32_t)(uintptr_t)handle;
    uint32_t *const link = ref + 2, *head = (uint32_t *)(uintptr_t)handle[8];
    link[0] = head[0];
    ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)link;
    link[1] = (uint32_t)(uintptr_t)head;
    head[0] = (uint32_t)(uintptr_t)link;
    return ref;
}
// one refering to no object (Handle::For of none), then its own table, its value cleared and its flag set
void null_reference(uint32_t *ref, uint32_t table = 0xf35618) {
    using HandleFor = uint32_t *(__fastcall *)(void *);
    ref[0] = 0xf26ae0;
    ref[4] = (uint32_t)(uintptr_t)ref;
    join_reference(ref, ((HandleFor)0x805700)(nullptr));
    ref[0] = table;
    ref[5] = 0;
    *(uint8_t *)(ref + 6) = 1;
}
}   // namespace
static volatile long g_record_inits;
static uint8_t *__fastcall record_init(uint8_t *self) {
    g_record_inits++;
    auto put = [self](uint32_t at, uint32_t v) { *(uint32_t *)(self + at) = v; };
    auto point = [&put](uint32_t at) { put(at, 0), put(at + 4, 0), put(at + 8, 0); };
    auto axes = [&put](uint32_t at) {
        for (uint32_t row = 0; row < 3; row++)
            for (uint32_t k = 0; k < 3; k++) put(at + 0x10 * row + 4 * k, row == k ? 0x3f800000 : 0);
    };
    put(0, 0), put(4, 0);
    point(0x20), axes(0x30), put(0x60, 0);
    put(0x7c, 0x7f7fffff), axes(0x80), put(0xb0, 0);
    self[0xc0] = 0, self[0xf0] = 0, self[0x130] = 0;
    for (uint32_t at : {0xd0u, 0xe0u, 0x100u, 0x110u, 0x120u}) point(at);
    null_reference((uint32_t *)(self + 0x138));
    null_reference((uint32_t *)(self + 0x154));
    put(0x170, 0), put(0x174, 0), put(0x178, 0);
    return self;
}
static const uint8_t record_init_original[] = {0x6a, 0xff, 0x68, 0x5e, 0x9a, 0xe1, 0x00};
REWRITE("Record::Init516CE0", 0x516ce0, record_init_original, &record_init, &g_record_inits);

// ---- SceneryModel::Setup (0x86D5E0) and SceneryModel::Setup2 (0x86D3A0): a scenery model's constructors --------------------
// Both: its three tables (0xF78300, 0xF782FC, 0xF782E8), two values at +0xC and +0x10, no bones yet (-1 at +0x28, +0x2C,
// +0xA0, +0xA8, +0x100, +0x144, +0x14C), cleared counts, three rows of (0, 1, 0) at +0xC0, +0xD0 and +0xE0, a value at
// +0xF4 and one at +0x148, the shared setting at +0x150 (from the world, 0x1106E38's +0x844), its kind +0x14 (9 when
// flexible, else 1, with 4 added when it has lights), and then its lights and water found (SceneryModel::FindLightsAndWater,
// 0x86A430, with the last-but-one argument). Setup takes two points (+0x30, +0x3C) and a placement (+0x60 on, 16 floats) from
// its caller and marks two bounds unset (+0x16C, +0x17C: the largest float); Setup2 has no turn, the parts 0, 1, 2 at both
// +0x30 and +0x3C, and more cleared. Both give this.
namespace {
void scenery_model_common(uint32_t *m, uint32_t a, uint32_t b, uint32_t at_f4, uint32_t at_148, uint8_t flexible, uint8_t lights) {
    m[0] = 0xf78300, m[1] = 0xf782fc, m[2] = 0xf782e8;
    m[3] = a, m[4] = b;
    for (uint32_t at : {0x28u, 0x2cu, 0xa0u, 0xa8u, 0x100u, 0x144u, 0x14cu}) m[at / 4] = 0xffffffff;
    for (uint32_t at = 0x48; at <= 0x54; at += 4) m[at / 4] = 0;
    m[0xb0 / 4] = 0;
    for (uint32_t row = 0xc0; row <= 0xe0; row += 0x10) m[row / 4] = 0, m[row / 4 + 1] = 0x3f800000, m[row / 4 + 2] = 0;
    m[0xf4 / 4] = at_f4;
    ((uint8_t *)m)[0xf8] = ((uint8_t *)m)[0xf9] = 0;
    m[0xfc / 4] = m[0x104 / 4] = m[0x108 / 4] = 0;
    for (uint32_t at = 0x110; at <= 0x12c; at += 4) m[at / 4] = 0;
    m[0x148 / 4] = at_148;
    m[0x150 / 4] = *(const uint32_t *)(uintptr_t)(*(const uint32_t *)0x1106e38 + 0x844);
    m[0x180 / 4] = m[0x184 / 4] = 0;
    ((uint8_t *)m)[0x188] = 0;
    m[0x14 / 4] = (flexible ? 9 : 1) | (lights ? 4 : 0);
}
using FindLights = void(__thiscall *)(void *, uint32_t);
}   // namespace
static volatile long g_scenery_setups, g_scenery_setups2;
static uint32_t *__fastcall scenery_setup(uint32_t *m, void *, uint32_t a, uint32_t b, const uint32_t *placement, uint32_t at_a4,
                                          const uint32_t *p30, const uint32_t *p3c, uint8_t lights, uint32_t at_f4, uint8_t flexible,
                                          uint32_t find, uint32_t at_148) {
    g_scenery_setups++;
    scenery_model_common(m, a, b, at_f4, at_148, flexible, lights);
    m[0xa4 / 4] = at_a4;
    m[0x16c / 4] = m[0x17c / 4] = 0x7f7fffff;
    for (int k = 0; k < 3; k++) m[0x30 / 4 + k] = p30[k], m[0x3c / 4 + k] = p3c[k];
    for (int k = 0; k < 16; k++) m[0x60 / 4 + k] = placement[k];
    ((FindLights)0x86a430)(m, find);
    return m;
}
static uint32_t *__fastcall scenery_setup2(uint32_t *m, void *, uint32_t a, uint32_t b, uint8_t lights, uint32_t at_f4, uint8_t flexible,
                                           uint32_t find, uint32_t at_148) {
    g_scenery_setups2++;
    scenery_model_common(m, a, b, at_f4, at_148, flexible, lights);
    m[0xa4 / 4] = m[0x10c / 4] = 0;
    for (uint32_t at : {0x160u, 0x164u, 0x168u, 0x170u, 0x174u, 0x178u}) m[at / 4] = 0;
    for (int k = 0; k < 3; k++) m[0x30 / 4 + k] = m[0x3c / 4 + k] = k;
    for (int k = 0; k < 16; k++) m[0x60 / 4 + k] = k % 5 == 0 ? 0x3f800000 : 0;
    ((FindLights)0x86a430)(m, find);
    return m;
}
static const uint8_t scenery_setup_original[] = {0x6a, 0xff, 0x68, 0xe4, 0x22, 0xe6, 0x00};
static const uint8_t scenery_setup2_original[] = {0x6a, 0xff, 0x68, 0x84, 0x22, 0xe6, 0x00};
REWRITE("SceneryModel::Setup", 0x86d5e0, scenery_setup_original, &scenery_setup, &g_scenery_setups);
REWRITE("SceneryModel::Setup2", 0x86d3a0, scenery_setup2_original, &scenery_setup2, &g_scenery_setups2);

// ---- Window::ModeA63950(this) (0xA63950): sets a window's view placement for its mode, then lets its view part update ------
// The mode (+0x1FC): 0 to 2 a view tipped down about x (Matrix::RotateX, 0xC20830, from no turn at +0x200) and set back by
// a height and distance (+0x234, +0x238), with a flag set at +0x240 and two rates (0.1, 0.035) at +0x244 and +0x248; 3 the
// placement of no turn moved to (0.75, 0.5) the same way, the flag cleared and both rates 0.25; others leave it. Then the
// byte +0x1F8 cleared (only written when set), and the part at +0xC's sixth function goes on in its place (a tail call: what
// it gives, it gives).
namespace {
void window_view(uint8_t *self, uint32_t angle, uint32_t height, uint32_t back) {
    uint32_t *m = (uint32_t *)(self + 0x200);
    for (int k = 0; k < 16; k++) m[k] = k % 5 == 0 ? 0x3f800000 : 0;
    if (angle) ((void(__thiscall *)(void *, uint32_t))0xc20830)(m, angle);
    m[13] = height, m[14] = back;
}
}   // namespace
static volatile long g_window_modes;
extern "C" void __stdcall forever_window_mode(uint8_t *self) {
    g_window_modes++;
    uint32_t *const rates = (uint32_t *)(self + 0x244);
    const uint32_t mode = *(uint32_t *)(self + 0x1fc);
    switch (mode) {
        case 0: window_view(self, 0xbda0d97c, 0x40800000, 0xc1200000); break;
        case 1: window_view(self, 0xbea0d97c, 0x40e00000, 0xc1200000); break;
        case 2: window_view(self, 0xbea0d97c, 0x41200000, 0xc1700000); break;
        case 3:
            window_view(self, 0, 0x3f400000, 0x3f000000);
            self[0x240] = 0, rates[0] = rates[1] = 0x3e800000;
            break;
        default: break;
    }
    if (mode <= 2) self[0x240] = 1, rates[0] = 0x3dcccccd, rates[1] = 0x3d0f5c29;
    if (self[0x1f8]) self[0x1f8] = 0;
}
extern "C" __attribute__((naked)) void forever_window_mode_regs() {
    __asm__("pushl %ecx\n\tpushl %ecx\n\tcalll _forever_window_mode@4\n\tpopl %ecx\n\taddl $12, %ecx\n\tmovl (%ecx), %eax\n\tjmpl *20(%eax)");
}
static const uint8_t window_mode_original[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xfc, 0x01, 0x00, 0x00, 0x33, 0xdb};
REWRITE("Window::ModeA63950", 0xa63950, window_mode_original, (void *)&forever_window_mode_regs, &g_window_modes);

// ---- List::Copy9E1C50(this, from) (0x9E1C50): copies a list of placed points ----------------------------------------------
// The three dwords at +0 and the byte +0x10; then the entries (+0x14, 0x30 bytes each, +0x18 of them) resized to from's
// count (Array::Resize9E17E0) and each one's two points (+0 and +0x10, three dwords each) and value +0x20 copied (the rest of
// each entry kept); then +0x1C. ret 4.
static volatile long g_list_copies;
static void __fastcall list_copy(uint8_t *self, void *, const uint8_t *from) {
    g_list_copies++;
    for (int k = 0; k < 3; k++) ((uint32_t *)self)[k] = ((const uint32_t *)from)[k];
    self[0x10] = from[0x10];
    const int32_t n = *(const int32_t *)(from + 0x18);
    ((void(__thiscall *)(void *, int32_t))0x9e17e0)(self + 0x14, n);
    for (int32_t i = 0; i < n; i++) {
        const uint32_t *a = (const uint32_t *)(*(uint8_t *const *)(from + 0x14) + 0x30 * i);
        uint32_t *b = (uint32_t *)(*(uint8_t **)(self + 0x14) + 0x30 * i);
        for (int k : {0, 1, 2, 4, 5, 6, 8}) b[k] = a[k];
    }
    *(uint32_t *)(self + 0x1c) = *(const uint32_t *)(from + 0x1c);
}
static const uint8_t list_copy_original[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xe9, 0x56, 0x8b, 0x74, 0x24, 0x1c};
REWRITE("List::Copy9E1C50", 0x9e1c50, list_copy_original, &list_copy, &g_list_copies);

// ---- Stream::SetC553E0(on) (0xC553E0): turns the shared device stream on or off ---------------------------------------
// fastcall, on in cl. The state byte 0x13E6C9C must be the other way (the game stops at a breakpoint when it is not, then
// carries on). The device step 0xC55190 is told (cl), then the 32 stream slots from 0x13E6BB8 all take the shared part
// (0x13E6C98) when on, or 0 when off, and the state byte follows.
static volatile long g_stream_sets;
static void __fastcall stream_set(uint8_t on) {
    g_stream_sets++;
    uint8_t &state = *(uint8_t *)0x13e6c9c;
    if ((state != 0) == (on != 0)) asm volatile("int3");
    ((void(__fastcall *)(uint8_t))0xc55190)(on ? 1 : 0);
    const uint32_t value = on ? *(const uint32_t *)0x13e6c98 : 0;
    for (int k = 0; k < 32; k++) ((uint32_t *)0x13e6bb8)[k] = value;
    state = on ? 1 : 0;
}
static const uint8_t stream_set_original[] = {0x84, 0xc9, 0xa0, 0x9c, 0x6c, 0x3e, 0x01, 0x0f, 0x84};
REWRITE("Stream::SetC553E0", 0xc553e0, stream_set_original, &stream_set, &g_stream_sets);

// ---- Record::Make55A090(this) (0x55A090): a record of references -------------------------------------------------------
// References to no object at +0 and +0x1C (table 0xF30B3C) and at +0x9C and +0xB8 (0xF35618); an empty list at +0x38 (its
// end node at +0x44); a plain reference (0xF26AE0) to the null handle (Handle::Null) at +0x50; +0x64 to +0x6C cleared, the
// eight numbers +0x70 to +0x8C unset (-1), the byte +0x90 and +0x94, +0x98 cleared, the bytes +0xD4, +0xD5 cleared, the
// block +0x94 freed if there is one (there is not, just cleared), +0xD8 and +0xDC cleared. Gives this.
static volatile long g_record_makes2;
static uint8_t *__fastcall record_make2(uint8_t *self) {
    g_record_makes2++;
    uint32_t *const d = (uint32_t *)self;
    null_reference(d, 0xf30b3c);
    null_reference(d + 7, 0xf30b3c);
    uint32_t *const list = d + 0x38 / 4, *const end = d + 0x44 / 4;
    list[2] = 0, end[2] = 0, list[1] = 0;
    list[0] = (uint32_t)(uintptr_t)end;
    list[4] = (uint32_t)(uintptr_t)list;
    end[0] = 0;
    uint32_t *const plain = d + 0x50 / 4;
    plain[0] = 0xf26ae0;
    plain[4] = (uint32_t)(uintptr_t)plain;
    join_reference(plain, ((uint32_t * (*)())0x805750)());
    d[0x64 / 4] = d[0x68 / 4] = d[0x6c / 4] = 0;
    for (uint32_t at = 0x70; at <= 0x8c; at += 4) d[at / 4] = 0xffffffff;
    self[0x90] = 0;
    d[0x94 / 4] = d[0x98 / 4] = 0;
    null_reference(d + 0x9c / 4);
    null_reference(d + 0xb8 / 4);
    self[0xd4] = self[0xd5] = 0;
    if (d[0x94 / 4]) ((void(__cdecl *)(void *))0xbce010)((void *)(uintptr_t)d[0x94 / 4]), d[0x94 / 4] = 0;
    d[0x98 / 4] = 0;
    d[0xd8 / 4] = d[0xdc / 4] = 0;
    return self;
}
static const uint8_t record_make2_original[] = {0x6a, 0xff, 0x68, 0xc8, 0xe6, 0xe1, 0x00};
REWRITE("Record::Make55A090", 0x55a090, record_make2_original, &record_make2, &g_record_makes2);

// ---- Shapes::Find97B6F0(this, a, b) (0x97B6F0): the shape for a pair of keys, shared or new -------------------------------
// The same shapes as Shapes::SetCount97B040 (+0x48 points, +0x4C the shapes, +0x50 how many there is room for), with a stack
// of the unused ones' numbers (+0x54, +0x58 of them). A shape in use with both keys (+8, +0xC) gains a user (its first
// dword) and its number is given. Otherwise, with none unused, room for 32 more: both blocks made anew (a new shape's users
// and all from +0x10 to +0x50 cleared), the old shapes copied, the new numbers stacked from the last down, so the lowest is
// taken first, and the old blocks freed. Then the top unused shape is taken: one user, the keys, five cleared lists of a
// dword per point, the rest (+0x24 to +0x50) cleared, and the game's count of shapes made (0x1340B94) goes up. ret 8.
static volatile long g_shape_finds;
static int32_t __fastcall shapes_find(uint8_t *self, void *, uint32_t a, uint32_t b) {
    g_shape_finds++;
    struct Shape {
        int32_t users;
        uint32_t other, keys[2];
        uint32_t *lists[5];
        uint32_t rest[12], last;
    };
    static_assert(sizeof(Shape) == 0x58, "a shape is 0x58 bytes");
    const Alloc8d take = (Alloc8d)0xbcdfd0;
    const Free8 drop = (Free8)0xbce010;
    const int32_t &points = *(int32_t *)(self + 0x48);
    Shape *&shapes = *(Shape **)(self + 0x4c);
    int32_t &room = *(int32_t *)(self + 0x50);
    int32_t *&unused = *(int32_t **)(self + 0x54);
    int32_t &left = *(int32_t *)(self + 0x58);

    for (int32_t i = 0; i < room; i++) {
        Shape &s = shapes[i];
        if (s.users > 0 && s.keys[0] == a && s.keys[1] == b) {
            s.users++;
            return i;
        }
    }
    if (left <= 0) {
        Shape *const old_shapes = shapes;
        int32_t *const old_unused = unused;
        const int32_t more = room + 32;
        shapes = (Shape *)take((uint32_t)more * sizeof(Shape));
        for (int32_t i = 0; shapes && i < more; i++) {
            shapes[i].users = 0;
            for (auto &list : shapes[i].lists) list = nullptr;
            for (uint32_t &v : shapes[i].rest) v = 0;
        }
        unused = (int32_t *)take((uint32_t)more * 4);
        for (int32_t i = 0; i < room; i++) shapes[i] = old_shapes[i];
        for (int32_t i = more - 1; i >= room; i--) {
            shapes[i].users = 0;
            unused[left++] = i;
        }
        drop(old_shapes);
        drop(old_unused);
        room = more;
    }
    const int32_t number = unused[--left];
    Shape &s = shapes[number];
    s.users = 1;
    s.keys[0] = a, s.keys[1] = b;
    for (auto &list : s.lists) list = (uint32_t *)take((uint32_t)points * 4);
    for (int32_t i = 0; i < points; i++)
        for (uint32_t *list : s.lists) list[i] = 0;
    for (uint32_t &v : s.rest) v = 0;
    ++*(uint32_t *)0x1340b94;
    return number;
}
static const uint8_t shapes_find_original[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0xd9, 0x8b, 0x73, 0x50};
REWRITE("Shapes::Find97B6F0", 0x97b6f0, shapes_find_original, &shapes_find, &g_shape_finds);
