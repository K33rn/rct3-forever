// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): where a piece of track may be
// joined to a ride's, a piece put in another's place, a train sent to the next piece, the name of a face's texture, whether a piece of
// scenery has all it needs, a picture for an attraction, what is asked before a park is left, what the career is up to, texts with
// names in them, two attractions put in order, an effect's stream opened, a keeper made, and three things let go.
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_k;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void ended(void *thing) { if (thing) ask(thing, 0, 1u); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block one_of_the_games(uint32_t address) { return wide_or_none(at<const uint16_t *>(address)); }
void put_for(Block &text, const Block &what, const Block &with) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text, &what, &with); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }
uint8_t *a_piece(void *handle_at) { return kept_part<0x12f5608>(handle_at); }
void said_anew(Block &text, const char *words) {   // (what it said is let go first)
    let_go(text);
    text = wide_text(words);
}
void add_bytes(GrowingWide &to, const char *from) {   // letters at a text's end, from bytes
    uint32_t count = 0;
    while (from[count]) count++;
    tell(0xbcffe0, &to.block, to.length() + count + 1);
    uint16_t *const end = to.block->wide + to.length();
    for (uint32_t i = 0; i <= count; i++) end[i] = (uint8_t)from[i];
    to.block->length += count;
}
uint8_t how_many_abreast(void *kind) { return tell<uint8_t *>(0xbb3e70, tell<void *>(0xbb4280, kind))[1]; }
const uint32_t PIECE_KEPT = 0xf35618, KEEP_PIECE = 0x4e6410;

// ---- where a piece may be joined -----------------------------------------------------------------------------------------------
// an end of one of the ride's tracks that a piece of this kind, put at x, y, z and facing `way`, would come to; which end it is
uint8_t *__thiscall joint_found(uint8_t *self, uint32_t x, uint32_t y, uint32_t z, uint32_t forwards, uint8_t *shape, uint32_t way, uint32_t slope, uint32_t of_all, uint32_t as_pairs, uint8_t *at_start) {
    g_repeats_k++;
    const auto cars = [self] { return kept_part<0x12f54e0>(self + 0x54); };
    const auto angle = [](uint32_t of) { return ((uint32_t(__fastcall *)(uint32_t))0x59a2d0)(of); };
    const auto about = [](void *of) { return field<uint8_t *>(of, 0x6f4); };
    uint8_t *const kind = about(tell<void *>(0x59ac60, cars()));
    const uint32_t facing = angle(way);
    *at_start = 1;
    uint8_t *found = nullptr;
    const auto place = [&](uint32_t of_one, uint32_t of_two) {   // (two abreast, when its kind has them)
        return field(kind, cars()[0xb4] && how_many_abreast(kind) >= 2 ? of_two : of_one);
    };
    for (uint8_t *track = tell<uint8_t *>(0x59b030, cars()); track && !found; track = kept_part<0x12f5638>(track + 0xc4))
        for (uint32_t end = 0; end < 2; end++) {
            uint8_t *const piece = a_piece(track + (end ? 0x70 : 0x8c));
            if (!piece) continue;
            uint32_t its = ask(piece + 0x40, 0x94);
            const bool is_forwards = (uint8_t)forwards;
            if ((uint8_t)as_pairs) {   // (one of a pair for the other)
                if (is_forwards) {
                    if (place(0xd4, 0x134) && place(0xd8, 0x138) && its == place(0xd4, 0x134)) its = place(0xd8, 0x138);
                } else if (place(0xd4, 0x134) && place(0xd8, 0x138) && its == place(0xdc, 0x13c)) its = place(0xe0, 0x140);
            }
            const bool turned = is_forwards != (end != 0);
            uint8_t *const now = about(tell<void *>(0x59acc0, cars()));
            const bool three = how_many_abreast(now) >= 3 && field(now, 0x1a8);
            uint32_t dx, dy, dz;
            const uint32_t its_way = angle(ask(piece + 0x40, 0x24));
            if (!tell<uint8_t>(0xbc9490, field<void *>(shape, 8), facing, its, its_way, (uint32_t)!is_forwards, end, slope, (uint32_t)piece[0x190], &dx, &dy, &dz, (turned ? 2u : 0u) + three)) continue;
            if (dx + x != field(piece, 0x64) || dy + y != field(piece, 0x68) || dz + z != field(piece, 0x6c)) continue;
            if (turned && !tell<uint8_t>(0x5d5450, (uint8_t)of_all ? self : track)) continue;
            if (tell<uint8_t *>(0x5bffe0, piece) == self && field(about(tell<void *>(0x59acc0, tell<void *>(0x5d48d0, self))), 0xbc)) continue;
            found = piece;
            *at_start = end != 0;
        }
    return found;
}

