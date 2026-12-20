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


#include "click_to_find.h"
#include "colour_editor_window.h"
#include "colour_names.h"
#include "qt_arguments.h"
#include "sample_main_window.h"
#include "sample_settings_window.h"
#include "window_layout.h"

#include "chrono/look/library_look.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/window_colours.h"
#include "chrono/preview_panel/c_preview_panel.h"

#include <QApplication>
#include <QCheckBox>
#include <QTabBar>
#include <QTabWidget>
#include <QTimer>
#include <QFile>
#include <QImage>
#include <QRadioButton>
#include <QMenu>
#include <QMenuBar>
#include <QStatusBar>
#include <QPushButton>
#include <QScrollBar>
#include <QToolTip>
#include <QTreeWidget>
#include <QSettings>
#include <QStyleFactory>
#include <QTemporaryDir>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_ui_theme_editor.cpp 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: Click to find, the first layout and the kept places
// v3.1.13: Initial release

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::ColourTable;

namespace {

// A colour no theme has; a role shows when giving it this colour changes what is on screen.
const QColor probe(0xff, 0x00, 0xc8);

// What the screens of the samples look like: the main window, every section of the Settings window, a menu, a
// tooltip, and a button and a scroll bar under the mouse.
QList<QImage> screens(SampleMainWindow& mainWindow, SampleSettingsWindow& settingsWindow)
{
    QCoreApplication::sendPostedEvents();
    QList<QImage> images{mainWindow.grab().toImage()};
    for (int section = 0; section < settingsWindow.sectionCount(); ++section) {
        settingsWindow.setCurrentSection(section);
        QCoreApplication::sendPostedEvents();
        images << settingsWindow.grab().toImage();
    }
    QMenu* menu = mainWindow.menuBar()->actions().constFirst()->menu();
    menu->popup(mainWindow.mapToGlobal(QPoint(0, 0)));
    QCoreApplication::sendPostedEvents();
    images << menu->grab().toImage();
    menu->hide();
    QCoreApplication::processEvents();
    QToolTip::showText(mainWindow.mapToGlobal(QPoint(20, 20)), QStringLiteral("A tooltip"), &mainWindow);
    QCoreApplication::sendPostedEvents();
    for (QWidget* window : QApplication::topLevelWidgets())
        if (window->inherits("QTipLabel") && window->isVisible())
            images << window->grab().toImage();
    QToolTip::hideText();
    auto* button = mainWindow.findChild<QPushButton*>();
    QTest::mouseMove(button, button->rect().center());
    QCoreApplication::processEvents();
    images << button->grab().toImage();
    QScrollBar* bar = mainWindow.findChild<QTreeWidget*>()->verticalScrollBar();
    // The list is at its top, so its handle is at the top of the bar.
    QTest::mouseMove(bar, QPoint(bar->width() / 2, bar->width()));
    QCoreApplication::processEvents();
    images << bar->grab().toImage();
    // The mouse leaves for the status bar, so the next look starts as this one did.
    QTest::mouseMove(mainWindow.statusBar(), QPoint(2, 2));
    QCoreApplication::processEvents();
    return images;
}

} // namespace

class TestUiThemeEditor : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void everyRoleShowsInTheSamples();
    void theEditorKeepsItsOwnColours();
    void aLoadedThemeReachesTheSamples();
    void theSwitchTellsTheOtherTheme();
    void theEditorSavesWhatItShows();
    void qtGetsNoGrab();
    void aClickShowsTheColoursOfTheElement();
    void aClickedButtonStillOpensItsMessageBox();
    void theWindowsOpenInTheFirstLayoutAndKeepTheirPlaces();

private:
    QTemporaryDir m_folder;
};

void TestUiThemeEditor::initTestCase()
{
    QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    chrono::useLibraryLook();
}

void TestUiThemeEditor::everyRoleShowsInTheSamples()
{
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    mainWindow.show();
    settingsWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    chrono::useColours(ColourTable::dark());
    screens(mainWindow, settingsWindow);  // the first look lets the windows take their focus and the mouse
    const QList<QImage> before = screens(mainWindow, settingsWindow);
    QCOMPARE(screens(mainWindow, settingsWindow), before);  // nothing changes by itself between two looks
    QStringList missing;
    for (int i = 0; i < chrono::colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        ColourTable colours = ColourTable::dark();
        colours.setColour(role, probe);
        chrono::useColours(colours);
        const bool found = screens(mainWindow, settingsWindow) != before;
        if (!found)
            missing << chrono::colourRoleKey(role);
    }
    QVERIFY2(missing.isEmpty(), qPrintable(QStringLiteral("Not shown: ") + missing.join(QStringLiteral(", "))));
}

