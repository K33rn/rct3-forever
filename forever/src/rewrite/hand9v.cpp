// Hand-written rewrites, batch 9v: more of the pages about an attraction, and debugging windows' parts. Tests in
// tools/equiv/tests/hand9v.inc.
#include "window_pages.h"

// ---- what the attraction pages below share -------------------------------------------------------------------------------------------
namespace {
struct KindOfAttraction {                // (from the game's data)
    uint8_t pad0, version;               // +1
    uint8_t pad2[0x3e];
    uint32_t without;                    // +0x40: pages it does without (only from version 3)
};
struct MorePage {                        // a page more: what opens it, and its button after it
    uint32_t at;
    Opener::Kind kind;
    uint32_t called;
};
struct AttractionMore {
    uint8_t *self;
    uint32_t own_scope;
    Window *&part(uint32_t at) const { return *(Window **)(self + at); }
    uint32_t &at(uint32_t offset) const { return *(uint32_t *)(self + offset); }
    // the attraction's pages first (AttractionPages::Build, given this kind's scope when there is none), then this kind's tables
    void begin(EditorScope *scope, uint8_t *attraction, uint32_t t0, uint32_t t4, uint32_t tc, uint32_t t24) const {
        call<void, uint32_t, uint8_t *>(0x634fa0, self, scope ? (uint32_t)(uintptr_t)scope : game(own_scope), attraction);
        at(0) = t0, at(4) = t4, at(0xc) = tc, at(0x24) = t24;
    }
    Window *make(const MorePage &p, uint8_t *attraction, uint32_t button_after = 0x50) const {
        Opener *const o = (Opener *)(self + p.at);
        o->make(side_bar(), attraction, p.kind);
        return part(p.at + button_after) = new_opener_button(o, p.called, own_scope);
    }
    // whether the attraction's kind has a page (the one shown, kept by the pages at +0x34)
    bool has(uint32_t page) const {
        const KindOfAttraction *const kind = *(const KindOfAttraction *const *)(field<uint8_t>(self, 0x34) + 0xa8);
        return !((kind->version >= 3 ? kind->without : 0) & page);
    }
    void place(uint32_t page, uint32_t where, uint32_t button, uint32_t picture) const {
        if (has(page)) give_place(side_bar(), where, part(button), picture);
    }
    // the page last looked at again (the first when this attraction has no such page), opened with the function given
    void open_last(uint32_t opener) const {
        uint32_t &last = *(uint32_t *)0x10eeaac;
        const uint32_t page = last;
        const uint32_t now = call<uint8_t, uint32_t>(0x631d30, self, page) ? page : 0;
        last = now;
        call<void, uint32_t>(opener, self, now);
    }
};
// an object's part of a kind, or none (the sum checked as a number, as the game does)
uint8_t *part_of(void *object, uint32_t kind) {
    if (!object) return nullptr;
    const KindTable *const table = own<const KindTable *>(object, 4);
    const int32_t number = *(const int32_t *)(uintptr_t)kind;
    if (!table || number >= table->count) return nullptr;
    const KindPart *const part = table->parts[number];
    return part ? (uint8_t *)((uintptr_t)object + part->offset) : nullptr;
}
}   // namespace

