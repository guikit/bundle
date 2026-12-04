#include "../demo_context.hpp"

namespace guikit::demo {

namespace {

// ============================================================================
// Theme Studio Static Catalogs (EN / RU / DE / FR)
// ============================================================================

static constexpr guikit::TranslationEntry kTsEn[] = {
    {"ts.window_title",           "Theme Studio — Palette × Chrome × Fill & Tokens"},

    // Stage Tabs & Menus
    {"ts.tab.tokens",             "Tokens"},
    {"ts.tab.typography",         "Typography"},
    {"ts.tab.surfaces",           "Surfaces"},
    {"ts.tab.actions",            "Actions"},
    {"ts.tab.fields",             "Fields"},
    {"ts.tab.controls",           "Controls"},
    {"ts.tab.display",            "Display"},

    {"ts.menu.file",              "File"},
    {"ts.menu.copy_json",         "Copy Theme JSON"},
    {"ts.menu.copied_toast",      "Copied ThemeSpec JSON to clipboard"},
    {"ts.menu.reset_defaults",    "Reset to Defaults"},
    {"ts.menu.theme",             "Theme"},
    {"ts.menu.base_preset",       "Base Preset"},
    {"ts.menu.randomize",         "Harmonic Randomize"},
    {"ts.menu.color_morph",       "Color Morph (LerpColors)"},
    {"ts.menu.chrome",            "Chrome"},
    {"ts.menu.sec_chrome",        "CHROME STYLE"},
    {"ts.menu.sec_fill",          "FILL STYLE"},
    {"ts.menu.sec_shell",         "SHELL STYLE"},
    {"ts.menu.view",              "View"},
    {"ts.menu.sec_stage_tab",     "STAGE TAB"},

    {"ts.tb.randomize",           "Randomize"},
    {"ts.tb.randomize_tip",       "Generate a harmonic color scheme"},
    {"ts.tb.reset",               "Reset"},
    {"ts.tb.reset_tip",           "Reset all theme studio overrides"},
    {"ts.tb.floating",            "Floating"},
    {"ts.tb.floating_tip",        "Toggle Docked vs Floating shell panels"},
    {"ts.tb.morph",               "Morph"},
    {"ts.tb.morph_tip",           "Toggle UiTheme::LerpColors color morphing"},

    {"ts.sb.floating_shell",      "Floating Shell"},
    {"ts.sb.docked_shell",        "Docked Shell"},
    {"ts.sb.contrast",            "Contrast {0}:1"},

    // Tab 0: Tokens
    {"ts.tok.palette",            "Color Palette"},
    {"ts.tok.sec_surfaces",       "SURFACES"},
    {"ts.tok.sec_ink_borders",    "INK & BORDERS"},
    {"ts.tok.sec_semantic",       "SEMANTIC"},
    {"ts.tok.wcag",               "WCAG 2.1 Contrast"},
    {"ts.tok.radius_scale",       "Radius Scale"},
    {"ts.tok.spacing_scale",      "Spacing Scale"},

    // Tab 1: Typography
    {"ts.typo.headings",          "Headings (H1 – H6)"},
    {"ts.typo.h1",                "Display Page Heading"},
    {"ts.typo.h2",                "Major Workspace Section"},
    {"ts.typo.h3",                "Panel & Dialog Title"},
    {"ts.typo.h4",                "Card Group Header"},
    {"ts.typo.h5",                "Compact Block Heading"},
    {"ts.typo.h6",                "INSPECTOR CATEGORY LABEL"},
    {"ts.typo.text_roles",        "Text Roles"},
    {"ts.typo.r_headline",        "Headline Small"},
    {"ts.typo.r_title_lg",        "Title Large"},
    {"ts.typo.r_title_md",        "Title Medium"},
    {"ts.typo.r_body_lg",         "Body Large paragraph copy"},
    {"ts.typo.r_body_md",         "Body Medium standard copy"},
    {"ts.typo.r_body_sm",         "Body Small secondary copy"},
    {"ts.typo.r_label_md",        "Label Medium"},
    {"ts.typo.ink_hierarchy",     "Ink Hierarchy"},
    {"ts.typo.ink_primary",       "Primary"},
    {"ts.typo.ink_secondary",     "Secondary"},
    {"ts.typo.ink_muted",         "Muted"},
    {"ts.typo.ink_accent",        "Accent"},
    {"ts.typo.ink_disabled",      "Disabled"},
    {"ts.typo.paragraph_lh",      "Paragraph & Line Height"},
    {"ts.typo.pangram",           "Sphinx of black quartz, judge my vow. Crisp typographic rhythm balances density and legibility across forms, inspectors, and technical documentation."},
    {"ts.typo.syntax_palette",    "Syntax Palette"},

    // Tab 2: Surfaces
    {"ts.surf.flat_desc",         "Standard card & panel"},
    {"ts.surf.sunken_desc",       "Recessed well & list tray"},
    {"ts.surf.raised_desc",       "Elevated card & dialog"},
    {"ts.surf.popup_desc",        "Menu, popover & toast layer"},
    {"ts.surf.refraction",        "Backdrop & Glass Refraction"},
    {"ts.surf.gpu_blur",          "GPU Backdrop Blur"},
    {"ts.surf.sw_fallback",       "Software Fallback"},
    {"ts.surf.raised_title",      "Raised Surface"},
    {"ts.surf.raised_copy",       "Switch Chrome to Glass to inspect live refraction, Kawase blur & rim lighting."},
    {"ts.surf.glass_action",      "Glass Action"},
    {"ts.surf.popup_title",       "Popup / Overlay"},
    {"ts.surf.popup_copy",        "Higher frost & tint density keeps overlay copy sharp over vibrant imagery."},
    {"ts.surf.confirm",           "Confirm"},
    {"ts.surf.shell_tokens",      "Shell Framing Tokens"},
    {"ts.surf.elev_shadows",      "Elevation Shadows"},
    {"ts.surf.yes",               "Yes"},
    {"ts.surf.no",                "No"},
    {"ts.surf.gradients",         "Per-Surface & Toolbar Gradients"},
    {"ts.surf.build",             "Build"},
    {"ts.surf.deploy",            "Deploy"},
    {"ts.surf.settings",          "Settings"},
    {"ts.surf.linear_card",       "Linear Surface + Border"},
    {"ts.surf.linear_desc",       "StateColor::LinearGradient on Card background & border."},
    {"ts.surf.radial_card",       "Radial Spotlight Card"},
    {"ts.surf.radial_desc",       "StateColor::RadialGradient adapts to any ChromeStyle (including Glass)."},

    // Tab 3: Actions
    {"ts.act.buttons",            "Buttons"},
    {"ts.act.sec_variants",       "VARIANTS"},
    {"ts.act.sec_styles",         "STYLES & ICONS"},
    {"ts.act.sec_gradients",      "PER-WIDGET GRADIENTS"},
    {"ts.act.sec_disabled",       "DISABLED"},
    {"ts.act.save",               "Save"},
    {"ts.act.icon_btn_tip",       "Icon button"},
    {"ts.act.dropdowns",          "Dropdown Triggers"},
    {"ts.act.export_png",         "Export PNG"},
    {"ts.act.export_svg",         "Export SVG"},
    {"ts.act.copy_json",          "Copy JSON"},
    {"ts.act.build_run",          "Build & Run"},
    {"ts.act.navigation",         "Navigation"},
    {"ts.act.day",                "Day"},
    {"ts.act.week",               "Week"},
    {"ts.act.month",              "Month"},
    {"ts.act.general",            "General"},
    {"ts.act.appearance",         "Appearance"},
    {"ts.act.shortcuts",          "Shortcuts"},

    // Tab 4: Fields
    {"ts.fld.inputs",             "Input Fields & Validation"},
    {"ts.fld.clearable",          "Default (Clearable)"},
    {"ts.fld.filled",             "Filled Style"},
    {"ts.fld.disabled",           "Disabled"},
    {"ts.fld.success",            "Success Status"},
    {"ts.fld.warning",            "Warning Status"},
    {"ts.fld.danger",             "Danger Status"},
    {"ts.fld.selectors",          "Selectors & Pickers"},
    {"ts.fld.low_latency",        "Low Latency"},
    {"ts.fld.balanced",           "Balanced"},
    {"ts.fld.high_precision",     "High Precision"},

    // Tab 5: Controls
    {"ts.ctl.checked",            "Checked"},
    {"ts.ctl.unchecked",          "Unchecked"},
    {"ts.ctl.opt_a",              "Option A"},
    {"ts.ctl.opt_b",              "Option B"},
    {"ts.ctl.enabled",            "Enabled"},
    {"ts.ctl.off",                "Off"},
    {"ts.ctl.sliders",            "Sliders"},
    {"ts.ctl.knobs",              "Knobs"},

    // Tab 6: Display
    {"ts.dsp.tags",               "Tags"},
    {"ts.dsp.indeterminate",      "Indeterminate"},
    {"ts.dsp.left_ch",            "Left Channel"},
    {"ts.dsp.right_ch",           "Right Channel"},
    {"ts.dsp.supply_v",           "Supply Voltage"},
    {"ts.dsp.bus_voltage",        "BUS VOLTAGE"},
    {"ts.dsp.clock_rate",         "Clock Rate"},
    {"ts.dsp.sample_clock",       "SAMPLE CLOCK"},
    {"ts.dsp.die_temp",           "Die Temp"},
    {"ts.dsp.thermal",            "THERMAL"},

    // Inspector
    {"ts.insp.apply_app",         "Apply to App"},
    {"ts.insp.apply_app_tip",     "Also apply the Preview Theme to the outer Demo application shell"},
    {"ts.insp.rand_tip",          "Generate a harmonic WCAG-compliant theme"},
    {"ts.insp.reset_tip",         "Reset all tokens to default"},
    {"ts.insp.acc_preset",        "THEME PRESET"},
    {"ts.insp.combos",            "Orthogonal Cross-Combos"},
    {"ts.insp.combos_desc",       "Any color palette combined with any ChromeStyle & FillStyle"},
    {"ts.insp.acc_appearance",    "APPEARANCE & PALETTE"},
    {"ts.insp.chrome_style",      "Chrome Style"},
    {"ts.insp.chrome_desc",       "Structural look-and-feel (color-independent)"},
    {"ts.insp.fill_style",        "Fill Style"},
    {"ts.insp.fill_desc",         "Semantic emphasis fill (Solid / Soft / Outline / Gradient)"},
    {"ts.insp.layer_contrast",    "Layer Contrast"},
    {"ts.insp.layer_desc",        "Separation between background, cards & borders"},
    {"ts.insp.brand_accent",      "Brand Accent"},
    {"ts.insp.neutral_tint",      "Neutral Tint"},
    {"ts.insp.syntax_scheme",     "Syntax Scheme"},
    {"ts.insp.acc_scrollbar",     "SCROLLBAR"},
    {"ts.insp.auto_chrome",       "Auto (Match Chrome)"},
    {"ts.insp.sb_style",          "Scrollbar Style"},
    {"ts.insp.sb_desc",           "Modern pill, Flat (Win10/IDE), Classic 3D, or Framed"},
    {"ts.insp.custom_width",      "Custom Width"},
    {"ts.insp.arrow_btns",        "Arrow Buttons"},
    {"ts.insp.arrow_glyph",       "Arrow Glyph"},
    {"ts.insp.thumb_inset",       "Thumb Inset"},
    {"ts.insp.always_track",      "Always Show Track"},
    {"ts.insp.corner_box",        "Corner Box"},
    {"ts.insp.acc_slider",        "SLIDER"},
    {"ts.insp.thumb_shape",       "Thumb Shape"},
    {"ts.insp.thumb_shape_desc",  "Circle, Ring (Fluent), Square, Pointer 3D, or Bar"},
    {"ts.insp.track_style",       "Track Style"},
    {"ts.insp.tick_style",        "Tick Style"},
    {"ts.insp.track_caps",        "Track Caps"},
    {"ts.insp.track_caps_desc",   "Pill-rounded or sharp rectangular track ends"},
    {"ts.insp.track_thick",       "Track Thickness"},
    {"ts.insp.thumb_size",        "Thumb Size"},
    {"ts.insp.acc_tokens",        "SURFACE & SEMANTIC TOKENS"},
    {"ts.insp.card_surface",      "Card Surface"},
    {"ts.insp.primary_text",      "Primary Text"},
    {"ts.insp.acc_geometry",      "GEOMETRY & ELEVATION"},
    {"ts.insp.sharp",             "Sharp"},
    {"ts.insp.crisp",             "Crisp"},
    {"ts.insp.std",               "Std"},
    {"ts.insp.soft",              "Soft"},
    {"ts.insp.win_corners",       "Window Corners"},
    {"ts.insp.win_corners_desc",  "OS window frame rounding (Auto derives from radius)"},
    {"ts.insp.font_scale",        "Font Scale"},
    {"ts.insp.line_height",       "Line Height"},
    {"ts.insp.border_scale",      "Border Width Scale"},
    {"ts.insp.shadow_int",        "Shadow Intensity"},
    {"ts.insp.shadow_desc",       "0.00x = Flat / No shadows"},
    {"ts.insp.shell_chrome",      "Shell Chrome"},
    {"ts.insp.acc_a11y",          "ACCESSIBILITY & MOTION"},
    {"ts.insp.focus_ring_w",      "Focus Ring Width"},
    {"ts.insp.focus_ring_desc",   "Keyboard focus stroke in dp"},
    {"ts.insp.disabled_op",       "Disabled Opacity"},
    {"ts.insp.anim_scale",        "Animation Scale"},
    {"ts.insp.anim_desc",         "0.00x enables Reduced Motion"},
    {"ts.insp.acc_morph",         "COLOR MORPHING (LERP)"},
    {"ts.insp.target_pal",        "Target Palette B"},
    {"ts.insp.color_blend",       "Color Blend"},
    {"ts.insp.color_blend_desc",  "Blends palette colors only (preserves chrome & geometry)"}
};

static constexpr guikit::TranslationEntry kTsRu[] = {
    {"ts.window_title",           "Студия тем — Палитра × Хром × Заливка и токены"},

    {"ts.tab.tokens",             "Токены"},
    {"ts.tab.typography",         "Типографика"},
    {"ts.tab.surfaces",           "Поверхности"},
    {"ts.tab.actions",            "Действия"},
    {"ts.tab.fields",             "Поля ввода"},
    {"ts.tab.controls",           "Регуляторы"},
    {"ts.tab.display",            "Индикация"},

    {"ts.menu.file",              "Файл"},
    {"ts.menu.copy_json",         "Скопировать JSON темы"},
    {"ts.menu.copied_toast",      "JSON спецификации ThemeSpec скопирован в буфер обмена"},
    {"ts.menu.reset_defaults",    "Сбросить по умолчанию"},
    {"ts.menu.theme",             "Тема"},
    {"ts.menu.base_preset",       "Базовый пресет"},
    {"ts.menu.randomize",         "Гармоническая генерация"},
    {"ts.menu.color_morph",       "Морфинг цветов (LerpColors)"},
    {"ts.menu.chrome",            "Хром"},
    {"ts.menu.sec_chrome",        "СТИЛЬ ХРОМА"},
    {"ts.menu.sec_fill",          "СТИЛЬ ЗАЛИВКИ"},
    {"ts.menu.sec_shell",         "КАРКАС ОБОЛОЧКИ"},
    {"ts.menu.view",              "Вид"},
    {"ts.menu.sec_stage_tab",     "ВКЛАДКА СТЕНДА"},

    {"ts.tb.randomize",           "Сгенерировать"},
    {"ts.tb.randomize_tip",       "Сгенерировать гармоничную цветовую палитру"},
    {"ts.tb.reset",               "Сброс"},
    {"ts.tb.reset_tip",           "Сбросить все переопределения студии тем"},
    {"ts.tb.floating",            "Плавающий"},
    {"ts.tb.floating_tip",        "Переключить стыкованный / плавающий каркас панелей"},
    {"ts.tb.morph",               "Морфинг"},
    {"ts.tb.morph_tip",           "Включить смешивание палитр UiTheme::LerpColors"},

    {"ts.sb.floating_shell",      "Плавающий каркас"},
    {"ts.sb.docked_shell",        "Стыкованный каркас"},
    {"ts.sb.contrast",            "Контраст {0}:1"},

    {"ts.tok.palette",            "Цветовая палитра"},
    {"ts.tok.sec_surfaces",       "ПОВЕРХНОСТИ"},
    {"ts.tok.sec_ink_borders",    "ТЕКСТ И РАМКИ"},
    {"ts.tok.sec_semantic",       "СЕМАНТИКА"},
    {"ts.tok.wcag",               "Контрастность WCAG 2.1"},
    {"ts.tok.radius_scale",       "Шкала скруглений"},
    {"ts.tok.spacing_scale",      "Шкала отступов"},

    {"ts.typo.headings",          "Заголовки (H1 – H6)"},
    {"ts.typo.h1",                "Крупный заголовок страницы"},
    {"ts.typo.h2",                "Основной раздел рабочей области"},
    {"ts.typo.h3",                "Заголовок панели и диалога"},
    {"ts.typo.h4",                "Заголовок группы карточек"},
    {"ts.typo.h5",                "Компактный заголовок блока"},
    {"ts.typo.h6",                "МЕТКА КАТЕГОРИИ ИНСПЕКТОРА"},
    {"ts.typo.text_roles",        "Текстовые роли (TextRole)"},
    {"ts.typo.r_headline",        "Малый заголовок (Headline)"},
    {"ts.typo.r_title_lg",        "Крупный титул (Title Lg)"},
    {"ts.typo.r_title_md",        "Средний титул (Title Md)"},
    {"ts.typo.r_body_lg",         "Крупный основной текст абзаца"},
    {"ts.typo.r_body_md",         "Стандартный основной текст интерфейса"},
    {"ts.typo.r_body_sm",         "Вспомогательный компактный текст"},
    {"ts.typo.r_label_md",        "Подпись элемента управления"},
    {"ts.typo.ink_hierarchy",     "Иерархия текста"},
    {"ts.typo.ink_primary",       "Основной"},
    {"ts.typo.ink_secondary",     "Вторичный"},
    {"ts.typo.ink_muted",         "Приглушённый"},
    {"ts.typo.ink_accent",        "Акцентный"},
    {"ts.typo.ink_disabled",      "Неактивный"},
    {"ts.typo.paragraph_lh",      "Абзац и межстрочный интервал"},
    {"ts.typo.pangram",           "Съешь же ещё этих мягких французских булок, да выпей чаю. Чёткий типографический ритм балансирует плотность и читаемость в формах, инспекторах и технической документации."},
    {"ts.typo.syntax_palette",    "Палитра подсветки синтаксиса"},

    {"ts.surf.flat_desc",         "Стандартная карточка и панель"},
    {"ts.surf.sunken_desc",       "Утопленный лоток и список"},
    {"ts.surf.raised_desc",       "Приподнятая карточка и диалог"},
    {"ts.surf.popup_desc",        "Слой меню, поповера и тостов"},
    {"ts.surf.refraction",        "Фон и преломление стекла (Glass)"},
    {"ts.surf.gpu_blur",          "GPU-размытие фона"},
    {"ts.surf.sw_fallback",       "Программный режим"},
    {"ts.surf.raised_title",      "Приподнятая поверхность"},
    {"ts.surf.raised_copy",       "Выберите стиль хрома Glass, чтобы увидеть живое преломление, размытие Kawase и блик кромки."},
    {"ts.surf.glass_action",      "Действие Glass"},
    {"ts.surf.popup_title",       "Всплывающий слой"},
    {"ts.surf.popup_copy",        "Повышенная матовость и плотность тона сохраняют чёткость текста поверх яркого фона."},
    {"ts.surf.confirm",           "Подтвердить"},
    {"ts.surf.shell_tokens",      "Токены каркаса оболочки"},
    {"ts.surf.elev_shadows",      "Тени высоты (Elevation)"},
    {"ts.surf.yes",               "Да"},
    {"ts.surf.no",                "Нет"},
    {"ts.surf.gradients",         "Градиенты поверхностей и тулбара"},
    {"ts.surf.build",             "Собрать"},
    {"ts.surf.deploy",            "Развернуть"},
    {"ts.surf.settings",          "Настройки"},
    {"ts.surf.linear_card",       "Линейный градиент карточки"},
    {"ts.surf.linear_desc",       "StateColor::LinearGradient на фоне и рамке Card."},
    {"ts.surf.radial_card",       "Радиальная подсветка карточки"},
    {"ts.surf.radial_desc",       "StateColor::RadialGradient адаптируется к любому ChromeStyle."},

    {"ts.act.buttons",            "Кнопки"},
    {"ts.act.sec_variants",       "СЕМАНТИЧЕСКИЕ ВАРИАНТЫ"},
    {"ts.act.sec_styles",         "СТИЛИ И ИКОНКИ"},
    {"ts.act.sec_gradients",      "ИНДИВИДУАЛЬНЫЕ ГРАДИЕНТЫ"},
    {"ts.act.sec_disabled",       "ОТКЛЮЧЁННЫЕ"},
    {"ts.act.save",               "Сохранить"},
    {"ts.act.icon_btn_tip",       "Кнопка-иконка"},
    {"ts.act.dropdowns",          "Кнопки с выпадающим меню"},
    {"ts.act.export_png",         "Экспорт PNG"},
    {"ts.act.export_svg",         "Экспорт SVG"},
    {"ts.act.copy_json",          "Копировать JSON"},
    {"ts.act.build_run",          "Собрать и запустить"},
    {"ts.act.navigation",         "Навигация"},
    {"ts.act.day",                "День"},
    {"ts.act.week",               "Неделя"},
    {"ts.act.month",              "Месяц"},
    {"ts.act.general",            "Общие"},
    {"ts.act.appearance",         "Оформление"},
    {"ts.act.shortcuts",          "Клавиши"},

    {"ts.fld.inputs",             "Поля ввода и валидация"},
    {"ts.fld.clearable",          "Стандартное (с очисткой)"},
    {"ts.fld.filled",             "Залитый стиль (Filled)"},
    {"ts.fld.disabled",           "Отключено"},
    {"ts.fld.success",            "Статус «Успешно»"},
    {"ts.fld.warning",            "Статус «Внимание»"},
    {"ts.fld.danger",             "Статус «Ошибка»"},
    {"ts.fld.selectors",          "Селекторы и пикеры"},
    {"ts.fld.low_latency",        "Низкая задержка"},
    {"ts.fld.balanced",           "Сбалансированный"},
    {"ts.fld.high_precision",     "Высокая точность"},

    {"ts.ctl.checked",            "Включён"},
    {"ts.ctl.unchecked",          "Выключен"},
    {"ts.ctl.opt_a",              "Вариант А"},
    {"ts.ctl.opt_b",              "Вариант Б"},
    {"ts.ctl.enabled",            "Включено"},
    {"ts.ctl.off",                "Выкл"},
    {"ts.ctl.sliders",            "Слайдеры"},
    {"ts.ctl.knobs",              "Поворотные ручки (Knob)"},

    {"ts.dsp.tags",               "Теги и бейджи"},
    {"ts.dsp.indeterminate",      "Неопределённый"},
    {"ts.dsp.left_ch",            "Левый канал"},
    {"ts.dsp.right_ch",           "Правый канал"},
    {"ts.dsp.supply_v",           "Напряжение питания"},
    {"ts.dsp.bus_voltage",        "ШИНА ПИТАНИЯ"},
    {"ts.dsp.clock_rate",         "Частота дискретизации"},
    {"ts.dsp.sample_clock",       "ТАКТОВАЯ ЧАСТОТА"},
    {"ts.dsp.die_temp",           "Температура кристалла"},
    {"ts.dsp.thermal",            "ТЕМПЕРАТУРА"},

    {"ts.insp.apply_app",         "Применить к окну"},
    {"ts.insp.apply_app_tip",     "Применить тему превью ко всей внешней оболочке демо-приложения"},
    {"ts.insp.rand_tip",          "Сгенерировать гармоничную тему с проверкой WCAG"},
    {"ts.insp.reset_tip",         "Сбросить все токены по умолчанию"},
    {"ts.insp.acc_preset",        "ПРЕСЕТ ТЕМЫ"},
    {"ts.insp.combos",            "Ортогональные комбинации"},
    {"ts.insp.combos_desc",       "Любая палитра в сочетании с любым ChromeStyle и FillStyle"},
    {"ts.insp.acc_appearance",    "ОФОРМЛЕНИЕ И ПАЛИТРА"},
    {"ts.insp.chrome_style",      "Стиль хрома"},
    {"ts.insp.chrome_desc",       "Структурная геометрия и рельеф (не зависит от цветов)"},
    {"ts.insp.fill_style",        "Стиль заливки"},
    {"ts.insp.fill_desc",         "Семантическая заливка (Solid / Soft / Outline / Gradient)"},
    {"ts.insp.layer_contrast",    "Контраст слоёв"},
    {"ts.insp.layer_desc",        "Разделение между фоном, карточками и рамками"},
    {"ts.insp.brand_accent",      "Акцентный цвет"},
    {"ts.insp.neutral_tint",      "Нейтральный оттенок"},
    {"ts.insp.syntax_scheme",     "Подсветка синтаксиса"},
    {"ts.insp.acc_scrollbar",     "ПОЛОСЫ ПРОКРУТКИ"},
    {"ts.insp.auto_chrome",       "Авто (по хрому)"},
    {"ts.insp.sb_style",          "Стиль скроллбара"},
    {"ts.insp.sb_desc",           "Modern, Flat (Win10/IDE), Classic 3D или Framed"},
    {"ts.insp.custom_width",      "Своя толщина"},
    {"ts.insp.arrow_btns",        "Кнопки со стрелками"},
    {"ts.insp.arrow_glyph",       "Форма стрелок"},
    {"ts.insp.thumb_inset",       "Отступ ползунка"},
    {"ts.insp.always_track",      "Всегда показывать дорожку"},
    {"ts.insp.corner_box",        "Угловой квадрат"},
    {"ts.insp.acc_slider",        "СЛАЙДЕРЫ"},
    {"ts.insp.thumb_shape",       "Форма бегунка"},
    {"ts.insp.thumb_shape_desc",  "Круг, Кольцо (Fluent), Квадрат, Указатель 3D или Планка"},
    {"ts.insp.track_style",       "Стиль дорожки"},
    {"ts.insp.tick_style",        "Стиль делений"},
    {"ts.insp.track_caps",        "Края дорожки"},
    {"ts.insp.track_caps_desc",   "Скруглённые или прямые торцы дорожки"},
    {"ts.insp.track_thick",       "Толщина дорожки"},
    {"ts.insp.thumb_size",        "Размер бегунка"},
    {"ts.insp.acc_tokens",        "ЦВЕТА ПОВЕРХНОСТЕЙ И СЕМАНТИКИ"},
    {"ts.insp.card_surface",      "Поверхность карточек"},
    {"ts.insp.primary_text",      "Основной текст"},
    {"ts.insp.acc_geometry",      "ГЕОМЕТРИЯ И ВЫСОТА"},
    {"ts.insp.sharp",             "Острые"},
    {"ts.insp.crisp",             "Чёткие"},
    {"ts.insp.std",               "Станд."},
    {"ts.insp.soft",              "Мягкие"},
    {"ts.insp.win_corners",       "Углы окна ОС"},
    {"ts.insp.win_corners_desc",  "Скругление системного окна (Авто — из радиуса темы)"},
    {"ts.insp.font_scale",        "Масштаб шрифта"},
    {"ts.insp.line_height",       "Межстрочный интервал"},
    {"ts.insp.border_scale",      "Масштаб толщины рамок"},
    {"ts.insp.shadow_int",        "Интенсивность теней"},
    {"ts.insp.shadow_desc",       "0.00x = Плоский режим без теней"},
    {"ts.insp.shell_chrome",      "Каркас оболочки"},
    {"ts.insp.acc_a11y",          "ДОСТУПНОСТЬ И АНИМАЦИЯ"},
    {"ts.insp.focus_ring_w",      "Толщина кольца фокуса"},
    {"ts.insp.focus_ring_desc",   "Обводка клавиатурного фокуса в dp"},
    {"ts.insp.disabled_op",       "Непрозрачность неактивных"},
    {"ts.insp.anim_scale",        "Скорость анимаций"},
    {"ts.insp.anim_desc",         "0.00x включает режим без анимаций"},
    {"ts.insp.acc_morph",         "МОРФИНГ ЦВЕТОВ (LERP)"},
    {"ts.insp.target_pal",        "Целевая палитра B"},
    {"ts.insp.color_blend",       "Смешивание палитр"},
    {"ts.insp.color_blend_desc",  "Плавно смешивает цвета, сохраняя хром и геометрию"}
};

static constexpr guikit::TranslationEntry kTsDe[] = {
    {"ts.window_title",           "Theme-Studio — Palette × Chrome × Füllung & Tokens"},

    {"ts.tab.tokens",             "Tokens"},
    {"ts.tab.typography",         "Typografie"},
    {"ts.tab.surfaces",           "Oberflächen"},
    {"ts.tab.actions",            "Aktionen"},
    {"ts.tab.fields",             "Felder"},
    {"ts.tab.controls",           "Regler"},
    {"ts.tab.display",            "Anzeige"},

    {"ts.menu.file",              "Datei"},
    {"ts.menu.copy_json",         "Theme-JSON kopieren"},
    {"ts.menu.copied_toast",      "ThemeSpec-JSON in die Zwischenablage kopiert"},
    {"ts.menu.reset_defaults",    "Auf Standard zurücksetzen"},
    {"ts.menu.theme",             "Thema"},
    {"ts.menu.base_preset",       "Basis-Preset"},
    {"ts.menu.randomize",         "Harmonischer Zufall"},
    {"ts.menu.color_morph",       "Farbmorphing (LerpColors)"},
    {"ts.menu.chrome",            "Chrome"},
    {"ts.menu.sec_chrome",        "CHROME-STIL"},
    {"ts.menu.sec_fill",          "FÜLLSTIL"},
    {"ts.menu.sec_shell",         "SHELL-RAHMEN"},
    {"ts.menu.view",              "Ansicht"},
    {"ts.menu.sec_stage_tab",     "BÜHNEN-TAB"},

    {"ts.tb.randomize",           "Zufall"},
    {"ts.tb.randomize_tip",       "Harmonisches Farbschema generieren"},
    {"ts.tb.reset",               "Reset"},
    {"ts.tb.reset_tip",           "Alle Theme-Studio-Anpassungen zurücksetzen"},
    {"ts.tb.floating",            "Schwebend"},
    {"ts.tb.floating_tip",        "Angedockten vs. schwebenden Rahmen umschalten"},
    {"ts.tb.morph",               "Morph"},
    {"ts.tb.morph_tip",           "UiTheme::LerpColors Farbmorphing umschalten"},

    {"ts.sb.floating_shell",      "Schwebende Shell"},
    {"ts.sb.docked_shell",        "Angedockte Shell"},
    {"ts.sb.contrast",            "Kontrast {0}:1"},

    {"ts.tok.palette",            "Farbpalette"},
    {"ts.tok.sec_surfaces",       "OBERFLÄCHEN"},
    {"ts.tok.sec_ink_borders",    "TEXT & RAHMEN"},
    {"ts.tok.sec_semantic",       "SEMANTIK"},
    {"ts.tok.wcag",               "WCAG 2.1 Kontrast"},
    {"ts.tok.radius_scale",       "Radiusskala"},
    {"ts.tok.spacing_scale",      "Abstandsskala"},

    {"ts.typo.headings",          "Überschriften (H1 – H6)"},
    {"ts.typo.h1",                "Große Seitenüberschrift"},
    {"ts.typo.h2",                "Hauptbereich der Arbeitsfläche"},
    {"ts.typo.h3",                "Panel- & Dialogtitel"},
    {"ts.typo.h4",                "Kartengruppen-Kopfzeile"},
    {"ts.typo.h5",                "Kompakte Blocküberschrift"},
    {"ts.typo.h6",                "INSPEKTOR-KATEGORIENAME"},
    {"ts.typo.text_roles",        "Textrollen (TextRole)"},
    {"ts.typo.r_headline",        "Kleine Überschrift"},
    {"ts.typo.r_title_lg",        "Großer Titel"},
    {"ts.typo.r_title_md",        "Mittlerer Titel"},
    {"ts.typo.r_body_lg",         "Großer Fließtext für Absätze"},
    {"ts.typo.r_body_md",         "Standard-Fließtext der Oberfläche"},
    {"ts.typo.r_body_sm",         "Kleiner Sekundärtext"},
    {"ts.typo.r_label_md",        "Steuerelement-Beschriftung"},
    {"ts.typo.ink_hierarchy",     "Texthierarchie"},
    {"ts.typo.ink_primary",       "Primär"},
    {"ts.typo.ink_secondary",     "Sekundär"},
    {"ts.typo.ink_muted",         "Gedämpft"},
    {"ts.typo.ink_accent",        "Akzent"},
    {"ts.typo.ink_disabled",      "Deaktiviert"},
    {"ts.typo.paragraph_lh",      "Absatz & Zeilenhöhe"},
    {"ts.typo.pangram",           "Victor jagt zwölf Boxkämpfer quer über den großen Sylter Deich. Präziser typografischer Rhythmus hält Dichte und Lesbarkeit in Formularen und Dokumentation im Gleichgewicht."},
    {"ts.typo.syntax_palette",    "Syntax-Farbpalette"},

    {"ts.surf.flat_desc",         "Standard-Karte & Panel"},
    {"ts.surf.sunken_desc",       "Vertiefte Mulde & Listenfeld"},
    {"ts.surf.raised_desc",       "Erhöhte Karte & Dialog"},
    {"ts.surf.popup_desc",        "Menü-, Popover- & Toast-Ebene"},
    {"ts.surf.refraction",        "Hintergrund & Glasbrechung"},
    {"ts.surf.gpu_blur",          "GPU-Hintergrundunschärfe"},
    {"ts.surf.sw_fallback",       "Software-Fallback"},
    {"ts.surf.raised_title",      "Erhöhte Oberfläche"},
    {"ts.surf.raised_copy",       "Wechseln Sie Chrome auf Glass für Live-Brechung, Kawase-Unschärfe & Kantenlicht."},
    {"ts.surf.glass_action",      "Glas-Aktion"},
    {"ts.surf.popup_title",       "Popup / Overlay"},
    {"ts.surf.popup_copy",        "Höhere Mattierung hält Overlay-Texte über kontrastreichen Hintergründen scharf."},
    {"ts.surf.confirm",           "Bestätigen"},
    {"ts.surf.shell_tokens",      "Shell-Rahmentokens"},
    {"ts.surf.elev_shadows",      "Höhenschatten (Elevation)"},
    {"ts.surf.yes",               "Ja"},
    {"ts.surf.no",                "Nein"},
    {"ts.surf.gradients",         "Oberflächen- & Toolbar-Verläufe"},
    {"ts.surf.build",             "Bauen"},
    {"ts.surf.deploy",            "Ausrollen"},
    {"ts.surf.settings",          "Optionen"},
    {"ts.surf.linear_card",       "Linearer Verlauf + Rahmen"},
    {"ts.surf.linear_desc",       "StateColor::LinearGradient auf Kartenhintergrund & Rahmen."},
    {"ts.surf.radial_card",       "Radiale Spotlight-Karte"},
    {"ts.surf.radial_desc",       "StateColor::RadialGradient passt sich jedem ChromeStyle an."},

    {"ts.act.buttons",            "Schaltflächen"},
    {"ts.act.sec_variants",       "VARIANTEN"},
    {"ts.act.sec_styles",         "STILE & ICONS"},
    {"ts.act.sec_gradients",      "WIDGET-VERLÄUFE"},
    {"ts.act.sec_disabled",       "DEAKTIVIERT"},
    {"ts.act.save",               "Speichern"},
    {"ts.act.icon_btn_tip",       "Icon-Schaltfläche"},
    {"ts.act.dropdowns",          "Dropdown-Auslöser"},
    {"ts.act.export_png",         "PNG exportieren"},
    {"ts.act.export_svg",         "SVG exportieren"},
    {"ts.act.copy_json",          "JSON kopieren"},
    {"ts.act.build_run",          "Bauen & Starten"},
    {"ts.act.navigation",         "Navigation"},
    {"ts.act.day",                "Tag"},
    {"ts.act.week",               "Woche"},
    {"ts.act.month",              "Monat"},
    {"ts.act.general",            "Allgemein"},
    {"ts.act.appearance",         "Darstellung"},
    {"ts.act.shortcuts",          "Tastenkürzel"},

    {"ts.fld.inputs",             "Eingabefelder & Validierung"},
    {"ts.fld.clearable",          "Standard (löschbar)"},
    {"ts.fld.filled",             "Gefüllter Stil (Filled)"},
    {"ts.fld.disabled",           "Deaktiviert"},
    {"ts.fld.success",            "Status Erfolg"},
    {"ts.fld.warning",            "Status Warnung"},
    {"ts.fld.danger",             "Status Fehler"},
    {"ts.fld.selectors",          "Auswahlfelder & Picker"},
    {"ts.fld.low_latency",        "Niedrige Latenz"},
    {"ts.fld.balanced",           "Ausgewogen"},
    {"ts.fld.high_precision",     "Hohe Präzision"},

    {"ts.ctl.checked",            "Aktiviert"},
    {"ts.ctl.unchecked",          "Nicht aktiviert"},
    {"ts.ctl.opt_a",              "Option A"},
    {"ts.ctl.opt_b",              "Option B"},
    {"ts.ctl.enabled",            "Ein"},
    {"ts.ctl.off",                "Aus"},
    {"ts.ctl.sliders",            "Schieberegler"},
    {"ts.ctl.knobs",              "Drehregler (Knobs)"},

    {"ts.dsp.tags",               "Tags & Abzeichen"},
    {"ts.dsp.indeterminate",      "Unbestimmt"},
    {"ts.dsp.left_ch",            "Linker Kanal"},
    {"ts.dsp.right_ch",           "Rechter Kanal"},
    {"ts.dsp.supply_v",           "Versorgungsspannung"},
    {"ts.dsp.bus_voltage",        "BUSSPANNUNG"},
    {"ts.dsp.clock_rate",         "Abtastrate"},
    {"ts.dsp.sample_clock",       "SYSTEMTAKT"},
    {"ts.dsp.die_temp",           "Chiptemperatur"},
    {"ts.dsp.thermal",            "THERMIK"},

    {"ts.insp.apply_app",         "Auf App anwenden"},
    {"ts.insp.apply_app_tip",     "Vorschau-Thema auch auf die äußere Demo-Anwendung anwenden"},
    {"ts.insp.rand_tip",          "Harmonisches WCAG-konformes Thema generieren"},
    {"ts.insp.reset_tip",         "Alle Tokens zurücksetzen"},
    {"ts.insp.acc_preset",        "THEME-PRESET"},
    {"ts.insp.combos",            "Orthogonale Kombinationen"},
    {"ts.insp.combos_desc",       "Jede Farbpalette kombiniert mit jedem ChromeStyle & FillStyle"},
    {"ts.insp.acc_appearance",    "DARSTELLUNG & PALETTE"},
    {"ts.insp.chrome_style",      "Chrome-Stil"},
    {"ts.insp.chrome_desc",       "Strukturelle Formgebung (farbunabhängig)"},
    {"ts.insp.fill_style",        "Füllstil"},
    {"ts.insp.fill_desc",         "Semantische Betonung (Solid / Soft / Outline / Gradient)"},
    {"ts.insp.layer_contrast",    "Ebenenkontrast"},
    {"ts.insp.layer_desc",        "Trennung zwischen Hintergrund, Karten & Rahmen"},
    {"ts.insp.brand_accent",      "Markenakzent"},
    {"ts.insp.neutral_tint",      "Neutralton"},
    {"ts.insp.syntax_scheme",     "Syntaxschema"},
    {"ts.insp.acc_scrollbar",     "SCROLLLEISTE"},
    {"ts.insp.auto_chrome",       "Auto (wie Chrome)"},
    {"ts.insp.sb_style",          "Scrollleisten-Stil"},
    {"ts.insp.sb_desc",           "Modern, Flat (Win10/IDE), Classic 3D oder Framed"},
    {"ts.insp.custom_width",      "Eigene Breite"},
    {"ts.insp.arrow_btns",        "Pfeiltasten"},
    {"ts.insp.arrow_glyph",       "Pfeilform"},
    {"ts.insp.thumb_inset",       "Balken-Innenabstand"},
    {"ts.insp.always_track",      "Spur immer zeigen"},
    {"ts.insp.corner_box",        "Eckfeld"},
    {"ts.insp.acc_slider",        "SCHIEBEREGLER"},
    {"ts.insp.thumb_shape",       "Griffform"},
    {"ts.insp.thumb_shape_desc",  "Kreis, Ring (Fluent), Quadrat, 3D-Zeiger oder Balken"},
    {"ts.insp.track_style",       "Spurstil"},
    {"ts.insp.tick_style",        "Skalenstriche"},
    {"ts.insp.track_caps",        "Spurenden"},
    {"ts.insp.track_caps_desc",   "Abgerundete oder eckige Spurenden"},
    {"ts.insp.track_thick",       "Spurdicke"},
    {"ts.insp.thumb_size",        "Griffgröße"},
    {"ts.insp.acc_tokens",        "OBERFLÄCHEN- & SEMANTIKFARBEN"},
    {"ts.insp.card_surface",      "Kartenoberfläche"},
    {"ts.insp.primary_text",      "Primärtext"},
    {"ts.insp.acc_geometry",      "GEOMETRIE & HÖHE"},
    {"ts.insp.sharp",             "Eckig"},
    {"ts.insp.crisp",             "Fein"},
    {"ts.insp.std",               "Std."},
    {"ts.insp.soft",              "Weich"},
    {"ts.insp.win_corners",       "Fensterecken"},
    {"ts.insp.win_corners_desc",  "OS-Fensterrundung (Auto folgt dem Themenradius)"},
    {"ts.insp.font_scale",        "Schriftskalierung"},
    {"ts.insp.line_height",       "Zeilenhöhe"},
    {"ts.insp.border_scale",      "Rahmenbreiten-Skala"},
    {"ts.insp.shadow_int",        "Schattenstärke"},
    {"ts.insp.shadow_desc",       "0.00x = Flach / Keine Schatten"},
    {"ts.insp.shell_chrome",      "Shell-Rahmen"},
    {"ts.insp.acc_a11y",          "BARRIEREFREIHEIT & BEWEGUNG"},
    {"ts.insp.focus_ring_w",      "Fokusring-Breite"},
    {"ts.insp.focus_ring_desc",   "Tastaturfokus-Kontur in dp"},
    {"ts.insp.disabled_op",       "Deckkraft deaktiviert"},
    {"ts.insp.anim_scale",        "Animationsskala"},
    {"ts.insp.anim_desc",         "0.00x aktiviert Reduzierte Bewegung"},
    {"ts.insp.acc_morph",         "FARBMORPHING (LERP)"},
    {"ts.insp.target_pal",        "Zielpalette B"},
    {"ts.insp.color_blend",       "Farbmischung"},
    {"ts.insp.color_blend_desc",  "Mischt nur Palettenfarben (bewahrt Chrome & Geometrie)"}
};

static constexpr guikit::TranslationEntry kTsFr[] = {
    {"ts.window_title",           "Studio de thèmes — Palette × Chrome × Remplissage & Tokens"},

    {"ts.tab.tokens",             "Tokens"},
    {"ts.tab.typography",         "Typographie"},
    {"ts.tab.surfaces",           "Surfaces"},
    {"ts.tab.actions",            "Actions"},
    {"ts.tab.fields",             "Champs"},
    {"ts.tab.controls",           "Contrôles"},
    {"ts.tab.display",            "Affichage"},

    {"ts.menu.file",              "Fichier"},
    {"ts.menu.copy_json",         "Copier le JSON du thème"},
    {"ts.menu.copied_toast",      "JSON ThemeSpec copié dans le presse-papiers"},
    {"ts.menu.reset_defaults",    "Réinitialiser par défaut"},
    {"ts.menu.theme",             "Thème"},
    {"ts.menu.base_preset",       "Préréglage de base"},
    {"ts.menu.randomize",         "Aléatoire harmonique"},
    {"ts.menu.color_morph",       "Morphing de couleurs (LerpColors)"},
    {"ts.menu.chrome",            "Chrome"},
    {"ts.menu.sec_chrome",        "STYLE CHROME"},
    {"ts.menu.sec_fill",          "STYLE DE REMPLISSAGE"},
    {"ts.menu.sec_shell",         "CADRE DE COQUE"},
    {"ts.menu.view",              "Affichage"},
    {"ts.menu.sec_stage_tab",     "ONGLET DE SCÈNE"},

    {"ts.tb.randomize",           "Aléatoire"},
    {"ts.tb.randomize_tip",       "Générer une palette harmonique"},
    {"ts.tb.reset",               "Réinit."},
    {"ts.tb.reset_tip",           "Réinitialiser tous les réglages du studio"},
    {"ts.tb.floating",            "Flottant"},
    {"ts.tb.floating_tip",        "Basculer entre panneaux ancrés et flottants"},
    {"ts.tb.morph",               "Morphing"},
    {"ts.tb.morph_tip",           "Activer le fondu de palettes UiTheme::LerpColors"},

    {"ts.sb.floating_shell",      "Coque flottante"},
    {"ts.sb.docked_shell",        "Coque ancrée"},
    {"ts.sb.contrast",            "Contraste {0}:1"},

    {"ts.tok.palette",            "Palette de couleurs"},
    {"ts.tok.sec_surfaces",       "SURFACES"},
    {"ts.tok.sec_ink_borders",    "TEXTE & BORDURES"},
    {"ts.tok.sec_semantic",       "SÉMANTIQUE"},
    {"ts.tok.wcag",               "Contraste WCAG 2.1"},
    {"ts.tok.radius_scale",       "Échelle des rayons"},
    {"ts.tok.spacing_scale",      "Échelle d'espacement"},

    {"ts.typo.headings",          "Titres (H1 – H6)"},
    {"ts.typo.h1",                "Grand titre de page"},
    {"ts.typo.h2",                "Section principale de l'espace"},
    {"ts.typo.h3",                "Titre de panneau et dialogue"},
    {"ts.typo.h4",                "En-tête de groupe de cartes"},
    {"ts.typo.h5",                "Titre de bloc compact"},
    {"ts.typo.h6",                "CATÉGORIE D'INSPECTEUR"},
    {"ts.typo.text_roles",        "Rôles typographiques"},
    {"ts.typo.r_headline",        "Petit titre vedette"},
    {"ts.typo.r_title_lg",        "Titre large"},
    {"ts.typo.r_title_md",        "Titre moyen"},
    {"ts.typo.r_body_lg",         "Corps de paragraphe large"},
    {"ts.typo.r_body_md",         "Corps de texte standard"},
    {"ts.typo.r_body_sm",         "Texte secondaire compact"},
    {"ts.typo.r_label_md",        "Libellé de contrôle"},
    {"ts.typo.ink_hierarchy",     "Hiérarchie d'encre"},
    {"ts.typo.ink_primary",       "Primaire"},
    {"ts.typo.ink_secondary",     "Secondaire"},
    {"ts.typo.ink_muted",         "Atténué"},
    {"ts.typo.ink_accent",        "Accent"},
    {"ts.typo.ink_disabled",      "Désactivé"},
    {"ts.typo.paragraph_lh",      "Paragraphe & interligne"},
    {"ts.typo.pangram",           "Portez ce vieux whisky au juge blond qui fume. Un rythme typographique net équilibre densité et lisibilité dans les formulaires et la documentation technique."},
    {"ts.typo.syntax_palette",    "Palette de coloration syntaxique"},

    {"ts.surf.flat_desc",         "Carte et panneau standard"},
    {"ts.surf.sunken_desc",       "Zone en creux et liste"},
    {"ts.surf.raised_desc",       "Carte surélevée et dialogue"},
    {"ts.surf.popup_desc",        "Couche menu, popover et toast"},
    {"ts.surf.refraction",        "Arrière-plan & réfraction Glass"},
    {"ts.surf.gpu_blur",          "Flou d'arrière-plan GPU"},
    {"ts.surf.sw_fallback",       "Rendu logiciel"},
    {"ts.surf.raised_title",      "Surface surélevée"},
    {"ts.surf.raised_copy",       "Passez Chrome sur Glass pour inspecter la réfraction, le flou Kawase et le liseré lumineux."},
    {"ts.surf.glass_action",      "Action Glass"},
    {"ts.surf.popup_title",       "Popup / Superposition"},
    {"ts.surf.popup_copy",        "Un givrage plus dense préserve la netteté du texte sur les fonds colorés."},
    {"ts.surf.confirm",           "Confirmer"},
    {"ts.surf.shell_tokens",      "Tokens du cadre de coque"},
    {"ts.surf.elev_shadows",      "Ombres d'élévation"},
    {"ts.surf.yes",               "Oui"},
    {"ts.surf.no",                "Non"},
    {"ts.surf.gradients",         "Dégradés de surfaces et barre d'outils"},
    {"ts.surf.build",             "Compiler"},
    {"ts.surf.deploy",            "Déployer"},
    {"ts.surf.settings",          "Options"},
    {"ts.surf.linear_card",       "Surface + bordure linéaires"},
    {"ts.surf.linear_desc",       "StateColor::LinearGradient sur le fond et la bordure."},
    {"ts.surf.radial_card",       "Carte projecteur radial"},
    {"ts.surf.radial_desc",       "StateColor::RadialGradient s'adapte à tout ChromeStyle."},

    {"ts.act.buttons",            "Boutons"},
    {"ts.act.sec_variants",       "VARIANTES"},
    {"ts.act.sec_styles",         "STYLES & ICÔNES"},
    {"ts.act.sec_gradients",      "DÉGRADÉS PAR WIDGET"},
    {"ts.act.sec_disabled",       "DÉSACTIVÉS"},
    {"ts.act.save",               "Enregistrer"},
    {"ts.act.icon_btn_tip",       "Bouton icône"},
    {"ts.act.dropdowns",          "Menus déroulants"},
    {"ts.act.export_png",         "Exporter PNG"},
    {"ts.act.export_svg",         "Exporter SVG"},
    {"ts.act.copy_json",          "Copier JSON"},
    {"ts.act.build_run",          "Compiler & lancer"},
    {"ts.act.navigation",         "Navigation"},
    {"ts.act.day",                "Jour"},
    {"ts.act.week",               "Semaine"},
    {"ts.act.month",              "Mois"},
    {"ts.act.general",            "Général"},
    {"ts.act.appearance",         "Apparence"},
    {"ts.act.shortcuts",          "Raccourcis"},

    {"ts.fld.inputs",             "Champs de saisie & validation"},
    {"ts.fld.clearable",          "Standard (effaçable)"},
    {"ts.fld.filled",             "Style rempli (Filled)"},
    {"ts.fld.disabled",           "Désactivé"},
    {"ts.fld.success",            "Statut Succès"},
    {"ts.fld.warning",            "Statut Avertissement"},
    {"ts.fld.danger",             "Statut Erreur"},
    {"ts.fld.selectors",          "Sélecteurs & sélecteurs riches"},
    {"ts.fld.low_latency",        "Faible latence"},
    {"ts.fld.balanced",           "Équilibré"},
    {"ts.fld.high_precision",     "Haute précision"},

    {"ts.ctl.checked",            "Coché"},
    {"ts.ctl.unchecked",          "Décoché"},
    {"ts.ctl.opt_a",              "Option A"},
    {"ts.ctl.opt_b",              "Option B"},
    {"ts.ctl.enabled",            "Activé"},
    {"ts.ctl.off",                "Arrêt"},
    {"ts.ctl.sliders",            "Curseurs (Sliders)"},
    {"ts.ctl.knobs",              "Potentiomètres (Knobs)"},

    {"ts.dsp.tags",               "Étiquettes (Tags)"},
    {"ts.dsp.indeterminate",      "Indéterminé"},
    {"ts.dsp.left_ch",            "Canal gauche"},
    {"ts.dsp.right_ch",           "Canal droit"},
    {"ts.dsp.supply_v",           "Tension d'alimentation"},
    {"ts.dsp.bus_voltage",        "TENSION BUS"},
    {"ts.dsp.clock_rate",         "Fréquence d'horloge"},
    {"ts.dsp.sample_clock",       "HORLOGE ÉCHANT."},
    {"ts.dsp.die_temp",           "Température puce"},
    {"ts.dsp.thermal",            "THERMIQUE"},

    {"ts.insp.apply_app",         "Appliquer à l'app"},
    {"ts.insp.apply_app_tip",     "Appliquer aussi le thème d'aperçu à la fenêtre externe de la démo"},
    {"ts.insp.rand_tip",          "Générer un thème harmonique conforme WCAG"},
    {"ts.insp.reset_tip",         "Réinitialiser tous les tokens"},
    {"ts.insp.acc_preset",        "PRÉRÉGLAGE DE THÈME"},
    {"ts.insp.combos",            "Combinaisons orthogonales"},
    {"ts.insp.combos_desc",       "Toute palette combinée à tout ChromeStyle et FillStyle"},
    {"ts.insp.acc_appearance",    "APPARENCE & PALETTE"},
    {"ts.insp.chrome_style",      "Style Chrome"},
    {"ts.insp.chrome_desc",       "Relief structurel indépendant des couleurs"},
    {"ts.insp.fill_style",        "Style de remplissage"},
    {"ts.insp.fill_desc",         "Accentuation sémantique (Solid / Soft / Outline / Gradient)"},
    {"ts.insp.layer_contrast",    "Contraste des couches"},
    {"ts.insp.layer_desc",        "Séparation entre fond, cartes et bordures"},
    {"ts.insp.brand_accent",      "Accent de marque"},
    {"ts.insp.neutral_tint",      "Teinte neutre"},
    {"ts.insp.syntax_scheme",     "Coloration syntaxique"},
    {"ts.insp.acc_scrollbar",     "BARRE DE DÉFILEMENT"},
    {"ts.insp.auto_chrome",       "Auto (selon Chrome)"},
    {"ts.insp.sb_style",          "Style de défilement"},
    {"ts.insp.sb_desc",           "Modern, Flat (Win10/IDE), Classic 3D ou Framed"},
    {"ts.insp.custom_width",      "Largeur personnalisée"},
    {"ts.insp.arrow_btns",        "Boutons fléchés"},
    {"ts.insp.arrow_glyph",       "Forme des flèches"},
    {"ts.insp.thumb_inset",       "Marge du curseur"},
    {"ts.insp.always_track",      "Toujours afficher la piste"},
    {"ts.insp.corner_box",        "Coin inférieur"},
    {"ts.insp.acc_slider",        "CURSEURS"},
    {"ts.insp.thumb_shape",       "Forme du bouton"},
    {"ts.insp.thumb_shape_desc",  "Cercle, Anneau (Fluent), Carré, Pointeur 3D ou Barre"},
    {"ts.insp.track_style",       "Style de piste"},
    {"ts.insp.tick_style",        "Graduations"},
    {"ts.insp.track_caps",        "Extrémités de piste"},
    {"ts.insp.track_caps_desc",   "Extrémités arrondies ou rectangulaires"},
    {"ts.insp.track_thick",       "Épaisseur de piste"},
    {"ts.insp.thumb_size",        "Taille du bouton"},
    {"ts.insp.acc_tokens",        "COULEURS DE SURFACES & SÉMANTIQUE"},
    {"ts.insp.card_surface",      "Surface des cartes"},
    {"ts.insp.primary_text",      "Texte principal"},
    {"ts.insp.acc_geometry",      "GÉOMÉTRIE & ÉLÉVATION"},
    {"ts.insp.sharp",             "Vif"},
    {"ts.insp.crisp",             "Net"},
    {"ts.insp.std",               "Std"},
    {"ts.insp.soft",              "Doux"},
    {"ts.insp.win_corners",       "Coins de fenêtre"},
    {"ts.insp.win_corners_desc",  "Arrondi de fenêtre OS (Auto suit le rayon du thème)"},
    {"ts.insp.font_scale",        "Échelle de police"},
    {"ts.insp.line_height",       "Interligne"},
    {"ts.insp.border_scale",      "Échelle des bordures"},
    {"ts.insp.shadow_int",        "Intensité des ombres"},
    {"ts.insp.shadow_desc",       "0.00x = Plat / Sans ombres"},
    {"ts.insp.shell_chrome",      "Cadre de coque"},
    {"ts.insp.acc_a11y",          "ACCESSIBILITÉ & MOUVEMENT"},
    {"ts.insp.focus_ring_w",      "Largeur d'anneau focus"},
    {"ts.insp.focus_ring_desc",   "Contour de focus clavier en dp"},
    {"ts.insp.disabled_op",       "Opacité désactivée"},
    {"ts.insp.anim_scale",        "Échelle d'animation"},
    {"ts.insp.anim_desc",         "0.00x active la réduction des mouvements"},
    {"ts.insp.acc_morph",         "MORPHING DE COULEURS (LERP)"},
    {"ts.insp.target_pal",        "Palette cible B"},
    {"ts.insp.color_blend",       "Mélange de couleurs"},
    {"ts.insp.color_blend_desc",  "Mélange les couleurs sans modifier Chrome ni la géométrie"}
};

} // namespace

const guikit::I18nCatalog& GetThemeStudioCatalog(guikit::BuiltinLocale locale) noexcept {
    static const guikit::I18nCatalog s_en(kTsEn);
    static const guikit::I18nCatalog s_ru(kTsRu, {}, &s_en);
    static const guikit::I18nCatalog s_de(kTsDe, {}, &s_en);
    static const guikit::I18nCatalog s_fr(kTsFr, {}, &s_en);

    switch (locale) {
        case guikit::BuiltinLocale::Russian: return s_ru;
        case guikit::BuiltinLocale::German:  return s_de;
        case guikit::BuiltinLocale::French:  return s_fr;
        case guikit::BuiltinLocale::English:
        case guikit::BuiltinLocale::Count:
        default:                             return s_en;
    }
}

namespace {

[[nodiscard]] constexpr keel::StringRef PresetEnumIdentifier(guikit::ThemePreset p) noexcept {
    switch (p) {
        case guikit::ThemePreset::Dark:              return "Dark";
        case guikit::ThemePreset::Light:             return "Light";
        case guikit::ThemePreset::Nord:              return "Nord";
        case guikit::ThemePreset::Dracula:           return "Dracula";
        case guikit::ThemePreset::CatppuccinMocha:   return "CatppuccinMocha";
        case guikit::ThemePreset::CatppuccinLatte:   return "CatppuccinLatte";
        case guikit::ThemePreset::Industrial:        return "Industrial";
        case guikit::ThemePreset::IndustrialLight:   return "IndustrialLight";
        case guikit::ThemePreset::HighContrastDark:  return "HighContrastDark";
        case guikit::ThemePreset::HighContrastLight: return "HighContrastLight";
        case guikit::ThemePreset::Classic98:         return "Classic98";
        case guikit::ThemePreset::Pulse:             return "Pulse";
        case guikit::ThemePreset::PulseLight:        return "PulseLight";
        case guikit::ThemePreset::Commander:         return "Commander";
    }
    return "Dark";
}

[[nodiscard]] constexpr keel::StringRef ChromeStyleEnumIdentifier(guikit::ChromeStyle s) noexcept {
    switch (s) {
        case guikit::ChromeStyle::Modern:    return "Modern";
        case guikit::ChromeStyle::Fluent:    return "Fluent";
        case guikit::ChromeStyle::Classic3D: return "Classic3D";
        case guikit::ChromeStyle::Brutalist: return "Brutalist";
        case guikit::ChromeStyle::Glass:     return "Glass";
        case guikit::ChromeStyle::Luminous:  return "Luminous";
        case guikit::ChromeStyle::TextMode:  return "TextMode";
    }
    return "Modern";
}

[[nodiscard]] constexpr keel::StringRef FillStyleEnumIdentifier(guikit::FillStyle s) noexcept {
    switch (s) {
        case guikit::FillStyle::Solid:    return "Solid";
        case guikit::FillStyle::Soft:     return "Soft";
        case guikit::FillStyle::Outline:  return "Outline";
        case guikit::FillStyle::Gradient: return "Gradient";
    }
    return "Solid";
}

[[nodiscard]] constexpr keel::StringRef SyntaxPresetEnumIdentifier(guikit::SyntaxPreset s) noexcept {
    switch (s) {
        case guikit::SyntaxPreset::Auto:          return "Auto";
        case guikit::SyntaxPreset::VsCodeDark:    return "VsCodeDark";
        case guikit::SyntaxPreset::Monokai:       return "Monokai";
        case guikit::SyntaxPreset::Dracula:       return "Dracula";
        case guikit::SyntaxPreset::OneDark:       return "OneDark";
        case guikit::SyntaxPreset::Solarized:     return "Solarized";
        case guikit::SyntaxPreset::GitHubLight:   return "GitHubLight";
        case guikit::SyntaxPreset::MatlabClassic: return "MatlabClassic";
    }
    return "Auto";
}

[[nodiscard]] constexpr keel::StringRef ScrollbarChromeEnumIdentifier(guikit::ScrollbarChromeStyle c) noexcept {
    switch (c) {
        case guikit::ScrollbarChromeStyle::Modern:       return "Modern";
        case guikit::ScrollbarChromeStyle::Flat:         return "Flat";
        case guikit::ScrollbarChromeStyle::ClassicBevel: return "ClassicBevel";
        case guikit::ScrollbarChromeStyle::Framed:       return "Framed";
        case guikit::ScrollbarChromeStyle::Shaded:       return "Shaded";
    }
    return "Modern";
}

[[nodiscard]] constexpr keel::StringRef SliderThumbEnumIdentifier(guikit::SliderThumbShape s) noexcept {
    switch (s) {
        case guikit::SliderThumbShape::Circle:    return "Circle";
        case guikit::SliderThumbShape::Ring:      return "Ring";
        case guikit::SliderThumbShape::Square:    return "Square";
        case guikit::SliderThumbShape::Pointer3D: return "Pointer3D";
        case guikit::SliderThumbShape::Bar:       return "Bar";
    }
    return "Circle";
}

[[nodiscard]] keel::FixedString<16> FormatHexLiteral(guikit::Color c) noexcept {
    return keel::format_fixed<16>("0x{:02X}{:02X}{:02X}{:02X}", c.r, c.g, c.b, c.a);
}

[[nodiscard]] keel::FixedString<10> FormatHexLabel(guikit::Color c) noexcept {
    return keel::format_fixed<10>("#{:02X}{:02X}{:02X}", c.r, c.g, c.b);
}

[[nodiscard]] guikit::UiVariant ContrastBadgeVariant(keel::f32 ratio) noexcept {
    if (ratio >= 7.0f) return guikit::UiVariant::Success;
    if (ratio >= 4.5f) return guikit::UiVariant::Info;
    if (ratio >= 3.0f) return guikit::UiVariant::Warning;
    return guikit::UiVariant::Danger;
}

[[nodiscard]] keel::StringRef ContrastGradeLabel(keel::f32 ratio) noexcept {
    if (ratio >= 7.0f) return "AAA";
    if (ratio >= 4.5f) return "AA";
    if (ratio >= 3.0f) return "AA Lg";
    return "Fail";
}

void RenderColorSwatchCard(guikit::Context& ui, keel::StringRef name, guikit::Color color, guikit::Color borderCol, keel::f32 radius) {
    const guikit::Color ink = guikit::Color::BestTextColor(color, guikit::Color::Hex(0x0F172AFF), guikit::Color::Hex(0xFFFFFFFF));
    if (auto tile = guikit::Box(ui, {
        .padding = guikit::Padding::Symmetric(9.0f, 7.0f),
        .width = 114.0f,
        .background = guikit::StateColor{color},
        .border = {.width = 1.0f, .radius = radius, .color = guikit::StateColor{borderCol}}
    })) {
        if (auto col = guikit::Column(ui, {.gap = 2.0f})) {
            guikit::Text(ui, guikit::UiText{name, guikit::StateColor{ink}}, {.role = guikit::TextRole::LabelSmall});
            guikit::Text(ui, guikit::UiText{FormatHexLabel(color).as_ref(), guikit::StateColor{ink.WithAlphaF(0.85f)}}, {.role = guikit::TextRole::CodeSmall});
        }
    }
}

void RenderTokensTab(guikit::Context& ui, const guikit::UiTheme& built) {
    const auto& pal = built.palette;
    const keel::f32 tileRad = built.GetRadius(guikit::UiSize::Sm);

    // 1. Grouped Color Palette
    if (auto card = guikit::Card(ui, {.gap = 12.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.tok.palette", "Color Palette"), .level = guikit::HeadingLevel::H5});

        guikit::Text(ui, ui.TrOr("ts.tok.sec_surfaces", "SURFACES"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            RenderColorSwatchCard(ui, "Background", pal.background,      pal.border, tileRad);
            RenderColorSwatchCard(ui, "Surface",    pal.surface,         pal.border, tileRad);
            RenderColorSwatchCard(ui, "Elevated",   pal.surfaceElevated, pal.border, tileRad);
            RenderColorSwatchCard(ui, "Hover",      pal.surfaceHover,    pal.border, tileRad);
            RenderColorSwatchCard(ui, "Active",     pal.surfaceActive,   pal.border, tileRad);
            RenderColorSwatchCard(ui, "Input Bg",   pal.inputBackground, pal.border, tileRad);
        }

        guikit::Text(ui, ui.TrOr("ts.tok.sec_ink_borders", "INK & BORDERS"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            RenderColorSwatchCard(ui, "Text Primary",   pal.textPrimary,   pal.border,      tileRad);
            RenderColorSwatchCard(ui, "Text Secondary", pal.textSecondary, pal.border,      tileRad);
            RenderColorSwatchCard(ui, "Text Muted",     pal.textMuted,     pal.border,      tileRad);
            RenderColorSwatchCard(ui, "Border",         pal.border,        pal.borderHover, tileRad);
            RenderColorSwatchCard(ui, "Border Subtle",  pal.borderSubtle,  pal.border,      tileRad);
            RenderColorSwatchCard(ui, "Focus Ring",     pal.focusRing,     pal.border,      tileRad);
        }

        guikit::Text(ui, ui.TrOr("ts.tok.sec_semantic", "SEMANTIC"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            RenderColorSwatchCard(ui, "Accent",  pal.accent,                                          pal.border, tileRad);
            RenderColorSwatchCard(ui, "Success", built.GetSemanticAccent(guikit::UiVariant::Success), pal.border, tileRad);
            RenderColorSwatchCard(ui, "Warning", built.GetSemanticAccent(guikit::UiVariant::Warning), pal.border, tileRad);
            RenderColorSwatchCard(ui, "Danger",  built.GetSemanticAccent(guikit::UiVariant::Danger),  pal.border, tileRad);
            RenderColorSwatchCard(ui, "Info",    built.GetSemanticAccent(guikit::UiVariant::Info),    pal.border, tileRad);
        }

        if (built.overlayPalette.has_value()) {
            const auto& ov = *built.overlayPalette;
            guikit::Text(ui, ui.TrOr("ts.tok.sec_overlay", "DIALOG OVERLAY PALETTE (MODAL)"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
            if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
                RenderColorSwatchCard(ui, "Overlay Surface", ov.surface,         ov.border, tileRad);
                RenderColorSwatchCard(ui, "Overlay Raised",  ov.surfaceElevated, ov.border, tileRad);
                RenderColorSwatchCard(ui, "Overlay Input",   ov.inputBackground, ov.border, tileRad);
                RenderColorSwatchCard(ui, "Overlay Ink",     ov.textPrimary,     ov.border, tileRad);
                RenderColorSwatchCard(ui, "Overlay Border",  ov.border,          ov.borderHover, tileRad);
                RenderColorSwatchCard(ui, "Overlay Accent",  ov.accent,          ov.border, tileRad);
            }
        }
    }

    // 2. Compact WCAG 2.1 Contrast Matrix
    if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.tok.wcag", "WCAG 2.1 Contrast"), .level = guikit::HeadingLevel::H5});

        auto variantRatio = [&](guikit::UiVariant v) noexcept -> keel::f32 {
            const auto& vc = built.GetVariant(v);
            const guikit::Color bgRef = (vc.bg.a > 0u) ? vc.bg : pal.surface;
            return guikit::Color::ContrastRatio(vc.text, bgRef);
        };

        auto auditCell = [&](keel::StringRef pairLabel, keel::f32 ratio) {
            if (auto cell = guikit::Box(ui, {
                .padding = guikit::Padding::Symmetric(10.0f, 8.0f),
                .background = guikit::StateColor{pal.background},
                .border = {.width = 1.0f, .radius = tileRad, .color = guikit::StateColor{pal.borderSubtle}}
            })) {
                if (auto col = guikit::Column(ui, {.gap = 4.0f, .width = guikit::SizeMode::Stretch})) {
                    guikit::Text(ui, pairLabel, {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
                    if (auto r = guikit::Row(ui, {.gap = 6.0f, .align = guikit::Align::Center, .width = guikit::SizeMode::Stretch})) {
                        guikit::Text(ui, ui.Format("{:.1f}:1", ratio), {.role = guikit::TextRole::TitleSmall});
                        guikit::Spacer(ui);
                        guikit::Tag(ui, ContrastGradeLabel(ratio), {
                            .size = guikit::UiSize::Xs,
                            .variant = ContrastBadgeVariant(ratio)
                        });
                    }
                }
            }
        };

        if (auto r1 = guikit::Row(ui, {.gap = 8.0f, .equalWidths = true})) {
            auditCell("Text / Background", guikit::Color::ContrastRatio(pal.textPrimary, pal.background));
            auditCell("Text / Surface",    guikit::Color::ContrastRatio(pal.textPrimary, pal.surface));
            auditCell("Secondary / Bg",    guikit::Color::ContrastRatio(pal.textSecondary, pal.background));
            auditCell("Accent / Ink",      guikit::Color::ContrastRatio(pal.accentText, pal.accent));
        }
        if (auto r2 = guikit::Row(ui, {.gap = 8.0f, .equalWidths = true})) {
            auditCell("Primary", variantRatio(guikit::UiVariant::Primary));
            auditCell("Success", variantRatio(guikit::UiVariant::Success));
            auditCell("Warning", variantRatio(guikit::UiVariant::Warning));
            auditCell("Danger",  variantRatio(guikit::UiVariant::Danger));
        }
    }

    // 3. Geometry Scales (Radius & Spacing)
    static constexpr keel::StaticArray<keel::StringRef, 5> kScaleLabels = {"Xs", "Sm", "Md", "Lg", "Xl"};
    static constexpr keel::StaticArray<guikit::UiSize, 5> kScaleSizes = {
        guikit::UiSize::Xs, guikit::UiSize::Sm, guikit::UiSize::Md, guikit::UiSize::Lg, guikit::UiSize::Xl
    };

    if (auto geoRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        if (auto radCard = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = ui.TrOr("ts.tok.radius_scale", "Radius Scale"), .level = guikit::HeadingLevel::H6});
            if (auto r = guikit::Row(ui, {.gap = 12.0f, .align = guikit::Align::End})) {
                for (keel::usize i = 0; i < kScaleSizes.size(); ++i) {
                    const keel::f32 rad = built.GetRadius(kScaleSizes[i]);
                    if (auto col = guikit::Column(ui, {.gap = 4.0f, .align = guikit::Align::Center})) {
                        if (auto sample = guikit::Box(ui, {
                            .width = 36.0f,
                            .height = 36.0f,
                            .background = guikit::StateColor{pal.surfaceElevated},
                            .border = {.width = 1.5f, .radius = rad, .color = guikit::StateColor{pal.accent}}
                        })) {}
                        guikit::Text(ui, kScaleLabels[i], {.role = guikit::TextRole::LabelSmall});
                        guikit::Text(ui, ui.Format("{:.1f}dp", rad), {.role = guikit::TextRole::CodeSmall, .variant = guikit::UiVariant::Muted});
                    }
                }
            }
        }

        if (auto spCard = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = ui.TrOr("ts.tok.spacing_scale", "Spacing Scale"), .level = guikit::HeadingLevel::H6});
            for (keel::usize i = 0; i < kScaleSizes.size(); ++i) {
                const keel::f32 sp = built.GetGap(kScaleSizes[i]);
                if (auto r = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Align::Center})) {
                    if (auto lblBox = guikit::Box(ui, {.width = 24.0f})) {
                        guikit::Text(ui, kScaleLabels[i], {.role = guikit::TextRole::CodeSmall});
                    }
                    if (auto bar = guikit::Box(ui, {
                        .width = keel::max(4.0f, sp * 6.0f),
                        .height = 10.0f,
                        .background = guikit::StateColor{pal.accent},
                        .border = {.radius = 3.0f}
                    })) {}
                    guikit::Text(ui, ui.Format("{:.1f}dp", sp), {.role = guikit::TextRole::CodeSmall, .variant = guikit::UiVariant::Muted});
                }
            }
        }
    }
}

void RenderTypographyTab(guikit::Context& ui, const guikit::UiTheme& built) {
    // 1. All Heading Levels H1 .. H6
    if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(16.0f)})) {
        guikit::Heading(ui, {
            .label = ui.TrOr("ts.typo.headings", "Headings (H1 – H6)"),
            .level = guikit::HeadingLevel::H5,
            .separator = guikit::HeadingSeparator::Bottom
        });

        struct HeadingSpecimen {
            guikit::HeadingLevel level;
            keel::StringRef tag;
            keel::StringRef title;
        };
        const keel::StaticArray<HeadingSpecimen, 6> headings = {{
            {guikit::HeadingLevel::H1, "H1", ui.TrOr("ts.typo.h1", "Display Page Heading")},
            {guikit::HeadingLevel::H2, "H2", ui.TrOr("ts.typo.h2", "Major Workspace Section")},
            {guikit::HeadingLevel::H3, "H3", ui.TrOr("ts.typo.h3", "Panel & Dialog Title")},
            {guikit::HeadingLevel::H4, "H4", ui.TrOr("ts.typo.h4", "Card Group Header")},
            {guikit::HeadingLevel::H5, "H5", ui.TrOr("ts.typo.h5", "Compact Block Heading")},
            {guikit::HeadingLevel::H6, "H6", ui.TrOr("ts.typo.h6", "INSPECTOR CATEGORY LABEL")}
        }};

        for (keel::usize i = 0; i < headings.size(); ++i) {
            const auto& spec = headings[i];
            const auto& hm = built.GetHeading(spec.level);
            if (auto row = guikit::Row(ui, {.gap = 14.0f, .align = guikit::Align::Center})) {
                if (auto metaBox = guikit::Box(ui, {.width = 76.0f})) {
                    guikit::Text(ui, ui.Format("{} · {:.0f}dp", spec.tag, hm.titleFontSize), {
                        .role = guikit::TextRole::CodeSmall,
                        .variant = guikit::UiVariant::Muted
                    });
                }
                guikit::Heading(ui, {
                    .label = spec.title,
                    .level = spec.level,
                    .width = guikit::SizeMode::Stretch
                });
            }
            if (i + 1u < headings.size()) {
                guikit::Separator(ui);
            }
        }
    }

