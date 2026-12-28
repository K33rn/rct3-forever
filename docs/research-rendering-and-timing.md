# RollerCoaster Tycoon 3: save checksum, particles, lasers, rendering and timing

Findings collected while studying RollerCoaster Tycoon 3's save files, overlay archives (`Particles.common.ovl`,
`Main.common.ovl`, `Style/`), and runtime behaviour. Where an address is given below, it has been cross-checked
against the supported **unpatched Platinum / Gold `RCT3plus.exe`** (PE time stamp `0x434E4089`) function list in
[functions.csv](functions.csv). Findings marked **Complete Edition only — verify on `RCT3plus.exe`** come from
the 2020 Steam Complete Edition (`RCT3.exe`) and intentionally omit Complete Edition virtual addresses so they are
never confused with `RCT3plus.exe` addresses during rewriting.

## 1. Verified in `RCT3plus.exe` (`0x434E4089`)

| Area | Address in `RCT3plus.exe` | Status in Forever | Notes |
|---|---|---|---|
| Save / designer 4-byte checksum | `0x801d50` (checksum loop at `0x801de4`, `+0x94`) | `documented` (`Regions::Bytes801D50`) | Rolling Adobe `eexec`-style checksum stored at the end of headered `.frw`, `.las`, and `.dat` files (formula below) |
| Emitter / base lifetime update | `0x9c75e0` | `documented` (`Particles::Update9C75E0`) | Updates emitter state over `BASE.Lifetime` (1,069 bytes) |
| Particle update | `0x9c8390` | `documented` (`Particles::Update9C8390`) | Per-tick spin, `UpScale`, `GravityScale`, `Drag`, position integration, and velocity reframe (2,273 bytes) |
| Emitter spawn | `0x9cbdf0` | `documented` (`Particles::Spawn9CBDF0`) | Time-window crossing, `TimeRandom` pose interpolation, spin angles, and child spawning (3,066 bytes) |
| Particle billboard / burn-trail drawing | `0x9cf070` (`0x9cf24f`, `0x9cf3b7` inside `+0x1df`/`+0x347`; `0x9d0170` at `+0x1100`) | `documented` (`Particles::Draw9CF070`) | Camera-facing quad fill, `VelStretch` corner offset, and `BurnTrail` ribbon rendering (4,480 bytes) |
| Own-axis frame rotations (`X`, `Y`, `Z`) | `0xbedd30`, `0xbeddc0`, `0xbede50` | **rewritten** (`Matrix::TurnPairs`) | Used by particle spin and emitter updates (`Matrix::TurnAboutX/Y/Z` in [notes/physics.md](notes/physics.md)) |
| World-axis vector rotations (`X`, `Y`, `Z`) | `0xbedee0`, `0xbedf70`, `0xbee000` | **rewritten** (`Matrix::TurnPairs`) | World-space counterparts (`RotateX2`, `TurnColumnsAboutY`, `RotateZ2` in [notes/physics.md](notes/physics.md)) |

### Save container and rolling checksum (`0x801d50`, inner `+0x94` at `0x801de4`)

Headered designer and park files (`.frw`, `.las`, `.fwd`, `.dat`) share the same uncompressed container layout:

```text
[ Optional 80-byte header (magic 0xF11EDA2A) ]
[ Type schema dictionary: type count + recursive field definitions ]
[ Object table: object count + (type index, uint64 id, field payloads) ]
[ Optional 4-byte little-endian checksum trailer ]
```

Over every byte from byte `0` of the 80-byte header through the final byte of the object table (verified across
`.frw`, `.las`, and multi-megabyte `.dat` saves up to 47.7 MB):

- Start with `s = 0` (32-bit unsigned) and `r = 55665` (16-bit unsigned).
- For each byte `b`:
  - `c = ((r >> 8) ^ b) & 0xFF`
  - `s = (s + c) & 0xFFFFFFFF`
  - `r = (0x58BF - (c + r) * 0x3193) & 0xFFFF`
- Store `s` as the final 4-byte little-endian integer. A missing or wrong checksum causes the AFE, laser designer,
  and park loader to reject the file as corrupted.

**Round-trip invariants worth knowing when rewriting loaders/savers:**
- Unmodified `float32` fields can hold `-0.0` (`0x80000000`) or uninitialized NaN bit patterns in inactive slots
  (for example `Blender.FixedPts[NumPts:]` filled with `0xFFFFFFFF`). Only active slots `[0:NumPts]` carry real values.
