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

#include "chrono/import_export/c_program_parts.h"

#include "chrono/look/colour_table.h"

#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// c_window_parts.h 7.1.105

// --- Version history ----------------------------------------------------
// v7.1.105: Activate theme after import, from the File menu
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: one import and one export for every Chrono program (D-085)

class CGeneralProgram;
class CSettingsWindow;
class QSettings;

// The settings, the UI theme and the keyboard shortcuts of a program, which its own windows write and read: CPreferencesWindow and CShortcutsWindow.
class CWindowParts : public CProgramParts
{
public:
    struct Window {
        // The window that is open; null when none is.
        std::function<CSettingsWindow *()> open{};
        // One that is made for a moment and never shown, while none is open. Without it there is always an open one.
        std::function<CSettingsWindow *()> make{};
    };

    // `general` has the UI theme. A program without one of the windows leaves it empty, and doesn't have that part.
    ~CWindowParts() override;
    CWindowParts(const QString &programName, QSettings *settings, CGeneralProgram *general, Window preferences, Window shortcuts);

    QString programName() const override { return m_programName; }
    bool has(chrono::FilePart part) const override;
    QStringList exportTo(chrono::ExportFile &file, chrono::FilePart part) override;
    // The UI theme, as Custom.
    bool canPreview(chrono::FilePart part) const override;
    void preview(const CFoundFile &file, const QList<chrono::FilePart> &parts) override;
    bool prepare(CFoundFile &file, const CChosenParts &chosen) override;
    QStringList take(chrono::FilePart part, const CFoundFile &file, const CChosenParts &chosen, QStringList &failed) override;

    void activate(QStringList &failed) override;

    // Does it with the open window, or with one that is there for this moment.
    static void with(const Window &window, const std::function<void(CSettingsWindow &window)> &action);

protected:
    const Window &preferences() const { return m_preferences; }
    const Window &shortcuts() const { return m_shortcuts; }
    QSettings *settings() const { return m_settings; }
    // Whether the settings are in their file; if not, that is added to `failed`.
    bool isKept(QStringList &failed) const;
    // Of the UI theme in the file; none without one.
    static std::optional<chrono::ColourTable> coloursOf(const CFoundFile &file);
private:
    static bool isWritten(const QSettings &settings);
    QStringList takeTheme(const CFoundFile &file, const CChosenParts &chosen, QStringList &failed);
    void chooseCustom();

    struct BeforePreview;

    QString m_programName;
    QSettings *m_settings;
    CGeneralProgram *m_general;
    Window m_preferences;
    Window m_shortcuts;
    bool m_isToActivate = false;              // take() brought a UI theme that activate() puts in use
    std::unique_ptr<BeforePreview> m_before;  // while the UI theme of a file is shown
};