    // 2. TextRole Scale & Ink Hierarchy side-by-side
    if (auto twoCol = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        if (auto rolesCard = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = ui.TrOr("ts.typo.text_roles", "Text Roles"), .level = guikit::HeadingLevel::H6, .separator = guikit::HeadingSeparator::Bottom});
            struct RoleSpecimen {
                guikit::TextRole role;
                keel::StringRef sample;
            };
            const keel::StaticArray<RoleSpecimen, 8> roles = {{
                {guikit::TextRole::HeadlineSmall, ui.TrOr("ts.typo.r_headline", "Headline Small")},
                {guikit::TextRole::TitleLarge,    ui.TrOr("ts.typo.r_title_lg", "Title Large")},
                {guikit::TextRole::TitleMedium,   ui.TrOr("ts.typo.r_title_md", "Title Medium")},
                {guikit::TextRole::BodyLarge,     ui.TrOr("ts.typo.r_body_lg",  "Body Large paragraph copy")},
                {guikit::TextRole::BodyMedium,    ui.TrOr("ts.typo.r_body_md",  "Body Medium standard copy")},
                {guikit::TextRole::BodySmall,     ui.TrOr("ts.typo.r_body_sm",  "Body Small secondary copy")},
                {guikit::TextRole::LabelMedium,   ui.TrOr("ts.typo.r_label_md", "Label Medium")},
                {guikit::TextRole::CodeMedium,    "const f32 dpi = 1.5f;"}
            }};
            for (const auto& r : roles) {
                const auto tm = built.GetTypography(r.role);
                if (auto line = guikit::Row(ui, {.gap = 10.0f, .align = guikit::Align::Center})) {
                    if (auto szBox = guikit::Box(ui, {.width = 50.0f})) {
                        guikit::Text(ui, ui.Format("{:.0f}/{:.0f}", tm.fontSize, tm.lineHeight), {
                            .role = guikit::TextRole::CodeSmall,
                            .variant = guikit::UiVariant::Muted
                        });
                    }
                    guikit::Text(ui, r.sample, {.role = r.role});
                }
            }
        }

        if (auto rightCol = guikit::Column(ui, {.gap = 12.0f})) {
            if (auto inkCard = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
                guikit::Heading(ui, {.label = ui.TrOr("ts.typo.ink_hierarchy", "Ink Hierarchy"), .level = guikit::HeadingLevel::H6, .separator = guikit::HeadingSeparator::Bottom});
                const auto& pal = built.palette;
                auto inkRow = [&](keel::StringRef label, guikit::UiVariant v, guikit::Color c, bool useDirectColor = false) {
                    const keel::f32 ratio = guikit::Color::ContrastRatio(c, pal.surface);
                    if (auto r = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Align::Center})) {
                        if (useDirectColor) {
                            guikit::Text(ui, guikit::UiText{label, guikit::StateColor{c}}, {.role = guikit::TextRole::BodyMedium});
                        } else {
                            guikit::Text(ui, label, {.role = guikit::TextRole::BodyMedium, .variant = v});
                        }
                        guikit::Spacer(ui);
                        guikit::Text(ui, ui.Format("{:.1f}:1", ratio), {.role = guikit::TextRole::CodeSmall, .variant = guikit::UiVariant::Muted});
                    }
                };
                inkRow(ui.TrOr("ts.typo.ink_primary",   "Primary"),   guikit::UiVariant::Default,   pal.textPrimary);
                inkRow(ui.TrOr("ts.typo.ink_secondary", "Secondary"), guikit::UiVariant::Secondary, pal.textSecondary);
                inkRow(ui.TrOr("ts.typo.ink_muted",     "Muted"),     guikit::UiVariant::Muted,     pal.textMuted);
                inkRow(ui.TrOr("ts.typo.ink_accent",    "Accent"),    guikit::UiVariant::Primary,   pal.accent);
                inkRow(ui.TrOr("ts.typo.ink_disabled",  "Disabled"),  guikit::UiVariant::Default,   pal.textDisabled, true);
            }

            if (auto rhythmCard = guikit::Card(ui, {.gap = 6.0f, .padding = guikit::Padding::All(14.0f)})) {
                if (auto hdr = guikit::Row(ui, {.align = guikit::Align::Center})) {
                    guikit::Heading(ui, {.label = ui.TrOr("ts.typo.paragraph_lh", "Paragraph & Line Height"), .level = guikit::HeadingLevel::H6});
                    guikit::Spacer(ui);
                    guikit::Text(ui, ui.Format("{:.2f}x", built.lineHeightMultiplier), {
                        .role = guikit::TextRole::CodeSmall,
                        .variant = guikit::UiVariant::Muted
                    });
                }
                guikit::Text(ui,
                    ui.TrOr("ts.typo.pangram",
                        "Sphinx of black quartz, judge my vow. Crisp typographic rhythm balances density and legibility "
                        "across forms, inspectors, and technical documentation."),
                    {.role = guikit::TextRole::BodySmall, .variant = guikit::UiVariant::Secondary}
                );
            }
        }
    }

    // 3. Syntax Highlighting Preview
    if (auto synCard = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.typo.syntax_palette", "Syntax Palette"), .level = guikit::HeadingLevel::H6});
        static constexpr keel::StringRef kSyntaxSnippet =
            "guikit::ThemeSpec spec{\n"
            "    .base = guikit::ThemePreset::Nord,\n"
            "    .chrome = guikit::ChromeStyle::Classic3D,\n"
            "    .fillStyle = guikit::FillStyle::Soft\n"
            "};\n"
            "const guikit::UiTheme theme = guikit::UiTheme::Build(spec);";
        keel::String previewCode = keel::String::from(kSyntaxSnippet);
        guikit::TextArea(ui, previewCode, {
            .autoHeight = true,
            .readOnly = true,
            .showLineNumbers = true,
            .monospace = true,
            .syntax = guikit::SyntaxConfig::Cpp()
        });
    }
}

