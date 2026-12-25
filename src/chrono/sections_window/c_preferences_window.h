// SPDX-License-Identifier: AGPL-3.0-only
//
// CPreferencesWindow, the window Preferences of every Chrono program.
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

#include "chrono/sections_window/c_settings_window.h"

// --- Version ------------------------------------------------------------
// c_preferences_window.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: Initial release: what only the window Settings has, from CSettingsWindow (D-075)

// The window Preferences of a program (cpp-application-requirements.md, sections 2.2, 3 and 5): sections added by the program, General first. Import and
// Export start with its settings.
class CPreferencesWindow : public CSettingsWindow
{
    Q_OBJECT

public:
    // `programName` goes into the title, "<program> - Preferences"; `settings` keeps the window's size and place.
    // `smallestSize` is the smallest content at 100%; its width is never under 760.
    CPreferencesWindow(const QString &programName, QSettings *settings, QSize firstSize, QSize smallestSize, QWidget *parent = nullptr);

    QJsonObject exported() const override;

protected:
    QString titleText() const override;
    QString closeQuestion() const override;
    chrono::FilePart part() const override { return chrono::FilePart::Settings; }
    std::unique_ptr<CImportExport> ownImportExport() override;
    FileTexts fileTexts(int skipped = 0) const override;
    // Never lower than the first section, General, needs without a scroll bar.
    int smallestPageHeight() const override;

};
