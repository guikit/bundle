#include "../demo_context.hpp"

#include "demo_shell_de.hpp"
#include "demo_shell_en.hpp"
#include "demo_shell_fr.hpp"
#include "demo_shell_ru.hpp"
#include "theme_studio_de.hpp"
#include "theme_studio_en.hpp"
#include "theme_studio_fr.hpp"
#include "theme_studio_ru.hpp"

namespace guikit::demo {

static_assert(guikit::ValidateCatalogSchema(locales::kTsEn), "kTsEn contains empty or duplicate keys");
static_assert(guikit::ValidateCatalogParity(locales::kTsEn, locales::kTsRu), "kTsRu key set out of sync with kTsEn");
static_assert(guikit::ValidateCatalogParity(locales::kTsEn, locales::kTsDe), "kTsDe key set out of sync with kTsEn");
static_assert(guikit::ValidateCatalogParity(locales::kTsEn, locales::kTsFr), "kTsFr key set out of sync with kTsEn");

static_assert(guikit::ValidateCatalogSchema(locales::kDemoEn), "kDemoEn contains empty or duplicate keys");
static_assert(guikit::ValidateCatalogParity(locales::kDemoEn, locales::kDemoRu), "kDemoRu key set out of sync with kDemoEn");
static_assert(guikit::ValidateCatalogParity(locales::kDemoEn, locales::kDemoDe), "kDemoDe key set out of sync with kDemoEn");
static_assert(guikit::ValidateCatalogParity(locales::kDemoEn, locales::kDemoFr), "kDemoFr key set out of sync with kDemoEn");

static_assert(guikit::ValidatePluralCatalogSchema(locales::kDemoPluralsEn), "kDemoPluralsEn contains empty or duplicate keys");
static_assert(guikit::ValidatePluralCatalogParity(locales::kDemoPluralsEn, locales::kDemoPluralsRu), "kDemoPluralsRu key set out of sync with kDemoPluralsEn");
static_assert(guikit::ValidatePluralCatalogParity(locales::kDemoPluralsEn, locales::kDemoPluralsDe), "kDemoPluralsDe key set out of sync with kDemoPluralsEn");
static_assert(guikit::ValidatePluralCatalogParity(locales::kDemoPluralsEn, locales::kDemoPluralsFr), "kDemoPluralsFr key set out of sync with kDemoPluralsEn");

const guikit::I18nCatalog& GetThemeStudioCatalog(guikit::BuiltinLocale locale) noexcept {
    static const guikit::I18nCatalog s_en(locales::kTsEn);
    static const guikit::I18nCatalog s_ru(locales::kTsRu, {}, &s_en);
    static const guikit::I18nCatalog s_de(locales::kTsDe, {}, &s_en);
    static const guikit::I18nCatalog s_fr(locales::kTsFr, {}, &s_en);

    switch (locale) {
        case guikit::BuiltinLocale::Russian: return s_ru;
        case guikit::BuiltinLocale::German:  return s_de;
        case guikit::BuiltinLocale::French:  return s_fr;
        case guikit::BuiltinLocale::English:
        case guikit::BuiltinLocale::Count:
        default:                             return s_en;
    }
}

const guikit::I18nCatalog& GetDemoShellCatalog(guikit::BuiltinLocale locale) noexcept {
    static const guikit::I18nCatalog s_en(locales::kDemoEn, locales::kDemoPluralsEn, &GetThemeStudioCatalog(guikit::BuiltinLocale::English));
    static const guikit::I18nCatalog s_ru(locales::kDemoRu, locales::kDemoPluralsRu, &GetThemeStudioCatalog(guikit::BuiltinLocale::Russian));
    static const guikit::I18nCatalog s_de(locales::kDemoDe, locales::kDemoPluralsDe, &GetThemeStudioCatalog(guikit::BuiltinLocale::German));
    static const guikit::I18nCatalog s_fr(locales::kDemoFr, locales::kDemoPluralsFr, &GetThemeStudioCatalog(guikit::BuiltinLocale::French));

    switch (locale) {
        case guikit::BuiltinLocale::Russian: return s_ru;
        case guikit::BuiltinLocale::German:  return s_de;
        case guikit::BuiltinLocale::French:  return s_fr;
        case guikit::BuiltinLocale::English:
        case guikit::BuiltinLocale::Count:
        default:                             return s_en;
    }
}

} // namespace guikit::demo