- Most strings use a 4-byte `0xEFEFEFEF` prefix followed by UTF-16LE bytes (no NUL terminator), though older/special
  strings may use Latin-1 or carry trailing NULs.
- Zero is a valid value for `ColourModifier*`, `StrengthModifier`, `TrailDuration`, `RenderType`, `PointTime`, and
  `Float`.
- In-park MixMaster `.dat` entries are kept sorted chronologically by `Time`.

### Firework `.frw` container variants (verified across 4,530 files)

The three firework object schemas (`ParticleBaseDesc` 29 fields, `ParticleEmitterDesc` 20 fields, `ParticleDesc`
49 fields) are identical across Vanilla, Soaked!, Wild!, Platinum, and Complete Edition; only the wrapper differs:

| Variant | Header / checksum | Type dictionary | Notes |
|---|---|---|---|
| Vanilla game-folder `.frw` | None (0 bytes) | 146 types | Global engine dictionary without `MowableGrass` |
| Wild! / Platinum game-folder `.frw` | None (0 bytes) | 147 types | Adds `MowableGrass` |
| In-game AFE designer `.frw` | 80-byte (`0xF11EDA2A`) + 4-byte checksum | 3 types only | Header `uint32[7]` (bytes `28..31`) holds expansion version (`2` = Soaked!, `3` = Wild!/Platinum/Complete) |

### Particle physics, emitter spawning, and billboard quirks

The behaviours below match `RCT3plus.exe` (`0x9c75e0`, `0x9c8390`, `0x9cbdf0`, `0x9cf070`) and should be checked
carefully when rewriting those functions (exact instruction-level constants were also cross-checked in Complete Edition):

1. **Per-tick particle integration order (`0x9c8390`):**
   - Advance age fraction: `lifeFrac = min(1.0f, lifeFrac + dt / pLife)`.
   - Apply local `turnOwnX(SpinRateX * dt)` and `turnOwnY(SpinRateY * dt)` **before** `UpScale`, re-orthonormalizing
     periodically (every `> 100` calls). Because pitch/roll runs first, tilting local `row2` (`up`) into `row1`
     (`dir`) turns `UpScale` into real forward/backward thrust on spinning fireworks.
   - Gravity is `GravityScale * -9.81f` along Y; `UpScale` adds `UpScale * +9.81f` along local `row2`; `Drag` acts
     only on existing velocity (`vel_new = vel * (1 - Drag * dt) + (a_up + a_grav) * dt`), and `pos_new = pos + vel_new * dt`
     with no `y = 0` ground clamp.
   - Re-align `row1` along `vel_new` (`reframe`). If `|vel_new| == 0` on an upright frame, the fallback basis
     collapses `row2` to `(0, 0, 0)` and downstream `ParticleRelative = 1` children collapse on later ticks after
     orthonormalization.
2. **Emitter spawning (`0x9cbdf0`):**
   - Emitters with `EndTime <= 0` never fire. `N == 1` fires at `StartTime`.
   - Child emitters are evaluated on a particle's final tick (`f1 = min(1.0, age / life)`) before removing dead
     particles so death-tick bursts (`StartTime = 1.0, EndTime = 1.0`) always fire.
   - `TimeRandom` only jitters the within-tick parent interpolation weight `w = (t_cur - f0) / (f1 - f0) + (rand01() - 0.5) * TimeRandom`
     for blending parent position and matrix (which is then orthonormalized before emitter spin). It does not shift
     the emit window itself.
   - Emitter `SpinRateX/Y/Z` uses the **un-randomized** descriptor `Lifetime`, so `LifetimeRandom > 0` keeps spin
     symmetry intact.
   - Child minimum randomized lifetime is clamped to `>= 0.05f` seconds.
3. **`:psi` (`ParticleSkin`) layout in `Particles.common.ovl`:**
   - Note: `Particles.common.ovl` and `Particles.unique.ovl` in the 2026 Steam Complete Edition are byte-identical to
     2005 Classic/Platinum.
   - `+0x00` `frameCount` (`uint32`), `+0x04` pointer to `4 * float32` UV rect pointers (V flipped `1 - v`),
     `+0x08` texture page symbol (names starting with `particleadditive` select additive blend),
     `+0x0C` `use_alpha` flag (`1` only on `Puke`, `SmokeAnim`, `WaterAnim`, `ConcreteAnim`, `Bubble0`, `Spray0`;
     the remaining 35 sprites are additive glow only),
     `+0x10` `animMode` (`0` = looping `fmod`, `1` = one-shot over life),
     `+0x14` `animDuration` in seconds (`ElectricAnim` 0.15, `WaterAnim` 0.20, `FireAnim` 0.75, `SmokeAnim` /
     `ConcreteAnim` 2.00).
