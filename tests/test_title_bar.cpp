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

#include "window_manager.h"

#include "chrono/about_box/c_about_box.h"
#include "chrono/dialog/c_dialog_box.h"
#include "chrono/dialog/c_dialog_window.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/look/library_look.h"
#include "chrono/look/program_scale.h"
#include "chrono/sections_window/c_settings_part.h"
#include "chrono/sections_window/c_settings_section.h"
#include "chrono/sections_window/c_preferences_window.h"

#include <QApplication>
#include <QFileDialog>
#include <QFontDatabase>
#include <QFontMetrics>
#include <QProcess>
#include <QSocketNotifier>
#include <QTimer>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QVBoxLayout>

#include <memory>

// --- Version ------------------------------------------------------------
// test_title_bar.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v7.0.83: A dialog that Qt opens from one of its own
// v6.0.82: Initial release: the buttons of the title bars, asked from a real KWin (D-075)

// Runs under a real KWin on a closed screen (under_kwin.sh), on X11 and on Wayland.
class TestTitleBar : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanup();

    void aTitleIsShownInFull_data();
    void aTitleIsShownInFull();
    void aBoxBlocksAndHasTheKeyboard();
    void aDialogBoxHasACloseButtonOnly_data() { whereTheMainWindowIs(); }
    void aDialogBoxHasACloseButtonOnly();
    void aBlockingWindowHasACloseButtonOnly_data() { whereTheMainWindowIs(); }
    void aBlockingWindowHasACloseButtonOnly();
    void aWindowOnTopCanBeMaximizedAndClosed_data() { whereTheMainWindowIs(); }
    void aWindowOnTopCanBeMaximizedAndClosed();
    void aFileWindowOfQtHasNoMinimizeButton();
    void aDialogOfADialogOfQtHasNoMinimizeButton();
    void aWindowOnTopStaysWithItsMainWindow();

private:
    static void whereTheMainWindowIs();
    void putMainWindow();
    void check(QWidget* window, bool canMaximize);

    std::unique_ptr<QMainWindow> m_main;
};

void TestTitleBar::initTestCase()
{
    chrono::useLibraryLook();
}

void TestTitleBar::init()
{
    m_main = std::make_unique<QMainWindow>();
    m_main->setWindowTitle("Main");
    m_main->setGeometry(200, 150, 900, 600);
    m_main->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_main.get()));
}

void TestTitleBar::cleanup()
{
    m_main.reset();
}

void TestTitleBar::whereTheMainWindowIs()
{
    QTest::addColumn<QString>("main");
    for (const char* each : {"visible", "minimized", "hidden"})
        QTest::newRow(each) << QString(each);
}

void TestTitleBar::putMainWindow()
{
    QFETCH(QString, main);
    if (main == "minimized")
        m_main->showMinimized();
    else if (main == "hidden")
        m_main->hide();
    QTest::qWait(200);
}

void TestTitleBar::check(QWidget* window, bool canMaximize)
{
    const std::optional<TitleBar> bar = window_manager::titleBarOf(window);
    QVERIFY(bar.has_value());
    qInfo("%s: minimize %d, maximize %d, close %d, %d x %d", qPrintable(bar->caption), bar->canMinimize, bar->canMaximize, bar->canClose,
          bar->frame.width(), bar->frame.height());
    if (QGuiApplication::platformName() == "xcb")
        qInfo("%s", qPrintable(window_manager::propertiesOf(window)));
    if (const QString folder = qEnvironmentVariable("PICTURES"); !folder.isEmpty() && QGuiApplication::platformName() == "xcb") {
        const QString name = QStringLiteral("%1/%2-%3-%4.png").arg(folder, QGuiApplication::platformName(), window->windowTitle().replace(' ', '-'), QTest::currentDataTag());
        window_manager::pictureOf(window).save(name);
    }
    // KWin on Wayland gives every window a minimize button, and a program can't ask for less; on X11 it does so too while the main
    // window is not on the screen. Should KWin change that, the test says so.
    if (QGuiApplication::platformName() == "wayland" || !m_main->isVisible() || m_main->isMinimized())
        QEXPECT_FAIL("", "KWin gives it whatever the window asks", Continue);
    QVERIFY(!bar->canMinimize);
    if (!canMaximize && window->minimumSize() != window->maximumSize())
        QEXPECT_FAIL("", "KWin gives it to every window that can be resized", Continue);
    QCOMPARE(bar->canMaximize, canMaximize);
    QVERIFY(bar->canClose);
}

void TestTitleBar::aDialogBoxHasACloseButtonOnly()
{
    putMainWindow();
    CDialogBox box("A box", "Some text", CDialogBox::Type::Information, {CDialogBox::Ok}, m_main.get());
    box.show();
    check(&box, false);
}

void TestTitleBar::aTitleIsShownInFull_data()
{
    QTest::addColumn<QString>("title");
    QTest::newRow("short") << "Installing update";
    QTest::newRow("long") << "The keyboard shortcuts of another program can't be used here now";
}

void TestTitleBar::aTitleIsShownInFull()
{
    QFETCH(QString, title);
    CDialogBox box(title, "Short.", CDialogBox::Type::Information, {CDialogBox::Ok}, m_main.get());
    box.show();
    check(&box, false);
    // At least 420 wide, and the title with room for the icon and three buttons, in the font that KWin draws it in.
    const QFontMetrics font(QFontDatabase::systemFont(QFontDatabase::TitleFont));
    QCOMPARE(QFontDatabase::systemFont(QFontDatabase::TitleFont).pointSize(), 12);
    QVERIFY(box.width() >= 420);
    QVERIFY(box.width() >= font.horizontalAdvance(title) + 4 * 36);
}

