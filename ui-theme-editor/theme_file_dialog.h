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

#include "hsv_colour.h"

#include <QFileDialog>

// --- Version ------------------------------------------------------------
// theme_file_dialog.h 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: The theme of an application (D-082)
// v4.0.55: The line stands above the file name (D-046)
// v4.0.54: The Open window, formerly Load (D-047)
// v4.0.53: Initial release: the Load and Save windows with the choice HSV or RGB (D-046)

class QLabel;
class QRadioButton;

// The editor's own window to open or save a UI theme (D-046): Qt's file window with a line for HSV or RGB. While
// opening, the line shows in which color space the file clicked was saved.
class ThemeFileDialog : public QFileDialog
{
    Q_OBJECT

public:
    enum class Purpose { Open, Save };
    ThemeFileDialog(Purpose purpose, ColourSpace preselected, QWidget* parent);

    ColourSpace space() const;
    // The file chosen once the window is accepted.
    QString path() const;

private:
    // Puts the line, with its name, between the list of files and the file name.
    void placeAboveFileName(QLabel* name, QWidget* line);

    QRadioButton* m_hsv;
    QLabel* m_savedAs;
};

// The editor's window to choose the root folder of an application (D-082).
class ApplicationFolderDialog : public QFileDialog
{
    Q_OBJECT

public:
    explicit ApplicationFolderDialog(QWidget* parent);

    // The folder chosen once the window is accepted.
    QString folder() const;
};
