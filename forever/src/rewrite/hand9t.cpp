// Two long texts: what a thing's levels of detail are, and a pixel shader for the old way of mixing textures.
#include "growing_text.h"
#include "shader_matrices.h"

namespace {
template <class T> T &at(void *object, uint32_t offset) { return *(T *)((uint8_t *)object + offset); }

// ---- Scenery::DescribeDetail: the levels of detail of a thing (a debugging label): what each is, its triangles and what part
// of the first's and the one before's they are, with a mark at the one for this distance and at the one shown; its
// particles; and lines round the triangles of the see-through parts of the level for this distance, in their order. ----
struct Corner {
    float at[3];
    uint8_t unknown[0x18];
};
struct MeshPart {
    uint8_t unknown[0xc];
    int32_t sorted;            // +0xc: 2 when listed for six directions
    uint8_t unknown_10[0xc];
    int32_t indices;           // +0x1c
    const Corner *corners;     // +0x20
    const int32_t *index;      // +0x24: along x, y and z
};
static_assert(sizeof(Corner) == 0x24, "layout");
struct Level {
    enum Kind { kStill, kBillboard, kNamed, kBones, kFlat };
    int32_t kind;
    uint32_t unknown;
    uint8_t *still;            // +0x8
    uint32_t unknown_c;
    uint8_t *bones, *posed;    // +0x10
    uint8_t unknown_18[0x20];
    float seen_to;             // +0x38
};
struct Detail {
    uint8_t unknown[0x14];
    int32_t count;             // +0x14
    Level **levels;            // +0x18
};
struct Emitters {
    uint8_t unknown[0x18];
    int32_t which[2];          // +0x18
};
struct Scenery {
    uint8_t unknown[0xc];
    Detail *detail;            // +0xc
    int32_t group;             // +0x10
    uint32_t unknown_14;
    int32_t named[0x12];       // +0x18: by level
    Matrix placed;             // +0x60
    uint8_t unknown_a0[0x78];
    const Emitters *emitters;  // +0x118
    int32_t emitter_count;     // +0x11c
};
static_assert(__builtin_offsetof(Level, seen_to) == 0x38 && __builtin_offsetof(Scenery, placed) == 0x60 && __builtin_offsetof(Scenery, emitters) == 0x118, "layout");

void add_number(GrowingWide &text, int32_t n) {
    char digits[16];
    ((char *(__cdecl *)(int32_t, char *, int32_t))0xde07de)(n, digits, 10);
    text.add_made(digits);
}
const float *eye_now() {
    uint8_t *views = *(uint8_t **)0x13429a8;
    if (!views) views = ((uint8_t * (__cdecl *)())0xa63450)();
    uint8_t *view = at<uint8_t *>(views, 0x48);
    return &at<float>(view ? view : views + 0x200, 0x160);
}
int32_t level_for(const Scenery *s, float away) {
    const Detail *d = s->detail;
    for (int32_t k = 0; k < d->count; k++) {
        const float to = d->levels[k]->seen_to;
        Exact limit = (Exact)to * ((const float *)0x10f087c)[s->group] * *(const float *)0x10f093c;
        if (k != d->count - 1) {
            const Exact other = (Exact)((const float *)0x10f07c0)[s->group] * to * *(const float *)0x10f0938;
            if (other < limit) limit = kept(other);
        }
        if (away < limit) return k;
    }
    return d->count > 0 ? d->count : 0;
}
bool has_sorted(const uint8_t *mesh, uint32_t count_at) {
    const int32_t count = *(const int32_t *)(mesh + count_at);
    MeshPart *const *parts = *(MeshPart *const *const *)(mesh + count_at + 4);
    for (int32_t k = 0; k < count; k++)
        if (parts[k]->sorted == 2) return true;
    return false;
}
enum : uint32_t { kName = 0xf78264, kIsStill = 0xf7825c, kSorts = 0xf78254, kIsFlat = 0xf78248, kIsBones = 0xf78240, kIsNamed = 0xf78238, kIsBillboard = 0xf78230, kIsOther = 0xf78224, kBeforeCount = 0xf3a648, kAfterCount = 0xf7821c, kLine = 0xf26490, kBeforePart = 0xf28e90, kAfterPart = 0xf78218, kTooNear = 0xf781f0, kFitting = 0xf2e7a4, kShown = 0xf286f4, kBeforeDrops = 0xf27cb4, kAfterDrops = 0xf781dc };

int32_t add_kind(GrowingWide &text, const Scenery *s, int32_t k) {
    const Level *l = s->detail->levels[k];
    switch (l->kind) {
    case Level::kStill:
    case Level::kBones: {
        const bool still = l->kind == Level::kStill;
        text.add_made(still ? kIsStill : kIsBones);
        const uint8_t *mesh = still ? l->still : l->bones;
        const int32_t triangles = *(const int32_t *)(mesh + 0x1c) / 3;
        if (has_sorted(mesh, 0x24)) text.add_made(kSorts);
        return triangles;
    }
    case Level::kBillboard: text.add_made(kIsBillboard); return 0;
    case Level::kNamed:
        text.add_made(kIsNamed);
        if (s->named[k] != -1) {
            const uint8_t *thing = ((const uint8_t *(__thiscall *)(void *, int32_t))0x40be00)(*(void **)0x10ffa14, s->named[k]);
            if (thing[0x114]) text.add_made(kSorts);
        }
        return 0;
    case Level::kFlat: text.add_made(kIsFlat); return 2;
    default: text.add_made(kIsOther); return 0;
    }
}
template <int ORDER> void place(const Matrix &m, const float *v, float *to) {
    for (int c = 0; c < 3; c++) to[c] = (float)(summed<ORDER>((Exact)v[0] * m[0][c], (Exact)v[1] * m[1][c], (Exact)v[2] * m[2][c]) + m[3][c]);
}
// each triangle's sides, whiter the later it is drawn
void show_sorted(const uint8_t *mesh, uint32_t count_at, const Matrix &placed, int32_t way, bool still) {
    for (int32_t p = 0; p < *(const int32_t *)(mesh + count_at); p++) {
        const MeshPart *part = (*(MeshPart *const *const *)(mesh + count_at + 4))[p];
        if (part->sorted != 2) continue;
        const bool back = way >= 3;   // (the same list from its end)
        const int32_t *index = part->index + (back ? way - 3 : way) * part->indices;
        if (back) index += part->indices - 3;
        for (int32_t k = 0; k < part->indices / 3; k++, index += back ? -3 : 3) {
            float corner[3][4];
            for (int c = 0; c < 3; c++) {
                const float *from = part->corners[index[c]].at;
                if (still == (c == 0)) place<21>(placed, from, corner[c]);
                else place<210>(placed, from, corner[c]);
            }
            const uint32_t light = (uint32_t)whole((Exact)k / (Exact)(part->indices / 3 - 1) * 255.0f);
            const uint32_t colour = ((0xffffff00u | light) << 8 | light) << 8 | light;
            for (int c = 0; c < 3; c++) {
                void *lines = ((void *(__cdecl *)())0x481560)();
                ((void(__thiscall *)(void *, const float *, const float *, uint32_t, uint32_t))0x481620)(lines, corner[c], corner[(c + 1) % 3], colour, colour);
            }
        }
    }
}
volatile long g_details_described;
TextBlock **__fastcall describe_detail(Scenery *s, void *, TextBlock **to, uint32_t) {
    g_details_described++;
    const float *eye = eye_now();
    const float *here = s->placed[3];
    float away_by[4];
    away_by[0] = kept((Exact)here[0] - eye[0]);
    const Exact dy = (Exact)here[1] - eye[1], dz = (Exact)here[2] - eye[2];
    away_by[1] = (float)dy, away_by[2] = (float)dz;
    const float away = kept(root(((Exact)away_by[0] * away_by[0] + dy * dy) + dz * dz));
    const int32_t fitting = level_for(s, away);
    int32_t shown = -1;
    {
        uint8_t other, how;
        uint32_t last, more[0x20];
        ((void(__thiscall *)(const Scenery *, int32_t, float, uint8_t *, void *, int32_t *, uint8_t *, uint32_t *))0x8611a0)(s, fitting, away, &other, more, &shown, &how, &last);
    }
    GrowingWide text;
    ((void *(__fastcall *)(TextBlock **, const Detail *))0xbdb590)(&text.block, s->detail);
    text.add_made(kName);

    int32_t first = 0, before = 0;
    for (int32_t k = 0; k < s->detail->count; k++) {
        const int32_t triangles = add_kind(text, s, k);
        text.add_made(kBeforeCount), add_number(text, triangles), text.add_made(kAfterCount);
        if (k == 0) {
            first = triangles;
            text.add_made(kLine);
        } else {
            const float part = kept((Exact)(float)triangles / (Exact)first * 100.0f);
            Exact up = part;   // rounded up
            __asm__("frndint" : "+t"(up));
            if (!(part <= up)) up += 1.0f;
            text.add_made(kBeforePart), add_number(text, whole(kept(up))), text.add_made(kAfterPart);
            if ((Exact)(float)triangles / (Exact)before > 0.6f) text.add_made(kTooNear);
        }
        if (k == fitting) text.add_made(kFitting);
        else if (k == shown) text.add_made(kShown);
        before = triangles;
    }
    if (fitting >= 0 && fitting < s->detail->count) {
        const Level *l = s->detail->levels[fitting];
        if (l->kind == Level::kStill || l->kind == Level::kBones) {
            const int32_t way = ((int32_t(__fastcall *)(const float *, const Matrix *))0x8a08e0)(away_by, &s->placed);
            if (l->kind == Level::kStill) show_sorted(l->still, 0x24, s->placed, way, true);
            else show_sorted(l->posed, 0x44, s->placed, way, false);
        }
    }
    int32_t drops = 0;
    void *const sprays = *(void **)0x133a380;
    for (int32_t k = 0; k < s->emitter_count; k++)
        for (int32_t which : s->emitters[k].which) drops += ((int32_t(__thiscall *)(void *, int32_t))0x94e000)(sprays, which);
    if (drops > 0) text.add_made(kBeforeDrops), add_number(text, drops), text.add_made(kAfterDrops);
    *to = text.shared();
    return to;
}
const uint8_t describe_detail_original[] = {0x53, 0x8b, 0xdc, 0x83, 0xec, 0x08, 0x83, 0xe4, 0xf0, 0x83, 0xc4, 0x04, 0x55, 0x8b, 0x6b, 0x04, 0x89, 0x6c, 0x24, 0x04, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0x3f, 0x1d, 0xe6, 0x00};
REWRITE("Scenery::DescribeDetail", 0x865c40, describe_detail_original, describe_detail, &g_details_described);

// ---- ShaderCache::MakeStages: writes and compiles a pixel shader that does what Direct3D's old texture stages would. ----
struct Stage {                 // (as D3DTEXTURESTAGESTATETYPE has them)
    uint8_t result;            // D3DTA_*; 0 after the last stage
    struct {
        uint8_t operation;     // D3DTOP_*
        uint8_t third, first, second;   // what it takes
    } __attribute__((packed)) colour, alpha;
    uint8_t unknown[2];
};
struct Stages {
    uint32_t shines;           // the specular colour is added at the end
    Stage stage[4];
};
static_assert(sizeof(Stage) == 0xb && sizeof(Stages) == 0x30, "layout");
enum Used : uint32_t { kDiffuse = 1, kSpecular = 2, kFactor = 4, kFactorScaled = 8, kTexture0 = 0x10 };

uint32_t used_by(uint8_t source, uint32_t stage) {
    switch (source & 0xf) {
    case 0: return kDiffuse;
    case 1: return stage ? 0 : kDiffuse;   // (what the stage before made)
    case 2: return kTexture0 << stage;
    case 3: return kFactor;
    case 4: return kSpecular;
    default: return 0;
    }
}
struct Operand {
    char name[8], inverted[8];
    bool write(uint8_t source, uint32_t stage, bool with_inverted = true) {
        return ((uint8_t(__fastcall *)(uint8_t, uint32_t, char *, char *))0xcb1e50)(source, stage, name, with_inverted ? inverted : nullptr);
    }
};
template <class... A> void add_line(GrowingBytes &text, uint32_t format, A... a) {
    char line[0x40];
    ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(line, (const char *)format, a...);
    add_c_text(text, line);
}
// One stage's colour or alpha; false for what can't be done
struct StageWriter {
    GrowingBytes &text;
    uint32_t &used;
    const Stage &stage;
    uint32_t number;
    bool colour_goes_on, paired;

