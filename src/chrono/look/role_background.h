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

class QWidget;

// --- Version ------------------------------------------------------------
// role_background.h 3.1.35

// --- Version history ----------------------------------------------------
// v3.1.35: New: a widget's background in one colour role (D-022)

namespace chrono {

// Paints the whole of `widget` in `role` of its colours (coloursOf) before the widget paints itself, at every paint, so
// a change of theme shows at once. For a part the palette has no role of its own for: a text box in the field
// background, the sidebar, a preview panel. Called again, the new role replaces the old.
void fillWithRole(QWidget* widget, ColourRole role);

} // namespace chrono
