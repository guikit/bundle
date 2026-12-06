# Android Support: Полноценная поддержка и сборка `guikit::native` + `guikit::sdl`

## Контекст

Ядро и прикладные модули экосистемы (`guikit`, `keel`, `text`, `geo`, `signal`, `cockpit`, `diagram`) уже написаны на чистом C++20/POSIX без привязки к десктопным ОС, все шрифты и ресурсы встраиваются через `guikit_embed_assets(...)`, GPU-рендерер `GlEs3Canvas` изначально работает на **OpenGL ES 3.0** (`#version 300 es`), а десктопный Linux-код (`X11`/`Wayland`) изолирован гардами `!defined(__ANDROID__)` и `AND NOT ANDROID`.

Для полноценной поддержки Android в обоих симметричных стеках (**Native Zero-SDL3** и **SDL3 + ThorVG**) без изменения пользовательского кода `MainWindow` необходимо закрыть 5 архитектурных слоёв.

---

## Предлагаемое чистое решение

### 1. Единая CMake-модель точки входа (`guikit_add_app`)
- [x] Добавить CMake-хелпер `guikit_add_app(<target> ...)`:
  - На Desktop (`Win32`, `Linux`, `macOS`) и `Emscripten` создаёт `add_executable(<target> ...)`.
  - При `if (ANDROID)` создаёт `add_library(<target> SHARED ...)`, сохраняя **неизменным пользовательский `int main(int, char*[])` с `guikit::MainWindow`**.
  - В `guikit::native` под Android экспортировать тонкий клей `ANativeActivity_onCreate`, запускающий поток приложения и вызывающий `main(...)`; в `guikit::sdl` использовать штатную связку `SDL_main` + `SDLActivity`.
- [x] Перевести `showroom/CMakeLists.txt` (`guikit_showroom` и `guikit_showroom_sdl`) и минимальные примеры на `guikit_add_app(...)`.

### 2. Вариант A — `guikit::native` под Android (Zero SDL3 / Zero ThorVG / Чистый NDK + `GlEs3Canvas`)
- [x] Добавить `NativePlatform::Android` (`GUIKIT_NATIVE_HAS_ANDROID=1`) и реализовать `native/src/guikit/native/android_platform_window.cpp` поверх системных библиотек NDK (`android`, `EGL`, `GLESv3`, `log` — 0 сторонних зависимостей):
  - **Реактивный цикл событий (`ALooper`)**: ожидание в `ALooper_pollOnce(timeoutMs, ...)` с **0% CPU и нулевым расходом батареи в простое** и мгновенным потокобезопасным пробуждением `WakeUp()` через `ALooper_wake()`.
  - **Жизненный цикл `EGL` и контекста GPU**: при повороте экрана и `onStop`/`onStart` пересоздавать только `EGLSurface` (`ANativeWindow`), сохраняя живым `EGLContext` (`EGL_KHR_surfaceless_context` / `1×1 Pbuffer`), чтобы не перекомпилировать шейдеры `GlEs3Canvas` и не сбрасывать глиф-атлас `keel::font`.
  - **Ввод `AInputQueue`**: обработка тач-событий (`AMOTION_EVENT_ACTION_*`), физических/Bluetooth клавиатур (`AKEYCODE_*` → единый физический маппинг `Key`) и системной кнопки/жеста `Back` (`Key::Escape` при открытых оверлеях/модалках).
  - **Компактная обёртка `GuiKitActivity` (1 файл Java/Kotlin без внешних SDK-зависимостей) + узкий JNI-мост**:
    - показ/скрытие экранной клавиатуры (`InputMethodManager`), приём UTF-8 текста и IME preedit (`OnTextInput` / `OnTextComposition`);
    - системный буфер обмена (`ClipboardManager`);
    - определение системной темы Dark/Light (`Configuration.UI_MODE_NIGHT_MASK` → `QuerySystemTheme()`);
    - метрики экрана (`DisplayMetrics.density` → `GetDpiScale()`, `xdpi/ydpi` → `GetDisplayPixelsPerMm()`);
    - системные отступы `WindowInsets` (вырез камеры, статус-бар, навигационная полоса и высота экранной клавиатуры IME);
    - асинхронные файловые диалоги через Storage Access Framework (`ACTION_OPEN_DOCUMENT` / `ACTION_CREATE_DOCUMENT` → `ShowFileDialogAsync`) и открытие ссылок (`ACTION_VIEW` → `OpenUrl`).