// ---- a piece in another's place ------------------------------------------------------------------------------------------------
void __thiscall piece_changed(uint8_t *self, uint8_t *made, uint8_t *old, bool joined_too) {
    g_repeats_k++;
    const auto keep = [](uint8_t *slot, void *piece) { kept_anew(slot, PIECE_KEPT, piece, KEEP_PIECE); };
    enum { BEFORE = 0x158, AFTER = 0x174 };
    const uint32_t places = tell(0x846a90, old + 0x40, 0u);
    ask(made + 0x40, 0x10, 0u, places);
    tell(0x5c45e0, made, self);
    if (kept_part<0x130b5c8>(old + 0x98)) {
        uint32_t way = ask(made + 0x40, 0x24), y = field(made, 0x6c);
        uint32_t stands = ~0u;
        if (!singleton<uint8_t *>(0x40e0b0)[0x14]) {
            void *const kind = field<void *>(tell<void *>(0x59acc0, tell<void *>(0x5d48d0, self)), 0x6f4);
            stands = field(tell<void *>(0xbb3e70, tell<void *>(0xbb4280, kind)), 0x34);
        }
        tell(0x843d60, made + 0x40, (uint32_t)old[0xd4], field(made, 0x64), field(made, 0x68), &y, &way, 0u, 0xfu, stands, 0u, 0u, 1u);
    }
    if (joined_too) {
        const auto after = [old] { return a_piece(old + AFTER + 4); };
        const auto before = [old] { return a_piece(old + BEFORE + 4); };
        if (after()) {
            keep(made + AFTER, after());
            keep(after() + BEFORE, made);
        }
        if (before()) {
            keep(made + BEFORE, before());
            keep(before() + AFTER, made);
        }
        keep(old + AFTER, nullptr), keep(old + BEFORE, nullptr);
        tell(0x5c45e0, old, 0u);
        const auto end_is = [=](uint32_t which, uint32_t slot) {   // (an end of the track's)
            if (tell<uint8_t *>(which, self) != old) return;
            uint32_t reference[7];
            tell(KEEP_PIECE, self + slot, tell<uint32_t *>(0x4ea450, (uint32_t *)reference, made));
            tell(0x40f730, (uint32_t *)reference);
        };
        end_is(0x5d5030, 0x88), end_is(0x5d4fd0, 0x6c);
    }
    if (uint8_t **const other = field<uint8_t **>(old, 0x2b8)) {
        *other = made;
        field(made, 0x2b8) = (uint32_t)(uintptr_t)other;
    }
}

// ---- a train sent on -----------------------------------------------------------------------------------------------------------
void __fastcall train_sent(uint8_t *self) {
    g_repeats_k++;
    const auto piece = [self] { return a_piece(self + 0x104); };
    field(self, 0xbc) = 1;
    if (!piece()) return;
    kept_anew(self + 0x100, PIECE_KEPT, a_piece(piece() + 0x15c), KEEP_PIECE);
    if (!piece()) return;
    field(self, 0x11c) = 0, field(self, 0x120) = 0;
    tell(0x4e9060, self, 0u, 0u);
    field(self, 0x140) = 3;
}

// ---- a face's texture ----------------------------------------------------------------------------------------------------------
Block *__thiscall face_texture(uint8_t *self, Block *to, uint32_t age, uint32_t sex, uint32_t number) {
    g_repeats_k++;
    GrowingWide name;
    tell(0xa30860, field<void *>(self, 0x9c), &name.block);
    const auto is_usual = [&] {
        const Text usual(wide_text("DefaultFlexiColours"));
        return tell(0xbce970, &name.block, &usual.block) == 0;
    };
    if (is_usual()) said_anew(name.block, "Flexicolour_");
    else {
        enum { CHILD, TEENAGER, ADULT };
        enum { MALE, FEMALE };
        GrowingWide letters(wide_text(""));
        if (age == CHILD) said_anew(letters.block, "C");
        else if (age == TEENAGER) said_anew(letters.block, "T");
        else if (age == ADULT) said_anew(letters.block, "A");
        if (sex <= FEMALE) letters.add(Text(wide_text(sex == MALE ? "M" : "F")));
        const Text mark(wide_text("_"));
        Text half, whole;
        joined(*joined(mark.block, &half.block, letters.block), &whole.block, "_");
        name.add(whole);
    }
    char digits[0x100];
    print(digits, "%d", number);
    name.add(Text(wide_text(digits)));
    *to = name.shared();
    return to;
}