    bool write(bool alpha) {
        enum { kModulate = 4, kBlends = 12, kMostOperation = 26 };
        const bool dot = stage.colour.operation == 0x18;
        char to[8];
        const bool second_result = stage.result == 5;
        static const uint32_t kResults[2][3] = {{0xfc0cbc, 0xfc0cc4, 0xfc0ccc}, {0xfc0cd4, 0xfc0cdc, 0xfc0ce4}};   // r0 and r1: .rgb, .rgba, .a
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, (const char *)kResults[second_result][alpha ? 2 : dot]);
        const auto &does = alpha ? stage.alpha : stage.colour;
        Operand first, second, third, before, texture;
        const uint32_t first_uses = used_by(does.first, number), second_uses = used_by(does.second, number), third_uses = used_by(does.third, number);
        if (!first.write(does.first, number) || !second.write(does.second, number) || !third.write(does.third, number)) return false;
        before.name[0] = 0;
        if (number > 0 && !before.write(alpha ? stage.result | 0x20 : stage.result, number - 1, false)) return false;
        if (!texture.write(2, number)) return false;
        if (alpha && paired) text.add_made(0xfc0cb8);   // '+'

        const char *const r = to, *const a = first.name, *const b = second.name, *const c = third.name;
        const uint32_t both = first_uses | second_uses;
        switch (does.operation) {
        case 1:   // disabled: not the alpha alone
            if (alpha) return !colour_goes_on;
            colour_goes_on = paired = false;
            return true;
        case 2: add_line(text, 0xfc0cac, r, a), used |= first_uses; return true;
        case 3: add_line(text, 0xfc0cac, r, b), used |= second_uses; return true;
        case 4: add_line(text, 0xfc0c9c, r, a, b), used |= both; return true;
        case 5: add_line(text, 0xfc0c88, r, a, b), used |= both; return true;
        case 6: add_line(text, 0xfc0c74, r, a, b), used |= both; return true;
        case 7: add_line(text, 0xfc0c64, r, a, b), used |= both; return true;
        case 8: add_line(text, 0xfc0c4c, r, a, b), used |= both; return true;
        case 9: add_line(text, 0xfc0c34, r, a, b), used |= both; return true;
        case 10: add_line(text, 0xfc0c24, r, a, b), used |= both; return true;
        case 11: add_line(text, 0xfc0c10, r, b, first.inverted, a), used |= both; return true;
        case 12: add_line(text, 0xfc0bf8, r, a, b), used |= both | kDiffuse; return true;
        case 13: add_line(text, 0xfc0be0, r, texture.name, a, b), used |= both | kTexture0 << number; return true;
        case 14: add_line(text, 0xfc0be0, r, (const char *)0xfc0bdc, a, b), used |= both | kFactor; return true;
        case 15: add_line(text, 0xfc0be0, r, before.name, a, b), used |= both | kFactor; return true;
        case 16: add_line(text, 0xfc0bc4, r, a, b), used |= both | (number == 0); return true;
        case 18: case 19: case 20: case 21:   // for a colour only
            if (alpha) return false;
            add_line(text, does.operation & 1 ? 0xfc0b94 : 0xfc0bac, r, does.operation < 20 ? a : first.inverted, b, a), used |= both;
            return true;
        case 24:   // a dot product, which makes the alpha too
            if (alpha) return true;
            if (does.first == 3) add_line(text, 0xfc0b7c, r, (const char *)0xfc0b90, b), used |= second_uses | kFactorScaled;
            else if (does.second == 3) add_line(text, 0xfc0b68, r, a, (const char *)0xfc0b90), used |= first_uses | kFactorScaled;
            else add_line(text, 0xfc0b50, r, a, b), used |= both;
            return true;
        case 25: add_line(text, 0xfc0c10, r, a, b, c), used |= both | third_uses; return true;
        case 26: add_line(text, 0xfc0b3c, r, c, a, b), used |= both | third_uses; return true;
        default: return false;
        }
    }
};
template <class F, class... A> auto com_call(void *object, int which, A... a) { return ((F)(*(void ***)object)[which])(object, a...); }
void *com_bytes(void *buffer) { return com_call<void *(__stdcall *)(void *)>(buffer, 3); }
void com_release(void *buffer) { com_call<uint32_t(__stdcall *)(void *)>(buffer, 2); }

