// A file in a list as it is drawn, a panel with its pictures, a seller's model loaded with all that flies from it
// (tested by tools/equiv/tests/repeats_zzzzzzzp.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "language_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzp;

enum : uint32_t { FILLED_WITH = 0x694e90, PICTURE_PUT = 0x6950b0, PICTURE_WHOLE = 0x6957f0, COPIED = 0xbe7450, DRAWN_FIRST = 0x6ace50, LETTERS = 0x1302bd8, FONT = 0x13037e0 };
struct Spot { float x, y; };
Rect copied(const Rect &from) {
    Rect to;
    tell(COPIED, &to, &from);
    return to;
}

// ---- 0x41fca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct File {
    uint32_t unknown00;
    int32_t across, down, picture;   // (its size, and which picture)
    uint32_t left;
    float bottom, right, top;        // (the part of the picture)
    uint8_t has_picture, unknown21[3], is_folder, unknown25[7];
};
static_assert(sizeof(File) == 0x2c && offsetof(File, has_picture) == 0x20 && offsetof(File, is_folder) == 0x24);
constexpr int32_t ICON = 64;
Rect above_name(uint8_t *self, int32_t across, int32_t down) {   // in the middle of where an icon may be
    const Exact top = high(self) - (Exact)(down + ICON) * 0.5f, left = (wide(self) - across) * 0.5f;
    return {kept(left), kept(top), kept(left + across), kept(down + top)};
}
void __fastcall file_drawn(uint8_t *self) {
    g_repeats_zzzzzzzp++;
    enum : uint32_t { LIST = 0xd4, WHICH = 0xd8, IS_CHOSEN = 0xdc, ITS_PICTURES = 0x110, ITS_FILES = 0x118, NAME_OF = 0x420590, TIP_PUT = 0x6ae070, CUT = 0x69a000, MEASURED = 0x692710, WRITTEN = 0x695220 };
    enum : uint32_t { PALE = 0xffb2b2e5, DARK = 0xff19197f, WHITE = 0xffffffff, BLACK = 0xff000000 };
    of(DRAWN_FIRST, self);
    const auto filled = [](const Rect &where, uint32_t colour) {
        const Rect drawn = copied(where);
        tell(FILLED_WITH, writer_there(), &drawn, &colour);
    };
    if (in<uint8_t>(self, IS_CHOSEN)) {   // in a frame
        static const struct { float inset, top, narrower, lower; uint32_t colour; } FRAMES[] = {{0, 6, 0, 6, DARK}, {2, 8, 4, 10, PALE}, {3, 9, 6, 12, DARK}};
        for (const auto &frame : FRAMES)
            filled({frame.inset, frame.top, kept(wide(self) - frame.narrower + frame.inset), kept(high(self) - frame.lower + frame.top)}, frame.colour);
    }
    if (in<int32_t>(self, WHICH) < 0) return;
    const File &file = in<const File *>(in<void *>(self, LIST), ITS_FILES)[in<int32_t>(self, WHICH)];
    {
        const Exact top = high(self) - 64.0f, left = (wide(self) - 64.0f) * 0.5f;
        filled({kept(left), kept(top), kept(left + 64.0f), kept(top + 64.0f)}, PALE);
    }
    Text name;
    tell(NAME_OF, self, &name.block, &file);
    const bool is_back = same_text(name.block, "..");
    if (is_back) {
        const GameTextRef up("AdMenu_DirUp");
        let_go(name.block);
        name.block = wide_or_none(up.chars);
    }
    tell(TIP_PUT, self, &name.block);
    const auto letters = [] { return at(LETTERS); };
    const auto font = [] { return at(FONT); };
    {
        const uint32_t size[] = {letters(), letters()};
        Text shorter;
        text_shared(name.block, *tell<TextBlock *const *>(CUT, writer_there(), &shorter.block, &name.block, font(), kept(wide(self)), size));
    }
    Spot size;
    tell(MEASURED, writer_there(), &size, &name.block, font(), letters(), letters(), 0u);
    {
        const Exact wider = (Exact)size.x + 3.0f, top = (high(self) - 64.0f - size.y) * 0.5f, left = (wide(self) - size.x) * 0.5f;
        const Rect drawn = copied({kept(left), kept(top), kept(left + wider), kept((Exact)size.y + top + 3.0f)});
        const uint32_t ink = in<uint8_t>(self, IS_CHOSEN) ? WHITE : BLACK;
        tell(WRITTEN, writer_there(), &drawn, &name.block, &ink, font(), letters(), letters(), 0u, 0u, 0u, 0u);
    }
    if (file.is_folder) {
        enum : uint32_t { ITS = 4, ITS_PART = 0xc, PART = 4, PART_WIDE = 0x10, PART_HIGH = 0x14 };
        void *picture;
        {
            Found found;
            picture = in<void *>(tell<void *>(0x41cb90, &found, is_back ? "CustObj_FolderBack" : "CustObj_Folder", (uint32_t)TEXTS, 1u), 8);
        }
        void *const part = in<void *>(in<void *>(picture, ITS_PART), PART), *const its = in<void *>(picture, ITS);
        const int32_t across = whole(in<float>(part, PART_WIDE)), down = whole(in<float>(part, PART_HIGH));
        const Rect drawn = copied(above_name(self, across, down));
        tell(PICTURE_PUT, writer_there(), &drawn, its, in<void *>(in<void *>(picture, ITS_PART), PART), 0u, 0u);
    } else if (file.has_picture) {
        void *const picture = in<void **>(in<void *>(self, LIST), ITS_PICTURES)[file.picture];
        if (!picture) return;
        const struct { uint32_t left; float top, right, bottom; } part = {file.left, file.top, file.right, file.bottom};
        const Exact shape = (Exact)file.across / file.down;
        const float shape_kept = kept(shape);
        const auto most = [](int32_t size) { return size < ICON ? size : ICON; };
        const int32_t across = most(whole(shape * 64.0f)), down = most(whole(64.0f / (Exact)shape_kept));
        const Rect drawn = copied(above_name(self, across, down));
        tell(PICTURE_PUT, writer_there(), &drawn, picture, &part, 0u, 0u);
    }
}

