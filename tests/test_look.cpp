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
#include "chrono/look/scaled_sizes.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/window_colours.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/underlined_letters.h"
#include "chrono/look/window_place.h"

#include <QApplication>
#include <QAbstractItemView>
#include <QComboBox>
#include <QScopeGuard>
#include <QPushButton>
#include <QSettings>
#include <QStyleFactory>
#include <QTemporaryDir>
#include <QVBoxLayout>
#include <QWidget>
#include <QtTest>

#include <memory>

// --- Version ------------------------------------------------------------
// test_look.cpp 3.0.12

// --- Version history ----------------------------------------------------
// v3.0.12: The theme colours are read from the colour table of the style
// v2.1.5: An enabled dropdown in the dark look is dark
// v1.1.1: Initial release: the look and the UI scaling of the library, in windows of its own

using namespace chrono;

class TestLook : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanup();
    void theProgramFontIsNotoSansAtTenPoints();
    void theScalingStaysWithinItsLimitsAndSteps();
    void aSizeAt100PercentFollowsTheScaling();
    void whenScaledRunsNowAndAtEveryChangeWhileItsOwnerLives();
    void theStyleScalesWhatItDraws();
    void darkAndLightGiveTheirOwnColours();
    void anEnabledDropdownInTheDarkLookIsDark();
    void aThemeIsKeptByItsName();
    void theLibraryHasItsOwnIcons();
    void aWindowOpensWhereItWasLeftAtItsSize();
    void theKeptSizeIsAt100Percent();
    void theUnderlinesShowOnlyWhileAltIsHeld();

private:
    QTemporaryDir m_folder;
};

