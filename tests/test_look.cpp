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

#include "chrono/look/busy_progress.h"
#include "chrono/look/contrast.h"
#include "chrono/look/library_look.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_sizes.h"
#include "chrono/look/scaled_style.h"
#include "chrono/sections_window/c_settings_section.h"
#include "chrono/look/theme.h"
#include "chrono/look/theme_painter.h"
#include "chrono/look/window_colours.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/underlined_letters.h"
#include "chrono/look/window_place.h"

#include "ui_themes_of_4.0.71.h"
#include <QApplication>
#include <QToolButton>
#include <QLabel>
#include <QCheckBox>
#include <QDialog>
#include <QAbstractItemView>
#include <QComboBox>
#include <QGroupBox>
#include <QHash>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QProgressBar>
#include <QScrollBar>
#include <QSizeGrip>
#include <QHeaderView>
#include <QTreeWidget>
#include <QToolBar>
#include <QScopeGuard>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScreen>
#include <QSettings>
#include <QSlider>
#include <QSpinBox>
#include <QStyleOptionComboBox>
#include <QStyleOptionSlider>
#include <QStyleOptionSpinBox>
#include <QStyleFactory>
#include <QTabBar>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>
#include <QtTest>

#include <functional>
#include <memory>
#include <vector>

// --- Version ------------------------------------------------------------
// test_look.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.1.99: A window for a file keeps its size and place with keepPlaceOfDialog()
// v7.0.83: Files with clear names and places (D-076)
// v5.0.72: A text box of several lines has the border and the focus outline of a field (D-067)
// v4.0.71: A text box of several lines is in the field background (D-065)
// v4.0.70: A number box and an editable dropdown are wholly in the field background (D-063)
// v4.0.69: The inside of tick boxes and radio buttons is Subdued (D-062)
// v3.1.49: The colours of a button per state; the title of a group (D-041, D-042)
// v3.1.48: The text colours of the menu bar and of menus (D-037)
// v3.1.47: The colours of the parts of a slider (D-036)
// v3.1.46: The colours of a tick box and a radio button per state (D-035)
// v3.1.45: A header is written in its own text colour (D-034)
// v3.1.38: A disabled button or dropdown has the disabled border
// v3.1.37: A busy progress bar in its roles, its block moving
// v3.1.35: Fields, lists, groups, the menu bar, menus, the progress bar, the scroll corner, the size grip, the toolbar
//          separator and the table grid in their own roles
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
    void whatIsSelectedInHighContrastHasAnOutline();
    void theArrowsAndSignsOfHighContrastAreClear();
    void aThemeIsKeptByItsName();
    void customShowsTheColoursItWasGiven();
    void theLibraryHasItsOwnIcons();
    void aWindowOpensWhereItWasLeftAtItsSize();
    void aDialogKeepsItsPlaceHoweverItCloses();
    void aDialogOpensWholeOnTheScreen();
    void theKeptSizeIsAt100Percent();
    void theUnderlinesShowOnlyWhileAltIsHeld();
    void theNewBackgroundsAndFlatPartsAreDrawnInTheirRoles();
    void aHeaderIsWrittenInItsOwnTextColour();
    void aTickBoxAndARadioButtonHaveColoursPerState();
    void theBuiltInTickBoxesAndRadioButtonsLookAsBefore();
    void everyPartOfASliderHasItsOwnColour();
    void menusAreWrittenInTheirOwnTextColours();
    void aBusyProgressBarIsDrawnInItsRolesAndMoves();
    void aDisabledButtonOrDropdownHasTheDisabledBorder();
    void aNumberBoxAndAnEditableDropdownAreWhollyInTheFieldBackground();
    void aTextBoxOfSeveralLinesIsInTheFieldBackground();
    void aTextBoxOfSeveralLinesHasTheBorderOfAField();
    void aButtonHasColoursPerState();
    void aGroupTitleIsWrittenInItsOwnColour();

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

void TestLook::whatIsSelectedInHighContrastHasAnOutline()
{
    const auto count = [](const QImage& image, const QRect& place, const QColor& line) {
        int found = 0;
        for (int y = place.top(); y <= place.bottom(); ++y) {
            for (int x = place.left(); x <= place.right(); ++x)
                found += image.pixelColor(x, y) == line ? 1 : 0;
        }
        return found;
    };
    for (const ColourTable& colours : {ColourTable::highContrastDark(), ColourTable::highContrastLight(), ColourTable::dark()}) {
        const bool isHighContrast = colours.isHighContrast();
        const ColourRole line = ColourRole::IconButtonActiveBorder;
        QTreeWidget tree;
        tree.setColumnCount(2);
        tree.header()->setStretchLastSection(true);
        giveOwnColours(&tree, colours);
        for (const char* name : {"one", "two", "three"})
            tree.addTopLevelItem(new QTreeWidgetItem({QString::fromLatin1(name), QStringLiteral("a")}));
        tree.resize(300, 200);
        tree.topLevelItem(1)->setSelected(true);
        const QImage image = tree.viewport()->grab().toImage();
        const QRect row = tree.visualItemRect(tree.topLevelItem(1));
        const QRect whole(0, row.top(), image.width(), row.height());
        const auto isLine = [&](int x, int y) { return image.pixelColor(x, y) == colours.colour(line); };
        // On its four sides, and nowhere between the cells.
        QCOMPARE(isLine(0, whole.center().y()), isHighContrast);
        QCOMPARE(isLine(whole.right(), whole.center().y()), isHighContrast);
        QCOMPARE(isLine(whole.center().x(), whole.top()), isHighContrast);
        QCOMPARE(isLine(whole.center().x(), whole.bottom()), isHighContrast);
        if (isHighContrast) {
            QCOMPARE(count(image, QRect(4, whole.center().y(), whole.width() - 8, 1), colours.colour(line)), 0);
            QCOMPARE(count(image, tree.visualItemRect(tree.topLevelItem(0)), colours.colour(line)), 0);
        }
        QTabBar tabs;
        giveOwnColours(&tabs, colours);
        tabs.addTab(QStringLiteral("First"));
        tabs.addTab(QStringLiteral("Second"));
        tabs.resize(tabs.sizeHint());
        const QImage drawn = tabs.grab().toImage();
        const QRect front = tabs.tabRect(0);
        const QColor outline = colours.colour(isHighContrast ? line : ColourRole::GroupBorder);
        QCOMPARE(drawn.pixelColor(front.center().x(), front.top()), outline);
        QCOMPARE(drawn.pixelColor(front.left(), front.center().y()), outline);
        QCOMPARE(drawn.pixelColor(tabs.tabRect(1).center().x(), tabs.tabRect(1).top() + 2), colours.colour(ColourRole::GroupBorder));
    }
}

