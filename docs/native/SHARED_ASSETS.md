# Shared native asset library (version 1)

**Implemented in source; APK/headset acceptance pending.** ReverieVR's common `native/shared/v1/` contains sixteen compact owner-generated surface textures, three curated BWM1 models, and four PSX-style panoramic horizon textures. These are actual reusable *asset bytes*, not an imaginary common GPU texture memory across different native applications. The source-authoritative manifest `shared-assets/catalog-v1.json` gives each asset a stable logical ID, exact relative path, Git blob hash and license/consumer metadata.

## Sitka municipal dock geometry

The registered Sitka module can read `sitka/coast/crescent-deck.sitkam` through one exact private asset grant, capped at 131,072 bytes. The signed package stages its SHA-256-checked mesh alongside the 16 NOAA/USGS tiles. The horizontal dock footprints come from the City and Borough of Sitka. Nine game vessels use municipal slip positions. Their fittings, mooring lines, cargo activity, deck height and water treatment are authored game content. [Crescent Harbor source and route](../../data/sitka/geography/crescent-harbor/README.md)

Crescent's separate `sitka/coast/crescent-buildings.sitkash` grant is private
to Sitka and capped at 8,192 bytes. The APK includes the independently licensed
building database and its notice. Native startup checks the database CRC before
adding it to the static dock render mesh. Missing or damaged building data
leaves the municipal walking deck usable.

## Current runtime contract

- The single ReverieVR APK packages each common file **once**. The host's existing read-only `read_asset` callback resolves it from verified game content or APK baseline; module access is explicitly allowlisted in `reverie_native_shared_asset_catalog.h`. Game IDs outside that opt-in list receive zero access. No new ABI, Java permission, remote endpoint, second APK or dynamic library loader.
- Breakwater currently loads all sixteen authored PNGs into its one 128×768 GLES2 sprite/material atlas (384 KiB RGBA8; one upload per GL context, no additional draw call) and reads the three BWM1 defense prop meshes; its two owner-specific boat/APC models stay game-private. If a shared path is unavailable in an older verified content pack, Breakwater can attempt its historical private name, but the old APK files are no longer duplicated.
- Omega Front now deliberately loads concrete and steel from the same shared PNG paths, eliminating two older distinct material files. Its 2D tactical engine and its other art remain unchanged.
- Red Ledger and the Test Chamber have exact-path access to curated assets but **do not yet have consumers for BWM1 models**; BWM1 is not `.rlprop`, `.obj` or general-purpose glTF. Never display unsupported model loads as working.

## Cross-repository source consumption

Other authorized internal game repos may use this as a **versioned source library**: pin a ReverieVR Git commit and a manifest blob, select only the needed IDs, verify blob bytes, licenses and formats, and materialize them only into the final target build. Do not blindly git-submodule or archive the entire large repository; do not publish purchased full source packs or unlicensed derivatives. A build that imports selected files remains offline at runtime. Cross-repo *source* references alone do not save download space if standalone APKs independently bundle the same bytes.

A future install-once cross-game **runtime** cache would require verified signed shared-pack manifests, immutable content addressed by SHA-256, reference counts, atomic mount/swap/rollback, dependency handling and offline verification before game launch. Android different packages cannot access each other's private storage by path. This cache is **planned, not implemented**, and does not supersede the existing single-APK product rule.

## Acceptance

`python3 scripts/verify-shared-native-assets.py` checks twenty-three exact source files, Git object hashes, available SHA-256, PNG/BWM signatures, bounds, no old duplicate package paths, and reference wiring. `bash scripts/verify-breakwater-visuals.sh` adds the shared verifier to existing Breakwater host tests. Run native asset-scope source regressions, Omega texture asset checks, the existing Android/NDK build and installed headset tests. The two removed Omega PNGs total **14,834 uncompressed source bytes**; compressed APK/network savings are not measured and may differ. No extra draw pass or runtime texture upload is introduced by the shared namespace itself.

The native-doc drift guard now maps both `reverie_native_shared_asset_catalog.h` and `reverie_native_asset_scope.h` to this standard for same-commit source changes, keeping per-game permission expansion reviewable.

## Android acquisition fixture and companion packaging repair — 2026-11-04

The legacy companion **test artifact** now stages all sixteen shared textures, three shared generic BWM1 props, and two owner-private boat/APC models through a Gradle `Sync` task. Its staging output no longer retains old private copies after incremental builds. The existing Android emulator workflow checks all twenty-one exact ZIP asset entries and rejects reintroduced duplicates. Breakwater's real model-pack instrumentation fixture uses the three canonical shared paths and the two unchanged private paths. Omega Front's historical verified-content fixture includes only its two shared concrete/steel PNGs, maintaining the same **141-file inventory**, not sixteen redundant coastal materials.

