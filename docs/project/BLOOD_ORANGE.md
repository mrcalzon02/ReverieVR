# Blood Orange: A Thousand Dracs

**Project ID:** blood-orange (provisional)  
**Date:** 2026-12-10 Alaska  
**Status:** owner-directed concept and campaign specification; not yet a playable native module.  
**Delivery:** unified ReverieVR APK, native ABI v1, headset VR and future ProxyVR through the shared shell.

**Construction authority:** [construction bill, art direction and incremental production plan](BLOOD_ORANGE_BUILD_PLAN.md). All implementation gates remain open.

## Owner's story premise

The player is an anthropomorphic orange, a betrayed father and former fruit-mafia boss. His daughters undermined the profitable bootlegging network they operated together, muscled out his loyal men, and placed a bounty of 1,000 dracs on his head. Johnny Apricot, one of his best men, went down in a blaze of bullets. The Grapes, the modern American branch of the Italian mafioso Plum family, intend to collect. Their aging godfather Mr Prune was once lovely, charitable, generous and kind; age has made him mean, spiteful and shriveled. The opening is a deadpan mafia monologue on the day Mr Prune's daughter is picked off the tree, discussing the bounty, bootlegging profits, Johnny Apricot and the threat of jam shoes. Do not conflate Mr Prune's daughter with the orange father's daughters. The protagonist and daughters remain unnamed pending owner direction. All names and dialogue beyond the supplied premise are provisional.

## Original opening narration draft

"You come to me on the day my daughter's being picked off the tree, and you tell me this orange, this man who built a business with his own two hands, has been betrayed by his own daughters. A thousand dracs on their father's head. And I tell you, the Grapes are going to be the ones to collect.

"Those girls were running a beautiful bootlegging operation. We were making good money. Then they started muscling in, cutting their father out, getting rid of his best men. Johnny Apricot went down in a blaze of bullets.

"I wasn't always sour, you know. In my prime I was generous. I was charitable. But those orange girls, they know how to get to a man. The orange boys had better watch themselves, or those girls will fit them with a pair of jam shoes they'll never get out of."

Original voice performance and assets only; no copied film or Doom assets. The tone is serious crime fiction with fruit wordplay, not slapstick every sentence.

## Core gameplay

A deliberately simple retro first-person shooter: walk, strafe, aim, fire, switch weapons, interact, open doors, find keys, collect ammo and health, defeat foes and reach exits. Original compact 3D geometry and billboard or low-poly fruit gangsters. Exaggerated fruit-juice impacts instead of realistic gore. One deterministic simulation update per frame regardless of eye count. Use host-normalized input, shared shell recovery, local saves and existing audio/GL contracts. No required multiplayer, crafting, weapon upgrade trees, complex reload minigames or mandatory grinding. Optional secrets never block completion. Death allows restart or checkpoint; progress survives relaunch.

## Simple weapon roster (provisional)

Thirteen distinctive weapons, picked up in the world, with one primary fire action and a compact weapon selector. No attachments or complicated weapon statistics. All specifications below are game mechanics, not real-world equipment specifications.

| Weapon | Arcade purpose | Ammo | Typical chapter-local availability (provisional) |
|---|---|---|---|
| Bare Peel | Emergency punch; always available | None | 1 |
| Splat Pistol | Basic accurate single-shot sidearm | Seeds | 1 |
| Double Squeeze | Wide short-range burst | Pulp shells | 2–3 |
| Juicer | Rapid-fire classic mobster weapon | Seeds | 3–4 |
| Long Stem | Slow precision shot for distant foes | Heavy pits | 4–5 |
| Pulp Sweeper | Sustained heavy arcade fire | Seeds | 5–6 |
| Jam Jar | Thrown cartoon sticky splash; slows a small group | Jam jars | 6–7 |
| Rocket Pomegranate (RPG) | Straight-flying pomegranate rocket; broad cartoon splash | Rockets | 8–9 |
| Fruit Salvo | Three-fruit burst; scattered impacts across a group | Rockets | 7–9 |
| Pulp Fiction | Classic mobster-style heavy hand cannon; powerful single shot | Heavy pits | 3–6 |
| Jam Cannon | Lob a glob that leaves a temporary sticky slowing patch | Jam jars | 5–8 |
| Rind Reaper | Launch a spinning rind disc that passes through lined-up enemies | Rind discs | 5–8 |
| Ex-Squeeze-Me | Comically oversized citrus pressure blaster; short-range cone and knockback | Pulp shells | 6–9 |

Keep ammo and health visible and high contrast; reserve counts, feedback, empty-ammo sound and quick switch. A useful starter weapon remains viable throughout. No separate magazine-reload requirement for first release: Doom-style reserve ammo and fire cadence. Provide optional automatic cycling to a usable weapon when empty; keep manual choice available. Use one shared input profile for VR/ProxyVR, controller aiming independent of camera turning, and no weapon-specific physical gestures required. Distinct sound/shape/color and enemy reaction for each. Tune relative cadence, damage, range and pickups by actual gameplay replay; no final numeric balance assumed. Ensure all mandatory encounters have accessible resources and a recoverable completion route.

