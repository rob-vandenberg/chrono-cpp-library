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


#include "more_button.h"

#include "round_button.h"
#include "sample_menus.h"

#include "chrono/look/toolbar_icon.h"

#include <QMenu>
#include <QToolButton>

// --- Version ------------------------------------------------------------
// more_button.cpp 4.0.61

// --- Version history ----------------------------------------------------
// v4.0.61: The items that do nothing leave their menu open (D-053)
// v3.1.26: A round button, in the circle colours of the (i)
// v3.1.25: Initial release: the 3-dot menu button of both sample windows

QToolButton* makeMoreButton(QWidget* parent)
{
    // Round like the (i), in the same circle colours.
    auto* more = new RoundButton(parent);
    more->setObjectName(QStringLiteral("more"));
    more->setIcon(chrono::toolbarIcon(QStringLiteral("toolbar-more")));
    more->setAutoRaise(true);
    more->setToolTip(QStringLiteral("More"));
    more->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(more);
    doesNothing(menu->addAction(QStringLiteral("Export...")));
    doesNothing(menu->addAction(QStringLiteral("Import...")));
    more->setMenu(menu);
    return more;
}
