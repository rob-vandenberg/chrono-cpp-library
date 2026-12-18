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
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/sections_window/c_settings_window.h"
#include "chrono/sections_window/pages/c_general_section.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"
#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include <QApplication>
#include <QDir>
#include <QSettings>
#include <QStyleFactory>
#include <QTimer>

#include <cstdio>
#include <vector>

// --- Version ------------------------------------------------------------
// main.cpp 2.1.5

// --- Version history ----------------------------------------------------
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

// What the General page asks of a program: here only kept in its settings.
class ExampleGeneral : public CGeneralProgram
{
public:
    explicit ExampleGeneral(QSettings &settings) : m_settings(settings) {}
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
    void setScale(int percent) override { m_scale = percent; }
    void save() override
    {
        m_settings.setValue(QStringLiteral("general/scale"), m_scale);
        m_settings.setValue(QStringLiteral("general/theme"), static_cast<int>(m_theme));
    }
    QString factoryResetText() const override { return QStringLiteral("Every setting of the example is deleted."); }
    void factoryReset() override { m_settings.clear(); }

private:
    QSettings &m_settings;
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
    chrono::useTheme(chrono::Theme::System);

    // A check keeps its settings in a file of its own, which it deletes at the end.
    const QString file = QDir::temp().filePath(QStringLiteral("chrono-cpp-library-example-%1.ini").arg(QApplication::applicationPid()));
    QSettings settings(isCheck ? file : QDir::home().filePath(QStringLiteral(".config/chrono-cpp-library-example.ini")), QSettings::IniFormat);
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
    // The check: the window opens with its three pages.
    int result = 1;
    QTimer::singleShot(0, &window, [&] {
        result = window.isVisible() && window.sectionCount() == 3 ? 0 : 1;
        std::printf("%s: %d sections\n", result == 0 ? "PASS" : "FAIL", window.sectionCount());
        window.close();
        QApplication::quit();
    });
    QApplication::exec();
    QFile::remove(file);
    return result;
}
