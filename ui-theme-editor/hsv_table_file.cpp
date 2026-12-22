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

#include "hsv_table_file.h"

#include "edited_theme.h"
#include "chrono/look/ui_theme_file.h"

#include <QFile>
#include <QJsonDocument>

// --- Version ------------------------------------------------------------
// hsv_table_file.cpp 4.0.53

// --- Version history ----------------------------------------------------
// v4.0.53: Initial release: the HSV table and the color space in a UI theme file (D-046)

using chrono::BaseColour;
using chrono::ColourRole;

namespace {

const QLatin1String hsvPart("hsv");
const QLatin1String spaceField("color-space");

// The file's "ui-theme"; empty for a file that is no JSON or cannot be read.
QJsonObject themeIn(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QByteArray content = file.readAll();
    // Some editors put a mark in front of UTF-8 text.
    if (content.startsWith("\xEF\xBB\xBF"))
        content.remove(0, 3);
    return QJsonDocument::fromJson(content).object().value(QLatin1String(chrono::uiThemeSection)).toObject();
}

} // namespace

ThemeFileSpaces spacesOf(const QString& path)
{
    const QJsonObject theme = themeIn(path);
    ThemeFileSpaces spaces;
    spaces.hasHsvTable = theme.value(hsvPart).isObject();
    const QString savedIn = theme.value(spaceField).toString();
    if (savedIn == QLatin1String("hsv"))
        spaces.savedIn = ColourSpace::Hsv;
    else if (savedIn == QLatin1String("rgb"))
        spaces.savedIn = ColourSpace::Rgb;
    return spaces;
}

bool readHsvTable(const QString& path, ColourSpace chosen, EditedTheme& theme, QString* problem)
{
    const QJsonValue part = themeIn(path).value(hsvPart);
    if (!part.isObject())
        return true;
    const QJsonObject bases = part.toObject().value(QLatin1String("base")).toObject();
    const QJsonObject own = part.toObject().value(QLatin1String("own")).toObject();
    const bool isChosen = chosen == ColourSpace::Hsv;
    const auto wrong = [&](const char* kind, const QString& name, const QJsonValue& value) {
        *problem = QStringLiteral("%1: \"hsv.%2.%3 = %4\" is not a UI theme value.")
                       .arg(path, QLatin1String(kind), name, value.toVariant().toString());
        return false;
    };
    for (auto entry = bases.begin(); entry != bases.end(); ++entry) {
        const std::optional<BaseColour> base = chrono::baseColourFromKey(entry.key());
        if (!base)
            continue;
        const std::optional<HsvColour> colour = HsvColour::fromText(entry.value().toString());
        if (!colour && isChosen)
            return wrong("base", entry.key(), entry.value());
        if (colour && (isChosen || colour->colour() == theme.base(*base)))
            theme.setBase(*base, *colour);
    }
    if (isChosen) {
        for (int i = 0; i < chrono::colourRoleCount; ++i)
            theme.clearColour(static_cast<ColourRole>(i));
    }
    for (auto entry = own.begin(); entry != own.end(); ++entry) {
        const std::optional<ColourRole> role = chrono::colourRoleFromKey(entry.key());
        if (!role)
            continue;
        const std::optional<HsvColour> colour = HsvColour::fromText(entry.value().toString());
        if (!colour && isChosen)
            return wrong("own", entry.key(), entry.value());
        if (colour && (isChosen || colour->colour() == theme.ownColour(*role)))
            theme.setColour(*role, *colour);
    }
    return true;
}

QJsonObject hsvParts(const EditedTheme& theme, ColourSpace savedIn)
{
    QJsonObject bases;
    for (int i = 0; i < chrono::baseColourCount; ++i) {
        const auto base = static_cast<BaseColour>(i);
        bases.insert(chrono::baseColourKey(base), theme.baseHsv(base).text());
    }
    QJsonObject own;
    for (int i = 0; i < chrono::colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        if (theme.ownColour(role).isValid())
            own.insert(chrono::colourRoleKey(role), theme.roleHsv(role).text());
    }
    return {{spaceField, savedIn == ColourSpace::Hsv ? QStringLiteral("hsv") : QStringLiteral("rgb")},
            {hsvPart, QJsonObject{{QStringLiteral("base"), bases}, {QStringLiteral("own"), own}}}};
}
