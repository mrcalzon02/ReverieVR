# Between Deliveries: The Red Ledger — completion guide

**Project ID:** `between-deliveries-red-ledger` • game • **Initial gate status: unverified pending current-source reconciliation**

## Evidence baseline
November 16 historical evidence: four patrons served, accounts reconcile, 135-day debt payoff replay. November 29 source reconciliation at `85e1ceaeaadf8746e32bfe9541c21b40fd51e3a8`: 24 original branded SKUs, eight five-tier renovations, storage capacity, persistent condition and six affinity histories, day-61 grocery account with seven-day orders, RLSTATE6 district receipts, 18/24 original product model bindings. Full property/district/monthly story remains open. No new gate pass is claimed by this documentation update. See [current full-scope reconciliation](../BETWEEN_DELIVERIES_FULL_SCOPE.md).

## Authority and entry points
- `docs/project/BETWEEN_DELIVERIES_FULL_SCOPE.md`
- `docs/project/BETWEEN_DELIVERIES_CORE_SERVICE_DESIGN.md`
- `docs/project/BETWEEN_DELIVERIES_ASSET_RECOVERY.md`
- Production anchor: `app/src/main/jni/native/red_ledger_module.cpp`
- Production anchor: `app/src/main/jni/native/red_ledger_simulation.cpp`
- Existing diagnostic/probe (read its documented arguments before running): `scripts/verify-red-ledger.sh`
- Existing diagnostic/probe (read its documented arguments before running): `scripts/verify-featured-persistence.sh`
- Existing diagnostic/probe (read its documented arguments before running): `scripts/audit/probes/red_ledger_module_probe.cpp`

## November 30 continuation

Adaptive arrivals, refusal persistence, alternative suppliers during disruptions, separated renovation spending and a first consequential disorder system now have production source. Continue from these systems rather than reimplementing fixed rotation, housekeeping chores or duplicate ledgers. Disorder is recorded at service, affects venue/affinity and reputation/pressure, and does not compromise the pending receipt. A risk preview is now exposed before serving. Remaining G01 work includes multi-patron compatibility, visible conflict events, delivery scheduling, monthly protection, and perishability. Device validation remains separate from host tests.

## Ordered gates
### G01 — Complete real bar economy and upgrade functions

**Implementation:** First replace the fixed four-patron rotation with actual affinity-, product-, and cleanliness-driven arrivals and retention; connect fight/disorder risk and upgrades to meaningful customer mix. Preserve existing service, eight renovation tiers and two-plus-tier stock capacity. Then complete perishability, supplier reliability/alternatives, separate operating/capital accounts, calendar and monthly protection cadence. Keep washing cups; no physical housekeeping minigame.

**Does it work?** Run fresh operating days with scarcity, alternative suppliers and changing demand; every paid upgrade changes real behavior. Balance accounts exactly; interruption and write retry preserve transactions once.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G02 — Complete property, private rooms and district commerce

**Implementation:** Build outward from the existing persistent grocery account (day 61, four services, paid interior, three snack units per weekly order). Add actual upper floor/private booths, card/meeting activities, district routes and independent businesses. Complete the six missing Mozoli/Mazr drink model/texture bindings without replacing source artwork; maintain source/license inventory.

**Does it work?** Every included room/location can be entered and used; required patrons/products are installed and rendered rather than primitive fallbacks; purchases and access obey state.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G03 — Implement monthly faction story and all intended endings

**Implementation:** Follow full-scope named cast, monthly prerequisites, neutrality pressure, property decisions and six faction-dependent Month Five endings. Preserve original script dialogue and canonical cast; connect opening-week Grigory warning and Kiril grocery receipts to Month Two, Sonia's Month Three replacement, Month Four pressure and six Month Five outcomes. Do not invent a neutral seventh ending or silently resolve tied faction outcomes.

**Does it work?** Legitimate fresh campaign replays reach each specified ending, with logged prerequisite/consequence chain and preserved calendar/relationships. No debug jumps or invented neutral ending.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

### G04 — Validate finished hosted campaign

**Implementation:** Exercise full workday and month transition through Android, real audio, seated readability, save corruption and controller recovery.

**Does it work?** APK and S9 prove service/payment/wash/upgrade and story progression to ending; no lost payment, unreachable action or persistent deadlock.

**Required evidence:** Production-path replay with initial/final state, actual inputs, assertions, logs and revision; capture both eyes for visual changes.

**Decision:** PASS only with independent matching evidence. NO: reproduce, repair production source, rerun this gate. BLOCKED: record exact missing capability and retry condition; preserve checkpoint and select another ready track. Do not skip forward within this track merely because a proposal was written.

## Completion
Apply the [shared SCD contract](../SUSTAINED_CONTINUOUS_DEVELOPMENT.md) and every applicable common end-to-end condition. Record revision, actual runner/logs/artifacts and source readback in the existing acceptance ledger. Maintain this guide when owner-approved scope changes.
