# Blood Orange: A Thousand Dracs — construction bill and incremental production plan

**Owner direction:** 2026-12-10 Alaska. **Status:** planning only; all implementation gates OPEN.
**Baseline:** 5ef28e1ced5c74f715a18b0d18feff45e8d44a4f.
**Authority:** [game and forty-level catalog](BLOOD_ORANGE.md), [native handbook](../native/README.md), [native ABI v1](../native/API_V1.md), [execution contract](EXECUTION_CONTRACT.md), [sustained development contract](SUSTAINED_CONTINUOUS_DEVELOPMENT.md), [issue #11](https://github.com/mrcalzon02/ReverieVR/issues/11).
**Goal:** a compact, finished native FPS in the single ReverieVR APK. Daydream first; ProxyVR uses the same native module when that host is verified. No independent engine runtime, required companion APK, Doom assets, or new device-specific input stack.

## 1. Locked scope and art target

Forty authored levels, four chapters of ten. Weapons and ammunition reset at 01, 11, 21, 31; carry within a chapter. Story unlocks and saves persist. Thirteen distinct arcade weapons. Betrayed orange father, daughters' 1,000-drac bounty, Johnny Apricot, Grapes and Mr Prune's Plum family. Deadpan mafia dialogue against exaggerated cartoon action. All final character names, exact ending, health/armor reset behavior and numeric balance not supplied by owner remain undecided; do not overwrite them with assumptions.

Owner's visual target is high saturation, high plasticity, expressive vintage rubber-hose cartoon form combined with high-energy shonen action timing (the Dragon Ball Z / Steamboat Willie comparison is visual direction, not permission to reuse their characters, models, music or frames). Original fruit-specific faces, rounded glossy bodies, elastic limbs, broad eye/brow/mouth poses, graphic highlights, strong silhouettes, squash/stretch, speed streaks, stylized impact stars, pulp/juice splashes and comic smoke. No realistic gore, muddy photorealism or constant flashing. Noir story and art-deco inspired streets, but bright and readable materials. Favor compact low-poly geometry and baked/atlas highlights, not expensive physical-material rendering. Character animation must not introduce camera shake by default; preserve game collision and timing during squash/stretch. Shared visual language: warm orange/gold family, grape purple/wine, plum violet/black; distinguish by shape and contrast as well as hue. Chapter palettes: city neon/art-deco, industrial copper/jam, civic and rural greens, estate gold/violet. Draft palette and character sheets require owner review.

## 2. Construction bill — systems

All quantities below are initial production estimates or minimum design targets, not evidence of completed assets. Add or adjust only to improve playability and consistent style; avoid mandatory complex mechanics.

| ID | Build item | Minimum construction/acceptance |
|---|---|---|
| SYS-01 | Native module lifecycle | ABI-v1 descriptor, create/destroy, pause/resume, update, prepare/render, GL recreation, prepare_exit; no shell API forks. |
| SYS-02 | Simulation | Deterministic seeded state, bounded timestep, stable entity IDs, event queue; update once per frame, never per eye. |
| SYS-03 | Camera and controls | Host-normalized pointer ray, movement axes, primary fire, secondary contextual use, weapon quick-select; resolve actual binding availability with host before choosing mapping. One movement owner; no double locomotion. |
| SYS-04 | Level representation | Versioned authored map schema, sector/room geometry, wall/floor/ceiling, elevations, portals/doors, triggers, entity placements, objective and exit. Bounded parsing, fail visibly on malformed maps. |
| SYS-05 | Collision and navigation | Swept player collision, wall slide, steps/ramps/stairs, stable floor height, door blockers; avoid getting trapped, no walk through geometry. Enemy route graph. |
| SYS-06 | Renderer | Shared GLES2 math/GL helpers, batched static geometry, texture atlases, billboard or low-poly character animation, depth and visibility; original assets. One level resident, stable resource lifetime. |
| SYS-07 | Combat | 13 data-defined arcade weapons: basic single shot, melee, wide burst, auto, precision, heavy auto, throwable slow, rocket, salvo, hand cannon, persistent slow patch, penetrating disc, cone knockback. Damage/feedback/limits are simulation values only. |
| SYS-08 | Opponents | State machine: idle/patrol, alert, approach, attack, stagger, defeat; telegraphed attacks and readable reactions. Test fixed seeds. |
| SYS-09 | Pickups and progression | Six ammo families (seeds, pulp shells, heavy pits, jam jars, rockets, rind discs), health, optional armor, keys, weapon pickup, chapter reset, per-level secrets and counters. |
| SYS-10 | Objectives | Reusable key/door, find evidence, defeat boss, reach exit, activate mechanism; no mandatory secret or random drop. |
| SYS-11 | Persistence | Versioned bounded native save via host slots; exact ammo/weapon/level and objective flags, chapter transition idempotency, failed-save retry, corruption recovery. No raw external path. |
| SYS-12 | Menus and HUD | New game, continue, unlocked chapter/level replay, difficulty, controls, accessibility, pause/restart, objective, health, ammo, selected weapon, results, credits. Multi-tab settings and host-owned Quick Menu/recovery. |
| SYS-13 | Audio and dialogue | Existing shell feedback services and approved audio pipeline; spatial or fallback sound, original intro narration, subtitle and volume controls, normalized sounds; do not add arbitrary ABI IDs. |
| SYS-14 | Content authoring | Master town map, level metadata manifest, editable sector layout source, conversion/validation, deterministic route and resource tests, preview/capture, asset license/hash manifest. |
| SYS-15 | Build and delivery | ARMv7/ARM64 production module, scoped asset admission, identity matrix and launcher registration only when real library/assets exist, actual APK/install/recovery; existing signer/updater unchanged. |
| SYS-16 | QA | Host simulation tests, actual GLES frame captures, Android integration, Daydream physical test, thermal/performance and comfort, later ProxyVR mono test. |

## 3. Construction bill — art and media

| Package | Initial deliverables | Reuse rule |
|---|---|---|
| Art bible | 1 palette/shape sheet, 1 material/lighting sheet, 1 line/animation sheet, 4 chapter palette cards | Approve style with actual production-render frames before bulk art |
| Named cast | Orange father, each daughter (number/identities open), Mr Prune, Johnny Apricot; at least 1 grape captain and 1 lieutenant | Original front/side/back silhouettes, facial expressions, scale and color reference |
| Enemies | Proposed 6 base archetypes: grape street thug, enforcer, ranged sharpshooter, heavy bruiser, plum guard, elite family lieutenant; 4 chapter climax encounter profiles | Use silhouette/pose plus palette; distinct behavior not just recolors |
| Character motion | Idle, walk, attack, hit, stagger, defeat, alert, turn; boss-specific telegraphs | Reuse animation rig/atlas when compatible; do not alter collision on animation |
| Weapon art | 13 pickup silhouettes/models, 13 first-person representations, 13 HUD icons, 13 fire/idle/recoil presentations | All weapon designs readable without text; distinct VFX, no real weapon dependency |
| Pickup art | 6 ammo families, health, key variants, optional armor, exit/objective/secret markers | Shared atlas, color + shape |
| Effects | Splat, seed trail, pulp burst, jam patch, rind trail, rocket bloom, impact stars, dust/smoke, cartoon defeat | Pooled bounded effects; optional flash/reduced motion |
| Modular environment kits | City street/sidewalk/façade; residential; art-deco towers; theaters/hotels; factory/packing; cold storage/warehouse; rail/dock; sewer/bootleg; civic; farm/orchard; winery; estate/garden | 12 initial kits, each with architectural modules, doors/stairs, material atlas, readable props |
| City dressing | Signs, crates, barrels, fruit stalls, vehicles, lamps, hedges, rail infrastructure, pipes, furniture, office and theater props | Build shared catalog with variant palettes; geometry collision separately tagged |
| World maps | 1 master town map, 40 distinct authored floor plans, 40 playable level packages, 40 entry/exit records, 40 objective records and at least one optional secret per level | Keep shared coordinates/landmarks and explicit adjacency; do not count copied maps as unique |
| Story | Opening Mr Prune monologue, 4 chapter intro cards, 40 mission briefings/objective texts, 4 chapter endings, final confrontation/credits | Original script; final narrative outcome needs owner approval |
| Audio | 13 weapon identities, pickup/dry-fire/door/exit/UI cues, enemy reaction and footstep families, at least 4 chapter ambience beds, music/narration as approved | Licensed or original; normalize and route through host; subtitles for narration |
| UI | Logo, chapter cards, 13 weapon icons, 6 ammo indicators, high-contrast HUD, menu controls, progress/results, credits | Readable in stereo and 16:9 projected view; no fine-print dependence |

## 4. Level authoring procedure

Master layout: organic, terrain-led and historically layered, not a rectangular district grid. Establish river meanders/floodplain, asymmetric ridges and terraces, old crossings, inherited property lines and orchard tracks; grow the market settlement around them. Add later boulevards and towers, rail cuts and riverfront industry, mixed-use infill, irregular suburban ribbons and agricultural/estate parcels. Retain the campaign's broad district relationships without rigid boundaries. Local grids may contrast with older winding lanes; do not impose a town-wide grid or equal-size blocks. Construct in layers: terrain/water; historical routes; parcels; development eras; service/underground links; authored level connections. Require visibly irregular footprints and block sizes, justified slope/crossing relationships, recognizable landmarks, loops and shortcuts; avoid arbitrary procedural noise. Exact master street plan and contours are still to be authored. The owner rejected the prior rectangular conceptual diagram; it is superseded. Use the canonical 01–40 table in BLOOD_ORANGE.md as the unmodified level list. Every map packet must have: ID/chapter, street/block and footprint references, annotated top-down layout and elevations, matching spawn/exit and transition, critical route and loops, enemy placement and objective state, weapon/ammo/health placement, optional secret, collision and nav checks, asset dependencies, story/ambience, replay seed and actual render evidence. World scale coherent; interiors fit footprints or use explicit transitions. Door and gate rules simple; all necessary keys accessible. Levels can have separate loading boundaries, not a continuous open world. Vertical layouts such as high-rises, theaters and factories must genuinely have traversable distinct elevations, not flat scenery. Build blockout first; approve navigation before dressing. Batch levels in groups of at most five, testing each before proceeding.

## 5. Incremental construction sequence

| Pass | Gate | Deliverable and exit test |
|---|---|---|
| P00 | G01 | Verify baseline, actual native APIs, renderer/input/save ownership, package naming; author first room graph and original art sheet; no inert launcher. |
| P01 | G01 | Minimal actual simulation + level 01 collision, movement, ray, Splat Pistol, Bare Peel, grape thug, health/ammo, door/key, exit; host deterministic replay includes failure/retry and a victory. |
| P02 | G01 | Native module lifecycle, real GLES geometry, first-person weapon and character art; capture same state per eye; GL recreation and prepare_exit retry; build and run actual development module, not a substitute. |
| P03 | G02 | Town block map and content schema; level 01 complete; versioned save, explicit chapter-boundary inventory reset, 40-level progression data and diagnostics; prove all four starts/36 ordinary transitions with production transition code. |
| P04 | G02 | Levels 02–05 downtown; Double Squeeze, Juicer, key/evidence objectives; distinct layouts, fair ammo and valid exits. |
| P05 | G02 | Levels 06–10 Vine Street/towers/theaters; Long Stem, Pulp Fiction, chapter climax; full chapter I replay, defeat/retry and unlock II. |
| P06 | G03 | Levels 11–15 industrial, chapter II clean starter; packing/press/jam/cold/rail, Pulp Sweeper, Jam Jar; verify vertical catwalks and resources. |
| P07 | G03 | Levels 16–20 docks/sewers/bootlegging; Jam Cannon, Fruit Salvo; chapter II end-to-end and unlock III. |
| P08 | G03 | Levels 21–25 western district/civic/hotel; chapter III clean starter, Rind Reaper, Ex-Squeeze-Me; use distinctive district layouts and encounter replay. |
| P09 | G03 | Levels 26–30 suburbs/farms/orchards/cellar; Rocket Pomegranate, chapter climax; prove third chapter replay and unlock IV. |
| P10 | G04 | Levels 31–35 orchard/vineyard/ridge; chapter IV fresh arsenal; varied pickups, long sightlines and bounded visibility; verify traversal. |
| P11 | G04 | Levels 36–40 estates and finale, approved narrative ending; complete all 13 weapon identities and all 40 levels, clean campaign replay to credits, checkpoint restart/replay. |
| P12 | G05 | Final menus, accessibility, subtitles, audio normalization, difficulty/resource tuning; real installed module with no silent missing asset, safe pause/return, save/reload/recovery. |
| P13 | G05 | Real ARM APK build/package checks, installed Android replay, physical S9/controller acceptance and thermal/frame pacing; existing games regression; updater continuity. ProxyVR when shared host is available. Release only on applicable release gates; do not claim hardware proof from emulator. |

Weapon introductions are provisional examples and can vary between chapters; they are not global unlocks. Each chapter must be winnable with its own available pickups. First implementation starts at P00/P01, not mass production of assets, new renderer redesign or completion claims.

## 6. Evidence and checkpoint rules

For every pass: record baseline SHA, source changes, test command and exit status, fixtures/seed, actual pre/post state, artifacts/hashes and independent GitHub readback. For each actual level record first legal exit from fresh level state, no-secret route, loss/retry, save/resume and screenshots; at chapter starts verify no prior weapons/ammo, and ordinary transitions preserve inventory. Test all 39 cross-level transitions, all four chapter starts, full fresh campaign, invalid save and failed save recovery. Preserve shell ownership, native docs sync and ABI checks if mapped shared contracts change. Run relevant host probes and Android build when available; a synthetic fixture is not an installed game. Performance targets provisional: profile p50/p95/p99 frame times, memory, stalls and thermal on S9; aim for sustainable 60 fps without reducing simulation cadence or sacrificing legibility. Keep draw calls, mesh sizes, animation, effects and resident assets measured rather than imposing unsupported budgets. Actual screenshots of both eyes; separate mono capture when ProxyVR exists. No additional CI dispatch without authorization. Main development branch follows project contract; isolate major risky divergence if owner policy requires and do not merge unrelated work.

## 7. Explicitly out of scope until core completion

Multiplayer, open-world streaming, complicated economy/skill trees, realistic firearm simulation, vehicle driving, complex stealth, persistent NPC schedules, advanced physics, high-cost rendering. Wii controller development belongs to the platform, not Blood Orange. No asset copying from Doom, anime or film franchises. No requirement to wait for ProxyVR before building the game.

**Current state:** specification only. No playable level, source implementation, final models, audio, APK or runtime test exists as a result of this plan. Next action: inspect a current native module and implement P01 production simulation with a level 01 authored room graph and runnable host test.
