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

#include "application_theme.h"

#include "hsv_table_file.h"
#include "chrono/look/ui_theme_file.h"

#include <QDir>
#include <QFile>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>

#include <algorithm>
#include <utility>

// --- Version ------------------------------------------------------------
// application_theme.cpp 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: Initial release: the UI theme files of an application (D-082)

using chrono::ApplicationColour;
using chrono::ColourTable;

namespace {

QString keyOf(const QString& application, const QString& name)
{
    return application + QLatin1Char('/') + name;
}

// Where the values of the applications' colours stand in a JSON text, quotes included, by "application/name". The text is valid JSON.
class ColourPlaces
{
public:
    struct Place {
        qsizetype from = 0;
        qsizetype to = 0;
    };

    explicit ColourPlaces(const QByteArray& text)
        : m_text(text)
    {
        // Some editors put a mark in front of UTF-8 text.
        if (m_text.startsWith("\xEF\xBB\xBF"))
            m_at = 3;
        readValue({});
    }

    const QHash<QString, Place>& found() const { return m_found; }

private:
    char here() const { return m_at < m_text.size() ? m_text.at(m_at) : '\0'; }

    void skipSpace()
    {
        while (here() == ' ' || here() == '\t' || here() == '\n' || here() == '\r')
            ++m_at;
    }

    QString readString()
    {
        const qsizetype from = m_at++;
        while (m_at < m_text.size() && here() != '"')
            m_at += here() == '\\' ? 2 : 1;
        ++m_at;
        return QJsonDocument::fromJson('[' + m_text.sliced(from, std::min(m_at, m_text.size()) - from) + ']').array().at(0).toString();
    }

    void readValue(const QStringList& path)
    {
        skipSpace();
        const qsizetype from = m_at;
        if (here() == '"') {
            readString();
            keep(path, {from, m_at});
        } else if (here() == '{' || here() == '[') {
            const bool isObject = here() == '{';
            const char end = isObject ? '}' : ']';
            ++m_at;
            for (skipSpace(); here() != end && here() != '\0'; skipSpace()) {
                if (here() == ',') {
                    ++m_at;
                    continue;
                }
                QString name;
                if (isObject) {
                    name = readString();
                    skipSpace();
                    ++m_at;  // the colon
                }
                readValue(path + QStringList{name});
            }
            ++m_at;
        } else {
            while (here() != '\0' && !QByteArrayView(",]} \t\r\n").contains(here()))
                ++m_at;
        }
    }

    void keep(const QStringList& path, const Place& place)
    {
        if (path.size() < 3 || path.at(0) != QLatin1String(chrono::uiThemeSection))
            return;
        // "group" is the name of "applications" in a file from before 7.0.84.
        if (path.size() == 4 && path.at(1) == QLatin1String("applications"))
            m_found.insert(keyOf(path.at(2), path.at(3)), place);
        else if (path.size() == 3 && (path.at(1) == QLatin1String("applications") || path.at(1) == QLatin1String("group")))
            m_found.insert(path.at(2), place);
    }

    QByteArray m_text;
    qsizetype m_at = 0;
    QHash<QString, Place> m_found;
};

QString inWords(QString name)
{
    name.replace(QLatin1Char('_'), QLatin1Char(' ')).replace(QLatin1Char('-'), QLatin1Char(' '));
    return name.simplified();
}

} // namespace

QString applicationThemeFolder(const QString& applicationFolder)
{
    return QDir(applicationFolder).absoluteFilePath(QStringLiteral("src/ui-themes"));
}

QString applicationThemeFile(const QString& applicationFolder, bool dark)
{
    return applicationThemeFolder(applicationFolder) + (dark ? QStringLiteral("/ui-theme-dark.json") : QStringLiteral("/ui-theme-light.json"));
}