void TestLook::theArrowsAndSignsOfHighContrastAreClear()
{
    const ColourTable colours = ColourTable::highContrastDark();
    QComboBox dropdown;
    giveOwnColours(&dropdown, colours);
    dropdown.resize(120, dropdown.sizeHint().height());
    // No text in it: right of the middle there is only the arrow.
    const QImage box = dropdown.grab().toImage();
    int clear = 0;
    for (int y = 6; y < box.height() - 6; ++y) {
        for (int x = box.width() / 2; x < box.width() - 4; ++x)
            clear += box.pixelColor(x, y) == colours.colour(ColourRole::ButtonText) ? 1 : 0;
    }
    QVERIFY2(clear >= 6, qPrintable(QString::number(clear)));

    QMenu menu;
    giveOwnColours(&menu, colours);
    menu.addMenu(QStringLiteral("More"))->addAction(QStringLiteral("One"));
    menu.setActiveAction(menu.actions().constFirst());
    const QRect row = menu.actionGeometry(menu.actions().constFirst());
    const QImage open = menu.grab().toImage();
    int black = 0;
    for (int y = row.top(); y <= row.bottom(); ++y) {
        for (int x = row.right() - 24; x <= row.right(); ++x)
            black += open.pixelColor(x, y).lightness() < 60 ? 1 : 0;
    }
    QVERIFY2(black >= 6, qPrintable(QString::number(black)));

    // The sign in the middle of the red icon.
    const auto middle = [](const ColourTable& table) { return messageIcon(MessageKind::Critical, table).pixmap(48, 48).toImage().pixelColor(24, 24); };
    QCOMPARE(middle(colours), colours.colour(ColourRole::WindowBackground));
    QCOMPARE(middle(ColourTable::dark()), QColor(255, 255, 255));
}

void TestLook::aThemeIsKeptByItsName()
{
    for (const Theme theme : {Theme::System, Theme::Light, Theme::Dark, Theme::HighContrastLight, Theme::HighContrastDark, Theme::Custom})
        QCOMPARE(themeFromName(themeName(theme)), theme);
    QVERIFY(isDark(Theme::Dark));
    QVERIFY(!isDark(Theme::Light));
    QVERIFY(isDark(Theme::HighContrastDark) && !isDark(Theme::HighContrastLight));
}

void TestLook::customShowsTheColoursItWasGiven()
{
    const auto restore = qScopeGuard([] {
        setCustomColours(std::nullopt);
        useTheme(Theme::Light);
    });
    // Without any it is as the system.
    QCOMPARE(coloursOf(Theme::Custom), coloursOf(Theme::System));
    ColourTable own = ColourTable::dark();
    own.setBase(BaseColour::Background, QColor(1, 2, 3));
    setCustomColours(own);
    QVERIFY(isDark(Theme::Custom));
    useTheme(Theme::Custom);
    QCOMPARE(coloursOf(nullptr), own);
    setCustomColours(ColourTable::light());
    QVERIFY(!isDark(Theme::Custom));
    useTheme(Theme::HighContrastLight);
    QVERIFY(coloursOf(nullptr).isHighContrast());
    QCOMPARE(QApplication::palette().color(QPalette::Window), ColourTable::highContrastLight().colour(ColourRole::WindowBackground));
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

void TestLook::aDialogKeepsItsPlaceHoweverItCloses()
{
    QSettings settings(m_folder.filePath(QStringLiteral("dialog.ini")), QSettings::IniFormat);
    QWidget main;
    main.setGeometry(300, 200, 700, 500);
    main.show();
    QVERIFY(QTest::qWaitForWindowExposed(&main));
    QWidget other(&main, Qt::Window);
    other.setGeometry(20, 20, 200, 100);
    other.show();
    QVERIFY(QTest::qWaitForWindowExposed(&other));
    const std::vector<std::function<void(QDialog&)>> ways{[](QDialog& dialog) { dialog.accept(); }, [](QDialog& dialog) { dialog.reject(); },
                                                           [](QDialog& dialog) { dialog.close(); }, [](QDialog& dialog) { QTest::keyClick(&dialog, Qt::Key_Escape); }};
    QRect left;
    for (std::size_t way = 0; way < ways.size(); ++way) {
        QDialog dialog(&other);
        dialog.resize(300, 200);
        keepPlaceOfDialog(&dialog, settings, QStringLiteral("dialog"));
        dialog.show();
        QVERIFY(QTest::qWaitForWindowExposed(&dialog));
        if (way == 0) {
            // The first time in the middle of the main window, not of the window it was opened from.
            QCOMPARE(dialog.size(), QSize(300, 200));
            QVERIFY((dialog.geometry().center() - main.geometry().center()).manhattanLength() <= 2);
        } else {
            QCOMPARE(dialog.size(), left.size());
            QCOMPARE(dialog.pos(), left.topLeft());
        }
        const int step = 10 * (static_cast<int>(way) + 1);
        dialog.resize(320 + step, 240 + step);
        dialog.move(100 + step, 80 + step);
        QCoreApplication::processEvents();
        left = QRect(dialog.pos(), dialog.size());
        ways[way](dialog);
        QVERIFY(!dialog.isVisible());
    }
}

void TestLook::aDialogOpensWholeOnTheScreen()
{
    const QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
    QSettings settings(m_folder.filePath(QStringLiteral("screens.ini")), QSettings::IniFormat);
    const auto opensAt = [&settings](const QPoint& kept, const QSizeF& size) {
        settings.setValue(QStringLiteral("dialog-size"), size);
        settings.setValue(QStringLiteral("dialog-position"), kept);
        QDialog dialog;
        keepPlaceOfDialog(&dialog, settings, QStringLiteral("dialog"));
        dialog.show();
        const bool isShown = QTest::qWaitForWindowExposed(&dialog);
        QCoreApplication::processEvents();
        return isShown ? dialog.frameGeometry() : QRect();
    };
    const QSizeF size(300, 200);
    QCOMPARE(opensAt(screen.topLeft() + QPoint(50, 60), size).topLeft(), screen.topLeft() + QPoint(50, 60));
    // Of a screen that is gone: in the middle, as the first time. Then half beside this one, and larger than this one.
    const QRect gone = opensAt(screen.bottomRight() + QPoint(2000, 1000), size);
    QVERIFY(screen.contains(gone));
    QVERIFY((gone.center() - screen.center()).manhattanLength() <= 20);
    const QRect beside = opensAt(screen.bottomRight() - QPoint(100, 50), size);
    QVERIFY(screen.contains(beside));
    QCOMPARE(beside.bottomRight(), screen.bottomRight());
    QCOMPARE(opensAt(screen.topLeft() - QPoint(100, 50), size).topLeft(), screen.topLeft());
    QVERIFY(screen.contains(opensAt(screen.center(), QSizeF(5000, 4000))));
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

namespace {

QColor pixel(QWidget* widget, QPoint place)
{
    const QImage image = widget->grab().toImage();
    return image.pixelColor(place * image.devicePixelRatio());
}

int count(QWidget* widget, const QColor& colour)
{
    const QImage image = widget->grab().toImage();
    int found = 0;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x)
            found += image.pixelColor(x, y) == colour ? 1 : 0;
    }
    return found;
}

} // namespace

