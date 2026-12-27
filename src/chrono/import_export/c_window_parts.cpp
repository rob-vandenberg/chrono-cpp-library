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

#include "chrono/import_export/c_window_parts.h"

#include "chrono/import_export/c_import_export.h"
#include "chrono/look/c_custom_ui_theme.h"
#include "chrono/look/theme.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/ui_theme_json.h"
#include "chrono/sections_window/c_settings_window.h"
#include "chrono/sections_window/pages/c_general_section.h"

#include <QCoreApplication>
#include <QDir>
#include <QJsonDocument>
#include <QSettings>

#include <memory>
#include <utility>

// --- Version ------------------------------------------------------------
// c_window_parts.cpp 7.1.112

// --- Version history ----------------------------------------------------
// v7.1.112: The languages that the user defines are a part of the import and the export
// v7.1.105: Activate theme after import, from the File menu
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: one import and one export for every Chrono program (D-085)

using chrono::FilePart;

namespace {

QString notWritten(const QString &part, const QString &file)
{
    return CImportExport::tr("%1: the file %2 can't be written").arg(part, QDir::toNativeSeparators(file));
}

CGeneralSection *generalOf(const CSettingsWindow &window)
{
    for (int index = 0; index < window.sectionCount(); ++index) {
        if (auto *general = qobject_cast<CGeneralSection *>(window.section(index)))
            return general;
    }
    return nullptr;
}

} // namespace
struct CWindowParts::BeforePreview {
    CGeneralProgram::Theme theme;
    CCustomUiTheme::State custom;
};

CWindowParts::~CWindowParts() = default;

std::optional<chrono::ColourTable> CWindowParts::coloursOf(const CFoundFile &file)
{
    QString problem;
    return chrono::uiThemeIn(QJsonDocument(QJsonObject{{QLatin1String(chrono::uiThemeSection), file.content.uiTheme()}}).toJson(), QString(), &problem);
}
bool CWindowParts::isWritten(const QSettings &settings)
{
    // Qt keeps the first error of a QSettings for good, so another one of the same file says how it is now.
    QSettings now(settings.fileName(), settings.format());
    now.sync();
    return now.status() == QSettings::NoError;
}

CWindowParts::CWindowParts(const QString &programName, QSettings *settings, CGeneralProgram *general, Window preferences, Window shortcuts)
    : m_programName(programName)
    , m_settings(settings)
    , m_general(general)
    , m_preferences(std::move(preferences))
    , m_shortcuts(std::move(shortcuts))
{
}

void CWindowParts::with(const Window &window, const std::function<void(CSettingsWindow &)> &action)
{
    if (CSettingsWindow *open = window.open(); open != nullptr) {
        action(*open);
        return;
    }
    const std::unique_ptr<CSettingsWindow> made(window.make());
    action(*made);
}

bool CWindowParts::has(FilePart part) const
{
    switch (part) {
    case FilePart::Settings:
        return m_preferences.open != nullptr;
    case FilePart::UiTheme:
        return m_general != nullptr;
    case FilePart::Shortcuts:
        return m_shortcuts.open != nullptr;
    case FilePart::EditorThemes:
    case FilePart::UserLanguages:
        break;
    }
    return false;
}

QStringList CWindowParts::exportTo(chrono::ExportFile &file, FilePart part)
{
    QStringList notes;
    const auto partOf = [&notes](const Window &window) {
        QJsonObject content;
        with(window, [&](CSettingsWindow &open) {
            content = open.exported();
            notes = open.exportNotes();
        });
        return content;
    };
    if (part == FilePart::Settings) {
        file.setSettings(m_programName, partOf(m_preferences));
    } else if (part == FilePart::Shortcuts) {
        file.setShortcuts(m_programName, partOf(m_shortcuts));
    } else if (part == FilePart::UiTheme && m_general->customTheme().isThere()) {
        const QByteArray text = chrono::uiThemeJson({}, *m_general->customTheme().colours(), m_programName, QCoreApplication::applicationVersion());
        file.setUiTheme(QJsonDocument::fromJson(text).object().value(QLatin1String(chrono::uiThemeSection)).toObject());
    }
    return notes;
}

bool CWindowParts::canPreview(FilePart part) const
{
    return part == FilePart::UiTheme && has(part);
}

