// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono C++ library, shared by every Chrono program.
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


#include "editor_general.h"

#include "editor_general_section.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/theme.h"
#include "chrono/sections_window/c_preferences_window.h"

#include <QApplication>
#include <QDir>
#include <QEvent>
#include <QFileInfo>
#include <QGuiApplication>
#include <QLibraryInfo>
#include <QStyleHints>

#include <algorithm>

// --- Version ------------------------------------------------------------
// editor_general.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v6.0.82: The window Settings is a CPreferencesWindow (D-075)
// v4.0.57: No setting for "follows …" any more; a kept one is left alone (D-050)
// v4.0.54: The export before a factory reset, over the window that asks (D-047)
// v4.0.53: The color space, HSV or RGB (D-046)
// v3.1.43: Show code names and Show "follows …", kept with the editor's settings (D-032)
// v3.1.24: Kept under "editor/": "general/" never came back from the INI file; its stale sections go
// v3.1.20: Initial release: the UI Theme Editor's own Language, Theme, UI scaling and Factory reset

namespace {

const QString languageKey = QStringLiteral("editor/language");
const QString themeKey = QStringLiteral("editor/theme");
const QString scaleKey = QStringLiteral("editor/scale");
const QString codeNamesKey = QStringLiteral("editor/show-code-names");
const QString spaceKey = QStringLiteral("editor/color-space");

// The file of the theme Custom, named like that of the settings.
QString besideSettings(const QSettings& settings)
{
    const QFileInfo file(settings.fileName());
    return file.dir().filePath(file.completeBaseName() + QStringLiteral("-custom-theme.json"));
}

} // namespace

EditorGeneral::EditorGeneral(QSettings& settings, Hooks hooks)
    : m_settings(settings)
    , m_hooks(std::move(hooks))
    , m_custom(besideSettings(settings), QStringLiteral("UI Theme Editor"))
{
    // Before 3.1.24 these were kept as "general/...", which an INI file writes as a section "[%General]" and reads back
    // as "General/...": never found again, and one more such section at every save. Those sections go.
    m_settings.remove(QStringLiteral("General"));
    const int kept = m_settings.value(themeKey, static_cast<int>(Theme::System)).toInt();
    if (isTheme(kept))
        m_theme = static_cast<Theme>(kept);
    showTheme();
    setScale(m_settings.value(scaleKey, m_scale).toInt());
    const QString keptLanguage = m_settings.value(languageKey).toString();
    if (isKnown(keptLanguage) && keptLanguage != m_language)
        setLanguage(keptLanguage);
    readColourEditor(m_settings);
    // With System the editor follows the desktop when it switches between light and dark.
    QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, &m_receiver, [this] {
        if (m_theme == Theme::System)
            showTheme();
    });
}

QList<CGeneralProgram::Language> EditorGeneral::languages() const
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