void TestLook::initTestCase()
{
    QApplication::setStyle(new ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    useLibraryLook();
    UnderlinedLetters::follow();
    QVERIFY(m_folder.isValid());
}

void TestLook::cleanup()
{
    setProgramScale(100);
    qobject_cast<ScaledStyle *>(QApplication::style())->setColours(ColourTable::light());
}

void TestLook::theProgramFontIsNotoSansAtTenPoints()
{
    QCOMPARE(programFontAtFullSize().family(), QStringLiteral("Noto Sans"));
    QCOMPARE(programFontAtFullSize().pointSizeF(), 10.0);
    QCOMPARE(QApplication::font().family(), QStringLiteral("Noto Sans"));
}

void TestLook::theScalingStaysWithinItsLimitsAndSteps()
{
    QCOMPARE(validProgramScale(10), smallestProgramScale);
    QCOMPARE(validProgramScale(900), largestProgramScale);
    QCOMPARE(validProgramScale(150), 150);
    setProgramScale(150);
    QCOMPARE(programScale(), 150);
}

void TestLook::aSizeAt100PercentFollowsTheScaling()
{
    QWidget field;
    setScaledFixedWidth(&field, 100);
    QCOMPARE(field.width(), 100);
    setProgramScale(150);
    QCOMPARE(scaledSize(100), 150);
    QCOMPARE(field.width(), 150);
    QCOMPARE(QApplication::font().pointSizeF(), 15.0);
}

void TestLook::whenScaledRunsNowAndAtEveryChangeWhileItsOwnerLives()
{
    int runs = 0;
    auto owner = std::make_unique<QObject>();
    whenScaled(owner.get(), [&runs] { ++runs; });
    QCOMPARE(runs, 1);
    setProgramScale(125);
    QCOMPARE(runs, 2);
    owner.reset();
    setProgramScale(100);
    QCOMPARE(runs, 2);
}

void TestLook::theStyleScalesWhatItDraws()
{
    const int atFull = QApplication::style()->pixelMetric(QStyle::PM_IndicatorWidth);
    setProgramScale(200);
    QCOMPARE(QApplication::style()->pixelMetric(QStyle::PM_IndicatorWidth), 2 * atFull);
}

void TestLook::darkAndLightGiveTheirOwnColours()
{
    QVERIFY(ColourTable::dark().colour(ColourRole::GroupBorder) != ColourTable::light().colour(ColourRole::GroupBorder));
    useTheme(Theme::Dark);
    QVERIFY(coloursOf(nullptr).isDark());
    QCOMPARE(coloursOf(nullptr).colour(ColourRole::GroupBorder), ColourTable::dark().colour(ColourRole::GroupBorder));
    useTheme(Theme::Light);
    QVERIFY(darkPalette().color(QPalette::Window).lightness() < lightPalette().color(QPalette::Window).lightness());
}

void TestLook::anEnabledDropdownInTheDarkLookIsDark()
{
    const QPalette before = QApplication::palette();
    const auto restore = [&before] {
        qobject_cast<ScaledStyle *>(QApplication::style())->setColours(ColourTable::light());
        QApplication::setPalette(before);
        // The menus and dropdown lists that useTheme gave their own palette take the window's again.
        for (const char *kind : {"QMenu", "QComboBoxPrivateContainer", "QComboBoxListView"})
            QApplication::setPalette(QPalette(), kind);
    };
    auto back = qScopeGuard(restore);
    useTheme(Theme::Dark);
    QComboBox dropdown;
    dropdown.addItem(QStringLiteral("DD-MM-YYYY"));
    dropdown.resize(200, dropdown.sizeHint().height());
    const QImage drawn = dropdown.grab().toImage();
    // Right of its text and left of its arrow: the face of the box, and its text light on it.
    const QColor face = drawn.pixelColor(drawn.width() / 2, drawn.height() / 2);
    QVERIFY2(face.lightness() < 100, qPrintable(face.name()));
    QVERIFY(dropdown.palette().color(QPalette::ButtonText).lightness() - face.lightness() > 100);
    QVERIFY(coloursOf(&dropdown).isDark());
    // Afterwards nothing of the dark look is left for the next test.
    back.dismiss();
    restore();
    QComboBox after;
    QCOMPARE(after.view()->palette().color(QPalette::Base), before.color(QPalette::Base));
}

void TestLook::aThemeIsKeptByItsName()
{
    for (const Theme theme : {Theme::System, Theme::Light, Theme::Dark})
        QCOMPARE(themeFromName(themeName(theme)), theme);
    QVERIFY(isDark(Theme::Dark));
    QVERIFY(!isDark(Theme::Light));
}

void TestLook::theLibraryHasItsOwnIcons()
{
    QVERIFY(!toolbarIcon(QStringLiteral("ok")).isNull());
    QVERIFY(!toolbarIcon(QStringLiteral("message-warning")).isNull());
}

void TestLook::aWindowOpensWhereItWasLeftAtItsSize()
{
    QSettings settings(m_folder.filePath(QStringLiteral("place.ini")), QSettings::IniFormat);
    QPoint left;
    {
        QWidget window;
        new WindowPlace(&window, settings, QStringLiteral("example"), QSize(300, 200));
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        window.resize(320, 240);
        window.move(window.pos() + QPoint(15, 10));
        left = window.pos();
        window.hide();
    }
    QWidget again;
    new WindowPlace(&again, settings, QStringLiteral("example"), QSize(300, 200));
    again.show();
    QVERIFY(QTest::qWaitForWindowExposed(&again));
    QCOMPARE(again.size(), QSize(320, 240));
    QCOMPARE(again.pos(), left);
}

void TestLook::theKeptSizeIsAt100Percent()
{
    QSettings settings(m_folder.filePath(QStringLiteral("scaled.ini")), QSettings::IniFormat);
    setProgramScale(200);
    {
        QWidget window;
        new WindowPlace(&window, settings, QStringLiteral("example"));
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        window.resize(400, 300);
        window.hide();
    }
    QCOMPARE(settings.value(QStringLiteral("example-size")).toSizeF(), QSizeF(200, 150));
    setProgramScale(100);
    QWidget again;
    new WindowPlace(&again, settings, QStringLiteral("example"));
    again.show();
    QVERIFY(QTest::qWaitForWindowExposed(&again));
    QCOMPARE(again.size(), QSize(200, 150));
}

void TestLook::theUnderlinesShowOnlyWhileAltIsHeld()
{
    QWidget window;
    auto *button = new QPushButton(QStringLiteral("&Save"), &window);
    (new QVBoxLayout(&window))->addWidget(button);
    window.show();
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    QVERIFY(!UnderlinedLetters::showIn(button));
    QTest::keyPress(button, Qt::Key_Alt, Qt::AltModifier);
    QVERIFY(UnderlinedLetters::showIn(button));
    QTest::keyRelease(button, Qt::Key_Alt);
    QVERIFY(!UnderlinedLetters::showIn(button));
}

QTEST_MAIN(TestLook)

#include "test_look.moc"