void RenderGlassStageBackdrop(guikit::ICanvas& canvas, const guikit::Rect& r, const guikit::UiTheme& theme, keel::f32 cornerRadius) {
    if (r.w <= 1.0f || r.h <= 1.0f) return;

    const auto& pal = theme.palette;
    const bool isDark = (theme.mode == guikit::ThemeMode::Dark);
    const guikit::Color baseBg = isDark
        ? guikit::Color::Lerp(pal.background, pal.accent, 0.14f).WithAlpha(255u)
        : guikit::Color::Lerp(pal.background, pal.accent, 0.10f).WithAlpha(255u);
    canvas.DrawRoundRect(r, cornerRadius, baseBg, {}, 0.0f);

    const guikit::Color cAccent  = pal.accent;
    const guikit::Color cInfo    = theme.GetSemanticAccent(guikit::UiVariant::Info);
    const guikit::Color cSuccess = theme.GetSemanticAccent(guikit::UiVariant::Success);
    const guikit::Color cWarning = theme.GetSemanticAccent(guikit::UiVariant::Warning);
    const guikit::Color cDanger  = theme.GetSemanticAccent(guikit::UiVariant::Danger);

    // Subtle geometric grid lines so refractive edge bending is immediately legible
    const guikit::Color gridCol = pal.textPrimary.WithAlphaF(isDark ? 0.10f : 0.09f);
    for (keel::f32 gx = r.x + 24.0f; gx < r.Right(); gx += 24.0f) {
        canvas.DrawLine({gx, r.y}, {gx, r.Bottom()}, gridCol, 1.0f);
    }
    for (keel::f32 gy = r.y + 24.0f; gy < r.Bottom(); gy += 24.0f) {
        canvas.DrawLine({r.x, gy}, {r.Right(), gy}, gridCol, 1.0f);
    }

    // Vivid theme-harmonized geometric orbs & ribbons behind the floating cards
    auto drawOrb = [&](keel::f32 cx, keel::f32 cy, keel::f32 rad, guikit::Color col) {
        canvas.DrawRoundRect(
            guikit::Rect(cx - rad, cy - rad, rad * 2.0f, rad * 2.0f),
            rad,
            col,
            {},
            0.0f
        );
    };
    drawOrb(r.x + r.w * 0.14f, r.y + r.h * 0.28f, 64.0f, cAccent.WithAlphaF(isDark ? 0.85f : 0.72f));
    drawOrb(r.x + r.w * 0.42f, r.y + r.h * 0.78f, 56.0f, cInfo.WithAlphaF(isDark ? 0.80f : 0.68f));
    drawOrb(r.x + r.w * 0.64f, r.y + r.h * 0.24f, 60.0f, cDanger.WithAlphaF(isDark ? 0.78f : 0.65f));
    drawOrb(r.x + r.w * 0.88f, r.y + r.h * 0.68f, 68.0f, cSuccess.WithAlphaF(isDark ? 0.82f : 0.70f));
    drawOrb(r.x + r.w * 0.28f, r.y + r.h * 0.64f, 34.0f, cWarning.WithAlphaF(isDark ? 0.90f : 0.80f));

    // Crisp high-contrast diagonal stripes for testing optical edge dispersion
    canvas.DrawLine(
        {r.x + r.w * 0.06f, r.Bottom() - 10.0f},
        {r.x + r.w * 0.94f, r.y + 10.0f},
        cWarning.WithAlphaF(isDark ? 0.55f : 0.50f),
        6.0f
    );
    canvas.DrawLine(
        {r.x + r.w * 0.10f, r.y + 16.0f},
        {r.x + r.w * 0.90f, r.Bottom() - 16.0f},
        cInfo.WithAlphaF(isDark ? 0.45f : 0.40f),
        4.0f
    );
}