// ---- whether a piece of scenery has all it needs -------------------------------------------------------------------------------
bool __fastcall scenery_whole(uint8_t *self, Block *what) {
    g_repeats_k++;
    if (!self) return false;
    const auto lacks = [what](const char *words) {
        if (!what) return false;
        const Text text(wide_text(words));
        text_shared(*what, text.block);
        return false;
    };
    enum { STILL = 0, WITH_BONES = 3, BILLBOARD = 4 };
    // a shape's textures: 0 all there, 1 one missing, 2 one without its picture, 3 one without its style
    const auto textures = [](uint8_t *shape) {
        void **const all = field<void **>(shape, 0x28);
        for (int32_t i = 0; i < field<int32_t>(shape, 0x24); i++) {
            if (!all[i]) return 1;
            if (!field(all[i], 4)) return 2;
            if (!field(all[i], 8)) return 3;
        }
        return 0;
    };
    const auto lacks_texture = [&](int how) { return how == 1 ? false : lacks(how == 2 ? "Unresolved FlexiTexture" : "Unresolved TextureStyle"); };
    for (int32_t i = 0; i < field<int32_t>(self, 0x50); i++) {
        uint8_t *const looks = field<uint8_t **>(self, 0x54)[i];
        if (!looks) return lacks("Unresolved SceneryItemVisualDesc");
        int32_t moves = -1;
        for (int32_t k = 0; k < field<int32_t>(looks, 0x14); k++) {
            uint8_t *const one = field<uint8_t **>(looks, 0x18)[k];
            if (!one) return false;
            const uint32_t kind = field(one, 0);
            if (kind == STILL) {
                uint8_t *const shape = field<uint8_t *>(one, 8);
                if (!shape) return lacks("Unresolved StaticShapeData");
                if (const int how = textures(shape)) return lacks_texture(how);
            } else if (kind == WITH_BONES) {
                uint8_t *const shape = field<uint8_t *>(one, 0x10);
                if (!shape) return lacks("Unresolved BoneShape");
                if (const int how = textures(shape)) return lacks_texture(how);
                const int32_t count = field<int32_t>(one, 0x3c);
                if (moves == -1) moves = count;
                else if (count != moves) return lacks("Inconsistent number of animations in LODs");
                if (count <= 0) return lacks("No animations for BoneShape");
                for (int32_t m = 0; m < count; m++)
                    if (!*field<uint32_t **>(one, 0x44)[m]) return lacks("Unresolved BoneAnim");
            } else if (kind == BILLBOARD) {
                if (!field(one, 0x18)) return lacks("Unresolved Billboard Texture");
                if (!field(one, 0x1c)) return lacks("Unresolved Billboard TextureStyle");
            }
        }
    }
    return true;
}

