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

#include <QColor>
#include <QLineEdit>

#include <optional>

// --- Version ------------------------------------------------------------
// colour_code_field.h 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the HTML field of the colour picker, with #rrggbbaa (D-030)

// The colour as code, in the theme files' form (D-030). Takes #rrggbbaa, #rrggbb and #rgb, with or without "#", in
// either case, spaces around ignored; #rrggbb and #rgb are opaque.
std::optional<QColor> colourFromCode(const QString& code);

// The HTML field of the colour picker. It shows the picked colour as the theme files write it; a complete code typed or
// pasted is picked at once; an incomplete one changes nothing, and leaving the field or Enter puts the code back.
class ColourCodeField : public QLineEdit
{
    Q_OBJECT

public:
    explicit ColourCodeField(QWidget* parent = nullptr);

    // Without a signal.
    void setColour(const QColor& colour);

signals:
    void colourTyped(const QColor& colour);

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;

private:
    void showColour();

    QColor m_colour;
};