void RenderSurfacesTab(guikit::Context& ui, const guikit::UiTheme& built, ThemeStudioState& st) {
    // 1. SurfaceRole & Elevation Spectrum
    if (auto roleRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        auto roleCard = [&](keel::StringRef title, keel::StringRef meta, guikit::SurfaceRole role) {
            if (auto c = guikit::Card(ui, {.gap = 4.0f, .padding = guikit::Padding::All(12.0f), .surface = role})) {
                guikit::Heading(ui, {.label = title, .level = guikit::HeadingLevel::H6});
                guikit::Text(ui, meta, {.role = guikit::TextRole::BodySmall, .variant = guikit::UiVariant::Muted});
            }
        };
        roleCard("Flat",   ui.TrOr("ts.surf.flat_desc",   "Standard card & panel"),       guikit::SurfaceRole::Flat);
        roleCard("Sunken", ui.TrOr("ts.surf.sunken_desc", "Recessed well & list tray"),   guikit::SurfaceRole::Sunken);
        roleCard("Raised", ui.TrOr("ts.surf.raised_desc", "Elevated card & dialog"),      guikit::SurfaceRole::Raised);
        roleCard("Popup",  ui.TrOr("ts.surf.popup_desc",  "Menu, popover & toast layer"), guikit::SurfaceRole::Popup);
    }

    // 1b. Live Backdrop & Glass Refraction Stage
    if (auto stageCard = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
        if (auto hdr = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Align::Center})) {
            guikit::Heading(ui, {.label = ui.TrOr("ts.surf.refraction", "Backdrop & Glass Refraction"), .level = guikit::HeadingLevel::H6});
            guikit::Spacer(ui);
            const bool gpuBlur = (ui.GetCanvas() != nullptr && ui.GetCanvas()->SupportsBackdropBlur());
            guikit::Tag(ui, gpuBlur ? ui.TrOr("ts.surf.gpu_blur", "GPU Backdrop Blur") : ui.TrOr("ts.surf.sw_fallback", "Software Fallback"), {
                .size = guikit::UiSize::Xs,
                .variant = gpuBlur ? guikit::UiVariant::Success : guikit::UiVariant::Info
            });
        }
        const keel::f32 stageRadius = built.GetRadius(guikit::UiSize::Md);
        if (auto stage = guikit::Box(ui, {
            .padding = guikit::Padding::All(16.0f),
            .width = guikit::SizeMode::Stretch,
            .border = {.width = 1.0f, .radius = stageRadius, .color = guikit::StateColor{built.palette.border}},
            .clipChildren = true
        })) {
            guikit::CanvasUnderlay(ui, [stageRadius](guikit::ICanvas& c, guikit::Rect r, const guikit::UiTheme& th) {
                RenderGlassStageBackdrop(c, r, th, stageRadius);
            });
            if (auto overlayRow = guikit::Row(ui, {.gap = 14.0f, .equalWidths = true})) {
                if (auto c1 = guikit::Card(ui, {
                    .gap = 8.0f,
                    .padding = guikit::Padding::All(12.0f),
                    .surface = guikit::SurfaceRole::Raised
                })) {
                    guikit::Heading(ui, {.label = ui.TrOr("ts.surf.raised_title", "Raised Surface"), .level = guikit::HeadingLevel::H6});
                    guikit::Text(ui, ui.TrOr("ts.surf.raised_copy", "Switch Chrome to Glass to inspect live refraction, Kawase blur & rim lighting."), {
                        .role = guikit::TextRole::BodySmall,
                        .variant = guikit::UiVariant::Secondary
                    });
                    guikit::Slider(ui, st.sampleSlider, 0.0f, 100.0f, {.showValue = true});
                    if (auto btns = guikit::Row(ui, {.gap = 8.0f})) {
                        guikit::Button(ui, {.text = ui.TrOr("ts.surf.glass_action", "Glass Action"), .size = guikit::UiSize::Sm});
                        guikit::Button(ui, {.text = ui.TrOr("ts.typo.ink_primary", "Primary"), .size = guikit::UiSize::Sm, .variant = guikit::UiVariant::Primary});
                    }
                }
                if (auto c2 = guikit::Card(ui, {
                    .gap = 8.0f,
                    .padding = guikit::Padding::All(12.0f),
                    .surface = guikit::SurfaceRole::Popup
                })) {
                    guikit::Heading(ui, {.label = ui.TrOr("ts.surf.popup_title", "Popup / Overlay"), .level = guikit::HeadingLevel::H6});
                    guikit::Text(ui, ui.TrOr("ts.surf.popup_copy", "Higher frost & tint density keeps overlay copy sharp over vibrant imagery."), {
                        .role = guikit::TextRole::BodySmall,
                        .variant = guikit::UiVariant::Secondary
                    });
                    if (auto tags = guikit::Wrap(ui, {.gap = 6.0f, .runGap = 6.0f})) {
                        guikit::Tag(ui, "Refraction", {.size = guikit::UiSize::Xs, .variant = guikit::UiVariant::Primary});
                        guikit::Tag(ui, "Dual-Kawase", {.size = guikit::UiSize::Xs, .variant = guikit::UiVariant::Info});
                        guikit::Tag(ui, "WCAG Ink", {.size = guikit::UiSize::Xs, .variant = guikit::UiVariant::Success});
                    }
                    guikit::Button(ui, {.text = ui.TrOr("ts.surf.confirm", "Confirm"), .icon = guikit::Icon::Check(), .size = guikit::UiSize::Sm, .variant = guikit::UiVariant::Success});
                }
            }
        }
    }

    // 2. Accordion & Live Shell Metrics
    if (auto midRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        if (auto accCard = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = "Accordion", .level = guikit::HeadingLevel::H6});
            if (auto a1 = guikit::Accordion(ui, {.label = ui.TrOr("ts.surf.shell_tokens", "Shell Framing Tokens"), .defaultOpen = true, .size = guikit::UiSize::Sm})) {
                guikit::Text(ui, ui.Format(
                    "Style: {} · Padding: {:.0f}dp · Gap: {:.0f}dp · Radius: {:.0f}dp · Border: {:.1f}dp",
                    built.shellStyle == guikit::ShellStyle::Floating ? "Floating" : "Docked",
                    built.shell.windowPadding.left,
                    built.shell.panelGap,
                    built.shell.panelRadius,
                    built.shell.panelBorderWidth
                ), {.role = guikit::TextRole::CodeSmall, .variant = guikit::UiVariant::Secondary});
            }
            if (auto a2 = guikit::Accordion(ui, {.label = ui.TrOr("ts.surf.elev_shadows", "Elevation Shadows"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
                const auto md = built.GetShadow(guikit::Elevation::Md);
                const auto lg = built.GetShadow(guikit::Elevation::Lg);
                guikit::Text(ui, ui.Format(
                    "Enabled: {} · Md blur {:.1f}dp · Lg blur {:.1f}dp",
                    built.shadowsEnabled ? ui.TrOr("ts.surf.yes", "Yes") : ui.TrOr("ts.surf.no", "No"),
                    md.blur,
                    lg.blur
                ), {.role = guikit::TextRole::CodeSmall, .variant = guikit::UiVariant::Secondary});
            }
        }

        // 3. 2D Scrollbar Preview
        if (auto sbCard = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = "Scrollbar", .level = guikit::HeadingLevel::H6});
            if (auto sbBox = guikit::ScrollArea(ui, {
                .orientation = guikit::Orientation::Both,
                .scrollbar = guikit::VisibilityPolicy::Always,
                .gap = 4.0f,
                .padding = guikit::Padding::All(8.0f),
                .width = guikit::SizeMode::Stretch,
                .height = 120.0f,
                .background = guikit::StateColor{built.palette.inputBackground},
                .border = {.width = 1.0f, .color = guikit::StateColor{built.palette.border}}
            })) {
                for (keel::i32 row = 1; row <= 12; ++row) {
                    guikit::Text(ui, ui.Format(
                        "Row {:02d}  —  Column A · Column B · Column C · Column D · Column E · Column F",
                        row
                    ), {.role = guikit::TextRole::CodeSmall});
                }
            }
        }
    }

    // 4. Per-Surface Gradient Overrides (StateColor::LinearGradient / RadialGradient)
    if (auto gradCard = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.surf.gradients", "Per-Surface & Toolbar Gradients"), .level = guikit::HeadingLevel::H6});
        const auto& pal = built.palette;
        const guikit::Color cA = pal.accent;
        const guikit::Color cB = built.GetSemanticAccent(guikit::UiVariant::Info);
        const guikit::Color cC = built.GetSemanticAccent(guikit::UiVariant::Success);
        const bool isDark = (built.mode == guikit::ThemeMode::Dark);
        if (auto tb = guikit::Toolbar(ui, {
            .style = guikit::ToolbarStyle::Floating,
            .buttonStyle = guikit::ButtonStyle::Ghost,
            .background = guikit::StateColor::LinearGradient(
                guikit::Color::Lerp(pal.surfaceElevated, cA, isDark ? 0.28f : 0.16f),
                guikit::Color::Lerp(pal.surfaceElevated, cB, isDark ? 0.24f : 0.14f),
                90.0f
            ),
            .border = {
                .width = 1.0f,
                .color = guikit::StateColor::LinearGradient(cA.WithAlphaF(0.65f), cB.WithAlphaF(0.45f), 90.0f)
            },
            .size = guikit::UiSize::Sm
        })) {
            tb.Action({.text = ui.TrOr("ts.surf.build", "Build"), .icon = guikit::Icon::Flash()});
            tb.Action({.text = ui.TrOr("ts.surf.deploy", "Deploy"), .icon = guikit::Icon::Check(), .style = guikit::ButtonStyle::Solid, .background = guikit::StateColor::Primary().AsGradient(135.0f)});
            tb.Spacer();
            tb.Action({.text = ui.TrOr("ts.surf.settings", "Settings"), .icon = guikit::Icon::Settings()});
        }
        if (auto gRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
            if (auto c1 = guikit::Card(ui, {
                .gap = 4.0f,
                .padding = guikit::Padding::All(12.0f),
                .background = guikit::StateColor::LinearGradient(
                    guikit::Color::Lerp(pal.surface, cA, isDark ? 0.22f : 0.12f),
                    guikit::Color::Lerp(pal.surface, cC, isDark ? 0.18f : 0.10f),
                    135.0f
                ),
                .border = {
                    .width = 1.0f,
                    .color = guikit::StateColor::LinearGradient(cA.WithAlphaF(0.70f), cC.WithAlphaF(0.40f), 135.0f)
                }
            })) {
                guikit::Heading(ui, {.label = ui.TrOr("ts.surf.linear_card", "Linear Surface + Border"), .level = guikit::HeadingLevel::H6});
                guikit::Text(ui, ui.TrOr("ts.surf.linear_desc", "StateColor::LinearGradient on Card background & border."), {.role = guikit::TextRole::BodySmall, .variant = guikit::UiVariant::Secondary});
            }
            if (auto c2 = guikit::Card(ui, {
                .gap = 4.0f,
                .padding = guikit::Padding::All(12.0f),
                .background = guikit::StateColor::RadialGradient(
                    guikit::Color::Lerp(pal.surfaceElevated, cB, isDark ? 0.26f : 0.14f),
                    pal.surface
                ),
                .border = {.width = 1.0f, .color = guikit::StateColor{pal.border}}
            })) {
                guikit::Heading(ui, {.label = ui.TrOr("ts.surf.radial_card", "Radial Spotlight Card"), .level = guikit::HeadingLevel::H6});
                guikit::Text(ui, ui.TrOr("ts.surf.radial_desc", "StateColor::RadialGradient adapts to any ChromeStyle (including Glass)."), {.role = guikit::TextRole::BodySmall, .variant = guikit::UiVariant::Secondary});
            }
        }
    }
}

