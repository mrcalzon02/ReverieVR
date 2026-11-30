# Ministry of Intelligence: Lantern Desk — completion guide

**Project ID:** `ministry-lantern-desk` • game • **Gate status: source reconciled; acceptance gates remain open**

## Evidence baseline
November 16: saved loupe/evidence. November 23 source already implements fixed 512px permanent-terrain photography, weather layers and persistent pins/comparison; the 16×16 film is a legacy fallback. November 25 source increases genuine terrain capture to 1024px, normalizes world-to-pixel and GPU coordinates and distinguishes vehicle/tent footprints. Runtime and blind-recognition acceptance are pending.

## Authority and entry points
- [Native game project pointers — RV-GAME-02 Ministry of Intelligence: Lantern Desk VR](../NATIVE_GAME_PROJECT_POINTERS.md) (the old WAR_WITHOUT_END pointer is Omega Front, not Ministry authority)
- [LTIL permanent terrain contract](../../../data/lantern/terrain/LTIL_V1_SOURCE_OF_TRUTH.md)
- `docs/project/INCREMENTAL_DEVELOPMENT_PLAN.md`
- Production anchor: `app/src/main/jni/native/recon_projects_module.cpp`
- Existing diagnostic/probe (read its documented arguments before running): `scripts/verify-recon-persistence.sh`

## Translation bridge — audited 2026-11-29

Baseline: main `85e1ceaeaadf8746e32bfe9541c21b40fd51e3a8`; published Phone Test #2152, source `6afb9a9ae1115e5c84154fa539a44f167c28b51e`. This is a source-grounded design/implementation roadmap, not a new runtime or acceptance claim.

### Reuse and gaps

- The live board starts with Rail Approach, Orchard and River Crossing, each with two alternating authored conditions. Filing each opens one late Freight Depot assignment on sealed tile 0521, photographed at tick 3000. It cannot repeat once filed. The four report choices and fixed scoring deltas are unchanged. The desk grades the developed historical plate using the private observation from its capture snapshot; `ObservedCase` remains only for legacy fallback, and `NextSortie` toggles the visited sector. This is tutorial behavior, not autonomous war.
- The production photo path stages registered 1024x1024 near-nadir plates from sealed permanent LTIL tiles 0237/0379/0240/0521, scene geometry, foliage/structure occlusion, moving units and weather. `CapturedWorldPlate` uses `AuthoredStarterOrders` and three fixed timestamps. `StagePhotographicEvidence` uses fixed camera grime/noise and development tier; purchased camera progression is not wired. Preserve genuine capture, normalized loupe coordinates, immutable negatives and logged fallback behavior.
- LTIL has exactly 1,000 permanent physical tile identities, ten packs. `lantern_warfront_state.h` implements a checked LWAR v1 campaign codec, seeded location mapping, logical clock, up to 512 timestamped orders and historical snapshots. It is not yet the live module's authoritative save/collection source. Do not reroll terrain on capture, or claim all 1,000 locations are populated.
- The shared recon 128-byte checkpoint supports legacy versions; Lantern V4 stores a 16x16 pin bitset (up to 12), crop and sector history. Lantern V5 uses two reserved bytes only for a filed historical observation and submitted assessment, validating their exact settlement without replaying the legacy answer table. Lantern V6 uses the same footprint for the fourth assignment and its completion, retaining V1–V5 reads and Forward V3. Tutorial photographs are still reconstructed deterministically; durable arbitrary historical plates and world identity remain pending. Preserve legacy saves and Iron Sight isolation.
- Production input focus/rearm, single staging outside per-eye render, native host save lifecycle, offline operation and unified APK/updater are constraints, not replacement targets.

### Incremental work packages

1. **T01 — live historical world adapter.** Retain existing three-sector tutorial explicitly. Wire a bounded campaign instance into the live module; assign terrain once, schedule timestamped orders independently of user reports, call Campaign::Snapshot at mission capture, and grade against that exact historical snapshot. The late Freight Depot sortie exercises a third timestamp and fourth permanent location without starting a second binary cycle. Do not replace the photo renderer.
2. **T02 — durable evidence and campaign state.** Introduce versioned transactionally consistent world, missions, photo metadata, evidence IDs, annotation and settlement records. Preserve V1–V4 legacy reads. Archive immutable developed plates or reconstruct with versioned parameters and verified identity; do not rewrite negatives when war state changes. Failed saves retain state and retry without duplicate rewards; reject corrupt/mismatched generations. Bound caches and handle LWAR order-capacity exhaustion explicitly.
   The rail regression compares an on-time and delayed column on the same tile and capture tick, advances the world before filing, and reopens the one-time settlement. The separate Freight Depot regression exercises its fourth location/timestamp through normal inputs, save/reopen and one-time settlement. No arbitrary-world checkpoint is claimed.
