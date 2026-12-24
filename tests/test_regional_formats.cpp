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

#include "chrono/look/library_look.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_style.h"
#include "chrono/regional_formats/c_regional_formats.h"
#include "chrono/sections_window/c_settings_file.h"
#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QLabel>
#include <QLineEdit>
#include <QRadioButton>
#include <QStyleFactory>
#include <QSettings>
#include <QTemporaryDir>
#include <QTime>
#include <QScopeGuard>
#include <QtTest>

#include <algorithm>
#include <memory>

// --- Version ------------------------------------------------------------
// test_regional_formats.cpp 7.0.92

// --- Version history ----------------------------------------------------
// v7.0.92: The dates are as high as the legend (D-081)
// v7.0.91: The same gap above both headings of the dates (D-081)
// v7.0.90: The fields of both dates start at one place; the frame keeps its height
// v7.0.88: One Follow the system for the short and the long date (D-081)
// v2.2.8: The names in the program's language on a computer in another language, in Dutch, German and Japanese,
//         and again at once when the language changes; the date stays together at the top
// v2.1.4: The custom short date, the long date, the letters m and M, the legend and the examples
// v2.0.3: An Import of an older file counts its old keys as taken over, not skipped
// v2.0.2: Renamed from test_localization.cpp; the old settings keys are taken over once
// v1.0.0: Moved into the Chrono C++ library; it uses the library's own look
// v0.2.98: A program without the currency, and what is not shown keeps its values
// v0.0.35: Before and After stand in one row
// v0.0.33: Initial release

using Group = CRegionalFormats::Group;

class TestRegionalFormats : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        // As in every program.
        QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
        chrono::useLibraryLook();
    }
    void init();

    void theComputersSettingsAreRead();
    void theFormatsAreTheOnesOfTheRequirements();
    void theGroupsStandInTheirOrder();
    void aGroupThatFollowsIsGreyedAndStartsFromTheComputersValues();
    void everyChangeShowsInTheExampleAndIsUsedAtOnce();
    void onlyTheThousandsSeparatorMayBeEmpty();
    void revertAndRestoreDefaults();
    void theSettingsAreKeptForTheNextStart();
    void aChangeOfTheComputersSettingsIsNoChangeOfTheUser();
    void theCurrencyIsAChoiceOfTheProgram();
    void whatIsNotShownKeepsItsValues();
    void theOldKeysAreTakenOverOnceAtTheStart();
    void newKeysStayAndTheOldOnesGo();
    void theSectionTakesThemOverWhenItOpens();
    void anExportOfAnOlderVersionIsReadAsItIs();
    void theOldKeysOfAnImportAreNotSkipped();
    void theMonthIsWrittenSmallOrCapital();
    void aShortDateInAFormatOfTheUsersOwn();
    void theLongDateShowsOnlyWhenAskedFor();
    void theLongDateInAFormatOfTheUsersOwn();
    void aDateWithItsOwnFormatOfBeforeIsKept();
    void theDatesStandInTheirOrder();
    void theFieldsOfTheDatesStartAtOnePlaceAndTheFrameKeepsItsHeight();
    void theGapsAboveTheHeadingsOfTheDatesAreTheSame();
    void theNamesAreInTheProgramsLanguage();
    void theNamesInDutchGermanAndJapanese();
    void aChangeOfLanguageIsShownAtOnce();
    void theDateStaysTogetherBesideTheLegend();

private:
    // What an older version kept: its own date separator and 24-hour clock, under the old name of the group.
    void writeOldKeys(QSettings &settings) const;
    QStringList keysIn(const QString &group) const;
    void open(const QList<Group> &groups = {Group::Temperature, Group::Date, Group::Time, Group::Numbers, Group::FirstDay, Group::Measurement}, bool hasCurrency = true,
              bool hasLongDate = false);
    // Types into a field as the user does: what was there goes.
    static void type(QLineEdit *field, const QString &text);
    void unfollow(Group group) const { m_section->followSystem(group)->click(); }
    QString example(Group group) const { return m_section->example(group)->text(); }

    std::unique_ptr<QTemporaryDir> m_folder;
    std::unique_ptr<QSettings> m_settings;
    std::unique_ptr<CRegionalFormatsSection> m_section;
    std::unique_ptr<CRegionalFormats> m_used;
};

void TestRegionalFormats::init()
{
    m_section.reset();
    m_folder = std::make_unique<QTemporaryDir>();
    m_settings = std::make_unique<QSettings>(m_folder->filePath("settings.conf"), QSettings::IniFormat);
    open();
}

void TestRegionalFormats::open(const QList<Group> &groups, bool hasCurrency, bool hasLongDate)
{
    m_used.reset();
    m_section = std::make_unique<CRegionalFormatsSection>(CRegionalFormatsSection::Shown{groups, hasCurrency, hasLongDate}, *m_settings, [this](const CRegionalFormats &used) { m_used = std::make_unique<CRegionalFormats>(used); });
}

