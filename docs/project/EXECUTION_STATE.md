## November 30, 2026 · Sitka waterfront development checkpoint

Sitka now renders four playable hull forms, nine vessels at mapped Crescent Harbor slips, nine Lincoln Street buildings and an inclined gangway joining Float 2 to the bank. Shingle Bay adds a docked player boat, an office and a net shed. The deck-height and overview cameras share the same walking position. [Gameplay source](https://github.com/mrcalzon02/ReverieVR/commit/e73c7eacc504ab664d786cca4eed353000e61de3) · [Stereo gallery](../gallery/sitka/waterfront/2026-11-30/README.md) · [Acceptance and next geographic route](scd/sitka.md)

## November 26, 2026 · Demo beta published and updater verified

**[Phone Test #2152](https://github.com/mrcalzon02/ReverieVR/releases/tag/phone-test-2152-1)
published at 12:11:50 p.m. Alaska time (21:11:50 UTC).** Release source and tag:
`6afb9a9ae1115e5c84154fa539a44f167c28b51e`; Android versionCode `217890411`;
permanent signer unchanged. Independent verification of the actual public APK
confirmed signature, package identity, version and published SHA-256. The exact
production updater from #2031 selects #2152 from the public feed and chooses the
headset APK. The #2152 fixture reports up to date.

The unified APK contains all **17 native games in both ARM ABIs**. The installed
Android hub passed **20/20 tests** and all-17 actual GLES2 framebuffer checks.
The Android recovery run passed in-place test-APK upgrade, saved-state retention,
5,000-frame gaze simulation and rollback. All ten integrated-game CI jobs passed,
including 29/29 Omega checks. The installed hub also verified Breakwater's
366-wave campaign replay with four reopens.

The [complete demo release record](../records/2026-11-26-demo-beta.md) identifies
the 146 intervening history commits, bounded repairs, exact runs, APK hashes,
updater evidence and failed attempts that were resolved. The test-only follow-up
`bfcd241104682799f23240d3342c1e045119a3de` corrects an obsolete UI assertion;
the app production sources are identical to #2152. Its release gate correctly
skips a duplicate APK. [Actual Android and host screenshots](../gallery/native-games/2026-11-26/demo-beta/README.md)
are preserved with capture provenance and integrity hashes.

This pass corrects the false Development-logging launch requirement and Android
13+ download-completion delivery, while preserving all APK-verification gates.
No engine or performance refactor was introduced. Physical S9/Daydream and A14
controls, optics, audio and actual handset installation remain separate evidence
boundaries; larger world/campaign completion milestones below are unchanged.

## November 16, 2026 · Campaigns, fieldwork and match endings

Signed [Phone Test #2028](https://github.com/mrcalzon02/ReverieVR/releases/tag/phone-test-2028-1) ships source `2ad191b58e2060fa365aaf6bf40b3ad04efdadc0`. All 17 registered games produced installed Android 10 frames. See the [per-title gameplay evidence and remaining milestones](../gallery/native-games/2026-11-16/campaigns-and-endings/README.md).

The next larger milestones are a geographically verified fishing and docking route in Sitka, additional regional operations in Omega, story consequences across multiple months in Red Ledger and four-theater campaign acceptance in Breakwater. The Gumball ending, all eight classic endings, and the portable Test Chamber author/save/play loop have host evidence. Physical S9 controller feel, optics, audio and sustained performance remain open.

## Native games development and audit — 2026-11-16

Signed [Phone Test #2026](https://github.com/mrcalzon02/ReverieVR/releases/tag/phone-test-2026-1) ships game commit `6e07e2791f44f92c1cd0b8388b6863e760497c03` for both ARM ABIs. Android 10 launched and rendered all 17 games. The installed hub passed all 14 instrumentation tests on a fresh emulator after the initial system-server crash. See the [per-title audit, gameplay frames and next acceptance steps](../gallery/native-games/2026-11-16/README.md).

Continued development against the 17 entries of the unified ReverieVR native launcher. Changes cover persistent gameplay, board and paddle controls, menu input, arcade flight hit detection, dock/boat tracking and chart rendering. Both reconnaissance modules import their prior checkpoint format. The test range and NOAA/USGS inspection view still represent different Sitka experiences. The individual completion tracks from the November 8 audit remain in effect with the repairs recorded in the acceptance ledger and subsequent verification. Physical Galaxy S9 testing remains open.

## Sitka source-derived live 3D geography inspector — 2026-11-13 (validation pending)

Native Sitka now checks the **real** staged NOAA ENC chart land/USGS 3DEP
asset index on Create and makes a separate, reversible geographic view
available when all index metadata parse correctly. The normal native game
continues to launch its existing fishing/harbor/skiff **test range**, with
the real-data inspector accessed by **APP/Back held with touchpad RIGHT**
and exited by the same chord. The sixth in-world Lato instruction line
advertises the optional viewer. A held chord toggles at most once.

Geographic preview updates at most **one integrity-verified 512 m source
tile per simulation tick**, retains only a 2x2 CPU resident set, and
only swaps complete map groups in PrepareFrame between stereo eyes.
The exact source-derived mesh is rebased to one 2 km UTM-local vertex
origin; no per-eye asset reads, no GL uploads from Update, and no GPS.
The camera is an aerial **inspection camera**, not a real-world player
spawn or certified walkable path. Move with the touchpad; Select+UP/DOWN
changes inspection altitude. A persistent real licensed Lato HUD says
"USGS 3DEP + NOAA ENC CHART LAND / NOT FOR NAVIGATION".
Missing/corrupt geographic assets leave old playable test-range behavior
available and never substitute a fictional public coastline. Save state
and native host ABI are unchanged.

**Evidence boundary:** source change and real offscreen stereo GLES
verification workflow are now prepared; the result must not be called
a successful visual integration until the actual native render test
passes and a source-hashed true GL screenshot is in the GitHub gallery.
No verified NOAA bathymetry, land/sea vertical datum conversion, real
harbor offices/spawns, or physical Galaxy S9/Daydream acceptance yet.
The numeric 3DEP ground DEM and chart polygon outlines are not a
2023 surveyed mean-high-water line or a marine navigation product.

## Sitka NOAA/USGS actual geographic tile staging — 2026-11-13

The existing ReverieVR Android variant now stages all sixteen strictly
validated *real-source* NOAA ENC chart land / USGS 3DEP terrain meshes into
the **same APK** using the build-time standard-library Python helper
\`scripts/sitka/stage_native_land_assets.py\`. Generated package paths are
\`sitka/coast/index.txt\` and exactly \`sitka/coast/tiles/terrain-rNN-cNN.sitkam\`.
The stage refuses source-hash mismatches, altered geospatial origins, missing
tiles, or files not backed by the archived NOAA polygon ledger; no external
network is used at build or app runtime. The single shared module asset scope
allows only this index and bounded tile filename pattern, for the Sitka
module alone. The new pure C++ \`sitka_land_tile_stream.h\` validates index
geometry/vertical reference, exact file size and CRC32, tile origins and
source-derived triangle budgets. At most four tiles reside in CPU cache,
with at most one checked asset read per game update, and an explicit GPU
commit boundary after all needed tiles load; no tile IO occurs during
individual stereo-eye rendering.

**Status: admission/packaging and CPU runtime foundation, not geographic
gameplay acceptance.** The normal Sitka test-range starts unchanged. The
source-masked chart land archive is not an independently dated 2023 survey,
contains NO surveyed bathymetry or validated harbor launch, and has an
**unverified 3DEP vertical reference**. A geographic preview mode and its
installed GLES proof are separate follow-up work. Never add a fabricated
water rectangle or imply the actual Sitka coast is already a playable world.

## Verified 2026-11-13 real-source acquisition checkpoint

- **Verified remote commit:** [6386f53](https://github.com/mrcalzon02/ReverieVR/commit/6386f53eeaf995768dd1959ebdb1944e98bf7b15). Acquisition workflow [#2](https://github.com/mrcalzon02/ReverieVR/actions/runs/43527649045) **SUCCESS**, including synthetic regression tests, real USGS service download, affine/CRS validation, 16 raster tiles, shared-edge checks, preview and source commit readback.
- **Acquired official USGS 3DEP elevation source:** 513 x 513 unique nodes (263,169), EPSG:32608, 4 m grid, range −2.160 to 76.931 m, 100% non-NoData source pixels for this AOI. The marine-looking low values are DEM heights, NOT independently accepted water or seabed geometry.
- **Archive:** [source DEM, 16 elevation tiles, per-tile source manifest, actual elevation PNG](https://github.com/mrcalzon02/ReverieVR/tree/main/data/sitka/geography/generated/downtown-3dep-v1). Source response SHA-256 `f61b73056300911eaba035e875a92f5be6742e351b34044525f0ad86d434db83`. Normalized DEM SHA-256 `bcc1cf5239fec9823c61de457597caf0360d26279f8043cfb3f8043c8e692c00`.
- **Next shoreline authority candidate:** [NOAA Port of Sitka AK2309-CS-N](https://www.fisheries.noaa.gov/inport/item/72222), shoreline vectors compiled from 2023-05-05 imagery, EPSG:4269, published 2024 (updated metadata March 2026), uses NOAA NSDE vector archive. Reported 0.8 m (95%) accuracy in metadata. Its geometries are **not imported or polygonized yet**. Avoid interpreting administrative boundary, parcels or generalized 1998 coast as an authoritative present coastline.
- **Open:** acquire NOAA shoreline vectors, audit project boundaries/closing segments, derive license-cleared land polygons and coastline clips, apply existing per-tile SITKA01 baker, test seam geometry, reconcile USGS height datum with NOAA bathymetry/water, add native land index streaming, integrated phone/headset proof. **0 production land mesh tiles** have been admitted; 16 source-height tiles are valid but not runtime terrain.

## 2026-11-13 — Native game growth-tolerant gallery and identity tests

After admitting Sitka as the seventeenth genuine Android-native game, the identity/gallery JUnit assertions were made **growth-tolerant**: current registry size dynamically determines paging and post-last-item bounds. The eight original classics plus nine featured/game identities remain required minima, and duplicate game/companion IDs still fail. Real captured screenshots must still correspond one-for-one to the known 17 genuine archive entries, with exact ordering and nonoverlapping atlas cells, but missing *future* screenshots do not create an arbitrary maximum native-game count or block build/launch just because a new game is registered. No game launch, save, URI, visual validator, or signer checks were disabled.

## 2026-11-13 — Sitka nonblank Android frame accepted; gallery connected

Real [Android screenshot archive run #66](https://github.com/mrcalzon02/ReverieVR/actions/runs/43477297624) **completed SUCCESS** at native source `6d71602f`: built the real unified hub and installed Android 10 test APK, launched every 17th registered game, captured both-eye GLES2 frames, and passed the independent nonblank pixel/CRC/SHA gate **without any threshold changes**. Sitka's real 512×512 PNG: CRC `1354013429`, 14932 bytes, SHA-256 `f60a2e6067c4c819d211e513bba519ec28084be3a569e949fcd7ff9dcbec1433`. [Archived actual screenshot](../../art/archive/native-game-menus/sitka.png) is a simple color test-range marker, not real Sitka coast. Archive manifest `art/archive/native-game-menus/manifest.json` now has 17 verified games and a five-row atlas (672×1150); Java gallery's `CAPTURED_IDS` and its tests were synchronized to exact manifest slot order in this change. **Open:** genuine geographic Sitka data, physical S9 headset/controller testing, sustained performance/thermal proof, and final newer signed APK publication.

## 2026-11-13 — Sitka Android menu-frame defect and genuine test-range repair

The first installed Android 10 capture [run 43475741953](https://github.com/mrcalzon02/ReverieVR/actions/runs/43475741953) **launched all 17 native titles** with authentic 512×512 GLES framebuffer files and completed both Android capture tests, but the separately retained real image-verification gate correctly rejected Sitka as **visually blank** (2227-byte PNG; 32×32 resampled channel standard deviation below 2). It was an almost empty horizontal terrain from a head-forward initial menu capture, not a license for weakening the image gate. The test-range mesh now contains a deliberately non-geographic, two-sided standing range marker in front of the first-person spawn. A source-level actual `Create`/saved-reopen/`prepare_exit` failure test was added to the existing Sitka native regression. The existing Android menu capture workflow now watches Sitka implementation inputs directly and will retest the genuine capture. This is a **candidate repair**, not accepted until the next installed Android pixel test passes. Physical Galaxy S9/Daydream and real Sitka geography remain open.

## 2026-11-13 — Sitka native integration-test source candidate

**Intent:** Honor the owner's instruction to make Sitka actually launchable from the existing ReverieVR game library, not a nonplayable project card. The source candidate registers `sitka` as the seventeenth native game, bundles an ARM library, uses the normal `NativeModuleRuntime` launcher/input/exit path, and adds explicit save-aware exit refusal. Missing genuine geography enters a visibly labeled **non-geographic integration test range** with basic dry terrain, a water footprint, target fishing, a service desk, starter inventory and skiff dynamics. A malformed PRESENT real geodata asset still fails closed; test geometry must never be described as Sitka's geographic terrain. The source uses the unchanged native ABI, no independent game APK, and no added release-blocking visual gate.

**Validation state at preparation:** Source staged for a single `main` integration commit; exact-source Android build, integrated JNI/GLES2 capture, signing, updater and physical Daydream controls remain pending evidence. The game identity validator now permits future added native games while preserving strict Java/C++/Android.mk alignment. Historical source-only audits below remain as dated records.

## 2026-11-08 — Native-game repairs published; device gates open

**Source checkpoint:** `9bf1aeb453a1a07d4f7b84a31ae06ce379b4b66c`, following
`3af395812fc062505e6afa05ff3a06063198189d`. All sixteen registered modules
participate in save-aware exit; the eleven titles previously without saves
now preserve their tested game/session boundaries. Shared Quick Menu pause,
input rearm, brief-tap delivery and durable host writes are repaired. Red,
Gumball, Breakwater, Guess, Test Chamber and the two recon boards have the
recorded fault/recovery and readability repairs. Sitka remains source-only.

**Verified:** final 20-group integrated run plus one independent Red Ledger
audio lifecycle run, all passing on identical source fingerprint
`0b093c03f3b39e3c0453ee6540099ede920b30030ad8f7b8b4369df86a1627cc`.
The concurrent Breakwater audio work and its separately verified release
receipt at `e96cb946` are preserved. That earlier APK does not contain or
certify this broader repair checkpoint. [Repair record](../records/2026-11-08-native-game-repair-operations.md)
and [hashed evidence](../records/evidence/2026-11-08-native-games-repair/README.md)
retain exact layers, failed/fixed probes and all original completion tracks.

**Remote proof:** source published at `da52843a8d0bfcacb7b9bbba040cd23deab88f1e`;
main readback and tree `18abfd71e87bef489d62ffcc59d3e348457c8bf8` match the
reviewed local checkpoint exactly. No force update or new workflow dispatch.
[Publication receipt](../records/evidence/2026-11-08-native-games-repair/source-publication.json).

**Next:** execute one authorized current-source Android/installed-hub
validation, then physical
S9/Daydream save/menu/input/audio and sustained performance acceptance.
No new workflow, repaired-source APK release or conservatively completed game
is claimed. Existing development admission and publication policy remain.

## 2026-11-08 — Breakwater shared-library sound overhaul

**Intent and source:** overhaul the hosted Breakwater game's control, combat
and environmental sound from `main` at
`12d4018c90e56a3767b8ffc58a2e5394440caec1`. The source contains 46 normalized
runtime clips with source/output hashes and rights evidence; game-side typed
control events, actual combat reports, seven scene-driven loops, and a bounded
shell playback/lifecycle/focus path. The existing soundtrack remains separate.

**Executed local evidence:** 2,247 actual native Update assertions pass on GCC
and ASan/UBSan, 226 actual playback-backend checks, 18 routing checks, seven
JUnit policy tests, the full existing campaign regression, native ABI and
independent PCM/hash/loop/mapping checks pass. The complete bank
and manifest reproduced byte-for-byte. The native documentation guard retains
the pre-existing Test Chamber shader-helper mismatch. Exact evidence and
Android/release results are recorded in
[the execution record](../records/2026-11-08-breakwater-sound-overhaul.md).

**Remote/build/package verified:** source `e66c30b4ff9908cd8430ba95effe19e68ef0a14e`,
marker `b2365addfa824a34bf35f5f1e9ae46bc6edefa5f`, and successful
[run #1973](https://github.com/mrcalzon02/ReverieVR/actions/runs/42513256694).
Published [phone-test-1973-1](https://github.com/mrcalzon02/ReverieVR/releases/tag/phone-test-1973-1)
targets that exact marker. Downloaded APK versionCode `216328330`, established
certificate, source DEX and both ARM ABIs verify. All 46 stored WAVs match the
reviewed bank byte-for-byte; every release payload checksum passes.

**Next acceptance:** listen on Galaxy S9/Daydream for latency, stereo balance,
music coexistence, loop joins, interrupted-output recovery and sustained
thermal behavior. The unified APK is published and independently checked;
physical device acceptance remains open.

## 2026-11-08 — Complete native-library diagnostic audit

**Audited production baseline:** `12d4018c90e56a3767b8ffc58a2e5394440caec1`. All sixteen registered native modules plus source-only Sitka have individual current-state, preservation, menu/QoL and intended-completion tracks in [the consolidated audit](../records/2026-11-08-native-games-release-audit.md), with [compact evidence and matrix](../records/evidence/2026-11-08-native-games/README.md). No production game source, workflow or APK changed in this audit.

**Verified findings:** eleven registered modules make no save calls and lose progress on recreation; Red/Gumball/Breakwater have reproduced persistence faults; Snake's visible UP/DOWN buttons and Guess's New Seed transition fail actual module input probes. Shared Quick Menu continues updates and has a source-traced dropped-release path; Home destroys/recreates the native module. Omega's rejected-write/Pause/recreate session recovery passes. The reported Chess illegal move remains unreplicated after independent rule/input checks. Sitka remains unregistered despite passing synthetic source integrations.

**Evidence limits:** current phone publisher workflow only ran its gate, with build-and-release skipped. Retrieved parent-revision Android integration ran thirteen tests and captured sixteen modules; no physical S9/Daydream acceptance is claimed. Broad package diagnostics and the stale Test Chamber doc guard remain failed. Existing development-APK publication policy is unchanged; completed-game acceptance is separately defined. The new diagnostic runner has executed corruption/interruption/orphan/descendant recovery checks; full logs and attempts are retained.

**Next:** shared menu pause/release and Breakwater slot safety, then exact classic persistence; parallel Sitka world assembly/admission. Audit-only repository publication awaits explicit approval after automatic approval review rejected a push under the audit request. Preserve the completed evidence and use the per-title exit criteria; do not restart the same baseline audit or label these games completed.

## 2026-11-07 — Sitka starter harbor gameplay iteration

**Intent:** implement and audit the shore gameplay loop before boat acceptance, from main `c10ddd72`. Retained fish inventory and explicit fish/shellfish sales, pending-find registration, clean-start V5 journal, Tier 0 fallback supplies/dinghy, starter fish/shellfish/token, live fishing/office Lato prompts and removal of disconnected Deckwork training from the paid shop. No old-save migration per owner direction.

**Local evidence:** 37-program Sitka GCC C++17 suite includes actual module Update walking/sale/registration/upgrade/save-failure-retry and actual Mesa two-eye shore/office/sale text plus GL-resource recreation. Native ABI passes; native-doc guard still reports pre-existing Test Chamber shader-helper drift. See [scope and full audit](../records/2026-11-07-sitka-starter-harbor-loop.md). Android build, remote CI and device acceptance are separate and not asserted by local checks.

**Next:** assemble the approved terrain/harbor slice, register/package the existing module, then exercise startup, actual harbor routes, character representation and boat embark/handling/docking. Refined boat model and pot-crabbing runtime integration remain unfinished. No APK publication is claimed.

## 2026-11-07 — Doom controller simulation CI and signed APK recovered

**Verified final source:** `1c5736ceb66e92edc88c19f4a17814024e972d6f` on `main`; previous marker-only runs [#1958](https://github.com/mrcalzon02/ReverieVR/actions/runs/42345729352) and [#1959](https://github.com/mrcalzon02/ReverieVR/actions/runs/42346680292) both executed but failed at `:app:testDebugUnitTest`: 486 unit tests, five failures unrelated to the Doom tests. One stale test expected 15 entries in `GameModuleRegistry`, and four stale `NativeGamesGalleryTest` cases expected the prior 7-featured/15-total registry without the newly added `guess-the-door`. Real registry is 16 playable/dev entries (8 featured, 8 classics), plus a separate inspectable non-playable Sitka project. The screenshot atlas still contains 15 *verified* captures, not an invented Guess the Door capture. Corrected assertions committed at `f386f5854bed6565486da94b00bbac4e54f1702c` and `1c5736ceb66e92edc88c19f4a17814024e972d6f`, maintaining uniqueness, reachability, exact image identity, and Sitka non-playable guards. No tests bypassed.

**Executed evidence:** [GitHub Actions run #1961 / 42347797497](https://github.com/mrcalzon02/ReverieVR/actions/runs/42347797497) **SUCCESS**, with all actual CI build-and-release steps successful: `./gradlew test :app:assembleDebug :controller-app:assembleDebug`, persistent signer setup, `assemblePhoneTest` for headset/controller, APK ELF/assets/manifest/signature/versionCode verification, GPL source package, artifact preservation and GitHub prerelease publication. The committed `DoomDaydreamControllerSimulationTest` uses the actual `VrInputRouter` and `InputBindingEngine` with scripted ControllerSnapshots to check no-click head movement, touchpad movement/strafe holds, independent Fire/Use, Home recovery and rocker numeric weapon pulses. The entire app test task passed in this run. APK certificate SHA-256 `464dc2d100c3bb14deac1da680d29418cc22e60e1857852cb54541f7d7787f7c`, Android versionCode `216197129`, signed unified headset APK `ReverieVR-phone-test-1961-1c5736c.apk` published as non-draft prerelease [phone-test-1961-1](https://github.com/mrcalzon02/ReverieVR/releases/tag/phone-test-1961-1); tag resolves to exact source commit `1c5736c`. Signed controller utility APK, SHA256SUMS, third-party notices and GPL source published in the same release. CI artifact `reverievr-phone-test-1961-1` retained for exact commit.

**Still unproven:** real Galaxy S9/Daydream BLE Home/volume delivery, native Doom.EXE response to guest relative mouse yaw without button, binocular legend size/readability in a physical headset, and end-to-end runtime door/weapon gameplay. Do not equate deterministic packet simulation and full APK assembly with physical device acceptance.

## 2026-11-06 — Doom Shareware Daydream input/profile and right-side control legend

**Intent:** Address reported physically unplayable bundled Doom shareware input without changing the guest WAD, platform Cardboard pose math, other DOS profiles or shell Home/recovery.

**Observed starting main:** Doom profile already routed head yaw to virtual mouse but also mapped head pitch to Up/Down, App to right mouse and touchpad left/right to turn arrows. Missing Use bind. A visual cursor in the DOS renderer was not evidence that Doom was receiving relative guest mouse deltas. Existing `InputBindingEngine` already implemented volume rocker numeric weapon cycle independent of profile digital entries; actual BLE/Android rocker delivery is a separate gate.

**Source implementation:** on `main`, `BuiltInBindingProfiles` keeps continuous head-yaw guest mouseX and pad Y Up/Down, removes Doom-only pitch walking, changes pad X to comma/period strafe and App/minus to Space/Use, and upgrades **only unchanged prior stock** saved layouts (not tuned/custom mappings). Bundled app-private Doom `DEFAULT.CFG` now specifies explicit original DOS key scancodes and preserves mouse input. `DoomBindingLegend` renders the *effective* profile's action names through a new cached right-side stereo/eye HUD in fullscreen Doom. Existing left input event feed, menu overlay, shell recovery, battery graphics and generic game bindings remain. Added JUnit regression cases for no-click yaw, pad/Use/Fire, historical migration and legend disclosure. Ref: `docs/project/CONTROLLER_LAYOUTS_AND_BINDINGS.md` and `docs/native/RUNTIME_SERVICES.md`.

**Evidence not yet established:** full Android Gradle/NDK build, actual DOOM.EXE mouse capture and position change, exact packaged/signed APK readback, and physical Galaxy S9/Daydream testing. Do not mark the user-reported turn-with-click defect fixed on device until a complete `INPUT_RAW` → `BINDING_INPUT` → `BINDING_OUTPUT` → `DosNativeRuntime.updateInput` guest mouse trace and actual yaw-without-Select gameplay pass. Test physical volume/Home limits, stop/restart, menu focus and release, saved custom profiles, both-eye legend clipping and sustained performance. No new workflows, unrelated native games or WAD modifications.


## 2026-11-06 — Breakwater trajectory/horizon clarity correction

**Android debug evidence:** [42326583066](https://github.com/mrcalzon02/ReverieVR/actions/runs/42326583066) passed its Android ABI build and real APK payload verification for source `94b9c1e969abd59b6455b27533e460fd331a06cc`. Publisher signing was still running at this observation. Unified host APK release and physical-headset acceptance remain open.

Implemented distance-scaled unlit 3D guide and first-contact marker; actual live-input two-eye pixel verification at all three stations passes on Mesa. Four approved 1024×512 archive horizons replace the blurred 512px runtime reductions, with crisp Breakwater sampling and exact synchronized asset/decoder/package bounds. Prior Android run 42324519157 failed on the landscape `far` loop; an indexed loop fixes that declaration and local macro-portability compilation passes. Android CI/headset validation remains pending; models remain unfinished. [Record](../records/2026-11-06-breakwater-trajectory-and-horizon-clarity.md).

## 2026-11-06 — Breakwater coastal rebuild, first implementation

**Publication authorized:** the owner explicitly approved pushing the two reviewed commits. The connected GitHub account recreated source commit `066c4e5779a0da7db642b79808aa53fc331733a7` with the identical reviewed tree `00d7e04b86abe4c7903fe3a1d79d224719c6f8dc`; shell Git has no credentials. Branch readback and CI status must be verified after the authorized fast-forward. Android/APK/headset acceptance remains separate.

Expanded physical stage, shared mesh/hit placements, static coast VBOs, distance texture/geometry tiers, right-side instrument case and operator-facing rack implemented from `c373bceaaff1c69bac71bc9eaf2575a57e00688f`. Local GCC visual/battlefield and full campaign suites, actual Mesa GLES game renderer (16 materials, 4 skies, 5 models, stereo/3 stations/context recreation), and native ABI contract pass. Clang unavailable. Native doc guard crash repaired; it now reports unrelated pre-existing Test Chamber shader-helper drift. Android APK/device/thermal acceptance remains open. Full weapon and landing-model rebuild is unfinished. [Record](../records/2026-11-06-breakwater-coastal-rebuild-foundation.md).

## 2026-11-04 — Sitka: skiff-authoritative depth tiles and scoped asset admission

**INTENT:** Advance the source-only Sitka project from editor-headset
seafloor focus to actual deterministic skiff-position authority,
and admit only approved Sitka source files in the native host scope.

**REMOTE COMMITS:**
- [de1f1c6](https://github.com/mrcalzon02/ReverieVR/commit/de1f1c65df42de304c1d008d91c7a0773d4953d6):
  strict `SITKA-SKIFF-LAUNCH-1` authored berth file, projected-metre
  world-water helper, temporary primary+secondary mode chord,
  30Hz skiff motion through safe surveyed/procedural cells,
  4Hz instrument source label, dock/grounding checks.
  The skiff's actual world position and velocity now drive the
  two-cell streamer and pre-eye seafloor region choice when launched;
  editor/headset position is used only outside skiff mode.
- [19feb41](https://github.com/mrcalzon02/ReverieVR/commit/19feb41ac1085a02dd7640667194fa200d780ee5):
  native host `MaximumBytes` permits exactly named Sitka authored
  terrain/water/weather/lighting/fishing/boat/index/guide files plus
  two-digit `bathymetry-rNN-cNN.sitkab` only, capped at 1,315,901 bytes.
  Invalid path traversal, alternate extensions, foreign game assets
  and unknown paths remain rejected for Sitka and other modules.

**ACTION PROOF:**
- [Sitka run 41935090648]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41935090648):
  four dedicated Sitka jobs passed (GIS bake, 8km streamed transitions,
  Mesa EGL2, Android NDK ARMv7/ARM64). The general native test loop
  passed the new skiff-authority launch/dock/procedural/survey test
  under BOTH g++ and clang++ before the unrelated Omega Front
  content-package diagnostic assertion.
- [asset scope run 41935706749]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41935706749):
  `Shared native ABI, asset-scoping and companion contracts`
  PASSED. [Sitka source gates 41935706490]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41935706490)
  again all four dedicated Sitka jobs SUCCESS.
  The [host phone-test APK build 41935706970]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41935706970)
  SUCCESS (but the APK still **does not register Sitka**).
  The larger diagnostic matrices continue to report Omega Front
  art-package and Breakwater gameplay test failures, separately
  from these Sitka results.

**ACCEPTANCE:** Source-stage controller, source/procedural sounder
and URI-scoped file classification accepted on those exact commits.
NOT accepted: real NOAA/USGS Sitka inputs, physical model/helm display
in headset, coastline/city gameplay, source-read worker async (the
native `read_asset` callback is currently synchronous on the
render-thread update), true game registration or Galaxy S9 live
30Hz/thermal timing proof. Current main has additional independently
written skiff helm/upgrades commits; these need their OWN full-source
verification before any combined runtime acceptance claim.

**NEXT:** Build a bounded native-host worker asset request/poll
interface with content-root lifetime safety, make Sitka consume
it without blocking frame updates, and add exact frame-time budgets.
Then validate the full boat + helm + native visual UI with real
licensed harbor data and two-eye on-device screenshots.

---
## 2026-11-04 — Sitka: real between-frame tile swaps, 8 m seam hysteresis and LOD-first source meshes

**INTENT:** Complete the previous two-tile CPU cache's graphics transition
without modifying any released native game render-eye logic or treating
procedural heights as hydrographic facts. Keep legacy ABI-v1 binaries
compatible and preserve source-backed depth precedence.

**REMOTE IMPLEMENTATION:**
- [8bd3102](https://github.com/mrcalzon02/ReverieVR/commit/8bd3102fa78b3ce8cfbab5b6a9be0671889780fd):
  source-only Sitka frame planner with world-region keys, a held 8m border
  margin, 44/64 and 140/180m LOD 1/2/4 bands, max ~17k source vertex
  selection and 30-frame failed-upload retry backoff. Sitka module
  prepares one GL seafloor swap after its CPU cache update, ahead of both
  stereo eye draws, and leaves land and water batches alone.
- [08af427](https://github.com/mrcalzon02/ReverieVR/commit/08af427bfdd2dda51f97e8609ba92dbf767905ee):
  repaired a first-staging omission. The exact app-wide optional ABI tail
  `prepare_frame`/size gate, JNI bridge, Java runtime dispatch, and shell
  onNewFrame call are now actually present; old V1 modules no-op safely.
- [00b3e87](https://github.com/mrcalzon02/ReverieVR/commit/00b3e874acabcd9498e7cfe414d435eb20ae2269):
  replaces full-grid-generated-and-decimated seabed in Sitka's source
  rendering path with sparse survey-first, procedural-on-missing LOD vertex
  production. Every underlying water-mask cell is still checked to
  reject submerged polygons crossing an authored island.

**ACTION EVIDENCE:** [exact-commit all-game content workflow 41933369365]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41933369365) reports **SUCCESS** for all four dedicated Sitka jobs:
  optimized GCC/Clang 8km/40-cell cache, seam/hysteresis and sparse
  source-mesh tests; rasterio/pyproj exporter tests; real Mesa GLES2
  two-eye context-loss and staged swap test; Android ARMv7+ARM64 source
  module link. Retained artifacts `sitka-streaming-traces-41933369365`
  (13371858899) and `sitka-source-only-ndk-abi-41933369365` (13373300668).
  Synthetic 513x513 survey grid => 16,641 vertices, 32,768 triangles,
  462,864 estimated GPU vertex/index bytes; CI code build time was
  773 us GCC / 708 us Clang (diagnostic, NOT S9 frame time).
  [Signed phone-test APK run 41933369254]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41933369254)
  succeeded for the host but **Sitka is not included as a playable module**.

**SEPARATE FAILURE:** The parent all-game verify path remains red on
  Omega Front art packaging, and all-integrated functional diagnostics
  contain a Breakwater combat gate failure. These were not altered by
  this Sitka-only performance iteration and are not grounds to mislabel
  the four successful Sitka checks as a green entire repository.

**NOT DONE:** approved Sitka survey/DEM assets, actual skiff instance,
  on-boat depth finder display, boat-position authority, threaded or
  other verified non-blocking game asset loading, true multi-mile
  land/building streaming, real Daydream S9 frame/thermal measurements.
  The cache's local host reads remain synchronous in `update` and a
  new GL mesh still stages in one frame; no hitch-free assurance is made.

---
## 2026-11-04 — Sitka deterministic proximal marine infill + transactional GPU terrain transitions

**INTENT:** Honor revised gameplay authority: real NOAA elevations where
available, **seeded and proximity-guided procedural seafloor** outside
survey coverage. Preserve 8 km tile-streaming, two-eye integrity, and
the option to explore unsurveyed ocean without treating fake depths
as nautical charts.

**SOURCE DELIVERED:**
- GitHub main [14f3c45](https://github.com/mrcalzon02/ReverieVR/commit/14f3c45dff65f191bb9f1500fd3bd16c35dd94eb):
  coordinate-seeded coherent-noise seafloor, bounded fixed real-source
  guidepoints baked from the authored GeoTIFF, survey/composite precedence,
  procedural quality-tagged soundings, generated 256 m coast tiles,
  water-mask-restricted hole filling and native source-only Sitka integration.
- [8e43c00](https://github.com/mrcalzon02/ReverieVR/commit/8e43c005f1518f75bef8acba3fe4c2afa708daaa):
  fix the regression fixture to respect four-corner NoData interpolation;
  no weakening of actual survey-sampling validation.
- [87a1865](https://github.com/mrcalzon02/ReverieVR/commit/87a1865dbcd7094c81d7a23d6a66e97a0e6ec935):
  transactional GLES2 seafloor VBO/EBO replacement, retaining land
  buffers and prior visual seabed on failed replacement; real driver
  test covers valid swaps, invalid data rollback and both-eye parity.

**EXACT CI EVIDENCE:** [ReverieVR all-game content contracts #41926733209]
(https://github.com/mrcalzon02/ReverieVR/actions/runs/41926733209)
at 87a1865: four Sitka-specific jobs **SUCCESS** — GCC/Clang
8 km / 40-tile lazy-load route, pinned GIS exporter tests, Android
NDK ARMv7 and ARM64 source-only module link, and real Mesa stereo
rendering / safe swapped seafloor / context recreation. The new
procedural regression passed inside the `verify-all-games` job.
Action artifacts: `sitka-streaming-traces-41926733209`
(artifact 13368149335), and `sitka-source-only-ndk-abi-41926733209`
(artifact 13370630201). Earlier route diagnostics reported 40
tile loads / 38 evictions; generated terrain depends on global
coordinates and seed, not resident tile order.

**UNRELATED WORKFLOW RED:** The all-game verify job still fails an
Omega Front native art-package assertion (`AssertionError (119, [])`
on the 41923897146 run). Sitka-specific successful job results must
not be described as an entirely green all-game workflow. This Omega
issue was not modified in this focused Sitka commit.

**NOT YET IMPLEMENTED/VERIFIED:** Actual NOAA/USGS Sitka source tiles,
datum-aligned authoring content, registered playable game, boat console,
automatic runtime GPU swap callback from authoritative boat movement,
real mobile async loader, GPS/real sonar, Android installed Sitka
experience or sustained Galaxy S9 30 FPS/thermal evidence.

**NEXT:** Bind generated/source hybrid to actual boat mode, add an
explicit GL-safe between-eye-frame preparation callback, integrate
LOD hysteresis/cell transitions and record per-cell CPU/GPU timings.
Then source licensed harbor geometry, water mask and actual artwork.

---
## 2026-11-04 — Sitka licensed-bathymetry contract, deterministic skiff depth model and real GLES2 seabed source proof

**INTENT:** Expand Sitka's actual anchored terrain system into surveyed/composite
seafloor, with a source-derived in-game boat depth finder. Do not claim
fictional chart geometry, actual boat GPS/sonar, licensed real Sitka samples
or completed wearable gameplay.

**EXECUTE:** Added source-only GeoTIFF-to-SITKAB01 tile baking with explicit
datum/encoding/provenance/NoData requirements, an exact bounded runtime
tile/index reader, 4 Hz typed depth/under-keel gauge and deterministic 30 Hz
skiff rules. The unregistered native Sitka prototype now requires matching
host-scoped bathymetric assets and bakes hole-safe LOD low-poly seafloor
triangles into the existing stereo GLES2 terrain renderer; original terrain
rendering API remains usable. Extended the canonical whole-city/authoring
specs and added a dedicated bathymetric development guide.

**OBSERVE / VERIFY:** Remote main commits
[132db6c](https://github.com/mrcalzon02/ReverieVR/commit/132db6ca0a8f690d82eb425ffd46dd6eaf7d24f8)
and [b7bed83](https://github.com/mrcalzon02/ReverieVR/commit/b7bed83d7f7201701a495385a60380710dda5d02)
were pushed through compare-and-swap with unrelated game changes preserved.
Exact b7bed83 content-matrix workflow
[41917285055](https://github.com/mrcalzon02/ReverieVR/actions/runs/41917285055)
completed **success** across seven jobs: GCC/Clang bathymetry/boat/seabed
tests, rasterio+pyproj synthetic GeoTIFF data export, real Mesa GLES2 stereo
pixel/context-loss/state testing, ARMv7/ARM64 NDK source-only link, plus
the prior native editor and other game gates.

**STATUS:** Source-stage / static regression accepted only.
**NOT ESTABLISHED:** Actual NOAA Sitka survey tile download, terrain-bathymetry
vertical-datum reconciliation on real assets, source-licensed package staging,
visible skiff/console, user-verified water access, source coverage across miles,
real registered Sitka game, Android installed APK, physical Galaxy S9 thermal
or binocular boat acceptance. Source-only visual renderer uses a conservative
300k-vertex guard instead of claiming arbitrary terrain streaming.

**NEXT:** Acquire real approved Sitka harbor source datasets/CRS metadata;
verify datum/coverage, bake a genuine harbor coastal cell with water masks;
author skiff launch/return and Lato depth-console scene; then instrument
stereo FPS, NoData fallbacks and real Daydream input. Expand to genuine
irregular downtown footprint models and road/path geometry once source
coverage and consent are established.

---
## 2026-10-28 — Home avatar mirror position / stereo projection repair

**INTENT:** User's Galaxy S9 stereo screenshot shows the avatar drawn as a decal on mirror glass, not attached to its positional frame. Source inspection confirmed the avatar was drawn with unchanged mirror plane MVP while headset/controller used `HeadsetMirrorProjection`. Starting remote `main` was `9520438081a2fb0a060dc594280f7179a73ada66`.

**EXECUTE:** Added per-eye projected/clipped avatar triangle path using `PlayerHeadRig.copyHeadCenter()`, each eye's existing mirror ray geometry, the selected avatar body dimensions and procedural IK legs. The emitted triangles are bounded to the physical mirror face and held in reused direct buffers; no headset optical matrix, save schema or native-game ABI change. Added JUnit regression source for avatar translation, binocular separation, clipping and invalid/missing buffers. Updated the wardrobe design contract and acceptance ledger. Preserved planar low-poly authored character components; this is positional reflection, **not** an entire-room render or completed volumetric skeletal art.

**OBSERVE:** GitHub connector returned source commits `c2c29f45f8632fc16bee550c53477ffb5814d93d`, `3bfe37513bd6b83ed5009326b1b69d66eaab68d1`, regression `a4e2a1253d56665d1daa765e81db87537dc5926e`, wardrobe doc `1839487c180b547eb3ef10309b6a2c901e1b3d47` and ledger `675e7e549bdcf23eab40be382c02a5cdb335a0e3`. Independent remote file readbacks matched resulting blobs. **No Java/JUnit/Android compile, signed APK build, GitHub Actions workflow, or S9 optical runtime test was executed.** Static check found balanced braces and expected symbol wiring; this is not a substitute for compilation.

**NEXT:** Run existing JUnit/Android build in the approved toolchain; inspect actual stereoscopic mirror while walking laterally and changing body/wardrobe scales; verify reflection respects glass edges and achieves reference-device frame-time budget. Then package only via the established main release process. Acceptance remains **draft** until runtime evidence.

---

## 2026-10-16 — Omega Front faction counteroffensive gameplay

**INTENT:** Continue concrete native Omega Front game development on `main` without creating test runners, repeated compiler workflows, menu bloat or unrelated changes. Based on previously committed field assaults and convoy interception.

**EXECUTE:** Established persistent liberated-sector ownership tracking inside `Frontier`, faction-driven siege pressure on conquered positions, actual hostile retake of unattended outposts, and manual or day-triggered tactical counterattack defense with faction troops. Existing soldier, rations, claims, real depot stocks, trust, relation, and dated operation systems supply all effects. Winning defense reduces pressure; losing relinquishes the sector and shuts independent convoy access. Earlier Hearthwell civilians are excluded from automated hostile annexation. Session now hands all strategic transitions into their tactical battles, including surprise counterattacks during ordinary day advancement. Native war table shows reprisal warnings and deployment eligibility; tactical screen identifies an outpost command post. Save slot retains exactly 2,048 bytes; internal schema version 9 persists the 16-sector liberated mask and defense type with migration from old 1–8 snapshots.

**EVIDENCE:** Source edits are tracked for a direct GitHub commit to main with remote file readback, not a local Android build or headset play report. No native compilation, APK install, additional tests, test frameworks or GitHub Actions were performed. Treat source implementation as pending real execution evidence.

**NEXT:** Expand active adversary campaign objectives, allocate defensive garrisons, and improve meaningful long-term territory consequences; avoid ceremony in place of game features.

## 2026-10-16 — Gumball tracked controller steering and thruster performance

**INTENT:** User explicitly requires ship flight to be controlled by waving/aiming the physical Daydream controller left/right, not touchpad direction buttons; higher installed/purchased ship speed must improve responsiveness. Starting remote `mrcalzon02/ReverieVR` `main` SHA `7b4f1ceced339796717ad2508c39ceacd665defb`. Inspected existing host-world ray construction, ABI, `NativeModuleRuntime`, actual Gumball flight update and Thruster/profile speed.

**EXECUTE:** Added game-private `gumball_flight_control.h` which maps a finite tracked controller ray to a clamped gameplay-plane destination and computes axes toward it without teleporting. In `gumball_armada_module.cpp` flight-only update, valid tracked controller orientation determines steering each frame without held touchpad; primary click continues firing and no valid tracked pointer falls back to original directional axes. Small aim marker shows destination, and Loadout's Thruster hint describes its combat use. `Simulation::pointer_move_speed` derives the maximum tracking rate from existing level-2 Thruster upgrades, true Shipyard `ShipProfile::speed` and slipstream effects, with a 2.2× pointer responsiveness factor. The same simulation movement/collision/update rules remain authoritative; no saves/ABI/Home changes.

**OBSERVE:** Reconstructed *exact* proposed helper and regression locally; `git hash-object` matched `b9197447bb31d4694c1f3ef0e3a4fd394afdff5f` and `c54731406264dab30d4ae5e60c4bb36972eb66d9`. Complete standalone regression passed GCC, Clang, and Clang ASan+UBSan with `-std=c++17 -O1 -Wall -Wextra -Werror -pedantic`. It verifies correct left/right/vertical ray directions, target clamps, no teleport, speed-sensitive pursuit, neutral invalid/behind/parallel rays and full stop at target. Added actual-game integration tests for no-click steering, upgraded and built-engine response and fire during steering; extended `verify-gumball-armada.sh` normal/sanitized suite entry. **The complete simulation suite, Android/GLES2/NDK build, APK, and physical Daydream motion-to-ship latency are not validated in this environment.**

**Remote source commits and readback:** helper `450eb49685d8142b53442388a2e424d376f93487`; test `a49de0350c4369ab542994d3e3898b936baf7bce`; simulation `5214274a45881353805a149b280d32735f8af40e`; game module `2b2eb8a87c62a2851097cd54f04a0a955f6f6477`; game regression `83aedcee0f8738f62dda42c8664b9975b80ad9a4`; suite `381731a36a3a597ccc4c8c1e4d000353115e62bc`. Scope: Gumball only, `main`; no GitHub Actions.

## 2026-10-16 — Gumball live formation maneuver and firing

**INTENT:** continue game functionality on `mrcalzon02/ReverieVR` `main`. Preflight head `b2970652948bd9ea42a8a05666ff020cbc576be5`. Current eight-formation code only controlled entry coordinates and assault pacing; ordinary enemy flight and shot behavior disregarded formation. No shared Home/controller/SDK modifications, no new library, no save-schema changes.

**EXECUTE:** extended allocation-free `gumball_wave_formations.h` with bounded `WaveTactics` computed from doctrine, squad slot, enemy age, current X and player X. Column keeps its line; fan drifts outward; pincer and rear pressure track the player at different intensities; cross-fire laterally opposes its paired attackers; spiral weaves; siege angles toward center with slightly shorter volley interval; escort wings converge toward their center. `Simulation::update` stores ephemeral formation/slot in each spawned `Enemy`, applies lateral movement, projectile aim and firing interval to **ordinary Scouts, Interceptors and Bombers only**, and preserves independent scripted behavior of named rivals, courier, ace and boss. Extended the existing formation and integrated simulation tests; no new button or graphics tool.

**OBSERVE/VERIFY:** exact new helper `git hash-object` `8b8e9bfca268d21a1799c436b063418033618f14` and expanded formation regression `24b6bb00714eda5ce977717ec1161f095477a8fd` match GitHub blobs. Ran the complete expanded original formation regression with GCC and Clang strict C++17 (`-O1 -Wall -Wextra -Werror -pedantic`) and Clang ASan+UBSan: **all passed**. Repeated deterministic pattern placement and 16,000 bounded steering/aim/cadence cases. Simulation and integrated spawn-state test source were committed/read back, but entire Gumball simulation test, GLES2/NDK shared module build, APK and physical S9/Daydream acceptance **were not run**. Previous game verification script picks up the updated formation test unchanged.

**Remote source commits/readback:** formation helper `7bf39a4dc691ed1a9dd1e3873682e3b3e9bfe65e`, exact regression `a56cab60a9f957fad672eb9942b73758712979fc`, simulation `77fc602c5e8a787e8e1e94192ba8247d3ff237a1`, integrated regression `c563c5b82d5d7ebf01692be45e8391590c24a938`. Verify production module compilation and starter playthrough before increasing live difficulty again. No GitHub Actions used.

## 2026-10-16 — Omega Front: sector outpost warfare

**INTENT:** Continue substantive native game code on the current authoritative GitHub main, without new automated tests or redundant build infrastructure. Based on previously source-integrated cargo convoy interceptions and 6 fixed story missions.

**EXECUTE:** Game state now starts faction outpost assaults from DEPLOY on an occupied enemy sector, while reserving future authored campaign targets. Battles use existing CaptureOrchard win condition, 24x24 combat, actual enemy doctrine/units, persistent loss consequences and real capture of faction ownership. Win removes bounded claim pressure and transfers finite wreck mass to salvage; loss leaves enemy ownership and intensifies claims. Normal civilian and faction daily simulation resumes afterward. Existing war table has contextual attack/after-action labels; no additional controls. Fixed 2048-byte campaign save internal schema 8 adds two bounded frontline source/report bytes, preserving older 1-7 schema decoding.

**OBSERVE/CLAIM:** The implementation and documentation can be committed to and read back from remote main. No native compilation, APK packaging, Galaxy S9 runtime validation, GitHub Actions or testing framework added. Do not claim runnable or device-accepted status without direct evidence.

## 2026-10-16 — Red Ledger five-tier property investment slice

**INTENT:** Continue actual Between Deliveries play systems without misrepresenting proprietary Unreal .uasset data as imported, finished assets. Preflight verified current `main` and inspected the private Drive source tree, full-scope contract, stockroom, bar service, room actions and composite saving.

**SOURCE EDIT:** Added a compact eight-category/five-tier property component with cash purchases and six-supplier standings discounts; connected real living-quarters choose/buy hit targets, dynamic renovation status, earned patron premiums/reputation and purchase-dependent in-world finishing/seating to the existing native module. Renovation state appends a checked 20-byte segment to atomic `state-v4.bin`; prior development v3 save is deliberately not migrated. Extended the existing faction-integration regression instead of adding a standalone test runner. Corrected the new benefit cap to respect existing validated patron-payment/reputation limits. Accounting temporarily groups investment in the existing supply-spend outflow.

**ACCEPTANCE:** Source and tests have been prepared for remote commit; full native compilation, runtime interaction, Android APK asset readback, reference headset and original Unreal content conversion are NOT established by this record. Source-only changes and any verified remote acceptance must be reported precisely.

## 2026-10-16 — Omega Front convoy ambush gameplay

**Intent:** Continue hands-on native game development on main without proliferating incremental tests.

**Execute:** Threatened one-edge supply convoys now open faction-specific tactical wagon defense using the real strategic Session, Frontier, battle kernel and native war table. Winning or losing transfers finite cargo, applies permanent escort casualties and route-pressure consequences, then advances a normal campaign day. Scripted operations and Hearthwell pump remain separate. Fixed 2,048-byte campaign save internal version 7 now stores active convoy and last-report metadata with compatibility for schemas 1–6.

**Acceptance:** Authoritative source changes and GitHub remote readback only. No Android compilation, APK packaging or S9/Daydream runtime claim, and no GitHub Actions or additional test runners.

## 2026-10-16 — Breakwater late-wave checkpoint and armored defense repair

**OBSERVE:** `Campaign::DeserializeShop` still rejected waves above 8 despite 12–25 legitimate waves per period. The purchased turret ignored landed armored cars and the HUD gave no warning of their incoming shell.

**EXECUTE:** Shared full-word `waves::CheckpointAllowed` now validates serialized wave 1..real period maximum before narrowing, preserving 80-byte shop ABI; actual Siege last day/night 25/21 checkpoints exercised in native regression source. Turret selects nearer active vessel or deployed armor, applies heavy penetration (7 HP/shot), and records destruction once. `armor::SecondsToFire` derives live attack ETA from car travel and cooldown; compact SHORE warning now says ARMOR when vehicle shell is earlier.

**VERIFIED:** GitHub source commits/readbacks and exact Git blob hash on both pure header/test pairs. GCC+Clang C++17 strict and Clang ASan/UBSan passed standalone wave-schedule and armor-timer suites (armor test uses narrowed mocked Campaign and mirrored ballistics). **Not run:** full Campaign test/module compile, Android NDK/Gradle/APK, physical Galaxy S9 headset. Evidence: `docs/records/2026-10-16-breakwater-armored-wave-acceptance-repair.md`.

## 2026-10-16 — Omega Front hostile claims and route security

**INTENT:** continue hands-on game development on `main`, follow user's explicit direction to avoid microtests and repeated integration-check scaffolding. Prior accepted gameplay `431945a1d7575e5bc7ecaefd1d89d1575cd7f7c6` supports one-day physical convoys.

**EXECUTE:** actual `Frontier::AdvanceDay` now derives faction-incursion pressure from cardinally adjacent owned hostile outposts and existing diplomatic relations; non-Barren neutral/independent sectors accumulate saved claims, not fabricated control transfer. When independent claim pressure reaches 70, raiding factions receive finite food/water physically debited from civilian depot stores. Existing `FieldAction::Repair` from `Session::Input` performs a paid one-day `SecureRoute` security order on eligible local/adjacent threatened territory where pump/bridge infrastructure work isn't pending. The native GLES2 war table displays the patrol affordance and increased territorial danger without another input action, menu, saved value, API or dependency.

**OBSERVED STATE:** Prepared exact source blobs and documentation with bounded single-file replacements, refreshed the remote main tree before update, and intended Github commit/readback. No new tests, test runner, GitHub Actions or branching. No full local native build, Android APK or Galaxy S9/Daydream play performed, so do not claim runtime acceptance.

**NEXT GAMEPLAY:** tactical response to convoy interception, faction military detachments, meaningful sustained operations beyond the six early missions.

## 2026-10-16 — Omega Front supply convoy gameplay / microtest retirement

**INTENT:** implement gameplay on `main` instead of building more incremental testing scaffolds, as explicitly directed. Original Omega Front source-only baseline included the eight-action war table and schema-6 fixed campaign saves.

**IMPLEMENTATION:** on the existing remote-sector FORAGE action, `Session::Input` now calls `Frontier::Convoy`: take bounded food/water from an adjacent surveyed eligible depot into the current sector, paying one field ration, requiring two guards, and advancing a real campaign day. Only independent, low-pressure neutral, or M02-secured White Orchard stores qualify; high claims, blocked roads, enemy owners, unsurveyed sectors, full destinations, insufficient supplies or deployed battles are rejected. The old local FORAGE interaction remains. The native strategy HUD shows convoy availability. Real depot resources, mission effects and the existing codec persist changes without altering action count, save version, shell, or unrelated games.

**SCOPE CLEANUP:** removed the 23-case standalone runner `scripts/verify-omega-front-tactics.sh` and seven one-rule helper fixture files as requested; remaining broader campaign game fixtures are not wired to any ongoing runner. No new tests or infrastructure added.

**OBSERVATION LIMIT:** authoritative GitHub source edit and remote acceptance are the only intended claims this pass. No Android game build, local native compiler execution, APK install, or Galaxy S9/Daydream gameplay is claimed. Further effort should build game features and run the playable app, not proliferate small test programs.

## 2026-10-16 — Breakwater muzzle/beach ballistic reach root-cause correction

**OBSERVED:** During armored-car integration, the real cannon model's -0.88-z breech offset placed its barrel mouth around z=-2.3, already seaward of deployed armor z=-2.23→-1.56 and infantry z=-2.28→-1.34. After last pass correctly removed free controller-origin shooting, these nearby shore combatants became unreachable. This is a geometry/root-cause issue, not a collision-radius or automatic-hit problem.

**EXECUTED:** `breakwater_gun_mesh.h` now has one exact `kMount={0,-.76,+.65}` shared by 3D solid barrel, recoil flash and real `Muzzle` shot origin. Updated lower-mounted carriage support geometry in `breakwater_module.cpp`. Extended `breakwater_cannon_trajectory_test.cpp` checks every mounted gun's real cannon-origin ballistic hit against both infantry at z=-1.34 and landed armor at z=-1.56. Gun mesh tests adjusted to the physical placement; no hitbox enlargement, controller-ray bypass or save/header ABI change.

**VERIFY:** Exact new trajectory test blob `109b0d90fc96f6ed10a0c3f9c845293ccffb105b` was locally reconstructed and compiled with strict GCC/Clang C++17; the test and Clang ASan+UBSan passed using the earlier source-mirrored gun/weapon dependency harness. **Original complete 3D gun mesh test, full native Campaign/module, Android NDK, S9 stereo/elevation comfort remain unexecuted.** Repository record: `docs/records/2026-10-16-breakwater-armored-landings.md`.

## 2026-10-16 — Breakwater: deployable armored landing vehicles and combat sound completion

**INTENT:** User asks to continue Breakwater and whether troop landing craft can now transport armored vehicles. Inspected current authoritative `main`, confirmed no such gameplay unit existed; only infantry-bearing landing craft were present. Kept one `main` branch, game-private edits, compact UI, existing 80-byte save ABI, owner-assigned music and no GitHub Actions.

**EXECUTE:** `Campaign::Land` now unloads one independently targetable 95-HP armored car from eligible seeded later-game landing craft only after true landfall, in addition to at most three soldiers. Sinking a craft before beaching prevents the cargo. A fixed ten-vehicle combat array avoids new saved/combat cap growth. Vehicles advance at .29 world units/s to their beachhead firing line, fire 4 hull damage every 3.3s with real event sequence, stay alive across ship slot reuse, impede wave completion, and pay 110 credits when destroyed. Mounted guns use current muzzle-origin ballistics with weapon-specific penetration; artillery and airstrike attack real deployed cars. Native module now renders transport cargo in the actually active **atlas boat** drawing path (the procedural boat function was not live), faceted original vehicle chassis/turret/wheels, orange focus/HP readout, flash/impact on real salvos, destroyed-armor effects. Ordered cue 20 is armored gun and 21 armor destroyed, each an original generated one-shot. The independently packaged `Mars des Souvenirs` loop stays unchanged.

**OBSERVE/VERIFY:** All scoped remote writes to GitHub returned commit acceptance and source readback was checked against new content. Exact `breakwater_armor.h` and `breakwater_armor_test.cpp` blobs matched `git hash-object`: `913591a1dcec47d16382931b67edb0c685dd3d66` and `c2f81be9b1aa16b7fb06498a38e6ad515e4f4564`. Strict GCC and Clang C++17 host tests plus Clang ASan/UBSan passed using narrowed stand-in campaign declarations and a mirrored existing weapons/ballistic header. Existing full `breakwater_campaign_test.cpp` now includes a deterministic seeded two-run test comparing delivered armor with intercepted armored cargo, later armor HP/damage/destruction. Native regression runner includes armor helper. **Not executed:** complete Campaign test, full gameplay module compilation/link, Java JUnit sound tests, Android NDK/Gradle APK, S9 headset controls, surf/music mixing, staging/readback of built APK, sustained thermal test and repository-wide doc-sync script. Native API and runtime-services documents updated for IDs 20–21; no claim of device acceptance. Work recorded in `docs/records/2026-10-16-breakwater-armored-landings.md`.

## 2026-10-16 — Gumball eight-doctrine assault formation integration

**INTENT:** resume Gumball Armada combat systems on authoritative `mrcalzon02/ReverieVR` `main` from preflight SHA `86a4dec87814b47f090defca7deba4910d2ba331`; preserve Home/global mappings, V3 saves and all other native games. Inspected the current source and confirmed its enemies spawned at independent random X positions with largely uniform cadence.

**EXECUTE:** added allocation-free game-private `gumball_wave_formations.h`: eight deterministic five-position doctrines (column, fan, pincer, cross-fire, spiral, rear pressure, siege, escort), bounded horizontal placement, closer rear-pressure approach, grouped spacing and 2.9-second breaks. Integrated in `Simulation::update` spawn path while consuming the same existing RNG roll. Updated the actual in-flight HUD to identify assault/count/doctrine; added tests to the existing simulation regression and normal/sanitized verification script. No additional dependency, ABI or save-field changes.

**OBSERVE:** exact standalone planner and test blobs `bfe6c8067ea4cbdecc51bf0c463c88a8f201b995` / `590e3bdb2df76ac044558cf16a6b5b969cdf951f` match locally compiled files and passed GCC and Clang C++17 `-O1 -Wall -Wextra -Werror -pedantic` plus Clang ASan+UBSan. Tests cover thousands of position/timing samples, eight distinct doctrines and seed/lane repeatability. Corrected an unqualified formation label reference before committing. Remote source commits accepted and blob readback verified: planner `8c9ca66b65dac6d7d3bf123b1de3ef02a411664a`, test `6b6ff962bd02d30c6661b56012d69b65b1191bdf`, simulation `f4e7ad4e7e77b1eac05267875b23a088435b001a`, integration test `853a8ed41817b4536b4eb761baec90754d17783a`, renderer `c1974ca114e291dd1904db7716da199b055a082a`, test runner `7895a23fb26b25405f683b534464ef9d5442c30d`.

**OPEN:** full pre-existing Gumball regression including starter win/loss balancing, native GLES2 compiler/link, Android NDK/Gradle APK, and physical S9/Daydream testing remain unperformed in this environment. GitHub DNS is disabled and NDK/GLES2 headers are absent; standalone planner success does not prove end-to-end flight balance. No GitHub Actions used. Next: run full `scripts/verify-gumball-armada.sh` in a complete checkout, NDK dual-ABI gate, then APK and handset tests.

## 2026-10-16 — Omega Front production P3l; full integration checkout blocked

**INTENT:** resume `mrcalzon02/ReverieVR` current `main` after verified waterworks boundary `2adfd2d5efbd8a90c816a22eb4ac4cb1ef31b6ac`. Scope Omega Front only; keep Home, other native games, 2,048-byte schema-6 campaign save and six operation scopes unchanged. Starting remote revision `ef4e592632eb939a07a589b7eb6d2c72037465d2` (58 descendant commits from waterworks repair).

**RECONCILIATION:** inspected AGENTS, required project/native execution and design documents, complete 757-entry remote tree (not truncated), the 21-program runner and actual `AdvanceDay` source. Direct git clone/ls-remote and archive access failed in the isolated container (DNS/network disabled). No complete checkout, NDK, APK or Galaxy S9 runtime was available. No GitHub Actions initiated.

**EXECUTE:** added deterministic allocation-free `omega_front_production.h`, connected actual populated/stable Eden sector daily yield to `Frontier::AdvanceDay`, preserving physical local depots, trust penalties and source-debited pump transport. S011 reservoir productivity uses real pump condition; deserted emergent Eden produces nothing. Added standalone and integrated persistence tests to existing runner (21→23), game-native behavioral contract, backlog and admission row.

**OBSERVE:** newly authored standalone `omega_front_production_test.cpp` compiled and ran successfully with GCC C++17 and Clang C++17 `-O2 -Wall -Wextra -Wpedantic -Werror`, then Clang AddressSanitizer+UndefinedBehaviorSanitizer `-O1 -g`. All three executions printed their success marker. Campaign integration test is registered but **not executed**; full `bash scripts/verify-omega-front-tactics.sh` and `CXX=clang++ bash scripts/verify-omega-front-tactics.sh` remain blocked by absent checkout. Native documentation drift guard, NDK/APK and phone acceptance also not executed. Do not describe this as integrated or device accepted.

**NEXT GATE:** acquire full tree in network-enabled checkout; run 23 registered tests under both compilers, integrated ASan/UBSan, `python3 scripts/verify-native-doc-sync.py --base HEAD^`, then NDK/APK and Galaxy S9/Daydream. Subsequent development: routed supplies and contested interception.

## 2026-10-16 — Gumball off-target clicks and stale screen focus

**INTENT:** source-root menu correctness on `mrcalzon02/ReverieVR` `main`; remote head observed before mutations `9b2728273f4a13ebfe8731303c21bc5cc74c1c07`. Inspected Gumball module, hit/layout helpers, host registration, Java module identifier and Android.mk; preserve shell Home, ABI and saves.

**EXECUTE:** identified two real pointer-action bugs. First, ray click on blank canvas still executed a previously focused route/purchase/ship cell. Added `MenuClickAllowed` and guarded all four Gumball Chart/Loadout/Allies/Yard primary action paths. Second, a stationary ray over Chart's bottom-row control could instantly select Loadout's overlapping Return control after opening the screen. Added `MenuPointerFocus::screenChanged` (mark pad-owned, invalidate old pointer sample) on all nine game view transitions, so new-screen pointer ownership requires subsequent ray movement. Neither change adds a font, native API, separate menu nor global binding.

**OBSERVED TESTS:** reconstructed exact GitHub blob sources: final `gumball_menu_hit.h` `8a72dc1ee2bf41b85d8dae6064b973a5ad0ceee1`, exact `gumball_menu_hit_test.cpp` `157bdae2ab8de3c920a359acf7ff1a107110f4c0`, `gumball_shipyard_menu.h` `27c165a4ad27d35231dab4eedb94626961b4729d`, `gumball_menu_layout.h` `69b5e831a7d9678685b79a7cfa6402942451382d`. Original full menu-hit test source passed GCC and Clang `-std=c++17 -O1 -Wall -Wextra -Werror -pedantic` plus Clang ASan/UBSan, with only the Part enum supplied as a small local shim instead of the entire Shipyard class. Additional host harness covered all 82 real hit targets, off-target ray rejects, pad/no-pointer fallback, incremental ray reclaim and screen-transition reset with same three compilation modes. The native module was inspected for four guarded action sites and nine transition resets, and its braces/lexical delimiters are balanced; these static checks **are not an actual renderer compilation**.

**GIT VERIFIED:** exact source commit/readback (first ray guard): helper `0deacac51e34dbc314301bacc907ced332e81541`, regression `32c324abc4990406647bf261c01c9c1d111d33d4`, native module `cedfdf8d276ba40c97a6797b42f25016503d742b`; second focus reset: helper `39c5903030662642ca20ba701f830144ffcc97f2`, regression `02ac534fe38f261bb20760ef5070e5b9f26cc417`, native module `2a6cde7c0009c685eb4c247f85f072454331ebc1`.

**NOT VERIFIED:** full seven-test script, complete GLES2 renderer compilation/link, Android NDK two-ABI shared libraries, APK install/launch, or physical Galaxy S9/Daydream usability. GitHub DNS prevents checkout from this container; NDK/GLES2 are absent. The `scripts/verify-gumball-native-module.sh` gate from the prior pass remains prepared, not executed here.


## 2026-10-16 — Breakwater long-wave campaign and physical barrel trajectory correction

**INTENT:** User requested dramatically more waves and cannon-origin ballistic aiming, with free/controller ghost only when the weapon's actual firing arc is exceeded. Canonical branch is `mrcalzon02/ReverieVR` `main`; no changes to Home, input SDK/ABI, or GitHub Actions.

**OBSERVED:** `Campaign::waves_this_period` had a ceiling of eight with 2/1 Cadet day/night starts. Combat hit checks, target selection, recorded tracers and water impacts originated at `ReverieNativeInputV1.pointer_origin` (hand controller), not the modeled gun muzzle. The missile pod's mount was excluded from tracking even within allowed traverse.

**EXECUTED:** Added pure game-private `breakwater_wave_schedule.h` used by `Campaign::waves_this_period`, giving 244/280/316/352 distinct waves across nine days for four difficulty tiers. Same 80-byte v2 checkpoint, wave-index bounds and per-wave ten-craft cap. `breakwater_gun_mesh.h::Muzzle` now exposes the existing physical muzzle coordinate. `breakwater_cannon_trajectory.h::CannonShot` computes a normalized shot ray from that pre-recoil point, enforces the active gun's traverse and replaces the camera/controller origin in all standard combat hit selection, cover/soldier checks, impacts, water misses, and shot tracers. Within arc, a small dashed guide follows that ballistic path and all five mounted models track the aim; beyond arc, only the controller ghost appears and normal fire fails, while SAM's independent targeting remains. Updated difficulty UI labels, pure tests, high-wave checkpoint cases, runner and canonical design.

**VERIFIED:** Exact wave helper/test readback and local git blob equality `f5d3de7e6ca295e10d1aec6a5452de2cadd36f00`, `31f9e94fe445ecfa201992c12ded416a42b908ae`; strict GCC and Clang C++17 both passed. Exact new shot header/test blob equality `b3e0e347a45283c08c4b6c22d344ef18bfc304fd`, `534bbd30bf9f9122e26a94ee42c0c2f4c89dca6d`; GCC and Clang strict C++17 tests passed using locally mirrored abbreviated weapon/mesh dependencies, NOT a complete original module build. A test initially mislabeled elevation .36 as outside the cannon limit .40; fixed to .56 and passed reruns. One concurrent GitHub module write returned 409, safely refetched and applied targeted change without force. Remote readback performed on each update. No full `breakwater_campaign_test.cpp`, Android/NDK/GLES2, S9 pointing/stereo/thermal, or repository-wide doc drift verification run. Refer to `docs/records/2026-10-16-breakwater-wave-and-cannon-aim.md`.

## 2026-10-16 — Gumball Loadout/Allies Back and NDK compile gate

**Starting authority:** `mrcalzon02/ReverieVR`, only `main`; remote SHA `2adfd2d5efbd8a90c816a22eb4ac4cb1ef31b6ac`. Inspected authoritative AGENTS/project contract/current state, game module, navigation tests, Android.mk and Application.mk. The environment has GCC and Clang but cannot clone GitHub due DNS and has no Android NDK/GLES2 headers; whole-module compilation was not possible and is not claimed.

**Implementation:** added `PrepSecondaryBack` as a game-private fresh-press input gate, preserving Shipyard's secondary focus toggle, and wired it into Loadout/Allies to return to Chart before navigation or purchase is evaluated. Updated compact help in both screens. New gate tests cover success in both screens, suppression while held, absence/idle cases, and Yard exclusion, alongside all previous Chart/Loadout navigation tests. Changed only the Gumball module, helper, and test; no shared shell Home, ABI or save changes.

**Observed tests:** reconstructed **exact proposed Git blobs** `gumball_menu_layout.h` SHA `69b5e831a7d9678685b79a7cfa6402942451382d` and `gumball_menu_layout_test.cpp` SHA `23a03dc989cba38d3aa40492f980652da28804ee` locally. GCC and Clang `-std=c++17 -O1 -Wall -Wextra -Werror -pedantic` passed, as did Clang AddressSanitizer+UndefinedBehaviorSanitizer. The entire renderer module was **not compiled**; a syntax-balanced code inspection does not substitute for integration proof. Source GitHub commits accepted/read back: helper `c66bd3124e90aebc7a09b6e4539ed40e9e9a94f0`, test `f80f6c4f56a5adb258d159f2e93d8fb7e29df392`, game module `e8f4f95fab2489f0aa4b9be92a6c5d8baedd4cca`.

**Module build gate:** added `scripts/verify-gumball-native-module.sh` to call real Android NDK `ndk-build` using existing Android.mk/Application.mk for both `armeabi-v7a` and `arm64-v8a`, independently checking library files and exported `reverie_native_module_entry_v1` via NDK llvm-readelf. Exact script SHA `6b7d293006566aac628591a182e5149d3a45d0a9`; bash syntax passed and no-NDK execution correctly failed with exit 2 rather than a false pass. Remote create commit `84ce7d9059de7baeb9a931c6bde454451eb46c44` and source readback verified. Still pending: actual NDK run, full APK build, S9 headset click/legibility/stereo validation.

## 2026-10-16 — Breakwater readable difficulty menus and idle-render repair (source)

**Intent:** Continue Breakwater Battery VR's game-private readable-menu/3D artillery pass on authoritative `mrcalzon02/ReverieVR` `main`. Remote HEAD at preflight: `be267f7b63c104f4b79b787a2b299315de75b4ca`. Scope expressly excludes ReverieVR shell Home, Android control profile, Campaign wave/shot math, saves and GitHub Actions.

**Observed cause:** `breakwater_module.cpp::Update` ended in unconditional `scene_dirty=true`, forcing the full coastal sky, water, terrain, UI and sprite mesh regeneration and GLES2 buffer upload on every noncombat menu frame even when no selection or state changed. Pointer-none input likewise redirtied scenes repeatedly and retained the old menu/ghost focus until the next draw. Difficulty cards had no concrete first-wave/first-day load explanation.

**Executed:** Added tested `breakwater_scene_refresh.h::RefreshNeeded` phase/focus/action policy and integrated its results into the original Update + Draw path. Active combat continues to rebuild every frame; idle Briefing, Shop, Victory and Defeat reuse scene buffers until a selection, action, pointer focus or phase transition. Pointer loss clears `menu_focus` and ghost reticle and dirties the scene once, retains the release gate, and does not advance campaign time. Pointer recovery invalidates once. The briefing now shows a fitted explanatory line for each difficulty (CADET 2/2; REGULAR 3/3; VETERAN 4/4; SIEGE 5/5 opening threats/day waves, derived from the existing campaign starting formulas). Runner `scripts/verify-breakwater-visuals.sh` now includes refresh tests. Normative Breakwater spec, history and acceptance records synchronized.

**Observed/verified:** Exact new layout, layout regression, refresh helper and refresh regression blobs were reconstructed and `git hash-object` checked against GitHub readback. Passed strict GCC C++17 and Clang C++17 for four visual-helper suites, then all four again under Clang ASan+UBSan. Existing gun and shop helper tests remain passing, but complete `breakwater_campaign_test.cpp`, native GLES2 module/NDK compile, Android Gradle assembly, S9 device menu/Quick Menu/thermal measurements and whole-worktree doc sync were **not executed**, so this is source-implemented with isolated static checks only, not physical launch or acceptance. No GitHub Actions, force pushes, branches or global shell-menu changes.

## 2026-10-16 — Between Deliveries owner-original project theme actually routed

The owner's `The Last Note Hangs Unresolved.mp3` was already a checked-in 6,568,782-byte, commercially authorized original music master with SHA-256 `6be461d1d39bfd5f84d63a00562eb1fec905b121c231a4a2fa2c919800f6987d`, staged by all variant builds into the shell music catalog. However `NativeMusicPlaybackPolicy.cueForNativeModule` still matched retired `bar-project`; the live native Red Ledger module and host register `between-deliveries-red-ledger`. Fixed this authoritative Java routing to select the original theme on successful game launch; shell `ShellMenuMusic` continues controlling the single loop, pause/resume, volume/mute and Home restoration. Updated owner music manifest project metadata and licensing records, and added a real module ID/catalog JUnit regression. Exact corrected policy Git blob `7809ce101f20ee5e95a7400019dd44318c5aaa49` was independently hash-matched and compiled with host javac; smoke tests passed for Red Ledger and other-game/lobby isolation. Android Gradle/JUnit suite and actual Galaxy S9 audible playback were NOT executed. Private Drive's additional 14 Unreal music .uassets are unexported/unverified for runtime or public relicensing. Record: `docs/records/2026-10-16-between-deliveries-owner-music-routing.md`.

## 2026-10-16 — Between Deliveries exact original Unreal shop metadata + atomic stock economy

Recovered source `Content/Data_tables/DT_ShopItems.uasset` from user Drive, verified its original SHA-256 and UE5.7 package signature. Parsed 159 FName entries, 105 FObjectImport records, and all 25 tagged shop rows. Resolved exact product name, supplier, category, BuyPrice, SalePrice, StaticMesh import object and Texture2D icon for 24 real items; excluded source test item. Source decoder `scripts/unreal/recover_shop_table.py` executed on the original private 17,513-byte file, plus altered/short/truncated-input checks. Metadata catalog upgraded to verified source relationships, not a guess. Confirmed source sale values 12/15/50/10 vs source buy values by faction; these are source item retail values, NOT automatically current single-glass prices. Fixed economically defective all-products=3 servings by explicit pre-1.0 draft/bottled/spirits/snack lots 8/6/12/6; fixed stock-cap and money-loss defect with `Trade::CanAcceptStock` and `trade::BuyWholesale` that stages both `Simulation` and `Trade` and commits together. Added rigorous stock/cash rollback and 100k cap test sources, wired them into native host verifier (host test executable and APK builds NOT run in this pass). The actual full-resolution original Unreal pixels/meshes, licensing clearance and S9 device render remain future gates. Evidence: `docs/records/2026-10-16-between-deliveries-exact-unreal-shop-recovery.md`.

## 2026-10-16 — Recover original Unreal product artwork: private export utility

Added self-contained `scripts/unreal/export_between_deliveries.py` and four `scripts/unreal/test_export_between_deliveries.py` CPython safety tests. The code reads the exact 24-product canonical Unreal manifest, resolves the **actual** `/Game/Models/Props/Booze/{folder}` package objects inside an Unreal project, exports PNG textures preserving full package resolution, FBX static meshes and the shop-item DataTable CSV, validates output signatures/dimensions, hashes every result and records output/failure states. Protects source packages by only reading them, disallows public Git checkout output and never overwrites preexisting staged files; excludes third-party Fab/OldWall families. `python -m py_compile` and four ordinary CPython unit tests executed successfully locally, and exact tested Python sources match intended Git blob SHA-1. Unreal Editor 5.7, complete `.uproject`, user machine and permission-cleared original files unavailable to this runtime, so no UE exporter execution or Android art/render verification. See `scripts/unreal/README.md`.

## 2026-10-16 — Between Deliveries interactive six-faction product stockroom

Implemented direct physical selection of all 24 recovered Unreal/GDD SKUs within native Red Ledger stockroom. New `red_ledger_stock_layout.h` defines six supplier columns and four groups with one-to-one Trade offer maps. `red_ledger_signage.h` bakes all 24 named category/faction selection plaques in one room-scoped VBO, the native controller ray tests identical card AABBs and updates current actual stockroom selection, price, inventory and issuer on the live board; hovering adds only two narrow outline strips. BUY retains wallet, stock and supply interruption validation. Preserved NEXT as backup. Added stock layout test to both-compiler host verifier and strengthened signage acceptance. Local standalone geometry/unique-offer/reach math compiled and passed under both GCC/Clang; the full project script and Android/Daydream were not executed. Original 1K/4K source bitmap pixels and original Unreal imported meshes/audio have NOT been integrated and are still behind rights and export gates. Record: `docs/records/2026-10-16-between-deliveries-direct-sku-stockroom.md`.

## 2026-10-16 — Gumball pointer focus slow-motion repair (source + helper checks)

The existing game-private world-ray/menu hit path used to overwrite its pointer reference every frame even while D-pad focus was active. Seven successive 0.01-unit movements could never exceed the per-frame 0.075 threshold, preventing the ray from reclaiming focus despite meaningful cumulative motion. `MenuPointerFocus` now holds the last pointer-owned reference throughout pad priority and resets it only when the pointer regains focus. Invalid rays do not activate; active pad motion still wins. The existing game module invokes this state helper for Chart, Loadout, Allies and Shipyard, without changes to shell Home, ABI, save layout, render geometry, or bindings.

**Verification:** rebuilt the unchanged `gumball_menu_layout.h` and `gumball_shipyard_menu.h` into a local host workspace with exact Git blob hashes; the proposed `gumball_menu_hit.h` and extended original `gumball_menu_hit_test.cpp` have matching local/compiler and Git-created blob hashes. Full original menu-hit regression ran under GCC, Clang, and Clang ASan+UBSan using C++17 `-O1 -Wall -Wextra -Werror -pedantic` and passed. A supplemental 82-target harness (6 chart + 8 Loadout + 9 Allies + 49 grid + 10 palette) also passed all three. This does **not** validate a complete GLES2 module compile, Android APK, actual pointer-world transform, or Galaxy S9/Daydream interaction. The full existing `verify-gumball-armada.sh` was not run in this session because a local checkout of every source is unavailable.

## 2026-10-16 — Gumball zero-stock brush unlock (GUM-MENU-04)

**Intent:** remote main head `c8bd4945fc46007b0e2d5d74d4542422176cf1fd` at pass start; game-private Shipyard only. Root cause: palette refused out-of-stock brushes unless they were already the active brush, trapping the player after the final part was used and another tool selected. `YardCursor::chosenPart()` now returns a valid brush irrespective of stock; the native module arms it, returns focus to the last grid cell and says removal is available. Zero-stock place/replace rejection stays in `Shipyard::edit`; same-type removal refunds the part and preserves connectivity. Dim/disabled-looking treatment for 0 stock removed from the palette. No shell Home, shared controller binding, ABI, save layout, or new dependencies modified.

**Observed local tests:** host GCC/Clang C++17 `-O1 -Wall -Wextra -Werror -pedantic` plus Clang `-fsanitize=address,undefined -fno-omit-frame-pointer` passed `gumball_shipyard_test.cpp`, `gumball_menu_hit_test.cpp` and `gumball_menu_layout_test.cpp` using the exact proposed source/headers. New regression exhausts Armor, points at Armor palette while stock=0, removes a fitted piece, verifies refund and validated save roundtrip; Return is explicitly not a brush. Git-created blobs byte-match local `git hash-object` for the three changed helper/test files: `27c165a4ad27d35231dab4eedb94626961b4729d`, `b22957ca62c8fd28fc65534f2605755624115969`, `fbfc955d6f6fcad824dacb504a9c9316e41e4d0b`. Native module Git blob `b197fee9d75faba9f85534d186fa399a35ff41b8` is remote-accepted but not full-module compiled. Four source commits verified by post-write GitHub readback: `1df966475a4e88e141b5c36b8236f340babd2180`, `9775b02f506000838111f11698726f52b10c8e3c`, `00ce55575af9688ee07227194ce3066f0f88c9bd`, `06b311f238fdb89226e3199ebb08fb27450fdf5a`.

**Unverified:** all-script `scripts/verify-gumball-armada.sh` suite (only three focused regressions available locally), combined Gumball native GLES2 compiler/renderer integration, Android NDK/APK export and physical Galaxy S9/Daydream play. The sandbox lacks Android NDK and GLES2 headers, and public Git clone is blocked by DNS; source-only validation is not a substitute.

## 2026-10-16 — Between Deliveries Unreal source dimensions and mixed-version check

Follow-up byte inspection of four already-downloaded, unchanged Unreal texture packages recovered source **metadata** resolutions: original 101draft `1024x1024` embedded GLB texture, old-wall base color `4096x4096` imported PNG, bar UI scene `682x455` PNG and product icon `300x300` PNG. Unreal package tags identify OldWall as **UE 5.5** while sampled shop/UI/5.7 tables are **UE 5.7**; a blanket all-5.7 claim is wrong. These are embedded metadata statements, not actual portable source images or decoded full-resolution pixels. Direct Drive searches for corresponding original GLB/PNG filenames did not find separate source files. Updated the private-source-safe public asset-recovery report and the original-source 24-product catalog with 101draft package metadata. Export and rights clearance remain blocked.

## 2026-10-16 — Between Deliveries six-supplier source catalog integration (pre-1.0 reset accepted)

The user explicitly waived pre-1.0 save preservation; development correctness is higher priority than legacy save conversion. Original Unreal `DT_ShopItems.uasset` and the author's full Google Docs source establish the six suppliers and 24 branded SKU names. Replaced `red_ledger_trade.h` prototype catalog with 18 faction drinks, six faction snacks and separate basic house tap; all prices are GDD price ×100 to existing in-game cents, three stock units per purchase as a declared provisional balancing rule. Added two actual patron archetypes so six supplier alignments enter the rotating four-per-day service queue, updated affinity rewards/favor and in-world faction displays, adopted checked 152-byte v2 trade payload and v3 host save slot, removed obsolete pre-1.0 migration handling, and updated exact test sources for all six identities, products, money and save integrity. No original Unreal textures/meshes/audio have become Android rendering assets in this pass, and neither C++ host execution nor Android/NDK/device checks have been performed here. Scope and acceptance entries updated accordingly.

## 2026-10-16 — Between Deliveries: original Unreal asset recovery and rights-safe import gate

Examined the live private Google Drive `Between deliveries/Content` hierarchy with real folder listings and downloaded six representative source `.uasset` files. All sampled files use Unreal magic `c1832a9e` and UE5.7 package metadata; measured SHA-256 and byte size for DT_ShopItems, Delivery_schedule, 101draft texture, old-wall basecolor, bar-scene illustration, and icon. Found 15 content category folders, dedicated supplier groups 101 through 606 with model/texture/material divisions, 24 original shop names and corresponding model/icon source references; separate music, effects, modular bar, character and building asset families. Found no `.uproject` at the observed Drive root. Decoded 256px embedded previews for inspected texture containers, NOT original texture dimensions. Existing author project assets include possible Fab Megascans and other third-party provenance; no rights to redistribute as stand-alone public source verified. Added `docs/project/BETWEEN_DELIVERIES_ASSET_RECOVERY.md` and machine-readable `docs/project/BETWEEN_DELIVERIES_UNREAL_CATALOG.json` as source-to-runtime recovery references. Synchronized GDD, backlog and acceptance. **No `.uasset` or derived portable binaries imported; no Android/NDK/gameplay testing claimed.** Real next gate: correct Unreal project/editor/asset export, original-resolution checks, licensing and runtime integration.

## 2026-10-16 — Candy Armada actually clickable menus and atomic shipyard swaps

**Intent / scope:** user reported that Candy Armada's menus are illegible and the Shipyard cannot change parts. Started from fresh remote `main` revision `64d7d4df59bb6a9209e6385d7e1fa8c73c094354`, inspected `gumball_armada_module.cpp`, `gumball_shipyard.h`, native pointer ABI v1, the separate game-private menu geometry code, project doctrine, backlog and native references. Scope is **only** Candy Armada's own native game UI and private shipyard model; do not modify ReverieVR shell home or shell input.

**Observed root causes:** the occupied ship-cell handler did **remove** instead of replace; the initial focus was on the immovable Core, making the very first attempt fail; the palette did not return focus to the ship; grid left edge extended beyond the scene; analog screen-up moved list focus down; game menu buttons were visuals only for pointer clicks because the code disregarded the host's world-space pointer ray; and the Candy Armada text renderer drew every glyph as separate 3×5 block pixels with small / overflowing action descriptions.

**Execution:** added `Shipyard::edit` with typed actionable outcomes (placed, swapped, removed, Core locked, no stock, disconnected, invalid) and stock-preserving single-click atomic replacement; no change to 72-byte checked shipyard save or safety constraints. New `gumball_shipyard_menu.h` remembers actual grid/palette focus and automatically returns to the last ship cell after selecting an armed tool. Initial focus now an edit-ready empty cell (4,2). Minus/App can toggle palette focus and the pad alone still reaches every cell and palette item. Rebuilt shipyard view so the whole 7×7 grid fits the actual 5-unit screen, with a persistent armed-tool indicator and explicit edit/readiness/error feedback. Added `gumball_menu_hit.h`: the actual Chart/Loadout/Support/Shipyard frame geometry is used for existing V1 world-space controller-ray hover + real primary click, with pad-first input priority and stable focus until pointer motion. Corrected pad vertical direction in all menu screens. Removed the game-specific 3×5 block `Glyph` and replaced `Text` with the **already-present shared native vector font**; improved width-fitting of long menu prompts and selected Loadout/Support advice (insufficient funds, max level, booked/held, real effect). No new font files, network services, shell mappings or GitHub Actions.

**Observed verification:** reconstructed exact authoritative GitHub header/test source into local `/mnt/data/gumball-menu-check`; verified `git hash-object` equals GitHub blob SHA for `gumball_shipyard.h` (`8f9462545e318174acb656dc07579ef14863a6bd`), shipyard regression (`d62c70cc403ceb80c5240d646f73195797e9a7dc`), `gumball_menu_layout.h` (`54189438131b4e33de300092c3f5adf8e4f41e49`), `gumball_menu_hit.h` (`00fa0593b44ba4e9690db9e0275af27f8ae1fa79`), cursor (`78aa492268dcb22d1d7636e97a6ba376b4f18d2c`), and hit regression (`660bb80077db624806d1f63ee8c19ea143faf86e`). Both separate shipyard and pointer/cursor regressions passed local strict GCC C++17, Clang C++17, and Clang ASan/UBSan; shipyard stress includes 30,000 randomized edit+save/restore checks. The complete game GLES2 module / Android NDK build and Galaxy S9 physical in-headset visual/button/thermal acceptance are **not tested**. The remote GitHub contents API reported a brief 409 concurrent update to the game module, and the write was safely rebased onto a refreshed file without overwriting it. Documentation and ledger now list GUM-MENU-02/S06 as draft with explicit outstanding device gate.

## 2026-10-16 — Between Deliveries full-scope correction from authoritative Google Docs

Located and read the original 36,530-character author-owned Google Doc `“Between deliveries”GAME` plus its supporting `Between deliveries scripts` (11,417 characters) and `Between deliveries booze` (2,320 characters). Added a full requirements-to-code reconciliation at `docs/project/BETWEEN_DELIVERIES_FULL_SCOPE.md` preserving direct source URLs and explicit design ambiguities. The current single-bar hosted module is **only phase one**, not the full planned game. Catalog discrepancy: author specifies six supplier affiliations and 24 packaged named products; `red_ledger_trade.h` currently tracks four generic factions, eight drinks, six snacks. Current bar patrons/pressure do not implement upstairs private rooms, district prosperity, month-beat story, Sonia/Grigory transitions or six distinct finales. Backlog/acceptance amended so no future work can close the game at bar-only scope. This is **design authority synchronization**, not additional shipped gameplay; Android/S9 tests were not relevant/run.

## 2026-10-16 — Correct target: restore ReverieVR shell, rebuild Gumball Armada chart

User clarified their objection concerned **Gumball Armada's own main chart**, not the ReverieVR Home environment. Corrected the previous turn's mistaken scope at the authoritative repository immediately: restored `app/src/main/java/io/github/mrcalzon02/reverievr/VrShellRenderer.java` **byte-for-byte** from commit `cd00ac66a9bb4b8b3295cd9942832547bf97e14b`, validated new Git blob SHA `2bd4c658dc3dd75269cf8b10d0b74ce761cdc9e3`, deleted the mistakenly added `HomeMainMenuLayout.java` and `HomeMainMenuLayoutTest.java`, and reverted the corresponding newly inserted acceptance/runtime/execution prose without disturbing preexisting shell changes. These repairs were accepted by GitHub connector `main` and read back.

Inspected the actual Gumball GLES2 `Chart()` code: three routes, four upgrades, three weapon shops, Shipyard, Support and campaign progress were all squeezed into the same stereo menu, with long procedural-glyph labels competing for space. Replaced its Chart with just three large mission choices (objective, foreseen seeded rival, danger/reward) and one clearly separated row for **LOADOUT / SHIPYARD / ALLIES** plus a small campaign summary. Added `LoadoutView()` containing four still-functional permanent upgrade purchases, three still-functional weapon buy/equip actions and a Return action. Wired tab state into `Rebuild()` and existing pad/click `Update()` without altering simulation, wallet/save logic, physical controls, or the separate Shipyard/Support menus. `TextFit()` limits long strings to the actual field widths while retaining the current minimal procedural font. The game-private `gumball_menu_layout.h` centralizes chart IDs, column mapping and Loadout navigation; JIT path preserves the shell contract and never adds a new shell menu.

Created `gumball_menu_layout_test.cpp`; copied exact remote header and test into the local C++17 environment, confirmed `git hash-object` values `54189438131b4e33de300092c3f5adf8e4f41e49` and `c0099f81da710ef56e8e35d5b65f4a2be2528ece`, then ran strict GCC, strict Clang and Clang ASan/UBSan; all passed. Regression proves all chart choices and Loadout options accessible, Return reachable, column switching reversible, and sibling cards spaced apart. Extended existing `scripts/verify-gumball-armada.sh` to run the test on both compilers and sanitizer. **The complete native module game compile, Android APK, actual Daydream in-eye layout and physical S9 controller usability remain unverified**, so GUM-MENU-01 stays **draft**. No images, fonts, GitHub Actions or new external services were added.

## 2026-10-16 — Double Home movement, classic vector text/pieces, Chess ECO analysis

Source patch: Home and DOS Library receive a 2× locomotion multiplier (1.40 m/s); native hosted games remain at 0.70 m/s. All eight classics use connected-stroke vector labels instead of 3×5 block characters; Chess has six original distinguishable chess symbols instead of P/N/B/R/Q/K text, with actual SAN history and a left-hand CPU Last Move comparison and right-hand Next/Example real toggle. Lichess's 3,865 CC0 ECO lines are compiled offline and legal suggestions validated against ChessLegal. Twelve original Livius CC0 SVG pieces are vendored as source-only art, **not yet the runtime sprites**. Deterministic JUnit/C++ test source exists; full builds, tests, signed APK, actual S9 controller/stereo/thermal tests unverified. No Actions introduced.

## 2026-10-16 — Restore lobby music after unexpectedly ended native guests

Traced the complaint about silent VR Home audio to two actual source-level missed host cleanup callbacks in `VrShellRenderer.onNewFrameInternal()`. When `MODE_NATIVE` detects `nativeModuleRuntime == null` or `!isRunning()`, both the Quick Menu path and ordinary frame path previously switched to `MODE_HOME` without invoking `host.onNativeModuleStopRequested()`. The latter owns `setShellMenuMusicActive(true)` and hosted profile release. Native-game startup had already called `setHostedNativeModule(moduleId)`, which disables lobby music for modules without a registered theme, so these exits could strand Home with music disabled. Fixed both paths without altering module rules, MP3 assets, sound volume settings or the menu buttons. Extended `verify-native-launch-handoff.py` to assert both exit paths run stop cleanup; synchronized the runtime service contract. Source-shape assertions passed against fetched Java and Python strings; **Android APK, physical Galaxy S9/Daydream audio, and full runner execution unverified**. Do not confuse this source correction with device-accepted music playback.

## 2026-10-16 — Home Exit to Phone right-menu restoration

Restored the dedicated **Exit to Phone** control on the central VR Home view's right-hand QUICK OPTIONS rail using the existing bottom-right button index 26 and the existing `onExitToPhoneRequested()` activity callback. Swapped the left-side former exit slot (index 5) to **Music Library**, keeping all 27 existing Home hit regions, the 19–23 phone-panel reserved indexes, the old working music selection route, the Quick Menu's independent exit route, and other options unchanged. Updated both contextual help descriptions. Added `scripts/verify-home-exit-placement.py` to check left/right button geometry, displayed labels, click handlers and correct help mapping. **Source-level structural checks passed; Android Gradle/installed APK and physical Galaxy S9/Daydream stereo, gaze and controller acceptance not executed in this session.** No GitHub Actions added.

## 2026-10-16 — Gumball emergency hull and shield consumables

Resumed latest remote `main` at `4b6d79275b739a7400ca0523e143308beaf47500` under ReverieVR AGENTS/project/native doctrine. Verified connected GitHub HEAD and existing local exact Git blob hashes for `gumball_cast_encounters.h` and its test; ran current nine-outcome cast scheduler in strict GCC and Clang and Clang AddressSanitizer/UndefinedBehaviorSanitizer locally, passing. The container has no GitHub DNS resolution/Android NDK/physical Galaxy S9, so **complete native/Android/headset tests were not executed**; no claims of remote full-build, APK, deployed assets, or device acceptance.

Implemented a *working source-level* partial S08b supply slice instead of inventing new artwork or another stalled planned-only ally. In `gumball_support_contracts.h` / game simulation, one purchasable **65G Hull Patch** activates automatically at/below 50% of living hull and restores up to 30 missing hull points; a separate one-per-type **45G Shield Tonic** activates at/below 50% shield and restores up to 24 points. Neither can activate when unnecessary, be purchased twice before consumption, heal beyond the constructed ship's capacity, or resurrect a ship whose hull is already destroyed. `SupportContracts::apply_emergency()` produces one clearly defined used-bit mask, and the game adjusts its kit-usage counter based on actual effects. The existing in-eye Support menu has two additional compact purchases and visible stock; the Flight HUD shows available kit names. Both supplies remain independent of the single pending paid escort.

Purchase debits/inventory are packed into unused bits 10–11 of the **existing 56-byte V3 `campaign.v1` record**, preserving old save format and prior support levels/escort booking. Bits 12–31 still reject on restore; older V1/V2 and earlier V3 files load with no kit charges. The host attempts an immediate campaign write both on purchase and after actual use in Flight, so a process kill after acknowledged persistence cannot reuse the same saved charge. Host-write failure continues to show the preexisting campaign-save error; no claim of transactional durability if Android terminates before a host write completes.

Evidence: copied the exact `gumball_support_contracts.h` and `gumball_support_contracts_test.cpp` content from remote `main` via a hash-matching local reconstruction, verified both local `git hash-object` SHAs against connector write/readback, and compiled/executed tests under GCC and Clang `-std=c++17 -O1 -Wall -Wextra -Werror -pedantic` plus Clang `-fsanitize=address,undefined` successfully. Tests cover duplicate charges, insufficient cash, independent purchase, save roundtrip, rejected invalid mask, healthy no-use, actual threshold, clamp, repeated-use rejection and zero-hull no-revival. Added native game regression source covering V3 wallet/kit/save/invalid-upper-bits plus no-healthy-use, **unexecuted as an integrated build**. Updated `docs/project/GUMBALL_ARMADA_ROUTES_AND_SUPPORT.md`, game status, backlog, acceptance ledger, runtime services and catalog. No GitHub Actions, new dependency, fabricated pictures or extra controller bindings.

## 2026-10-16 — Native Go scoring-review turn order

Corrected the full 19×19 Go rule-state bug where White's pass followed by Black's pass entered a Black-owned score-review UI and RESUME then incorrectly gifted Black the next move. The board now stores the true post-pass next player, restores it after unsettled review, and resets that state on a new match. Added deterministic regression for White-first/Black-second review, prohibited placement during review, resumed CPU response and Reset; the existing Black-first review and scoring tests remain. Reconciled the stale ledger's 9×9 claim to the existing 19×19 implementation. No ABI, device input, GLES, menu or Android package changes. **Source and regression authored; full C++ suite, Gradle/NDK compilation, signed APK, Galaxy S9 headset controls and thermal validation not run in this session.**

## 2026-10-16 — Gumball lane rivals and paid French support contracts

Started from verified remote `main` at `8e09223854b528c3d03390157d7f30cc06e0f4fc`. User expanded Gumball scope while execution was in progress: three more named troublesome enemy lanes (Cinnamon Charles, Sydney Slipstream and a third new name, Jawbreaker Jules), plus purchasable temporary French-inspired companion help with two personal upgrade lines each, hire-for-next-mission semantics and actual health/defense/salvage effects. Reconciled an interrupted, unfinished Lady Limewire/Marshal Muck-only enum patch by substituting the newly requested route identities; those older two characters remain concept-only.

Implemented source changes: the deterministic cast selector now has nine outcomes including no guest, with a no-cameo first sortie; the Chart previews each candidate's actual seed-determined named encounter. Cinnamon spawns one craft with triple zone-randomized shots that remain stationary and harmless for a visible 0.68 second warning before moving; Sydney introduces alternating left/right 1.48×/0.52× actual touchpad flight-speed regions and a neutral strip while the ship is active; Jules introduces a high-health named enemy and two distinct diverging slow, shootable heavy hits. Native renderer includes three original *procedural*, non-asset silhouettes and threat field displays. No character portrait/voice image generation or original recorded audio was requested or shipped.

Added `gumball_support_contracts.h` and `gumball_support_contracts_test.cpp` with Capitaine Éclair (45G hire; volley damage and count trees) and Mademoiselle Macaron (55G hire; hull/shield relief and genuine salvage tractor reach trees). Every skill maxes at 3, upgrade costs 90/135/180G, booked charges are single next-valid-sortie consumption, and the simulation emits actual bounded support projectiles/repairs and in-flight silhouette/HUD. Chart provides an implemented compact pad-accessible SUPPORT purchasing/upgrades/return menu. A new 56-byte checksummed campaign Snapshot V3 stores the four packed support upgrade levels and pending hire in the **same existing campaign slot as cash**, with separate 52-byte SnapshotV2 and 44-byte SnapshotV1 checksummed read/migrate paths. Shipyard save schema unchanged; support consume also attempts campaign write immediately on successful launch. Validation source for failed writes remains existing visible status.

**Evidence and limits:** locally compiled exact committed support-contract header and unit test under strict GCC C++17, Clang C++17 and Clang ASan/UBSan with all three tests passing. Local files' `git hash-object` hashes `a354bb3f67bb6db7979e05bee6f4772ce7e9ca81` and `1e1fc3e63db3f2334f2aeba89d066da0c9db4b41` independently match GitHub blob SHAs. Updated `scripts/verify-gumball-armada.sh` includes new isolated test and existing gameplay test, and added **unexecuted** integrated test assertions for purchased charge spend, real support assistance, V2→V3 migration and the three new route foes. No complete exact remote-tree integrated C++ compilation, Android/NDK APK build, actual Google Daydream/S9 headset interaction, stereo or thermal evidence was performed or claimed. Source-only draft remains. No GitHub Actions, new third-party runtime dependencies, extra controller button or external service introduced.

See `docs/project/GUMBALL_ARMADA_ROUTES_AND_SUPPORT.md`, `docs/project/GUMBALL_ARMADA_CAST_BIBLE.md`, BACKLOG and ACCEPTANCE_LEDGER for IDs/remaining stage gates.

## 2026-10-16 — Gumball Nib mines and Crumbclank synchronized bombardment

Resumed the committed Pip/Lolly/Blort runtime-source slice from fresh remote `main`; expanded `gumball_cast_encounters.h` to six seeded encounter outcomes (none, Pip, Lolly, Blort, Nib, Crumbclank duo) without new user-facing buttons, Android services or campaign save schema changes. Implemented Nib as one replaceable mid-wave enemy with slow hazardous, damaging, shootable mines that display their own cross-marked cue and leave the finite projectile pool at the screen boundary. Implemented Biff and Baff as two distinct real enemy units with separate hull health, staggered opening timings and mirrored two-bomb spreads; both must be physically destroyed before a 32-Gumball pair reward is issued. Refactored award policy to game-private `CrumbclankContract` with explicit destruction-only event handling and duplicate-proof single payment, now tested in both kill orders and after reset. The renderer includes distinct compact craft silhouettes and on-screen warnings; no character portraits or audio assets generated, as previously requested.

Verification: manually copied exact committed `gumball_cast_encounters.h` and `gumball_cast_encounters_test.cpp` into a native Linux worktree, compared `git hash-object` against read-back GitHub blob SHA for both files, and executed strict `-std=c++17 -O1 -Wall -Wextra -Werror -pedantic` GCC and Clang builds, plus Clang AddressSanitizer/UndefinedBehaviorSanitizer tests; all passed. Added source-level integration regression expectations for all six seeded guest outcomes, including live mine and twin-bomb emission and no phantom pair bonus on escape. **The exact integrated full Gumball combat build, Android NDK/APK, Daydream controller/stereo runtime and Galaxy S9 sustained performance are not validated in this run.** Source tests and documents are a draft integration state, not device/release acceptance; no new GitHub Actions or extra controller button mappings.

## 2026-10-16 — Gumball named cast first runtime-source slice

Reconciled remote `main` and added `gumball_cast_encounters.h` plus standalone deterministic unit tests. The two exact committed files were locally built with GCC and Clang C++17 strict warnings and Clang ASan/UBSan, then verified via Git blob SHA readback. Added deterministic capped first-cast selection (none/Pip/Lolly/Blort; first sortie protected), seeded from existing campaign progression and current route; ally arrival time and at most five assist pulses use fixed small state without any new save schema or heap allocation. Integrated Pip with real ally-tagged projectiles, visibly distinct compact support craft and enemy collision/damage, without polluting player shot statistics. Integrated Lolly with conditional bounded shield restoration and a tractor that consumes an actual salvage object exactly once; isolated salvage helper and the copied exact regression passed GCC/Clang/sanitizers. Integrated Blort as one real distinct named mid-wave grenadier that launches spread slow destructible bomb shots into existing fixed shot pool; distinct render geometry and HUD warning. Extended full native game regression source and test runner, **but those entire integrated tests have not yet been executed on exact remote sources and Android NDK/physical headset acceptance is absent**. No voices, images, shop UIs, friend/reputation quests, Extra Lime token or other character sprites have been fabricated. Fixed recoverability after provisional four-general completion: player's chart remains accessible, with no false Candy King rescue. Updated game brief, cast bible, backlog, ledger and native runtime reference. No GitHub Actions.

## 2026-10-16 — SteamVR S1a one-shot secure wired/Wi-Fi host and phone probe

Implemented actual one-session transport test: the existing APK-bundled
Laptop Link Windows menu now has item 6, which explicitly chooses USB
ADB-reverse loopback or private Wi-Fi/USB-tether IP, obtains consent
before making a temporary current-user Windows TLS certificate, prints
the SHA-256 certificate fingerprint and random 128-bit pairing token,
listens for a bounded protocol request, responds READY only on a
correct token, then shuts down and removes its own test certificate.
The helper does not change Windows firewall rules, install any service,
start a driver or inspect PC activity.

Added Android `SteamVrLinkProbe` (TLSv1.2, SHA-256 DER pinning, no
trust-all fallback, strict RFC1918 IPv4/USB loopback selection,
socket timeouts, line-size limits and one-time token). Existing Stage A
Laptop Link panel now offers **Test SteamVR PC Link (USB / Wi-Fi)**:
the user chooses transport, enters PC fingerprint and one-time token,
and receives actual success/failure. Pairing material is not saved in
preferences or printed to diagnostics. The Stage A foreground lifetime
invalidates stale callbacks on pause. Laptop Link asset whitelist
and ZIP regression now cover five scripts/readme files, including
the actual host implementation. The rest of the Android renderer
and SteamVR games remain untouched.

At this stage transport **source implementation** is committed to
GitHub; local Windows PowerShell, Android APK compilation, full JUnit,
real Samsung S9 Wi-Fi/USB pairing, SteamVR HMD driver registration,
tracking, stereo streaming and heat/latency verification have **not**
run. S1b real pose transfer and the S2-S5 video/driver gates are open.

## 2026-10-16 — Gumball Armada planned supporting character bible (documentation only)

Created `docs/project/GUMBALL_ARMADA_CAST_BIBLE.md` as a **design-only** durable source for 14 original supporting characters: shopkeepers Tilda Taffy, Professor Fizzlebloom, Bristle Mint, Sister Nougabelle, Gumbo Gearloose and Madame Citrina Peel; potential friendly support pilots Pip Parfait and Lolly Wren; and Sour troublemakers Blort Blister, Nib Noxious, Lady Limewire, Biff Crumbclank, Baff Crumbclank and Marshal Muck. The bible preserves each venue, five-vendor-archetype mapping, silhouette/voice description, character relationships, proposed combat/support/shop behavior, original sample dialogue, unlock/encounter guardrails, stage dependencies and explicit future art/voice integration gates. "Extra Lime" is documented as an optional **future** continue/life-token concept, not existing code. Linked the design into `GUMBALL_ARMADA.md`, the staged plan, content matrix, backlog and acceptance ledger with state **planned — design documented**. Per user request, character pictures have **not** been generated, downloaded, committed or assigned fake asset paths. No gameplay source, APK/asset bundles, tests, Android Gradle/NDK builds, in-headset runtime, stores, allies, enemy attack implementations or release claims changed in this documentation slice. No GitHub Actions were created. Validate by exact `main` readback of the cast bible, all character IDs and all new cross-references.

## 2026-10-16 — SteamVR-only headset integration scoping and host readiness

User explicitly rejected migrating the whole ReverieVR runtime or games to
Windows. PC executes *only SteamVR titles*, Galaxy S9 retains the existing
phone-only shell/games and acts as a 3DoF stereo headset endpoint when
an explicit future SteamVR connection is requested. Created the scoped
execution contract `docs/project/STEAMVR-LINK-IMPLEMENTATION.md`
covering Valve OpenVR HMD driver, staged SteamVR compositor handoff,
authenticated pairing/transport, MediaCodec lens-correct stereo
presentation, USB/IP and Wi-Fi, accurate 3DoF controller mapping,
latency/thermal diagnostics, install/removal, failure safety and test
gates. No native application code has been migrated.

S0 source: existing APK-bundled Windows Laptop Link gains
`SteamVrPreflight.ps1` and actual menu item 5 to read SteamVR
OpenVR path registry and registered driver prerequisites. Adds the
fourth asset to the bounded allowlist and updates the JVM ZIP test
fixture. The command is intentionally read-only; neither a driver
DLL nor a SteamVR video/pose link is presently installed. Remote
GitHub commit evidence is the only execution proof for this slice;
PowerShell Windows execution, Android/JUnit build, packed ZIP and
physical Galaxy S9 acceptance still pending.

## 2026-10-16 — VR Quick Menu local clock (source)

The existing universal Quick Menu now displays the phone's real local
clock time alongside its existing session-duration, battery/thermal and
frame-time readouts. It uses the Java SHORT locale-aware time format
with the handset's current timezone and the menu's existing roughly
one-second texture refresh. No extra menu page, setting, network time,
on-frame allocation, or game/runtime input action. JVM/Android compilation
and Galaxy S9 binocular text readability remain unverified.

## 2026-10-16 — Stabilize thermal notices and controller reconnect inputs

Reconciled live main after the DOS screen placement, BAT / HEAT WARNINGS,
and disconnected-input source slices. Added `DeviceWarningLatch`, a
monotonic timer requiring ten seconds of consistently lower warning
severity before the compact per-eye warning changes. Escalation remains
immediate; toggling warnings off clears both the latch and display.
This prevents noisy battery temperature/status readings from repeatedly
showing/hiding a warning while maintaining prompt critical notices.
The latch neither changes the Cardboard render cadence nor performs
automatic thermal throttling.

Hardened `ControllerManager` with `ControllerResumeGate`: on provider
deactivation, disconnect, or non-READY→READY transition, all held input
state is still cleared, and *new controller snapshots* are held until the
provider reports one fully neutral packet (no touch, click, Menu, Home,
or volume held). This prevents an old held touch/press on reconnect from
being treated as a fresh guest action while keeping headset-only manual
Quick Menu and five-second gaze recovery available. It intentionally
does not introduce automatic pause/popups in DOS/native games.

Both pure-Java helpers have new JUnit test source. A standalone javac
compile and Java smoke test of equivalent helper source plus a minimal
`ControllerSnapshot` fixture passed 17 runtime assertions, covering
severity escalation, delayed recovery, reset and touch/menu reconnect
release gating. It is **not** a Gradle/JUnit or Android end-to-end run;
full project APK compilation, live Daydream BLE/HID event ordering, both
eyes and S9 sustained battery/thermal behavior remain unverified.
RV-0243 / RV-0244 therefore remain draft, not device-accepted.

## 2026-10-16 — Gumball Armada first functional modular candy shipyard (partial S06 source)

Implemented a bounded 7×7 Candy Shipyard as a game-private C++17 system in `gumball_shipyard.h`, a corresponding real native in-eye Chart→Shipyard UI, and a separate `shipyard.v1` save in the existing native host namespace. Ten physical part types (Core, Frame, Armor, Wing, Thruster, Reactor, Battery, Shield, Gun Mount and Cargo) have finite starter stocks and connectivity, mass/thrust and power/demand rules. A legal ship must have its immovable single Core, a thruster, reactor and gun mount and enough mass and power capacity; illegal/disconnected placements/removals reject. The editor shows actual 7×7 cell state, a stock selector and status, and allows click place/remove while preserving Daydream shell Home/Menu. An incomplete ship cannot launch. The profile drives real hull/shield values, engine steering/weight, cargo salvage pickup radius, and muzzle origins; installing a second powered mount fires an actual second projectile per volley, rather than displaying a decorative gun. Flight renders every constructed part as bounded procedural low-cost GLES2 geometry. No user asset textures or original voice were falsely claimed.

Shipyard save is a frozen 72-byte, version-1 independent schema with explicit checksum, conservation of initial inventory, unique Core and full-connectivity validation. Saving uses the host's module-private existing service; corrupt saved shipyard layouts are rejected and a starter craft is restored, with a visible warning. Campaign and shipyard write failures have separate independent visible states. There are no cross-slot cash purchases: this is an intentionally finite starter-crate builder, not yet the broader cash shop, loot, persistent damaged modules or economic acquisition layer.

Verification: locally compiled **exact committed** `gumball_shipyard.h` and `gumball_shipyard_test.cpp` under GCC/Clang C++17 strict warnings and Clang AddressSanitizer/UndefinedBehaviorSanitizer. Tests passed for default readiness, placement restrictions, no disconnection, mount positions, power overload rejection, inventory conservation, save corruption, and 30,000 deterministic random edit/snapshot/restore operations. Readback of both GitHub blobs matched local compiled source SHA IDs exactly. The main `gumball_armada_simulation.h` and `gumball_armada_module.cpp` were updated with integration regressions in the native C++ test suite; **the exact integrated native tests, Android NDK/APK, physical Galaxy S9 Daydream/dual-eye capture and sustained performance were not executed in this environment**. This remains Development-only **draft/locally verified helper**, not a device accepted game and not a completed S06 production milestone. No GitHub Actions were added.

## 2026-10-16 — Opt-in power/thermal notices and controller edge recovery (source)

Added DeviceWarningPolicy with explicit source/priority semantics:
Android PowerManager thermal moderate/severe/critical codes, fallback
battery-sensor temperature thresholds of 42.0 and 45.0°C, and a known
phone battery percentage at or below 15%. Neither battery temperature
nor app callback timing is misrepresented as CPU/GPU junction temperature.
A single small low-eye-position, binocular 512×72 GL warning texture
updates only on level changes, polling existing device signals at most once
per second. The warning is nonblocking, can be disabled via the new
persistent Quick Menu → Settings BAT / HEAT WARNINGS on/off button, and
does not obscure an opened Quick Menu; no automatic FPS cap, pause,
head-tracking change or new audio interruption.

ControllerManager now rejects null/late controller snapshots after
a provider is no longer READY; VrActivity on connection loss releases
held virtual inputs, clears previous Daydream button/touch edges and
resets accumulated DOS controller mouse pose. Android HID removal also
resets the previous edge state and DOS mouse pose. Existing deliberate
five-second upward gaze recovery stays in place: do not surprise users
with automatic menus on brief BLE outages. Source change is independent
of unrelated Gumball Armada updates on the same main branch.

DeviceWarningPolicy pure Java source compiled locally against a minimal
equivalent PerformanceEnvironmentSnapshot constant fixture and passed
standalone runtime cases for unknown sensors, low-battery cutoff,
warm/hot battery readings and Android thermal severity. Existing on-remote
JUnit source tests cover warning severity, precedence and labeling.
GitHub source readback checks confirmed all expected HUD/permission/
controller source anchors. No Android Gradle/JUnit execution, APK install,
physical S9 battery thermal study, binocular visibility or controller
disconnect/reconnect device test was run. Status: **draft; hardware gate
open**. Passive notifications do not constitute active thermal protection.



Follow-up source hardening: ControllerManager also clears cached
lastSnapshot and now-invalid controller battery on any transition away
from READY, and getLastSnapshot refuses to expose a pose unless the
current provider is READY. Remote main readback verified. This cannot
substitute for a real disconnect/reconnect phone test.

## 2026-10-16 — Per-game DOS world-screen placement controls (source implementation)

Added pure bounded DosScreenPlacement geometry (0.75–1.20 scale; 2.20–4.20m
distance; +/-0.48m elevation), per-module SharedPreferences, screen placement
rehydration on ordinary DOS launch and Resume, and matched positional/
dimension changes inside the authoritative DosSurfaceRenderer world-screen
matrix. The source remains aspect preserving; enlarged/wide screens move
left when needed to avoid obscuring the right-side DOS options rail.
Fullscreen DOS's existing 70% centered stereo optical fit stays unchanged.
The in-headset DOS quick options rail now has SCREEN POSITION. Entering it
pauses an active DOS session and exits fullscreen if applicable; the
existing DOS content remains visible with 8 live adjustments:
SIZE -/+, NEARER/FARTHER, RAISE/LOWER, RESET POSITION, BACK. The
screen editor is routed through the existing UI ray, selection, Back,
universal Quick Menu, stereo draw and hosted-input suppression paths.
No video/other native content is changed in this slice.

Exact DosScreenPlacement Java source was compiled using local javac and
exercised with a standalone runtime smoke check: independent actions,
safe defaults after invalid floats, bounds after repeated inputs, reset
and invalid index unchanged — passed. JUnit regression source was
committed; JUnit itself and the Android/Gradle build, signature validation,
Galaxy S9 optical placement, pointer interaction and controller-loss
regressions have not run. State is **source integrated, hardware gate open**.

## 2026-10-16 — Gumball Armada objective and cash salvage source slice

Reconciled latest remote `main` and committed `gumball_arcade_objectives.h` with independently verified GCC/Clang/ASan/UBSan bounded mission and salvage tests. Connected three chart choices to Sour Sweep, timed and no-escape Courier Intercept (including its dedicated unarmed, fast, evasive priority courier), and three-pickup-required Salvage Recovery. Actual enemy destruction drops drifting collectible Gumball Cash objects; player must steer into them, and the live GLES2 scene displays the pickups, route types, objective/timer/collection progress and distinct failure results. Extended native test runner and deterministic game test source. Adjusted chart label lengths to prevent button overlap. No new ABI, assets, engine, GitHub Actions or device-side controls. Verified helper C++17 tests locally, but exact integrated native build, Android NDK/APK, dual-eye GameRenderer, pad touch and physical Galaxy S9 evidence are **NOT** verified. This is partial S08 and S09 source work, not finished salvage-inventory or campaign implementation.

## 2026-10-15 — Optional stereo performance pacing HUD and diagnostics (source)

Quick Menu → Settings now contains an actual persisted PERF: ON/OFF control
next to EXT HID and CONTRAST in the last row; off by default. When enabled,
a shared head-locked 512x256 RGBA textured panel displays application callback
FPS, rolling 600-frame avg/P95/P99/max/standard-deviation frame interval,
observed gaps >33/>50 ms, per-eye CPU GL submission P95/P99, battery
temperature and Android OS thermal status. Each eye uses the same texture;
new text is generated at most once per second, not each frame. The ordinary
FPS badge remains present independently; detailed overlay hides while the
Quick Menu is open to keep its hit targets legible. No frame cap, sleep, GPU
query or new renderer has been introduced.

CPU eye submission times now collect in all logging modes. Mode transitions
reset frame/eye sample rings. At most once every 10 seconds the renderer
stores a dated, bounded numeric summary in app-private preferences. Every
diagnostic ZIP embeds this last result as performance.txt even if optional
logs are excluded; the existing minute VR_PERFORMANCE log now contains P99,
jitter and long-gap stats. Unsupported GPU-completion and real display-present
times are prominently NOT MEASURED, never inferred from CPU durations.
Targeted JUnit source regressions were added for frame percentiles, jitter,
gaps, reset, unknown metrics and both-eye formatting.

Source commits present on remote main. Android compilation/JUnit execution,
full APK verification, physical S9 binocular typography, Quick Menu
selection, mode switch, extended session, battery and thermal validation
remain **unverified**. Hardware-level GPU queries, display present timestamps
and asynchronous reprojection counters are deferred, contingent on supported
Android APIs/extensions rather than invented estimates.

## 2026-10-15 — Fullscreen DOS edge-visibility optical fit (source)

User's Galaxy S9 headset testing reports that even the existing 80% fullscreen
DOS viewport leaves the outer game edges difficult to see. Reduced the
independent per-eye fullscreen DOS optical inset to 70% width/height,
maintaining both-eye identity-matrix rendering and the existing
aspect-preserving fit, black background, pointer coordinates, DOS
simulation, Cardboard optics, and global HUD. A nominal 1480x1440 physical
eye renders a 4:3 DOS picture at 1036x777 centered pixels (222px side
margin, >=331px top/bottom margin). Added pure-Java aspect/corner
regressions across several guest ratios and eye shapes. A local Java
smoke test passed for these sizes. Full Android build and actual Galaxy
S9 optical visibility, pointer alignment, 2-eye legibility, controller
interaction and sustained performance remain unverified; no APK claimed.

## 2026-10-15 — VR Home environments: source integration and evidence review\n\nThe home-atmosphere series of `main` commits introduced `HomeAtmosphereGeometry` (sky bands, distant landforms, clouds, sun, wall openings, scenic window layers, woodland/shoreside wildlife and bird triangle meshes), linked rendering/animation in `HomeEnvironmentRenderer` and `VrShellRenderer`, and `HomeAmbientAudio` (original deterministic PCM16 ambient tracks, AudioTrack static loop, Android lifecycle wiring). `HomeAtmosphereGeometryTest` and `scripts/verify-home-atmosphere-assembly.py` provide geometry/audio source tests plus an optional **unminified** phoneTest/debug APK DEX inclusion audit. This pass also corrected an obsolete note about windows being sealed. Remote `main` file SHA/contents were read back; no installed/signed APK, Android runtime, JUnit test execution, audio listening or Galaxy S9 stereo/thermal evidence was obtained. The five documented CC0 field recordings are verified *source candidates*, not Git or APK payloads.\n\nThe first-party procedural sounds and all 3D meshes live in default Android `app/src/main/java`, so normal source builds compile them without third-party asset downloads. Device acceptance and actual external recordings remain separate gates. See `docs/project/HOME_ENVIRONMENT_ATMOSPHERE.md` and acceptance ledger `RV-0112-A`.\n\n## 2026-10-15 — Binocular FPS indicator (source)

Added a lightweight frame-pair FPS meter sampled once by Cardboard `onNewFrame`,
plus a shared top-center per-eye HUD quad rendered after the eye viewport is
restored. Color thresholds: red at 20 or lower, amber 21–29, green 30–59,
bright blue 60 or higher. A half-second measurement window updates the texture
only when the displayed integer changes. Screen output begins at a neutral
unmeasured value and clears after a long suspend; the indicator remains visible
independently of battery HUD preference and across native/DOS/video/home modes.
Standalone `javac` cadence self-tests passed for 20/30/60 FPS and resume.
Android/NDK build, Galaxy S9 optical stereo confirmation, compositor/GPU pacing,
and sustained heat/battery impact remain pending; no signed APK is claimed.

## 2026-10-15 — Home menu/desk clearance adjustment (source)

Raised the three-panel Home menu 0.16 m in source coordinates (0.1296 m after existing 0.81 view contraction), lowered the desk, keys and input legend plane together by 0.06 m, and brought the keyboard and supporting dais 0.10 m toward the viewer. Home menu ray-hit extents now share the rendered panels' contraction; DOS and other panel layouts are untouched. Added angular-clearance and dais/keycap coupling assertions alongside existing 51-key ray regressions. Geometry arithmetic and source transformations checked; full Android/NDK build and real Galaxy S9/Daydream stereo, gaze and controller verification are still pending. No APK released in this slice.

## 2026-10-15 — Gumball Armada arcade combat and weapons source expansion

Reconciled remote main after the initial 19-stage plan. Committed distinct Sour Scout/Interceptor/Bomber/Ace/Fortress behavior, 3-wave encounters, ranged/patterned enemy attacks, nontrivial first victory/loss gates, escape limits, completion cash, mission statistics, brief hit grace, delayed shield regeneration, starfield motion, procedural role silhouettes and a more informative HUD. Added three actually different purchasable/equipable weapons (Pea Repeater rapid, Rock Cannon heavy, Mint Spread three-shot) and versioned weapon ownership in the same atomic host campaign slot: version-2 binary payload with checksum-verified legacy version-1 migration. Actual sound cue requests are emitted only on fired shots and report shield as well as hull damage. Removed the false "Candy King rescued" UI claim at four generals until full story/finale content exists. Updated deterministic tests to exercise starter victory, escape-fail, mandatory ace, multiple weapons and migration. Locally equivalent C++17 test source passed GCC and Clang including ASan/UBSan; editor/toolchain here has no Android NDK/Gradle/device access, so exact remote-tree compilation, APK packaging, GLES2 render on phone and S9 controller/comfort proof remain unverified. This is **Development-only source advancement**, NOT device-accepted playable release. No art textures, recorded voice assets, modular block construction, stores beyond current upgrade/shop, semi-open galaxy or authored full campaign were produced.

## 2026-10-15 — Gumball Armada initial source-integrated native game

Original concept recorded in docs/project/GUMBALL_ARMADA.md. Added deterministic 4096-address transit kernel, combat waves, projectile/ship controls, shield and hull loss, damage on enemy escapes, combo cash, shop upgrades, fortress boss flags and checksum campaign save. Added low-cost GLES2 chart/flight/result module, native host allowlist/Android.mk, per-title Development-only admission and specific Daydream touchpad routing through the touchpad-capable profile. Host C++17 kernel equivalent passed local Clang ASan/UBSan checks. The exact remote-tree test suite, native-doc sync, Android/NDK build, APK verification and physical Galaxy S9/Daydream stereo/input test have NOT run. The voiced announcer remains visual text only. Do not promote to device accepted or call released.

## 2026-10-15 — Breakwater pinned-movement and SHORE timing repair (source)

The previous pinned-infantry mechanic blocked firing but still advanced
the affected soldier's x/z coordinates, including during retreat from
a freshly destroyed wall. The same shared readiness ETA incorrectly
used the maximum of remaining suppression and travel time, although
the corrected movement behavior must perform them consecutively.
Repaired `AdvanceInfantry` to consume suppression time first, then
spend any remaining fraction of the physics step on real travel; pinned
soldiers stay physically targetable and stationary without freezing
the overall combat clock. `InfantrySecondsToReady` now adds remaining
suppression to the standard lateral/forward movement ETA. All warning,
volley, sprite and targeting consumers use these authoritative helpers.

Extended native regressions to verify pinned no-movement, expiration
mid-step, additive arrival ETA, equivalent 0.05s versus split larger
steps, and a seeded wall destruction where the resulting exposed-lane
movement genuinely waits for pin expiration. No sprite additions, other
game rules, new runtime input or persistence fields. Preceding release
`phone-test-252-1` at commit `de5cc1f7` completed native tests,
Android/NDK build, APK verification and publication; this new slice
requires fresh CI before claiming those gates again. Physical Galaxy
S9/Daydream scene and input acceptance remains pending.

## 2026-10-15 — Breakwater occupied-cover suppression and sprite state (source)

Built a source-level player-initiated suppression mechanic into the
existing authoritative barricade damage path. A live wall hit pins only
an assigned rifleman actually close to that cover in x/z, using the
same physical width as projectile obstruction. The finite 1.20-second
counter disables the soldier's contribution to live volleys and alters
the shared SHORE arrival estimate; an additional shot refreshes it.
The ordinary player shot still costs ammunition and damages the wall;
there are no free infantry kills or phantom effects. Destruction still
reroutes affected soldiers on the exact hit substep, including pinned
soldiers. All game state advances once per update and is read by both
eyes. The same original 128-KiB atlas now contains a distinct lowered-
rifle defensive silhouette in cell 30 (31st used of 32); no new draw,
GLES resource, soldier hit shape or save format is needed.

Added focused helper and actual seeded Iron Quay shot integration
regressions; updated prior atlas count and vacant-cell assertions. The
previous main-branch phone-test #38809370812 successfully built/verified
its APK, but that run predates this change. This slice needs its own
native-test and Android NDK evidence and still requires physical
Galaxy S9 headset acceptance. Requested verification via the existing
signed phone-test trigger, not a newly created workflow.

## 2026-10-15 — Phone-test updater versionCode mismatch (source repair)

Confirmed against published `phone-test-248-1`: release notes declare signed APK Android versionCode 214260770, whereas the installed verifier derived 248001 from the run/attempt tag. Replaced the stale run-number equality check with strict single-value Android versionCode extraction from the GitHub release's existing published notes; retain SHA-256, package-name, signer and newer-version checks. Removed obsolete versionCode derivation and added positive/negative source regression tests. Existing installed packages with the old check need a one-time in-place manual APK installation from the authoritative GitHub release; uninstall is not required. A signed APK release is requested using the established phone-test trigger; CI and physical-device update validation remain pending until observed.

## 2026-10-15 — Breakwater nearby-cover relocation and synchronous destruction orders (source)

Extended the existing landing-party AI rather than adding another
behavior system. Riflemen whose assigned barricade is destroyed now
reoccupy the nearest live Blackcap barrier if it is within 1.90 world
units of both their current position and the former barricade. They retain their original fallback
lane, physically cross to the new station, and cannot participate in
salvos until the authoritative lateral movement is complete. If no
nearby structure survives (including Iron Quay's spaced defenses),
they return to the exposed lane as before. `FireAtCover` refreshes
covered riflemen's orders synchronously on destruction, eliminating
a one-frame stale claim on nonexistent cover. The existing incoming
threat predictor and actual combat update use the same helper.

Scoped C++ regression source now exercises false-adjacency
Iron Quay approaches, multiple successive Blackcap wall losses, no teleport, delayed readiness, final open-lane
recovery and synchronous Iron Quay orders on the actual damaging
shot. This commit does not change player weapons, per-soldier hit
spheres, stereo drawing, existing atlas/GL, controls, shop persistence
or enemy counts. Native suite execution, Android/NDK build, signed APK
publication and physical S9/Daydream acceptance remain unverified
in this connector-only development run.

## 2026-10-15 — Breakwater landing-craft cover AI and regroup (source)

Extended the actual campaign's already destructible shoreline cover
into a tactical infantry destination. Riflemen arriving from landing
craft at Iron Quay or Blackcap Island now choose the closest intact
barrier within a bounded radius, move laterally/forward behind its
real ballistic obstruction, and use that station for firing readiness
and the incoming SHORE countdown. Flankers, rear support gunners and
rowboat infantry retain their preceding behavior. Destroying the
assigned barricade removes its protected station, so the soldier
advances to its original open firing lane instead of teleporting or
remaining behind nonexistent cover. Read-only threat prediction
immediately recognizes the loss of a wall before the next tick.
Only transient battle Infantry fields and shared deterministic
movement helpers changed. The focused C++17 `-Werror` cover AI
exercise initially exposed a missing lateral-regroup command after
wall destruction; adding an explicit regrouping flag and clearing it
only on lane arrival fixed the root cause. The rerun passed; the 80-byte shop save, hit spheres,
player weapon behavior, shaders, atlas and controls are preserved.

Added native regression source for empty Shingle Bay, real Iron Quay
barrier selection, lateral movement, readiness/ETA, wall loss/fallback,
invalid indices and a seeded actual landing-craft arrival followed
by weapon-driven destruction of that same barrier. Full integrated
native C++ suite, NDK APK compile, stereo and physical S9 test remain
unverified; no APK was released in this slice.

## 2026-10-15 — Breakwater ballistic-cover obstacle implementation (source)

Implemented battle-owned destructible beach barricades at Iron Quay
and Blackcap Island; Shingle Bay's initial rowboat introduction has
no obstacles. A shared cover geometry/physics source provides the
same x/z/height/degradation parameters to the rendered low-poly
box walls and a continuous parabolic projectile obstruction test,
including top-face entry after the front face. `CombatTarget`
compares enemy sphere and cover intersections by travel time. A
barrier intercepts player gunfire, consumes normal magazine rounds,
obeys weapon cadence, loses actual gun damage, shrinks with damage,
and disappears when HP reaches zero. The existing single target
status readout shows `COVER N/M`; existing impact effects show
material-dependent hits. Missile and SAM aircraft ghost locks are
unmodified. Up to four cover states are transient Campaign members
and restore at BeginWave without changing saves, infantry damage,
enemy hitboxes, controls, stereo draws or textures.

Native regression source now covers clear Shingle Bay, populated
later locations, ballistic near/top hits and misses, fixed cover
render volume, cooldown and full destructibility/reload. Isolated
trajectory arithmetic checked; full repo C++ suite, NDK/APK
compile and physical Galaxy S9 headset proof still pending.
No APK publication was performed in this development slice.

## 2026-10-15 — Breakwater per-soldier firing poses (source)

Extended the original 128-KiB code-authored sprite atlas to use
30/32 cells: five new deployed and confirmed-volley firing poses for
riflemen, flankers and support gunners. The visible original generic
3D muzzle box is removed. Instead, the live campaign's real infantry
damage event carries a 60-bit bitmask of exactly which soldiers were
ready and participated in that 0.05-second simulation substep.
The module uses the existing 0.15-second flash interval to display
the appropriate firing tile only for those still-active shooters,
rather than marking every soldier ready at the end of an input frame.
This directly repairs the multi-substep false-shooter risk and keeps
the art tied to actual hits. The mission start, restart, pause and
focus-loss paths clear pose memory. The existing damage spark at the
parapet remains and the entire texture is still uploaded only once
per GL context. Enemy targets, gameplay damage, controls and
serialized 80-byte shop save remain unchanged.

Native regression source includes mask/shot-count consistency,
tactic-specific ready/firing selection and late-arrival guards,
distinct sprite pixels, alpha/UV bounds and the unchanged atlas size.
Full Android NDK build, runtime stereo appearance, controller
acceptance and Galaxy S9 performance evidence remain outstanding.
No signed APK was released in this slice.

Warning: truncated output (original token count: 32890)
Total output lines: 1697

## 2026-10-15 — Classic Chess rules/search and board CPU isolation

Starting authoritative main: `30248bc387939bca53dbb636352732512835c3aa`.
Implemented prospective repetition/50-move claims and losing CPU claims,
all-promotion legal search, horizon stalemate, hypothetical move counters,
iterative alpha-beta with selectable 1,500/6,000/12,000-node budgets, and
one snapshot CPU worker for Chess/Checkers/Go. Compact AI controls are wired.
Native ABI, host archive allowlist and Home recovery architecture unchanged.
Also replaces an actual NUL source character in the shader diagnostic's
terminator with the equivalent escaped C++ literal.

Strict C++17 deterministic classic suite passes, including complete knight
cycles, all promotion choices, budget caps and worker isolation. Native ABI
contract passes. Native documentation guard fails on a pre-existing Test
Chamber direct CompileShader anchor despite its indirect use via BuildProgram;
no tests or guards were loosened. All seven module profiles pass strict host syntax/type checking against
unmodified Khronos GLES2 headers. Local Android toolchain and headset
are unavailable. Signed APK verification must use the existing workflow.

Reconciled release evidence: runs 38712661653 and 38713685050 succeeded and
published phone-test-219-1 / phone-test-221-1 for 1e74564 / da1adde. Latest
published release at inspection was phone-test-236-1 for 25f7f31, versionCode
214251043, permanent signer 464dc2d100c3bb14deac1da680d29418cc22e60e1857852cb54541f7d7787f7c.
Run 38787358790 for starting main succeeded only at its gate; build-and-release
was skipped. It is not Android compilation or release proof for 30248bc.

Remaining: full dead-position adjudication, search repetition evaluation,
Go independent disputed-dead-stone settlement and stronger strategy, Checkers
configurable difficulty, genuine two-human Pong, full arcade/endgame audit,
and physical S9 control/stereo/latency/thermal acceptance. This unit does not
claim all classics complete. Existing authorized signed workflow is requested
through its established phone-test-trigger marker, with no new workflow.

## 2026-10-15 — Breakwater deterministic landing-party tactics (source)

Advanced landing craft from a uniform straight-line troop attack to
simulated rifle, left flank, right flank and rear support roles,
assigned from the real craft passenger manifest. Flankers move
laterally and forward to a specific firing lane, support gunners stop
behind the leading firing line and contribute half the normal hull
damage, and riflemen still use the existing direct approach. The
authoritative shooter eligibility, volley damage and SHORE threat ETA
share one set of movement/readiness helpers, maintaining the original
four-second cadence and clear-on-no-ready-shooter behavior.
Initial one-passenger rowboats keep their original movement and ETA.

Reused the procedural 128-KiB RGBA sheet for a distinct support gunner
sprite (25/32 cells occupied) with no new texture or draw pass;
flankers reuse the walking infantry frames and hitboxes follow their
simulation-owned x/z coordinates. No checkpoint size or host bindings
changed. Regression source covers tactical roles, lateral and firing
line movement, per-role damage, invalid inputs, sprite identity and
a real seeded landing-craft disembarkation. A focused extracted
C++17 -Wall -Wextra -Wpedantic -Werror movement/prediction fixture
passed locally. Full repo-native suite, Android/NDK compilation,
S9 stereo and performance acceptance are still unverified; no
APK was created or released.

## 2026-10-15 — Breakwater confirmed-kill wreck debris (source)

Implemented a fixed eight-slot WreckEffects visual pool for grounded,
deterministic 3D destruction fragments. Player gunfire, SAM, artillery,
airstrike, and simulation-owned support turret kills call the same
simulation before/after active/HP transition detector; landing,
offscreen escape, boat ramming the battery, unconfirmed hit sparks and
nonlethal shots are excluded. Each qualifying enemy leaves four
metal shard pairs plus a short smoke wedge (up to nine triangles) at
its original death coordinates for 1.8 simulation seconds, sinking or
falling without modifying enemy HP, active state, physics, target
selection, save schema, controls, textures, shaders or draw calls.
A saturated pool drops surplus decoration without evicting live wrecks.
The existing ImpactEffects flashes remain in place. Native test source
asserts death transitions, finite geometry, deterministic triangle
budget, pause/expiry behavior, saturation, reuse and reset.
No NDK or Android build or physical headset visual/thermal proof was
completed; no APK was created in this slice.

## 2026-10-15 — Breakwater exact-ray boat/infantry target feedback (source)

Added a surface/infantry targeting presentation that consumes the exact
`CombatTarget` slot already used by firing, without touching hit spheres,
combat eligibility, damage, persistence or host controls. Selected
rowboats/landers/gunboats now show world-space green aiming corner
brackets and a compact real-hull-HP strip; selected individual
shore soldiers have tighter brackets. The target HUD shares the
existing aircraft status region instead of introducing another tab
or permanent overlay. The new small pure header rejects malformed,
inactive/aircraft/noncombat targets and treats soldier vulnerability
according to active weapon capability. Special SAM-armed mode cannot
advertise surface-target locks. All target-state reset/focus cases
remain deterministic for both stereo eyes.

Centralized original spawn HP values (20/85/125/100) in
`EnemyStartingHp` so simulation and reticle cannot drift. Target
regression source covers correct maxima, fractional display, invalid
positions, ineligible weapon/soldier combinations and phase guards.
Android/NDK compilation, real headset marker legibility/alignment,
and interactive test proof remain unverified; no new APK was released.

## 2026-10-15 — Breakwater typed weapon audio events (source, device pending)

Implemented five original, differentiated synthesized weapon reports for
Machine, Heavy, Flak, Missile and Cannon rather than reusing only the same
machine-gun waveform. An optional append-only ABI-v1 host callback
`request_sound(cue_id)` transports successful shots from Breakwater into
a bounded ordered packet (maximum eight sound cues per native update),
drained by a single no-allocation JNI `long`. The shell dispatches to
reusable preloaded Android AudioTracks; older hosts still receive the
original generic `WEAPON_FIRE`. Explicit tests cover ABI prefix
compatibility, invalid cue IDs, preserving repeated events, queue
overflow and pause clearing, plus deterministic distinct Java PCM
reports. No Android APK compile, Galaxy S9 playback/latency or recorded
third-party SFX integration was completed in this source slice; the
CC0 intake register remains the authority for eventual samples.

## 2026-10-15 — Breakwater source README linked in project management (documentation only)

Created `docs/project/BREAKWATER_SOUND_SOURCES.md` as the canonical
README-style project-management source register, linked from the repository
root README, the Breakwater gameplay plan and the RV-0640 backlog. Recorded
12 exact original sound-source pages and their stated CC0 licenses,
source authors, P0/P1/P2 target uses, item-level asset-intake fields
and statuses. Kenney collections, the original Free Firearm Sound Library,
OpenGameArt CC0 bangs/explosions/wave/engine files and the revised
qubodup RTS pack were checked against their public source pages.
The Tiny Naval Battle set is marked **HOLD** rather than generically
approved, because its public discussion documents disputed sound
provenance and earlier substitutions. Sonniss GDC remains excluded
from the raw open-source asset bank under its 2026 redistribution EULA.
No external sound files downloaded, credited as acquired, imported,
packaged or hooked up; the five host procedural SFX still provide
actual in-game audio. Android NDK/device sound acceptance unchanged.

## 2026-10-15 — Breakwater recorded-sound queue and CC0 intake (plan only)

Audited the actual shell-owned audio implementation: NativeCombatWaveform
currently synthesizes and NativeCombatSound preloads five short PCM16
cues (shared gun report, reload, ready, artillery, airstrike). The native
ABI v1 request_feedback path exposes only a limited bitmask, so it
cannot yet represent five distinct weapons or every gunboat/infantry/
aircraft and collision event as separate audio without additional
backward-compatible routing. Prioritized recorded SFX production from
verified CC0 landing pages (Kenney Impact Sounds, RPG Audio, Interface
Sounds; qubodup's CC0 RTS War Unit pack) and distinguished the Sonniss
finished-game-use license from publicly redistributable sound samples.
Recorded a staged P0/P1/P2 intake and source-proof/attribution/hash,
codec, voice, timing, pause and S9 verification contract in the existing
Breakwater spec and RV-0640 backlog. **No SFX files downloaded,
redistributed, mixed, licensed individually, integrated, or released
in this planning slice.**

## 2026-10-15 — Breakwater state-driven enemy sprite variants (source)

Advanced the existing 16-cell 128x128 procedural atlas into a single
24-sprite 128x256 (128 KiB) texture with eight additional unused slots.
The new variants are rowboat oars (derived from true hull progress),
half-lowered and fully open landing craft ramps (authoritative beach
distance), a gunboat salvo flash (existing attack_timer firing window),
and left/right aircraft-bank silhouettes for both bomber and strafer
(simulation-owned bank angles). Replaced the generic enemy sprite
selection with a pure function; no per-eye animation counters, new
target colliders, combat changes, extra draw pass or asset downloads.
Removed the duplicate 3D gunboat flash in favor of the same timing
inside the sprite. Added native regression coverage for variant
pixel masks/hashes, UV bounds, state transitions and atlas budget.
Full native/Android NDK compile, real S9 appearance and runtime FPS
remain unverified; no APK compiled or published.

## 2026-10-15 — Breakwater full-circle sky and location atmosphere (source)

Replaced the flat, forward-facing sky strips with a 16-sector, seven-band
vertex-color panorama at 25.6 world units, beyond the existing sea
geometry. Added 8–12 cloud cutout triangles per arc, a sun/moon,
twenty-four night stars, and Shingle/Iron Quay/Blackcap atmospheric
variation with distant industrial smoke. The deterministic world-space
sky is generated once per changed scene and submitted with the existing
untextured mesh. No separate texture, shader, draw, atlas growth,
headset-bound object, gameplay state, or collision logic. Isolated
C++17 -Wall -Wextra -Wpedantic -Werror regression fixture passed all six
location/day/night permutations with 270–312 triangles, full 360-degree
coverage, bounded finite vertices and deterministic reuse. Full native
test integration, Android NDK compile, phone clipping and stereo
legibility remain outstanding; no APK was built or released.

## 2026-10-15 — Breakwater compact combat and shop support icons (source)

Extended the existing 128x128 sprite atlas to all sixteen cells without
changing its 64 KiB texture footprint or GL path: artillery targeting,
airstrike silhouette, SAM twin missile mount, and repair wrench. Added
the first three to the existing combat-action HUD positions, and
reused each applicable icon on the matching shop or armory purchase
control, with repair in the normal upgrade shop. Text labels and
values remain legible and action rectangles unchanged. Mapping remains
game-private, with Count returned for all other shop cells instead
of creating inert new controls. Added deterministic C++ regression
assertions for nonempty alpha masks, distinct artwork, bounded
per-cell UVs, shop mapping and invalid slot cases. Full integrated
native test, Android NDK compile, and physical S9 stereo readability
and performance gates are still unverified.

## 2026-10-15 — Breakwater 2.5D mounted weapon artwork (source)

Expanded the previous 7-sprite 128x64 enemy atlas to 12-sprite 128x128
(64 KiB) with original compact machine gun, heavy gun, flak, box launcher
and direct-fire cannon weapon silhouettes. The currently selected campaign
weapon controls one 2.5D foreground gun-housing card, layered over the
fixed mount/pedestal and in front of the existing genuinely hand-aimed
barrel triangles. All five HUD selection panels reuse the same equipment
sprite IDs, existing atlas upload and one shared textured batch per eye;
no HUD tabs, second texture, new GL draw call, ballistics or ABI changes.
C++ regression assertions were added for all weapon mappings, distinct
sprite pixel coverage, UV cell boundaries and invalid input. No Android
NDK compile or Galaxy S9 stereo/comfort/performance evidence was available
from this run; those gates remain explicitly open.

## 2026-10-14 — Breakwater textured enemy sprite architecture (source)

Started the approved sprite-forward art direction with a game-private
GLES2 RGBA atlas (128x64; seven 32x32 cells) and six-vertex cards for
all live infantry/boats/aircraft. Silhouettes use generic, original
turn-of-the-millennium Western military design cues: helmet/vest/rifle,
rowboat, ramped troop carrier, patrol boat, strafer and heavier bomber.
The existing world geometry and campaign hit volumes remain unchanged,
and the single world-space sprite mesh is reused between stereo eyes.
One texture/one additional batched draw per eye, created and destroyed with
the GL context, nearest-neighbor hard-alpha discard. No external art
downloads, imagery claims, or copyrighted model sources. Isolated host
C++17 atlas/billboard fixture passed -Wall -Wextra -Wpedantic -Werror;
full native/NDK build, Galaxy S9 rendering and thermal tests are open.

## 2026-10-14 — Breakwater suspends combat during native pointer loss (source)

The universal Quick Menu sends native modules update frames with POINTER_NONE.
Breakwater previously advanced waves and incoming attacks during those frames
even though the player could not target or fire. Added a game-private
PointerFocusGate and a focused early-out after native input sanitization:
without a usable controller ray, no Breakwater simulation or combat input
advances, while the native shell and rendering lifecycle remain unchanged.
Both game buttons require observed release after focus returns; the same
release policy applies to Android module pause. An isolated C++17
-Wall/-Wextra/-Wpedantic/-Werror focus regression passed, covering retained
buttons, loss and return, independent release and lifecycle pause.
Integrated full native test/NDK build and Galaxy S9 headset/menu testing
remain outstanding; no shared ABI, shell optics, DOS, other games or
battery HUD changes.

## 2026-10-14 — Breakwater restart invalidates old persisted campaign (source)

Inspected native Breakwater's defeat/victory restart and ABI-v1 save callbacks.
The in-memory reset previously left `breakwater-v1.bin` holding the previous
shop checkpoint, which could resume on a subsequent app launch before a new
difficulty had been selected. The native host already accepts and atomically
renames a zero-byte save payload. Added a game-private checkpoint helper:
on explicit restart replace the old slot with an empty one, treat a successful
zero-length read as no active save, and preserve existing normal 80-byte
v1/v2 campaign checkpoint handling. A failed write logs a warning and triggers
failure feedback without blocking gameplay. Tested success, rejected host
services, read-state policy and failed writes in an isolated C++17 -Werror
fixture. Integrated full native/NDK test and signed APK build, device
restart/re-entry and save durability remain unverified.

## 2026-10-13 — White room brought closer to screens; DOS fullscreen audited

Confirmed the current DOS fullscreen rendering uses a complete per-eye viewport, identity matrix rather than a 3D plane, and excludes world room rendering; DOS Back exits fullscreen before opening the in-room DOS options. An explicitly opened universal Quick Menu may remain accessible for safe headset recovery; it is not the DOS options rail. Adjusted only the white room rear backdrop depth transformation from 0.52 to 0.24 (rear wall approximately z=-4.1 instead of -4.8, screens remain near -3). Room furniture, UI panel placement, screen geometry, controller targets, other homerooms, tracked headset optics and power display untouched. Needs signed APK and physical headset acceptance.

## 2026-10-13 — Isolate Daydream inferred gestures from Steam/HID providers

Constrained the new click/double/hold and high-acceleration gesture recognizer in VrInputRouter to snapshots whose provider identifies as Daydream. Non-Daydream snapshots reset held semantic-gesture state, avoiding accidental joystick13–15 controls from Steam or other controllers. Existing raw SELECT, pointer pose, touch and platform Menu/Home routing remains unchanged. Source gate and documentation updated together; #165 release does not include this gate, so next signed source release must include it.

## 2026-10-13 — Finish normalized signed-roll and extreme-look inputs

Added HEAD_ROLL_POSITIVE/NEGATIVE semantic pulses for Cardboard Euler roll beyond ±0.29 radians, rearming below 0.17, with signed naming until Galaxy S9 verifies direction. The existing extreme-up/down and sharp yaw events now pulse BindingInput IDs as well as showing in the ghost overlay; no default game binds these safety-adjacent gestures. Activity still limits sustained head-up axis guest movement to bundled Doom only. Hardened long-press recognition against dropped intermediate BLE packets. No changes to headset pose matrices, controller geometry, power HUD, ghost overlay position or automatic Menu behavior. Android and physical-device validation pending.

## 2026-10-13 — Daydream control index, gesture outputs, ghost overlay and charge HUD placement

Read reference ControllerSnapshot and VrInputRouter capabilities rather than inventing unavailable sensors. Added a bounded recognizer for click tap/double/hold and acceleration shake; routed recognized events through BindingInput normalized guest input callbacks. Native profiles add opt-in semantic joystick buttons 13/14/15 while keeping select, physical joystick and shell Home/Menu behavior. Head extreme and sharp turn events are diagnostic-only. Added a standalone per-eye ghost-grey, six-line middle-left control feed on a separately allocated translucent GLES texture, updated for new events/slow fade ticks rather than constantly. Requested battery HUD relocation is a pure NDC translation of both original arcs/labels, +20% further down and +20% inward; scale/shape and reveal are unchanged. Added tests for position and native action IDs. Physical Daydream false positive and readability checks outstanding.

## 2026-10-13 — Complete DOS fullscreen/options mutual exclusion

The universal Quick Menu -> Bindings route was the remaining transition which could show the DOS configuration pane over an active full-eye guest. This path now sets the DOS renderer back to windowed mode before entering bindings, consistent with physical Back's DOS Options behavior. Only these three authoritative source/docs files changed; immersive binocular viewport math, headset pose, game keyboard mapping, power bar and other UI are untouched. Verify through the signed phone-test APK and S9 reference run.

## 2026-10-13 — User-directed immersive DOS eye fill, closer White Room, and Doom pitch/deadzone

Implemented three behavior corrections as one focused change: fullscreen DOS no longer draws the VR room, covers both complete raw eye viewports using identity NDC instead of preserving aspect margins, and never overlays windowed DOS options; Back leaves fullscreen before presenting options, while selecting fullscreen in DOS bindings/tuning resumes the guest automatically. White Room rear walls/ceiling/floor and wall art move approximately 1.2m closer to the VR screens using a one-time rear-depth compression, retaining identical raycast and display geometry and preserving foreground props and the other two environments. For bundled Doom, held head pitch uses the view forward-Y component to produce guest Up/Forward or Down/Backward keyboard signals (and matching menu navigation) above a 0.21 enter threshold, with 0.147 release hysteresis. Existing left/right mouse yaw remains unchanged. This does not add vertical freelook to the original DOS engine. Added JUnit checks for Doom direction, hold, hysteresis, simultaneous pad/head release, and White Room geometry proximity. No headset view transforms, controller calibration, global power HUD, or unrelated menus touched. Galaxy S9/fullscreen proof still pending.

## 2026-10-13 — Native launch failure hints prioritize shader details

Followed up the six-classic shader diagnostic work by surfacing the native host's `detail=` portion first in the existing headset Home/native shelf footer (which truncates long text). The original complete error is still written to the diagnostic incident for accurate troubleshooting. Successful launch, shader GLSL, module ABI, controller, headset view and charge overlay are unchanged. Signed APK/device acceptance pending.

## 2026-10-13 — Classic-game shader driver diagnostics

Signed Phone Test #160 succeeded, including direct ELF verification of all 24 host/module objects and their exported native launch symbols; handset GLES2 launch remains unconfirmed. Targeted the final blind spot that `ReverieNativeBuildProgram` deletes failed shaders/programs without preserving the Adreno/compiler/linker info log, so a real shader compile failure could still appear as `guest_GL=0x0`. Added optional bounded diagnostics to the existing shared shader builder while retaining the original helper signatures. All six classic games now request the error buffer and emit failures via their existing ABI-v1 log callback; the JNI host retains that bounded guest message only for a failed GL creation callback and appends it to the module/GL code in the existing VR failure notice/diagnostics. Normal successful rendering, gameplay, headset matrices, HUD, and input are unchanged. Android release build and Galaxy S9 test pending.

## 2026-10-13 — APK-native loadability and symbol verification

After signing Phone Test #158, expanded the existing phone-test verification from checking named module `.so` archive entries to checking actual Android ELF module images. The new dependency-free Python helper cross-checks every native host allowlist entry against the Android.mk build target, validates 32/64-bit ARM ELF class and machine types, requires the ABI-v1 C-exported `reverie_native_module_entry_v1` symbol from every module and required JNI exports from the host, and rejects missing private `DT_NEEDED` dependencies within the APK. There are currently 11 native modules across two ABIs plus the native host, so 24 ELF objects are inspected. No module logic, VR headset transforms or battery overlays changed. The added failure gate is static; GLES creation/playability acceptance requires reference Galaxy S9 device proof.

## 2026-10-13 — Native guest GL *creation* isolation joined to render isolation

Phone Test #158 is signed and published (source a6971581deba1bd1864d8e122fe16c312e16900a); all 11 native shared libraries are present for each supported ABI, and the VR failure notice is packaged. Audited the native JNI host's lifecycle and identified that shared GL error ownership was only isolated before `render_eye`, while Test Chamber and several games inspect GL errors during their earlier `on_gl_context_created` callback. Added a bounded pre-guest error guard to both entry points using the existing warning-once discipline, and module-specific GL creation failure diagnostics. Guest errors still fail normally: no ignore, retry or no-op. GL host code and normative documents updated together. Signed build and actual Galaxy S9 execution still required for this new correction; no headset camera/charge-HUD/input changes.

## 2026-10-13 — Native launch failure made visible in the headset

After successful signed phone-test #157, a remaining defect was identified in failure reporting: failed JNI create, module GL initialization or per-eye render returned to Home without any in-headset explanation. The native shelf/Home now shows a bounded module identifier and actual JNI runtime error; the message survives the failed module's normal shutdown and clears after a successful native launch. Errors are still logged and terminate the failed module: no stubs, bypasses, retries, new controls, camera/UI layout changes or different Back behavior. Existing signed build/device testing remains the acceptance gate.

## 2026-10-13 — Remove shell-generated GL scissor error at native-game launch

Focused correction in `VrShellRenderer.onDrawEye`: replace `glGetIntegerv(GL_SCISSOR_TEST)` with `glIsEnabled(GL_SCISSOR_TEST)`, the supported GLES2 enable-state query. The prior query could contaminate a native game's own `glGetError` on first eye and produce the observed immediate Home return. Existing original scissor state restoration and viewport/scissor rectangles remain the same; no headset/view, input, power HUD or geometry change. Native GL host boundary remains diagnostic defense. Signed APK build and Galaxy S9 runtime test pending.

## 2026-10-13 — Native games / classic launch path and blue headset-origin ray audit (device proof pending)

Audited 11 registered native modules (Test Chamber; Red Ledger; Breakwater; Lantern Desk; Forward Detachment; Pong, Snake, Chutes and Ladders, Checkers, Go, Chess) against Android.mk library names. Previous release verification explicitly checked only Test Chamber/Red Ledger and did not prove the nine other native libraries were packaged. Extended the **existing** signed phone-test verification with exact paths for the nine additional modules under both arm64-v8a and armeabi-v7a; no new build workflow. Native render startup remains fail-closed; to eliminate cross-renderer error contamination, JNI consumes/logs prior shell GL errors at the module boundary before invoking each module's render callback, without clearing errors originating from the guest; failed callbacks now report module/eye identity. Gaze fallback no longer enables the headset-origin pointer beam when controller pose is unavailable, while actual controller rays, shell gaze hit-testing and recovery remain intact. Galaxy S9 launch/draw/playability and headset visual check still required; source and APK tests alone cannot prove runtime success.

## 2026-10-13 — User DOS/Quick Menu corrections: pointer polarity, real fullscreen, explicit close, no implicit recovery popup

Four narrowly scoped behavior repairs: (1) reverse X and Y *guest mouse* scale only on the direct DOS headset-view mouse profile to correct reported inverted pointer navigation; preserve Cardboard head pose and other input profiles; (2) change DOS fullscreen from a slightly larger offset 3D quad inside a 73.8% inset eye to a full Cardboard eye-viewport image with exact DOS-aspect fitting, no side-console draw or invisible clickable option rail; (3) append an explicit **CLOSE MENU** to the existing universal Quick Menu without replacing EXIT PHONE or HOME; (4) eliminate automatic Quick Menu opening triggered by controller availability dropouts during hosted play. Five-second upward-gaze recovery continues to work only deliberately with no usable controller and requires looking down to re-arm. Kept power HUD, battery offsets, headset view matrices and controller calibration untouched. Regression source for mouse sign and full-eye sizing; Android build and S9 confirmation pending.

## 2026-10-13 — User-requested battery power bars shifted 10% lower (source, device proof pending)

Moved both phone and controller battery arcs together by exactly one-tenth of each full Cardboard eye's height (vertical clip-space offset -0.20). The shift is applied only to the existing small HUD quad's normalized display vertices, after its established 0.30 size scaling; no arc radius, label location within the artwork, percentage size, charge value, adaptive look-up reveal, headset/view matrices or controller transforms changed. Added an invariant test for the 10% shift and unchanged quad height. Validate physical lens visibility and comfort on the S9 before declaring device acceptance.

## 2026-10-13 — DOS Daydream directional navigation in dedicated mouse modes (source committed, handset pending)

Repaired missing Daydream touchpad keyboard/RetroPad navigation in `dos-head-mouse` and `dos-controller-mouse` while keeping their exclusive orientation-driven guest-mouse sources and Select click. The shared mapping emits four arrow keys with 0.35 axis thresholds plus DOSBox Pure RetroPad buttons 4–7; release neutralizes the inputs. The `dos-touchpad-mouse` profile remains pure swipe-to-mouse and must not emit simultaneous arrow events. Existing DOS standard, FPS, DOOM, HUD, headset orientation and controller pose transforms remain untouched. Added targeted source regression tests. The authoritative GitHub source is committed; Android build and Galaxy S9 device testing have not been demonstrated.

## 2026-10-13 — DOS UI focus releases already-held guest actions (source; Galaxy S9 pending)

Repaired DOS guest-focus handoff rather than adding a menu feature. Previously `isHostedInputSuppressed` rejected new controller events whenever a DOS options button was hovered or Quick Menu was open, but guest buttons pressed before that transition could remain held, and the new retained quick-tap pulses could leak into the resumed game. The renderer now invokes the existing activity's binding-release path through a narrow new `onDosGuestInputFocusLost` host callback when DOS first enters a shell UI target or opens Quick Menu, including gaze-recovery menu opening. Activity releases held and queued key/mouse/joystick input and resets the controller-relative pointer baseline. Regular DOS overlay pause reuses the same function; hovering a button does not pause emulation. No orientation, HUD, renderer geometry, or native ABI changes. Source commit/read-back can be verified; Android build, DOSBox runtime, S9 physical input and return-to-play acceptance remain outstanding.

## 2026-10-13 — DOS/native quick-tap and slow-pointer input reliability (source; hardware gate pending)

Traced a concrete dropped-input failure: a short Select press and release (including the `VrInputRouter.submitAction` pulse path) could be committed to `VirtualInputBus` entirely between DOS/native worker polls, leaving no press in either snapshot. The bus now latches an unseen rising edge for exactly the next capture on virtual keyboard, mouse and joystick buttons. A true hold remains continuously down; profile change/Quick Menu/recovery `releaseAll` clears pending pulses so no activation occurs after guest input resumes. Added focused tests for a quick tap, hold/release, and recovery clearing. DOS mouse now accumulates subpixel head/controller/touchpad motion and sends its actual integral motion to both the libretro relative mouse and the visual/absolute pointer instead of rounding tiny movements permanently to zero. No new menus, standalone validators, external software, headset quaternion correction or charge-HUD geometry were introduced. Source-only: build and S9 acceptance remain pending.

## 2026-10-13 — DOS relative/absolute mouse bridge and visible cursor repair (source; device gate pending)

Traced the previous cursor failure to two divergent libretro inputs: the guest received head/controller/touchpad movement on RETRO_DEVICE_MOUSE X/Y, but RETRO_DEVICE_POINTER X/Y remained at the VirtualInputBus default 0.5, 0.5 without physical absolute HID motion; the existing onscreen crosshair was separately glued to headset gaze even when mouse control came from a controller or touchpad. DosNativeRuntime now integrates the exact rounded, bounded relative motion it submits to the native bridge into normalized pointer coordinates (640x480 virtual pointer units) while giving explicit absolute HID X/Y priority. The same coordinate is sent to RETRO_DEVICE_POINTER, exposed read-only from the DOS session and drawn as the native video texture's clearly visible cursor overlay. Input selection, clicking, shell recovery and pause lifecycle are preserved. This does not claim access to an arbitrary DOS game's internally scaled mouse pointer, which may have separate sensitivity. No Cardboard headset transform, controller calibration or battery HUD geometry changed. Android compile, signed APK, and user-visible S9/DOS guest-pointer interaction remain outstanding.

## 2026-10-13 — Direct DOS mouse-source binding controls (source implemented; Galaxy S9 gate pending)

The DOS Quick Menu now exposes explicit HEADSET VIEW, CONTROLLER AIM, TOUCHPAD SWIPE, HEAD + TOUCHPAD, STANDARD PAD ARROWS and FPS HEAD LOOK binding choices; Advanced retains existing cycle/sensitivity/deadzone/reset. Each selection is persisted through existing DosModuleRepository and applied to the running hosted profile. A tracked Daydream quaternion is normalized into bounded relative guest-mouse yaw/pitch only in the controller-mouse profile; gaps, invalid poses, near-vertical aim and shell menus reset the baseline. The prior head-relative and pad-swipe mouse paths are reused with their own standalone profiles. No HUD, phone/headset orientation, shell controller visual calibration, or other native game input was altered. Source committed pending Android APK compile and physical DOS pointing/click test.

## 2026-10-13 — Actual classic-game Daydream gameplay input restoration (source; S9 proof pending)

Replaced the previous classic-games validation-only follow-up with a functional input repair. In the prior `native-standard` hosted mapping, Daydream TOUCHPAD_X/Y did not reach the native joystick, even though the classic C++ engine expects those axes for Pong paddle, Snake direction and Checkers/Go/Chess grid cursor; only external Android gamepad axes worked. Added `native-classics` as a small specialization that inherits every existing native key/button and gamepad mapping and additionally maps normalized touchpad X/Y into the native joystick axes with a centered deadzone; choosing a `classic-*` module now selects this profile through one shared classifier. Native worlds still use `native-standard` and shell-owned locomotion; neither headset axes nor HUD changes. Removed the one-off classic packaging validator script and its bootstrap invocation at the user's direction. Unit source for pad/Select activation included. These are production input changes committed to `main`; Android compilation, signed APK packaging and S9 controller testing have not yet been demonstrated.

## 2026-10-13 — Classic games committed-source and APK payload gate (source-verified; device gate pending)

Confirmed that six first-party games were already committed to `main`: Pong, Snake, Chutes and Ladders, Checkers, Go 9x9, Chess. Each has a distinct `classic-*` module id, `CLASSIC_GAME_KIND` C++ implementation selector, own NDK shared-library target, native host allowlist entry, and the in-headset Native Games / Native Apps shortcut routing. Added dependency-free `scripts/verify-classic-games-packaging.py`, invoked by existing `verify-build-bootstrap.sh` to prevent missing-source/host/NDK/menu registration from going unnoticed. The optional `--apk /path/to/ReverieVR.apk` checks all six actual `.so` payloads for both armeabi-v7a and arm64-v8a. Source audit of remote repository paths passed; validator Python syntax and mock complete/incomplete APK cases passed locally. This is not signed APK proof: build a real APK, run the payload audit, then test each title and recovery physically on Galaxy S9. No existing gameplay engine, hardware orientation, HUD, or controller binding was altered.

## 2026-10-13 — Ministry and Forward Detachment native prototype admission (source; Android/S9 pending)

The existing Lantern Desk and Forward Detachment deterministic kernels are now linked separately into two Development-only GLES2 native modules using a common compact graphics/interaction implementation. Ministry supports sector dispatch, 16x16 photo examination and graded reports; Forward supports route, observation, decision, return and debrief. A controller's native secondary rocker button (or gamepad axis pulse) cycles available choices, Select advances the kernel. Both native host registry and Java launch checks enforce Development logging. The shell owns recovery, stereo eye matrices and battery HUD. There is no new APK or ABI, no completed full desk/outdoor game and no claim of successful NDK/Gradle/device verification. The next gate is an actual signed APK compile and reference S9 test.

## 2026-10-12 — Native Apps and Native Games discovery consolidation (source; hardware gate pending)

The in-headset Native Apps catalogue now includes the actual packaged classic titles as well as native project modules admitted for the current session and existing shell-owned tools (OBJ viewer/import, media, music, keyboard text pad, controller laboratory). Native Games now directly lists the six classics and Development-admitted Red Ledger and Breakwater Battery previews. This reuses existing runtime and preserves the Development admission gate; it does not introduce empty buttons for the simulation-only Ministry of Intelligence or Forward Detachment. Source-only: Android/JVM validation, signed APK packaging, S9 in-headset launch/recovery, and the independent Native Apps return-home crash diagnosis are still pending.

## 2026-10-12 — Phone-test #146 AGP generated-assets variant API correction (source; rerun pending)

Rerun #146 rejected the previous attempt at Gradle configuration before any compilation: current Android Gradle Plugin refuses Provider instances in the legacy `android.sourceSets` API and explicitly directs generated folders through `SourceDirectories.addGeneratedSourceDirectory`. The replacement now declares a task-owned `@OutputDirectory DirectoryProperty` on `StageOwnerMusicTask`, preserves the existing SHA-256-validated task action, and registers the same task's output through `androidComponents.onVariants` using `variant.sources.assets.addGeneratedSourceDirectory`. This is AGP's documented generated-assets protocol; it retains all eleven music tracks, their hashes, lint and signing, and does not use `android.sourceset.disallowProvider=false` or bypass validation. The controlled build trigger advances to 122. Verification requires a successful new signed phone-test release and subsequent reference-device VR first-frame retest.

## 2026-10-12 — Phone-test #145 Gradle owner-music implicit-dependency repair (source; rerun pending)

GitHub Actions phone-test build #145 at `5af8a593c135dbdb2732f4d8dca99ce72d518048` passed the Android debug build and pure-JVM video shader regression but failed in `:app:lintVitalAnalyzePhoneTest` during persistent-signature release APK creation. Gradle reported an undeclared dependency on the generated owner-original music asset directory output by `:app:stageOwnerMusicAssets`. The authoritative `app/build.gradle` had attached a prematurely resolved `File` as the main asset source and maintained an incomplete hand-listed subset of consumers. Use the `stageOwnerMusicAssets` TaskProvider as `assets.srcDir` so Gradle's task-dependency metadata accompanies the generated source directory to AGP's asset mergers and lint tasks. Remove the redundant incomplete task-name dependency filter, retaining the existing release checks, SHA-256 music validation, and preReleaseBuild archive gate. The controlled authorized phone-test trigger advances to 121 for an actual signed build rerun; no completed release or Galaxy S9 first-frame verification is claimed here.

## 2026-10-12 — Galaxy S9 VR startup: GLSL reserved-word repair (source; handset retest pending)

User-supplied Samsung SM-G960U Android 10 phone-test v135001 diagnostic ZIP recorded three repeatable renderer-surface-create failures on 2026-10-12. All failed at VideoSurfaceRenderer fragment-shader compilation, GLSL ES line 23, because `packed` is a reserved identifier. Daydream controller pose packets and the model loader were operating prior to failure; this is not a Bluetooth or location-services failure. Renamed the GLSL fragment shader local to `packedUv` and its sample-transform use without changing the eye crop, external OES sampler, GL lifecycle, phone permissions, or shader execution path. Added a pure-JVM test that inspects the actual runtime shader string for the reserved token and verifies eye crop / SurfaceTexture transform wiring. Triggered the already authorized phone-test build on main. Build, signed APK release, and first-frame/device validation are not claimed until observed remotely and on the S9.

## 2026-10-12 — Breakwater position-driven low-poly animation (source)

The Beachhead native VR game now derives landing-craft bow-ramp lowering
(z=-3.7..-2.2), two-wedge wake movement and infantry marching gait
directly from authoritative entity positions. Marching stops at the
existing z=-1.34 firing line. The animation is computed by pure game-private
C++ helpers and shares the single world-scene mesh for both eyes; it
does not add animation clocks, textures, triangles, GL draw calls,
combat hitboxes, ABI changes or save fields. Nonfinite coordinates fail
closed. The exact updated recipe SHA was compiled/executed locally
with a C++17 -Werror standalone geometry fixture; new campaign-test
assertions were separately compiled/executed against compatible entity
type stubs. Complete native campaign/NDK/Android compilation,
Galaxy S9 device visual testing and thermal profiling are pending.

## 2026-10-12 — Breakwater differentiated landing-craft and infantry models (source)

The Beachhead native VR module now generates distinct original primitive
silhouettes for one-man rowboats, 3–6-person landing craft with ramp,
gunboats with wheelhouse/weapon, and individually moving infantry with
helmets and separated limbs. All use existing game coordinates and
hitboxes, share one batched stereo scene mesh, and add no textures,
model imports, native ABI or permissions. The C++17 standalone recipe
fixture passed with compatible public-type stubs; corresponding
assertions were added to the full-campaign native test source but not
executed through the Android NDK here. Reference S9 legibility, aiming
and thermal acceptance remain pending; no new APK generated.

## 2026-10-12 — Live now-playing selection after music advancement

The active Music Library song has a readable `[NOW]` text marker,
independent of color or reticle hue. When the local MediaPlayer
automatically completes and advances to the next track, a one-shot
UI-thread callback invalidates the VR music texture so the title and
selection change immediately on the next GL frame; no frame polling,
new network traffic, OCR or audio-content analysis. The callback is
attached after renderer construction and cleared on close. Input-driven
music buttons retain their existing refresh path. Android build and
Galaxy S9 device acceptance remain pending.

## 2026-10-12 — Music-only volume and mute controls (source)

The Native Music Library now exposes three working focusable controls:
MUSIC -, MUSIC + and MUTE/UNMUTE. They alter the actual local
`MediaPlayer.setVolume` gain, not Android's stream/phone volume; the
user's percent and independent mute status persist through
`ReveriePreferences` and are restored at next launch, including when
Breakwater uses its owner-original cue. Default 44% maps to the previous
0.22 absolute player gain, avoiding a startup loudness increase. Range
is safely bounded to 0..100%, with a peak local gain of 0.5 and 10%
increments; toggling mute preserves the previously chosen gain. The
status/button labels refresh from real persisted/player state after
UI-thread input dispatch. Controls use existing shell raycast/keyboard
navigation and need no extra audio stream or permissions.

Pure-JVM `MusicVolumePolicyTest` covers unchanged default, clamping,
mute and stepping; in-headset controller activation, Android Gradle
build and Galaxy S9 playback/loudness acceptance are still pending.

## 2026-10-12 — Accessible high-contrast shell buttons (source)

Quick Settings exposes a real, persistent `CONTRAST: ON/OFF` toggle
next to the shortened `EXT HID: ON/OFF` cell; neither the earlier menu
navigation nor dedicated Back/Close buttons were displaced. The mode
changes the shared shell button draw path to monochrome near-black/
near-white, draws persistent boundaries, inverts focused button
background/text and uses dark focus rails over light focus, while
keeping a circle-slash disabled symbol. It applies to Home navigation cards (through their separate draw
routine), Quick Settings, Music Library, native module shelves and other
standard shell buttons, without altering Android Media,
VR optics, native gameplay textures or remote screen content. A
pure-Java `ShellContrastPalette` exposes luminance contrast checks;
JUnit regression source demands >=7:1 text/background contrast
for enabled/focused/disabled and grayscale-only palette entries.

No claim of fully adapted protan/deutan/tritan color vision handling,
full nonstandard surface coverage, Galaxy S9 lens-measured contrast or
real low-vision participant acceptance. Android APK build/device
checks remain outstanding.

## 2026-10-12 — Breakwater shoreline infantry threat warning (source)

Beachhead/Breakwater now predicts a shore infantry salvo from actual
living, disembarked soldier travel and the shared four-second firing-line
timer. The new small SHORE Ns indicator appears only within six seconds
of a plausible attack, complements AIR RAID/GUNBOAT, and clears with its
shooters; boats still offshore never fabricate a land-soldier threat.
The per-eye renderer only observes campaign status, and the shop save
format, controller routes and texture budget are unchanged. A local
C++17 -Werror standalone fixture passed seven representative
arrival/timer/cancellation assertions; integrated full native build,
APK packaging and reference S9 headset validation remain open.

## 2026-10-12 — Owner original music authorized for *every* APK variant

The owner explicitly reaffirmed that all eleven provided MP3 files are
their own original musical products, that they have commercial rights to
them, and directed inclusion in the normal application. The source manifest,
REUSE scope, new `LicenseRef-Owner-Original-Music` and
`docs/licensing/OWNER_ORIGINAL_MUSIC.md` reflect that declaration;
these are owner-commercial permissions, not MIT, CC BY, CC0, public domain
or unrestricted third-party music sublicensing.

ReverieVR's `stageOwnerMusicAssets` now verifies master file byte lengths
and SHA-256, copies all eleven into Gradle generated assets, checks staged
SHA-256, and generates `music/owner_library.tsv` with owner-original license
IDs. `main` assets source set and all variant asset-merger tasks depend
on that stage: debug, phoneTest and release now all include the full
twelve-track offline library alongside Starry Cereal. The asset registry
marks all eleven recordings required, commercially authorized, and
hash-pinned, while the licensing audit validates their source masters,
authorization, registry mapping and exact bytes. No duplicate Git binary
blobs, remote music service, desktop companion, OCR or screenshot
interpretation. APK size increases intentionally by 66,325,607 audio bytes.

Home alternates Starry Cereal/Sky Lobby Drift/Glass Lobby Drift across
sessions and between songs; Breakwater Battery plays Mars des Souvenirs
when active. The assigned Ministry and bar cue IDs still await their
native game modules, while the remaining six records are playable in
the general offline library.

**Acceptance limitation:** authoring, commits and remote checks do not
prove Gradle execution, an APK build or Galaxy S9 audio behavior.
Validate assembled source and playback before claiming device acceptance.

## 2026-10-12 — Music preview APK allowlist and truthful library label

The optional generated `assets/music/source_preview.tsv` file is now
explicitly registered as first-party test catalog metadata, while all
eleven actual MP3 contents retain exact SHA-256 and `review-required`
licensing in the APK audit. This repairs a missing allowlist entry for
the phoneTest asset verifier. The Music Library no longer incorrectly
describes preview-pending recordings as universally "licensed local
audio". No download, stream or remote service was added.

## 2026-10-12 — Live test-build music library, three lobby cues and Breakwater soundtrack

Verified that all 11 source MP3s (66,325,607 bytes total) are present in
GitHub's authoritative `music/source/audio/`. The Java native music player
now safely combines licensed `music/catalog.tsv` with a *separate*
development-only `music/source_preview.tsv` catalog. Each runtime audio
source is locally packaged and validated by ID/path shape; the Gradle
`stageSourceMusicPreview` step verifies every file's source length,
SHA-256 and copied output checksum. Only `debug` and `phoneTest`
include the eleven recordings (~66.3 MB added). The unrestricted
`release` variant continues to omit them. The APK asset registry
contains review-required SHA entries and the existing strict licensed
Suno-only catalog remains unchanged.

ReverieVR Home rotates among Starry Cereal, Sky Lobby Drift and
Glass Lobby Drift on successive application sessions and completed
tracks, not arbitrary song content. Manual Music Library selection
exposes the 12-track test collection. Starting the existing
`breakwater-battery` native game suppresses lobby audio and plays
Mars des Souvenirs as a looping local cue; exit restores Home lobby
music. The Last Bugle Call/Ministry of Intelligence and The Last Note
Hangs Unresolved/bar project identifiers remain **future contracts**
until actual modules with those IDs exist; no unrelated game receives
their music automatically. Hosted DOS/video/native modules without
assigned cues retain the existing music suppression.

Title-specific Suno/commercial redistributability is not independently
documented. Those recordings are explicitly review-pending in test
builds and excluded from unrestricted `release`; this is no license
grant. Java regression tests for catalog isolation, duplicate ID
rejection, lobby rotation and project cue routing are committed.
Gradle/APK build and Galaxy S9 stereo/thermal/real playback validation
remain to be established; this state does not claim an APK was built.

## 2026-10-12 — Phone panel physical size and viewing-distance controls (source)

The world-space Phone Screen placeholder has a second four-key low-poly
rail for bounded scale (0.75–1.15x) and depth (-0.30..+0.45m). The existing
six control identities, X/Close, Back recovery and shell menu are retained.
One pose routine is now authoritative for the stereo render and controller
inverse-ray intersection; the raycast reuses frame scratch buffers instead
of allocating six new arrays per sample. The existing orientation reset
now restores size and depth too. Six JVM geometry/behavior tests were run
locally using Java 21 with a minimal compatible JUnit annotation/assert
harness (not Gradle); Android/NDK compilation and Galaxy S9 headset
validation remain pending. The panel still intentionally presents a dark
surface, without MediaProjection, Android pixels or OS gesture dispatch.
No APK built.

## 2026-10-12 — Headset-only gaze continuity after render stalls (source)

The existing allocation-free five-second shell and upward-look recovery
dwell now discards a partial countdown if more than 500 ms elapses
between actual live gaze samples, or the sampling clock regresses.
This prevents an application pause, render stall or resume from
converting stale focus into an immediate Select/Quick Menu action.
One-shot/no-repeat, controller-return reset and 5-second timing remain.
Four deterministic JVM cases passed a local Java 21 compile/runner;
Android build and Galaxy S9/Daydream pause/resume, low-frame-rate and
controller-free recovery evidence remain open. No APK released.

## 2026-10-11 — Three Classic board games (source; device proof pending)

The existing native Classic Games build and host allowlist now admit
Checkers, 9x9 Go, and Chess. These use `classic_board_games.h` for
bounded rule-state, CPU heuristics and terminal adjudication; the existing
GLES2 renderer draws geometric boards and labeled pieces, with ray/cursor
selection and a Go pass command. NDK builds use three `CLASSIC_GAME_KIND`
variants, discoverable automatically in the existing `classic-*` shelf.
Tests, actual Android/Gradle native packaging and S9 thermal/stereo
controller acceptance remain to verify; no shipped APK claim.

## 2026-10-11 — Scoped open-source licensing and per-release rights verification

The owner selected **MIT** for independently authored ReverieVR software,
**CC BY 4.0** for verified owner-created art, and optional **CC0** dedications.
Third-party code/assets keep upstream licenses. `REUSE.toml` and adjacent
sidecar records distinguish known from unresolved rights (notably music,
logos and Daydream visual). Android resource binaries are annotated outside
their `res/` folders to avoid breaking aapt2. The asset registry and
`scripts/verify-distribution-license.py` validate the actual packed
assets/native libraries for each public phone-test APK, with a separately
stricter `--channel open` for unconditional commercial distribution.
The existing phone-test workflow packages notices, exact release manifest
and GPL DOSBox Pure pinned source. The build bootstrap runs offline tests.
No claim of a complete LGPL/GPL linked-work legal clearance, upstream model
license resolution, or Android headset device acceptance is made yet.

## 2026-10-11 — Hosted gamepad B no longer exits active games

The platform now routes physical Android `BUTTON_B` to guest output when
native/DOS content is actively receiving input, instead of interpreting
it as an immediate shell Back and exiting/opening the overlay. Standard
native hosted profile exposes it as virtual joystick button 3 and shifts
X/Y/shoulder/trigger/stick/select guest indices to 4–12. Outside active
guest mode B remains shell Back. Android system Back and Start/Mode
retain shell recovery; in-VR Quick Menu still routes home/recovery.
JVM profile tests are updated; Gradle, multiple device driver reports
and Galaxy S9 input/recovery evidence remain outstanding.

## 2026-10-11 — Shared raw Android gamepad input vocabulary (source)

Introduced physical Android HID A/B/X/Y, L/R shoulders/triggers,
thumbsticks, Select/Start/Mode and four D-pad key identities into
`BindingInput`; physical edges are sent separately from shell action
translation. L/R analog trigger axes now enter the existing analog profile
pipeline using Android trigger/brake and trigger/gas alternatives.
The existing `native-standard` profile additionally maps nine buttons
(X/Y/L1/R1/L2/R2/left-right stick click/Select) to joystick 3-11 and
left-stick axes to the host joystick, while preserving Daydream
Select/rocker buttons 0-2. Face B still triggers shell Back and is *not*
assigned to the default native profile; Menu/Mode remain reserved.
Generic, Xbox 360 and DualShock may expose these common Android HID
symbols, but actual hardware label/report verification and a full
physical shell/guest remap UI remain RV-0227 device-gated work.
Regression source for button identity, standard native profile and
hosted codec is added. No APK or handset device claim.

## 2026-10-11 — Per-device primary Android controller selection (source)

Extends the existing VR controller-source chooser without inventing another
launcher screen. Choosing Android USB/BT selects an exact non-ambiguous Android
InputDevice descriptor; tapping that row again cycles sorted, connected
gamepads. Device descriptors, not transient device IDs, persist. All gamepad
KeyEvent/MotionEvent ingress is gated to that exact device; AUTO admits at most
one ordinary Android gamepad rather than all attached gamepads. Missing or
duplicate descriptors are not trusted to represent a unique physical device.
Switches release existing virtual/hosted key state and reset input edges.
The existing emergency disconnection rule reverts to Auto if the explicitly
selected Android controller disappears; it does not silently promote another
device while the explicit selection remains connected. Controller status now
reports selected device name and count. No new Android permissions.
Pure JVM selector regression source: selection, cycling, duplicates,
disconnect, missing devices. Android build/S9 multi-controller, reconnect,
scrcpy and routing validation remain open.

## 2026-10-11 — Shell UI hover stabilization with live-ray Select

Source-only shell interaction refinement: Home panels, desk keys and modal
menus use allocation-free target-level hysteresis (45ms cross-target
confirmation and 65ms loss grace) without filtering the pointer ray or
changing gameplay input. Initial acquisition is immediate. Select consumes
the live target from the same render-frame raycast rather than a retained
highlight, preventing stale or occluded key/menu activation. Recentered
interaction namespaces (menu, mode, keyboard navigation, input kind and pointer
preference) reset the latch. Focus remains purely visual; physical controller
feedback uses live contact, not the stale highlight. Deterministic JVM tests
cover jitter, loss, selection, clock resets and mode clearing. Local pure-Java
logic check passed; full Android/Gradle build and reference Galaxy S9/Daydream
pointer latency, stereo readability and accidental-hit checks remain pending.

## 2026-10-11 — Home ray pointer physical mesh intersections

Source implementation adds a bounded allocation-free ray/triangle hit against
static cached geometry of all three Home environments, with a normal-aligned
impact marker, nearest hit selection and depth-respecting beam. Shell UI/keyboard
targets keep precedence within 35mm to protect clickable keycaps. This is a
PS1-style no-texture primitive impact indicator; no runtime physics or native
game mesh collision is claimed. Exact triangle intersection, normals, winding,
off-surface misses and geometric decal orientation have JVM regressions.
Galaxy S9 headset runtime, stereo and frame-timing measurements pending.

## 2026-10-11 — PS1 primitive art direction and three-home recipe layer

Source-level art pass: the existing Birch Living Room, Pastoral Glade and Dune Beach detail generator now produces additional angular wall motifs, fixed-seed fallen logs and faceted tide rocks. Vertex positions are quantized once at build time to 1/128 m; new material tints use deterministic RGB555 values. No image/texture assets, external generation dependency, additional shaders, per-eye CPU geometry generation or destructive scene replacement. Tests enforce bounded triangles, deterministic explicit seeds, repeated-vertex-grid quantization and the unobstructed home interaction corridor. This implements the explicit PlayStation-era/.kkrieger-inspired art philosophy as compact recipes, **not** emulation or a claim of proven quicker boot or improved battery. Existing GitHub APK validation and Galaxy S9 stereo/performance acceptance are separate gates.

## 2026-10-11 — Phone Screen explicit Close and no pointless capture consent

Sixth geometrically distinct X button added to the adjustable in-home phone
panel. Renderer and raycast share the …2890 tokens truncated…ain`.
- Cardboard submodule is pinned to `5969239e7c87f4cd64c8ec170ce1e7f4eb559e37` (v1.35.0).

## Last completed governance target

**RV-0001 — Governance/bootstrap adoption**

Acceptance: **static accepted**.

## Current implementation state

### Latest scoped handoff — RV-0209 original Steam Controller assets

Baseline before this change: `133042ffb4517e4bb9a538f13d9cafc328989b6d`, clean
`main`, fresh remote readback. Earlier component/build evidence below is historical
and does not describe this handoff's validation environment.

At the user's direction, prepared/uploaded a simplified-model package to Google
Drive for the online instance to implement programming/hookup. The inspected Valve
March 2016 ZIP and original CAD are preserved separately outside Git. Exact
CC BY-NC-SA 4.0 license and SHA256 are recorded in
`docs/records/STEAM-CONTROLLER-MESH-PROVENANCE.md`. No derived geometry is committed.
The converter now uses named QEM parts, explicit surface-repair reports, GLB/OBJ
assembly, precomputed GLES2 buffer data, previews and independent readback.

Verified: 22 parts, 29,734,379 source triangles -> 11,882 output triangles;
856,384-byte runtime buffer; five regression tests and real-asset/hash/GLB/normal
readback pass. Previewed assembly and all parts. Seven parts retain reported
topology flags; this is rendering approximation, not watertight CAD. Drive ZIP
readback confirmed name and 1,693,956-byte size. Handoff ZIP SHA256:
`6a847a6bd820a66fd0170643b7993a20e6079859d9f2bb6b58325f3c26ba1537`.

Remaining: renderer/controller hookup by the online instance, exact observed S9
Android event mappings, Android build and reference-device/performance validation.
The local Android attempt failed at configuration because no SDK was configured.
The native-documentation checker failed on unchanged baseline Test Chamber code:
it requires direct `ReverieNativeCompileShader` consumption although the module
uses `ReverieNativeBuildProgram`, which calls the shared compiler. No native SDK
source or validator was altered; that existing guard issue remains. RV-0209 is
**draft**. No APK, release, device support or thermal acceptance is claimed.
No branch, PR or GitHub Actions was used.

### RV-0002 — framework/runtime/controller stack

State: **draft**

Selected implementation baseline:

- Google Cardboard SDK v1.35.0 for head tracking, stereo projection, viewer geometry, and lens distortion;
- OpenGL ES rendering path;
- Cardboard Vulkan and Unity-plugin native paths disabled;
- direct Android BLE Daydream-controller provider;
- classic-Bluetooth RFCOMM receiver for a paired Android phone using the historical Daydream controller-emulator framing;
- Android gamepad/joystick detection and key/axis routing;
- normalized `VrInputAction` routing kept independent of Cardboard and transport-specific packet formats.

Remaining gate: successful build plus Galaxy S9/headset/controller validation.

### RV-0003 — Android APK skeleton

State: **draft**

Implemented:

- Android application project;
- application ID `io.github.mrcalzon02.reverievr`;
- minimum SDK 26;
- compile/target SDK 36;
- Java 17 app source;
- pinned Cardboard Git submodule;
- JUnit source tests for Daydream packet parsing and updater version comparison;
- documented Gradle/NDK/CMake build path.

Cardboard introduces its required AndroidX/native build dependencies; Stage A itself remains ordinary lightweight Java/XML Android UI.

Remaining gate:

- initialize submodule in a local checkout;
- run the committed wrapper/bootstrap verifier;
- run unit tests and `:app:assembleDebug`;
- inspect resulting APK;
- install and launch on the Galaxy S9.

### RV-0090 — 2D touchscreen boot/setup surface

State: **draft**

Implemented:

- conventional portrait Stage A launcher;
- device/model/API reporting;
- real phone battery display;
- persistent QoL/settings controls;
- controller Pair / Sync and live Test Controller flow;
- paired-phone controller chooser for historical Daydream-compatible controller emulator apps;
- live Android gamepad/joystick readiness detection;
- visible installed version/build identity;
- update status/check controls only when the build has a persistent signing identity;
- local reset/recovery;
- centralized pressed/disabled/failure button states with ACK/NACK audio feedback across Stage A, Stage B shell selection/rejection, and the controller companion;
- Enter VR gated on a ready controller.

Remaining gate: build and reference-device interaction test.

### RV-0091 / RV-0102 — controller sources and normalized input

State: **draft**

Implemented:

**Physical Daydream controller**

- Android-version-correct Bluetooth permissions;
- BLE discovery handles the Android 8–11 Location-services gate explicitly instead of silently returning zero results;
- already-bonded Daydream controllers are attempted before a new scan;
- low-latency foreground BLE scan is intentionally broad, then Daydream FE55/name matching occurs inside ReverieVR so Android cannot discard a controller merely because FE55 or the exact local name was absent from the initial advertisement;
- Development logging records aggregate advertisement/named/FE55 counts and detailed information only for a matched Daydream candidate, avoiding arbitrary nearby-device address/name capture;
- Android bonding flow;
- GATT connection/service discovery;
- pose notification subscription;
- READY gating on receipt of the first valid pose packet rather than descriptor-write success alone;
- bounded error if the pose notification channel subscribes but produces no usable packets;
- 20-byte pose/touch/button packet decode;
- controller battery percentage and voltage reads;
- controller recenter command;
- application-scoped controller lifetime;
- live Stage A controller diagnostics;
- independent protocol provenance record.

**Paired Android phone controller**

- user-selectable paired Bluetooth-device chooser in Stage A;
- classic Bluetooth RFCOMM connection to UUID `ab001ac1-d740-4abb-a8e6-1cb5a49628fa`;
- independent 4-byte big-endian length framing;
- independently authored minimal protobuf-wire decoder for motion/touch, gyroscope, accelerometer, orientation, and key events;
- historical click/App/Home/volume key-code compatibility;
- controller-phone battery deliberately reported unavailable because the transport does not expose trustworthy battery telemetry;
- pure-Java protocol parser fixtures for orientation, touch motion, click-key events, and malformed length-delimited input.

**Generic Android controller**

- attached Android `SOURCE_GAMEPAD` / `SOURCE_JOYSTICK` devices can satisfy the Stage-B input-readiness gate;
- device attach/remove/change notifications refresh Stage A and Stage B live;
- A/center/Enter -> Select;
- B/Back -> Back;
- Start/Mode -> Recenter;
- D-pad/hat/stick navigation emits normalized directional actions;
- L1/R1 and left/right navigation can drive player seek;
- generic gamepad battery remains unavailable unless a future Android/device-specific source exposes it honestly.

**Action layer**

- `VrInputRouter` is now the controller binding boundary;
- physical Daydream, phone emulator, generic gamepad, Cardboard trigger, and Cardboard system/back controls terminate in named `VrInputAction` values;
- volume actions adjust the Android music stream;
- raw Daydream button interpretation is no longer embedded directly in `VrActivity`.

Current verification: phone-test #21 completed successfully against `f1ccc93963bbcf18b81169626f45877a4c33f3e9` and published prerelease `phone-test-21-1`. This package includes broad foreground discovery, privacy-bounded scan diagnostics, explicit physical Daydream/Home pairing guidance, and manifest capture of Bluetooth/Location/permission prerequisites. GitHub Issue #2 tracks the remaining physical Galaxy S9 validation; FE55 discovery and live GATT/pose streaming still require handset evidence before acceptance.

Remaining gates:

- physical Galaxy S9 + Daydream-controller discovery, FE55 service discovery, pose subscription and live packet-stream validation;
- capture Development diagnostics and link the resulting RV-0208 diagnostic issue/receipt to Issue #2 if the physical path still fails;
- actual second-phone emulator RFCOMM validation;
- generic Bluetooth/USB gamepad validation;
- axis/polarity/comfort verification;
- user-remapping UI remains RV-0202.

### RV-0094 — ReverieVR Controller companion APK

State: **draft**

Implemented:

- independent Android application module `controller-app`;
- application ID `io.github.mrcalzon02.reverievr.controller`;
- portrait spare-phone controller surface with large touchpad plus Select, App/Back, and Home/Recenter controls;
- physical controller-phone volume keys forwarded as controller volume actions while connected;
- rotation-vector orientation with `TYPE_GAME_ROTATION_VECTOR` fallback;
- gyroscope and accelerometer transport when available;
- explicit refusal to start 3DoF control when no usable rotation-vector sensor exists;
- classic Bluetooth RFCOMM server using the historical controller-emulator UUID;
- bonded-client verification before accepting the headset session;
- 4-byte big-endian framing and independently authored protobuf-wire event writer;
- separate discrete-control queue plus coalesced orientation/gyro/accelerometer lanes;
- keep-screen-on behavior during companion use;
- backward-compatible ReverieVR status event exposing the real controller-phone battery percentage to the headset HUD;
- pure-Java protocol writer tests;
- headset updater asset filtering that rejects controller APKs.

Remaining gates:

- build `:controller-app:assembleDebug`;
- install on a second Android phone;
- pair both phones through Android Bluetooth;
- verify headset selection, RFCOMM connection, orientation/touch/button mapping, reconnect behavior, battery HUD, and long-session stability;
- validate that historical third-party/Google-compatible emulator traffic still works with the battery extension absent;
- measure sensor/update cadence and latency before claiming controller-comfort acceptance.

The companion is optional. Physical Daydream BLE and Android gamepad recovery paths remain independent.



### RV-0092 / RV-0100 — Stage A -> Stage B and VR shell

State: **draft**

Implemented:

- Enter VR enabled after either a dedicated controller provider is ready or an Android gamepad/joystick is attached;
- application-scoped controller connection survives Activity transition by design;
- landscape immersive non-resizable `VrActivity`;
- explicit GLES2, accelerometer and gyroscope hardware requirements;
- Cardboard stereoscopic/head-tracked rendering;
- fixed seated-origin home shell with three real lightweight GLES environment presets: White Cube Room + gray dais, Pastoral Forest Glade, and Windswept Dune Beach;
- persistent home-environment preference with live in-headset switching;
- world-space menu panel reorganized as the VR launcher hierarchy: Media, DOS Games, Native Apps, Environment, Setup / Comfort, and Exit to Phone;
- Media child interface for floating-screen playback, mono-360 projection switching, recenter, and Android document-picker handoff;
- DOS child library with module paging, direct module launch, Android import-picker handoff, and return-to-library behavior after a DOS session;
- flat media and DOS framebuffers composite onto the existing floating-screen geometry while the selected home environment remains visible around them; mono 360° media still owns the full sphere;
- head-gaze target selection;
- selectable VR pointer policy: Auto, Gaze, or Controller;
- physical Daydream controller quaternion drives a true 3DoF menu pointer ray;
- generic Android gamepads without inertial sensors drive a virtual pointer orientation through the right stick, with navigation/D-pad nudge fallback;
- Auto pointer mode prefers fresh tracked controller pose, then virtual gamepad aim, then gaze;
- active pointer source is visible in the Home status card as Tracked controller, Virtual gamepad, Gaze, or Controller unavailable;
- the selected low-poly Daydream controller OBJ is packaged as the normal in-world controller visual with separate touchpad/Home/App/volume material groups; the old procedural shape is retained only as an asset-load fallback;
- controller visual and pointer ray now share the same moving shell anchor and the ray begins at the model's front emitter rather than its center;
- handset TYPE_LINEAR_ACCELERATION feeds a damped, spring-returned, hard-bounded pseudo-positional headset offset, producing small inertial parallax while remaining explicitly distinct from true 6DoF tracking;
- Home UI is split into three independently positioned world-space planes: left navigation, center status/content, and right quick options;
- Home side planes are pushed farther left/right and tilted so their outer edges come toward the viewer, giving the launcher a shallow wrap-around arrangement;
- the shell panel envelope and screen-space power HUD are contracted to 90% of the prior extent to keep edge content inside the reference Daydream View comfort area;
- the universal Quick Menu captures the headset's live horizontal heading when opened and renders in that captured direction rather than the possibly-wrong shell-forward direction, allowing orientation recovery without physically spinning to find the menu;
- startup forward orientation follows the live headset forward vector through a short stability window before locking, with a bounded timeout fallback, and all headset/controller forward calculations now use tested shell-consistent yaw polarity;
- startup heading is explicitly initialized from the first headset heading rather than leaving shell yaw at the sensor/world default;
- the same shell-owned modal now serves as a first universal Quick Menu slice, reachable from Daydream App/Menu, Cardboard system menu, gamepad Start/Mode, and keyboard Menu; it exposes Headset Forward, Controller Forward when a fresh pose exists, volume down/up, contextual Back, Home, Exit to Phone, and Close;
- orientation changes are software-owned: shell yaw and controller yaw-calibration advance together when preserving controller physical direction, while Center on Controller rotates the shell until the current tracked controller ray becomes forward;
- focus transitions have quiet rate-limited audio, activation uses positive feedback, and rejected actions retain distinct failure feedback;
- unavailable/inert menu targets do not acquire hover or accept activation;
- Daydream touchpad-click activation;
- Menu/back navigation through the launcher hierarchy;
- Home controller + software-yaw recenter request;
- Exit to Stage A;
- no dead Media placeholder;
- no fake-success module entries;
- persistent VR-startup phase marker armed at Enter VR and cleared only after the renderer completes its first frame;
- recoverable Java/JNI/GL startup failures return to Stage A with explicit failure feedback rather than silently dropping the user;
- interrupted process-level launches are reported on the next Stage A start with the last persisted startup phase;
- renderer surface/new-frame/draw-eye callbacks contain recoverable RuntimeException/LinkageError failures and report the failing phase;
- phone-test CI requires Cardboard JNI `libcardboard_sdk_jni.so` in both packaged target ABIs.

Reference-device startup defect RV-0092 is resolved: the physical Galaxy S9 now reaches the rendered VR shell instead of exiting before frame one. Issue #3 is closed after visible handset evidence of the center interaction marker, close control, phone/controller battery HUD, and settings control.

Current validation: phone-test #43 completed successfully against `8e62a6772bbdfc61315431d58da89ec790f8d6ee`, passing JVM tests, unsigned Android/native debug assembly, persistent phone-test signing preparation, non-debuggable phoneTest packaging, final APK verification, artifact preservation, and prerelease publication as `phone-test-43-1`. The release retains signer SHA-256 `464dc2d100c3bb14deac1da680d29418cc22e60e1857852cb54541f7d7787f7c` and versionCode `43001`.

Phone-test #43 includes deterministic first-frame headset heading initialization, a shell-owned floating Orientation palette, Daydream App/Menu and Cardboard/gamepad/keyboard menu routing, Center on Headset, Center on Controller, Back One Level and Close actions, modal hosted-input suppression, and software controller-yaw calibration that follows shell heading changes without issuing an unrelated Daydream hardware-zero command.

Remaining gate: physical Galaxy S9 + Daydream View validation of startup heading behavior, Center on Headset, Center on Controller, menu placement/readability over Home/Media/DOS/Native surfaces, the 10% comfort contraction, HUD edge visibility, inertial translation direction/gain/settling feel, wrapped Home panel comfort/readability, Daydream model orientation/scale, emitter-ray alignment, and gamepad virtual aim. Build/package success is not device-comfort acceptance.

### RV-0109 — VR shell/environment ambience

State: **draft**

The user-supplied **Starry Cereal** track is packaged as the VR shell's looping ambient menu music. The APK asset is a 267.312-second, 48 kHz stereo MP3 optimized to 48 kbps for handset package size (asset SHA-256 `dd0240297ea62fe2002b736ce2b43002cafc307ad76e32d795587012ffb99c00`; supplied source SHA-256 `26d5f261b080b913cce08ec8ea7e75105fbb6fb1d14a3808d4298302a24454cf`). Playback is shell-owned: it pauses for Activity lifecycle loss and whenever local video, DOS, or Native hosted content starts, resumes from the previous music position when the shell returns, loops continuously, and fails quiet rather than breaking VR startup.

Remaining gate: Galaxy S9 + Daydream View listening validation for perceived level, looping behavior, transitions, and long-session comfort. User-facing music volume/mute remains part of RV-0203 audio settings.

### RV-0216 — universal quick-access shell panel

State: **draft**

Implemented first slice:

- Menu/Start opens one shell-owned modal over Home, local media, DOS sessions, native modules, setup, and child menus;
- hosted/module input is suppressed while the modal is open so recovery actions cannot leak into guest content;
- real actions are exposed for headset-forward calibration, tracked-controller-forward calibration when a fresh pose exists, volume down/up, contextual Back, Home, Exit to Phone, and Close;
- Home and Exit stop active media/DOS/native content through the shell-owned lifecycle before mode changes;
- the modal also reports phone/controller battery, elapsed VR session time, Android thermal status, battery-sensor temperature, and rolling frame-time p95, refreshed once per second while open;
- brightness down/up adjusts the VR Activity window in bounded 10% steps without requiring global Android brightness-write permission;
- a nested Quick Settings page changes battery HUD visibility, numeric percentages, look-up reveal, pointer mode, and UI scale without leaving hosted content;
- unavailable controller-forward calibration is visibly disabled rather than pretending to work.

RV-0216's planned functional controls are now represented by implemented shell behavior. Remaining gate: Galaxy S9 + Daydream View comfort/readability and interaction validation before acceptance.

### RV-0108 / RV-0206 — first-run setup and user optical calibration

State: **draft**

The first successful VR entry routes into a resumable setup flow unless the current setup version is complete.

Current setup schema: **v2**.

Current functional pages:

1. neutral seated forward/recenter;
2. controller familiarization with active source and last normalized action feedback;
3. virtual user eye-spacing/IPD adjustment;
4. UI/readability scale;
5. battery HUD / look-up-mode preferences;
6. save-to-home or return without marking setup complete.

The familiarization page captures Back locally so it can be tested safely without leaving the page. Select, Recenter, navigation and volume actions remain live and are reported through the normalized action layer. The page is informational rather than a hard capability gate.

The renderer reads the saved physical Cardboard viewer profile when available and keeps the user eye-spacing value separate. User spacing is applied as a per-eye render-view correction rather than overwriting the physical viewer profile.

Current safety limits clamp user eye spacing to 50–80 mm. These are provisional engineering bounds and remain subject to Galaxy S9 + Daydream View validation.

If no saved Cardboard viewer profile exists, the draft renderer uses a 60 mm physical inter-lens fallback. That fallback must be replaced or confirmed through reference-headset profiling before optical calibration is considered accepted.

The complete planned onboarding remains broader than the current implementation: viewer confirmation, per-eye fine correction, comfort, audio and performance pages still remain.

### RV-0093 — updater

State: **draft**

Implemented:

- optional check on Stage A launch and explicit manual check;
- authoritative source restricted to public `mrcalzon02/ReverieVR` GitHub Releases with no GitHub token in the APK;
- phone-test prerelease discovery through the release list rather than `/releases/latest`;
- numeric `phone-test-<run>-<attempt>` ordering and selection of the highest valid newer release;
- dedicated non-debuggable `phoneTest` distribution build for handset and controller companion;
- permanent direct-distribution signing identity provisioned through protected GitHub Actions secrets;
- rerun-safe Android versionCode `GITHUB_RUN_NUMBER * 1000 + GITHUB_RUN_ATTEMPT`;
- exact installed build identity displayed in Stage A;
- GitHub SHA-256 asset digest required fail-closed;
- downloaded APK privately parsed before Android's installer sees it;
- package ID, strictly newer versionCode, phone-test tag/versionCode mapping, installed signer, and pinned permanent signer verified in-app;
- candidate signer verified in-app when Android exposes archive signing metadata; if an OEM/platform archive parser omits that metadata after all other checks pass, final replacement-signer continuity is delegated to Android Package Installer rather than falsely rejecting a valid package;
- trusted repository release URL filtering;
- Android Download Manager / package-installer handoff;
- updater controls omitted entirely outside the persistent signing channel;
- VR Home can request an update check and hands the operation back to Stage A.

Permanent signer evidence:

- certificate SHA-256: `464dc2d100c3bb14deac1da680d29418cc22e60e1857852cb54541f7d7787f7c`;
- phone-test #36 / versionCode 36001: first permanent-lineage package;
- phone-test #37 / versionCode 37001: same signer;
- phone-test #38 / versionCode 38001: same signer, full signed QoL package;
- phone-test #40 / versionCode 40001: same signer; updater archive-signer compatibility repair and CardboardView final-APK presence gate passed;
- CI independently verifies both headset and companion APK signer fingerprints before every release publication.

The old updater failure is fully explained: prereleases were invisible to the original endpoint and historical CI packages used different ephemeral debug signing certificates. Android correctly refused those packages as in-place replacements.

One transition install from the old ephemeral-debug lineage remains unavoidable. After that, the permanent lineage is designed for normal in-place upgrades.

Remaining acceptance gate: on the physical Galaxy S9, install the first permanent-lineage build once, use ReverieVR to discover a later permanent-lineage release (currently #38), allow Android to replace it without uninstalling, and verify ReverieVR settings/data survive. Issue #4 remains open until that device proof is captured.


### RV-0500 / RV-0501 — local flat video and mono 360 video

State: **draft**

Implemented as an intentionally early vertical slice (see ADR-0008):

- Stage A local-video selection through Android `ACTION_OPEN_DOCUMENT`;
- persisted read permission scoped to the selected document rather than broad media/storage access;
- remembered display name and projection mode;
- Android `MediaPlayer` asynchronous decode;
- decoder output through `SurfaceTexture` / `GL_TEXTURE_EXTERNAL_OES`;
- flat virtual-screen geometry with decoder-reported aspect ratio;
- mono equirectangular 360° sphere geometry;
- Daydream click play/pause;
- horizontal touchpad swipe seek requests mapped to ±10 seconds;
- Menu/back stop-and-return to the shell;
- GL-surface recreation path that releases the old decoder surface and reopens the selected URI against the replacement surface.

Not yet implemented/accepted:

- stereoscopic SBS/over-under media layouts;
- richer seeking UI/scrubber, library browser, and subtitles;
- shell-global player HUD polish;
- codec-coverage matrix;
- sustained decode, thermal, A/V sync, seam/orientation, and comfort validation on the Galaxy S9.

Remaining gate: successful build plus physical flat-video and mono-360 playback tests on the reference hardware.

### RV-0006 — scrcpy / ADB diagnostic compatibility

State: **draft**

ReverieVR now treats scrcpy compatibility as a first-class developer requirement rather than an incidental convenience.

The compatibility contract requires:

- Stage A must remain operable through normal scrcpy-injected mouse/keyboard/touch input;
- Stage B must remain mirrorable/recordable while the phone display stays on in the headset;
- no blanket Android `FLAG_SECURE` policy may be introduced on ReverieVR's normal app windows;
- the reference runtime must not seize the USB data path in a way that prevents normal ADB/scrcpy use;
- Daydream BLE controller transport must coexist with wired USB debugging;
- scrcpy host-audio absence on Android 10-or-earlier reference software is not treated as a ReverieVR audio failure;
- `--turn-screen-off` is prohibited for in-headset testing because the physical phone display is the VR display;
- scrcpy-assisted runs are valid for functional observation, capture, Stage A control, crash reproduction, and UI debugging, but are **not** valid sustained performance/thermal acceptance runs because mirroring/encoding adds workload.

Helper launchers are provided in `scripts/scrcpy-reverie.sh` and `scripts/scrcpy-reverie.bat`.

Remaining gate: verify USB debugging + scrcpy against the real Galaxy S9 while Daydream BLE is connected and Stage B is actively rendering.

### RV-0106 / RV-0107 — global power HUD and look-up reveal

State: **draft**

Implemented:

- separate transparent HUD texture rather than battery text baked into the menu panel;
- two always-available status rows while the HUD feature is enabled: PHONE and CTRL;
- real progress-bar fill from 0–100%;
- optional numeric percentage display using the existing Show Percentages preference;
- honest controller/phone unknown state shown as an empty bar plus `--`, never fabricated 0%;
- overlay rendered after both the normal VR shell and local video scene so media playback does not hide battery status;
- compact upper-right placement during normal forward viewing;
- optional look-up reveal using the player head-forward vector; above the current provisional threshold the HUD drops lower into the view;
- Battery HUD and Look-up Reveal remain user-toggleable QoL features;
- HUD geometry and texture storage are reused without per-eye allocation.

Remaining gates:

- Galaxy S9 / Daydream View legibility and binocular-comfort validation;
- verify the provisional look-up threshold feels natural;
- validate controller orientation axes before adding controller-pointing-up as an alternate reveal trigger;
- confirm no meaningful frame-time or thermal regression.

### RV-0202 / RV-0207 — virtual bindings and standard HID

State: **draft**

Implemented:

- stateful `InputBindingEngine` distinct from one-shot shell navigation actions;
- versioned persistent binding-profile codec;
- source signals for Select/Back/Recenter/volume, navigation, touchpad axes, Android gamepad axes, and head yaw/pitch deltas;
- transforms for digital, analog, positive-threshold and negative-threshold mappings;
- configurable scale, deadzone and threshold values;
- virtual guest keyboard with held-key lifetime;
- virtual mouse buttons, relative deltas, absolute pointer coordinates and wheel accumulator;
- virtual joystick axes/buttons;
- release-all behavior on profile change, Activity pause, controller disconnect and input-device removal;
- built-in starter profiles for DOS Doom-style control, generic head-mouse FPS control, and touchpad absolute-cursor control;
- direct Android HID keyboard passthrough for common DOS keys;
- direct Android HID mouse passthrough for left/right/middle buttons, relative/absolute motion and wheel;
- mouse events intercepted through both generic-motion and mouse-sourced pointer dispatch;
- pure-Java tests for held/released keys, threshold release, relative mouse accumulation, profile persistence, DOS content extensions and virtual mouse cleanup.

Remaining gates:

- actual Bluetooth keyboard test;
- actual Bluetooth/USB mouse test;
- scrcpy SDK and UHID input validation;
- relative pointer capture while a hosted DOS session owns the mouse;
- in-VR binding overlay/editor and host-reserved escape path.

### RV-0400 / RV-0401 — native procedural module foundation

State: **draft**

ADR-0015 now governs the native-game path.

Implemented foundation:

- native module ABI v1 uses fixed-width C structures with explicit structure sizes and ABI versions rather than exposing C++ classes across module boundaries;
- packaged modules are selected through a compile-time allowlist and loaded with `dlopen` / a fixed entry symbol;
- unknown module ids, missing symbols, descriptor/id mismatches, unsupported ABI versions, unsupported GLES major requirements and missing callbacks fail closed with diagnostics;
- lifecycle includes create/destroy, GL-context creation, explicit GL-context release, resume/pause, update and per-eye render callbacks;
- the host owns Cardboard, Activity lifecycle, shell recovery and the active GL context;
- the NDK build is now unconditional for the headset app while DOSBox Pure remains an optional additional native target;
- both `armeabi-v7a` and `arm64-v8a` remain target ABIs;
- OpenKTG is vendored from `jaromil/kkrieger-werkkzeug3` revision `72f7697c8b5be6fadae41f9ca6312cd5f88fdc4c` with its public-domain provenance;
- the separate `libreverie_module_test_chamber.so` expands an OpenKTG procedural texture at module creation and renders a deliberately simple GLES2 chamber;
- the proof module accepts normalized movement plus primary/secondary input and restores GL program/buffer/texture and enable-state ownership after each eye render;
- no Win32, Direct3D, DirectSound, kkrunchy/YASM runtime or arbitrary downloaded native code was introduced.

Stage B integration now implemented:

- VR Home exposes the packaged Procedural Test Chamber as a sixth shell-owned action;
- module launch activates a dedicated hosted profile mapping touchpad axes to virtual joystick X/Y and Select to virtual joystick button 0;
- native update executes on the Cardboard render thread using the existing normalized virtual input bus;
- each eye receives Cardboard's eye view plus ReverieVR user-IPD correction and Cardboard projection;
- Back is consumed by the shell, releases module GL resources on the render thread, stops the module and restores the previous binding profile;
- Activity pause/resume is forwarded without creating a second Activity or EGL context;
- renderer shutdown explicitly releases module GL resources before Java/native destruction;
- the shell-global power/status HUD renders after native module content.

Current-environment verification completed:

- remote `main` readback confirms ADR-0015, the ABI header, native host, separate test-module source/library target, Java runtime bridge, Stage B wiring and OpenKTG provenance are present;
- the four vendored OpenKTG files have exact Git blob SHA matches to the pinned upstream revision;
- static source checks confirm the NDK build no longer hard-fails when DOSBox Pure is absent;
- static source checks confirm unknown native-module ids fail closed, ABI/descriptor/callback validation is present, and only the compile-time allowlisted packaged test library is named;
- the proof module source contains no Win32, Direct3D, DirectSound or x86 inline-assembly path;
- Java/C++ structural brace checks passed for the new host/runtime/module and Stage B integration sources;
- GitHub Actions phone-test run #6 successfully executed the committed bootstrap verifier, JVM tests, headset and controller APK builds;
- Cardboard native code compiled and linked for both `arm64-v8a` and `armeabi-v7a` with Vulkan/Unity disabled;
- the headset APK passed an explicit package check for both ABIs of `libreverie_native_host.so`, `libreverie_module_test_chamber.so`, and `libreverie_dos_host.so`;
- `apksigner verify --verbose --print-certs` passed for the published headset APK;
- GitHub prerelease `phone-test-6-1` was published from commit `c70026f8e5bd307bd5f53d46c862a87b629bff20`;
- no Galaxy S9/device-runtime claim is made until the APK is installed and exercised on the reference hardware.

Remaining gates:

- Galaxy S9 stereo/head-tracking/movement/Select/Back/HUD/pause-resume validation;
- sustained frame-pacing, battery and thermal validation;
- shared module settings/audio/save/performance-budget services beyond the proof ABI.

This is the ADR-0015 validation stop. Do not expand into Kkrieger gameplay,
Werkkzeug3 mesh/operator porting or V2 audio until the proof module passes the
reference-device gates above.

### RV-0610 — Between Deliveries: The Red Ledger VR manual-service/dev-test foundation

State: **draft**

The first full native-game track remains deliberately bounded to a one-room
seated bar loop while the native host and physical Daydream interaction path
are being proven.

Implemented foundation:

- deterministic cash, debt, beer, cup, reputation, pressure, supplier,
  protection, inspection and supply-interruption simulation;
- four recurring patron archetypes and day-close accounting;
- low-complexity GLES2 concrete-room renderer with bar, working tap, wash area,
  cup rack, supplier cards, ledger, patron proxy, back-room props, event marker
  and flickering light;
- append-only ABI-v1 host-calibrated tracked/virtual-controller ray input and
  bounded module-private persistence callbacks;
- manual service state machine: take/return a clean cup, fill it at the tap,
  hand a filled cup to the patron, collect payment, wash returned cups, order
  supplies, handle protection, turn away a patron through the exit target and
  close the day through the ledger;
- cash and patron progression occur only when payment is explicitly collected;
- the game is fixed to its intended seated work position rather than inheriting
  Test Chamber locomotion;
- save schema v2 is an explicit 160-byte little-endian format preserving
  held-drink and pending-payment state with malformed-state rejection;
- successful work-surface actions persist through the host and valid v2 state
  is restored on module creation;
- Red Ledger has a dedicated hosted binding profile containing only Select ->
  virtual joystick button 0. Controller aim comes from the shell ray, so
  Test Chamber touchpad movement is not exposed as an inert game control;
- the trusted native host recognizes Red Ledger solely for device testing.
  Standard logging filters it out of Native Apps, Development logging exposes
  it as a `[DEV]` entry, and NativeModuleRuntime separately rejects a Red
  Ledger start unless the VR session was created in Development mode;
- Quick Menu suppression and shell-owned Back/Home/recenter/recovery remain in
  force over the native module.

Verified evidence:

- phone-test #52 completed successfully from commit
  `48d4f2f1d22c4370bba5caea5a612d06ba2018b2`;
- its C++17 `-Wall -Wextra -Wpedantic -Werror` Red Ledger test covered cup
  pickup/return, fill, serve, pending payment, explicit payment collection,
  washing, protection, day close, mid-transaction save/restore, corrupt-save
  rejection, inspection, supply interruption and patron turn-away;
- the same run completed the full unsigned Android/Java/JNI/NDK tree,
  persistently signed packages, APK verification, artifact preservation and
  prerelease publication;
- `phone-test-52-1` published `ReverieVR-phone-test-52-48d4f2f.apk` with
  SHA-256 `e425419a612752611860674d55f728d6edb11d289c5980a22506527024140fbf`;
- APK verification continued to require `libreverie_module_red_ledger.so` for
  both `armeabi-v7a` and `arm64-v8a`;
- phone-test #60 completed successfully from combined commit
  `416e866a7c87cf7bb802920afa9f786d73bb1874`, proving the Development-only
  enumeration, fail-closed Red Ledger runtime gate, dedicated Select-only
  binding profile/JVM regression test, full Java/JNI/NDK integration, signed
  packaging and dual-ABI APK verification together with the stereo-isolation
  repair;
- `phone-test-60-1` published headset APK
  `ReverieVR-phone-test-60-416e866.apk` with SHA-256
  `7a8aa42b47ff684a1393a244582198c9ed0ce3cd7578aa7da7291d72c3ed22ee`;
- no Galaxy S9 runtime-load, controller-usability, save durability, comfort or
  thermal acceptance is claimed by static/package evidence;
- the next physical-test build adds a Development-only ray-contact cursor at
  the selected AABB hit point and normalizes the module-side pointer direction
  defensively without changing ABI v1.

Remaining gates before normal user-visible launch:

- install the current development-admission build on the Galaxy S9, set
  launcher Logging to Development, enter VR and launch
  `Between Deliveries: The Red Ledger VR [DEV]` from Native Apps;
- physically exercise cup rack, tap, patron, payment, wash area, ledger,
  supplier cards, protection envelope and exit target, then tune reach/volumes
  from headset evidence;
- verify held-cup placement along the controller ray;
- verify Quick Menu, Home, Back and both recenter paths while Red Ledger is
  active, including hosted-input suppression behind the modal;
- verify v2 state across real exit/re-entry and an in-place APK update;
- perform the required 15-minute S9 frame-pacing/battery/thermal pass;
- only after those gates remove the Development-only filter and `[DEV]` label.

### RV-0410 / RV-0411 — DOS runtime baseline and modules

State: **draft**

Selected runtime:

- DOSBox Pure;
- tag `1.0-preview6`;
- pinned commit `a4a0bab7f8931433588f2fcad9045c85b277373d`;
- GPLv2 or later explicitly accepted for this integration;
- upstream Android NDK build already supports `armeabi-v7a` and `arm64-v8a`;
- upstream libretro metadata advertises keyboard/mouse focus and direct content support for ZIP/DOSZ, EXE/COM/BAT, ISO/CHD/CUE, IMG/IMA/VHD/JRC, M3U/M3U8, CONF and directories.

Implemented module foundation:

- Stage A DOS import panel;
- Android document picker for file/container imports;
- background copy into `files/dos-modules/<module-id>/content`;
- sanitized stable native filesystem path;
- per-module metadata file with display name, original filename, binding-profile id and import timestamp;
- module listing/deletion repository;
- explicit warning in design that a bare EXE is insufficient for games that depend on sibling assets;
- pinned upstream fetch scripts with dirty-checkout refusal and post-checkout SHA verification;
- DOSBox Pure source checkout excluded from ReverieVR git history while the pin/provenance stays committed.

Implemented native host foundation:

- conditional Gradle/ndk-build activation when the pinned DOSBox Pure checkout exists;
- upstream DOSBox Pure built as `libretro.so` for `armeabi-v7a` and `arm64-v8a`, with ReverieVR's JNI frontend built as `libreverie_dos_host.so`;
- libretro init/load/run/unload/deinit lifecycle behind the existing `DosNativeRuntime` Java contract;
- app-private system, save and content-directory environment callbacks;
- legacy core-option default capture, with 48 kHz audio and software-multithreaded Voodoo forced until a hardware-render callback exists;
- XRGB8888 framebuffer capture into a tightly packed host buffer;
- bounded two-second stereo PCM ring buffer;
- synchronized virtual keyboard, mouse, pointer and joystick polling from the existing virtual input bus;
- core shutdown request propagation and Android log forwarding;
- bootstrap verification rejects a fetched DOSBox Pure checkout whose commit does not match the project pin;
- host-side C++ syntax/type checking and JNI descriptor verification passed.

Additional Stage B integration now implemented:

- a dedicated Java DOS session worker owns native run cadence without executing DOSBox Pure on the Cardboard GL thread;
- lifecycle pause/resume releases guest input and pauses/resumes audio;
- a fifth VR Home action opens a paged in-headset DOS library and can launch any imported/bundled module without returning to the touchscreen;
- module launch temporarily activates that module's binding profile and restores the prior profile when the session ends;
- a nearest-filtered OpenGL guest texture consumes the native XRGB8888 frame, corrects byte-channel order in the shader, flips libretro's top-down image, and applies RV-0414 intended display aspect;
- Android AudioTrack consumes stereo 16-bit PCM on the DOS worker thread;
- Back now opens a shell-owned DOS quick overlay rather than terminating the guest immediately;
- opening the overlay pauses DOS execution/audio, releases current guest input and suppresses new controller/head/HID guest signals until Resume;
- overlay pause and Activity lifecycle pause are tracked independently, preventing Activity resume from silently resuming a guest behind the menu;
- the paused guest framebuffer remains visible behind a translucent shell panel;
- quick-overlay actions provide Resume, Recenter, media-volume down/up, Home and Exit VR;
- the active hosted binding-profile name is shown in the overlay while the shell retains control of recovery;
- the quick overlay now opens a dedicated paused DOS binding page;
- profile Previous/Next cycles DOS-capable built-ins, immediately swaps the hosted profile, persists the module's selected profile ID and clears any stale custom override;
- analog sensitivity and deadzone can be tuned in-headset while paused, with edits saved as a bounded module-local RVBIND1 override;
- Reset Tuning deletes the module-local override and restores the selected built-in profile;
- hosted-profile replacement never overwrites the user's pre-game global profile, which still restores on DOS exit;
- deterministic JVM coverage exercises signed analog sensitivity changes, deadzone bounds and digital-only no-op behavior.

Current-environment verification:

- phone-test run #8 exposed two stale AudioTrack references to the removed single `paused` flag and failed Java compilation as intended;
- commit `7133b3b40bbf6853b7fb2d5e4ba7eb1970bc26cd` replaced both stale references with the pause gate and source readback confirmed no `paused` variable references remain;
- phone-test run #9 passed JVM tests, `:app:assembleDebug`, `:controller-app:assembleDebug`, dual-ABI native-library APK presence checks and APK signature verification;
- run #9 published prerelease `phone-test-9-1` from commit `ba362cffed915f179c8a794803d05993239d6db6`;
- phone-test run #10 passed the complete JVM/Android/NDK build and verification path with the binding editor present;
- run #10 published prerelease `phone-test-10-1` from commit `72f2ab623e0993d9531a8b6aa7e333334ae96de0`.

Remaining gates:

- reference-device validation of DOS run cadence, audio latency/underruns, guest texture orientation/colors and resolution changes;
- full arbitrary per-binding remapping beyond the current profile selection plus analog sensitivity/deadzone tuning;
- richer library management such as sorting/filtering/favorites beyond the current paged launcher;
- integer-scale staging policy beyond nearest-neighbor guest sampling;
- directory-tree import;
- run the verified DOOM Shareware installer/autostart path and exercise E1M1 on the Galaxy S9.

### RV-0007 — Standard/development logging and manual diagnostic bundles

State: **draft**

Implemented:

- Standard mode defaults to milestone/incident/warning/error/fatal records;
- Development mode adds raw controller/gamepad/HID input, normalized inputs, binding transforms/outputs, head motion and per-frame VR diagnostic state;
- bounded 8192-record in-memory queue;
- rotating app-private files: Standard 1 MiB + 4 archives, Development 16 MiB + 4 archives;
- uncaught exceptions are synchronously drained to local logs before delegating to Android's existing crash handler;
- Stage A logging-mode selector;
- explicit Clear Local Logs action;
- explicit Export Diagnostic Bundle action using Android's create-document UI;
- ZIP manifest includes app/build/device/API/ABI/logging-mode/DOS-runtime-build state;
- manual export remains a permanent offline/private fallback independent of network submission;
- privacy warning that Development logs can include device names, local filenames, module names, input state and timing.

Development logging invalidates performance/thermal/frame-pacing acceptance evidence because it intentionally performs high-volume diagnostic work.

Automatic opt-in issue submission is tracked separately as RV-0208 so the manual logging/export acceptance boundary stays independent.

### RV-0208 — secure one-tap diagnostic issue submission

State: **draft**

Implemented on `main`:

- Stage A exposes **Submit diagnostics to GitHub** only when a valid HTTPS diagnostic-intake endpoint was injected at build time; absent configuration hides the control rather than leaving a dead button;
- submission requires an explicit privacy/reproduction dialog, a non-empty failure summary, optional expected behavior, and an explicit coarse-redaction choice to include or exclude ReverieVR log files;
- ReverieVR builds the exact ZIP first, calculates its `revdiag-<UUID>`, byte length and SHA-256, then shows a second review screen containing the public issue text/device/build metadata and whether logs are included before any network upload occurs;
- the Android application contains no GitHub token, GitHub App private key, storage credential, Cloudflare credential, or reusable privileged upload secret;
- failed uploads retain the generated ZIP in the app-private diagnostic outbox while the existing manual Export Diagnostic Bundle path remains available;
- if private storage succeeds but GitHub issue creation fails, the broker writes a pending receipt and `POST /v1/diagnostics/finalize` can retry issue creation using the diagnostic ID + exact SHA-256 without retransmitting the ZIP; Stage A persists that pending receipt identity across app restarts and offers retry before starting a new report;
- the first broker implementation is a Cloudflare Worker under `diagnostic-intake/` with a private R2 bundle store, SQLite-backed Durable Object rate limiter, bounded request/ZIP validation, canonical local-header/central-directory filename checks, server-side SHA-256 recomputation, scheduled 30-day raw-bundle/receipt expiry, and GitHub App installation-token issue creation;
- public GitHub issues contain sanitized build/device/reproduction metadata, diagnostic ID, byte length, server hash, and private receipt reference only; raw ZIP/object keys and pending metadata are not automatically published;
- broker deployment is isolated behind the protected GitHub environment `diagnostic-intake`, while the non-secret public endpoint is supplied separately through the `DIAGNOSTIC_INTAKE_URL` Actions variable;
- GitHub Issue #1 tracks the end-to-end acceptance work and ADR-0017 remains the governing security boundary.

Current verification: phone-test run #19 completed successfully against commit `5a35615691fbdce4f9a73a5fdbf97df2f66de91d`. It passed Worker syntax and broker smoke validation, JVM tests (including diagnostic ID/SHA-256 and stored-receipt retry state), Android/native/DOS assembly, APK-content verification, signature verification, release staging and prerelease publication. The published tag is `phone-test-19-1`. Earlier runs #15-#18 were superseded/cancelled under the new latest-build-wins concurrency policy rather than treated as acceptance evidence.

Remaining gates before RV-0208 can be accepted:

1. provision the `reverievr-diagnostics` R2 bucket and least-privilege GitHub App;
2. populate the protected `diagnostic-intake` environment secrets and deploy the Worker;
3. set `DIAGNOSTIC_INTAKE_URL` to the deployed HTTPS `/v1/diagnostics` endpoint and produce a phone-test build containing that public URL;
4. perform a real Galaxy S9 submission and verify the client hash, server hash, private receipt and created GitHub issue agree;
5. verify failure/retry behavior and that no privileged credential appears in the APK or public issue.

### RV-0414 — retro framebuffer display geometry

State: **draft**

Implemented:

- recognized source modes: 320x200, 320x240, 640x350, 640x400, 640x480, 720x400, 800x600, 1024x768, 1280x1024, 160x144 and 240x160;
- raw source aspect and intended physical display aspect are represented separately;
- Mode 13h/640x400/text modes can be presented as intended 4:3 instead of blindly stretching according to raw pixel dimensions;
- 1280x1024 remains 5:4;
- unknown modes fall back to native source aspect;
- integer-scale calculation exists for pixel-stable intermediate presentation;
- VR shell/HUD resolution remains independent from low-resolution guest content;
- Cardboard remains authoritative for actual per-eye viewport/projection/distortion rather than hard-coding generic 8:9/5:4 eye buffers or a universal supersampling factor.

Remaining gate: connect this geometry to the DOS framebuffer texture renderer and validate pixel/aspect/readability behavior in the Daydream View.

### RV-0415 — bundled DOOM Shareware

State: **draft**

Default-content baseline:

- DOOM Shareware v1.9;
- authoritative distributed payload: original `doom19s.zip`;
- expected byte size: 2,450,688;
- SHA-1 `8d0fbbbeba5ecb692a99f97e55dfb5365cfe5b77`;
- SHA-256 `cacf0142b31ca1af00796b4a0339e07992ac5f21bc3f81e7532fe1b5e1b486e6`;
- fetch helper uses an idgames archival mirror and refuses an unexpected digest;
- fetched binary is ignored by ReverieVR git;
- free release builds include it by default when fetched;
- release builds refuse an accidentally missing archive unless `-PexcludeDoomShareware` is explicitly supplied;
- Android packages the original archive unchanged as `assets/default-content/doom19s.zip`;
- Stage A startup re-verifies the archive and registers the built-in `DOOM Shareware v1.9` DOS module using the `dos-doom-shareware` binding profile;
- the original archive remains under the module's `content/` directory as the checksum-verifiable authoritative payload;
- a separate `runtime/` directory is regenerated from the verified ZIP with bounded extraction and canonical-path traversal rejection;
- the runtime adds generated `DOS.YML`, `DOSBOX.BAT` and `REVERIE.CFG` files without modifying/repacking the distributed archive;
- first launch uses DOSBox Pure `run_path` / `run_input` metadata to run DEICE with the C-drive/default-directory/confirmation sequence, then `DOOMS_19.EXE -d`, then `DOOM.EXE`;
- once `DOOMS/DOOM.EXE` exists, launch preparation deletes the bootstrap batch and rewrites `DOS.YML` to start Doom directly with no installer keystrokes;
- the generated first-run config enables mouse and SB16 SFX at 0x220 / IRQ 7 / DMA 1 while leaving music disabled until separate music validation;
- directory content is now an accepted DOS module content root so DOSBox Pure can mount the generated working tree directly;
- pure-Java tests cover ZIP extraction bounds/path traversal and the first-install/direct-play metadata plans;
- registered/full DOOM data is not bundled;
- the engine GPL and shareware-data license remain separate licensing domains.

Current-environment verification:

- phone-test run #11 passed the complete JVM/Android/NDK build and verification pipeline with the Doom bootstrap present;
- the build fetched the checksum-pinned `doom19s.zip` input before assembly and produced the signed headset/controller APK pair;
- run #11 published prerelease `phone-test-11-1` from commit `a6c06d3b4480b52be6cb6307123f38c4e5f1697d`;
- the published headset APK is `ReverieVR-phone-test-11-a6c06d3.apk` with release-reported SHA-256 `b43a8ea9047f6d76cba70bab2228633a62232e427a73e6585b48e4100d8e2b23`.

Distribution rule:

DOOM shareware is copyrighted shareware, not public domain. The default bundled-content path is for free/noncommercial ReverieVR releases. A paid/commercial distribution must obtain appropriate permission or deliberately omit the shareware archive.

Remaining gates:

- install phone-test #11 on the Galaxy S9;
- validate the DEICE prompt timing and generated runtime installation on the Galaxy S9;
- validate Sound Blaster SFX and decide the later music path without reintroducing SETUP.EXE as a mandatory first-run gate;
- verify E1M1 launch, saves, 320x200-to-4:3 presentation, input bindings, overlay/recovery and sustained thermal behavior.

### RV-0005 — Stage B frame cadence instrumentation

State: **draft**

Implemented:

- allocation-bounded rolling window of the latest 600 Cardboard frame intervals;
- lifecycle/background gaps over one second are excluded rather than misreported as catastrophic frames;
- one-minute Standard-log summaries report average, p95 and maximum frame interval plus counts above 1.5x and 2x the 60 Hz target interval;
- instrumentation is driven from Stage B `onNewFrame`, so shell, media, DOS and native-module modes use the same cadence evidence path;
- deterministic JVM coverage verifies cadence math, slow/severe classification, lifecycle-gap rejection and bounded storage;
- Stage B now keeps the latest battery-temperature broadcast reading and Android 10+ PowerManager thermal-status state outside the render loop;
- the once-per-minute `VR_PERFORMANCE` record correlates those thermal observations with the same cadence snapshot;
- Android versions without thermal-status support and failed/unavailable sensor reads are logged explicitly as `unavailable`, never fabricated;
- pure-Java coverage verifies battery-temperature formatting, thermal-status labels and unknown/unavailable behavior.

Interpretation boundary: these measurements are headset callback cadence, not GPU timer-query results. Battery temperature is the handset battery sensor reported by Android and must not be described as direct SoC, CPU or GPU junction temperature. Android thermal status is a platform throttling/severity signal, not a temperature reading. They are suitable for sustained regression evidence but must not be described as direct GPU render time. Development logging remains disallowed for acceptance evidence because its intentionally heavy diagnostics perturb timing.

Current-environment verification: phone-test run #7 passed JVM tests, `:app:assembleDebug`, `:controller-app:assembleDebug`, native-library APK presence checks and APK signature verification with the thermal-correlation instrumentation present. The pure-Java formatter was independently compiled from the committed blob and produced the expected available, unavailable and unknown-status forms.

Remaining gate: sustained Galaxy S9 headset runs without scrcpy to establish measured acceptance thresholds and observe whether cadence degradation correlates with battery temperature and Android thermal-status escalation.

## Performance posture

The Stage B shell deliberately avoids a general-purpose game engine. Cardboard is configured for OpenGL ES with Vulkan and Unity integration disabled. The shell avoids per-frame gaze/button-geometry allocation and reuses its UI bitmap/texture storage instead of allocating a new 1024×768 bitmap for every hover change.

No performance/thermal acceptance claim exists until sustained Galaxy S9 testing is performed.

## Quality-of-life baseline

The project backlog includes remembered global comfort preferences, universal recenter/seated recovery, scalable/high-contrast UI, captions/visual audio alternatives, flexible one-controller/remappable input, reduced-motion behavior, controller calibration/reconnect handling, quick access, nonblocking notifications, optional session reminders, and research-only camera peek.

Automatic convenience behaviors remain user-toggleable unless required for recoverability.

## Build environment and phone-test release

The interactive execution environment still does not expose a local Android SDK/NDK/ADB stack. Explicitly authorized GitHub Actions now supplies the reproducible cloud Android build environment instead.

Phone-test run #11 completed successfully from commit `a6c06d3b4480b52be6cb6307123f38c4e5f1697d` and published prerelease `phone-test-11-1`. The headset APK is a debug-signed sideload build for reference-device validation, not a production signing identity. Future phone-test builds may require uninstall/reinstall until persistent protected test/release signing is configured.

No Galaxy S9, headset, optical, Bluetooth, thermal, or comfort validation has yet been claimed.

## Next exact action

1. install the headset APK from GitHub prerelease `phone-test-11-1` on the Galaxy S9;
2. launch Stage A and confirm ordinary Android startup before entering the headset;
3. confirm **DOOM Shareware v1.9** appears in the DOS library, launch it once, and observe the automated DEICE/bootstrap path through to `DOOM.EXE`;
4. exit and relaunch DOOM to verify the second launch bypasses installer automation and starts the installed game directly;
5. verify Doom mouse/head-turn, movement/fire bindings, Sound Blaster SFX, overlay pause/recovery and E1M1 presentation;
7. test Stage A physical Daydream pairing and live controller input;
8. install the companion APK on a second Android phone and validate paired-phone RFCOMM control plus controller-phone battery telemetry;
9. enter the Daydream View and validate stereo/head tracking/gaze/Select navigation with each available input source;
10. walk through the first-run calibration pages;
11. choose and play a known-good local flat video, verify play/pause/back, then repeat with a mono equirectangular 360° sample;
12. background/resume during playback to exercise SurfaceTexture/decoder reattachment;
13. launch `scripts/scrcpy-reverie.sh` or `scripts\\scrcpy-reverie.bat` over USB and verify Stage A can be operated remotely while a controller source remains connected;
14. enter Stage B and verify the stereoscopic output remains visible in scrcpy while the physical phone display stays on in the headset;
15. repeat a representative media/control flow under scrcpy for diagnostic capture, then close scrcpy;
16. perform sustained frame-pacing/thermal acceptance **without scrcpy running**;
17. capture any build, controller-axis, phone-controller, optical, scrcpy, media-orientation, decode, UI-scale, frame-pacing, or thermal defects for the next repair pass.

## 2026-10-12 — Second layer of details on the three Home backgrounds

Source pass adds stationary deterministic low-poly geometry in the three existing scene presets without renaming their persisted IDs: birch room trim, framed art and console props; forest canopy silhouette depth, stones and meadow blooms; beach wavelets, sand ripples, dune grass and shells. Each scene conditionally draws only its own detail meshes and all meshes are allocated once, with a no-new-texture/no-shader design and JVM vertex-budget and central menu-clearance tests. See `docs/records/HOME-ENVIRONMENT-DETAIL-LAYER.md`. **Not yet Galaxy S9 visual/performance accepted.**