namespace {

// A state of a tick box or a radio button, and the colours it is drawn in; no mark for one that is off.
struct IndicatorState {
    QStyle::PrimitiveElement element;
    QStyle::State state;
    std::optional<ColourRole> mark;
    ColourRole background;
    ColourRole border;
};

QList<IndicatorState> indicatorStates()
{
    using enum ColourRole;
    const QStyle::State off = QStyle::State_Off;
    const QStyle::State on = QStyle::State_On;
    const QStyle::State partly = QStyle::State_NoChange;
    const QStyle::State enabled = QStyle::State_Enabled;
    QList<IndicatorState> states{
        {QStyle::PE_IndicatorRadioButton, off | enabled, {}, RadioOffBackground, RadioOffBorder},
        {QStyle::PE_IndicatorRadioButton, on | enabled, RadioOnMark, RadioOnBackground, RadioOnBorder},
        {QStyle::PE_IndicatorRadioButton, off, {}, RadioOffDisabledBackground, RadioOffDisabledBorder},
        {QStyle::PE_IndicatorRadioButton, on, RadioOnDisabledMark, RadioOnDisabledBackground, RadioOnDisabledBorder},
    };
    // A tick box in the row of a list is a tick box; partly ticked has the colours of ticked.
    for (const QStyle::PrimitiveElement element : {QStyle::PE_IndicatorCheckBox, QStyle::PE_IndicatorItemViewItemCheck}) {
        states.append({element, off | enabled, {}, TickOffBackground, TickOffBorder});
        states.append({element, off, {}, TickOffDisabledBackground, TickOffDisabledBorder});
        for (const QStyle::State ticked : {on, partly}) {
            states.append({element, ticked | enabled, TickOnMark, TickOnBackground, TickOnBorder});
            states.append({element, ticked, TickOnDisabledMark, TickOnDisabledBackground, TickOnDisabledBorder});
        }
    }
    return states;
}

// The colours of `among` drawn for the state. Read along the middle row and column of a large picture, where the ring
// of a radio button is not smoothed into its surroundings.
QSet<QRgb> drawnColours(const IndicatorState& state, const QSet<QRgb>& among)
{
    constexpr int side = 400;
    QImage image(side, side, QImage::Format_ARGB32);
    image.fill(Qt::cyan);
    QStyleOptionButton option;
    option.rect = image.rect();
    option.state = state.state;
    QPainter painter(&image);
    qApp->style()->drawPrimitive(state.element, &option, &painter);
    painter.end();
    QSet<QRgb> seen;
    for (int i = 0; i < side; ++i) {
        for (const QColor drawn : {image.pixelColor(i, side / 2), image.pixelColor(side / 2, i)}) {
            for (const QRgb one : among) {
                if (qAbs(drawn.red() - qRed(one)) <= 2 && qAbs(drawn.green() - qGreen(one)) <= 2
                    && qAbs(drawn.blue() - qBlue(one)) <= 2)
                    seen.insert(one);
            }
        }
    }
    return seen;
}

} // namespace

void TestLook::aTickBoxAndARadioButtonHaveColoursPerState()
{
    // Every colour of every state another one: a state shows its own and no other.
    ColourTable colours = ColourTable::dark();
    QSet<QRgb> all;
    int number = 0;
    for (int i = static_cast<int>(ColourRole::RadioOffBackground); i <= static_cast<int>(ColourRole::TickOnDisabledBorder); ++i) {
        const QColor colour(10 + 11 * number, 240 - 7 * number, 30 + (number * 97) % 200);
        ++number;
        colours.setColour(static_cast<ColourRole>(i), colour);
        all.insert(colour.rgb());
    }
    QCOMPARE(all.size(), 20);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    for (const IndicatorState& state : indicatorStates()) {
        QSet<QRgb> expected{colours.colour(state.background).rgb(), colours.colour(state.border).rgb()};
        if (state.mark)
            expected.insert(colours.colour(*state.mark).rgb());
        QCOMPARE(drawnColours(state, all), expected);
    }
}

void TestLook::theBuiltInTickBoxesAndRadioButtonsLookAsBefore()
{
    // The colours of 3.1.45: one border and one background in every state, the mark grey when disabled. The background is Subdued since
    // 4.0.69 (D-062).
    const auto restore = qScopeGuard([] { useColours(themeOf4071(false)); });
    for (const bool dark : {true, false}) {
        useColours(dark ? themeOf4071(true) : themeOf4071(false));
        const QRgb border = dark ? qRgb(0x8d, 0x8f, 0x92) : qRgb(0x90, 0x91, 0x93);
        const QRgb background = dark ? qRgb(0x1d, 0x20, 0x23) : qRgb(0xf7, 0xf8, 0xf8);
        const QRgb mark = qRgb(0x3d, 0xae, 0xe9);
        const QRgb disabledMark = dark ? qRgb(0x6e, 0x71, 0x75) : qRgb(0xa0, 0xa4, 0xa8);
        for (const IndicatorState& state : indicatorStates()) {
            QSet<QRgb> expected{background, border};
            if (state.mark)
                expected.insert((state.state & QStyle::State_Enabled) != 0 ? mark : disabledMark);
            QCOMPARE(drawnColours(state, {border, background, mark, disabledMark}), expected);
        }
    }
}

