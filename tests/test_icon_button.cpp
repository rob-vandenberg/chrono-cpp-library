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

#include "chrono/icon_button/c_icon_button.h"
#include "chrono/look/library_look.h"
#include "chrono/look/theme.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QFontDatabase>
#include <QPainter>
#include <QtTest>

#include <memory>

// --- Version ------------------------------------------------------------
// test_icon_button.cpp 4.0.62

// --- Version history ----------------------------------------------------
// v4.0.62: Initial release: the colours of every state, plain and coloured symbols, and where they are drawn (D-054)

using namespace chrono;

namespace {

const QString star = QStringLiteral("\u2605");
const QString dots = QStringLiteral("\u22EE");
const QString closedLock = QStringLiteral("\U0001F512");
const QString openLock = QStringLiteral("\U0001F513");

const QColor normalIcon(200, 0, 0), normalBackground(0, 0, 80), normalBorder(0, 0, 160);
const QColor activeIcon(200, 100, 0), activeBackground(0, 80, 0), activeBorder(0, 160, 0);
const QColor hoverIcon(200, 0, 200), hoverBackground(80, 80, 0), hoverBorder(160, 160, 0);

ColourTable ninePlainColours()
{
    ColourTable table = ColourTable::dark();
    table.setColour(ColourRole::IconButtonIcon, normalIcon);
    table.setColour(ColourRole::IconButtonBackground, normalBackground);
    table.setColour(ColourRole::IconButtonBorder, normalBorder);
    table.setColour(ColourRole::IconButtonActiveIcon, activeIcon);
    table.setColour(ColourRole::IconButtonActiveBackground, activeBackground);
    table.setColour(ColourRole::IconButtonActiveBorder, activeBorder);
    table.setColour(ColourRole::IconButtonHoverIcon, hoverIcon);
    table.setColour(ColourRole::IconButtonHoverBackground, hoverBackground);
    table.setColour(ColourRole::IconButtonHoverBorder, hoverBorder);
    return table;
}

// Whether a pixel of the picture has exactly this colour.
bool holds(const QImage& image, const QColor& colour)
{
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            if (image.pixelColor(x, y) == colour)
                return true;
    return false;
}

// The place of everything in the icon's square that is not the background.
QRect drawnIn(const QImage& image, const QRect& square, const QColor& background)
{
    QRect drawn;
    for (int y = square.top(); y <= square.bottom(); ++y)
        for (int x = square.left(); x <= square.right(); ++x)
            if (image.pixelColor(x, y) != background)
                drawn |= QRect(x, y, 1, 1);
    return drawn;
}

} // namespace

class TestIconButton : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void everyStateHasItsColours();
    void theKeyboardShowsAsTheMouse();
    void aSymbolTakesTheColourAnIconKeepsItsOwn();
    void aColouredSymbolKeepsItsColours();
    void aSymbolIsInTheMiddle_data();
    void aSymbolIsInTheMiddle();
    void theTwoPadlocksDoNotJump();

private:
    // The button's picture; its colours are looked up in it.
    void looks(const QColor& icon, const QColor& background, const QColor& border);
    void mouse(bool isOn);

    std::unique_ptr<QWidget> m_window;
    CIconButton* m_button = nullptr;
};

void TestIconButton::initTestCase()
{
    useLibraryLook();
}

void TestIconButton::init()
{
    m_window = std::make_unique<QWidget>();
    m_window->resize(200, 200);
    giveOwnColours(m_window.get(), ninePlainColours());
    m_button = new CIconButton(m_window.get());
    m_button->setGeometry(50, 50, 44, 44);
    m_button->setIconSize(QSize(32, 32));
    m_button->setSymbol(star);
    m_button->setFocusPolicy(Qt::TabFocus);
    m_window->show();
    m_window->setAttribute(Qt::WA_KeyboardFocusChange, false);
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    m_button->clearFocus();
    mouse(false);
}

void TestIconButton::mouse(bool isOn)
{
    if (isOn) {
        QEnterEvent enter(QPointF(20, 20), QPointF(70, 70), m_button->mapToGlobal(QPointF(20, 20)));
        QCoreApplication::sendEvent(m_button, &enter);
    } else {
        QEvent leave(QEvent::Leave);
        QCoreApplication::sendEvent(m_button, &leave);
    }
    m_button->setAttribute(Qt::WA_UnderMouse, isOn);
}

void TestIconButton::looks(const QColor& icon, const QColor& background, const QColor& border)
{
    const QImage image = m_button->grab().toImage();
    QCOMPARE(m_button->iconColour(), icon);
    QCOMPARE(image.pixelColor(22, 22), icon);
    QCOMPARE(image.pixelColor(22, 4), background);
    QCOMPARE(image.pixelColor(22, 1), border);
}

void TestIconButton::everyStateHasItsColours()
{
    looks(normalIcon, normalBackground, normalBorder);
    mouse(true);
    looks(hoverIcon, hoverBackground, hoverBorder);
    m_button->setDown(true);
    looks(activeIcon, activeBackground, activeBorder);
    m_button->setDown(false);
    m_button->setCheckable(true);
    m_button->setChecked(true);
    // Switched on with the mouse on it: hover, in the border of a button that is on.
    looks(hoverIcon, hoverBackground, activeBorder);
    mouse(false);
    looks(activeIcon, activeBackground, activeBorder);
    m_button->setChecked(false);
    looks(normalIcon, normalBackground, normalBorder);
    m_button->setEnabled(false);
    looks(ColourTable::dark().colour(ColourRole::TextDisabled), normalBackground, normalBorder);
}