void TestTitleBar::aBoxBlocksAndHasTheKeyboard()
{
    CDialogBox box("A box", "Some text", CDialogBox::Type::Information, {CDialogBox::Ok}, m_main.get());
    box.show();
    QTRY_VERIFY(box.isActiveWindow());
    QCOMPARE(CWindowBlocker::current(), &box);
    QTest::keyClick(&box, Qt::Key_Escape);
    QTRY_VERIFY(m_main->isActiveWindow());
    // An update that is offered unasked leaves the keyboard where it is; on Wayland KWin gives it to every new window.
    if (QGuiApplication::platformName() == "wayland")
        return;
    CDialogBox offered("Offered", "Some text", CDialogBox::Type::Information, {CDialogBox::Ok}, m_main.get());
    offered.setBlocking(false);
    offered.setAttribute(Qt::WA_ShowWithoutActivating, true);
    offered.show();
    QVERIFY(window_manager::titleBarOf(&offered).has_value());
    QVERIFY(m_main->isActiveWindow() && !offered.isActiveWindow());
}

void TestTitleBar::aBlockingWindowHasACloseButtonOnly()
{
    putMainWindow();
    CDialogWindow window(m_main.get());
    window.setWindowTitle("A window with fields");
    window.setBlocking(true);
    auto* contents = new QVBoxLayout;
    contents->addWidget(new QLabel("Something"));
    window.setContents(contents, {CDialog::Ok, CDialog::Cancel});
    window.show();
    check(&window, false);
}

void TestTitleBar::aWindowOnTopCanBeMaximizedAndClosed()
{
    putMainWindow();
    CPreferencesWindow window("Program", nullptr, QSize(760, 500), QSize(760, 300), m_main.get());
    window.show();
    check(&window, true);
}

void TestTitleBar::aFileWindowOfQtHasNoMinimizeButton()
{
    QFileDialog files(m_main.get(), "Open");
    files.setOption(QFileDialog::DontUseNativeDialog);
    QTimer::singleShot(0, &files, [&] {
        check(&files, true);
        QTRY_VERIFY(files.isActiveWindow());
        files.reject();
    });
    CWindowBlocker::ask(&files);
}

void TestTitleBar::aDialogOfADialogOfQtHasNoMinimizeButton()
{
    // As the properties of a printer: Qt makes it and opens it, the library never hears of it before.
    QFileDialog files(m_main.get(), "Open");
    files.setOption(QFileDialog::DontUseNativeDialog);
    QTimer::singleShot(200, &files, [&] {
        QDialog properties(&files);
        properties.setWindowTitle("Properties of the printer");
        auto* field = new QLineEdit(&properties);
        QTimer::singleShot(200, &properties, [&] {
            check(&properties, true);
            QTRY_VERIFY(properties.isActiveWindow() && field->hasFocus());
            properties.reject();
        });
        properties.exec();
        files.reject();
    });
    CWindowBlocker::ask(&files);
}

void TestTitleBar::aWindowOnTopStaysWithItsMainWindow()
{
    // Another program can't bring a window to the front by itself on Wayland, nor can this one.
    if (QGuiApplication::platformName() == "wayland")
        QSKIP("X11 only");
    CPreferencesWindow window("Program", nullptr, QSize(760, 500), QSize(760, 300), m_main.get());
    window.show();
    QTRY_VERIFY(window.isActiveWindow());
    QTRY_COMPARE(window_manager::stack(), QStringList({"Main", "Program - Preferences"}));
    // In front of its own main window only, not of the window of another program.
    QProcess other;
    other.start(QCoreApplication::applicationFilePath(), {"another-program"});
    QTRY_VERIFY(window_manager::stack().contains("Another program"));
    window_manager::bringToFront(m_main.get());
    QTRY_COMPARE(window_manager::stack(), QStringList({"Another program", "Main", "Program - Preferences"}));
    QTRY_VERIFY(m_main->isActiveWindow());
    other.write("front\n");
    QTRY_COMPARE(window_manager::stack(), QStringList({"Main", "Program - Preferences", "Another program"}));
    // Minimized and back together with the main window.
    m_main->showMinimized();
    QTRY_COMPARE(window_manager::stack(), QStringList{"Another program"});
    m_main->showNormal();
    window_manager::bringToFront(m_main.get());
    QTRY_COMPARE(window_manager::stack(), QStringList({"Another program", "Main", "Program - Preferences"}));
    other.kill();
    other.waitForFinished();
}

namespace {

// A window of another process, which comes to the front at a line on its input.
int runAnotherProgram(QApplication& app)
{
    QWidget window;
    window.setWindowTitle("Another program");
    window.setGeometry(200, 150, 900, 600);
    window.show();
    QSocketNotifier line(0, QSocketNotifier::Read);
    QObject::connect(&line, &QSocketNotifier::activated, &window, [&] {
        line.setEnabled(false);
        window.raise();
        window.activateWindow();
    });
    return app.exec();
}

} // namespace

int main(int count, char** values)
{
    QApplication app(count, values);
    if (app.arguments().value(1) == "another-program")
        return runAnotherProgram(app);
    TestTitleBar test;
    return QTest::qExec(&test, count, values);
}

#include "test_title_bar.moc"