4. **Billboards and burn trails (`0x9cf070`):**
   - `AnimTimeScale` **divides** animation speed (`invPeriod = 1.0f / (AnimTimeScale * animDuration)`).
   - `CameraSpinRate` uses the **un-randomized** descriptor `Lifetime`.
   - `VelStretch` (`0x9cf24f`, `0x9cf3b7`) adds `±0.5 * (vel * VelStretch)` in view space to quad corners based on
     `sign(dot(cornerOffset, viewVel))`.
   - `BurnTrail` (`0x9d0170`) draws an additive RGB ribbon (half-width `0.5 * BurnSize`) storing each vertex's
     premultiplied colour at record time, connecting the live head to the particle and decaying over
     `BurnLength * 0.025s` after particle death.

### Known particle bugs in the original game (verified in Complete Edition; check `RCT3plus.exe`)

- **Frame-0 "glitter bug" & `FWFlares01_07` black-blob bug:**
  - `Particles.common.ovl` ships stray opaque black pixels (`maxAlpha = 254`, 576 pixels) in the corner of
    `FWFlares01_07` even though its `:psi +0x0C` (`use_alpha`) flag is `0`.
  - When a particle is newly added, its `D3DCOLOR` field (`+0x74` in Complete Edition) is left uninitialized until
    the next `Update()`. Because `UpdateList` iterates forward in file load order, if a park/file lists a child
    `ParticleDesc` before its parent (or a `ParticleBaseDesc` before its `ParticleSource`), the newborn particle
    reaches billboard drawing on Frame 0 with uninitialized heap garbage in its colour/alpha byte — flashing random
    RGB ("glitter bug") and stamping `FWFlares01_07`'s opaque black pixels. On Frame 1, `Update()` overwrites the
    colour and clears alpha for additive sprites.
  - Because `RCT3plus.exe` ships the exact same `Particles.common.ovl`, checking whether `RCT3plus.exe`'s
    `AddParticle` also leaves the colour field uninitialized is worthwhile if Forever later adds an opt-in fix in
    `forever/src/fixes.cpp` (never inside an exact rewrite).

### Lasers & DirectX 9 blending details

- **`Laser1:tex` (`32×1`, RGB=255):** symmetric alpha cross-section
  `[85, 102, 119, 136, 153, 170, 187, 221, 238, 255×14, 238, 221, 187, 170, 153, 136, 119, 102, 85]`.
- **DirectX 9 8-bit backbuffer blending:** RCT3 renders lasers with culling off and additive `ONE, ONE` blending
  into an 8-bit `X8R8G8B8` backbuffer. Solid-alpha particle sprites must draw **before** additive sprites so
  translucent smoke does not dim bright additive cores.
- **Laser spot persistence (verified in Complete Edition; confirm in `RCT3plus.exe`):** 200 Hz sampling (`0.005s`)
  into a 1024-spot ring buffer, raycast onto terrain/scenery, fixed 3.0s spot life, `4 Hz` sawtooth flicker, and
  12 random shimmer beams per frame at `0.35` alpha.
- **MixMaster launcher eligibility (verified in Complete Edition; confirm in `RCT3plus.exe`):** The slot picker
  checks `SceneryItem->SID->Type` (`29` = firework-only, `41` = laser-only, `42` = water-jet-only, other types with
  `fireworkstart`/`fireworkend` bones = universal). Playback does not re-check `SID->Type`. Separate Custom Scenery
  packs can share the same `SYMBOLNAME`, so `:sid` lookups stay scoped to the owning style overlay directory.

### 32-bit address space note (`IMAGE_FILE_LARGE_ADDRESS_AWARE`)

- Standard unpatched 32-bit `RCT3plus.exe` builds have PE `Characteristics = 0x0103` (2 GB user-space limit),
  whereas the Jan 2026 Steam Complete Edition ships with `0x0123` (4 GB LAA). The game's built-in WMV recorder
  allocates heavily inside the same 32-bit process space.

---

