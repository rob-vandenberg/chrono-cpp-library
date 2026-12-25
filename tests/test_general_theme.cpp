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


#include "chrono/sections_window/pages/c_general_section.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QSignalSpy>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_general_theme.cpp 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: Initial release: High contrast in every program, Custom where a program can import

namespace {

class Program : public CGeneralProgram
{
public:
    QList<Language> languages() const override { return {{QStringLiteral("en_US"), QStringLiteral("English")}}; }
    QString language() const override { return QStringLiteral("en_US"); }
    QString defaultLanguage() const override { return QStringLiteral("en_US"); }
    void setLanguage(const QString &) override {}
    Theme theme() const override { return m_theme; }
    void setTheme(Theme theme) override
    {
        m_theme = theme;
        shown.append(theme);
    }
    CustomTheme customTheme() const override { return custom; }
    bool isCustomThemeNew() const override { return isNew; }
    void putBackCustomTheme() override { isNew = false; }
    int scale() const override { return 100; }
    void setScale(int) override {}
    void save() override { isNew = isNew && !canKeep; }
    QString factoryResetText() const override { return QString(); }
    void factoryReset() override {}

    CustomTheme custom = CustomTheme::NotOffered;
    bool isNew = false;
    bool canKeep = true;
    QList<Theme> shown;

private:
    Theme m_theme = Theme::Dark;
};

QStringList names(const CGeneralSection &section)
{
    QStringList found;
    for (const QAbstractButton *button : section.themeButtons()->buttons())
        found << button->text();
    return found;
}

using Theme = CGeneralProgram::Theme;

} // namespace

class TestGeneralTheme : public QObject
{
    Q_OBJECT

private slots:
    void highContrastIsThereAndCustomOnlyWhereItCanBeImported();
    void customIsGrayUntilThereIsOne();
    void anImportIsAChangeThatCanBePutBack();
    void coloursThatCannotBeKeptCanStillBePutBack();
};

void TestGeneralTheme::highContrastIsThereAndCustomOnlyWhereItCanBeImported()
{
    Program program;
    const CGeneralSection section(program);
    QCOMPARE(names(section), QStringList({"Light", "Dark", "Follow the system", "High-contrast light", "High-contrast dark"}));
    section.themeButtons()->button(static_cast<int>(Theme::HighContrastDark))->click();
    QCOMPARE(program.theme(), Theme::HighContrastDark);
    QVERIFY(section.hasChanges());
    program.custom = CGeneralProgram::CustomTheme::Empty;
    const CGeneralSection other(program);
    QCOMPARE(names(other).last(), QStringLiteral("Custom"));
}

void TestGeneralTheme::customIsGrayUntilThereIsOne()
{
    Program program;
    program.custom = CGeneralProgram::CustomTheme::Empty;
    CGeneralSection section(program);
    QAbstractButton *custom = section.themeButtons()->button(static_cast<int>(Theme::Custom));
    QVERIFY(!custom->isEnabled());
    program.custom = CGeneralProgram::CustomTheme::There;
    program.setTheme(Theme::Custom);
    section.showTheme();
    QVERIFY(custom->isEnabled() && custom->isChecked());
    // Gone again.
    program.custom = CGeneralProgram::CustomTheme::Empty;
    program.setTheme(Theme::System);
    section.showTheme();
    QVERIFY(!custom->isEnabled() && !custom->isChecked());
}

void TestGeneralTheme::anImportIsAChangeThatCanBePutBack()
{
    Program program;
    program.custom = CGeneralProgram::CustomTheme::There;
    program.setTheme(Theme::Custom);
    CGeneralSection section(program);
    const QSignalSpy changes(&section, &CGeneralSection::changed);
    QVERIFY(!section.hasChanges());
    // Another theme into Custom, which was in use already.
    program.isNew = true;
    section.showTheme();
    QCOMPARE(changes.count(), 1);
    QVERIFY(section.hasChanges());
    program.shown.clear();
    section.revert();
    QVERIFY(!section.hasChanges());
    QCOMPARE(program.shown, QList<Theme>{Theme::Custom});  // its former colors show again
    program.isNew = true;
    section.save();
    QVERIFY(!section.hasChanges());
}

void TestGeneralTheme::coloursThatCannotBeKeptCanStillBePutBack()
{
    Program program;
    program.custom = CGeneralProgram::CustomTheme::Empty;
    CGeneralSection section(program);
    program.custom = CGeneralProgram::CustomTheme::There;
    program.setTheme(Theme::Custom);
    program.isNew = true;
    program.canKeep = false;
    section.showTheme();
    section.save();
    QVERIFY(section.hasChanges());
    program.custom = CGeneralProgram::CustomTheme::Empty;
    section.revert();
    QCOMPARE(program.theme(), Theme::Dark);
    QVERIFY(!section.hasChanges());
}

QTEST_MAIN(TestGeneralTheme)
#include "test_general_theme.moc"