volatile long g_stages_made;
void *__fastcall make_stages(void *cache, void *, const Stages *stages, uint32_t *uses) {
    g_stages_made++;
    at<int32_t>(cache, 0x10)++;
    auto nothing = [] { return ((TextBlock * (__fastcall *)(uint8_t))0xbd0520)(1); };
    GrowingBytes textures(nothing()), body(nothing());
    uint32_t used = 0;
    for (uint32_t k = 0; k < 4 && stages->stage[k].result; k++) {
        const bool dot = stages->stage[k].colour.operation == 0x18;
        StageWriter writer{body, used, stages->stage[k], k, true, !dot};
        if (!writer.write(false) || (!dot && !writer.write(true))) {
            let_go(body.handed_over());
            return nullptr;
        }
    }
    if (stages->shines) add_c_text(body, (const char *)0xfc0b28), used |= kSpecular;
    for (uint32_t k = 0; k < 4; k++)
        if (used & kTexture0 << k) add_line(textures, 0xfc0b1c, k);

    GrowingBytes all(made_by(0xbcfb10, (const char *)0xfc0b10));
    all.add(textures), all.add(body);
    void *code = nullptr, *shader = nullptr;
    if (((uint8_t(__thiscall *)(void *, TextBlock **, void **))0xcb1d50)(cache, &all.block, &code) && code) {
        void *table = nullptr;
        ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, void **))0xcfa130)(com_bytes(code), 0, 0, &table);
        if (table) {
            ((void(__thiscall *)(void *, void *))0xcba1f0)(cache, com_bytes(table));
            com_release(table);
        }
        *uses = used;
        shader = ((void *(__thiscall *)(void *, void *))0xcb2fa0)(cache, com_bytes(code));
        com_release(code);
    }
    let_go(all.handed_over()), let_go(body.handed_over());
    return shader;
}
const uint8_t make_stages_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xa8, 0x5e, 0xea, 0x00};
REWRITE("ShaderCache::MakeStages", 0xcb3320, make_stages_original, make_stages, &g_stages_made);
}   // namespace