Owner-approved weapon names: Splat Pistol, Juicer, Rocket Pomegranate (RPG), Fruit Salvo, Pulp Fiction, Jam Cannon, Rind Reaper and Ex-Squeeze-Me. The six previously suggested launcher names are now separate weapons, not aliases. Distinct arcade functions, ammo sharing, models, animations, sounds and acquisition placements above remain provisional design choices. Keep all weapons single-action; use compact selection by weapon family with quick cycling and no complex inventory. Each chapter may feature a different subset of the advanced arsenal; all thirteen must be obtainable somewhere in the forty-level campaign, but none of the optional heavy weapons may be required to clear a chapter. Keep Jam Jar (hand-thrown) distinct from Jam Cannon (ranged lingering patch), Juicer (fast standard automatic) distinct from Pulp Sweeper (heavy sustained fire), and Fruit Salvo (multi-shot spread) distinct from Rocket Pomegranate (single splash projectile).

## Chapter-local arsenal (owner directive)

Exactly four sequential chapters, each ten levels long. On entering levels 01, 11, 21 or 31 as a new chapter, reset weapons, ammunition and equipped weapon to the chapter's starter loadout; no arsenal carries between chapters. Provisional starter is Bare Peel plus Splat Pistol and a modest seed reserve. Acquire additional weapons through chapter-local pickups; weapons and remaining ammunition persist between ordinary levels within the same chapter. The availability table is chapter-relative guidance, not a campaign-global unlock schedule; each chapter may vary placement and weapon selection but must be completable from its starter loadout. Preserve completed chapters, story progression, settings and saves. Health/armor reset policy is not specified by the owner and remains a separate decision. Save/reload or checkpoint retry within a chapter must restore its saved inventory rather than reapply a chapter-entry reset. Chapter boundary transition must be atomic and idempotent so reloading neither duplicates ammunition nor clears acquired weapons. Test all four chapter starts, all 36 intra-chapter transitions, chapter-boundary saves/reloads, and a full campaign replay.

## Unified town geography

Owner correction: the previous conceptual rectangular district grid is too regular. Replace it with an organically grown fruit town, shaped by terrain, historical trade and successive development rather than uniform zoning. Preserve the forty-level sequence and recognizable broad district relationships; boundaries overlap and streets need not follow cardinal axes.

Provisional geographic foundation: a meandering river bends around an older trading settlement on a raised terrace. A crooked market street follows the original river crossing; old lanes branch toward hillside orchards and irregular family landholdings. Later civic boulevards and art-deco towers cut through parts of the old fabric, leaving narrow alleys, triangular parcels, mismatched building setbacks, stairs and dead ends. Industrial sites occupy usable floodplain and former orchard land near freight sidings; docks follow the banks, warehouses intrude into residential blocks, bootlegging dens hide beneath ordinary businesses. Rail follows a gentler gradient than the streets; bridges and cuts create distinct crossings. Suburban ribbon development follows old roads out toward working farms, scattered orchards, vineyards, terraces and asymmetrical estates on hills, with retained hedges and historic walls. Avoid concentric rings, equal-size neighborhoods, ruler-straight riverbanks and mirrored road layouts. A newer short local grid is acceptable where its historical origin is evident, not as the town-wide pattern.

Author terrain and water first, then historical routes and crossing points, parcel boundaries, successive building footprints and infill, then underground/service connections. Keep a common coordinate system, elevations, landmark sightlines, street names and persistent entry/exit references. Roads should follow actual slopes and destinations; building footprints should respond to parcels. Each of forty levels has a unique playable floor plan, coherent adjacent exit/entry, critical route, optional secret, objective and tested navigation. Allow explicit loading transitions across intervening streets. Details are authored, not random noise: retain readable local landmarks, varied junctions, loops and shortcuts, avoid frustrating maze-only layouts. Exact master map, contour values and historical dates remain provisional until authored. No forty disconnected arenas.

## Forty-level sequential revenge campaign

Four chapters of exactly ten levels, with chapter-local weapon progression. Chapter I — The Bounty (01–10): city streets, towers and theaters. Chapter II — The Bootleg Empire (11–20): factories, freight, docks and dens. Chapter III — The Rotten Roots (21–30): western neighborhoods, corrupt civic network, suburbs and farms. Chapter IV — The Last Harvest (31–40): orchards, Plum family territory and estates. Chapter titles and invented events are provisional. Every level must have an authored layout and legitimate completion route.

