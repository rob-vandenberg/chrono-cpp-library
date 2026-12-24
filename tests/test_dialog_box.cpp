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
#include "chrono/dialog/file_name.h"
#include "chrono/look/colour_table.h"
#include "chrono/look/library_look.h"
#include "chrono/look/window_centring.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"
#include "chrono/message_box/c_message_box.h"

#include <QApplication>
#include <QClipboard>
#include <QFontDatabase>
#include <QFontMetrics>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QRadioButton>
#include <QScopeGuard>
#include <QScreen>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>

#include <cstdlib>
#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// test_dialog_box.cpp 7.0.96

// --- Version history ----------------------------------------------------
// v7.0.96: A name that no file can have is refused in the window for saving
// v7.0.83: Files with clear names and places (D-076)
// v6.0.82: The least width of a dialog box (D-075)
// v5.1.79: Modal without Qt, and a long word (D-073)
// v5.1.78: A button's letter works without Alt only in a box without a part of its own
// v5.1.76: A low part beside an icon (D-071)
// v5.1.75: Initial release: CDialogBox (D-070)

using Type = CDialogBox::Type;
using Button = CDialogBox::Button;

namespace {

bool isCentredOn(const QWidget &window, const QRect &over)
{
    const QPoint off = window.geometry().center() - over.center();
    return std::abs(off.x()) <= 1 && std::abs(off.y()) <= 1;
}

QRect placeIn(const QWidget &box, const QWidget *part)
{
    return {part->mapTo(&box, QPoint(0, 0)), part->size()};
}

QLabel *labelOf(const QDialog &box, const char *name)
{
    return box.findChild<QLabel *>(QLatin1String(name));
}

} // namespace

class TestDialogBox : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() { chrono::useLibraryLook(); }
    void init();
    void cleanup() { m_main.reset(); }

    void theButtonsStandInTheOrderOfTheList();
    void theClickedButtonIsTheAnswer();
    void enterEscAndTheCloseButton();
    void aGrayEscapeButtonKeepsTheBoxOpen();
    void eachTypeHasItsIconInItsColour();
    void itIsAtLeastAsWideAsSaid();
    void aNameThatNoFileCanHave();
    void itLooksAsAMessageBox_data();
    void itLooksAsAMessageBox();
    void itIsModalWithoutQt();
    void aLongMessageMakesItHigherNotWider();
    void itHoldsAPartOfItsOwn();
    void aLetterClicksOnlyWithoutAPart();
    void aLowPartStandsRightBelowTheTextBesideAnIcon();
    void aCopyHoldsTheWholeBox();
    void itHasAFixedSizeAndFollowsTheScaling();
    void itOpensCentredOnTheMainWindow();

private:
    std::unique_ptr<QMainWindow> m_main;
};

void TestDialogBox::init()
{
    m_main = std::make_unique<QMainWindow>();
    m_main->setGeometry(60, 50, 600, 460);
    m_main->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_main.get()));
}

void TestDialogBox::theButtonsStandInTheOrderOfTheList()
{
    const Button own(QStringLiteral("My Words"));
    CDialogBox two(QStringLiteral("Title"), QStringLiteral("A text"), Type::Generic,
                   {{CDialogBox::Discard}, {own, CDialogBox::Cancel, CDialogBox::Ok}}, m_main.get());
    two.show();
    QCOMPARE(two.buttons(), QList<Button>({CDialogBox::Discard, own, CDialogBox::Cancel, CDialogBox::Ok}));
    const auto place = [&two](const Button &button) { return placeIn(two, two.pushButton(button)); };
    QCOMPARE(place(CDialogBox::Discard).left(), CDialog::edge);
    QVERIFY(place(own).left() > place(CDialogBox::Discard).right());
    QVERIFY(place(CDialogBox::Cancel).left() > place(own).right());
    QVERIFY(place(CDialogBox::Ok).left() > place(CDialogBox::Cancel).right());
    QCOMPARE(place(CDialogBox::Ok).right() + 1, two.width() - CDialog::edge);
    // A plain list: one group, at the right.
    CDialogBox one(QStringLiteral("A title that makes the box wide"), QStringLiteral("A text"), Type::Generic, {CDialogBox::Ok, CDialogBox::Cancel}, m_main.get());
    one.show();
    QVERIFY(placeIn(one, one.pushButton(CDialogBox::Ok)).left() > CDialog::edge);
    QCOMPARE(placeIn(one, one.pushButton(CDialogBox::Cancel)).right() + 1, one.width() - CDialog::edge);
    // One button at each side: still two groups.
    CDialogBox each(QStringLiteral("Title"), QStringLiteral("A text"), Type::Generic, {{CDialogBox::Help}, {CDialogBox::Close}}, m_main.get());
    each.show();
    QCOMPARE(placeIn(each, each.pushButton(CDialogBox::Help)).left(), CDialog::edge);
}