void CWindowParts::preview(const CFoundFile &file, const QList<FilePart> &parts)
{
    const bool isWanted = parts.contains(FilePart::UiTheme);
    if (isWanted == (m_before != nullptr))
        return;
    CCustomUiTheme &custom = m_general->customTheme();
    if (!isWanted) {
        const std::unique_ptr<BeforePreview> before = std::move(m_before);
        custom.setState(before->custom);
        m_general->setTheme(before->theme);
        return;
    }
    const std::optional<chrono::ColourTable> colours = coloursOf(file);
    if (!colours)
        return;
    m_before = std::make_unique<BeforePreview>(m_general->theme(), custom.state());
    custom.use(*colours);  // new colours: save() of the program doesn't keep Custom meanwhile
    m_general->setTheme(CGeneralProgram::Theme::Custom);
}

bool CWindowParts::prepare(CFoundFile &file, const CChosenParts &chosen)
{
    // What counts at once is saved with everything else in its window.
    const auto settle = [](const Window &window) {
        CSettingsWindow *open = window.open ? window.open() : nullptr;
        return open == nullptr || open->settleChanges();
    };
    if ((chosen.countsAtOnce(FilePart::Settings) || chosen.countsAtOnce(FilePart::UiTheme)) && !settle(m_preferences))
        return false;
    if (chosen.countsAtOnce(FilePart::Shortcuts) && !settle(m_shortcuts))
        return false;
    // After the changes are settled: the question is about the shortcuts in use.
    return !file.ask || !chosen.parts.contains(FilePart::Shortcuts) || file.ask(chosen.over);
}

QStringList CWindowParts::take(FilePart part, const CFoundFile &file, const CChosenParts &chosen, QStringList &failed)
{
    const bool isAtOnce = chosen.countsAtOnce(part);
    const bool isWritable = m_settings != nullptr && m_settings->isWritable();
    if (isAtOnce && !isWritable) {
        failed.append(notWritten(CImportExport::nameOf(part), m_settings != nullptr ? m_settings->fileName() : QString()));
        return {};
    }
    if (part == FilePart::UiTheme)
        return takeTheme(file, chosen, failed);

    const bool isSettings = part == FilePart::Settings;
    const auto given = [&](const CSettingsWindow &window) {
        if (!isSettings && file.shortcuts)
            return file.shortcuts();
        return window.read(isSettings ? file.content.settings(m_programName) : file.content.shortcuts(m_programName));
    };
    const Window &window = isSettings ? m_preferences : m_shortcuts;
    if (!isAtOnce)
        return window.open()->use(given(*window.open()));

    QStringList notes;
    with(window, [&](CSettingsWindow &own) {
        const CImportedSettings before = own.inUse();
        notes = own.use(given(own));
        own.apply();
        m_settings->sync();
        if (isWritten(*m_settings))
            return;
        // The disk is full, for example.
        own.use(before);
        own.apply();
        notes.clear();
        failed.append(notWritten(CImportExport::nameOf(part), m_settings->fileName()));
    });
    return notes;
}

QStringList CWindowParts::takeTheme(const CFoundFile &file, const CChosenParts &chosen, QStringList &failed)
{
    const std::optional<chrono::ColourTable> colours = coloursOf(file);
    if (!colours)
        return {};
    if (!chosen.countsAtOnce(FilePart::UiTheme)) {
        generalOf(*m_preferences.open())->showImportedTheme(*colours);
        return {};
    }
    CCustomUiTheme &custom = m_general->customTheme();
    custom.use(*colours);
    if (!custom.keep()) {
        custom.putBack();
        failed.append(notWritten(CImportExport::nameOf(FilePart::UiTheme), custom.file()));
        return {};
    }
    m_isToActivate = chosen.themes == CChosenParts::Themes::Activated;
    // There is one Custom: while it is in use its new colours show, however they came in.
    if (chosen.themes == CChosenParts::Themes::Chosen || m_general->theme() == CGeneralProgram::Theme::Custom)
        chooseCustom();
    else if (CSettingsWindow *open = m_preferences.open ? m_preferences.open() : nullptr; open != nullptr && generalOf(*open) != nullptr)
        generalOf(*open)->showTheme();  // Custom can be chosen from now on
    return {};
}

bool CWindowParts::isKept(QStringList &failed) const
{
    m_settings->sync();
    if (m_settings->isWritable() && isWritten(*m_settings))
        return true;
    if (const QString problem = notWritten(CImportExport::nameOf(FilePart::Settings), m_settings->fileName()); !failed.contains(problem))
        failed.append(problem);
    return false;
}

void CWindowParts::activate(QStringList &)
{
    if (std::exchange(m_isToActivate, false))
        chooseCustom();
}

void CWindowParts::chooseCustom()
{
    with(m_preferences, [this](CSettingsWindow &window) {
        m_general->setTheme(CGeneralProgram::Theme::Custom);
        if (CGeneralSection *general = generalOf(window))
            general->showTheme();
        window.apply();
    });
}
