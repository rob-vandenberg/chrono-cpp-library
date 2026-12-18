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

#include "chrono/look/toolbar_icon.h"

#include <QApplication>
#include <QFile>
#include <QPalette>

// --- Version ------------------------------------------------------------
// toolbar_icon.cpp 1.0.0

// --- Version history ----------------------------------------------------
// v1.0.0: Moved into the Chrono C++ library
// v0.2.99: An icon for a background of its own
// v0.0.6: Copied from Chrono IP Scanner 0.0.3

namespace chrono {

QIcon toolbarIcon(const QString& name)
{
    return toolbarIconOn(QApplication::palette().color(QPalette::Window), name);
}

QIcon toolbarIconOn(const QColor& background, const QString& name, const QColor& chosen)
{
    const auto fileOn = [&name](const QColor& color) {
        const QString shade = color.lightness() < 128 ? QStringLiteral("dark") : QStringLiteral("light");
        // The program's own icon of that name, or else the library's.
        const QString own = QStringLiteral(":/art/icons-%1/%2.svg").arg(shade, name);
        return QFile::exists(own) ? own : QStringLiteral(":/chrono/icons-%1/%2.svg").arg(shade, name);
    };
    QIcon icon(fileOn(background));
    if (chosen.isValid())
        icon.addFile(fileOn(chosen), {}, QIcon::Selected);
    return icon;
}

} // namespace chrono