void TestDialogBox::theClickedButtonIsTheAnswer()
{
    const Button skip(QStringLiteral("Skip This Update"));
    for (const Button &wanted : {Button(CDialogBox::Discard), skip, Button(CDialogBox::Ok)}) {
        CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Confirmation, {{CDialogBox::Discard, skip}, {CDialogBox::Ok}}, m_main.get());
        QTimer::singleShot(0, &box, [&box, wanted] { box.pushButton(wanted)->click(); });
        QCOMPARE(box.ask(), wanted);
        QCOMPARE(box.clickedButton(), wanted);
        QVERIFY(!box.isVisible());
    }
}

void TestDialogBox::enterEscAndTheCloseButton()
{
    const auto answerTo = [](CDialogBox &box, const std::function<void()> &act) {
        QTimer::singleShot(0, &box, act);
        return box.ask();
    };
    // Without a default button the first that accepts is.
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Warning, {{CDialogBox::Discard}, {CDialogBox::Save, CDialogBox::Cancel}}, m_main.get());
    QCOMPARE(answerTo(box, [&box] { QTest::keyClick(&box, Qt::Key_Return); }), Button(CDialogBox::Save));
    box.setDefaultButton(CDialogBox::Cancel);
    QCOMPARE(answerTo(box, [&box] { QTest::keyClick(&box, Qt::Key_Return); }), Button(CDialogBox::Cancel));
    QCOMPARE(answerTo(box, [&box] { QTest::keyClick(&box, Qt::Key_Escape); }), Button(CDialogBox::Cancel));
    QCOMPARE(answerTo(box, [&box] { box.close(); }), Button(CDialogBox::Cancel));
    box.setEscapeButton(CDialogBox::Discard);
    QCOMPARE(answerTo(box, [&box] { box.close(); }), Button(CDialogBox::Discard));
    // The only button stands for Esc. Of two with words of the program's own none does, until one is named.
    const Button install(QStringLiteral("Install"));
    const Button later(QStringLiteral("Later"));
    CDialogBox one(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {later}, m_main.get());
    QCOMPARE(answerTo(one, [&one] { QTest::keyClick(&one, Qt::Key_Escape); }), later);
    CDialogBox none(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {install, later}, m_main.get());
    none.show();
    QTest::keyClick(&none, Qt::Key_Escape);
    QVERIFY(!none.close());
    QVERIFY(none.isVisible());
    none.setEscapeButton(later);
    QVERIFY(none.close());
    QCOMPARE(none.clickedButton(), later);
}

void TestDialogBox::aGrayEscapeButtonKeepsTheBoxOpen()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Cancel}, m_main.get());
    box.pushButton(CDialogBox::Cancel)->setEnabled(false);
    box.show();
    QTest::keyClick(&box, Qt::Key_Escape);
    QVERIFY(!box.close());
    QVERIFY(box.isVisible());
}

