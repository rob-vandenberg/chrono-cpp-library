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


#include "chrono/look/ui_theme_json.h"

#include "chrono/look/colour_table.h"
#include "chrono/look/ui_theme_file.h"

#include <QJsonDocument>
#include <QJsonObject>

// --- Version ------------------------------------------------------------
// ui_theme_json.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: No colour of the interface in the code (D-077)
// v4.0.53: uiThemeJson: parts a program adds for itself (D-046)
// v4.0.52: The section "follow" (D-045)
// v3.1.50: New: UI themes in JSON, read and written (D-043)

namespace chrono {

namespace {

// The text of a value; one that is no text keeps a form a person recognises, and is refused as a colour.
QString textOf(const QJsonValue& value)
{
    if (value.isObject())
        return QStringLiteral("{...}");
    if (value.isArray())
        return QStringLiteral("[...]");
    return value.isNull() ? QStringLiteral("null") : value.toVariant().toString();
}

} // namespace

std::optional<QList<UiThemeEntry>> readUiThemeJson(const QString& path, const QByteArray& content, QString* problem)
{
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(content, &error);
    if (error.error != QJsonParseError::NoError) {
        const auto line = content.first(qBound(0, error.offset, content.size())).count('\n') + 1;
        *problem = QStringLiteral("%1, line %2: this JSON cannot be read: %3.").arg(path).arg(line).arg(error.errorString());
        return std::nullopt;
    }
    const QJsonValue theme = document.object().value(QLatin1String(uiThemeSection));
    if (!theme.isObject()) {
        *problem = QStringLiteral("%1 holds no UI theme: it has no \"%2\".").arg(path, QLatin1String(uiThemeSection));
        return std::nullopt;
    }
    QList<UiThemeEntry> entries;
    const QJsonObject parts = theme.toObject();
    for (auto part = parts.begin(); part != parts.end(); ++part) {
        if (!part.value().isObject()) {
            for (const char* colours : {"base", "own", "group", "applications"}) {
                if (part.key() == QLatin1String(colours)) {
                    *problem = QStringLiteral("%1: \"%2 = %3\" is not a UI theme value.").arg(path, part.key(), textOf(part.value()));
                    return std::nullopt;
                }
            }
            entries.append({0, part.key(), textOf(part.value())});
            continue;
        }
        const QJsonObject colours = part.value().toObject();
        for (auto colour = colours.begin(); colour != colours.end(); ++colour) {
            const QString key = part.key() + QLatin1Char('.') + colour.key();
            if (part.key() != QLatin1String("applications") || !colour.value().isObject()) {
                entries.append({0, key, textOf(colour.value())});
                continue;
            }
            const QJsonObject ofApplication = colour.value().toObject();
            for (auto own = ofApplication.begin(); own != ofApplication.end(); ++own)
                entries.append({0, key + QLatin1Char('/') + own.key(), textOf(own.value())});
        }
    }
    return entries;
}

QByteArray uiThemeJson(const QByteArray& existing, const ColourTable& table, const QString& program, const QString& version,
                       const QJsonObject& added)
{
    QJsonObject bases;
    for (int i = 0; i < baseColourCount; ++i) {
        const auto base = static_cast<BaseColour>(i);
        bases.insert(baseColourKey(base), uiThemeColourText(table.base(base)));
    }
    QJsonObject own;
    // Every link, so that the theme keeps its look when a standard link changes (D-045).
    QJsonObject follow;
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        // Only the roles with an own colour; the others follow their base colour.
        if (table.ownColour(role).isValid())
            own.insert(colourRoleKey(role), uiThemeColourText(table.ownColour(role)));
        follow.insert(colourRoleKey(role), baseColourKey(table.followed(role)));
    }
    // Those of every application, also of the ones this program knows nothing of.
    QHash<QString, QJsonObject> applicationParts;
    const QHash<QString, ApplicationColour>& ofApplications = table.applicationColours();
    for (auto colour = ofApplications.begin(); colour != ofApplications.end(); ++colour) {
        const qsizetype slash = colour.key().indexOf(QLatin1Char('/'));
        applicationParts[colour.key().left(slash)].insert(colour.key().mid(slash + 1), colour->followed ? baseColourKey(*colour->followed)
                                                                                                        : uiThemeColourText(colour->own));
    }
    QJsonObject applications;
    for (auto part = applicationParts.begin(); part != applicationParts.end(); ++part)
        applications.insert(part.key(), part.value());

    QJsonObject theme{{QStringLiteral("program"), program},
                      {QStringLiteral("version"), version},
                      {QStringLiteral("theme"), table.isDark() ? QStringLiteral("dark") : QStringLiteral("light")},
                      {QStringLiteral("base"), bases},
                      {QStringLiteral("follow"), follow},
                      {QStringLiteral("own"), own}};
    if (!applications.isEmpty())
        theme.insert(QStringLiteral("applications"), applications);
    // Reading leaves these parts alone; none takes the place of one of the theme's own.
    for (auto part = added.begin(); part != added.end(); ++part) {
        if (!theme.contains(part.key()))
            theme.insert(part.key(), part.value());
    }
    QJsonObject sections = QJsonDocument::fromJson(existing).object();
    sections.insert(QLatin1String(uiThemeSection), theme);
    return QJsonDocument(sections).toJson(QJsonDocument::Indented);
}

} // namespace chrono
