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

#include "colour_names.h"
#include "edited_theme.h"
#include "last_themes.h"
#include "element_roles.h"
#include "role_layout.h"
#include "chrono/dialog/c_dialog_box.h"
#include "chrono/look/colour_table.h"

#include <QHash>
#include <QPointer>
#include <QWidget>

#include <functional>
#include <optional>

class QGridLayout;
class QListWidget;
class QAction;
class QMenuBar;
class QSettings;
class QRadioButton;
class QScrollArea;
class QUndoStack;
class QToolButton;

// --- Version ------------------------------------------------------------
// colour_editor_window.h 7.0.90

// --- Version history ----------------------------------------------------
// v7.0.90: The line below the sections says only what is true there (D-082)
// v7.0.89: The theme of an application (D-082)
// v7.0.85: The window is called Preferences (D-079)
// v5.1.77: File > Load built-in theme; a theme without a file gets no file name of its own (D-072)
// v5.1.75: Its questions and warnings are a CDialogBox (D-070)
// v4.0.67: Clicked item: the base colour an element shows (D-059)
// v4.0.66: The last dark and the last light theme, loaded by themselves (D-058)
// v4.0.57: A row on two lines (D-050); showCodeNames, in place of showRowTexts
// v4.0.54: A menu bar; Save at once and Save as; the picker and the file windows keep their places (D-047)
// v4.0.53: HSV or RGB: the numbers entered for a colour are kept; the choice at Load and Save (D-046)
// v3.1.49: The rows of a section stand in boxes (D-039)
// v3.1.46: addColumnNames (D-035)
// v3.1.45: addRoleRow takes a RoleRow (D-034)
// v3.1.43: The file name in the title; the code names and "follows …" can be hidden (D-032)
// v3.1.36: showElement: the clicked element's name in the title; only its part framed
// v3.1.35: Click to find shows one view of every row the item uses; Reset Defaults; Undo and Redo per theme;
//          Ctrl+A and Ctrl+Shift+A tick and untick every row shown
// v3.1.28: Click to find: showBase highlights a base colour
// v3.1.26: Base colours in group boxes; a tick box per role row
// v3.1.21: The colour picker shows every change at once; Cancel puts the old colour back
// v3.1.20: The cogwheel opens the editor's own Settings window
// v3.1.15: Buttons that bring back the sample windows; closing closes the program, asking to save changes first
// v3.1.14: Click to find: showRoles
// v3.1.13: Initial release: the colour editor of the UI Theme Editor

// The colour groups on the left, their colours on the right: a base colour by its value, a role following its base
// colour or, ticked, with its own colour. A switch between the dark and the light UI theme, and Open and Save of UI theme
// files. It tells every change at once; its own colours are its window's own and never the ones being edited.
class ColourEditorWindow : public QWidget
{
public:
    explicit ColourEditorWindow(bool startDark, QWidget* parent = nullptr);

    const chrono::ColourTable& colours() const;
    // Called with the colours after every change, the switch, Open included.
    void setWhenChanged(std::function<void(const chrono::ColourTable&)> whenChanged);

    // Open and Save without their file dialogs; false with the reason in words.
    // `table` is the colour table of the file that counts (D-046); a file without an HSV table gives its RGB table.
    bool load(const QString& path, QString* problem, ColourSpace table = ColourSpace::Rgb);
    // Whether every section shows the code names after a row's name (D-032).
    void showCodeNames(bool shown);
    // Writes the theme being edited to `path`; the title then names that file.
    // `savedIn` is the color space the file says it was saved in; both tables are written, whatever it is.
    bool save(const QString& path, QString* problem, ColourSpace savedIn = ColourSpace::Hsv);
    // What the editor works with: Hue, Sat and Val, or RGB (D-046).
    void setColourSpace(ColourSpace space);

    // Click to find: one view, "Clicked item", shows every row the element of a sample window uses, in blocks in the
    // order of the list on the left, each under its group's name; the colours it uses are highlighted, the groups that
    // hold them are marked in the list, and the list has no current row. A click in the list shows a group again.
    void showRoles(const QList<chrono::ColourRole>& roles);
    // The same for a clicked element: the title names it, "Clicked item: Progress bar", and only the rows of the part
    // clicked are framed. The base colour it shows, if any, stands above them (D-059).
    void showElement(const ClickedElement& element);
    bool showsClickedItem() const;
    const QList<chrono::ColourRole>& shownRoles() const;
    // The row of a role in the open group, for the tests; none when the group does not hold it.
    QWidget* roleLabel(chrono::ColourRole role) const;
    // Click to find for an element drawn in a base colour: the base colours open with its row highlighted.
    void showBase(chrono::BaseColour base);
    // The row of a base colour while the base colours are open, for the tests.
    QWidget* baseLabel(chrono::BaseColour base) const;
    int openGroup() const;