void RenderActionsTab(guikit::Context& ui, ThemeStudioState& st) {
    // 1. Buttons: Variants, Styles, Disabled
    if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.act.buttons", "Buttons"), .level = guikit::HeadingLevel::H5});

        guikit::Text(ui, ui.TrOr("ts.act.sec_variants", "VARIANTS"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            guikit::Button(ui, {.text = "Default"});
            guikit::Button(ui, {.text = "Secondary", .variant = guikit::UiVariant::Secondary});
            guikit::Button(ui, {.text = "Primary",   .variant = guikit::UiVariant::Primary});
            guikit::Button(ui, {.text = "Success",   .variant = guikit::UiVariant::Success});
            guikit::Button(ui, {.text = "Warning",   .variant = guikit::UiVariant::Warning});
            guikit::Button(ui, {.text = "Danger",    .variant = guikit::UiVariant::Danger});
            guikit::Button(ui, {.text = "Info",      .variant = guikit::UiVariant::Info});
        }

        guikit::Text(ui, ui.TrOr("ts.act.sec_styles", "STYLES & ICONS"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            guikit::Button(ui, {.text = "Solid",   .style = guikit::ButtonStyle::Solid,   .variant = guikit::UiVariant::Primary});
            guikit::Button(ui, {.text = "Soft",    .style = guikit::ButtonStyle::Soft,    .variant = guikit::UiVariant::Primary});
            guikit::Button(ui, {.text = "Outline", .style = guikit::ButtonStyle::Outline, .variant = guikit::UiVariant::Primary});
            guikit::Button(ui, {.text = "Ghost",   .style = guikit::ButtonStyle::Ghost});
            guikit::Button(ui, {.text = ui.TrOr("ts.act.save", "Save"), .icon = guikit::Icon::Save(), .variant = guikit::UiVariant::Success});
            guikit::Button(ui, {.icon = guikit::Icon::Settings(), .square = true, .tooltip = ui.TrOr("ts.act.icon_btn_tip", "Icon button")});
        }

        guikit::Text(ui, ui.TrOr("ts.act.sec_gradients", "PER-WIDGET GRADIENTS"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            guikit::Button(ui, {
                .text = "Pulse Brand",
                .icon = guikit::Icon::Flash(),
                .background = guikit::StateColor::LinearGradient3(
                    guikit::Color::Hex(0xE11D74FF),
                    guikit::Color::Hex(0xF59E0BFF),
                    guikit::Color::Hex(0xB8F200FF),
                    135.0f
                )
            });
            guikit::Button(ui, {.text = "Auto Primary", .icon = guikit::Icon::Flash(), .background = guikit::StateColor::Primary().AsGradient(135.0f)});
            guikit::Button(ui, {.text = "Auto Success", .icon = guikit::Icon::Check(), .background = guikit::StateColor::Success().AsGradient(120.0f)});
            guikit::Button(ui, {
                .text = "Indigo -> Cyan",
                .background = guikit::StateColor::LinearGradient(guikit::Color::Hex(0x6366F1FF), guikit::Color::Hex(0x06B6D4FF), 135.0f)
            });
            guikit::Button(ui, {
                .text = "Sunset 3-Stop",
                .background = guikit::StateColor::LinearGradient3(
                    guikit::Color::Hex(0xF97316FF),
                    guikit::Color::Hex(0xEC4899FF),
                    guikit::Color::Hex(0x8B5CF6FF),
                    135.0f
                )
            });
            guikit::Button(ui, {
                .text = "Radial Glow",
                .background = guikit::StateColor::RadialGradient(guikit::Color::Hex(0x38BDF8FF), guikit::Color::Hex(0x1D4ED8FF))
            });
        }

        guikit::Text(ui, ui.TrOr("ts.act.sec_disabled", "DISABLED"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
        if (auto w = guikit::Wrap(ui, {.gap = 8.0f, .runGap = 8.0f})) {
            guikit::Button(ui, {.text = "Default", .disabled = true});
            guikit::Button(ui, {.text = "Primary", .disabled = true, .variant = guikit::UiVariant::Primary});
            guikit::Button(ui, {.text = "Success", .disabled = true, .variant = guikit::UiVariant::Success});
            guikit::Button(ui, {.text = "Danger",  .disabled = true, .variant = guikit::UiVariant::Danger});
        }
    }

    // 2. MenuButton & SplitButton
    if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.act.dropdowns", "Dropdown Triggers"), .level = guikit::HeadingLevel::H6});
        const keel::StaticArray<guikit::ContextMenuItem, 3> dropItems = {{
            {.text = ui.TrOr("ts.act.export_png", "Export PNG"), .icon = guikit::Icon::Save()},
            {.text = ui.TrOr("ts.act.export_svg", "Export SVG"), .icon = guikit::Icon::Copy()},
            {.text = ui.TrOr("ts.act.copy_json",  "Copy JSON"),  .icon = guikit::Icon::Edit()}
        }};
        if (auto w = guikit::Wrap(ui, {.gap = 10.0f, .runGap = 8.0f})) {
            guikit::MenuButton(ui, dropItems, {.text = "MenuButton", .icon = guikit::Icon::Settings()});
            guikit::MenuButton(ui, dropItems, {.text = "Primary Menu", .variant = guikit::UiVariant::Primary});
            guikit::SplitButton(ui, dropItems, {.text = ui.TrOr("ts.act.build_run", "Build & Run"), .icon = guikit::Icon::Play(), .variant = guikit::UiVariant::Primary});
            guikit::SplitButton(ui, dropItems, {.text = "Secondary Split", .variant = guikit::UiVariant::Secondary});
        }
    }

    // 3. Navigation: Segmented, TabBar, Breadcrumb, Pagination
    if (auto card = guikit::Card(ui, {.gap = 12.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.act.navigation", "Navigation"), .level = guikit::HeadingLevel::H6});

        const keel::StaticArray<keel::StringRef, 3> segItems = {
            ui.TrOr("ts.act.day",   "Day"),
            ui.TrOr("ts.act.week",  "Week"),
            ui.TrOr("ts.act.month", "Month")
        };
        if (auto el = guikit::Element(ui, {.label = "Segmented"})) {
            if (auto r = guikit::Row(ui, {.gap = 12.0f})) {
                guikit::Segmented(ui, st.sampleSegmentedIdx, segItems);
                guikit::Segmented(ui, st.sampleSegmentedIdx, segItems, {.disabled = true});
            }
        }

        const keel::StaticArray<guikit::TabItem, 3> subTabs = {{
            {.text = ui.TrOr("ts.act.general",    "General")},
            {.text = ui.TrOr("ts.act.appearance", "Appearance")},
            {.text = ui.TrOr("ts.act.shortcuts",  "Shortcuts")}
        }};
        if (auto el = guikit::Element(ui, {.label = "TabBar"})) {
            guikit::TabBar(ui, st.sampleSubTabIdx, subTabs);
        }

        static constexpr keel::StaticArray<keel::StringRef, 4> kCrumbs = {"Workspace", "GuiKit", "Style", "Theme"};
        if (auto el = guikit::Element(ui, {.label = "Breadcrumb"})) {
            guikit::Breadcrumb(ui, st.sampleBreadcrumbIdx, kCrumbs);
        }

        if (auto el = guikit::Element(ui, {.label = "Pagination"})) {
            guikit::Pagination(ui, st.samplePage, keel::usize{12u}, {.showPageInfo = true});
        }
    }
}

void RenderFieldsTab(guikit::Context& ui, ThemeStudioState& st) {
    // 1. InputField Styles & Validation Status
    if (auto card = guikit::Card(ui, {.gap = 12.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.fld.inputs", "Input Fields & Validation"), .level = guikit::HeadingLevel::H5});
        if (auto cols = guikit::Row(ui, {.gap = 14.0f, .equalWidths = true})) {
            if (auto left = guikit::Column(ui, {.gap = 10.0f})) {
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.clearable", "Default (Clearable)")})) {
                    guikit::InputField(ui, st.sampleInput, {.prefix = guikit::Icon::Search(), .clearable = true});
                }
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.filled", "Filled Style")})) {
                    guikit::InputField(ui, st.sampleFilledInput, {.style = guikit::FieldStyle::Filled});
                }
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.disabled", "Disabled"), .disabled = true})) {
                    guikit::InputField(ui, st.disabledInput, {.disabled = true});
                }
            }
            if (auto right = guikit::Column(ui, {.gap = 10.0f})) {
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.success", "Success Status")})) {
                    guikit::InputField(ui, st.sampleValidInput, {.status = guikit::UiVariant::Success});
                }
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.warning", "Warning Status")})) {
                    guikit::InputField(ui, st.sampleWarnInput, {.status = guikit::UiVariant::Warning});
                }
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.danger", "Danger Status")})) {
                    guikit::InputField(ui, st.sampleErrorInput, {.status = guikit::UiVariant::Danger});
                }
            }
        }
    }

    // 2. Selectors & Rich Pickers
    if (auto card = guikit::Card(ui, {.gap = 12.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.fld.selectors", "Selectors & Pickers"), .level = guikit::HeadingLevel::H5});
        const keel::StaticArray<keel::StringRef, 3> selectItems = {
            ui.TrOr("ts.fld.low_latency",    "Low Latency"),
            ui.TrOr("ts.fld.balanced",       "Balanced"),
            ui.TrOr("ts.fld.high_precision", "High Precision")
        };
        static constexpr keel::StaticArray<keel::StringRef, 4> kMultiItems = {
            "OpenGL", "Vulkan", "WebGL2", "Software"
        };

        if (auto cols = guikit::Row(ui, {.gap = 14.0f, .equalWidths = true})) {
            if (auto left = guikit::Column(ui, {.gap = 10.0f})) {
                if (auto el = guikit::Element(ui, {.label = "Select"})) {
                    guikit::Select(ui, st.sampleSelectIdx, selectItems);
                }
                if (auto el = guikit::Element(ui, {.label = "MultiSelect"})) {
                    guikit::MultiSelect(ui, st.sampleMultiSelect, kMultiItems);
                }
                if (auto el = guikit::Element(ui, {.label = "TagInput"})) {
                    guikit::TagInput(ui, st.sampleTags);
                }
            }
            if (auto right = guikit::Column(ui, {.gap = 10.0f})) {
                if (auto el = guikit::Element(ui, {.label = "SpinBox (Inline / Split)"})) {
                    if (auto r = guikit::Row(ui, {.gap = 8.0f, .equalWidths = true})) {
                        guikit::SpinBox(ui, st.sampleSpin, {.suffix = "dp", .min = 0.0, .max = 100.0, .step = 0.5});
                        guikit::SpinBox(ui, st.sampleSpinSplit, {.min = 0.0, .max = 64.0, .step = 1.0, .stepStyle = guikit::SpinBoxStepStyle::Split});
                    }
                }
                if (auto el = guikit::Element(ui, {.label = "DatePicker"})) {
                    guikit::DatePicker(ui, st.sampleDate, {.mode = guikit::DatePickerMode::DateTime});
                }
                if (auto el = guikit::Element(ui, {.label = "ColorPicker"})) {
                    guikit::ColorPicker(ui, st.sampleColor, {.showHex = true, .showAlpha = false, .showSwatches = true});
                }
            }
        }
    }
}

void RenderControlsTab(guikit::Context& ui, ThemeStudioState& st) {
    // 1. Boolean & Choice Controls
    if (auto choiceRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        if (auto c = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = "Checkbox", .level = guikit::HeadingLevel::H6});
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.ctl.checked", "Checked"), .layout = guikit::ElementLayout::Trailing})) {
                guikit::Checkbox(ui, st.sampleCheckbox);
            }
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.ctl.unchecked", "Unchecked"), .layout = guikit::ElementLayout::Trailing})) {
                guikit::Checkbox(ui, st.sampleCheckboxOff);
            }
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.disabled", "Disabled"), .layout = guikit::ElementLayout::Trailing, .disabled = true})) {
                bool dis = true;
                guikit::Checkbox(ui, dis, {.disabled = true});
            }
        }

        if (auto c = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = "Radio", .level = guikit::HeadingLevel::H6});
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.ctl.opt_a", "Option A"), .layout = guikit::ElementLayout::Trailing})) {
                guikit::Radio(ui, st.sampleRadio, 0);
            }
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.ctl.opt_b", "Option B"), .layout = guikit::ElementLayout::Trailing})) {
                guikit::Radio(ui, st.sampleRadio, 1);
            }
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.fld.disabled", "Disabled"), .layout = guikit::ElementLayout::Trailing, .disabled = true})) {
                guikit::Radio(ui, st.sampleRadio, 2, {.disabled = true});
            }
        }

        if (auto c = guikit::Card(ui, {.gap = 8.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = "Switch", .level = guikit::HeadingLevel::H6});
            guikit::Switch(ui, st.sampleSwitch, {.textRight = ui.TrOr("ts.ctl.enabled", "Enabled")});
            guikit::Switch(ui, st.sampleSwitchOff, {.textRight = ui.TrOr("ts.ctl.off", "Off")});
            bool disSw = true;
            guikit::Switch(ui, disSw, {.textRight = ui.TrOr("ts.fld.disabled", "Disabled"), .disabled = true});
        }
    }

    // 2. Sliders & Knobs
    if (auto rangeRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        if (auto c = guikit::Card(ui, {.gap = 12.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = ui.TrOr("ts.ctl.sliders", "Sliders"), .level = guikit::HeadingLevel::H6});
            if (auto el = guikit::Element(ui, {.label = "Slider"})) {
                guikit::Slider(ui, st.sampleSlider, 0.0f, 100.0f, {.valueFormat = "{:.0f} %"});
            }
            static constexpr keel::StaticArray<keel::StringRef, 4> kStepLabels = {"Low", "Med", "High", "Ultra"};
            if (auto el = guikit::Element(ui, {.label = "StepSlider"})) {
                guikit::StepSlider(ui, st.sampleStepIdx, kStepLabels, {.showTicks = true, .showLabels = true});
            }
            if (auto el = guikit::Element(ui, {.label = "RangeSlider"})) {
                guikit::RangeSlider(ui, st.sampleRangeLow, st.sampleRangeHigh, 0.0f, 100.0f, {.valueFormat = "{:.0f}"});
            }
            const keel::StaticArray<keel::StringRef, 2> hybridStops = {
                ui.TrOr("ts.ctl.off",    "Off"),
                ui.TrOr("i18n.opt.auto", "Auto")
            };
            if (auto el = guikit::Element(ui, {.label = "HybridSlider"})) {
                guikit::HybridSlider(ui, st.sampleHybridMode, st.sampleHybridVal, 1.0f, 100.0f, hybridStops, {.valueFormat = "{:.0f} %"});
            }
        }

        if (auto c = guikit::Card(ui, {.gap = 12.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = ui.TrOr("ts.ctl.knobs", "Knobs"), .level = guikit::HeadingLevel::H6});
            if (auto kRow = guikit::Row(ui, {.gap = 18.0f, .align = guikit::Align::Center, .justify = guikit::Justify::Center})) {
                if (auto k1 = guikit::Column(ui, {.gap = 4.0f, .align = guikit::Align::Center})) {
                    guikit::Knob(ui, st.sampleKnob, 0.0f, 100.0f, {.valueFormat = "{:.0f}%", .color = guikit::StateColor::Primary()});
                    guikit::Text(ui, ui.TrOr("ts.typo.ink_primary", "Primary"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
                }
                if (auto k2 = guikit::Column(ui, {.gap = 4.0f, .align = guikit::Align::Center})) {
                    guikit::Knob(ui, st.sampleKnobAux, 0.0f, 100.0f, {.valueFormat = "{:.0f}%", .color = guikit::StateColor::Info()});
                    guikit::Text(ui, "Info", {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
                }
                if (auto k3 = guikit::Column(ui, {.gap = 4.0f, .align = guikit::Align::Center})) {
                    keel::f32 disK = 50.0f;
                    guikit::Knob(ui, disK, 0.0f, 100.0f, {.valueFormat = "{:.0f}%", .disabled = true});
                    guikit::Text(ui, ui.TrOr("ts.typo.ink_disabled", "Disabled"), {.role = guikit::TextRole::LabelSmall, .variant = guikit::UiVariant::Muted});
                }
            }
        }
    }
}

void RenderDisplayTab(guikit::Context& ui, ThemeStudioState& st) {
    // 1. Tags Matrix
    if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
        guikit::Heading(ui, {.label = ui.TrOr("ts.dsp.tags", "Tags"), .level = guikit::HeadingLevel::H5});
        auto tagRow = [&](keel::StringRef styleLabel, guikit::TagStyle ts) {
            if (auto r = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Align::Center})) {
                if (auto lblBox = guikit::Box(ui, {.width = 58.0f})) {
                    guikit::Text(ui, styleLabel, {.role = guikit::TextRole::CodeSmall, .variant = guikit::UiVariant::Muted});
                }
                if (auto w = guikit::Wrap(ui, {.gap = 6.0f, .runGap = 6.0f})) {
                    guikit::Tag(ui, "Default", {.size = guikit::UiSize::Sm, .style = ts, .variant = guikit::UiVariant::Default});
                    guikit::Tag(ui, "Primary", {.size = guikit::UiSize::Sm, .style = ts, .variant = guikit::UiVariant::Primary});
                    guikit::Tag(ui, "Success", {.size = guikit::UiSize::Sm, .style = ts, .variant = guikit::UiVariant::Success});
                    guikit::Tag(ui, "Warning", {.size = guikit::UiSize::Sm, .style = ts, .variant = guikit::UiVariant::Warning});
                    guikit::Tag(ui, "Danger",  {.size = guikit::UiSize::Sm, .style = ts, .variant = guikit::UiVariant::Danger});
                    guikit::Tag(ui, "Info",    {.size = guikit::UiSize::Sm, .style = ts, .variant = guikit::UiVariant::Info});
                }
            }
        };
        tagRow("Soft",    guikit::TagStyle::Soft);
        tagRow("Outline", guikit::TagStyle::Outline);
        tagRow("Solid",   guikit::TagStyle::Solid);
    }

    // 2. ProgressBar & LevelMeter
    if (auto midRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
            if (auto hdr = guikit::Row(ui, {.align = guikit::Align::Center})) {
                guikit::Heading(ui, {.label = "ProgressBar", .level = guikit::HeadingLevel::H6});
                guikit::Spacer(ui);
                if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.dsp.indeterminate", "Indeterminate"), .layout = guikit::ElementLayout::Trailing})) {
                    guikit::Checkbox(ui, st.indeterminateBar);
                }
            }
            guikit::ProgressBar(ui, st.sampleSlider / 100.0f, {
                .indeterminate = st.indeterminateBar,
                .color = guikit::StateColor::Primary()
            });
            guikit::ProgressBar(ui, 0.82f, {.color = guikit::StateColor::Success()});
            guikit::ProgressBar(ui, 0.36f, {.color = guikit::StateColor::Warning()});
        }

        if (auto card = guikit::Card(ui, {.gap = 10.0f, .padding = guikit::Padding::All(14.0f)})) {
            guikit::Heading(ui, {.label = "LevelMeter", .level = guikit::HeadingLevel::H6});
            const keel::f64 dbL = -60.0 + keel::as<keel::f64>(st.sampleSlider) * 0.58;
            const keel::f64 dbR = -60.0 + keel::as<keel::f64>(st.sampleKnobAux) * 0.56;
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.dsp.left_ch", "Left Channel")})) {
                guikit::LevelMeter(ui, dbL, -60.0, 0.0, {.segments = 24u, .multiZoneColor = true, .size = guikit::UiSize::Sm});
            }
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.dsp.right_ch", "Right Channel")})) {
                guikit::LevelMeter(ui, dbR, -60.0, 0.0, {.segments = 24u, .multiZoneColor = true, .size = guikit::UiSize::Sm});
            }
        }
    }

    // 3. Engineering Readouts
    static constexpr keel::StaticArray<guikit::ReadoutUnit, 2> kVoltUnits = {{
        {.label = "V",  .factor = 1.0},
        {.label = "mV", .factor = 1000.0}
    }};
    static constexpr keel::StaticArray<guikit::ReadoutUnit, 2> kFreqUnits = {{
        {.label = "kHz", .factor = 1.0},
        {.label = "Hz",  .factor = 1000.0}
    }};
    static constexpr keel::StaticArray<guikit::ReadoutUnit, 2> kTempUnits = {{
        {.label = "C", .factor = 1.0, .offset = 0.0},
        {.label = "F", .factor = 1.8, .offset = 32.0}
    }};

    const keel::StaticArray<guikit::ReadoutChannel, 1> chVolt = {{
        {.label = ui.TrOr("ts.dsp.supply_v", "Supply Voltage"), .headerLabel = ui.TrOr("ts.dsp.bus_voltage", "BUS VOLTAGE"), .value = 24.08, .units = kVoltUnits, .variant = guikit::UiVariant::Primary, .showAction = false}
    }};
    const keel::StaticArray<guikit::ReadoutChannel, 1> chFreq = {{
        {.label = ui.TrOr("ts.dsp.clock_rate", "Clock Rate"), .headerLabel = ui.TrOr("ts.dsp.sample_clock", "SAMPLE CLOCK"), .value = 48.00, .units = kFreqUnits, .variant = guikit::UiVariant::Info, .showAction = false}
    }};
    const keel::StaticArray<guikit::ReadoutChannel, 1> chTemp = {{
        {.label = ui.TrOr("ts.dsp.die_temp", "Die Temp"), .headerLabel = ui.TrOr("ts.dsp.thermal", "THERMAL"), .value = 41.6, .units = kTempUnits, .defaultPrecision = 1, .variant = guikit::UiVariant::Success, .showAction = false}
    }};

    if (auto roRow = guikit::Row(ui, {.gap = 12.0f, .equalWidths = true})) {
        guikit::Readout(ui, st.sampleReadoutA, chVolt, {.width = guikit::SizeMode::Stretch, .minWidth = 140.0f});
        guikit::Readout(ui, st.sampleReadoutB, chFreq, {.width = guikit::SizeMode::Stretch, .minWidth = 140.0f});
        guikit::Readout(ui, st.sampleReadoutC, chTemp, {.width = guikit::SizeMode::Stretch, .minWidth = 140.0f});
    }
}