void TestRegionalFormats::theComputersSettingsAreRead()
{
    const auto us = CRegionalFormats::valuesOf(QLocale("en_US"));
    QCOMPARE(us.dateOrder, CRegionalFormats::DateOrder::MonthDayYear);
    QCOMPARE(us.dateSeparator, QString("/"));
    QVERIFY(!us.is24Hour);
    QCOMPARE(us.thousands, QString(","));
    QCOMPARE(us.decimal, QString("."));
    QCOMPARE(us.currency, QString("$"));
    QVERIFY(us.currencyBefore && !us.currencySpace);
    QCOMPARE(us.firstDay, Qt::Sunday);
    QVERIFY(!us.isMetric);
    QCOMPARE(us.temperature, CRegionalFormats::TemperatureUnit::Fahrenheit);
    const auto german = CRegionalFormats::valuesOf(QLocale("de_DE"));
    QCOMPARE(german.dateOrder, CRegionalFormats::DateOrder::DayMonthYear);
    QCOMPARE(german.dateSeparator, QString("."));
    QVERIFY(german.is24Hour);
    QCOMPARE(german.decimal, QString(","));
    QCOMPARE(german.currency, QString::fromUtf8("\u20ac"));
    QVERIFY(!german.currencyBefore && german.currencySpace);
    QCOMPARE(german.firstDay, Qt::Monday);
    QVERIFY(german.isMetric);
    QCOMPARE(CRegionalFormats::valuesOf(QLocale("sv_SE")).dateOrder, CRegionalFormats::DateOrder::YearMonthDay);
}

void TestRegionalFormats::theFormatsAreTheOnesOfTheRequirements()
{
    CRegionalFormats local(QLocale("en_US"));
    QCOMPARE(local.time(QTime(14, 30)), QString("2:30 PM"));
    QCOMPARE(local.time(QTime(0, 5)), QString("12:05 AM"));
    QCOMPARE(local.distance(10), QString("6.2 mi"));
    QCOMPARE(local.weight(5), QString("11 lb"));
    QCOMPARE(local.temperature(21), QString::fromUtf8("70 \u00b0F"));
    QCOMPARE(local.number(-1234.5, 1), QString("-1,234.5"));
    QCOMPARE(local.number(999, 0), QString("999"));
    for (const Group group : {Group::Date, Group::Time, Group::Numbers, Group::Measurement})
        local.setFollowsSystem(group, false);
    local.setValues({.dateOrder = CRegionalFormats::DateOrder::DayMonthYear, .dateSeparator = "-", .is24Hour = true, .thousands = ".", .decimal = ",",
                     .currency = "$", .currencyBefore = true, .currencySpace = true, .firstDay = Qt::Monday, .isMetric = true,
                     .temperature = CRegionalFormats::TemperatureUnit::Kelvin});
    QCOMPARE(local.date(QDate(2026, 4, 25)), QString("25-04-2026"));
    QCOMPARE(local.time(QTime(14, 30)), QString("14:30"));
    QCOMPARE(local.money(1000000), QString("$ 1.000.000,00"));
    QCOMPARE(local.distance(10) + ", " + local.weight(5), QString("10 km, 5 kg"));
    QCOMPARE(local.temperature(21), QString("294 K"));
    QCOMPARE(local.values().firstDay, Qt::Sunday);  // still follows the computer
}

void TestRegionalFormats::theGroupsStandInTheirOrder()
{
    QCOMPARE(m_section->title(), QString("Regional Formats"));
    QStringList headings;
    for (int group = 0; group < m_section->groupCount(); ++group)
        headings << m_section->groupHeading(group)->text();
    QCOMPARE(headings, QStringList({"Date", "Time", "Numbers", "First day of the week", "Measurement system", "Temperature"}));
    QVERIFY(m_section->example(Group::FirstDay) == nullptr);
    QVERIFY(m_section->followSystem(Group::Temperature) == nullptr);  // the computer does not supply it
    QVERIFY(m_section->followSystem(Group::Date)->isChecked());
    QVERIFY(!m_section->hasChanges());
    // Only the groups a program uses.
    open({Group::Numbers, Group::Date});
    QCOMPARE(m_section->groupCount(), 2);
    QCOMPARE(m_section->groupHeading(0)->text(), QString("Date"));
    QVERIFY(m_section->clock() == nullptr);
}

void TestRegionalFormats::aGroupThatFollowsIsGreyedAndStartsFromTheComputersValues()
{
    const auto computer = CRegionalFormats::valuesOf(QLocale::system());
    QVERIFY(!m_section->dateSeparator()->isEnabled());
    QCOMPARE(m_section->dateSeparator()->text(), computer.dateSeparator);
    unfollow(Group::Date);
    QVERIFY(m_section->dateSeparator()->isEnabled());
    QCOMPARE(m_section->dateSeparator()->text(), computer.dateSeparator);
    QVERIFY(m_section->hasChanges());
    m_section->dateSeparator()->selectAll();
    QTest::keyClicks(m_section->dateSeparator(), "#");
    QCOMPARE(m_section->regionalFormats().values().dateSeparator, QString("#"));
    m_section->followSystem(Group::Date)->click();
    QCOMPARE(m_section->dateSeparator()->text(), computer.dateSeparator);
    QVERIFY(!m_section->hasChanges());
}