// ---- a picture for an attraction -----------------------------------------------------------------------------------------------
uint8_t *__fastcall attraction_picture(uint8_t *self) {
    g_repeats_k++;
    uint8_t *const kept_there = field<uint8_t *>(self, 0x1bc);
    if (!kept_there) return nullptr;
    enum { TRACKED = 1, FLAT = 3, STALL = 4, FACILITY = 5, SPECIAL = 8 };
    const auto told = [](const Block &first, const Block &second) { ((void(__fastcall *)(const Block *, const Block *))0x468450)(&first, &second); };
    uint8_t *picture = field<uint8_t *>(kept_there, 0xc);
    const uint32_t kind = field(self, 0xbc);
    if (!picture) {
        uint8_t *has;   // what has the picture
        uint32_t name;
        switch (kind) {
        case TRACKED: {
            uint8_t **const all = tell<uint8_t **>(0x4a1800, self);
            has = all[tell<uint8_t>(0xbb5120, all) ? 0 : 6], name = 0xd8;
            break;
        }
        case STALL: {
            uint8_t **const all = tell<uint8_t **>(0x4a1880, self);
            has = all[tell<uint8_t *>(0xbb5160, all)[1] <= 1 ? 0 : 10], name = 0x148;
            break;
        }
        case FACILITY: {
            uint8_t **const all = tell<uint8_t **>(0x4a18b0, self);
            has = all[tell<uint8_t>(0xbb5180, all) ? 0 : 2], name = 0x180;
            break;
        }
        case SPECIAL: has = field<uint8_t *>(field<void *>(self, 0x18c), 4), name = 0x19c; break;
        default: return nullptr;
        }
        if (!has) {
            Block &its_name = field<Block>(self, name);
            if (its_name->room <= its_name->length || its_name->bytes[its_name->length]) {
                tell(0xbd02b0, &its_name, its_name->length);
                its_name->bytes[its_name->length] = 0;
            }
            const char *const letters = its_name->bytes;
            const Text words(letters ? wide_text(letters) : no_wide_text());
            const Text missing(wide_text("No :sid"));
            told(missing.block, words.block);
            return nullptr;
        }
        picture = field<uint8_t *>(has, 0x58);
        if (!picture) return nullptr;
    }
    if (!field(picture, 4)) {
        GrowingWide words(wide_text("Icon missing texture for attraction "));
        const auto its = [&](uint32_t name) { tell(0xbd0160, &words.block, &field<Block>(self, name)); };
        switch (field(self, 0xbc)) {
        case TRACKED: its(0xd8); break;
        case FLAT: its(0x110); break;
        case STALL: its(0x148); break;
        case FACILITY: its(0x180); break;
        case SPECIAL: its(0x19c); break;
        default: add_bytes(words, "unknown attraction type"); break;
        }
        const Text missing(wide_text("Missing icon texture"));
        told(words.block, missing.block);
    }
    return picture;
}

// ---- what is asked first -------------------------------------------------------------------------------------------------------
void __thiscall asked_first(uint8_t *self, uint32_t what) {
    g_repeats_k++;
    if (field(self, 0x1c0)) tell(0x6a65b0, self + 0x198);
    field(self, 0x234) = 0;
    field(self, 0x230) = what;
    Text message(wide_text("")), title(wide_text(""));
    uint32_t buttons = self[0x250] ? 0x40c : 0xc;
    const auto named = [](Text &text, const char *name) {   // (what is found is looked at first)
        const GameTextRef found(name);
        const void *looked_at = &found;
        tell(0x49b9f0, (const void **)&looked_at);
        let_go(text.block);
        text.block = wide_or_none(found.chars);
    };
    const auto say = [&](uint32_t its_message, uint32_t its_title) {
        const auto one = [](Text &text, uint32_t which) {
            const uint16_t *const words = at<const uint16_t *>(which);
            let_go(text.block);
            text.block = wide_or_none(words);
        };
        one(message, its_message), one(title, its_title);
    };
    switch (field(self, 0x230)) {
    case 1:
        named(message, "FSM_SaveBeforeLoad_Message"), named(title, "FSM_SaveBeforeLoad_Title");
        buttons = 0xc;
        break;
    case 2: say(0x1300b78, 0x12fbadc); break;
    case 3: say(0x13045c4, 0x1300e88); break;
    case 4: say(0x12fdf9c, 0x1301c18); break;
    case 5: say(0x12fd650, 0x1302f20); break;
    default: break;
    }
    Block const start = wide_text("");
    Block const its_title = title.shared();
    tell(0x6a6ac0, self + 0x198, message.shared(), its_title, self + 0x170, buttons, start, 0x1eu);
}