    // The sample windows that View brings back, and that close with the editor.
    void setSampleWindows(QWidget* mainWindow, QWidget* settingsWindow);
    // The colour picker and the Open and Save windows keep their places here, and the last folder used (D-047).
    void keepPlacesIn(QSettings* settings);
    // The last dark and the last light theme are remembered here, with the side in use (D-058). The one of the side shown is loaded
    // now, that of the other side at the first switch to it.
    void rememberThemesIn(QSettings* settings);
    // Once the windows are on screen: when the side shown has no theme yet, says why its file was not loaded, if there was one,
    // and shows the Open window. Cancel: the built-in theme.
    void askForMissingTheme();
    // What File, Factory reset does: the warning over this window, and the reset.
    void setFactoryReset(std::function<void()> askFactoryReset);
    QMenuBar* menuBar() const { return m_menuBar; }
    // Changes to the dark or the light UI theme since it was loaded or saved.
    bool hasUnsavedChanges() const;
    // Asks about the changes not saved, theme by theme; false when the user wants to go on as it was.
    bool settleUnsavedChanges();
    // The editor's own Preferences window, which the cogwheel in the upper right corner and Edit, Preferences open.
    void setEditorSettings(QWidget* window);
    QToolButton* editorSettingsButton() const;
    // The theme shown back to its file as last opened or saved, or to the built-in theme: one step of Undo; it then counts
    // as saved.
    void resetToDefaults();

protected:
    // Closing the editor closes the program; changes not saved are asked about first.
    void closeEvent(QCloseEvent* event) override;

private:
    EditedTheme& edited();
    void showGroup(int group);
    // The section of an application's own colours (D-082).
    void showApplication(const QString& application);
    void addApplicationRow(QGridLayout* grid, int row, const QString& application, const QString& colour);
    // The list on the left as wide as its longest name when bold.
    void fitGroups();
    // While the theme of an application is open, only its own colours can be changed.
    bool editsApplication() const { return !m_applications.isEmpty(); }
    // Whether the rows shown have tick boxes that can be used.
    bool canTick() const;
    void addBaseRow(QGridLayout* grid, int row, chrono::BaseColour base);
    // The names of the patch columns the rows use, on one line above them.
    void addColumnNames(QGridLayout* grid, int row, const QList<RoleRow>& rows);
    void addRoleRow(QGridLayout* grid, int row, const RoleRow& roleRow);
    void changed();
    void changedByHand();
    // A change by hand as one step of Undo, when the theme shown differs from the last step.
    void record();
    void setTable(bool dark, const EditedTheme& table);
    // Every tick box of the rows shown ticked or not, as one step; nothing in the base colours.
    void tickAll(bool ticked);
    void askResetDefaults();
    // The question about changes not saved: Discard at the left, OK and Cancel at the right.
    CDialogBox::Button askToSave(const QString& question);
    void showClickedItem();
    void clearRows();
    QUndoStack* history() const;
    bool unsaved(bool dark) const;
    // Every menu item that can do nothing now is grey.
    void updateMenus();
    void makeMenus();
    // The title names the file of the theme being edited, or the built-in theme (D-032).
    void updateTitle();
    // The colour picker: every colour it shows is shown at once everywhere (`show`); Cancel puts `old` back. The colour
    // chosen with OK, or none.
    std::optional<HsvColour> chooseColour(const HsvColour& old, const QString& title, const std::function<void(const HsvColour&)>& show);
    // Asks about the changes not saved of one theme, and shows that theme; false on Cancel, or a Save that does not happen.
    bool settle(bool dark);
    std::optional<EditedTheme> themeIn(const QString& path, ColourSpace table, QString* problem) const;
    enum class OpenEnd { Opened, Cancelled, Failed };
    OpenEnd askOpen();
    // File > Load application theme: the two UI theme files of an application, by its root folder (D-082).
    void askLoadApplication();
    void startApplication(const QString& folder, const EditedTheme& dark, const EditedTheme& light);
    // Another theme takes the place of the application's: its section goes, and the side that the new theme isn't for is as if it was
    // never shown.
    void leaveApplication(bool newIsDark);
    // Writes the application's colours of one side back to its file.
    bool writeApplication(bool dark);
    // Asks about the changes that would be lost: of one side, or of both. False on Cancel, with the side shown as it was.
    bool settleBeforeLoading(bool dark, bool both);
    // File > Load library theme: the built-in theme of the side shown, which belongs to no file (D-072).
    void askLoadBuiltIn();
    // The side of `theme` starts afresh with it, as it is in `file` (empty: none), and is shown.
    void startWith(const EditedTheme& theme, const QString& file);
    // The same without showing it.
    void setSide(const EditedTheme& theme, const QString& file);
    // Loads the remembered file of the side shown, without a question; false when there is none, or with the reason.
    bool loadLast(QString* problem);
    // These are true when the UI theme was saved. Save writes at once to the opened .json, and is Save as without one.
    bool saveNow();
    bool askSaveAs();
    bool write(const QString& path, ColourSpace savedIn);
    // The opened file of the theme shown; empty for the built-in theme.
    const QString& openedFile() const { return m_isDark ? m_darkFile : m_lightFile; }
    void keepPlace(QWidget* window, const QString& key);
    QString lastFolder() const;
    void keepFolder(const QString& folder);
    void bringBack(QWidget* window);

