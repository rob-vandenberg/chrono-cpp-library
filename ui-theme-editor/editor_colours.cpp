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


#include "editor_colours.h"

#include "chrono/look/ui_theme_file.h"
#include "chrono/look/window_colours.h"

// --- Version ------------------------------------------------------------
// editor_colours.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: Initial release: the editor's own colours, from its own UI theme files (D-077)

QColor editorColour(const char* name)
{
    [[maybe_unused]] static const bool isRead = [] {
        chrono::useApplicationColours(QStringLiteral(":/ui-theme-editor/ui-themes/ui-theme-dark.json"),
                                      QStringLiteral(":/ui-theme-editor/ui-themes/ui-theme-light.json"));
        return true;
    }();
    return chrono::coloursOf(nullptr).colour(QStringLiteral("chrono-ui-theme-editor"), QLatin1String(name));
}
