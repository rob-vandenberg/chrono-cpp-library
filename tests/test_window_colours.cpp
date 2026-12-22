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


#include "chrono/look/colour_table.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QComboBox>
#include <QGroupBox>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QTableWidget>
#include <QTreeWidget>
#include <QPushButton>
#include <QStyleFactory>
#include <QTest>
#include <QVBoxLayout>

#include <memory>

// --- Version ------------------------------------------------------------
// test_window_colours.cpp 4.0.63

// --- Version history ----------------------------------------------------
// v4.0.63: The icons of a window follow its colours (D-055)
// v3.1.49: A group title and a disabled button in a window's own colours
// v3.1.48: The text of an opened dropdown list is that of menus (D-037)
// v3.1.44: The text of fields and of lists apart (D-033)
// v3.1.35: The palette Base is the list row background
// v3.0.12: Initial release: a window keeps colours of its own, the others follow the theme

using namespace chrono;

class TestWindowColours : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanup();
    void theIconsOfAWindowFollowItsColours();
    void aWindowWithColoursOfItsOwnKeepsThem();
    void aChildAddedLaterTakesTheWindowsColours();
    void aDropdownListTakesTheWindowsMenuColours();
    void theOtherWindowsFollowTheTheme();
    void theColoursOfAWindowCanBeChangedAgain();
    void fieldsAndListsHaveTheirOwnTextColours();
};

