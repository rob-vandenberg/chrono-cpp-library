// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono C++ library: the tests of Check for updates in the General section.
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
#include "chrono/updates/c_updater.h"

#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_general_updates.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v1.1.0: Initial release: Check for updates in the General section; an answer belongs to one opening

namespace {

// A program with nothing but what the General section asks, and an updater when it is given one.
class Program : public CGeneralProgram
{
public:
    explicit Program(CUpdater *updater) : m_updater(updater) {}
    QList<Language> languages() const override { return {{QStringLiteral("en_US"), QStringLiteral("English")}}; }
    QString language() const override { return QStringLiteral("en_US"); }
    QString defaultLanguage() const override { return QStringLiteral("en_US"); }
    void setLanguage(const QString &) override {}
    Theme theme() const override { return Theme::System; }
    void setTheme(Theme) override {}
    CCustomUiTheme &customTheme() override { return m_custom; }
    int scale() const override { return 100; }
    void setScale(int) override {}
    void save() override {}
    QString factoryResetText() const override { return QString(); }
    void factoryReset() override {}
    CUpdater *updater() const override { return m_updater; }

private:
    CCustomUiTheme m_custom;
    CUpdater *m_updater;
};

CUpdater::Program theProgram()
{
    return {QStringLiteral("Chrono Example"), QStringLiteral("rob-vandenberg/chrono-example"), QStringLiteral("1.0.0")};
}

QVariant howOftenOf(const CGeneralSection &section)
{
    return section.howOftenList()->currentData();
}

} // namespace

class TestGeneralUpdates : public QObject
{
    Q_OBJECT

private slots:
    void withoutAnUpdaterThereIsNoCheckForUpdates();
    void howOftenIsSavedRevertedAndSetBackToDaily();
    void aCopyNotInstalledFromAPackageSaysSoAndHasNoCheckNow();
    void anAnswerBelongsToOneOpeningOfTheWindow();

private:
    QTemporaryDir m_folder;
};

void TestGeneralUpdates::withoutAnUpdaterThereIsNoCheckForUpdates()
{
    Program program(nullptr);
    CGeneralSection section(program);
    QVERIFY(section.howOftenList() == nullptr);
    QVERIFY(section.checkNowButton() == nullptr);
    QVERIFY(!section.hasChanges());
}

void TestGeneralUpdates::howOftenIsSavedRevertedAndSetBackToDaily()
{
    QSettings records(m_folder.filePath(QStringLiteral("records.ini")), QSettings::IniFormat);
    records.setValue(QStringLiteral("update/how_often_to_check"), QStringLiteral("weekly"));
    CUpdater updater(theProgram(), records);
    Program program(&updater);
    CGeneralSection section(program);
    QComboBox *list = section.howOftenList();
    QVERIFY(list != nullptr);
    QCOMPARE(list->count(), 5);
    QCOMPARE(list->itemText(4), QStringLiteral("Never"));
    QCOMPARE(howOftenOf(section).toInt(), int(CUpdateCheck::HowOften::Weekly));
    QVERIFY(!section.hasChanges());

    // Chosen: a change, kept only by Save.
    list->setCurrentIndex(list->findData(int(CUpdateCheck::HowOften::Quarterly)));
    emit list->activated(list->currentIndex());
    QVERIFY(section.hasChanges());
    QCOMPARE(records.value(QStringLiteral("update/how_often_to_check")).toString(), QStringLiteral("weekly"));
    section.save();
    QVERIFY(!section.hasChanges());
    QCOMPARE(records.value(QStringLiteral("update/how_often_to_check")).toString(), QStringLiteral("quarterly"));
    QCOMPARE(updater.howOften(), CUpdateCheck::HowOften::Quarterly);

    // Chosen and put back.
    list->setCurrentIndex(list->findData(int(CUpdateCheck::HowOften::Never)));
    emit list->activated(list->currentIndex());
    section.revert();
    QCOMPARE(howOftenOf(section).toInt(), int(CUpdateCheck::HowOften::Quarterly));
    QVERIFY(!section.hasChanges());

    // Restore Defaults: Daily.
    section.restoreDefaults();
    QCOMPARE(howOftenOf(section).toInt(), int(CUpdateCheck::HowOften::Daily));
    QVERIFY(section.hasChanges());
}

void TestGeneralUpdates::aCopyNotInstalledFromAPackageSaysSoAndHasNoCheckNow()
{
    // The test runs from its build folder, never from /opt/chrono-example.
    QSettings records(m_folder.filePath(QStringLiteral("records.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), records);
    Program program(&updater);
    CGeneralSection section(program);
    QVERIFY(!section.checkNowButton()->isEnabled());
    QCOMPARE(section.updateAnswer()->text(), updater.notInstalledText());
    QVERIFY(!updater.notInstalledText().contains(QStringLiteral("Chrono")));
}

void TestGeneralUpdates::anAnswerBelongsToOneOpeningOfTheWindow()
{
    QSettings records(m_folder.filePath(QStringLiteral("records.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), records);
    updater.setInstallKindForTests(CUpdateCheck::InstallKind::Rpm);
    Program program(&updater);
    CGeneralSection shown(program);
    QVERIFY(shown.updateAnswer()->text().isEmpty());
    // Check Now is answered: the open window says so.
    updater.answerForTests(QByteArrayLiteral("[]"), true);
    QCOMPARE(shown.updateAnswer()->text(), QStringLiteral("You have the newest version, 1.0.0."));
    // A window opened later starts without that answer.
    CGeneralSection later(program);
    QVERIFY(later.updateAnswer()->text().isEmpty());
    QVERIFY(later.checkNowButton()->isEnabled());
}

QTEST_MAIN(TestGeneralUpdates)

#include "test_general_updates.moc"