void TestRegionalFormats::everyChangeShowsInTheExampleAndIsUsedAtOnce()
{
    for (const Group group : {Group::Date, Group::Time, Group::Numbers, Group::FirstDay, Group::Measurement})
        unfollow(group);
    m_section->dateOrder()->setCurrentIndex(2);
    emit m_section->dateOrder()->activated(2);
    m_section->dateSeparator()->selectAll();
    QTest::keyClicks(m_section->dateSeparator(), ".");
    QCOMPARE(example(Group::Date), QString("Example: 2026.04.25"));
    m_section->clock()->button(12)->click();
    QCOMPARE(example(Group::Time), QString("Example: 2:30 PM"));
    m_section->clock()->button(24)->click();
    QCOMPARE(example(Group::Time), QString("Example: 14:30"));
    const auto type = [](QLineEdit *field, const char *text) {
        field->selectAll();
        QTest::keyClicks(field, text);
    };
    type(m_section->thousandsSeparator(), ".");
    type(m_section->decimalSeparator(), ",");
    type(m_section->currency(), "EUR");
    // Before and After stand next to each other, level; the clock's two stay under each other.
    m_section->resize(m_section->sizeHint());
    m_section->show();
    const QAbstractButton *before = m_section->currencyPosition()->button(0);
    const QAbstractButton *after = m_section->currencyPosition()->button(1);
    QCOMPARE(before->y(), after->y());
    QVERIFY(after->x() > before->geometry().right());
    QVERIFY(m_section->clock()->button(24)->y() > m_section->clock()->button(12)->geometry().bottom());
    m_section->currencyPosition()->button(1)->click();
    if (!m_section->currencySpace()->isChecked())
        m_section->currencySpace()->click();
    QCOMPARE(example(Group::Numbers), QString("Example: 1.000.000,00   1.000.000,00 EUR"));
    m_section->currencyPosition()->button(0)->click();
    m_section->currencySpace()->click();
    QCOMPARE(example(Group::Numbers), QString("Example: 1.000.000,00   EUR1.000.000,00"));
    m_section->firstDay()->button(Qt::Saturday)->click();
    m_section->measurement()->button(1)->click();
    QCOMPARE(example(Group::Measurement), QString("Example: 6,2 mi, 11 lb"));
    m_section->temperature()->button(2)->click();
    QCOMPARE(example(Group::Temperature), QString("Example: 294 K"));
    QVERIFY(m_used != nullptr && *m_used == m_section->regionalFormats());
    QCOMPARE(m_used->values().firstDay, Qt::Saturday);
}

void TestRegionalFormats::onlyTheThousandsSeparatorMayBeEmpty()
{
    unfollow(Group::Numbers);
    const auto empty = [](QLineEdit *field) {
        field->selectAll();
        QTest::keyClick(field, Qt::Key_Delete);
        emit field->editingFinished();
    };
    const QString decimal = m_section->decimalSeparator()->text();
    empty(m_section->decimalSeparator());
    QCOMPARE(m_section->decimalSeparator()->text(), decimal);
    empty(m_section->thousandsSeparator());
    QCOMPARE(m_section->thousandsSeparator()->text(), QString());
    QVERIFY(example(Group::Numbers).startsWith("Example: 1000000"));
}

void TestRegionalFormats::revertAndRestoreDefaults()
{
    const int unit = m_section->temperature()->checkedId();
    unfollow(Group::Time);
    m_section->temperature()->button(2)->click();
    m_section->save();
    QVERIFY(!m_section->hasChanges());
    unfollow(Group::Date);
    m_section->temperature()->button(0)->click();
    m_section->revert();
    QVERIFY(m_section->followSystem(Group::Date)->isChecked());
    QVERIFY(!m_section->followSystem(Group::Time)->isChecked());
    QCOMPARE(m_section->temperature()->checkedId(), 2);
    m_section->restoreDefaults();
    QVERIFY(m_section->followSystem(Group::Time)->isChecked());
    QCOMPARE(m_section->temperature()->checkedId(), unit);
    QVERIFY(m_section->hasChanges());
}

void TestRegionalFormats::theSettingsAreKeptForTheNextStart()
{
    unfollow(Group::Numbers);
    m_section->thousandsSeparator()->clear();
    emit m_section->thousandsSeparator()->textEdited(QString());
    m_section->currency()->selectAll();
    QTest::keyClicks(m_section->currency(), "kr");
    m_section->temperature()->button(2)->click();
    m_section->save();
    open();
    QVERIFY(!m_section->hasChanges());
    QVERIFY(!m_section->followSystem(Group::Numbers)->isChecked());
    QVERIFY(m_section->followSystem(Group::Date)->isChecked());
    QCOMPARE(m_section->thousandsSeparator()->text(), QString());
    QCOMPARE(m_section->currency()->text(), QString("kr"));
    QCOMPARE(m_section->temperature()->checkedId(), 2);
    QVERIFY(!m_settings->contains("regional-formats/date-separator"));
}

void TestRegionalFormats::aChangeOfTheComputersSettingsIsNoChangeOfTheUser()
{
    CRegionalFormats local(QLocale("en_US"));
    local.setFollowsSystem(Group::Time, false);
    local.takeSystem(QLocale("de_DE"));
    QCOMPARE(local.date(QDate(2026, 4, 25)), QString("25.04.2026"));
    QVERIFY(!local.values().is24Hour);  // the user's own
    QEvent change(QEvent::LocaleChange);
    QCoreApplication::sendEvent(m_section.get(), &change);
    QVERIFY(!m_section->hasChanges());
}