The legacy Java `RvPackInstaller` now admits only explicitly enumerated shared paths for four opt-in game IDs, matching the native catalog's material vs. model permissions. This does not add a globally mounted cache, does not grant all games arbitrary shared files, and does not change the one-main-APK release policy. Package recovery remains signed catalog-/digest-verified, per-game, and separate from authoritative native game code. `scripts/verify-shared-native-assets.py` also checks these source and CI wiring invariants. Android emulator completion, final APK ZIP readback and S9 stereo/thermal testing are **not yet observed**.

## Second owner-generated material expansion — 2026-11-04

Ten new owner-directed diffuse tiles (dock planks, mossy seawall, corrugated roof, camouflage netting, diamond-plate deck, trench soil, reinforced concrete, crate planks, riveted bulkhead and beach pebbles) are each committed as an indexed-palette 64×64 PNG alongside the original six in the same `native/shared/v1/materials/coastal/` namespace. They add **33,396 source bytes** before APK compression. Breakwater's bounded existing PNG decoder converts all 16 to RGBA only during native game creation; one enlarged 128×768 GLES2 RGBA atlas (393,216 bytes) is uploaded once per GL-context creation, retaining nearest filtering and no per-eye image decoding, GPU binds or new shader. Every tile is mapped to a real 3D fortification or height-meshed shore region across Shingle Bay, Iron Quay and Blackcap Island: anti-slip battery deck, bunker concrete cheeks, corrugated defensive roofs, sidewall seawall blocks, ammunition crates/camouflage covers, rear steel bulkheads, rear soil and side pebble patches, and dock approach sections. Old procedural fallback remains for damaged/missing tiles and leaves earlier game content valid. These are UV/art-only surface treatments, **not** new cover colliders or gun hitboxes.

