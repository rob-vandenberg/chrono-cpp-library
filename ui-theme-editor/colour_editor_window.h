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

#include "chrono/look/colour_table.h"

#include <QWidget>

#include <functional>

class QGridLayout;
class QListWidget;
class QRadioButton;

// --- Version ------------------------------------------------------------
// colour_editor_window.h 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: Initial release: the colour editor of the UI Theme Editor

// The colour groups on the left, their colours on the right: a base colour by its value, a role as a base colour or
// a lighter or darker shade of one. A switch between the dark and the light UI theme, and Load and Save of UI theme
// files. It tells every change at once; its own colours are its window's own and never the ones being edited.
class ColourEditorWindow : public QWidget
{
public:
    explicit ColourEditorWindow(bool startDark, QWidget* parent = nullptr);

    const chrono::ColourTable& colours() const;
    // Called with the colours after every change, the switch, Load included.
    void setWhenChanged(std::function<void(const chrono::ColourTable&)> whenChanged);

    // Load and Save without their file dialogs; false with the reason in words.
    bool load(const QString& path, QString* problem);
    bool save(const QString& path, QString* problem) const;

private:
    chrono::ColourTable& edited();
    void showGroup(int group);
    void addBaseRow(int row, chrono::BaseColour base);
    void addRoleRow(int row, chrono::ColourRole role);
    void changed();
    void askLoad();
    void askSave();

    chrono::ColourTable m_dark;
    chrono::ColourTable m_light;
    bool m_isDark;
    QRadioButton* m_darkChoice;
    QRadioButton* m_lightChoice;
    QListWidget* m_groups;
    QWidget* m_page = nullptr;
    QGridLayout* m_rows = nullptr;
    std::function<void(const chrono::ColourTable&)> m_whenChanged;
};