void TestIconButton::theKeyboardShowsAsTheMouse()
{
    m_window->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(m_window.get()));
    QTest::keyClick(m_window.get(), Qt::Key_Tab);
    QTRY_VERIFY(m_button->hasFocus());
    looks(hoverIcon, hoverBackground, hoverBorder);
    QTest::keyPress(m_button, Qt::Key_Space);
    looks(activeIcon, activeBackground, activeBorder);
    QTest::keyRelease(m_button, Qt::Key_Space);
    looks(hoverIcon, hoverBackground, hoverBorder);
}

void TestIconButton::aSymbolTakesTheColourAnIconKeepsItsOwn()
{
    // The (i) is blue in every state, as its file says; none of the icon colours is in it.
    m_button->setSymbol(QString());
    m_button->setIcon(toolbarIcon(QStringLiteral("message-information")));
    QImage of32(32, 32, QImage::Format_ARGB32_Premultiplied);
    of32.fill(hoverBackground);
    {
        QPainter painter(&of32);
        m_button->icon().paint(&painter, of32.rect());
    }
    mouse(true);
    const QImage shown = m_button->grab(QRect(6, 6, 32, 32)).toImage();
    for (const QPoint& place : {QPoint(16, 6), QPoint(8, 16), QPoint(24, 16), QPoint(16, 16)})
        QCOMPARE(shown.pixelColor(place), of32.pixelColor(place));
    QVERIFY(!holds(m_button->grab().toImage(), hoverIcon));
}

void TestIconButton::aColouredSymbolKeepsItsColours()
{
    if (!QFontDatabase::families().contains(QStringLiteral("Noto Color Emoji")))
        QSKIP("The font Noto Color Emoji is not on this computer.");
    m_button->setSymbol(closedLock);
    const QImage normal = m_button->grab().toImage();
    QVERIFY(!holds(normal, normalIcon));
    // Drawn on a background of the same colour it is the same in every state.
    ColourTable same = ninePlainColours();
    same.setColour(ColourRole::IconButtonHoverBackground, normalBackground);
    same.setColour(ColourRole::IconButtonHoverBorder, normalBorder);
    giveOwnColours(m_window.get(), same);
    mouse(true);
    QCOMPARE(m_button->grab().toImage(), normal);
    // Disabled it is paler, not gone and not in the disabled text colour.
    m_button->setEnabled(false);
    const QImage disabled = m_button->grab().toImage();
    QVERIFY(disabled != normal);
    QVERIFY(!holds(disabled, same.colour(ColourRole::TextDisabled)));
    QVERIFY(!drawnIn(disabled, QRect(8, 8, 28, 28), normalBackground).isEmpty());
}

void TestIconButton::aSymbolIsInTheMiddle_data()
{
    QTest::addColumn<QString>("symbol");
    QTest::addColumn<int>("percent");
    for (const int percent : {100, 115, 150, 200}) {
        QTest::addRow("star %d", percent) << star << percent;
        QTest::addRow("dots %d", percent) << dots << percent;
        QTest::addRow("closed lock %d", percent) << closedLock << percent;
        QTest::addRow("open lock %d", percent) << openLock << percent;
    }
}

void TestIconButton::aSymbolIsInTheMiddle()
{
    // A border in the colour of the background, as an existing theme has it.
    ColourTable table = ninePlainColours();
    table.setColour(ColourRole::IconButtonBorder, normalBackground);
    giveOwnColours(m_window.get(), table);
    QFETCH(QString, symbol);
    QFETCH(int, percent);
    const int icon = qRound(16 * percent / 100.0);
    const int side = icon + 8;
    m_button->setIconSize(QSize(icon, icon));
    m_button->resize(side, side);
    m_button->setSymbol(symbol);
    const QRect square(4, 4, icon, icon);
    const QRect drawn = drawnIn(m_button->grab().toImage(), square, normalBackground);
    // As large as the round icons beside it: nearly the whole height, or for a wide one the width.
    QVERIFY2(std::max(drawn.width(), drawn.height()) >= icon * 0.75, qPrintable(QStringLiteral("%1 x %2").arg(drawn.width()).arg(drawn.height())));
    const QPointF off = QRectF(drawn).center() - QRectF(square).center();
    QVERIFY2(qAbs(off.x()) <= 0.5 + icon * 0.03 && qAbs(off.y()) <= 0.5 + icon * 0.03, qPrintable(QStringLiteral("%1, %2").arg(off.x()).arg(off.y())));
}

void TestIconButton::theTwoPadlocksDoNotJump()
{
    if (!QFontDatabase::families().contains(QStringLiteral("Noto Color Emoji")))
        QSKIP("The font Noto Color Emoji is not on this computer.");
    m_button->setSymbols(openLock, closedLock);
    m_button->setCheckable(true);
    const QRect off = drawnIn(m_button->grab().toImage(), QRect(6, 6, 32, 32), normalBackground);
    m_button->setChecked(true);
    const QRect on = drawnIn(m_button->grab().toImage(), QRect(6, 6, 32, 32), activeBackground);
    // The body stands on the same line, and is as large.
    QVERIFY(qAbs(off.bottom() - on.bottom()) <= 1);
    QVERIFY(qAbs(off.height() - on.height()) <= 2);
}

QTEST_MAIN(TestIconButton)
#include "test_icon_button.moc"
