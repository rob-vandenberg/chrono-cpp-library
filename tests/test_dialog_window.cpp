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

#include "chrono/about_box/c_about_box.h"
#include "chrono/dialog/c_dialog_window.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/dialog/c_wrapped_label.h"
#include "chrono/look/library_look.h"

#include <QApplication>
#include <QLineEdit>
#include <QMainWindow>
#include <QProxyStyle>
#include <QPushButton>
#include <QScreen>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QVBoxLayout>

#include <cstdlib>

// --- Version ------------------------------------------------------------
// test_dialog_window.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: A line for messages; own words with the icon of a predefined button (D-080)
// v5.1.79: The two kinds of windows (D-073)
// v5.1.75: Initial release: CDialogWindow, and the About box on it (D-070)

namespace {

bool isCentredOn(const QWidget &window, const QRect &over)
{
    const QPoint off = window.geometry().center() - over.center();
    return std::abs(off.x()) <= 1 && std::abs(off.y()) <= 1;
}

} // namespace

class TestDialogWindow : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() { chrono::useLibraryLook(); }

    void aWindowBesideTheMainWindow();
    void aWindowWithFieldsBlocks();
    void itsMessageWrapsAndTheHeightFollows();
    void aMessageStandsInTheRoomAboveTheButtons();
    void ownWordsKeepTheIconOfTheirButton();
    void itOpensCentredEveryTimeWhenItBlocks();
    void itOpensCentredAndThenWhereItWasLeft();
    void itKeepsItsPlaceForTheNextStart();
    void aWindowWithContentsKeepsItsPlaceToo();
    void theAboutBoxIsOne();
};

void TestDialogWindow::aWindowBesideTheMainWindow()
{
    CDialogWindow window;
    QVERIFY(!window.windowFlags().testFlag(Qt::WindowMinimizeButtonHint));
    QVERIFY(window.windowFlags().testFlag(Qt::WindowMaximizeButtonHint));
    QVERIFY(window.windowFlags().testFlag(Qt::WindowCloseButtonHint));
    QVERIFY(window.maximumWidth() > window.minimumWidth());
    // Above its own program alone, and it blocks nothing.
    QCOMPARE(window.windowType(), Qt::Dialog);
    QVERIFY(!window.windowFlags().testFlag(Qt::WindowStaysOnTopHint));
    QMainWindow main;
    main.show();
    window.show();
    QVERIFY(!CWindowBlocker::isBlocked(&main));
}

void TestDialogWindow::aWindowWithFieldsBlocks()
{
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    CDialogWindow window(&main);
    window.setBlocking(true);
    auto *contents = new QVBoxLayout;
    auto *field = new QLineEdit;
    contents->addWidget(field);
    window.setContents(contents, {CDialog::Ok, CDialog::Cancel});
    window.setFirstSize(QSize(420, 0));
    QVERIFY(!window.windowFlags().testFlag(Qt::WindowMinimizeButtonHint));
    QVERIFY(!window.windowFlags().testFlag(Qt::WindowMaximizeButtonHint));
    QVERIFY(window.windowFlags().testFlag(Qt::WindowCloseButtonHint));
    QTimer::singleShot(0, &window, [&] {
        QVERIFY(QApplication::activeModalWidget() == nullptr);
        QVERIFY(CWindowBlocker::isBlocked(&main));
        QVERIFY(!main.close());
        // The first size, the spacing standard, and room to grow.
        QCOMPARE(window.width(), 420 + 2 * CDialog::edge);
        QCOMPARE(field->mapTo(&window, QPoint(0, 0)), QPoint(CDialog::edge, CDialog::edge));
        const QPushButton *ok = window.pushButton(CDialog::Ok);
        QCOMPARE(ok->mapTo(&window, QPoint(0, 0)).y() - field->geometry().bottom() - 1 - CDialog::edge, CDialog::aboveButtons);
        QVERIFY(window.maximumWidth() > window.width());
        QVERIFY(window.focusWidget() == field);
        QTest::keyClick(field, Qt::Key_Return);
    });
    QCOMPARE(window.exec(), int(QDialog::Accepted));
    QCOMPARE(window.clickedButton(), CDialog::Button(CDialog::Ok));
    QTimer::singleShot(0, &window, [&] { QTest::keyClick(&window, Qt::Key_Escape); });
    QCOMPARE(window.exec(), int(QDialog::Rejected));
    QVERIFY(!CWindowBlocker::isBlocked(&main));
    QVERIFY(main.close());
}

