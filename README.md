# guikit/bundle

Unified workspace, umbrella CMake target (`guikit::all`), and full 40-screen **GuiKit Showroom** interactive showcase (`guikit_showroom` / `guikit_showroom_sdl`) for the **GuiKit** C++20 ecosystem (Native Desktop & WebAssembly).

GuiKit ships with its own zero-dependency native platform/GPU backend (**Win32 / X11 / Wayland / Emscripten + OpenGL ES 3.0 / GL 3.3 / WebGL2**) and built-in **`keel::font`** C++20 TrueType/OpenType glyph rasterizer, with **optional** **SDL3**, **ThorVG**, and **FreeType** backends.

👉 **[Live Interactive Demo (WebAssembly): https://guikit.github.io/demo/](https://guikit.github.io/demo/)**

## SAST Tools

[![PVS-Studio](https://img.shields.io/badge/PVS--Studio-SAST%20Verified-01a8e5?style=for-the-badge)](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source)

[PVS-Studio](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source) - static code analyzer for Enterprise (C, C++, C#, Go, and Java) and Web (JS and TS) development.

## Screenshots

| **Workspace & Rich Markdown Engine** | **S-52 / ENC Marine GIS Vector Chart** |
| :---: | :---: |
| ![Workspace & Rich Markdown](https://raw.githubusercontent.com/guikit/guikit/main/docs/screenshots/markdown_workspace.png) | ![Marine GIS Chart](https://raw.githubusercontent.com/guikit/geo/main/docs/screenshots/gis_chart.png) |
| **PPI 360° Sonar Radar (`SonarView`)** | **Waveform + STFT Spectrogram (`SignalView`)** |
| ![Sonar Radar](https://raw.githubusercontent.com/guikit/signal/main/docs/screenshots/sonar_radar.png) | ![Signal View](https://raw.githubusercontent.com/guikit/signal/main/docs/screenshots/signal_view.png) |
| **RTSA Spectral Waterfall (`WaterfallView`)** | **Avionics Primary Flight Display (`AttitudeView`)** |
| ![Spectral Waterfall](https://raw.githubusercontent.com/guikit/signal/main/docs/screenshots/waterfall_view.png) | ![Attitude PFD](https://raw.githubusercontent.com/guikit/cockpit/main/docs/screenshots/attitude_pfd.png) |
| **Automotive Cockpit & ADAS (`CarClusterView`)** | **BPMN 2.0 Modeler & Token Sim (`BpmnEditor`)** |
| ![Car Cluster](https://raw.githubusercontent.com/guikit/cockpit/main/docs/screenshots/car_cluster.png) | ![BPMN 2.0 Modeler](https://raw.githubusercontent.com/guikit/diagram/main/docs/screenshots/bpmn_modeler.png) |

---

## Included Repositories

| Module | CMake Target | Description |
| :--- | :--- | :--- |
| [`guikit`](https://github.com/guikit/guikit) | `guikit::guikit` | Pure C++20 immediate-mode vector GUI core (zero-STL, `keel` only): layout engine, widgets, panels, `DockArea`, `DragDrop`, `CanvasWidget`, `Scene`, `ImageView`, `TestDriver`, `i18n` (`Locale`, `I18nCatalog`, CLDR plurals) |
| [`native`](https://github.com/guikit/native) | `guikit::native` | GuiKit's own native platform windowing (Win32 / X11 / Wayland / Emscripten) and OpenGL ES 3.0 / GL 3.3 / WebGL2 2D vector renderer (zero SDL3, zero ThorVG) |
| [`text`](https://github.com/guikit/text) | `guikit::text` | Standalone glyph rasterizer & LRU glyph cache powered by built-in `keel::font` (TrueType/OpenType) with optional **FreeType** backend |
| [`sdl`](https://github.com/guikit/sdl) | `guikit::sdl` | *(Optional)* **SDL3** windowing, GLSL shader underlays, and **ThorVG** CPU vector rasterizer backend |
| [`geo`](https://github.com/guikit/geo) | `guikit::geo` | Cartography, 7 geodetic projections, GeoJSON I/O, S-52/ENC marine GIS engine, OSM tile provider, and `guikit::geo::MapView` |
| [`signal`](https://github.com/guikit/signal) | `guikit::signal` | DSP Waveform + STFT Spectrogram (`SignalView`), Polar Sonar/Radar (`SonarView`), and RTSA Waterfall (`WaterfallView`) |
| [`cockpit`](https://github.com/guikit/cockpit) | `guikit::cockpit` | Avionics Primary Flight Display (`AttitudeView`) and Automotive Instrument Cluster (`CarClusterView`) |
| [`diagram`](https://github.com/guikit/diagram) | `guikit::diagram` | Interactive BPMN 2.0 Modeler & Token Simulator (`BpmnEditor`) |
| [`showroom`](https://github.com/guikit/showroom) | `guikit_showroom` / `guikit_showroom_sdl` | Unified 40-screen **GuiKit Showroom** interactive studio & live C++20 code generator showcasing all modules |

---

## Quick Start

### 1. Clone with All Submodules
```bash
git clone --recursive https://github.com/guikit/bundle.git
cd bundle
```

### 2. Desktop Build, Test & Run
**Linux:**
```bash
# Install X11 / Wayland / OpenGL development headers (Ubuntu / Debian / Fedora / Arch)
./scripts/linux/install-deps.sh

# Configure, build & run all ecosystem tests
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure

# Native showcase (GuiKit's own native backend + keel::font + OpenGL ES3 — zero SDL3 / ThorVG / FreeType)
./scripts/linux/native-build.sh
./scripts/linux/native-run.sh

# Optional SDL3 + ThorVG + FreeType showcase
./scripts/linux/sdl-build.sh
./scripts/linux/sdl-run.sh
```

**Windows:**
```cmd
:: Native showcase (GuiKit's own native backend + keel::font — zero SDL3 / ThorVG / FreeType)
scripts\windows\native-build.cmd
scripts\windows\native-run.cmd

:: Optional SDL3 + ThorVG + FreeType showcase
scripts\windows\sdl-build.cmd
scripts\windows\sdl-run.cmd
```

### 3. WebAssembly Build, Local Preview & GitHub Pages Deploy
**Linux:**
```bash
# Build WebAssembly bundle (auto-installs local .emsdk if needed)
./scripts/linux/web-build.sh

# Build, start local HTTP server, and open in browser
./scripts/linux/web-run.sh

# Build and publish to GitHub Pages (https://guikit.github.io/demo/)
./scripts/linux/web-publish.sh
```

**Windows:**
```cmd
scripts\windows\web-build.cmd
scripts\windows\web-run.cmd
scripts\windows\web-publish.cmd
```

---

## Using `guikit::all` in CMake

```cmake
add_subdirectory(bundle)
target_link_libraries(my_app PRIVATE guikit::all)
```

## License

BSD Zero Clause License (`0BSD`). See [LICENSE](LICENSE) for details.
