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

// --- Version ------------------------------------------------------------
// vs_code_ui_colours.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: New: the themes of VS Code, whose colors can be the theme Custom (D-085)

namespace chrono {

struct VsCodeTheme;

// The colors of the interface in a color theme of VS Code, as a UI theme of a Chrono program and back.
namespace vs_code_ui_colours {

// Whether the theme says anything about the interface.
bool areIn(const VsCodeTheme &theme);
// What the theme lacks is as VS Code shows it without that (vs_code_colours.h). A text that is below 3:1 on its background is made readable.
ColourTable from(const VsCodeTheme &theme);
void addTo(VsCodeTheme &result, const ColourTable &colors);

} // namespace vs_code_ui_colours

} // namespace chrono
