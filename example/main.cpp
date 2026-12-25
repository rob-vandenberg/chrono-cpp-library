// SPDX-License-Identifier: AGPL-3.0-only
//
// The example program of the Chrono C++ library: a Preferences window with three pages.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "chrono/regional_formats/c_regional_formats.h"
#include "chrono/look/library_look.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/window_colours.h"
#include "chrono/sections_window/c_preferences_window.h"
#include "chrono/sections_window/pages/c_general_section.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"
#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QGuiApplication>
#include <QLabel>
#include <QLibraryInfo>
#include <QListWidget>
#include <QPushButton>
#include <QSettings>
#include <QStyleFactory>
#include <QStyleHints>
#include <QTimer>
#include <QTranslator>

#include <algorithm>
#include <cstdio>
#include <vector>

// --- Version ------------------------------------------------------------
// main.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.0.88: One Follow the system for the short and the long date (D-081)
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: The window Settings is a CPreferencesWindow (D-075)
// v3.0.12: The dark check asks the colours of the window (coloursOf) instead of usesDarkColours
// v2.2.9: The check tests that the window shows Dutch texts after choosing Nederlands
// v2.2.8: Regional Formats shows every group, the currency and the long date; the legend against the right edge;
//         13 languages, shown at once (the library's catalog where it has the language, else English; the names of
//         days and months) and kept for the next start; the check tests the long date and a change of language
// v2.1.7: The saved scaling is shown at the start and when it changes on the General page; the check tests it
// v2.1.6: The saved theme is shown at the start; with System the theme follows the desktop; the check tests it and
//         leaves no settings file behind (the settings are written before the file is removed)
// v2.1.5: The theme is shown (useTheme), at the start and when it changes on the General page
// v2.0.2: CRegionalFormatsSection in place of CLocalizationSection
// v1.0.0: Initial release

