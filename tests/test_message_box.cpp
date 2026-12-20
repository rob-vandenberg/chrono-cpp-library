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
#include "chrono/message_box/c_message_box.h"
#include "chrono/look/window_colours.h"
#include <QTextEdit>

#include <QAbstractButton>
#include <QApplication>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QtTest>

#include <algorithm>
#include <functional>

// --- Version ------------------------------------------------------------
// test_message_box.cpp 3.1.35

// --- Version history ----------------------------------------------------
// v3.1.35: The details text in the field background
// v3.1.29: discard: its buttons, their order and its answers
// v3.1.28: The program's icon is asked for the box
// v1.1.1: Initial release: the message box of the library, without a program around it

namespace {

// Does `what` with the message box as soon as it is open, while the static function waits for its answer.
void whenOpen(const std::function<void(CMessageBox *)> &what)
{
    QTimer::singleShot(0, [what] {
        auto *box = qobject_cast<CMessageBox *>(QApplication::activeModalWidget());
        QVERIFY(box != nullptr);
        what(box);
    });
}

} // namespace

class TestMessageBox : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void aWarningShowsItsTitleTextIconAndButton();
    void escapeAnswersWithTheButtonThatSaysNo();
    void theTickBoxIsShownAndKeepsItsState();
    void aLongTextWrapsAtTheTextWidth();
    void theIconsComeFromTheProgram();
    void discardHasDiscardLeftAndOkCancelRight();
    void theDetailsAreInTheFieldBackground();
};

void TestMessageBox::initTestCase()
{
    chrono::useLibraryLook();
}

void TestMessageBox::aWarningShowsItsTitleTextIconAndButton()
{
    whenOpen([](CMessageBox *box) {
        QCOMPARE(box->windowTitle(), QStringLiteral("Save"));
        QCOMPARE(box->findChild<QLabel *>(QStringLiteral("qt_msgbox_label"))->text(), QStringLiteral("The file could not be saved."));
        QVERIFY(!box->findChild<QLabel *>(QStringLiteral("qt_msgboxex_icon_label"))->pixmap().isNull());
        QCOMPARE(box->buttons().size(), 1);
        box->buttons().first()->click();
    });
    QCOMPARE(CMessageBox::warning(nullptr, QStringLiteral("Save"), QStringLiteral("The file could not be saved.")), CMessageBox::Ok);
}

void TestMessageBox::escapeAnswersWithTheButtonThatSaysNo()
{
    whenOpen([](CMessageBox *box) { QTest::keyClick(box, Qt::Key_Escape); });
    QCOMPARE(CMessageBox::question(nullptr, QStringLiteral("Close"), QStringLiteral("Close the file?"),
                                   CMessageBox::Yes | CMessageBox::No),
             CMessageBox::No);
}

void TestMessageBox::theTickBoxIsShownAndKeepsItsState()
{
    CMessageBox box(CMessageBox::Question, QStringLiteral("Reload"), QStringLiteral("Reload the file?"),
                    CMessageBox::Yes | CMessageBox::No);
    auto *tick = new QCheckBox(QStringLiteral("Do not ask again"));
    box.setCheckBox(tick);
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QCOMPARE(box.checkBox(), tick);
    QVERIFY(tick->isVisible());
    tick->click();
    box.button(CMessageBox::Yes)->click();
    QCOMPARE(box.clickedButton(), box.button(CMessageBox::Yes));
    QVERIFY(tick->isChecked());
}

void TestMessageBox::aLongTextWrapsAtTheTextWidth()
{
    CMessageBox box(CMessageBox::Information, QStringLiteral("Words"), QString(QStringLiteral("word ")).repeated(200),
                    CMessageBox::Ok);
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    const auto *text = box.findChild<QLabel *>(QStringLiteral("qt_msgbox_label"));
    QVERIFY(text->wordWrap());
    QVERIFY(text->width() <= CMessageBox::defaultTextWidth * 2);
}

void TestMessageBox::theIconsComeFromTheProgram()
{
    QList<CMessageBox::Icon> asked;
    CMessageBox::setIcons([&asked](CMessageBox::Icon icon, const QWidget*) {
        asked.append(icon);
        QPixmap red(16, 16);
        red.fill(Qt::red);
        return QIcon(red);
    });
    CMessageBox box(CMessageBox::Critical, QStringLiteral("Open"), QStringLiteral("The file is gone."), CMessageBox::Ok);
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QVERIFY(asked.contains(CMessageBox::Critical));
    chrono::useLibraryLook();
}

void TestMessageBox::discardHasDiscardLeftAndOkCancelRight()
{
    // Discard at the left, OK and Cancel at the right; OK the default; each button gives its own answer.
    const QList<CMessageBox::StandardButton> answers{CMessageBox::Discard, CMessageBox::Ok, CMessageBox::Cancel};
    for (const CMessageBox::StandardButton pressed : answers) {
        QStringList words;
        bool okIsDefault = false;
        CMessageBox::Icon icon = CMessageBox::NoIcon;
        whenOpen([&](CMessageBox *box) {
            icon = box->icon();
            QList<QAbstractButton *> buttons = box->buttons();
            std::sort(buttons.begin(), buttons.end(),
                      [](QAbstractButton *a, QAbstractButton *b) { return a->x() < b->x(); });
            for (QAbstractButton *button : buttons)
                words << button->text().remove(QLatin1Char('&'));
            okIsDefault = box->defaultButton() == box->button(CMessageBox::Ok);
            QAbstractButton *press = pressed == CMessageBox::Ok ? buttons.at(1)
                                   : pressed == CMessageBox::Cancel ? buttons.at(2) : buttons.at(0);
            QMetaObject::invokeMethod(press, &QAbstractButton::click, Qt::QueuedConnection);
        });
        const CMessageBox::StandardButton answer
            = CMessageBox::discard(nullptr, QStringLiteral("Close"), QStringLiteral("Save the changes?"));
        QCOMPARE(icon, CMessageBox::Question);
        QCOMPARE(words, QStringList({QStringLiteral("Discard"), QStringLiteral("OK"), QStringLiteral("Cancel")}));
        QVERIFY(okIsDefault);
        QCOMPARE(answer, pressed);
    }
}

void TestMessageBox::theDetailsAreInTheFieldBackground()
{
    CMessageBox box(CMessageBox::Warning, QStringLiteral("Title"), QStringLiteral("Text"));
    box.setDetailedText(QStringLiteral("Details"));
    auto *details = box.findChild<QTextEdit *>();
    QVERIFY(details != nullptr);
    details->resize(200, 100);
    QWidget *text = details->viewport();
    const QImage image = text->grab().toImage();
    QCOMPARE(image.pixelColor(QPoint(text->width() - 3, text->height() - 3) * image.devicePixelRatio()),
             chrono::coloursOf(text).colour(chrono::ColourRole::FieldBackground));
}

QTEST_MAIN(TestMessageBox)

#include "test_message_box.moc"