3. **T03 — operational day and asset roster.** Add compact seated assignments/briefing, asset availability and travel/collection/return, bounded work clock, debrief, explicit day rollover and durable saves. Photography count depends on actual mission outcomes, not a guaranteed puzzle quota.
4. **T04 — knowledge and collection.** Add dated scout/commando reports, radio/analyst estimates, maps and dossiers. Evidence has provenance, quality, location uncertainty and age; player-facing projections contain no truth labels, hidden identities or clear verification plates. Keep collection uncertainty distinct from analyst confidence and institutional trust.
5. **T05 — reports and economy.** Make report claims cite evidence and pins, distinguish absence/unreadable/unknown/unreviewed, evaluate visibility and truth, settle rewards exactly once, and add bounded upgrades. Existing four assessments survive as tutorial presets.
6. **T06 — independent command.** AI formations and logistics advance without player reports; information affects friendly estimates and decisions rather than granting direct battlefield control. Record causal effects separately from credibility.
7. **T07 — physical analyst desk.** Improve readable map, radio, dossier, archive and report interaction while preserving normalized ray/touchpad focus rules. Shared simulation independent of presentation; larger campaign and co-op are separate qualification scopes.

### Verification and boundaries

The source audit identified G01/G02 technical progress, not gate closure. November 25 record documents genuine 1024 capture, 151 ms GCC/127 ms Clang hosted capture times and registered stereo/save checks. These are not phone frame times or independent recognition proof. November 26 #2152 record documents 20/20 installed hub tests, actual native captures and integrated CI. Physical Galaxy S9/Daydream acceptance remains open. Preserve the ordered SCD gates and existing release policy; do not equate an implementation plan or a visual diagnostic with a release-blocking failure.

For T01/T02, use existing recon native GCC/Clang EGL/GLES checks and Android installed-game tests; require independent world progression, fixed terrain across capture/reload, snapshot/report identity, no truth leak, one-time settlement, legacy save compatibility, corruption recovery, and shell neutral rearm. Visual changes require actual raw plates, desk/zoom and both-eye captures, with source provenance. No extra workflow, separate APK or unrelated game changes.

## Ordered gates
### G01 — Replace coarse reconnaissance imagery with identifiable aerial photographs

**Implementation:** Trace actual image generation, display/upload and save paths. Build high-resolution top-down/oblique reconnaissance views consistent with the approved camera perspective, preserving identifiable terrain, buildings, roads, vehicles, vegetation and civilian lookalikes. Use actual scene-derived render or licensed authored layers, not a few colored blocks. Keep hidden classification separate.

**Does it work?** At best camera setting, blinded reviewers can identify intended visible features in multiple varied cases without labels revealing truth; imagery is recognizable at desk distance and through zoom. Verify native source dimensions, decoded pixels, both-eye frame and source/license manifest; do not call an enlarged low-resolution grid high resolution.

**Required evidence:** Original source frames, full desk screenshots, zoomed crops and blind classification results; exact asset provenance and decoded size.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G02 — Compose independent weather, grime and camera-quality layers

**Implementation:** Add seeded distinct cloud forms and wind-driven drift; rain, heavy storm, snow, hail, haze/smoke and variable occlusion; independent lens grime and quality. Apply resolution degradation as a postprocess on the same source scene, with camera upgrades improving actual recoverable detail. Keep native texture and memory budgets.

**Does it work?** Same scene/seed produces distinguishable clear, overcast, rain, heavy storm, snow and hail cases and visibly different wind/grime settings; low/medium/high camera settings improve measurable feature resolution without changing scene truth. A clear reference remains available to verification only.

**Required evidence:** Same-scene contact sheets at each quality/weather condition; report feature recognition, pixel dimensions, allocations and frame timing.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G03 — Complete the physical analyst desk

**Implementation:** Implement persistent annotation, pan/zoom, side-by-side comparison, dossier reference and report submission. Route through real normalized controller actions.

**Does it work?** Select a case, inspect two photos, mark and remove locations, cite observed evidence, compose a report, save/reopen with marks intact. No impossible control or hidden truth in player UI.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G04 — Make operations evolve from analyst decisions

**Implementation:** Implement world/evidence state, multiple ambiguous positive/negative civilian and military cases, weather/aircraft changes, persistent credibility and downstream report consequences.

**Does it work?** Run at least three consecutive cases with different correct, false-positive and uncertain decisions; show distinct saved downstream state and no reward duplication or truth leaks. Finish the bounded intended operation.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G05 — Complete hosted and reference-device experience

**Implementation:** Use shared acceptance checklist and approved art/audio; demonstrate useful reading/recognition in headset.

**Does it work?** Complete a fresh case sequence and recover after interruption on installed APK; prove controls, legibility, actual speaker feedback, sustained frame pacing and offline use.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

## Completion
Apply the [shared SCD contract](../SUSTAINED_CONTINUOUS_DEVELOPMENT.md) and every applicable common end-to-end condition. Record revision, actual runner/logs/artifacts and source readback in the existing acceptance ledger. Maintain this guide when owner-approved scope changes.
