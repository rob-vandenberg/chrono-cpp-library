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
#include "qt_arguments.h"
#include "qt_platform.h"
#include "sample_main_window.h"
#include "sample_settings_window.h"
#include "window_layout.h"

#include "chrono/look/library_look.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QDir>
#include <QSettings>
#include <QStyleFactory>


// --- Version ------------------------------------------------------------
// main.cpp 3.1.15

// --- Version history ----------------------------------------------------
// v3.1.15: The editor brings back the sample windows and closes them with it; on Wayland through Xwayland
// v3.1.14: The first layout, every window keeps its place, click to find
// v3.1.13: Initial release: the UI Theme Editor opens its three windows

// The UI Theme Editor: a sample main window, a sample Settings window and the colour editor, all three at once. Every
// change in the colour editor shows at once in the two samples. `--light` starts with the light UI theme.
int main(int argc, char* argv[])
{
    // No dropdown or menu ever takes the keyboard (README.md): Qt gets -nograb, the program reads its own arguments.
    std::vector<char*> arguments = qtArguments(argc, argv);
    // On Wayland through Xwayland: native Wayland lets no program place its windows (docs/ui-theme-editor.md).
    choosePlatform();
    int count = static_cast<int>(arguments.size()) - 1;
    QApplication application(count, arguments.data());
    const bool startDark = !(argc > 1 && QString::fromLocal8Bit(argv[1]) == QLatin1String("--light"));
    QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    chrono::useLibraryLook();
    chrono::useColours(startDark ? chrono::ColourTable::dark() : chrono::ColourTable::light());

    // Each of the three windows keeps its size and place.
    QSettings settings(QDir::home().filePath(QStringLiteral(".config/chrono-ui-theme-editor.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(startDark);
    // The editor keeps colours that stay readable, whatever is being edited.
    chrono::giveOwnColours(&editor, startDark ? chrono::ColourTable::dark() : chrono::ColourTable::light());
    editor.setWhenChanged([](const chrono::ColourTable& colours) { chrono::useColours(colours); });
    // Its buttons bring the sample windows back; closing it closes them, and with them the program.
    editor.setSampleWindows(&mainWindow, &settingsWindow);
    keepEditorPlace(&editor, settings);
    placeAtFirstStart(&editor, &settingsWindow, &mainWindow);
    // A click on an element of a sample window shows its colours in the editor.
    ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
    // The sample main window in front of the sample Settings window.
    editor.show();
    settingsWindow.show();
    mainWindow.show();
    return QApplication::exec();
}
