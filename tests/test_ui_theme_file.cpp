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


#include "chrono/look/colour_table.h"
#include "chrono/look/ui_theme_file.h"

#include <QFile>
#include <QTemporaryDir>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_ui_theme_file.cpp 3.1.16

// --- Version history ----------------------------------------------------
// v3.1.16: A role comes back as its plain colour
// v3.1.13: Initial release

using namespace chrono;

namespace {

void write(const QString& path, const QByteArray& text)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(text);
}

QByteArray read(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

// Two tables are the same when every base, shade and colour is.
bool sameTable(const ColourTable& one, const ColourTable& other)
{
    if (one.isDark() != other.isDark() || one.programColoursGivenAlone() != other.programColoursGivenAlone())
        return false;
    for (int i = 0; i < baseColourCount; ++i)
        if (one.base(static_cast<BaseColour>(i)) != other.base(static_cast<BaseColour>(i)))
            return false;
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        // A role is saved as the plain colour it shows, so its colour comes back, not its shade.
        if (one.colour(role) != other.colour(role))
            return false;
    }
    return true;
}

} // namespace

class TestUiThemeFile : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void aSavedThemeComesBackUnchanged_data();
    void aSavedThemeComesBackUnchanged();
    void theBuiltInThemesComeBackUnchanged();
    void savingKeepsTheFilesOtherSections();
    void aWrongValueNamesItsLine();
    void aFileWithoutAThemeIsRefused();
    void aMissingFileIsRefused();
    void aFileThatCannotBeWrittenIsLeftAsItWas();

private:
    QTemporaryDir m_folder;
};

void TestUiThemeFile::initTestCase()
{
    QVERIFY(m_folder.isValid());
    addColourGroup(QStringLiteral("search"), {{QStringLiteral("found"), {BaseColour::Accent, 0}, {BaseColour::Accent, -20}}});
}

void TestUiThemeFile::aSavedThemeComesBackUnchanged_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestUiThemeFile::aSavedThemeComesBackUnchanged()
{
    QFETCH(bool, dark);
    ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    table.setBase(BaseColour::Accent, QColor(0x12, 0x34, 0x56));
    table.setShade(ColourRole::SplitterBar, {BaseColour::Raised, -17});
    table.setColour(ColourRole::FocusRing, QColor(0xab, 0xcd, 0xef));
    table.setColour(QStringLiteral("search"), QStringLiteral("found"), QColor(0x01, 0x02, 0x03));
    const QString path = m_folder.filePath(QStringLiteral("round-trip.ini"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1.2.3"), &problem), qPrintable(problem));
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
    const QByteArray text = read(path);
    QVERIFY(text.contains("program = Test"));
    QVERIFY(text.contains("version = 1.2.3"));
    QVERIFY(text.contains(dark ? "theme = dark" : "theme = light"));
}

void TestUiThemeFile::theBuiltInThemesComeBackUnchanged()
{
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        const QString path = m_folder.filePath(QStringLiteral("built-in.ini"));
        QString problem;
        QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QVERIFY(sameTable(*loaded, table));
        QFile::remove(path);
    }
}

void TestUiThemeFile::savingKeepsTheFilesOtherSections()
{
    const QString path = m_folder.filePath(QStringLiteral("with-editor-theme.ini"));
    write(path, "[editor-theme]\nkeyword = #ff0000\n\n[ui-theme]\ntheme = dark\n");
    QString problem;
    QVERIFY2(saveUiTheme(path, ColourTable::light(), QStringLiteral("Test"), QStringLiteral("1"), &problem),
             qPrintable(problem));
    const QByteArray text = read(path);
    QVERIFY(text.contains("[editor-theme]\nkeyword = #ff0000"));
    QCOMPARE(text.count("[ui-theme]"), 1);
    QVERIFY(text.contains("theme = light"));
}

void TestUiThemeFile::aWrongValueNamesItsLine()
{
    const QString path = m_folder.filePath(QStringLiteral("wrong.ini"));
    write(path, "[ui-theme]\ntheme = dark\nrole.focus_ring = nonsense +5\n");
    QString problem;
    QVERIFY(!loadUiTheme(path, &problem).has_value());
    QVERIFY2(problem.contains(QLatin1String("3")), qPrintable(problem));
}

void TestUiThemeFile::aFileWithoutAThemeIsRefused()
{
    const QString path = m_folder.filePath(QStringLiteral("no-theme.ini"));
    write(path, "[editor-theme]\nkeyword = #ff0000\n");
    QString problem;
    QVERIFY(!loadUiTheme(path, &problem).has_value());
    QVERIFY(!problem.isEmpty());
}

void TestUiThemeFile::aMissingFileIsRefused()
{
    QString problem;
    QVERIFY(!loadUiTheme(m_folder.filePath(QStringLiteral("not-there.ini")), &problem).has_value());
    QVERIFY(!problem.isEmpty());
}

void TestUiThemeFile::aFileThatCannotBeWrittenIsLeftAsItWas()
{
    QString problem;
    QVERIFY(!saveUiTheme(m_folder.filePath(QStringLiteral("no-such-folder/theme.ini")), ColourTable::dark(),
                         QStringLiteral("Test"), QStringLiteral("1"), &problem));
    QVERIFY(!problem.isEmpty());
}

QTEST_MAIN(TestUiThemeFile)
#include "test_ui_theme_file.moc"
