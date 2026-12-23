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

#include <QComboBox>

// --- Version ------------------------------------------------------------
// follow_picker.h 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: The theme of an application (D-082)
// v4.0.67: The patches can be shown again (D-059)
// v4.0.57: Only a comment: the word "follows" is gone (D-050)
// v4.0.52: Initial release: the dropdown with the base colour a colour follows (D-045)

// The dropdown with the base colour a colour follows: the base colours, each with a patch of its colour, in the groups of the Base colours
// section, whose names cannot be chosen. For a gradient, the three gradients alone.
class FollowPicker : public QComboBox
{
    Q_OBJECT

public:
    // The colours and the link shown are those of `table` for `role`; for a gradient, `role` is its top.
    FollowPicker(const chrono::ColourTable& table, chrono::ColourRole role, QWidget* parent);
    // The same for a colour that follows `followed`; a colour of an application is no role (D-082).
    FollowPicker(const chrono::ColourTable& table, chrono::BaseColour followed, QWidget* parent);

    // The base colour chosen; for a gradient, its top.
    chrono::BaseColour chosen() const;
    // The patches again, when a base colour of `table` changed.
    void showColours(const chrono::ColourTable& table);

protected:
    // The wheel scrolls the page, and never changes the choice.
    void wheelEvent(QWheelEvent* event) override;
};
