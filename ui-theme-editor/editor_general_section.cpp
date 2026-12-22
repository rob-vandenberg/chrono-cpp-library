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
// editor_general_section.cpp 4.0.53

// --- Version history ----------------------------------------------------
// v4.0.53: The switch Color space (D-046)
// v3.1.43: Initial release: the General page with the editor's own group, Colour editor (D-032)

EditorGeneralSection::EditorGeneralSection(EditorGeneral& general, QWidget* parent)
    : CGeneralSection(general, parent)
    , m_general(general)
    , m_codeNames(new QCheckBox(QStringLiteral("Show code names"), this))
    , m_follows(new QCheckBox(QStringLiteral("Show \"follows …\""), this))
    , m_savedCodeNames(general.showsCodeNames())
    , m_savedFollows(general.showsFollows())
    , m_hsv(nullptr)
    , m_rgb(nullptr)
    , m_savedSpace(general.colourSpace())
{
    m_codeNames->setObjectName(QStringLiteral("showCodeNames"));
    m_follows->setObjectName(QStringLiteral("showFollows"));
    // Before Factory reset, which stays last.
    QVBoxLayout* group = insertGroup(groupCount() - 1, QStringLiteral("Colour editor"));
    addChoice(group, m_codeNames);
    addChoice(group, m_follows);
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
    showBoxes(m_savedCodeNames, m_savedFollows);
    for (QCheckBox* box : {m_codeNames, m_follows}) {
        connect(box, &QCheckBox::toggled, this, [this] {
            m_general.setRowTexts(m_codeNames->isChecked(), m_follows->isChecked());
            emit changed();
        });
    }
}

void EditorGeneralSection::showBoxes(bool codeNames, bool follows)
{
    const QSignalBlocker quietCodeNames(m_codeNames);
    const QSignalBlocker quietFollows(m_follows);
    m_codeNames->setChecked(codeNames);
    m_follows->setChecked(follows);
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
           || m_follows->isChecked() != m_savedFollows || shownSpace() != m_savedSpace;
}

void EditorGeneralSection::save()
{
    // The program keeps every value in use, these three included.
    CGeneralSection::save();
    m_savedCodeNames = m_codeNames->isChecked();
    m_savedFollows = m_follows->isChecked();
    m_savedSpace = shownSpace();
}

void EditorGeneralSection::revert()
{
    CGeneralSection::revert();
    showBoxes(m_savedCodeNames, m_savedFollows);
    m_general.setRowTexts(m_savedCodeNames, m_savedFollows);
    showSpace(m_savedSpace);
    m_general.setColourSpace(m_savedSpace);
}

void EditorGeneralSection::restoreDefaults()
{
    CGeneralSection::restoreDefaults();
    showBoxes(true, true);
    m_general.setRowTexts(true, true);
    showSpace(ColourSpace::Hsv);
    m_general.setColourSpace(ColourSpace::Hsv);
    emit changed();
}
