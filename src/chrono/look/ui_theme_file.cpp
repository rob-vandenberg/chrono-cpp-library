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


#include "chrono/look/ui_theme_file.h"

#include <QFile>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStringList>

// --- Version ------------------------------------------------------------
// ui_theme_file.cpp 3.1.49

// --- Version history ----------------------------------------------------
// v3.1.49: An older file's pressed colour goes to both colours of a pressed button (D-042)
// v3.1.46: An older file's indicator_inside, indicator_mark and indicator_border go to the states of a tick box
//          and a radio button (D-035)
// v3.1.44: An older file's text_in_fields gives its colour to FieldText and ListText both (D-033)
// v3.1.26: Base colours and own colours only; an older file's role colour becomes an own colour where it differs
//          from its base; shades are left alone; colours with opacity, #rrggbbaa
// v3.1.16: Every role saved as a plain colour; a role read as a colour or a shade
// v3.1.13: New: UI theme files, Load and Save; the built-in themes are such files

namespace chrono {

namespace {

// The key of the one border of tick boxes and radio buttons in a file from before 3.1.46.
constexpr const char* oldIndicatorBorder = "indicator_border";

struct Line {
    int number;
    QString key;
    QString value;
};

QString sectionHeader()
{
    return QLatin1Char('[') + QLatin1String(uiThemeSection) + QLatin1Char(']');
}

bool isComment(const QString& trimmed)
{
    return trimmed.isEmpty() || trimmed.startsWith(QLatin1Char('#')) || trimmed.startsWith(QLatin1Char(';'));
}

bool isSectionHeader(const QString& trimmed)
{
    return trimmed.startsWith(QLatin1Char('[')) && trimmed.endsWith(QLatin1Char(']'));
}

std::optional<QString> readText(const QString& path, QString* problem)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        *problem = QStringLiteral("%1 cannot be read: %2").arg(path, file.errorString());
        return std::nullopt;
    }
    return QString::fromUtf8(file.readAll());
}

// The key = value lines of the UI theme section; nothing when the file has no such section.
std::optional<QList<Line>> sectionLines(const QString& text)
{
    std::optional<QList<Line>> lines;
    bool inside = false;
    const QStringList all = text.split(QLatin1Char('\n'));
    for (int i = 0; i < all.size(); ++i) {
        const QString trimmed = all.at(i).trimmed();
        if (isSectionHeader(trimmed)) {
            inside = trimmed == sectionHeader();
            if (inside && !lines)
                lines = QList<Line>();
            continue;
        }
        if (!inside || isComment(trimmed))
            continue;
        const qsizetype equals = trimmed.indexOf(QLatin1Char('='));
        if (equals < 0)
            lines->append({i + 1, trimmed, QString()});
        else
            lines->append({i + 1, trimmed.left(equals).trimmed(), trimmed.mid(equals + 1).trimmed()});
    }
    return lines;
}

// "#rrggbb", or "#rrggbbaa" with the opacity last (Qt's own order is #aarrggbb).
std::optional<QColor> colourOf(const QString& value)
{
    static const QRegularExpression hex(QStringLiteral("^#[0-9a-fA-F]{6}([0-9a-fA-F]{2})?$"));
    if (!hex.match(value).hasMatch())
        return std::nullopt;
    QColor colour(value.left(7));
    if (value.size() == 9)
        colour.setAlpha(value.mid(7).toInt(nullptr, 16));
    return colour;
}

// The shade of an older file: "raised", "raised +9", "accent -50", "black".
bool isOldShade(const QString& value)
{
    static const QRegularExpression shade(QStringLiteral("^([a-z_]+)( [+-]?[0-9]{1,2})?$"));
    const QRegularExpressionMatch match = shade.match(value);
    return match.hasMatch()
        && (baseColourFromKey(match.captured(1)).has_value() || match.captured(1) == QLatin1String("black"));
}

