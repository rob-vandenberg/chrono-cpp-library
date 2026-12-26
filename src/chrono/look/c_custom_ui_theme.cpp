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

#include "chrono/look/c_custom_ui_theme.h"

#include "chrono/look/theme.h"
#include "chrono/look/ui_theme_file.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>

// --- Version ------------------------------------------------------------
// c_custom_ui_theme.cpp 7.1.104

// --- Version history ----------------------------------------------------
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: keeps the colors of the theme Custom for every program (D-085)

CCustomUiTheme::CCustomUiTheme(const QString &file, const QString &programName)
    : m_file(file)
    , m_programName(programName)
{
    QString problem;
    m_kept = chrono::loadUiTheme(m_file, &problem);  // no file, or a broken one, is no colours
    setColours(m_kept);
}

void CCustomUiTheme::setColours(const std::optional<chrono::ColourTable> &colours)
{
    m_colours = colours;
    chrono::setCustomColours(colours);
}

void CCustomUiTheme::use(const chrono::ColourTable &colours)
{
    setColours(colours);
    m_isNew = true;
}

void CCustomUiTheme::putBack()
{
    setColours(m_kept);
    m_isNew = false;
}

void CCustomUiTheme::setState(const State &state)
{
    setColours(state.colours);
    m_isNew = state.isNew;
}

bool CCustomUiTheme::keep()
{
    if (!m_isNew)
        return true;
    QString problem;
    if (!QDir().mkpath(QFileInfo(m_file).absolutePath())
        || !chrono::saveUiTheme(m_file, *m_colours, m_programName, QCoreApplication::applicationVersion(), &problem))
        return false;
    m_kept = m_colours;
    m_isNew = false;
    return true;
}