## 2. Observations from Complete Edition (`RCT3.exe`) — Verify on `RCT3plus.exe`

These runtime mechanisms and bug classes were identified dynamically in Steam Complete Edition (`RCT3.exe`).
Their virtual addresses are **different** in `RCT3plus.exe` (`0x434E4089`) and are intentionally omitted here; each
item below is a useful lead for Forever's **60 / 120 fps roadmap** and optional `fixes.cpp` guards once located in
`RCT3plus.exe`.

### Timing and frame-loop lead (relevant to the 60 / 120 fps milestone)

- **Hard tick floor (`min_dt = 0.010f`, `max_dt = 0.125f`):** Complete Edition's main app object keeps a pair of
  adjacent float clamps at offsets `+0x18` (`min_dt = 0.010f` → **100 Hz** hard floor) and `+0x1C` (`max_dt = 0.125f`
  → 8 Hz ceiling). When running at **120 fps** (or frame-locked sub-frame capture above 90 Hz), leaving `min_dt` at
  `0.010f` causes the simulation clock to run faster than wall time (`120 × 0.010 = 1.2x`). Lowering `min_dt` (e.g.
  to `0.0005f`) allows exact 1.0x simulation speed at 120 Hz+.
  - *Action for Forever:* Check `RCT3plus.exe`'s main loop for the matching `0.01f` / `0.125f` clamp pair while
    mapping the frame loop for smooth 60/120 fps.
- **Clocks & throttling:** The engine reads `QueryPerformanceCounter`, `timeGetTime`, `GetTickCount`, and
  `GetTickCount64`. On Windows 11, EcoQoS / background throttling and short `Sleep()` calls in the render loop
  can stall high-rate frame pacing when unfocused; handling `WM_ACTIVATEAPP (FALSE)` / `WM_ACTIVATE (WA_INACTIVE)`
  is what triggers focus-loss throttling.

### Rendering, UI scaling, and HUD toggle leads

- **Native HUD hide flag (`g_bRenderGUI`):** Complete Edition gates UI drawing on a single boolean global without
  needing the `David Walsh` guest cheat.
- **Dynamic UI scaling (`GUISystem::SetScreenBounds`):** Calling `GUISystem::SetScreenBounds(const float rect[4])`
  changes virtual UI bounds (keeping at least `960×540` prevents MixMaster/park toolbars from overlapping) without
  calling `IDirect3DDevice9::Reset()`, letting the 3D scene stay at native resolution (e.g. 4K) while UI stays legible.
- **DX9 `PresentationInterval`:** Forcing `D3DPRESENT_INTERVAL_IMMEDIATE` on `CreateDevice` / `Reset` uncaps
  VSync pacing cleanly in windowed mode; fullscreen-to-windowed transitions should preserve `D3DFMT_X8R8G8B8` or
  `D3DFMT_A8R8G8B8`.

### Three Custom-Scenery shadow crash classes (candidates for `forever/src/fixes.cpp`)

All three crashes occur in real parks containing older/malformed Custom Scenery packs (not inside exact rewrites;
if reproduced in `RCT3plus.exe`, they belong behind `GameFixes` in `forever/src/fixes.cpp`):

1. **Oversized shadow 4,096-vertex / 64 KB buffer overflow (`ShadowManager::BuildShadowGeometry`):**
   Large or degenerate projection bounds overflow the static 4,096-vertex / 64 KB `RenderBatch` and `RenderSingle`
   shadow buffers. Guarding against non-finite bounds, capping pre-clip terrain-tile coverage at `<= 900` tiles
   (3,600 vertices, leaving 496 vertices of headroom for plane clipping), and capping final vertex/index counts at
   `4,096` prevents the crash while preserving normal shadows for trees, rides, and buildings.
2. **Null shadow render-target allocation:**
   When `IDirect3DDevice9::CreateTexture` fails to create a shadow render target (often under 32-bit VRAM/memory
   pressure), downstream shadow rendering dereferences the null texture pointer unless skipped gracefully.
3. **Malformed custom scenery shadow models & 0-frame alpha textures:**
   Shadow updates/draws can fault when `svd->nlod <= 0`, `lods[0]` is null, a shape pointer is null, or an alpha /
   alpha-mask submesh references a 0-frame or missing texture object during `StaticShape`/`BoneShape` shadow passes
   (temporarily treating the broken submesh's alpha mode as `0` for the shadow pass avoids the fault cleanly).