void TestLook::everyPartOfASliderHasItsOwnColour()
{
    // A slider from 0 to 6 at 2, with its larger mark at 5: the groove, the filled part, the handle, its border, the
    // marks and the larger mark, enabled and disabled (D-036).
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    struct Drawn {
        QRgb groove, fill, handle, border, tick, firstTick, lastTick, larger;
    };
    const auto draw = [](bool enabled) {
        QSlider slider(Qt::Horizontal);
        slider.setRange(0, 6);
        slider.setValue(2);
        slider.setTickInterval(1);
        slider.setTickPosition(QSlider::TicksAbove);
        slider.setProperty(chrono::largerTickProperty, 5);
        slider.setEnabled(enabled);
        slider.resize(300, slider.sizeHint().height());
        QImage image(slider.size(), QImage::Format_ARGB32);
        image.fill(Qt::cyan);
        QStyleOptionSlider option;
        option.initFrom(&slider);
        option.state &= ~(QStyle::State_HasFocus | QStyle::State_MouseOver);
        option.subControls = QStyle::SC_All;
        option.orientation = Qt::Horizontal;
        option.minimum = 0;
        option.maximum = 6;
        option.sliderPosition = 2;
        option.sliderValue = 2;
        option.tickPosition = QSlider::TicksAbove;
        option.tickInterval = 1;
        const QStyle* style = qApp->style();
        const QRect groove = style->subControlRect(QStyle::CC_Slider, &option, QStyle::SC_SliderGroove, &slider);
        const QRect handle = style->subControlRect(QStyle::CC_Slider, &option, QStyle::SC_SliderHandle, &slider);
        QPainter painter(&image);
        style->drawComplexControl(QStyle::CC_Slider, &option, &painter, &slider);
        painter.end();
        const int middle = QRectF(handle).center().toPoint().y();
        const auto markAt = [&](int value) {
            const int x = qFloor(groove.left() + handle.width() / 2.0
                                 + QStyle::sliderPositionFromValue(0, 6, value, groove.width() - handle.width()));
            return image.pixel(x, 2);
        };
        return Drawn{image.pixel(groove.right() - 10, middle), image.pixel(groove.left() + 10, middle),
                     image.pixel(handle.center()), image.pixel(handle.left(), middle),
                     markAt(3), markAt(0), markAt(6), markAt(5)};
    };
    const auto drawnAs = [](const Drawn& drawn, const ColourTable& colours, ColourRole groove, ColourRole fill, ColourRole handle,
                            ColourRole border, ColourRole tick, ColourRole larger) {
        QCOMPARE(QColor(drawn.groove), colours.colour(groove));
        QCOMPARE(QColor(drawn.fill), colours.colour(fill));
        QCOMPARE(QColor(drawn.handle), colours.colour(handle));
        QCOMPARE(QColor(drawn.border), colours.colour(border));
        for (const QRgb mark : {drawn.tick, drawn.firstTick, drawn.lastTick})
            QCOMPARE(QColor(mark), colours.colour(tick));
        QCOMPARE(QColor(drawn.larger), colours.colour(larger));
    };
    using enum ColourRole;
    // With no colours of the parts' own: as before, a disabled slider in the colours of an enabled one, its filled part
    // as the rest of the groove.
    for (const ColourTable& builtIn : {themeOf4071(true), themeOf4071(false)}) {
        useColours(builtIn);
        drawnAs(draw(true), builtIn, SliderGroove, SliderFill, SliderHandle, ButtonBorder, SliderTick, SliderTick);
        drawnAs(draw(false), builtIn, SliderGroove, SliderGroove, SliderHandle, ButtonBorder, SliderTick, SliderTick);
        if (QTest::currentTestFailed())
            return;
    }
    // Every part another colour.
    ColourTable colours = ColourTable::dark();
    int number = 0;
    for (int i = static_cast<int>(SliderGroove); i <= static_cast<int>(SliderTickAlternateDisabled); ++i) {
        colours.setColour(static_cast<ColourRole>(i), QColor(20 + 18 * number, 200 - 9 * number, 60 + 13 * number));
        ++number;
    }
    useColours(colours);
    drawnAs(draw(true), colours, SliderGroove, SliderFill, SliderHandle, SliderHandleBorder, SliderTick, SliderTickAlternate);
    drawnAs(draw(false), colours, SliderGrooveDisabled, SliderFillDisabled, SliderHandleDisabled, SliderHandleBorderDisabled,
            SliderTickDisabled, SliderTickAlternateDisabled);
}

void TestLook::menusAreWrittenInTheirOwnTextColours()
{
    // One text colour red at a time: only the items written in it hold red (D-037). The text is not smoothed: smoothing
    // gives white text reddish edges.
    QFont plainFont = QApplication::font();
    plainFont.setStyleStrategy(QFont::NoAntialias);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    const auto isRed = [](const QImage& image, const QRect& place) {
        for (int y = place.top(); y <= place.bottom(); ++y) {
            for (int x = place.left(); x <= place.right(); ++x) {
                if (image.pixelColor(x, y) == QColor(0xf0, 0x01, 0x01))
                    return true;
            }
        }
        return false;
    };
    using enum ColourRole;
    for (const ColourRole red : {MenuBarText, MenuBarTextDisabled, MenuText, MenuTextDisabled, SelectionText, Text, FieldText,
                                 ButtonText, TextDisabled}) {
        ColourTable colours = ColourTable::dark();
        for (const ColourRole other : {MenuBarTextDisabled, MenuTextDisabled})
            colours.setColour(other, colours.colour(TextDisabled));
        colours.setColour(red, QColor(0xf0, 0x01, 0x01));
        useColours(colours);
        // An item of the menu bar: idle, under the mouse, with its menu open, disabled.
        const std::pair<QStyle::State, ColourRole> items[] = {
            {QStyle::State_Enabled, MenuBarText},
            {QStyle::State_Enabled | QStyle::State_Selected, MenuBarText},
            {QStyle::State_Enabled | QStyle::State_Selected | QStyle::State_Sunken, SelectionText},
            {QStyle::State_None, MenuBarTextDisabled},
        };
        for (const auto& [state, writtenIn] : items) {
            QImage image(120, 30, QImage::Format_ARGB32);
            QStyleOptionMenuItem option;
            option.rect = image.rect();
            option.state = state;
            option.text = QStringLiteral("HHHHHH");
            QPainter painter(&image);
            painter.setFont(plainFont);
            qApp->style()->drawControl(QStyle::CE_MenuBarItem, &option, &painter);
            painter.end();
            QCOMPARE(isRed(image, image.rect()), writtenIn == red);
        }
        // The items of a menu: plain, with a submenu, ticked, disabled, and the chosen one.
        QMenu menu;
        menu.setFont(plainFont);
        QAction* plain = menu.addAction(QStringLiteral("HHHHHH"));
        QAction* deeper = menu.addMenu(QStringLiteral("HHHHHH"))->menuAction();
        QAction* ticked = menu.addAction(QStringLiteral("HHHHHH"));
        ticked->setCheckable(true);
        ticked->setChecked(true);
        QAction* disabled = menu.addAction(QStringLiteral("HHHHHH"));
        disabled->setEnabled(false);
        QAction* chosen = menu.addAction(QStringLiteral("HHHHHH"));
        menu.popup(QPoint(0, 0));
        QVERIFY(QTest::qWaitForWindowExposed(&menu));
        menu.setActiveAction(chosen);
        const QImage image = menu.grab().toImage();
        for (QAction* item : {plain, deeper, ticked})
            QVERIFY2(isRed(image, menu.actionGeometry(item)) == (red == MenuText),
                     qPrintable(chrono::colourRoleKey(red) + (item == plain ? QStringLiteral(", the plain item")
                                                              : item == deeper ? QStringLiteral(", the submenu")
                                                                               : QStringLiteral(", the ticked item"))));
        QCOMPARE(isRed(image, menu.actionGeometry(disabled)), red == MenuTextDisabled);
        QCOMPARE(isRed(image, menu.actionGeometry(chosen)), red == SelectionText);
        menu.hide();
    }
}

