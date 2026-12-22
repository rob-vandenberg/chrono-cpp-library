// SPDX-License-Identifier: AGPL-3.0-only
//
// The look of the library: what a program calls once to use it.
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

#include "chrono/look/library_look.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_place.h"
#include "chrono/message_box/c_message_box.h"
#include "chrono/popup_placement/c_popup_placement.h"
#include "chrono/sections_window/c_window_look.h"

#include <QApplication>
#include <QFontDatabase>
#include <QLineEdit>

// --- Version ------------------------------------------------------------
// library_look.cpp 4.0.63

// --- Version history ----------------------------------------------------
// v4.0.63: The icons of the Settings windows follow the background they stand on (D-055)
// v3.1.28: A message box's icon in its Messages colour, of the colours of its window
// v3.0.12: The settings group border comes from the colours of its window
// v1.0.0: Initial release

namespace chrono {

void useLibraryLook()
{
    // The program's text is Noto Sans 10 pt, never the desktop's font or size; the library holds the files.
    for (const char *file : {":/fonts/NotoSans-Regular.ttf", ":/fonts/NotoSans-Bold.ttf", ":/fonts/NotoSansMono-Regular.ttf"})
        QFontDatabase::addApplicationFont(QLatin1String(file));
    QFont font = QApplication::font();
    font.setFamily(QStringLiteral("Noto Sans"));
    constexpr double programPoints = 10.0;
    font.setPointSizeF(programPoints);
    QApplication::setFont(font);
    CMessageBox::setScaling([](int pixels) { return scaledSize(pixels); });
    CMessageBox::setIcons([](CMessageBox::Icon icon, const QWidget* box) {
        const ColourTable& colours = coloursOf(box);
        switch (icon) {
        case CMessageBox::Information:
            return toolbarIconIn(QStringLiteral("message-information"), colours.base(BaseColour::Information));
        case CMessageBox::Warning:
            return toolbarIconIn(QStringLiteral("message-warning"), colours.base(BaseColour::Warning));
        case CMessageBox::Critical:
            return toolbarIconIn(QStringLiteral("message-critical"), colours.base(BaseColour::Critical));
        case CMessageBox::Question:
            return toolbarIconIn(QStringLiteral("message-question"), colours.base(BaseColour::Question));
        case CMessageBox::NoIcon:
            break;
        }
        return QIcon();
    });
    CWindowLook::setParts({
        .scaledSize = [](double size) { return scaledSize(size); },
        .whenScaled = [](QObject *owner, const std::function<void()> &apply) { whenScaled(owner, apply); },
        .frameColour = [](const QWidget *widget) { return coloursOf(widget).colour(ColourRole::GroupBorder); },
        .icon = [](const QString &name) { return toolbarIcon(name); },
        .keepPlace = [](QWidget *window, QSettings &settings, const QString &key, QSize first, QSize smallest) {
            new WindowPlace(window, settings, key, first, smallest);
        },
        .iconOn = [](const QWidget *widget, const QString &name) {
            const bool isField = qobject_cast<const QLineEdit *>(widget) != nullptr;
            return toolbarIconFor(widget, isField ? ColourRole::FieldBackground : ColourRole::ButtonTop, name);
        },
    });
    // Every menu and dropdown list opens inside its window when it fits there.
    CPopupPlacement::install();
}

} // namespace chrono
