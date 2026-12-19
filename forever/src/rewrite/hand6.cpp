// Hand-written rewrites, batch 6 on: larger functions (loaders, builders) written from what they do. Their tests are in
// tools/equiv/tests/hand6.inc, using its generic stand-ins.
#include "rewrite.h"

namespace {
typedef void *(__cdecl *Alloc)(uint32_t);
typedef void(__cdecl *Free)(void *);
const Alloc h6_alloc = (Alloc)0xbcdfc0;

// A shared text {count, ..., +0xC characters} made from a C text: 16 new bytes (none without memory) built by 0xBCFB10.
int32_t *h6_text_c(const char *c) {
    void *memory = h6_alloc(0x10);
    return memory ? ((int32_t * (__thiscall *)(void *, const char *))0xbcfb10)(memory, c) : nullptr;
}
// A shared text let go: its count down, and at 0 its characters (0xBCE010) and itself (0xBCE000) freed. The holder is read
// again after the count goes down, as the game does.
void h6_let_go(int32_t *volatile *held) {
    --**held;
    int32_t *text = *held;
    if (*(volatile int32_t *)text == 0) {
        ((Free)0xbce010)((void *)(uintptr_t)(uint32_t)text[3]);
        ((Free)0xbce000)(text);
    }
}
// A shader looked up by name in a shader table (0xBDF160 or 0xBDF180, given the holder of the name's text): the name made a
// text for it, then let go.
uint32_t h6_shader(uint32_t lookup, void *table, const char *name) {
    int32_t *volatile text = h6_text_c(name);
    const uint32_t found = ((uint32_t(__thiscall *)(void *, void *))lookup)(table, (void *)&text);
    h6_let_go(&text);
    return found;
}
}   // namespace

// ---- ShapeShaders::Load(which) (0xCE1390; which in ecx): the shape shaders, looked up the first time -------------------
// The first time (the flag at 0x1400808 clear), ShapeAll, ShapeAlphaMask, ShapeShadowOpaque, ShapeShadowAlphaMask and
// ShapeShadowAlpha are looked up in the shader table [0x13D0E04] (0xBDF160) into the five dwords at 0x14007F4, and the
// flag set. Gives the one asked for.
static volatile long g_shape_shaders;
static uint32_t __fastcall shapeshaders_load(int32_t which) {
    g_shape_shaders++;
    uint32_t *const shaders = (uint32_t *)0x14007f4;
    if (!*(volatile uint8_t *)0x1400808) {
        static const uintptr_t names[5] = {0xfc59f0, 0xfc59e0, 0xf779cc, 0xf779e0, 0xf779f8};
        for (int k = 0; k < 5; k++) shaders[k] = h6_shader(0xbdf160, *(void *volatile *)0x13d0e04, (const char *)names[k]);
        *(volatile uint8_t *)0x1400808 = 1;
    }
    return shaders[which];
}
static const uint8_t shapeshaders_load_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x5f, 0x72, 0xea};
REWRITE("ShapeShaders::Load", 0xce1390, shapeshaders_load_original, &shapeshaders_load, &g_shape_shaders);