// The roles a key of the file names: one, or none for a key this version does not know. Before 3.1.44 one role,
// text_in_fields, gave its colour to the text of fields and of lists both; it still does (D-033).
QList<ColourRole> rolesOfKey(const QString& key)
{
    if (key == QLatin1String("text_in_fields"))
        return {ColourRole::FieldText, ColourRole::ListText};
    // Before 3.1.46 every state of a tick box and a radio button had one background, one mark and one border (D-035).
    if (key == QLatin1String("indicator_inside"))
        return {ColourRole::RadioOffBackground, ColourRole::RadioOnBackground, ColourRole::RadioOffDisabledBackground,
                ColourRole::RadioOnDisabledBackground, ColourRole::TickOffBackground, ColourRole::TickOnBackground,
                ColourRole::TickOffDisabledBackground, ColourRole::TickOnDisabledBackground};
    if (key == QLatin1String("indicator_mark"))
        return {ColourRole::RadioOnMark, ColourRole::TickOnMark};
    if (key == QLatin1String(oldIndicatorBorder))
        return {ColourRole::RadioOffBorder, ColourRole::RadioOnBorder, ColourRole::RadioOffDisabledBorder,
                ColourRole::RadioOnDisabledBorder, ColourRole::TickOffBorder, ColourRole::TickOnBorder,
                ColourRole::TickOffDisabledBorder, ColourRole::TickOnDisabledBorder};
    // Before 3.1.49 a pressed button had one colour. A file of a later version names the bottom after it (D-042).
    if (key == QLatin1String("button_pressed"))
        return {ColourRole::ButtonPressed, ColourRole::ButtonPressedBottom};
    if (const std::optional<ColourRole> role = colourRoleFromKey(key))
        return {*role};
    return {};
}

QString themeSection(const ColourTable& table, const QString& program, const QString& version)
{
    QStringList lines{sectionHeader(),
                      QStringLiteral("program = ") + program,
                      QStringLiteral("version = ") + version,
                      QStringLiteral("theme = ") + (table.isDark() ? QStringLiteral("dark") : QStringLiteral("light")),
                      QString()};
    for (int i = 0; i < baseColourCount; ++i) {
        const auto base = static_cast<BaseColour>(i);
        lines.append(QStringLiteral("base.%1 = %2").arg(baseColourKey(base), uiThemeColourText(table.base(base))));
    }
    lines.append(QString());
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        // Only the roles with an own colour; the others follow their base colour.
        if (table.ownColour(role).isValid())
            lines.append(QStringLiteral("own.%1 = %2").arg(colourRoleKey(role), uiThemeColourText(table.ownColour(role))));
    }
    const QHash<QString, QColor>& programColours = table.programColoursGivenAlone();
    QStringList programKeys = programColours.keys();
    programKeys.sort();
    for (const QString& key : programKeys)
        lines.append(QStringLiteral("group.%1 = %2").arg(key, uiThemeColourText(programColours.value(key))));
    return lines.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

} // namespace

QString uiThemeColourText(const QColor& colour)
{
    const QString rgb = colour.name(QColor::HexRgb);
    return colour.alpha() == 255 ? rgb : rgb + QStringLiteral("%1").arg(colour.alpha(), 2, 16, QLatin1Char('0'));
}