void TestUiThemeEditor::theEditorKeepsItsOwnColours()
{
    ColourEditorWindow editor(true);
    chrono::giveOwnColours(&editor, ColourTable::dark());
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const QColor own = ColourTable::dark().colour(ColourRole::WindowBackground);
    ColourTable edited = ColourTable::dark();
    edited.setColour(ColourRole::WindowBackground, probe);
    edited.setBase(BaseColour::Text, probe);
    chrono::useColours(edited);
    QCoreApplication::sendPostedEvents();
    QCOMPARE(chrono::coloursOf(&editor).colour(ColourRole::WindowBackground), own);
    QCOMPARE(editor.palette().color(QPalette::Window), own);
    for (const QWidget* child : editor.findChildren<QWidget*>())
        QVERIFY2(child->palette().color(QPalette::WindowText) != probe, child->metaObject()->className());
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::aLoadedThemeReachesTheSamples()
{
    const QString path = m_folder.filePath(QStringLiteral("light-with-accent.ini"));
    ColourTable saved = ColourTable::light();
    saved.setBase(BaseColour::Accent, probe);
    QString problem;
    QVERIFY2(chrono::saveUiTheme(path, saved, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    ColourEditorWindow editor(true);
    std::optional<ColourTable> told;
    editor.setWhenChanged([&told](const ColourTable& colours) { told = colours; });
    QVERIFY2(editor.load(path, &problem), qPrintable(problem));
    QVERIFY(told.has_value());
    QVERIFY(!told->isDark());
    QCOMPARE(told->base(BaseColour::Accent), probe);
    QCOMPARE(editor.colours().base(BaseColour::Accent), probe);
}

void TestUiThemeEditor::theSwitchTellsTheOtherTheme()
{
    ColourEditorWindow editor(true);
    std::optional<ColourTable> told;
    editor.setWhenChanged([&told](const ColourTable& colours) { told = colours; });
    const QList<QRadioButton*> choices = editor.findChildren<QRadioButton*>();
    QCOMPARE(choices.size(), 2);
    choices.at(1)->click();
    QVERIFY(told.has_value());
    QVERIFY(!told->isDark());
}

void TestUiThemeEditor::theEditorSavesWhatItShows()
{
    ColourEditorWindow editor(false);
    const QString path = m_folder.filePath(QStringLiteral("saved-by-editor.ini"));
    QString problem;
    QVERIFY2(editor.save(path, &problem), qPrintable(problem));
    const std::optional<ColourTable> loaded = chrono::loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(!loaded->isDark());
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QVERIFY(file.readAll().contains("program = Chrono UI Theme Editor"));
}

void TestUiThemeEditor::qtGetsNoGrab()
{
    char program[] = "chrono-ui-theme-editor";
    char light[] = "--light";
    char* argv[] = {program, light, nullptr};
    const std::vector<char*> arguments = qtArguments(2, argv);
    QCOMPARE(arguments.size(), std::size_t(4));
    QCOMPARE(QByteArray(arguments.at(0)), QByteArray("chrono-ui-theme-editor"));
    QCOMPARE(QByteArray(arguments.at(1)), QByteArray("--light"));
    QCOMPARE(QByteArray(arguments.at(2)), QByteArray("-nograb"));
    QCOMPARE(arguments.at(3), nullptr);
}

// The group of the colour editor's list that holds the role: 0 is the base colours.
int groupOf(ColourRole role)
{
    const QList<RoleGroup> groups = roleGroups();
    for (int i = 0; i < groups.size(); ++i) {
        if (groups.at(i).roles.contains(role))
            return i + 1;
    }
    return -1;
}

void TestUiThemeEditor::aClickShowsTheColoursOfTheElement()
{
    QSettings settings(m_folder.filePath(QStringLiteral("click.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
    editor.show();
    settingsWindow.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    // A tab: its colours are shown, and the tab still switches.
    auto* tabs = mainWindow.findChild<QTabWidget*>();
    QTabBar* bar = tabs->tabBar();
    QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tabRect(1).center());
    QCOMPARE(tabs->currentIndex(), 1);
    QVERIFY(editor.shownRoles().contains(ColourRole::ButtonBackground));
    QVERIFY(editor.shownRoles().contains(ColourRole::Text));
    // The scroll bar of the list: its group opens, its rows are highlighted.
    tabs->setCurrentIndex(0);
    QScrollBar* scroll = mainWindow.findChild<QTreeWidget*>()->verticalScrollBar();
    QTest::mouseClick(scroll, Qt::LeftButton, {}, QPoint(scroll->width() / 2, scroll->height() - 2));
    QCOMPARE(editor.openGroup(), groupOf(ColourRole::ScrollbarHandle));
    QVERIFY(editor.roleLabel(ColourRole::ScrollbarHandle) != nullptr);
    QVERIFY(editor.roleLabel(ColourRole::ScrollbarHandle)->autoFillBackground());
    QVERIFY(editor.roleLabel(ColourRole::ScrollbarGroove)->autoFillBackground());
    // The preview panel's handle bar, in the window's margin.
    CPreviewHandleBar* handleBar = mainWindow.findChild<CPreviewHandleBar*>();
    QVERIFY(handleBar != nullptr);
    const bool wasOpen = handleBar->isPanelOpen();
    QTest::mouseClick(handleBar, Qt::LeftButton, {}, handleBar->tab().center());
    QCOMPARE(handleBar->isPanelOpen(), !wasOpen);
    QCOMPARE(editor.openGroup(), groupOf(ColourRole::PreviewTab));
    QVERIFY(editor.roleLabel(ColourRole::PreviewTab)->autoFillBackground());
    QVERIFY(editor.roleLabel(ColourRole::PreviewTabArrow)->autoFillBackground());
    // In the sample Settings window too: a tick box of the Sliders and choices section.
    settingsWindow.setCurrentSection(1);
    auto* tick = settingsWindow.findChild<QCheckBox*>();
    QVERIFY(tick != nullptr && tick->isVisible());
    const bool ticked = tick->isChecked();
    QTest::mouseClick(tick, Qt::LeftButton, {}, QPoint(tick->height() / 2, tick->height() / 2));
    QCOMPARE(tick->isChecked(), !ticked);
    QCOMPARE(editor.openGroup(), groupOf(ColourRole::IndicatorMark));
    QVERIFY(editor.roleLabel(ColourRole::IndicatorMark)->autoFillBackground());
}

void TestUiThemeEditor::aClickedButtonStillOpensItsMessageBox()
{
    QSettings settings(m_folder.filePath(QStringLiteral("button.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QPushButton* warning = nullptr;
    for (QPushButton* button : mainWindow.findChildren<QPushButton*>()) {
        if (button->text() == QStringLiteral("Warning..."))
            warning = button;
    }
    QVERIFY(warning != nullptr);
    QString opened;
    // The message box is answered as soon as it is open.
    QTimer answer;
    answer.setInterval(20);
    connect(&answer, &QTimer::timeout, &answer, [&opened] {
        if (QWidget* box = QApplication::activeModalWidget()) {
            opened = box->windowTitle();
            box->close();
        }
    });
    answer.start();
    QTest::mouseClick(warning, Qt::LeftButton);
    answer.stop();
    QCOMPARE(opened, QStringLiteral("Sample message"));
    QVERIFY(editor.shownRoles().contains(ColourRole::ButtonText));
    QCOMPARE(editor.openGroup(), groupOf(ColourRole::ButtonText));
}

void TestUiThemeEditor::theWindowsOpenInTheFirstLayoutAndKeepTheirPlaces()
{
    // The test screen is 1920 by 1080 pixels, without title bars (offscreen-screen.json).
    const QString file = m_folder.filePath(QStringLiteral("layout.ini"));
    {
        QSettings settings(file, QSettings::IniFormat);
        SampleMainWindow mainWindow(settings);
        SampleSettingsWindow settingsWindow(&settings);
        ColourEditorWindow editor(true);
        keepEditorPlace(&editor, settings);
        placeAtFirstStart(&editor, &settingsWindow, &mainWindow);
        editor.show();
        settingsWindow.show();
        mainWindow.show();
        QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
        const QRect room = QGuiApplication::primaryScreen()->availableGeometry();
        QCOMPARE(editor.geometry(), QRect(room.topLeft(), QSize(465, 785)));
        QCOMPARE(settingsWindow.geometry(), QRect(QPoint(room.right() + 1 - 900, room.top()), QSize(900, 600)));
        QCOMPARE(mainWindow.geometry(), QRect(room.topLeft() + QPoint(465 + 39, 142), QSize(1000, 680)));
        // Each one moved and made a different size; that is kept when it closes.
        editor.setGeometry(10, 20, 500, 700);
        settingsWindow.setGeometry(1000, 30, 820, 560);
        mainWindow.setGeometry(400, 200, 1100, 700);
        editor.close();
        settingsWindow.close();
        mainWindow.close();
    }
    QSettings settings(file, QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    keepEditorPlace(&editor, settings);
    placeAtFirstStart(&editor, &settingsWindow, &mainWindow);
    editor.show();
    settingsWindow.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QCOMPARE(editor.geometry(), QRect(10, 20, 500, 700));
    QCOMPARE(settingsWindow.geometry(), QRect(1000, 30, 820, 560));
    QCOMPARE(mainWindow.geometry(), QRect(400, 200, 1100, 700));
}

QTEST_MAIN(TestUiThemeEditor)
#include "test_ui_theme_editor.moc"