void EditorGeneral::setLanguage(const QString& code)
{
    m_language = code;
    QApplication::removeTranslator(&m_qtTexts);
    QApplication::removeTranslator(&m_libraryTexts);
    // US English is written in the code. Another language shows the library's translation where it has one, and Qt's
    // own texts in it; the editor's own words stay English.
    if (code != QLatin1String("en_US")) {
        if (m_libraryTexts.load(QStringLiteral(":/i18n/chrono-cpp-library_%1").arg(code)))
            QApplication::installTranslator(&m_libraryTexts);
        if (m_qtTexts.load(QStringLiteral("qtbase_%1").arg(code), QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
            QApplication::installTranslator(&m_qtTexts);
    }
    QEvent changed(QEvent::LanguageChange);
    QApplication::sendEvent(qApp, &changed);
}

void EditorGeneral::setTheme(Theme theme)
{
    m_theme = theme;
    showTheme();
}

void EditorGeneral::setScale(int percent)
{
    // The look keeps the scaling within its limits and steps.
    chrono::setProgramScale(percent);
    m_scale = chrono::programScale();
}

void EditorGeneral::save()
{
    const QVariant before = m_settings.value(themeKey);
    write(m_settings);
    if (m_custom.isNew())  // its colours could not be kept
        m_settings.setValue(themeKey, before);
}

void EditorGeneral::write(QSettings& settings) const
{
    settings.setValue(scaleKey, m_scale);
    settings.setValue(themeKey, static_cast<int>(m_theme));
    settings.setValue(languageKey, m_language);
    settings.setValue(codeNamesKey, m_showCodeNames);
    settings.setValue(spaceKey, m_space == ColourSpace::Rgb ? QStringLiteral("rgb") : QStringLiteral("hsv"));
}

CGeneralProgram::Values EditorGeneral::read(const QSettings& settings) const
{
    Values values{m_language, m_theme, settings.value(scaleKey, m_scale).toInt()};
    if (const int theme = settings.value(themeKey, static_cast<int>(m_theme)).toInt(); isTheme(theme))
        values.theme = static_cast<Theme>(theme);
    if (const QString language = settings.value(languageKey).toString(); isKnown(language))
        values.language = language;
    return values;
}

void EditorGeneral::readColourEditor(const QSettings& settings)
{
    setCodeNames(settings.value(codeNamesKey, m_showCodeNames).toBool());
    const QString space = settings.value(spaceKey).toString();
    setColourSpace(space == QLatin1String("rgb") ? ColourSpace::Rgb : space == QLatin1String("hsv") ? ColourSpace::Hsv : m_space);
}

bool EditorGeneral::isTheme(int kept) const
{
    return kept >= static_cast<int>(Theme::Light) && (kept < static_cast<int>(Theme::Custom) || (kept == static_cast<int>(Theme::Custom) && m_custom.isThere()));
}

void EditorGeneral::setCodeNames(bool shown)
{
    m_showCodeNames = shown;
    if (m_hooks.showCodeNames)
        m_hooks.showCodeNames(shown);
}

void EditorGeneral::setColourSpace(ColourSpace space)
{
    m_space = space;
    if (m_hooks.useColourSpace)
        m_hooks.useColourSpace(space);
}

QString EditorGeneral::factoryResetText() const
{
    return QStringLiteral("The editor's settings are deleted: the language, the theme, the scaling and the places of "
                          "its windows. The editor starts again. UI theme files are kept.");
}

bool EditorGeneral::exportFirst(QWidget* owner)
{
    if (!m_hooks.exportOver)
        return false;
    m_hooks.exportOver(owner->window());
    return true;
}

void EditorGeneral::factoryReset()
{
    if (m_hooks.mayReset && !m_hooks.mayReset())
        return;
    m_settings.clear();
    m_settings.sync();
    if (m_hooks.restart)
        m_hooks.restart();
}

bool EditorGeneral::isKnown(const QString& code) const
{
    const QList<Language> known = languages();
    return std::any_of(known.cbegin(), known.cend(), [&code](const Language& language) { return language.code == code; });
}

void EditorGeneral::showTheme() const
{
    if (!m_hooks.showTheme)
        return;
    const chrono::Theme look = m_theme == Theme::Light          ? chrono::Theme::Light
                               : m_theme == Theme::Dark         ? chrono::Theme::Dark
                               : m_theme == Theme::HighContrastLight ? chrono::Theme::HighContrastLight
                               : m_theme == Theme::HighContrastDark  ? chrono::Theme::HighContrastDark
                               : m_theme == Theme::Custom            ? chrono::Theme::Custom
                                                                : chrono::Theme::System;
    m_hooks.showTheme(chrono::coloursOf(look));
}

void askFactoryReset(const CSettingsWindow& editorSettings, QWidget* owner)
{
    if (auto* page = qobject_cast<CGeneralSection*>(editorSettings.section(0)))
        page->askFactoryReset(owner);
}

CSettingsWindow* makeEditorSettings(QSettings* settings, EditorGeneral& general, QWidget* parent)
{
    auto* window = new CPreferencesWindow(QStringLiteral("UI Theme Editor"), settings, QSize(760, 520), QSize(760, 420), parent);
    window->addSection(new EditorGeneralSection(general));
    return window;
}