void TestRegionalFormats::theCurrencyIsAChoiceOfTheProgram()
{
    open({Group::Date, Group::Time, Group::Numbers}, false);
    QCOMPARE(m_section->groupCount(), 3);
    QVERIFY(m_section->currency() == nullptr && m_section->currencyPosition() == nullptr && m_section->currencySpace() == nullptr);
    unfollow(Group::Numbers);
    m_section->thousandsSeparator()->selectAll();
    QTest::keyClicks(m_section->thousandsSeparator(), "_");
    m_section->decimalSeparator()->selectAll();
    QTest::keyClicks(m_section->decimalSeparator(), ",");
    QCOMPARE(example(Group::Numbers), QString("Example: 1_000_000,00"));
    QStringList words;
    for (const QLabel *label : m_section->findChildren<QLabel *>())
        words << label->text();
    QVERIFY(words.contains("Decimal separator"));
    QVERIFY(words.filter("Currency").isEmpty());
}

void TestRegionalFormats::whatIsNotShownKeepsItsValues()
{
    // All of it was the user's own in a version that showed everything.
    for (const Group group : {Group::Numbers, Group::FirstDay, Group::Measurement})
        unfollow(group);
    m_section->currency()->selectAll();
    QTest::keyClicks(m_section->currency(), "kr");
    m_section->firstDay()->button(Qt::Saturday)->click();
    m_section->measurement()->button(1)->click();
    m_section->temperature()->button(2)->click();
    m_section->save();

    open({Group::Date, Group::Time, Group::Numbers}, false);
    unfollow(Group::Time);
    m_section->save();
    const auto isKept = [this] {
        return m_settings->value("regional-formats/currency").toString() == "kr" && m_settings->value("regional-formats/first-day").toInt() == Qt::Saturday
               && !m_settings->value("regional-formats/metric").toBool() && m_settings->value("regional-formats/temperature").toString() == "K";
    };
    QVERIFY(isKept());
    m_section->restoreDefaults();
    QVERIFY(m_section->followSystem(Group::Time)->isChecked() && m_section->followSystem(Group::Numbers)->isChecked());
    m_section->save();
    QVERIFY(isKept());
    QVERIFY(!m_settings->contains("regional-formats/24-hour-clock"));
    QVERIFY(!m_settings->contains("regional-formats/thousands-separator"));
}

void TestRegionalFormats::writeOldKeys(QSettings &settings) const
{
    settings.setValue("localization/date-follows-system", false);
    settings.setValue("localization/date-order", "YMD");
    settings.setValue("localization/date-separator", "#");
    settings.setValue("localization/time-follows-system", false);
    settings.setValue("localization/24-hour-clock", true);
    settings.setValue("other/kept", 7);
}

QStringList TestRegionalFormats::keysIn(const QString &group) const
{
    QStringList keys;
    for (const QString &key : m_settings->allKeys())
        if (key.startsWith(group + "/"))
            keys.append(key.mid(group.size() + 1));
    keys.sort();
    return keys;
}

void TestRegionalFormats::theOldKeysAreTakenOverOnceAtTheStart()
{
    m_section.reset();
    m_settings->clear();
    writeOldKeys(*m_settings);
    CRegionalFormats formats;
    formats.read(*m_settings);
    QVERIFY(!formats.followsSystem(Group::Date));
    QCOMPARE(formats.values().dateSeparator, QString("#"));
    QCOMPARE(formats.values().dateOrder, CRegionalFormats::DateOrder::YearMonthDay);
    QVERIFY(formats.values().is24Hour);
    QVERIFY(keysIn("localization").isEmpty());
    QCOMPARE(keysIn("regional-formats"), (QStringList{"24-hour-clock", "date-follows-system", "date-order", "date-separator", "time-follows-system"}));
    QCOMPARE(m_settings->value("other/kept").toInt(), 7);
    // A second start finds nothing to take over, and reads the same.
    CRegionalFormats again;
    again.read(*m_settings);
    QVERIFY(again == formats);
    QCOMPARE(keysIn("regional-formats").size(), 5);
}

void TestRegionalFormats::newKeysStayAndTheOldOnesGo()
{
    m_section.reset();
    m_settings->clear();
    writeOldKeys(*m_settings);
    m_settings->setValue("regional-formats/date-follows-system", false);
    m_settings->setValue("regional-formats/date-separator", "-");
    CRegionalFormats formats;
    formats.read(*m_settings);
    QCOMPARE(formats.values().dateSeparator, QString("-"));
    QVERIFY(keysIn("localization").isEmpty());
    QCOMPARE(keysIn("regional-formats"), (QStringList{"date-follows-system", "date-separator"}));
}

void TestRegionalFormats::theSectionTakesThemOverWhenItOpens()
{
    m_section.reset();
    m_settings->clear();
    writeOldKeys(*m_settings);
    open();
    QCOMPARE(m_section->regionalFormats().values().dateSeparator, QString("#"));
    QVERIFY(!m_section->hasChanges());
    QVERIFY(keysIn("localization").isEmpty());
    QCOMPARE(m_settings->value("regional-formats/date-separator").toString(), QString("#"));
}

