# Sitka waterfront and boats

![Six views of Sitka and the practice harbor](sitka-waterfront.png)

The Crescent Harbor views follow a player along the municipal Float 2 route. The fleet uses municipal slip locations and authored vessels. Lincoln Street building outlines and tagged heights come from © OpenStreetMap contributors (ODbL). Foundation details and surface colors are authored. NOAA ENC chart land and USGS 3DEP elevations supply the survey geometry. The practice harbor office, net shed and player berth are part of the fictional training area. [OpenStreetMap attribution and source](../../../../../data/sitka/geography/crescent-harbor/BUILDING-DATA-NOTICE.txt)

| Stereo framebuffer | Location and interaction |
| --- | --- |
| [Lincoln Street](crescent-waterfront-stereo.png) | Look inland from the geographic gangway. |
| [Moored trawler](crescent-trawler-stereo.png) | Use the right pad to take the deck-height view, walk along Float 2, then turn toward slip 2-28. |
| [Float 2 overview](crescent-overview-stereo.png) | Follow the net bundle delivery to berth 2-4. |
| [Terrain survey](survey-stereo.png) | Follow the chart cue to the Crescent Harbor shore sample. |
| [Practice office and shed](practice-office-stereo.png) | Walk to the shore and look back toward the service desk. |
| [Player's dinghy](practice-berth-stereo.png) | Approach the berth on foot before boarding. |

![Four exterior boat models](sitka-boats.png)

The exterior plates show the production meshes at different camera distances so each hull fills its panel. The skiff has rod racks and an outboard, the pilothouse adds shelter and outriggers, and the trawler carries all available fittings. The dinghy has the starter fitout. [Full stereo frames for all four hulls](hulls-stereo.png).

## Reproduce the captures

The capture host runs the module's start, update, frame preparation and two eye render callbacks. It uses a fresh in-memory save and the same Sitka terrain, building and sky assets available to the game. The look directions represent simulated headset poses. The exterior plates call the module's boat mesh builder and GLES renderer with a review camera. The images were captured in an EGL pbuffer on desktop Mesa llvmpipe, with 736 × 480 pixels per eye.

From the repository root on Linux with C++17, EGL, GLES2 and zlib development files installed, run the following.

```sh
work=$(mktemp -d)
gallery=docs/gallery/sitka/waterfront/2026-11-30
python3 scripts/sitka/stage_native_land_assets.py --output "$work/assets"
g++ -std=c++17 -O2 -Iapp/src/main/jni/native "$gallery/capture.cpp" \
  -lEGL -lGLESv2 -lz -o "$work/sitka-capture"
EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 \
  "$work/sitka-capture" "$work/assets" "$work/frames"
```

The source revision, image sizes and SHA-256 digests are in [the manifest](gallery.json).

## Installed Android captures

The Android 10 emulator installed the unified debug APK. Through the hub input path it switched from overview to deck height, restored the same overview, completed the four handoffs and reopened twice. The instrumented run rendered both eyes and saved the final eye at 512 × 512. [Deck height at Float 2](android-crescent-float-2.png) · [Receipt at the gangway](android-crescent-receipt.png) · [APK and full test log](https://github.com/mrcalzon02/ReverieVR/actions/runs/46540104826/artifacts/15437281514)