bool readUiTheme(const QString& path, ColourTable& table, QString* problem)
{
    const std::optional<QString> text = readText(path, problem);
    if (!text)
        return false;
    const std::optional<QList<Line>> lines = sectionLines(*text);
    if (!lines) {
        *problem = QStringLiteral("%1 holds no UI theme: it has no [%2] section.").arg(path, QLatin1String(uiThemeSection));
        return false;
    }
    const auto wrong = [&](const Line& line) {
        *problem = QStringLiteral("%1, line %2: \"%3 = %4\" is not a UI theme value.").arg(path).arg(line.number).arg(line.key, line.value);
        return false;
    };
    // The file says which roles have an own colour: none but the ones it names.
    for (int i = 0; i < colourRoleCount; ++i)
        table.setColour(static_cast<ColourRole>(i), QColor());
    // An older file's role colours, set once every base colour is read, where they differ from their base.
    QList<std::pair<ColourRole, QColor>> roleColours;
    for (const Line& line : *lines) {
        // A colour is "kind.name"; program, version and theme have no dot.
        const qsizetype dot = line.key.indexOf(QLatin1Char('.'));
        const QString kind = dot < 0 ? QString() : line.key.left(dot);
        const QString name = dot < 0 ? QString() : line.key.mid(dot + 1);
        if (kind == QLatin1String("base")) {
            const std::optional<BaseColour> base = baseColourFromKey(name);
            const std::optional<QColor> colour = colourOf(line.value);
            if (!colour)
                return wrong(line);
            if (base)
                table.setBase(*base, *colour);
        } else if (kind == QLatin1String("role")) {
            // An older file: a plain colour, or a shade of a base colour, which is left alone.
            const std::optional<QColor> colour = colourOf(line.value);
            if (!colour && !isOldShade(line.value))
                return wrong(line);
            if (colour) {
                for (const ColourRole role : rolesOfKey(name))
                    roleColours.append({role, *colour});
            }
        } else if (kind == QLatin1String("own")) {
            const std::optional<QColor> colour = colourOf(line.value);
            if (!colour)
                return wrong(line);
            for (const ColourRole role : rolesOfKey(name)) {
                // Every older file saved from a built-in theme names the border, also when nobody chose it: it becomes
                // an own colour only where it differs from Line, strong, like an older file's role colours.
                if (name == QLatin1String(oldIndicatorBorder))
                    roleColours.append({role, *colour});
                else
                    table.setColour(role, *colour);
            }
        } else if (kind == QLatin1String("group")) {
            const qsizetype slash = name.indexOf(QLatin1Char('/'));
            const std::optional<QColor> colour = colourOf(line.value);
            if (slash <= 0 || !colour)
                return wrong(line);
            table.setColour(name.left(slash), name.mid(slash + 1), *colour);
        } else if (line.key == QLatin1String("theme")) {
            if (line.value != QLatin1String("dark") && line.value != QLatin1String("light"))
                return wrong(line);
        }
    }
    for (const auto& [role, colour] : roleColours) {
        if (!table.ownColour(role).isValid() && colour != table.base(baseOf(role)))
            table.setColour(role, colour);
    }
    return true;
}

std::optional<ColourTable> loadUiTheme(const QString& path, QString* problem)
{
    const std::optional<QString> text = readText(path, problem);
    if (!text)
        return std::nullopt;
    const std::optional<QList<Line>> lines = sectionLines(*text);
    if (!lines) {
        *problem = QStringLiteral("%1 holds no UI theme: it has no [%2] section.").arg(path, QLatin1String(uiThemeSection));
        return std::nullopt;
    }
    std::optional<bool> dark;
    for (const Line& line : *lines) {
        if (line.key == QLatin1String("theme"))
            dark = line.value == QLatin1String("dark");
    }
    if (!dark) {
        *problem = QStringLiteral("%1 does not say whether its UI theme is dark or light (theme = dark or light).").arg(path);
        return std::nullopt;
    }
    ColourTable table = *dark ? ColourTable::dark() : ColourTable::light();
    if (!readUiTheme(path, table, problem))
        return std::nullopt;
    return table;
}

bool saveUiTheme(const QString& path, const ColourTable& table, const QString& program, const QString& version,
                 QString* problem)
{
    // The file's other sections stay as they are; the UI theme section takes the place of the old one.
    QStringList kept;
    if (QFile::exists(path)) {
        const std::optional<QString> text = readText(path, problem);
        if (!text)
            return false;
        bool inside = false;
        for (const QString& line : text->split(QLatin1Char('\n'))) {
            const QString trimmed = line.trimmed();
            if (isSectionHeader(trimmed))
                inside = trimmed == sectionHeader();
            if (!inside)
                kept.append(line);
        }
        while (!kept.isEmpty() && kept.constLast().trimmed().isEmpty())
            kept.removeLast();
    }
    QString text = themeSection(table, program, version);
    if (!kept.isEmpty())
        text += QLatin1Char('\n') + kept.join(QLatin1Char('\n')) + QLatin1Char('\n');
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text) || file.write(text.toUtf8()) < 0 || !file.commit()) {
        *problem = QStringLiteral("%1 cannot be written: %2").arg(path, file.errorString());
        return false;
    }
    return true;
}

} // namespace chrono