void TestDialogBox::eachTypeHasItsIconInItsColour()
{
    using chrono::BaseColour;
    const QList<std::pair<Type, BaseColour>> types{{Type::Information, BaseColour::Information}, {Type::Confirmation, BaseColour::Question},
                                                   {Type::Success, BaseColour::Success},         {Type::Warning, BaseColour::Warning},
                                                   {Type::Critical, BaseColour::Critical}};
    for (const auto &[type, base] : types) {
        CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), type, {CDialogBox::Ok}, m_main.get());
        box.show();
        const QLabel *icon = labelOf(box, "qt_msgboxex_icon_label");
        QVERIFY(icon->isVisible());
        const QImage image = icon->pixmap().toImage();
        QCOMPARE(image.width(), 48);
        // Inside the circle or the triangle, above the white mark.
        QCOMPARE(image.pixelColor(24, 8), chrono::coloursOf(&box).base(base));
    }
    CDialogBox generic(QStringLiteral("Title"), QStringLiteral("A text"), Type::Generic, {CDialogBox::Ok}, m_main.get());
    generic.show();
    QVERIFY(!labelOf(generic, "qt_msgboxex_icon_label")->isVisible());
}

void TestDialogBox::itLooksAsAMessageBox_data()
{
    QTest::addColumn<int>("icon");
    QTest::addColumn<int>("type");
    QTest::addColumn<QString>("title");
    QTest::addColumn<QString>("text");
    const QString longText = QStringLiteral("A long text that does not fit on one line, so the box is as wide as a text may be, and the text goes on at the "
                                            "next line and at the one after that, as in the message box that programs use today.");
    const auto rows = [&](const char *name, CMessageBox::Icon icon, Type type) {
        const auto row = [&](const char *kind, const QString &title, const QString &text) {
            QTest::addRow("%s, %s", name, kind) << int(icon) << int(type) << title << text;
        };
        row("short", QStringLiteral("Title"), QStringLiteral("Short."));
        row("two lines", QStringLiteral("Title"), QStringLiteral("One line.\nAnd another."));
        row("six lines", QStringLiteral("Title"), QStringLiteral("1\n2\n3\n4\n5\n6"));
        row("long", QStringLiteral("Title"), longText);
        row("long title", QString(QStringLiteral("A long title ")).repeated(4), QStringLiteral("Short."));
    };
    rows("warning", CMessageBox::Warning, Type::Warning);
    rows("no icon", CMessageBox::NoIcon, Type::Generic);
}

void TestDialogBox::itIsAtLeastAsWideAsSaid()
{
    const auto atFullSize = qScopeGuard([] { chrono::setProgramScale(100); });
    const QFontMetrics titleFont(QFontDatabase::systemFont(QFontDatabase::TitleFont));
    for (const int scale : {50, 100, 150}) {
        chrono::setProgramScale(scale);
        CDialogBox box(QStringLiteral("Title"), QStringLiteral("Short."), Type::Information, {CDialogBox::Ok}, m_main.get());
        box.show();
        const int inTitleBar = titleFont.horizontalAdvance(box.windowTitle()) + 8 * titleFont.height();
        QCOMPARE(box.width(), std::max(CDialogBox::scaled(420), inTitleBar));
        // The buttons stay at the right edge, and the icon and the text at the left.
        QCOMPARE(box.pushButton(CDialogBox::Ok)->mapTo(&box, QPoint(box.pushButton(CDialogBox::Ok)->width(), 0)).x(), box.width() - CDialogBox::scaled(12));
        QCOMPARE(placeIn(box, labelOf(box, "qt_msgbox_label")).x(), CDialogBox::scaled(12) + CDialogBox::scaled(48) + CDialogBox::scaled(18));
    }
}