void TestLook::aHeaderIsWrittenInItsOwnTextColour()
{
    ColourTable colours = ColourTable::dark();
    const QColor headerText(0x01, 0xf0, 0x01);
    const QColor buttonText(0xf0, 0x01, 0x01);
    colours.setColour(ColourRole::HeaderText, headerText);
    colours.setColour(ColourRole::ButtonText, buttonText);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    // Smoothed text and arrows hold few pixels of the exact colour: those that are more green, or more red.
    const auto tinted = [](QWidget* widget, bool green) {
        const QImage image = widget->grab().toImage();
        int found = 0;
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                const QColor colour = image.pixelColor(x, y);
                found += (green ? colour.green() - qMax(colour.red(), colour.blue()) : colour.red() - qMax(colour.green(), colour.blue())) > 40 ? 1 : 0;
            }
        }
        return found;
    };
    // The label of a column, and on its own the arrow of the sorted column.
    for (const bool arrow : {false, true}) {
        QTreeWidget list;
        list.setHeaderLabels({arrow ? QString() : QStringLiteral("HHHHHH")});
        list.setSortingEnabled(arrow);
        list.resize(200, 100);
        list.show();
        QVERIFY(QTest::qWaitForWindowExposed(&list));
        QVERIFY2(tinted(list.header(), true) > 0, arrow ? "arrow" : "label");
        QCOMPARE(tinted(list.header(), false), 0);
    }
    QPushButton button(QStringLiteral("HHHHHH"));
    button.resize(120, 30);
    button.show();
    QVERIFY(QTest::qWaitForWindowExposed(&button));
    QVERIFY(tinted(&button, false) > 0);
    QCOMPARE(tinted(&button, true), 0);
}

void TestLook::theNewBackgroundsAndFlatPartsAreDrawnInTheirRoles()
{
    ColourTable colours = ColourTable::dark();
    const QHash<ColourRole, QColor> own{
        {ColourRole::FieldBackground, QColor(0x10, 0x20, 0x30)}, {ColourRole::ListRowBackground, QColor(0x11, 0x21, 0x31)},
        {ColourRole::GroupBackground, QColor(0x12, 0x22, 0x32)}, {ColourRole::MenuBarBackground, QColor(0x13, 0x23, 0x33)},
        {ColourRole::WindowSeparator, QColor(0x14, 0x24, 0x34)}, {ColourRole::SelectionBackground, QColor(0x15, 0x25, 0x35)},
        {ColourRole::FieldBorder, QColor(0x16, 0x26, 0x36)},     {ColourRole::ScrollbarGroove, QColor(0x17, 0x27, 0x37)},
        {ColourRole::SplitterGrip, QColor(0x18, 0x28, 0x38)},    {ColourRole::HeaderBorder, QColor(0x19, 0x29, 0x39)},
    };
    for (auto it = own.begin(); it != own.end(); ++it)
        colours.setColour(it.key(), it.value());
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    // A field in the field background, a list in the list row background.
    QLineEdit field;
    field.resize(120, 30);
    field.show();
    QVERIFY(QTest::qWaitForWindowExposed(&field));
    QCOMPARE(pixel(&field, QPoint(60, 15)), own.value(ColourRole::FieldBackground));
    QListWidget list;
    list.resize(200, 150);
    list.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    list.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    list.show();
    QVERIFY(QTest::qWaitForWindowExposed(&list));
    QCOMPARE(pixel(list.viewport(), QPoint(50, 50)), own.value(ColourRole::ListRowBackground));
    // The square where the two scroll bars meet.
    const QPoint corner(list.verticalScrollBar()->mapTo(&list, QPoint(list.verticalScrollBar()->width() / 2, 0)).x(),
                        list.horizontalScrollBar()->mapTo(&list, QPoint(0, list.horizontalScrollBar()->height() / 2)).y());
    QCOMPARE(pixel(&list, corner), own.value(ColourRole::ScrollbarGroove));
    // Inside a settings group's frame its own background.
    QGroupBox group(QStringLiteral("Group"));
    group.resize(200, 120);
    group.show();
    QVERIFY(QTest::qWaitForWindowExposed(&group));
    QCOMPARE(pixel(&group, QPoint(100, 80)), own.value(ColourRole::GroupBackground));
    // The menu bar flat, with its line at the bottom.
    QMainWindow window;
    window.menuBar()->addMenu(QStringLiteral("&File"));
    QToolBar* tools = window.addToolBar(QStringLiteral("Tools"));
    tools->addAction(QStringLiteral("One"));
    tools->addSeparator();
    tools->addAction(QStringLiteral("Two"));
    window.resize(400, 200);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QMenuBar* bar = window.menuBar();
    QCOMPARE(pixel(bar, QPoint(bar->width() - 4, bar->height() / 2)), own.value(ColourRole::MenuBarBackground));
    QCOMPARE(pixel(bar, QPoint(bar->width() - 4, bar->height() - 1)), own.value(ColourRole::WindowSeparator));
    // The toolbar separator: one line in the separator colour.
    QVERIFY(count(tools, own.value(ColourRole::WindowSeparator)) > 0);
    // The item under the mouse in a menu: flat in the selection colour.
    QMenu menu;
    QAction* first = menu.addAction(QStringLiteral("First item"));
    menu.addAction(QStringLiteral("Second item"));
    menu.popup(QPoint(0, 0));
    QVERIFY(QTest::qWaitForWindowExposed(&menu));
    menu.setActiveAction(first);
    const QRect item = menu.actionGeometry(first);
    QCOMPARE(pixel(&menu, QPoint(item.left() + 3, item.center().y())), own.value(ColourRole::SelectionBackground));
    menu.hide();
    // The progress bar: its frame, the done part from the left, the empty part.
    QProgressBar progress;
    progress.setRange(0, 100);
    progress.setValue(60);
    progress.setTextVisible(false);
    progress.resize(200, 24);
    progress.show();
    QVERIFY(QTest::qWaitForWindowExposed(&progress));
    QCOMPARE(pixel(&progress, QPoint(0, 12)), own.value(ColourRole::FieldBorder));
    QCOMPARE(pixel(&progress, QPoint(20, 12)), own.value(ColourRole::SelectionBackground));
    QCOMPARE(pixel(&progress, QPoint(180, 12)), own.value(ColourRole::FieldBackground));
    // The size grip's dots.
    QSizeGrip grip(&window);
    grip.resize(16, 16);
    QVERIFY(count(&grip, own.value(ColourRole::SplitterGrip)) > 0);
    // A table's grid lines in the header border colour.
    QCOMPARE(QColor::fromRgba(static_cast<QRgb>(QApplication::style()->styleHint(QStyle::SH_Table_GridLineColor))),
             own.value(ColourRole::HeaderBorder));
}

