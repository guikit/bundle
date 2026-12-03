#include "../demo_context.hpp"

namespace guikit::demo {

namespace {

// ============================================================================
// Static Shell + Showcase Catalogs (EN / RU / DE / FR)
// ============================================================================

static constexpr guikit::TranslationEntry kDemoEn[] = {
    // Demo Shell Chrome
    {"demo.toolbar.code",            "Code"},
    {"demo.toolbar.code_open_tip",   "Generated C++20 Code Panel: Expanded (Click to Collapse)"},
    {"demo.toolbar.code_closed_tip", "Generated C++20 Code Panel: Collapsed (Click to Expand)"},
    {"demo.toolbar.lang_tooltip",    "UI Language & Regional Locale (EN / RU / DE / FR)"},
    {"demo.nav.theme_studio",        "Theme Studio"},
    {"demo.nav.localization",        "Localization"},
    {"i18n.window_title",            "Localization — Locale, Catalogs, CLDR Plurals & Regional Formats"},
    {"demo.section.layout",          "LAYOUT"},
    {"demo.section.surfaces",        "SURFACES"},
    {"demo.section.overlays",        "OVERLAYS"},
    {"demo.section.actions",         "ACTIONS"},
    {"demo.section.fields",          "FIELDS"},
    {"demo.section.controls",        "CONTROLS"},
    {"demo.section.display",         "DISPLAY"},
    {"demo.section.views",           "VIEWS"},
    {"demo.section.modules",         "MODULES"},
    {"demo.inspector.title",         "INSPECTOR"},
    {"demo.inspector.layout",        "LAYOUT"},
    {"demo.inspector.style",         "STYLE"},
    {"demo.inspector.specific",      "SPECIFIC"},
    {"demo.code.header",             "GENERATED C++20 CODE"},
    {"demo.code.close_tip",          "Close Code Panel"},
    {"demo.status.cpp_code",         "C++ Code"},
    {"demo.preview.window",          "Window"},
    {"demo.preview.tablet_l",        "Tablet (Landscape)"},
    {"demo.preview.tablet_p",        "Tablet (Portrait)"},
    {"demo.preview.phone_p",         "Phone (Portrait)"},
    {"demo.preview.phone_l",         "Phone (Landscape)"},
    {"demo.preview.full",            "Full"},
    {"demo.tip.zoom",                "Preview Zoom / Scale (Fit, Real 1:1 physical mm, or Ctrl + MouseWheel)"},
    {"demo.tip.preset",              "Preview Theme Palette Preset (synced with Theme Studio)"},
    {"demo.tip.chrome",              "Preview Structural Chrome Style (synced with Theme Studio)"},
    {"demo.tip.fill",                "Preview Control Fill Style (synced with Theme Studio)"},
    {"demo.tip.shell",               "Preview Shell Frame (Docked vs Floating, synced with Theme Studio)"},
    {"demo.tip.form_factor",         "Preview Viewport Form Factor & Orientation"},
    {"demo.status.cpp_code_tip",     "Toggle BottomPanel C++20 Code Generator"},

    // Shared Inspector Labels
    {"demo.ctrl.demo_variant",       "Demo Variant"},
    {"demo.ctrl.element",            "Element"},
    {"demo.ctrl.size",               "Size"},
    {"demo.ctrl.disabled",           "Disabled"},
    {"demo.ctrl.color",              "Color"},
    {"demo.ctrl.semantic_variant",   "Semantic Variant"},
    {"demo.ctrl.desc_color",         "Description Color"},
    {"demo.ctrl.custom_diameter",    "Custom Diameter"},
    {"demo.ctrl.diameter_dp",        "Diameter (dp)"},
    {"demo.ctrl.width",              "Width"},
    {"demo.ctrl.width_dp",           "Width (dp)"},
    {"demo.ctrl.height",             "Height"},
    {"demo.ctrl.height_dp",          "Height (dp)"},
    {"demo.ctrl.alignment",          "Alignment"},
    {"demo.ctrl.field_style",        "Field Style"},
    {"demo.ctrl.field_status",       "Field Status"},
    {"demo.ctrl.background",         "Background"},
    {"demo.ctrl.bg_tint",            "Background Tint"},
    {"demo.ctrl.bg_opacity",         "Background Opacity"},
    {"demo.ctrl.border_width",       "Border Width"},
    {"demo.ctrl.border_color",       "Border Color"},
    {"demo.ctrl.corner_radius",      "Corner Radius"},
    {"demo.ctrl.preview_dark",       "Preview Dark Mode"},
    {"demo.ctrl.preview_dark_desc",  "Switch preview between Dark and Light palette"},
    {"demo.ctrl.layout_density",     "Layout Density"},
    {"demo.ctrl.h_gap",              "Horizontal Gap (Columns)"},
    {"demo.ctrl.v_gap",              "Vertical Gap (Rows)"},
    {"demo.ctrl.card_radius",        "Card Corner Radius"},
    {"demo.ctrl.card_padding",       "Card Padding"},
    {"demo.ctrl.card_border_w",      "Card Border Width"},

    // Localization Studio Inspector & Badges
    {"i18n.insp.active_locale",      "Active UI Locale"},
    {"i18n.insp.active_locale_desc", "Switches shell & stage language, plurals, and regional formats"},
    {"i18n.insp.detect_os",          "Detect OS Locale"},
    {"i18n.insp.plural_count",       "Plural Item Count (n)"},
    {"i18n.insp.arg_file",           "Argument {0} (File)"},
    {"i18n.insp.arg_folder",         "Argument {1} (Folder)"},
    {"i18n.insp.sample_number",      "Sample Number"},
    {"i18n.insp.fraction_digits",    "Fraction Digits"},
    {"i18n.insp.dec_sep",            "Decimal Separator"},
    {"i18n.insp.group_sep",          "Thousands Grouping"},
    {"i18n.insp.dp_mode",            "DatePicker Mode"},
    {"i18n.insp.date_order",         "Date Order"},
    {"i18n.insp.date_sep",           "Date Separator"},
    {"i18n.insp.clock_fmt",          "Clock Format"},
    {"i18n.insp.first_weekday",      "First Weekday"},
    {"i18n.insp.show_seconds",       "Show Seconds"},
    {"i18n.opt.auto",                "Auto"},
    {"i18n.opt.none",                "None"},
    {"i18n.opt.dot",                 "Dot '.'"},
    {"i18n.opt.comma",               "Comma ','"},
    {"i18n.opt.grp_auto",            "Locale Default"},
    {"i18n.opt.grp_none",            "None"},
    {"i18n.opt.grp_space",           "Space ' ' (12 345)"},
    {"i18n.opt.grp_comma",           "Comma ',' (12,345)"},
    {"i18n.opt.grp_dot",             "Dot '.' (12.345)"},
    {"i18n.opt.grp_apos",            "Apostrophe ''' (12'345)"},
    {"i18n.opt.mode_date",           "Date"},
    {"i18n.opt.mode_datetime",       "Date & Time"},
    {"i18n.opt.mode_time",           "Time"},
    {"i18n.opt.mon",                 "Mon"},
    {"i18n.opt.sun",                 "Sun"},
    {"i18n.badge.dec",               "Dec '{}'"},
    {"i18n.badge.mon_first",         "Mon First"},
    {"i18n.badge.sun_first",         "Sun First"},
    {"i18n.reg.telemetry_title",     "ENERGY TELEMETRY"},

    // Localization Studio Screen
    {"i18n.tab.catalogs",            "Catalogs & Plurals"},
    {"i18n.tab.regional",            "Regional Formats & Widgets"},
    {"i18n.tab.zones",               "Multi-Locale Zones"},
    {"i18n.tab.json",                "Live JSON Hot-Reload"},

    {"i18n.positional.heading",      "Positional Argument Reordering ({0}, {1})"},
    {"i18n.positional.desc",         "Different grammars reverse subject/object order without touching C++ call sites."},
    {"i18n.copy_summary",            "Copied '{0}' into folder '{1}'."},
    {"i18n.export_summary",          "Exported {0} ({1})"},

    {"i18n.plural.heading",          "CLDR Cardinal Plural Rules (ui.TrPlural)"},
    {"i18n.plural.desc",             "Zero-dependency constexpr rules map any integer count to Zero / One / Two / Few / Many / Other."},
    {"i18n.plural.active_cat",       "Active CLDR Category:"},

    {"i18n.ctx.heading",             "Context Disambiguation (ui.TrCtx)"},
    {"i18n.ctx.desc",                "Identical English source words ('Open', 'Pin') map to distinct grammatical forms by context."},
    {"i18n.ctx.menu_action",         "File Menu Action:"},
    {"i18n.ctx.port_state",          "Socket Status Badge:"},
    {"i18n.ctx.ui_verb",             "Toolbar Verb:"},
    {"i18n.ctx.gpio_noun",           "Hardware Connector:"},
    {"Open",                         "Open File",  "menu"},
    {"Open",                         "Open",       "status"},
    {"Pin",                          "Pin Tab",    "action"},
    {"Pin",                          "GPIO Pin 4", "hardware"},

    {"i18n.reg.numbers_heading",     "Regional Number Formatting & SpinBox Input"},
    {"i18n.reg.numbers_desc",        "SpinBox accepts both '.' and ',' from any keyboard layout while formatting with Locale::number."},
    {"i18n.reg.formatted_readout",   "Formatted Readout (ui.FormatNumber):"},
    {"i18n.reg.dates_heading",       "Regional Calendar & Clock (DatePicker)"},
    {"i18n.reg.dates_desc",          "DateOrder (MDY / DMY / YMD), separator, first weekday (Sun / Mon), and month names adapt automatically."},
    {"i18n.reg.strings_heading",     "Built-in Widget UiStrings (Select, TagInput, Pagination)"},

    {"i18n.zone.heading",            "Scoped Subtree Locales (ui.Zone({.locale = ...}))"},
    {"i18n.zone.desc",               "Four live interactive locales rendered simultaneously in a single frame with zero global state."},
    {"i18n.zone.card_sub",           "Subtree Zone"},

    {"i18n.json.heading",            "Runtime UTF-8 JSON Catalog Hot-Reload"},
    {"i18n.json.desc",               "Edit nested keys, \"context|key\" disambiguation, and CLDR plural objects below and click Apply."},
    {"i18n.json.apply",              "Apply JSON"},
    {"i18n.json.reset",              "Reset Default JSON"},
    {"i18n.json.valid",              "JSON Valid"},
    {"i18n.json.invalid",            "JSON Syntax Error"},
    {"i18n.json.live_preview",       "Live Resolved Output from Runtime Catalog"}
};

static constexpr guikit::PluralEntry kDemoPluralsEn[] = {
    {"i18n.files_selected", {.one = "{0} file selected in '{1}'", .other = "{0} files selected in '{1}'"}},
    {"i18n.unread_alerts",  {.zero = "No unread alerts", .one = "{0} unread alert", .other = "{0} unread alerts"}}
};

static constexpr guikit::TranslationEntry kDemoRu[] = {
    // Demo Shell Chrome
    {"demo.toolbar.code",            "Код"},
    {"demo.toolbar.code_open_tip",   "Панель сгенерированного кода C++20: развёрнута (клик — скрыть)"},
    {"demo.toolbar.code_closed_tip", "Панель сгенерированного кода C++20: скрыта (клик — показать)"},
    {"demo.toolbar.lang_tooltip",    "Язык интерфейса и региональная локаль (EN / RU / DE / FR)"},
    {"demo.nav.theme_studio",        "Студия тем"},
    {"demo.nav.localization",        "Локализация"},
    {"i18n.window_title",            "Локализация — Локаль, каталоги, правила CLDR и региональные форматы"},
    {"demo.section.layout",          "КОМПОНОВКА"},
    {"demo.section.surfaces",        "ПОВЕРХНОСТИ"},
    {"demo.section.overlays",        "ОВЕРЛЕИ"},
    {"demo.section.actions",         "ДЕЙСТВИЯ"},
    {"demo.section.fields",          "ПОЛЯ ВВОДА"},
    {"demo.section.controls",        "РЕГУЛЯТОРЫ"},
    {"demo.section.display",         "ИНДИКАЦИЯ"},
    {"demo.section.views",           "ПРЕДСТАВЛЕНИЯ"},
    {"demo.section.modules",         "МОДУЛИ"},
    {"demo.inspector.title",         "ИНСПЕКТОР"},
    {"demo.inspector.layout",        "РАЗМЕРЫ"},
    {"demo.inspector.style",         "СТИЛЬ"},
    {"demo.inspector.specific",      "ПАРАМЕТРЫ"},
    {"demo.code.header",             "СГЕНЕРИРОВАННЫЙ КОД C++20"},
    {"demo.code.close_tip",          "Закрыть панель кода"},
    {"demo.status.cpp_code",         "Код C++"},
    {"demo.preview.window",          "Окно"},
    {"demo.preview.tablet_l",        "Планшет (альбом)"},
    {"demo.preview.tablet_p",        "Планшет (портрет)"},
    {"demo.preview.phone_p",         "Смартфон (портрет)"},
    {"demo.preview.phone_l",         "Смартфон (альбом)"},
    {"demo.preview.full",            "Полный кадр"},
    {"demo.tip.zoom",                "Масштаб превью (Вписать, Реальный 1:1 в мм или Ctrl + колесо мыши)"},
    {"demo.tip.preset",              "Пресет палитры превью (синхронизирован со Студией тем)"},
    {"demo.tip.chrome",              "Структурный хром превью (синхронизирован со Студией тем)"},
    {"demo.tip.fill",                "Стиль заливки контролов (синхронизирован со Студией тем)"},
    {"demo.tip.shell",               "Каркас оболочки превью (Docked / Floating, синхронизирован со Студией тем)"},
    {"demo.tip.form_factor",         "Форм-фактор и ориентация экрана превью"},
    {"demo.status.cpp_code_tip",     "Показать или скрыть нижнюю панель генератора кода C++20"},

    // Shared Inspector Labels
    {"demo.ctrl.demo_variant",       "Вариант демо"},
    {"demo.ctrl.element",            "Обёртка Element"},
    {"demo.ctrl.size",               "Размер"},
    {"demo.ctrl.disabled",           "Отключён (Disabled)"},
    {"demo.ctrl.color",              "Цвет"},
    {"demo.ctrl.semantic_variant",   "Семантический вариант"},
    {"demo.ctrl.desc_color",         "Цвет описания"},
    {"demo.ctrl.custom_diameter",    "Свой диаметр"},
    {"demo.ctrl.diameter_dp",        "Диаметр (dp)"},
    {"demo.ctrl.width",              "Ширина"},
    {"demo.ctrl.width_dp",           "Ширина (dp)"},
    {"demo.ctrl.height",             "Высота"},
    {"demo.ctrl.height_dp",          "Высота (dp)"},
    {"demo.ctrl.alignment",          "Выравнивание"},
    {"demo.ctrl.field_style",        "Стиль поля"},
    {"demo.ctrl.field_status",       "Статус поля"},
    {"demo.ctrl.background",         "Фон"},
    {"demo.ctrl.bg_tint",            "Оттенок фона"},
    {"demo.ctrl.bg_opacity",         "Непрозрачность фона"},
    {"demo.ctrl.border_width",       "Толщина рамки"},
    {"demo.ctrl.border_color",       "Цвет рамки"},
    {"demo.ctrl.corner_radius",      "Скругление углов"},
    {"demo.ctrl.preview_dark",       "Тёмная тема превью"},
    {"demo.ctrl.preview_dark_desc",  "Переключить превью между тёмной и светлой палитрой"},
    {"demo.ctrl.layout_density",     "Плотность компоновки"},
    {"demo.ctrl.h_gap",              "Горизонтальный отступ"},
    {"demo.ctrl.v_gap",              "Вертикальный отступ"},
    {"demo.ctrl.card_radius",        "Скругление карточек"},
    {"demo.ctrl.card_padding",       "Внутренний отступ карточек"},
    {"demo.ctrl.card_border_w",      "Толщина рамки карточек"},

    // Localization Studio Inspector & Badges
    {"i18n.insp.active_locale",      "Активная локаль UI"},
    {"i18n.insp.active_locale_desc", "Переключает язык оболочки, плюрализацию и региональные форматы"},
    {"i18n.insp.detect_os",          "Определить локаль ОС"},
    {"i18n.insp.plural_count",       "Количество элементов (n)"},
    {"i18n.insp.arg_file",           "Аргумент {0} (Файл)"},
    {"i18n.insp.arg_folder",         "Аргумент {1} (Папка)"},
    {"i18n.insp.sample_number",      "Тестовое число"},
    {"i18n.insp.fraction_digits",    "Знаков после запятой"},
    {"i18n.insp.dec_sep",            "Десятичный разделитель"},
    {"i18n.insp.group_sep",          "Разделитель разрядов"},
    {"i18n.insp.dp_mode",            "Режим календаря"},
    {"i18n.insp.date_order",         "Порядок даты"},
    {"i18n.insp.date_sep",           "Разделитель даты"},
    {"i18n.insp.clock_fmt",          "Формат времени"},
    {"i18n.insp.first_weekday",      "Первый день недели"},
    {"i18n.insp.show_seconds",       "Показывать секунды"},
    {"i18n.opt.auto",                "Авто"},
    {"i18n.opt.none",                "Нет"},
    {"i18n.opt.dot",                 "Точка '.'"},
    {"i18n.opt.comma",               "Запятая ','"},
    {"i18n.opt.grp_auto",            "По локали"},
    {"i18n.opt.grp_none",            "Без разделителя"},
    {"i18n.opt.grp_space",           "Пробел ' ' (12 345)"},
    {"i18n.opt.grp_comma",           "Запятая ',' (12,345)"},
    {"i18n.opt.grp_dot",             "Точка '.' (12.345)"},
    {"i18n.opt.grp_apos",            "Апостроф ''' (12'345)"},
    {"i18n.opt.mode_date",           "Дата"},
    {"i18n.opt.mode_datetime",       "Дата и время"},
    {"i18n.opt.mode_time",           "Время"},
    {"i18n.opt.mon",                 "Пн"},
    {"i18n.opt.sun",                 "Вс"},
    {"i18n.badge.dec",               "Дробь '{}'"},
    {"i18n.badge.mon_first",         "С понедельника"},
    {"i18n.badge.sun_first",         "С воскресенья"},
    {"i18n.reg.telemetry_title",     "РАСХОД ЭНЕРГИИ"},

    // Localization Studio Screen
    {"i18n.tab.catalogs",            "Каталоги и плюрализация"},
    {"i18n.tab.regional",            "Региональные форматы"},
    {"i18n.tab.zones",               "Мульти-локальные зоны"},
    {"i18n.tab.json",                "Живой JSON-каталог"},

    {"i18n.positional.heading",      "Позиционная перестановка аргументов ({0}, {1})"},
    {"i18n.positional.desc",         "Перевод меняет порядок слов без изменения C++-вызова и без рисков printf."},
    {"i18n.copy_summary",            "В папку «{1}» скопирован файл «{0}»."},
    {"i18n.export_summary",          "Экспортировано: {0} ({1})"},

    {"i18n.plural.heading",          "Правила множественного числа CLDR (ui.TrPlural)"},
    {"i18n.plural.desc",             "Восточнославянская формула выбирает One (1, 21), Few (2..4, 22..24) или Many (0, 5..20, 25)."},
    {"i18n.plural.active_cat",       "Активная категория CLDR:"},

    {"i18n.ctx.heading",             "Разрешение омонимов по контексту (ui.TrCtx)"},
    {"i18n.ctx.desc",                "Одинаковые английские слова ('Open', 'Pin') переводятся по-разному в зависимости от контекста."},
    {"i18n.ctx.menu_action",         "Команда меню «Файл»:"},
    {"i18n.ctx.port_state",          "Статус сетевого порта:"},
    {"i18n.ctx.ui_verb",             "Действие вкладки:"},
    {"i18n.ctx.gpio_noun",           "Аппаратный разъём:"},
    {"Open",                         "Открыть файл", "menu"},
    {"Open",                         "Открыт",       "status"},
    {"Pin",                          "Закрепить",    "action"},
    {"Pin",                          "Контакт GPIO 4", "hardware"},

    {"i18n.reg.numbers_heading",     "Формат чисел и ввод в SpinBox"},
    {"i18n.reg.numbers_desc",        "SpinBox принимает и точку '.', и запятую ',' с любой раскладки, отображая числа по Locale::number."},
    {"i18n.reg.formatted_readout",   "Форматированный вывод (ui.FormatNumber):"},
    {"i18n.reg.dates_heading",       "Региональный календарь и время (DatePicker)"},
    {"i18n.reg.dates_desc",          "Порядок ДД.ММ.ГГГГ, неделя с понедельника и русские названия месяцев применяются автоматически."},
    {"i18n.reg.strings_heading",     "Системные строки виджетов UiStrings (Select, TagInput, Pagination)"},

    {"i18n.zone.heading",            "Изолированные локали поддеревьев (ui.Zone({.locale = ...}))"},
    {"i18n.zone.desc",               "Четыре живые интерактивные локали рендерятся одновременно в одном кадре без глобального состояния."},
    {"i18n.zone.card_sub",           "Локальная зона"},

    {"i18n.json.heading",            "Горячая перезагрузка UTF-8 JSON-каталога"},
    {"i18n.json.desc",               "Отредактируйте вложенные ключи, \"контекст|ключ\" и plural-объекты ниже и нажмите «Применить JSON»."},
    {"i18n.json.apply",              "Применить JSON"},
    {"i18n.json.reset",              "Сбросить JSON"},
    {"i18n.json.valid",              "JSON корректен"},
    {"i18n.json.invalid",            "Ошибка синтаксиса JSON"},
    {"i18n.json.live_preview",       "Живой результат из runtime-каталога"}
};

static constexpr guikit::PluralEntry kDemoPluralsRu[] = {
    {"i18n.files_selected", {
        .one   = "Выбран {0} файл в папке «{1}»",
        .few   = "Выбрано {0} файла в папке «{1}»",
        .many  = "Выбрано {0} файлов в папке «{1}»",
        .other = "Выбрано {0} файла в папке «{1}»"
    }},
    {"i18n.unread_alerts", {
        .one   = "{0} непрочитанное уведомление",
        .few   = "{0} непрочитанных уведомления",
        .many  = "{0} непрочитанных уведомлений",
        .other = "{0} уведомлений"
    }}
};

static constexpr guikit::TranslationEntry kDemoDe[] = {
    // Demo Shell Chrome
    {"demo.toolbar.code",            "Code"},
    {"demo.toolbar.code_open_tip",   "Generiertes C++20-Code-Panel: Erweitert (Klick zum Einklappen)"},
    {"demo.toolbar.code_closed_tip", "Generiertes C++20-Code-Panel: Eingeklappt (Klick zum Erweitern)"},
    {"demo.toolbar.lang_tooltip",    "UI-Sprache & Gebietsschema (EN / RU / DE / FR)"},
    {"demo.nav.theme_studio",        "Theme-Studio"},
    {"demo.nav.localization",        "Lokalisierung"},
    {"i18n.window_title",            "Lokalisierung — Gebietsschema, Kataloge, CLDR-Pluralregeln & Formate"},
    {"demo.section.layout",          "LAYOUT"},
    {"demo.section.surfaces",        "OBERFLÄCHEN"},
    {"demo.section.overlays",        "OVERLAYS"},
    {"demo.section.actions",         "AKTIONEN"},
    {"demo.section.fields",          "EINGABEFELDER"},
    {"demo.section.controls",        "REGLER"},
    {"demo.section.display",         "ANZEIGE"},
    {"demo.section.views",           "ANSICHTEN"},
    {"demo.section.modules",         "MODULE"},
    {"demo.inspector.title",         "INSPEKTOR"},
    {"demo.inspector.layout",        "LAYOUT"},
    {"demo.inspector.style",         "STIL"},
    {"demo.inspector.specific",      "PARAMETER"},
    {"demo.code.header",             "GENERIERTER C++20-CODE"},
    {"demo.code.close_tip",          "Code-Panel schließen"},
    {"demo.status.cpp_code",         "C++-Code"},
    {"demo.preview.window",          "Fenster"},
    {"demo.preview.tablet_l",        "Tablet (Querformat)"},
    {"demo.preview.tablet_p",        "Tablet (Hochformat)"},
    {"demo.preview.phone_p",         "Smartphone (Hochformat)"},
    {"demo.preview.phone_l",         "Smartphone (Querformat)"},
    {"demo.preview.full",            "Vollfläche"},
    {"demo.tip.zoom",                "Vorschau-Zoom / Skalierung (Einpassen, 1:1 mm oder Ctrl + Mausrad)"},
    {"demo.tip.preset",              "Vorschau-Farbpalette (synchronisiert mit Theme-Studio)"},
    {"demo.tip.chrome",              "Struktureller Chrome-Stil (synchronisiert mit Theme-Studio)"},
    {"demo.tip.fill",                "Steuerelement-Füllstil (synchronisiert mit Theme-Studio)"},
    {"demo.tip.shell",               "Vorschau-Rahmen (Angedockt vs. Schwebend)"},
    {"demo.tip.form_factor",         "Formfaktor & Ausrichtung des Vorschau-Viewports"},
    {"demo.status.cpp_code_tip",     "Unteres C++20-Code-Panel ein- oder ausblenden"},

    // Shared Inspector Labels
    {"demo.ctrl.demo_variant",       "Demo-Variante"},
    {"demo.ctrl.element",            "Element-Wrapper"},
    {"demo.ctrl.size",               "Größe"},
    {"demo.ctrl.disabled",           "Deaktiviert"},
    {"demo.ctrl.color",              "Farbe"},
    {"demo.ctrl.semantic_variant",   "Semantische Variante"},
    {"demo.ctrl.desc_color",         "Beschreibungsfarbe"},
    {"demo.ctrl.custom_diameter",    "Eigener Durchmesser"},
    {"demo.ctrl.diameter_dp",        "Durchmesser (dp)"},
    {"demo.ctrl.width",              "Breite"},
    {"demo.ctrl.width_dp",           "Breite (dp)"},
    {"demo.ctrl.height",             "Höhe"},
    {"demo.ctrl.height_dp",          "Höhe (dp)"},
    {"demo.ctrl.alignment",          "Ausrichtung"},
    {"demo.ctrl.field_style",        "Feldstil"},
    {"demo.ctrl.field_status",       "Feldstatus"},
    {"demo.ctrl.background",         "Hintergrund"},
    {"demo.ctrl.bg_tint",            "Hintergrundtönung"},
    {"demo.ctrl.bg_opacity",         "Hintergrund-Deckkraft"},
    {"demo.ctrl.border_width",       "Rahmenbreite"},
    {"demo.ctrl.border_color",       "Rahmenfarbe"},
    {"demo.ctrl.corner_radius",      "Eckenradius"},
    {"demo.ctrl.preview_dark",       "Dunkler Vorschaumodus"},
    {"demo.ctrl.preview_dark_desc",  "Vorschau zwischen dunkler und heller Palette umschalten"},
    {"demo.ctrl.layout_density",     "Layout-Dichte"},
    {"demo.ctrl.h_gap",              "Horizontaler Abstand"},
    {"demo.ctrl.v_gap",              "Vertikaler Abstand"},
    {"demo.ctrl.card_radius",        "Karten-Eckenradius"},
    {"demo.ctrl.card_padding",       "Karten-Innenabstand"},
    {"demo.ctrl.card_border_w",      "Karten-Rahmenbreite"},

    // Localization Studio Inspector & Badges
    {"i18n.insp.active_locale",      "Aktives UI-Gebietsschema"},
    {"i18n.insp.active_locale_desc", "Schaltet Sprache, Pluralregeln und regionale Formate um"},
    {"i18n.insp.detect_os",          "OS-Locale erkennen"},
    {"i18n.insp.plural_count",       "Elementanzahl (n)"},
    {"i18n.insp.arg_file",           "Argument {0} (Datei)"},
    {"i18n.insp.arg_folder",         "Argument {1} (Ordner)"},
    {"i18n.insp.sample_number",      "Beispielzahl"},
    {"i18n.insp.fraction_digits",    "Nachkommastellen"},
    {"i18n.insp.dec_sep",            "Dezimaltrennzeichen"},
    {"i18n.insp.group_sep",          "Tausendertrennzeichen"},
    {"i18n.insp.dp_mode",            "Kalendermodus"},
    {"i18n.insp.date_order",         "Datumsreihenfolge"},
    {"i18n.insp.date_sep",           "Datumstrennzeichen"},
    {"i18n.insp.clock_fmt",          "Uhrzeitformat"},
    {"i18n.insp.first_weekday",      "Wochenbeginn"},
    {"i18n.insp.show_seconds",       "Sekunden anzeigen"},
    {"i18n.opt.auto",                "Auto"},
    {"i18n.opt.none",                "Ohne"},
    {"i18n.opt.dot",                 "Punkt '.'"},
    {"i18n.opt.comma",               "Komma ','"},
    {"i18n.opt.grp_auto",            "Gebietsschema"},
    {"i18n.opt.grp_none",            "Ohne Trennzeichen"},
    {"i18n.opt.grp_space",           "Leerzeichen ' ' (12 345)"},
    {"i18n.opt.grp_comma",           "Komma ',' (12,345)"},
    {"i18n.opt.grp_dot",             "Punkt '.' (12.345)"},
    {"i18n.opt.grp_apos",            "Apostroph ''' (12'345)"},
    {"i18n.opt.mode_date",           "Datum"},
    {"i18n.opt.mode_datetime",       "Datum & Uhrzeit"},
    {"i18n.opt.mode_time",           "Uhrzeit"},
    {"i18n.opt.mon",                 "Mo"},
    {"i18n.opt.sun",                 "So"},
    {"i18n.badge.dec",               "Dez '{}'"},
    {"i18n.badge.mon_first",         "Ab Montag"},
    {"i18n.badge.sun_first",         "Ab Sonntag"},
    {"i18n.reg.telemetry_title",     "ENERGIEVERBRAUCH"},

    // Localization Studio Screen
    {"i18n.tab.catalogs",            "Kataloge & Pluralformen"},
    {"i18n.tab.regional",            "Regionale Formate"},
    {"i18n.tab.zones",               "Multi-Locale-Zonen"},
    {"i18n.tab.json",                "Live-JSON-Katalog"},

    {"i18n.positional.heading",      "Positionsargumente umstellen ({0}, {1})"},
    {"i18n.positional.desc",         "Die deutsche Satzstellung vertauscht {1} und {0}, ohne den C++-Aufruf zu ändern."},
    {"i18n.copy_summary",            "In den Ordner „{1}“ wurde „{0}“ kopiert."},
    {"i18n.export_summary",          "Exportiert: {0} ({1})"},

    {"i18n.plural.heading",          "CLDR-Kardinal-Pluralregeln (ui.TrPlural)"},
    {"i18n.plural.desc",             "Abhängigkeitsfreie constexpr-Regeln lösen Singular (One) und Plural (Other) auf."},
    {"i18n.plural.active_cat",       "Aktive CLDR-Kategorie:"},

    {"i18n.ctx.heading",             "Kontext-Disambiguierung (ui.TrCtx)"},
    {"i18n.ctx.desc",                "Mehrdeutige Begriffe ('Open', 'Pin') werden anhand ihres Kontexts exakt übersetzt."},
    {"i18n.ctx.menu_action",         "Menübefehl Datei:"},
    {"i18n.ctx.port_state",          "Socket-Status:"},
    {"i18n.ctx.ui_verb",             "Tab-Aktion:"},
    {"i18n.ctx.gpio_noun",           "Hardware-Anschluss:"},
    {"Open",                         "Datei öffnen", "menu"},
    {"Open",                         "Offen",        "status"},
    {"Pin",                          "Anheften",     "action"},
    {"Pin",                          "GPIO-Pin 4",   "hardware"},

    {"i18n.reg.numbers_heading",     "Regionale Zahlenformate & SpinBox-Eingabe"},
    {"i18n.reg.numbers_desc",        "SpinBox akzeptiert sowohl '.' als auch ',' und formatiert mit Komma & Tausenderpunkt (12.845,75)."},
    {"i18n.reg.formatted_readout",   "Formatierte Ausgabe (ui.FormatNumber):"},
    {"i18n.reg.dates_heading",       "Regionaler Kalender & Uhrzeit (DatePicker)"},
    {"i18n.reg.dates_desc",          "TT.MM.JJJJ, Wochenbeginn am Montag und deutsche Monatsnamen greifen automatisch."},
    {"i18n.reg.strings_heading",     "Integrierte Widget-Texte UiStrings (Select, TagInput, Pagination)"},

    {"i18n.zone.heading",            "Isolierte Teilbaum-Locales (ui.Zone({.locale = ...}))"},
    {"i18n.zone.desc",               "Vier interaktive Gebietsschemata gleichzeitig in einem einzigen Frame ohne globalen Zustand."},
    {"i18n.zone.card_sub",           "Teilbaum-Zone"},

    {"i18n.json.heading",            "Laufzeit-UTF-8-JSON-Katalog (Hot-Reload)"},
    {"i18n.json.desc",               "Bearbeiten Sie verschachtelte Schlüssel, \"kontext|schlüssel\" und Plural-Objekte direkt im Editor."},
    {"i18n.json.apply",              "JSON anwenden"},
    {"i18n.json.reset",              "JSON zurücksetzen"},
    {"i18n.json.valid",              "JSON gültig"},
    {"i18n.json.invalid",            "JSON-Syntaxfehler"},
    {"i18n.json.live_preview",       "Live-Ausgabe aus dem Laufzeit-Katalog"}
};

static constexpr guikit::PluralEntry kDemoPluralsDe[] = {
    {"i18n.files_selected", {.one = "{0} Datei in „{1}“ ausgewählt", .other = "{0} Dateien in „{1}“ ausgewählt"}},
    {"i18n.unread_alerts",  {.zero = "Keine ungelesenen Warnungen", .one = "{0} ungelesene Warnung", .other = "{0} ungelesene Warnungen"}}
};

static constexpr guikit::TranslationEntry kDemoFr[] = {
    // Demo Shell Chrome
    {"demo.toolbar.code",            "Code"},
    {"demo.toolbar.code_open_tip",   "Panneau de code C++20 généré : Déployé (Cliquer pour réduire)"},
    {"demo.toolbar.code_closed_tip", "Panneau de code C++20 généré : Réduit (Cliquer pour déployer)"},
    {"demo.toolbar.lang_tooltip",    "Langue de l'interface et paramètres régionaux (EN / RU / DE / FR)"},
    {"demo.nav.theme_studio",        "Studio de thèmes"},
    {"demo.nav.localization",        "Localisation"},
    {"i18n.window_title",            "Localisation — Locale, catalogues, pluriels CLDR & formats régionaux"},
    {"demo.section.layout",          "AGENCEMENT"},
    {"demo.section.surfaces",        "SURFACES"},
    {"demo.section.overlays",        "SUPERPOSITIONS"},
    {"demo.section.actions",         "ACTIONS"},
    {"demo.section.fields",          "CHAMPS"},
    {"demo.section.controls",        "CONTRÔLES"},
    {"demo.section.display",         "AFFICHAGE"},
    {"demo.section.views",           "VUES"},
    {"demo.section.modules",         "MODULES"},
    {"demo.inspector.title",         "INSPECTEUR"},
    {"demo.inspector.layout",        "TAILLE"},
    {"demo.inspector.style",         "STYLE"},
    {"demo.inspector.specific",      "PARAMÈTRES"},
    {"demo.code.header",             "CODE C++20 GÉNÉRÉ"},
    {"demo.code.close_tip",          "Fermer le panneau de code"},
    {"demo.status.cpp_code",         "Code C++"},
    {"demo.preview.window",          "Fenêtre"},
    {"demo.preview.tablet_l",        "Tablette (paysage)"},
    {"demo.preview.tablet_p",        "Tablette (portrait)"},
    {"demo.preview.phone_p",         "Téléphone (portrait)"},
    {"demo.preview.phone_l",         "Téléphone (paysage)"},
    {"demo.preview.full",            "Plein cadre"},
    {"demo.tip.zoom",                "Zoom / échelle de l'aperçu (Ajuster, 1:1 mm réel ou Ctrl + molette)"},
    {"demo.tip.preset",              "Préréglage de palette de l'aperçu (synchronisé avec le Studio)"},
    {"demo.tip.chrome",              "Style structurel Chrome (synchronisé avec le Studio)"},
    {"demo.tip.fill",                "Style de remplissage des contrôles (synchronisé avec le Studio)"},
    {"demo.tip.shell",               "Cadre de l'aperçu (Ancré vs Flottant)"},
    {"demo.tip.form_factor",         "Format d'appareil et orientation de l'aperçu"},
    {"demo.status.cpp_code_tip",     "Afficher ou masquer le panneau inférieur de code C++20"},

    // Shared Inspector Labels
    {"demo.ctrl.demo_variant",       "Variante de démo"},
    {"demo.ctrl.element",            "Conteneur Element"},
    {"demo.ctrl.size",               "Taille"},
    {"demo.ctrl.disabled",           "Désactivé"},
    {"demo.ctrl.color",              "Couleur"},
    {"demo.ctrl.semantic_variant",   "Variante sémantique"},
    {"demo.ctrl.desc_color",         "Couleur de description"},
    {"demo.ctrl.custom_diameter",    "Diamètre personnalisé"},
    {"demo.ctrl.diameter_dp",        "Diamètre (dp)"},
    {"demo.ctrl.width",              "Largeur"},
    {"demo.ctrl.width_dp",           "Largeur (dp)"},
    {"demo.ctrl.height",             "Hauteur"},
    {"demo.ctrl.height_dp",          "Hauteur (dp)"},
    {"demo.ctrl.alignment",          "Alignement"},
    {"demo.ctrl.field_style",        "Style du champ"},
    {"demo.ctrl.field_status",       "Statut du champ"},
    {"demo.ctrl.background",         "Arrière-plan"},
    {"demo.ctrl.bg_tint",            "Teinte d'arrière-plan"},
    {"demo.ctrl.bg_opacity",         "Opacité d'arrière-plan"},
    {"demo.ctrl.border_width",       "Épaisseur de bordure"},
    {"demo.ctrl.border_color",       "Couleur de bordure"},
    {"demo.ctrl.corner_radius",      "Rayon des coins"},
    {"demo.ctrl.preview_dark",       "Mode sombre de l'aperçu"},
    {"demo.ctrl.preview_dark_desc",  "Basculer l'aperçu entre la palette sombre et claire"},
    {"demo.ctrl.layout_density",     "Densité d'agencement"},
    {"demo.ctrl.h_gap",              "Espacement horizontal"},
    {"demo.ctrl.v_gap",              "Espacement vertical"},
    {"demo.ctrl.card_radius",        "Rayon des cartes"},
    {"demo.ctrl.card_padding",       "Marge interne des cartes"},
    {"demo.ctrl.card_border_w",      "Bordure des cartes"},

    // Localization Studio Inspector & Badges
    {"i18n.insp.active_locale",      "Locale active de l'interface"},
    {"i18n.insp.active_locale_desc", "Change la langue, les pluriels CLDR et les formats régionaux"},
    {"i18n.insp.detect_os",          "Détecter la locale OS"},
    {"i18n.insp.plural_count",       "Nombre d'éléments (n)"},
    {"i18n.insp.arg_file",           "Argument {0} (Fichier)"},
    {"i18n.insp.arg_folder",         "Argument {1} (Dossier)"},
    {"i18n.insp.sample_number",      "Nombre d'exemple"},
    {"i18n.insp.fraction_digits",    "Décimales"},
    {"i18n.insp.dec_sep",            "Séparateur décimal"},
    {"i18n.insp.group_sep",          "Séparateur des milliers"},
    {"i18n.insp.dp_mode",            "Mode du calendrier"},
    {"i18n.insp.date_order",         "Ordre de la date"},
    {"i18n.insp.date_sep",           "Séparateur de date"},
    {"i18n.insp.clock_fmt",          "Format de l'heure"},
    {"i18n.insp.first_weekday",      "Premier jour"},
    {"i18n.insp.show_seconds",       "Afficher les secondes"},
    {"i18n.opt.auto",                "Auto"},
    {"i18n.opt.none",                "Aucun"},
    {"i18n.opt.dot",                 "Point '.'"},
    {"i18n.opt.comma",               "Virgule ','"},
    {"i18n.opt.grp_auto",            "Selon la locale"},
    {"i18n.opt.grp_none",            "Aucun séparateur"},
    {"i18n.opt.grp_space",           "Espace ' ' (12 345)"},
    {"i18n.opt.grp_comma",           "Virgule ',' (12,345)"},
    {"i18n.opt.grp_dot",             "Point '.' (12.345)"},
    {"i18n.opt.grp_apos",            "Apostrophe ''' (12'345)"},
    {"i18n.opt.mode_date",           "Date"},
    {"i18n.opt.mode_datetime",       "Date & heure"},
    {"i18n.opt.mode_time",           "Heure"},
    {"i18n.opt.mon",                 "Lun"},
    {"i18n.opt.sun",                 "Dim"},
    {"i18n.badge.dec",               "Déc '{}'"},
    {"i18n.badge.mon_first",         "Lundi d'abord"},
    {"i18n.badge.sun_first",         "Dimanche d'abord"},
    {"i18n.reg.telemetry_title",     "TÉLÉMÉTRIE ÉNERGIE"},

    // Localization Studio Screen
    {"i18n.tab.catalogs",            "Catalogues & Pluriels"},
    {"i18n.tab.regional",            "Formats régionaux"},
    {"i18n.tab.zones",               "Zones multi-locales"},
    {"i18n.tab.json",                "JSON en direct"},

    {"i18n.positional.heading",      "Réorganisation des arguments positionnels ({0}, {1})"},
    {"i18n.positional.desc",         "Les index {0} et {1} permettent d'adapter la syntaxe de chaque langue sans modifier le C++."},
    {"i18n.copy_summary",            "Dans le dossier « {1} », le fichier « {0} » a été copié."},
    {"i18n.export_summary",          "Exporté : {0} ({1})"},

    {"i18n.plural.heading",          "Règles de pluriel CLDR (ui.TrPlural)"},
    {"i18n.plural.desc",             "En français, 0 et 1 utilisent tous deux la catégorie One (« 0 fichier », « 1 fichier »)."},
    {"i18n.plural.active_cat",       "Catégorie CLDR active :"},

    {"i18n.ctx.heading",             "Désambiguïsation par contexte (ui.TrCtx)"},
    {"i18n.ctx.desc",                "Un même mot source ('Open', 'Pin') produit la forme exacte selon son contexte."},
    {"i18n.ctx.menu_action",         "Action du menu Fichier :"},
    {"i18n.ctx.port_state",          "État du port réseau :"},
    {"i18n.ctx.ui_verb",             "Action d'onglet :"},
    {"i18n.ctx.gpio_noun",           "Broche matérielle :"},
    {"Open",                         "Ouvrir le fichier", "menu"},
    {"Open",                         "Ouvert",            "status"},
    {"Pin",                          "Épingler l'onglet", "action"},
    {"Pin",                          "Broche GPIO 4",     "hardware"},

    {"i18n.reg.numbers_heading",     "Formatage numérique régional & saisie SpinBox"},
    {"i18n.reg.numbers_desc",        "SpinBox accepte '.' et ',' au clavier et formate avec virgule décimale et espace des milliers."},
    {"i18n.reg.formatted_readout",   "Affichage formaté (ui.FormatNumber) :"},
    {"i18n.reg.dates_heading",       "Calendrier & horloge régionaux (DatePicker)"},
    {"i18n.reg.dates_desc",          "Format JJ/MM/AAAA, semaine commençant le lundi et mois en français automatiques."},
    {"i18n.reg.strings_heading",     "Chaînes intégrées UiStrings (Select, TagInput, Pagination)"},

    {"i18n.zone.heading",            "Locales de sous-arbre isolées (ui.Zone({.locale = ...}))"},
    {"i18n.zone.desc",               "Quatre locales interactives rendues simultanément dans la même frame sans état global."},
    {"i18n.zone.card_sub",           "Zone locale"},

    {"i18n.json.heading",            "Rechargement à chaud de catalogue JSON UTF-8"},
    {"i18n.json.desc",               "Modifiez les clés imbriquées, « contexte|clé » et objets pluriels ci-dessous puis cliquez sur Appliquer."},
    {"i18n.json.apply",              "Appliquer le JSON"},
    {"i18n.json.reset",              "Réinitialiser le JSON"},
    {"i18n.json.valid",              "JSON valide"},
    {"i18n.json.invalid",            "Erreur de syntaxe JSON"},
    {"i18n.json.live_preview",       "Résultat en direct du catalogue dynamique"}
};

static constexpr guikit::PluralEntry kDemoPluralsFr[] = {
    {"i18n.files_selected", {.one = "{0} fichier sélectionné dans « {1} »", .other = "{0} fichiers sélectionnés dans « {1} »"}},
    {"i18n.unread_alerts",  {.one = "{0} alerte non lue", .other = "{0} alertes non lues"}}
};

static constexpr keel::StringRef kDefaultSampleJson = R"json({
  "app": {
    "welcome": "Hello, {0}! Active profile: {1}",
    "items": {
      "one": "{0} telemetry channel armed",
      "few": "{0} telemetry channels armed",
      "many": "{0} telemetry channels armed",
      "other": "{0} telemetry channels armed"
    }
  },
  "toolbar|Run": "Execute Pipeline",
  "status|Run": "Running (60 Hz)"
})json";