// ---- DepthOfField::DepthOfField() (0xCB1650): constructor (table 0xFC0A50) -------------------------------------------------
// +4 = 1, +8 = +0xC = 0, +0x10 = -1.0, +0x14 = 1, +0x18..+0x20 = 0, +0x44 = 0. Its vertex layout (+0x24): the declaration made
// from the 3 bytes at 0x10F3444 (0xBD95B0) and registered (0xBEC370, kind 9). Three vertex buffers from it (Call10IfReady
// 0xBE8FE0) at +0x28 (3 streams), +0x2C and +0x30 (4 each), and its four shaders (GE_DOF_ApplyRamp, GE_DOF_Apply2,
// GE_DOF_Apply3, GE_OpaqueTexture) looked up in the shader table [0x13D0E04] (0xBDF180) at +0x34..+0x40. Gives itself.
static volatile long g_dof_ctors;
static uint32_t *__thiscall depthoffield_ctor(uint32_t *self) {
    g_dof_ctors++;
    self[1] = 1;
    self[0] = 0xfc0a50;
    self[2] = 0, self[3] = 0;
    self[4] = 0xbf800000;   // -1.0
    self[5] = 1;
    self[6] = 0, self[7] = 0, self[8] = 0;
    self[0x44 / 4] = 0;
    uint32_t declaration;
    ((void(__fastcall *)(uint32_t *, uint32_t, uint32_t))0xbd95b0)(&declaration, 0x10f3444, 3);
    const uint32_t layout = ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec370)(9, 0, declaration);
    self[0x24 / 4] = layout;
    typedef uint32_t(__fastcall * Buffer)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    self[0x28 / 4] = ((Buffer)0xbe8fe0)(3, layout, 0, 3, 0, 3, 0, 0, 0, 0);
    self[0x2c / 4] = ((Buffer)0xbe8fe0)(4, self[0x24 / 4], 0, 3, 3, 6, 3, 0, 0, 0);
    self[0x30 / 4] = ((Buffer)0xbe8fe0)(4, self[0x24 / 4], 0, 3, 6, 9, 6, 0, 0, 0);
    static const uintptr_t names[4] = {0xfc0a9c, 0xfc0a8c, 0xfc0a7c, 0xfc0a68};
    for (int k = 0; k < 4; k++) self[0x34 / 4 + k] = h6_shader(0xbdf180, *(void *volatile *)0x13d0e04, (const char *)names[k]);
    return self;
}
static const uint8_t depthoffield_ctor_original[] = {0x6a, 0xff, 0x68, 0x94, 0x5d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("DepthOfField::DepthOfField", 0xcb1650, depthoffield_ctor_original, &depthoffield_ctor, &g_dof_ctors);

// ---- GE_Device::LoadPassShaders() (0xC061D0) --------------------------------------------------------------------------------
// The device's shader sources (GE_Common.dgf, GE_Xbox.dgf and GE_Windows.dgf, the texts at 0xFA1540, 0xFA1968, 0xFA4D30) put
// into a source buffer (made with room for 0x10000, 0xC0BED0; each added by 0xC16280), compiled into the device's shader table
// (+0x448, 0xBE3820 with 0) and the buffer destroyed (0xC0FDB0). Then GE_Device_DofFill, GE_Device_ShadowRender and
// GE_Device_OcclusionQuery looked up in the table (0xBDF180) at +0x4FC..+0x504, and the table handed to +0x474 (0xC9C210),
// whose answer is given back.
static volatile long g_pass_shaders;
static uint32_t __thiscall gedevice_loadpassshaders(uint8_t *self) {
    g_pass_shaders++;
    alignas(4) uint8_t source[0x278];
    ((void(__thiscall *)(void *, uint32_t))0xc0bed0)(source, 0x10000);
    static const uintptr_t files[3] = {0xfa1540, 0xfa1968, 0xfa4d30};
    for (int k = 0; k < 3; k++) ((void(__thiscall *)(void *, uintptr_t))0xc16280)(source, files[k]);
    ((void(__thiscall *)(void *, void *, uint32_t))0xbe3820)(*(void **)(self + 0x448), source, 0);
    ((void(__thiscall *)(void *))0xc0fdb0)(source);
    static const uintptr_t names[3] = {0xfa6120, 0xfa6108, 0xfa60ec};
    for (int k = 0; k < 3; k++) *(uint32_t *)(self + 0x4fc + 4 * k) = h6_shader(0xbdf180, *(void *volatile *)(self + 0x448), (const char *)names[k]);
    return ((uint32_t(__thiscall *)(void *, void *))0xc9c210)(*(void **)(self + 0x474), *(void **)(self + 0x448));
}
static const uint8_t gedevice_loadpassshaders_original[] = {0x6a, 0xff, 0x68, 0xe6, 0xed, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("GE_Device::LoadPassShaders", 0xc061d0, gedevice_loadpassshaders_original, &gedevice_loadpassshaders, &g_pass_shaders);

// ======== names by number: a new wide text of the name, kept in the place given (none without memory) ========
namespace {
void **h6_named(void **out, uintptr_t name) {
    void *memory = h6_alloc(0x10);
    *out = memory ? ((void *(__thiscall *)(void *, uintptr_t))0xbcf850)(memory, name) : nullptr;
    return out;
}
// the name for v from a table of n (any other v: the fallback)
template <size_t N> uintptr_t h6_pick(const uintptr_t (&names)[N], uint32_t v, uintptr_t fallback) { return v < N ? names[v] : fallback; }
}   // namespace

// ---- ObjectFilter::Names(out, v) (0x6743C0; out in ecx, v in edx): the object filter categories' names ---------------------
// 0 Transport_Standard, 3 Coaster_Steel, 15-17 Coaster_Wooden / _Suspended / _Water, 21 Transport_Safari, 22-25 Scenery_Tree,
// _Plant, _Shrub, _Flower, 27-32 _Misc, _Lamp, _SmallProp, _MediumProp, _LargeProp, _AnimatronicProp, 52-59 _Bin, _Seat,
// _Sign, _PhotoSpot, _Walls, _Roof, _Corners, _WaterCannon; anything else "!!!".
static volatile long g_filter_names;
static void **__fastcall objectfilter_names(void **out, uint32_t v) {
    g_filter_names++;
    static const uintptr_t names[60] = {
        0xf4fce8, 0xf4fb98, 0xf4fb98, 0xf4fd30, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98,
        0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fd20, 0xf4fd0c, 0xf4fcfc, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fcd4, 0xf4fcc4, 0xf4fcb4,
        0xf4fca4, 0xf4fc94, 0xf4fb98, 0xf4fc30, 0xf4fbf0, 0xf4fc80, 0xf4fc6c, 0xf4fc58, 0xf4fc40, 0xf4fb98, 0xf4fb98, 0xf4fb98,
        0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98,
        0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fb98, 0xf4fbe4, 0xf4fbd4, 0xf4fbc4, 0xf4fbb0, 0xf4fc20, 0xf4fc10, 0xf4fc00, 0xf4fb9c};
    return h6_named(out, h6_pick(names, v, 0xf4fb98));
}
static const uint8_t objectfilter_names_original[] = {0x6a, 0xff, 0x68, 0xd3, 0x86, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("ObjectFilter::Names", 0x6743c0, objectfilter_names_original, &objectfilter_names, &g_filter_names);

// ---- AnimalPlay::StateNames(out, v) (0xB21F60; out in ecx, v in edx): an animal play state's name ------------------------
// 1 State_OrientSelf, 2 State_MoveTo, 4-8 State_Play, _PlayTimeout, _PlayIn1, _PlayIn2, _PlayLoop, 9 State_SitWaitTimeout,
// 10-11 State_PlayOut1 / 2, 12 State_Finished, 13 State_StandWait, 14 State_StandOnce, 15 State_SitWait, 16 State_WanderOff;
// anything else UNUSED_OR_BROKEN.
static volatile long g_play_names;
static void **__fastcall animalplay_statenames(void **out, uint32_t v) {
    g_play_names++;
    static const uintptr_t names[16] = {0xf986d0, 0xf986e4, 0xf98624, 0xf986c4, 0xf986b0, 0xf986a0, 0xf98690, 0xf98680,
                                        0xf98638, 0xf98670, 0xf98660, 0xf98724, 0xf98714, 0xf98704, 0xf986f4, 0xf98650};
    return h6_named(out, h6_pick(names, v - 1, 0xf98624));
}
static const uint8_t animalplay_statenames_original[] = {0x6a, 0xff, 0x68, 0x60, 0x1c, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("AnimalPlay::StateNames", 0xb21f60, animalplay_statenames_original, &animalplay_statenames, &g_play_names);

// ---- TutorialSetup::TriggerNames(out, v, short) (0xA20C50; out in ecx, v in edx): a tutorial trigger's name ----------------
// 0 "do not use", 1-5 open, close, click, scenery item placed, window already open: short (Open, Close, Click, ...) when the
// byte given is set, else long (On Open, On Close, On Click (Buttons only), ...); anything else "invalid trigger".
static volatile long g_trigger_names;
static void **__fastcall tutorialsetup_triggernames(void **out, uint32_t v, uint32_t short_names) {
    g_trigger_names++;
    static const uintptr_t brief[6] = {0xf88484, 0xf38254, 0xf3d89c, 0xf8847c, 0xf88468, 0xf88454};
    static const uintptr_t full[6] = {0xf88484, 0xf8843c, 0xf88430, 0xf88418, 0xf88400, 0xf883e8};
    return h6_named(out, (uint8_t)short_names ? h6_pick(brief, v, 0xf88444) : h6_pick(full, v, 0xf88444));
}
static const uint8_t tutorialsetup_triggernames_original[] = {0x6a, 0xff, 0x68, 0x3a, 0xac, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("TutorialSetup::TriggerNames", 0xa20c50, tutorialsetup_triggernames_original, &tutorialsetup_triggernames, &g_trigger_names);

// ---- WildAnimal::SpeciesStats(out, v) (0xBBEFA0, thiscall, the object unused): a species statistic's game text name -------
// 0-8 WildAnimalSpeciesStat_NumPrey, _Prey, _BreedingHappinessReq, _BreedingSpaceReq, _VerticalStepReach, _DietType,
// _MonthsBetweenBirths, _BabiesPrePregnancyAv..., _GestationPeriod; anything else the empty text.
static volatile long g_species_stats;
static void **__thiscall wildanimal_speciesstats(void *, void **out, uint32_t v) {
    g_species_stats++;
    static const uintptr_t names[9] = {0xf9fc70, 0xf9fc54, 0xf9fc28, 0xf9fc00, 0xf9fbd8, 0xf9fbb8, 0xf9fb8c, 0xf9fb60, 0xf9fb38};
    return h6_named(out, h6_pick(names, v, 0xf264ad));
}
static const uint8_t wildanimal_speciesstats_original[] = {0x6a, 0xff, 0x68, 0x2e, 0xcb, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("WildAnimal::SpeciesStats", 0xbbefa0, wildanimal_speciesstats_original, &wildanimal_speciesstats, &g_species_stats);

// ---- WildAnimal::GeneticStats(out, v) (0xBBECA0, thiscall, the object unused): a genetic statistic's game text name -------
// 0-5 WildAnimalGeneticStat_Hunger, _PeepEnjoyment, _Social, _WaterBodyRequirement, _AdolescencePeriod, _Active; anything
// else the empty text.
static volatile long g_genetic_stats;
static void **__thiscall wildanimal_geneticstats(void *, void **out, uint32_t v) {
    g_genetic_stats++;
    static const uintptr_t names[6] = {0xf9fb18, 0xf9faf4, 0xf9fad4, 0xf9faa8, 0xf9fa80, 0xf9fa60};
    return h6_named(out, h6_pick(names, v, 0xf264ad));
}
static const uint8_t wildanimal_geneticstats_original[] = {0x6a, 0xff, 0x68, 0x8d, 0xca, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("WildAnimal::GeneticStats", 0xbbeca0, wildanimal_geneticstats_original, &wildanimal_geneticstats, &g_genetic_stats);

// ---- AnimalCrate::StateName(out, v) (0xB4B290; out in ecx, v in edx) --------------------------------------------------------
// 0-5 State_Closed, _Dropping, _Opening, _Opened, _FadeIn, _WaitingToBePickedUp; anything else INVALID STATE.
static volatile long g_crate_names;
static void **__fastcall animalcrate_statename(void **out, uint32_t v) {
    g_crate_names++;
    static const uintptr_t names[6] = {0xf99cd0, 0xf99cc0, 0xf99c90, 0xf99ca0, 0xf99cb0, 0xf99c74};
    return h6_named(out, h6_pick(names, v, 0xf99c64));
}
static const uint8_t animalcrate_statename_original[] = {0x6a, 0xff, 0x68, 0x5d, 0x4e, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("AnimalCrate::StateName", 0xb4b290, animalcrate_statename_original, &animalcrate_statename, &g_crate_names);

// ---- Challenge::StateName(out) (0x6C4D80, thiscall): the name of the challenge's state (+0x44) ------------------------
// 0-6 State_NotStarted, _PromptPlayerToStart, _InProgress, _Completed, _Failed, _Postponed, _Declined; anything else Unknown.
static volatile long g_challenge_names;
static void **__thiscall challenge_statename(uint8_t *self, void **out) {
    g_challenge_names++;
    static const uintptr_t names[7] = {0xf625fc, 0xf625e0, 0xf625cc, 0xf625bc, 0xf625ac, 0xf6259c, 0xf6258c};
    return h6_named(out, h6_pick(names, *(uint32_t *)(self + 0x44), 0xf62584));
}
static const uint8_t challenge_statename_original[] = {0x6a, 0xff, 0x68, 0x68, 0x0a, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("Challenge::StateName", 0x6c4d80, challenge_statename_original, &challenge_statename, &g_challenge_names);

// ---- Text::Mode49D270(out) and Text::Mode49CEB0(out) (out in ecx): the weight and length units' names for the game's units --
// setting [0x10EE248]: 0 and 2 metric (kg, m), 1 imperial (lb, ft); anything else "???".
static volatile long g_unit_names;
template <uintptr_t METRIC, uintptr_t IMPERIAL> static void **__fastcall text_unitname(void **out) {
    g_unit_names++;
    const uint32_t units = *(volatile uint32_t *)0x10ee248;
    return h6_named(out, units == 1 ? IMPERIAL : units == 0 || units == 2 ? METRIC : 0xf30568);
}
static const uint8_t text_mode49d270_original[] = {0x6a, 0xff, 0x68, 0x21, 0xfd, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("Text::Mode49D270", 0x49d270, text_mode49d270_original, (&text_unitname<0xf30584, 0xf30588>), &g_unit_names);
static const uint8_t text_mode49ceb0_original[] = {0x6a, 0xff, 0x68, 0x81, 0xfc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("Text::Mode49CEB0", 0x49ceb0, text_mode49ceb0_original, (&text_unitname<0xf30560, 0xf30564>), &g_unit_names);

// ---- start-up name lists: each name made a wide text (0xBCF850, or 0xBCFB10) into its global in turn (none without memory),
// then the list's clean-up registered (atexit), whose answer is given back.
//   AnimalAnimations::Names (0xF13DA0): 31 names (Walk, ...) into 0x1400778 on; clean-up 0xF25A80.
//   ParkThemes::Names (0xEE6240): 8 (Mountain, ...) into 0x1341874 on; clean-up 0xF226C0.
//   FountainKinds::Names (0xEDE240): 3 (splash, ...) into 0x1310E88 on; clean-up 0xF21220.
//   TexCoords::Names (0xF03880): 4 (TexCoord0, ...; by 0xBCFB10) into 0x13E6B94 on; clean-up 0xF251D0.
namespace {
struct NameList {
    const uintptr_t *names;
    uint32_t count, globals, make, cleanup;
};
const uintptr_t animation_names[31] = {0xf355f0, 0xf9b0b4, 0xf5b2ec, 0xfc59d8, 0xfc59d0, 0xfc59c4, 0xfc59bc, 0xfc59b4, 0xfc59ac, 0xfc59a4, 0xfc599c,
                                       0xfc5994, 0xfc5988, 0xfc597c, 0xfc5974, 0xfc5968, 0xfc595c, 0xfc5954, 0xfc5948, 0xfc593c, 0xfc5930, 0xfc5920,
                                       0xfc591c, 0xfc5910, 0xfc5900, 0xfc58f8, 0xfc58f0, 0xfc58e8, 0xfc58e0, 0xfc58d8, 0xfc58d0};
const uintptr_t theme_names[8] = {0xf85eb8, 0xf85eb0, 0xf85ea8, 0xf85ea0, 0xf85e98, 0xf85e90, 0xf85e88, 0xf85e80};
const uintptr_t fountain_names[3] = {0xf7846c, 0xf78468, 0xf7845c};
const uintptr_t texcoord_names[4] = {0xfb7294, 0xfb7288, 0xfb727c, 0xfb7270};
constexpr NameList name_lists[4] = {{animation_names, 31, 0x1400778, 0xbcf850, 0xf25a80},
                                    {theme_names, 8, 0x1341874, 0xbcf850, 0xf226c0},
                                    {fountain_names, 3, 0x1310e88, 0xbcf850, 0xf21220},
                                    {texcoord_names, 4, 0x13e6b94, 0xbcfb10, 0xf251d0}};
}   // namespace
static volatile long g_name_lists;
template <int K> static int __cdecl names_at_startup() {
    g_name_lists++;
    const NameList &list = name_lists[K];
    for (uint32_t i = 0; i < list.count; i++) {
        void *memory = h6_alloc(0x10);
        ((void *volatile *)(uintptr_t)list.globals)[i] = memory ? ((void *(__thiscall *)(void *, uintptr_t))list.make)(memory, list.names[i]) : nullptr;
    }
    return ((int(__cdecl *)(uintptr_t))0xddc870)(list.cleanup);
}
static const uint8_t animalanimations_names_original[] = {0x6a, 0xff, 0x68, 0xf1, 0x71, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("AnimalAnimations::Names", 0xf13da0, animalanimations_names_original, &names_at_startup<0>, &g_name_lists);
static const uint8_t parkthemes_names_original[] = {0x6a, 0xff, 0x68, 0xee, 0x6a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("ParkThemes::Names", 0xee6240, parkthemes_names_original, &names_at_startup<1>, &g_name_lists);
static const uint8_t fountainkinds_names_original[] = {0x6a, 0xff, 0x68, 0x25, 0x23, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("FountainKinds::Names", 0xede240, fountainkinds_names_original, &names_at_startup<2>, &g_name_lists);
static const uint8_t texcoords_names_original[] = {0x6a, 0xff, 0x68, 0xca, 0x1e, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00};
REWRITE("TexCoords::Names", 0xf03880, texcoords_names_original, &names_at_startup<3>, &g_name_lists);
