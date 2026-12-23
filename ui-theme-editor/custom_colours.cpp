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
#include "custom_colours.h"

#include <QPointer>
#include <QSettings>
#include <QStringList>

#include <array>

// --- Version ------------------------------------------------------------
// custom_colours.cpp 7.0.87

// --- Version history ----------------------------------------------------
// v7.0.87: A comment says why this colour stands in the code
// v7.0.84: The custom colours are remembered (D-078)
// v3.1.41: Initial release: the colour picker's custom colours, alpha included (D-030)

namespace {

constexpr int cells = 16;
const QString key = QStringLiteral("colour-picker/custom-colours");

QPointer<QSettings>& kept()
{
    static QPointer<QSettings> settings;
    return settings;
}

std::array<QColor, cells>& colours()
{
    static std::array<QColor, cells> all = [] {
        std::array<QColor, cells> white;
        white.fill(QColor(Qt::white));  // a cell without a colour is white, as in every colour picker
        return white;
    }();
    return all;
}

} // namespace

int customColourCount()
{
    return cells;
}

QColor customColour(int cell)
{
    return cell >= 0 && cell < cells ? colours()[cell] : QColor();
}

void setCustomColour(int cell, const QColor& colour)
{
    if (cell < 0 || cell >= cells)
        return;
    colours()[cell] = colour;
    if (kept() == nullptr)
        return;
    QStringList texts;
    for (const QColor& each : colours())
        texts.append(each.name(QColor::HexArgb));
    kept()->setValue(key, texts);
}

void keepCustomColoursIn(QSettings* settings)
{
    kept() = settings;
    const QStringList texts = settings->value(key).toStringList();
    for (int cell = 0; cell < cells; ++cell) {
        const QColor colour = QColor::fromString(texts.value(cell));
        colours()[cell] = colour.isValid() ? colour : QColor(Qt::white);
    }
}