// ---- what the career is up to --------------------------------------------------------------------------------------------------
Block *__thiscall career_text(uint8_t *self, Block *to, uint32_t how) {
    g_repeats_k++;
    enum { AS_TITLE, AS_NAME };
    const uint32_t CAREER = 0x134292c;
    const auto chosen = [](void *button) { return (field(button, 0x94) & 0x20) != 0; };
    const auto with_number = [to](const char *form, int32_t number, uint32_t words) {
        char digits[0x40];
        print(digits, form, number);
        Text text(one_of_the_games(words));
        {
            const Text with(wide_text(digits)), what(wide_text("%NUMBER%"));
            put_for(text.block, what.block, with.block);
        }
        *to = text.shared();
        return to;
    };
    const auto name_of = [to](int32_t which) {
        ((void(__fastcall *)(Block *, uint32_t, int32_t))0xa51d90)(to, field(at<void *>(0x134292c), 0x28), which);
        return to;
    };
    if (how == AS_TITLE) {
        static const struct { uint32_t button, words; } PAGES[] = {{0x26c, 0x12f904c}, {0x270, 0x13000c0}, {0x254, 0x12f92ec}, {0x25c, 0x12f8984}, {0x274, 0x13010f0}, {0x278, 0x1300478}, {0x258, 0x12fbdec}};
        for (const auto &page : PAGES)
            if (chosen(field<void *>(self, page.button))) {
                *to = one_of_the_games(page.words);
                return to;
            }
    }
    const int32_t count = field<int32_t>(self, 0x244);
    for (int32_t i = 0; i < count; i++) {
        if (!chosen(field<void **>(self, 0x240)[i])) continue;
        if (how == AS_TITLE) return with_number("%02d", i + 1, 0x12f9340);
        if (how != AS_NAME) continue;
        uint8_t *const career = at<uint8_t *>(CAREER);
        if (field<uint32_t *>(career, 0x20)[i * 2]) return name_of(i);
        const int32_t in_all = tell<int32_t>(0xa517a0, career + 0x14, 0u);
        const int32_t slots = field<int32_t>(at<void *>(CAREER), 0x24);
        if (i == slots - 2) *to = one_of_the_games(0x1303594);
        else if (i == slots - 1) *to = one_of_the_games(0x12ff3bc);
        else return with_number("%d", in_all - slots + i + 1, 0x12fd27c);
        return to;
    }
    if (how == AS_TITLE) return with_number("%02d", field<int32_t>(self, 0x248) + 1, 0x12f9340);
    if (how == AS_NAME) return name_of(field<int32_t>(self, 0x248));
    *to = wide_text("");
    return to;
}

// ---- names in texts ------------------------------------------------------------------------------------------------------------
Block *__thiscall thought_text(uint8_t *self, Block *to) {
    g_repeats_k++;
    Text text;
    tell(0x61cb70, self, &text.block);
    const int32_t names = field<int32_t>(self, 0x8c);
    const auto named = [&](uint8_t *thing, const char *what) {
        if (!thing) return;
        const Text key(wide_text(what));
        Text name;
        put_for(text.block, key.block, *ask<const Block *>(thing, 0, &name.block));
    };
    if (names >= 1) {
        if (has_object(self + 0x74)) named(part_of(self + 0x74, 0x12f0020), "%NAME%");
        else if (field<Block>(self, 0x88)->length) {   // (gone: by the name it had)
            {
                const Text key(wide_text("%NAME%"));
                put_for(text.block, key.block, field<Block>(self, 0x88));
            }
            void *&picture = field<void *>(self, 0x64);
            if (picture) {
                ended(picture);
                picture = nullptr;
            }
        }
    }
    if (names >= 2) named(part_of(self + 0x94, 0x12f0020), "%NAME2%");
    *to = text.shared();
    return to;
}
void __thiscall words_about_me(uint8_t *self, const Block *given) {
    g_repeats_k++;
    Text words((*given));
    ++words.block->holders;
    {
        const Text with(wide_text("%ME%")), what(wide_text("#ME#"));
        put_for(words.block, what.block, with.block);
    }
    {
        const Text with(wide_text("%ME%"));
        Text name;
        put_for(words.block, *tell<const Block *>(0x98a870, self, &name.block), with.block);
    }
    text_shared(field<Block>(self, 0xec), words.block);
}
Block *__fastcall awarding_body(Block *to, uint32_t which) {
    g_repeats_k++;
    static const uint32_t NAMES[] = {0x1302468, 0x12fca10, 0x1300718, 0x1304be4, 0x12fe840, 0x12ffc44, 0x12ff608, 0x1301518, 0x12fb0ac, 0x13006c4};
    *to = which < sizeof NAMES / sizeof *NAMES ? one_of_the_games(NAMES[which]) : wide_text("Invalid awarding body!");
    return to;
}

// ---- two attractions in order --------------------------------------------------------------------------------------------------
int32_t __fastcall in_order(uint32_t by, uint32_t backwards, uint8_t *first, uint8_t *second) {
    g_repeats_k++;
    int32_t order = 0;
    if (by < 2) {
        const auto name = [by](uint8_t *of, Block *to) {   // (all its letters small)
            Text its;
            ((void(__fastcall *)(Block *, const Block *))0xcd27d0)(to, ask<const Block *>(field<void *>(of, by ? 0xf0 : 0xec), 0xf4, &its.block));
        };
        Text a, b;
        name(first, &a.block), name(second, &b.block);
        order = tell<int32_t>(0xbce970, &a.block, &b.block);
    }
    return (uint8_t)backwards ? -order : order;
}