void TestRegionalFormats::anExportOfAnOlderVersionIsReadAsItIs()
{
    QSettings exported(m_folder->filePath("export.conf"), QSettings::IniFormat);
    writeOldKeys(exported);
    exported.sync();
    const QSettings &asRead = exported;
    m_section->load(asRead);
    QCOMPARE(m_section->regionalFormats().values().dateSeparator, QString("#"));
    QVERIFY(m_section->hasChanges());
    QCOMPARE(exported.value("localization/date-separator").toString(), QString("#"));
    m_section->save();
    QCOMPARE(m_settings->value("regional-formats/date-separator").toString(), QString("#"));
    QVERIFY(keysIn("localization").isEmpty());
}

// The settings window counts as skipped what is not in use after an Import, less what a section says it took
// (CSettingsWindow::use): the old keys of an older file are taken, a key that isn't known still counts.
void TestRegionalFormats::theOldKeysOfAnImportAreNotSkipped()
{
    QSettings exported(m_folder->filePath("export.conf"), QSettings::IniFormat);
    writeOldKeys(exported);
    exported.remove("other");  // the key of another section, which this one doesn't take
    exported.sync();
    const auto skipped = [this](const QSettings &given) {
        m_section->load(given);
        CPassingSettings taken;
        m_section->write(taken.settings());
        return CSettingsFile::countMissing(given, taken.settings()) - m_section->importNoteSettings();
    };
    QCOMPARE(skipped(exported), 0);
    exported.setValue("localization/no-such-setting", "1");
    exported.sync();
    QCOMPARE(skipped(exported), 1);
}

void TestRegionalFormats::type(QLineEdit *field, const QString &text)
{
    field->selectAll();
    QTest::keyClick(field, Qt::Key_Backspace);
    QTest::keyClicks(field, text);
}

namespace {

// The names of the days and months as an English program writes them, for as long as a test runs.
class EnglishNames
{
public:
    EnglishNames() { QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates)); }
    ~EnglishNames() { QLocale::setDefault(m_before); }
    EnglishNames(const EnglishNames &) = delete;
    EnglishNames &operator=(const EnglishNames &) = delete;

private:
    QLocale m_before;
};

} // namespace

void TestRegionalFormats::theMonthIsWrittenSmallOrCapital()
{
    QCOMPARE(CRegionalFormats::toQtFormat("dd-mm-yyyy"), QString("dd-MM-yyyy"));
    QCOMPARE(CRegionalFormats::toQtFormat("d MMM yy"), QString("d MMM yy"));
    QCOMPARE(CRegionalFormats::toQtFormat("'mm' mmmm"), QString("'mm' MMMM"));
    const EnglishNames english;
    CRegionalFormats formats(QLocale("en_US"));
    formats.setFollowsSystem(Group::Date, false);
    CRegionalFormats::Values values = formats.values();
    values.dateOrder = CRegionalFormats::DateOrder::Custom;
    for (const QString format : {"ddd d mmm yyyy", "ddd d MMM yyyy"}) {
        values.dateFormat = format;
        formats.setValues(values);
        QCOMPARE(formats.shortDate(QDate(2026, 4, 25)), QString("Sat 25 Apr 2026"));
    }
}

void TestRegionalFormats::aShortDateInAFormatOfTheUsersOwn()
{
    unfollow(Group::Date);
    QVERIFY(!m_section->legend()->isVisibleTo(m_section.get()));
    QVERIFY(!m_section->dateFormat()->isVisibleTo(m_section.get()));
    m_section->dateOrder()->setCurrentIndex(2);
    emit m_section->dateOrder()->activated(2);
    type(m_section->dateSeparator(), ".");
    m_section->dateOrder()->setCurrentIndex(3);
    emit m_section->dateOrder()->activated(3);
    QCOMPARE(m_section->dateOrder()->currentText(), QString("Custom"));
    // Custom starts from what was on the screen.
    QCOMPARE(m_section->dateFormat()->text(), QString("yyyy.mm.dd"));
    QCOMPARE(example(Group::Date), QString("Example: 2026.04.25"));
    QVERIFY(m_section->dateFormat()->isVisibleTo(m_section.get()) && !m_section->dateSeparator()->isVisibleTo(m_section.get()));
    QVERIFY(m_section->legend()->isVisibleTo(m_section.get()));
    type(m_section->dateFormat(), "dd.mm.yy");
    QCOMPARE(example(Group::Date), QString("Example: 25.04.26"));  // as it is typed, on the date of the examples
    QCOMPARE(m_used->shortDate(QDate(2026, 12, 31)), QString("31.12.26"));
    m_section->save();
    QCOMPARE(m_settings->value("regional-formats/date-order").toString(), QString("custom"));
    QCOMPARE(m_settings->value("regional-formats/date-format").toString(), QString("dd.mm.yy"));
    open();
    QCOMPARE(m_section->dateFormat()->text(), QString("dd.mm.yy"));
    QCOMPARE(example(Group::Date), QString("Example: 25.04.26"));
    // Back to an order: the separator again, and no legend.
    m_section->dateOrder()->setCurrentIndex(0);
    emit m_section->dateOrder()->activated(0);
    QVERIFY(m_section->dateSeparator()->isVisibleTo(m_section.get()) && !m_section->legend()->isVisibleTo(m_section.get()));
}