    EditedTheme m_dark;
    EditedTheme m_light;
    bool m_isDark;
    ColourSpace m_space = ColourSpace::Hsv;
    QRadioButton* m_darkChoice;
    QRadioButton* m_lightChoice;
    QListWidget* m_groups;
    QWidget* m_themeChoice = nullptr;
    // The line below the sections, and the shorter one of an application's section. Without either the room stays, so nothing moves.
    QLabel* m_hint = nullptr;
    QLabel* m_applicationHint = nullptr;
    // The names in its files of the application whose theme is open; empty when none is.
    QStringList m_applications;
    QWidget* m_page = nullptr;
    QGridLayout* m_rows = nullptr;
    QScrollArea* m_scroll = nullptr;
    QList<chrono::ColourRole> m_found;
    QList<chrono::ColourRole> m_framed;
    QString m_clickedName;
    // The file each theme was last opened from or saved to; empty for the built-in theme.
    QString m_darkFile;
    bool m_showCodeNames = true;
    QString m_lightFile;
    QHash<chrono::ColourRole, QWidget*> m_roleLabels;
    QHash<chrono::ColourRole, QWidget*> m_rolePlaces;
    std::optional<chrono::BaseColour> m_foundBase;
    QHash<chrono::BaseColour, QWidget*> m_baseLabels;
    // Shows the role rows on screen again, when a base colour beside them changed.
    QList<std::function<void()>> m_refreshRows;
    std::function<void(const chrono::ColourTable&)> m_whenChanged;
    QMenuBar* m_menuBar = nullptr;
    QAction* m_undo = nullptr;
    QAction* m_redo = nullptr;
    QAction* m_tickAll = nullptr;
    QAction* m_untickAll = nullptr;
    QAction* m_reset = nullptr;
    QAction* m_saveAs = nullptr;
    std::function<void()> m_askFactoryReset;
    QSettings* m_settings = nullptr;
    // Without it every side starts with its built-in theme. A side is settled once it was loaded, or its built-in theme chosen.
    std::optional<LastThemes> m_lastThemes;
    bool m_darkSettled = false;
    bool m_lightSettled = false;
    // Why the remembered file of the side shown was not loaded.
    QString m_lastProblem;
    QString m_lastFolder;
    // Where the window for the folder of an application starts.
    QString m_applicationsFolder;
    QPointer<QWidget> m_mainWindow;
    QPointer<QWidget> m_settingsWindow;
    QToolButton* m_editorSettingsButton = nullptr;
    QPointer<QWidget> m_editorSettings;
    // Per theme: its Undo steps, its state at the last step, and what Reset defaults goes back to.
    QUndoStack* m_darkHistory = nullptr;
    QUndoStack* m_lightHistory = nullptr;
    EditedTheme m_lastDark;
    EditedTheme m_lastLight;
    EditedTheme m_defaultDark;
    EditedTheme m_defaultLight;
    bool m_combined = false;
    bool m_batching = false;
};
