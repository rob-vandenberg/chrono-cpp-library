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
#include "editor_general_section.h"

#include "editor_general.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// editor_general_section.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v4.0.57: No tick box for "follows …" any more (D-050)
// v4.0.53: The switch Color space (D-046)
// v3.1.43: Initial release: the General page with the editor's own group, Colour editor (D-032)

EditorGeneralSection::EditorGeneralSection(EditorGeneral& general, QWidget* parent)
    : CGeneralSection(general, parent)
    , m_general(general)
    , m_codeNames(new QCheckBox(QStringLiteral("Show code names"), this))
    , m_savedCodeNames(general.showsCodeNames())
    , m_hsv(nullptr)
    , m_rgb(nullptr)
    , m_savedSpace(general.colourSpace())
{
    m_codeNames->setObjectName(QStringLiteral("showCodeNames"));
    // Before Factory reset, which stays last.
    QVBoxLayout* group = insertGroup(groupCount() - 1, QStringLiteral("Colour editor"));
    addChoice(group, m_codeNames);
    // HSV or RGB, on one line, in a widget of their own: the page has other radio buttons.
    auto* line = new QWidget(this);
    auto* inLine = new QHBoxLayout(line);
    inLine->setContentsMargins(0, 0, 0, 0);
    m_hsv = new QRadioButton(colourSpaceName(ColourSpace::Hsv), line);
    m_rgb = new QRadioButton(colourSpaceName(ColourSpace::Rgb), line);
    inLine->addWidget(new QLabel(QStringLiteral("Color space:"), line));
    inLine->addWidget(m_hsv);
    inLine->addWidget(m_rgb);
    group->addWidget(line, 0, Qt::AlignLeft);
    showSpace(m_savedSpace);
    connect(m_hsv, &QRadioButton::toggled, this, [this] {
        m_general.setColourSpace(shownSpace());
        emit changed();
    });
    showCodeNamesBox(m_savedCodeNames);
    connect(m_codeNames, &QCheckBox::toggled, this, [this](bool ticked) {
        m_general.setCodeNames(ticked);
        emit changed();
    });
}

void EditorGeneralSection::showCodeNamesBox(bool ticked)
{
    const QSignalBlocker quiet(m_codeNames);
    m_codeNames->setChecked(ticked);
}

void EditorGeneralSection::showSpace(ColourSpace space)
{
    const QSignalBlocker quiet(m_hsv);
    (space == ColourSpace::Hsv ? m_hsv : m_rgb)->setChecked(true);
}

ColourSpace EditorGeneralSection::shownSpace() const
{
    return m_hsv->isChecked() ? ColourSpace::Hsv : ColourSpace::Rgb;
}

bool EditorGeneralSection::hasChanges() const
{
    return CGeneralSection::hasChanges() || m_codeNames->isChecked() != m_savedCodeNames
           || shownSpace() != m_savedSpace;
}

void EditorGeneralSection::save()
{
    // The program keeps every value in use, these two included.
    CGeneralSection::save();
    m_savedCodeNames = m_codeNames->isChecked();
    m_savedSpace = shownSpace();
}

void EditorGeneralSection::revert()
{
    CGeneralSection::revert();
    showCodeNamesBox(m_savedCodeNames);
    m_general.setCodeNames(m_savedCodeNames);
    showSpace(m_savedSpace);
    m_general.setColourSpace(m_savedSpace);
}

void EditorGeneralSection::restoreDefaults()
{
    CGeneralSection::restoreDefaults();
    showCodeNamesBox(true);
    m_general.setCodeNames(true);
    showSpace(ColourSpace::Hsv);
    m_general.setColourSpace(ColourSpace::Hsv);
    emit changed();
}

void EditorGeneralSection::load(const QSettings& settings)
{
    CGeneralSection::load(settings);
    m_general.readColourEditor(settings);
    showCodeNamesBox(m_general.showsCodeNames());
    showSpace(m_general.colourSpace());
    emit changed();
}
