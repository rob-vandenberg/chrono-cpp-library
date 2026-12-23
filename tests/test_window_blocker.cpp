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
#include "chrono/dialog/c_save_file_dialog.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/drag_and_drop/drop_answer.h"
#include "chrono/look/library_look.h"
#include "chrono/message_box/c_message_box.h"

#include <QAction>
#include <QApplication>
#include <QDrag>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QFileDialog>
#include <QLineEdit>
#include <QMainWindow>
#include <QMimeData>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>

#include <memory>

// --- Version ------------------------------------------------------------
// test_window_blocker.cpp 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: Files with clear names and places (D-076)
// v5.1.80: A refusal on a system without the link action, a receiver that never answers, and CSaveFileDialog
// v5.1.79: Initial release: our own modal and the refusal of a drop (D-073, D-074)

using Type = CDialogBox::Type;
using Result = CDropSender::Result;

class TestWindowBlocker : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        chrono::useLibraryLook();
        qRegisterMetaType<const QMimeData *>();
    }
    void init();
    void cleanup();

    void aBlockedWindowGetsNoKeysAndNoMouse();
    void aBlockedWindowStaysOpenAndGoesOnWorking();
    void aDialogFromADialogBlocksBoth();
    void theProgramClosesAWindowWithABoxInFront();
    void theMessageBoxAndQtsOwnWindowsFit();
    void aDeletedDialogBlocksNoLonger();
    void aDropIsAnswered_data();
    void aDropIsAnswered();
    void aBlockedWindowRefusesADrop();
    void aDialogTakesTextButNoTab();
    void aFileIsOnlyReplacedAfterTheQuestion();

private:
    std::unique_ptr<QMainWindow> m_main;
    QPlainTextEdit *m_text = nullptr;
};

void TestWindowBlocker::init()
{
    m_main = std::make_unique<QMainWindow>();
    m_text = new QPlainTextEdit;
    m_main->setCentralWidget(m_text);
    m_main->setGeometry(60, 50, 600, 460);
    m_main->show();
    m_main->activateWindow();
    m_text->setFocus();
    QVERIFY(QTest::qWaitForWindowActive(m_main.get()));
}

void TestWindowBlocker::cleanup()
{
    QVERIFY(CWindowBlocker::closeFrom(nullptr));
    QVERIFY(CWindowBlocker::current() == nullptr);
    m_main.reset();
}

void TestWindowBlocker::aBlockedWindowGetsNoKeysAndNoMouse()
{
    int used = 0;
    QAction action;
    action.setShortcut(QKeySequence(Qt::CTRL | Qt::Key_K));
    connect(&action, &QAction::triggered, this, [&used] { ++used; });
    m_main->addAction(&action);
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    box.open();
    QTest::keyClicks(m_text, QStringLiteral("abc"));
    QTest::keyClick(m_text, Qt::Key_K, Qt::ControlModifier);
    QTest::mouseClick(m_text->viewport(), Qt::LeftButton);
    QVERIFY(m_text->toPlainText().isEmpty());
    QCOMPARE(used, 0);
    box.close();
    QTRY_COMPARE(QApplication::activeWindow(), m_main.get());
    QVERIFY(m_text->hasFocus());
    QTest::keyClicks(m_text, QStringLiteral("abc"));
    QTest::keyClick(m_text, Qt::Key_K, Qt::ControlModifier);
    QCOMPARE(m_text->toPlainText(), QStringLiteral("abc"));
    QCOMPARE(used, 1);
}

void TestWindowBlocker::aBlockedWindowStaysOpenAndGoesOnWorking()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    box.open();
    QSignalSpy refused(&CWindowBlocker::instance(), &CWindowBlocker::closeRefused);
    QVERIFY(!m_main->close());
    QCOMPARE(refused.count(), 1);
    QVERIFY(m_main->isVisible());
    bool isTimed = false;
    QTimer::singleShot(0, m_text, [&isTimed] { isTimed = true; });
    QTRY_VERIFY(isTimed);
    box.close();
    QVERIFY(m_main->close());
}