void TestRegionalFormats::theLongDateShowsOnlyWhenAskedFor()
{
    QVERIFY(m_section->longDateFormat() == nullptr && m_section->followSystem(Group::LongDate) == nullptr);
    open({Group::Date}, true, true);
    // One box for both dates.
    QVERIFY(m_section->longDateFormat() != nullptr && m_section->followSystem(Group::LongDate) == nullptr);
    QVERIFY(m_section->followSystem(Group::Date)->isChecked());
    QVERIFY(!m_section->longDateFormat()->isEnabled() && !m_section->legend()->isVisibleTo(m_section.get()));
    // Following, it is the computer's long date.
    const QString computers = QLocale().toString(QDate(2026, 4, 25), QLocale::system().dateFormat(QLocale::LongFormat));
    QCOMPARE(example(Group::LongDate), "Example: " + computers);
}

void TestRegionalFormats::theLongDateInAFormatOfTheUsersOwn()
{
    const EnglishNames english;
    open({Group::Date}, true, true);
    m_section->followSystem(Group::Date)->click();
    QVERIFY(m_section->longDateFormat()->isEnabled() && m_section->legend()->isVisibleTo(m_section.get()));
    QVERIFY(m_section->dateOrder()->isEnabled() && m_section->dateSeparator()->isEnabled());  // the short date too
    type(m_section->longDateFormat(), "dddd d mmmm yyyy");
    QCOMPARE(example(Group::LongDate), QString("Example: Saturday 25 April 2026"));
    QCOMPARE(m_used->longDate(QDate(2026, 1, 5)), QString("Monday 5 January 2026"));
    // The legend: the letters with fixed values, the names in the language of the program.
    QStringList legend;
    for (const QLabel *label : m_section->legend()->findChildren<QLabel *>())
        legend << label->text();
    for (const QString shown : {"d", "1 \u2026 31", "dd", "01 \u2026 31", "ddd", "Mon", "dddd", "Monday", "m", "1 \u2026 12", "mm", "01 \u2026 12", "mmm", "Jan",
                                "mmmm", "January", "yy", "26", "yyyy", "2026"})
        QVERIFY2(legend.contains(shown), qPrintable(shown));
    m_section->save();
    QCOMPARE(m_settings->value("regional-formats/long-date-follows-system").toBool(), false);
    QCOMPARE(m_settings->value("regional-formats/long-date-format").toString(), QString("dddd d mmmm yyyy"));
    QCOMPARE(m_settings->value("regional-formats/date-follows-system").toBool(), false);
    QVERIFY(!m_settings->contains("regional-formats/date-format"));  // only with Custom
    open({Group::Date}, true, true);
    QCOMPARE(m_section->longDateFormat()->text(), QString("dddd d mmmm yyyy"));
    // Following again, the computer's.
    m_section->followSystem(Group::Date)->click();
    QVERIFY(!m_section->legend()->isVisibleTo(m_section.get()));
    QVERIFY(!m_section->longDateFormat()->isEnabled() && !m_section->dateOrder()->isEnabled());
    QCOMPARE(m_section->longDateFormat()->text(), CRegionalFormats().values().longDateFormat);
}

void TestRegionalFormats::aDateWithItsOwnFormatOfBeforeIsKept()
{
    const CRegionalFormats::Values computers = CRegionalFormats().values();
    // Only the long date had a format of its own: the short one keeps the computer's values.
    m_settings->setValue("regional-formats/long-date-follows-system", false);
    m_settings->setValue("regional-formats/long-date-format", "d mmmm yyyy");
    open({Group::Date}, true, true);
    QVERIFY(!m_section->followSystem(Group::Date)->isChecked() && !m_section->hasChanges());
    QCOMPARE(m_section->longDateFormat()->text(), QString("d mmmm yyyy"));
    QCOMPARE(m_section->regionalFormats().values().dateOrder, computers.dateOrder);
    QCOMPARE(m_section->dateSeparator()->text(), computers.dateSeparator);
    // Only the short date had one.
    m_settings->clear();
    m_settings->setValue("regional-formats/date-follows-system", false);
    m_settings->setValue("regional-formats/date-order", "YMD");
    m_settings->setValue("regional-formats/date-separator", "~");
    open({Group::Date}, true, true);
    QVERIFY(!m_section->followSystem(Group::Date)->isChecked());
    QCOMPARE(example(Group::Date), QString("Example: 2026~04~25"));
    QCOMPARE(m_section->longDateFormat()->text(), computers.longDateFormat);
    QVERIFY(m_section->longDateFormat()->isEnabled());
    // An Import of such a file gives the same.
    const QSettings older(m_settings->fileName(), QSettings::IniFormat);
    m_settings->sync();
    QSettings empty(m_folder->filePath("empty.conf"), QSettings::IniFormat);
    CRegionalFormatsSection section({{Group::Date}, true, true}, empty, [](const CRegionalFormats &) {});
    QVERIFY(section.followSystem(Group::Date)->isChecked());
    section.load(older);
    QVERIFY(!section.followSystem(Group::Date)->isChecked());
    QCOMPARE(section.example(Group::Date)->text(), QString("Example: 2026~04~25"));
    QCOMPARE(section.longDateFormat()->text(), computers.longDateFormat);
    // The defaults: both follow.
    section.restoreDefaults();
    QVERIFY(section.followSystem(Group::Date)->isChecked() && !section.longDateFormat()->isEnabled());
}