void TestDialogBox::itLooksAsAMessageBox()
{
    QFETCH(int, icon);
    QFETCH(int, type);
    QFETCH(QString, title);
    QFETCH(QString, text);
    // The same size, with every part in the same place, at two scales.
    const auto atFullSize = qScopeGuard([] { chrono::setProgramScale(100); });
    for (const int scale : {100, 150}) {
        chrono::setProgramScale(scale);
        CMessageBox old(CMessageBox::Icon(icon), title, text, CMessageBox::NoButton, m_main.get());
        QPushButton *oldDiscard = old.addButton(CMessageBox::tr("Discard"), CMessageBox::ResetRole);
        QPushButton *oldOk = old.addButton(CMessageBox::Ok);
        QPushButton *oldCancel = old.addButton(CMessageBox::Cancel);
        old.show();
        CDialogBox box(title, text, Type(type), {{CDialogBox::Discard}, {CDialogBox::Ok, CDialogBox::Cancel}}, m_main.get());
        box.show();
        // A dialog box has a least width; where that makes it wider, the buttons at the right go along.
        const int wider = box.width() - old.width();
        QVERIFY(wider >= 0);
        QCOMPARE(box.height(), old.height());
        QCOMPARE(placeIn(box, labelOf(box, "qt_msgbox_label")).topLeft(), placeIn(old, labelOf(old, "qt_msgbox_label")).topLeft());
        QCOMPARE(placeIn(box, box.pushButton(CDialogBox::Discard)), placeIn(old, oldDiscard));
        QCOMPARE(placeIn(box, box.pushButton(CDialogBox::Ok)), placeIn(old, oldOk).translated(wider, 0));
        QCOMPARE(placeIn(box, box.pushButton(CDialogBox::Cancel)), placeIn(old, oldCancel).translated(wider, 0));
        QCOMPARE(box.pushButton(CDialogBox::Ok)->icon().isNull(), oldOk->icon().isNull());
        QCOMPARE(box.pushButton(CDialogBox::Discard)->icon().isNull(), oldDiscard->icon().isNull());
        if (icon != CMessageBox::NoIcon) {
            QCOMPARE(placeIn(box, labelOf(box, "qt_msgboxex_icon_label")), placeIn(old, labelOf(old, "qt_msgboxex_icon_label")));
            QCOMPARE(labelOf(box, "qt_msgboxex_icon_label")->pixmap().toImage(), labelOf(old, "qt_msgboxex_icon_label")->pixmap().toImage());
        }
        QVERIFY(box.pushButton(CDialogBox::Ok)->isDefault() && oldOk->isDefault());
    }
}

void TestDialogBox::itIsModalWithoutQt()
{
    CMessageBox old(CMessageBox::Warning, QStringLiteral("Title"), QStringLiteral("A text"), CMessageBox::Ok, m_main.get());
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Warning, {CDialogBox::Ok}, m_main.get());
    QCOMPARE(box.windowFlags(), old.windowFlags());
    QTimer::singleShot(0, &box, [this, &box] {
        QVERIFY(QApplication::activeModalWidget() == nullptr);
        QCOMPARE(CWindowBlocker::current(), &box);
        QVERIFY(CWindowBlocker::isBlocked(m_main.get()));
        box.pushButton(CDialogBox::Ok)->click();
    });
    box.exec();
    QVERIFY(!CWindowBlocker::isBlocked(m_main.get()));
    box.open();
    QCOMPARE(box.windowModality(), Qt::NonModal);
    QVERIFY(CWindowBlocker::isBlocked(m_main.get()));
    box.close();
    QVERIFY(CWindowBlocker::current() == nullptr);
}

void TestDialogBox::aLongMessageMakesItHigherNotWider()
{
    const auto shown = [this](const QString &text) {
        CDialogBox box(QStringLiteral("Title"), text, Type::Warning, {CDialogBox::Ok}, m_main.get());
        box.show();
        return box.size();
    };
    const QString words = QStringLiteral("some words and ").repeated(20);
    const QSize wrapped = shown(words);
    // A file name without spaces breaks where it has to: no wider than any other long text.
    const QSize broken = shown(QStringLiteral("a_long_file_name_").repeated(20));
    QVERIFY2(broken.width() <= wrapped.width() + 1, qPrintable(QStringLiteral("%1 and %2").arg(broken.width()).arg(wrapped.width())));
    QVERIFY(broken.height() > shown(QStringLiteral("Short.")).height());
    QVERIFY(shown(words.repeated(3)).height() > wrapped.height());
    QCOMPARE(shown(words.repeated(3)).width(), wrapped.width());
}