void TestWindowBlocker::aDialogFromADialogBlocksBoth()
{
    CDialogBox lower(QStringLiteral("Lower"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    lower.open();
    CDialogBox upper(QStringLiteral("Upper"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, &lower);
    upper.open();
    QCOMPARE(CWindowBlocker::current(), &upper);
    QVERIFY(CWindowBlocker::isBlocked(&lower));
    QVERIFY(CWindowBlocker::isBlocked(m_main.get()));
    QVERIFY(!lower.close());
    upper.close();
    QCOMPARE(CWindowBlocker::current(), &lower);
    QTRY_COMPARE(QApplication::activeWindow(), &lower);
    QVERIFY(CWindowBlocker::isBlocked(m_main.get()));
    lower.close();
    QTRY_COMPARE(QApplication::activeWindow(), m_main.get());
}

void TestWindowBlocker::theProgramClosesAWindowWithABoxInFront()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Warning, {CDialogBox::Ok, CDialogBox::Cancel}, m_main.get());
    bool isClosed = false;
    QTimer::singleShot(0, &box, [&] {
        isClosed = CWindowBlocker::close(m_main.get());
        QVERIFY(CWindowBlocker::closeFrom(m_main.get()));
    });
    QCOMPARE(box.ask(), CDialogBox::Button(CDialogBox::Cancel));
    QVERIFY(isClosed);
}

void TestWindowBlocker::theMessageBoxAndQtsOwnWindowsFit()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    box.open();
    // Modal for Qt, and in front of ours: it is the one that works.
    CMessageBox message(CMessageBox::Warning, QStringLiteral("Title"), QStringLiteral("A text"), CMessageBox::Ok, &box);
    QTimer::singleShot(0, &message, [&message] {
        QCOMPARE(CWindowBlocker::current(), &message);
        message.button(CMessageBox::Ok)->click();
    });
    QCOMPARE(message.exec(), int(CMessageBox::Ok));
    QCOMPARE(CWindowBlocker::current(), &box);
    // Qt's window for files, asked by us.
    QTemporaryDir folder;
    QFileDialog files(&box, QStringLiteral("Files"), folder.path());
    files.setOption(QFileDialog::DontUseNativeDialog);
    QTimer::singleShot(0, &files, [&] {
        QCOMPARE(files.windowModality(), Qt::NonModal);
        QVERIFY(CWindowBlocker::isBlocked(&box));
        files.reject();
    });
    QCOMPARE(CWindowBlocker::ask(&files), int(QDialog::Rejected));
    QCOMPARE(CWindowBlocker::current(), &box);
}