[[nodiscard]] constexpr keel::StringRef PluralCategoryLabel(guikit::PluralCategory cat) noexcept {
    switch (cat) {
        case guikit::PluralCategory::Zero:  return "Zero";
        case guikit::PluralCategory::One:   return "One";
        case guikit::PluralCategory::Two:   return "Two";
        case guikit::PluralCategory::Few:   return "Few";
        case guikit::PluralCategory::Many:  return "Many";
        case guikit::PluralCategory::Other:
        case guikit::PluralCategory::Count:
        default:                            return "Other";
    }
}

void EnsureRuntimeJsonInitialized(DemoContext& ctx) {
    if (ctx.i18nJsonInitialized) {
        return;
    }
    ctx.i18nCustomJson = keel::String::from(kDefaultSampleJson);
    ctx.i18nRuntimeCatalog.Clear();
    ctx.i18nJsonValid = ctx.i18nRuntimeCatalog.LoadJson(ctx.i18nCustomJson.as_ref());
    ctx.i18nJsonInitialized = true;
}

[[nodiscard]] keel::Optional<guikit::NumberFormat> ResolveNumberFormatOverride(
    const DemoContext& ctx,
    const guikit::NumberFormat& base
) noexcept {
    if (ctx.i18nDecSepMode == 0u && ctx.i18nGroupSepMode == 0u) {
        return keel::kNullOpt;
    }
    guikit::NumberFormat nf = base;
    if (ctx.i18nDecSepMode == 1u) nf.decimalSeparator = '.';
    else if (ctx.i18nDecSepMode == 2u) nf.decimalSeparator = ',';

    switch (ctx.i18nGroupSepMode) {
        case 1u: nf.groupSeparator = '\0'; break;
        case 2u: nf.groupSeparator = ' ';  break;
        case 3u: nf.groupSeparator = ',';  break;
        case 4u: nf.groupSeparator = '.';  break;
        case 5u: nf.groupSeparator = '\''; break;
        default: break;
    }
    return nf;
}

