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
#include "element_roles.h"
#include "role_layout.h"
#include "chrono/look/colour_table.h"

#include <QHash>
#include <QPointer>
#include <QWidget>

#include <functional>
#include <optional>

class QGridLayout;
class QListWidget;
class QPushButton;
class QRadioButton;
class QScrollArea;
class QUndoStack;
class QToolButton;

// --- Version ------------------------------------------------------------
// colour_editor_window.h 4.0.53

// --- Version history ----------------------------------------------------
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
// colour or, ticked, with its own colour. A switch between the dark and the light UI theme, and Load and Save of UI theme
// files. It tells every change at once; its own colours are its window's own and never the ones being edited.
class ColourEditorWindow : public QWidget
{
public:
    explicit ColourEditorWindow(bool startDark, QWidget* parent = nullptr);

    const chrono::ColourTable& colours() const;
    // Called with the colours after every change, the switch, Load included.
    void setWhenChanged(std::function<void(const chrono::ColourTable&)> whenChanged);

    // Load and Save without their file dialogs; false with the reason in words.
    // `table` is the colour table of the file that counts (D-046); a file without an HSV table gives its RGB table.
    bool load(const QString& path, QString* problem, ColourSpace table = ColourSpace::Rgb);
    // Whether every section shows the code names after a row's name, and the "follows …" text of a row that follows
    // its base colours (D-032).
    void showRowTexts(bool codeNames, bool follows);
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
    // clicked are framed.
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

    // The sample windows the Main window and Settings window buttons bring back, and that close with the editor.
    void setSampleWindows(QWidget* mainWindow, QWidget* settingsWindow);
    QPushButton* mainWindowButton() const;
    QPushButton* settingsWindowButton() const;
    // Changes to the dark or the light UI theme since it was loaded or saved.
    bool hasUnsavedChanges() const;
    // Asks about the changes not saved, theme by theme; false when the user wants to go on as it was.
    bool settleUnsavedChanges();
    // The editor's own Settings window, which the cogwheel in the upper right corner opens.
    void setEditorSettings(QWidget* window);
    QToolButton* editorSettingsButton() const;
    // Reset Defaults: greyed out while the theme shown has no changes not saved.
    QPushButton* resetDefaultsButton() const;
    // The theme shown back to the file last loaded for it, or to the built-in theme: one step of Undo; it then counts
    // as saved.
    void resetToDefaults();

protected:
    // Closing the editor closes the program; changes not saved are asked about first.
    void closeEvent(QCloseEvent* event) override;

private:
    EditedTheme& edited();
    void showGroup(int group);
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
    void showClickedItem();
    void clearRows();
    QUndoStack* history() const;
    bool unsaved(bool dark) const;
    void updateResetButton();
    // The title names the file of the theme being edited, or the built-in theme (D-032).
    void updateTitle();
    // The colour picker: every colour it shows is shown at once everywhere (`show`); Cancel puts `old` back. The colour
    // chosen with OK, or none.
    std::optional<HsvColour> chooseColour(const HsvColour& old, const QString& title, const std::function<void(const HsvColour&)>& show);
    void askLoad();
    // True when the UI theme was saved.
    bool askSave();
    void bringBack(QWidget* window);

    EditedTheme m_dark;
    EditedTheme m_light;
    bool m_isDark;
    ColourSpace m_space = ColourSpace::Hsv;
    QRadioButton* m_darkChoice;
    QRadioButton* m_lightChoice;
    QListWidget* m_groups;
    QWidget* m_page = nullptr;
    QGridLayout* m_rows = nullptr;
    QScrollArea* m_scroll = nullptr;
    QList<chrono::ColourRole> m_found;
    QList<chrono::ColourRole> m_framed;
    QString m_clickedName;
    // The name of the file each theme was last loaded from or saved to; empty for the built-in theme.
    QString m_darkFile;
    bool m_showCodeNames = true;
    bool m_showFollows = true;
    QString m_lightFile;
    QHash<chrono::ColourRole, QWidget*> m_roleLabels;
    std::optional<chrono::BaseColour> m_foundBase;
    QHash<chrono::BaseColour, QWidget*> m_baseLabels;
    std::function<void(const chrono::ColourTable&)> m_whenChanged;
    QPushButton* m_mainWindowButton = nullptr;
    QPushButton* m_settingsWindowButton = nullptr;
    QPointer<QWidget> m_mainWindow;
    QPointer<QWidget> m_settingsWindow;
    QToolButton* m_editorSettingsButton = nullptr;
    QPointer<QWidget> m_editorSettings;
    QPushButton* m_resetButton = nullptr;
    // Per theme: its Undo steps, its state at the last step, and what Reset Defaults goes back to.
    QUndoStack* m_darkHistory = nullptr;
    QUndoStack* m_lightHistory = nullptr;
    EditedTheme m_lastDark;
    EditedTheme m_lastLight;
    EditedTheme m_defaultDark;
    EditedTheme m_defaultLight;
    bool m_combined = false;
    bool m_batching = false;
};