void TestWindowBlocker::aDeletedDialogBlocksNoLonger()
{
    auto *box = new CDialogBox(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    QTimer::singleShot(0, m_main.get(), [box] { delete box; });
    QCOMPARE(CWindowBlocker::ask(box), int(QDialog::Rejected));
    QVERIFY(!CWindowBlocker::isBlocked(m_main.get()));
}

void TestWindowBlocker::aDropIsAnswered_data()
{
    QTest::addColumn<QString>("what");
    QTest::addColumn<int>("result");
    QTest::newRow("taken") << QStringLiteral("take") << int(Result::Taken);
    QTest::newRow("refused") << QStringLiteral("refuse") << int(Result::Refused);
    QTest::newRow("refused on Wayland") << QStringLiteral("refuse without link") << int(Result::Refused);
    QTest::newRow("over a window that says nothing") << QStringLiteral("over") << int(Result::Refused);
    QTest::newRow("nobody") << QString() << int(Result::Nobody);
    QTest::newRow("only passed over") << QStringLiteral("pass") << int(Result::Nobody);
}

void TestWindowBlocker::aDropIsAnswered()
{
    QFETCH(QString, what);
    QFETCH(int, result);
    QDrag drag(m_main.get());
    auto *data = new QMimeData;
    data->setText(QStringLiteral("a tab"));
    drag.setMimeData(data);
    CDropSender sender;
    sender.attach(&drag);
    QVERIFY(chrono::drop_answer::isCarried(data));
    bool isKept = false;
    if (!what.isEmpty())
        chrono::drop_answer::noticed(data);
    if (what == QStringLiteral("pass"))
        chrono::drop_answer::left();
    const bool hasLink = what != QStringLiteral("refuse without link");
    const Qt::DropActions possible = Qt::CopyAction | Qt::MoveAction | (hasLink ? CDropSender::refusal : Qt::IgnoreAction);
    QDropEvent drop(QPointF(5, 5), possible, data, Qt::LeftButton, Qt::NoModifier);
    if (what == QStringLiteral("take")) {
        drop.setDropAction(Qt::MoveAction);
        drop.accept();
        chrono::drop_answer::take(&drop, [&isKept] { isKept = true; });
        QVERIFY(!isKept);  // not before the sender knows
    } else if (what.startsWith(QStringLiteral("refuse"))) {
        chrono::drop_answer::refuse(&drop);
        QVERIFY(drop.isAccepted());  // or it would never be delivered
        QCOMPARE(drop.dropAction(), hasLink ? CDropSender::refusal : Qt::CopyAction);
    }
    QCOMPARE(int(sender.result()), result);
    QTRY_COMPARE(isKept, what == QStringLiteral("take"));
}

void TestWindowBlocker::aBlockedWindowRefusesADrop()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    box.open();
    QDrag drag(m_main.get());
    auto *data = new QMimeData;
    data->setText(QStringLiteral("some text"));
    drag.setMimeData(data);
    QSignalSpy refused(&CWindowBlocker::instance(), &CWindowBlocker::dropRefused);
    const auto enter = [&](Qt::DropActions possible) {
        QDragEnterEvent event(QPoint(5, 5), possible, data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(m_text->viewport(), &event);
        return event.isAccepted();
    };
    // Text gets the ordinary refusal: it isn't even delivered as a drop.
    QVERIFY(!enter(Qt::CopyAction));
    // The sender that asked for an answer gets it.
    CDropSender sender;
    sender.attach(&drag);
    QVERIFY(enter(Qt::MoveAction | CDropSender::refusal));
    QDropEvent tab(QPointF(5, 5), Qt::MoveAction | CDropSender::refusal, data, Qt::LeftButton, Qt::NoModifier);
    QApplication::sendEvent(m_text->viewport(), &tab);
    QCOMPARE(tab.dropAction(), CDropSender::refusal);
    QCOMPARE(refused.count(), 1);
    QVERIFY(m_text->toPlainText().isEmpty());
    QCOMPARE(sender.result(), Result::Refused);
}

void TestWindowBlocker::aDialogTakesTextButNoTab()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Generic, {CDialogBox::Ok}, m_main.get());
    auto *field = new QLineEdit;
    box.setPart(field);
    box.open();
    QDrag drag(m_main.get());
    auto *data = new QMimeData;
    data->setText(QStringLiteral("some text"));
    drag.setMimeData(data);
    const auto drop = [&] {
        QDragEnterEvent enter(QPoint(5, 5), Qt::CopyAction | CDropSender::refusal, data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(field, &enter);
        QDropEvent event(QPointF(5, 5), Qt::CopyAction | CDropSender::refusal, data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(field, &event);
    };
    CDropSender sender;
    sender.attach(&drag);
    drop();
    QVERIFY(field->text().isEmpty());
    data->clear();
    data->setText(QStringLiteral("some text"));
    drop();
    QCOMPARE(field->text(), QStringLiteral("some text"));
}

void TestWindowBlocker::aFileIsOnlyReplacedAfterTheQuestion()
{
    const QTemporaryDir folder;
    QFile old(folder.filePath(QStringLiteral("old.txt")));
    QVERIFY(old.open(QIODevice::WriteOnly));
    old.close();
    CSaveFileDialog dialog(m_main.get(), QStringLiteral("Save"));
    dialog.setDirectory(folder.path());
    dialog.setDefaultSuffix(QStringLiteral("txt"));
    CWindowBlocker::show(&dialog);
    auto *name = dialog.findChild<QLineEdit *>(QStringLiteral("fileNameEdit"));
    // The name without its extension, which the window adds.
    name->setText(QStringLiteral("old"));
    QStringList asked;
    const auto answer = [&](CDialogBox::StandardButton button) {
        QTimer::singleShot(0, &dialog, [&asked, button] {
            auto *box = qobject_cast<CDialogBox *>(CWindowBlocker::current());
            QVERIFY(box != nullptr);
            QVERIFY(QApplication::activeModalWidget() == nullptr);
            asked += box->text();
            box->pushButton(button)->click();
        });
        QTest::keyClick(name, Qt::Key_Return);
    };
    answer(CDialogBox::No);
    QVERIFY(dialog.isVisible());
    QVERIFY(name->text().startsWith(QStringLiteral("old")));  // Qt may have completed it
    QVERIFY(asked.value(0).contains(QStringLiteral("old.txt")));
    answer(CDialogBox::Yes);
    QCOMPARE(asked.size(), 2);
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
    // A new name asks nothing.
    CSaveFileDialog another(m_main.get(), QStringLiteral("Save"));
    another.setDirectory(folder.path());
    CWindowBlocker::show(&another);
    name = another.findChild<QLineEdit *>(QStringLiteral("fileNameEdit"));
    name->setText(QStringLiteral("new.txt"));
    QTest::keyClick(name, Qt::Key_Return);
    QCOMPARE(another.result(), int(QDialog::Accepted));
    QVERIFY(!another.isVisible());
}

QTEST_MAIN(TestWindowBlocker)

#include "test_window_blocker.moc"