void TestDialogBox::itHoldsAPartOfItsOwn()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Generic, {CDialogBox::Ok, CDialogBox::Cancel}, m_main.get());
    auto *field = new QLineEdit;
    field->setFixedWidth(400);
    box.setPart(field);
    field->setFocus();
    box.show();
    box.activateWindow();
    QTRY_COMPARE(QApplication::activeWindow(), &box);
    const QRect text = placeIn(box, labelOf(box, "qt_msgbox_label"));
    const QRect own = placeIn(box, field);
    QCOMPARE(own.top() - text.bottom() - 1, CDialog::betweenParts);
    QCOMPARE(own.left(), CDialog::edge);
    QCOMPARE(box.width(), 400 + 2 * CDialog::edge);
    QCOMPARE(placeIn(box, box.pushButton(CDialogBox::Ok)).top() - own.bottom() - 1, CDialog::aboveButtons);
    // The field the program gave the keyboard to keeps it; Tab goes on to the buttons, and Enter clicks the default one.
    QVERIFY(field->hasFocus());
    QTest::keyClick(field, Qt::Key_Tab);
    QVERIFY(box.pushButton(CDialogBox::Ok)->hasFocus());
    field->setFixedHeight(100);
    const int before = box.height();
    box.refit();
    QVERIFY(box.height() > before);
    QTest::keyClick(field, Qt::Key_Return);
    QVERIFY(!box.isVisible());
    QCOMPARE(box.clickedButton(), Button(CDialogBox::Ok));
}

void TestDialogBox::aLowPartStandsRightBelowTheTextBesideAnIcon()
{
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, m_main.get());
    auto *line = new QLabel(QStringLiteral("Another line"));
    box.setPart(line);
    box.show();
    const QRect text = placeIn(box, labelOf(box, "qt_msgbox_label"));
    const QRect icon = placeIn(box, labelOf(box, "qt_msgboxex_icon_label"));
    QCOMPARE(placeIn(box, line).left(), text.left());
    QCOMPARE(placeIn(box, line).top() - text.bottom() - 1, CDialog::betweenParts);
    QVERIFY(placeIn(box, line).bottom() < icon.bottom());
    QCOMPARE(placeIn(box, box.pushButton(CDialogBox::Ok)).top() - icon.bottom() - 1, CDialog::aboveButtons);
}

void TestDialogBox::aLetterClicksOnlyWithoutAPart()
{
    const CDialogBox::Button run(QStringLiteral("&Run"));
    CDialogBox message(QStringLiteral("Title"), QStringLiteral("A text"), Type::Generic, {run, CDialogBox::Cancel}, m_main.get());
    message.show();
    QTest::keyClick(&message, Qt::Key_R);
    QTRY_VERIFY(!message.isVisible());
    QCOMPARE(message.clickedButton(), run);
    // With a part: only with Alt.
    CDialogBox fields(QStringLiteral("Title"), QString(), Type::Generic, {run, CDialogBox::Cancel}, m_main.get());
    auto *choice = new QRadioButton(QStringLiteral("A choice"));
    fields.setPart(choice);
    choice->setFocus();
    fields.show();
    fields.activateWindow();
    QTRY_COMPARE(QApplication::activeWindow(), &fields);
    QVERIFY(choice->hasFocus());
    QTest::keyClick(choice, Qt::Key_R);
    QTest::qWait(250);  // longer than a click with the keyboard takes
    QVERIFY(fields.isVisible());
    QTest::keyClick(choice, Qt::Key_R, Qt::AltModifier);
    QTRY_VERIFY(!fields.isVisible());
    QCOMPARE(fields.clickedButton(), run);
}