[[nodiscard]] keel::Optional<guikit::DateTimeFormat> ResolveDateTimeFormatOverride(
    const DemoContext& ctx,
    const guikit::DateTimeFormat& base
) noexcept {
    if (ctx.i18nDateOrderMode == 0u &&
        ctx.i18nDateSepMode == 0u &&
        ctx.i18nClockMode == 0u &&
        ctx.i18nWeekStartMode == 0u) {
        return keel::kNullOpt;
    }
    guikit::DateTimeFormat dtf = base;
    if (ctx.i18nDateOrderMode == 1u) dtf.dateOrder = guikit::DateOrder::YMD;
    else if (ctx.i18nDateOrderMode == 2u) dtf.dateOrder = guikit::DateOrder::DMY;
    else if (ctx.i18nDateOrderMode == 3u) dtf.dateOrder = guikit::DateOrder::MDY;

    if (ctx.i18nDateSepMode == 1u) dtf.dateSeparator = '-';
    else if (ctx.i18nDateSepMode == 2u) dtf.dateSeparator = '.';
    else if (ctx.i18nDateSepMode == 3u) dtf.dateSeparator = '/';

    if (ctx.i18nClockMode == 1u) dtf.use24Hour = true;
    else if (ctx.i18nClockMode == 2u) dtf.use24Hour = false;

    if (ctx.i18nWeekStartMode == 1u) dtf.firstDayMonday = true;
    else if (ctx.i18nWeekStartMode == 2u) dtf.firstDayMonday = false;

    return dtf;
}

} // namespace