void TestDialogWindow::itsMessageWrapsAndTheHeightFollows()
{
    QMainWindow main;
    main.show();
    CDialogWindow window(&main);
    window.setBlocking(true);
    auto *contents = new QVBoxLayout;
    auto *message = new CWrappedLabel(QStringLiteral("a_long_file_name_").repeated(8) + QStringLiteral(" and some words"));
    contents->addWidget(message);
    contents->addWidget(new QLineEdit);
    window.setContents(contents, {CDialog::Ok, CDialog::Cancel});
    window.setFirstSize(QSize(420, 0));
    window.show();
    const auto isWhole = [message] { return message->height() >= message->heightForWidth(message->width()); };
    QTRY_VERIFY(isWhole());
    const QSize first = window.size();
    window.resize(window.minimumWidth(), first.height());
    QTRY_VERIFY(window.width() < first.width());
    QTRY_VERIFY(isWhole());
    QVERIFY(window.height() > first.height());
    // Wide again: as high as before. Made higher by the user, it stays higher.
    window.resize(first.width(), window.height());
    QTRY_COMPARE(window.height(), first.height());
    window.resize(first.width(), first.height() + 100);
    message->setText(QStringLiteral("Short"));
    QTRY_VERIFY(window.minimumHeight() < first.height());
    QCOMPARE(window.height(), first.height() + 100);
    // Another message while it is open, too long for the height there is.
    window.resize(first.width(), window.minimumHeight());
    message->setText(QStringLiteral("many words ").repeated(40));
    QTRY_VERIFY(isWhole() && window.height() > first.height());
}

void TestDialogWindow::aMessageStandsInTheRoomAboveTheButtons()
{
    QMainWindow main;
    main.show();
    CDialogWindow window(&main);
    window.setBlocking(true);
    auto *contents = new QVBoxLayout;
    auto *field = new QLineEdit;
    contents->addWidget(field);
    window.setContents(contents, {CDialog::Ok, CDialog::Cancel});
    window.setFirstSize(QSize(420, 0));
    auto *message = new CWrappedLabel;
    window.setMessageLine(message);
    window.show();
    const auto room = [&] {
        const int under = field->mapTo(&window, QPoint(0, field->height())).y();
        return window.pushButton(CDialog::Ok)->mapTo(&window, QPoint(0, 0)).y() - under;
    };
    QTRY_COMPARE(room(), CDialog::aboveButtons);
    const QSize first = window.size();
    // Nothing moves for a message of one line.
    message->setText(QStringLiteral("There is already a file with this name."));
    QTRY_COMPARE(message->height(), message->minimumHeight());
    QVERIFY(message->height() >= message->fontMetrics().height());
    QCOMPARE(room(), CDialog::aboveButtons);
    QCOMPARE(window.size(), first);
    // A longer one is shown whole.
    message->setText(QStringLiteral("many words ").repeated(40));
    QTRY_VERIFY(window.height() > first.height() && message->height() >= message->heightForWidth(message->width()));
}

void TestDialogWindow::ownWordsKeepTheIconOfTheirButton()
{
    // The platform decides whether buttons have icons; this one says yes.
    class WithIcons : public QProxyStyle
    {
    public:
        int styleHint(StyleHint hint, const QStyleOption *option, const QWidget *widget, QStyleHintReturn *more) const override
        {
            return hint == SH_DialogButtonBox_ButtonsHaveIcons ? 1 : QProxyStyle::styleHint(hint, option, widget, more);
        }
    };
    CDialogWindow window;
    WithIcons style;
    window.setContents(new QVBoxLayout, {CDialog::Button(CDialog::Ok, QStringLiteral("Import")), QStringLiteral("Go"), CDialog::Button(CDialog::Cancel, QStringLiteral("Stop it"))});
    for (const CDialog::Button &each : window.buttons())
        window.pushButton(each)->setStyle(&style);
    QEvent changed(QEvent::StyleChange);
    QApplication::sendEvent(&window, &changed);
    QCOMPARE(window.pushButton(CDialog::Ok)->text(), QStringLiteral("Import"));
    QCOMPARE(window.pushButton(CDialog::Cancel)->text(), QStringLiteral("Stop it"));
    QCOMPARE(window.escapeButton(), CDialog::Button(CDialog::Cancel));
    QVERIFY(!window.pushButton(CDialog::Ok)->icon().isNull());
    QVERIFY(!window.pushButton(CDialog::Cancel)->icon().isNull());
    QVERIFY(window.pushButton(QStringLiteral("Go"))->icon().isNull());
}