// ---- a sound's part of a thing -------------------------------------------------------------------------------------------------
bool __thiscall part_kept(uint8_t *self, uint32_t which, uint32_t what, uint8_t *reference, uint32_t *how) {
    g_repeats_k++;
    forget(reference);
    refer(reference, tell<uint8_t *>(0x805700, self));
    uint8_t *part;
    switch (which) {
    case 0: part = kept_part<0x13d0188>(self + 0xe4); break;
    case 1: part = kept_part<0x13d0198>(self + 0x100); break;
    case 2: part = kept_part<0x13d0198>(self + 0x11c); break;
    case 3: part = kept_part<0x13d0198>(self + 0x138); break;
    case 4: part = kept_part<0x13d0198>(self + 0x154); break;
    default:
        if (how) *how = 3;
        return false;
    }
    return tell<uint8_t>(0xb8c290, part, what, reference, tell(0xb87eb0, self), how);
}

// ---- a keeper made -------------------------------------------------------------------------------------------------------------
void *__thiscall keeper_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {
    g_repeats_k++;
    enum : uint32_t { KNOWN = 0x1306490, KIND = 0x1306494 };
    const auto its = [=]() -> uint8_t * { return maker ? maker : at<uint8_t *>(KNOWN); };
    tell(0x7eac20, self, its(), a, b);
    static const struct { uint32_t place, table; } TABLES[] = {{0, 0xf6add8}, {4, 0xf6add4}, {0x40, 0xf6adb8}, {0x48, 0xf6ad98}, {0x400, 0xf6ad84}, {0x404, 0xf6ad80}};
    for (const auto &one : TABLES) field(self, one.place) = one.table;
    field(self, 0x500) = 0;
    field<void *>(self, 0x50c) = self;
    tell(0x7404f0, self + 0x510, 2u);
    for (const uint32_t none : (const uint32_t[]){0x518, 0x51c, 0x524, 0x528, 0x530}) field(self, none) = 0;
    field(self, 0x520) = 3, field(self, 0x52c) = ~0u;
    uint8_t *const target = self + 0x540;
    field(target, 0) = 0xf26ae0, field<void *>(target, 0x10) = target;
    uint8_t *const handle = singleton<uint8_t *>(0x805750);
    field<void *>(target, 4) = handle;
    const auto put_first = [](Node *head, Node *node) {
        node->next = head->next;
        head->next->prev = node;
        node->prev = head;
        head->next = node;
    };
    put_first(field<Node *>(handle, 0x20), (Node *)(target + 8));
    target[0x61] = 0;
    for (const uint32_t none : (const uint32_t[]){0x5b0, 0x5b8, 0x600, 0x608}) field(self, none) = 0;
    field(self, 0x604) = ~0u;
    uint8_t *const kind = its();
    if (!kind[4]) {   // what is saved of one
        uint32_t name[4];
        tell(0xbecc10, kind, tell(0xbeca40, (uint32_t *)name, (uint32_t)KIND, 0u));
        tell(0xbec5e0, (uint32_t *)name);
        struct { uint8_t unknown[0xc]; void *object; } holder;
        holder.object = kind;
        uint8_t *const as_handle = (uint8_t *)&holder;
        if (uint8_t *const saved = (uint8_t *)find_interface(as_handle, (const int32_t *)(uintptr_t)0x130ac18)) {
            enum : uint32_t { INT = 0xf28d2c, BYTE = 0xf32288 };
            const auto one = [](void *in, uint32_t table, const char *name, const char *as, uint32_t size, uint32_t place) {
                void *const made = memory(0x2c);
                if (made) {
                    tell(0x8088c0, made, name, as, size, place);
                    field(made, 0) = table;
                }
                tell(0x8087e0, in, made);
                return (uint8_t *)made;
            };
            uint8_t *const all = saved + 0x1c;
            const auto within = [all](uint8_t *of) { return of ? of + 4 : all; };
            const auto number = [&](const char *name, uint32_t place) { one(all, INT, name, "int32", 4, place); };
            uint8_t *const shelters = one(all, 0xf6ac60, "SheltersToFill", "array", 0, 0x510);
            one(within(shelters), 0xf6ac74, "ShelterToFill", "managedobjectptr", 8, 0);
            ask(shelters, 0);
            number("SheltersToFillTop", 0x518), number("Holding", 0x51c), number("Location", 0x520), number("TroughsFilled", 0x524);
            number("DungCleared", 0x528), number("EnclosureID", 0x52c), number("HolderBackup", 0x530);
            uint8_t *const aim = one(all, 0xf27b20, "TargetData", "struct", 0, 0x540);
            one(within(aim), 0xf31ea0, "TargetObject", "reference", 8, 0);
            one(within(aim), 0xf333e4, "Target", "matrix44", 0x40, 0x20);
            one(within(aim), BYTE, "SplineIndex", "uint8", 1, 0x60), one(within(aim), BYTE, "SplineType", "uint8", 1, 0x61);
            ask(aim, 0);
            one(all, 0xf27b04, "SplinePos", "float32", 4, 0x5b0), one(all, 0xf2942c, "Reverse", "bool", 1, 0x5b4);
            number("NextShelterSubState", 0x604), number("TroughsRefilledInThisShelter", 0x608);
        }
    }
    if (!maker) at<uint8_t *>(KNOWN)[4] = 1;
    field(self, 0x200) = 0x12ffea4;
    put_first(at<Node *>(0x10ef7a4), (Node *)(self + 0x504));
    field(self, 0xb8) = 0x23, field(self, 0xbc) = 0;
    tell(0x7cd220, self, 0u, 0u);
    field<float>(self, 0x1a4) = 4.0f;
    field(self, 0x408) = 3;
    if (!at<Node *>(0x10ef794)->next) at(0x1306488) = 0;   // (no shelters)
    uint32_t &carries = field(self, 0x94);
    switch (field(self, 0x51c)) {
    case 1: field(self, 0x11c) = 0x14e, field(self, 0x318) = 0x14d, carries = 2; break;
    case 2: field(self, 0x11c) = 0x158, field(self, 0x318) = 0x157, carries = 1; break;
    default: carries = 0; break;
    }
    return self;
}

