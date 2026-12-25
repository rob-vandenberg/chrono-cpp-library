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


#include "click_to_find.h"
#include "colour_editor_window.h"
#include "custom_colours.h"
#include "editor_general.h"
#include "last_themes.h"
#include "qt_arguments.h"
#include "qt_platform.h"
#include "sample_main_window.h"
#include "sample_menus.h"
#include "sample_settings_window.h"
#include "window_layout.h"

#include "chrono/import_export/c_import_export.h"
#include "chrono/look/library_look.h"
#include "chrono/look/window_centring.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/window_colours.h"
#include "chrono/sections_window/c_settings_window.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QSettings>
#include <QStyleFactory>

#include <memory>


// --- Version ------------------------------------------------------------
// main.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.0.85: The window is called Preferences (D-079)
// v7.0.84: The custom colours of the colour picker are remembered (D-078)
// v7.0.83: Files with clear names and places (D-076)
// v5.1.75: The dialog boxes of the sample Settings window open on the sample main window (D-070)
// v4.0.66: It starts on the side in use the last time, with the last theme of that side (D-058)
// v4.0.61: The open menus and dropdown lists of the sample windows stay open (D-053)
// v4.0.57: Only the code names can be hidden (D-050)
// v4.0.54: The menu bar's Factory reset; the places of the colour picker and the file windows (D-047)
// v4.0.53: The color space, HSV or RGB (D-046)
// v3.1.43: The editor shows or hides the code names and the "follows …" texts as its settings say (D-032)
// v3.1.20: The cogwheel opens the editor's own Settings window; a factory reset starts the editor again
// v3.1.15: The editor brings back the sample windows and closes them with it; on Wayland through Xwayland
// v3.1.14: The first layout, every window keeps its place, click to find
// v3.1.13: Initial release: the UI Theme Editor opens its three windows

// The UI Theme Editor: a sample main window, a sample Preferences window and the colour editor, all three at once. Every
// change in the colour editor shows at once in the two samples. `--light` starts on Light.
int main(int argc, char* argv[])
{
    // No dropdown or menu ever takes the keyboard (README.md): Qt gets -nograb, the program reads its own arguments.
    std::vector<char*> arguments = qtArguments(argc, argv);
    // On Wayland through Xwayland: native Wayland lets no program place its windows (docs/ui-theme-editor.md).
    choosePlatform();
    int count = static_cast<int>(arguments.size()) - 1;
    QApplication application(count, arguments.data());
    const bool startLight = argc > 1 && QString::fromLocal8Bit(argv[1]) == QLatin1String("--light");
    QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    chrono::useLibraryLook();

    // Each of the three windows keeps its size and place.
    const QString settingsFile = QDir::home().filePath(QStringLiteral(".config/chrono-ui-theme-editor.ini"));
    bool startAgain = false;
    int result = 0;
    {
        QSettings settings(settingsFile, QSettings::IniFormat);
        // On the side in use the last time; `--light` on Light.
        const bool startDark = !startLight && LastThemes(settings).isDark();
        chrono::useColours(startDark ? chrono::ColourTable::dark() : chrono::ColourTable::light());
        SampleMainWindow mainWindow(settings);
        SampleSettingsWindow settingsWindow(&settings);
        // Without a parent; a dialog box of it opens in the middle of the sample main window.
        chrono::setMainWindowOf(&settingsWindow, &mainWindow);
        ColourEditorWindow editor(startDark);
        std::unique_ptr<CSettingsWindow> editorSettings;
        // The editor's own Language, Theme and UI scaling; its theme gives the editor's own windows colours that stay
        // readable, whatever is being edited.
        EditorGeneral general(settings,
                              {.showTheme =
                                   [&editor, &editorSettings](const chrono::ColourTable& colours) {
                                       chrono::giveOwnColours(&editor, colours);
                                       if (editorSettings)
                                           chrono::giveOwnColours(editorSettings.get(), colours);
                                   },
                               .mayReset = [&editor] { return editor.settleUnsavedChanges(); },
                               .restart =
                                   [&startAgain] {
                                       startAgain = true;
                                       QApplication::exit(0);
                                   },
                               .showCodeNames = [&editor](bool shown) { editor.showCodeNames(shown); },
                               .useColourSpace = [&editor](ColourSpace space) { editor.setColourSpace(space); },
                               .exportOver = [&editorSettings](QWidget* owner) { editorSettings->importExport().exportFile(owner); }});
        editorSettings.reset(makeEditorSettings(&settings, general));
        chrono::giveOwnColours(editorSettings.get(), chrono::coloursOf(&editor));
        editor.setEditorSettings(editorSettings.get());
        // The same warning as on its General page, over the editor.
        editor.setFactoryReset([&editor, &editorSettings] { askFactoryReset(*editorSettings, &editor); });
        editor.keepPlacesIn(&settings);
        keepCustomColoursIn(&settings);
        editor.setWhenChanged([](const chrono::ColourTable& colours) { chrono::useColours(colours); });
        // The last theme of that side, before the windows show (D-058).
        editor.rememberThemesIn(&settings);
        // Its View menu brings the sample windows back; closing it closes them, and with them the program.
        editor.setSampleWindows(&mainWindow, &settingsWindow);
        keepEditorPlace(&editor, settings);
        placeAtFirstStart(&editor, &settingsWindow, &mainWindow);
        // Their menus and dropdown lists stay open while the person works in the editor. Made before the click to find,
        // which so sees every click first.
        const SampleMenus sampleMenus({&mainWindow, &settingsWindow});
        // A click on an element of a sample window shows its colours in the editor.
        ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
        // The sample main window in front of the sample Preferences window.
        editor.show();
        settingsWindow.show();
        mainWindow.show();
        // No such theme: the Open window, over the windows on screen.
        QMetaObject::invokeMethod(&editor, &ColourEditorWindow::askForMissingTheme, Qt::QueuedConnection);
        result = QApplication::exec();
        // Its General page uses `general`: the window goes first.
        editorSettings.reset();
    }
    // A factory reset: with every window gone, so none writes its place again, the settings file goes and the editor
    // starts again with the arguments it was given.
    if (startAgain) {
        QFile::remove(settingsFile);
        QStringList given;
        for (int i = 1; i < argc; ++i)
            given.append(QString::fromLocal8Bit(argv[i]));
        QProcess::startDetached(QCoreApplication::applicationFilePath(), given);
    }
    return result;
}