void TestRegionalFormats::theDatesStandInTheirOrder()
{
    open({Group::Date}, true, true);
    m_section->followSystem(Group::Date)->click();
    m_section->resize(800, 900);
    m_section->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_section.get()));
    const auto top = [this](const QWidget *part) { return part->mapTo(m_section.get(), QPoint()).y(); };
    const auto heading = [this](const QString &text) {
        for (const QLabel *label : m_section->findChildren<QLabel *>()) {
            if (label->text() == text && label->font().bold())
                return label;
        }
        return static_cast<const QLabel *>(nullptr);
    };
    const QLabel *shortDate = heading("Short date"), *longDate = heading("Long date");
    QVERIFY(shortDate != nullptr && longDate != nullptr);
    const QList<int> tops{top(m_section->followSystem(Group::Date)), top(shortDate), top(m_section->dateOrder()), top(m_section->dateSeparator()),
                          top(m_section->example(Group::Date)), top(longDate), top(m_section->longDateFormat()), top(m_section->example(Group::LongDate))};
    QVERIFY(std::is_sorted(tops.cbegin(), tops.cend()));
    // More room above the long date than between a heading and its fields.
    const QLabel *before = m_section->example(Group::Date);
    QVERIFY(top(longDate) - top(before) - before->height() > top(m_section->dateOrder()) - top(shortDate) - shortDate->height());
}

void TestRegionalFormats::theFieldsOfTheDatesStartAtOnePlaceAndTheFrameKeepsItsHeight()
{
    const auto back = qScopeGuard([] { chrono::setProgramScale(100); });
    open({Group::Date, Group::Time}, true, true);
    m_section->resize(800, 1200);
    m_section->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_section.get()));
    const auto place = [this](const QWidget *part) { return part->mapTo(m_section.get(), QPoint()); };
    const auto choose = [this](int order) {
        m_section->dateOrder()->setCurrentIndex(order);
        emit m_section->dateOrder()->activated(order);
    };
    const auto settled = [] {
        // In the order they were posted: a new scale first lets every part measure itself again, then the layouts follow.
        QCoreApplication::sendPostedEvents();
        QCoreApplication::processEvents();
    };
    QLabel *format = nullptr;
    for (QLabel *label : m_section->findChildren<QLabel *>()) {
        if (label->text() == QLatin1String("Format"))
            format = label;
    }
    QVERIFY(format != nullptr);
    for (const int scale : {100, 125, 150}) {
        chrono::setProgramScale(scale);
        // A long word for Format, as another language may have.
        for (const QString word : {"Format", "A much longer word"}) {
            format->setText(word);
            settled();
            const int left = place(m_section->dateOrder()).x();
            const int below = place(m_section->followSystem(Group::Time)).y();
            QCOMPARE(place(m_section->longDateFormat()).x(), left);
            m_section->followSystem(Group::Date)->click();  // no longer following
            settled();
            QVERIFY(m_section->legend()->isVisible());
            // Both sides are equally high; no room is kept for the hidden legend.
            const QLabel *last = nullptr;
            for (const QLabel *label : m_section->findChildren<QLabel *>()) {
                if (label->text().startsWith(QStringLiteral("Example")) && place(label).y() < below)
                    last = last == nullptr || place(label).y() > place(last).y() ? label : last;
            }
            QCOMPARE(place(last).y() + last->height() - place(m_section->followSystem(Group::Date)).y(), m_section->legend()->height());
            for (const QLabel *letters : m_section->legend()->findChildren<QLabel *>())
                QVERIFY(letters->height() == letters->sizeHint().height() && letters->geometry().bottom() < m_section->legend()->height());
            QCOMPARE(place(m_section->dateSeparator()).x(), left);
            QCOMPARE(place(m_section->followSystem(Group::Time)).y(), below);
            choose(3);  // Custom
            settled();
            QCOMPARE(place(m_section->dateOrder()).x(), left);
            QCOMPARE(place(m_section->dateFormat()).x(), left);
            QCOMPARE(place(m_section->longDateFormat()).x(), left);
            QCOMPARE(place(m_section->followSystem(Group::Time)).y(), below);
            m_section->followSystem(Group::Date)->click();
            settled();
            QVERIFY(!m_section->legend()->isVisible());
            QCOMPARE(place(m_section->followSystem(Group::Time)).y(), below);
        }
    }
}