void TestLook::aBusyProgressBarIsDrawnInItsRolesAndMoves()
{
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    for (ColourTable colours : {ColourTable::light(), ColourTable::dark(), ColourTable::highContrastLight(), ColourTable::highContrastDark()}) {
        const QColor border(0x21, 0x31, 0x41);
        colours.setColour(ColourRole::FieldBorder, border);
        useColours(colours);
        const QColor full = colours.colour(ColourRole::SelectionBackground);
        QProgressBar bar;
        bar.setRange(0, 0);
        bar.setTextVisible(false);
        bar.resize(200, 24);
        bar.show();
        QVERIFY(QTest::qWaitForWindowExposed(&bar));
        const QImage image = bar.grab().toImage();
        const QRect inside = image.rect().adjusted(1, 1, -1, -1);
        QCOMPARE(image.pixelColor(0, 12), border);
        // Full from end to end, with stripes in a second colour that stands out, more in high contrast.
        QHash<QRgb, int> found;
        for (int y = inside.top(); y <= inside.bottom(); ++y) {
            for (int x = inside.left(); x <= inside.right(); ++x)
                ++found[image.pixel(x, y)];
        }
        QVERIFY(found.value(full.rgb()) > inside.width() * inside.height() / 3);
        found.remove(full.rgb());
        const auto most = std::max_element(found.cbegin(), found.cend());
        QVERIFY(most != found.cend() && *most > inside.width() * inside.height() / 5);
        const double difference = chrono::contrast(QColor(most.key()), full);
        QVERIFY2(difference >= (colours.isHighContrast() ? 3 : 1.2), qPrintable(QString::number(difference)));
        // Each row has several, and the row above has them further to the right.
        const auto stripes = [&](const QImage& picture, int y) {
            QList<int> starts;
            for (int x = inside.left() + 1; x <= inside.right(); ++x) {
                if (picture.pixelColor(x, y) == QColor(most.key()) && picture.pixelColor(x - 1, y) != QColor(most.key()))
                    starts.append(x);
            }
            return starts;
        };
        QVERIFY(stripes(image, 12).size() >= 8);
        // They move.
        QTRY_VERIFY(bar.grab().toImage() != image);
        // Given an end, it shows its done part again, without stripes.
        bar.setRange(0, 100);
        bar.setValue(50);
        const QImage half = bar.grab().toImage();
        for (int y = inside.top(); y <= inside.bottom(); ++y) {
            for (int x = inside.left(); x <= inside.right(); ++x)
                QCOMPARE(half.pixelColor(x, y), x < inside.left() + inside.width() / 2 ? full : colours.colour(ColourRole::FieldBackground));
        }
        QCOMPARE(stripes(half, 12).size(), 0);
        // Hidden, nothing moves any more.
        bar.setRange(0, 0);
        QTRY_VERIFY(chrono::busyStep(&bar) > 1);
        bar.hide();
        QTest::qWait(50);
        const int last = chrono::busyStep(&bar);
        QTest::qWait(100);
        QCOMPARE(chrono::busyStep(&bar), last);
    }
}

void TestLook::aDisabledButtonOrDropdownHasTheDisabledBorder()
{
    ColourTable colours = ColourTable::dark();
    const QColor normal(0x31, 0x41, 0x51);
    const QColor disabled(0x32, 0x42, 0x52);
    const QColor field(0x33, 0x43, 0x53);
    colours.setColour(ColourRole::ButtonBorder, normal);
    colours.setColour(ColourRole::DisabledBorder, disabled);
    colours.setColour(ColourRole::FieldBorder, field);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    auto* button = new QPushButton(QStringLiteral("Button"));
    auto* dropdown = new QComboBox;
    dropdown->addItem(QStringLiteral("One"));
    auto* editable = new QComboBox;
    editable->setEditable(true);
    auto* line = new QLineEdit;
    for (QWidget* widget : {static_cast<QWidget*>(button), static_cast<QWidget*>(dropdown), static_cast<QWidget*>(editable),
                            static_cast<QWidget*>(line)})
        column->addWidget(widget);
    // No focus outline: the border shows its own colour.
    button->setFocusPolicy(Qt::NoFocus);
    dropdown->setFocusPolicy(Qt::NoFocus);
    window.resize(200, 160);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    // The colour of the border at the middle of the bottom edge.
    const auto border = [](QWidget* widget) {
        const QImage image = widget->grab().toImage();
        const qreal ratio = image.devicePixelRatio();
        return image.pixelColor(int(widget->width() / 2 * ratio), int(widget->height() * ratio) - 1);
    };
    QCOMPARE(border(button), normal);
    QCOMPARE(border(dropdown), normal);
    window.setEnabled(false);
    QCOMPARE(border(button), disabled);
    QCOMPARE(border(dropdown), disabled);
    QCOMPARE(border(editable), disabled);
    // A disabled field keeps the field border.
    QCOMPARE(border(line), field);
}

