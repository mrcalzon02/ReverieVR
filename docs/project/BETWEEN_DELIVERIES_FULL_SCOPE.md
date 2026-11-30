# Between Deliveries — Full Game Scope and Source Reconciliation

**Original authority record (2026-10-16; see current reconciliation below):** This file is a fidelity map from the user's complete Google Docs design, **not** a replacement for those documents or proof that every feature exists. The canonical design source is [“Between deliveries”GAME](https://docs.google.com/document/d/1xRq-sHxbdNexYifVbIbzB4ArEc3gy5Rlvbb9ae5LCoU/edit). Supporting primary sources: [Between deliveries scripts](https://docs.google.com/document/d/1nqZcaSccx4ZCewrBCZykmxGVygvGsrMJmDN9VwdXgRo/edit) and [Between deliveries booze](https://docs.google.com/document/d/160Zvlg8n0G2d9ChURwriYiPLJN-CyNsNxnlpaX4Ong4/edit). Main design last observed modified 2026-09-06; source read in full on 2026-10-16.

**Essential boundary:** `between-deliveries-red-ledger` currently implements **the opening bar slice**, NOT the entirety of *Between Deliveries*. Continue development as one economically and narratively connected survival sim, not a standalone bar minigame. The bar is the first business and control surface through which the player gradually influences the Mininska neighborhood, relationships, rooms, supply chains, and political attention. Treat world/character progression as first-class future systems, and preserve the opening bar loop without treating its limits as intended final content.

## Iterative clientele slice — 2026-11-29

Source change: after the opening week, four distinct daily arrivals are drawn deterministically from six archetypes, using saved affinity, cleanliness tolerance and stocked favorite products. A minimum weight keeps disliked factions recoverable. The saved simulation cursor word now supports a v4 packed queue while keeping the same 160-byte layout and v3 legacy rotation reader; current-day arrivals and unpaid receipts survive reload exactly. Faction ledger displays both supplier favor and customer affinity. Numeric weights and day-eight transition are provisional balance, not author-canon. The initial adaptive queue functional diagnostics passed after a test variable scope repair (run 46281978621). Refusing a customer now lowers their faction's saved affinity by two without recording a sale or changing room condition. The bar board exposes remaining selected stock, prepared drink with the existing wash-to-discard action, outstanding receipt and end-of-shift actions. A production module lifecycle regression exercises day-eight arrivals and refusal persistence; its runtime evidence passed in Red Ledger job 141406844925 of run 46282251844. Live conflict, individual persistent names, calendar and district expansion remain open.

## 2026-11-30 — Customer disorder and displacement