// ---- 0xa45a20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const Spot &size_of(void *picture) { return in<Spot>(in<void *>(picture, 0xc), 8); }
constexpr float OF_HIGH = 0.00130208337f, OF_WIDE = 0.0009765625f;   // (a screen of 1024 by 768)
void __fastcall panel_drawn(uint8_t *self) {
    g_repeats_zzzzzzzp++;
    enum : uint32_t { HAS_LOGO = 0xfd, HAS_SIGNS = 0xfc, SIGNS_HIDDEN = 0xfe, SIGN = 0x114, OTHER_SIGN = 0x118, SIGN_TIME = 0x11c, IS_CROSS = 0x120, SIGN_PICTURE = 8 };
    const uint32_t white = 0xffffffff;
    of(DRAWN_FIRST, self);
    const auto put_there = [&white](const Rect &where, void *picture) { tell(PICTURE_WHOLE, writer_there(), &where, picture, &white, 0u); };
    if (in<uint8_t>(self, IS_CROSS)) {   // four pictures around a point
        enum : uint32_t { LEFT_BELOW = 0x1300b5c, RIGHT_BELOW = 0x13028ac, LEFT_ABOVE = 0x12fca64, RIGHT_ABOVE = 0x12fd97c };
        const Spot &size = size_of(at<void *>(LEFT_ABOVE));
        const float tall = kept(high(self) * OF_HIGH);
        const Exact x = wide(self) * OF_WIDE * 734.0f, y = (Exact)tall * 527.0f;
        const float across = kept(wide(self) * OF_WIDE * size.x), down = kept((Exact)tall * size.y);
        const float left = kept(x - across), above = kept(y - down), right = kept(across + x), below = kept(down + y), middle = kept(x), level = kept(y);
        put_there({left, level, middle, below}, at<void *>(LEFT_BELOW));
        put_there({middle, level, right, below}, at<void *>(RIGHT_BELOW));
        put_there({left, above, middle, level}, at<void *>(LEFT_ABOVE));
        put_there({middle, above, right, level}, at<void *>(RIGHT_ABOVE));
        return;
    }
    enum : uint32_t { BELOW = 0x1304ebc, ABOVE = 0x1300f4c, BESIDE = 0x12fecbc };
    const Exact third = high(self) * 0.333333343f;
    put_there({0, kept(third), kept(wide(self) * 0.5f), kept(high(self))}, at<void *>(BELOW));
    put_there({0, 0, kept(wide(self) * 0.5f), kept(third)}, at<void *>(ABOVE));
    put_there({kept(wide(self) * 0.5f), 0, kept(wide(self)), kept(third - high(self) * OF_HIGH)}, at<void *>(BESIDE));
    if (in<uint8_t>(self, HAS_LOGO)) {
        enum : uint32_t { LOGO = 0x12f9f08, LOGO_CHINESE = 0x13029d8, LOGO_SIMPLE_CHINESE = 0x12fdb34 };
        const auto is_language = [](const char *name) {
            const Text now(language());
            return same_text(now.block, name);
        };
        uint32_t logo = LOGO;
        if (is_language("Chinese")) logo = LOGO_CHINESE;
        else if (is_language("SChinese")) logo = LOGO_SIMPLE_CHINESE;
        void *const picture = in<void *>(&at(logo), 8);
        const Spot &size = size_of(picture);
        const float tall = kept(high(self) * OF_HIGH);
        const Exact x = wide(self) * OF_WIDE * 0.0f, y = (Exact)tall * 750.0f, down = (Exact)size.y * tall;
        const float across = kept(wide(self) * OF_WIDE * size.x);
        put_there({kept(x), kept(y - down), kept(across + x), kept(y)}, picture);
    }
    if (!in<uint8_t>(self, HAS_SIGNS) || !in(self, SIGN) || in<uint8_t>(self, SIGNS_HIDDEN)) return;
    enum : uint32_t { PLACE_OF = 0xa45310, SIZED = 0xa455d0, SCALES = 0x1103c58 };
    const auto picture_of = [self](uint32_t which) { return in<void *>(in<void *>(self, which), SIGN_PICTURE); };
    const auto sized = [self](const Spot &size, float times) {
        Spot room;
        const Spot &its = *tell<const Spot *>(SIZED, self, &room, &size);
        return Spot{kept((Exact)times * its.x), kept((Exact)times * its.y)};
    };
    Spot from;
    tell(PLACE_OF, self, &from, 0.0f, 74.0f);
    Rect where;
    {
        const Spot whole_size = size_of(picture_of(SIGN));
        const Spot size = sized(whole_size, in(self, OTHER_SIGN) ? 0.75f : 1.0f);
        where = {from.x, from.y, kept((Exact)from.x + size.x), kept((Exact)from.y + size.y)};
        put_there(where, picture_of(SIGN));
    }
    if (!in(self, OTHER_SIGN)) return;
    const Spot size = sized(size_of(picture_of(OTHER_SIGN)), 0.75f);
    const Exact grown = (Exact)in<float>(self, SIGN_TIME) * 3.33333325f;   // (it comes a little larger, and settles)
    const float grown_kept = kept(grown);
    Exact share = 1;
    if (!(grown > 1.0f)) {
        of(0x436d40, at<void *>(SCALES));
        share = raised(grown_kept, 0.5);
    }
    const Exact times = (1.0f - share) * 0.100000001f + 1.0f;
    const float across = kept(times * size.x);
    const Exact down = times * size.y, inset = ((Exact)size.x - across) * 0.5f;
    const Rect to = {kept(inset), from.y, kept(inset + across), kept(down + from.y)};
    tell(COPIED, &where, &to);
    put_there(where, picture_of(OTHER_SIGN));
}

