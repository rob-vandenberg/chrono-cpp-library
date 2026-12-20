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
#include <QSignalBlocker>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// editor_general_section.cpp 3.1.43

// --- Version history ----------------------------------------------------
// v3.1.43: Initial release: the General page with the editor's own group, Colour editor (D-032)

EditorGeneralSection::EditorGeneralSection(EditorGeneral& general, QWidget* parent)
    : CGeneralSection(general, parent)
    , m_general(general)
    , m_codeNames(new QCheckBox(QStringLiteral("Show code names"), this))
    , m_follows(new QCheckBox(QStringLiteral("Show \"follows …\""), this))
    , m_savedCodeNames(general.showsCodeNames())
    , m_savedFollows(general.showsFollows())
{
    m_codeNames->setObjectName(QStringLiteral("showCodeNames"));
    m_follows->setObjectName(QStringLiteral("showFollows"));
    // Before Factory reset, which stays last.
    QVBoxLayout* group = insertGroup(groupCount() - 1, QStringLiteral("Colour editor"));
    addChoice(group, m_codeNames);
    addChoice(group, m_follows);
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

bool EditorGeneralSection::hasChanges() const
{
    return CGeneralSection::hasChanges() || m_codeNames->isChecked() != m_savedCodeNames
           || m_follows->isChecked() != m_savedFollows;
}

void EditorGeneralSection::save()
{
    // The program keeps every value in use, these two included.
    CGeneralSection::save();
    m_savedCodeNames = m_codeNames->isChecked();
    m_savedFollows = m_follows->isChecked();
}

void EditorGeneralSection::revert()
{
    CGeneralSection::revert();
    showBoxes(m_savedCodeNames, m_savedFollows);
    m_general.setRowTexts(m_savedCodeNames, m_savedFollows);
}

void EditorGeneralSection::restoreDefaults()
{
    CGeneralSection::restoreDefaults();
    showBoxes(true, true);
    m_general.setRowTexts(true, true);
    emit changed();
}
