// SPDX-License-Identifier: AGPL-3.0-only
//
// The example program of the Chrono C++ library: a Settings window with three pages.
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
#include "chrono/sections_window/c_settings_window.h"
#include "chrono/sections_window/pages/c_general_section.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"
#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include <QApplication>
#include <QDir>
#include <QGuiApplication>
#include <QSettings>
#include <QStyleFactory>
#include <QStyleHints>
#include <QTimer>

#include <cstdio>
#include <vector>

// --- Version ------------------------------------------------------------
// main.cpp 2.1.7

// --- Version history ----------------------------------------------------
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
    {
        const int kept = m_settings.value(QStringLiteral("general/theme"), static_cast<int>(Theme::System)).toInt();
        if (kept == static_cast<int>(Theme::Light) || kept == static_cast<int>(Theme::Dark))
            m_theme = static_cast<Theme>(kept);
        chrono::useTheme(lookOf(m_theme));
        setScale(m_settings.value(QStringLiteral("general/scale"), m_scale).toInt());
        // With System the colours follow the desktop when it switches between light and dark.
        QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, &m_receiver, [this] {
            if (m_theme == Theme::System)
                chrono::useTheme(chrono::Theme::System);
        });
    }
    QList<Language> languages() const override { return {{QStringLiteral("en_US"), QStringLiteral("English (United States)")}}; }
    QString language() const override { return QStringLiteral("en_US"); }
    QString defaultLanguage() const override { return QStringLiteral("en_US"); }
    void setLanguage(const QString &) override {}
    Theme theme() const override { return m_theme; }
    void setTheme(Theme theme) override
    {
        m_theme = theme;
        chrono::useTheme(lookOf(theme));
    }
    int scale() const override { return m_scale; }
    void setScale(int percent) override
    {
        // The look keeps the scaling within its limits and steps.
        chrono::setProgramScale(percent);
        m_scale = chrono::programScale();
    }
    void save() override
    {
        m_settings.setValue(QStringLiteral("general/scale"), m_scale);
        m_settings.setValue(QStringLiteral("general/theme"), static_cast<int>(m_theme));
    }
    QString factoryResetText() const override { return QStringLiteral("Every setting of the example is deleted."); }
    void factoryReset() override { m_settings.clear(); }

private:
    QSettings &m_settings;
    QObject m_receiver;  // ends the following of the desktop with this object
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

// The scaling a check starts from: not the 100% of a first start.
constexpr int checkScale = 150;

// Shows the Settings window with its three pages until it is closed. A check opens it, checks it and closes it:
// it gives 0 when the window opened with its three pages in the saved dark theme and scaling.
int showSettingsWindow(QSettings &settings, bool isCheck)
{
    ExampleGeneral general(settings);
    ExampleShortcuts shortcuts;
    CSettingsWindow window(QStringLiteral("Example"), &settings, QSize(760, 600), QSize(760, 600));
    window.addSection(new CGeneralSection(general));
    window.addSection(new CRegionalFormatsSection({.groups = {CRegionalFormats::Group::Date, CRegionalFormats::Group::Numbers}}, settings,
                                                  [](const CRegionalFormats &) {}));
    window.addSection(new CKeyboardShortcutsSection(shortcuts));
    window.show();
    if (!isCheck)
        return QApplication::exec();
    int result = 1;
    QTimer::singleShot(0, &window, [&] {
        const bool isDark = chrono::usesDarkColours() && QApplication::palette().color(QPalette::Window).lightness() < 128;
        const bool isScaled = chrono::programScale() == checkScale;
        result = window.isVisible() && window.sectionCount() == 3 && isDark && isScaled ? 0 : 1;
        std::printf("%d sections, %s theme, scaling %d%%\n", window.sectionCount(), isDark ? "dark" : "not the dark", chrono::programScale());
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