// ---- 0x831d20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Vendor : uint32_t {
    SHOWN_AS = 0x68, HOW = 0x7c, MODEL = 0x84, DESIGN = 0x9c, STANDS_X = 0xa0, STANDS_Y = 0xa4, STANDS_Z = 0xa8, TURNED = 0xac, LEVEL = 0xb0, COLOURS = 0xcc, OTHER_COLOURS = 0xd8, HIGHER = 0xe8, MATRIX = 0xf0, IS_FREE = 0x130, IS_HIDDEN = 0x131, LIGHT = 0x148,
    LIT_AS = 0x15c, SELLER = 0x174, SELLER_AT = 0x190, SPARKS = 0x194, MANY_SPARKS = 0x198, FIREWORKS = 0x19c, MANY_FIREWORKS = 0x1a0, KIND_NAME = 0x1b0, SKIN = 0x1b8, A_LIGHT = 0x1103b60, A_SELLER = 0x130ab8c, SKINS = 0x1106e38, BONE_BY_NAME = 4
};
struct FlyingFrom {   // (between two bones)
    uint8_t reference[0x14];
    void *its;
    uint32_t start, start_way, end, end_way;
};
static_assert(sizeof(FlyingFrom) == 0x28);
struct Firework { uint32_t start, start_way, end, end_way, more[0x20]; };
static_assert(sizeof(Firework) == 0x90);
constexpr int32_t NONE = -1;
int32_t skins_version(uint8_t *self) {
    enum : uint32_t { VERSION = 8, SKINS_OF = 0xe8 };
    void *const design = in<void *>(self, DESIGN);
    return (int32_t)(in(design, VERSION) & 0xffff0000) >= 0x20000 ? in<int32_t>(design, SKINS_OF) : NONE;
}
void *kind_of(uint8_t *self, int32_t which) {
    enum : uint32_t { MANY_KINDS = 0x50, KINDS = 0x54 };
    void *const design = in<void *>(self, DESIGN);
    return in<void **>(design, KINDS)[which < in<int32_t>(design, MANY_KINDS) ? which : 0];
}
void *model_of(uint8_t *self) { return in<void *>(self, MODEL); }
int32_t bone_named(uint8_t *self, const Text &name) { return ask<int32_t>(model_of(self), BONE_BY_NAME, &name.block, 0u); }
uint32_t bone_put(uint8_t *self, int32_t bone, uint32_t *way) { return tell<uint32_t>(0x8619e0, model_of(self), bone, way); }
void numbered(char *to, const char *few, const char *many, int32_t i) { ((void(__cdecl *)(char *, const char *, int32_t))0xddcdb5)(to, i > 9 ? many : few, i); }
void skin_found(uint8_t *self) {
    enum : uint32_t { SKINS_ALL = 0x84c, FIND = 0x45ef10, SKIN_OF = 0x463530, SKIN_PUT = 0x82af50, LOOK = 0x827eb0, LOOK_MODEL = 0xcc, LOOK_KIND = 0x48, HAS_NONE = 0x12 };
    const int32_t version = skins_version(self);
    const int32_t skin = tell<int32_t>(FIND, at<uint8_t *>(SKINS) + SKINS_ALL, in(self, KIND_NAME), version);
    in<int32_t>(self, SKIN) = skin;
    if (skin < 0 || in(in<void *>(of<void *>(LOOK, self), LOOK_MODEL), LOOK_KIND) == HAS_NONE) return;
    const int32_t its_version = skins_version(self);
    tell(SKIN_PUT, self, tell<uint32_t>(SKIN_OF, at<void *>(SKINS), in(self, SKIN), its_version));
}
void model_made(uint8_t *self, int32_t which) {
    enum : uint32_t { BY_LEVEL = 0x85cc50, BY_GROUND = 0x85db30, DESIGN_HOW = 4, IS_FLAT = 0x20, KIND_LIT = 3, MODEL_SIZE = 0x190, MAKER = 0x86d5e0, USED_SKIN = 0x844, DESIGN_IS = 0x48, MODEL_SKIN = 0x150 };
    using Placed = const Matrix *(__fastcall *)(Matrix *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    void *const design = in<void *>(self, DESIGN);
    const bool is_level = in<uint8_t>(self, IS_FREE) || (in(design, DESIGN_HOW) & IS_FLAT);
    Matrix room;
    in<Matrix>(self, MATRIX) = *((Placed)(is_level ? BY_LEVEL : BY_GROUND))(&room, design, in(self, STANDS_X), in(self, STANDS_Y), in(self, is_level ? STANDS_Z : HIGHER), in(self, TURNED), in(self, LEVEL));
    const uint8_t is_lit = in(kind_of(self, which), 0) >> KIND_LIT & 1;
    void *const light = find_interface(in<uint8_t *>(self, LIGHT + 4), (const int32_t *)A_LIGHT);
    in(at<void *>(SKINS), USED_SKIN) = in(self, SKIN);
    void *const model_room = memory(MODEL_SIZE);
    void *model = nullptr;
    if (model_room) {
        const uint32_t lights = light ? ask(light, 0) : 0;
        model = tell<void *>(MAKER, model_room, kind_of(self, which), in(in<void *>(self, DESIGN), DESIGN_IS), self + MATRIX, in(self, TURNED), self + COLOURS, self + OTHER_COLOURS, (uint32_t)is_lit, self + LIT_AS, 0u, 0u, lights);
    }
    in<void *>(self, MODEL) = model;
    in(model, MODEL_SKIN) = in(self, SKIN);
}
void model_shown(uint8_t *self) {
    enum : uint32_t { MODEL_HOW = 0x14, HIDES = 0x861050, SHOWN_LIKE = 0x860530, PARTS_SHOWN = 0x8659d0, ALL_PARTS = 0xffffff, FIRST = 1, SECOND = 2, BOTH = 4, THIRD = 8 };
    const bool is_shown = !in<uint8_t>(self, IS_HIDDEN);
    if (is_shown != (in<uint8_t>(model_of(self), MODEL_HOW) & 1)) tell(HIDES, model_of(self), (uint32_t)is_shown);
    tell(SHOWN_LIKE, model_of(self), self + SHOWN_AS);
    const uint32_t how = in(self, HOW);
    const bool first = how & 0x20, second = how & 0x10, third = how & 0x40;
    uint32_t parts = ALL_PARTS;
    if (!first) parts &= ~FIRST;
    if (!second) parts &= ~SECOND;
    if (!first || !second) parts &= ~BOTH;
    if (!third) parts &= ~THIRD;
    tell(PARTS_SHOWN, model_of(self), parts);
}
void seller_found(uint8_t *self) {
    enum : uint32_t { DESIGN_TELLS = 0x44, NAME_OF_IT = 8, SAID = 0x468450, SELLER_GONE = 0x82e1b0 };
    {
        const Text name(wide_text("Vendor"));
        in<int32_t>(self, SELLER_AT) = bone_named(self, name);
    }
    if (in<int32_t>(self, SELLER_AT) != NONE || !reference(self, SELLER).its<A_SELLER>()) return;
    {
        const Text what(wide_text("Vendor's matrix has gone AWOL"));
        Text who;
        const void *const named = ask<const void *>(*in<uint8_t **>(self, DESIGN) + DESIGN_TELLS, NAME_OF_IT, &who.block);
        ((void(__fastcall *)(const void *, const void *))SAID)(&what.block, named);
    }
    of(SELLER_GONE, self + SELLER);
}
void sparks_ended(uint8_t *self) {
    const auto its = [self](int32_t i) { return in<void *>(*(void **)(in<FlyingFrom *>(self, SPARKS)[i].reference + 4), 0xc); };
    for (int32_t i = 0; i < in<int32_t>(self, MANY_SPARKS); i++) {
        if (!its(i)) continue;
        made_known(its(i));
        deleted(its(i));
    }
    if (FlyingFrom *const all = in<FlyingFrom *>(self, SPARKS)) {
        uint32_t *const room = (uint32_t *)all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, sizeof(FlyingFrom), *room, 0x82e850);
        freed(room);
        in(self, SPARKS) = 0;
    }
    in(self, MANY_SPARKS) = 0;
}
constexpr uint32_t NAME_ROOM = 0x80;
void spark_made(uint8_t *self, Text &called, int32_t start, int32_t end) {   // by the file that is called after the bone
    enum : uint32_t { LETTER_AT = 0xbced70, PART_OF = 0xbd0810, WITH = 0x403be0, MORE_ROOM = 0x830630, EFFECTS = 0x9c5560, EFFECT_MADE = 0x9c5d50, EFFECT_ON = 0x9d4e40, SPARK_PUT = 0x8295a0 };
    const int32_t under = tell<int32_t>(LETTER_AT, &called.block, (uint32_t)'_', 0u);
    if (under == NONE) return;
    const Text folder(wide_text("ParticleEffects\\"));
    Text name, file;
    tell(PART_OF, &called.block, &name.block, under + 1, NONE);
    tell(WITH, &name.block, &file.block, ".frw");
    Text path(folder.shared());
    added(path.block, file.block);
    uint8_t *const effect = tell<uint8_t *>(EFFECT_MADE, ::called<void *>(EFFECTS), &path.block);
    if (!effect) return;
    const int32_t which = in<int32_t>(self, MANY_SPARKS);
    tell(MORE_ROOM, self + SPARKS, which + 1);
    const auto spark = [self, which]() -> FlyingFrom & { return in<FlyingFrom *>(self, SPARKS)[which]; };
    FlyingFrom &its = spark();
    its.start = bone_put(self, start, &its.start_way);
    FlyingFrom &now = spark();
    now.end = bone_put(self, end, &now.end_way);
    spark().its = effect;
    refers_to(&spark(), effect);
    tell(EFFECT_ON, effect, 1u);
    tell(SPARK_PUT, self, which);
}
void sparks_made(uint8_t *self) {
    enum : uint32_t { BONE_NAME = 0x862480 };
    for (int32_t i = 1;; i++) {
        char start_name[NAME_ROOM], end_name[NAME_ROOM];
        numbered(start_name, "particlestart0%d", "particlestart%d", i);
        numbered(end_name, "particleend0%d", "particleend%d", i);
        Text start(wide_text(start_name)), end(wide_text(end_name));
        const int32_t from = bone_named(self, start);
        if (from == NONE) return;
        const auto named_as = [self](Text &name, int32_t bone) {   // (with all that follows the number)
            const char *const its = tell<const char *>(BONE_NAME, model_of(self), bone);
            let_go(name.block);
            name.block = its ? wide_text(its) : no_wide_text();
        };
        named_as(start, from);
        const int32_t to = bone_named(self, end);
        named_as(end, to);
        spark_made(self, start, from, to);
    }
}
void fireworks_made(uint8_t *self) {
    enum : uint32_t { MORE_ROOM = 0x82a2a0 };
    if (void *const all = in<void *>(self, FIREWORKS)) {
        freed(all);
        in(self, FIREWORKS) = 0;
    }
    in(self, MANY_FIREWORKS) = 0;
    for (int32_t i = 1;; i++) {
        char start_name[NAME_ROOM], end_name[NAME_ROOM];
        numbered(start_name, "fireworkstart0%d", "fireworkstart%d", i);
        numbered(end_name, "fireworkend0%d", "fireworkend%d", i);
        const Text start(wide_text(start_name)), end(wide_text(end_name));
        const int32_t from = bone_named(self, start);
        if (from == NONE) return;
        const int32_t to = bone_named(self, end), which = in<int32_t>(self, MANY_FIREWORKS);
        tell(MORE_ROOM, self + FIREWORKS, which + 1);
        Firework &its = in<Firework *>(self, FIREWORKS)[which];
        its.start = bone_put(self, from, &its.start_way);
        Firework &now = in<Firework *>(self, FIREWORKS)[which];
        now.end = bone_put(self, to, &now.end_way);
    }
}
void __thiscall vendor_loaded(uint8_t *self, int32_t which) {
    g_repeats_zzzzzzzp++;
    enum : uint32_t { IS_LOADED = 0x80, TO_BE_CHOSEN = 0x20, KINDS_KNOWN = 0x841750, KIND_CHOSEN = 0x840070, COLOURS_OF = 0x87eec0, IS_READY = 0x82b5c0, HEARS = 0x446440, HEARD_BY = 0x86d370, DESIGN_IS = 0x48, IS_HEARD = 3 };
    if (in(self, HOW) & IS_LOADED) return;
    skin_found(self);
    tell(KIND_CHOSEN, called<void *>(KINDS_KNOWN), in<void *>(self, DESIGN), &which);
    if (in(self, COLOURS) == TO_BE_CHOSEN) in<Bits>(self, COLOURS) = *of<const Bits *>(COLOURS_OF, *in<void **>(self, DESIGN));
    if (in(self, OTHER_COLOURS) == TO_BE_CHOSEN) in<Bits>(self, OTHER_COLOURS) = in<Bits>(self, COLOURS);
    model_made(self, which);
    model_shown(self);
    seller_found(self);
    of(IS_READY, self);
    sparks_ended(self);
    sparks_made(self);
    fireworks_made(self);
    if (in(in<void *>(self, DESIGN), DESIGN_IS) != IS_HEARD) return;
    uint8_t *const hears = called<uint8_t *>(HEARS);
    tell(HEARD_BY, model_of(self), hears ? hears + 4 : nullptr, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x41fca0[] = {0x6a, 0xff, 0x68, 0xd9, 0x6c, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZP::FileDrawn", 0x41fca0, first_0x41fca0, (&file_drawn), &g_repeats_zzzzzzzp);
static const uint8_t first_0xa45a20[] = {0x6a, 0xff, 0x68, 0x94, 0xf4, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZP::PanelDrawn", 0xa45a20, first_0xa45a20, (&panel_drawn), &g_repeats_zzzzzzzp);
static const uint8_t first_0x831d20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x65, 0xfa, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZP::VendorLoaded", 0x831d20, first_0x831d20, (&vendor_loaded), &g_repeats_zzzzzzzp);