const guikit::I18nCatalog& GetDemoShellCatalog(guikit::BuiltinLocale locale) noexcept {
    static const guikit::I18nCatalog s_en(kDemoEn, kDemoPluralsEn, &GetThemeStudioCatalog(guikit::BuiltinLocale::English));
    static const guikit::I18nCatalog s_ru(kDemoRu, kDemoPluralsRu, &GetThemeStudioCatalog(guikit::BuiltinLocale::Russian));
    static const guikit::I18nCatalog s_de(kDemoDe, kDemoPluralsDe, &GetThemeStudioCatalog(guikit::BuiltinLocale::German));
    static const guikit::I18nCatalog s_fr(kDemoFr, kDemoPluralsFr, &GetThemeStudioCatalog(guikit::BuiltinLocale::French));

    switch (locale) {
        case guikit::BuiltinLocale::Russian: return s_ru;
        case guikit::BuiltinLocale::German:  return s_de;
        case guikit::BuiltinLocale::French:  return s_fr;
        case guikit::BuiltinLocale::English:
        case guikit::BuiltinLocale::Count:
        default:                             return s_en;
    }
}

void RenderLocalizationInspector(guikit::Context& ui, DemoContext& ctx) {
    EnsureRuntimeJsonInitialized(ctx);

    static constexpr keel::StaticArray<keel::StringRef, 4> kLocaleNames = {{
        "English (en-US)",
        "Русский (ru-RU)",
        "Deutsch (de-DE)",
        "Français (fr-FR)"
    }};

    keel::usize locIdx = ctx.shellLocaleIdx;
    if (auto el = guikit::Element(ui, {
        .label = ui.TrOr("i18n.insp.active_locale", "Active UI Locale"),
        .description = ui.TrOr("i18n.insp.active_locale_desc", "Switches shell & stage language, plurals, and regional formats")
    })) {
        if (guikit::Select(ui, locIdx, kLocaleNames).changed) {
            ctx.pendingShellLocaleIdx = locIdx;
        }
    }

    if (auto osRow = guikit::Row(ui, {.gap = 6.0f, .align = guikit::Alignment::Center})) {
        if (guikit::Button(ui, {
            .text = ui.TrOr("i18n.insp.detect_os", "Detect OS Locale"),
            .icon = guikit::Icon::Search(),
            .width = guikit::SizeMode::Stretch,
            .variant = guikit::UiVariant::Secondary
        }).clicked) {
            if (const auto tag = guikit::QueryOsLocaleTag(); tag.has_value()) {
                ctx.i18nDetectedOsTag = *tag;
                const guikit::Locale matched = guikit::Locale::FromTag(tag->as_ref());
                if (matched.tag.as_ref() == "ru-RU") ctx.pendingShellLocaleIdx = 1u;
                else if (matched.tag.as_ref() == "de-DE") ctx.pendingShellLocaleIdx = 2u;
                else if (matched.tag.as_ref() == "fr-FR") ctx.pendingShellLocaleIdx = 3u;
                else ctx.pendingShellLocaleIdx = 0u;
            } else {
                ctx.i18nDetectedOsTag = "n/a";
            }
        }
        if (!ctx.i18nDetectedOsTag.empty()) {
            guikit::Tag(ui, ctx.i18nDetectedOsTag.as_ref(), {.variant = guikit::UiVariant::Info});
        }
    }

    guikit::Separator(ui);

    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.plural_count", "Plural Item Count (n)")})) {
        guikit::Slider(ui, ctx.i18nItemCount, 0, 100, {.step = 1.0, .showValue = true});
    }

    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.arg_file", "Argument {0} (File)")})) {
        guikit::InputField(ui, ctx.i18nFileName);
    }

    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.arg_folder", "Argument {1} (Folder)")})) {
        guikit::InputField(ui, ctx.i18nFolderName);
    }

    guikit::Separator(ui);

    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.sample_number", "Sample Number")})) {
        guikit::SpinBox(ui, ctx.i18nSampleAmount, {
            .min = -1000000.0,
            .max = 1000000.0,
            .step = 12.5
        });
    }

    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.fraction_digits", "Fraction Digits")})) {
        guikit::Slider(ui, ctx.i18nDecimals, 0, 4, {.step = 1.0, .showValue = true});
    }

    const keel::StaticArray<keel::StringRef, 3> decSepNames = {{
        ui.TrOr("i18n.opt.auto", "Auto"),
        ui.TrOr("i18n.opt.dot", "Dot '.'"),
        ui.TrOr("i18n.opt.comma", "Comma ','")
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.dec_sep", "Decimal Separator")})) {
        guikit::Segmented(ui, ctx.i18nDecSepMode, decSepNames);
    }

    const keel::StaticArray<keel::StringRef, 6> groupSepNames = {{
        ui.TrOr("i18n.opt.grp_auto",  "Locale Default"),
        ui.TrOr("i18n.opt.grp_none",  "None"),
        ui.TrOr("i18n.opt.grp_space", "Space ' ' (12 345)"),
        ui.TrOr("i18n.opt.grp_comma", "Comma ',' (12,345)"),
        ui.TrOr("i18n.opt.grp_dot",   "Dot '.' (12.345)"),
        ui.TrOr("i18n.opt.grp_apos",  "Apostrophe ''' (12'345)")
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.group_sep", "Thousands Grouping")})) {
        guikit::Select(ui, ctx.i18nGroupSepMode, groupSepNames);
    }

    guikit::Separator(ui);

    const keel::StaticArray<keel::StringRef, 3> dateModes = {{
        ui.TrOr("i18n.opt.mode_date",     "Date"),
        ui.TrOr("i18n.opt.mode_datetime", "Date & Time"),
        ui.TrOr("i18n.opt.mode_time",     "Time")
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.dp_mode", "DatePicker Mode")})) {
        guikit::Select(ui, ctx.i18nDateModeIdx, dateModes);
    }

    const keel::StaticArray<keel::StringRef, 4> dateOrders = {{
        ui.TrOr("i18n.opt.auto", "Auto"), "YMD", "DMY", "MDY"
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.date_order", "Date Order")})) {
        guikit::Segmented(ui, ctx.i18nDateOrderMode, dateOrders);
    }

    const keel::StaticArray<keel::StringRef, 4> dateSeps = {{
        ui.TrOr("i18n.opt.auto", "Auto"), "'-'", "'.'", "'/'"
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.date_sep", "Date Separator")})) {
        guikit::Segmented(ui, ctx.i18nDateSepMode, dateSeps);
    }

    const keel::StaticArray<keel::StringRef, 3> clockModes = {{
        ui.TrOr("i18n.opt.auto", "Auto"), "24h", "12h"
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.clock_fmt", "Clock Format")})) {
        guikit::Segmented(ui, ctx.i18nClockMode, clockModes);
    }

    const keel::StaticArray<keel::StringRef, 3> weekModes = {{
        ui.TrOr("i18n.opt.auto", "Auto"),
        ui.TrOr("i18n.opt.mon", "Mon"),
        ui.TrOr("i18n.opt.sun", "Sun")
    }};
    if (auto el = guikit::Element(ui, {.label = ui.TrOr("i18n.insp.first_weekday", "First Weekday")})) {
        guikit::Segmented(ui, ctx.i18nWeekStartMode, weekModes);
    }

    if (auto el = guikit::Element(ui, {
        .label = ui.TrOr("i18n.insp.show_seconds", "Show Seconds"),
        .layout = guikit::ElementLayout::Trailing,
        .disabled = (ctx.i18nDateModeIdx == 0u)
    })) {
        guikit::Switch(ui, ctx.i18nShowSeconds);
    }
}

void RenderLocalizationStage(guikit::Context& ui, DemoContext& ctx) {
    EnsureRuntimeJsonInitialized(ctx);

    const guikit::Locale& baseLoc = ui.GetLocale();
    const auto nfOverride = ResolveNumberFormatOverride(ctx, baseLoc.number);
    const auto dtfOverride = ResolveDateTimeFormatOverride(ctx, baseLoc.dateTime);

    auto fmtZone = ui.Zone({
        .numberFormat = nfOverride,
        .dateTimeFormat = dtfOverride
    });
    (void)fmtZone;

    if (auto root = guikit::Column(ui, {
        .gap = 12.0f,
        .padding = guikit::Padding::All(16.0f),
        .width = guikit::SizeMode::Stretch,
        .height = guikit::SizeMode::Stretch
    })) {
        // Top Locale Quick-Switch Strip + Metadata Badges
        if (auto topBar = guikit::Wrap(ui, {
            .gap = 8.0f,
            .align = guikit::Alignment::Center,
            .width = guikit::SizeMode::Stretch
        })) {
            static constexpr keel::StaticArray<keel::StringRef, 4> kLangSegs = {{
                "EN  English",
                "RU  Русский",
                "DE  Deutsch",
                "FR  Français"
            }};
            keel::usize segIdx = ctx.shellLocaleIdx;
            if (guikit::Segmented(ui, segIdx, kLangSegs, {.equalWidth = false, .width = guikit::SizeMode::Fit}).changed) {
                ctx.pendingShellLocaleIdx = segIdx;
            }

            guikit::Spacer(ui);

            const guikit::Locale& curLoc = ui.GetLocale();
            guikit::Tag(ui, curLoc.tag.as_ref(), {.variant = guikit::UiVariant::Primary});
            const keel::StringRef decBadge = ui.TrOr("i18n.badge.dec", "Dec '{}'", curLoc.number.decimalSeparator);
            guikit::Tag(ui, decBadge, {.variant = guikit::UiVariant::Info});
            guikit::Tag(
                ui,
                curLoc.dateTime.use24Hour ? "24h" : "12h AM/PM",
                {.variant = guikit::UiVariant::Secondary}
            );
            guikit::Tag(
                ui,
                curLoc.dateTime.firstDayMonday
                    ? ui.TrOr("i18n.badge.mon_first", "Mon First")
                    : ui.TrOr("i18n.badge.sun_first", "Sun First"),
                {.variant = guikit::UiVariant::Secondary}
            );
        }

        const keel::StaticArray<guikit::TabItem, 4> stageTabs = {{
            {.text = ui.TrOr("i18n.tab.catalogs", "Catalogs & Plurals")},
            {.text = ui.TrOr("i18n.tab.regional", "Regional Formats & Widgets")},
            {.text = ui.TrOr("i18n.tab.zones",    "Multi-Locale Zones")},
            {.text = ui.TrOr("i18n.tab.json",     "Live JSON Hot-Reload")}
        }};
        guikit::TabBar(ui, ctx.i18nActiveTab, stageTabs);

        if (auto scroll = guikit::ScrollArea(ui, {
            .gap = 12.0f,
            .width = guikit::SizeMode::Stretch,
            .height = guikit::SizeMode::Stretch
        })) {
            if (ctx.i18nActiveTab == 0u) {
                // 1. Positional {0} / {1} Reordering
                if (auto card = guikit::Card(ui, {
                    .gap = 10.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.positional.heading", "Positional Argument Reordering ({0}, {1})"),
                        .description = ui.TrOr("i18n.positional.desc", ""),
                        .level = guikit::HeadingLevel::H5
                    });

                    if (auto inRow = guikit::Row(ui, {.gap = 10.0f, .width = guikit::SizeMode::Stretch})) {
                        if (auto e0 = guikit::Element(ui, {.label = "{0}", .width = guikit::SizeMode::Stretch})) {
                            guikit::InputField(ui, ctx.i18nFileName);
                        }
                        if (auto e1 = guikit::Element(ui, {.label = "{1}", .width = guikit::SizeMode::Stretch})) {
                            guikit::InputField(ui, ctx.i18nFolderName);
                        }
                    }

                    if (auto outBox = guikit::Box(ui, {
                        .padding = guikit::Padding::Symmetric(12.0f, 10.0f),
                        .width = guikit::SizeMode::Stretch,
                        .surface = guikit::SurfaceRole::Sunken
                    })) {
                        guikit::Text(
                            ui,
                            ui.Tr("i18n.copy_summary", ctx.i18nFileName.as_ref(), ctx.i18nFolderName.as_ref()),
                            {.role = guikit::TextRole::TitleMedium, .variant = guikit::UiVariant::Primary}
                        );
                    }
                }

                // 2. CLDR Cardinal Plurals
                if (auto card = guikit::Card(ui, {
                    .gap = 10.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    const guikit::Locale& loc = ui.GetLocale();
                    const guikit::PluralCategory activeCat = loc.pluralRule
                        ? loc.pluralRule(ctx.i18nItemCount)
                        : guikit::PluralRules::English(ctx.i18nItemCount);

                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.plural.heading", "CLDR Cardinal Plural Rules (ui.TrPlural)"),
                        .description = ui.TrOr("i18n.plural.desc", ""),
                        .badge = {PluralCategoryLabel(activeCat), guikit::StateColor::Success()},
                        .level = guikit::HeadingLevel::H5
                    });

                    if (auto ctrlRow = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        guikit::Slider(ui, ctx.i18nItemCount, 0, 100, {
                            .step = 1.0,
                            .showValue = true,
                            .width = guikit::SizeMode::Stretch
                        });
                        static constexpr keel::StaticArray<keel::i32, 7> kSampleCounts = {{0, 1, 2, 4, 5, 11, 21}};
                        for (const keel::i32 c : kSampleCounts) {
                            auto scope = ui.IdScope(keel::as<keel::u64>(c + 100));
                            if (guikit::Button(ui, {
                                .text = ui.Format("{}", c),
                                .variant = (ctx.i18nItemCount == c) ? guikit::UiVariant::Primary : guikit::UiVariant::Secondary
                            }).clicked) {
                                ctx.i18nItemCount = c;
                            }
                        }
                    }

                    if (auto outBox = guikit::Box(ui, {
                        .gap = 4.0f,
                        .padding = guikit::Padding::Symmetric(12.0f, 10.0f),
                        .width = guikit::SizeMode::Stretch,
                        .surface = guikit::SurfaceRole::Sunken
                    })) {
                        guikit::Text(
                            ui,
                            ui.TrPlural("i18n.files_selected", ctx.i18nItemCount, ctx.i18nItemCount, ctx.i18nFolderName.as_ref()),
                            {.role = guikit::TextRole::TitleMedium}
                        );
                        guikit::Text(
                            ui,
                            ui.TrPlural("i18n.unread_alerts", ctx.i18nItemCount),
                            {.role = guikit::TextRole::BodyMedium, .variant = guikit::UiVariant::Secondary}
                        );
                    }
                }

                // 3. Context Disambiguation (ui.TrCtx)
                if (auto card = guikit::Card(ui, {
                    .gap = 10.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.ctx.heading", "Context Disambiguation (ui.TrCtx)"),
                        .description = ui.TrOr("i18n.ctx.desc", ""),
                        .level = guikit::HeadingLevel::H5
                    });

                    if (auto row = guikit::Wrap(ui, {.gap = 12.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        guikit::Text(ui, ui.TrOr("i18n.ctx.menu_action", "Menu:"), {.variant = guikit::UiVariant::Secondary});
                        (void)guikit::Button(ui, {
                            .text = ui.TrCtx("menu", "Open"),
                            .icon = guikit::Icon::Folder(),
                            .variant = guikit::UiVariant::Primary
                        });

                        guikit::Text(ui, ui.TrOr("i18n.ctx.port_state", "Status:"), {.variant = guikit::UiVariant::Secondary});
                        guikit::Tag(ui, ui.TrCtx("status", "Open"), {.variant = guikit::UiVariant::Success});

                        guikit::Text(ui, ui.TrOr("i18n.ctx.ui_verb", "Verb:"), {.variant = guikit::UiVariant::Secondary});
                        (void)guikit::Button(ui, {
                            .text = ui.TrCtx("action", "Pin"),
                            .variant = guikit::UiVariant::Secondary
                        });

                        guikit::Text(ui, ui.TrOr("i18n.ctx.gpio_noun", "Hardware:"), {.variant = guikit::UiVariant::Secondary});
                        guikit::Tag(ui, ui.TrCtx("hardware", "Pin"), {.variant = guikit::UiVariant::Info});
                    }
                }
            } else if (ctx.i18nActiveTab == 1u) {
                // Regional Numbers, SpinBox, Slider & Readout
                if (auto card = guikit::Card(ui, {
                    .gap = 12.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.reg.numbers_heading", "Regional Number Formatting & SpinBox Input"),
                        .description = ui.TrOr("i18n.reg.numbers_desc", ""),
                        .level = guikit::HeadingLevel::H5
                    });

                    const keel::StaticArray<keel::StringRef, 3> decPills = {{
                        ui.TrOr("i18n.opt.auto", "Auto"),
                        ui.TrOr("i18n.opt.dot", "Dot '.'"),
                        ui.TrOr("i18n.opt.comma", "Comma ','")
                    }};
                    const keel::StaticArray<keel::StringRef, 6> grpPills = {{
                        ui.TrOr("i18n.opt.auto", "Auto"),
                        ui.TrOr("i18n.opt.none", "None"),
                        "' '",
                        "','",
                        "'.'",
                        "'''"
                    }};
                    if (auto fmtRow = guikit::Wrap(ui, {.gap = 12.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        if (auto eDec = guikit::Element(ui, {
                            .label = ui.TrOr("i18n.insp.dec_sep", "Decimal Separator"),
                            .width = guikit::SizeMode::Fit
                        })) {
                            guikit::Segmented(ui, ctx.i18nDecSepMode, decPills, {.equalWidth = false, .width = guikit::SizeMode::Fit});
                        }
                        if (auto eGrp = guikit::Element(ui, {
                            .label = ui.TrOr("i18n.insp.group_sep", "Thousands Grouping"),
                            .width = guikit::SizeMode::Fit
                        })) {
                            guikit::Segmented(ui, ctx.i18nGroupSepMode, grpPills, {.equalWidth = false, .width = guikit::SizeMode::Fit});
                        }
                    }

                    if (auto row = guikit::Wrap(ui, {.gap = 12.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        guikit::SpinBox(ui, ctx.i18nSampleAmount, {
                            .min = -1000000.0,
                            .max = 1000000.0,
                            .step = 12.5,
                            .width = 220.0f
                        });

                        static constexpr keel::StaticArray<guikit::ReadoutUnit, 2> kEnergyUnits = {{
                            {.label = "kWh", .factor = 1.0},
                            {.label = "MWh", .factor = 0.001}
                        }};
                        guikit::Readout(
                            ui,
                            ui.TrOr("i18n.reg.telemetry_title", "ENERGY TELEMETRY"),
                            ctx.i18nSampleAmount,
                            ctx.i18nReadoutUnitIdx,
                            ctx.i18nDecimals,
                            kEnergyUnits,
                            {.showPlusSign = true}
                        );

                        guikit::Tag(
                            ui,
                            ui.Format("{} kWh", ui.FormatNumber(ctx.i18nSampleAmount, ctx.i18nDecimals)),
                            {.size = guikit::UiSize::Lg, .variant = guikit::UiVariant::Primary}
                        );
                    }

                    guikit::Slider(ui, ctx.i18nSampleAmount, -50000.0, 50000.0, {
                        .valueFormat = "{:.2f} kWh",
                        .step = 12.5,
                        .width = guikit::SizeMode::Stretch
                    });
                }

                // Regional DatePicker
                if (auto card = guikit::Card(ui, {
                    .gap = 12.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.reg.dates_heading", "Regional Calendar & Clock (DatePicker)"),
                        .description = ui.TrOr("i18n.reg.dates_desc", ""),
                        .level = guikit::HeadingLevel::H5
                    });

                    const keel::StaticArray<keel::StringRef, 4> orderPills = {{ui.TrOr("i18n.opt.auto", "Auto"), "YMD", "DMY", "MDY"}};
                    const keel::StaticArray<keel::StringRef, 4> sepPills   = {{ui.TrOr("i18n.opt.auto", "Auto"), "'-'", "'.'", "'/'"}};
                    const keel::StaticArray<keel::StringRef, 3> clkPills   = {{ui.TrOr("i18n.opt.auto", "Auto"), "24h", "12h"}};
                    const keel::StaticArray<keel::StringRef, 3> wkPills    = {{
                        ui.TrOr("i18n.opt.auto", "Auto"),
                        ui.TrOr("i18n.opt.mon", "Mon"),
                        ui.TrOr("i18n.opt.sun", "Sun")
                    }};

                    if (auto dtfRow = guikit::Wrap(ui, {.gap = 12.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        if (auto eOrd = guikit::Element(ui, {
                            .label = ui.TrOr("i18n.insp.date_order", "Date Order"),
                            .width = guikit::SizeMode::Fit
                        })) {
                            guikit::Segmented(ui, ctx.i18nDateOrderMode, orderPills, {.equalWidth = false, .width = guikit::SizeMode::Fit});
                        }
                        if (auto eSep = guikit::Element(ui, {
                            .label = ui.TrOr("i18n.insp.date_sep", "Date Separator"),
                            .width = guikit::SizeMode::Fit
                        })) {
                            guikit::Segmented(ui, ctx.i18nDateSepMode, sepPills, {.equalWidth = false, .width = guikit::SizeMode::Fit});
                        }
                        if (auto eClk = guikit::Element(ui, {
                            .label = ui.TrOr("i18n.insp.clock_fmt", "Clock Format"),
                            .width = guikit::SizeMode::Fit
                        })) {
                            guikit::Segmented(ui, ctx.i18nClockMode, clkPills, {.equalWidth = false, .width = guikit::SizeMode::Fit});
                        }
                        if (auto eWk = guikit::Element(ui, {
                            .label = ui.TrOr("i18n.insp.first_weekday", "First Weekday"),
                            .width = guikit::SizeMode::Fit
                        })) {
                            guikit::Segmented(ui, ctx.i18nWeekStartMode, wkPills, {.equalWidth = false, .width = guikit::SizeMode::Fit});
                        }
                    }

                    const auto dpMode = (ctx.i18nDateModeIdx == 0u)
                        ? guikit::DatePickerMode::Date
                        : ((ctx.i18nDateModeIdx == 2u) ? guikit::DatePickerMode::Time : guikit::DatePickerMode::DateTime);

                    if (auto row = guikit::Wrap(ui, {.gap = 12.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        guikit::DatePicker(ui, ctx.i18nSampleDate, {
                            .mode = dpMode,
                            .showSeconds = ctx.i18nShowSeconds,
                            .width = 260.0f
                        });
                        guikit::Tag(
                            ui,
                            ui.FormatDateTime(ctx.i18nSampleDate, ctx.i18nShowSeconds),
                            {.size = guikit::UiSize::Lg, .variant = guikit::UiVariant::Info}
                        );
                    }
                }

                // Built-in UiStrings Widgets
                if (auto card = guikit::Card(ui, {
                    .gap = 10.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.reg.strings_heading", "Built-in Widget UiStrings"),
                        .level = guikit::HeadingLevel::H5
                    });

                    static constexpr keel::StaticArray<keel::StringRef, 4> kSampleItems = {{
                        "Vulkan Compute",
                        "OpenGL ES 3.0",
                        "WebGL 2.0",
                        "ThorVG Vector"
                    }};
                    if (auto row = guikit::Row(ui, {.gap = 12.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                        guikit::Select(ui, ctx.i18nSelectIdx, kSampleItems, {
                            .searchable = true,
                            .clearable = true,
                            .width = 220.0f
                        });
                        guikit::TagInput(ui, ctx.i18nTags, {.width = guikit::SizeMode::Stretch});
                    }
                    guikit::Pagination(ui, ctx.i18nPage, 8u, {.showPageInfo = true});
                }
            } else if (ctx.i18nActiveTab == 2u) {
                // Multi-Locale Scoped Zones Matrix
                guikit::Heading(ui, {
                    .label = ui.TrOr("i18n.zone.heading", "Scoped Subtree Locales (ui.Zone({.locale = ...}))"),
                    .description = ui.TrOr("i18n.zone.desc", ""),
                    .level = guikit::HeadingLevel::H5
                });

                static constexpr keel::StaticArray<guikit::BuiltinLocale, 4> kAllLocales = {{
                    guikit::BuiltinLocale::English,
                    guikit::BuiltinLocale::Russian,
                    guikit::BuiltinLocale::German,
                    guikit::BuiltinLocale::French
                }};

                for (keel::usize rowIdx = 0u; rowIdx < 2u; ++rowIdx) {
                    if (auto mRow = guikit::Row(ui, {.gap = 12.0f, .width = guikit::SizeMode::Stretch})) {
                        for (keel::usize colIdx = 0u; colIdx < 2u; ++colIdx) {
                            const keel::usize idx = rowIdx * 2u + colIdx;
                            auto cardIdScope = ui.IdScope(keel::as<keel::u64>(idx + 500u));
                            const guikit::BuiltinLocale bLoc = kAllLocales[idx];
                            const guikit::Locale subLocale = guikit::Locale::FromBuiltin(bLoc, &GetDemoShellCatalog(bLoc));

                            if (auto subZone = ui.Zone({.locale = subLocale})) {
                                if (auto zCard = guikit::Card(ui, {
                                    .gap = 10.0f,
                                    .padding = guikit::Padding::All(14.0f),
                                    .width = guikit::SizeMode::Stretch
                                })) {
                                    guikit::Heading(ui, {
                                        .label = subLocale.displayName.as_ref(),
                                        .badge = {subLocale.tag.as_ref(), guikit::StateColor::Primary()},
                                        .level = guikit::HeadingLevel::H6,
                                        .separator = guikit::HeadingSeparator::Bottom
                                    });

                                    guikit::Text(
                                        ui,
                                        ui.TrPlural("i18n.files_selected", ctx.i18nItemCount, ctx.i18nItemCount, ctx.i18nFolderName.as_ref()),
                                        {.role = guikit::TextRole::BodyMedium}
                                    );

                                    if (auto subRow = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Alignment::Center, .width = guikit::SizeMode::Stretch})) {
                                        guikit::DatePicker(ui, ctx.i18nSampleDate, {
                                            .mode = guikit::DatePickerMode::Date,
                                            .width = guikit::SizeMode::Stretch
                                        });
                                        guikit::Tag(
                                            ui,
                                            ui.FormatNumber(ctx.i18nSampleAmount, ctx.i18nDecimals),
                                            {.variant = guikit::UiVariant::Info}
                                        );
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                // Live UTF-8 JSON Catalog Hot-Reload
                if (auto card = guikit::Card(ui, {
                    .gap = 10.0f,
                    .padding = guikit::Padding::All(14.0f),
                    .width = guikit::SizeMode::Stretch
                })) {
                    guikit::Heading(ui, {
                        .label = ui.TrOr("i18n.json.heading", "Runtime UTF-8 JSON Catalog Hot-Reload"),
                        .description = ui.TrOr("i18n.json.desc", ""),
                        .badge = {
                            ctx.i18nJsonValid
                                ? ui.TrOr("i18n.json.valid", "JSON Valid")
                                : ui.TrOr("i18n.json.invalid", "JSON Syntax Error"),
                            ctx.i18nJsonValid ? guikit::StateColor::Success() : guikit::StateColor::Danger()
                        },
                        .level = guikit::HeadingLevel::H5
                    });

                    guikit::TextArea(ui, ctx.i18nCustomJson, {
                        .autoHeight = false,
                        .showLineNumbers = true,
                        .monospace = true,
                        .syntax = guikit::SyntaxConfig::Json(),
                        .height = 210.0f
                    });

                    if (auto btnRow = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Alignment::Center})) {
                        if (guikit::Button(ui, {
                            .text = ui.TrOr("i18n.json.apply", "Apply JSON"),
                            .icon = guikit::Icon::Check(),
                            .variant = guikit::UiVariant::Primary
                        }).clicked) {
                            guikit::I18nCatalog nextCat{};
                            if (nextCat.LoadJson(ctx.i18nCustomJson.as_ref())) {
                                ctx.i18nRuntimeCatalog = keel::move(nextCat);
                                ctx.i18nJsonValid = true;
                            } else {
                                ctx.i18nJsonValid = false;
                            }
                        }
                        if (guikit::Button(ui, {
                            .text = ui.TrOr("i18n.json.reset", "Reset Default JSON"),
                            .icon = guikit::Icon::Refresh(),
                            .variant = guikit::UiVariant::Secondary
                        }).clicked) {
                            ctx.i18nCustomJson = keel::String::from(kDefaultSampleJson);
                            ctx.i18nRuntimeCatalog.Clear();
                            ctx.i18nJsonValid = ctx.i18nRuntimeCatalog.LoadJson(ctx.i18nCustomJson.as_ref());
                        }
                    }

                    guikit::Locale runtimeLoc = ui.GetLocale();
                    runtimeLoc.catalog = &ctx.i18nRuntimeCatalog;
                    if (auto jsonZone = ui.Zone({.locale = runtimeLoc})) {
                        if (auto outBox = guikit::Box(ui, {
                            .gap = 8.0f,
                            .padding = guikit::Padding::All(12.0f),
                            .width = guikit::SizeMode::Stretch,
                            .surface = guikit::SurfaceRole::Sunken
                        })) {
                            guikit::Text(
                                ui,
                                ui.Tr("app.welcome", "Operator", runtimeLoc.tag.as_ref()),
                                {.role = guikit::TextRole::TitleMedium}
                            );
                            guikit::Text(
                                ui,
                                ui.TrPlural("app.items", ctx.i18nItemCount, ctx.i18nItemCount),
                                {.role = guikit::TextRole::BodyMedium, .variant = guikit::UiVariant::Primary}
                            );
                            if (auto cRow = guikit::Row(ui, {.gap = 8.0f, .align = guikit::Alignment::Center})) {
                                (void)guikit::Button(ui, {
                                    .text = ui.TrCtx("toolbar", "Run"),
                                    .icon = guikit::Icon::Play(),
                                    .variant = guikit::UiVariant::Primary
                                });
                                guikit::Tag(ui, ui.TrCtx("status", "Run"), {.variant = guikit::UiVariant::Success});
                            }
                        }
                    }
                }
            }
        }
    }
}

keel::String GenerateLocalizationCode(const DemoContext& ctx) {
    static constexpr keel::StaticArray<keel::StringRef, 4> kBuilderFn = {{
        "English",
        "Russian",
        "German",
        "French"
    }};
    const keel::StringRef fnName = kBuilderFn[ctx.shellLocaleIdx < 4u ? ctx.shellLocaleIdx : 0u];

    return keel::format(
R"(#include "guikit/guikit.hpp"

// 1. Load a UTF-8 JSON catalog (or bind a zero-allocation constexpr TranslationEntry[] slice)
guikit::I18nCatalog appCatalog;
appCatalog.LoadJson(jsonBytes);

// 2. Apply root Locale (UiStrings + NumberFormat + DateTimeFormat + CLDR PluralRuleFn + catalog)
win.SetLocale(guikit::Locale::{}(&appCatalog));

// 3. Inside OnRender(guikit::Context& ui):
guikit::Text(ui, ui.Tr("i18n.copy_summary", "{}", "{}"));
guikit::Text(ui, ui.TrPlural("i18n.files_selected", {}, {}, "{}"));

// Context-disambiguated homonyms ("menu|Open" vs "status|Open")
if (guikit::Button(ui, {{.text = ui.TrCtx("menu", "Open")}}).clicked) {{ /* ... */ }}
guikit::Tag(ui, ui.TrCtx("status", "Open"), {{.variant = guikit::UiVariant::Success}});

// Regional DatePicker & SpinBox (accepts both '.' and ',' decimal input)
guikit::SpinBox(ui, amount, {{.step = 12.5}});
guikit::DatePicker(ui, date, {{.mode = guikit::DatePickerMode::DateTime}});
guikit::Text(ui, ui.FormatNumber(amount, {}));

// Scoped subtree locale or orthogonal format overrides (renders side-by-side in the same frame)
if (auto engZone = ui.Zone({{.numberFormat = guikit::NumberFormat{{.decimalSeparator = '.', .groupSeparator = ' '}}}})) {{
    guikit::SpinBox(ui, amount, {{.step = 12.5}});
}}
if (auto subZone = ui.Zone(guikit::Locale::German(&appCatalog))) {{
    guikit::DatePicker(ui, date);
}}
)",
        fnName,
        ctx.i18nFileName.as_ref(),
        ctx.i18nFolderName.as_ref(),
        ctx.i18nItemCount,
        ctx.i18nItemCount,
        ctx.i18nFolderName.as_ref(),
        ctx.i18nDecimals
    );
}

} // namespace guikit::demo