std::optional<EditedTheme> loadApplicationTheme(const QString& path, bool dark, QString* problem)
{
    const std::optional<ColourTable> file = chrono::loadUiTheme(path, problem);
    if (!file)
        return {};
    if (file->isDark() != dark) {
        *problem = dark ? QStringLiteral("%1 is a light UI theme, not a dark one.").arg(path) : QStringLiteral("%1 is a dark UI theme, not a light one.").arg(path);
        return {};
    }
    EditedTheme theme = builtInTheme(dark);
    const QHash<QString, ApplicationColour>& colours = file->applicationColours();
    for (auto colour = colours.begin(); colour != colours.end(); ++colour) {
        const qsizetype slash = colour.key().indexOf(QLatin1Char('/'));
        theme.takeApplicationColour(colour.key().left(slash), colour.key().mid(slash + 1), colour.value());
    }
    return theme;
}

bool saveApplicationColours(const QString& path, const EditedTheme& theme, QString* problem)
{
    // The file as it is now: something else in it may have changed since it was loaded.
    const std::optional<ColourTable> now = chrono::loadUiTheme(path, problem);
    if (!now)
        return false;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        *problem = QStringLiteral("%1 cannot be read: %2").arg(path, file.errorString());
        return false;
    }
    QByteArray text = file.readAll();
    file.close();
    const QHash<QString, ColourPlaces::Place> places = ColourPlaces(text).found();
    QList<std::pair<ColourPlaces::Place, QByteArray>> changes;
    const QHash<QString, ApplicationColour>& colours = theme.applicationColours();
    for (auto colour = colours.begin(); colour != colours.end(); ++colour) {
        if (now->applicationColours().contains(colour.key()) && now->applicationColours().value(colour.key()) == colour.value())
            continue;
        if (!places.contains(colour.key())) {
            *problem = QStringLiteral("%1 no longer has the colour \"%2\".").arg(path, colour.key());
            return false;
        }
        const QString value = colour->followed ? QString(chrono::baseColourKey(*colour->followed)) : chrono::uiThemeColourText(colour->own);
        changes.append({places.value(colour.key()), '"' + value.toUtf8() + '"'});
    }
    if (changes.isEmpty())
        return true;
    // From the last on, so that the places before it stay right.
    std::sort(changes.begin(), changes.end(), [](const auto& one, const auto& other) { return one.first.from > other.first.from; });
    for (const auto& [place, value] : std::as_const(changes))
        text.replace(place.from, place.to - place.from, value);
    QSaveFile saved(path);
    if (!saved.open(QIODevice::WriteOnly) || saved.write(text) != text.size() || !saved.commit()) {
        *problem = QStringLiteral("%1 cannot be written: %2").arg(path, saved.errorString());
        return false;
    }
    return true;
}

QStringList applicationsIn(const EditedTheme& theme)
{
    QStringList applications;
    const QHash<QString, ApplicationColour>& colours = theme.applicationColours();
    for (auto colour = colours.begin(); colour != colours.end(); ++colour)
        applications.append(colour.key().section(QLatin1Char('/'), 0, 0));
    applications.sort();
    applications.removeDuplicates();
    return applications;
}

QStringList coloursOfApplication(const EditedTheme& theme, const QString& application)
{
    QStringList names;
    const QString start = keyOf(application, QString());
    const QHash<QString, ApplicationColour>& colours = theme.applicationColours();
    for (auto colour = colours.begin(); colour != colours.end(); ++colour) {
        if (colour.key().startsWith(start))
            names.append(colour.key().mid(start.size()));
    }
    names.sort();
    return names;
}

QString applicationInWords(const QString& application)
{
    QStringList words = inWords(application).split(QLatin1Char(' '));
    for (QString& word : words)
        word = word.left(1).toUpper() + word.mid(1);
    return words.join(QLatin1Char(' '));
}

QString applicationColourInWords(const QString& name)
{
    const QString words = inWords(name);
    return words.left(1).toUpper() + words.mid(1);
}