bool RenderColorOverrideRow(
    guikit::Context& ui,
    keel::StringRef label,
    bool& enabled,
    guikit::Color& color,
    guikit::Color defaultSeed
) {
    bool changed = false;
    if (auto el = guikit::Element(ui, {.label = label, .layout = guikit::ElementLayout::Leading})) {
        if (guikit::Switch(ui, enabled).changed) {
            if (enabled) {
                color = defaultSeed;
            }
            changed = true;
        }
    }
    if (enabled) {
        if (guikit::ColorPicker(ui, color, {.showHex = true, .showAlpha = false, .showSwatches = true}).changed) {
            changed = true;
        }
    }
    return changed;
}

} // namespace

void RenderThemeStudioInspector(guikit::Context& ui, DemoContext& ctx) {
    auto& st = ctx.studio;
    bool dirty = false;
    const keel::StringRef autoLabel      = ui.TrOr("i18n.opt.auto", "Auto");
    const keel::StringRef autoChromeName = ui.TrOr("ts.insp.auto_chrome", "Auto (Match Chrome)");
    const keel::StaticArray<keel::StringRef, 1> autoStop = {autoLabel};

    // Top Quick Action Strip (always accessible)
    if (auto topActions = guikit::Row(ui, {.gap = 6.0f})) {
        if (guikit::Button(ui, {
            .text = ui.TrOr("ts.insp.apply_app", "Apply to App"),
            .icon = guikit::Icon::Check(),
            .tooltip = ui.TrOr("ts.insp.apply_app_tip", "Also apply the Preview Theme to the outer Demo application shell"),
            .width = guikit::SizeMode::Stretch,
            .variant = guikit::UiVariant::Primary
        }).clicked) {
            ctx.pendingShellTheme = ctx.previewTheme;
        }
        if (guikit::Button(ui, {
            .icon = guikit::Icon::Flash(),
            .square = true,
            .tooltip = ui.TrOr("ts.insp.rand_tip", "Generate a harmonic WCAG-compliant theme"),
            .variant = guikit::UiVariant::Info
        })) {
            st.RandomizeHarmonic();
            dirty = true;
        }
        if (guikit::Button(ui, {
            .icon = guikit::Icon::Refresh(),
            .square = true,
            .tooltip = ui.TrOr("ts.insp.reset_tip", "Reset all tokens to default"),
            .variant = guikit::UiVariant::Secondary
        })) {
            st.ResetToDefaults();
            dirty = true;
        }
    }

    // 1. THEME PRESET
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_preset", "THEME PRESET"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        keel::usize presetIdx = keel::as<keel::usize>(st.preset);
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.menu.base_preset", "Base Preset")})) {
            if (guikit::Select(ui, presetIdx, guikit::kThemePresetNames).changed) {
                st.SelectBasePreset(keel::from_underlying<guikit::ThemePreset>(presetIdx));
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.combos", "Orthogonal Cross-Combos"),
            .description = ui.TrOr("ts.insp.combos_desc", "Any color palette combined with any ChromeStyle & FillStyle")
        })) {
            auto applyCombo = [&](guikit::ThemePreset p, guikit::ChromeStyle c, guikit::FillStyle f) {
                st.SelectBasePreset(p);
                st.chrome = c;
                st.fillStyle = f;
                st.scrollbarChrome = keel::kNullOpt;
                st.sliderThumb = keel::kNullOpt;
                st.sliderTrackStyle = keel::kNullOpt;
                st.sliderTickStyle = keel::kNullOpt;
                st.sliderTrackCaps = keel::kNullOpt;
                st.overrideSliderTrackHeight = false;
                st.overrideSliderThumbSize = false;
                const auto tok = guikit::ChromeTokens::FromStyle(c);
                st.customScrollbarTokens = guikit::ScrollbarStyleTokens::ForChrome(tok.scrollbar);
                st.customizeScrollbarTokens = false;
                dirty = true;
            };
            if (auto w = guikit::Wrap(ui, {.gap = 6.0f, .runGap = 6.0f})) {
                if (guikit::Button(ui, {.text = "Dracula x 3D", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Primary})) {
                    applyCombo(guikit::ThemePreset::Dracula, guikit::ChromeStyle::Classic3D, guikit::FillStyle::Soft);
                }
                if (guikit::Button(ui, {.text = "Dark x Fluent", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Info})) {
                    applyCombo(guikit::ThemePreset::Dark, guikit::ChromeStyle::Fluent, guikit::FillStyle::Solid);
                }
                if (guikit::Button(ui, {.text = "Classic 98 x Modern", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Success})) {
                    applyCombo(guikit::ThemePreset::Classic98, guikit::ChromeStyle::Modern, guikit::FillStyle::Solid);
                }
                if (guikit::Button(ui, {.text = "Industrial x Brutal", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Warning})) {
                    applyCombo(guikit::ThemePreset::Industrial, guikit::ChromeStyle::Brutalist, guikit::FillStyle::Solid);
                }
                if (guikit::Button(ui, {.text = "Pulse x Glass", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Primary})) {
                    applyCombo(guikit::ThemePreset::Pulse, guikit::ChromeStyle::Glass, guikit::FillStyle::Gradient);
                }
                if (guikit::Button(ui, {.text = "Pulse Light", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Success})) {
                    applyCombo(guikit::ThemePreset::PulseLight, guikit::ChromeStyle::Luminous, guikit::FillStyle::Gradient);
                }
                if (guikit::Button(ui, {.text = "Nord x Glass", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Primary})) {
                    applyCombo(guikit::ThemePreset::Nord, guikit::ChromeStyle::Glass, guikit::FillStyle::Gradient);
                }
                if (guikit::Button(ui, {.text = "Light x Glass", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Info})) {
                    applyCombo(guikit::ThemePreset::Light, guikit::ChromeStyle::Glass, guikit::FillStyle::Gradient);
                }
                if (guikit::Button(ui, {.text = "Dark x Luminous", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Success})) {
                    applyCombo(guikit::ThemePreset::Dark, guikit::ChromeStyle::Luminous, guikit::FillStyle::Gradient);
                }
                if (guikit::Button(ui, {.text = "Dracula x Luminous", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Danger})) {
                    applyCombo(guikit::ThemePreset::Dracula, guikit::ChromeStyle::Luminous, guikit::FillStyle::Gradient);
                }
                if (guikit::Button(ui, {.text = "Commander", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Info})) {
                    applyCombo(guikit::ThemePreset::Commander, guikit::ChromeStyle::TextMode, guikit::FillStyle::Solid);
                }
                if (guikit::Button(ui, {.text = "Nord x Text Mode", .style = guikit::ButtonStyle::Soft, .variant = guikit::UiVariant::Primary})) {
                    applyCombo(guikit::ThemePreset::Nord, guikit::ChromeStyle::TextMode, guikit::FillStyle::Solid);
                }
            }
        }
    }

    // 2. APPEARANCE & PALETTE
    const guikit::UiTheme baseRef = guikit::UiTheme::FromPreset(st.preset);
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_appearance", "APPEARANCE & PALETTE"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        keel::usize chromeIdx = keel::as<keel::usize>(st.chrome);
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.chrome_style", "Chrome Style"),
            .description = ui.TrOr("ts.insp.chrome_desc", "Structural look-and-feel (color-independent)")
        })) {
            if (guikit::Select(ui, chromeIdx, guikit::kChromeStyleNames).changed) {
                st.chrome = keel::from_underlying<guikit::ChromeStyle>(chromeIdx);
                dirty = true;
            }
        }

        keel::usize fillIdx = keel::as<keel::usize>(st.fillStyle);
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.fill_style", "Fill Style"),
            .description = ui.TrOr("ts.insp.fill_desc", "Semantic emphasis fill (Solid / Soft / Outline / Gradient)")
        })) {
            if (guikit::Select(ui, fillIdx, guikit::kFillStyleNames).changed) {
                st.fillStyle = keel::from_underlying<guikit::FillStyle>(fillIdx);
                dirty = true;
            }
        }

        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.layer_contrast", "Layer Contrast"),
            .description = ui.TrOr("ts.insp.layer_desc", "Separation between background, cards & borders")
        })) {
            if (guikit::Slider(ui, st.surfaceContrast, 0.50f, 1.80f, {.valueFormat = "{:.2f}x", .step = 0.05f}).changed) {
                dirty = true;
            }
        }

        dirty |= RenderColorOverrideRow(ui, ui.TrOr("ts.insp.brand_accent", "Brand Accent"), st.overrideAccent, st.accentColor, baseRef.palette.accent);
        dirty |= RenderColorOverrideRow(ui, ui.TrOr("ts.insp.neutral_tint", "Neutral Tint"), st.overrideNeutral, st.neutralColor, baseRef.palette.background);

        static constexpr keel::StaticArray<keel::StringRef, guikit::kSyntaxPresetCount> kSyntaxNames = {{
            guikit::SyntaxPresetName(guikit::SyntaxPreset::Auto),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::VsCodeDark),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::Monokai),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::Dracula),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::OneDark),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::Solarized),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::GitHubLight),
            guikit::SyntaxPresetName(guikit::SyntaxPreset::MatlabClassic)
        }};
        keel::usize synIdx = keel::as<keel::usize>(st.syntaxPreset);
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.syntax_scheme", "Syntax Scheme")})) {
            if (guikit::Select(ui, synIdx, kSyntaxNames).changed) {
                st.syntaxPreset = keel::from_underlying<guikit::SyntaxPreset>(synIdx);
                dirty = true;
            }
        }

        const keel::StaticArray<keel::StringRef, 3> typefaceNames = {
            autoChromeName, "Proportional", "Monospace"
        };
        keel::usize tfIdx = st.typeface.has_value()
            ? ((*st.typeface == guikit::UiTypeface::Monospace) ? 2u : 1u)
            : 0u;
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.typeface", "UI Typeface"),
            .description = ui.TrOr("ts.insp.typeface_desc", "Zone-scoped proportional or monospace UI font")
        })) {
            if (guikit::Select(ui, tfIdx, typefaceNames).changed) {
                if (tfIdx == 0u) {
                    st.typeface = keel::kNullOpt;
                } else {
                    st.typeface = (tfIdx == 2u) ? guikit::UiTypeface::Monospace : guikit::UiTypeface::Proportional;
                }
                dirty = true;
            }
        }
    }

    // 2b. SCROLLBAR CUSTOMIZATION
    const keel::StaticArray<keel::StringRef, 6> sbOverrideNames = {
        autoChromeName, "Modern", "Flat", "Classic 3D", "Framed", "Shaded"
    };
    const keel::StaticArray<keel::StringRef, 3> sbArrowNames = {
        ui.TrOr("i18n.opt.none", "None"), "Triangle", "Chevron"
    };
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_scrollbar", "SCROLLBAR"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        keel::usize sbOverrideIdx = st.scrollbarChrome.has_value()
            ? (keel::as<keel::usize>(*st.scrollbarChrome) + 1u)
            : 0u;
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.sb_style", "Scrollbar Style"),
            .description = ui.TrOr("ts.insp.sb_desc", "Modern pill, Flat (Win10/IDE), Classic 3D, or Framed")
        })) {
            if (guikit::Select(ui, sbOverrideIdx, sbOverrideNames).changed) {
                if (sbOverrideIdx == 0u) {
                    st.scrollbarChrome = keel::kNullOpt;
                    const auto tok = guikit::ChromeTokens::FromStyle(st.chrome);
                    st.customScrollbarTokens = guikit::ScrollbarStyleTokens::ForChrome(tok.scrollbar);
                } else {
                    const auto sc = keel::from_underlying<guikit::ScrollbarChromeStyle>(sbOverrideIdx - 1u);
                    st.scrollbarChrome = sc;
                    st.customScrollbarTokens = guikit::ScrollbarStyleTokens::ForChrome(sc);
                }
                st.customizeScrollbarTokens = false;
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.custom_width", "Custom Width")})) {
            const bool wasOverridden = st.overrideScrollbarWidth;
            if (guikit::HybridSlider(ui, st.overrideScrollbarWidth, st.scrollbarWidth, 4.0f, 24.0f, {
                .stops = autoStop,
                .valueFormat = "{:.0f} dp",
                .step = 1.0f
            }).changed) {
                if (!wasOverridden && st.overrideScrollbarWidth && st.scrollbarWidth < 4.0f) {
                    st.scrollbarWidth = ctx.previewTheme.GetScrollbar(guikit::UiSize::Md).trackWidth;
                }
                dirty = true;
            }
        }

        guikit::ScrollbarStyleTokens sbTok = st.customizeScrollbarTokens
            ? st.customScrollbarTokens
            : ctx.previewTheme.scrollbarStyle;
        bool tokEdited = false;
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.arrow_btns", "Arrow Buttons"), .layout = guikit::ElementLayout::Leading})) {
            if (guikit::Switch(ui, sbTok.showButtons).changed) {
                if (sbTok.showButtons && sbTok.arrowStyle == guikit::ScrollbarArrowStyle::None) {
                    sbTok.arrowStyle = guikit::ScrollbarArrowStyle::Triangle;
                }
                tokEdited = true;
            }
        }
        if (sbTok.showButtons) {
            keel::usize arrowIdx = keel::as<keel::usize>(sbTok.arrowStyle);
            if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.arrow_glyph", "Arrow Glyph")})) {
                if (guikit::Select(ui, arrowIdx, sbArrowNames).changed) {
                    sbTok.arrowStyle = keel::from_underlying<guikit::ScrollbarArrowStyle>(arrowIdx);
                    tokEdited = true;
                }
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.thumb_inset", "Thumb Inset")})) {
            if (guikit::Slider(ui, sbTok.thumbInset, 0.0f, 4.0f, {.valueFormat = "{:.1f} dp", .step = 0.5f}).changed) {
                tokEdited = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.always_track", "Always Show Track"), .layout = guikit::ElementLayout::Leading})) {
            if (guikit::Switch(ui, sbTok.alwaysShowTrack).changed) {
                tokEdited = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.corner_box", "Corner Box"), .layout = guikit::ElementLayout::Leading})) {
            if (guikit::Switch(ui, sbTok.showCornerBox).changed) {
                tokEdited = true;
            }
        }
        if (tokEdited) {
            st.customScrollbarTokens = sbTok;
            st.customizeScrollbarTokens = true;
            dirty = true;
        }
    }

    // 2c. SLIDER CUSTOMIZATION
    const keel::StaticArray<keel::StringRef, 6> sliderThumbNames = {
        autoChromeName,
        guikit::SliderThumbShapeName(guikit::SliderThumbShape::Circle),
        guikit::SliderThumbShapeName(guikit::SliderThumbShape::Ring),
        guikit::SliderThumbShapeName(guikit::SliderThumbShape::Square),
        guikit::SliderThumbShapeName(guikit::SliderThumbShape::Pointer3D),
        guikit::SliderThumbShapeName(guikit::SliderThumbShape::Bar)
    };
    const keel::StaticArray<keel::StringRef, 3> sliderTrackStyleNames = {
        autoChromeName,
        guikit::SliderTrackStyleName(guikit::SliderTrackStyle::Filled),
        guikit::SliderTrackStyleName(guikit::SliderTrackStyle::NeutralGroove)
    };
    const keel::StaticArray<keel::StringRef, 4> sliderTickStyleNames = {
        autoChromeName,
        guikit::SliderTickStyleName(guikit::SliderTickStyle::Dot),
        guikit::SliderTickStyleName(guikit::SliderTickStyle::Line),
        guikit::SliderTickStyleName(guikit::SliderTickStyle::Notch)
    };
    const keel::StaticArray<keel::StringRef, 3> sliderTrackCapsNames = {
        autoChromeName,
        guikit::SliderTrackCapsName(guikit::SliderTrackCaps::Round),
        guikit::SliderTrackCapsName(guikit::SliderTrackCaps::Square)
    };
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_slider", "SLIDER"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        auto renderOptSelect = [&]<typename EnumT>(keel::StringRef label, keel::StringRef desc, keel::Optional<EnumT>& optEnum, keel::ArrayRef<keel::StringRef> names) {
            keel::usize idx = optEnum.has_value() ? (keel::as<keel::usize>(*optEnum) + 1u) : 0u;
            if (auto el = guikit::Element(ui, {.label = label, .description = desc})) {
                if (guikit::Select(ui, idx, names).changed) {
                    optEnum = (idx == 0u)
                        ? keel::Optional<EnumT>(keel::kNullOpt)
                        : keel::Optional<EnumT>(keel::from_underlying<EnumT>(idx - 1u));
                    dirty = true;
                }
            }
        };

        renderOptSelect(
            ui.TrOr("ts.insp.thumb_shape", "Thumb Shape"),
            ui.TrOr("ts.insp.thumb_shape_desc", "Circle, Ring (Fluent), Square, Pointer 3D, or Bar"),
            st.sliderThumb,
            sliderThumbNames
        );
        renderOptSelect(ui.TrOr("ts.insp.track_style", "Track Style"), {}, st.sliderTrackStyle, sliderTrackStyleNames);
        renderOptSelect(ui.TrOr("ts.insp.tick_style", "Tick Style"), {}, st.sliderTickStyle, sliderTickStyleNames);
        renderOptSelect(
            ui.TrOr("ts.insp.track_caps", "Track Caps"),
            ui.TrOr("ts.insp.track_caps_desc", "Pill-rounded or sharp rectangular track ends"),
            st.sliderTrackCaps,
            sliderTrackCapsNames
        );

        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.track_thick", "Track Thickness")})) {
            if (guikit::HybridSlider(ui, st.overrideSliderTrackHeight, st.sliderTrackHeight, 2.0f, 12.0f, {
                .stops = autoStop,
                .valueFormat = "{:.1f} dp",
                .step = 0.5f
            }).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.thumb_size", "Thumb Size")})) {
            if (guikit::HybridSlider(ui, st.overrideSliderThumbSize, st.sliderThumbSize, 10.0f, 24.0f, {
                .stops = autoStop,
                .valueFormat = "{:.0f} dp",
                .step = 1.0f
            }).changed) {
                dirty = true;
            }
        }
    }

    // 3. DIRECT SURFACE & SEMANTIC COLORS
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_tokens", "SURFACE & SEMANTIC TOKENS"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        dirty |= RenderColorOverrideRow(ui, ui.TrOr("demo.ctrl.background",   "Background"),   st.overrideBackground, st.backgroundColor, baseRef.palette.background);
        dirty |= RenderColorOverrideRow(ui, ui.TrOr("ts.insp.card_surface",   "Card Surface"), st.overrideSurface,    st.surfaceColor,    baseRef.palette.surface);
        dirty |= RenderColorOverrideRow(ui, ui.TrOr("demo.ctrl.border_color", "Border Color"), st.overrideBorder,     st.borderColor,     baseRef.palette.border);
        dirty |= RenderColorOverrideRow(ui, ui.TrOr("ts.insp.primary_text",   "Primary Text"), st.overrideText,       st.textColor,       baseRef.palette.textPrimary);
        guikit::Separator(ui);
        dirty |= RenderColorOverrideRow(ui, "Success", st.overrideSuccess, st.successColor, baseRef.GetSemanticAccent(guikit::UiVariant::Success));
        dirty |= RenderColorOverrideRow(ui, "Warning", st.overrideWarning, st.warningColor, baseRef.GetSemanticAccent(guikit::UiVariant::Warning));
        dirty |= RenderColorOverrideRow(ui, "Danger",  st.overrideDanger,  st.dangerColor,  baseRef.GetSemanticAccent(guikit::UiVariant::Danger));
        dirty |= RenderColorOverrideRow(ui, "Info",    st.overrideInfo,    st.infoColor,    baseRef.GetSemanticAccent(guikit::UiVariant::Info));
    }

    // 4. GEOMETRY & ELEVATION
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_geometry", "GEOMETRY & ELEVATION"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.tok.radius_scale", "Radius Scale")})) {
            if (guikit::Slider(ui, st.radiusScale, 0.0f, 2.0f, {.valueFormat = "{:.2f}x", .step = 0.05f}).changed) {
                dirty = true;
            }
        }
        if (auto rRow = guikit::Row(ui, {.gap = 4.0f, .equalWidths = true})) {
            if (guikit::Button(ui, {.text = ui.TrOr("ts.insp.sharp", "Sharp"), .variant = guikit::UiVariant::Secondary}).clicked) { st.radiusScale = 0.0f; dirty = true; }
            if (guikit::Button(ui, {.text = ui.TrOr("ts.insp.crisp", "Crisp"), .variant = guikit::UiVariant::Secondary}).clicked) { st.radiusScale = 0.5f; dirty = true; }
            if (guikit::Button(ui, {.text = ui.TrOr("ts.insp.std",   "Std"),   .variant = guikit::UiVariant::Secondary}).clicked) { st.radiusScale = 1.0f; dirty = true; }
            if (guikit::Button(ui, {.text = ui.TrOr("ts.insp.soft",  "Soft"),  .variant = guikit::UiVariant::Secondary}).clicked) { st.radiusScale = 1.6f; dirty = true; }
        }
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.win_corners", "Window Corners"),
            .description = ui.TrOr("ts.insp.win_corners_desc", "OS window frame rounding (Auto derives from radius)"),
            .layout = guikit::ElementLayout::Stacked
        })) {
            const keel::StaticArray<keel::StringRef, 4> cornerNames = {autoLabel, "Square", "Round", "Small"};
            if (guikit::Segmented(ui, st.windowCorners, cornerNames).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.tok.spacing_scale", "Spacing Scale")})) {
            if (guikit::Slider(ui, st.spacingScale, 0.70f, 1.40f, {.valueFormat = "{:.2f}x", .step = 0.05f}).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.font_scale", "Font Scale")})) {
            if (guikit::Slider(ui, st.fontScale, 0.85f, 1.35f, {.valueFormat = "{:.2f}x", .step = 0.05f}).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.line_height", "Line Height")})) {
            if (guikit::Slider(ui, st.lineHeightMultiplier, 1.10f, 1.75f, {.valueFormat = "{:.2f}", .step = 0.05f}).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.border_scale", "Border Width Scale")})) {
            if (guikit::Slider(ui, st.borderScale, 0.0f, 2.5f, {.valueFormat = "{:.1f}x", .step = 0.1f}).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.shadow_int", "Shadow Intensity"),
            .description = ui.TrOr("ts.insp.shadow_desc", "0.00x = Flat / No shadows")
        })) {
            if (guikit::Slider(ui, st.shadowIntensity, 0.0f, 1.6f, {.valueFormat = "{:.2f}x", .step = 0.05f}).changed) {
                dirty = true;
            }
        }
        keel::i32 shellIdx = (st.shellStyle == guikit::ShellStyle::Floating) ? 1 : 0;
        static constexpr keel::StaticArray<keel::StringRef, 2> kShellNames = {"Docked", "Floating"};
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.shell_chrome", "Shell Chrome")})) {
            if (guikit::Segmented(ui, shellIdx, kShellNames).changed) {
                st.shellStyle = (shellIdx == 1) ? guikit::ShellStyle::Floating : guikit::ShellStyle::Docked;
                dirty = true;
            }
        }
    }

    // 5. ACCESSIBILITY & MOTION
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_a11y", "ACCESSIBILITY & MOTION"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.focus_ring_w", "Focus Ring Width"),
            .description = ui.TrOr("ts.insp.focus_ring_desc", "Keyboard focus stroke in dp")
        })) {
            if (guikit::Slider(ui, st.focusRingWidth, 1.0f, 4.5f, {.valueFormat = "{:.1f} dp", .step = 0.5f}).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.disabled_op", "Disabled Opacity")})) {
            if (guikit::Slider(ui, st.disabledOpacity, 0.20f, 0.80f, {.valueFormat = "{:.2f}", .step = 0.05f}).changed) {
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.anim_scale", "Animation Scale"),
            .description = ui.TrOr("ts.insp.anim_desc", "0.00x enables Reduced Motion")
        })) {
            if (guikit::Slider(ui, st.animationScale, 0.0f, 2.0f, {.valueFormat = "{:.2f}x", .step = 0.1f}).changed) {
                dirty = true;
            }
        }
    }

    // 6. COLOR MORPHING (UiTheme::LerpColors)
    if (auto acc = guikit::Accordion(ui, {.label = ui.TrOr("ts.insp.acc_morph", "COLOR MORPHING (LERP)"), .defaultOpen = false, .size = guikit::UiSize::Sm})) {
        keel::usize targetIdx = keel::as<keel::usize>(st.lerpTarget);
        if (auto el = guikit::Element(ui, {.label = ui.TrOr("ts.insp.target_pal", "Target Palette B")})) {
            if (guikit::Select(ui, targetIdx, guikit::kThemePresetNames).changed) {
                st.lerpTarget = keel::from_underlying<guikit::ThemePreset>(targetIdx);
                dirty = true;
            }
        }
        if (auto el = guikit::Element(ui, {
            .label = ui.TrOr("ts.insp.color_blend", "Color Blend"),
            .description = ui.TrOr("ts.insp.color_blend_desc", "Blends palette colors only (preserves chrome & geometry)")
        })) {
            keel::f32 blendPct = st.lerpT * 100.0f;
            if (guikit::HybridSlider(ui, st.enableLerp, blendPct, 2.0f, 100.0f, {
                .valueFormat = "{:.0f}%",
                .step = 2.0f
            }).changed) {
                st.lerpT = st.enableLerp ? (blendPct * 0.01f) : 0.0f;
                dirty = true;
            }
        }
    }

    if (dirty) {
        ctx.RebuildPreviewTheme();
    }
}