The source high-resolution image generation files are preserved outside the APK (conversation assets and the user's Drive folder [Breakwater Shared Material Sources](https://drive.google.com/drive/folders/1Z_vqO-jRM6KVkEXkqpEAlnmPRhwi51fO)). The reusable Git blobs are verified by exact bytes and SHA. New assets extend v1 additively; existing six PNG blobs and three generic model blobs are unchanged. Cross-repository inclusion still requires a pin, format/read-permission review and actual consuming-game implementation. Android/NDK build, installed 16/16 tile load evidence, stereoscopic S9 rendering and performance acceptance are **not** established merely by this source commit.


## Sitka harbor upgrade desk asset boundary (2026-11-05)

The unregistered Sitka native module may additionally read the **single
exact** private asset `sitka/harbor/shops.txt` (maximum **4,096 bytes**).
No wildcard harbor directory or external path is permitted. The authored
record must carry vetted EPSG:32608 provenance, the matching terrain
origin and up to five individually named Site entries. Each reference
must resolve to an already-authored shoreline building, shack or pier
with a dry, accessible interaction position. The actual city Harbor
Department documents its public office at 617 Katlian Street beside
Thomsen Harbor; the other municipal harbor points are **optional in-game
service desks**, not further asserted physical government offices.
The corresponding CPU native tests reject unknown harbors, duplicate
IDs, invented feature references, invalid origins and unearned
purchases. Missing approved geo data produces **no harbor shop**.
This game-private read grant introduces no shared assets, native ABI
changes, Android permission, user GPS or network access.

## Sitka shore-layout asset scope (source-only, 2026-11-04)

The unregistered `sitka` prototype may read exactly `sitka/shore/waterfront.sitkash` (maximum 65,536 bytes). This is **game-private authored geometry**, not a shared asset grant, arbitrary file read, bundled city dataset, or claim of real Sitka footprint coverage. Cross-module reads, alternate extensions, traversal and unknown shore paths remain denied. The file is intentionally optional until approved projected-metre source features and provenance are staged.

## Shared 360° horizon panoramas — 2026-11-04

Four user-directed original 1774×887 generated panoramas (Shingle Bay, Iron Quay, Blackcap Island, Stormwatch Point) and archival 1024×512 variants are retained in [Shared VR Horizon Panoramas v1](https://drive.google.com/drive/folders/14eKJ4EY-h3HOIL4gzokFRg6hUWueAAt0). The **actual runtime PNG bytes** live once in the common APK under `native/shared/v1/horizons/` as the archived 1024×512 indexed PNGs (total 295,062 bytes); the Git SHA-1, content SHA-256, format, dimensions and consumers are pinned in `shared-assets/catalog-v1.json`. Left/right edges of the runtime panoramas meet for continuous 360° sampling. These are authored artistic panoramas, **not** real photogrammetry, geolocated Sitka mountains, surveyed shoreline polygons, or legally reusable public-domain images.

The reusable, module-independent `reverie_native_horizon_geometry.h` constructs a fixed 32×12, 2,304-vertex unit sphere once per GLES context, with the top 1,152 vertices contiguous for a sky-only option. `reverie_native_horizon_gl.h` loads only these four exact source-approved paths through the host's existing bounded read_asset service (131,072-byte cap per exact horizon path) and the existing compact PNG decoder with an explicit 1024px-width opt-in. All ordinary decoder callers retain their 512px-width bound; PNG CRC and 2MiB inflated-data limits remain unchanged. A single small GLES2 texture draw per eye uses camera rotation without camera translation, far-depth sky output, no depth writes, and GL state restore. Missing/invalid optional panorama files retain the older procedural sky in Breakwater rather than stopping gameplay. There is no per-eye PNG decoding or generation, no new native ABI, and no network at runtime.

**Breakwater** opts into nearest-neighbor horizon sampling to keep the authored PSX pixels crisp instead of smoothing enlarged texels, and chooses its matching panorama for all four theater IDs and draws 3D mountains, coast, boats, waves, combat and HUD over it; the previous procedurally colored sky remains an offline fallback. **Sitka** takes the upper cloud band from Shingle Bay, extends its sky color below the horizon, and draws it behind the practice waterfront and the deck-height Crescent view. The mapped land, dock footprints and game water draw in front of this distant atmosphere. The other named games receive exact-path permission for future approved consumers, **not** a claim that their renderers have been migrated.

Verification: `native_horizon_geometry_test.cpp` covers finite sphere positions, full 360 wrap, UV bounds and 1,152-vertex sky-only hemisphere with host GCC/Clang; `scripts/verify-shared-native-assets.py` checks four additional exact PNG blobs and size/path/consumer rules. Actual native-module Mesa GLES shader/decode, stereo screenshot readback and context-recreation checks pass. Android debug ABI/package checks passed in run 42326583066. Physical-headset stereo/clarity, sustained phone thermal behavior and unified ReverieVR APK release acceptance remain open.


### Horizon clarity validation — 2026-11-06

The four packaged 1024×512 PNGs are the exact archived variants recovered from the approved Drive folder, with identical left/right edge pixels and manifest hashes; no AI upscaling or sharpened replacement art was generated. Old 512px runtime duplicates are removed, and native/Java/package allowlists use the new exact filenames. Decoded RGBA storage is 2MiB per image, 8MiB for four retained CPU images plus GPU copies (previously 2MiB per set). No extra draw call or per-frame decode is added. The original 1774×887 masters remain archived. `native_horizon_assets_test.cpp` verifies exact dimensions, seam equality, decoder opt-in, retained default bound and corrupt-CRC rejection. Actual Mesa GLES tests load all four larger images and recreate the context successfully; physical phone memory/thermal/clarity acceptance remains open.


## Private immutable Lantern Desk terrain tiles — 2026-11-20

The canonical Ministry of Intelligence native module has a **read-only,
game-private** grant to ten exact APK paths under
`native/lantern/terrain/tiles-00.ltpack` through `tiles-09.ltpack`, each
exactly **288,032 bytes** (one 32-byte LTIL v1 header and 100 immutable
2,880-byte tile records). There is NO `native/shared/v1` access added,
no wildcard loading, no arbitrary filesystem path or second APK, and no
access for Iron Sight or another native game. The native host rejects
other suffixes, out-of-range groups, path traversal, unsupported
version/checksum and wrong byte counts before returning a tile.

The one-time 1,000-location terrain library contains sealed 33×33
heightfields, 16×16 navigation-cost masks, roads, permanent structures,
foliage and twelve anchoring waypoints per tile. A war's **separately
persisted mapping** chooses where each tile lives; a different capture
time never rolls new terrain. The source/war simulator must add dynamic
units, camps, damage and weather in separate layers. The binary packs
are committed assets and are not regenerated during scene/eye rendering.
The pure native tests compare every tile's checksum and spatial metadata;
Android JNI tests remain a separate actual-package gate.