void TestWindowColours::initTestCase()
{
    QApplication::setStyle(new ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    useTheme(Theme::Light);
}

void TestWindowColours::cleanup()
{
    useTheme(Theme::Light);
}

void TestWindowColours::theIconsOfAWindowFollowItsColours()
{
    const std::pair<QStyle::StandardPixmap, const char*> icons[] = {
        {QStyle::SP_DialogOkButton, "ok"},          {QStyle::SP_DialogCancelButton, "cancel"},   {QStyle::SP_DialogCloseButton, "close"},
        {QStyle::SP_DirIcon, "folder"},             {QStyle::SP_FileIcon, "file"},               {QStyle::SP_DriveHDIcon, "drive"},
        {QStyle::SP_FileDialogBack, "go-back"},     {QStyle::SP_FileDialogDetailedView, "view-detail"},
        {QStyle::SP_ToolBarHorizontalExtensionButton, "toolbar-more"}, {QStyle::SP_MessageBoxWarning, "message-warning"}};
    const auto picture = [](const QIcon& icon, QIcon::Mode mode = QIcon::Normal) { return icon.pixmap(QSize(24, 24), 1.0, mode).toImage(); };
    QWidget window;
    QLineEdit field(&window);
    // A window with the program's colours: the program's icons, disabled ones too, as before.
    for (const Theme theme : {Theme::Dark, Theme::Light, Theme::Dark}) {
        useTheme(theme);
        for (const auto& [which, name] : icons) {
            for (const QIcon::Mode mode : {QIcon::Normal, QIcon::Disabled}) {
                const QImage wanted = picture(toolbarIcon(QLatin1String(name)), mode);
                QCOMPARE(picture(window.style()->standardIcon(which, nullptr, &window), mode), wanted);
                QCOMPARE(picture(window.style()->standardIcon(which), mode), wanted);
            }
        }
    }
    // One with colours of its own: its own icons, also one made before it had them.
    const QIcon before = window.style()->standardIcon(QStyle::SP_DialogOkButton, nullptr, &window);
    giveOwnColours(&window, ColourTable::light());
    for (const auto& [which, name] : icons)
        QCOMPARE(picture(window.style()->standardIcon(which, nullptr, &window)), picture(toolbarIconOn(Qt::white, QLatin1String(name))));
    QCOMPARE(picture(before), picture(toolbarIconOn(Qt::white, QStringLiteral("ok"))));
}

void TestWindowColours::aWindowWithColoursOfItsOwnKeepsThem()
{
    QWidget window;
    auto *button = new QPushButton(QStringLiteral("OK"), &window);
    giveOwnColours(&window, ColourTable::dark());
    window.resize(200, 80);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QVERIFY(coloursOf(button).isDark());
    QCOMPARE(window.palette().color(QPalette::Window), ColourTable::dark().colour(ColourRole::WindowBackground));
    // The button is painted from the window's table, while the program stays light.
    QVERIFY(!coloursOf(nullptr).isDark());
    button->resize(120, 40);
    const QImage drawn = button->grab().toImage();
    const QColor face = drawn.pixelColor(10, drawn.height() / 2);
    QVERIFY2(face.lightness() < 100, qPrintable(face.name()));
}

void TestWindowColours::aChildAddedLaterTakesTheWindowsColours()
{
    QWidget window;
    auto *layout = new QVBoxLayout(&window);
    giveOwnColours(&window, ColourTable::dark());
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    auto *group = new QWidget;
    auto *field = new QLineEdit(group);
    layout->addWidget(group);
    group->show();
    QVERIFY(coloursOf(group).isDark());
    QVERIFY(coloursOf(field).isDark());
    // A child of that child, added after it.
    auto *later = new QLineEdit(group);
    later->show();
    QVERIFY(coloursOf(later).isDark());
    QCOMPARE(later->palette().color(QPalette::Base), ColourTable::dark().colour(ColourRole::ListRowBackground));
}

void TestWindowColours::aDropdownListTakesTheWindowsMenuColours()
{
    QWidget window;
    auto *dropdown = new QComboBox(&window);
    dropdown->addItem(QStringLiteral("DD-MM-YYYY"));
    giveOwnColours(&window, ColourTable::dark());
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QAbstractItemView *list = dropdown->view();
    list->window()->ensurePolished();
    list->ensurePolished();
    QVERIFY(coloursOf(list).isDark());
    QCOMPARE(list->palette().color(QPalette::Base), ColourTable::dark().colour(ColourRole::MenuBackground));
}

void TestWindowColours::theOtherWindowsFollowTheTheme()
{
    QWidget own;
    QWidget other;
    auto *ownButton = new QPushButton(&own);
    auto *otherButton = new QPushButton(&other);
    giveOwnColours(&own, ColourTable::light());
    useTheme(Theme::Dark);
    QCoreApplication::sendPostedEvents();
    QVERIFY(coloursOf(otherButton).isDark());
    QVERIFY(!coloursOf(ownButton).isDark());
    QCOMPARE(own.palette().color(QPalette::Window), ColourTable::light().colour(ColourRole::WindowBackground));
    QCOMPARE(other.palette().color(QPalette::Window), ColourTable::dark().colour(ColourRole::WindowBackground));
}

void TestWindowColours::theColoursOfAWindowCanBeChangedAgain()
{
    QWidget window;
    auto *button = new QPushButton(&window);
    giveOwnColours(&window, ColourTable::dark());
    ColourTable edited = ColourTable::dark();
    edited.setColour(ColourRole::WindowBackground, Qt::darkRed);
    giveOwnColours(&window, edited);
    QCOMPARE(coloursOf(button).colour(ColourRole::WindowBackground), QColor(Qt::darkRed));
    QCOMPARE(window.palette().color(QPalette::Window), QColor(Qt::darkRed));
    // A group title and a disabled button are drawn from the window's own table too (D-041, D-042).
    auto *box = new QGroupBox(QStringLiteral("HHH"), &window);
    QFont plain = box->font();
    plain.setStyleStrategy(QFont::NoAntialias);
    box->setFont(plain);
    box->resize(160, 60);
    button->setText(QStringLiteral("HHH"));
    button->setFont(plain);
    button->resize(100, 30);
    button->setEnabled(false);
    edited.setColour(ColourRole::GroupTitle, QColor(0xf0, 0x01, 0x01));
    edited.setColour(ColourRole::ButtonTextDisabled, QColor(0x01, 0xf0, 0x01));
    giveOwnColours(&window, edited);
    const auto holds = [](QWidget *widget, const QColor &colour) {
        const QImage image = widget->grab().toImage();
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                if (image.pixelColor(x, y) == colour)
                    return true;
            }
        }
        return false;
    };
    QVERIFY(holds(box, QColor(0xf0, 0x01, 0x01)));
    QVERIFY(holds(button, QColor(0x01, 0xf0, 0x01)));
    QCOMPARE(window.findChildren<QObject *>(QStringLiteral("chronoOwnColours"), Qt::FindDirectChildrenOnly).size(), 1);
}

