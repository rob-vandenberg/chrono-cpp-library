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
#include "chrono/sections_window/pages/c_general_section.h"

class EditorGeneral;
class QCheckBox;
class QRadioButton;

// --- Version ------------------------------------------------------------
// editor_general_section.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v4.0.57: No tick box for "follows …" any more (D-050)
// v4.0.53: The switch Color space (D-046)
// v3.1.43: Initial release: the General page with the editor's own group, Colour editor (D-032)

// The General page of the editor's settings window: the library's Language, Theme, UI scaling and Factory reset, and
// before Factory reset a group "Colour editor" with "Show code names" and the switch Color space. Each works at once in
// the colour editor, and is kept or put back with the page's other settings.
class EditorGeneralSection : public CGeneralSection
{
    Q_OBJECT

public:
    explicit EditorGeneralSection(EditorGeneral& general, QWidget* parent = nullptr);

    bool hasChanges() const override;
    void save() override;
    void revert() override;
    void restoreDefaults() override;
    void load(const QSettings& settings) override;
    QCheckBox* codeNamesBox() const { return m_codeNames; }
    QRadioButton* spaceButton(ColourSpace space) const { return space == ColourSpace::Hsv ? m_hsv : m_rgb; }

private:
    void showCodeNamesBox(bool ticked);
    void showSpace(ColourSpace space);
    ColourSpace shownSpace() const;

    EditorGeneral& m_general;
    QCheckBox* m_codeNames;
    bool m_savedCodeNames;
    QRadioButton* m_hsv;
    QRadioButton* m_rgb;
    ColourSpace m_savedSpace;
};
