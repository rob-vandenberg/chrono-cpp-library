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


#include "colours_in_code.h"

#include <QTest>

// --- Version ------------------------------------------------------------
// test_colours_in_code.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: Initial release: no colour of the interface is written in the code (D-077)

class TestColoursInCode : public QObject
{
    Q_OBJECT

private slots:
    void theLibraryHasNone();
    void theUiThemeEditorHasNone();
};

void TestColoursInCode::theLibraryHasNone()
{
    const QStringList found = coloursInCode(QStringLiteral(SOURCE_FOLDER "/src"), {
        // Nobody sees these: a table before its theme file is read, and the pen that finds out whether a font draws in colours of its own.
        {QStringLiteral("chrono/look/colour_table.cpp"), {QStringLiteral("m_bases.fill(QColor(Qt::black))")}},
        {QStringLiteral("chrono/icon_button/c_icon_button.cpp"), {QStringLiteral("const QColor pen(Qt::magenta)")}},
    });
    QVERIFY2(found.isEmpty(), qPrintable(found.join(QLatin1Char('\n'))));
}

void TestColoursInCode::theUiThemeEditorHasNone()
{
    const QStringList found = coloursInCode(QStringLiteral(SOURCE_FOLDER "/ui-theme-editor"), {
        // What the user picks, not how the editor looks: an empty custom colour is the colour white.
        {QStringLiteral("custom_colours.cpp"), {QStringLiteral("white.fill(QColor(Qt::white))"), QStringLiteral(": QColor(Qt::white)")}},
    });
    QVERIFY2(found.isEmpty(), qPrintable(found.join(QLatin1Char('\n'))));
}

QTEST_GUILESS_MAIN(TestColoursInCode)

#include "test_colours_in_code.moc"