QTEST_MAIN(TestWindowColours)
namespace {

// The text colour of every kind: fields, lists, trees, tables, and the dropdown list of a dropdown.
void checkTextColours(QWidget& window, const QColor& fields, const QColor& lists, const QColor& menus, const QColor& menusDisabled)
{
    QLineEdit* field = window.findChild<QLineEdit*>();
    QPlainTextEdit* box = window.findChild<QPlainTextEdit*>();
    QComboBox* dropdown = window.findChild<QComboBox*>();
    dropdown->view()->window()->ensurePolished();
    dropdown->view()->ensurePolished();
    QCOMPARE(field->palette().color(QPalette::Text), fields);
    QCOMPARE(box->palette().color(QPalette::Text), fields);
    // An opened dropdown list has the text of menus, the closed dropdown its own (D-037).
    for (const QPalette::ColorRole role : {QPalette::Text, QPalette::WindowText, QPalette::ButtonText}) {
        QCOMPARE(dropdown->view()->palette().color(QPalette::Active, role), menus);
        QCOMPARE(dropdown->view()->palette().color(QPalette::Disabled, role), menusDisabled);
        for (const QPalette::ColorGroup group : {QPalette::Active, QPalette::Disabled}) {
            QVERIFY(dropdown->palette().color(group, role) != menus);
            QVERIFY(dropdown->palette().color(group, role) != menusDisabled);
        }
    }
    for (QAbstractItemView* view : {static_cast<QAbstractItemView*>(window.findChild<QListWidget*>()),
                                    static_cast<QAbstractItemView*>(window.findChild<QTreeWidget*>()),
                                    static_cast<QAbstractItemView*>(window.findChild<QTableWidget*>())}) {
        QCOMPARE(view->palette().color(QPalette::Active, QPalette::Text), lists);
        QCOMPARE(view->palette().color(QPalette::Inactive, QPalette::Text), lists);
        // Disabled, a list has the disabled text like every other part.
        QCOMPARE(view->palette().color(QPalette::Disabled, QPalette::Text), ColourTable::light().colour(ColourRole::TextDisabled));
    }
}

QWidget* everyKind()
{
    auto* window = new QWidget;
    auto* layout = new QVBoxLayout(window);
    layout->addWidget(new QLineEdit);
    layout->addWidget(new QPlainTextEdit);
    auto* dropdown = new QComboBox;
    dropdown->addItem(QStringLiteral("One"));
    layout->addWidget(dropdown);
    layout->addWidget(new QListWidget);
    layout->addWidget(new QTreeWidget);
    layout->addWidget(new QTableWidget(2, 2));
    return window;
}

} // namespace

void TestWindowColours::fieldsAndListsHaveTheirOwnTextColours()
{
    ColourTable colours = ColourTable::light();
    colours.setColour(ColourRole::FieldText, QColor(0x10, 0x20, 0x30));
    colours.setColour(ColourRole::ListText, QColor(0x40, 0x50, 0x60));
    colours.setColour(ColourRole::MenuText, QColor(0x70, 0x80, 0x90));
    colours.setColour(ColourRole::MenuTextDisabled, QColor(0xa0, 0xb0, 0xc0));
    // The program's colours.
    {
        const std::unique_ptr<QWidget> window(everyKind());
        useColours(colours);
        window->show();
        QVERIFY(QTest::qWaitForWindowExposed(window.get()));
        checkTextColours(*window, QColor(0x10, 0x20, 0x30), QColor(0x40, 0x50, 0x60), QColor(0x70, 0x80, 0x90),
                     QColor(0xa0, 0xb0, 0xc0));
    }
    useTheme(Theme::Light);
    // A window's own colours.
    const std::unique_ptr<QWidget> window(everyKind());
    giveOwnColours(window.get(), colours);
    window->show();
    QVERIFY(QTest::qWaitForWindowExposed(window.get()));
    checkTextColours(*window, QColor(0x10, 0x20, 0x30), QColor(0x40, 0x50, 0x60), QColor(0x70, 0x80, 0x90),
                     QColor(0xa0, 0xb0, 0xc0));
    // Followed, both are the base colour Text, as before.
    QCOMPARE(ColourTable::light().colour(ColourRole::FieldText), ColourTable::light().base(BaseColour::Text));
    QCOMPARE(ColourTable::light().colour(ColourRole::ListText), ColourTable::light().base(BaseColour::Text));
    QCOMPARE(ColourTable::dark().colour(ColourRole::ListText), ColourTable::dark().base(BaseColour::Text));
}

#include "test_window_colours.moc"