// ---- RidePages::Build(this, scope, attraction) (0x6377D0): the pages about a ride ---------------------------------------------------------
// thiscall, ret 8, gives this: its constructor. An attraction's pages, and four more for a ride (the first one's opener has the
// pages' view too, and its button after it); when the ride's car has a kind of its own with a car of its own, a page more about
// that car, named from what that car is called.
static volatile long g_ride_pages;
static uint8_t *__fastcall ride_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *attraction) {
    g_ride_pages++;
    const AttractionMore in = {self, 0x12f7e68};
    static const MorePage pages[4] = {{0x198, {0xf47c6c, 0xf47c58, 0xf47c2c}, 0xf48750},
                                      {0x1f0, {0xf47a0c, 0xf479f8, 0xf479cc}, 0xf3d894},
                                      {0x244, {0xf47a58, 0xf47a44, 0xf47a18}, 0xf3e834},
                                      {0x298, {0xf47aa4, 0xf47a90, 0xf47a64}, 0xf486a0}};
    in.begin(scope, attraction, 0xf47784, 0xf47780, 0xf47778, 0xf47770);
    in.at(0x190) = 0, in.at(0x194) = 0;
    {
        Opener *const o = (Opener *)(self + pages[0].at);
        const uint32_t view = in.at(0x2c);
        o->make(side_bar(), attraction, pages[0].kind);
        in.at(pages[0].at + 0x50) = view;
        in.part(pages[0].at + 0x54) = new_opener_button(o, pages[0].called, in.own_scope);
    }
    for (int k = 1; k < 4; k++) in.make(pages[k], attraction);
    if (!scope) registered_now(in.own_scope);
    set_help(in.part(0x1ec), 0xf4872c, ask);
    set_help(in.part(0x240), 0xf4870c, ask);
    set_help(in.part(0x294), 0xf48654, ask);
    set_help(in.part(0x2e8), 0xf48678, ask);
    in.place(0x4000, 3, 0x1ec, 0x1303ebc);
    in.place(0x8000, 5, 0x240, 0x130160c);
    in.place(0x10000, 6, 0x294, 0x1305aa0);
    in.place(0x20000, 0xb, 0x2e8, 0x12fce4c);

    // the car's page
    if (uint8_t *const ride = part_of(attraction, 0x12f4b54)) {
        uint8_t *const kind = field<uint8_t>(ride, 0x3a8);
        const uint8_t *const data = call<const uint8_t *>(0xbb3e70, call<void *>(0xbb5130, kind));
        if (data[1] > 1 && field<void>(kind, 0x24)) {
            KeptPart *const kept = field<KeptPart>(call<uint8_t *>(0x4ab6f0, ride), 0x54);
            const Text &called = *(const Text *)(kept->get(0x13ce600) + 0xc8);
            Text picture_name, help_name;
            plus(called, picture_name, name_at(0xf486fc));
            plus(called, help_name, name_at(0xf486e4));
            void *const p = memory(0x2c);
            in.at(0x190) = p ? (uint32_t)(uintptr_t)call<void *, void *>(0x633b30, p, call<void *>(0x4ab6f0, ride)) : 0;
            if (void *const q = memory(0x170)) {
                const Text text(wide_text(name_at(0xf486d4)));
                Text full;
                const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(in.own_scope));
                in.part(0x194) = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x633c90, q, 0, named, in.at(0x190), 0x9165);
            } else in.part(0x194) = nullptr;
            {
                Text name;
                call<void, const Text *>(0xbd01c0, &name, &help_name);
                uint32_t ref[16];
                const uint32_t *const found = call<const uint32_t *, const Text *, uint32_t, uint32_t>(0x410c90, ref, &name, 0x1303cfc, 1);
                Window *const to = in.part(0x194);
                {
                    const Text help(wide_or_none((const uint16_t *)(uintptr_t)found[2]));
                    call<void, const Text *>(0x6ae070, to, &help);
                }
                call<void>(0xbd1880, ref);
            }
            {
                Text name;
                call<void, const Text *>(0xbd01c0, &name, &picture_name);
                KeptPicture picture;
                picture.by_name(name);
                if (in.has(0x100000)) give_place(side_bar(), 9, in.part(0x194), (uint32_t)(uintptr_t)picture.room);
            }
        }
    }
    if (!is_shown((Window *)tool_bar())) in.open_last(0x632ef0);
    return self;
}
static const uint8_t ride_pages_original[] = {0x6a, 0xff, 0x68, 0x76, 0x09, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RidePages::Build", 0x6377d0, ride_pages_original, &ride_pages_build, &g_ride_pages);

// ---- StallPages::Build(this, scope, attraction) (0x6367B0): the pages about a stall ---------------------------------------------------------
// thiscall, ret 8, gives this: its constructor. An attraction's pages, what the stall sells (+0x190), and three more pages. The
// page last looked at is opened again whether or not the tool bar is shown.
static volatile long g_stall_pages;
static uint8_t *__fastcall stall_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *attraction) {
    g_stall_pages++;
    const AttractionMore in = {self, 0x12f7e6c};
    static const MorePage pages[3] = {{0x194, {0xf47dd0, 0xf47dbc, 0xf47d90}, 0xf486ac},
                                      {0x1e8, {0xf47e1c, 0xf47e08, 0xf47ddc}, 0xf486a0},
                                      {0x23c, {0xf47e68, 0xf47e54, 0xf47e28}, 0xf3e834}};
    in.begin(scope, attraction, 0xf47cac, 0xf47ca8, 0xf47ca0, 0xf47c98);
    in.part(0x190) = new_in_scope(0x140, 0xf486b4, in.own_scope, 0x634140, attraction);
    for (const MorePage &p : pages) in.make(p, attraction);
    if (!scope) registered_now(in.own_scope);
    set_help(in.part(0x1e4), 0xf48618, ask);
    set_help(in.part(0x190), 0xf34d7c, ask);
    set_help(in.part(0x238), 0xf48678, ask);
    set_help(in.part(0x28c), 0xf48654, ask);
    if (game(0x1103b9c)) in.place(0x100, 3, 0x1e4, 0x1301820);
    if (in.has(0x200)) call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, side_bar(), 7, in.part(0x190), 0x1301dec, 0x12facec);
    in.place(0x400, 0xb, 0x238, 0x12fce4c);
    in.place(0x800, 6, 0x28c, 0x1305aa0);
    in.open_last(0x632d00);
    return self;
}
static const uint8_t stall_pages_original[] = {0x6a, 0xff, 0x68, 0x7d, 0x05, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallPages::Build", 0x6367b0, stall_pages_original, &stall_pages_build, &g_stall_pages);

// ---- ShelterTool::Build(this, scope, page) (0xBA78D0): the tool bar's menus for shelters ----------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Four pages on the tool bar (Editor, Shelter, Gallery, Item), each opened by its button,
// and a view. It takes the place of the one made before (that one destroyed), tells what is listed at [0x10F2AEC] of itself, and opens
// the page asked for (4: the one last looked at, at [0x10F2AD0]; others none).
static volatile long g_shelter_tool;
static uint8_t *__fastcall shelter_tool_build(uint8_t *self, void *, EditorScope *scope, uint32_t page) {
    g_shelter_tool++;
    const AttractionMore in = {self, 0x13d060c};
    static const MorePage pages[4] = {{0x1c, {0xf9d38c, 0xf9d378, 0xf9d34c}, 0xf34420},
                                      {0x70, {0xf9d3d8, 0xf9d3c4, 0xf9d398}, 0xf9847c},
                                      {0xc4, {0xf9d424, 0xf9d410, 0xf9d3e4}, 0xf98d70},
                                      {0x118, {0xf9d470, 0xf9d45c, 0xf9d430}, 0xf65884}};
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    call<void>(0x441030, self + 0xc);
    in.at(0) = 0xf9d484, in.at(4) = 0xf9d480, in.at(0xc) = 0xf9d47c;
    for (const MorePage &p : pages) {
        Opener *const o = (Opener *)(self + p.at);
        o->make(tool_bar(), self, p.kind);
        in.part(p.at + 0x50) = new_opener_button(o, p.called, in.own_scope);
    }
    Window *const view = in.part(0x16c) = new_in_scope(0x1b0, 0xf4c3b4, in.own_scope, 0x813fc0);
    (void)view;
    if (!scope) registered_now(in.own_scope);
    static const uint32_t says_what[4] = {0x12feeac, 0x1305234, 0x12fb8f8, 0x12feffc}, pictures[4] = {0x12fe9f8, 0x12f94f8, 0x12faeac, 0x1301f20};
    for (int k = 0; k < 4; k++) says(in.part(pages[k].at + 0x50), says_what[k]);
    for (int k = 0; k < 4; k++) give_place(tool_bar(), k + 1, in.part(pages[k].at + 0x50), pictures[k]);
    call<void, Window *>(0x63a8e0, tool_bar(), in.part(0x16c));
    void **const made_before = (void **)(uintptr_t)0x13d0608;
    if (void *const old = *made_before) ((void(__thiscall *)(void *, uint32_t))(*(void ***)old)[0])(old, 1);
    struct Listed {
        Listed *next;
        uint32_t pad4;
        void *what;
    };
    Listed *n = *(Listed **)(uintptr_t)0x10f2aec;
    *made_before = self;
    while (n->next && n) {
        call<void>(0x6a1e20, n->what);
        n = n->next;
    }
    const uint32_t open = page == 4 ? game(0x10f2ad0) : page;
    if (open >= 1 && open <= 3) {
        const MorePage &p = pages[open - 1];
        own<void, Window *>(self + p.at + 4, 4, in.part(p.at + 0x50));
    }
    return self;
}
static const uint8_t shelter_tool_original[] = {0x6a, 0xff, 0x68, 0xdc, 0xb6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShelterTool::Build", 0xba78d0, shelter_tool_original, &shelter_tool_build, &g_shelter_tool);

// ---- PoolTool::Build(this, scope, page) (0xA857E0): the tool bar's menus for swimming pools -------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Two parts of its own (+0x24, +0x28) and a reference to no object yet (+0x30); pages
// on the tool bar (Editor, Paths, Extras (its opener made by 0xA9CBB0 with the pools' manager), Type, ChangingRooms), each opened by its
// button; a button to load a pool, a view and the colours. It takes the place of the one made before (that one destroyed), tells
// what is listed at [0x10F21AC] of itself, and opens the page asked for (0xA84AC0; 5: the one last looked at, at [0x10F2190]).
static volatile long g_pool_tool;
static uint8_t *__fastcall pool_tool_build(uint8_t *self, void *, EditorScope *scope, uint32_t page) {
    g_pool_tool++;
    const AttractionMore in = {self, 0x13cded0};
    const auto button = [&in](void *heard, uint32_t called) { return new_in_scope(0x164, called, in.own_scope, 0x6a2620, heard, 0x9365u); };
    const auto page_of = [&](uint32_t at, const Opener::Kind &kind, uint32_t called) {
        Opener *const o = (Opener *)(self + at);
        o->make(tool_bar(), self, kind);
        in.part(at + 0x50) = button(&o->heard, called);
    };
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    in.at(0xc) = 0xf90f18, in.at(0x10) = 0xf3391c;
    call<void>(0x441030, self + 0x14);
    in.at(0) = 0xf91088, in.at(4) = 0xf91084, in.at(0xc) = 0xf9106c, in.at(0x10) = 0xf91064, in.at(0x14) = 0xf91060;
    in.part(0x24) = made(0x234, 0xaa5500);
    in.part(0x28) = made(0x224, 0xa9ac20);
    in.at(0x2c) = 0;
    KindReference *const none = (KindReference *)(self + 0x30);
    refer(&none->to, ((uint8_t * (__cdecl *)())0x805750)());
    none->to.calls = 0xf911c4;
    none->as_kind = nullptr;
    none->looked = 1;
    in.at(0x4c) = 0, in.at(0x50) = 0, in.at(0x54) = 0;
    page_of(0x58, {0xf90f70, 0xf90f5c, 0xf90f30}, 0xf34420);
    page_of(0xac, {0xf90fbc, 0xf90fa8, 0xf90f7c}, 0xf911e4);
    {
        uint8_t *const pools = ((uint8_t * (__fastcall *)(uint32_t, uint32_t))0x8749e0)(0, 0) + 0x210;
        call<void, uint32_t, uint8_t *, uint8_t *>(0xa9cbb0, self + 0x100, 0, self, pools);
        in.part(0x16c) = button(self + 0x104, 0xf48644);
    }
    page_of(0x170, {0xf91008, 0xf90ff4, 0xf90fc8}, 0xf6b18c);
    page_of(0x1c4, {0xf91054, 0xf91040, 0xf91014}, 0xf911d4);
    if (void *const p = memory(0x13c)) {
        const Text text(wide_text(name_at(0xf911c8)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(in.own_scope));
        Window *const load = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, named, 0, 0x107);
        load->at(0) = 0xf90dc8, load->at(4) = 0xf90db4, load->at(0xd4) = 0xf90da0, load->at(0xdc) = 0xf90d9c;
        in.part(0x218) = load;
    } else in.part(0x218) = nullptr;
    in.part(0x21c) = new_in_scope(0x1b0, 0xf4c3b4, in.own_scope, 0x813fc0);
    in.part(0x220) = new_in_scope(0x1bc, 0xf34b20, in.own_scope, 0x6452f0, 0u, self + 0x10, 0u, 0u);
    if (!scope) registered_now(in.own_scope);
    static const uint32_t says_what[5][2] = {{0xfc, 0x1304338}, {0x16c, 0x12fd3c4}, {0xa8, 0x1302dc8}, {0x214, 0x13034c8}, {0x218, 0x12fcd34}};
    for (const auto &s : says_what) says(in.part(s[0]), s[1]);
    static const uint32_t places[4][3] = {{2, 0xfc, 0x130263c}, {3, 0x16c, 0x130400c}, {4, 0xa8, 0x1301874}, {5, 0x214, 0x1301eb0}};
    for (const auto &p : places) give_place(tool_bar(), p[0], in.part(p[1]), p[2]);
    {
        const NamedPicture load_picture(0xf3bd9c);
        give_place(tool_bar(), 6, in.part(0x218), (uint32_t)(uintptr_t)load_picture.found);
    }
    call<void, Window *>(0x63a8e0, tool_bar(), in.part(0x21c));
    void **const made_before = (void **)(uintptr_t)0x13cdecc;
    if (void *const old = *made_before) ((void(__thiscall *)(void *, uint32_t))(*(void ***)old)[0])(old, 1);
    struct Listed {
        Listed *next;
        uint32_t pad4;
        void *what;
    };
    Listed *n = *(Listed **)(uintptr_t)0x10f21ac;
    *made_before = self;
    while (n->next && n) {
        call<void>(0x6a1e20, n->what);
        n = n->next;
    }
    call<void, uint32_t>(0xa84ac0, self, page == 5 ? game(0x10f2190) : page);
    return self;
}
static const uint8_t pool_tool_original[] = {0x6a, 0xff, 0x68, 0xf5, 0x4b, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PoolTool::Build", 0xa857e0, pool_tool_original, &pool_tool_build, &g_pool_tool);

// ---- PathTool::Build(this, scope, b) (0x712190): the tool bar's menus for paths and queues -----------------------------------------------------
// thiscall, ret 8, gives this: its constructor. The path editor (+0x1C) and what opens its area popup, with that button; the lists of
// paths and of queues, each with an opener in memory of its own (that knows the list twice) and its button; the camera button; b kept
// at +0x9C. Then the buttons' help, pictures and places; the area popup opened when [0x10EDCB0] says so; each list told it is shown
// and made known to the paths' and the queues' keepers ([0x13063D8], [0x1306450], made the first time); the editor told (its slot
// 0xF8), and this made the tool [0x1306344] is for, told with 0.
namespace {
struct ShownBy {                         // what a keeper is told of a list: the list, and the tool showing it
    uint32_t calls;
    Window *list;
    uint8_t *tool;
};
void made_known(uint8_t *tool, Window *list, uint32_t calls, uint32_t keeper, uint32_t keeper_maker, uint32_t tell) {
    ShownBy shown = {calls, list, tool};
    call<void>(0x71a270, list);
    void *k = *(void **)(uintptr_t)keeper;
    if (!k) {
        void *const p = memory(0xc);
        k = p ? call<void *>(keeper_maker, p) : nullptr;
        *(void **)(uintptr_t)keeper = k;
    }
    call<void, ShownBy *>(tell, k, &shown);
}
}   // namespace
static volatile long g_path_tool;
static uint8_t *__fastcall path_tool_build(uint8_t *self, void *, EditorScope *scope, uint32_t b) {
    g_path_tool++;
    const AttractionMore in = {self, 0x130621c};
    const auto button = [&in](void *heard, uint32_t called, uint32_t how) { return new_in_scope(0x164, called, in.own_scope, 0x6a2620, heard, how); };
    // a list's opener, in memory of its own: it opens the list, which it knows a second time at +0x50
    const auto list_opener = [](Window *list) -> Opener * {
        Opener *const o = (Opener *)memory(0x54);
        if (!o) return nullptr;
        static const Opener::Kind kind = {0xf69cc8, 0xf69cb4, 0xf69c88};
        void *const bar = tool_bar();
        Window *const shown = list;
        call<void, uint32_t, void *>(0x63c840, o, 0, bar);
        o->opens = (uint32_t)(uintptr_t)shown;
        *(Window **)((uint8_t *)o + 0x50) = shown;
        o->calls = kind.calls, o->heard = kind.heard, o->shown = kind.shown;
        return o;
    };
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    call<void>(0x441030, self + 0xc);
    in.at(0) = 0xf69be8, in.at(4) = 0xf69be4, in.at(0xc) = 0xf69be0;
    in.part(0x1c) = made(0x310, 0x7187a0);
    in.at(0x20) = 0xffffffff;
    Opener *const area = (Opener *)(self + 0x28);
    area->make(tool_bar(), in.part(0x1c), {0xf69c30, 0xf69c1c, 0xf69bf0});
    if (void *const p = memory(0x164)) {
        const Text text(wide_text(name_at(0xf69d60)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(in.own_scope));
        Window *const w = call<Window *, uint32_t, const Text *, void *, uint32_t>(0x6a2620, p, 0, named, &area->heard, 0x8167);
        w->at(0) = 0xf69a38, w->at(4) = 0xf69a24, w->at(0xd4) = 0xf69a10, w->at(0xdc) = 0xf69a0c;
        in.part(0x78) = w;
    } else in.part(0x78) = nullptr;
    in.part(0x7c) = new_in_scope(0x148, 0xf69d54, in.own_scope, 0x71a5b0, 1u);
    Opener *const paths = *(Opener **)(self + 0x80) = list_opener(in.part(0x7c));
    in.part(0x84) = button(paths ? &paths->heard : nullptr, 0xf40174, 0x8234);
    in.part(0x88) = new_in_scope(0x148, 0xf69d48, in.own_scope, 0x71a5b0, 1u);
    Opener *const queues = *(Opener **)(self + 0x8c) = list_opener(in.part(0x88));
    in.part(0x90) = button(queues ? &queues->heard : nullptr, 0xf69d3c, 0x8234);
    if (void *const p = memory(0x13c)) {
        const Text text(wide_text(name_at(0xf69d1c)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(in.own_scope));
        Window *const w = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, named, 0, 0x100);
        w->at(0) = 0xf69900, w->at(4) = 0xf698ec, w->at(0xd4) = 0xf698d8, w->at(0xdc) = 0xf698d4;
        in.part(0x94) = w;
    } else in.part(0x94) = nullptr;
    self[0x98] = 0;
    in.at(0x9c) = b;
    if (!scope) registered_now(in.own_scope);
    {
        const Text help(kept_text(0x12fe5f4));
        call<void, const Text *>(0x6ae070, in.part(0x78), &help);
    }
    {
        const Text help(kept_text(0x1304260));
        call<void, const Text *>(0x6ae070, in.part(0x94), &help);
    }
    const auto place = [&in](uint32_t picture, uint32_t where, uint32_t w) {
        const NamedPicture named(picture);
        give_place(tool_bar(), where, in.part(w), (uint32_t)(uintptr_t)named.found);
    };
    place(0xf5c738, 0, 0x78);
    place(0xf59b7c, 1, 0x94);
    call<void>(0x712040, in.part(0x94));
    if (game(0x10edcb0)) own<void, Window *>(self + 0x2c, 4, in.part(0x78));
    set_tooltip(in.part(0x84), 0xf69d08);
    set_tooltip(in.part(0x90), 0xf69cf4);
    place(0xf69ce4, 4, 0x84);
    place(0xf69cd4, 5, 0x90);
    made_known(self, in.part(0x7c), 0xf69bd8, 0x13063d8, 0x7321c0, 0x730b80);
    made_known(self, in.part(0x88), 0xf69bdc, 0x1306450, 0x73ab80, 0x738620);
    own<void>(in.part(0x1c), 0xf8);
    *(uint8_t **)(uintptr_t)game(0x1306344) = self;
    call<void, uint32_t>(0x725d00, (void *)(uintptr_t)game(0x1306344), 0);
    return self;
}
static const uint8_t path_tool_original[] = {0x6a, 0xff, 0x68, 0xb8, 0xb6, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PathTool::Build", 0x712190, path_tool_original, &path_tool_build, &g_path_tool);

// ---- ShopPages::Build(this, scope, attraction) (0x635E90): the pages about a shop with stock -------------------------------------------------
// thiscall, ret 8, gives this: its constructor. An attraction's pages and two more; the stock (+0x238, made with the shop's kept part of
// kind [0x130B5C8]) and its page (+0x23C). The stock's page has a place, a picture and help only when the part is there and says so.
static volatile long g_shop_pages;
static uint8_t *__fastcall shop_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *attraction) {
    g_shop_pages++;
    const AttractionMore in = {self, 0x12f7e70};
    static const MorePage pages[2] = {{0x190, {0xf47d38, 0xf47d24, 0xf47cf8}, 0xf4864c}, {0x1e4, {0xf47d84, 0xf47d70, 0xf47d44}, 0xf48644}};
    // (what the shop keeps the part in)
    const auto stock_part = [attraction]() { return ((KeptPart *)(call<uint8_t *>(0x633720, attraction) + 0x94))->get(0x130b5c8); };
    in.begin(scope, attraction, 0xf47c8c, 0xf47c88, 0xf47c80, 0xf47c78);
    for (const MorePage &p : pages) in.make(p, attraction);
    if (void *const p = memory(0x1a0)) in.part(0x238) = call<Window *, uint32_t, uint32_t, uint8_t *>(0x4224f0, p, 0, 0, stock_part());
    else in.part(0x238) = nullptr;
    in.part(0x23c) = new_in_scope(0x140, 0xf4863c, in.own_scope, 0x6338d0, in.part(0x238));
    if (!scope) registered_now(in.own_scope);
    set_help(in.part(0x1e0), 0xf48618, ask);
    set_help(in.part(0x234), 0xf485f4, ask);
    in.place(0x20, 3, 0x1e0, 0x1301820);
    in.place(0x40, 5, 0x234, 0x12fc500);
    if (uint8_t *const part = stock_part()) {
        if (field<uint8_t>(part, 0x9c)[7] & 2 || field<uint8_t>(part, 0x84)[0x15] & 1) {
            {
                const NamedPicture picture(0xf485e0);
                if (in.has(0x80)) give_place(side_bar(), 6, in.part(0x23c), (uint32_t)(uintptr_t)picture.found);
            }
            set_help(in.part(0x23c), 0xf485c4);
        }
    }
    in.open_last(0x632b40);
    return self;
}
static const uint8_t shop_pages_original[] = {0x6a, 0xff, 0x68, 0x57, 0x03, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShopPages::Build", 0x635e90, shop_pages_original, &shop_pages_build, &g_shop_pages);

// ---- TransportPages::Build(this, scope, attraction) (0x637250): the pages about a transport ride -----------------------------------------------
// thiscall, ret 8, gives this: its constructor. An attraction's pages, one more, and the stations' page (+0x1E4). The page last looked at
// is opened again; the eighth (the new one) through its own opener.
static volatile long g_transport_pages;
static uint8_t *__fastcall transport_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *attraction) {
    g_transport_pages++;
    const AttractionMore in = {self, 0x12f7e54};
    static const MorePage page = {0x190, {0xf47eb4, 0xf47ea0, 0xf47e74}, 0xf486a0};
    in.begin(scope, attraction, 0xf47ccc, 0xf47cc8, 0xf47cc0, 0xf47cb8);
    in.make(page, attraction);
    in.part(0x1e4) = new_in_scope(0x150, 0xf486c0, in.own_scope, 0x634430, attraction);
    if (!scope) registered_now(in.own_scope);
    set_help(in.part(0x1e0), 0xf48678, ask);
    set_help(in.part(0x1e4), 0xf34d7c, ask);
    in.place(0x1000, 0xb, 0x1e0, 0x12fce4c);
    if (in.has(0x2000)) call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, side_bar(), 7, in.part(0x1e4), 0x1301dec, 0x12facec);
    uint32_t &last = *(uint32_t *)0x10eeaac;
    const uint32_t was = last;
    const uint32_t now = call<uint8_t, uint32_t>(0x631d30, self, was) ? was : 0;
    last = now;
    if (call<uint8_t, uint32_t>(0x631d30, self, now) && now == 8) own<void, Window *>(self + 0x194, 4, in.part(0x1e0));
    else call<void, uint32_t>(0x632930, self, now);
    return self;
}
static const uint8_t transport_pages_original[] = {0x6a, 0xff, 0x68, 0x8d, 0x06, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TransportPages::Build", 0x637250, transport_pages_original, &transport_pages_build, &g_transport_pages);
