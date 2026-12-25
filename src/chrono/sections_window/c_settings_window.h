// SPDX-License-Identifier: AGPL-3.0-only
//
// CSettingsWindow, what the windows Preferences and Keyboard Shortcuts of every Chrono program share.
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

#include "chrono/import_export/export_file.h"
#include "chrono/sections_window/c_sections_window.h"
#include <QJsonObject>
#include <QStringList>
#include <memory>
#include <vector>

class CImportExport;
class CSettingsButtons;
class CSettingsPart;
struct CImportedSettings;
class QPushButton;

// --- Version ------------------------------------------------------------
// c_settings_window.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: What Settings and Keyboard Shortcuts share; what only Settings has is in CPreferencesWindow (D-075)
// v4.0.54: The windows of Import and Export keep their place and size; exportSettingsOver (D-047)
// v1.0.0: Moved into the Chrono C++ library
// v0.3.132: The window of a part of the settings has a smallest size of its own
// v0.3.131: The Settings window can have a smallest height of its own
// v0.2.109: Restore Defaults for all pages at once
// v0.2.105: Import opens the window for a file at once; a program can add something to that window
// v0.2.104: Import can have a menu, with ready-made settings
// v0.2.97: Other windows can have files of their own; unsaved changes can be settled without closing the window
// v0.2.96: A window with other settings can be made of it
// v0.1.67: A message after an export names what it left out
// v0.1.66: Import and Export
// v0.1.63: The three buttons are those of CSettingsButtons
// v0.1.58: The window stays open when a section could not save
// v0.0.36: The keys to the search field and the sections are handed in
// v0.0.29: In no namespace; the scaling, colours, icons and window place come from CWindowLook
// v0.0.28: Initial release

class CSettingsSection;

// What a window with settings has (cpp-application-requirements.md, sections 2.2, 3 and 5): sections added by the program, and the buttons
// Restore Defaults, OK, Apply and Cancel with their rules. Every change takes effect at once; OK and Apply save, Cancel puts back what was not
// saved, after asking when there is something. Import and Export, below the sections, are those of the whole program (CImportExport), and start
// with what this window has; an import into this window is a change like any other. A program makes one of its two kinds: CPreferencesWindow or CShortcutsWindow.
class CSettingsWindow : public CSectionsWindow
{
    Q_OBJECT

public:
    ~CSettingsWindow() override;

    int addSection(CSettingsSection *section, int parentSection = -1);
    // The section that shows now; null while a search finds nothing.
    CSettingsSection *shownSection() const { return section(currentSection()); }
    CSettingsSection *section(int index) const;
    // Settings without a page, which go along with those of the pages; the window owns the part. Their values are put in use before those of the pages.
    void addPart(CSettingsPart *part);
    bool hasChanges() const;

    // The buttons, by what they do.
    QPushButton *restoreDefaultsButton() const;
    // Restore Defaults asks this section, whatever page is open: for a window whose pages are restored together.
    void setRestorer(CSettingsSection *section);
    QPushButton *okButton() const;
    QPushButton *applyButton() const;
    QPushButton *cancelButton() const;

    QPushButton *importButton() const { return m_import; }
    QPushButton *exportButton() const { return m_export; }
    // The import and the export of the program, for a program with more than this window. Without it the window makes its own, for itself.
    void setImportExport(CImportExport *importExport) { m_importExport = importExport; }
    CImportExport &importExport();
    // The values in use, saved or not, as a part of a file, and what the user has to know about what is left out.
    virtual QJsonObject exported() const = 0;
    QStringList exportNotes() const;
    // What such a part has for this window.
    virtual CImportedSettings read(const QJsonObject &part) const;
    // Puts these in use as Import does, without saving them; returns what the user has to know.
    QStringList use(const CImportedSettings &given);
    // Everything that use() can put back.
    CImportedSettings inUse() const;
    // Asks what to do with unsaved changes, and does it; false when the user wants to go on as it was.
    bool settleChanges();
    void apply();
    void restoreDefaults();
    // Closes the window and leaves every unsaved change as it is, without a question (a factory reset).
    void closeWithoutAsking();

protected:
    // `programName` goes into the texts and the files; `settings` keeps the window's size and place under `placeKey`.
    // Its keys (CSectionsWindow::setKeys) are those of CSectionKeys::Keys until the program hands in others.
    // `smallestSize` is the smallest content at 100%; its width is never under 760. With Files::None, Import and Export stay away.
    // The kind of window calls showTexts() once it is made.
    enum class Files { ImportAndExport, None };
    CSettingsWindow(const QString &programName, QSettings *settings, const QString &placeKey, QSize firstSize, QSize smallestSize, Files files,
                    QWidget *parent);
    // In the language in use.
    virtual QString titleText() const = 0;
    virtual QString closeQuestion() const = 0;
    // Which part of a file is that of this window, and its own Import and Export, when the program gives none.
    virtual chrono::FilePart part() const = 0;
    virtual std::unique_ptr<CImportExport> ownImportExport() = 0;
    struct FileTexts {
        QString importTip;
        QString exportTip;
        QString skipped;  // the sentence about what the program doesn't know
    };
    virtual FileTexts fileTexts(int skipped = 0) const = 0;
    // That every page keeps in the smallest window, in pixels on the screen.
    virtual int smallestPageHeight() const = 0;
    void showTexts();
    QSettings *settings() const { return m_settings; }
    QString programName() const { return m_programName; }
    // Every page, and every part without one.
    std::vector<CSettingsPart *> all() const;

    void closeEvent(QCloseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void changeEvent(QEvent *event) override;
    // The smallest size, never lower than smallestPageHeight() asks for.
    QSize smallestContent() const override;

private:
    void showApply();
    void showRestoreDefaults();
    CSettingsSection *restorer() const;
    // Saves every section; false when one of them could not.
    bool saved();
    // Writes everything that Export writes.
    void write(QSettings &settings) const;
    QString m_programName;
    QSettings *m_settings;
    std::vector<CSettingsSection *> m_sections;
    CSettingsSection *m_restorer = nullptr;  // null: the open page
    std::vector<std::unique_ptr<CSettingsPart>> m_parts;
    CImportExport *m_importExport = nullptr;
    std::unique_ptr<CImportExport> m_ownImportExport;
    QPushButton *m_import;
    QPushButton *m_export;
    QPushButton *m_restoreDefaults;
    CSettingsButtons *m_buttons;
    bool m_asksOnClose = true;
};