void RenderThemeStudioStage(guikit::Context& ui, DemoContext& ctx) {
    auto& st = ctx.studio;
    const guikit::UiTheme& built = ctx.previewTheme;

    const keel::StringRef tabTokens     = ui.TrOr("ts.tab.tokens",     "Tokens");
    const keel::StringRef tabTypography = ui.TrOr("ts.tab.typography", "Typography");
    const keel::StringRef tabSurfaces   = ui.TrOr("ts.tab.surfaces",   "Surfaces");
    const keel::StringRef tabActions    = ui.TrOr("ts.tab.actions",    "Actions");
    const keel::StringRef tabFields     = ui.TrOr("ts.tab.fields",     "Fields");
    const keel::StringRef tabControls   = ui.TrOr("ts.tab.controls",   "Controls");
    const keel::StringRef tabDisplay    = ui.TrOr("ts.tab.display",    "Display");

    if (auto bg = guikit::Box(ui, {
            .width = guikit::SizeMode::Stretch,
            .height = guikit::SizeMode::Stretch,
            .background = guikit::StateColor{built.palette.background},
            .shell = true
        })) {
            // Live Application Chrome Preview (MenuBar + Toolbar under the active theme)
            guikit::ContextMenuOptions dropOpts{};
            dropOpts.size = guikit::UiSize::Sm;
            if (auto mb = guikit::MenuBar(ui, {.size = guikit::UiSize::Sm})) {
                if (auto file = mb.Menu(ui.TrOr("ts.menu.file", "File"), dropOpts)) {
                    if (file.Item(ui.TrOr("ts.menu.copy_json", "Copy Theme JSON"), {.icon = guikit::Icon::Copy()})) {
                        const keel::String json = st.BuildSpec().ToJson();
                        ui.SetClipboardText(json.as_ref());
                        guikit::ShowToast(ui, {
                            .message = ui.TrOr("ts.menu.copied_toast", "Copied ThemeSpec JSON to clipboard"),
                            .variant = guikit::UiVariant::Success
                        });
                    }
                    file.Separator();
                    if (file.Item(ui.TrOr("ts.menu.reset_defaults", "Reset to Defaults"), {.icon = guikit::Icon::Refresh(), .variant = guikit::UiVariant::Danger})) {
                        st.ResetToDefaults();
                        ctx.RebuildPreviewTheme();
                    }
                }

                if (auto themeMenu = mb.Menu(ui.TrOr("ts.menu.theme", "Theme"), dropOpts)) {
                    if (auto presetsSub = themeMenu.SubMenu(ui.TrOr("ts.menu.base_preset", "Base Preset"), {.icon = guikit::Icon::Eye()})) {
                        keel::i32 presetIdx = keel::as<keel::i32>(st.preset);
                        for (keel::usize pi = 0; pi < guikit::kThemePresetCount; ++pi) {
                            const auto p = keel::from_underlying<guikit::ThemePreset>(pi);
                            if (presetsSub.Radio(guikit::ThemePresetName(p), presetIdx, keel::as<keel::i32>(pi))) {
                                ctx.SelectPreviewPreset(p);
                            }
                        }
                    }
                    themeMenu.Separator();
                    if (themeMenu.Item(ui.TrOr("ts.menu.randomize", "Harmonic Randomize"), {.icon = guikit::Icon::Flash()})) {
                        st.RandomizeHarmonic();
                        ctx.RebuildPreviewTheme();
                    }
                    if (themeMenu.Checkbox(ui.TrOr("ts.menu.color_morph", "Color Morph (LerpColors)"), st.enableLerp, {.keepOpen = true})) {
                        ctx.RebuildPreviewTheme();
                    }
                }

                if (auto surfMenu = mb.Menu(ui.TrOr("ts.menu.chrome", "Chrome"), dropOpts)) {
                    surfMenu.Section(ui.TrOr("ts.menu.sec_chrome", "CHROME STYLE"));
                    keel::i32 chrIdx = keel::as<keel::i32>(st.chrome);
                    for (keel::i32 ci = 0; ci < keel::as<keel::i32>(guikit::kChromeStyleCount); ++ci) {
                        const auto cs = keel::from_underlying<guikit::ChromeStyle>(ci);
                        if (surfMenu.Radio(guikit::ChromeStyleName(cs), chrIdx, ci)) {
                            ctx.SelectPreviewChrome(cs);
                        }
                    }
                    surfMenu.Separator();
                    surfMenu.Section(ui.TrOr("ts.menu.sec_fill", "FILL STYLE"));
                    keel::i32 fIdx = keel::as<keel::i32>(st.fillStyle);
                    for (keel::i32 fi = 0; fi < keel::as<keel::i32>(guikit::kFillStyleCount); ++fi) {
                        const auto fs = keel::from_underlying<guikit::FillStyle>(fi);
                        if (surfMenu.Radio(guikit::FillStyleName(fs), fIdx, fi)) {
                            ctx.SelectPreviewFillStyle(fs);
                        }
                    }
                    surfMenu.Separator();
                    surfMenu.Section(ui.TrOr("ts.menu.sec_shell", "SHELL STYLE"));
                    keel::i32 shellIdx = (st.shellStyle == guikit::ShellStyle::Floating) ? 1 : 0;
                    if (surfMenu.Radio("Docked", shellIdx, 0)) {
                        st.shellStyle = guikit::ShellStyle::Docked;
                        ctx.RebuildPreviewTheme();
                    }
                    if (surfMenu.Radio("Floating", shellIdx, 1)) {
                        st.shellStyle = guikit::ShellStyle::Floating;
                        ctx.RebuildPreviewTheme();
                    }
                }

                if (auto viewMenu = mb.Menu(ui.TrOr("ts.menu.view", "View"), dropOpts)) {
                    viewMenu.Section(ui.TrOr("ts.menu.sec_stage_tab", "STAGE TAB"));
                    keel::i32 tabIdx = keel::as<keel::i32>(st.activeStageTab);
                    if (viewMenu.Radio(tabTokens,     tabIdx, 0)) { st.activeStageTab = 0u; ui.InvalidateAll(); }
                    if (viewMenu.Radio(tabTypography, tabIdx, 1)) { st.activeStageTab = 1u; ui.InvalidateAll(); }
                    if (viewMenu.Radio(tabSurfaces,   tabIdx, 2)) { st.activeStageTab = 2u; ui.InvalidateAll(); }
                    if (viewMenu.Radio(tabActions,    tabIdx, 3)) { st.activeStageTab = 3u; ui.InvalidateAll(); }
                    if (viewMenu.Radio(tabFields,     tabIdx, 4)) { st.activeStageTab = 4u; ui.InvalidateAll(); }
                    if (viewMenu.Radio(tabControls,   tabIdx, 5)) { st.activeStageTab = 5u; ui.InvalidateAll(); }
                    if (viewMenu.Radio(tabDisplay,    tabIdx, 6)) { st.activeStageTab = 6u; ui.InvalidateAll(); }
                }
            }

            if (auto tb = guikit::Toolbar(ui, {.size = guikit::UiSize::Sm})) {
                if (tb.Action({
                    .text = ui.TrOr("ts.tb.randomize", "Randomize"),
                    .icon = guikit::Icon::Refresh(),
                    .tooltip = ui.TrOr("ts.tb.randomize_tip", "Generate a harmonic color scheme"),
                    .style = guikit::ButtonStyle::Solid,
                    .variant = guikit::UiVariant::Primary
                }).clicked) {
                    st.RandomizeHarmonic();
                    ctx.RebuildPreviewTheme();
                }
                if (tb.Action({
                    .text = ui.TrOr("ts.tb.reset", "Reset"),
                    .icon = guikit::Icon::Close(),
                    .tooltip = ui.TrOr("ts.tb.reset_tip", "Reset all theme studio overrides"),
                    .style = guikit::ButtonStyle::Default,
                    .variant = guikit::UiVariant::Secondary
                }).clicked) {
                    st.ResetToDefaults();
                    ctx.RebuildPreviewTheme();
                }

                tb.Separator();

                bool isFloating = (st.shellStyle == guikit::ShellStyle::Floating);
                if (tb.Toggle(isFloating, {
                    .text = "Floating",
                    .tooltip = ui.TrOr("ts.tb.floating_tip", "Toggle Docked vs Floating shell panels"),
                    .variant = guikit::UiVariant::Info
                }).changed) {
                    st.shellStyle = isFloating ? guikit::ShellStyle::Floating : guikit::ShellStyle::Docked;
                    ctx.RebuildPreviewTheme();
                }
                if (tb.Toggle(st.enableLerp, {
                    .text = ui.TrOr("ts.tb.morph", "Morph"),
                    .icon = guikit::Icon::Flash(),
                    .tooltip = ui.TrOr("ts.tb.morph_tip", "Toggle UiTheme::LerpColors color morphing"),
                    .variant = guikit::UiVariant::Warning
                }).changed) {
                    ctx.RebuildPreviewTheme();
                }
            }

            if (auto workspace = guikit::Box(ui, {
                .gap = 0.0f,
                .width = guikit::SizeMode::Stretch,
                .height = guikit::SizeMode::Stretch,
                .background = guikit::StateColor{built.palette.background},
                .clipChildren = true,
                .confinePopups = true
            })) {
                // Pinned taxonomy TabBar at top of workspace
                const keel::StaticArray<guikit::TabItem, 7> stageTabs = {{
                    {.text = tabTokens},
                    {.text = tabTypography},
                    {.text = tabSurfaces},
                    {.text = tabActions},
                    {.text = tabFields},
                    {.text = tabControls},
                    {.text = tabDisplay}
                }};
                if (st.activeStageTab >= stageTabs.size()) {
                    st.activeStageTab = 0u;
                }
                if (auto tabStrip = guikit::Row(ui, {
                    .padding = guikit::Padding(14.0f, 8.0f, 14.0f, 0.0f),
                    .align = guikit::Align::Center,
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::TabBar(ui, st.activeStageTab, stageTabs);
                }

                if (auto scroll = guikit::ScrollArea(ui, {
                    .width = guikit::SizeMode::Stretch,
                    .height = guikit::SizeMode::Stretch
                })) {
                    if (auto root = guikit::Column(ui, {
                        .gap = 12.0f,
                        .padding = guikit::Padding::All(16.0f),
                        .width = guikit::SizeMode::Stretch
                    })) {
                        switch (st.activeStageTab) {
                            case 0u: RenderTokensTab(ui, built); break;
                            case 1u: RenderTypographyTab(ui, built); break;
                            case 2u: RenderSurfacesTab(ui, built, st); break;
                            case 3u: RenderActionsTab(ui, st); break;
                            case 4u: RenderFieldsTab(ui, st); break;
                            case 5u: RenderControlsTab(ui, st); break;
                            case 6u: RenderDisplayTab(ui, st); break;
                            default: RenderTokensTab(ui, built); break;
                        }
                    }
                }
            }

            if (auto sb = guikit::StatusBar(ui, {.size = guikit::UiSize::Sm})) {
                const keel::StringRef presetLabel = (st.enableLerp && st.lerpT > 0.001f)
                    ? ui.Format("{} <-> {} ({:.0f}%)",
                        guikit::ThemePresetName(st.preset),
                        guikit::ThemePresetName(st.lerpTarget),
                        st.lerpT * 100.0f)
                    : guikit::ThemePresetName(built.preset);
                sb.Segment({
                    .text = presetLabel,
                    .dotColor = built.palette.accent,
                    .color = guikit::StateColor::Primary()
                });
                sb.Separator();
                sb.Segment({.text = guikit::ChromeStyleName(built.chromeStyle)});
                sb.Separator();
                sb.Segment({.text = guikit::FillStyleName(built.fillStyle)});
                if (built.typeface == guikit::UiTypeface::Monospace) {
                    sb.Separator();
                    sb.Segment({.text = "Monospace"});
                }
                sb.Separator();
                sb.Segment({
                    .text = (built.shellStyle == guikit::ShellStyle::Floating)
                        ? ui.TrOr("ts.sb.floating_shell", "Floating Shell")
                        : ui.TrOr("ts.sb.docked_shell",   "Docked Shell")
                });
                sb.Spacer();
                const keel::f32 txtBgRatio = guikit::Color::ContrastRatio(built.palette.textPrimary, built.palette.background);
                sb.Segment({
                    .text = ui.TrOr("ts.sb.contrast", "Contrast {0}:1", ui.Format("{:.1f}", txtBgRatio)),
                    .color = (txtBgRatio >= 7.0f) ? guikit::StateColor::Success() : guikit::StateColor::Warning()
                });
            }
        }
}

keel::String GenerateThemeStudioCode(const DemoContext& ctx) {
    const auto& st = ctx.studio;
    const guikit::ThemeSpec spec = st.BuildSpec();

    keel::String out;
    keel::format_into(out,
        "guikit::ThemeSpec spec{{\n"
        "    .base = guikit::ThemePreset::{}",
        PresetEnumIdentifier(spec.base)
    );
    if (spec.mode.has_value()) {
        keel::format_into(out, ",\n    .mode = guikit::ThemeMode::{}",
            (*spec.mode == guikit::ThemeMode::Light) ? "Light" : "Dark");
    }
    const guikit::UiTheme presetDefault = guikit::UiTheme::FromPreset(spec.base);
    if (spec.chrome.has_value() && *spec.chrome != presetDefault.chromeStyle) {
        keel::format_into(out, ",\n    .chrome = guikit::ChromeStyle::{}",
            ChromeStyleEnumIdentifier(*spec.chrome));
    }
    if (spec.fillStyle.has_value() && *spec.fillStyle != presetDefault.fillStyle) {
        keel::format_into(out, ",\n    .fillStyle = guikit::FillStyle::{}",
            FillStyleEnumIdentifier(*spec.fillStyle));
    }
    if (spec.typeface.has_value()) {
        keel::format_into(out, ",\n    .typeface = guikit::UiTypeface::{}",
            (*spec.typeface == guikit::UiTypeface::Monospace) ? "Monospace" : "Proportional");
    }
    if (spec.syntaxPreset != guikit::SyntaxPreset::Auto) {
        keel::format_into(out, ",\n    .syntaxPreset = guikit::SyntaxPreset::{}",
            SyntaxPresetEnumIdentifier(spec.syntaxPreset));
    }
    if (spec.scrollbarChrome.has_value()) {
        keel::format_into(out, ",\n    .scrollbarChrome = guikit::ScrollbarChromeStyle::{}",
            ScrollbarChromeEnumIdentifier(*spec.scrollbarChrome));
    }
    if (spec.scrollbarWidth.has_value()) {
        keel::format_into(out, ",\n    .scrollbarWidth = {:.1f}f", *spec.scrollbarWidth);
    }
    if (spec.sliderThumb.has_value()) {
        keel::format_into(out, ",\n    .sliderThumb = guikit::SliderThumbShape::{}",
            SliderThumbEnumIdentifier(*spec.sliderThumb));
    }
    if (spec.sliderTrackStyle.has_value()) {
        keel::format_into(out, ",\n    .sliderTrackStyle = guikit::SliderTrackStyle::{}",
            (*spec.sliderTrackStyle == guikit::SliderTrackStyle::NeutralGroove) ? "NeutralGroove" : "Filled");
    }
    if (spec.sliderTickStyle.has_value()) {
        const keel::StringRef tickId = (*spec.sliderTickStyle == guikit::SliderTickStyle::Line)
            ? "Line"
            : ((*spec.sliderTickStyle == guikit::SliderTickStyle::Notch) ? "Notch" : "Dot");
        keel::format_into(out, ",\n    .sliderTickStyle = guikit::SliderTickStyle::{}", tickId);
    }
    if (spec.sliderTrackCaps.has_value()) {
        keel::format_into(out, ",\n    .sliderTrackCaps = guikit::SliderTrackCaps::{}",
            (*spec.sliderTrackCaps == guikit::SliderTrackCaps::Square) ? "Square" : "Round");
    }
    if (spec.sliderTrackHeight.has_value()) {
        keel::format_into(out, ",\n    .sliderTrackHeight = {:.1f}f", *spec.sliderTrackHeight);
    }
    if (spec.sliderThumbSize.has_value()) {
        keel::format_into(out, ",\n    .sliderThumbSize = {:.1f}f", *spec.sliderThumbSize);
    }
    if (spec.accent.has_value())      keel::format_into(out, ",\n    .accent = guikit::Color::Hex({})", FormatHexLiteral(*spec.accent));
    if (spec.neutral.has_value())     keel::format_into(out, ",\n    .neutral = guikit::Color::Hex({})", FormatHexLiteral(*spec.neutral));
    if (spec.background.has_value())  keel::format_into(out, ",\n    .background = guikit::Color::Hex({})", FormatHexLiteral(*spec.background));
    if (spec.surface.has_value())     keel::format_into(out, ",\n    .surface = guikit::Color::Hex({})", FormatHexLiteral(*spec.surface));
    if (spec.border.has_value())      keel::format_into(out, ",\n    .border = guikit::Color::Hex({})", FormatHexLiteral(*spec.border));
    if (spec.textPrimary.has_value()) keel::format_into(out, ",\n    .textPrimary = guikit::Color::Hex({})", FormatHexLiteral(*spec.textPrimary));
    if (keel::abs(spec.surfaceContrast - 1.0f) > 0.005f) keel::format_into(out, ",\n    .surfaceContrast = {:.2f}f", spec.surfaceContrast);
    if (keel::abs(spec.radiusScale - 1.0f) > 0.005f)     keel::format_into(out, ",\n    .radiusScale = {:.2f}f", spec.radiusScale);
    if (keel::abs(spec.spacingScale - 1.0f) > 0.005f)    keel::format_into(out, ",\n    .spacingScale = {:.2f}f", spec.spacingScale);
    if (keel::abs(spec.fontScale - 1.0f) > 0.005f)       keel::format_into(out, ",\n    .fontScale = {:.2f}f", spec.fontScale);
    if (keel::abs(spec.lineHeightMultiplier - guikit::kDefaultLineHeightMultiplier) > 0.005f) {
        keel::format_into(out, ",\n    .lineHeightMultiplier = {:.2f}f", spec.lineHeightMultiplier);
    }
    if (keel::abs(spec.borderScale - 1.0f) > 0.005f)     keel::format_into(out, ",\n    .borderScale = {:.2f}f", spec.borderScale);
    if (keel::abs(spec.shadowIntensity - 1.0f) > 0.005f) keel::format_into(out, ",\n    .shadowIntensity = {:.2f}f", spec.shadowIntensity);
    if (keel::abs(spec.focusRingWidth - 2.0f) > 0.05f)   keel::format_into(out, ",\n    .focusRingWidth = {:.1f}f", spec.focusRingWidth);
    if (keel::abs(spec.disabledOpacity - 0.50f) > 0.005f) keel::format_into(out, ",\n    .disabledOpacity = {:.2f}f", spec.disabledOpacity);
    if (keel::abs(spec.animationScale - 1.0f) > 0.005f)  keel::format_into(out, ",\n    .animationScale = {:.2f}f", spec.animationScale);
    if (spec.shellStyle == guikit::ShellStyle::Floating) out.append(",\n    .shellStyle = guikit::ShellStyle::Floating");
    if (spec.success.has_value()) keel::format_into(out, ",\n    .success = guikit::Color::Hex({})", FormatHexLiteral(*spec.success));
    if (spec.warning.has_value()) keel::format_into(out, ",\n    .warning = guikit::Color::Hex({})", FormatHexLiteral(*spec.warning));
    if (spec.danger.has_value())  keel::format_into(out, ",\n    .danger = guikit::Color::Hex({})", FormatHexLiteral(*spec.danger));
    if (spec.info.has_value())    keel::format_into(out, ",\n    .info = guikit::Color::Hex({})", FormatHexLiteral(*spec.info));

    out.append("\n};\nconst guikit::UiTheme theme = guikit::UiTheme::Build(spec);\n");
    if (st.enableLerp && st.lerpT > 0.001f) {
        keel::format_into(out,
            "const guikit::UiTheme morphed = guikit::UiTheme::LerpColors(\n"
            "    theme,\n"
            "    guikit::UiTheme::FromPreset(guikit::ThemePreset::{}),\n"
            "    {:.2f}f\n"
            ");\n",
            PresetEnumIdentifier(st.lerpTarget),
            st.lerpT
        );
    }
    out.append(
        "\n// Apply to MainWindow or scope locally with zero heap allocations:\n"
        "// SetShellTheme(theme);\n"
        "if (auto zone = ui.Zone({.theme = theme})) {\n"
        "    // All widgets inside inherit the custom design system\n"
        "}\n"
    );
    return out;
}

} // namespace guikit::demo
