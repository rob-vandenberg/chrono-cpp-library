// SPDX-License-Identifier: AGPL-3.0-only
//
// CShortcutsWindow, the window Keyboard Shortcuts of a Chrono program that gives its shortcuts a window of their own.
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

#include <functional>

class CShortcutProgram;
struct CImportedSettings;

// --- Version ------------------------------------------------------------
// c_shortcuts_window.h 7.1.108

// --- Version history ----------------------------------------------------
// v7.1.108: The smallest size of Preferences and Keyboard Shortcuts is the one the program asks for
// v7.1.103: One import and one export for every Chrono program
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: CSettingsWindow keeps the name of the program (D-075)
// v1.0.0: Moved into the Chrono C++ library
// v0.3.132: A smallest size of its own
// v0.2.97: It has Import and Export when the program writes and reads its file
// v0.2.96: Initial release

// The keyboard shortcuts in a window of their own, with their pages as its sections and no section above them. A program has either this window or
// the section in its Preferences window (CKeyboardShortcutsSection::addTo). It opens at the page that was open last.
class CShortcutsWindow : public CSettingsWindow
{
    Q_OBJECT

public:
    // Its part of a file of Export and Import, which the program writes and reads; without them the window has no Import and Export.
    struct File {
        std::function<QJsonObject()> exported;
        std::function<CImportedSettings(const QJsonObject &part)> read;
    };
    CShortcutsWindow(const QString &programName, QSettings *settings, CShortcutProgram &program, File file, QSize firstSize, QSize smallestSize,
                     QWidget *parent = nullptr);

    QJsonObject exported() const override;
    CImportedSettings read(const QJsonObject &part) const override;

protected:
    QString titleText() const override;
    QString closeQuestion() const override;
    chrono::FilePart part() const override { return chrono::FilePart::Shortcuts; }
    std::unique_ptr<CImportExport> ownImportExport() override;
    FileTexts fileTexts(int skipped = 0) const override;
    void closeEvent(QCloseEvent *event) override;

private:
    void openLastPage();

    File m_file;
    QString m_lastPage;
};