void TestDialogWindow::itOpensCentredEveryTimeWhenItBlocks()
{
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    CDialogWindow window(&main);
    window.setBlocking(true);
    auto *contents = new QVBoxLayout;
    contents->addWidget(new QLineEdit);
    window.setContents(contents, {CDialog::Ok, CDialog::Cancel});
    window.setFirstSize(QSize(300, 0));
    window.show();
    QVERIFY(isCentredOn(window, main.geometry()));
    const QSize first = window.size();
    window.setGeometry(5, 5, 500, 300);
    window.close();
    window.show();
    QVERIFY(isCentredOn(window, main.geometry()));
    QCOMPARE(window.size(), first);
}

void TestDialogWindow::itOpensCentredAndThenWhereItWasLeft()
{
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    CDialogWindow window(&main);
    window.resize(300, 200);
    window.show();
    QVERIFY(isCentredOn(window, main.geometry()));
    window.move(20, 30);
    window.resize(320, 220);
    window.hide();
    window.show();
    QCOMPARE(window.pos(), QPoint(20, 30));
    QCOMPARE(window.size(), QSize(320, 220));
    main.hide();
    CDialogWindow onScreen(&main);
    onScreen.resize(300, 200);
    onScreen.show();
    QVERIFY(isCentredOn(onScreen, QGuiApplication::primaryScreen()->availableGeometry()));
}

void TestDialogWindow::itKeepsItsPlaceForTheNextStart()
{
    QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("places.ini")), QSettings::IniFormat);
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    // Opened from another window: the first time on the main window all the same.
    QWidget other(&main, Qt::Window);
    other.setGeometry(0, 0, 200, 200);
    other.show();
    QRect left;
    {
        CDialogWindow window(&other);
        window.resize(300, 200);
        window.keepPlace(settings, QStringLiteral("test-window"));
        window.show();
        QVERIFY(isCentredOn(window, main.geometry()));
        window.setGeometry(40, 50, 360, 240);
        left = window.geometry();
        window.close();
    }
    CDialogWindow again(&other);
    again.resize(300, 200);
    again.keepPlace(settings, QStringLiteral("test-window"));
    again.show();
    QCOMPARE(again.geometry(), left);
}

void TestDialogWindow::aWindowWithContentsKeepsItsPlaceToo()
{
    QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("places.ini")), QSettings::IniFormat);
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    const auto fill = [&settings](CDialogWindow& window) {
        auto *contents = new QVBoxLayout;
        contents->addWidget(new QLineEdit);
        window.setContents(contents, {CDialog::Ok, CDialog::Cancel});
        window.setFirstSize(QSize(420, 0));
        window.keepPlace(settings, QStringLiteral("test-window"));
    };
    QRect left;
    {
        CDialogWindow window(&main);
        fill(window);
        window.show();
        QVERIFY(isCentredOn(window, main.geometry()));
        QCOMPARE(window.width(), CDialog::scaled(420 + 2 * CDialog::edge));
        QCOMPARE(window.height(), window.minimumHeight());
        window.setGeometry(40, 50, window.width() + 80, window.height() + 60);
        left = window.geometry();
        window.close();
    }
    CDialogWindow again(&main);
    fill(again);
    again.show();
    QCOMPARE(again.geometry(), left);
}

void TestDialogWindow::theAboutBoxIsOne()
{
    QMainWindow main;
    main.setGeometry(100, 80, 760, 560);
    main.show();
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("1.0.0"), .firstReleaseYear = 2026, .repositoryUrl = {},
                   .icon = {}, .licenseFile = {}}, &main);
    QVERIFY(qobject_cast<CDialogWindow *>(&box) != nullptr);
    box.show();
    QVERIFY(isCentredOn(box, main.geometry()));
    QCOMPARE(box.size(), QSize(640, 480));
    QVERIFY(!box.isModal());
}

QTEST_MAIN(TestDialogWindow)

#include "test_dialog_window.moc"