void TestLook::aNumberBoxAndAnEditableDropdownAreWhollyInTheFieldBackground()
{
    ColourTable colours = ColourTable::dark();
    const QColor field(0x10, 0x20, 0x90);
    const QColor list(0x90, 0x20, 0x10);
    colours.setColour(ColourRole::FieldBackground, field);
    colours.setColour(ColourRole::ListRowBackground, list);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    // The list comes first, so it has the focus and no box shows a cursor or a selection.
    auto* rows = new QListWidget;
    auto* whole = new QSpinBox;
    auto* part = new QDoubleSpinBox;
    auto* editable = new QComboBox;
    editable->setEditable(true);
    for (QWidget* widget : {static_cast<QWidget*>(rows), static_cast<QWidget*>(whole), static_cast<QWidget*>(part),
                            static_cast<QWidget*>(editable)})
        column->addWidget(widget);
    window.resize(240, 300);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto arrowOf = [](QWidget* widget) {
        if (qobject_cast<QComboBox*>(widget) != nullptr) {
            QStyleOptionComboBox option;
            option.initFrom(widget);
            option.editable = true;
            return widget->style()->subControlRect(QStyle::CC_ComboBox, &option, QStyle::SC_ComboBoxArrow, widget);
        }
        QStyleOptionSpinBox option;
        option.initFrom(widget);
        option.frame = true;
        option.buttonSymbols = QAbstractSpinBox::UpDownArrows;
        option.subControls = QStyle::SC_All;
        return widget->style()->subControlRect(QStyle::CC_SpinBox, &option, QStyle::SC_SpinBoxUp, widget);
    };
    QStringList wrong;
    for (const bool isEnabled : {true, false}) {
        window.setEnabled(isEnabled);
        for (QWidget* box : {static_cast<QWidget*>(whole), static_cast<QWidget*>(part), static_cast<QWidget*>(editable)}) {
            // The end of the text part, past the short text; the corner beside the arrow; the edge before the text.
            const QRect text = box->findChild<QLineEdit*>()->geometry();
            const QRect arrow = arrowOf(box);
            QVERIFY(!arrow.isEmpty());
            const std::pair<const char*, QPoint> places[] = {{"text", QPoint(text.right() - 3, text.center().y())},
                                                             {"arrow", arrow.topLeft() + QPoint(2, 3)},
                                                             {"edge", QPoint(2, box->height() / 2)}};
            for (const auto& [name, place] : places) {
                const QColor seen = pixel(box, place);
                if (seen != field)
                    wrong.append(QStringLiteral("%1 %2 %3 %4").arg(QLatin1String(box->metaObject()->className()),
                                                                 isEnabled ? QStringLiteral("enabled") : QStringLiteral("disabled"),
                                                                 QLatin1String(name), seen.name()));
            }
        }
        QCOMPARE(pixel(rows->viewport(), rows->viewport()->rect().center()), list);
        if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty())
            QVERIFY(window.grab().save(folder + (isEnabled ? QStringLiteral("/fields.png") : QStringLiteral("/fields-disabled.png"))));
    }
    QVERIFY2(wrong.isEmpty(), qPrintable(wrong.join(QStringLiteral(", "))));
}

void TestLook::aTextBoxOfSeveralLinesIsInTheFieldBackground()
{
    const auto coloursWith = [](const QColor& field, const QColor& list) {
        ColourTable colours = ColourTable::dark();
        colours.setColour(ColourRole::FieldBackground, field);
        colours.setColour(ColourRole::ListRowBackground, list);
        return colours;
    };
    const QColor field(0x10, 0x20, 0x90);
    const QColor list(0x90, 0x20, 0x10);
    const QColor ownField(0x10, 0x80, 0x70);
    const QColor ownList(0x80, 0x10, 0x70);
    useColours(coloursWith(field, list));
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    QStringList wrong;
    for (const bool hasOwnColours : {false, true}) {
        QWidget window;
        auto* column = new QVBoxLayout(&window);
        const QList<QAbstractScrollArea*> texts{new QTextEdit, new QPlainTextEdit, new QTextBrowser};
        const QList<QAbstractScrollArea*> lists{new QListWidget, new QTreeWidget, new QTableWidget};
        for (QAbstractScrollArea* area : texts + lists)
            column->addWidget(area);
        window.resize(300, 480);
        if (hasOwnColours)
            chrono::giveOwnColours(&window, coloursWith(ownField, ownList));
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        for (const bool isEnabled : {true, false}) {
            window.setEnabled(isEnabled);
            for (QAbstractScrollArea* area : texts + lists) {
                const QColor wanted = texts.contains(area) ? (hasOwnColours ? ownField : field) : (hasOwnColours ? ownList : list);
                const QColor seen = pixel(area->viewport(), area->viewport()->rect().center());
                if (seen != wanted)
                    wrong.append(QStringLiteral("%1 %2%3 %4").arg(QLatin1String(area->metaObject()->className()),
                                                                 isEnabled ? QStringLiteral("enabled") : QStringLiteral("disabled"),
                                                                 hasOwnColours ? QStringLiteral(" own colours") : QString(), seen.name()));
            }
        }
        window.setEnabled(true);
        if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty() && !hasOwnColours)
            QVERIFY(window.grab().save(folder + QStringLiteral("/text-boxes.png")));
    }
    QVERIFY2(wrong.isEmpty(), qPrintable(wrong.join(QStringLiteral(", "))));
}

void TestLook::aTextBoxOfSeveralLinesHasTheBorderOfAField()
{
    ColourTable colours = ColourTable::dark();
    const QColor field(0x10, 0x20, 0x90);
    const QColor list(0x90, 0x20, 0x10);
    const QColor focus(0xe0, 0xd0, 0x10);
    colours.setColour(ColourRole::GroupBorder, QColor(0x10, 0x90, 0x20));
    colours.setColour(ColourRole::FieldBorder, field);
    colours.setColour(ColourRole::ListBorder, list);
    colours.setColour(ColourRole::FocusRing, focus);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    auto* rows = new QListWidget;
    const QList<QWidget*> fields{new QLineEdit, new QTextEdit, new QPlainTextEdit, new QTextBrowser};
    column->addWidget(rows);
    for (QWidget* widget : fields)
        column->addWidget(widget);
    window.resize(300, 480);
    window.show();
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    // What is on the screen: a border that is not painted again when the focus comes or goes shows here.
    QStringList wrong;
    const auto check = [&](QWidget* widget, const QColor& wanted, const char* state) {
        QTest::qWait(30);
        const QImage screen = window.screen()->grabWindow(window.winId()).toImage();
        const QColor seen = screen.pixelColor(widget->mapTo(&window, QPoint(0, widget->height() / 2)) * screen.devicePixelRatio());
        if (seen != wanted)
            wrong.append(QStringLiteral("%1 %2 %3").arg(QLatin1String(widget->metaObject()->className()), QLatin1String(state), seen.name()));
    };
    rows->setFocus();
    check(rows, list, "list");
    for (QWidget* widget : fields)
        check(widget, field, "enabled");
    for (QWidget* widget : fields) {
        widget->setFocus();
        check(widget, focus, "with the focus");
        rows->setFocus();
        check(widget, field, "after the focus");
    }
    window.setEnabled(false);
    for (QWidget* widget : fields)
        check(widget, field, "disabled");
    QVERIFY2(wrong.isEmpty(), qPrintable(wrong.join(QStringLiteral(", "))));
}