Source commit [68a05b4](https://github.com/mrcalzon02/ReverieVR/commit/68a05b4d482a15cf7862603c63b133e82ad9aca0) links existing archetype risk to cleanliness deficit, rival-product service, spirits and paid comfort. After week one, deterministic service draws can cause one disorder incident per shift, reducing condition and affected clientele affinity, costing up to two reputation and adding up to three pressure, without deleting or duplicating the payment. CLI2 retains the last incident day in the existing condition word; CLI1 saves remain readable and impossible future incident days are rejected. Severe cleanliness deficits proportionally displace demanding patrons, with a recovery floor. The player sees selected-product risk before serving, the till notes disorder during collection, and the previous-shift ledger records the incident. These numbers are provisional, not canon. This is systemic disorder, not yet animated fights or multi-patron spatial interaction. Real module district replay tests cover the first incident and checkpoint restoration. No fresh device acceptance is claimed. Preserve the later alternate-supplier and separated renovation accounting changes.

## 2026-11-30 — Contractor purchase safeguards

Renovations now obey the chosen contractor's actual faction availability, not a global disruption ban. Independent contractors retain the original closure rule. The renovation ledger exposes closed vendors, insufficient funds and completed tiers; spending controls are disabled on read-only accounts/faction pages and when a renovation cannot be purchased. Tests exercise all six contractor closures and atomic capital accounting plus native read-only ledger safeguards. This is a quality-of-life and transaction safety correction, not a new economy or an acceptance claim.

## Current reconciliation — 2026-11-29 (supersedes older status descriptions)

Source baseline: [85e1ceaeaadf8746e32bfe9541c21b40fd51e3a8](https://github.com/mrcalzon02/ReverieVR/commit/85e1ceaeaadf8746e32bfe9541c21b40fd51e3a8). Compared the three original Drive design documents named above, the author-confirmed October 24 core service design, the Unreal catalog, the completion guide, and production simulation/trade/clientele/renovation/district/save/renderer/music source. This is a documentation-only source audit; no new runtime or headset test was performed. Earlier dated entries below are preserved as historical checkpoints, not current acceptance claims.

### Canonical design and translation rules

- Preserve the game as a single-player economic survival campaign in the IronSight universe: Kazoff, The Red Ledger, contested Barforsograd region, Mininska, Grigory and Sonia. The pub is the first economic node, not the entire game. Use the six supplier IDs 101/202/303/404/505/606 and the original 24 SKU positions; retain Western Concorde/Concordant and Barsofagrod/Barforsograd as source variants, not extra groups. Use the established production display forms Western Concordant, Barforsograd, Mozoli Brew's and Mazr Vodka pending explicit canon clarification. Retain the intro's Red Letter Bar and Mininska chronology conflicts as editorial questions; do not silently rewrite the original script. Grigory's survival profile is alternate continuity, not a seventh ending.
- Core player agency: select customers and serve products accurately; repeated choices change actual future demand and patron mix, which influences cleanliness, conflict, supplier relations, neutrality and district outcomes. Washing service cups remains a real work action; no new physical sweeping/trash minigame. The author-confirmed core design controls this interpretation.
- The booze document specifies sealed packaging for each slot (blue Western, yellow UED, red Brewers Union, brown Salihorsk, orange Mozoli, green Mazr); packaging is distinct from the poured serving. Preserve Redline Spiced Rum and Mazr Blue Vodka in the source's second slots despite names; do not change SKU IDs or confuse original shop sales prices with native bar-service prices.

### Current code-to-design status (not a fresh runtime pass)

| Area | Source evidence and remaining work |
|---|---|
| Service | Simulation has four patrons per day, six archetypes, cup/tap/payment/wash/refusal, daily debt and pressure; trade adds 24 branded products plus house lager. Fixed rotating queue in Simulation::BuildPatronQueue is the principal fidelity gap. |
| Clientele | 0–100 cleanliness begins at 20; persistent six affinity values and service count; successful sales alter condition/affinity; upgrades mitigate wear and recover condition; uncomfortable customers lose extra reputation. Fight-risk definitions exist but dynamic demand, retention, displacement and live fights are not complete. |
| Economics | Original wholesale price matrix is mapped to cents at 100 per design dollar; provisional lots 8/6/12/6. Eight upgrade categories, five real tiers; native tier costs 1600/3200/4800/6400/8000 cents (not original $500–2500), favor thresholds 5/10/20/35/50 yield 5/10/15/20/25% discounts. Stock capacity is two lots plus one per tier; over-capacity old stock is retained. Capital expenditure segregation, delivery variability, perishability, lighting/taps/sound and real supplier quality remain open. |
| Calendar | Protection/inspection/interruption are still a three-day cycle, not the original monthly pressure system. Opening-week ledger tracks protection envelopes on days 1/4/7; missed receipts reduce first grocery proceeds by 100 cents unless old books are incomplete. Do not represent this as the final monthly contract. |
| District | GroceryAccount is live source: day 61 after 60 shifts, at least four cumulative successful services and one paid interior tier, then dispatch three snacks from a selected supplier every seven days. Proceeds half listed wholesale plus 150 cents, first receipt deduction where applicable; stock and supplier favor change, receipts persist. This is a real economic account, not a walkable grocery or complete district simulation. |
| Property | Bar, stockroom and living quarters; physical upper floor, booths, private meeting rooms, premium storage, card activity, casino, hotels and exterior routes are not yet complete. |
| Narrative | District ledger shows Grigory's opening-week warning and Kiril's grocery account. Full scripted intro, Month Two district scene, Month Three patron changeover, Month Four neutrality directive and six Month Five endings are open; no neutral seventh ending specified. |
| Art/audio | 24 SKU/icon identities recovered; original product asset table binds 18 of 24 models/textures (first four supplier rows plus 505 and 606 snacks). Six missing original drink models are Market Amber Ale, Greenmark Bitter, Greenmark Clear Whiskey, Green Draft Lager, Mazr Blue Vodka and Mazr Crystal Vodka. Original patron/smoking/prop loaders exist. The old one-mesh and metadata-only statements below are historical. Owner theme is routed to the registered module ID; six original UI cues integrated per asset record. Do not infer all assets render or all exported music is packaged. |
| Persistence | RLSTATE6 checked composite stores simulation, market, renovations, clientele and 12-byte GroceryAccount. Decodes supported v5/older composites into candidates; checksum detects corruption, not cryptographic authentication. Preserve valid current saves and rejected corruption; no obligation to develop obsolete pre-1.0 migration beyond already supported formats. |
| Platform | One signed self-updating main Android APK under current README, no separate game APK requirement. Offline controller/head-look, shell recovery and target Galaxy S9/Daydream remain. Desktop workbench is not a playable desktop port. |

### Ordered continuation (align with SCD G01–G04)

1. G01 customer-driven bar: replace fixed queue with bounded deterministic seeded demand and saved repeat/avoidance; use existing six affinity histories, preferences, cleanliness requirements and comfort. Preserve accessible starter customer mix; simulate wrong-service and rough versus upgraded trajectories. Connect disorder/fight consequences to population, condition and reputation rather than unrelated chores.
2. G01 economy: retain atomic purchase/service/grocery paths; split operational versus capital ledger, introduce supplier reliability/quality and delivery lead times, calibrate margins/storage, transition opening-week pressure to canonical monthly protection and inspections. Preserve source price matrix and document every balancing deviation.
3. G02 district/property: extend the working grocery account to distinct reachable rooms and independent district businesses; build second floor, booths, cards, private meetings and premium storage with actual paid unlocks and risks. Import the remaining six original drink models by exact SKU, validate placement/texture and existing owner assets. No placeholder substituted as genuine art.
4. G03 campaign: implement durable story state and prerequisite/receipt transitions with original script text. At week one review Grigory; Month Two establish Mininska economic recovery; Month Three Sonia replaces Grigory; Month Four pressure review; Month Five select one of six outcomes from accumulated faction choices. Endings: Death by Paper, Appreciation, Too Successful, Incorporation, Accident, Family. Design an explicit tie/neutral policy only with owner approval; do not invent an escape ending.
5. G04 acceptance: production-path replays through all six endings and save/reload at each boundary, balances and interruption tests, controller/gaze and shell lifecycle, actual audio and representative headset performance/readability. Preserve release policy: build/launch/run and required update/multiplayer failures block development release; visual/balance/style findings are diagnostic unless explicitly designated. Source-only planning does not pass any completion gate.

## Premise and player

Kazoff Mikhail Andreyevich Kazoff is a displaced debtor and reluctant bar operator in the contested Barforsograd region of a fictional post-Collapse, Soviet-fragmentation setting within the document's stated IronSight world. The bar, **The Red Ledger**, is financed by a local criminal organization. It begins as one crumbling concrete room, one tap, one stool, mismatched cups, a flickering bulb, and a backroom holding a mattress and financial ledger. The protagonist is not meant to become a conquering crime boss; advancement makes them *valuable infrastructure*, attracting rivals who want to take what they built.

Win/lose is not a linear heroic ascent. Long-term gameplay must model survival, competence, economic stabilization, coercive patronage, fragile neutrality, and eventually political dispossession or forced departure. The original document explicitly gives **six faction-specific endings** at the end of Month Five, not an endless identical four-customer day loop.

## Authoritative gameplay pillars and actual scope

| Pillar | Intended scope | Current repo assessment / priority |
|---|---|---|
| Manual service and room comfort | Pour drinks, cup washing, stock use, diverse regulars, serving accuracy, mess/cleanliness, fights, comfort, reputational effects | **Partial implemented**: manual cups/tap/customer/payment, six patron archetypes (four per day), debt and pressure. The first live clientele slice now tracks each successful service in a persistent 0–100 venue-condition score and six faction-affinity histories; uncomfortable patrons lose the extra service reputation bonus, while paid interiors resist wear and restore condition between days. **Future patron arrivals still use a fixed day-rotation queue**, so actual affinity-driven regulars, patron displacement, fights and household cleanliness consequences remain open. |
| Supply chains and merchandise | Six suppliers with different goods, per-category costs, quality, availability, reliability, political ties, delivery interruption, faction-affiliated drinkers | **Source-integrated / hardware-unverified**: `red_ledger_trade.h` now has all six named suppliers and the 24 GDD/Unreal-shop product labels with 18 branded drinks + six snacks, on top of a separate basic house tap. 18 original product mesh/texture bindings now exist; six remaining drink models are open (see current reconciliation) |
| Purchaseable property upgrades | Five tiers across walls, floor, ceiling, bar stools, draft/bottled/spirits/snack storage, plus lighting, sound, tap capacity, cleaning and later premium stock | **Partial, source-only:** eight categories now have five paid tiers, real comfort/equipment premiums, faction-priced contractor discounts and visible room alterations. Storage tiers now expand each product's order capacity (candidate pending runtime acceptance); lighting/sound machinery, accurate capital-ledger separation and additional original-model assets remain open |
| Reputation, factions and neutrality | Six relationship tracks, customer product loyalty, supplier-specific upgrade discounts at thresholds 1–5, pressure when favoring one bloc, inspections/risks | **Partial**: six saved supplier favor values, real buyer-specific drink/snack service premiums, and a separate six-supplier clientele-alignment progression history; future customer mix and neutrality/ending consequences remain unimplemented. Current pricing and thresholds are provisional rather than the complete GDD economy |
| Operating bills and coercion | Debt service, electricity interruptions, protection demands by calendar month, inspection regime, environmental condition, service quality and repair costs | **Partial**: current simulation cycles protection/inspection/supply interruption every three days; this is not the GDD's monthly protection cadence |
| Building expansion | **Midgame second floor**, private booths, card games, quiet meetings, more expensive customers, higher profit and political attention; **late-game private rooms**, premium storage, faction meetings and laundering | **Open**: current module's additional room concepts are service/stock/living; they are not the planned upstairs/private-room income layer. Do not relabel storage as an upstairs floor |
| Neighborhood economy | Growing street around bar: casino, grocery, hotels, other businesses, dockworker presence, economic stability, local reputation and external interest; business changes cause district effects | **Partial**: working grocery account and receipts in living-quarters ledger; no walkable grocery/casino/lodging or full district economy |
| Narrative and characters | Intro, initial debt/terms of protection, end-week one, Month Two Mininska recovery, Month Three Grigory→Sonia changeover, Month Four neutrality ultimatum, Month Five six endings; diegetic ledger, notes, absences, reports | **Partial**: Grigory opening-week ledger warning and Kiril grocery account; full scripted monthly scenes, cast transitions and endings remain open |
| Visual execution | PSX-inspired *intentional* low-poly world: readable signage, textured props, old concrete, industrial ruin, flickering power, weather and narrative environment changes—not low-information placeholder boxes | **Partial**: 3D bar, some baked sign geometry, material atlas/mugs, with remaining prop/readability and multi-location scenes outstanding |
| Saving, portable/offline hosting | Transactional saves for inventory, debt, patron relationships, building tiers, district and narrative checkpoints; head-look/controller and shell recovery. **Before version 1.0, no legacy save migration obligation** | **Partial**: checked bar/stock/renovation composite save now appends a 40-byte authenticated clientele segment, accepts the previous full v4 composite snapshot with clean baseline migration, and rejects malformed partial/corrupt extensions atomically. RLSTATE6 also stores district grocery receipts; remaining campaign narrative state and stable 1.0 migrations remain unfinished |

## Playable district account

The ledger in the living quarters now has a district book. At the end of the seventh shift, Grigory reviews the three opening-week protection envelopes and warns Kazoff about serving the wrong faction's stock. Missing any of the three costs 100 cents on the first grocery invoice. The old books retain only the previous shift. If early receipts cannot be reconstructed, Kiril records the gap and applies no deduction.

After 60 completed shifts, four bar services and a paid improvement to walls, floor, ceiling or seating, Kiril's ledger opens a grocery account for Mininska. Buy a snack crate from a supplier in the stockroom. In the district book, use the left control to choose a supplier and the right to dispatch three servings. The transfer earns the bar half the supplier's listed crate value plus 150 cents, posts to the shift's sales and increases that supplier's favor by one. A receipt carries the amount, delivery day and date of the next order. Orders renew every seven days. The pre-release calendar, quantities and invoice terms are game balance decisions.

This implements a staffed business account with persistent receipts. The walkable grocery, casino, lodging, upper floor, later cast changes and Month Five endings remain development work.

## Six suppliers and canonical starter price matrix

The GDD describes **six**, with four purchasable product classes per supplier. The numerical source is given as $ units, NOT established to be the same denomination as current simulation cents. **Current pre-1.0 conversion:** catalog list price in design dollars ×100 to the runtime `cents` account denomination, for **one provisional category-appropriate lot** per supplier purchase (8 draft pours, 6 bottled servings, 12 spirit pours, 6 snack servings). These yields are an explicit pre-1.0 balancing policy, NOT described as those exact quantities in the source GDD. The original Unreal table also lists **sale prices** of 12/15/50/10 for the four classes, but they refer to source shop goods, NOT necessarily to each current individual bar service.

| Supplier | Draft | Bottled | Spirits | Snacks | GDD identity |
|---|---:|---:|---:|---:|---|
| Western Concordant Trade Alliance | 8 | 10 | 32 | 6 | Reliable, order-focused, expensive; inspection/legal leverage |
| UED Provisioners Integrated | 7 | 9 | 30 | 5 | Bulk, volatile quality, militarized supply |
| Barforsograd Brewers Union | 9 | 11 | 33 | 7 | Local working-class identity, regulars and dockworkers |
| Salihorsk Dry Stills | 8 | 10 | 34 | 6 | Hard liquor, coercive supply chain |
| Mozoli Brew's | 10 | 12 | 35 | 8 | Mid-tier and loyal drinkers |
| Mazr Vodka | 9 | 11 | 36 | 7 | Status and privacy, military-proletariat contacts |

The complete named starter inventory, in the GDD's four-item order per supplier, is:

- **Western:** Blue Harbor Draft; Green Harbor Lager; Harbor Reserve Whiskey; Candied plums.
- **UED:** Amber Union Ale; Union Star Lager; Union House Whiskey; Golden Fry Chips.
- **Barforsograd union:** Redline Dark Ale; Redline Spiced Rum; Redline Barrel Whiskey; Hot Ration Crisps.
- **Salihorsk:** Iron Mug Stout; Crossmark Bitter; Dockside Brown Whiskey; Salt Pretzel Bag.
- **Mozoli:** Market Amber Ale; Greenmark Bitter; Greenmark Clear Whiskey; Street Sausage Tin.
- **Mazr:** Green Draft Lager; Mazr Blue Vodka; Mazr Crystal Vodka; Beans chicken and potato.

The packaging companion doc specifies 24 distinct **sealed, branded shipping-pack forms** (four for each supplier). Future models/UI/warehouse stock should represent real cans, growlers, bottles, cartons, pouches and tins—do not display identical placeholder blocks with different labels.

**Upgrade matrix:** 6 suppliers × 8 listed upgrade categories × 5 tiers; GDD baseline tier prices $500/$1,000/$1,500/$2,000/$2,500 for each category before supplier-specific faction discounts. Threshold amounts/discount percentages are **not specified in the source**, only five levels are requested; choose/calibrate them as an explicit balancing decision rather than falsely attributing numbers to the GDD.

## Campaign beats and state

1. **Arrival / opening days:** Kazoff is given the bar by crime creditors; financial literacy and quiet competence are survival, not power. One tap, one stool, simple drinks, dated notes and ledger.
2. **End of Week One:** Grigory recognizes reliable operating behavior and explicitly warns against serving wrong faction products; first week's protection is paid, attention grows. Missed payments must produce consequences rather than just decorative dialogue.
3. **End of Month Two:** Investment and predictable local commerce revitalize the district and its businesses; **Mininska** gains or regains its name and becomes worth contesting. Casino, grocery, lodging and neighborhood activity become real economic context, not only cutscene lines.
4. **End of Month Three:** Grigory is killed/replaced by **Sonia Yelena Markovna Volkov** when his UED alignment endangers neutrality. Patron ownership, risk and dialogue change durably.
5. **End of Month Four:** Sonia reviews payments and alliances, warns that rising faction preference threatens district viability, and explicitly demands restraint.
6. **End of Month Five:** Six mutually exclusive faction-dominance finales, each a consequence of actual saved alignment/pressure/economic choices (not random or a purely cosmetic screen):

| Favored supplier | GDD ending | Outcome |
|---|---|---|
| Western Concordant | Death by Paper | Legal/property erasure and Mininska emptied |
| UED Provisioners | Appreciation | State seizure, deportation/detention |
| Barforsograd Brewers Union | Too Successful | Influence feared; Kazoff eliminated |
| Salihorsk Dry Stills | Incorporation | Criminal takeover, Kazoff removed |
| Mozoli Brew's | Accident | Dockworker celebration and catastrophic fire |
| Mazr Vodka | Family | Absorbed/relocated; Kazoff does not return |

**Design gap to resolve explicitly:** The GDD describes six faction-favored endings, but does not define a neutral seventh ending or whether neutral play escapes a bad ending. Do not invent either without noting it as a design extension. Narrative gating should respect finances and milestones but must not silently skip a required beat when a player advances early.

## Named cast and their systemic roles

Kazoff (player operator); **Grigory Ivanovich Sokolov** (casino/protection and early infrastructure); **Sonia Yelena Markovna Volkov** (post-Month-Three shadow patron enforcing balance); **Kiril Sergeyevich Antonin** (accounting and economic monitoring); **Anton Vladimirovich Petrenko** (violence control); **Vera Oksana Leonidovna Markelova** (Mozoli dockworker faction/community, possible fire); **Col. Pavel Dmitrievich Mazrin** (Mazr military ties/removal); and **Inspector Alina Viktorovna Rozen** (Western legal eviction). They have documented life histories, traits and consequences, not interchangeable generic customers.

## Active-document ambiguities: preserve; do not silently retcon

- The initial design introduces a Barforsograd bar called **The Red Ledger**; the introductory script mentions **The Red Letter Bar**. Confirm exact in-world sign and whether it is an alias/typo before permanently altering assets.
- The intro already calls the arrival neighborhood **Mininska**, while Month Two describes that name returning. This may represent nonlinear narrative framing. Establish chronological intent before a final intro implementation.
- The main text calls the world an **IronSight** setting, while adjacent project naming has since evolved. Preserve world provenance without automatically renaming canon.
- The Grigory cast entry explicitly says **“Profile assumes survival” / alternate continuity**, while the Month Three main narrative kills him. Treat survival as an alternate branch unless selected as the canonical timeline.
- There are source spelling variations **Western Concorde/Concordant** and **Barforsograd/Barsofagrod**; use primary faction naming and retain aliases during data import.
- Event cadence, price units, exact faction threshold percentages, and numerical district metrics need balancing decisions and tests, not presumed quotations from the design.

## Engineering sequence — prioritize gameplay, not obsolete pre-1.0 save formats

**BD-FULL-00 — Authority sync (this artifact):** Record complete source URLs, full-scope feature matrix, exact 6×4 product identities, six-way outcomes, source conflicts and current code gaps. Prevent the existing room's status from being described as complete gameplay. **Implemented as design/engineering record only.**

**BD-FULL-01 — Canonical economics (partial source-integrated; not device-accepted):** Six supplier identities and 24 authentic GDD/Unreal product labels now drive the stockroom's 24 purchase choices, six patron archetype preferences, prices, promotions and saved supplier favor. A separately payable house tap remains. Trade save v2 and host save slot v3 intentionally discard previous development-only saves (per user instruction); corrupted current saves still reject atomically. 24 original icons and 18 original model/texture bindings are source-integrated; six missing drink assets and broader balancing remain open. Five provisional contractor discount tiers already exist.

**BD-FULL-02 — Bar systems:** Quality/perishable goods, distinct repeat customers with supplier identity, mess/comfort, cleaning, fights and notoriety, power reliability, supplier stock interruptions and justified billing/protection cadence; maintain service action and UI legibility.

**BD-FULL-03 — Upgrade/building economy:** Real purchase/cost/capacity with all eight categories × five tiers, additional bar improvements and visual upgrade states, not an upgrade button that only increments text.

**BD-FULL-04 — Second-floor transition:** Actual distinct reachable upper floor with private booths, cards and confidential faction conversations. Separate economies (high margin/low volume; attention), distinct real room props and exit route. Do not claim unlock while only a bar-only menu exists.

**BD-FULL-05 — Neighborhood and private rooms:** Later private rooms, premium storage, faction meetings, illicit finance consequences, district businesses and economic feedback loop. The existing seated 3DoF navigation must remain usable; genuine independent spaces and enter/return paths, not invisible room labels.

**BD-FULL-06 — Month-by-month narrative:** In-world notes/scripts, named actors, event prerequisites, protection handoff Grigory→Sonia, contested district status and six real ending branches. Save durable decisions and avoid deterministic faction selection being overwritten by hard-coded calendar steps.

**BD-FULL-07 — Acceptance:** Host C++ state-machine tests, current-save corruption/rollback checks, native module and Android/NDK compilation, source distribution/rights audit, actual S9 two-eye input/audio/readability and sustained performance, and end-to-end narrative milestones before release claims. Prefer practical content over decorative empty menus.

**2026-10-16 original-product stockroom presentation pass (source-integrated, hardware unverified):** The native stockroom now offers direct head/controller-ray selection of all 24 real supplier products in a single six-column (101–606) by four-category physical board; category/faction labels and color groups are baked once into a stationary room VBO, with on-hover borders and full product name/cost/quantity on the current status board. Exact controller hit bounds and product arrays are data-linked; no 24-click cycling is required. This is a temporary readable interaction surface, **not a substitute for the original high-resolution Unreal meshes and 1K+ textures**. Original asset export and rights clearance remain open. See `docs/records/2026-10-16-between-deliveries-direct-sku-stockroom.md`.

**Original-art recovery implementation (2026-10-16):** A usable Unreal Editor Python export utility now lives in `scripts/unreal/export_between_deliveries.py`, enumerating the source product package objects for all 24 real SKUs and exporting full-quality PNG textures, FBX meshes and DataTable CSV into a separate private folder with validation/hashes. No original full-resolution pixel/model payloads have yet been exported, license-cleared or wired into Android, because the live UE project/editor is not available. Four pure-Python exporter safety tests passed. Consult `scripts/unreal/README.md` and `docs/project/BETWEEN_DELIVERIES_ASSET_RECOVERY.md` before treating any future files as game assets.

**Original economic data reconciliation (2026-10-16):** Decoded the actual UE5.7 DataTable (all 24 product rows plus excluded test). Exact vendor buy price, original sale price, category, item-to-mesh and item-to-icon links are recovered, not inferred from naming. Wholesale purchase lots were adjusted to 8/6/12/6 servings to restore viable margins while leaving original source prices in the metadata. The actual native stock purchase is now atomic across cash and inventory, with precise cap checks to prevent charging for stock that cannot be accepted. `docs/records/2026-10-16-between-deliveries-exact-unreal-shop-recovery.md` details evidence, unresolved rendering and licensing.

**2026-10-16 audible owner soundtrack:** The registered native module `between-deliveries-red-ledger` now selects `The Last Note Hangs Unresolved` from the existing owner-original, commercially authorized, locally packaged MP3 library. This corrects an obsolete `bar-project` cue-ID mismatch; the shared shell loops the assigned track while hosted, honors volume/mute/lifecycle, and restores Home music on exit. Pure-Java route smoke test passed; actual Galaxy S9 playback remains unverified. The Unreal project's 14 `Sounds/Music/*.uasset` faction/ambient tracks are a **separate** unexported collection, not yet audible native files. [Evidence](../records/2026-10-16-between-deliveries-owner-music-routing.md).

## Original Unreal artwork and economic data recovery (2026-10-16)

The author's original Unreal Engine 5.7 `Between deliveries/Content` assets are now accessible in private Google Drive. For an inspected asset inventory, checked source binary signatures/sizes, rights gates, and real full-resolution export path see [BETWEEN_DELIVERIES_ASSET_RECOVERY.md](BETWEEN_DELIVERIES_ASSET_RECOVERY.md). The 24-product original source-name, buy/sale price, category, and **VERIFIED imported mesh/icon reference mappings** are now in [BETWEEN_DELIVERIES_UNREAL_CATALOG.json](BETWEEN_DELIVERIES_UNREAL_CATALOG.json), independently reproduced by [the checked original Unreal shop-table decoder](../../scripts/unreal/recover_shop_table.py). File bindings are verified as metadata; usable Android source pixels/geometry, licensing, and actual runtime rendering remain pending. Unreal `.uasset` packages are **not** compatible runtime Android GLES textures/meshes/sounds: preserve masters, export through a compatible editor, retain appropriate licenses and only then integrate usable derived assets. No uploaded binaries or APK render have been accepted in this pass.


## Evidence / current status

At reconciliation on 2026-10-16 the native module is `app/src/main/jni/native/red_ledger_module.cpp`; its authoritative bar state is `red_ledger_simulation.{h,cpp}`, and the small secondary market/catalog is `red_ledger_trade.h`. After the six-faction integration pass the latter has `kFactions=6`, `kDrinks=19` (18 branded + one tap), `kSnacks=6`, and a checked 152-byte trading save. The `Simulation` has six patron archetypes with four arrivals per day and still uses a provisional three-day pressure cycle. A separately published phone-test build is documented in the project's acceptance ledger, **not** proof that any complete five-month game, second floor, district or six-faction economy has been built. Live source can change independently; every future slice must read back before editing.

**Scope lock:** Never report Between Deliveries as a completed single-bar game, nor quietly replace the Google Docs full five-month design with the current VR demonstrator. Reconcile new changes to this source inventory, implementation status and source URLs in the same commit.


## 2026-10-16 — Red Ledger renovation gameplay and original-asset boundary

A **gameplay renovation slice** is now wired directly to the existing native Red Ledger room loop. In the living quarters, two touch/ray targets choose and purchase one of the source design's eight categories (walls, floor, ceiling, seating, draft, bottle, spirit and snack storage), each with five tiers. The selected supplier comes from the currently highlighted stockroom SKU; saved faction favor determines a five-step provisional contractor discount. Purchases spend real game cash, and upgraded comfort/equipment contributes bounded service premiums and reputation within the existing validated 1,000-cent patron-payment cap. Purchased walls, floor trim, ceiling fitting and extra seating visibly change the rendered pub using existing game-generated primitives. This visual work **is new original native geometry, not the author's Unreal model imports**; category storage-capacity mechanics and original asset conversion remain incomplete.

The separate 20-byte versioned renovation state is checksum-validated and appended to the existing atomic simulation/trade save as development-only `state-v4.bin`. No migration of obsolete pre-1.0 v3 saves is attempted. Current spending reports upgrade expenditures in the provisional supply/investment outflow rather than an independent capital-expenditure field; this accounting split still needs completion. A single existing faction integration regression now covers a purchased upgrade, cash limits, category selection, higher real service payment, valid round-trip and corrupt/over-tier rejection. Full host C++ suite, GLES/NDK APK packaging, optical placement and Galaxy S9 controls remain unverified in this execution environment.

**Asset status has not advanced beyond recoverable metadata.** The private Drive `Content` folder still contains Unreal `.uasset` assets, not verified export-grade PNG, FBX, GLB or playable WAV files. The 24 product mesh/icon references remain correctly cataloged, but the current mobile renderer still does not import the original binaries. No preview thumbnails or unlicensed third-party materials have been relabeled as source artwork or shipped.

## 2026-10-16 — Original owner source assets now tracked in Git

The owner explicitly confirmed all original Between Deliveries assets are theirs and authorized extraction/inclusion. As a first directly transferred source group, the original **24 canonical 300×300 Unreal `Texture2D` icon packages**, seven shop/economy DataTables and actual Barfront/stool Unreal packages (34 files, 6,227,932 bytes) are preserved without modification in `art/source/between_deliveries/Content`. Every packaged source has a verifiable original path, size and Git blob hash in `art/source/between_deliveries/SOURCE_ASSETS.json`. The recovered `DT_ShopItems.uasset` also matches the previously reported source SHA-256. The existing Unreal exporter now enumerates and demands full 300×300 PNG icon exports alongside the product model/texture export. Permission is cleared, **but portable image/mesh/audio export and native Android loading still require Unreal Editor execution**; they were not achieved in this code-hosted pass. No editor-generated 256px thumbnail has been substituted for the 300px texture.

## Native original-assets import slice (2026-10-17)

Real UE5.7 Editor exports reached Drive: 24 product FBXs, 24 original-size product PNGs, 24 300×300 original icon PNGs, complete original shop CSV, and 40 of 41 music/UI SoundWave WAV files (the 41st filename has a curly apostrophe and its exporter has been corrected). The 24 canonical icons plus shop CSV have now been added to the APK's `native/red-ledger` assets and the native stockroom is authored to display them on the existing 6×4 ray-selectable offers. Exact source SHA-256 and owner rights are in `docs/licensing/ASSET_REGISTRY.json`. This is an authored source integration, not an observed APK or headset run. FBX geometry and original product textures have not yet been converted into GLES2 game models; audio also requires curated size-optimized integration.

## 2026-10-26 — first actual persistent patron/condition slice

The already-present `PatronEnvironment`/favorite-product definitions in `red_ledger_trade.h` were previously disconnected from live native transactions. `red_ledger_clientele.h` now defines a bounded persistent customer history (cleanliness, service count, six supplier affinities); the real `red_ledger_module.cpp` patron-service path updates it **only after a successfully staged customer sale**, and marks the bar's condition on the existing in-world status board. The first service's venue condition determines whether a demanding patron grants their extra reputation; floor/seating investments reduce real wear, and purchased living-area improvements permit bounded between-day recovery. This does not simulate invisible trash chores or fabricate a new world entity.

Prior v4 simulation/stock/renovations payloads are accepted in the same local slot and migrated to the original dirty-bar baseline; new records extend that atomically with a checksum-validated clientele section. A corrupt new extension leaves the running state unchanged. Source regression `red_ledger_clientele_test.cpp` covers actual six-faction preferences, dirty/upgraded trajectories, bounds, serialization and corruption. [Functional CI #40404816903](https://github.com/mrcalzon02/ReverieVR/actions/runs/40404816903) **SUCCESS**, while [Android game integration #40404907662](https://github.com/mrcalzon02/ReverieVR/actions/runs/40404907662) must be checked for its terminal result. Next required source phase is *real next-day patron composition and repeat/avoidance driven by saved histories*, not another cosmetic presentation of current fields.


### 2026-11-25 — Storage renovation capacity candidate

The existing stockroom checkout now derives the allowed stock per SKU from the appropriate paid renovation: two wholesale lots at tier zero, plus one lot per tier (house lager uses the eight-unit crate and Draft tier). Both house crate controls and the branded wholesale transaction refuse an order that would exceed this capacity; the existing wallet/inventory transaction remains atomic. The status board reports on-hand and capacity. Already-owned stock above a new limit is preserved and can be sold, not deleted. Limits are provisional game balance, not original GDD quotations. No saved-state layout or asset change. The existing wholesale diagnostic exercises the paid category change for all 24 catalog products; actual runtime/Android evidence is pending. Perishability, full equipment list, separate capital accounts and broader G01 acceptance remain open.


### 2026-11-29 — Mistaken-pour recovery (source candidate)

The existing WASH station accepts a filled held cup, drains it and returns one clean cup without refunding the consumed drink. The status board advertises `SERVE / WASH TO DISCARD`. No sale, snack charge, reputation or patron advance is earned by discarding. Normal dirty-cup washing and the checked save layout are retained, including the adaptive-arrival queue. Faction integration and module save regressions cover branded loss, actual WASH input, mid-pour reload, post-discard reload and resumed service. Execution is pending; no new APK or physical headset acceptance is asserted.

### 2026-11-29 — Branded supplier alternatives (G01 slice)

Opening-week supply interruptions still block all purchases. Beginning on day
nine, each interruption closes only one of the six branded suppliers, rotating
in catalog order; the other suppliers remain available subject to cash and
storage limits. The stockroom names the selected supplier and directs the
player to another when that supplier is closed. House lager, cups and the
existing renovation checkout retain their old disruption rules. Rotation is
based on the saved day; no save-layout or content change is required. This is
provisional balancing, not the final supplier lead-time and reliability system.

The host-native wholesale replay crosses days 3–24 through ordinary serving
and closing shifts, reopens the checked save, and tests all 24 offers on each
disruption day. Blocked transactions preserve the complete serialized state;
successful alternatives debit the displayed price and add exactly one lot.
This is not Android/headset acceptance or completion of G01.

### 2026-11-29 — Separate stock and renovation accounts (G01 slice)

Successful renovations still debit the same wallet exactly once, but their
actual paid price is now recorded separately from inventory purchases. Closing
accounts show both categories, with protection, fines and debt as separate
deductions. The retained aggregate remains the cash-reconciliation authority.

The checked RLSTATE7 envelope adds the current and most recent closed shift's
renovation totals, preserving the existing save slot and prior verified
payload. RLSTATE6, RLSTATE5 and the supported older composites still load.
An older combined nonzero outflow is displayed as combined, never guessed;
the next complete shift gets exact categories. The host-native replay covers
purchases, rejected upgrades, mid-shift reopen, balanced shift close, previous
envelope import and invalid split rejection. This is not full G01 or physical
headset acceptance.
