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


#pragma once

#include "chrono/look/colour_table.h"

#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// ui_theme_file.h 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: New: UI theme files, Load and Save; the built-in themes are such files

namespace chrono {

// A UI theme file is a text file of sections; the UI theme is in its own section, so the file can hold other
// sections too, such as an editor theme:
//
//   [ui-theme]
//   program = Chrono UI Theme Editor     the program that saved it
//   version = 3.1.13                     and its version
//   theme = dark                         dark or light
//   base.accent = #3daee9                a base colour
//   role.button_top = raised +9          a role: a base colour, or a shade of one ("-50" is darker)
//   own.focus_ring = #ff0000             a colour a role was given alone
//   group.search/found = #00ff00         a colour a role of a program's own group was given alone
//
// Lines starting with # or ; are comments. Names the library does not know are left alone, for later versions.
inline constexpr const char* uiThemeSection = "ui-theme";

// Puts the file's colours on the table. False, with the reason in words, for a file that cannot be read or holds no
// UI theme or a wrong value; the table may then be partly changed.
bool readUiTheme(const QString& path, ColourTable& table, QString* problem);

// The UI theme of the file: the built-in dark or light theme it names, with the file's colours on it.
std::optional<ColourTable> loadUiTheme(const QString& path, QString* problem);

// Saves the table as the file's UI theme, keeping the file's other sections. False, with the reason in words, when it
// cannot be written; the file is then as it was.
bool saveUiTheme(const QString& path, const ColourTable& table, const QString& program, const QString& version,
                 QString* problem);

} // namespace chrono