namespace {

// The page's choice of theme as the look knows it.
chrono::Theme lookOf(CGeneralProgram::Theme theme)
{
    switch (theme) {
    case CGeneralProgram::Theme::Light:
        return chrono::Theme::Light;
    case CGeneralProgram::Theme::Dark:
        return chrono::Theme::Dark;
    case CGeneralProgram::Theme::HighContrastLight:
        return chrono::Theme::HighContrastLight;
    case CGeneralProgram::Theme::HighContrastDark:
        return chrono::Theme::HighContrastDark;
    case CGeneralProgram::Theme::Custom:
        return chrono::Theme::Custom;
    case CGeneralProgram::Theme::System:
        break;
    }
    return chrono::Theme::System;
}

// What the General page asks of a program: here only kept in its settings. The theme is shown from the start.
class ExampleGeneral : public CGeneralProgram
{
public:
    explicit ExampleGeneral(QSettings &settings)
        : m_settings(settings)
        , m_custom(besideSettings(settings), QStringLiteral("Example"))
    {
        const int kept = m_settings.value(QStringLiteral("general/theme"), static_cast<int>(Theme::System)).toInt();
        if (isTheme(kept))
            m_theme = static_cast<Theme>(kept);
        chrono::useTheme(lookOf(m_theme));
        setScale(m_settings.value(QStringLiteral("general/scale"), m_scale).toInt());
        const QString keptLanguage = m_settings.value(QStringLiteral("general/language")).toString();
        setLanguage(isKnown(keptLanguage) ? keptLanguage : defaultLanguage());
        // With System the colours follow the desktop when it switches between light and dark.
        QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, &m_receiver, [this] {
            if (m_theme == Theme::System)
                chrono::useTheme(chrono::Theme::System);
        });
    }
    // The languages of the Chrono programs, each named in its own language; every one is shown, with or without a
    // translation of the library's texts.
    QList<Language> languages() const override
    {
        return {{QStringLiteral("da"), QStringLiteral("Dansk")},
                {QStringLiteral("de"), QStringLiteral("Deutsch")},
                {QStringLiteral("en_GB"), QStringLiteral("English (United Kingdom)")},
                {QStringLiteral("en_US"), QStringLiteral("English (United States)")},
                {QStringLiteral("es"), QStringLiteral("Español")},
                {QStringLiteral("fr"), QStringLiteral("Français")},
                {QStringLiteral("it"), QStringLiteral("Italiano")},
                {QStringLiteral("nl"), QStringLiteral("Nederlands")},
                {QStringLiteral("nb"), QStringLiteral("Norsk bokmål")},
                {QStringLiteral("pt_PT"), QStringLiteral("Português (Portugal)")},
                {QStringLiteral("fi"), QStringLiteral("Suomi")},
                {QStringLiteral("sv"), QStringLiteral("Svenska")},
                {QStringLiteral("ja"), QStringLiteral("日本語")}};
    }
    QString language() const override { return m_language; }
    QString defaultLanguage() const override { return QStringLiteral("en_US"); }
    // Shown at once: the names of days and months first, then the texts, whose change tells every window to show
    // them again (with Regional Formats' legend and examples).
    void setLanguage(const QString &code) override
    {
        m_language = code;
        CRegionalFormats::setProgramLanguage(code);
        QApplication::removeTranslator(&m_qtTexts);
        QApplication::removeTranslator(&m_libraryTexts);
        // US English is written in the code. Another language shows the library's translation where it has one, and
        // Qt's own texts in it (the buttons of a message box).
        if (code != QLatin1String("en_US")) {
            if (m_libraryTexts.load(QStringLiteral(":/i18n/chrono-cpp-library_%1").arg(code)))
                QApplication::installTranslator(&m_libraryTexts);
            if (m_qtTexts.load(QStringLiteral("qtbase_%1").arg(code), QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
                QApplication::installTranslator(&m_qtTexts);
        }
        // A language without any translation changes no translator, yet its names of days and months are shown.
        QEvent changed(QEvent::LanguageChange);
        QApplication::sendEvent(qApp, &changed);
    }
    Theme theme() const override { return m_theme; }
    void setTheme(Theme theme) override
    {
        m_theme = theme;
        chrono::useTheme(lookOf(theme));
    }
    CCustomUiTheme &customTheme() override { return m_custom; }
    int scale() const override { return m_scale; }
    void setScale(int percent) override
    {
        // The look keeps the scaling within its limits and steps.
        chrono::setProgramScale(percent);
        m_scale = chrono::programScale();
    }
    // For Export and Import.
    void write(QSettings &settings) const override
    {
        settings.setValue(QStringLiteral("general/scale"), m_scale);
        settings.setValue(QStringLiteral("general/theme"), static_cast<int>(m_theme));
        settings.setValue(QStringLiteral("general/language"), m_language);
    }
    Values read(const QSettings &settings) const override
    {
        Values values{m_language, m_theme, m_scale};
        if (const int theme = settings.value(QStringLiteral("general/theme"), static_cast<int>(m_theme)).toInt(); isTheme(theme))
            values.theme = static_cast<Theme>(theme);
        values.scale = settings.value(QStringLiteral("general/scale"), m_scale).toInt();
        if (const QString language = settings.value(QStringLiteral("general/language")).toString(); isKnown(language))
            values.language = language;
        return values;
    }
    void save() override
    {
        const QVariant before = m_settings.value(QStringLiteral("general/theme"));
        write(m_settings);
        if (m_custom.isNew())  // its colours could not be kept
            m_settings.setValue(QStringLiteral("general/theme"), before);
    }
    QString factoryResetText() const override { return QStringLiteral("Every setting of the example is deleted."); }
    void factoryReset() override { m_settings.clear(); }

private:
    // The file of the theme Custom, named like that of the settings.
    static QString besideSettings(const QSettings &settings)
    {
        const QFileInfo file(settings.fileName());
        return file.dir().filePath(file.completeBaseName() + QStringLiteral("-custom-theme.json"));
    }

    // Custom only with colours.
    bool isTheme(int kept) const
    {
        return kept >= static_cast<int>(Theme::Light) && (kept < static_cast<int>(Theme::Custom) || (kept == static_cast<int>(Theme::Custom) && m_custom.isThere()));
    }

    bool isKnown(const QString &code) const
    {
        const QList<Language> known = languages();
        return std::any_of(known.cbegin(), known.cend(), [&code](const Language &language) { return language.code == code; });
    }

    QSettings &m_settings;
    CCustomUiTheme m_custom;
    QObject m_receiver;  // ends the following of the desktop with this object
    QTranslator m_libraryTexts;
    QTranslator m_qtTexts;
    QString m_language = QStringLiteral("en_US");
    Theme m_theme = Theme::System;
    int m_scale = 100;
};

// What the Keyboard shortcuts page asks of a program: its commands and their keys.
class ExampleShortcuts : public CShortcutProgram
{
public:
    QList<Action> actions() const override
    {
        return {{.id = QStringLiteral("open"), .group = QStringLiteral("File"), .name = QStringLiteral("Open...")},
                {.id = QStringLiteral("save"), .group = QStringLiteral("File"), .name = QStringLiteral("Save")},
                {.id = QStringLiteral("quit"), .group = QStringLiteral("File"), .name = QStringLiteral("Quit")}};
    }
    QList<QKeySequence> keys(const QString &id) const override { return m_keys.contains(id) ? m_keys.value(id) : defaultKeys(id); }
    QList<QKeySequence> defaultKeys(const QString &id) const override
    {
        if (id == QLatin1String("open"))
            return {QKeySequence(QStringLiteral("Ctrl+O"))};
        if (id == QLatin1String("save"))
            return {QKeySequence(QStringLiteral("Ctrl+S"))};
        return {QKeySequence(QStringLiteral("Ctrl+Q"))};
    }
    void setKeys(const Keys &keys) override { m_keys = keys; }
    void saveKeys() override {}

private:
    Keys m_keys;
};

// The scaling and the language a check starts from: not the 100% and US English of a first start.
constexpr int checkScale = 150;
const QString checkLanguage = QStringLiteral("de");

// Every text the window shows: its labels, buttons and lists.
QStringList shownTexts(const QWidget &window)
{
    QStringList texts;
    for (const QLabel *label : window.findChildren<QLabel *>())
        texts << label->text();
    for (const QAbstractButton *button : window.findChildren<QAbstractButton *>())
        texts << button->text();
    for (const QListWidget *list : window.findChildren<QListWidget *>())
        for (int row = 0; row < list->count(); ++row)
            texts << list->item(row)->text();
    return texts;
}

// The texts of Regional Formats' legend.
QStringList legendTexts(const CRegionalFormatsSection &formats)
{
    QStringList texts;
    for (const QLabel *label : formats.legend()->findChildren<QLabel *>())
        texts << label->text();
    return texts;
}

// Shows the Preferences window with its three pages until it is closed. A check opens it, checks it and closes it:
// it gives 0 when the window opened with its three pages in the saved dark theme, scaling and language, and shows and
// keeps another language at once.
int showSettingsWindow(QSettings &settings, bool isCheck)
{
    ExampleGeneral general(settings);
    ExampleShortcuts shortcuts;
    CPreferencesWindow window(QStringLiteral("Example"), &settings, QSize(760, 600), QSize(760, 600));
    auto *generalPage = new CGeneralSection(general);
    window.addSection(generalPage);
    // Every group and every option of the library, so each can be tried here.
    auto *formats = new CRegionalFormatsSection({.groups = {CRegionalFormats::Group::Date, CRegionalFormats::Group::Time, CRegionalFormats::Group::Numbers,
                                                            CRegionalFormats::Group::FirstDay, CRegionalFormats::Group::Measurement,
                                                            CRegionalFormats::Group::Temperature},
                                                 .hasCurrency = true,
                                                 .hasLongDate = true},
                                                settings, [](const CRegionalFormats &) {});
    window.addSection(formats);
    window.addSection(new CKeyboardShortcutsSection(shortcuts));
    window.show();
    if (!isCheck)
        return QApplication::exec();
    int result = 1;
    QTimer::singleShot(0, &window, [&] {
        const bool isDark = chrono::coloursOf(&window).isDark() && QApplication::palette().color(QPalette::Window).lightness() < 128;
        const bool isScaled = chrono::programScale() == checkScale;
        const bool hasLongDate = formats->longDateFormat() != nullptr && formats->followSystem(CRegionalFormats::Group::LongDate) == nullptr && formats->currency() != nullptr;
        // Started in the saved German; Dutch, chosen on the General page, is shown at once and kept with Apply.
        const bool isGerman = general.language() == checkLanguage && legendTexts(*formats).contains(QStringLiteral("Montag"));
        QComboBox *languages = generalPage->languageList();
        const int dutch = languages->findData(QStringLiteral("nl"));
        languages->setCurrentIndex(dutch);
        emit languages->activated(dutch);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::LanguageChange);  // Qt hands the change to each window
        const QStringList shown = shownTexts(window);
        const bool isShown = legendTexts(*formats).contains(QStringLiteral("maandag")) && shown.contains(QStringLiteral("Toepassen"))
                             && shown.contains(QStringLiteral("Landinstellingen")) && shown.contains(QStringLiteral("Volgorde"));
        window.applyButton()->click();
        const bool isDutch = isShown && languages->count() == 13
                             && settings.value(QStringLiteral("general/language")).toString() == QLatin1String("nl");
        result = window.isVisible() && window.sectionCount() == 3 && isDark && isScaled && hasLongDate && isGerman && isDutch ? 0 : 1;
        std::printf("%d sections, %s theme, scaling %d%%, %s, %s\n", window.sectionCount(), isDark ? "dark" : "not the dark", chrono::programScale(),
                    hasLongDate ? "long date and currency shown" : "the long date or the currency missing",
                    isGerman && isDutch ? "German at the start, Dutch texts and names at once and kept" : "the language is wrong");
        window.close();
        QApplication::quit();
    });
    QApplication::exec();
    return result;
}

} // namespace

