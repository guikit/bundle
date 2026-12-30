<p align="center">
  <img src="https://raw.githubusercontent.com/guikit/guikit/main/docs/screenshots/guikit_logo.png" alt="guikit logo" width="88" height="88">
</p>

<h1 align="center">guikit/bundle</h1>

<p align="center">
  <strong>Unified C++20 workspace, umbrella target (<code>guikit::all</code>), and 42-screen interactive Showroom</strong><br>
  Zero-dependency native Desktop (Win32 · X11 · Wayland) &amp; WebAssembly showcase combining GuiKit UI, GIS, DSP/Radar, Avionics, Scientific Plotting &amp; BPMN.
</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-0BSD-2ea44f.svg" alt="License: 0BSD"></a>
  <a href="https://en.cppreference.com/w/cpp/20"><img src="https://img.shields.io/badge/C%2B%2B-20-00599C.svg" alt="C++20"></a>
  <a href="https://github.com/guikit/guikit"><img src="https://img.shields.io/badge/dependencies-zero-0e7490.svg" alt="Zero Dependencies"></a>
  <a href="https://guikit.github.io/demo/"><img src="https://img.shields.io/badge/live_demo-WebAssembly-3b82f6.svg" alt="Live WebAssembly Demo"></a>
  <a href="https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source"><img src="https://img.shields.io/badge/PVS--Studio-SAST_Verified-01a8e5.svg" alt="PVS-Studio SAST Verified"></a>
</p>

<p align="center">
  <a href="https://guikit.github.io/demo/"><strong>▶ Launch Live Interactive Demo in Browser (WebAssembly)</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/guikit/guikit">Core Library (<code>guikit/guikit</code>)</a>
  &nbsp;·&nbsp;
  <a href="https://github.com/guikit/mobile">Mobile (<code>guikit/mobile</code>)</a>
</p>

---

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
| [`guikit`](https://github.com/guikit/guikit) | `guikit::guikit` | Pure C++20 immediate-mode vector GUI core (zero-STL, `keel` only): layout engine, widgets, `DockArea`, `DragDrop`, `CanvasWidget`, `Scene`, `ImageView`, `TestDriver`, `i18n` (`Locale`, `I18nCatalog`, CLDR plurals) |
| [`native`](https://github.com/guikit/native) | `guikit::native` | Zero-dependency native platform windowing (Win32 / X11 / Wayland / Emscripten / Android NDK) with CSD, IME & clipboard |
| [`gl`](https://github.com/guikit/gl) | `guikit::gl` | Hardware-accelerated OpenGL ES 3.0 / GL 3.3 Core / WebGL 2.0 instanced SDF & 2D vector `ICanvas` (zero `glad`/`glew`) |
| [`sw`](https://github.com/guikit/sw) | `guikit::sw` | Pure SIMD CPU software rasterizer (`SwCanvas`) for GPU-less embedded targets & deterministic headless rendering |
| [`text`](https://github.com/guikit/text) | `guikit::text` | Standalone glyph rasterizer & LRU glyph cache powered by built-in `keel::font` (TrueType/OpenType/LCD) or optional **FreeType** |
| [`sdl`](https://github.com/guikit/sdl) | `guikit::sdl` | *(Optional)* **SDL3** windowing, GLSL shader underlays, and **ThorVG** CPU vector rasterizer backend |
| [`plot`](https://github.com/guikit/plot) | `guikit::plot` | Scientific 2D/3D plotting workbench (Cartesian, Statistical, Heatmap/Contour, Polar, 3D Surface/Mesh + SVG/PNG export) |
| [`geo`](https://github.com/guikit/geo) | `guikit::geo` | Cartography, 7 geodetic projections, GeoJSON I/O, S-52/ENC marine GIS engine, OSM tile provider, and `guikit::geo::MapView` |
| [`signal`](https://github.com/guikit/signal) | `guikit::signal` | DSP Waveform + STFT Spectrogram (`SignalView`), Polar Sonar/Radar (`SonarView`), and RTSA Waterfall (`WaterfallView`) |
| [`cockpit`](https://github.com/guikit/cockpit) | `guikit::cockpit` | Avionics Primary Flight Display (`AttitudeView`) and Automotive Instrument Cluster (`CarClusterView`) |
| [`diagram`](https://github.com/guikit/diagram) | `guikit::diagram` | Interactive BPMN 2.0 Modeler & Token Simulator (`BpmnEditor`) |
| [`showroom`](https://github.com/guikit/showroom) | `guikit_showroom` / `guikit_showroom_sdl` | Unified **GuiKit Showroom** interactive studio & live C++20 code generator showcasing all modules |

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

---

## Static Analysis (SAST)

[![PVS-Studio](https://img.shields.io/badge/PVS--Studio-SAST%20Verified-01a8e5?style=for-the-badge)](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source)

Verified with [PVS-Studio](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source) — static code analyzer for Enterprise (C, C++, C#, Go, and Java) and Web (JS and TS) development.

---

## License

BSD Zero Clause License ([`0BSD`](LICENSE)).