| No. | Level | Setting and objective |
|---|---|---|
| 01 | A Thousand Dracs | Father's townhouse, kitchen, courtyard and residential alley; survive opening ambush and escape. |
| 02 | The Sour Mile | Downtown storefronts, alleys and apartments; reach Market Square. |
| 03 | Market of Bad Fruit | Covered market, stall lanes and balcony; retrieve Johnny's contact ledger. |
| 04 | Johnny Apricot | Social club, office, back stair and funeral parlor; discover the responsible crew. |
| 05 | The First Squeeze | Collection office, teller floor and vault; confront first Grape lieutenant. |
| 06 | Vine Street | Rowhouses, backyards and roof connectors; follow a courier toward Tower Row. |
| 07 | High-Rise Harvest | Office tower, lobby, stairwells, offices and roof; recover family accounts. |
| 08 | The Pitted Penthouse | Luxury apartments, restaurant and terraces; expose the financial crew. |
| 09 | The Grand Pulp | Ornate theater, auditorium, backstage, fly galleries and dressing rooms; find a secret meeting. |
| 10 | Last Show Tonight | Cinema, plaza and parking structure; confront a captain and reach canal road. |
| 11 | The Packing House | Sorting factory, loading bays and mezzanine; retrieve shipping manifests. |
| 12 | Pressed for Time | Juice plant, tanks, catwalks and filter rooms; unlock the maintenance route. |
| 13 | The Jam Works | Jam factory, kettle halls, pipe corridors and dispatch; recover seized shipment records. |
| 14 | The Cold Room | Refrigerated warehouse, freezer aisles and compressor room; find the transfer key. |
| 15 | Freight of Wrath | Rail yard, boxcars, switchyard and freight office; intercept the next shipment. |
| 16 | Down by the Docks | River wharves, sheds, cranes and gangplanks; clear the smuggling depot. |
| 17 | The Underpulp | Drainage tunnels, canal culverts and maintenance chambers; reach the hidden den. |
| 18 | The Speakeasy | Concealed bar, cellars, kitchen and service exits; find the bootlegging accounts. |
| 19 | The Still House | Clandestine distillery, fermenting rooms and warehouse; recover evidence of betrayal. |
| 20 | The Barrel Run | Barrel storage, truck court and loading tunnel; break the Grape distribution chain. |
| 21 | Bad Neighborhood | Western tenements, laundries, garages and courtyards; reach an old loyalist's hideout. |
| 22 | Fruit of the Union | Workshop and union hall, offices and meeting rooms; uncover the enforcers' pay records. |
| 23 | A Seed in City Hall | Civic offices, archives and council chambers; retrieve compromised records. |
| 24 | The Gilded Rind | Hotel, ballroom, kitchens and service stairs; reach the private gathering. |
| 25 | The Vine's End | Grape headquarters with courtyard and connected offices; defeat district boss and open north route. |
| 26 | Out of Town | Suburban streets, roadside shops and yards; cross the town boundary. |
| 27 | The Toll Orchard | Toll road, roadside depot and hedgerow lanes; recover rural gate access. |
| 28 | A Bitter Harvest | Working farm, barns, sheds and fields; pursue the diverted convoy. |
| 29 | Rotten Roots | Orchard rows, irrigation channels and storage buildings; find the hidden rural operation. |
| 30 | The Cider Cellar | Farmhouse, underground cellars and tasting rooms; confront rural distribution chief. |
| 31 | The Long Rows | Broad orchard, terraces and workers' huts; advance toward the ridge. |
| 32 | The Fruit Exchange | Agricultural auction hall, storage yards and trading offices; recover estate documents. |
| 33 | The Plum Line | Vineyard, winery and connecting service roads; break the Plum family's outer defenses. |
| 34 | The Old Grove | Ancestral orchard, chapel, mausoleum and garden walls; reveal Mr Prune's history. |
| 35 | The Estate Road | Ridge road, gatehouses, gardens and estate outbuildings; reach the family compound. |
| 36 | The House of Prune | Grand estate, reception rooms, library and terraces; confront the aging godfather. |
| 37 | The Orange Estate | Father's former family manor, private offices and servants' passages; recover his family records. |
| 38 | The Daughters' Business | Private bootlegging compound, offices and cellars; dismantle the daughters' final network. |
| 39 | Jam Shoes | Estate gardens, underground storage and enclosed courtyards; confront the remaining bounty crew. |
| 40 | Blood Orange | Final estate, hall, orchard and family confrontation; resolve the betrayal and reach credits. Exact ending requires owner approval. |

## Development gates

G01: Build one actual native vertical slice (level 01), complete walk/aim/fire/use, collision, enemy behavior, health/ammo, death/retry and exit. Use original assets and normal host lifecycle, verify real framebuffer and controller input.  
G02: Master city geometry and chapter-aware transition system; build chapter I (01–10) with distinct route graphs, chapter-local weapon pickups and save/resume.  
G03: Complete chapters II and III (11–30), factories, rail, docks, dens, city layouts and rural outskirts; validate fresh arsenal starts, intra-chapter carryover, ammo availability, navigation and campaign transitions.  
G04: Complete chapter IV (31–40), orchards and estates; verify all chapter boundaries and full legitimate campaign from fresh start to credits and replay.  
G05: Unified APK registration/package only when native module, assets and identity are valid; run production ABI, GL, save, all-game, installed Android and S9/Daydream performance acceptance. ProxyVR verification is conditional on that host being operational. Do not expose inert launcher entries. Preserve other titles and release policy.

First implementation priority is one playable level, not generating all maps or expanding peripheral systems. All five gates are open.