int main(int argc, char *argv[])
{
    // No dropdown or menu ever takes the keyboard (README.md): Qt gets -nograb, the program reads its own arguments.
    std::vector<char *> arguments(argv, argv + argc);
    static char noGrab[] = "-nograb";
    arguments.push_back(noGrab);
    int count = static_cast<int>(arguments.size());
    QApplication application(count, arguments.data());
    const bool isCheck = argc > 1 && QString::fromLocal8Bit(argv[1]) == QLatin1String("--check");
    QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    chrono::useLibraryLook();

    // A check keeps its settings in a file of its own, which it deletes at the end.
    const QString file = QDir::temp().filePath(QStringLiteral("chrono-cpp-library-example-%1.ini").arg(QApplication::applicationPid()));
    int result = 0;
    {
        QSettings settings(isCheck ? file : QDir::home().filePath(QStringLiteral(".config/chrono-cpp-library-example.ini")), QSettings::IniFormat);
        if (isCheck) {  // the check starts from a saved dark theme and a saved scaling
            settings.setValue(QStringLiteral("general/theme"), static_cast<int>(CGeneralProgram::Theme::Dark));
            settings.setValue(QStringLiteral("general/scale"), checkScale);
            settings.setValue(QStringLiteral("general/language"), checkLanguage);
        }
        result = showSettingsWindow(settings, isCheck);
    }  // the settings are written here, so the file of a check is removed only after its last write
    if (!isCheck)
        return result;
    QFile::remove(file);
    const bool isGone = !QFile::exists(file);
    std::printf("%s: the window%s, its settings file %s\n", result == 0 && isGone ? "PASS" : "FAIL", result == 0 ? " is right" : " is wrong",
                isGone ? "removed" : "left behind");
    return result == 0 && isGone ? 0 : 1;
}