// ---- let go --------------------------------------------------------------------------------------------------------------------
void __fastcall ride_page_gone(uint8_t *self) {
    g_repeats_k++;
    static const struct { uint32_t place, table; } TABLES[] = {{0, 0xf3bb98}, {4, 0xf3bb80}, {0xd8, 0xf3bb78}, {0xdc, 0xf3bb68}, {0xe0, 0xf3bb60}};
    for (const auto &one : TABLES) field(self, one.place) = one.table;
    const auto cars = [self] { return kept_part<0x12f54e0>(field<uint8_t *>(self, 0xf8) + 0x364); };
    if (field(self, 0xf8) && cars()) tell(0x59ab70, cars(), self + 0xdc);
    at(0x10eeab0) = ~0u;
    for (const uint32_t which : (const uint32_t[]){0xfc, 0x100, 0x104, 0x108, 0x110, 0x10c, 0x12c, 0x118, 0x114, 0x134, 0x138, 0x13c, 0x140, 0x144}) ended(field<void *>(self, which));
    tell(0x4535f0, self + 0xe0);
    tell(0x63a9c0, self);
}
void __fastcall scenery_window_gone(uint8_t *self) {
    g_repeats_k++;
    static const struct { uint32_t place, table; } TABLES[] = {{0, 0xf78da0}, {4, 0xf78d88}, {0xd4, 0xf78d5c}, {0x12c, 0xf78d58}, {0x13c, 0xf78d54}, {0x140, 0xf78d4c}};
    for (const auto &one : TABLES) field(self, one.place) = one.table;
    const auto freed = [](void *room) { ((void(__cdecl *)(void *))0xbce000)(room); };
    for (uint32_t list = 0x1b0; list < 0x1b0 + 5 * 0x18; list += 0x18)
        while (field<Node *>(self, list)->next) {   // each a reference kept
            Node *const node = field<Node *>(self, list);
            unlink(node);
            if (uint8_t *const reference = (uint8_t *)node->value) {
                field(reference, 0) = 0xf26ae0;
                forget(reference);
                freed(reference);
            }
            freed(node);
        }
    uint8_t *const chosen = self + 0x228;
    forget(chosen);
    refer(chosen, singleton<uint8_t *>(0x805750));
    for (const uint32_t which : (const uint32_t[]){0x18c, 0x188, 0x174, 0x170, 0x184, 0x180, 0x17c, 0x178, 0x16c, 0x168, 0x164, 0x160, 0x15c, 0x158, 0x154, 0x150, 0x194, 0x190, 0x198, 0x19c, 0x1a4, 0x1a0, 0x1ac, 0x1a8})
        ended(field<void *>(self, which));
    at(0x1310ee8) = 0;
    field(chosen, 0) = 0xf26ae0;
    forget(chosen);
    field(self, 0x140) = 0xf78b60;
    unlink((Node *)(self + 0x144));
    tell(0x440ed0, self + 0x12c);
    tell(0x679330, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5d7d70[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x68, 0x84, 0xc0};
REWRITE("RepeatsK::JointFound", 0x5d7d70, first_0x5d7d70, (&joint_found), &g_repeats_k);
static const uint8_t first_0x5d9000[] = {0x6a, 0xff, 0x68, 0x10, 0x59, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::PieceChanged", 0x5d9000, first_0x5d9000, (&piece_changed), &g_repeats_k);
static const uint8_t first_0x4eb3d0[] = {0x6a, 0xff, 0x68, 0xb8, 0x6a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::TrainSent", 0x4eb3d0, first_0x4eb3d0, (&train_sent), &g_repeats_k);
static const uint8_t first_0xa30ae0[] = {0x6a, 0xff, 0x68, 0x6e, 0xcf, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::FaceTexture", 0xa30ae0, first_0xa30ae0, (&face_texture), &g_repeats_k);
static const uint8_t first_0x8410f0[] = {0x6a, 0xff, 0x68, 0xc4, 0x0a, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::SceneryWhole", 0x8410f0, first_0x8410f0, (&scenery_whole), &g_repeats_k);
static const uint8_t first_0x4a4030[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x8e, 0x09, 0xe1, 0x00, 0x50};
REWRITE("RepeatsK::AttractionPicture", 0x4a4030, first_0x4a4030, (&attraction_picture), &g_repeats_k);
static const uint8_t first_0xa44570[] = {0x6a, 0xff, 0x68, 0xff, 0xf2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::AskedFirst", 0xa44570, first_0xa44570, (&asked_first), &g_repeats_k);
static const uint8_t first_0xa41c40[] = {0x6a, 0xff, 0x68, 0x59, 0xec, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::CareerText", 0xa41c40, first_0xa41c40, (&career_text), &g_repeats_k);
static const uint8_t first_0x61d000[] = {0x6a, 0xff, 0x68, 0x4a, 0xc1, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::ThoughtText", 0x61d000, first_0x61d000, (&thought_text), &g_repeats_k);
static const uint8_t first_0x98d860[] = {0x6a, 0xff, 0x68, 0x29, 0xe0, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::WordsAboutMe", 0x98d860, first_0x98d860, (&words_about_me), &g_repeats_k);
static const uint8_t first_0xa5c970[] = {0x6a, 0xff, 0x68, 0x59, 0x29, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::AwardingBody", 0xa5c970, first_0xa5c970, (&awarding_body), &g_repeats_k);
static const uint8_t first_0x7895a0[] = {0x6a, 0xff, 0x68, 0xc0, 0x28, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::InOrder", 0x7895a0, first_0x7895a0, (&in_order), &g_repeats_k);
static const uint8_t first_0xb8dbd0[] = {0x53, 0x8b, 0x5c, 0x24, 0x10, 0x56, 0x8d, 0x73, 0x08, 0x85, 0xf6, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsK::PartKept", 0xb8dbd0, first_0xb8dbd0, (&part_kept), &g_repeats_k);
static const uint8_t first_0x7406b0[] = {0x6a, 0xff, 0x68, 0xb2, 0xdd, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::KeeperMade", 0x7406b0, first_0x7406b0, (&keeper_made), &g_repeats_k);
static const uint8_t first_0x57c7a0[] = {0x6a, 0xff, 0x68, 0x21, 0x00, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::RidePageGone", 0x57c7a0, first_0x57c7a0, (&ride_page_gone), &g_repeats_k);
static const uint8_t first_0x8742d0[] = {0x6a, 0xff, 0x68, 0x08, 0x32, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsK::SceneryWindowGone", 0x8742d0, first_0x8742d0, (&scenery_window_gone), &g_repeats_k);