### 3. Вариант B — `guikit::sdl` под Android (`SDL3` + `ThorVG` / `SdlCanvas` + `FreeType`/`keel::font`)
- [x] Включить Android-конфигурацию `SDL3` в `sdl/CMakeLists.txt` и подключить штатные Java-исходники `org.libsdl.app.SDLActivity` из `sdl/third_party/SDL/android-project`.
- [x] Доработать `SdlPlatformWindow` под жизненный цикл Android:
  - обработка `SDL_EVENT_WILL_ENTER_BACKGROUND` / `SDL_EVENT_DID_ENTER_FOREGROUND` и пауза рендера при отсутствии активной поверхности;
  - чтение `SDL_GetWindowSafeArea(...)` и проброс safe-area отступов в `guikit::Context`;
  - передача `SDL_SetTextInputArea` и учёт прямоугольника экранной клавиатуры, чтобы она не перекрывала активное поле ввода;
  - проверка работы `SDL_ShowOpenFileDialog` / `SDL_ShowSaveFileDialog` и системного буфера обмена на Android.

### 4. Мобильный Touch UX и Safe Area в `guikit::core` (общий для `native` и `sdl`)
- [x] **Safe Area & IME Insets в `Context`**:
  - добавить `SetSafeAreaInsets(Padding)` и `SetKeyboardOcclusionHeight(f32)` в `Context`;
  - автоматически учитывать `safeAreaInsets` в shell-поверхностях (`HeaderBar`, `MenuBar`, `StatusBar`, `Sidebar`, `BottomPanel`, полноэкранных `Modal`) и автоматически прокручивать родительский `ScrollArea`, если экранная клавиатура перекрывает сфокусированный `InputField` / `TextArea` / `Console`.
- [x] **Нативные тач-жесты**:
  - пальцевый drag-scroll с инерцией (kinetic fling + порог `touchSlopDp`, чтобы не путать свайп с кликом по кнопке внутри списка) в `ScrollArea`, `Table`, `TreeView`, `CodeEditor`, `Console`, `Markdown`;
  - мультитач `pinch-to-zoom` + панорамирование двумя пальцами в `MapView`, `SignalView`, `SonarView`, `WaterfallView`, `ImageView`, `Scene` и `BpmnEditor`;
  - вызов `ContextMenu` по `long-press` на сенсорном экране.

### 5. Единый Gradle-проект с двумя `productFlavors` и скрипты сборки
- [x] Создать чистый проект `android/` в `bundle` (или `showroom/android/`) с двумя `productFlavors` на одной кодовой базе `showroom`:
  - `native` (`applicationIdSuffix ".native"`): собирает `guikit_showroom` (`guikit::native` + `GlEs3Canvas` + `keel::font`, нулевые сторонние зависимости, минимальный размер APK);
  - `sdl` (`applicationIdSuffix ".sdl"`): собирает `guikit_showroom_sdl` (`guikit::sdl` + `ThorVG` + `FreeType`).
- [x] Добавить ABI-профили `arm64-v8a` (основной для устройств) и `x86_64` (для Android Emulator), поддержку 16 KB page size (`-Wl,-z,max-page-size=16384` для Android 15+).
- [x] Добавить симметричные скрипты сборки и запуска по аналогии с Desktop/Web:
  - `scripts/linux/android-native-build.sh`, `scripts/linux/android-native-run.sh`
  - `scripts/linux/android-sdl-build.sh`, `scripts/linux/android-sdl-run.sh`
  - `scripts/windows/android-native-build.cmd`, `scripts/windows/android-sdl-build.cmd`

---

## Ограничения и критерии приёмки

- Пользовательский C++20 код приложений на `guikit::MainWindow` компилируется под Desktop, WebAssembly, Android Native и Android SDL3 **без `#ifdef __ANDROID__` в прикладном коде**.
- Полное соблюдение правил `keel` и zero-STL чистоты публичных заголовков (`*_header_purity_scan`, `guikit_ecosystem_encapsulation_guard`), ни одного JNI/NDK заголовка (`<jni.h>`, `<android/*>`) в публичных `include/`.
- В простое (без касаний и анимаций) оба APK-варианта спят в реактивном режиме (`0% CPU`), корректно переживают поворот экрана, смену системной темы Dark/Light, сворачивание/разворачивание и вызов экранной клавиатуры без потери GPU-ресурсов и состояния UI.
- Обе сборки (`assembleNativeRelease` и `assembleSdlRelease`) проходят с **0 warnings, 0 errors**, выравнивание сегментов `.so` совместимо с Android 15+ (16 KB page size).
