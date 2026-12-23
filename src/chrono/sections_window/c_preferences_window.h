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
// c_preferences_window.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: Initial release: what only the window Settings has, from CSettingsWindow (D-075)

// The window Preferences of a program (cpp-application-requirements.md, sections 2.2, 3 and 5): sections added by the program, General first. Import and
// Export are for all of its settings in one file, which it writes and reads itself.
class CPreferencesWindow : public CSettingsWindow
{
    Q_OBJECT

public:
    // `programName` goes into the title, "<program> - Preferences"; `settings` keeps the window's size and place.
    // `smallestSize` is the smallest content at 100%; its width is never under 760.
    CPreferencesWindow(const QString &programName, QSettings *settings, QSize firstSize, QSize smallestSize, QWidget *parent = nullptr);

    QJsonObject fileParts() const override;

protected:
    QString titleText() const override;
    QString closeQuestion() const override;
    FileTexts fileTexts(int skipped = 0) const override;
    // Never lower than the first section, General, needs without a scroll bar.
    int smallestPageHeight() const override;

private:
    CImportedSettings readOwnFile(const QString &path) const;
};