void TestLook::aButtonHasColoursPerState()
{
    using enum ColourRole;
    ColourTable colours = ColourTable::dark();
    const QColor red(0xf0, 0x01, 0x01);
    // The gradients: each state from one plain colour to another, the disabled text red.
    colours.setColour(ButtonTop, QColor(0, 0, 0x20));
    colours.setColour(ButtonBottom, QColor(0, 0, 0xe0));
    colours.setColour(ButtonPressed, QColor(0, 0x20, 0));
    colours.setColour(ButtonPressedBottom, QColor(0, 0xe0, 0));
    colours.setColour(ButtonDisabledTop, QColor(0x20, 0x20, 0));
    colours.setColour(ButtonDisabledBottom, QColor(0xe0, 0xe0, 0));
    colours.setColour(ButtonTextDisabled, red);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    QFont plain = QApplication::font();
    plain.setStyleStrategy(QFont::NoAntialias);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    auto* push = new QPushButton(QStringLiteral("HHH"));
    push->setCheckable(true);
    auto* tool = new QToolButton;
    tool->setText(QStringLiteral("HHH"));
    tool->setCheckable(true);
    auto* dropdown = new QComboBox;
    dropdown->addItem(QStringLiteral("HHH"));
    auto* tick = new QCheckBox(QStringLiteral("HHH"));
    auto* field = new QLineEdit(QStringLiteral("HHH"));
    for (QWidget* widget : {static_cast<QWidget*>(push), static_cast<QWidget*>(tool), static_cast<QWidget*>(dropdown),
                            static_cast<QWidget*>(tick), static_cast<QWidget*>(field)}) {
        widget->setFont(plain);
        widget->setFocusPolicy(Qt::NoFocus);
        column->addWidget(widget);
    }
    window.resize(240, 240);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    // Which gradient a button shows near its left edge, beside its text: dark at the top, bright at the bottom.
    enum Gradient { Plain, Pressed, Disabled, Other };
    const auto gradient = [](QWidget* widget) {
        const QColor top = pixel(widget, QPoint(5, 4));
        const QColor bottom = pixel(widget, QPoint(5, widget->height() - 5));
        if (top.blue() < bottom.blue() && bottom.red() == 0 && bottom.green() == 0)
            return Plain;
        if (top.green() < bottom.green() && bottom.red() == 0 && bottom.blue() == 0)
            return Pressed;
        if (top.green() < bottom.green() && bottom.red() == bottom.green() && bottom.blue() == 0)
            return Disabled;
        return Other;
    };
    for (QAbstractButton* button : {static_cast<QAbstractButton*>(push), static_cast<QAbstractButton*>(tool)}) {
        QCOMPARE(gradient(button), Plain);
        button->setDown(true);
        QCOMPARE(gradient(button), Pressed);
        button->setDown(false);
        button->setChecked(true);
        QCOMPARE(gradient(button), Pressed);
        button->setEnabled(false);
        QCOMPARE(gradient(button), Pressed);
        QVERIFY(count(button, red) > 0);
        button->setChecked(false);
        QCOMPARE(gradient(button), Disabled);
        QVERIFY(count(button, red) > 0);
        button->setEnabled(true);
        QCOMPARE(count(button, red), 0);
    }
    QCOMPARE(gradient(dropdown), Plain);
    QCOMPARE(count(dropdown, red), 0);
    dropdown->setEnabled(false);
    QCOMPARE(gradient(dropdown), Disabled);
    QVERIFY(count(dropdown, red) > 0);
    // Any other disabled text stays in Disabled text.
    for (QWidget* widget : {static_cast<QWidget*>(tick), static_cast<QWidget*>(field)}) {
        widget->setEnabled(false);
        QCOMPARE(count(widget, red), 0);
    }
}

namespace {

class OneGroupSection : public CSettingsSection
{
public:
    OneGroupSection() { addGroup(QStringLiteral("HHH")); }
    QString title() const override { return QStringLiteral("Section"); }
    bool hasChanges() const override { return false; }
    void save() override {}
    void revert() override {}
    void restoreDefaults() override {}
};

} // namespace

void TestLook::aGroupTitleIsWrittenInItsOwnColour()
{
    ColourTable colours = ColourTable::dark();
    const QColor red(0xf0, 0x01, 0x01);
    const QColor green(0x01, 0xf0, 0x01);
    colours.setColour(ColourRole::GroupTitle, red);
    colours.setColour(ColourRole::TextDisabled, green);
    useColours(colours);
    const auto restore = qScopeGuard([] { useColours(ColourTable::light()); });
    QFont plain = QApplication::font();
    plain.setStyleStrategy(QFont::NoAntialias);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    auto* box = new QGroupBox(QStringLiteral("HHH"));
    auto* ticked = new QGroupBox(QStringLiteral("HHH"));
    ticked->setCheckable(true);
    auto* section = new OneGroupSection;
    for (QWidget* widget : {static_cast<QWidget*>(box), static_cast<QWidget*>(ticked), static_cast<QWidget*>(section)}) {
        widget->setMinimumSize(200, 60);
        column->addWidget(widget);
    }
    box->setFont(plain);
    ticked->setFont(plain);
    section->groupHeading(0)->setFont(plain);
    // Text inside a group keeps its own colour.
    auto* inside = new QLabel(QStringLiteral("HHH"), box);
    inside->setFont(plain);
    inside->move(10, 30);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    for (QWidget* title : {static_cast<QWidget*>(box), static_cast<QWidget*>(ticked), static_cast<QWidget*>(section->groupHeading(0))}) {
        QVERIFY(count(title, red) > 0);
        title->setEnabled(false);
        QCOMPARE(count(title, red), 0);
        QVERIFY(count(title, green) > 0);
        title->setEnabled(true);
    }
    QCOMPARE(count(inside, red), 0);
    // It follows a change of the theme at once.
    colours.setColour(ColourRole::GroupTitle, QColor(0x01, 0x01, 0xf0));
    useColours(colours);
    for (QWidget* title : {static_cast<QWidget*>(box), static_cast<QWidget*>(section->groupHeading(0))})
        QVERIFY(count(title, QColor(0x01, 0x01, 0xf0)) > 0);
}

QTEST_MAIN(TestLook)

#include "test_look.moc"