void TestDialogBox::aCopyHoldsTheWholeBox()
{
    CDialogBox box(QStringLiteral("The title"), QStringLiteral("The text"), Type::Generic, {QStringLiteral("My Words"), CDialogBox::Cancel}, m_main.get());
    box.show();
    QTest::keyClick(&box, Qt::Key_C, Qt::ControlModifier);
    const QString copied = QApplication::clipboard()->text();
    for (const QString &each : {QStringLiteral("The title\n"), QStringLiteral("The text\n"), QStringLiteral("My Words")})
        QVERIFY2(copied.contains(each), qPrintable(copied));
}

void TestDialogBox::itHasAFixedSizeAndFollowsTheScaling()
{
    const auto atFullSize = qScopeGuard([] { chrono::setProgramScale(100); });
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text that is long enough to be wider than the title"), Type::Information, {CDialogBox::Ok}, m_main.get());
    box.show();
    QCOMPARE(box.minimumSize(), box.maximumSize());
    const QSize atFull = box.size();
    chrono::setProgramScale(150);
    QTRY_VERIFY(box.width() > atFull.width() && box.height() > atFull.height());
    QCOMPARE(box.minimumSize(), box.maximumSize());
}

void TestDialogBox::itOpensCentredOnTheMainWindow()
{
    // From another window of the program, such as Settings: on the main window, not on that one.
    QWidget settings(m_main.get(), Qt::Window);
    settings.setGeometry(300, 200, 400, 300);
    settings.show();
    CDialogBox box(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, &settings);
    QCOMPARE(box.mainWindow(), m_main.get());
    box.show();
    QVERIFY(isCentredOn(box, m_main->geometry()));
    // Moved away, it opens there again the next time.
    box.move(0, 0);
    box.close();
    box.show();
    QVERIFY(isCentredOn(box, m_main->geometry()));
    box.close();
    // A window without a parent whose main window is named.
    QWidget alone;
    alone.setGeometry(10, 10, 300, 200);
    chrono::setMainWindowOf(&alone, m_main.get());
    CDialogBox named(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, &alone);
    named.show();
    QVERIFY(isCentredOn(named, m_main->geometry()));
    // On the screen while the main window can't be seen.
    m_main->hide();
    CDialogBox onScreen(QStringLiteral("Title"), QStringLiteral("A text"), Type::Information, {CDialogBox::Ok}, &alone);
    onScreen.show();
    QVERIFY(isCentredOn(onScreen, QGuiApplication::primaryScreen()->availableGeometry()));
}

// The window for saving says so and stays open; elsewhere than on Windows such names are as good as any.
void TestDialogBox::aNameThatNoFileCanHave()
{
#ifdef Q_OS_WIN
    for (const char* name : {"a:b", "what?", "a|b", "nul", "COM1.txt", "a.", "a "})
        QVERIFY2(!chrono::canBeFileName(QLatin1String(name)), name);
    QVERIFY(chrono::canBeFileName(QStringLiteral("Console.txt")));
    const QTemporaryDir folder;
    CSaveFileDialog dialog(m_main.get(), QStringLiteral("Save"));
    dialog.setDirectory(folder.path());
    dialog.show();
    dialog.findChild<QLineEdit*>(QStringLiteral("fileNameEdit"))->setText(QStringLiteral("NUL.txt"));
    QString said;
    QTimer::singleShot(200, this, [&said] {
        auto* box = qobject_cast<CDialogBox*>(CWindowBlocker::current());
        QVERIFY(box != nullptr);
        said = box->text();
        box->pushButton(CDialogBox::Ok)->click();
    });
    QMetaObject::invokeMethod(&dialog, "accept");
    QCOMPARE(said, QStringLiteral("A file can't have this name."));
    QVERIFY(dialog.isVisible());
#else
    QVERIFY(chrono::canBeFileName(QStringLiteral("a:b")));
#endif
}

QTEST_MAIN(TestDialogBox)

#include "test_dialog_box.moc"
