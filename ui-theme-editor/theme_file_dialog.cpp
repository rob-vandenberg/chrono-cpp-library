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

#include "theme_file_dialog.h"

#include "hsv_table_file.h"

#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QRadioButton>

// --- Version ------------------------------------------------------------
// theme_file_dialog.cpp 4.0.54

// --- Version history ----------------------------------------------------
// v4.0.54: The Open window, formerly Load (D-047)
// v4.0.53: Initial release: the Load and Save windows with the choice HSV or RGB (D-046)

ThemeFileDialog::ThemeFileDialog(Purpose purpose, ColourSpace preselected, QWidget* parent)
    : QFileDialog(parent)
    , m_hsv(nullptr)
    , m_savedAs(nullptr)
{
    const bool opens = purpose == Purpose::Open;
    // The desktop's own window has no place for the line.
    setOption(QFileDialog::DontUseNativeDialog);
    // The editor asks about the file it really writes, which may have another ending than the name chosen.
    setOption(QFileDialog::DontConfirmOverwrite);
    setAcceptMode(opens ? QFileDialog::AcceptOpen : QFileDialog::AcceptSave);
    setFileMode(opens ? QFileDialog::ExistingFile : QFileDialog::AnyFile);
    setWindowTitle(opens ? QStringLiteral("Open a UI theme") : QStringLiteral("Save the UI theme"));
    setNameFilters({opens ? QStringLiteral("UI theme files (*.json *.xml *.ini)") : QStringLiteral("UI theme files (*.json)"),
                    QStringLiteral("All files (*)")});

    auto* line = new QWidget(this);
    auto* inLine = new QHBoxLayout(line);
    inLine->setContentsMargins(0, 0, 0, 0);
    m_hsv = new QRadioButton(colourSpaceName(ColourSpace::Hsv), line);
    m_hsv->setObjectName(QStringLiteral("chooseHsv"));
    auto* rgb = new QRadioButton(colourSpaceName(ColourSpace::Rgb), line);
    rgb->setObjectName(QStringLiteral("chooseRgb"));
    (preselected == ColourSpace::Hsv ? m_hsv : rgb)->setChecked(true);
    m_savedAs = new QLabel(line);
    m_savedAs->setObjectName(QStringLiteral("savedAs"));
    inLine->addWidget(m_hsv);
    inLine->addWidget(rgb);
    inLine->addSpacing(2 * fontMetrics().averageCharWidth());
    inLine->addWidget(m_savedAs);
    inLine->addStretch();
    // Below the file name and the file type.
    if (auto* grid = qobject_cast<QGridLayout*>(layout())) {
        const int row = grid->rowCount();
        grid->addWidget(new QLabel(opens ? QStringLiteral("Color table:") : QStringLiteral("Color space:"), this), row, 0);
        grid->addWidget(line, row, 1);
    }
    if (opens) {
        connect(this, &QFileDialog::currentChanged, this, [this](const QString& path) {
            const std::optional<ColourSpace> savedIn = QFileInfo(path).isFile() ? spacesOf(path).savedIn : std::nullopt;
            m_savedAs->setText(savedIn ? QStringLiteral("This file was saved as %1").arg(colourSpaceName(*savedIn)) : QString());
        });
    }
}

ColourSpace ThemeFileDialog::space() const
{
    return m_hsv->isChecked() ? ColourSpace::Hsv : ColourSpace::Rgb;
}

QString ThemeFileDialog::path() const
{
    return selectedFiles().value(0);
}