void TestRegionalFormats::theGapsAboveTheHeadingsOfTheDatesAreTheSame()
{
    const auto back = qScopeGuard([] { chrono::setProgramScale(100); });
    QList<int> gaps;
    // With the long date, and in a program without it.
    for (const bool hasLongDate : {true, false}) {
        chrono::setProgramScale(100);
        open({Group::Date}, true, hasLongDate);
        m_section->resize(1000, 1200);
        m_section->show();
        QVERIFY(QTest::qWaitForWindowExposed(m_section.get()));
        const auto top = [this](const QWidget *part) { return part->mapTo(m_section.get(), QPoint()).y(); };
        const auto label = [this](const QString &start) {
            for (QLabel *one : m_section->findChildren<QLabel *>()) {
                if (one->text().startsWith(start))
                    return one;  // the short date stands first
            }
            return static_cast<QLabel *>(nullptr);
        };
        for (const int scale : {100, 125, 150, 200}) {
            chrono::setProgramScale(scale);
            QCoreApplication::sendPostedEvents();
            QCoreApplication::processEvents();
            const QWidget *follow = m_section->followSystem(Group::Date);
            const int above = top(label(QStringLiteral("Short date"))) - top(follow) - follow->height();
            if (hasLongDate) {
                const QLabel *example = label(QStringLiteral("Example"));
                QCOMPARE(above, top(label(QStringLiteral("Long date"))) - top(example) - example->height());
                gaps.append(above);
            } else {
                QCOMPARE(above, gaps.takeFirst());
            }
        }
    }
}

void TestRegionalFormats::theNamesAreInTheProgramsLanguage()
{
    // A Dutch computer, a program in English.
    const QLocale before;
    const auto back = qScopeGuard([&before] {
        QLocale::setDefault(before);
        CRegionalFormats::setProgramLanguage(QString());
    });
    QLocale::setDefault(QLocale(QLocale::Dutch, QLocale::Netherlands));
    CRegionalFormats::setProgramLanguage(QStringLiteral("en_US"));
    open({Group::Date}, true, true);
    m_section->followSystem(Group::Date)->click();
    type(m_section->longDateFormat(), "dddd d mmmm yyyy");
    QCOMPARE(example(Group::LongDate), QString("Example: Saturday 25 April 2026"));
    QCOMPARE(m_used->longDate(QDate(2026, 1, 5)), QString("Monday 5 January 2026"));
    QStringList legend;
    for (const QLabel *label : m_section->legend()->findChildren<QLabel *>())
        legend << label->text();
    for (const QString shown : {"Mon", "Monday", "Jan", "January"})
        QVERIFY2(legend.contains(shown), qPrintable(shown));
    QVERIFY(!legend.contains("maandag"));
}

void TestRegionalFormats::theNamesInDutchGermanAndJapanese()
{
    const auto back = qScopeGuard([] { CRegionalFormats::setProgramLanguage(QString()); });
    CRegionalFormats formats;
    CRegionalFormats::Values values = formats.values();
    values.longDateFormat = QStringLiteral("dddd d mmmm yyyy");
    formats.setFollowsSystem(Group::LongDate, false);
    formats.setValues(values);
    const QDate saturday(2026, 4, 25);
    CRegionalFormats::setProgramLanguage(QStringLiteral("nl"));
    QCOMPARE(formats.longDate(saturday), QString("zaterdag 25 april 2026"));
    CRegionalFormats::setProgramLanguage(QStringLiteral("de"));
    QCOMPARE(formats.longDate(saturday), QString("Samstag 25 April 2026"));
    CRegionalFormats::setProgramLanguage(QStringLiteral("ja"));
    QCOMPARE(formats.longDate(saturday), QString("土曜日 25 4月 2026"));
}

void TestRegionalFormats::aChangeOfLanguageIsShownAtOnce()
{
    const auto back = qScopeGuard([] { CRegionalFormats::setProgramLanguage(QString()); });
    CRegionalFormats::setProgramLanguage(QStringLiteral("en_US"));
    open({Group::Date}, true, true);
    m_section->followSystem(Group::Date)->click();
    type(m_section->longDateFormat(), "dddd d mmmm yyyy");
    QCOMPARE(example(Group::LongDate), QString("Example: Saturday 25 April 2026"));
    // What a program does when the user chooses German: the names first, then the texts shown again.
    CRegionalFormats::setProgramLanguage(QStringLiteral("de"));
    QEvent changed(QEvent::LanguageChange);
    QApplication::sendEvent(m_section.get(), &changed);
    QCOMPARE(example(Group::LongDate), QString("Example: Samstag 25 April 2026"));
    QStringList legend;
    for (const QLabel *label : m_section->legend()->findChildren<QLabel *>())
        legend << label->text();
    QVERIFY(legend.contains("Montag"));
    QVERIFY(legend.contains("Januar"));
    QVERIFY(!legend.contains("Monday"));
}

void TestRegionalFormats::theDateStaysTogetherBesideTheLegend()
{
    unfollow(Group::Date);
    m_section->dateOrder()->setCurrentIndex(3);
    emit m_section->dateOrder()->activated(3);
    m_section->resize(800, 900);
    m_section->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_section.get()));
    QVERIFY(m_section->legend()->isVisible());
    // The gap, the heading and the Order come right under Follow the system, though the legend beside them is taller.
    const QWidget *follow = m_section->followSystem(Group::Date);
    const int followBottom = follow->mapTo(m_section.get(), QPoint(0, follow->height())).y();
    const int orderTop = m_section->dateOrder()->mapTo(m_section.get(), QPoint(0, 0)).y();
    QVERIFY2(orderTop - followBottom < 3 * follow->height(), qPrintable(QString::number(orderTop - followBottom)));
    QVERIFY(m_section->legend()->height() > orderTop - follow->mapTo(m_section.get(), QPoint(0, 0)).y());
}

QTEST_MAIN(TestRegionalFormats)
#include "test_regional_formats.moc"
