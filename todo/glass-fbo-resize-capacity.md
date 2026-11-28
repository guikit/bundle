# GlEs3Canvas Follow-up: Избежать переаллокации 5 Glass FBO на каждый пиксель ресайза

## Контекст

В `native/src/guikit/native/gl_es3_canvas.cpp` (`GlEs3Canvas::Impl::EnsureGlassResources()`, строки ~1791–1811) при активном `ChromeStyle::Glass` (`FrameTreatment::Glass`) на каждый кадр с изменившимся `fbWidth` или `fbHeight` вызывается `ReleaseGlassFbos()` и заново создаются **5 FBO + 5 RGBA8 текстур + stencil RBO**:
- `sceneFbo` (`sceneTex` + `sceneStencilRbo`) — `fbWidth × fbHeight`
- `sceneSnapFbo` (`sceneSnapTex`) — `fbWidth × fbHeight`
- `blurFbo[0..2]` (`blurTex[0..2]`) — 3 уровня Dual-Kawase (`1/2`, `1/4`, `1/8`)

Во время живого ресайза OS-окна в режиме `Glass` это означает постоянное уничтожение и пересоздание 5 полноэкранных/пирамидальных GPU-ресурсов на каждый шаг изменения размера окна, что провоцирует драйверные аллокации и микростаттеры (особенно на HiDPI/4K и WebGL2/iGPU).

---

## Предлагаемое чистое решение

Разделить **ёмкость буфера** (`glassCapW × glassCapH`) и **активную область рендера** (`fbWidth × fbHeight`), не трогая публичный API:

- [ ] **Квантованная ёмкость FBO с гистерезисом сжатия**
  - Аллоцировать `sceneFbo`, `sceneSnapFbo` и пирамиду `blurFbo[0..2]` с запасом, округлённым вверх (например, кратно `128 px` или `256 px`), пересоздавать только если:
    - `fbWidth > glassCapW || fbHeight > glassCapH`, либо
    - окно заметно уменьшилось (например, площадь < 40–50% от capacity в течение N кадров / после завершения ресайза), чтобы не держать лишний VRAM навсегда.
- [ ] **Аккуратный UV-маппинг и edge-clamping во всех 4 Glass-шейдерах**
  - `kBlitFragBody` (`PresentSceneFboToDefault`): сэмплировать только `[0 .. uvMax]` (`fbSize / capSize`), либо использовать `glBlitFramebuffer` по активному прямоугольнику.
  - `kKawaseDownFragBody` и `kKawaseUpFragBody` (`RunDualKawaseBlur`): передать `u_UvMax` (`(activeW - 0.5) / capW`, `(activeH - 0.5) / capH`) и делать `clamp(uv, u_UvMin, u_UvMax)` при каждом тапе, чтобы в размытие на правом/нижнем краю окна не подтекали мусорные тексели за пределами активного `fbWidth × fbHeight`.
  - `kGlassFragBody` (`ReplayGlass`): пересчитать `baseUv` относительно `glassCap` и зажать `uvC` / `uvR` / `uvB` в пределах активной области (`u_UvMax`) с учётом `refractUv` и `dispUv`.
  - `EnsureSceneFboActive` / `RunDualKawaseBlur`: проверять координаты `glBlitFramebuffer` и `glScissor` с учётом Y-flip относительно `fbHeight` (active) vs `glassCapH` (backing texture) — проще всего привязать активный регион к `glY = 0` или к `top` и не перепутать origin!

---

## Ограничения и критерии приёмки

- Нулевые визуальные артефакты (никакого «подтекания» чёрных/старых пикселей по правому и нижнему краю при рефракции и Dual-Kawase blur) на всех разрешениях и масштабах DPI.
- Работает одинаково на Desktop OpenGL 3.3 Core (Win32), OpenGL ES 3.0 (Linux X11/Wayland) и WebGL 2.0 (Emscripten).
- При живом ресайзе на `ChromeStyle::Glass` `ReleaseGlassFbos()` не вызывается на каждый кадр, пока размер окна укладывается в текущую capacity.
- **0 warnings, 0 errors** в Debug, Release и Native Release, все CTest-сьюты проходят.
