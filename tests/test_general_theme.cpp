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


#include "chrono/dialog/c_dialog_box.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/look/theme.h"
#include "chrono/sections_window/c_settings_file.h"
#include "chrono/sections_window/pages/c_general_section.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QFile>
#include <QPushButton>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>

// --- Version ------------------------------------------------------------
// test_general_theme.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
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
    CCustomUiTheme &customTheme() override { return custom; }
    int scale() const override { return 100; }
    void setScale(int) override {}
    void save() override {}
    Values read(const QSettings &) const override { return {language(), given, scale()}; }
    QString factoryResetText() const override { return QString(); }
    void factoryReset() override {}

    QTemporaryDir folder;
    CCustomUiTheme custom{folder.filePath("ui-themes/custom.json"), "Program"};
    QList<Theme> shown;
    Theme given = Theme::Dark;  // by other settings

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
    void highContrastAndCustomAreThereAndCustomIsGrayWithoutColours();
    void anImportIsAChangeThatCanBePutBack();
    void anImportIsKept();
    void coloursThatCannotBeKeptCanStillBePutBack();
    void settingsWithoutColoursForCustomFollowTheSystem();
};

void TestGeneralTheme::highContrastAndCustomAreThereAndCustomIsGrayWithoutColours()
{
    Program program;
    CGeneralSection section(program);
    QCOMPARE(names(section), QStringList({"Light", "Dark", "Follow the system", "High-contrast light", "High-contrast dark", "Custom"}));
    QCOMPARE(section.importThemeButton()->text(), QStringLiteral("Import Theme..."));
    section.themeButtons()->button(static_cast<int>(Theme::HighContrastDark))->click();
    QCOMPARE(program.theme(), Theme::HighContrastDark);
    QVERIFY(section.hasChanges());
    const QAbstractButton *custom = section.themeButtons()->button(static_cast<int>(Theme::Custom));
    QVERIFY(!custom->isEnabled() && section.importThemeButton()->isEnabled());
    section.showImportedTheme(chrono::ColourTable::dark());
    QVERIFY(custom->isEnabled() && custom->isChecked());
}

void TestGeneralTheme::anImportIsAChangeThatCanBePutBack()
{
    Program program;
    program.custom.use(chrono::ColourTable::light());
    QVERIFY(program.custom.keep());
    program.setTheme(Theme::Custom);
    CGeneralSection section(program);
    const QSignalSpy changes(&section, &CGeneralSection::changed);
    QVERIFY(!section.hasChanges());
    // Another theme into Custom, which was in use already.
    section.showImportedTheme(chrono::ColourTable::dark());
    QCOMPARE(changes.count(), 1);
    QVERIFY(section.hasChanges() && chrono::customColours()->isDark());
    program.shown.clear();
    section.revert();
    QVERIFY(!section.hasChanges() && !chrono::customColours()->isDark());
    QCOMPARE(program.shown, QList<Theme>{Theme::Custom});  // its former colours show again
}

void TestGeneralTheme::anImportIsKept()
{
    Program program;
    CGeneralSection section(program);
    section.showImportedTheme(chrono::ColourTable::dark());
    section.save();
    QVERIFY(!section.hasChanges());
    section.revert();
    QCOMPARE(program.theme(), Theme::Custom);
    // At the next start.
    const CCustomUiTheme next(program.custom.file(), "Program");
    QVERIFY(next.isThere() && !next.isNew() && next.colours()->isDark());
}

void TestGeneralTheme::coloursThatCannotBeKeptCanStillBePutBack()
{
    Program program;
    // A file stands where the folder would come.
    QFile blocking(program.folder.filePath("ui-themes"));
    QVERIFY(blocking.open(QIODevice::WriteOnly));
    CGeneralSection section(program);
    section.showImportedTheme(chrono::ColourTable::dark());
    QTimer answer;
    QString told;
    connect(&answer, &QTimer::timeout, [&] {
        if (auto *box = qobject_cast<CDialogBox *>(CWindowBlocker::current())) {
            answer.stop();
            told = box->text();
            box->reject();
        }
    });
    answer.start(5);
    section.save();
    QVERIFY(told.startsWith("The imported colors can't be saved"));
    QVERIFY(section.hasChanges());
    section.revert();
    QCOMPARE(program.theme(), Theme::Dark);
    QVERIFY(!section.hasChanges() && !program.custom.isThere());
}

void TestGeneralTheme::settingsWithoutColoursForCustomFollowTheSystem()
{
    Program program;
    program.given = Theme::Custom;
    CGeneralSection section(program);
    CPassingSettings unused;
    section.load(unused.settings());
    QCOMPARE(program.theme(), Theme::System);
    program.custom.use(chrono::ColourTable::dark());
    section.load(unused.settings());
    QCOMPARE(program.theme(), Theme::Custom);
}

QTEST_MAIN(TestGeneralTheme)
#include "test_general_theme.moc"
