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
#include "colour_code_field.h"
#include "colour_field.h"
#include "colour_grid.h"
#include "colour_picker.h"
#include "colour_preview.h"
#include "custom_colours.h"
#include "element_roles.h"
#include "follow_picker.h"
#include "hsv_table_file.h"
#include "theme_file_dialog.h"
#include "sample_tree.h"
#include "code_name_tip.h"
#include "editor_general.h"
#include "editor_general_section.h"
#include "last_themes.h"
#include "qt_arguments.h"
#include "qt_platform.h"
#include "sample_main_window.h"
#include "sample_menus.h"
#include "chrono/import_export/c_import_export.h"
#include "chrono/import_export/c_parts_dialog.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/icon_button/c_icon_button.h"
#include "chrono/sections_window/c_window_look.h"
#include "sample_message.h"
#include "sample_about.h"
#include "sample_settings_window.h"
#include "window_layout.h"

#include "chrono/look/library_look.h"
#include "chrono/about_box/c_about_box.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"
#include "ui_themes_of_4.0.71.h"
#include "chrono/dialog/c_dialog_box.h"
#include "chrono/preview_panel/c_preview_panel.h"
#include "chrono/sections_window/c_search_field.h"
#include "chrono/sections_window/c_settings_window.h"
#include "chrono/sections_window/pages/c_general_section.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"
#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include <QApplication>
#include <QPlainTextEdit>
#include <QProgressBar>

#include <algorithm>
#include <functional>
#include <QButtonGroup>
#include <QCheckBox>
#include <QGroupBox>
#include <QClipboard>
#include <QDialogButtonBox>
#include <QColorDialog>
#include <QMimeData>
#include <QSpinBox>
#include <QComboBox>
#include <QFileIconProvider>
#include <QFileDialog>
#include <QGridLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QMenuBar>
#include <QHelpEvent>
#include <QScrollArea>
#include <QCursor>
#include <QTableWidget>
#include <QWindow>
#include <QToolButton>
#include <QTabBar>
#include <QTabWidget>
#include <QPointer>
#include <QTimer>
#include <QDir>
#include <QFile>
#include <QPainter>
#include <QScreen>
#include <QImage>
#include <QRadioButton>
#include <QMenu>
#include <QMenuBar>
#include <QStandardItemModel>
#include <QStatusBar>
#include <QPushButton>
#include <QVBoxLayout>
#include <QScrollBar>
#include <QStyleOptionSlider>
#include <QToolTip>
#include <QTreeView>
#include <QTreeWidget>
#include <QToolBar>
#include <QSettings>
#include <QStyleFactory>
#include <QTemporaryDir>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_ui_theme_editor.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.94: A name is typed into the window in use; the rights of folders are not tried on Windows
// v7.0.92: The title says what is loaded (D-083)
// v7.0.90: The line below the sections says only what is true there (D-082)
// v7.0.89: The theme of an application (D-082)
// v7.0.85: The window is called Preferences (D-079)
// v7.0.84: The custom colours are kept (D-078)
// v7.0.83: Files with clear names and places (D-076)
// v5.1.79: The library's own modal (D-073)
// v5.1.77: Load built-in theme (D-072)
// v5.1.75: The boxes are a CDialogBox; the editor's boxes and its About window open on the editor (D-070)
// v5.0.73: The new sections; the divider and the pages of a program in the sample Settings window
// v5.0.72: The numbers of a built-in theme are those of its file; named links are those of 4.0.71 (D-066)
// v4.0.71: The seven shades, and files with Prominent (D-064)
// v4.0.70: The number boxes of the sample Settings window are in the field background (D-063)
// v4.0.69: The eight shades, and files from before them (D-062)
// v4.0.68: The sample main window keeps its width (D-060)
// v4.0.67: Success, the five colour buttons, and the sample Settings window that keeps its width (D-059)
// v4.0.66: The last dark and the last light theme (D-058)
// v4.0.65: The button About box, and the colour of the row names (D-057)
// v4.0.64: Play in place of Star (D-056)
// v4.0.63: The icons follow the background they stand on (D-055)
// v4.0.62: The Icon buttons (D-054)
// v4.0.61: The sample menus stay open, close as asked, and show one complete list (D-053)
// v4.0.59: The first width of the editor is 825 (D-051)
// v4.0.58: "Sample text" before the colours, and the tick box level with the name at four scales (D-051)
// v4.0.57: The rows on two lines, their widths, and no setting for "follows …" (D-050)
// v4.0.56: The buttons Main window and Settings window above the section (D-049)
// v4.0.55: Help > About... and F1 (D-048); the line Color space above the file name (D-046)
// v4.0.54: The menu bar, Save and Save as, the question at Open, the remembered windows (D-047)
// v4.0.53: The numbers entered in HSV, the switch, and the choice at Load and Save (D-046)
// v4.0.52: The dropdowns with the base colour a colour follows (D-045)
// v4.0.51: The groups Shades and Gradients, and what the rows follow (D-044)
// v3.1.50: Themes saved as .json, the file dialogs, a refused file (D-043)
// v3.1.49: The boxes and rows of every section (D-039), names without punctuation (D-040), the group title, the About window
// v3.1.48: The rows of the main menu and of menus, the click finder, and disabled menus that open nothing (D-037)
// v3.1.47: The ten rows of a slider, and the click finder (D-036)
// v3.1.46: The rows of a tick box and a radio button per state, and the click finder (D-035)
// v3.1.45: The List header rows, the header text and the toggle that is on or off; flat grey rows (D-034)
// v3.1.44: The text of fields and of lists are two rows; the click finder gives each its own (D-033)
// v3.1.43: Base colour patches in one column; the file name in the title; Show code names and Show "follows …"; the
//          code-name tooltip a click copies; no horizontal scroll bar at 960 px (D-032)
// v3.1.42: A click on a table row selects the row and shows all its colours (D-031)
// v3.1.41: The editor's own colour picker: the old picker tests answer it; its parts, the new and old preview, #rrggbbaa
// v3.1.40: The fixed sample tree: five selected rows, one always blue, nothing changes, a gap below the rows
// v3.1.39: One click on a row, a tab or a menu bar item shows all its colours (D-028)
// v3.1.38: The disabled border of a disabled button or dropdown; the sample message boxes do not block
// v3.1.36: A progress bar click gives all its colours, its part framed; every element has a name in the title
// v3.1.35: The view of a clicked item; Reset Defaults; Undo and Redo; Ctrl+A and Ctrl+Shift+A; the new parts' roles;
//          the group background's follows text; a group row's indent
// v3.1.34: The whole row turns blue in the first paint after a click, its indent included; the focused row
//          stays blue through repaints, mouse moves and focus changes, and has no focus frame; a cell's own focus
//          flag decides nothing in row mode
// v3.1.33: A click on any cell makes the whole row blue; in row mode every cell has the state of its row, in cell
//          mode each cell its own
// v3.1.32: The menu is exactly the menu background; the toolbar and the tabs are flat in their own colours;
//          the buttons have no background role, and an older file with one still loads; a disabled icon is
//          its shape in the disabled text colour; a row is a row, focused or under the mouse
// v3.1.31: A found row is framed, blue when ticked and grey when not, at the same height
//          A selected row is grey and the focused row blue
// v3.1.30: The message buttons: the five of the Dialogs menu, in its order, each opening its kind
// v3.1.29: Discard... in the Dialogs menu; the base boxes in their new order; the unsaved question is discard
// v3.1.28: The Dialogs menu; each icon in its Messages colour; a click on it opens Messages
// v3.1.27: A sunken frame in the frame colours; a click on it opens Frames
// v3.1.26: Base colours in four groups; a tick box per role row; a click opens a role section, also from the base
//          colours; a row is ticked before its colour is picked
// v3.1.25: The 3-dot menu in both sample windows
// v3.1.24: The editor's own settings are kept for the next start
// v3.1.23: A click on the selected row opens Selection and focus
// v3.1.22: The four buttons in the top row
// v3.1.21: The picker shows each colour at once; Cancel puts it back
// v3.1.20: The buttons above the section; the cogwheel opens the editor's Settings
// v3.1.19: A click on a sample row keeps the selection
// v3.1.18: The Foreground and Background columns; the code names in the captions
// v3.1.17: A text and its background on one row; the preview of a text
// v3.1.16: A click on a role's patch chooses its colour
// v3.1.15: The (i), the menu and the handle bar in step; the handle bar right of the list; a Settings page widens; the
//          editor's window buttons; closing the editor; the question about changes not saved
// v3.1.14: Click to find, the first layout and the kept places
// v3.1.13: Initial release

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::ColourTable;

namespace {

// A colour no theme has; a role shows when giving it this colour changes what is on screen.
const QColor probe(0xff, 0x00, 0xc8);

// What the screens of the samples look like: the main window, every section of the Preferences window, a menu, a
// tooltip, and a button, a scroll bar and the selected row of the list under the mouse.
QList<QImage> screens(SampleMainWindow& mainWindow, SampleSettingsWindow& settingsWindow)
{
    QCoreApplication::sendPostedEvents();
    QList<QImage> images{mainWindow.grab().toImage()};
    for (int section = 0; section < settingsWindow.sectionCount(); ++section) {
        settingsWindow.setCurrentSection(section);
        // A page with the preview panel widens the window, and its wrapped text takes its height a round later.
        for (int round = 0; round < 5; ++round) {
            QCoreApplication::sendPostedEvents();
            QCoreApplication::processEvents();
        }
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
    auto* tree = mainWindow.findChild<QTreeWidget*>();
    if (!tree->selectedItems().isEmpty()) {
        QTest::mouseMove(tree->viewport(), tree->visualItemRect(tree->selectedItems().constFirst()).center());
        QCoreApplication::processEvents();
        images << tree->grab().toImage();
    }
    // The mouse leaves for the status bar, so the next look starts as this one did.
    QTest::mouseMove(mainWindow.statusBar(), QPoint(2, 2));
    QCoreApplication::processEvents();
    return images;
}

// A row stands on two lines (D-050, D-051): its tick box and name, and below them its preview and a place per colour.
QWidget* lineOf(const QWidget* name)
{
    return name->parentWidget();
}

// The places of the colours of the row of `name`, from left to right.
QList<QWidget*> placesBeside(const QWidget* name)
{
    auto* grid = qobject_cast<QGridLayout*>(lineOf(name)->parentWidget()->layout());
    int row = 0, column = 0, rows = 0, columns = 0;
    grid->getItemPosition(grid->indexOf(lineOf(name)), &row, &column, &rows, &columns);
    QList<QWidget*> places;
    for (int one = 0; one < grid->columnCount(); ++one) {
        const QLayoutItem* item = grid->itemAtPosition(row + 1, one);
        if (item != nullptr && item->widget() != nullptr && item->widget()->objectName() == QLatin1String("colourPlace"))
            places.append(item->widget());
    }
    return places;
}

// "Sample text" of the row of `name`; null for a row without one.
QWidget* previewBeside(const QWidget* name)
{
    auto* grid = qobject_cast<QGridLayout*>(lineOf(name)->parentWidget()->layout());
    int row = 0, column = 0, rows = 0, columns = 0;
    grid->getItemPosition(grid->indexOf(lineOf(name)), &row, &column, &rows, &columns);
    const QLayoutItem* item = grid->itemAtPosition(row + 1, 1);
    QWidget* found = item == nullptr ? nullptr : item->widget();
    return found != nullptr && found->objectName() == QLatin1String("textPreview") ? found : nullptr;
}

// The dropdowns of the row a role is on, shown or not.
QList<FollowPicker*> pickersBeside(const QWidget* name)
{
    QList<FollowPicker*> pickers;
    for (const QWidget* place : placesBeside(name))
        pickers.append(place->findChild<FollowPicker*>());
    return pickers;
}

// The theme of 4.0.71 in the editor: for a test that names a link or which rows are ticked (D-066).
void open4071(ColourEditorWindow& editor, bool dark)
{
    QString problem;
    if (!editor.load(pathOf4071(dark), &problem))
        qFatal("%s", qPrintable(problem));
}

// What a row follows: the choice of every dropdown.
QString followsText(const QWidget* name)
{
    QStringList names;
    for (const FollowPicker* picker : pickersBeside(name))
        names.append(picker->currentText());
    return names.join(QStringLiteral(", "));
}

// The place a patch stands in.
QWidget* placeHolding(QWidget* patch)
{
    QWidget* place = patch;
    while (place != nullptr && place->objectName() != QLatin1String("colourPlace"))
        place = place->parentWidget();
    return place;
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
    void onWaylandTheEditorRunsThroughXwayland();
    void aClickShowsTheColoursOfTheElement();
    void aClickedButtonStillOpensItsMessageBox();
    void aClickOnARolesPatchChoosesItsColour();
    void aTextAndItsBackgroundShareOneRow();
    void aTextShowsAPreviewOnItsBackground();
    void thePatchesStandUnderForegroundAndBackground();
    void aCaptionShowsTheRolesCodeNames();
    void aClickOnASampleRowKeepsTheSelection();
    void aClickOnATableRowSelectsTheRowAndShowsAllItsColours();
    void theEditorsOwnIconsFollowItsOwnColours();
    void theCogwheelOpensTheEditorsSettings();
    void thePickerShowsEachColourAtOnceAndCancelPutsItBack();
    void theEditorsOwnSettingsAreKeptForTheNextStart();
    void theWindowsOpenInTheFirstLayoutAndKeepTheirPlaces();
    void theDetailsButtonTheMenuAndTheHandleBarAreOneSwitch();
    void theHandleBarStandsRightOfTheListInBothWindows();
    void theSampleSettingsWindowKeepsItsWidth();
    void theSampleSettingsWindowHasThePagesOfAProgram();
    void aClickOnTheDividerShowsTheWindowSeparator();
    void theSampleMainWindowKeepsItsWidth_data();
    void theSampleMainWindowKeepsItsWidth();
    void theColourButtonsShowTheMessageColours();
    void theNumberBoxesOfTheSampleWindowAreInTheFieldBackground();
    void aThemeFileWithoutSuccessGetsTheGreen();
    void aThemeFileWithTheOlderShadesKeepsItsLook_data();
    void aThemeFileWithTheOlderShadesKeepsItsLook();
    void theViewMenuBringsBackTheSampleWindows();
    void closingTheEditorClosesTheProgram();
    void changesNotSavedAreAskedAboutOnClosing();
    void theBaseColoursStandInSevenGroups();
    void aRowsTickBoxChoosesItsOwnColoursOrItsBase();
    void aSunkenFrameHasTheFrameColoursAndOpensFrames();
    void theDialogsShowTheirIconsInTheMessagesColours();
    void aFoundRowIsFramedAtTheSameHeight();
    void aSelectedRowIsGreyAndTheFocusedRowBlue();
    void aMenuIsExactlyTheMenuBackground();
    void theToolbarAndTheTabsAreFlatInTheirOwnColours();
    void theButtonsHaveNoBackgroundOfTheirOwn();
    void aDisabledIconIsItsShapeInTheDisabledTextColour();
    void aRowIsARowFocusedOrUnderTheMouse();
    void aClickOnAnyCellMakesTheWholeRowBlue();
    void theFocusedRowStaysBlueWhateverHappens();
    void theFocusedRowHasNoFocusFrame();
    void inRowModeEveryCellHasTheStateOfItsRow();
    void inCellModeEachCellHasItsOwnState();
    void theListHeaderHasThreeRows();
    void theHeaderToggleIsOnOrOff();
    void aTickBoxAndARadioButtonHaveARowPerState();
    void aClickOnATickBoxFramesTheStateAfterIt();
    void aSliderHasEightRows();
    void aClickOnASliderShowsTheColoursOfItsState();
    void theMainMenuAndMenusHaveFourRows();
    void menusAndDropdownListsShowTheirTextColours();
    void whatIsOpenInASampleWindowStaysOpenForTheEditor();
    void anOpenSampleMenuClosesInTheSampleWindow();
    void theIconButtonsOfTheSampleWindows();
    void anOlderHsvTableKeepsTheIconButton();
    void aSampleMenuClosesOnlyForAnItemThatDoesSomething();
    void anOpenSampleMenuMovesAndMinimisesWithItsWindow();
    void everyPartOfAMenuShowsTheSameCompleteList();
    void aDisabledMenuBarItemOrDropdownOpensNothing();
    void aClickShowsOneViewOfEveryRowTheItemUses();
    void theSampleIconsSwitchWithTheirBackground();
    void resetDefaultsPutsBackTheLoadedOrBuiltInTheme();
    void undoAndRedoStepThroughTheChanges();
    void ctrlATicksAndCtrlShiftAUnticksTheRowsShown();
    void theNewPartsAnswerTheirOwnRoles();
    void theGroupBackgroundSaysItFollowsTheWindowBackground();
    void aGroupRowsIndentIsInTheGroupRowBackground();
    void everyElementOfTheSampleWindowsHasAName();
    void aDisabledButtonOrDropdownFindsTheDisabledBorder();
    void aClickOnAGroupTitleShowsItsColour();
    void everySectionHasItsBoxesAndRows();
    void aFoundRowInABoxComesIntoView();
    void noNameHoldsPunctuation();
    void theNewRowsSayWhatTheyFollow();
    void theThemeChoiceIsNamedTheme();
    void theAboutWindowIsASampleToo();
    void aGroupRowATabAndAMenuBarItemShowAllTheirColours();
    void theSampleMessageBoxesDoNotBlockAndStayOpen();
    void theColourPickerHasEveryPartAndAFixedSize();
    void theColourGridsPickMoveAndTakeDrops();
    void theColourFieldAndTheValueStripSetTheColour();
    void theNumberFieldsStayInStep();
    void thePreviewShowsTheNewColourAboveTheOld();
    void theHtmlFieldTakesTheThemeFilesCodes();
    void addToCustomColorsFillsTheCellsInTurn();
    void theCustomColoursAreKept();
    void pickScreenColorEndsWithEscAndPutsTheColourBack();
    void escClosesThePickerAndPutsTheOldColourBack();
    void theBaseColourPatchesStandInOneColumn();
    void theTitleNamesTheThemesFile();
    void aThemeIsSavedAsJson();
    void aRefusedFileLeavesTheThemeOnScreen();
    void theCodeNamesCanBeHidden();
    void showCodeNamesIsKeptWithTheEditorsSettings();
    void aClickOnTheCodeNameTooltipCopiesTheCodeNames();
    void noSectionScrollsSidewaysAtTheFirstWidth();
    void aRowHasItsDropdownOrItsPatchInOnePlace();
    void theTickBoxesAndTheSampleTextsStandInLine();
    void theDropdownsListTheBaseColoursInTheirGroups();
    void aFollowColourIsChosenInItsRow();
    void theWheelScrollsThePageOverADropdown();
    void theNumbersEnteredInHsvComeBack();
    void aBuiltInThemeShowsTheNumbersOfItsFile();
    void aColourNobodyTouchedStaysAsItIs();
    void aColourFromRgbKeepsItsRgbInHsv();
    void workingWithRgbIsAsBefore();
    void theTableChosenAtLoadCounts();
    void theLoadWindowSaysHowAFileWasSavedAndAsksOnce();
    void theSaveWindowHasTheChoiceAndAsks();
    void theColourSpaceIsKeptWithTheEditorsSettings();
    void theMenusHaveTheWordsAndKeysAgreed();
    void aMenuItemThatCanDoNothingIsGrey();
    void saveWritesAtOnceToTheOpenedFile();
    void openAsksAboutTheChangesItWouldReplace();
    void theWindowsAndTheLastFolderAreRemembered();
    void factoryResetInTheMenuIsThatOfTheSettings();
    void theKeysOfTheMenuLeaveTheTextFieldsAlone();
    void f1OpensTheAboutWindows();
    void theColourSpaceLineStandsAboveTheFileName();
    void theButtonsAboveTheSectionBringBackTheSampleWindows();
    void theButtonsAboveTheSectionFitAtEveryScale();
    void theButtonAboutBoxOpensItOnItsOwn();
    void theAboutBoxOfTheSampleMainWindowCanLeaveIt();
    void theNameOfARowShowsWhetherItIsTicked();
    void theLastThemesAreLoadedByThemselves();
    void aSideWithoutAThemeShowsTheOpenWindow();
    void aRememberedThemeThatIsGoneIsTold();
    void theLastThemesFollowOpenAndSave();
    void theBuiltInThemeIsLoadedFromTheMenu();
    void theBuiltInThemeComesBackOnlyOnceSaved();
    void anApplicationsThemeIsLoadedChangedAndSaved();
    void anApplicationWithoutItsThemeFilesIsTold();
    void anotherThemeEndsTheApplicationsTheme();
    void theTextOfFieldsAndOfListsAreTwoRows();
    void aClickOnAFieldOrAListShowsItsOwnText();

private:
    QTemporaryDir m_folder;
};

void TestUiThemeEditor::initTestCase()
{
    // The file dialogs start in the home folder: the test's own folder, never the real one.
    qputenv("HOME", m_folder.path().toLocal8Bit());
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
    // The round (i) held down, so its circle shows its background as well as its border.
    mainWindow.detailsButton()->setDown(true);
    // Two places of the mouse: on a grey selected row of the fixed tree (Hover), and on the handle of a scroll bar
    // (its hover colour).
    auto* tree = mainWindow.findChild<QTreeWidget*>();
    QTreeWidgetItem* grey = tree->findItems(QStringLiteral("192.0.2.31"), Qt::MatchExactly | Qt::MatchRecursive, 0).constFirst();
    QScrollBar* bar = nullptr;
    for (QWidget* window : {static_cast<QWidget*>(&mainWindow), static_cast<QWidget*>(&settingsWindow)}) {
        for (QScrollBar* found : window->findChildren<QScrollBar*>()) {
            if (found->isVisible() && found->orientation() == Qt::Vertical)
                bar = found;
        }
    }
    QVERIFY(bar != nullptr);
    QStyleOptionSlider handle;
    handle.initFrom(bar);
    handle.orientation = bar->orientation();
    handle.minimum = bar->minimum();
    handle.maximum = bar->maximum();
    handle.sliderPosition = bar->sliderPosition();
    handle.sliderValue = bar->value();
    handle.singleStep = bar->singleStep();
    handle.pageStep = bar->pageStep();
    handle.subControls = QStyle::SC_All;
    const QPoint onHandle = bar->style()->subControlRect(QStyle::CC_ScrollBar, &handle, QStyle::SC_ScrollBarSlider, bar).center();
    const QList<std::function<void()>> places{
        [&] { QTest::mouseMove(tree->viewport(), tree->visualItemRect(grey).center()); },
        [&] { QTest::mouseMove(bar, onHandle); }};
    QList<QList<QImage>> before;
    for (const auto& place : places) {
        place();
        screens(mainWindow, settingsWindow);  // the first look lets the windows take their focus and the mouse
        before << screens(mainWindow, settingsWindow);
        QCOMPARE(screens(mainWindow, settingsWindow), before.last());  // nothing changes by itself between two looks
    }
    QStringList missing;
    for (int i = 0; i < chrono::colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        ColourTable colours = ColourTable::dark();
        colours.setColour(role, probe);
        chrono::useColours(colours);
        bool found = false;
        for (int place = 0; place < places.size() && !found; ++place) {
            places.at(place)();
            found = screens(mainWindow, settingsWindow) != before.at(place);
        }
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
    const QString path = m_folder.filePath(QStringLiteral("light-with-accent.json"));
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
    const QString path = m_folder.filePath(QStringLiteral("saved-by-editor.json"));
    QString problem;
    QVERIFY2(editor.save(path, &problem), qPrintable(problem));
    const std::optional<ColourTable> loaded = chrono::loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(!loaded->isDark());
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QVERIFY(file.readAll().contains("\"program\": \"Chrono UI Theme Editor\""));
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

void TestUiThemeEditor::onWaylandTheEditorRunsThroughXwayland()
{
    // A Wayland session, told either way, with Xwayland's display: through Xwayland.
    QCOMPARE(qtPlatformFor("wayland-0", "wayland", ":0", ""), QByteArray("xcb"));
    QCOMPARE(qtPlatformFor("wayland-0", "", ":0", ""), QByteArray("xcb"));
    QCOMPARE(qtPlatformFor("", "wayland", ":0", ""), QByteArray("xcb"));
    // X11: Qt's own choice, nothing changes.
    QCOMPARE(qtPlatformFor("", "x11", ":0", ""), QByteArray());
    // Wayland without Xwayland: Qt's own choice, so the editor still starts.
    QCOMPARE(qtPlatformFor("wayland-0", "wayland", "", ""), QByteArray());
    // A platform the person chose stays.
    QCOMPARE(qtPlatformFor("wayland-0", "wayland", ":0", "wayland"), QByteArray());
}

// A row the click to find found: its name has a frame.
bool isFramed(const QWidget* name)
{
    return name != nullptr && name->property("frame").value<QColor>().isValid();
}

// The group of the colour editor's list that holds the role: 0 is the base colours.
int groupOf(ColourRole role)
{
    const QList<RoleGroup> groups = roleGroups();
    for (int i = 0; i < groups.size(); ++i) {
        if (groups.at(i).roles().contains(role))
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
    // At the press it was not yet the selected tab.
    QVERIFY(editor.shownRoles().contains(ColourRole::Tab));
    QVERIFY(editor.shownRoles().contains(ColourRole::Text));
    // The scroll bar of the list: its group opens, its rows are highlighted, also from the base colours.
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    tabs->setCurrentIndex(0);
    QScrollBar* scroll = mainWindow.findChild<QTreeWidget*>()->verticalScrollBar();
    QTest::mouseClick(scroll, Qt::LeftButton, {}, QPoint(scroll->width() / 2, scroll->height() - 2));
    QVERIFY(editor.showsClickedItem());
    QVERIFY(editor.roleLabel(ColourRole::ScrollbarHandle) != nullptr);
    QVERIFY(isFramed(editor.roleLabel(ColourRole::ScrollbarHandle)));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::ScrollbarGroove)));
    // The preview panel's handle bar, in the window's margin.
    CPreviewHandleBar* handleBar = mainWindow.findChild<CPreviewHandleBar*>();
    QVERIFY(handleBar != nullptr);
    const bool wasOpen = handleBar->isPanelOpen();
    QTest::mouseClick(handleBar, Qt::LeftButton, {}, handleBar->tab().center());
    QCOMPARE(handleBar->isPanelOpen(), !wasOpen);
    QVERIFY(editor.showsClickedItem());
    QVERIFY(isFramed(editor.roleLabel(ColourRole::PreviewTab)));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::PreviewTabArrow)));
    // In the sample Preferences window too: a tick box of the Sliders and choices section.
    settingsWindow.setCurrentSection(1);
    auto* tick = settingsWindow.page(1)->findChild<QCheckBox*>();
    QVERIFY(tick != nullptr && tick->isVisible());
    const bool ticked = tick->isChecked();
    QTest::mouseClick(tick, Qt::LeftButton, {}, QPoint(tick->height() / 2, tick->height() / 2));
    QCOMPARE(tick->isChecked(), !ticked);
    QVERIFY(editor.showsClickedItem());
    QVERIFY(isFramed(editor.roleLabel(ticked ? ColourRole::TickOffBackground : ColourRole::TickOnMark)));
    QVERIFY(!isFramed(editor.roleLabel(ticked ? ColourRole::TickOnMark : ColourRole::TickOffBackground)));
    // The 3-dot menu: in the Preferences window's upper right corner, level with the search field; in the main window
    // right of the (i). A click shows its colours and opens its menu.
    auto* settingsMore = settingsWindow.findChild<QToolButton*>(QStringLiteral("more"));
    QVERIFY(settingsMore != nullptr && settingsMore->isVisible());
    const QRect settingsPlace(settingsMore->mapTo(&settingsWindow, QPoint(0, 0)), settingsMore->size());
    const QWidget* search = settingsWindow.searchField();
    const QRect searchPlace(search->mapTo(&settingsWindow, QPoint(0, 0)), search->size());
    QVERIFY(qAbs(settingsPlace.center().y() - searchPlace.center().y()) <= settingsMore->height() / 2);
    QVERIFY(settingsPlace.left() > searchPlace.right());
    QVERIFY(settingsWindow.width() - settingsPlace.right() <= chrono::scaledSize(24));
    auto* mainMore = mainWindow.findChild<QToolButton*>(QStringLiteral("more"));
    QVERIFY(mainMore != nullptr && mainMore->isVisible());
    QCOMPARE(mainMore->parentWidget(), tabs->cornerWidget(Qt::TopRightCorner));
    auto* details = mainWindow.findChild<QToolButton*>(QStringLiteral("details"));
    QVERIFY(mainMore->x() > details->x());
    QCOMPARE(mainMore->menu()->actions().size(), settingsMore->menu()->actions().size());
    for (QToolButton* more : {settingsMore, mainMore}) {
        QCOMPARE(more->toolTip(), QStringLiteral("More"));
        QTimer shut;
        bool opened = false;
        QObject::connect(&shut, &QTimer::timeout, [&shut, &opened] {
            if (auto* menu = qobject_cast<QMenu*>(QApplication::activePopupWidget())) {
                shut.stop();
                opened = true;
                menu->close();
            }
        });
        shut.start(20);
        QTest::mouseClick(more, Qt::LeftButton);
        QTRY_VERIFY(opened);
        QVERIFY(editor.shownRoles().contains(ColourRole::IconButtonIcon));
        QVERIFY(editor.shownRoles().contains(ColourRole::MenuBackground));
    }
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
    QTest::mouseClick(warning, Qt::LeftButton);
    // The message box opens, without blocking (D-027).
    auto* opened = mainWindow.findChild<CDialogBox*>(QStringLiteral("sampleMessageWarning"));
    QVERIFY(opened != nullptr);
    QCOMPARE(opened->windowTitle(), QStringLiteral("Sample message"));
    opened->close();
    QVERIFY(editor.shownRoles().contains(ColourRole::ButtonText));
    QVERIFY(editor.showsClickedItem());
    QVERIFY(editor.roleLabel(ColourRole::ButtonText) != nullptr);
}

void TestUiThemeEditor::theWindowsOpenInTheFirstLayoutAndKeepTheirPlaces()
{
    // The test screen is 1920 by 1080 pixels, without title bars (screen_1920x1080_without_title_bars.json).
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
        QCOMPARE(editor.geometry(), QRect(room.topLeft(), QSize(825, 785)));
        QCOMPARE(settingsWindow.geometry(), QRect(QPoint(room.right() + 1 - 900, room.top()), QSize(900, 600)));
        // The preview panel is open at the first start, inside the window's first size: 39 right of the editor.
        QTRY_VERIFY(mainWindow.previewPanel(0)->splitter()->widget(1)->isVisible());
        QCOMPARE(mainWindow.geometry(), QRect(room.topLeft() + QPoint(825 + 39, 142), QSize(1000, 680)));
        // Each one moved and made a different size; that is kept when it closes.
        editor.setGeometry(10, 20, 750, 700);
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
    QCOMPARE(editor.geometry(), QRect(10, 20, 750, 700));
    QCOMPARE(settingsWindow.geometry(), QRect(1000, 30, 820, 560));
    QTRY_COMPARE(mainWindow.geometry(), QRect(400, 200, 1100, 700));
}

namespace {

// An item of the editor's menu bar, by its words.
QAction* menuItem(const ColourEditorWindow& editor, const char* text)
{
    for (const QAction* menu : editor.menuBar()->actions()) {
        for (QAction* one : menu->menu()->actions()) {
            if (one->text().remove(QLatin1Char('&')) == QLatin1String(text))
                return one;
        }
    }
    return nullptr;
}

// Answers each modal window as it opens, in turn: "save", "dont-save", "cancel" for the question, "file:<path>" or
// "no-file" for the file dialog, "ok" for a warning.
class Answers : public QObject
{
public:
    explicit Answers(const QStringList& steps)
        : m_steps(steps)
    {
        m_timer.setInterval(20);
        connect(&m_timer, &QTimer::timeout, this, [this] { answer(); });
        m_timer.start();
    }

    QStringList titles;
    QStringList folders;
    QStringList choices;
    QStringList asked;
    // Of each file dialog: its first filter and the name it starts with.
    QStringList offered;
    QStringList names;

private:
    void answer()
    {
        QWidget* modal = CWindowBlocker::current();
        if (modal == nullptr || modal == m_last || m_steps.isEmpty())
            return;
        if (!modal->isActiveWindow()) {
            modal->activateWindow();  // a name is typed into the window in use
            return;
        }
        m_last = modal;
        const QString step = m_steps.takeFirst();
        if (auto* box = qobject_cast<CDialogBox*>(modal)) {
            asked.append(box->text());
            titles.append(box->windowTitle());
            // The question about changes not saved: OK saves, Discard (the button at the left) does not save.
            QAbstractButton* button = box->pushButton(step == QLatin1String("cancel")      ? CDialogBox::Cancel
                                                      : step == QLatin1String("dont-save") ? CDialogBox::Discard
                                                                                           : CDialogBox::Ok);
            // Queued, so that a window the answer opens is answered in turn.
            QMetaObject::invokeMethod(button, &QAbstractButton::click, Qt::QueuedConnection);
        } else if (auto* files = qobject_cast<QFileDialog*>(modal)) {
            asked.append(QStringLiteral("file dialog"));
            offered.append(files->nameFilters().constFirst());
            if (auto* name = files->findChild<QLineEdit*>(QStringLiteral("fileNameEdit")))
                names.append(QFileInfo(name->text()).fileName());
            folders.append(files->directory().absolutePath());
            // "hsv:" or "rgb:" in front of "file:" clicks that choice first.
            if (auto* hsv = files->findChild<QRadioButton*>(QStringLiteral("chooseHsv"))) {
                choices.append(hsv->isChecked() ? QStringLiteral("hsv") : QStringLiteral("rgb"));
                if (step.startsWith(QLatin1String("hsv:")))
                    hsv->click();
                else if (step.startsWith(QLatin1String("rgb:")))
                    files->findChild<QRadioButton*>(QStringLiteral("chooseRgb"))->click();
            }
            const qsizetype file = step.indexOf(QLatin1String("file:"));
            if (file == 0 || file == 4) {
                // Typed into its name field, as a person does.
                if (auto* name = files->findChild<QLineEdit*>(QStringLiteral("fileNameEdit"))) {
                    name->setFocus();
                    name->setText(step.mid(file + 5));
                }
                QMetaObject::invokeMethod(files, "accept", Qt::QueuedConnection);
            } else {
                QMetaObject::invokeMethod(files, &QDialog::reject, Qt::QueuedConnection);
            }
        }
    }

    QStringList m_steps;
    QTimer m_timer;
    QPointer<QWidget> m_last;
};

// A change by hand: the base colour of the first role of the first group.
// The colour patch of the first role of the first group of roles.
QPushButton* firstRolePatch(ColourEditorWindow& editor)
{
    editor.findChild<QListWidget*>()->setCurrentRow(1);
    for (QPushButton* button : editor.findChildren<QPushButton*>()) {
        if (button->toolTip() == QStringLiteral("Foreground colour") || button->toolTip() == QStringLiteral("Background colour"))
            return button;
    }
    return nullptr;
}

// The tick box on the row of `patch`: ticked, the row has its own colours.
QCheckBox* tickBoxOf(QPushButton* patch)
{
    const QWidget* place = placeHolding(patch);
    if (place == nullptr)
        return nullptr;  // a base colour has no tick box
    for (QCheckBox* box : place->parentWidget()->findChildren<QCheckBox*>(QStringLiteral("ownColours"))) {
        for (const QWidget* one : placesBeside(box)) {
            if (one == place)
                return box;
        }
    }
    return nullptr;
}

// `code` typed into the colour picker's HTML field, as a person types it.
void typeCode(ColourPicker& picker, const QString& code)
{
    auto* field = picker.findChild<ColourCodeField*>(QStringLiteral("htmlCode"));
    field->setFocus();
    field->selectAll();
    QTest::keyClicks(field, code);
}

// A click on `patch`, and `colour` chosen in the colour picker it opens; its row is ticked first.
void pickColour(QPushButton* patch, const QColor& colour)
{
    if (QCheckBox* box = tickBoxOf(patch))
        box->setChecked(true);
    QTimer answer;
    QObject::connect(&answer, &QTimer::timeout, [&answer, colour] {
        if (auto* picker = qobject_cast<ColourPicker*>(CWindowBlocker::current())) {
            answer.stop();
            typeCode(*picker, chrono::uiThemeColourText(colour));
            QMetaObject::invokeMethod(picker, &QDialog::accept, Qt::QueuedConnection);
        }
    });
    answer.start(20);
    patch->click();
}

// The key pressed in the editor window, as a person presses it.
void press(ColourEditorWindow& editor, Qt::Key key, Qt::KeyboardModifiers modifiers)
{
    QTest::keyClick(&editor, key, modifiers);
}

void changeAColour(ColourEditorWindow& editor)
{
    pickColour(firstRolePatch(editor), QColor(0x12, 0x34, 0x56));
}

QRect placeIn(const QWidget* widget, const QWidget* window)
{
    return {widget->mapTo(window, QPoint(0, 0)), widget->size()};
}

} // namespace

void TestUiThemeEditor::aClickOnARolesPatchChoosesItsColour()
{
    ColourEditorWindow editor(true);
    ColourTable shown = ColourTable::dark();
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QPushButton* patch = firstRolePatch(editor);
    QVERIFY(patch != nullptr);
    // The only dropdowns are those with the base colour a colour follows (D-045): no percentage.
    QCOMPARE(editor.findChildren<QComboBox*>().size(), editor.findChildren<FollowPicker*>().size());
    const QColor chosen(0x12, 0x34, 0x56);
    pickColour(patch, chosen);
    const ColourRole role = roleGroups().at(0).roles().at(0);
    QCOMPARE(shown.colour(role), chosen);
    // Saved as that plain colour.
    const QString file = m_folder.filePath(QStringLiteral("picked.json"));
    QString problem;
    QVERIFY(chrono::saveUiTheme(file, shown, QStringLiteral("test"), QStringLiteral("1"), &problem));
    const std::optional<ColourTable> loaded = chrono::loadUiTheme(file, &problem);
    QVERIFY(loaded.has_value());
    QCOMPARE(loaded->colour(role), chosen);
}

// The middle of `widget` in the editor's window: rows stand in boxes of their own.
QPoint placeOf(ColourEditorWindow& editor, QWidget* widget)
{
    return widget->mapTo(&editor, widget->rect().center());
}

// The middle of `widget`, across the editor.
int middleOf(const ColourEditorWindow& editor, const QWidget* widget)
{
    return widget->mapTo(&editor, widget->rect().center()).x();
}

// The colour patches on the row of `label`, from left to right, shown or not.
QList<QPushButton*> patchesBeside(ColourEditorWindow&, QWidget* label)
{
    QCoreApplication::processEvents();  // the rows have their places
    QList<QPushButton*> patches;
    for (const QWidget* place : placesBeside(label))
        patches.append(place->findChildren<QPushButton*>());  // of a gradient the top first
    return patches;
}

void TestUiThemeEditor::aTextAndItsBackgroundShareOneRow()
{
    ColourEditorWindow editor(true);
    ColourTable shown = ColourTable::dark();
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The group "Selection and focus": the selection's text and background on the row "Selection".
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::SelectionText));
    QCoreApplication::processEvents();
    QWidget* row = editor.roleLabel(ColourRole::SelectionText);
    QVERIFY(row != nullptr);
    QCOMPARE(editor.roleLabel(ColourRole::SelectionBackground), row);
    QCOMPARE(qobject_cast<QLabel*>(row)->text(), QStringLiteral("Selection (SelectionText, SelectionBackground)"));
    const QList<QPushButton*> patches = patchesBeside(editor, row);
    QCOMPARE(patches.size(), 2);
    // The text first, then its background.
    pickColour(patches.at(0), QColor(0x11, 0x22, 0x33));
    QCOMPARE(shown.colour(ColourRole::SelectionText), QColor(0x11, 0x22, 0x33));
    pickColour(patches.at(1), QColor(0x44, 0x55, 0x66));
    QCOMPARE(shown.colour(ColourRole::SelectionBackground), QColor(0x44, 0x55, 0x66));
    // A colour of its own keeps one patch.
    QCOMPARE(patchesBeside(editor, editor.roleLabel(ColourRole::FocusRing)).size(), 1);
}

void TestUiThemeEditor::aTextShowsAPreviewOnItsBackground()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The group "Text": the first row, "Normal", on the window's background.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::Text));
    QCoreApplication::processEvents();
    QWidget* row = editor.roleLabel(ColourRole::Text);
    QVERIFY(row != nullptr);
    QWidget* preview = previewBeside(row);
    QVERIFY(preview != nullptr);
    QCOMPARE(preview->property("backgroundColour").value<QColor>(), ColourTable::dark().colour(ColourRole::WindowBackground));
    QCOMPARE(preview->grab().toImage().pixelColor(1, 1), ColourTable::dark().colour(ColourRole::WindowBackground));
    // A new text colour shows in the preview at once.
    pickColour(patchesBeside(editor, row).at(0), QColor(0xaa, 0x10, 0x10));
    QCOMPARE(preview->property("textColour").value<QColor>(), QColor(0xaa, 0x10, 0x10));
    // The scroll bar is no text: its rows have no preview.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ScrollbarHandle));
    QCoreApplication::processEvents();
    QVERIFY(editor.findChildren<QWidget*>(QStringLiteral("textPreview")).isEmpty());
}

void TestUiThemeEditor::thePatchesStandUnderForegroundAndBackground()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The group "Window": its background and its preview tab's arrow.
    editor.findChild<QListWidget*>()->setCurrentRow(1);
    QCoreApplication::processEvents();
    QLabel* foreground = nullptr;
    QLabel* background = nullptr;
    int headings = 0;
    for (QLabel* label : editor.findChildren<QGroupBox*>().at(0)->findChildren<QLabel*>()) {
        if (label->text() == QStringLiteral("Foreground"))
            foreground = label, ++headings;
        if (label->text() == QStringLiteral("Background"))
            background = label, ++headings;
    }
    // Once each, at the top of the box "Window".
    QCOMPARE(headings, 2);
    QVERIFY(placeOf(editor, foreground).y() < placeOf(editor, editor.roleLabel(ColourRole::WindowBackground)).y());
    QCOMPARE(foreground->parentWidget(), lineOf(editor.roleLabel(ColourRole::WindowBackground))->parentWidget());
    const QList<QPushButton*> windowBackground = patchesBeside(editor, editor.roleLabel(ColourRole::WindowBackground));
    QCOMPARE(windowBackground.size(), 1);
    QCOMPARE(windowBackground.at(0)->toolTip(), QStringLiteral("Background colour"));
    QVERIFY(qAbs(placeHolding(windowBackground.at(0))->geometry().center().x() - background->geometry().center().x()) <= 2);
    // The preview tab's arrow, in a box further down: at the same place across.
    const QList<QPushButton*> arrow = patchesBeside(editor, editor.roleLabel(ColourRole::PreviewTabArrow));
    QCOMPARE(arrow.size(), 2);
    QCOMPARE(arrow.at(0)->toolTip(), QStringLiteral("Foreground colour"));
    QVERIFY(qAbs(middleOf(editor, placeHolding(arrow.at(0))) - middleOf(editor, foreground)) <= 2);
}

void TestUiThemeEditor::aCaptionShowsTheRolesCodeNames()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The group "Menus and tooltips".
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TooltipText));
    QCoreApplication::processEvents();
    QCOMPARE(qobject_cast<QLabel*>(editor.roleLabel(ColourRole::TooltipText))->text(),
             QStringLiteral("Tooltip (TooltipText, TooltipBackground)"));
    QCOMPARE(qobject_cast<QLabel*>(editor.roleLabel(ColourRole::MenuBackground))->text(),
             QStringLiteral("Menu dropdown (MenuText, MenuBackground)"));
}

void TestUiThemeEditor::aClickOnATableRowSelectsTheRowAndShowsAllItsColours()
{
    chrono::useColours(ColourTable::dark());
    const ColourTable colours = ColourTable::dark();
    QSettings settings(m_folder.filePath(QStringLiteral("table.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    ColourEditorWindow editor(true);
    ClickToFind finder(&editor, {&window});
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    // Each tab has its own preview panel: the table of the tab shown.
    QTableWidget* table = nullptr;
    for (QTableWidget* one : window.findChildren<QTableWidget*>(QStringLiteral("openPorts")))
        if (one->isVisible())
            table = one;
    QVERIFY(table != nullptr);
    // A click on one cell selects the whole row, and every cell of the row is blue (D-031).
    const QRect cell = table->visualRect(table->model()->index(1, 0));
    QTest::mouseClick(table->viewport(), Qt::LeftButton, {}, cell.center());
    QVERIFY(QTest::qWaitFor([table] { return table->hasFocus(); }));
    QCOMPARE(table->selectionModel()->selectedRows().size(), 1);
    QVERIFY(table->selectionModel()->isRowSelected(1, QModelIndex()));
    const QImage image = table->viewport()->grab().toImage();
    const qreal ratio = image.devicePixelRatio();
    for (int column = 0; column < table->columnCount(); ++column) {
        const QRect place = table->visualRect(table->model()->index(1, column)).intersected(table->viewport()->rect());
        // Right of the text.
        QCOMPARE(image.pixelColor((QPointF(place.right() - 3, place.center().y()) * ratio).toPoint()),
                 colours.colour(ColourRole::SelectionBackground));
    }
    // The same click shows every colour of the row, the state after the click framed.
    QVERIFY(editor.showsClickedItem());
    QCOMPARE(editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text(), QStringLiteral("Clicked item: Table row"));
    for (const ColourRole role : {ColourRole::ListRowBackground, ColourRole::ListText, ColourRole::HoverFill,
                                  ColourRole::SelectedFill, ColourRole::SelectionBackground, ColourRole::SelectionText})
        QVERIFY(editor.shownRoles().contains(role));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::SelectionBackground)));
    QVERIFY(!isFramed(editor.roleLabel(ColourRole::SelectedFill)));
}

void TestUiThemeEditor::aClickOnASampleRowKeepsTheSelection()
{
    QSettings settings(m_folder.filePath(QStringLiteral("selection.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    ColourEditorWindow editor(true);
    ClickToFind finder(&editor, {&window});
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    auto* tree = dynamic_cast<SampleTree*>(window.findChild<QTreeWidget*>());
    QVERIFY(tree != nullptr && tree->isFixed());
    const auto item = [tree](const char* address) {
        return tree->findItems(QString::fromLatin1(address), Qt::MatchExactly | Qt::MatchRecursive, 0).constFirst();
    };
    // The fixed showcase (D-029): four selected rows in a row, one not, then one more; 192.0.2.20 the blue row.
    const auto selection = [tree] {
        QStringList addresses;
        for (const QTreeWidgetItem* selected : tree->selectedItems())
            addresses << selected->text(0);
        addresses.sort();
        return addresses;
    };
    const QStringList fixed{QStringLiteral("192.0.2.20"), QStringLiteral("192.0.2.30"), QStringLiteral("192.0.2.31"),
                            QStringLiteral("192.0.2.32"), QStringLiteral("192.0.2.34")};
    QCOMPARE(selection(), fixed);
    QCOMPARE(tree->itemBelow(item("192.0.2.20")), item("192.0.2.30"));
    QCOMPARE(tree->itemBelow(item("192.0.2.32")), item("192.0.2.33"));
    QCOMPARE(tree->itemBelow(item("192.0.2.33")), item("192.0.2.34"));
    QVERIFY(!item("192.0.2.33")->isSelected());
    QCOMPARE(tree->currentItem(), item("192.0.2.20"));
    QCOMPARE(tree->focusPolicy(), Qt::NoFocus);
    // Nothing in the tree changes.
    const auto unchanged = [&] {
        bool expanded = true;
        for (int i = 0; i < tree->topLevelItemCount(); ++i)
            expanded = expanded && tree->topLevelItem(i)->isExpanded();
        return selection() == fixed && tree->currentItem() == item("192.0.2.20") && !tree->hasFocus() && expanded
               && tree->header()->sortIndicatorSection() == 0 && tree->header()->sortIndicatorOrder() == Qt::AscendingOrder;
    };
    const auto title = [&editor] { return editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text(); };
    const QList<ColourRole> states{ColourRole::SelectionBackground, ColourRole::SelectedFill, ColourRole::ListRowBackground,
                                   ColourRole::GroupRowBackground};
    // One click shows every colour of a row; the fixed state of the row is framed, the same on every click.
    const QList<std::pair<QTreeWidgetItem*, ColourRole>> rows{{item("192.0.2.20"), ColourRole::SelectionBackground},
                                                              {item("192.0.2.31"), ColourRole::SelectedFill},
                                                              {item("192.0.2.33"), ColourRole::ListRowBackground},
                                                              {tree->topLevelItem(0), ColourRole::GroupRowBackground}};
    for (int round = 0; round < 2; ++round) {
        for (const auto& [row, framed] : rows) {
            QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, tree->visualItemRect(row).center());
            QVERIFY(editor.showsClickedItem());
            for (const ColourRole role : {ColourRole::HoverFill, ColourRole::SelectedFill, ColourRole::SelectionBackground})
                QVERIFY(editor.shownRoles().contains(role));
            for (const ColourRole state : states) {
                // Every row but the blue one is written in the text colour of the row "List row".
                const bool written = state == ColourRole::ListRowBackground && framed != ColourRole::SelectionBackground;
                if (editor.roleLabel(state) != nullptr)
                    QCOMPARE(isFramed(editor.roleLabel(state)), state == framed || written);
            }
            QVERIFY(unchanged());
        }
    }
    QCOMPARE(title(), QStringLiteral("Clicked item: Group row"));
    // The empty part below the rows: the list's background.
    QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, QPoint(tree->viewport()->width() / 2, tree->viewport()->height() - 2));
    QCOMPARE(title(), QStringLiteral("Clicked item: List row"));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::ListRowBackground)));
    // A double click, keys, an expand arrow, a header and the expand and collapse button change nothing.
    QTest::mouseDClick(tree->viewport(), Qt::LeftButton, {}, tree->visualItemRect(item("192.0.2.33")).center());
    QTest::keyClick(tree, Qt::Key_Down);
    QTest::keyClick(tree->viewport(), Qt::Key_Space);
    const QRect group = tree->visualItemRect(tree->topLevelItem(0));
    QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, QPoint(tree->indentation() / 2, group.center().y()));
    QTest::mouseClick(tree->header()->viewport(), Qt::LeftButton, {},
                      QPoint(tree->header()->sectionViewportPosition(1) + 5, tree->header()->height() / 2));
    static_cast<ToggleHeader*>(tree->header())->toggle()->click();
    QVERIFY(unchanged());
    // At the opening size the rows end at least two rows above the bottom of the list.
    const QRect last = tree->visualItemRect(item("192.0.2.81"));
    QVERIFY2(last.bottom() + 2 * last.height() <= tree->viewport()->height(),
             qPrintable(QStringLiteral("last row ends at %1 of %2").arg(last.bottom()).arg(tree->viewport()->height())));
    // The status bar counts the rows.
    int devices = 0;
    for (int i = 0; i < tree->topLevelItemCount(); ++i)
        devices += tree->topLevelItem(i)->childCount();
    const int answering = tree->topLevelItem(0)->childCount();
    QStringList texts;
    for (const QLabel* label : window.statusBar()->findChildren<QLabel*>())
        texts << label->text();
    QVERIFY2(texts.contains(QStringLiteral("%1 devices, %2 answering").arg(devices).arg(answering)), qPrintable(texts.join(QStringLiteral(" | "))));
    // "2 devices stopped answering": the two grey rows.
    QCOMPARE(devices - answering, 2);
}

namespace {

// Whether `icon` is the dark or the light version of the library's icon `name`, for a dark or a light background.
bool isVersionFor(bool dark, const QIcon& icon, const char* name, QIcon::State state = QIcon::Off)
{
    const QIcon wanted = chrono::toolbarIconOn(dark ? Qt::black : Qt::white, QLatin1String(name));
    return icon.pixmap(QSize(24, 24), 1.0, QIcon::Normal, state).toImage() == wanted.pixmap(QSize(24, 24), 1.0).toImage();
}

QPushButton* buttonOf(const QWidget& window, QDialogButtonBox::StandardButton which)
{
    for (auto* box : window.findChildren<QDialogButtonBox*>()) {
        if (QPushButton* button = box->button(which))
            return button;
    }
    return nullptr;
}

} // namespace

void TestUiThemeEditor::theEditorsOwnIconsFollowItsOwnColours()
{
    // An editor in one shade with a sample in the other, and the editor's shade changed while its windows are open (D-055).
    QSettings settings(m_folder.filePath(QStringLiteral("own-icons.ini")), QSettings::IniFormat);
    // Icons in the buttons, as on the desktops that show them; the test screen has none.
    chrono::setStyleHintAnswer([](QStyle::StyleHint hint, const QWidget*) -> std::optional<int> {
        return hint == QStyle::SH_DialogButtonBox_ButtonsHaveIcons ? std::optional<int>(1) : std::nullopt;
    });
    const auto noAnswer = qScopeGuard([] { chrono::setStyleHintAnswer({}); });
    for (const bool dark : {true, false}) {
        chrono::useColours(dark ? ColourTable::light() : ColourTable::dark());
        ColourEditorWindow editor(true);
        EditorGeneral general(settings, {});
        std::unique_ptr<CSettingsWindow> window(makeEditorSettings(&settings, general));
        const auto give = [&](bool shade) {
            const ColourTable colours = shade ? ColourTable::dark() : ColourTable::light();
            chrono::giveOwnColours(&editor, colours);
            chrono::giveOwnColours(window.get(), colours);
        };
        give(dark);
        editor.show();
        window->show();
        ColourPicker picker(QColor(0x10, 0x20, 0x30), QStringLiteral("Accent"), &editor);
        picker.show();
        ThemeFileDialog open(ThemeFileDialog::Purpose::Open, ColourSpace::Rgb, &editor);
        open.setDirectory(m_folder.path());
        open.show();
        CDialogBox box(QStringLiteral("Test"), QStringLiteral("Save?"), CDialogBox::Type::Confirmation, {CDialogBox::Yes, CDialogBox::No}, &editor);
        box.show();
        QVERIFY(QTest::qWaitForWindowExposed(&open));
        if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty()) {
            const QString shade = dark ? QStringLiteral("dark") : QStringLiteral("light");
            picker.grab().save(folder + QStringLiteral("/picker-%1.png").arg(shade));
            open.grab().save(folder + QStringLiteral("/open-%1.png").arg(shade));
            window->grab().save(folder + QStringLiteral("/settings-%1.png").arg(shade));
        }
        for (const bool shade : {dark, !dark, dark}) {
            give(shade);
            QCoreApplication::processEvents();
            QVERIFY(isVersionFor(shade, buttonOf(picker, QDialogButtonBox::Ok)->icon(), "ok"));
            QVERIFY(isVersionFor(shade, buttonOf(picker, QDialogButtonBox::Cancel)->icon(), "cancel"));
            QVERIFY(isVersionFor(shade, buttonOf(*window, QDialogButtonBox::Ok)->icon(), "ok"));
            QVERIFY(isVersionFor(shade, buttonOf(*window, QDialogButtonBox::Cancel)->icon(), "cancel"));
            QVERIFY(isVersionFor(shade, buttonOf(open, QDialogButtonBox::Cancel)->icon(), "cancel"));
            QVERIFY(isVersionFor(shade, open.findChild<QToolButton*>(QStringLiteral("backButton"))->icon(), "go-back"));
            QVERIFY(isVersionFor(shade, open.findChild<QToolButton*>(QStringLiteral("newFolderButton"))->icon(), "folder-new"));
            QVERIFY(isVersionFor(shade, open.iconProvider()->icon(QFileIconProvider::Folder), "folder"));
            for (QPushButton* button : box.findChildren<QPushButton*>())
                QVERIFY(isVersionFor(shade, button->icon(), button->text().contains(QLatin1String("Y")) ? "ok" : "cancel"));
        }
    }
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::theCogwheelOpensTheEditorsSettings()
{
    QSettings settings(m_folder.filePath(QStringLiteral("editor-settings.ini")), QSettings::IniFormat);
    ColourEditorWindow editor(true);
    EditorGeneral general(settings, {});
    std::unique_ptr<CSettingsWindow> window(makeEditorSettings(&settings, general));
    editor.setEditorSettings(window.get());
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // In the upper right corner of the editor.
    QToolButton* cogwheel = editor.editorSettingsButton();
    QVERIFY(cogwheel != nullptr && cogwheel->isVisible());
    const QPoint corner = cogwheel->mapTo(&editor, QPoint(cogwheel->width(), 0));
    QVERIFY(editor.width() - corner.x() <= chrono::scaledSize(16));
    QVERIFY(corner.y() <= chrono::scaledSize(16));
    QVERIFY(!window->isVisible());
    QTest::mouseClick(cogwheel, Qt::LeftButton);
    QVERIFY(window->isVisible());
    // The standard Preferences window with the General page.
    QVERIFY(qobject_cast<CGeneralSection*>(window->shownSection()) != nullptr);
    window->close();
}

void TestUiThemeEditor::thePickerShowsEachColourAtOnceAndCancelPutsItBack()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    ColourTable shown = themeOf4071(true);
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The separator has its own colour in the dark theme: its row is ticked.
    firstRolePatch(editor);
    const ColourRole role = ColourRole::WindowSeparator;
    QPushButton* patch = patchesBeside(editor, editor.roleLabel(role)).at(0);
    QVERIFY(tickBoxOf(patch)->isChecked());
    const QColor old = themeOf4071(true).colour(role);
    // While the picker is open, its colour shows at once; Cancel puts the old one back.
    QColor whileOpen;
    QTimer answer;
    QObject::connect(&answer, &QTimer::timeout, [&] {
        if (auto* picker = qobject_cast<ColourPicker*>(CWindowBlocker::current())) {
            answer.stop();
            typeCode(*picker, QStringLiteral("#214365"));
            whileOpen = shown.colour(role);
            QMetaObject::invokeMethod(picker, &QDialog::reject, Qt::QueuedConnection);
        }
    });
    answer.start(20);
    patch->click();
    QCOMPARE(whileOpen, QColor(0x21, 0x43, 0x65));
    QCOMPARE(shown.colour(role), old);
    QCOMPARE(editor.colours().colour(role), old);
    QVERIFY(!editor.hasUnsavedChanges());
    // OK keeps it.
    pickColour(patch, QColor(0x21, 0x43, 0x65));
    QCOMPARE(shown.colour(role), QColor(0x21, 0x43, 0x65));
    QVERIFY(editor.hasUnsavedChanges());
}

void TestUiThemeEditor::theEditorsOwnSettingsAreKeptForTheNextStart()
{
    const QString file = m_folder.filePath(QStringLiteral("kept-general.ini"));
    {
        QSettings settings(file, QSettings::IniFormat);
        settings.setValue(QStringLiteral("colour-editor-window-maximized"), true);
        EditorGeneral general(settings, {});
        general.setScale(115);
        general.setTheme(CGeneralProgram::Theme::Dark);
        general.save();
    }
    // The next start reads the file from disk: a copy, which no settings of this run hold in memory.
    const QString nextStart = m_folder.filePath(QStringLiteral("kept-general-next-start.ini"));
    QVERIFY(QFile::copy(file, nextStart));
    // A section that 3.1.20 left behind.
    {
        QFile stale(nextStart);
        QVERIFY(stale.open(QIODevice::Append | QIODevice::Text));
        stale.write("\n[%General]\nscale=125\n");
    }
    {
        QSettings settings(nextStart, QSettings::IniFormat);
        EditorGeneral general(settings, {});
        QCOMPARE(general.scale(), 115);
        QCOMPARE(general.theme(), CGeneralProgram::Theme::Dark);
        general.setScale(100);
        // The window places, in the INI file's own [General] section, stay.
        QVERIFY(settings.value(QStringLiteral("colour-editor-window-maximized")).toBool());
        settings.sync();
    }
    QFile written(nextStart);
    QVERIFY(written.open(QIODevice::ReadOnly | QIODevice::Text));
    QVERIFY(!written.readAll().contains("%General"));
}

void TestUiThemeEditor::theDetailsButtonTheMenuAndTheHandleBarAreOneSwitch()
{
    QSettings settings(m_folder.filePath(QStringLiteral("switch.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QToolButton* details = mainWindow.detailsButton();
    QAction* menu = mainWindow.showDetails();
    CPreviewHandleBar* bar = mainWindow.previewPanel(0)->handleBar();
    // The round (i) at the right of the tab bar, as in Chrono IP Scanner; only the 3-dot menu stands right of it.
    QCOMPARE(details->toolTip(), QStringLiteral("Details"));
    QWidget* corner = mainWindow.tabs()->cornerWidget(Qt::TopRightCorner);
    QVERIFY(corner->isAncestorOf(details));
    for (QToolButton* other : corner->findChildren<QToolButton*>())
        QVERIFY(other == details || other->objectName() == QLatin1String("more") || other->x() < details->x());
    QCOMPARE(menu->text(), QStringLiteral("Show &details"));
    // Open at the first start: all three say so.
    QVERIFY(details->isChecked() && menu->isChecked());
    QTRY_VERIFY(bar->isPanelOpen());
    const int opened = mainWindow.width();
    details->click();
    QVERIFY(!menu->isChecked());
    QTRY_VERIFY(!bar->isPanelOpen());
    QVERIFY(!mainWindow.previewPanel(0)->isOpen() && !mainWindow.previewPanel(1)->isOpen());
    QCOMPARE(mainWindow.width(), opened);
    menu->trigger();
    QVERIFY(details->isChecked());
    QTRY_VERIFY(bar->isPanelOpen());
    QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center());
    QVERIFY(!details->isChecked() && !menu->isChecked());
    QTRY_VERIFY(!bar->isPanelOpen());
    // The other tab shares the switch: switching tabs never makes the window jump.
    details->click();
    QTRY_VERIFY(bar->isPanelOpen());
    mainWindow.tabs()->setCurrentIndex(1);
    QTRY_VERIFY(mainWindow.previewPanel(1)->handleBar()->isPanelOpen());
    QCOMPARE(mainWindow.width(), opened);
}

void TestUiThemeEditor::theHandleBarStandsRightOfTheListInBothWindows()
{
    QSettings settings(m_folder.filePath(QStringLiteral("bar.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    mainWindow.show();
    settingsWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    // The main window: directly right of the list or the open panel, in the 12 pixels the tab page leaves.
    CPreviewPanel* panel = mainWindow.previewPanel(0);
    const QRect split = placeIn(panel->splitter(), &mainWindow);
    QTRY_COMPARE(panel->handleBar()->geometry(), QRect(split.right() + 1, split.top(), 12, split.height()));
    QVERIFY(panel->handleBar()->geometry().right() < placeIn(mainWindow.tabs(), &mainWindow).right());
    // The Preferences window: at the right edge of the page's scroll area, inside what is in view.
    settingsWindow.setCurrentSection(3);
    CPreviewHandleBar* bar = settingsWindow.findChild<CPreviewHandleBar*>();
    QVERIFY(bar != nullptr);
    QTRY_VERIFY(bar->isVisible());
    QScrollArea* area = nullptr;
    for (QWidget* up = settingsWindow.findChild<CPreviewSplitter*>(); up != nullptr; up = up->parentWidget()) {
        if ((area = qobject_cast<QScrollArea*>(up)) != nullptr)
            break;
    }
    QVERIFY(area != nullptr);
    QTRY_COMPARE(bar->x(), area->mapTo(&settingsWindow, QPoint(area->width(), 0)).x());
    const QRect view = placeIn(area->viewport(), &settingsWindow);
    QVERIFY(bar->geometry().top() >= view.top() && bar->geometry().bottom() <= view.bottom());
}

void TestUiThemeEditor::theSampleSettingsWindowKeepsItsWidth()
{
    for (const QSize& size : {QSize(900, 600), QSize(640, 420)}) {
        QSettings settings(m_folder.filePath(QStringLiteral("page-%1.ini").arg(size.width())), QSettings::IniFormat);
        SampleSettingsWindow settingsWindow(&settings);
        settingsWindow.show();
        QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
        settingsWindow.setCurrentSection(0);
        settingsWindow.resize(size);
        const QRect screen = settingsWindow.screen()->availableGeometry();
        settingsWindow.move(screen.right() + 1 - size.width(), screen.top());
        QTest::qWait(30);
        const QRect place = settingsWindow.geometry();
        auto* splitter = settingsWindow.findChild<CPreviewSplitter*>();
        QWidget* panel = splitter->widget(1);
        // Arriving on Services, whose panel is open at the first start, and leaving it.
        for (int i = 0; i < 2; ++i) {
            settingsWindow.setCurrentSection(3);
            QTRY_VERIFY(panel->isVisible());
            QTest::qWait(30);
            QCOMPARE(settingsWindow.geometry(), place);
            settingsWindow.setCurrentSection(0);
            QTest::qWait(30);
            QCOMPARE(settingsWindow.geometry(), place);
        }
        // The handle bar closes and opens the panel, the splitter closes it.
        settingsWindow.setCurrentSection(3);
        QTRY_VERIFY(panel->isVisible());
        auto* bar = settingsWindow.findChild<CPreviewHandleBar*>();
        for (const bool open : {false, true}) {
            QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center());
            QTRY_COMPARE(panel->isVisible(), open);
            QTest::qWait(30);
            QCOMPARE(settingsWindow.geometry(), place);
        }
        QSplitterHandle* handle = splitter->handle(1);
        const QPoint start = handle->rect().center();
        QTest::mousePress(handle, Qt::LeftButton, {}, start);
        QTest::mouseMove(handle, start + QPoint(size.width(), 0));
        QTest::mouseRelease(handle, Qt::LeftButton, {}, start + QPoint(size.width(), 0));
        QTRY_VERIFY(!panel->isVisible());
        QTest::qWait(30);
        QCOMPARE(settingsWindow.geometry(), place);
    }
}

void TestUiThemeEditor::theSampleSettingsWindowHasThePagesOfAProgram()
{
    QSettings settings(m_folder.filePath(QStringLiteral("program-pages.ini")), QSettings::IniFormat);
    SampleSettingsWindow settingsWindow(&settings);
    settingsWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    const QListWidget* list = settingsWindow.sectionList();
    QStringList names;
    for (int row = 0; row < list->count(); ++row)
        names << list->item(row)->text();
    QCOMPARE(names, (QStringList{QStringLiteral("Buttons and fields"), QStringLiteral("Sliders and choices"), QStringLiteral("Keys and colours"), QStringLiteral("Services"),
                                 QString(), QStringLiteral("General"), QStringLiteral("Regional formats"), QStringLiteral("Keyboard shortcuts")}));
    QCOMPARE(settingsWindow.sectionCount(), 7);
    // What is set on the pages changes them alone: the program and the settings stay as they are.
    settings.sync();
    const QStringList kept = settings.allKeys();
    const QLocale locale;
    settingsWindow.setCurrentSection(4);
    auto* general = qobject_cast<CGeneralSection*>(settingsWindow.page(4));
    QVERIFY(general != nullptr);
    general->scaleSlider()->setValue(30);
    QCOMPARE(general->scaleText()->text(), QStringLiteral("150%"));
    general->themeButtons()->button(static_cast<int>(CGeneralProgram::Theme::Light))->click();
    QCOMPARE(chrono::programScale(), 100);
    settingsWindow.setCurrentSection(5);
    auto* formats = qobject_cast<CRegionalFormatsSection*>(settingsWindow.page(5));
    QVERIFY(formats != nullptr);
    formats->temperature()->button(static_cast<int>(CRegionalFormats::TemperatureUnit::Kelvin))->click();
    QVERIFY(formats->example(CRegionalFormats::Group::Temperature)->text().contains(QLatin1Char('K')));
    settingsWindow.setCurrentSection(6);
    auto* shortcuts = qobject_cast<CKeyboardShortcutsSection*>(settingsWindow.page(6));
    QVERIFY(shortcuts != nullptr);
    shortcuts->removeButton(QStringLiteral("open"), 0)->click();
    QVERIFY(shortcuts->shownKeys(QStringLiteral("open")).isEmpty());
    for (CSettingsSection* page : {static_cast<CSettingsSection*>(general), static_cast<CSettingsSection*>(formats), static_cast<CSettingsSection*>(shortcuts)})
        page->save();
    settings.sync();
    QCOMPARE(settings.allKeys(), kept);
    QCOMPARE(QLocale(), locale);
    // A second window starts as the first did.
    SampleSettingsWindow other(&settings);
    QCOMPARE(qobject_cast<CGeneralSection*>(other.page(4))->scaleText()->text(), QStringLiteral("100%"));
    QCOMPARE(qobject_cast<CKeyboardShortcutsSection*>(other.page(6))->shownKeys(QStringLiteral("open")).size(), 1);
}

void TestUiThemeEditor::aClickOnTheDividerShowsTheWindowSeparator()
{
    QSettings settings(m_folder.filePath(QStringLiteral("divider.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
    editor.show();
    settingsWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    QListWidget* list = settingsWindow.sectionList();
    QTest::mouseClick(list->viewport(), Qt::LeftButton, {}, list->visualItemRect(list->item(4)).center());
    QCOMPARE(settingsWindow.currentSection(), 0);
    QVERIFY(editor.showsClickedItem());
    QVERIFY(isFramed(editor.roleLabel(ColourRole::WindowSeparator)));
    QVERIFY(!isFramed(editor.roleLabel(ColourRole::SidebarBackground)));
}

void TestUiThemeEditor::theViewMenuBringsBackTheSampleWindows()
{
    QSettings settings(m_folder.filePath(QStringLiteral("buttons.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    editor.setSampleWindows(&mainWindow, &settingsWindow);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // Closed: opened again.
    QVERIFY(!mainWindow.isVisible() && !settingsWindow.isVisible());
    menuItem(editor, "Main window")->trigger();
    QVERIFY(mainWindow.isVisible());
    menuItem(editor, "Preferences window")->trigger();
    QVERIFY(settingsWindow.isVisible());
    mainWindow.close();
    QVERIFY(!mainWindow.isVisible());
    menuItem(editor, "Main window")->trigger();
    QVERIFY(mainWindow.isVisible());
    // Open: to the front.
    menuItem(editor, "Preferences window")->trigger();
    QTRY_VERIFY(settingsWindow.isActiveWindow());
    menuItem(editor, "Main window")->trigger();
    QTRY_VERIFY(mainWindow.isActiveWindow());
}

void TestUiThemeEditor::closingTheEditorClosesTheProgram()
{
    QSettings settings(m_folder.filePath(QStringLiteral("close.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    editor.setSampleWindows(&mainWindow, &settingsWindow);
    editor.show();
    settingsWindow.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QVERIFY(editor.close());
    QVERIFY(!editor.isVisible() && !mainWindow.isVisible() && !settingsWindow.isVisible());
    // No window is left open, so Qt ends the program (its last window closed; a test runs without Qt's event loop,
    // which alone tells it).
    for (QWindow* window : QGuiApplication::topLevelWindows())
        QVERIFY2(!window->isVisible() || window->type() == Qt::ToolTip, qPrintable(window->title()));
}

void TestUiThemeEditor::changesNotSavedAreAskedAboutOnClosing()
{
    QSettings settings(m_folder.filePath(QStringLiteral("unsaved.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    editor.setSampleWindows(&mainWindow, &settingsWindow);
    editor.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QVERIFY(!editor.hasUnsavedChanges());
    changeAColour(editor);
    QVERIFY(editor.hasUnsavedChanges());
    const QString question = QStringLiteral("Save the changes to the UI theme?");
    {
        // Cancel: the program stays open.
        Answers answers({QStringLiteral("cancel")});
        QVERIFY(!editor.close());
        QCOMPARE(answers.asked, QStringList({question}));
        QVERIFY(editor.isVisible() && mainWindow.isVisible());
    }
    {
        // Save, and the file dialog cancelled: stays open.
        Answers answers({QStringLiteral("save"), QStringLiteral("no-file")});
        QVERIFY(!editor.close());
        QCOMPARE(answers.asked, QStringList({question, QStringLiteral("file dialog")}));
        QVERIFY(editor.isVisible() && mainWindow.isVisible());
    }
#ifndef Q_OS_WIN  // the rights of folders are other ones on Windows
    {
        // Save, and the save fails (a folder that cannot be written to): told why, and stays open.
        const QString locked = m_folder.filePath(QStringLiteral("locked"));
        QVERIFY(QDir().mkpath(locked));
        QVERIFY(QFile::setPermissions(locked, QFileDevice::ReadOwner | QFileDevice::ExeOwner));
        Answers answers({QStringLiteral("save"), QStringLiteral("file:") + locked + QStringLiteral("/theme.ini"),
                         QStringLiteral("ok")});
        QVERIFY(!editor.close());
        QCOMPARE(answers.asked.size(), 3);
        QVERIFY(editor.isVisible() && mainWindow.isVisible());
        QVERIFY(editor.hasUnsavedChanges());
    }
#endif
    {
        // Save, and saved: the program closes, the file holds the theme.
        const QString file = m_folder.filePath(QStringLiteral("saved-theme.json"));
        Answers answers({QStringLiteral("save"), QStringLiteral("file:") + file});
        QVERIFY(editor.close());
        QVERIFY(QFile::exists(file));
        QVERIFY(!editor.isVisible() && !mainWindow.isVisible());
    }
    // Don't save: the program closes, nothing saved.
    editor.show();
    pickColour(firstRolePatch(editor), QColor(0x65, 0x43, 0x21));
    Answers answers({QStringLiteral("dont-save")});
    QVERIFY(editor.close());
    QCOMPARE(answers.asked, QStringList({question}));
    QVERIFY(!editor.isVisible());
}

void TestUiThemeEditor::theBaseColoursStandInSevenGroups()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    QCoreApplication::processEvents();
    QStringList titles;
    for (QGroupBox* box : editor.findChildren<QGroupBox*>())
        titles.append(box->title());
    QCOMPARE(titles, QStringList({QStringLiteral("Shades"), QStringLiteral("Gradients"), QStringLiteral("Lines"), QStringLiteral("Text"),
                                  QStringLiteral("Messages"), QStringLiteral("Links"), QStringLiteral("Accent")}));
    QGroupBox* messages = editor.findChildren<QGroupBox*>().at(4);
    QStringList messageNames;
    for (QLabel* label : messages->findChildren<QLabel*>()) {
        if (!label->text().startsWith(QLatin1Char('#')))
            messageNames.append(label->text());
    }
    QCOMPARE(messageNames, QStringList({QStringLiteral("Information"), QStringLiteral("Question"), QStringLiteral("Success"),
                                        QStringLiteral("Warning"), QStringLiteral("Critical")}));
    QStringList lineNames;
    for (QLabel* label : editor.findChildren<QGroupBox*>().at(2)->findChildren<QLabel*>()) {
        if (!label->text().startsWith(QLatin1Char('#')))
            lineNames.append(label->text());
    }
    QCOMPARE(lineNames, QStringList({QStringLiteral("Line soft"), QStringLiteral("Line"), QStringLiteral("Line strong")}));
    // Base colours have no tick box; the gradient is one row with two patches, top first.
    QVERIFY(editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).isEmpty());
    QGroupBox* first = editor.findChildren<QGroupBox*>().at(0);
    QStringList names;
    for (QLabel* label : first->findChildren<QLabel*>()) {
        if (!label->text().startsWith(QLatin1Char('#')))
            names.append(label->text());
    }
    QCOMPARE(names, QStringList({QStringLiteral("Shadow"), QStringLiteral("Secluded"), QStringLiteral("Subdued"),
                                 QStringLiteral("Background"), QStringLiteral("Neutral"), QStringLiteral("Featured"),
                                 QStringLiteral("Highlight")}));
    QCOMPARE(first->findChildren<QPushButton*>().size(), 7);
    QGroupBox* gradients = editor.findChildren<QGroupBox*>().at(1);
    QStringList gradientNames;
    QStringList gradientValues;
    for (QLabel* label : gradients->findChildren<QLabel*>())
        (label->text().startsWith(QLatin1Char('#')) ? gradientValues : gradientNames).append(label->text());
    QCOMPARE(gradientNames, QStringList({QStringLiteral("Gradient"), QStringLiteral("Gradient pressed"), QStringLiteral("Gradient disabled")}));
    QCOMPARE(gradients->findChildren<QPushButton*>().size(), 6);
    QStringList wanted;
    for (const BaseColour base : {BaseColour::GradientTop, BaseColour::GradientBottom, BaseColour::GradientPressedTop,
                                  BaseColour::GradientPressedBottom, BaseColour::GradientDisabledTop, BaseColour::GradientDisabledBottom})
        wanted.append(ColourTable::dark().base(base).name());
    QCOMPARE(gradientValues, wanted);
}

void TestUiThemeEditor::aRowsTickBoxChoosesItsOwnColoursOrItsBase()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    ColourTable shown = themeOf4071(true);
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ButtonPressed));
    QCoreApplication::processEvents();
    // Pressed has its own colour in the dark theme: ticked.
    QPushButton* pressed = patchesBeside(editor, editor.roleLabel(ColourRole::ButtonPressed)).at(0);
    QCheckBox* box = tickBoxOf(pressed);
    QVERIFY(box->isChecked());
    QVERIFY(pressed->isEnabled());
    // Not ticked: it follows the gradient of a pressed button, and its dropdown says so in place of the patches.
    box->setChecked(false);
    QCOMPARE(shown.colour(ColourRole::ButtonPressed), shown.base(BaseColour::GradientPressedTop));
    QVERIFY(!shown.ownColour(ColourRole::ButtonPressed).isValid());
    QVERIFY(editor.roleLabel(ColourRole::ButtonPressed)->isEnabled());
    QWidget* pressedName = editor.roleLabel(ColourRole::ButtonPressed);
    QCOMPARE(followsText(pressedName), QStringLiteral("Gradient pressed"));
    QVERIFY(pickersBeside(pressedName).at(0)->isVisible() && !pressed->isVisible());
    // Ticked again: it starts on what it shows, no jump.
    box->setChecked(true);
    QCOMPARE(shown.ownColour(ColourRole::ButtonPressed), shown.base(BaseColour::GradientPressedTop));
    QVERIFY(!pickersBeside(pressedName).at(0)->isVisible() && pressed->isVisible());
    // The gradient of the button: one row, top then bottom, following the gradient base colours.
    QWidget* gradient = editor.roleLabel(ColourRole::ButtonTop);
    QCOMPARE(editor.roleLabel(ColourRole::ButtonBottom), gradient);
    QCOMPARE(qobject_cast<QLabel*>(gradient)->text(), QStringLiteral("Button (ButtonText, ButtonTop, ButtonBottom, ButtonBorder)"));
    QStringList tips;
    for (QPushButton* patch : editor.findChildren<QPushButton*>()) {
        if (patch->toolTip() == QStringLiteral("Top colour") || patch->toolTip() == QStringLiteral("Bottom colour"))
            tips.append(patch->toolTip());
    }
    // The gradients of Button, Button pressed and Button disabled.
    QCOMPARE(tips, QStringList({QStringLiteral("Top colour"), QStringLiteral("Bottom colour"), QStringLiteral("Top colour"),
                                QStringLiteral("Bottom colour"), QStringLiteral("Top colour"), QStringLiteral("Bottom colour")}));
    // On load, ticked exactly where the file has an own colour.
    ColourTable saved = themeOf4071(true);
    for (int i = 0; i < chrono::colourRoleCount; ++i)
        saved.setColour(static_cast<ColourRole>(i), QColor());
    saved.setColour(ColourRole::ButtonBorder, QColor(0x10, 0x20, 0x30));
    const QString file = m_folder.filePath(QStringLiteral("one-own.json"));
    QString problem;
    QVERIFY(chrono::saveUiTheme(file, saved, QStringLiteral("test"), QStringLiteral("1"), &problem));
    QVERIFY2(editor.load(file, &problem), qPrintable(problem));
    QStringList ticked;
    for (QCheckBox* one : editor.findChildren<QCheckBox*>(QStringLiteral("ownColours"))) {
        if (one->isChecked())
            ticked.append(QStringLiteral("ticked"));
    }
    QCOMPARE(ticked.size(), 1);
    QVERIFY(tickBoxOf(patchesBeside(editor, editor.roleLabel(ColourRole::ButtonBorder)).at(0))->isChecked());
}

void TestUiThemeEditor::aSunkenFrameHasTheFrameColoursAndOpensFrames()
{
    QSettings settings(m_folder.filePath(QStringLiteral("frames.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
    editor.show();
    settingsWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    QLabel* panel = nullptr;
    for (QLabel* label : settingsWindow.findChildren<QLabel*>()) {
        if (label->text() == QStringLiteral("A sunken panel"))
            panel = label;
    }
    QVERIFY(panel != nullptr);
    QTRY_VERIFY(panel->isVisible());
    // Sunken: dark at the top and left, light at the bottom and right, whole pixels.
    ColourTable colours = ColourTable::dark();
    colours.setColour(ColourRole::FrameLight, QColor(0xff, 0x00, 0x00));
    colours.setColour(ColourRole::FrameDark, QColor(0x00, 0x00, 0xff));
    chrono::useColours(colours);
    const QImage image = panel->grab().toImage();
    const int right = image.width() - 1;
    const int bottom = image.height() - 1;
    QCOMPARE(image.pixelColor(image.width() / 2, 0), QColor(0x00, 0x00, 0xff));
    QCOMPARE(image.pixelColor(0, image.height() / 2), QColor(0x00, 0x00, 0xff));
    QCOMPARE(image.pixelColor(image.width() / 2, bottom), QColor(0xff, 0x00, 0x00));
    QCOMPARE(image.pixelColor(right, image.height() / 2), QColor(0xff, 0x00, 0x00));
    chrono::useColours(ColourTable::dark());
    // Unticked, they follow Line soft and Shadow; the light side has a colour of its own in both themes (D-044).
    ColourTable unticked = themeOf4071(true);
    unticked.setColour(ColourRole::FrameLight, QColor());
    QCOMPARE(unticked.colour(ColourRole::FrameLight), unticked.base(BaseColour::LineSoft));
    QCOMPARE(themeOf4071(false).colour(ColourRole::FrameDark), themeOf4071(false).base(BaseColour::Shadow));
    QVERIFY(themeOf4071(true).ownColour(ColourRole::FrameLight).isValid());
    // A click on it shows the rows of Frames, from the base colours too, with both highlighted.
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    QTest::mouseClick(panel, Qt::LeftButton, {}, QPoint(1, panel->height() / 2));
    QVERIFY(editor.showsClickedItem());
    QStringList headings;
    for (const QLabel* heading : editor.findChildren<QLabel*>(QStringLiteral("clickedItemGroup")))
        headings.append(heading->text());
    QCOMPARE(headings.last(), QStringLiteral("Frames"));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::FrameLight)));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::FrameDark)));
}

void TestUiThemeEditor::theDialogsShowTheirIconsInTheMessagesColours()
{
    QSettings settings(m_folder.filePath(QStringLiteral("dialogs.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow, &settingsWindow});
    editor.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    ColourTable colours = ColourTable::dark();
    const QList<std::tuple<QString, CDialogBox::Type, BaseColour, QColor>> kinds{
        {QStringLiteral("&Information..."), CDialogBox::Type::Information, BaseColour::Information, QColor(0x10, 0x20, 0x30)},
        {QStringLiteral("&Question..."), CDialogBox::Type::Confirmation, BaseColour::Question, QColor(0x40, 0x50, 0x60)},
        {QStringLiteral("&Discard..."), CDialogBox::Type::Confirmation, BaseColour::Question, QColor(0x40, 0x50, 0x60)},
        {QStringLiteral("&Warning..."), CDialogBox::Type::Warning, BaseColour::Warning, QColor(0x70, 0x80, 0x90)},
        {QStringLiteral("&Critical..."), CDialogBox::Type::Critical, BaseColour::Critical, QColor(0xa0, 0xb0, 0xc0)}};
    for (const auto& [name, icon, base, colour] : kinds)
        colours.setBase(base, colour);
    chrono::useColours(colours);
    QMenu* dialogs = nullptr;
    for (QAction* menu : mainWindow.menuBar()->actions()) {
        if (menu->text() == QStringLiteral("&Dialogs"))
            dialogs = menu->menu();
    }
    QVERIFY(dialogs != nullptr);
    QStringList names;
    for (QAction* action : dialogs->actions())
        names << action->text();
    QCOMPARE(names, QStringList({QStringLiteral("&Information..."), QStringLiteral("&Question..."),
                                 QStringLiteral("&Discard..."), QStringLiteral("&Warning..."),
                                 QStringLiteral("&Critical...")}));
    // The message buttons: the same five in the same order, left to right, each opening its kind.
    QPushButton* first = nullptr;
    for (QPushButton* button : mainWindow.findChildren<QPushButton*>()) {
        if (button->text() == QStringLiteral("Information..."))
            first = button;
    }
    QVERIFY(first != nullptr);
    QList<QPushButton*> row = first->parentWidget()->findChildren<QPushButton*>(Qt::FindDirectChildrenOnly);
    std::sort(row.begin(), row.end(), [](QPushButton* a, QPushButton* b) { return a->x() < b->x(); });
    QStringList buttonNames;
    for (QPushButton* button : row)
        buttonNames << button->text();
    QCOMPARE(buttonNames, QStringList({QStringLiteral("Information..."), QStringLiteral("Question..."),
                                       QStringLiteral("Discard..."), QStringLiteral("Warning..."),
                                       QStringLiteral("Critical...")}));
    const QStringList boxNames{QStringLiteral("sampleMessageInformation"), QStringLiteral("sampleMessageQuestion"),
                               QStringLiteral("sampleMessageDiscard"), QStringLiteral("sampleMessageWarning"),
                               QStringLiteral("sampleMessageCritical")};
    for (int i = 0; i < row.size(); ++i) {
        row.at(i)->click();
        auto* box = mainWindow.findChild<CDialogBox*>(boxNames.at(i));
        QVERIFY(box != nullptr);
        QCOMPARE(box->type(), std::get<1>(kinds.at(i)));
        // Only Discard... asks with three buttons.
        QCOMPARE(box->buttons().size() == 3, i == 2);
        const QPointer<CDialogBox> gone(box);
        box->close();
        QTRY_VERIFY(gone.isNull());
    }
    for (const auto& [name, icon, base, colour] : kinds) {
        // Each opens a real message box of its kind, its icon in its Messages colour; a click on the icon opens
        // the base colours with that colour highlighted.
        CDialogBox::Type shownIcon = CDialogBox::Type::Generic;
        QColor drawn;
        bool highlighted = false;
        for (QAction* action : dialogs->actions()) {
            if (action->text() == name)
                action->trigger();
        }
        {
            CDialogBox* box = nullptr;
            for (CDialogBox* open : mainWindow.findChildren<CDialogBox*>()) {
                if (open->isVisible())
                    box = open;
            }
            QVERIFY(box != nullptr);
            shownIcon = box->type();
            auto* iconLabel = box->findChild<QLabel*>(QStringLiteral("qt_msgboxex_icon_label"));
            const QImage image = iconLabel->pixmap().toImage();
            // Inside the circle or the triangle, above the white mark.
            drawn = image.pixelColor(image.width() / 2, image.height() * 4 / 24);
            editor.findChild<QListWidget*>()->setCurrentRow(1);
            QTest::mouseClick(iconLabel, Qt::LeftButton, {}, iconLabel->rect().center());
            highlighted = editor.openGroup() == 0 && editor.baseLabel(base) != nullptr
                && isFramed(editor.baseLabel(base));
            const QPointer<CDialogBox> gone(box);
            box->close();
            QTRY_VERIFY(gone.isNull());
        }
        QCOMPARE(shownIcon, icon);
        QCOMPARE(drawn, colour);
        QVERIFY(highlighted);
    }
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::aFoundRowIsFramedAtTheSameHeight()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const ColourRole role = ColourRole::ScrollbarHandle;
    QVERIFY(!themeOf4071(true).ownColour(role).isValid());
    // Not found: no frame. The height of its name and of the list of groups, without a frame.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(role));
    QCoreApplication::processEvents();
    QWidget* name = editor.roleLabel(role);
    QVERIFY(!isFramed(name));
    const QFont font = name->font();
    const int nameHeight = name->height();
    const int listHeight = editor.findChild<QListWidget*>()->height();
    // Found: framed in grey while it follows its base colour, with no fill and the same text.
    editor.showRoles({role});
    QCoreApplication::processEvents();
    name = editor.roleLabel(role);
    QVERIFY(isFramed(name));
    QCOMPARE(name->property("frame").value<QColor>(), chrono::coloursOf(&editor).base(BaseColour::Line));
    QVERIFY(!name->autoFillBackground());
    QCOMPARE(name->font(), font);
    QCOMPARE(name->height(), nameHeight);
    QCOMPARE(editor.findChild<QListWidget*>()->height(), listHeight);
    // The frame lies inside the name: its edge pixels are the frame colour.
    const QImage image = name->grab().toImage();
    QCOMPARE(image.pixelColor(image.width() / 2, image.height() - 1), chrono::coloursOf(&editor).base(BaseColour::Line));
    // Ticked: blue (Accent).
    QCheckBox* tick = nullptr;
    const int middle = name->mapTo(&editor, name->rect().center()).y();
    for (QCheckBox* box : editor.findChildren<QCheckBox*>(QStringLiteral("ownColours"))) {
        if (qAbs(box->mapTo(&editor, box->rect().center()).y() - middle) < name->height())
            tick = box;
    }
    QVERIFY(tick != nullptr);
    tick->setChecked(true);
    QCOMPARE(name->property("frame").value<QColor>(), chrono::coloursOf(&editor).base(BaseColour::Accent));
    QCOMPARE(name->height(), nameHeight);
}

void TestUiThemeEditor::aSelectedRowIsGreyAndTheFocusedRowBlue()
{
    QSettings settings(m_folder.filePath(QStringLiteral("selected.ini")), QSettings::IniFormat);
    // The theme on the program, as main() puts it at the start.
    chrono::useColours(ColourTable::dark());
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    // A selected row that is not the blue row: flat grey without a border (D-034), the text in the list's own colour.
    QTreeWidgetItem* selected = tree->findItems(QStringLiteral("192.0.2.31"), Qt::MatchExactly | Qt::MatchRecursive, 0).constFirst();
    QVERIFY(selected->isSelected());
    const chrono::ColourTable& colours = chrono::coloursOf(tree);
    QTest::mouseMove(window.statusBar(), QPoint(2, 2));
    QCoreApplication::processEvents();
    const QRect row = tree->visualItemRect(selected);
    const int x = tree->viewport()->width() - 4;
    QImage image = tree->viewport()->grab().toImage();
    QCOMPARE(image.pixelColor(x, row.center().y()), colours.colour(ColourRole::SelectedFill));
    QCOMPARE(image.pixelColor(x, row.top()), colours.colour(ColourRole::SelectedFill));
    QCOMPARE(image.pixelColor(x, row.bottom()), colours.colour(ColourRole::SelectedFill));
    // Also the panel under the branches, left of the first column.
    QCOMPARE(image.pixelColor(row.left() / 2, row.center().y()), colours.colour(ColourRole::SelectedFill));
    QCOMPARE(image.pixelColor(0, row.center().y()), colours.colour(ColourRole::SelectedFill));
    QCOMPARE(image.pixelColor(row.left(), row.center().y()), colours.colour(ColourRole::SelectedFill));
    // The editor points to Selected for it, a row of "Lists".
    QVERIFY(roleGroups().at(groupOf(ColourRole::SelectedFill) - 1).name == QStringLiteral("Lists"));
    // Selected and Hover have one colour each, the fill.
    QCOMPARE(rowOf(ColourRole::SelectedFill).roles(), QList<ColourRole>{ColourRole::SelectedFill});
    QCOMPARE(rowOf(ColourRole::HoverFill).roles(), QList<ColourRole>{ColourRole::HoverFill});
    // The blue row, 192.0.2.20, without the focus: the selection blue (D-029).
    QVERIFY(!tree->hasFocus());
    QCOMPARE(tree->currentItem()->text(0), QStringLiteral("192.0.2.20"));
    const QRect blue = tree->visualItemRect(tree->currentItem());
    image = tree->viewport()->grab().toImage();
    QCOMPARE(image.pixelColor(x, blue.center().y()), colours.colour(ColourRole::SelectionBackground));
    QCOMPARE(image.pixelColor(blue.left() / 2, blue.center().y()), colours.colour(ColourRole::SelectionBackground));
}

void TestUiThemeEditor::aMenuIsExactlyTheMenuBackground()
{
    for (const ColourTable& colours : {ColourTable::dark(), ColourTable::light()}) {
        chrono::useColours(colours);
        QMenu menu;
        menu.addAction(QStringLiteral("One"));
        menu.addAction(QStringLiteral("Two"));
        menu.popup(QPoint(50, 50));
        QVERIFY(QTest::qWaitForWindowExposed(&menu));
        const QImage image = menu.grab().toImage();
        // The panel in exactly the menu background, not made lighter, with the outline of every menu frame.
        QCOMPARE(image.pixelColor(3, 3), colours.colour(ColourRole::MenuBackground));
        QCOMPARE(image.pixelColor(image.width() - 4, image.height() - 4), colours.colour(ColourRole::MenuBackground));
        QCOMPARE(image.pixelColor(0, image.height() / 2), colours.colour(ColourRole::GroupBorder));
    }
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::theToolbarAndTheTabsAreFlatInTheirOwnColours()
{
    for (const ColourTable& colours : {ColourTable::dark(), ColourTable::light()}) {
        chrono::useColours(colours);
        QSettings settings(m_folder.filePath(QStringLiteral("flat.ini")), QSettings::IniFormat);
        SampleMainWindow window(settings);
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        // The toolbar: one colour from top to bottom, and the window separator line below it.
        auto* bar = window.findChild<QToolBar*>();
        const QImage toolbar = bar->grab().toImage();
        const int x = toolbar.width() - 5;
        for (int y = 0; y < toolbar.height() - 1; ++y)
            QCOMPARE(toolbar.pixelColor(x, y), colours.colour(ColourRole::ToolbarBackground));
        QCOMPARE(toolbar.pixelColor(x, toolbar.height() - 1), colours.colour(ColourRole::WindowSeparator));
        // The tabs: each one colour inside its outline, which has the frame colour of the tab page.
        auto* tabs = window.findChild<QTabWidget*>()->tabBar();
        QVERIFY(tabs->count() >= 2);
        const QImage image = tabs->grab().toImage();
        for (int i = 0; i < 2; ++i) {
            const QRect tab = tabs->tabRect(i);
            const bool selected = i == tabs->currentIndex();
            const int top = selected ? tab.top() : tab.top() + 2;
            QCOMPARE(image.pixelColor(tab.left() + 3, top), colours.colour(ColourRole::GroupBorder));
            // Where two tabs meet there is one line: the right line of the tab on the left.
            const int edge = i == 0 ? tab.left() : tab.left() - 1;
            QCOMPARE(image.pixelColor(edge, tab.center().y()), colours.colour(ColourRole::GroupBorder));
            const ColourRole fill = selected ? ColourRole::SelectedTab : ColourRole::Tab;
            for (int y = top + 1; y < tab.bottom() - 1; ++y)
                QCOMPARE(image.pixelColor(tab.left() + 3, y), colours.colour(fill));
        }
    }
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::theButtonsHaveNoBackgroundOfTheirOwn()
{
    // The row "Button": its text, its gradient and its border, no background of the text.
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ButtonText));
    QCoreApplication::processEvents();
    QCOMPARE(qobject_cast<QLabel*>(editor.roleLabel(ColourRole::ButtonText))->text(), QStringLiteral("Button (ButtonText, ButtonTop, ButtonBottom, ButtonBorder)"));
    // An older theme file that still holds a button background loads; the value is ignored.
    const QString file = m_folder.filePath(QStringLiteral("old-button.ini"));
    QString problem;
    QFile old(file);
    QVERIFY(old.open(QIODevice::WriteOnly | QIODevice::Text));
    old.write("[ui-theme]\ntheme = dark\nown.button_background = #123456\n");
    old.close();
    const std::optional<ColourTable> loaded = chrono::loadUiTheme(file, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QCOMPARE(loaded->palette().color(QPalette::Button), loaded->base(BaseColour::Neutral));
}

void TestUiThemeEditor::aDisabledIconIsItsShapeInTheDisabledTextColour()
{
    for (const ColourTable& colours : {ColourTable::dark(), ColourTable::light()}) {
        chrono::useColours(colours);
        const QColor disabled = colours.colour(ColourRole::TextDisabled);
        // The (i), a toolbar icon and a message box icon: every pixel of the shape in the one colour, none calculated.
        const QList<QIcon> icons{chrono::toolbarIcon(QStringLiteral("message-information")),
                                 chrono::toolbarIcon(QStringLiteral("folder-new")),
                                 chrono::toolbarIconIn(QStringLiteral("message-information"), colours.base(BaseColour::Information))};
        for (const QIcon& icon : icons) {
            const QImage image = icon.pixmap(QSize(24, 24), QIcon::Disabled).toImage().convertToFormat(QImage::Format_ARGB32);
            int shape = 0;
            for (int y = 0; y < image.height(); ++y) {
                for (int x = 0; x < image.width(); ++x) {
                    const QColor pixel = image.pixelColor(x, y);
                    if (pixel.alpha() == 0)
                        continue;
                    ++shape;
                    if (pixel.alpha() == 255)
                        QCOMPARE(pixel, disabled);
                }
            }
            QVERIFY(shape > 0);
        }
    }
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::aRowIsARowFocusedOrUnderTheMouse()
{
    chrono::useColours(ColourTable::dark());
    const ColourTable colours = ColourTable::dark();
    const QColor blue = colours.colour(ColourRole::SelectionBackground);
    // A list: the focused row is flat blue from top to bottom, no focus box of Qt's.
    QListWidget list;
    list.addItems({QStringLiteral("one"), QStringLiteral("two"), QStringLiteral("three")});
    list.resize(200, 120);
    list.show();
    QVERIFY(QTest::qWaitForWindowExposed(&list));
    list.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&list));
    list.setFocus();
    list.setCurrentRow(1);
    QImage image = list.viewport()->grab().toImage();
    const QRect item = list.visualItemRect(list.item(1));
    for (int y = item.top(); y <= item.bottom(); ++y) {
        QCOMPARE(image.pixelColor(item.right() - 3, y), blue);
        QCOMPARE(image.pixelColor(item.left(), y), blue);
    }
    // The sample tree: the focused row is flat blue in every column and in the indent, also in the first column.
    QSettings settings(m_folder.filePath(QStringLiteral("row.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    QTreeWidgetItem* selected = tree->selectedItems().at(0);
    tree->scrollToItem(selected);
    tree->setFocus();
    QVERIFY(QTest::qWaitFor([tree] { return tree->hasFocus(); }));
    tree->setCurrentItem(selected, 0, QItemSelectionModel::NoUpdate);
    const QRect row = tree->visualItemRect(selected);
    image = tree->viewport()->grab().toImage();
    for (int y = row.top(); y <= row.bottom(); ++y) {
        QCOMPARE(image.pixelColor(row.left() / 2, y), blue);
        QCOMPARE(image.pixelColor(row.left() + 1, y), blue);
        QCOMPARE(image.pixelColor(tree->viewport()->width() - 4, y), blue);
    }
    // Another row focused, the mouse on the selected row: Hover around the whole row.
    tree->setCurrentItem(tree->itemBelow(selected), 0, QItemSelectionModel::NoUpdate);
    QTest::mouseMove(tree->viewport(), QPoint(tree->viewport()->width() - 20, row.center().y()));
    QVERIFY(QTest::qWaitFor([tree, row] {
        const QImage now = tree->viewport()->grab().toImage();
        return now.pixelColor(tree->viewport()->width() - 4, row.center().y()) == ColourTable::dark().colour(ColourRole::HoverFill);
    }));
    image = tree->viewport()->grab().toImage();
    QCOMPARE(image.pixelColor(row.left() / 2, row.center().y()), colours.colour(ColourRole::HoverFill));
    QCOMPARE(image.pixelColor(row.left() + 1, row.center().y()), colours.colour(ColourRole::HoverFill));
    QCOMPARE(image.pixelColor(tree->viewport()->width() - 4, row.top()), colours.colour(ColourRole::HoverFill));
    QCOMPARE(image.pixelColor(0, row.center().y()), colours.colour(ColourRole::HoverFill));
    // The mouse elsewhere: the row is the grey of Selected again.
    QTest::mouseMove(tree->viewport(), QPoint(tree->viewport()->width() - 20, row.center().y() + 3 * row.height()));
    QVERIFY(QTest::qWaitFor([tree, row] {
        const QImage now = tree->viewport()->grab().toImage();
        return now.pixelColor(tree->viewport()->width() - 4, row.center().y()) == ColourTable::dark().colour(ColourRole::SelectedFill);
    }));
}

void TestUiThemeEditor::aClickOnAnyCellMakesTheWholeRowBlue()
{
    chrono::useColours(ColourTable::dark());
    const QColor blue = ColourTable::dark().colour(ColourRole::SelectionBackground);
    QSettings settings(m_folder.filePath(QStringLiteral("cell.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    // The owner's row: a device, not a group heading that spans the columns.
    const QList<QTreeWidgetItem*> found =
        tree->findItems(QStringLiteral("192.0.2.20"), Qt::MatchExactly | Qt::MatchRecursive, 0);
    QCOMPARE(found.size(), 1);
    QTreeWidgetItem* item = found.constFirst();
    tree->scrollToItem(item);
    // The blue row of the fixed tree; the list has no focus.
    QVERIFY(!tree->hasFocus());
    // A click on the last column, not the first. What the screen shows after the one paint the click causes, with
    // no wait for any later one: the whole row blue at once, its indent included.
    const int last = tree->columnCount() - 1;
    QVERIFY(last > 0);
    const QRect cell = tree->visualRect(tree->indexFromItem(item, last));
    QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, cell.center());
    QCoreApplication::sendPostedEvents();
    QCoreApplication::processEvents();
    QVERIFY(!tree->hasFocus());
    QCOMPARE(tree->currentItem(), item);
    const QImage screen = window.screen()->grabWindow(window.winId()).toImage();
    const QRect row = tree->visualItemRect(item);
    QList<int> places{row.left() / 2};
    for (int column = 0; column <= last; ++column)
        places << tree->visualRect(tree->indexFromItem(item, column)).right() - 2;
    for (const int x : places) {
        for (int y = row.top() + 1; y < row.bottom(); ++y)
            QCOMPARE(screen.pixelColor(tree->viewport()->mapTo(&window, QPoint(x, y))), blue);
    }
}

void TestUiThemeEditor::theFocusedRowStaysBlueWhateverHappens()
{
    chrono::useColours(ColourTable::dark());
    const QColor blue = ColourTable::dark().colour(ColourRole::SelectionBackground);
    QSettings settings(m_folder.filePath(QStringLiteral("stays.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    QTreeWidgetItem* item = tree->findItems(QStringLiteral("192.0.2.20"), Qt::MatchExactly | Qt::MatchRecursive, 0).constFirst();
    tree->scrollToItem(item);
    const QRect first = tree->visualRect(tree->indexFromItem(item, 0));
    const QRect row = tree->visualItemRect(item);
    QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, first.center());
    QCoreApplication::processEvents();
    // The first column and the indent, on the screen, after each of these: always blue.
    const auto check = [&] {
        QCoreApplication::sendPostedEvents();
        QCoreApplication::processEvents();
        const QImage screen = window.screen()->grabWindow(window.winId()).toImage();
        for (const int x : {row.left() / 2, first.left() + 2, first.right() - 2})
            for (int y = row.top() + 1; y < row.bottom(); ++y)
                if (screen.pixelColor(tree->viewport()->mapTo(&window, QPoint(x, y))) != blue)
                    return false;
        return true;
    };
    QVERIFY(check());
    for (int round = 0; round < 3; ++round) {
        tree->viewport()->repaint();
        QVERIFY(check());
        QTest::mouseMove(tree->viewport(), first.center());
        QVERIFY(check());
        QTest::mouseMove(tree->viewport(), QPoint(first.center().x(), first.center().y() + 3 * first.height()));
        QVERIFY(check());
        QTest::mouseMove(tree->viewport(), QPoint(row.left() / 2, row.center().y()));
        QVERIFY(check());
        QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, tree->visualRect(tree->indexFromItem(item, 1)).center());
        QVERIFY(check());
        QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, first.center());
        QVERIFY(check());
        window.tabs()->setFocus();
        QCoreApplication::processEvents();
        tree->setFocus();
        QVERIFY(check());
    }
}

void TestUiThemeEditor::theFocusedRowHasNoFocusFrame()
{
    chrono::useColours(ColourTable::dark());
    const QColor blue = ColourTable::dark().colour(ColourRole::SelectionBackground);
    QSettings settings(m_folder.filePath(QStringLiteral("noframe.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    QTreeWidgetItem* item = tree->findItems(QStringLiteral("192.0.2.20"), Qt::MatchExactly | Qt::MatchRecursive, 0).constFirst();
    tree->scrollToItem(item);
    const int last = tree->columnCount() - 1;
    QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, tree->visualRect(tree->indexFromItem(item, last)).center());
    QCoreApplication::sendPostedEvents();
    QCoreApplication::processEvents();
    QVERIFY(!tree->hasFocus());
    // The top and bottom line of the focused row, in every column and the indent: the flat blue, no frame of another
    // colour around the row.
    const QImage screen = window.screen()->grabWindow(window.winId()).toImage();
    const QRect row = tree->visualItemRect(item);
    QList<int> places{row.left() / 2};
    for (int column = 0; column <= last; ++column) {
        const QRect cell = tree->visualRect(tree->indexFromItem(item, column));
        places << cell.left() + 2 << cell.center().x() << cell.right() - 2;
    }
    for (const int x : places) {
        QCOMPARE(screen.pixelColor(tree->viewport()->mapTo(&window, QPoint(x, row.top()))), blue);
        QCOMPARE(screen.pixelColor(tree->viewport()->mapTo(&window, QPoint(x, row.bottom()))), blue);
    }
}

void TestUiThemeEditor::inRowModeEveryCellHasTheStateOfItsRow()
{
    chrono::useColours(ColourTable::dark());
    const ColourTable colours = ColourTable::dark();
    QSettings settings(m_folder.filePath(QStringLiteral("rowmode.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    QTreeWidgetItem* item = tree->findItems(QStringLiteral("192.0.2.20"), Qt::MatchExactly | Qt::MatchRecursive, 0).constFirst();
    QVERIFY(item->isSelected());
    // The mouse off the row: an earlier check may have left it there.
    QTest::mouseMove(window.statusBar(), QPoint(2, 2));
    QCoreApplication::processEvents();
    // Each cell drawn as Qt would hand it over in cell mode, where only the last cell says it is focused: the cells still
    // all come out alike, in the state of the row.
    const auto cells = [tree, item] {
        QList<QColor> found;
        for (int column = 0; column < tree->columnCount(); ++column) {
            QStyleOptionViewItem option;
            option.initFrom(tree->viewport());
            option.state &= ~QStyle::State_MouseOver;  // this check is about the focus; Qt gives hover per row itself
            option.index = tree->indexFromItem(item, column);
            option.rect = tree->visualRect(option.index);
            option.state |= QStyle::State_Selected;
            if (column == tree->columnCount() - 1)
                option.state |= QStyle::State_HasFocus;
            QImage image(tree->viewport()->size(), QImage::Format_ARGB32);
            image.fill(Qt::black);
            QPainter painter(&image);
            tree->style()->drawControl(QStyle::CE_ItemViewItem, &option, &painter, tree);
            painter.end();
            found << image.pixelColor(option.rect.right() - 2, option.rect.center().y());
        }
        return found;
    };
    // The style's own rule, without the fixed tree's blue row shown with the focus anywhere.
    tree->setProperty("chronoShowsFocus", false);
    // The list without the focus: every cell grey, also the one that says it is focused.
    window.tabs()->setFocus();
    QVERIFY(QTest::qWaitFor([&window] { return window.tabs()->hasFocus(); }));
    for (const QColor& colour : cells())
        QCOMPARE(colour, colours.colour(ColourRole::SelectedFill));
    // The list with the focus and its current cell in this row: every cell blue.
    tree->setFocus();
    QVERIFY(QTest::qWaitFor([tree] { return tree->hasFocus(); }));
    tree->setCurrentItem(item, 0, QItemSelectionModel::NoUpdate);
    for (const QColor& colour : cells())
        QCOMPARE(colour, colours.colour(ColourRole::SelectionBackground));
}

void TestUiThemeEditor::inCellModeEachCellHasItsOwnState()
{
    chrono::useColours(ColourTable::dark());
    const ColourTable colours = ColourTable::dark();
    QTableWidget table(2, 3);
    table.setSelectionBehavior(QAbstractItemView::SelectItems);
    table.setSelectionMode(QAbstractItemView::ExtendedSelection);
    for (int row = 0; row < 2; ++row)
        for (int column = 0; column < 3; ++column)
            table.setItem(row, column, new QTableWidgetItem());
    table.setShowGrid(false);
    table.resize(400, 150);
    table.show();
    QVERIFY(QTest::qWaitForWindowExposed(&table));
    table.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&table));
    table.setFocus();
    QVERIFY(QTest::qWaitFor([&table] { return table.hasFocus(); }));
    // Two cells of the first row selected, the second of them the current cell.
    table.setCurrentCell(0, 0, QItemSelectionModel::ClearAndSelect);
    table.setCurrentCell(0, 1, QItemSelectionModel::Select);
    const QImage image = table.viewport()->grab().toImage();
    const QRect first = table.visualRect(table.model()->index(0, 0));
    const QRect current = table.visualRect(table.model()->index(0, 1));
    const QRect plain = table.visualRect(table.model()->index(0, 2));
    // The selected cell that is not the current one: grey on its own, its right edge included.
    QCOMPARE(image.pixelColor(first.center()), colours.colour(ColourRole::SelectedFill));
    QCOMPARE(image.pixelColor(first.right(), first.center().y()), colours.colour(ColourRole::SelectedFill));
    // The current cell: blue on its own, not the rest of its row.
    QCOMPARE(image.pixelColor(current.right() - 3, current.center().y()), colours.colour(ColourRole::SelectionBackground));
    QVERIFY(image.pixelColor(plain.center()) != colours.colour(ColourRole::SelectionBackground));
    QVERIFY(image.pixelColor(plain.center()) != colours.colour(ColourRole::SelectedFill));
}

void TestUiThemeEditor::theListHeaderHasThreeRows()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::HeaderTop));
    QCoreApplication::processEvents();
    // Header, Header alternate, Border: a text with the two colours of the gradient behind it, and one colour.
    const QStringList gradientRow{QStringLiteral("Foreground colour"), QStringLiteral("Top colour"), QStringLiteral("Bottom colour")};
    const std::tuple<ColourRole, QString, QStringList> rows[] = {
        {ColourRole::HeaderText, QStringLiteral("Header (HeaderText, HeaderTop, HeaderBottom)"), gradientRow},
        {ColourRole::HeaderAlternateText,
         QStringLiteral("Header alternate (HeaderAlternateText, HeaderAlternateTop, HeaderAlternateBottom)"), gradientRow},
        {ColourRole::HeaderBorder, QStringLiteral("Header border (HeaderBorder)"), {QStringLiteral("Border colour")}},
    };
    int below = -1;
    for (const auto& [role, title, tips] : rows) {
        QWidget* name = editor.roleLabel(role);
        QVERIFY(name != nullptr);
        QCOMPARE(qobject_cast<QLabel*>(name)->text(), title);
        QVERIFY(placeOf(editor, name).y() > below);
        below = placeOf(editor, name).y();
        QStringList shown;
        for (const QPushButton* patch : patchesBeside(editor, name))
            shown.append(patch->toolTip());
        QCOMPARE(shown, tips);
    }
    // One for each row of the section: the six of List above them.
    QCOMPARE(editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).size(), 9);
    // One tick box for the whole row: ticked, every colour of it is its own, as it was shown; not ticked, none is.
    QCheckBox* tick = tickBoxOf(patchesBeside(editor, editor.roleLabel(ColourRole::HeaderText)).at(0));
    QVERIFY(tick != nullptr && !tick->isChecked());
    const ColourTable before = editor.colours();
    tick->click();
    for (const ColourRole role : {ColourRole::HeaderText, ColourRole::HeaderTop, ColourRole::HeaderBottom})
        QCOMPARE(editor.colours().ownColour(role), before.colour(role));
    QVERIFY(!editor.colours().ownColour(ColourRole::HeaderAlternateTop).isValid());
    tick->click();
    QVERIFY(editor.colours() == before);
}

void TestUiThemeEditor::theHeaderToggleIsOnOrOff()
{
    ColourTable colours = ColourTable::dark();
    colours.setColour(ColourRole::HeaderText, QColor(0x01, 0xf0, 0x01));
    colours.setColour(ColourRole::HeaderTop, QColor(0x10, 0x10, 0x10));
    colours.setColour(ColourRole::HeaderBottom, QColor(0x10, 0x10, 0x10));
    colours.setColour(ColourRole::HeaderAlternateText, QColor(0x02, 0x02, 0xf0));
    colours.setColour(ColourRole::HeaderAlternateTop, QColor(0x60, 0x60, 0x60));
    colours.setColour(ColourRole::HeaderAlternateBottom, QColor(0x60, 0x60, 0x60));
    chrono::useColours(colours);
    const auto restore = qScopeGuard([] { chrono::useColours(ColourTable::dark()); });
    QSettings settings(m_folder.filePath(QStringLiteral("toggle.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    ColourEditorWindow editor(true);
    ClickToFind finder(&editor, {&window});
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    auto* tree = window.findChild<QTreeWidget*>();
    HeaderToggle* toggle = static_cast<ToggleHeader*>(tree->header())->toggle();
    const auto shows = [toggle](const QColor& back, const QColor& arrows) {
        const QImage image = toggle->grab().toImage();
        bool drawn = false;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
                drawn = drawn || image.pixelColor(x, y) == arrows;
        // The middle, between the two arrows: the outline under the mouse is at the edge.
        return image.pixelColor(image.width() / 2, image.height() / 2) == back && drawn;
    };
    const QList<ColourRole> off{ColourRole::HeaderText, ColourRole::HeaderTop, ColourRole::HeaderBottom};
    const QList<ColourRole> on{ColourRole::HeaderAlternateText, ColourRole::HeaderAlternateTop, ColourRole::HeaderAlternateBottom};
    // It starts off, in the header's colours; each click switches it. The colours after the click
    // are framed, all of them are listed.
    QVERIFY(shows(colours.colour(ColourRole::HeaderTop), colours.colour(ColourRole::HeaderText)));
    for (const bool switchedOn : {true, false}) {
        QTest::mouseClick(toggle, Qt::LeftButton);
        QVERIFY(switchedOn ? shows(colours.colour(ColourRole::HeaderAlternateTop), colours.colour(ColourRole::HeaderAlternateText))
                           : shows(colours.colour(ColourRole::HeaderTop), colours.colour(ColourRole::HeaderText)));
        QCOMPARE(editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text(),
                 QStringLiteral("Clicked item: Expand and collapse button"));
        for (const ColourRole role : off + on + QList<ColourRole>{ColourRole::HeaderBorder, ColourRole::FocusRing})
            QVERIFY(editor.shownRoles().contains(role));
        QVERIFY(!editor.shownRoles().contains(ColourRole::Icon));
        QCOMPARE(isFramed(editor.roleLabel(ColourRole::HeaderAlternateText)), switchedOn);
        QCOMPARE(isFramed(editor.roleLabel(ColourRole::HeaderText)), !switchedOn);
    }
    // The groups of the fixed showcase stay open (D-029); in any other tree, on is collapsed.
    QTest::mouseClick(toggle, Qt::LeftButton);
    QVERIFY(tree->topLevelItem(0)->isExpanded());
    SampleTree folding(true);
    QVERIFY(folding.topLevelItem(0)->isExpanded());
    for (const bool switchedOn : {true, false}) {
        static_cast<ToggleHeader*>(folding.header())->toggle()->click();
        QCOMPARE(folding.topLevelItem(0)->isExpanded(), !switchedOn);
    }
    // A click on a header section lists the header's text, not the button's.
    QTest::mouseClick(tree->header()->viewport(), Qt::LeftButton, {},
                      QPoint(tree->header()->sectionViewportPosition(1) + 5, tree->header()->height() / 2));
    for (const ColourRole role : off + QList<ColourRole>{ColourRole::HeaderBorder})
        QVERIFY(editor.shownRoles().contains(role));
    QVERIFY(!editor.shownRoles().contains(ColourRole::ButtonText));
}

void TestUiThemeEditor::aTickBoxAndARadioButtonHaveARowPerState()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TickOnMark));
    QCoreApplication::processEvents();
    QLabel* columns[3] = {};
    const QString columnNames[3] = {QStringLiteral("Foreground"), QStringLiteral("Background"), QStringLiteral("Border")};
    for (QLabel* label : editor.findChildren<QLabel*>()) {
        for (int i = 0; i < 3; ++i) {
            if (label->text() == columnNames[i])
                columns[i] = label;
        }
    }
    QVERIFY(columns[0] != nullptr && columns[1] != nullptr && columns[2] != nullptr);
    const std::pair<ColourRole, QString> rows[] = {
        {ColourRole::RadioOffBackground, QStringLiteral("Not selected (RadioOffBackground, RadioOffBorder)")},
        {ColourRole::RadioOnBackground, QStringLiteral("Selected (RadioOnMark, RadioOnBackground, RadioOnBorder)")},
        {ColourRole::RadioOffDisabledBackground,
         QStringLiteral("Not selected disabled (RadioOffDisabledBackground, RadioOffDisabledBorder)")},
        {ColourRole::RadioOnDisabledBackground,
         QStringLiteral("Selected disabled (RadioOnDisabledMark, RadioOnDisabledBackground, RadioOnDisabledBorder)")},
        {ColourRole::TickOffBackground, QStringLiteral("Not ticked (TickOffBackground, TickOffBorder)")},
        {ColourRole::TickOnBackground, QStringLiteral("Ticked (TickOnMark, TickOnBackground, TickOnBorder)")},
        {ColourRole::TickOffDisabledBackground,
         QStringLiteral("Not ticked disabled (TickOffDisabledBackground, TickOffDisabledBorder)")},
        {ColourRole::TickOnDisabledBackground,
         QStringLiteral("Ticked disabled (TickOnDisabledMark, TickOnDisabledBackground, TickOnDisabledBorder)")},
    };
    int below = -1;
    for (const auto& [role, title] : rows) {
        QWidget* name = editor.roleLabel(role);
        QVERIFY(name != nullptr);
        QCOMPARE(qobject_cast<QLabel*>(name)->text(), title);
        QVERIFY(placeOf(editor, name).y() > below);
        below = placeOf(editor, name).y();
        // The mark, the background and the border, each under its own column; no mark on a "Not ..." row.
        const bool marked = !title.startsWith(QStringLiteral("Not "));
        const QList<QPushButton*> patches = patchesBeside(editor, name);
        QCOMPARE(patches.size(), marked ? 3 : 2);
        for (int i = 0; i < patches.size(); ++i) {
            const int column = marked ? i : i + 1;
            QCOMPARE(patches.at(i)->toolTip(), columnNames[column] + QStringLiteral(" colour"));
            QVERIFY(qAbs(middleOf(editor, placeHolding(patches.at(i))) - middleOf(editor, columns[column])) <= 2);
        }
        QVERIFY(!tickBoxOf(patches.at(0))->isChecked());
    }
    QCOMPARE(editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).size(), 8);
    // A section without a border has no Border column.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ScrollbarGroove));
    for (const QLabel* label : editor.findChildren<QLabel*>())
        QVERIFY(label->text() != QStringLiteral("Border"));
}

void TestUiThemeEditor::aClickOnATickBoxFramesTheStateAfterIt()
{
    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    auto* tick = new QCheckBox(QStringLiteral("Tick"), &window);
    auto* three = new QCheckBox(QStringLiteral("Three states"), &window);
    three->setCheckState(Qt::PartiallyChecked);
    auto* disabledTick = new QCheckBox(QStringLiteral("Disabled"), &window);
    disabledTick->setChecked(true);
    disabledTick->setEnabled(false);
    auto* radio = new QRadioButton(QStringLiteral("Choice"), &window);
    auto* list = new QListWidget(&window);
    auto* row = new QListWidgetItem(QStringLiteral("A row"), list);
    row->setCheckState(Qt::Unchecked);
    for (QWidget* one : QList<QWidget*>{tick, three, disabledTick, radio, list})
        layout->addWidget(one);
    ColourEditorWindow editor(true);
    ClickToFind finder(&editor, {&window});
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto framed = [&editor] {
        QSet<ColourRole> roles;
        for (int i = static_cast<int>(ColourRole::RadioOffBackground); i <= static_cast<int>(ColourRole::TickOnDisabledBorder); ++i) {
            if (isFramed(editor.roleLabel(static_cast<ColourRole>(i))))
                roles.insert(static_cast<ColourRole>(i));
        }
        return roles;
    };
    const auto click = [](QWidget* box) { QTest::mouseClick(box, Qt::LeftButton, {}, QPoint(box->height() / 2, box->height() / 2)); };
    const QSet<ColourRole> on{ColourRole::TickOnMark, ColourRole::TickOnBackground, ColourRole::TickOnBorder};
    const QSet<ColourRole> off{ColourRole::TickOffBackground, ColourRole::TickOffBorder};
    // A tick box flips; every state of a tick box is listed, none of a radio button.
    click(tick);
    QVERIFY(tick->isChecked());
    QCOMPARE(framed(), on);
    for (const ColourRole role : {ColourRole::TickOffBackground, ColourRole::TickOffDisabledBorder,
                                  ColourRole::TickOnDisabledMark, ColourRole::Text, ColourRole::FocusRing})
        QVERIFY(editor.shownRoles().contains(role));
    QVERIFY(!editor.shownRoles().contains(ColourRole::RadioOnMark));
    click(tick);
    QCOMPARE(framed(), off);
    // Partly ticked goes on to ticked, then to not ticked, then to partly ticked, in the colours of ticked.
    click(three);
    QCOMPARE(three->checkState(), Qt::Checked);
    QCOMPARE(framed(), on);
    click(three);
    QCOMPARE(three->checkState(), Qt::Unchecked);
    QCOMPARE(framed(), off);
    click(three);
    QCOMPARE(three->checkState(), Qt::PartiallyChecked);
    QCOMPARE(framed(), on);
    // A disabled one stays as it is.
    click(disabledTick);
    QCOMPARE(framed(), (QSet<ColourRole>{ColourRole::TickOnDisabledMark, ColourRole::TickOnDisabledBackground,
                                         ColourRole::TickOnDisabledBorder}));
    // A radio button is selected.
    click(radio);
    QCOMPARE(framed(), (QSet<ColourRole>{ColourRole::RadioOnMark, ColourRole::RadioOnBackground, ColourRole::RadioOnBorder}));
    QVERIFY(!editor.shownRoles().contains(ColourRole::TickOnMark));
    // The tick box of a row; a click beside it leaves it as it is.
    const QRect place = list->visualItemRect(row);
    QTest::mouseClick(list->viewport(), Qt::LeftButton, {}, QPoint(place.left() + place.height() / 2, place.center().y()));
    QCOMPARE(row->checkState(), Qt::Checked);
    QCOMPARE(framed(), on);
    QTest::mouseClick(list->viewport(), Qt::LeftButton, {}, QPoint(place.right() - 5, place.center().y()));
    QCOMPARE(row->checkState(), Qt::Checked);
    QCOMPARE(framed(), QSet<ColourRole>());
    QVERIFY(editor.shownRoles().contains(ColourRole::TickOnMark));
}

void TestUiThemeEditor::aSliderHasEightRows()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::SliderFill));
    QCoreApplication::processEvents();
    // What each row says it follows; every row but the two of the handle is unticked in the dark theme: the handle has
    // a colour of its own there, its border follows Line.
    struct Row {
        ColourRole role;
        QString title;
        QString follows;
    };
    using enum ColourRole;
    const Row rows[] = {
        {SliderFill, QStringLiteral("Slider (SliderFill, SliderGroove)"), QStringLiteral("Accent, Line")},
        {SliderHandle, QStringLiteral("Slider handle (SliderHandle, SliderHandleBorder)"), QStringLiteral("Featured, Line")},
        {SliderTick, QStringLiteral("Slider tick marks (SliderTick)"), QStringLiteral("Line")},
        {SliderTickAlternate, QStringLiteral("Slider tick marks alternate (SliderTickAlternate)"),
         QStringLiteral("Line")},
        {SliderFillDisabled, QStringLiteral("Slider disabled (SliderFillDisabled, SliderGrooveDisabled)"),
         QStringLiteral("Line, Line")},
        {SliderHandleDisabled, QStringLiteral("Slider handle disabled (SliderHandleDisabled, SliderHandleBorderDisabled)"),
         QStringLiteral("Featured, Line")},
        {SliderTickDisabled, QStringLiteral("Slider tick marks disabled (SliderTickDisabled)"),
         QStringLiteral("Line")},
        {SliderTickAlternateDisabled, QStringLiteral("Slider tick marks alternate disabled (SliderTickAlternateDisabled)"),
         QStringLiteral("Line")},
    };
    QCOMPARE(editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).size(), 8);
    int below = -1;
    for (int i = 0; i < 8; ++i) {
        QWidget* name = editor.roleLabel(rows[i].role);
        QVERIFY(name != nullptr);
        QCOMPARE(qobject_cast<QLabel*>(name)->text(), rows[i].title);
        QVERIFY(placeOf(editor, name).y() > below);
        below = placeOf(editor, name).y();
        QCOMPARE(followsText(name), rows[i].follows);
        const QList<QPushButton*> patches = patchesBeside(editor, name);
        QCOMPARE(patches.size(), i % 4 < 2 ? 2 : 1);
        QCOMPARE(patches.at(0)->toolTip(), QStringLiteral("Foreground colour"));
        QCOMPARE(tickBoxOf(patches.at(0))->isChecked(), rows[i].role == SliderHandle || rows[i].role == SliderHandleDisabled);
    }
}

void TestUiThemeEditor::aClickOnASliderShowsTheColoursOfItsState()
{
    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    auto* slider = new QSlider(Qt::Horizontal, &window);
    auto* disabled = new QSlider(Qt::Horizontal, &window);
    disabled->setEnabled(false);
    layout->addWidget(slider);
    layout->addWidget(disabled);
    ColourEditorWindow editor(true);
    ClickToFind finder(&editor, {&window});
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    using enum ColourRole;
    const auto shown = [&editor] {
        const QList<ColourRole> roles = editor.shownRoles();
        return QSet<ColourRole>(roles.begin(), roles.end());
    };
    QTest::mouseClick(slider, Qt::LeftButton);
    QCOMPARE(shown(), (QSet<ColourRole>{SliderFill, SliderGroove, SliderHandle, SliderHandleBorder, SliderTick,
                                        SliderTickAlternate, FocusRing}));
    QTest::mouseClick(disabled, Qt::LeftButton);
    QCOMPARE(shown(), (QSet<ColourRole>{SliderFillDisabled, SliderGrooveDisabled, SliderHandleDisabled,
                                        SliderHandleBorderDisabled, SliderTickDisabled, SliderTickAlternateDisabled}));
}

void TestUiThemeEditor::theMainMenuAndMenusHaveFourRows()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::MenuText));
    QCoreApplication::processEvents();
    using enum ColourRole;
    const std::tuple<ColourRole, QString, QString> rows[] = {
        {TooltipText, QStringLiteral("Tooltip (TooltipText, TooltipBackground)"), QString()},
        {MenuBarText, QStringLiteral("Main menu (MenuBarText, MenuBarBackground)"), QStringLiteral("Text, Neutral")},
        {MenuBarTextDisabled, QStringLiteral("Main menu disabled (MenuBarTextDisabled)"), QStringLiteral("Text disabled")},
        {MenuText, QStringLiteral("Menu dropdown (MenuText, MenuBackground)"), QString()},
        {MenuTextDisabled, QStringLiteral("Menu dropdown disabled (MenuTextDisabled)"), QStringLiteral("Text disabled")},
    };
    QCOMPARE(editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).size(), 5);
    int below = -1;
    for (int i = 0; i < 5; ++i) {
        const auto& [role, title, follows] = rows[i];
        QWidget* name = editor.roleLabel(role);
        QVERIFY(name != nullptr);
        QCOMPARE(qobject_cast<QLabel*>(name)->text(), title);
        QVERIFY(placeOf(editor, name).y() > below);
        below = placeOf(editor, name).y();
        if (!follows.isEmpty())
            QCOMPARE(followsText(name), follows);
        // The disabled rows have only a text, shown on the background of their bar or menu.
        const bool disabled = role == MenuBarTextDisabled || role == MenuTextDisabled;
        const QList<QPushButton*> patches = patchesBeside(editor, name);
        QCOMPARE(patches.size(), disabled ? 1 : 2);
        QCOMPARE(patches.at(0)->toolTip(), QStringLiteral("Foreground colour"));
        if (!disabled)
            QCOMPARE(patches.at(1)->toolTip(), QStringLiteral("Background colour"));
    }
    QCOMPARE(backgroundOfText(MenuBarTextDisabled), std::optional<ColourRole>(MenuBarBackground));
    QCOMPARE(backgroundOfText(MenuTextDisabled), std::optional<ColourRole>(MenuBackground));
}

void TestUiThemeEditor::menusAndDropdownListsShowTheirTextColours()
{
    using enum ColourRole;
    using Roles = QList<ColourRole>;
    QSettings settings(m_folder.filePath(QStringLiteral("menu-texts.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.menuBar()->addAction(QStringLiteral("No menu"));
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    // The menu bar: an item with a menu, one without, the disabled one of the sample.
    QMenuBar* bar = window.menuBar();
    const auto itemOf = [bar](const QAction* action) {
        return elementAt(bar, bar->mapToGlobal(bar->actionGeometry(const_cast<QAction*>(action)).center()));
    };
    const QList<QAction*> menus = bar->actions();
    const ClickedElement file = itemOf(menus.constFirst());
    QCOMPARE(file.part, (Roles{SelectionBackground, SelectionText}));
    const ClickedElement plain = itemOf(menus.constLast());
    QCOMPARE(plain.part, (Roles{HoverFill, MenuBarText}));
    const auto off = std::find_if(menus.begin(), menus.end(), [](const QAction* menu) { return !menu->isEnabled(); });
    QVERIFY(off != menus.end());
    const ClickedElement disabledItem = itemOf(*off);
    QCOMPARE(disabledItem.name, QStringLiteral("Disabled main menu item"));
    QCOMPARE(disabledItem.roles, file.roles);
    QCOMPARE(disabledItem.part, Roles{MenuBarTextDisabled});
    // The File menu: an item, and the disabled Quit.
    QMenu* menu = menus.constFirst()->menu();
    menu->popup(QPoint(0, 0));
    QVERIFY(QTest::qWaitForWindowExposed(menu));
    const auto inMenu = [menu](QAction* action) { return elementAt(menu, menu->mapToGlobal(menu->actionGeometry(action).center())); };
    const ClickedElement open = inMenu(menu->actions().constFirst());
    QVERIFY(open.roles.contains(MenuText) && open.roles.contains(MenuBackground) && !open.roles.contains(Text));
    const ClickedElement quit = inMenu(menu->actions().constLast());
    QCOMPARE(quit.roles, open.roles);
    QCOMPARE(quit.part, Roles{MenuTextDisabled});
    menu->hide();
    // A dropdown, and the rows of its opened list.
    QWidget other;
    auto* dropdown = new QComboBox(&other);
    dropdown->addItems({QStringLiteral("One"), QStringLiteral("Two"), QStringLiteral("Three")});
    qobject_cast<QStandardItemModel*>(dropdown->model())->item(1)->setEnabled(false);
    other.show();
    QVERIFY(QTest::qWaitForWindowExposed(&other));
    const ClickedElement closed = elementAt(dropdown, dropdown->mapToGlobal(dropdown->rect().center()));
    QVERIFY(closed.roles.contains(MenuText) && closed.roles.contains(MenuBackground) && closed.roles.contains(ButtonText));
    dropdown->showPopup();
    QAbstractItemView* view = dropdown->view();
    QVERIFY(QTest::qWaitForWindowExposed(view->window()));
    const auto rowOfList = [view](int row) {
        const QPoint place = view->visualRect(view->model()->index(row, 0)).center();
        return elementAt(view->viewport(), view->viewport()->mapToGlobal(place));
    };
    QCOMPARE(rowOfList(2).roles, open.roles);
    QCOMPARE(rowOfList(2).part, (Roles{SelectionBackground, SelectionText}));
    QCOMPARE(rowOfList(1).roles, open.roles);
    QCOMPARE(rowOfList(1).part, Roles{MenuTextDisabled});
    dropdown->hidePopup();
}

namespace {

// The two sample windows and the colour editor, wired as the program does it.
struct OpenSamples
{
    explicit OpenSamples(const QString& file)
        : settings(file, QSettings::IniFormat)
    {
        editor.setWhenChanged([](const ColourTable& colours) { chrono::useColours(colours); });
        for (QWidget* window : std::initializer_list<QWidget*>{&editor, &settingsWindow, &mainWindow}) {
            window->show();
            if (!QTest::qWaitForWindowExposed(window))
                qFatal("a sample window does not open");
        }
        mainWindow.activateWindow();
    }
    ~OpenSamples() { chrono::useColours(ColourTable::dark()); }

    QMenu* menu(int item) { return mainWindow.menuBar()->actions().at(item)->menu(); }
    void clickBar(int item)
    {
        QMenuBar* bar = mainWindow.menuBar();
        QTest::mouseClick(bar, Qt::LeftButton, {}, bar->actionGeometry(bar->actions().at(item)).center());
    }
    // The mouse moves to the item, as a person's does, and clicks.
    static void clickItem(QMenu* menu, QAction* item)
    {
        const QPoint place = menu->actionGeometry(item).center();
        QTest::mouseMove(menu, place - QPoint(5, 0));
        QTest::mouseMove(menu, place);
        QTest::mouseClick(menu, Qt::LeftButton, {}, place);
    }
    QTreeWidget* tree() { return mainWindow.findChild<QTreeWidget*>(); }
    QMenu* rightClick()
    {
        const QPoint place(40, 40);
        QContextMenuEvent asked(QContextMenuEvent::Mouse, place, tree()->viewport()->mapToGlobal(place));
        QCoreApplication::sendEvent(tree()->viewport(), &asked);
        return mainWindow.findChild<QMenu*>(QStringLiteral("rightClickMenu"));
    }
    // The first dropdown of the toolbar.
    QComboBox* field()
    {
        for (QComboBox* one : mainWindow.findChildren<QComboBox*>()) {
            if (one->isVisible() && one->isEnabled())
                return one;
        }
        return nullptr;
    }

    QSettings settings;
    SampleMainWindow mainWindow{settings};
    SampleSettingsWindow settingsWindow{&settings};
    ColourEditorWindow editor{true};
    SampleMenus menus{{&mainWindow, &settingsWindow}};
    ClickToFind clickToFind{&editor, {&mainWindow, &settingsWindow}};
};

} // namespace

void TestUiThemeEditor::whatIsOpenInASampleWindowStaysOpenForTheEditor()
{
    OpenSamples samples(m_folder.filePath(QStringLiteral("stays-open.ini")));
    auto* list = samples.editor.findChild<QListWidget*>();
    // Opens each kind, clicks in the editor, changes a colour, and looks whether it is still there.
    const auto stays = [&](QWidget* window) {
        QVERIFY(window->isVisible());
        // No popup: nothing takes the clicks or the keyboard (L-9).
        QCOMPARE(QApplication::activePopupWidget(), nullptr);
        QCOMPARE(QWidget::mouseGrabber(), nullptr);
        QCOMPARE(QWidget::keyboardGrabber(), nullptr);
        for (const int group : {3, 5}) {
            QTest::mouseClick(list->viewport(), Qt::LeftButton, {}, list->visualItemRect(list->item(group)).center());
            QCOMPARE(list->currentRow(), group);
        }
        QVERIFY(window->isVisible());
        const QImage before = window->grab().toImage();
        ColourTable colours = ColourTable::dark();
        colours.setColour(ColourRole::MenuBackground, probe);
        chrono::useColours(colours);
        QCoreApplication::processEvents();
        QVERIFY(window->isVisible());
        const QImage after = window->grab().toImage();
        QVERIFY(after != before);
        QCOMPARE(after.pixelColor(after.width() - 4, after.height() - 4), probe);
        chrono::useColours(ColourTable::dark());
    };
    samples.clickBar(0);
    stays(samples.menu(0));
    // Its submenu, with it.
    QMenu* recent = samples.menu(0)->findChild<QMenu*>();
    samples.menu(0)->setActiveAction(recent->menuAction());
    QTRY_VERIFY(recent->isVisible());
    stays(recent);
    // The mouse passes over another item on its way out of the menu to the editor.
    const QPoint quit = samples.menu(0)->actionGeometry(samples.menu(0)->actions().constLast()).center();
    QTest::mouseMove(samples.menu(0), quit - QPoint(4, 0));
    QTest::mouseMove(samples.menu(0), quit);
    QEvent leave(QEvent::Leave);
    QCoreApplication::sendEvent(samples.menu(0), &leave);
    QTest::qWait(samples.mainWindow.style()->styleHint(QStyle::SH_Menu_SubMenuSloppyCloseTimeout) + 300);
    QVERIFY(recent->isVisible());
    QVERIFY(samples.menu(0)->isVisible());
    stays(samples.rightClick());
    QVERIFY(!samples.menu(0)->isVisible() && !recent->isVisible());
    for (QWidget* window : std::initializer_list<QWidget*>{&samples.mainWindow, &samples.settingsWindow}) {
        auto* more = window->findChild<QToolButton*>(QStringLiteral("more"));
        QTest::mouseClick(more, Qt::LeftButton);
        stays(more->menu());
    }
    QComboBox* field = samples.field();
    QTest::mouseClick(field, Qt::LeftButton);
    stays(field->view()->window());
    // The button New of the sample Preferences window.
    QPushButton* make = nullptr;
    for (QPushButton* button : samples.settingsWindow.findChildren<QPushButton*>()) {
        if (button->menu() != nullptr)
            make = button;
    }
    QVERIFY(make != nullptr);
    QTest::mouseClick(make, Qt::LeftButton);
    stays(make->menu());
    QVERIFY(!field->view()->isVisible());
}

void TestUiThemeEditor::anOpenSampleMenuClosesInTheSampleWindow()
{
    OpenSamples samples(m_folder.filePath(QStringLiteral("closes.ini")));
    QMenuBar* bar = samples.mainWindow.menuBar();
    auto* status = samples.mainWindow.statusBar();
    QMenu* file = samples.menu(0);
    QComboBox* field = samples.field();
    QWidget* list = field->view()->window();
    auto* more = samples.mainWindow.findChild<QToolButton*>(QStringLiteral("more"));
    // A click elsewhere, in either sample window; it shows its own colours.
    samples.clickBar(0);
    QVERIFY(file->isVisible());
    QTest::mouseClick(status, Qt::LeftButton, {}, QPoint(status->width() / 2, 2));
    QVERIFY(!file->isVisible());
    QCOMPARE(bar->activeAction(), nullptr);
    QVERIFY(samples.editor.shownRoles().contains(ColourRole::WindowBackground));
    samples.clickBar(0);
    QTest::mouseClick(&samples.settingsWindow, Qt::LeftButton, {}, QPoint(3, samples.settingsWindow.height() - 3));
    QVERIFY(!file->isVisible());
    // The empty part of the menu bar.
    samples.clickBar(0);
    QTest::mouseClick(bar, Qt::LeftButton, {}, QPoint(bar->width() - 3, bar->height() / 2));
    QVERIFY(!file->isVisible());
    // A second click on the same menu, field or button; a third one opens it again.
    for (int round = 0; round < 2; ++round) {
        samples.clickBar(0);
        QVERIFY(file->isVisible());
        samples.clickBar(0);
        QVERIFY(!file->isVisible());
        QTest::mouseClick(field, Qt::LeftButton);
        QVERIFY(list->isVisible());
        QTest::mouseClick(field, Qt::LeftButton);
        QVERIFY(!list->isVisible());
        QTest::mouseClick(more, Qt::LeftButton);
        QVERIFY(more->menu()->isVisible());
        QTest::mouseClick(more, Qt::LeftButton);
        QVERIFY(!more->menu()->isVisible());
    }
    // Another one takes its place.
    samples.clickBar(0);
    samples.clickBar(1);
    QVERIFY(!file->isVisible() && samples.menu(1)->isVisible());
    QTest::mouseClick(field, Qt::LeftButton);
    QVERIFY(!samples.menu(1)->isVisible() && list->isVisible());
    // Esc in the sample window; of a submenu first.
    QTest::keyClick(&samples.mainWindow, Qt::Key_Escape);
    QVERIFY(!list->isVisible());
    samples.clickBar(0);
    QMenu* recent = file->findChild<QMenu*>();
    file->setActiveAction(recent->menuAction());
    QTRY_VERIFY(recent->isVisible());
    QTest::keyClick(&samples.mainWindow, Qt::Key_Escape);
    QVERIFY(!recent->isVisible() && file->isVisible());
    QTest::keyClick(&samples.mainWindow, Qt::Key_Escape);
    QVERIFY(!file->isVisible());
    // It closes with its window.
    samples.clickBar(0);
    samples.mainWindow.close();
    QVERIFY(!file->isVisible());
}

void TestUiThemeEditor::theIconButtonsOfTheSampleWindows()
{
    using enum ColourRole;
    OpenSamples samples(m_folder.filePath(QStringLiteral("icon-buttons.ini")));
    QWidget* corner = samples.mainWindow.tabs()->cornerWidget(Qt::TopRightCorner);
    QList<CIconButton*> buttons = corner->findChildren<CIconButton*>();
    std::sort(buttons.begin(), buttons.end(), [](const CIconButton* one, const CIconButton* other) { return one->x() < other->x(); });
    QStringList tips;
    for (const CIconButton* button : buttons)
        tips.append(button->toolTip());
    QCOMPARE(tips, QStringList({QStringLiteral("Play"), QStringLiteral("Lock"), QStringLiteral("Print"), QStringLiteral("Details"), QStringLiteral("More")}));
    if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty()) {
        // Rows of normal, hover, pressed, and switched on, dark and light, at 100% and 200%.
        for (const bool dark : {true, false}) {
            chrono::useColours(dark ? ColourTable::dark() : ColourTable::light());
            QCoreApplication::processEvents();
            samples.mainWindow.grab().save(folder + (dark ? QStringLiteral("/icon-buttons-window-dark.png") : QStringLiteral("/icon-buttons-window-light.png")));
            for (const int factor : {1, 2}) {
                QImage picture(corner->width() * factor, corner->height() * factor * 4, QImage::Format_ARGB32_Premultiplied);
                picture.fill(chrono::coloursOf(corner).colour(WindowBackground));
                for (int row = 0; row < 4; ++row) {
                    for (CIconButton* button : buttons) {
                        const QSize size = button->size();
                        const QSize icon = button->iconSize();
                        button->setAttribute(Qt::WA_UnderMouse, row == 1);
                        button->setDown(row == 2);
                        const bool wasOn = button->isChecked();
                        const QSignalBlocker quiet(button);
                        button->setChecked(row == 3);
                        button->setIconSize(icon * factor);
                        button->resize(size * factor);
                        QPainter painter(&picture);
                        painter.drawPixmap(button->pos() * factor + QPoint(0, row * corner->height() * factor), button->grab());
                        button->setChecked(wasOn);
                        button->setDown(false);
                        button->setAttribute(Qt::WA_UnderMouse, false);
                        button->setIconSize(icon);
                        button->resize(size);
                    }
                }
                picture.save(folder + QStringLiteral("/icon-buttons-%1-%2.png").arg(dark ? QStringLiteral("dark") : QStringLiteral("light")).arg(factor * 100));
            }
        }
        chrono::useColours(ColourTable::dark());
        samples.mainWindow.grab().save(folder + QStringLiteral("/icon-buttons-window.png"));
        samples.settingsWindow.grab().save(folder + QStringLiteral("/icon-buttons-settings.png"));
    }
    QVERIFY(!buttons.at(0)->isChecked() && !buttons.at(1)->isChecked());
    const QList<ColourRole> all{IconButtonIcon,       IconButtonBackground,       IconButtonBorder,
                                IconButtonActiveIcon, IconButtonActiveBackground, IconButtonActiveBorder,
                                IconButtonHoverIcon,  IconButtonHoverBackground,  IconButtonHoverBorder};
    // A click shows all nine, and frames the state the button then has: hover, with the border of one that is on.
    const auto click = [&](CIconButton* button, ColourRole border) {
        QTest::mouseClick(button, Qt::LeftButton);
        QCOMPARE(samples.editor.shownRoles(), all);
        QCOMPARE(samples.editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text(), QStringLiteral("Clicked item: Icon button"));
        QCOMPARE(elementAt(button, button->mapToGlobal(button->rect().center())).roles, all);
        QVERIFY(isFramed(samples.editor.roleLabel(IconButtonHoverIcon)));
        QCOMPARE(isFramed(samples.editor.roleLabel(IconButtonActiveBackground)), border == IconButtonActiveBorder);
        QVERIFY(!isFramed(samples.editor.roleLabel(IconButtonBackground)));
    };
    for (CIconButton* button : {buttons.at(0), buttons.at(1)}) {
        click(button, IconButtonActiveBorder);
        QVERIFY(button->isChecked());
        click(button, IconButtonHoverBorder);
        QVERIFY(!button->isChecked());
    }
    // The printer does nothing.
    click(buttons.at(2), IconButtonHoverBorder);
    QVERIFY(!buttons.at(2)->isCheckable());
    // The 3 dots are active only while pressed, with the mouse and with the space bar; the menu stays open.
    for (QWidget* window : std::initializer_list<QWidget*>{&samples.mainWindow, &samples.settingsWindow}) {
        auto* more = window->findChild<CIconButton*>(QStringLiteral("more"));
        QVERIFY(more != nullptr);
        QTest::mousePress(more, Qt::LeftButton);
        QVERIFY(more->isDown() && more->menu()->isVisible());
        QTest::mouseRelease(more, Qt::LeftButton);
        QVERIFY(!more->isDown() && more->menu()->isVisible());
        QTest::mouseClick(more, Qt::LeftButton);
        QVERIFY(!more->isDown() && !more->menu()->isVisible());
        QTest::keyPress(more, Qt::Key_Space);
        QVERIFY(more->isDown() && more->menu()->isVisible());
        QTest::keyRelease(more, Qt::Key_Space);
        QVERIFY(!more->isDown() && more->menu()->isVisible());
        QTest::keyClick(window, Qt::Key_Escape);
        QVERIFY(!more->menu()->isVisible());
    }
}

void TestUiThemeEditor::aSampleMenuClosesOnlyForAnItemThatDoesSomething()
{
    OpenSamples samples(m_folder.filePath(QStringLiteral("items.ini")));
    QMenu* file = samples.menu(0);
    samples.clickBar(0);
    QMenu* recent = file->findChild<QMenu*>();
    // Open list..., Save list, a line, and the disabled Quit.
    for (QAction* item : file->actions()) {
        if (item->menu() == nullptr)
            samples.clickItem(file, item);
        QVERIFY(file->isVisible());
    }
    file->setActiveAction(recent->menuAction());
    QTRY_VERIFY(recent->isVisible());
    samples.clickItem(recent, recent->actions().constFirst());
    QVERIFY(recent->isVisible() && file->isVisible());
    // The keys work as in any menu; Enter on such an item leaves it open too.
    QTest::keyClick(&samples.mainWindow, Qt::Key_Escape);
    file->setActiveAction(file->actions().at(0));
    QTest::keyClick(&samples.mainWindow, Qt::Key_Down);
    QCOMPARE(file->activeAction(), file->actions().at(1));
    QTest::keyClick(&samples.mainWindow, Qt::Key_Return);
    QTest::keyClick(&samples.mainWindow, Qt::Key_O);
    QVERIFY(file->isVisible());
    QCOMPARE(file->activeAction(), file->actions().at(0));
    // A tick mark is set, and the menu closes.
    QMenu* view = samples.menu(1);
    samples.clickBar(1);
    QAction* tick = view->actions().constFirst();
    samples.clickItem(view, tick);
    QVERIFY(!tick->isChecked());
    QVERIFY(!view->isVisible());
    // A message box opens, and the menu closes.
    samples.clickBar(2);
    samples.clickItem(samples.menu(2), samples.menu(2)->actions().constFirst());
    QVERIFY(!samples.menu(2)->isVisible());
    auto* box = samples.mainWindow.findChild<CDialogBox*>();
    QVERIFY(box != nullptr);
    box->close();
    // The right-click menu and the 3-dot menu: every item leaves them open.
    QMenu* right = samples.rightClick();
    for (QAction* item : right->actions())
        samples.clickItem(right, item);
    QVERIFY(right->isVisible());
    auto* more = samples.mainWindow.findChild<QToolButton*>(QStringLiteral("more"));
    QTest::mouseClick(more, Qt::LeftButton);
    for (QAction* item : more->menu()->actions())
        samples.clickItem(more->menu(), item);
    QVERIFY(more->menu()->isVisible());
    // A row of a dropdown list is chosen, and the list closes.
    QComboBox* field = samples.field();
    QTest::mouseClick(field, Qt::LeftButton);
    QAbstractItemView* rows = field->view();
    // Qt takes no choice in the first moment after the click that opened the list.
    QTest::qWait(QApplication::doubleClickInterval() + 50);
    const QPoint second = rows->visualRect(rows->model()->index(1, 0)).center();
    QTest::mouseMove(rows->viewport(), second);
    QTest::mouseClick(rows->viewport(), Qt::LeftButton, {}, second);
    QCOMPARE(field->currentIndex(), 1);
    QVERIFY(!rows->isVisible());
    // The mouse goes down on the menu bar and up on an item, in one movement.
    QMenuBar* bar = samples.mainWindow.menuBar();
    QTest::mousePress(bar, Qt::LeftButton, {}, bar->actionGeometry(view->menuAction()).center());
    QVERIFY(view->isVisible());
    const QPoint onItem = bar->mapFromGlobal(view->mapToGlobal(view->actionGeometry(tick).center()));
    QMouseEvent move(QEvent::MouseMove, onItem, bar->mapToGlobal(onItem), Qt::NoButton, Qt::LeftButton, {});
    QCoreApplication::sendEvent(bar, &move);
    QCOMPARE(view->activeAction(), tick);
    QTest::mouseRelease(bar, Qt::LeftButton, {}, onItem);
    QVERIFY(tick->isChecked() && !view->isVisible());
}

void TestUiThemeEditor::anOpenSampleMenuMovesAndMinimisesWithItsWindow()
{
    OpenSamples samples(m_folder.filePath(QStringLiteral("moves.ini")));
    QMenu* file = samples.menu(0);
    samples.clickBar(0);
    QMenu* recent = file->findChild<QMenu*>();
    file->setActiveAction(recent->menuAction());
    QTRY_VERIFY(recent->isVisible());
    const auto offset = [&](const QWidget* window) { return window->pos() - samples.mainWindow.menuBar()->mapToGlobal(QPoint(0, 0)); };
    const QPoint before = offset(file);
    const QPoint submenuBefore = offset(recent);
    samples.mainWindow.move(samples.mainWindow.pos() + QPoint(30, 20));
    QTRY_COMPARE(offset(file), before);
    QCOMPARE(offset(recent), submenuBefore);
    samples.mainWindow.showMinimized();
    QTRY_VERIFY(!file->isVisible() && !recent->isVisible());
    samples.mainWindow.showNormal();
    QTRY_VERIFY(file->isVisible());
    QTRY_VERIFY(recent->isVisible());
    QCOMPARE(offset(file), before);
    // Closed before: nothing comes back.
    samples.clickBar(0);
    QVERIFY(!file->isVisible());
    samples.mainWindow.showMinimized();
    samples.mainWindow.showNormal();
    QTest::qWait(50);
    QVERIFY(!file->isVisible());
}

void TestUiThemeEditor::everyPartOfAMenuShowsTheSameCompleteList()
{
    using enum ColourRole;
    using Roles = QList<ColourRole>;
    OpenSamples samples(m_folder.filePath(QStringLiteral("complete.ini")));
    const Roles all{MenuBarText,         MenuBarBackground, MenuBarTextDisabled, MenuText,        MenuBackground, MenuTextDisabled,
                    SelectionBackground, SelectionText,     HoverFill,           WindowSeparator, Icon};
    const auto shows = [&](const Roles& framed, const char* name) {
        QCOMPARE(samples.editor.shownRoles(), all);
        for (const ColourRole role : all)
            QVERIFY2(samples.editor.roleLabel(role) != nullptr, name);
        for (const ColourRole role : framed)
            QVERIFY2(isFramed(samples.editor.roleLabel(role)), name);
        const QString title = samples.editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text();
        QCOMPARE(title, QStringLiteral("Clicked item: ") + QLatin1String(name));
    };
    QMenuBar* bar = samples.mainWindow.menuBar();
    QTest::mouseClick(bar, Qt::LeftButton, {}, QPoint(bar->width() - 3, bar->height() / 2));
    shows({MenuBarBackground, WindowSeparator}, "Main menu");
    QVERIFY(!isFramed(samples.editor.roleLabel(HoverFill)));
    samples.clickBar(static_cast<int>(bar->actions().size()) - 1);
    shows({MenuBarTextDisabled}, "Disabled main menu item");
    QVERIFY(!isFramed(samples.editor.roleLabel(MenuTextDisabled)));
    samples.clickBar(0);
    shows({SelectionBackground, SelectionText}, "Main menu item");
    QMenu* file = samples.menu(0);
    samples.clickItem(file, file->actions().constFirst());
    shows({MenuBackground, MenuText, SelectionBackground, WindowSeparator, Icon}, "Menu");
    QVERIFY(!isFramed(samples.editor.roleLabel(MenuTextDisabled)));
    samples.clickItem(file, file->actions().constLast());
    shows({MenuTextDisabled}, "Disabled menu item");
    QMenu* right = samples.rightClick();
    samples.clickItem(right, right->actions().constFirst());
    shows({MenuBackground}, "Menu");
    QComboBox* field = samples.field();
    QTest::mouseClick(field, Qt::LeftButton);
    // The closed field shows the colours of the field, as before.
    QVERIFY(samples.editor.shownRoles().contains(ButtonTop));
    QAbstractItemView* rows = field->view();
    QTest::mousePress(rows->viewport(), Qt::LeftButton, {}, rows->visualRect(rows->model()->index(1, 0)).center());
    shows({SelectionBackground, SelectionText}, "Dropdown list row");
}

void TestUiThemeEditor::aDisabledMenuBarItemOrDropdownOpensNothing()
{
    QSettings settings(m_folder.filePath(QStringLiteral("disabled-menus.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QMenuBar* bar = window.menuBar();
    int clicked = 0;
    for (QAction* menu : bar->actions()) {
        if (menu->isEnabled())
            continue;
        ++clicked;
        QTest::mouseClick(bar, Qt::LeftButton, {}, bar->actionGeometry(menu).center());
        QCoreApplication::processEvents();
        QCOMPARE(QApplication::activePopupWidget(), nullptr);
        QVERIFY(!menu->menu()->isVisible());
    }
    QCOMPARE(clicked, 1);
    clicked = 0;
    for (QComboBox* dropdown : window.findChildren<QComboBox*>()) {
        if (dropdown->isEnabled() || !dropdown->isVisible())
            continue;
        ++clicked;
        QTest::mouseClick(dropdown, Qt::LeftButton);
        QCoreApplication::processEvents();
        QCOMPARE(QApplication::activePopupWidget(), nullptr);
        QVERIFY(!dropdown->view()->isVisible());
    }
    QVERIFY(clicked > 0);
}

void TestUiThemeEditor::aClickShowsOneViewOfEveryRowTheItemUses()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    auto* list = editor.findChild<QListWidget*>();
    editor.showRoles({ColourRole::ButtonText, ColourRole::SelectionBackground, ColourRole::FieldBackground});
    QVERIFY(editor.showsClickedItem());
    // No current row in the list; the groups involved in bold.
    QCOMPARE(list->currentRow(), -1);
    QVERIFY(list->selectedItems().isEmpty());
    QVERIFY(list->item(groupOf(ColourRole::ButtonText))->font().bold());
    QVERIFY(!list->item(groupOf(ColourRole::SliderGroove))->font().bold());
    QCOMPARE(editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text(), QStringLiteral("Clicked item"));
    // A block per box, in the order of the list.
    QStringList headings;
    for (const QLabel* heading : editor.findChildren<QLabel*>(QStringLiteral("clickedItemGroup")))
        headings.append(heading->text());
    QCOMPARE(headings, (QStringList{QStringLiteral("Selection"), QStringLiteral("Button"), QStringLiteral("Field")}));
    // Each row works as in its own group: framed when found, a patch to choose its colour.
    QVERIFY(isFramed(editor.roleLabel(ColourRole::SelectionBackground)));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::FieldBackground)));
    QVERIFY(editor.roleLabel(ColourRole::SliderGroove) == nullptr);
    // A click in the list shows that group again.
    list->setCurrentRow(groupOf(ColourRole::SliderGroove));
    QVERIFY(!editor.showsClickedItem());
    QVERIFY(editor.roleLabel(ColourRole::SliderGroove) != nullptr);
    QVERIFY(editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle")) == nullptr);
}

void TestUiThemeEditor::theSampleIconsSwitchWithTheirBackground()
{
    // Icons in the buttons of the message box, as on the desktops that show them; the test screen has none.
    chrono::setStyleHintAnswer([](QStyle::StyleHint hint, const QWidget*) -> std::optional<int> {
        return hint == QStyle::SH_DialogButtonBox_ButtonsHaveIcons ? std::optional<int>(1) : std::nullopt;
    });
    const auto noAnswer = qScopeGuard([] { chrono::setStyleHintAnswer({}); });
    OpenSamples samples(m_folder.filePath(QStringLiteral("sample-icons.ini")));
    ColourEditorWindow& editor = samples.editor;
    showSampleMessage(&samples.mainWindow, SampleMessage::Discard);
    auto* box = samples.mainWindow.findChild<CDialogBox*>();
    auto* bar = samples.mainWindow.findChild<QToolBar*>();
    QMenu* right = samples.rightClick();
    samples.clickBar(0);
    QMenu* file = samples.menu(0);
    QVERIFY(file->isVisible() && box->isVisible());
    const QAction* find = nullptr;
    const QAction* live = nullptr;
    for (const QAction* action : bar->actions()) {
        find = action->text() == QLatin1String("Find") ? action : find;
        live = action->text() == QLatin1String("Live") ? action : live;
    }
    QPushButton* make = nullptr;
    for (QPushButton* button : samples.settingsWindow.findChildren<QPushButton*>())
        make = button->menu() != nullptr ? button : make;
    QVERIFY(find != nullptr && live != nullptr && live->isChecked() && make != nullptr);
    const auto toolbarIs = [&](bool dark) { return isVersionFor(dark, find->icon(), "search") && isVersionFor(dark, live->icon(), "view-detail"); };
    // Everything but the toolbar, in windows, menus and a message box that stay open.
    const auto othersAre = [&](bool dark) {
        return isVersionFor(dark, live->icon(), "view-detail", QIcon::On) && isVersionFor(dark, file->actions().at(0)->icon(), "folder")
            && isVersionFor(dark, file->actions().at(1)->icon(), "file") && isVersionFor(dark, right->actions().at(0)->icon(), "search")
            && isVersionFor(dark, make->icon(), "folder-new")
            && isVersionFor(dark, buttonOf(samples.settingsWindow, QDialogButtonBox::Ok)->icon(), "ok")
            && isVersionFor(dark, buttonOf(samples.settingsWindow, QDialogButtonBox::Cancel)->icon(), "cancel")
            && isVersionFor(dark, box->pushButton(CDialogBox::Ok)->icon(), "ok")
            && isVersionFor(dark, box->pushButton(CDialogBox::Cancel)->icon(), "cancel")
            && isVersionFor(dark, CWindowLook::iconOn(samples.settingsWindow.searchField(), QStringLiteral("search")), "search");
    };
    QVERIFY(toolbarIs(true) && othersAre(true));
    // The switch, and back.
    const QList<QRadioButton*> choices = editor.findChildren<QRadioButton*>();
    choices.at(1)->click();
    QVERIFY(!editor.colours().isDark());
    QVERIFY(toolbarIs(false) && othersAre(false));
    if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty()) {
        QCoreApplication::processEvents();
        samples.mainWindow.grab().save(folder + QStringLiteral("/sample-light.png"));
        samples.settingsWindow.grab().save(folder + QStringLiteral("/sample-settings-light.png"));
        file->grab().save(folder + QStringLiteral("/sample-menu-light.png"));
        box->grab().save(folder + QStringLiteral("/sample-box-light.png"));
    }
    // What is on the screen changes with it: the picture of the button New.
    QCoreApplication::processEvents();
    const QImage lightNew = make->grab().toImage();
    choices.at(0)->click();
    QVERIFY(toolbarIs(true) && othersAre(true));
    QCoreApplication::processEvents();
    QVERIFY(make->grab().toImage() != lightNew);
    // Only the toolbar's background made light by hand: its icons alone; Undo, Redo and Reset defaults.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ToolbarBackground));
    pickColour(patchesBeside(editor, editor.roleLabel(ColourRole::ToolbarBackground)).at(0), QColor(0xee, 0xee, 0xee));
    QCOMPARE(editor.colours().colour(ColourRole::ToolbarBackground), QColor(0xee, 0xee, 0xee));
    QVERIFY(toolbarIs(false) && othersAre(true));
    menuItem(editor, "Undo")->trigger();
    QVERIFY(toolbarIs(true) && othersAre(true));
    menuItem(editor, "Redo")->trigger();
    QVERIFY(toolbarIs(false) && othersAre(true));
    editor.resetToDefaults();
    QVERIFY(toolbarIs(true) && othersAre(true));
    // Open: a file whose light background is only half there, over a dark window, is dark; a light one is light.
    for (const int opacity : {40, 255}) {
        ColourTable table = ColourTable::dark();
        table.setColour(ColourRole::ToolbarBackground, QColor(0xff, 0xff, 0xff, opacity));
        const QString path = m_folder.filePath(QStringLiteral("sample-icons.json"));
        QString problem;
        QVERIFY(chrono::saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem));
        QVERIFY2(editor.load(path, &problem), qPrintable(problem));
        QVERIFY(toolbarIs(opacity == 40) && othersAre(true));
    }
}

void TestUiThemeEditor::resetDefaultsPutsBackTheLoadedOrBuiltInTheme()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QAction* reset = menuItem(editor, "Reset defaults");
    // Greyed out without changes; usable after one.
    QVERIFY(!reset->isEnabled());
    changeAColour(editor);
    QVERIFY(reset->isEnabled());
    // Discard: the built-in theme, counting as saved.
    {
        Answers answers({QStringLiteral("dont-save")});
        reset->trigger();
        QCOMPARE(answers.asked.size(), 1);
    }
    QVERIFY(editor.colours() == ColourTable::dark());
    QVERIFY(!editor.hasUnsavedChanges());
    QVERIFY(!reset->isEnabled());
    // A theme loaded: Reset Defaults goes back to that file; the light theme stays as it was.
    ColourTable own = ColourTable::dark();
    own.setColour(ColourRole::Text, QColor(0x10, 0x20, 0x30));
    const QString file = m_folder.filePath(QStringLiteral("reset.json"));
    QString problem;
    QVERIFY2(chrono::saveUiTheme(file, own, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY2(editor.load(file, &problem), qPrintable(problem));
    changeAColour(editor);
    QVERIFY(editor.colours() != own);
    editor.resetToDefaults();
    QVERIFY(editor.colours() == own);
    QVERIFY(!editor.hasUnsavedChanges());
    // Cancel changes nothing.
    changeAColour(editor);
    const ColourTable changed = editor.colours();
    {
        Answers answers({QStringLiteral("cancel")});
        reset->trigger();
    }
    QVERIFY(editor.colours() == changed);
}

void TestUiThemeEditor::undoAndRedoStepThroughTheChanges()
{
    ColourEditorWindow editor(true);
    ColourTable shown = ColourTable::dark();
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // A tick and a picker: two steps. The editor is the active window again after the picker, as on a desktop.
    changeAColour(editor);
    editor.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&editor));
    const ColourTable changed = editor.colours();
    QVERIFY(editor.hasUnsavedChanges());
    press(editor, Qt::Key_Z, Qt::ControlModifier);
    press(editor, Qt::Key_Z, Qt::ControlModifier);
    // Back at the start: as loaded, nothing to save, and the samples follow.
    QVERIFY(editor.colours() == ColourTable::dark());
    QVERIFY(shown == ColourTable::dark());
    QVERIFY(!editor.hasUnsavedChanges());
    QVERIFY(!menuItem(editor, "Reset defaults")->isEnabled());
    // Redo with Ctrl+Y and with Ctrl+Shift+Z.
    press(editor, Qt::Key_Y, Qt::ControlModifier);
    press(editor, Qt::Key_Z, Qt::ControlModifier | Qt::ShiftModifier);
    QVERIFY(editor.colours() == changed);
    QVERIFY(editor.hasUnsavedChanges());
    // The light theme has a history of its own: nothing to undo there.
    for (QRadioButton* choice : editor.findChildren<QRadioButton*>()) {
        if (choice->text() == QStringLiteral("&Light"))
            choice->setChecked(true);
    }
    press(editor, Qt::Key_Z, Qt::ControlModifier);
    QVERIFY(editor.colours() == ColourTable::light());
    for (QRadioButton* choice : editor.findChildren<QRadioButton*>()) {
        if (choice->text() == QStringLiteral("&Dark"))
            choice->setChecked(true);
    }
    QVERIFY(editor.colours() == changed);
    // Ten steps at most: after twelve changes, ten Undo leave the first two.
    editor.resetToDefaults();
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::SliderGroove));
    QList<QCheckBox*> boxes = editor.findChildren<QCheckBox*>(QStringLiteral("ownColours"));
    QVERIFY(boxes.size() >= 3);
    for (int i = 0; i < 12; ++i)
        boxes.at(i % 3)->setChecked(!boxes.at(i % 3)->isChecked());
    for (int i = 0; i < 12; ++i)
        press(editor, Qt::Key_Z, Qt::ControlModifier);
    QVERIFY(editor.colours() != ColourTable::dark());
    QVERIFY(editor.hasUnsavedChanges());
}

void TestUiThemeEditor::ctrlATicksAndCtrlShiftAUnticksTheRowsShown()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const QList<ColourRole> scroll{ColourRole::ScrollbarGroove, ColourRole::ScrollbarHandle, ColourRole::ScrollbarHandleHover};
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ScrollbarGroove));
    press(editor, Qt::Key_A, Qt::ControlModifier);
    // Ticked, each keeps the colour it showed.
    for (const ColourRole role : scroll) {
        QVERIFY(editor.colours().ownColour(role).isValid());
        QCOMPARE(editor.colours().colour(role), themeOf4071(true).colour(role));
    }
    for (QCheckBox* box : editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")))
        QVERIFY(box->isChecked());
    // One step of Undo.
    press(editor, Qt::Key_Z, Qt::ControlModifier);
    QVERIFY(editor.colours() == themeOf4071(true));
    press(editor, Qt::Key_Y, Qt::ControlModifier);
    press(editor, Qt::Key_A, Qt::ControlModifier | Qt::ShiftModifier);
    for (const ColourRole role : scroll)
        QVERIFY(!editor.colours().ownColour(role).isValid());
    // In the view of a clicked item too.
    editor.showRoles({ColourRole::SliderGroove, ColourRole::Text});  // the groove's row holds the filled part too
    press(editor, Qt::Key_A, Qt::ControlModifier);
    QVERIFY(editor.colours().ownColour(ColourRole::SliderGroove).isValid());
    QVERIFY(editor.colours().ownColour(ColourRole::Text).isValid());
    QVERIFY(editor.colours().ownColour(ColourRole::SliderFill).isValid());
    QVERIFY(!editor.colours().ownColour(ColourRole::SliderTick).isValid());
    // Nothing in the base colours.
    const ColourTable before = editor.colours();
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    press(editor, Qt::Key_A, Qt::ControlModifier | Qt::ShiftModifier);
    QVERIFY(editor.colours() == before);
}

void TestUiThemeEditor::theNewPartsAnswerTheirOwnRoles()
{
    QSettings settings(m_folder.filePath(QStringLiteral("parts.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    // The progress bar at 60%: all its colours wherever it is clicked; the part clicked is the one framed, the text
    // counting as the part under it.
    auto* progress = mainWindow.findChild<QProgressBar*>();
    QVERIFY(progress != nullptr);
    const auto at = [progress](int x) { return elementAt(progress, progress->mapToGlobal(QPoint(x, progress->height() / 2))); };
    const QList<ColourRole> all{ColourRole::FieldBorder, ColourRole::FieldBackground, ColourRole::SelectionBackground,
                                ColourRole::SelectionText, ColourRole::Text};
    for (const int x : {0, progress->width() / 4, progress->width() / 2, progress->width() * 9 / 10}) {
        QCOMPARE(at(x).roles, all);
        QCOMPARE(at(x).name, QStringLiteral("Progress bar"));
    }
    QCOMPARE(at(progress->width() / 4).part, QList<ColourRole>{ColourRole::SelectionBackground});
    QCOMPARE(at(progress->width() * 9 / 10).part, QList<ColourRole>{ColourRole::FieldBackground});
    QCOMPARE(at(progress->width() / 2).part, QList<ColourRole>{ColourRole::SelectionBackground});
    QCOMPARE(at(0).part, QList<ColourRole>{ColourRole::FieldBorder});
    // In the editor: all five rows, only the part clicked framed, and the title names the bar.
    {
        ColourEditorWindow editor(true);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        editor.showElement(at(progress->width() * 9 / 10));
        QCOMPARE(editor.findChild<QLabel*>(QStringLiteral("clickedItemTitle"))->text(), QStringLiteral("Clicked item: Progress bar"));
        for (const ColourRole role : all)
            QVERIFY(editor.roleLabel(role) != nullptr);
        QVERIFY(isFramed(editor.roleLabel(ColourRole::FieldBackground)));
        QVERIFY(!isFramed(editor.roleLabel(ColourRole::SelectionBackground)));
        // The border of a field stands on the same row as its background.
        QCOMPARE(editor.roleLabel(ColourRole::FieldBorder), editor.roleLabel(ColourRole::FieldBackground));
        // The window's background is not among them: only a click beside the bar, on the status bar, gives it.
        QVERIFY(editor.roleLabel(ColourRole::WindowBackground) == nullptr);
        QStatusBar* status = mainWindow.statusBar();
        const QPoint beside = progress->mapTo(status, QPoint(-3, progress->height() / 2));
        QCOMPARE(elementAt(status, status->mapToGlobal(beside)).name, QStringLiteral("Status bar"));
        QVERIFY(elementAt(status, status->mapToGlobal(beside)).roles.contains(ColourRole::WindowBackground));
    }
    // The menu bar: its empty part, and an item under the mouse.
    QMenuBar* bar = mainWindow.menuBar();
    const QList<QAction*> menus = bar->actions();
    const QRect file = bar->actionGeometry(menus.first());
    QVERIFY(rolesOf(bar, bar->mapToGlobal(QPoint(bar->width() - 2, bar->height() / 2))).contains(ColourRole::MenuBarBackground));
    QVERIFY(rolesOf(bar, bar->mapToGlobal(file.center())).contains(ColourRole::HoverFill));
    // A list in the list row background, a field in the field background.
    auto* tree = mainWindow.findChild<QTreeWidget*>();
    QVERIFY(rolesOf(tree->viewport(), tree->viewport()->mapToGlobal(QPoint(2, tree->viewport()->height() - 2)))
                .contains(ColourRole::ListRowBackground));
    auto* field = mainWindow.findChild<QLineEdit*>();
    QVERIFY(field != nullptr);
    QVERIFY(rolesOf(field, field->mapToGlobal(field->rect().center())).contains(ColourRole::FieldBackground));
}

void TestUiThemeEditor::theGroupBackgroundSaysItFollowsTheWindowBackground()
{
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::GroupBackground));
    QCOMPARE(followsText(editor.roleLabel(ColourRole::GroupBackground)), QStringLiteral("Background, Line soft"));
    // The new rows and the renamed ones, each with its code name.
    QCOMPARE(roleName(ColourRole::FieldBackground), QStringLiteral("Field background"));
    QCOMPARE(roleName(ColourRole::FieldAlternateRow), QStringLiteral("List row alternate"));
    QCOMPARE(groupOf(ColourRole::ListRowBackground), groupOf(ColourRole::FieldBackground) + 1);
    QCOMPARE(groupOf(ColourRole::SidebarBackground), groupOf(ColourRole::WindowBackground));
    QCOMPARE(groupOf(ColourRole::PreviewBackground), groupOf(ColourRole::WindowBackground));
    QCOMPARE(groupOf(ColourRole::MenuBarBackground), groupOf(ColourRole::MenuBackground));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::ListRowBackground));
    QVERIFY(qobject_cast<QLabel*>(editor.roleLabel(ColourRole::ListRowBackground))->text().contains(QStringLiteral("(ListText, ListRowBackground)")));
}

void TestUiThemeEditor::aGroupRowsIndentIsInTheGroupRowBackground()
{
    ColourTable colours = ColourTable::dark();
    colours.setColour(ColourRole::GroupRowBackground, QColor(0x12, 0x80, 0x34));
    chrono::useColours(colours);
    SampleTree tree(false);
    tree.resize(500, 300);
    tree.show();
    QVERIFY(QTest::qWaitForWindowExposed(&tree));
    // A group row that is not selected.
    QTreeWidgetItem* group = nullptr;
    for (int i = 0; i < tree.topLevelItemCount(); ++i) {
        if (group == nullptr && tree.topLevelItem(i)->childCount() > 0)
            group = tree.topLevelItem(i);
    }
    QVERIFY(group != nullptr);
    tree.clearSelection();
    tree.scrollToItem(group);
    const QRect row = tree.visualItemRect(group);
    const QImage image = tree.grab().toImage();
    const qreal ratio = image.devicePixelRatio();
    const QPoint indent = tree.viewport()->mapTo(&tree, QPoint(1, row.center().y()));
    QCOMPARE(image.pixelColor(indent * ratio), QColor(0x12, 0x80, 0x34));
    chrono::useColours(ColourTable::dark());
}

void TestUiThemeEditor::everyElementOfTheSampleWindowsHasAName()
{
    QSettings settings(m_folder.filePath(QStringLiteral("names.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    mainWindow.show();
    settingsWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    // Every widget a click can find colours for, at its middle, names what it is.
    QStringList nameless;
    QSet<QString> names;
    for (QWidget* window : {static_cast<QWidget*>(&mainWindow), static_cast<QWidget*>(&settingsWindow)}) {
        QList<QWidget*> widgets = window->findChildren<QWidget*>();
        widgets.prepend(window);
        for (QWidget* widget : widgets) {
            const ClickedElement element = elementAt(widget, widget->mapToGlobal(widget->rect().center()));
            if (element.roles.isEmpty())
                continue;
            if (element.name.isEmpty())
                nameless.append(QString::fromLatin1(widget->metaObject()->className()) + u' ' + widget->objectName());
            names.insert(element.name);
        }
    }
    QVERIFY2(nameless.isEmpty(), qPrintable(nameless.join(u'|')));
    for (const QString& expected : {QStringLiteral("Progress bar"), QStringLiteral("Field"), QStringLiteral("Dropdown"),
                                    QStringLiteral("Button"), QStringLiteral("Main menu"), QStringLiteral("Tick box"),
                                    QStringLiteral("Slider"), QStringLiteral("Scroll bar"), QStringLiteral("Status bar")})
        QVERIFY2(names.contains(expected), qPrintable(expected));
    // A disabled element says so.
    QLineEdit field;
    field.setEnabled(false);
    QCOMPARE(elementAt(&field, field.mapToGlobal(QPoint(2, 2))).name, QStringLiteral("Disabled field"));
}

void TestUiThemeEditor::aDisabledButtonOrDropdownFindsTheDisabledBorder()
{
    // The border of the row "Button disabled".
    QCOMPARE(rowOf(ColourRole::DisabledBorder).name, QStringLiteral("Button disabled"));
    QCOMPARE(roleName(ColourRole::DisabledBorder), QStringLiteral("Button disabled border"));
    // A click on a disabled button or dropdown finds the disabled colours, in place of its own.
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    auto* push = new QPushButton(QStringLiteral("Button"));
    auto* dropdown = new QComboBox;
    auto* editable = new QComboBox;
    editable->setEditable(true);
    auto* field = new QLineEdit;
    auto* tool = new QToolButton;
    tool->setText(QStringLiteral("Tool"));
    for (QWidget* widget : {static_cast<QWidget*>(push), static_cast<QWidget*>(dropdown), static_cast<QWidget*>(editable),
                            static_cast<QWidget*>(field), static_cast<QWidget*>(tool)})
        column->addWidget(widget);
    window.setEnabled(false);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto at = [](QWidget* widget) { return elementAt(widget, widget->mapToGlobal(widget->rect().center())); };
    QCOMPARE(at(push).name, QStringLiteral("Disabled button"));
    QCOMPARE(at(dropdown).name, QStringLiteral("Disabled dropdown"));
    QCOMPARE(at(editable).name, QStringLiteral("Disabled editable dropdown"));
    for (QWidget* widget : {static_cast<QWidget*>(push), static_cast<QWidget*>(dropdown), static_cast<QWidget*>(editable)}) {
        QVERIFY(at(widget).roles.contains(ColourRole::DisabledBorder));
        QVERIFY(!at(widget).roles.contains(ColourRole::ButtonBorder));
        QVERIFY(!at(widget).roles.contains(ColourRole::FieldBorder));
        QVERIFY(!at(widget).roles.contains(ColourRole::ButtonText));
    }
    for (QWidget* widget : {static_cast<QWidget*>(push), static_cast<QWidget*>(dropdown), static_cast<QWidget*>(tool)}) {
        for (const ColourRole role : {ColourRole::ButtonDisabledTop, ColourRole::ButtonDisabledBottom, ColourRole::ButtonTextDisabled})
            QVERIFY(at(widget).roles.contains(role));
        for (const ColourRole role : {ColourRole::ButtonTop, ColourRole::ButtonBottom, ColourRole::TextDisabled})
            QVERIFY(!at(widget).roles.contains(role));
    }
    // A disabled field keeps its own border.
    QVERIFY(at(field).roles.contains(ColourRole::FieldBorder));
    QVERIFY(!at(field).roles.contains(ColourRole::DisabledBorder));
    // The editor frames the row.
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.showElement(at(push));
    QVERIFY(isFramed(editor.roleLabel(ColourRole::DisabledBorder)));
}

namespace {

class PlainSection : public CSettingsSection
{
public:
    PlainSection() { addGroup(QStringLiteral("Heading")); }
    QString title() const override { return QStringLiteral("Section"); }
    bool hasChanges() const override { return false; }
    void save() override {}
    void revert() override {}
    void restoreDefaults() override {}
};

} // namespace

void TestUiThemeEditor::aClickOnAGroupTitleShowsItsColour()
{
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    auto* plain = new QGroupBox(QStringLiteral("Title"));
    auto* ticked = new QGroupBox(QStringLiteral("With a tick box"));
    ticked->setCheckable(true);
    auto* section = new PlainSection;
    for (QWidget* widget : {static_cast<QWidget*>(plain), static_cast<QWidget*>(ticked), static_cast<QWidget*>(section)}) {
        widget->setMinimumSize(300, 80);
        column->addWidget(widget);
    }
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    using Roles = QList<ColourRole>;
    for (QGroupBox* box : {plain, ticked}) {
        QStyleOptionGroupBox option;
        option.initFrom(box);
        option.text = box->title();
        option.lineWidth = 1;
        option.subControls = QStyle::SC_GroupBoxFrame | QStyle::SC_GroupBoxLabel;
        if (box->isCheckable())
            option.subControls |= QStyle::SC_GroupBoxCheckBox;
        const QPoint title = box->style()->subControlRect(QStyle::CC_GroupBox, &option, QStyle::SC_GroupBoxLabel, box).center();
        QCOMPARE(elementAt(box, box->mapToGlobal(title)).roles, Roles{ColourRole::GroupTitle});
        QCOMPARE(elementAt(box, box->mapToGlobal(box->rect().center())).roles,
                 (Roles{ColourRole::GroupTitle, ColourRole::GroupBackground, ColourRole::GroupBorder}));
        box->setEnabled(false);
        QCOMPARE(elementAt(box, box->mapToGlobal(title)).roles, Roles{ColourRole::TextDisabled});
    }
    QWidget* heading = section->groupHeading(0);
    QCOMPARE(elementAt(heading, heading->mapToGlobal(heading->rect().center())).roles, Roles{ColourRole::GroupTitle});
    section->setEnabled(false);
    QCOMPARE(elementAt(heading, heading->mapToGlobal(heading->rect().center())).roles, Roles{ColourRole::TextDisabled});
}

namespace {

// A box of the layout the owner agreed: its title, its column names, its rows; "-" in front of a row is a gap above it.
struct AgreedBox {
    QString section;
    QString box;
    QStringList columns;
    QStringList rows;
};

QList<AgreedBox> agreedLayout()
{
    const auto one = [](const char* section, const char* box, const char* columns, const char* rows) {
        return AgreedBox{QLatin1String(section), QLatin1String(box), QString::fromLatin1(columns).split(u' '),
                         QString::fromLatin1(rows).split(u'|')};
    };
    return {
        one("Window", "Window", "Foreground Background", "Window|Sidebar|Toolbar|Window separator"),
        one("Window", "Tabs", "Background", "Tab|Tab selected"),
        one("Window", "Splitter", "Foreground Background", "Splitter"),
        one("Window", "Preview panel", "Foreground Background", "Preview panel|Preview tab"),
        one("Settings group", "Settings group", "Foreground Background Border", "Group title|Group"),
        one("Text", "Text", "Foreground", "Normal text|Secondary text|Disabled text|Alarm text|Warning text"),
        one("Links", "Links", "Foreground", "Link|Link visited"),
        one("Selection and focus", "Selection", "Foreground Background", "Selection"),
        one("Selection and focus", "Focus and hover outline", "Border", "Focus and hover outline"),
        one("Buttons", "Button", "Foreground Background Border", "Button|Button pressed|Button disabled"),
        one("Buttons", "Glyphs", "Foreground", "Glyphs"),
        one("Icon buttons", "Icon button", "Foreground Background Border", "Icon button|Icon button active|Icon button hover"),
        one("Fields", "Field", "Foreground Background Border", "Field|Field placeholder"),
        one("Lists", "List", "Foreground Background Border",
            "List row|List row alternate|List row selected|List row hover|List group row|List border"),
        one("Lists", "List header", "Foreground Background Border", "Header|Header alternate|Header border"),
        one("Menus and tooltips", "Tooltip", "Foreground Background", "Tooltip"),
        one("Menus and tooltips", "Menu", "Foreground Background",
            "Main menu|Main menu disabled|-Menu dropdown|Menu dropdown disabled"),
        one("Scroll bars", "Scroll bar", "Background", "Scroll bar|Scroll bar handle|Scroll bar handle hover"),
        one("Sliders", "Slider", "Foreground Background Border",
            "Slider|Slider handle|Slider tick marks|Slider tick marks alternate"),
        one("Sliders", "Slider disabled", "Foreground Background Border",
            "Slider disabled|Slider handle disabled|Slider tick marks disabled|Slider tick marks alternate disabled"),
        one("Radio buttons, checkboxes", "Radio buttons", "Foreground Background Border",
            "Not selected|Selected|-Not selected disabled|Selected disabled"),
        one("Radio buttons, checkboxes", "Checkboxes", "Foreground Background Border",
            "Not ticked|Ticked|-Not ticked disabled|Ticked disabled"),
        one("Keys", "Keys", "Foreground", "Key that can be taken|Key in use"),
        one("Frames", "Frames", "Border", "Frame light side|Frame dark side"),
    };
}

} // namespace

void TestUiThemeEditor::everySectionHasItsBoxesAndRows()
{
    for (const int scale : {100, 115}) {
        chrono::setProgramScale(scale);
        const auto restore = qScopeGuard([] { chrono::setProgramScale(100); });
        ColourEditorWindow editor(true);
        editor.showCodeNames(false);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        auto* groups = editor.findChild<QListWidget*>();
        const QList<AgreedBox> layout = agreedLayout();
        QStringList sections;
        for (const AgreedBox& box : layout) {
            if (!sections.contains(box.section))
                sections.append(box.section);
        }
        // The list on the left: the base colours, then the sections; every name fits, also bold.
        QCOMPARE(groups->count(), sections.size() + 1);
        for (int i = 0; i < groups->count(); ++i) {
            QFont bold = groups->font();
            bold.setBold(true);
            QVERIFY2(QFontMetrics(bold).horizontalAdvance(groups->item(i)->text()) <= groups->viewport()->width() - 6,
                     qPrintable(groups->item(i)->text()));
        }
        QVERIFY(!groups->horizontalScrollBar()->isVisible());
        for (int section = 0; section < sections.size(); ++section) {
            QCOMPARE(groups->item(section + 1)->text(), sections.at(section));
            groups->setCurrentRow(section + 1);
            QCoreApplication::processEvents();
            QList<AgreedBox> agreed;
            for (const AgreedBox& box : layout) {
                if (box.section == sections.at(section))
                    agreed.append(box);
            }
            const QList<QGroupBox*> boxes = editor.findChildren<QGroupBox*>();
            QCOMPARE(boxes.size(), agreed.size());
            // Where each column stands, the same in every box.
            QHash<QString, int> places;
            int bottom = -1;
            for (int i = 0; i < boxes.size(); ++i) {
                QCOMPARE(boxes.at(i)->title(), agreed.at(i).box);
                QVERIFY(boxes.at(i)->y() > bottom);
                bottom = boxes.at(i)->geometry().bottom();
                QStringList columns;
                QList<QWidget*> rows;
                for (QLabel* label : boxes.at(i)->findChildren<QLabel*>()) {
                    if (QStringList{QStringLiteral("Foreground"), QStringLiteral("Background"), QStringLiteral("Border")}
                            .contains(label->text())) {
                        columns.append(label->text());
                        const int x = middleOf(editor, label);
                        QVERIFY2(qAbs(places.value(label->text(), x) - x) <= 1, qPrintable(boxes.at(i)->title()));
                        places.insert(label->text(), x);
                    }
                }
                QCOMPARE(columns, agreed.at(i).columns);
                for (const RoleRow& row : roleGroups().at(section).boxes.at(i).rows)
                    rows.append(editor.roleLabel(row.roles().constFirst()));
                QStringList names;
                int step = 0;
                for (int row = 0; row < rows.size(); ++row) {
                    QCOMPARE(lineOf(rows.at(row))->parentWidget(), boxes.at(i));
                    QString name = qobject_cast<QLabel*>(rows.at(row))->text();
                    if (row > 0) {
                        const int down = placeOf(editor, rows.at(row)).y() - placeOf(editor, rows.at(row - 1)).y();
                        // The first step between two rows is a plain one in every box; a gap is clearly more.
                        if (step == 0)
                            step = down;
                        if (down > step + 6)
                            name.prepend(u'-');
                    }
                    names.append(name);
                    // Each patch under the name of its column.
                    for (QPushButton* patch : patchesBeside(editor, rows.at(row))) {
                        const QString column = patch->toolTip().section(u' ', 0, 0);
                        if (places.contains(column))
                            QVERIFY(qAbs(middleOf(editor, placeHolding(patch)) - places.value(column)) <= 2);
                    }
                }
                QCOMPARE(names, agreed.at(i).rows);
            }
        }
    }
}

void TestUiThemeEditor::aFoundRowInABoxComesIntoView()
{
    ColourEditorWindow editor(true);
    editor.resize(960, 400);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The last row of the second box, below the bottom of the window.
    editor.showRoles({ColourRole::TickOnDisabledMark});
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TickOnDisabledMark));
    QCoreApplication::processEvents();
    QWidget* row = editor.roleLabel(ColourRole::TickOnDisabledMark);
    QVERIFY(isFramed(row));
    // Both its lines, whole.
    QCOMPARE(row->visibleRegion().boundingRect(), row->rect());
    for (const QWidget* place : placesBeside(row))
        QCOMPARE(place->visibleRegion().boundingRect(), place->rect());
    QVERIFY(editor.findChild<QScrollArea*>()->verticalScrollBar()->value() > 0);
}

void TestUiThemeEditor::noNameHoldsPunctuation()
{
    const auto plain = [](const QString& name) {
        return !name.isEmpty() && std::all_of(name.begin(), name.end(), [](QChar one) { return one.isLetterOrNumber() || one == u' '; });
    };
    // Only the base colours have the word Gradient.
    for (const RoleGroup& group : roleGroups()) {
        // The one comma is the owner's own wish (D-069).
        QStringList names{group.name == QStringLiteral("Radio buttons, checkboxes") ? QString(group.name).remove(u',') : group.name};
        for (const RoleBox& box : group.boxes) {
            names.append(box.name);
            for (const RoleRow& row : box.rows)
                names.append(row.name);
        }
        for (const ColourRole role : group.roles())
            names.append(roleName(role));
        for (const QString& name : names) {
            QVERIFY2(plain(name), qPrintable(name));
            QVERIFY2(!name.contains(QStringLiteral("Gradient"), Qt::CaseInsensitive), qPrintable(name));
        }
    }
    for (int i = 0; i < chrono::baseColourCount; ++i)
        QVERIFY2(plain(baseColourName(static_cast<BaseColour>(i))), qPrintable(baseColourName(static_cast<BaseColour>(i))));
    // The title of the colour picker: the row, and which of its colours.
    QCOMPARE(roleName(ColourRole::TextLink), QStringLiteral("Link"));
    QCOMPARE(roleName(ColourRole::ButtonText), QStringLiteral("Button foreground"));
    QCOMPARE(roleName(ColourRole::ButtonTop), QStringLiteral("Button background top"));
    QCOMPARE(roleName(ColourRole::ButtonBottom), QStringLiteral("Button background bottom"));
    QCOMPARE(roleName(ColourRole::ButtonBorder), QStringLiteral("Button border"));
    QCOMPARE(roleName(ColourRole::TooltipBackground), QStringLiteral("Tooltip background"));
}

void TestUiThemeEditor::theNewRowsSayWhatTheyFollow()
{
    using enum ColourRole;
    ColourEditorWindow editor(true);
    open4071(editor, true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const std::pair<ColourRole, QString> rows[] = {
        {GroupTitle, QStringLiteral("Text")},
        {GroupBackground, QStringLiteral("Background, Line soft")},
        {MessageDanger, QStringLiteral("Critical")},
        {ButtonTextDisabled, QStringLiteral("Text disabled, Gradient disabled, Line soft")},
    };
    for (const auto& [role, expected] : rows) {
        editor.findChild<QListWidget*>()->setCurrentRow(groupOf(role));
        QCoreApplication::processEvents();
        QWidget* name = editor.roleLabel(role);
        const QString shown = followsText(name);
        QCOMPARE(shown, expected);
    }
    // Every text is shown on the background it stands on.
    QCOMPARE(backgroundOfText(GroupTitle), std::optional<ColourRole>(WindowBackground));
    QCOMPARE(backgroundOfText(MessageDanger), std::optional<ColourRole>(WindowBackground));
    QCOMPARE(backgroundOfText(KeyFree), std::optional<ColourRole>(ButtonTop));
    QCOMPARE(backgroundOfText(KeyTaken), std::optional<ColourRole>(ButtonTop));
    QCOMPARE(backgroundOfText(ButtonTextDisabled), std::optional<ColourRole>(ButtonDisabledTop));
    // The keys work on every box of a section.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(WindowBackground));
    QCoreApplication::processEvents();
    press(editor, Qt::Key_A, Qt::ControlModifier);
    for (const ColourRole role : {WindowBackground, SelectedTab, SplitterGrip, PreviewTab})
        QVERIFY(editor.colours().ownColour(role).isValid());
    press(editor, Qt::Key_A, Qt::ControlModifier | Qt::ShiftModifier);
    for (const ColourRole role : {WindowBackground, SelectedTab, SplitterGrip, PreviewTab})
        QVERIFY(!editor.colours().ownColour(role).isValid());
}

void TestUiThemeEditor::theThemeChoiceIsNamedTheme()
{
    ColourEditorWindow editor(true);
    QStringList texts;
    for (const QLabel* label : editor.findChildren<QLabel*>())
        texts.append(label->text());
    QVERIFY(texts.contains(QStringLiteral("Theme:")));
    QVERIFY(!texts.contains(QStringLiteral("UI theme:")));
}

void TestUiThemeEditor::theAboutWindowIsASampleToo()
{
    QSettings settings(m_folder.filePath(QStringLiteral("about.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow});
    editor.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QAction* about = nullptr;
    for (QAction* menu : mainWindow.menuBar()->actions()) {
        if (menu->text() == QStringLiteral("&Help"))
            about = menu->menu()->actions().constFirst();
    }
    QVERIFY(about != nullptr);
    about->trigger();
    QPointer<CAboutBox> box = mainWindow.findChild<CAboutBox*>();
    QVERIFY(box != nullptr);
    QVERIFY(QTest::qWaitForWindowExposed(box));
    QVERIFY(!box->isModal());
    QCOMPARE(CWindowBlocker::current(), nullptr);
    QCOMPARE(box->windowTitle(), QStringLiteral("About Chrono UI Theme Editor"));
    QStringList texts;
    QLabel* link = nullptr;
    for (QLabel* label : box->findChildren<QLabel*>()) {
        texts.append(label->text());
        if (label->text().contains(QStringLiteral("https://github.com/rob-vandenberg/chrono-cpp-library")))
            link = label;
    }
    QVERIFY(texts.contains(QStringLiteral("Chrono UI Theme Editor " UI_THEME_EDITOR_VERSION)));
    QVERIFY(texts.contains(QStringLiteral("Copyright © 2026 Rob Vandenberg")));
    QVERIFY(link != nullptr && !link->openExternalLinks());
    auto* license = box->findChild<QPlainTextEdit*>();
    QVERIFY(license->toPlainText().size() > 500);
    // A click shows the colours of the part, and leaves the window open.
    const QList<QPushButton*> buttons = box->findChildren<QPushButton*>();
    QCOMPARE(buttons.size(), 2);
    for (QPushButton* button : buttons) {
        QTest::mouseClick(button, Qt::LeftButton);
        QVERIFY(editor.shownRoles().contains(ColourRole::ButtonTop));
    }
    QTest::mouseClick(license->viewport(), Qt::LeftButton);
    const QList<ColourRole> shown = editor.shownRoles();
    QCOMPARE(QSet<ColourRole>(shown.begin(), shown.end()),
             (QSet<ColourRole>{ColourRole::FieldBackground, ColourRole::FieldText, ColourRole::GroupBorder}));
    QTest::mouseClick(link, Qt::LeftButton, {}, QPoint(10, link->height() / 2));
    QVERIFY(editor.shownRoles().contains(ColourRole::TextLink));
    auto* icon = box->findChild<QLabel*>(QStringLiteral("sampleAboutIcon"));
    QVERIFY(icon != nullptr);
    QTest::mouseClick(icon, Qt::LeftButton);
    QVERIFY(isFramed(editor.baseLabel(BaseColour::Information)));
    QTest::keyClick(box, Qt::Key_Escape);
    QTest::keyClick(box, Qt::Key_Return);
    QVERIFY(box->isVisible());
    // Chosen again: the same window.
    about->trigger();
    QCOMPARE(mainWindow.findChildren<CAboutBox*>().size(), 1);
    // The colours being edited reach the icon and the frame of the licence.
    ColourTable colours = ColourTable::dark();
    colours.setBase(BaseColour::Information, QColor(0x12, 0xc4, 0x56));
    colours.setColour(ColourRole::GroupBorder, QColor(0xe0, 0x10, 0x20));
    chrono::useColours(colours);
    const auto restore = qScopeGuard([] { chrono::useColours(ColourTable::dark()); });
    const auto holds = [](const QImage& image, const QColor& colour) {
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                if (image.pixelColor(x, y) == colour)
                    return true;
            }
        }
        return false;
    };
    QTRY_VERIFY(holds(icon->pixmap().toImage(), QColor(0x12, 0xc4, 0x56)));
    QVERIFY(holds(license->parentWidget()->grab().toImage(), QColor(0xe0, 0x10, 0x20)));
    // The close button of its title bar closes it; so does its sample main window.
    QVERIFY(box->close());
    QTRY_VERIFY(box.isNull());
    about->trigger();
    box = mainWindow.findChild<CAboutBox*>();
    QVERIFY(box != nullptr);
    mainWindow.close();
    QTRY_VERIFY(box.isNull());
}

void TestUiThemeEditor::theSampleMessageBoxesDoNotBlockAndStayOpen()
{
    QSettings settings(m_folder.filePath(QStringLiteral("messages.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow});
    editor.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    // Opened from the Dialogs menu: shown at once, without blocking.
    QAction* information = nullptr;
    for (QAction* menu : mainWindow.menuBar()->actions()) {
        if (menu->text() == QStringLiteral("&Dialogs"))
            information = menu->menu()->actions().constFirst();
    }
    QVERIFY(information != nullptr);
    information->trigger();
    auto* box = mainWindow.findChild<CDialogBox*>(QStringLiteral("sampleMessageInformation"));
    QVERIFY(box != nullptr);
    QVERIFY(QTest::qWaitForWindowExposed(box));
    QVERIFY(!box->isModal());
    QCOMPARE(box->windowModality(), Qt::NonModal);
    QCOMPARE(CWindowBlocker::current(), nullptr);
    // The editor and the sample window go on: a click on the main window finds its colours.
    QVERIFY(editor.isEnabled() && mainWindow.isEnabled());
    // A click on its OK button shows the button colours, and the box stays open.
    QAbstractButton* ok = box->pushButton(CDialogBox::Ok);
    QVERIFY(ok != nullptr);
    QTest::mouseClick(ok, Qt::LeftButton, {}, ok->rect().center());
    QVERIFY(editor.showsClickedItem());
    QVERIFY(editor.shownRoles().contains(ColourRole::ButtonTop));
    QVERIFY(box->isVisible());
    // Esc and Enter leave it open.
    QTest::keyClick(box, Qt::Key_Escape);
    QTest::keyClick(box, Qt::Key_Return);
    QVERIFY(box->isVisible());
    // Choosing it again opens no second box.
    information->trigger();
    QCOMPARE(mainWindow.findChildren<CDialogBox*>(QStringLiteral("sampleMessageInformation")).size(), 1);
    // Each kind has its own box, with the buttons the program gives it.
    showSampleMessage(&mainWindow, SampleMessage::Discard);
    auto* discard = mainWindow.findChild<CDialogBox*>(QStringLiteral("sampleMessageDiscard"));
    QVERIFY(discard != nullptr);
    QVERIFY(discard->pushButton(CDialogBox::Ok) != nullptr && discard->pushButton(CDialogBox::Cancel) != nullptr);
    QCOMPARE(discard->buttons().size(), 3);
    // The close button of its title bar closes it.
    const QPointer<CDialogBox> gone(box);
    QVERIFY(box->close());
    QTRY_VERIFY(gone.isNull());
    // It follows colour changes at once.
    ColourTable colours = ColourTable::dark();
    colours.setColour(ColourRole::WindowBackground, QColor(0x12, 0x34, 0x56));
    chrono::useColours(colours);
    QCOMPARE(chrono::coloursOf(discard).colour(ColourRole::WindowBackground), QColor(0x12, 0x34, 0x56));
    chrono::useColours(ColourTable::dark());
    // It closes with the sample main window.
    const QPointer<CDialogBox> second(discard);
    mainWindow.close();
    QTRY_VERIFY(second.isNull());
}

void TestUiThemeEditor::aGroupRowATabAndAMenuBarItemShowAllTheirColours()
{
    QSettings settings(m_folder.filePath(QStringLiteral("all-states.ini")), QSettings::IniFormat);
    SampleMainWindow window(settings);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    // A group row: every colour of a row, and its own background.
    auto* tree = window.findChild<QTreeWidget*>();
    QTreeWidgetItem* group = tree->topLevelItem(0);
    QVERIFY(group->childCount() > 0);
    const QPoint groupPlace = tree->visualItemRect(group).center();
    const ClickedElement groupRow = elementAt(tree->viewport(), tree->viewport()->mapToGlobal(groupPlace));
    QCOMPARE(groupRow.name, QStringLiteral("Group row"));
    for (const ColourRole role : {ColourRole::GroupRowBackground, ColourRole::HoverFill, ColourRole::SelectedFill,
                                  ColourRole::SelectionBackground, ColourRole::ListText})
        QVERIFY(groupRow.roles.contains(role));
    QVERIFY(!groupRow.part.isEmpty());
    // A tab, selected or not: both its states, Selected tab framed.
    auto* tabs = window.findChild<QTabBar*>();
    QVERIFY(tabs != nullptr && tabs->count() > 1);
    for (int tab = 0; tab < 2; ++tab) {
        const ClickedElement element = elementAt(tabs, tabs->mapToGlobal(tabs->tabRect(tab).center()));
        QCOMPARE(element.name, QStringLiteral("Tab"));
        QVERIFY(element.roles.contains(ColourRole::Tab) && element.roles.contains(ColourRole::SelectedTab));
        QVERIFY(element.part.contains(ColourRole::SelectedTab));
        QVERIFY(!element.part.contains(ColourRole::Tab));
    }
    // A menu bar item: under the mouse and open, the open state framed.
    QMenuBar* bar = window.menuBar();
    const QRect file = bar->actionGeometry(bar->actions().constFirst());
    const ClickedElement item = elementAt(bar, bar->mapToGlobal(file.center()));
    QCOMPARE(item.name, QStringLiteral("Main menu item"));
    QVERIFY(item.roles.contains(ColourRole::HoverFill) && item.roles.contains(ColourRole::SelectionBackground));
    QCOMPARE(item.part, (QList<ColourRole>{ColourRole::SelectionBackground, ColourRole::SelectionText}));
}

namespace {

// Every custom colour white again: they are shared by every picker of the program.
void whiteCustomColours()
{
    for (int cell = 0; cell < customColourCount(); ++cell)
        setCustomColour(cell, Qt::white);
}

template<typename Part>
Part* partOf(ColourPicker& picker, const char* name)
{
    return picker.findChild<Part*>(QLatin1String(name));
}

QSpinBox* numberOf(ColourPicker& picker, const char* name)
{
    return partOf<QSpinBox>(picker, name);
}

void showPicker(ColourPicker& picker)
{
    picker.show();
    QVERIFY(QTest::qWaitForWindowExposed(&picker));
}

} // namespace

void TestUiThemeEditor::theColourPickerHasEveryPartAndAFixedSize()
{
    ColourPicker picker(QColor(0x10, 0x20, 0x30), QStringLiteral("Selection"));
    showPicker(picker);
    QCOMPARE(picker.windowTitle(), QStringLiteral("Selection"));
    QStringList labels;
    for (const QLabel* label : picker.findChildren<QLabel*>())
        labels << label->text();
    for (const char* text : {"&Basic colors", "&Custom colors", "Hu&e:", "&Sat:", "&Val:", "&Red:", "&Green:", "Bl&ue:",
                             "A&lpha channel:", "&HTML:"})
        QVERIFY2(labels.contains(QLatin1String(text)), text);
    for (const char* name : {"basicColours", "customColours", "pickScreenColour", "addToCustomColours",
                             "hueSaturationField", "valueStrip", "colourPreview", "htmlCode"})
        QVERIFY2(picker.findChild<QWidget*>(QLatin1String(name)) != nullptr, name);
    QCOMPARE(partOf<ColourGrid>(picker, "basicColours")->cellCount(), 48);
    QCOMPARE(partOf<ColourGrid>(picker, "customColours")->cellCount(), 16);
    // The size follows the contents and cannot be changed.
    QCOMPARE(picker.layout()->sizeConstraint(), QLayout::SetFixedSize);
    QCOMPARE(picker.minimumSize(), picker.maximumSize());
    // The field and the strip are as high as each other; the strip is right of the field.
    auto* field = partOf<HueSaturationField>(picker, "hueSaturationField");
    auto* strip = partOf<ValueStrip>(picker, "valueStrip");
    QCOMPARE(strip->height(), field->height());
    QVERIFY(strip->x() > field->x() + field->width());
}

void TestUiThemeEditor::theColourGridsPickMoveAndTakeDrops()
{
    whiteCustomColours();
    QColor opening = QColorDialog::standardColor(5);
    opening.setAlpha(100);
    ColourPicker picker(opening, QStringLiteral("Test"));
    showPicker(picker);
    auto* basic = partOf<ColourGrid>(picker, "basicColours");
    auto* custom = partOf<ColourGrid>(picker, "customColours");
    // Qt's standard colours, numbered column by column.
    for (int cell = 0; cell < basic->cellCount(); ++cell)
        QCOMPARE(basic->colourOf(cell), QColorDialog::standardColor(cell));
    QCOMPARE(basic->cellRect(1).left(), basic->cellRect(0).left());
    QVERIFY(basic->cellRect(1).top() > basic->cellRect(0).top());
    // Opening on a basic colour selects its cell.
    QCOMPARE(basic->current(), 5);
    QCOMPARE(basic->selected(), 5);
    // A click picks red, green and blue; the alpha stays.
    QTest::mouseClick(basic, Qt::LeftButton, {}, basic->cellRect(7).center());
    QCOMPARE(picker.colour().rgb(), QColorDialog::standardColor(7).rgb());
    QCOMPARE(picker.colour().alpha(), 100);
    // The arrow keys stop at the edges; Space selects.
    basic->setFocus();
    basic->setCurrent(0);
    QTest::keyClick(basic, Qt::Key_Up);
    QTest::keyClick(basic, Qt::Key_Left);
    QCOMPARE(basic->current(), 0);
    QTest::keyClick(basic, Qt::Key_Right);
    QCOMPARE(basic->current(), 6);
    QTest::keyClick(basic, Qt::Key_Down);
    QCOMPARE(basic->current(), 7);
    QTest::keyClick(basic, Qt::Key_Space);
    QCOMPARE(basic->selected(), 7);
    // Selecting in one grid clears the other.
    QTest::mouseClick(custom, Qt::LeftButton, {}, custom->cellRect(2).center());
    QCOMPARE(custom->selected(), 2);
    QCOMPARE(basic->selected(), -1);
    // A colour dropped on the custom grid goes into the cell under the mouse; the basic grid takes no drops.
    QVERIFY(!basic->acceptDrops());
    QMimeData data;
    data.setColorData(QColor(0x12, 0x34, 0x56));
    const QPoint cell3 = custom->cellRect(3).center();
    QDragEnterEvent enter(cell3, Qt::CopyAction, &data, Qt::LeftButton, {});
    QApplication::sendEvent(custom, &enter);
    QDropEvent drop(QPointF(cell3), Qt::CopyAction, &data, Qt::LeftButton, {});
    QApplication::sendEvent(custom, &drop);
    QCOMPARE(customColour(3), QColor(0x12, 0x34, 0x56));
    whiteCustomColours();
}

void TestUiThemeEditor::theColourFieldAndTheValueStripSetTheColour()
{
    ColourPicker picker(QColor::fromHsv(10, 20, 150), QStringLiteral("Test"));
    showPicker(picker);
    auto* field = partOf<HueSaturationField>(picker, "hueSaturationField");
    auto* strip = partOf<ValueStrip>(picker, "valueStrip");
    QTest::mouseClick(field, Qt::LeftButton, {}, field->placeOf(120, 200));
    QVERIFY(qAbs(numberOf(picker, "hue")->value() - 120) <= 2);
    QVERIFY(qAbs(numberOf(picker, "saturation")->value() - 200) <= 2);
    // The value stays as it is.
    QCOMPARE(numberOf(picker, "value")->value(), 150);
    // The right edge is hue 0; points outside are clamped to the edges.
    QTest::mouseClick(field, Qt::LeftButton, {}, QPoint(field->width() - 2, field->height() / 2));
    QCOMPARE(numberOf(picker, "hue")->value(), 0);
    QTest::mouseClick(field, Qt::LeftButton, {}, QPoint(-30, -30));
    QCOMPARE(numberOf(picker, "hue")->value(), 359);
    QCOMPARE(numberOf(picker, "saturation")->value(), 255);
    // The strip sets the value; hue and saturation stay.
    QTest::mouseClick(strip, Qt::LeftButton, {}, QPoint(strip->width() / 3, strip->heightOf(100)));
    QVERIFY(qAbs(numberOf(picker, "value")->value() - 100) <= 2);
    QCOMPARE(numberOf(picker, "hue")->value(), 359);
    QCOMPARE(numberOf(picker, "saturation")->value(), 255);
}

void TestUiThemeEditor::theNumberFieldsStayInStep()
{
    ColourPicker picker(QColor(0x10, 0x20, 0x30), QStringLiteral("Test"));
    QList<QColor> changes;
    connect(&picker, &ColourPicker::colourChanged, this, [&changes](const QColor& colour) { changes << colour; });
    showPicker(picker);
    numberOf(picker, "saturation")->setValue(255);
    numberOf(picker, "value")->setValue(255);
    numberOf(picker, "hue")->setValue(120);
    QCOMPARE(numberOf(picker, "red")->value(), 0);
    QCOMPARE(numberOf(picker, "green")->value(), 255);
    QCOMPARE(numberOf(picker, "blue")->value(), 0);
    QCOMPARE(partOf<QLineEdit>(picker, "htmlCode")->text(), QStringLiteral("#00ff00"));
    numberOf(picker, "red")->setValue(255);
    QCOMPARE(numberOf(picker, "hue")->value(), 60);
    // A grey has no hue: hue 0.
    numberOf(picker, "green")->setValue(255);
    numberOf(picker, "blue")->setValue(255);
    QCOMPARE(numberOf(picker, "hue")->value(), 0);
    QCOMPARE(numberOf(picker, "saturation")->value(), 0);
    // Alpha changes only the alpha.
    numberOf(picker, "alpha")->setValue(64);
    QCOMPARE(picker.colour(), QColor(255, 255, 255, 64));
    QCOMPARE(partOf<QLineEdit>(picker, "htmlCode")->text(), QStringLiteral("#ffffff40"));
    // Every change was reported, the last one being the colour shown.
    QCOMPARE(changes.last(), QColor(255, 255, 255, 64));
}

void TestUiThemeEditor::thePreviewShowsTheNewColourAboveTheOld()
{
    const QColor old(0x10, 0x20, 0x30);
    ColourPicker picker(old, QStringLiteral("Test"));
    QColor reported;
    connect(&picker, &ColourPicker::colourChanged, this, [&reported](const QColor& colour) { reported = colour; });
    showPicker(picker);
    auto* preview = partOf<ColourPreview>(picker, "colourPreview");
    typeCode(picker, QStringLiteral("#c0d0e0"));
    QImage image = preview->grab().toImage();
    const qreal ratio = image.devicePixelRatio();
    const auto pixel = [&image, ratio](const QPoint& place) { return image.pixelColor((QPointF(place) * ratio).toPoint()); };
    QCOMPARE(pixel(preview->newHalf().center()), QColor(0xc0, 0xd0, 0xe0));
    QCOMPARE(pixel(preview->oldHalf().center()), old);
    // A see-through colour shows the checkerboard behind it: light and dark squares.
    typeCode(picker, QStringLiteral("#00000000"));
    image = preview->grab().toImage();
    const QPoint corner = preview->newHalf().topLeft() + QPoint(2, 2);
    const QPoint nextSquare = corner + QPoint(chrono::scaledSize(8), 0);
    QVERIFY(pixel(corner) != pixel(nextSquare));
    QCOMPARE(pixel(preview->oldHalf().center()), old);
    // A click on the bottom half puts the old colour back, everywhere.
    QTest::mouseClick(preview, Qt::LeftButton, {}, preview->oldHalf().center());
    QCOMPARE(picker.colour(), old);
    QCOMPARE(reported, old);
    QCOMPARE(partOf<QLineEdit>(picker, "htmlCode")->text(), QStringLiteral("#102030"));
    // A click on the top half changes nothing.
    typeCode(picker, QStringLiteral("#405060"));
    QTest::mouseClick(preview, Qt::LeftButton, {}, preview->newHalf().center());
    QCOMPARE(picker.colour(), QColor(0x40, 0x50, 0x60));
}

void TestUiThemeEditor::theHtmlFieldTakesTheThemeFilesCodes()
{
    ColourPicker picker(QColor(0x10, 0x20, 0x30), QStringLiteral("Test"));
    showPicker(picker);
    auto* field = partOf<QLineEdit>(picker, "htmlCode");
    QCOMPARE(field->text(), QStringLiteral("#102030"));
    typeCode(picker, QStringLiteral("#11223380"));
    QCOMPARE(picker.colour(), QColor(0x11, 0x22, 0x33, 128));
    QCOMPARE(numberOf(picker, "alpha")->value(), 128);
    typeCode(picker, QStringLiteral("AABBCC"));
    QCOMPARE(picker.colour(), QColor(0xaa, 0xbb, 0xcc));
    typeCode(picker, QStringLiteral("#123456"));
    typeCode(picker, QStringLiteral("#abc"));
    QCOMPARE(picker.colour(), QColor(0xaa, 0xbb, 0xcc));
    // Shown lower case, with the alpha when it is not 255.
    typeCode(picker, QStringLiteral("#112233"));
    numberOf(picker, "alpha")->setValue(64);
    QCOMPARE(field->text(), QStringLiteral("#11223340"));
    // An incomplete code changes nothing; Enter puts the code back and does not close the picker.
    typeCode(picker, QStringLiteral("#12"));
    QCOMPARE(picker.colour(), QColor(0x11, 0x22, 0x33, 64));
    QTest::keyClick(field, Qt::Key_Return);
    QCOMPARE(field->text(), QStringLiteral("#11223340"));
    QVERIFY(picker.isVisible());
    QCOMPARE(picker.result(), 0);
    // No other letter can be typed.
    QTest::keyClick(field, Qt::Key_End);
    QTest::keyClicks(field, QStringLiteral("g"));
    QCOMPARE(field->text(), QStringLiteral("#11223340"));
    // A pasted code with spaces around it is taken.
    QApplication::clipboard()->setText(QStringLiteral("  #ABCDEF  "));
    field->selectAll();
    QTest::keyClick(field, Qt::Key_V, Qt::ControlModifier);
    QCOMPARE(picker.colour(), QColor(0xab, 0xcd, 0xef));
}

void TestUiThemeEditor::addToCustomColorsFillsTheCellsInTurn()
{
    whiteCustomColours();
    ColourPicker picker(QColor(0x10, 0x20, 0x30, 0x40), QStringLiteral("Test"));
    showPicker(picker);
    auto* add = partOf<QPushButton>(picker, "addToCustomColours");
    auto* custom = partOf<ColourGrid>(picker, "customColours");
    add->click();
    QCOMPARE(customColour(0), QColor(0x10, 0x20, 0x30, 0x40));
    typeCode(picker, QStringLiteral("#405060"));
    add->click();
    QCOMPARE(customColour(1), QColor(0x40, 0x50, 0x60));
    // A cell made current is next; after the 16th comes the 1st.
    QTest::mouseClick(custom, Qt::LeftButton, {}, custom->cellRect(15).center());
    typeCode(picker, QStringLiteral("#708090"));
    add->click();
    add->click();
    QCOMPARE(customColour(15), QColor(0x70, 0x80, 0x90));
    QCOMPARE(customColour(0), QColor(0x70, 0x80, 0x90));
    whiteCustomColours();
}

void TestUiThemeEditor::theCustomColoursAreKept()
{
    whiteCustomColours();
    const QString path = m_folder.filePath(QStringLiteral("custom-colours.ini"));
    {
        QSettings settings(path, QSettings::IniFormat);
        keepCustomColoursIn(&settings);
        QCOMPARE(customColour(2), QColor(Qt::white));
        setCustomColour(2, QColor(0x10, 0x20, 0x30, 0x40));
        setCustomColour(15, QColor(0x50, 0x60, 0x70));
    }
    // The program has ended, and starts again.
    whiteCustomColours();
    QSettings settings(path, QSettings::IniFormat);
    keepCustomColoursIn(&settings);
    QCOMPARE(customColour(2), QColor(0x10, 0x20, 0x30, 0x40));
    QCOMPARE(customColour(15), QColor(0x50, 0x60, 0x70));
    QCOMPARE(customColour(0), QColor(Qt::white));
    // One that can't be read is white again.
    settings.setValue(QStringLiteral("colour-picker/custom-colours"), QStringList{QStringLiteral("nonsense"), QStringLiteral("#ff010203")});
    keepCustomColoursIn(&settings);
    QCOMPARE(customColour(0), QColor(Qt::white));
    QCOMPARE(customColour(1), QColor(1, 2, 3));
    QCOMPARE(customColour(2), QColor(Qt::white));
    whiteCustomColours();
}

void TestUiThemeEditor::pickScreenColorEndsWithEscAndPutsTheColourBack()
{
    ColourPicker picker(QColor(0x10, 0x20, 0x30), QStringLiteral("Test"));
    showPicker(picker);
    auto* pick = partOf<QPushButton>(picker, "pickScreenColour");
    if (!pick->isVisible())
        QSKIP("This desktop does not let a program read the screen.");
    auto* text = partOf<QLabel>(picker, "pickScreenText");
    QVERIFY(text->text().isEmpty());
    pick->click();
    QVERIFY(!pick->isEnabled());
    QVERIFY(!partOf<QPushButton>(picker, "addToCustomColours")->isEnabled());
    for (const QAbstractButton* button : picker.findChild<QDialogButtonBox*>()->buttons())
        QVERIFY(!button->isEnabled());
    QVERIFY(text->text().startsWith(QStringLiteral("Cursor at ")));
    QVERIFY(text->text().endsWith(QStringLiteral("\nPress ESC to cancel")));
    QTest::keyClick(&picker, Qt::Key_Escape);
    QCOMPARE(picker.colour(), QColor(0x10, 0x20, 0x30));
    QVERIFY(picker.isVisible());
    QVERIFY(pick->isEnabled());
    QVERIFY(text->text().isEmpty());
}

void TestUiThemeEditor::escClosesThePickerAndPutsTheOldColourBack()
{
    ColourEditorWindow editor(true);
    ColourTable shown = ColourTable::dark();
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QPushButton* patch = firstRolePatch(editor);
    if (QCheckBox* box = tickBoxOf(patch))
        box->setChecked(true);
    const ColourTable before = shown;
    QColor whileOpen;
    QTimer answer;
    QObject::connect(&answer, &QTimer::timeout, [&] {
        if (auto* picker = qobject_cast<ColourPicker*>(CWindowBlocker::current())) {
            answer.stop();
            typeCode(*picker, QStringLiteral("#21436580"));
            whileOpen = picker->colour();
            QTest::keyClick(picker, Qt::Key_Escape);
        }
    });
    answer.start(20);
    patch->click();
    QCOMPARE(whileOpen, QColor(0x21, 0x43, 0x65, 0x80));
    QVERIFY(shown == before);
}

void TestUiThemeEditor::theBaseColourPatchesStandInOneColumn()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    QCoreApplication::processEvents();
    // The first patch of every row of every group.
    QHash<QWidget*, int> firstOfRow;
    for (QGroupBox* box : editor.findChildren<QGroupBox*>()) {
        for (QPushButton* patch : box->findChildren<QPushButton*>()) {
            const int x = patch->mapTo(&editor, QPoint(0, 0)).x();
            QWidget* row = patch->parentWidget();
            firstOfRow[row] = firstOfRow.contains(row) ? std::min(firstOfRow.value(row), x) : x;
        }
    }
    QVERIFY(firstOfRow.size() > 6);
    const int column = firstOfRow.begin().value();
    for (const int x : std::as_const(firstOfRow))
        QCOMPARE(x, column);
}

void TestUiThemeEditor::aThemeIsSavedAsJson()
{
    const auto read = [](const QString& path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    };
    QDir folder(m_folder.path());
    QVERIFY(folder.mkpath(QStringLiteral("as-json")));
    folder.cd(QStringLiteral("as-json"));
    const QString filter = QStringLiteral("UI theme files (*.json)");

    // An older file is opened; saved under its own name it stays as it is, and a .json stands beside it.
    const QString old = folder.filePath(QStringLiteral("old.ini"));
    const QByteArray oldText = "[ui-theme]\ntheme = dark\nown.focus_ring = #ff0000\n";
    {
        QFile file(old);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(oldText);
    }
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    {
        // It has no HSV table: the question about it, answered with OK.
        Answers answers({QStringLiteral("file:") + old, QStringLiteral("ok")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.offered, QStringList({QStringLiteral("UI theme files (*.json *.xml *.ini)")}));
    }
    QCOMPARE(editor.windowTitle(), QStringLiteral("old.ini - UI Theme Editor"));
    {
        Answers answers({QStringLiteral("file:") + folder.filePath(QStringLiteral("old"))});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.offered, QStringList({filter}));
        QCOMPARE(answers.names, QStringList({QStringLiteral("old.json")}));
        QCOMPARE(answers.asked.size(), 1);
    }
    QCOMPARE(read(old), oldText);
    const QString json = folder.filePath(QStringLiteral("old.json"));
    QVERIFY(read(json).contains("\"focus_ring\": \"#ff0000\""));
    QCOMPARE(editor.windowTitle(), QStringLiteral("old.json - UI Theme Editor"));

    // A name with the ending of another format gets .json in its place, and a file already there is asked about.
    const QString question = QStringLiteral("old.json already exists. Do you want to replace it?");
    for (const QString& name : {QStringLiteral("old.xml"), QStringLiteral("old.XML"), QStringLiteral("old")}) {
        {
            QFile file(json);
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write("{\"editor-theme\": {}}");
        }
        // Cancel goes back to the file dialog, with the name it was about.
        Answers answers({QStringLiteral("file:") + folder.filePath(name), QStringLiteral("cancel"), QStringLiteral("no-file")});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.asked, QStringList({QStringLiteral("file dialog"), question, QStringLiteral("file dialog")}));
        QCOMPARE(answers.names.constLast(), QStringLiteral("old.json"));
        QCOMPARE(read(json), QByteArray("{\"editor-theme\": {}}"));
        Answers yes({QStringLiteral("file:") + folder.filePath(name), QStringLiteral("ok")});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(yes.asked, QStringList({QStringLiteral("file dialog"), question}));
        QVERIFY(read(json).contains("\"focus_ring\": \"#ff0000\""));
        QVERIFY(read(json).contains("\"editor-theme\""));
    }
    QVERIFY(!folder.exists(QStringLiteral("old.xml")) && !folder.exists(QStringLiteral("old")));
    QCOMPARE(read(old), oldText);
    // The light theme has no file, so no name yet.
    editor.findChildren<QRadioButton*>().at(1)->click();
    Answers answers({QStringLiteral("no-file")});
    menuItem(editor, "Save as...")->trigger();
    QCOMPARE(answers.names, QStringList({QString()}));
}

void TestUiThemeEditor::aRefusedFileLeavesTheThemeOnScreen()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    changeAColour(editor);
    const ColourTable shown = editor.colours();
    const QString title = editor.windowTitle();
    const QString path = m_folder.filePath(QStringLiteral("refused.json"));
    for (const QByteArray& content : {QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"base\": {\"accent\": \"#010203\"}, \"own\": {\"text\": 5}}}"),
                                      QByteArray("{\"ui-theme\": {"), QByteArray("<ui-theme theme=\"dark\">")}) {
        {
            QFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write(content);
        }
        QString problem;
        QVERIFY(!editor.load(path, &problem));
        QVERIFY(!problem.isEmpty());
        QCOMPARE(editor.windowTitle(), title);
        QVERIFY(editor.hasUnsavedChanges());
        for (int i = 0; i < chrono::baseColourCount; ++i)
            QCOMPARE(editor.colours().base(static_cast<BaseColour>(i)), shown.base(static_cast<BaseColour>(i)));
        for (int i = 0; i < chrono::colourRoleCount; ++i)
            QCOMPARE(editor.colours().ownColour(static_cast<ColourRole>(i)), shown.ownColour(static_cast<ColourRole>(i)));
    }
}

void TestUiThemeEditor::theTitleNamesTheThemesFile()
{
    const QString lightFile = m_folder.filePath(QStringLiteral("title-light.json"));
    {
        ColourEditorWindow light(false);
        QString problem;
        QVERIFY2(light.save(lightFile, &problem), qPrintable(problem));
    }
    ColourEditorWindow editor(true);
    const QList<QRadioButton*> choices = editor.findChildren<QRadioButton*>();
    QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-dark.json (Library) - UI Theme Editor"));
    choices.at(1)->click();
    QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-light.json (Library) - UI Theme Editor"));
    QString problem;
    QVERIFY2(editor.load(lightFile, &problem), qPrintable(problem));
    QCOMPARE(editor.windowTitle(), QStringLiteral("title-light.json - UI Theme Editor"));
    // Each theme its own file.
    choices.at(0)->click();
    QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-dark.json (Library) - UI Theme Editor"));
    QVERIFY2(editor.save(m_folder.filePath(QStringLiteral("title-dark.json")), &problem), qPrintable(problem));
    QCOMPARE(editor.windowTitle(), QStringLiteral("title-dark.json - UI Theme Editor"));
    choices.at(1)->click();
    QCOMPARE(editor.windowTitle(), QStringLiteral("title-light.json - UI Theme Editor"));
    QVERIFY2(editor.save(m_folder.filePath(QStringLiteral("title-light-2.json")), &problem), qPrintable(problem));
    QCOMPARE(editor.windowTitle(), QStringLiteral("title-light-2.json - UI Theme Editor"));
}

namespace {

} // namespace

void TestUiThemeEditor::theCodeNamesCanBeHidden()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // The group "Menus and tooltips".
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TooltipText));
    QCoreApplication::processEvents();
    editor.showCodeNames(false);
    QCOMPARE(qobject_cast<QLabel*>(editor.roleLabel(ColourRole::TooltipText))->text(), QStringLiteral("Tooltip"));
    // In the view of a clicked item too.
    editor.showRoles({ColourRole::TooltipText});
    QCoreApplication::processEvents();
    QVERIFY(!qobject_cast<QLabel*>(editor.roleLabel(ColourRole::TooltipText))->text().contains(QLatin1Char('(')));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TooltipText));
    QCoreApplication::processEvents();
    editor.showCodeNames(true);
    QCOMPARE(qobject_cast<QLabel*>(editor.roleLabel(ColourRole::TooltipText))->text(),
             QStringLiteral("Tooltip (TooltipText, TooltipBackground)"));
}

void TestUiThemeEditor::showCodeNamesIsKeptWithTheEditorsSettings()
{
    const QString file = m_folder.filePath(QStringLiteral("row-texts.json"));
    QList<bool> told;
    const EditorGeneral::Hooks hooks{.showCodeNames = [&told](bool shown) { told.append(shown); }};
    {
        QSettings settings(file, QSettings::IniFormat);
        // Kept by an older version: ignored, and left where it is (D-050).
        settings.setValue(QStringLiteral("editor/show-follows"), false);
        EditorGeneral general(settings, hooks);
        QVERIFY(general.showsCodeNames());
        EditorGeneralSection section(general);
        QCheckBox* codeNames = section.codeNamesBox();
        QCOMPARE(codeNames->text(), QStringLiteral("Show code names"));
        QVERIFY(codeNames->isChecked());
        for (const QCheckBox* box : section.findChildren<QCheckBox*>())
            QVERIFY2(!box->text().contains(QStringLiteral("follows")), qPrintable(box->text()));
        // In its own group, before Factory reset.
        QCOMPARE(section.groupHeading(section.groupCount() - 2)->text(), QStringLiteral("Colour editor"));
        // At once.
        told.clear();
        codeNames->click();
        QCOMPARE(told.last(), false);
        QVERIFY(section.hasChanges());
        // Revert puts the saved one back, Restore defaults ticks it.
        section.revert();
        QVERIFY(codeNames->isChecked());
        QCOMPARE(told.last(), true);
        codeNames->click();
        section.restoreDefaults();
        QVERIFY(codeNames->isChecked());
        QCOMPARE(told.last(), true);
        codeNames->click();
        section.save();
        QVERIFY(!section.hasChanges());
        settings.sync();
        QCOMPARE(settings.value(QStringLiteral("editor/show-follows")).toBool(), false);
    }
    // The next start.
    QSettings settings(file, QSettings::IniFormat);
    told.clear();
    EditorGeneral general(settings, hooks);
    QVERIFY(!general.showsCodeNames());
    QCOMPARE(told.last(), false);
    EditorGeneralSection section(general);
    QVERIFY(!section.codeNamesBox()->isChecked());
}

void TestUiThemeEditor::aClickOnTheCodeNameTooltipCopiesTheCodeNames()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TooltipText));
    QCoreApplication::processEvents();
    editor.showCodeNames(false);
    QWidget* name = editor.roleLabel(ColourRole::TooltipText);
    QHelpEvent rest(QEvent::ToolTip, QPoint(4, 4), name->mapToGlobal(QPoint(4, 4)));
    QCoreApplication::sendEvent(name, &rest);
    CodeNameTip* tip = CodeNameTip::shown();
    QVERIFY(tip != nullptr);
    QCOMPARE(tip->text(), QStringLiteral("TooltipText, TooltipBackground"));
    QApplication::clipboard()->setText(QStringLiteral("before"));
    QTest::mouseClick(tip, Qt::LeftButton);
    QCOMPARE(QApplication::clipboard()->text(), QStringLiteral("TooltipText, TooltipBackground"));
    QCOMPARE(CodeNameTip::shown(), nullptr);
    // With the code names shown, no such tip.
    editor.showCodeNames(true);
    name = editor.roleLabel(ColourRole::TooltipText);
    QHelpEvent again(QEvent::ToolTip, QPoint(4, 4), name->mapToGlobal(QPoint(4, 4)));
    QCoreApplication::sendEvent(name, &again);
    QCOMPARE(CodeNameTip::shown(), nullptr);
}

void TestUiThemeEditor::theTextOfFieldsAndOfListsAreTwoRows()
{
    for (const bool dark : {true, false}) {
        ColourEditorWindow editor(dark);
        open4071(editor, dark);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        QListWidget* groups = editor.findChild<QListWidget*>();
        // Each in the section of its element: Fields, and Lists.
        QVERIFY(groupOf(ColourRole::FieldText) < groupOf(ColourRole::ListText));
        groups->setCurrentRow(groupOf(ColourRole::FieldText));
        QCoreApplication::processEvents();
        auto* fields = qobject_cast<QLabel*>(editor.roleLabel(ColourRole::FieldText));
        QCOMPARE(fields->text(), QStringLiteral("Field (FieldText, FieldBackground, FieldBorder)"));
        // Field is ticked for its background alone (D-044); both texts follow Text.
        QVERIFY(tickBoxOf(patchesBeside(editor, fields).at(0))->isChecked());
        QVERIFY(!editor.colours().ownColour(ColourRole::FieldText).isValid());
        QVERIFY(!pickersBeside(fields).at(0)->isVisible());
        groups->setCurrentRow(groupOf(ColourRole::ListText));
        QCoreApplication::processEvents();
        auto* lists = qobject_cast<QLabel*>(editor.roleLabel(ColourRole::ListText));
        QCOMPARE(lists->text(), QStringLiteral("List row (ListText, ListRowBackground)"));
        QVERIFY(!tickBoxOf(patchesBeside(editor, lists).at(0))->isChecked());
        QCOMPARE(pickersBeside(lists).at(0)->currentText(), QStringLiteral("Text"));
        QVERIFY(pickersBeside(lists).at(0)->isVisible());
    }
}

void TestUiThemeEditor::aClickOnAFieldOrAListShowsItsOwnText()
{
    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    auto* field = new QLineEdit(QStringLiteral("text"));
    auto* list = new QListWidget;
    list->addItem(QStringLiteral("One"));
    auto* tree = new QTreeWidget;
    tree->addTopLevelItem(new QTreeWidgetItem(QStringList{QStringLiteral("One")}));
    layout->addWidget(field);
    layout->addWidget(list);
    layout->addWidget(tree);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const QList<ColourRole> ofField = rolesOf(field, field->mapToGlobal(QPoint(5, 5)));
    QVERIFY(ofField.contains(ColourRole::FieldText));
    QVERIFY(!ofField.contains(ColourRole::ListText));
    for (QAbstractItemView* view : {static_cast<QAbstractItemView*>(list), static_cast<QAbstractItemView*>(tree)}) {
        const QPoint row = view->visualRect(view->model()->index(0, 0)).center();
        const QList<ColourRole> ofRow = rolesOf(view->viewport(), view->viewport()->mapToGlobal(row));
        QVERIFY(ofRow.contains(ColourRole::ListText));
        QVERIFY(!ofRow.contains(ColourRole::FieldText));
    }
}

void TestUiThemeEditor::noSectionScrollsSidewaysAtTheFirstWidth()
{
    // With a folder in CHRONO_TEST_PICTURES the test also leaves pictures of eight views there.
    const QString pictures = qEnvironmentVariable("CHRONO_TEST_PICTURES");
    const QStringList shown{QStringLiteral("Selection and focus"), QStringLiteral("Buttons"), QStringLiteral("Fields"),
                            QStringLiteral("Lists"), QStringLiteral("Sliders"), QStringLiteral("Radio buttons, checkboxes"), QStringLiteral("Text"), QStringLiteral("Clicked field")};
    QLineEdit field;
    field.show();
    QVERIFY(QTest::qWaitForWindowExposed(&field));
    QMap<QString, int> widest;
    for (const int scale : {100, 115}) {
        chrono::setProgramScale(scale);
        const auto fullSize = qScopeGuard([] { chrono::setProgramScale(100); });
        for (const bool dark : {true, false}) {
            for (const bool codeNames : {true, false}) {
                ColourEditorWindow editor(dark);
                editor.showCodeNames(codeNames);
                const QSize first(chrono::scaledSize(editorFirstSize.width()), chrono::scaledSize(editorFirstSize.height()));
                editor.resize(first);
                editor.show();
                QVERIFY(QTest::qWaitForWindowExposed(&editor));
                QCOMPARE(editor.width(), first.width());
                auto* groups = editor.findChild<QListWidget*>();
                QVERIFY(!groups->horizontalScrollBar()->isVisible());
                auto* scroll = editor.findChild<QScrollArea*>();
                // Every section, and last the view of a clicked field.
                for (int group = 0; group <= groups->count(); ++group) {
                    const bool clicked = group == groups->count();
                    if (clicked)
                        editor.showElement({QStringLiteral("Field"), rolesOf(&field, field.mapToGlobal(QPoint(5, 5))), {}});
                    else
                        groups->setCurrentRow(group);
                    const QString name = clicked ? QStringLiteral("Clicked field") : groups->item(group)->text();
                    for (const bool ticked : {true, false}) {
                        press(editor, Qt::Key_A, ticked ? Qt::KeyboardModifiers(Qt::ControlModifier) : Qt::ControlModifier | Qt::ShiftModifier);
                        QCoreApplication::processEvents();
                        const int needs = editor.width() - scroll->viewport()->width() + scroll->widget()->minimumSizeHint().width();
                        if (scale == 100)
                            widest[name] = std::max(widest.value(name), needs);
                        if (!pictures.isEmpty() && scale == 100 && dark && shown.contains(name)) {
                            const QString file = QStringLiteral("%1-%2-%3.png").arg(QString(name).replace(u' ', u'-').toLower(), ticked ? "ticked" : "unticked", codeNames ? "code-names" : "names");
                            QVERIFY(editor.grab().save(pictures + u'/' + file));
                        }
                        QVERIFY2(!scroll->horizontalScrollBar()->isVisible(),
                                 qPrintable(QStringLiteral("%1% %2, %3: needs %4 of %5").arg(scale).arg(dark ? "dark" : "light", name).arg(needs).arg(first.width())));
                    }
                }
            }
        }
    }
    for (const auto& [name, needs] : widest.asKeyValueRange())
        qInfo("width at 100%%: %s %d", qPrintable(name), needs);
}

void TestUiThemeEditor::aRowHasItsDropdownOrItsPatchInOnePlace()
{
    using enum ColourRole;
    ColourEditorWindow editor(true);
    editor.resize(editorFirstSize);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const auto rectOf = [&editor](const QWidget* widget) { return QRect(widget->mapTo(&editor, QPoint(0, 0)), widget->size()); };
    auto* groups = editor.findChild<QListWidget*>();
    for (int section = 0; section < roleGroups().size(); ++section) {
        groups->setCurrentRow(section + 1);
        // Built with every box ticked, then unticked: a dropdown shown for the first time fills its place too.
        press(editor, Qt::Key_A, Qt::ControlModifier);
        groups->setCurrentRow(0);
        groups->setCurrentRow(section + 1);
        QCoreApplication::processEvents();
        press(editor, Qt::Key_A, Qt::ControlModifier | Qt::ShiftModifier);
        QCoreApplication::processEvents();
        // Where the places of each column stand, the same in the whole section.
        QHash<QString, std::pair<int, int>> columns;
        for (const RoleBox& box : roleGroups().at(section).boxes) {
            for (const RoleRow& row : box.rows) {
                QWidget* name = editor.roleLabel(row.roles().constFirst());
                QCheckBox* tick = lineOf(name)->findChild<QCheckBox*>();
                const QList<QWidget*> places = placesBeside(name);
                QCOMPARE(places.size(), (row.foreground.isEmpty() ? 0 : 1) + (row.background.isEmpty() ? 0 : 1) + (row.border.isEmpty() ? 0 : 1));
                for (QWidget* place : places) {
                    const QString column = !row.border.isEmpty() && place == places.constLast()        ? QStringLiteral("Border")
                                           : !row.foreground.isEmpty() && place == places.constFirst() ? QStringLiteral("Foreground") : QStringLiteral("Background");
                    const std::pair<int, int> here{rectOf(place).left(), rectOf(place).width()};
                    QCOMPARE(columns.value(column, here), here);
                    columns.insert(column, here);
                    QVERIFY2(rectOf(place->findChild<FollowPicker*>()).width() == here.second,
                             qPrintable(QStringLiteral("%1: %2 of %3").arg(row.name).arg(place->findChild<FollowPicker*>()->width()).arg(here.second)));
                }
                // The tick box and the first line of the name stand at one height.
                const int firstLine = rectOf(name).top() + name->contentsMargins().top() + name->fontMetrics().height() / 2;
                QVERIFY(qAbs(rectOf(tick).center().y() - firstLine) <= 1);
                QList<QRect> before;
                for (const bool ticked : {false, true, false}) {
                    if (tick->isChecked() != ticked)
                        tick->click();
                    QCoreApplication::processEvents();
                    QList<QRect> now{rectOf(name)};
                    for (QWidget* place : places) {
                        now.append(rectOf(place));
                        // Below the name, and starting right of the tick box.
                        QVERIFY(rectOf(place).top() > rectOf(name).bottom());
                        QVERIFY(rectOf(place).left() >= rectOf(name).left());
                        FollowPicker* picker = place->findChild<FollowPicker*>();
                        QCOMPARE(picker->isVisible(), !ticked);
                        // With this policy Qt resizes a dropdown by a timer, past its layout.
                        QVERIFY(picker->sizeAdjustPolicy() != QComboBox::AdjustToContents);
                        // The dropdown, or the patches together, fill the place.
                        QRect filled;
                        for (const QPushButton* patch : place->findChildren<QPushButton*>()) {
                            QCOMPARE(patch->isVisible(), ticked);
                            QVERIFY(patch->isEnabled());
                            if (ticked) {
                                filled |= rectOf(patch);
                                QCOMPARE(rectOf(patch).height(), rectOf(place).height());
                            }
                        }
                        QCOMPARE(ticked ? filled : rectOf(picker), rectOf(place));
                    }
                    // Nothing moves with a tick.
                    if (!before.isEmpty())
                        QCOMPARE(now, before);
                    before = now;
                }
            }
        }
    }
    // A long name with code names wraps; what stands on it is all there to read.
    groups->setCurrentRow(groupOf(ButtonText));
    QCoreApplication::processEvents();
    auto* button = qobject_cast<QLabel*>(editor.roleLabel(ButtonTextDisabled));
    QVERIFY(button->text().contains(QStringLiteral("DisabledBorder")));
    QVERIFY(button->height() >= button->heightForWidth(button->width()));
    QVERIFY(button->height() >= 2 * button->fontMetrics().height());
}

void TestUiThemeEditor::theTickBoxesAndTheSampleTextsStandInLine()
{
    const auto fullSize = qScopeGuard([] { chrono::setProgramScale(100); });
    for (const int scale : {100, 115, 150, 200}) {
        chrono::setProgramScale(scale);
        ColourEditorWindow editor(true);
        editor.resize(chrono::scaledSize(editorFirstSize.width()), chrono::scaledSize(editorFirstSize.height()));
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        const auto rectOf = [&editor](const QWidget* widget) { return QRect(widget->mapTo(&editor, QPoint(0, 0)), widget->size()); };
        auto* groups = editor.findChild<QListWidget*>();
        for (int section = 0; section < roleGroups().size(); ++section) {
            groups->setCurrentRow(section + 1);
            for (const bool ticked : {false, true}) {
                press(editor, Qt::Key_A, ticked ? Qt::KeyboardModifiers(Qt::ControlModifier) : Qt::ControlModifier | Qt::ShiftModifier);
                QCoreApplication::processEvents();
                int sampleLeft = -1, sampleRight = -1, coloursLeft = -1, nameLeft = -1;
                for (const RoleBox& box : roleGroups().at(section).boxes) {
                    for (const RoleRow& row : box.rows) {
                        const QString where = QStringLiteral("%1% %2 %3").arg(scale).arg(row.name).arg(ticked);
                        QWidget* name = editor.roleLabel(row.roles().constFirst());
                        // The box itself, as the style draws it, at the middle of the name's first line.
                        const QCheckBox* tick = lineOf(name)->findChild<QCheckBox*>();
                        QStyleOptionButton option;
                        option.initFrom(tick);
                        const QRect drawn = tick->style()->subElementRect(QStyle::SE_CheckBoxIndicator, &option, tick);
                        const double boxMiddle = rectOf(tick).top() + drawn.top() + drawn.height() / 2.0;
                        const double nameMiddle = rectOf(name).top() + name->contentsRect().top() + name->fontMetrics().height() / 2.0;
                        QVERIFY2(qAbs(boxMiddle - nameMiddle) <= 1, qPrintable(QStringLiteral("%1: %2, %3").arg(where).arg(boxMiddle).arg(nameMiddle)));
                        nameLeft = rectOf(name).left();
                        for (const QWidget* place : placesBeside(name))
                            coloursLeft = coloursLeft < 0 ? rectOf(place).left() : std::min(coloursLeft, rectOf(place).left());
                        const QWidget* sample = previewBeside(name);
                        QCOMPARE(sample != nullptr, backgroundOfText(row.roles().constFirst()).has_value());
                        if (sample == nullptr)
                            continue;
                        // Below the name, at its left edge, and level with the colours.
                        const QRect here = rectOf(sample);
                        QCOMPARE(here.left(), nameLeft);
                        QVERIFY(here.top() > rectOf(name).bottom());
                        for (const QWidget* place : placesBeside(name)) {
                            QCOMPARE(here.top(), rectOf(place).top());
                            QCOMPARE(here.height(), rectOf(place).height());
                        }
                        sampleLeft = here.left();
                        sampleRight = std::max(sampleRight, here.right());
                    }
                }
                // The colours stand right of it in every row; without a "Sample text" they start below the name.
                if (sampleLeft >= 0)
                    QVERIFY(coloursLeft > sampleRight);
                else if (std::any_of(roleGroups().at(section).boxes.begin(), roleGroups().at(section).boxes.end(), [](const RoleBox& box) {
                             return std::any_of(box.rows.begin(), box.rows.end(), [](const RoleRow& row) { return !row.foreground.isEmpty(); });
                         }))
                    QCOMPARE(coloursLeft, nameLeft);
            }
        }
    }
}

void TestUiThemeEditor::theDropdownsListTheBaseColoursInTheirGroups()
{
    using enum ColourRole;
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QStringList plain;
    for (const BaseGroup& group : baseGroups()) {
        if (group.name == QStringLiteral("Gradients"))
            continue;
        plain.append(QStringLiteral("[%1]").arg(group.name));
        for (const BaseColour base : group.bases)
            plain.append(baseColourName(base));
    }
    const QStringList gradients{QStringLiteral("Gradient"), QStringLiteral("Gradient pressed"), QStringLiteral("Gradient disabled")};
    int gradientPickers = 0;
    auto* sections = editor.findChild<QListWidget*>();
    for (int section = 1; section < sections->count(); ++section) {
        sections->setCurrentRow(section);
        QCoreApplication::processEvents();
        for (const FollowPicker* picker : editor.findChildren<FollowPicker*>()) {
            // A heading in brackets: it has no patch and cannot be chosen.
            QStringList list;
            for (int i = 0; i < picker->count(); ++i) {
                const bool heading = !picker->model()->flags(picker->model()->index(i, 0)).testFlag(Qt::ItemIsEnabled);
                QCOMPARE(picker->itemIcon(i).isNull(), heading);
                list.append(heading ? QStringLiteral("[%1]").arg(picker->itemText(i)) : picker->itemText(i));
            }
            const bool gradient = picker->count() == 3;
            gradientPickers += gradient ? 1 : 0;
            QCOMPARE(list, gradient ? gradients : plain);
        }
    }
    // Button, pressed and disabled, Header and Header alternate.
    QCOMPARE(gradientPickers, 5);
}

void TestUiThemeEditor::aFollowColourIsChosenInItsRow()
{
    using enum ColourRole;
    ColourEditorWindow editor(true);
    open4071(editor, true);
    ColourTable shown = themeOf4071(true);
    editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(GroupBackground));
    QCoreApplication::processEvents();
    const auto picker = [&editor](ColourRole role, int which) { return pickersBeside(editor.roleLabel(role)).at(which); };
    QCOMPARE(picker(GroupBackground, 0)->currentText(), QStringLiteral("Background"));
    // Chosen: every program window is told at once, and nothing but this link changes.
    ColourTable expected = themeOf4071(true);
    expected.setFollowed(GroupBackground, BaseColour::Neutral);
    QTest::keyClick(picker(GroupBackground, 0), Qt::Key_Down);
    QVERIFY(shown == expected);
    QCOMPARE(shown.colour(GroupBackground), shown.base(BaseColour::Neutral));
    QVERIFY(editor.hasUnsavedChanges());
    // A heading is stepped over: Featured, Highlight, Line soft.
    for (int i = 0; i < 3; ++i)
        QTest::keyClick(picker(GroupBackground, 0), Qt::Key_Down);
    QCOMPARE(picker(GroupBackground, 0)->currentText(), QStringLiteral("Line soft"));
    // Each choice is one step of Undo.
    for (int i = 0; i < 3; ++i)
        press(editor, Qt::Key_Z, Qt::ControlModifier);
    QVERIFY(editor.colours() == expected);
    QCOMPARE(picker(GroupBackground, 0)->currentText(), QStringLiteral("Neutral"));
    press(editor, Qt::Key_Z, Qt::ControlModifier);
    QVERIFY(editor.colours() == themeOf4071(true));
    QVERIFY(!editor.hasUnsavedChanges());
    press(editor, Qt::Key_Y, Qt::ControlModifier);
    QVERIFY(editor.colours() == expected);
    // Ticked, the row has no dropdown and the link stays; unticked, it is back.
    QCheckBox* own = tickBoxOf(patchesBeside(editor, editor.roleLabel(GroupBackground)).at(0));
    FollowPicker* link = picker(GroupBackground, 0);
    own->setChecked(true);
    QVERIFY(!link->isVisibleTo(&editor));
    own->setChecked(false);
    QVERIFY(link->isVisibleTo(&editor));
    QVERIFY(editor.colours() == expected);
    // The light theme has links of its own.
    for (QRadioButton* theme : editor.findChildren<QRadioButton*>()) {
        if (theme->text().contains(QStringLiteral("ight")))
            theme->click();
    }
    QVERIFY(!editor.colours().isDark());
    QVERIFY(editor.colours() == ColourTable::light());
    for (QRadioButton* theme : editor.findChildren<QRadioButton*>()) {
        if (theme->text().contains(QStringLiteral("ark")))
            theme->click();
    }
    QVERIFY(editor.colours() == expected);
    editor.resetToDefaults();
    QVERIFY(editor.colours() == themeOf4071(true));
    // A gradient: its top and its bottom together.
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ButtonTop));
    QCoreApplication::processEvents();
    QCOMPARE(pickersBeside(editor.roleLabel(ButtonTop)).size(), 3);
    QTest::keyClick(picker(ButtonTop, 1), Qt::Key_Down);
    QCOMPARE(shown.followed(ButtonTop), BaseColour::GradientPressedTop);
    QCOMPARE(shown.followed(ButtonBottom), BaseColour::GradientPressedBottom);
}

void TestUiThemeEditor::theWheelScrollsThePageOverADropdown()
{
    // Wide enough to have the dropdown on screen, too low for the whole section.
    ColourEditorWindow editor(true);
    editor.resize(1400, 300);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TextPlaceholder));
    QCoreApplication::processEvents();
    QScrollBar* bar = editor.findChild<QScrollArea*>()->verticalScrollBar();
    QVERIFY(bar->maximum() > 0);
    QCOMPARE(bar->value(), 0);
    FollowPicker* picker = pickersBeside(editor.roleLabel(ColourRole::TextPlaceholder)).at(0);
    const QString choice = picker->currentText();
    const QPoint place = picker->mapTo(&editor, picker->rect().center());
    QCOMPARE(editor.childAt(place), picker);
    QTest::wheelEvent(editor.windowHandle(), place, QPoint(0, -120));
    QCoreApplication::processEvents();
    QVERIFY(bar->value() > 0);
    QCOMPARE(picker->currentText(), choice);
    QVERIFY(editor.colours() == ColourTable::dark());
    QVERIFY(!picker->hasFocus());
}

namespace {

// The patch of a base colour on the page Base colours: beside its name.
QPushButton* basePatch(ColourEditorWindow& editor, BaseColour base)
{
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    QWidget* name = editor.baseLabel(base);
    auto* grid = qobject_cast<QGridLayout*>(name->parentWidget()->layout());
    int row = 0;
    int column = 0;
    int rows = 0;
    int columns = 0;
    grid->getItemPosition(grid->indexOf(name), &row, &column, &rows, &columns);
    return grid->itemAtPosition(row, column + 1)->widget()->findChild<QPushButton*>();
}

// Opens the picker of a patch, does something in it, and closes it with OK.
void inPicker(QPushButton* patch, const std::function<void(ColourPicker&)>& work, bool accepts = true)
{
    QTimer answer;
    QObject::connect(&answer, &QTimer::timeout, [&answer, &work, accepts] {
        if (auto* picker = qobject_cast<ColourPicker*>(CWindowBlocker::current())) {
            answer.stop();
            work(*picker);
            QMetaObject::invokeMethod(picker, accepts ? &QDialog::accept : &QDialog::reject, Qt::QueuedConnection);
        }
    });
    answer.start(5);
    patch->click();
}

using Numbers = QList<int>;

// Hue, Sat and Val as the picker opens on them.
Numbers numbersOf(QPushButton* patch)
{
    Numbers numbers;
    inPicker(patch, [&numbers](ColourPicker& picker) {
        for (const char* box : {"hue", "saturation", "value"})
            numbers.append(numberOf(picker, box)->value());
    });
    return numbers;
}

void enter(QPushButton* patch, const char* box, int number)
{
    inPicker(patch, [box, number](ColourPicker& picker) { numberOf(picker, box)->setValue(number); });
}

QJsonObject themeIn(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object().value(QStringLiteral("ui-theme")).toObject() : QJsonObject();
}

void writeFile(const QString& path, const QJsonObject& theme)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(QJsonDocument(QJsonObject{{QStringLiteral("ui-theme"), theme}}).toJson());
}

} // namespace

void TestUiThemeEditor::aBuiltInThemeShowsTheNumbersOfItsFile()
{
    // Every base colour, at the start, after Reset defaults and in a theme saved from it (D-066).
    for (const bool dark : {true, false}) {
        QFile file(dark ? QStringLiteral(":/chrono/ui-themes/ui-theme-dark.json") : QStringLiteral(":/chrono/ui-themes/ui-theme-light.json"));
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QJsonObject wanted = QJsonDocument::fromJson(file.readAll()).object().value(QLatin1String(chrono::uiThemeSection)).toObject()
                                       .value(QStringLiteral("hsv")).toObject().value(QStringLiteral("base")).toObject();
        QCOMPARE(wanted.size(), chrono::baseColourCount);
        const QString path = m_folder.filePath(QStringLiteral("built-in-numbers.json"));
        const auto saved = [&path](ColourEditorWindow& editor) {
            QString problem;
            return editor.save(path, &problem, ColourSpace::Hsv)
                ? themeIn(path).value(QStringLiteral("hsv")).toObject().value(QStringLiteral("base")).toObject() : QJsonObject();
        };
        ColourEditorWindow editor(dark);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        QVERIFY(editor.colours() == (dark ? ColourTable::dark() : ColourTable::light()));
        const Numbers shown = numbersOf(basePatch(editor, BaseColour::Neutral));
        QCOMPARE(saved(editor), wanted);
        enter(basePatch(editor, BaseColour::Neutral), "value", 100);
        QVERIFY(saved(editor) != wanted);
        ColourEditorWindow other(dark);
        other.show();
        QVERIFY(QTest::qWaitForWindowExposed(&other));
        enter(basePatch(other, BaseColour::Neutral), "value", 100);
        other.resetToDefaults();
        QCOMPARE(numbersOf(basePatch(other, BaseColour::Neutral)), shown);
        QCOMPARE(saved(other), wanted);
        // Loaded from the menu too, in place of a theme with other numbers (D-072).
        enter(basePatch(other, BaseColour::Neutral), "value", 100);
        Answers answers({QStringLiteral("dont-save")});
        menuItem(other, "Load library theme")->trigger();
        QCOMPARE(numbersOf(basePatch(other, BaseColour::Neutral)), shown);
        QCOMPARE(saved(other), wanted);
    }
}

void TestUiThemeEditor::theNumbersEnteredInHsvComeBack()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const auto neutral = [&editor] { return basePatch(editor, BaseColour::Neutral); };
    // #1a1c1f fits many hues: the one entered comes back.
    inPicker(neutral(), [](ColourPicker& picker) {
        numberOf(picker, "hue")->setValue(216);
        numberOf(picker, "saturation")->setValue(41);
        numberOf(picker, "value")->setValue(31);
    });
    QCOMPARE(numbersOf(neutral()), Numbers({216, 41, 31}));
    // Val alone, down to black and up again; then without colour.
    for (const int value : {27, 3, 0, 90}) {
        enter(neutral(), "value", value);
        QCOMPARE(numbersOf(neutral()), Numbers({216, 41, value}));
        QCOMPARE(editor.colours().base(BaseColour::Neutral), QColor(QColor::fromHsv(216, 41, value).rgb()));
    }
    enter(neutral(), "saturation", 0);
    enter(neutral(), "value", 91);
    QCOMPARE(numbersOf(neutral()), Numbers({216, 0, 91}));
    // Only the alpha: the numbers stay.
    enter(neutral(), "alpha", 128);
    QCOMPARE(numbersOf(neutral()), Numbers({216, 0, 91}));
    // Cancel puts the old numbers back.
    inPicker(neutral(), [](ColourPicker& picker) { numberOf(picker, "hue")->setValue(10); }, false);
    QCOMPARE(numbersOf(neutral()), Numbers({216, 0, 91}));
    // So does a click on the old colour in the picker.
    inPicker(neutral(), [](ColourPicker& picker) {
        numberOf(picker, "hue")->setValue(10);
        auto* preview = picker.findChild<ColourPreview*>();
        QTest::mouseClick(preview, Qt::LeftButton, {}, preview->oldHalf().center());
        QCOMPARE(numberOf(picker, "hue")->value(), 216);
    });
    // Saved, read by another editor.
    const QString path = m_folder.filePath(QStringLiteral("entered.json"));
    QString problem;
    for (const ColourSpace savedIn : {ColourSpace::Hsv, ColourSpace::Rgb}) {
        QVERIFY2(editor.save(path, &problem, savedIn), qPrintable(problem));
        QCOMPARE(themeIn(path).value(QStringLiteral("color-space")).toString(), savedIn == ColourSpace::Hsv ? QStringLiteral("hsv") : QStringLiteral("rgb"));
        for (const ColourSpace table : {ColourSpace::Hsv, ColourSpace::Rgb}) {
            ColourEditorWindow next(true);
            next.show();
            QVERIFY(QTest::qWaitForWindowExposed(&next));
            QVERIFY2(next.load(path, &problem, table), qPrintable(problem));
            QCOMPARE(numbersOf(basePatch(next, BaseColour::Neutral)), Numbers({216, 0, 91}));
            QVERIFY(next.colours() == editor.colours());
            QVERIFY(!next.hasUnsavedChanges());
        }
    }
    // A change of Hue that does not show is a change: to be saved, undone and reset.
    ColourEditorWindow next(true);
    next.show();
    QVERIFY(QTest::qWaitForWindowExposed(&next));
    QVERIFY(next.load(path, &problem, ColourSpace::Hsv));
    const auto grey = [&next] { return basePatch(next, BaseColour::Neutral); };
    enter(grey(), "hue", 100);
    QVERIFY(next.colours() == editor.colours());
    QVERIFY(next.hasUnsavedChanges());
    // Two editors are open: the keys are for the active one.
    editor.hide();
    const auto pressInNext = [&next](Qt::Key key) {
        next.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&next));
        press(next, key, Qt::ControlModifier);
    };
    pressInNext(Qt::Key_Z);
    QCOMPARE(numbersOf(grey()), Numbers({216, 0, 91}));
    QVERIFY(!next.hasUnsavedChanges());
    pressInNext(Qt::Key_Y);
    QCOMPARE(numbersOf(grey()), Numbers({100, 0, 91}));
    next.resetToDefaults();
    QCOMPARE(numbersOf(grey()), Numbers({216, 0, 91}));
}

void TestUiThemeEditor::aColourNobodyTouchedStaysAsItIs()
{
    // Colours that fit no whole numbers, light, dark and partly see-through, loaded and saved again and again.
    ColourTable table = ColourTable::light();
    const QStringList colours{QStringLiteral("#3daee9"), QStringLiteral("#d9302c"), QStringLiteral("#f67400"), QStringLiteral("#9b59b6"),
                              QStringLiteral("#1a1c1f"), QStringLiteral("#010203"), QStringLiteral("#fdfeff")};
    for (int i = 0; i < chrono::baseColourCount; ++i)
        table.setBase(static_cast<BaseColour>(i), QColor(colours.at(i % colours.size())));
    table.setColour(ColourRole::FocusRing, QColor(0x3d, 0xae, 0xe9, 0x81));
    const QString first = m_folder.filePath(QStringLiteral("untouched.json"));
    QString problem;
    QVERIFY(chrono::saveUiTheme(first, table, QStringLiteral("Test"), QStringLiteral("1"), &problem));
    for (const ColourSpace space : {ColourSpace::Hsv, ColourSpace::Rgb}) {
        QString path = first;
        for (int round = 0; round < 3; ++round) {
            ColourEditorWindow editor(false);
            editor.setColourSpace(space);
            QVERIFY2(editor.load(path, &problem, space), qPrintable(problem));
            QVERIFY(editor.colours() == table);
            path = m_folder.filePath(QStringLiteral("untouched-again.json"));
            QVERIFY2(editor.save(path, &problem, space), qPrintable(problem));
            for (const char* part : {"base", "own", "follow"})
                QCOMPARE(themeIn(path).value(QLatin1String(part)), themeIn(first).value(QLatin1String(part)));
        }
        // Both tables are always written, with the same names.
        const QJsonObject hsv = themeIn(path).value(QStringLiteral("hsv")).toObject();
        QCOMPARE(hsv.value(QStringLiteral("base")).toObject().keys(), themeIn(path).value(QStringLiteral("base")).toObject().keys());
        QCOMPARE(hsv.value(QStringLiteral("own")).toObject().keys(), themeIn(path).value(QStringLiteral("own")).toObject().keys());
    }
    // Opening a colour and pressing OK changes nothing, in either mode.
    for (const ColourSpace space : {ColourSpace::Hsv, ColourSpace::Rgb}) {
        ColourEditorWindow editor(false);
        editor.setColourSpace(space);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        QVERIFY(editor.load(first, &problem));
        inPicker(basePatch(editor, BaseColour::Accent), [](ColourPicker&) {});
        QVERIFY(editor.colours() == table);
        QVERIFY(!editor.hasUnsavedChanges());
    }
}

void TestUiThemeEditor::aColourFromRgbKeepsItsRgbInHsv()
{
    // Of every kind of colour, one in 97: the numbers give back exactly the RGB they come from, also as text.
    for (int rgb = 0; rgb < 0x1000000; rgb += 97) {
        const QColor colour(QRgb(0xff000000 | static_cast<unsigned>(rgb)));
        const std::optional<HsvColour> read = HsvColour::fromText(HsvColour::of(colour).text());
        if (!read || read->colour() != colour)
            QFAIL(qPrintable(colour.name()));
    }
    QCOMPARE(HsvColour::of(QColor(0x1a, 0x1c, 0x1f)).text(), QStringLiteral("216, 41, 31"));
    for (const char* wrong : {"", "1, 2", "360, 1, 1", "-1, 1, 1", "1, 256, 1", "1, 1, nan", "a, 1, 1", "1, 1, 1, 256", "1, 1, 1, 1, 1"})
        QVERIFY2(!HsvColour::fromText(QLatin1String(wrong)), wrong);
    const HsvColour old{216, 41, 31, 255};
    ColourPicker picker(old, ColourSpace::Hsv, QStringLiteral("Test"));
    showPicker(picker);
    typeCode(picker, QStringLiteral("#3daee9"));
    QCOMPARE(picker.colour(), QColor(0x3d, 0xae, 0xe9));
    QCOMPARE(picker.picked().colour(), QColor(0x3d, 0xae, 0xe9));
    // The boxes show whole numbers; changing one leaves the exact others alone.
    const HsvColour exact = picker.picked();
    QCOMPARE(numberOf(picker, "hue")->value(), qRound(exact.hue));
    numberOf(picker, "value")->setValue(100);
    QCOMPARE(picker.picked().hue, exact.hue);
    QCOMPARE(picker.picked().saturation, exact.saturation);
    numberOf(picker, "red")->setValue(17);
    numberOf(picker, "green")->setValue(34);
    numberOf(picker, "blue")->setValue(51);
    QCOMPARE(picker.colour(), QColor(17, 34, 51));
    auto* grid = partOf<ColourGrid>(picker, "basicColours");
    for (int cell = 0; cell < grid->cellCount(); ++cell) {
        emit grid->cellSelected(cell);
        QCOMPARE(picker.colour().rgb(), grid->colourOf(cell).rgb());
    }
}

void TestUiThemeEditor::workingWithRgbIsAsBefore()
{
    ColourEditorWindow editor(true);
    editor.setColourSpace(ColourSpace::Rgb);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const auto neutral = [&editor] { return basePatch(editor, BaseColour::Neutral); };
    inPicker(neutral(), [](ColourPicker& picker) {
        numberOf(picker, "hue")->setValue(216);
        numberOf(picker, "saturation")->setValue(41);
        numberOf(picker, "value")->setValue(3);
    });
    // Calculated from the RGB stored.
    const QColor stored = editor.colours().base(BaseColour::Neutral);
    QCOMPARE(stored, QColor(QColor::fromHsv(216, 41, 3).rgb()));
    QCOMPARE(numbersOf(neutral()), Numbers({std::max(0, stored.hsvHue()), stored.hsvSaturation(), stored.value()}));
}

void TestUiThemeEditor::theTableChosenAtLoadCounts()
{
    // Two tables that disagree, in a file from before 4.0.69: "neutral" is Background and "present" Neutral.
    const QString path = m_folder.filePath(QStringLiteral("two-tables.json"));
    const QJsonObject theme{
        {QStringLiteral("theme"), QStringLiteral("dark")},
        {QStringLiteral("base"), QJsonObject{{QStringLiteral("neutral"), QStringLiteral("#1a1c1f")}, {QStringLiteral("present"), QStringLiteral("#222427")}}},
        {QStringLiteral("own"), QJsonObject{{QStringLiteral("focus_ring"), QStringLiteral("#ff0000")}}},
        {QStringLiteral("hsv"), QJsonObject{{QStringLiteral("base"), QJsonObject{{QStringLiteral("neutral"), QStringLiteral("100, 200, 50")}}},
                                            {QStringLiteral("own"), QJsonObject{{QStringLiteral("tab"), QStringLiteral("216, 41, 0, 9")}}}}}};
    writeFile(path, theme);
    QString problem;
    ColourEditorWindow editor(true);
    QVERIFY2(editor.load(path, &problem, ColourSpace::Rgb), qPrintable(problem));
    QCOMPARE(editor.colours().base(BaseColour::Background), QColor(0x1a, 0x1c, 0x1f));
    QVERIFY(editor.colours().ownColour(ColourRole::FocusRing).isValid() && !editor.colours().ownColour(ColourRole::Tab).isValid());
    QVERIFY2(editor.load(path, &problem, ColourSpace::Hsv), qPrintable(problem));
    QCOMPARE(editor.colours().base(BaseColour::Background), QColor(QColor::fromHsv(100, 200, 50).rgb()));
    // Left out of the HSV table: from RGB.
    QCOMPARE(editor.colours().base(BaseColour::Neutral), QColor(0x22, 0x24, 0x27));
    QVERIFY(!editor.colours().ownColour(ColourRole::FocusRing).isValid());
    QCOMPARE(editor.colours().ownColour(ColourRole::Tab), QColor(0, 0, 0, 9));
    // A wrong number is refused with HSV chosen, and does not matter with RGB.
    QJsonObject damaged = theme;
    damaged.insert(QStringLiteral("hsv"), QJsonObject{{QStringLiteral("base"), QJsonObject{{QStringLiteral("neutral"), QStringLiteral("400, 1, 1")}}}});
    writeFile(path, damaged);
    const ColourTable shown = editor.colours();
    QVERIFY(!editor.load(path, &problem, ColourSpace::Hsv));
    QVERIFY2(problem.contains(QStringLiteral("\"hsv.base.neutral = 400, 1, 1\" is not a UI theme value.")), qPrintable(problem));
    QVERIFY(editor.colours() == shown);
    QVERIFY(editor.load(path, &problem, ColourSpace::Rgb));
}

void TestUiThemeEditor::anOlderHsvTableKeepsTheIconButton()
{
    using enum ColourRole;
    const QString path = m_folder.filePath(QStringLiteral("older-hsv.json"));
    writeFile(path, QJsonObject{
        {QStringLiteral("theme"), QStringLiteral("dark")},
        {QStringLiteral("color-space"), QStringLiteral("hsv")},
        {QStringLiteral("follow"), QJsonObject{{QStringLiteral("window_background"), QStringLiteral("subdued")}}},
        {QStringLiteral("hsv"), QJsonObject{{QStringLiteral("own"), QJsonObject{{QStringLiteral("circle_background"), QStringLiteral("100, 200, 50")},
                                                                               {QStringLiteral("circle_border"), QStringLiteral("10, 20, 30")},
                                                                               {QStringLiteral("window_background"), QStringLiteral("30, 40, 50")}}}}}});
    QString problem;
    ColourEditorWindow editor(true);
    QVERIFY2(editor.load(path, &problem, ColourSpace::Hsv), qPrintable(problem));
    const ColourTable& colours = editor.colours();
    for (const ColourRole role : {IconButtonHoverBackground, IconButtonHoverBorder})
        QCOMPARE(colours.ownColour(role), QColor(QColor::fromHsv(100, 200, 50).rgb()));
    QCOMPARE(colours.ownColour(IconButtonActiveBorder), QColor(QColor::fromHsv(10, 20, 30).rgb()));
    for (const ColourRole role : {IconButtonBackground, IconButtonBorder, IconButtonActiveBackground}) {
        QCOMPARE(colours.ownColour(role), QColor(QColor::fromHsv(30, 40, 50).rgb()));
        QCOMPARE(colours.followed(role), BaseColour::Secluded);
    }
}

void TestUiThemeEditor::theLoadWindowSaysHowAFileWasSavedAndAsksOnce()
{
    const QString hsv = m_folder.filePath(QStringLiteral("saved-as-hsv.json"));
    const QString rgb = m_folder.filePath(QStringLiteral("saved-as-rgb.json"));
    const QString neither = m_folder.filePath(QStringLiteral("neither.json"));
    const QString rgbAlone = m_folder.filePath(QStringLiteral("rgb-alone.json"));
    QString problem;
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QVERIFY(editor.save(hsv, &problem, ColourSpace::Hsv) && editor.save(rgb, &problem, ColourSpace::Rgb));
    QVERIFY(chrono::saveUiTheme(neither, ColourTable::dark(), QStringLiteral("Test"), QStringLiteral("1"), &problem));
    QVERIFY(chrono::saveUiTheme(rgbAlone, ColourTable::dark(), QStringLiteral("Test"), QStringLiteral("1"), &problem,
                                {{QStringLiteral("color-space"), QStringLiteral("rgb")}}));
    for (const ColourSpace space : {ColourSpace::Hsv, ColourSpace::Rgb}) {
        ThemeFileDialog dialog(ThemeFileDialog::Purpose::Open, space, &editor);
        QCOMPARE(dialog.space(), space);
        auto* line = dialog.findChild<QLabel*>(QStringLiteral("savedAs"));
        QVERIFY(line->parentWidget()->isVisibleTo(&dialog));
        emit dialog.currentChanged(hsv);
        QCOMPARE(line->text(), QStringLiteral("This file was saved as HSV"));
        emit dialog.currentChanged(rgb);
        QCOMPARE(line->text(), QStringLiteral("This file was saved as RGB"));
        emit dialog.currentChanged(neither);
        QCOMPARE(line->text(), QString());
        // The choice stays what it was.
        QCOMPARE(dialog.space(), space);
    }
    {
        // A click on a file in the list, as a person does: the whole text is there to read.
        ThemeFileDialog dialog(ThemeFileDialog::Purpose::Open, ColourSpace::Hsv, &editor);
        dialog.setDirectory(m_folder.path());
        dialog.show();
        QVERIFY(QTest::qWaitForWindowExposed(&dialog));
        auto* list = dialog.findChild<QTreeView*>(QStringLiteral("treeView"));
        auto* line = dialog.findChild<QLabel*>(QStringLiteral("savedAs"));
        const auto fileRow = [list] {
            const QModelIndexList found = list->model()->match(list->model()->index(0, 0, list->rootIndex()), Qt::DisplayRole,
                                                               QStringLiteral("saved-as-rgb.json"), 1, Qt::MatchExactly);
            return found.isEmpty() ? QModelIndex() : found.constFirst();
        };
        QTRY_VERIFY(fileRow().isValid());
        list->scrollTo(fileRow());
        QTest::mouseClick(list->viewport(), Qt::LeftButton, {}, list->visualRect(fileRow()).center());
        QTRY_COMPARE(line->text(), QStringLiteral("This file was saved as RGB"));
        QTRY_VERIFY(line->width() >= line->sizeHint().width());
        QCOMPARE(dialog.space(), ColourSpace::Hsv);
    }
    const QString files = QStringLiteral("file dialog");
    const QString noTable = QStringLiteral("This UI theme file does not have an HSV color table.\nDo you want to import the RGB table instead?");
    const QString rgbInHsv = QStringLiteral("This theme was created using the RGB color space.\nAre you sure you want to import it using the HSV color space?");
    const QString hsvInRgb = QStringLiteral("This theme was created using the HSV color space.\nAre you sure you want to import it using the RGB color space?");
    struct Case {
        QString file;
        QString choice;
        QString question;
    };
    const Case cases[] = {{hsv, QStringLiteral("hsv"), {}},          {rgb, QStringLiteral("rgb"), {}},
                          {hsv, QStringLiteral("rgb"), hsvInRgb},    {rgb, QStringLiteral("hsv"), rgbInHsv},
                          {neither, QStringLiteral("rgb"), {}},      {neither, QStringLiteral("hsv"), noTable},
                          {rgbAlone, QStringLiteral("hsv"), noTable}, {rgbAlone, QStringLiteral("rgb"), {}}};
    for (const Case& one : cases) {
        const QString step = one.choice + QStringLiteral(":file:") + one.file;
        const QString title = QFileInfo(one.file).fileName() + QStringLiteral(" - UI Theme Editor");
        if (!one.question.isEmpty()) {
            // Cancel: back in the window, in the same folder with the same choice; nothing loaded.
            const QString before = editor.windowTitle();
            Answers answers({step, QStringLiteral("cancel"), QStringLiteral("no-file")});
            menuItem(editor, "Open...")->trigger();
            QCOMPARE(answers.asked, QStringList({files, one.question, files}));
            QCOMPARE(answers.titles.constFirst(), QStringLiteral("Confirmation"));
            QCOMPARE(answers.choices, QStringList({QStringLiteral("hsv"), one.choice}));
            QCOMPARE(answers.folders.constLast(), QFileInfo(one.file).absolutePath());
            QCOMPARE(editor.windowTitle(), before);
        }
        Answers answers({step, QStringLiteral("ok")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.asked, one.question.isEmpty() ? QStringList({files}) : QStringList({files, one.question}));
        QCOMPARE(editor.windowTitle(), title);
        QVERIFY(editor.colours() == ColourTable::dark());
    }
    // Preselected as the switch is set.
    editor.setColourSpace(ColourSpace::Rgb);
    Answers answers({QStringLiteral("no-file")});
    menuItem(editor, "Open...")->trigger();
    QCOMPARE(answers.choices, QStringList({QStringLiteral("rgb")}));
}

void TestUiThemeEditor::theSaveWindowHasTheChoiceAndAsks()
{
    QDir folder(m_folder.path());
    QVERIFY(folder.mkpath(QStringLiteral("save-choice")));
    folder.cd(QStringLiteral("save-choice"));
    const QString files = QStringLiteral("file dialog");
    const QString path = folder.filePath(QStringLiteral("mine.json"));
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    enter(basePatch(editor, BaseColour::Shadow), "hue", 216);
    QVERIFY(editor.hasUnsavedChanges());
    const QString rgbInHsv = QStringLiteral("You are working in the HSV color space.\nAre you sure you want to save this theme using the RGB color space?");
    {
        // Cancel: back in the window with the name and the choice, nothing written.
        Answers answers({QStringLiteral("rgb:file:") + path, QStringLiteral("cancel"), QStringLiteral("no-file")});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, rgbInHsv, files}));
        QCOMPARE(answers.titles.constFirst(), QStringLiteral("Confirmation"));
        QCOMPARE(answers.choices, QStringList({QStringLiteral("hsv"), QStringLiteral("rgb")}));
        QCOMPARE(answers.names.constLast(), QStringLiteral("mine.json"));
        QVERIFY(!QFileInfo::exists(path));
        QVERIFY(editor.hasUnsavedChanges());
    }
    {
        // Saved as RGB: only the file says so. The numbers entered are in it, and still in the editor.
        Answers answers({QStringLiteral("rgb:file:") + path, QStringLiteral("ok")});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, rgbInHsv}));
        QCOMPARE(themeIn(path).value(QStringLiteral("color-space")).toString(), QStringLiteral("rgb"));
        HsvColour entered = HsvColour::of(ColourTable::dark().base(BaseColour::Shadow));
        entered.hue = 216;
        QCOMPARE(themeIn(path).value(QStringLiteral("hsv")).toObject().value(QStringLiteral("base")).toObject().value(QStringLiteral("shadow")).toString(),
                 entered.text());
        QCOMPARE(numbersOf(basePatch(editor, BaseColour::Shadow)).constFirst(), 216);
        QVERIFY(!editor.hasUnsavedChanges());
    }
    {
        // The switch is as it was; with its own choice there is only the question about the file that is there.
        Answers answers({QStringLiteral("file:") + path, QStringLiteral("ok")});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.choices, QStringList({QStringLiteral("hsv")}));
        QCOMPARE(answers.asked, QStringList({files, QStringLiteral("mine.json already exists. Do you want to replace it?")}));
        QCOMPARE(themeIn(path).value(QStringLiteral("color-space")).toString(), QStringLiteral("hsv"));
    }
    editor.setColourSpace(ColourSpace::Rgb);
    {
        Answers answers({QStringLiteral("hsv:file:") + folder.filePath(QStringLiteral("other.json")), QStringLiteral("ok")});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, QStringLiteral("You are working in the RGB color space.\nAre you sure you want to save this theme using the HSV color space?")}));
    }
    // An .ini or .xml that is there is not written, so nothing is asked about it; the .json beside it is new.
    for (const char* name : {"there.ini", "there-too.xml"}) {
        const QString old = folder.filePath(QLatin1String(name));
        {
            QFile file(old);
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write("kept");
        }
        Answers answers({QStringLiteral("file:") + old});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(answers.asked, QStringList({files}));
        QVERIFY(QFileInfo::exists(folder.filePath(QFileInfo(old).completeBaseName() + QStringLiteral(".json"))));
        QCOMPARE(QFileInfo(old).size(), 4);
    }
}

void TestUiThemeEditor::theColourSpaceIsKeptWithTheEditorsSettings()
{
    const QString file = m_folder.filePath(QStringLiteral("color-space.ini"));
    QList<ColourSpace> told;
    const EditorGeneral::Hooks hooks{.useColourSpace = [&told](ColourSpace space) { told.append(space); }};
    {
        QSettings settings(file, QSettings::IniFormat);
        EditorGeneral general(settings, hooks);
        QCOMPARE(told.constLast(), ColourSpace::Hsv);
        EditorGeneralSection section(general);
        QRadioButton* hsv = section.spaceButton(ColourSpace::Hsv);
        QRadioButton* rgb = section.spaceButton(ColourSpace::Rgb);
        QVERIFY(hsv->isChecked() && hsv->text() == QStringLiteral("HSV") && rgb->text() == QStringLiteral("RGB"));
        rgb->click();
        QCOMPARE(told.constLast(), ColourSpace::Rgb);
        QVERIFY(section.hasChanges());
        section.revert();
        QVERIFY(hsv->isChecked() && !section.hasChanges());
        QCOMPARE(told.constLast(), ColourSpace::Hsv);
        rgb->click();
        section.restoreDefaults();
        QVERIFY(hsv->isChecked());
        QCOMPARE(told.constLast(), ColourSpace::Hsv);
        rgb->click();
        section.save();
        QVERIFY(!section.hasChanges());
        settings.sync();
    }
    QSettings settings(file, QSettings::IniFormat);
    EditorGeneral general(settings, hooks);
    QCOMPARE(told.constLast(), ColourSpace::Rgb);
    QVERIFY(EditorGeneralSection(general).spaceButton(ColourSpace::Rgb)->isChecked());
}

void TestUiThemeEditor::theMenusHaveTheWordsAndKeysAgreed()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // Word for word, "-" for a line.
    const QList<std::pair<QString, QStringList>> agreed{
        {QStringLiteral("File"), {QStringLiteral("Open...|Ctrl+O"), QStringLiteral("Load library theme|"), QStringLiteral("Load application theme...|"), QStringLiteral("Save|Ctrl+S"), QStringLiteral("Save as...|Ctrl+Shift+S"), QStringLiteral("-"),
                                  QStringLiteral("Factory reset|"), QStringLiteral("-"), QStringLiteral("Quit|Ctrl+Q")}},
        {QStringLiteral("Edit"), {QStringLiteral("Undo|Ctrl+Z"), QStringLiteral("Redo|Ctrl+Y"), QStringLiteral("-"), QStringLiteral("Tick all|Ctrl+A"),
                                  QStringLiteral("Untick all|Ctrl+Shift+A"), QStringLiteral("-"), QStringLiteral("Reset defaults|"), QStringLiteral("-"),
                                  QStringLiteral("Preferences|")}},
        {QStringLiteral("View"), {QStringLiteral("Main window|"), QStringLiteral("Preferences window|")}},
        {QStringLiteral("Help"), {QStringLiteral("About...|F1")}}};
    const QList<QAction*> menus = editor.menuBar()->actions();
    QCOMPARE(menus.size(), agreed.size());
    for (int i = 0; i < menus.size(); ++i) {
        QCOMPARE(menus.at(i)->text().remove(QLatin1Char('&')), agreed.at(i).first);
        QStringList found;
        QStringList letters;
        for (const QAction* one : menus.at(i)->menu()->actions()) {
            found.append(one->isSeparator() ? QStringLiteral("-")
                                            : one->text().remove(QLatin1Char('&')) + QLatin1Char('|') + one->shortcut().toString(QKeySequence::PortableText));
            if (!one->isSeparator())
                letters.append(one->text().mid(one->text().indexOf(QLatin1Char('&')) + 1, 1).toLower());
        }
        QCOMPARE(found, agreed.at(i).second);
        QCOMPARE(letters.removeDuplicates(), 0);
        // An open menu takes no keyboard (L-9).
        menus.at(i)->menu()->popup(editor.mapToGlobal(QPoint(0, 30)));
        QTRY_VERIFY(menus.at(i)->menu()->isVisible());
        QVERIFY(QWidget::keyboardGrabber() == nullptr);
        menus.at(i)->menu()->close();
    }
    // At the top over the whole width, the cogwheel at its right end; the choice of UI theme below it, above the section.
    const QRect bar = placeIn(editor.menuBar(), &editor);
    QCOMPARE(bar.topLeft(), QPoint(0, 0));
    QCOMPARE(bar.width(), editor.width());
    const QRect cogwheel = placeIn(editor.editorSettingsButton(), &editor);
    QVERIFY(bar.contains(cogwheel) && cogwheel.right() > bar.width() - 10);
    for (QRadioButton* choice : editor.findChildren<QRadioButton*>()) {
        QVERIFY(choice->width() >= choice->sizeHint().width());
        QVERIFY(placeIn(choice, &editor).top() > bar.bottom());
        QVERIFY(placeIn(choice, &editor).bottom() < placeIn(editor.findChild<QScrollArea*>(), &editor).top());
    }
    // The buttons are gone, but for the three of the sample windows (D-049, D-057).
    QStringList buttons;
    for (const QPushButton* one : editor.findChildren<QPushButton*>()) {
        if (one->isVisible() && !one->text().isEmpty())
            buttons.append(one->text());
    }
    QCOMPARE(buttons, QStringList({QStringLiteral("Main window"), QStringLiteral("Preferences window"), QStringLiteral("About box")}));
}

void TestUiThemeEditor::aMenuItemThatCanDoNothingIsGrey()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const auto usable = [&editor] {
        QStringList names;
        for (const char* name : {"Undo", "Redo", "Tick all", "Untick all", "Reset defaults"}) {
            if (menuItem(editor, name)->isEnabled())
                names.append(QLatin1String(name));
        }
        return names.join(QLatin1Char(','));
    };
    QCOMPARE(usable(), QString());
    editor.findChild<QListWidget*>()->setCurrentRow(1);
    QCOMPARE(usable(), QStringLiteral("Tick all,Untick all"));
    menuItem(editor, "Tick all")->trigger();
    QCOMPARE(usable(), QStringLiteral("Undo,Tick all,Untick all,Reset defaults"));
    menuItem(editor, "Undo")->trigger();
    QVERIFY(editor.colours() == ColourTable::dark());
    QCOMPARE(usable(), QStringLiteral("Redo,Tick all,Untick all"));
    menuItem(editor, "Redo")->trigger();
    QCOMPARE(usable(), QStringLiteral("Undo,Tick all,Untick all,Reset defaults"));
    // The light theme has its own changes.
    editor.findChildren<QRadioButton*>().at(1)->click();
    QCOMPARE(usable(), QStringLiteral("Tick all,Untick all"));
    editor.findChildren<QRadioButton*>().at(0)->click();
    menuItem(editor, "Untick all")->trigger();
    for (const QCheckBox* own : editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")))
        QVERIFY(!own->isChecked());
    // A clicked item has tick boxes; the base colours have none.
    editor.findChild<QListWidget*>()->setCurrentRow(0);
    QVERIFY(!menuItem(editor, "Tick all")->isEnabled());
    editor.showRoles({ColourRole::Tab});
    QVERIFY(menuItem(editor, "Tick all")->isEnabled());
    editor.showBase(BaseColour::Accent);
    QVERIFY(!menuItem(editor, "Tick all")->isEnabled());
}

void TestUiThemeEditor::saveWritesAtOnceToTheOpenedFile()
{
    QDir folder(m_folder.path());
    QVERIFY(folder.mkpath(QStringLiteral("save-now")));
    folder.cd(QStringLiteral("save-now"));
    const QString path = folder.filePath(QStringLiteral("opened.json"));
    QString problem;
    QVERIFY(chrono::saveUiTheme(path, ColourTable::dark(), QStringLiteral("Test"), QStringLiteral("1"), &problem));
    const auto inFile = [&path] {
        QString unused;
        return chrono::loadUiTheme(path, &unused).value_or(ColourTable::light());
    };
    const QString files = QStringLiteral("file dialog");
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QVERIFY(editor.load(path, &problem));
    for (const ColourSpace space : {ColourSpace::Rgb, ColourSpace::Hsv}) {
        editor.setColourSpace(space);
        enter(basePatch(editor, BaseColour::Shadow), "value", space == ColourSpace::Rgb ? 60 : 70);
        Answers answers({});
        editor.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&editor));
        press(editor, Qt::Key_S, Qt::ControlModifier);
        QVERIFY(answers.asked.isEmpty());
        QVERIFY(!editor.hasUnsavedChanges());
        QVERIFY(inFile() == editor.colours());
        QCOMPARE(themeIn(path).value(QStringLiteral("color-space")).toString(), space == ColourSpace::Rgb ? QStringLiteral("rgb") : QStringLiteral("hsv"));
    }
    // Reset defaults goes back to what was saved last, not to what was opened (Q74).
    const ColourTable saved = editor.colours();
    enter(basePatch(editor, BaseColour::Shadow), "value", 80);
    {
        Answers answers({QStringLiteral("dont-save")});
        menuItem(editor, "Reset defaults")->trigger();
    }
    QVERIFY(editor.colours() == saved && inFile() == saved);
    QVERIFY(!editor.hasUnsavedChanges());
    // The questions about changes not saved save the same way, without a window.
    enter(basePatch(editor, BaseColour::Shadow), "value", 90);
    {
        Answers answers({QStringLiteral("save")});
        QVERIFY(editor.settleUnsavedChanges());
        QCOMPARE(answers.asked, QStringList({QStringLiteral("Save the changes to the UI theme?")}));
        QVERIFY(inFile() == editor.colours());
    }
    // A file that cannot be written: told why, and the changes stay unsaved.
    enter(basePatch(editor, BaseColour::Shadow), "value", 100);
#ifndef Q_OS_WIN  // the rights of folders are other ones on Windows
    QVERIFY(QFile::setPermissions(folder.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));
    {
        Answers answers({QStringLiteral("ok")});
        menuItem(editor, "Save")->trigger();
        QCOMPARE(answers.titles, QStringList({QStringLiteral("Save the UI theme")}));
    }
    QVERIFY(QFile::setPermissions(folder.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner));
#endif
    QVERIFY(editor.hasUnsavedChanges());
    // Save as: the name and folder of the opened file; the file saved is the opened one from then on.
    const QString other = folder.filePath(QStringLiteral("other.json"));
    {
        Answers answers({QStringLiteral("file:") + other});
        editor.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&editor));
        press(editor, Qt::Key_S, Qt::ControlModifier | Qt::ShiftModifier);
        QCOMPARE(answers.asked, QStringList({files}));
        QCOMPARE(answers.names, QStringList({QStringLiteral("opened.json")}));
        QCOMPARE(answers.folders, QStringList({folder.path()}));
    }
    QCOMPARE(editor.windowTitle(), QStringLiteral("other.json - UI Theme Editor"));
    const ColourTable before = inFile();
    enter(basePatch(editor, BaseColour::Shadow), "value", 110);
    menuItem(editor, "Save")->trigger();
    QVERIFY(inFile() == before);
    QVERIFY(chrono::loadUiTheme(other, &problem) == editor.colours());
    // Without a file, or with an .ini or .xml, Save opens the window of Save as; those files stay as they are.
    editor.findChildren<QRadioButton*>().at(1)->click();
    {
        Answers answers({QStringLiteral("no-file")});
        menuItem(editor, "Save")->trigger();
        QCOMPARE(answers.names, QStringList({QString()}));
    }
    for (const auto& [name, text] : {std::pair{"old.ini", "[ui-theme]\ntheme = light\n"},
                                     std::pair{"older.xml", "<?xml version=\"1.0\"?>\n<ui-theme theme=\"light\"/>\n"}}) {
        const QString old = folder.filePath(QLatin1String(name));
        QFile file(old);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(text);
        file.close();
        if (!editor.load(old, &problem))
            QFAIL(qPrintable(problem));
        Answers answers({QStringLiteral("no-file")});
        menuItem(editor, "Save")->trigger();
        QCOMPARE(answers.names, QStringList({QFileInfo(old).completeBaseName() + QStringLiteral(".json")}));
        QCOMPARE(answers.folders, QStringList({folder.path()}));
    }
}

void TestUiThemeEditor::openAsksAboutTheChangesItWouldReplace()
{
    QDir folder(m_folder.path());
    QVERIFY(folder.mkpath(QStringLiteral("open-asks")));
    folder.cd(QStringLiteral("open-asks"));
    const QString light = folder.filePath(QStringLiteral("light.json"));
    const QString mine = folder.filePath(QStringLiteral("mine.json"));
    const QString files = QStringLiteral("file dialog");
    const QString question = QStringLiteral("Save the changes to the UI theme?");
    QString problem;
    QVERIFY(chrono::saveUiTheme(light, ColourTable::light(), QStringLiteral("Test"), QStringLiteral("1"), &problem));
    ColourEditorWindow editor(true);
    editor.setColourSpace(ColourSpace::Rgb);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    // Changes to the dark theme are not in the way of a light one.
    enter(basePatch(editor, BaseColour::Shadow), "value", 60);
    const ColourTable dark = editor.colours();
    {
        Answers answers({QStringLiteral("file:") + light});
        editor.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&editor));
        press(editor, Qt::Key_O, Qt::ControlModifier);
        QCOMPARE(answers.asked, QStringList({files}));
        QCOMPARE(editor.windowTitle(), QStringLiteral("light.json - UI Theme Editor"));
    }
    enter(basePatch(editor, BaseColour::Shadow), "value", 61);
    const ColourTable changed = editor.colours();
    QRadioButton* darkChoice = editor.findChildren<QRadioButton*>().at(0);
    QRadioButton* lightChoice = editor.findChildren<QRadioButton*>().at(1);
    darkChoice->click();
    {
        // Cancel: everything as it was, the theme shown included.
        Answers answers({QStringLiteral("file:") + light, QStringLiteral("cancel")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, question}));
        QVERIFY(darkChoice->isChecked() && editor.colours() == dark);
        lightChoice->click();
        QVERIFY(editor.colours() == changed && editor.hasUnsavedChanges());
    }
    {
        // Discard: the file's colours.
        Answers answers({QStringLiteral("file:") + light, QStringLiteral("dont-save")});
        menuItem(editor, "Open...")->trigger();
        QVERIFY(editor.colours() == ColourTable::light());
    }
    enter(basePatch(editor, BaseColour::Shadow), "value", 62);
    const ColourTable toSave = editor.colours();
    {
        // OK, on the very file that is opened: saved first, and then opened with those changes.
        Answers answers({QStringLiteral("file:") + light, QStringLiteral("save")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, question}));
        QVERIFY(editor.colours() == toSave);
        QVERIFY(chrono::loadUiTheme(light, &problem) == toSave);
    }
    // A Save that does not happen: as it was. The dark theme has no file.
    QVERIFY(chrono::saveUiTheme(mine, ColourTable::dark(), QStringLiteral("Test"), QStringLiteral("1"), &problem));
    {
        Answers answers({QStringLiteral("file:") + mine, QStringLiteral("save"), QStringLiteral("no-file")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, question, files}));
        QVERIFY(lightChoice->isChecked());
        darkChoice->click();
        QVERIFY(editor.colours() == dark && editor.hasUnsavedChanges());
    }
    {
        // A file that is no UI theme is refused without the question.
        const QString wrong = folder.filePath(QStringLiteral("wrong.json"));
        QFile file(wrong);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("{}");
        file.close();
        Answers answers({QStringLiteral("file:") + wrong, QStringLiteral("ok")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.titles, QStringList({QStringLiteral("Open a UI theme")}));
        QCOMPARE(answers.asked.size(), 2);
        QVERIFY(editor.colours() == dark);
    }
}

void TestUiThemeEditor::theWindowsAndTheLastFolderAreRemembered()
{
    QDir folder(m_folder.path());
    QVERIFY(folder.mkpath(QStringLiteral("last-folder")));
    folder.cd(QStringLiteral("last-folder"));
    const QString path = folder.filePath(QStringLiteral("theme.json"));
    QString problem;
    QVERIFY(chrono::saveUiTheme(path, ColourTable::dark(), QStringLiteral("Test"), QStringLiteral("1"), &problem));
    QSettings settings(m_folder.filePath(QStringLiteral("places.ini")), QSettings::IniFormat);
    // Does the work, puts the window that opens at `put`, and closes it; where it opened.
    const auto opened = [](const std::function<void()>& work, const QRect& put = {}) {
        QRect found;
        QTimer answer;
        connect(&answer, &QTimer::timeout, [&answer, &found, &put] {
            auto* dialog = qobject_cast<QDialog*>(CWindowBlocker::current());
            if (dialog == nullptr)
                return;
            answer.stop();
            QTest::qWait(50);
            found = QRect(dialog->pos(), dialog->size());
            if (put.isValid()) {
                dialog->move(put.topLeft());
                dialog->resize(put.size());
            }
            dialog->reject();
        });
        answer.start(5);
        work();
        return found;
    };
    const QRect openPlace(100, 120, 700, 500);
    const QRect savePlace(300, 220, 760, 540);
    const QPoint pickerPlace(900, 90);
    QSize pickerSize;
    for (const bool again : {false, true}) {
        // Each time an editor of its own, as after a restart.
        settings.sync();
        ColourEditorWindow editor(true);
        editor.setColourSpace(ColourSpace::Rgb);
        editor.keepPlacesIn(&settings);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        const auto open = [&editor] { menuItem(editor, "Open...")->trigger(); };
        const auto save = [&editor] { menuItem(editor, "Save as...")->trigger(); };
        const auto pick = [&editor] { basePatch(editor, BaseColour::Accent)->click(); };
        if (!again) {
            QVERIFY(opened(open, openPlace) != openPlace);
            opened(save, savePlace);
            pickerSize = opened(pick, QRect(pickerPlace, QSize(400, 400))).size();
        }
        QCOMPARE(opened(open), openPlace);
        QCOMPARE(opened(save), savePlace);
        // Its size is fixed.
        QCOMPARE(opened(pick), QRect(pickerPlace, pickerSize));
        Answers answers({QStringLiteral("no-file"), QStringLiteral("no-file")});
        open();
        save();
        // The home folder first, then the last one used, for Save as too.
        const QString expected = again ? folder.path() : QDir(QDir::homePath()).absolutePath();
        QCOMPARE(answers.folders, QStringList({expected, expected}));
        if (!again) {
            Answers opens({QStringLiteral("file:") + path});
            open();
            QCOMPARE(editor.windowTitle(), QStringLiteral("theme.json - UI Theme Editor"));
        }
    }
    // A folder that is gone: the home folder.
    QVERIFY(QDir(folder.path()).removeRecursively());
    ColourEditorWindow editor(true);
    editor.keepPlacesIn(&settings);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    Answers answers({QStringLiteral("no-file")});
    menuItem(editor, "Open...")->trigger();
    QCOMPARE(answers.folders, QStringList({QDir(QDir::homePath()).absolutePath()}));
}

void TestUiThemeEditor::factoryResetInTheMenuIsThatOfTheSettings()
{
    QSettings settings(m_folder.filePath(QStringLiteral("menu-reset.ini")), QSettings::IniFormat);
    settings.setValue(QStringLiteral("editor/kept"), 1);
    int restarts = 0;
    ColourEditorWindow editor(true);
    std::unique_ptr<CSettingsWindow> window;
    EditorGeneral general(settings, {.mayReset = [&editor] { return editor.settleUnsavedChanges(); },
                                     .restart = [&restarts] { ++restarts; },
                                     .exportOver = [&window](QWidget* owner) { window->importExport().exportFile(owner); }});
    window.reset(makeEditorSettings(&settings, general));
    editor.setEditorSettings(window.get());
    editor.setFactoryReset([&editor, &window] { askFactoryReset(*window, &editor); });
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const QString exported = m_folder.filePath(QStringLiteral("exported.json"));
    QWidget* exportedOver = nullptr;
    window->importExport().setFileDialogs({{}, [&exported, &exportedOver](QWidget* owner, const QString&, const CSaveFileDialog::Question&) {
                                exportedOver = owner;
                                return exported;
                            }});
    // The warning, once with each of its buttons: Cancel; Export First..., which comes back to it, and Cancel; Reset.
    QWidget* exportedFrom = nullptr;
    const auto reset = [&editor, &exportedFrom](QStringList texts) {
        int seen = 0;
        QTimer answer;
        QPointer<QWidget> last;
        connect(&answer, &QTimer::timeout, [&] {
            if (auto* parts = qobject_cast<CPartsDialog*>(CWindowBlocker::current()); parts != nullptr && parts != last) {
                last = parts;
                exportedFrom = parts->parentWidget();
                parts->actionButton()->click();
                return;
            }
            auto* box = qobject_cast<CDialogBox*>(CWindowBlocker::current());
            if (box == nullptr || box == last || texts.isEmpty())
                return;
            last = box;
            const QString text = texts.takeFirst();
            seen += box->windowTitle() == QStringLiteral("Factory reset") && box->text().startsWith(QStringLiteral("The editor's settings are deleted"))
                            && box->parentWidget() == &editor
                        ? 1
                        : 0;
            for (QAbstractButton* one : box->findChildren<QPushButton*>()) {
                if (one->text().remove(QLatin1Char('&')) == text)
                    QMetaObject::invokeMethod(one, &QAbstractButton::click, Qt::QueuedConnection);
            }
        });
        answer.start(10);
        menuItem(editor, "Factory reset")->trigger();
        return seen;
    };
    QCOMPARE(reset({QStringLiteral("Cancel")}), 1);
    QCOMPARE(reset({QStringLiteral("Export First..."), QStringLiteral("Cancel")}), 2);
    QVERIFY(QFileInfo::exists(exported));
    QVERIFY(exportedFrom == &editor);
    QCOMPARE(restarts, 0);
    QVERIFY(settings.contains(QStringLiteral("editor/kept")));
    QCOMPARE(reset({QStringLiteral("Reset")}), 1);
    QCOMPARE(restarts, 1);
    QVERIFY(settings.allKeys().isEmpty());
    // Preferences opens the settings, as the cogwheel does; Quit closes the editor, with the question.
    QVERIFY(!window->isVisible());
    menuItem(editor, "Preferences")->trigger();
    QVERIFY(window->isVisible());
    window->hide();
    changeAColour(editor);
    {
        Answers answers({QStringLiteral("cancel")});
        menuItem(editor, "Quit")->trigger();
        QCOMPARE(answers.asked, QStringList({QStringLiteral("Save the changes to the UI theme?")}));
        QVERIFY(editor.isVisible());
    }
    Answers answers({QStringLiteral("dont-save")});
    editor.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&editor));
    press(editor, Qt::Key_Q, Qt::ControlModifier);
    QVERIFY(!editor.isVisible());
}

void TestUiThemeEditor::theKeysOfTheMenuLeaveTheTextFieldsAlone()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    const ColourTable before = editor.colours();
    inPicker(basePatch(editor, BaseColour::Accent), [](ColourPicker& picker) {
        auto* field = picker.findChild<QLineEdit*>(QStringLiteral("htmlCode"));
        field->setFocus();
        const QString first = field->text();
        QTest::keyClick(field, Qt::Key_A, Qt::ControlModifier);
        QCOMPARE(field->selectedText(), first);
        QTest::keyClicks(field, QStringLiteral("#12"));
        QCOMPARE(field->text(), QStringLiteral("#12"));
        QTest::keyClick(field, Qt::Key_Z, Qt::ControlModifier);
        QVERIFY(field->text() != QStringLiteral("#12"));
    }, false);
    QVERIFY(editor.colours() == before);
    QVERIFY(!editor.hasUnsavedChanges());
}

void TestUiThemeEditor::f1OpensTheAboutWindows()
{
    QSettings settings(m_folder.filePath(QStringLiteral("f1.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    ColourEditorWindow editor(true);
    editor.setSampleWindows(&mainWindow, nullptr);
    ColourTable own = ColourTable::light();
    own.setBase(BaseColour::Information, QColor(0x11, 0x22, 0xc3));
    own.setColour(ColourRole::GroupBorder, QColor(0x31, 0xa2, 0x13));
    chrono::giveOwnColours(&editor, own);
    editor.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    const auto pressF1 = [](QWidget& window) {
        window.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&window));
        QTest::keyClick(&window, Qt::Key_F1);
    };
    pressF1(editor);
    QPointer<CAboutBox> about = editor.findChild<CAboutBox*>();
    QVERIFY(about != nullptr);
    QVERIFY(mainWindow.findChild<CAboutBox*>() == nullptr);
    QVERIFY(QTest::qWaitForWindowExposed(about));
    // It blocks nothing, stands on the middle of the editor, and says what it is about.
    QVERIFY(!about->isModal());
    QVERIFY((about->geometry().center() - editor.geometry().center()).manhattanLength() <= 4 || about->geometry().left() == 0 || about->geometry().top() == 0);
    QCOMPARE(about->windowTitle(), QStringLiteral("About Chrono UI Theme Editor"));
    QLabel* link = nullptr;
    QLabel* icon = nullptr;
    QStringList texts;
    for (QLabel* label : about->findChildren<QLabel*>()) {
        texts.append(label->text());
        if (label->text().contains(QStringLiteral("https://github.com/rob-vandenberg/chrono-cpp-library")))
            link = label;
        if (!label->pixmap().isNull())
            icon = label;
    }
    QVERIFY(texts.contains(QStringLiteral("Chrono UI Theme Editor " UI_THEME_EDITOR_VERSION)));
    QVERIFY(texts.contains(QStringLiteral("Copyright © 2026 Rob Vandenberg")));
    QVERIFY(link != nullptr && link->isVisible() && link->openExternalLinks());
    auto* license = about->findChild<QPlainTextEdit*>();
    QVERIFY(license->toPlainText().size() > 500);
    QStringList buttons;
    for (const QPushButton* one : about->findChildren<QPushButton*>()) {
        if (one->isVisible())
            buttons.append(one->text().remove(QLatin1Char('&')));
    }
    QCOMPARE(buttons, QStringList({QStringLiteral("Close")}));
    // F1 in the sample main window opens the sample; both are open together, each in its own colours.
    pressF1(mainWindow);
    QPointer<CAboutBox> sample = mainWindow.findChild<CAboutBox*>();
    QVERIFY(sample != nullptr && about != nullptr);
    QVERIFY(QTest::qWaitForWindowExposed(sample));
    ColourTable edited = ColourTable::dark();
    edited.setColour(ColourRole::GroupBorder, QColor(0xe1, 0x12, 0x23));
    chrono::useColours(edited);
    const auto restore = qScopeGuard([] { chrono::useColours(ColourTable::dark()); });
    const auto border = [](const CAboutBox* box) {
        const QImage image = box->findChild<QPlainTextEdit*>()->parentWidget()->grab().toImage();
        return image.pixelColor(image.width() / 2, 0);
    };
    const auto holds = [](const QImage& image, const QColor& colour) {
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                if (image.pixelColor(x, y) == colour)
                    return true;
            }
        }
        return false;
    };
    QTRY_COMPARE(border(sample), QColor(0xe1, 0x12, 0x23));
    QCOMPARE(border(about), QColor(0x31, 0xa2, 0x13));
    QCOMPARE(about->palette().color(QPalette::Window), own.palette().color(QPalette::Window));
    QTRY_VERIFY(holds(icon->pixmap().toImage(), QColor(0x11, 0x22, 0xc3)));
    // The editor gets other colours of its own: its window follows, the sample does not.
    ColourTable other = ColourTable::dark();
    other.setBase(BaseColour::Information, QColor(0xc4, 0x15, 0x86));
    other.setColour(ColourRole::GroupBorder, QColor(0x41, 0x52, 0xf3));
    chrono::giveOwnColours(&editor, other);
    QTRY_COMPARE(border(about), QColor(0x41, 0x52, 0xf3));
    QTRY_VERIFY(holds(icon->pixmap().toImage(), QColor(0xc4, 0x15, 0x86)));
    QCOMPARE(border(sample), QColor(0xe1, 0x12, 0x23));
    // Another scale: the icon keeps its colour.
    chrono::setProgramScale(150);
    const auto fullSize = qScopeGuard([] { chrono::setProgramScale(100); });
    QTRY_VERIFY(holds(icon->pixmap().toImage(), QColor(0xc4, 0x15, 0x86)));
    // F1 again: the same window. Esc and Close close it.
    pressF1(editor);
    QCOMPARE(editor.findChildren<CAboutBox*>().size(), 1);
    QTest::keyClick(about, Qt::Key_Escape);
    QTRY_VERIFY(about.isNull());
    menuItem(editor, "About...")->trigger();
    about = editor.findChild<CAboutBox*>();
    QVERIFY(about != nullptr);
    for (QPushButton* one : about->findChildren<QPushButton*>()) {
        if (one->isVisible())
            one->click();
    }
    QTRY_VERIFY(about.isNull());
    // It closes with the editor.
    menuItem(editor, "About...")->trigger();
    about = editor.findChild<CAboutBox*>();
    QVERIFY(editor.close());
    QTRY_VERIFY(about.isNull());
    QVERIFY(!mainWindow.isVisible());
}

void TestUiThemeEditor::theColourSpaceLineStandsAboveTheFileName()
{
    ColourEditorWindow editor(true);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    for (const auto purpose : {ThemeFileDialog::Purpose::Open, ThemeFileDialog::Purpose::Save}) {
        const bool opens = purpose == ThemeFileDialog::Purpose::Open;
        ThemeFileDialog dialog(purpose, ColourSpace::Hsv, &editor);
        dialog.setDirectory(m_folder.path());
        // Qt's own window, to compare the places of the buttons with.
        QFileDialog plain(&editor);
        plain.setOption(QFileDialog::DontUseNativeDialog);
        plain.setAcceptMode(dialog.acceptMode());
        plain.setDirectory(m_folder.path());
        const auto labelNamed = [](const QWidget& window, const QString& text) -> QLabel* {
            for (QLabel* label : window.findChildren<QLabel*>()) {
                if (label->isVisible() && label->text().remove(QLatin1Char('&')) == text)
                    return label;
            }
            return nullptr;
        };
        const auto buttonOf = [opens](const QWidget& window, bool accepts) {
            const auto which = !accepts ? QDialogButtonBox::Cancel : opens ? QDialogButtonBox::Open : QDialogButtonBox::Save;
            return window.findChild<QDialogButtonBox*>()->button(which);
        };
        const auto placeIn = [](const QWidget* widget, const QWidget& window) {
            return QRect(widget->mapTo(&window, QPoint(0, 0)), widget->size());
        };
        for (QFileDialog* window : {&plain, static_cast<QFileDialog*>(&dialog)}) {
            window->resize(800, 600);
            window->show();
            QVERIFY(QTest::qWaitForWindowExposed(window));
        }
        // From top to bottom: the files, the line, the file name, the file type.
        auto* files = dialog.findChild<QTreeView*>(QStringLiteral("treeView"));
        auto* fileName = dialog.findChild<QLineEdit*>(QStringLiteral("fileNameEdit"));
        auto* fileType = dialog.findChild<QComboBox*>(QStringLiteral("fileTypeCombo"));
        auto* hsv = dialog.findChild<QRadioButton*>(QStringLiteral("chooseHsv"));
        QLabel* name = labelNamed(dialog, QStringLiteral("Color space:"));
        QVERIFY(name != nullptr);
        QVERIFY(labelNamed(dialog, QStringLiteral("Color table:")) == nullptr);
        QVERIFY(files->isVisible());
        QVERIFY(placeIn(files, dialog).bottom() < placeIn(hsv, dialog).top());
        QVERIFY(placeIn(hsv, dialog).bottom() < placeIn(fileName, dialog).top());
        QVERIFY(placeIn(fileName, dialog).bottom() < placeIn(fileType, dialog).top());
        QVERIFY(std::abs(placeIn(name, dialog).center().y() - placeIn(hsv, dialog).center().y()) <= 2);
        QCOMPARE(placeIn(hsv, dialog).left(), placeIn(fileName, dialog).left());
        // The buttons stand beside the two fields, exactly as in Qt's own window.
        for (const bool accepts : {true, false}) {
            const auto beside = [&](const QWidget& window) {
                const QRect button = placeIn(buttonOf(window, accepts), window);
                const QRect name = placeIn(window.findChild<QLineEdit*>(QStringLiteral("fileNameEdit")), window);
                const QRect type = placeIn(window.findChild<QComboBox*>(QStringLiteral("fileTypeCombo")), window);
                return QList<int>{button.left() - name.right(), button.top() - name.top(), button.bottom() - type.bottom(),
                                  button.width(), button.height()};
            };
            QCOMPARE(beside(dialog), beside(plain));
        }
        // The cursor starts in the file name. The Tab key follows the rows: HSV and RGB are one stop.
        plain.close();
        dialog.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&dialog));
        QCOMPARE(QApplication::focusWidget(), fileName);
        files->setFocus();
        const QWidgetList stops{hsv, fileName, fileType, buttonOf(dialog, true), buttonOf(dialog, false)};
        for (QWidget* stop : stops) {
            if (!stop->isEnabled())  // Open, as long as no file is named
                continue;
            QTest::keyClick(QApplication::focusWidget(), Qt::Key_Tab);
            QCOMPARE(QApplication::focusWidget(), stop);
        }
        hsv->setFocus();
        QTest::keyClick(hsv, Qt::Key_Right);
        QCOMPARE(dialog.space(), ColourSpace::Rgb);
    }
}

void TestUiThemeEditor::theButtonsAboveTheSectionBringBackTheSampleWindows()
{
    QSettings settings(m_folder.filePath(QStringLiteral("window-buttons.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow});
    editor.setSampleWindows(&mainWindow, &settingsWindow);
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    auto* showMain = editor.findChild<QPushButton*>(QStringLiteral("showMainWindow"));
    auto* showSettings = editor.findChild<QPushButton*>(QStringLiteral("showSettingsWindow"));
    QVERIFY(showMain != nullptr && showSettings != nullptr);
    QCOMPARE(showMain->text(), QStringLiteral("Main window"));
    QCOMPARE(showSettings->text(), QStringLiteral("Preferences window"));
    const std::pair<QPushButton*, QWidget*> pairs[] = {{showMain, &mainWindow}, {showSettings, &settingsWindow}};
    for (const auto& [button, window] : pairs) {
        // Closed: opened, also a second time. Minimised: back on the screen.
        QVERIFY(!window->isVisible());
        QTest::mouseClick(button, Qt::LeftButton);
        QTRY_VERIFY(window->isVisible() && window->isActiveWindow());
        window->close();
        QVERIFY(!window->isVisible());
        QTest::mouseClick(button, Qt::LeftButton);
        QTRY_VERIFY(window->isVisible() && window->isActiveWindow());
        window->showMinimized();
        QTRY_VERIFY(window->isMinimized());
        QTest::mouseClick(button, Qt::LeftButton);
        QTRY_VERIFY(!window->isMinimized() && window->isActiveWindow());
    }
    // Both open: the one asked for comes to the front.
    QTest::mouseClick(showMain, Qt::LeftButton);
    QTRY_VERIFY(mainWindow.isActiveWindow());
    QTest::mouseClick(showSettings, Qt::LeftButton);
    QTRY_VERIFY(settingsWindow.isActiveWindow());
    // They stay in every section, and in the view of a clicked item.
    auto* sections = editor.findChild<QListWidget*>();
    QVERIFY(sections->count() > 1);
    for (int row = 0; row < sections->count(); ++row) {
        sections->setCurrentRow(row);
        QVERIFY(showMain->isVisible() && showSettings->isVisible());
    }
    QTest::mouseClick(mainWindow.menuBar(), Qt::LeftButton, {}, QPoint(mainWindow.menuBar()->width() - 5, 5));
    QVERIFY(editor.showsClickedItem());
    QVERIFY(showMain->isVisible() && showSettings->isVisible());
}

void TestUiThemeEditor::theButtonsAboveTheSectionFitAtEveryScale()
{
    const auto restore = qScopeGuard([] { chrono::setProgramScale(100); });
    for (const int scale : {50, 100, 150, 200}) {
        chrono::setProgramScale(scale);
        ColourEditorWindow editor(true);
        const QSize first(chrono::scaledSize(editorFirstSize.width()), chrono::scaledSize(editorFirstSize.height()));
        QVERIFY2(editor.minimumSizeHint().width() <= first.width(),
                 qPrintable(QStringLiteral("%1%: needs %2, opens at %3").arg(scale).arg(editor.minimumSizeHint().width()).arg(first.width())));
        editor.resize(first);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        QCOMPARE(editor.width(), first.width());
        const auto placeOf = [&editor](const QWidget* widget) {
            return QRect(widget->mapTo(&editor, QPoint(0, 0)), widget->size());
        };
        const QWidget* showMain = editor.findChild<QPushButton*>(QStringLiteral("showMainWindow"));
        const QWidget* showSettings = editor.findChild<QPushButton*>(QStringLiteral("showSettingsWindow"));
        const QWidget* section = editor.findChild<QScrollArea*>();
        const QWidget* showAbout = editor.findChild<QPushButton*>(QStringLiteral("showAboutBox"));
        for (const QWidget* button : {showMain, showSettings, showAbout}) {
            QVERIFY(button->width() >= button->sizeHint().width() && button->height() >= button->sizeHint().height());
            QVERIFY(placeOf(button).bottom() < placeOf(section).top());
        }
        // In the row of Dark and Light, from where the section starts.
        QCOMPARE(placeOf(showMain).left(), placeOf(section).left());
        QVERIFY(placeOf(showMain).right() < placeOf(showSettings).left());
        QVERIFY(placeOf(showSettings).right() < placeOf(showAbout).left());
        QVERIFY(placeOf(showAbout).right() < editor.width());
        const QRect light = placeOf(editor.findChildren<QRadioButton*>().constFirst());
        QVERIFY(std::abs(light.center().y() - placeOf(showMain).center().y()) <= 1);
    }
}

void TestUiThemeEditor::theButtonAboutBoxOpensItOnItsOwn()
{
    QSettings settings(m_folder.filePath(QStringLiteral("about-button.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&mainWindow});
    editor.setSampleWindows(&mainWindow, nullptr);
    editor.setWhenChanged([](const ColourTable& colours) { chrono::useColours(colours); });
    const auto restore = qScopeGuard([] {
        closeSampleAbout();
        chrono::useColours(ColourTable::dark());
    });
    chrono::giveOwnColours(&editor, ColourTable::dark());
    editor.show();
    QVERIFY(QTest::qWaitForWindowExposed(&editor));
    auto* button = editor.findChild<QPushButton*>(QStringLiteral("showAboutBox"));
    QVERIFY(button != nullptr);
    QCOMPARE(button->text(), QStringLiteral("About box"));
    const auto boxes = [] {
        QList<CAboutBox*> open;
        for (QWidget* window : QApplication::topLevelWidgets()) {
            if (auto* box = qobject_cast<CAboutBox*>(window); box != nullptr && box->isVisible())
                open.append(box);
        }
        return open;
    };
    // The sample main window closed: the box opens, and that window stays closed.
    QVERIFY(!mainWindow.isVisible());
    QTest::mouseClick(button, Qt::LeftButton);
    QCOMPARE(boxes().size(), 1);
    const QPointer<CAboutBox> box = boxes().constFirst();
    QTRY_VERIFY(box->isActiveWindow());
    QVERIFY(!mainWindow.isVisible());
    QVERIFY(!box->isModal());
    QVERIFY(box->parentWidget() == nullptr && box->windowHandle()->transientParent() == nullptr);
    const QPoint middle = editor.screen()->availableGeometry().center();
    QVERIFY((box->geometry().center() - middle).manhattanLength() <= 2);
    // A click in it finds its colours, and its buttons, Esc and Enter leave it open.
    QTest::mouseClick(box->findChildren<QPushButton*>().constFirst(), Qt::LeftButton);
    QVERIFY(editor.shownRoles().contains(ColourRole::ButtonTop));
    QTest::mouseClick(box->findChild<QPlainTextEdit*>()->viewport(), Qt::LeftButton);
    QVERIFY(editor.shownRoles().contains(ColourRole::FieldBackground));
    QTest::keyClick(box, Qt::Key_Escape);
    QTest::keyClick(box, Qt::Key_Return);
    QVERIFY(box->isVisible());
    // It has the sample's colours, also after the switch to Light, and not those of the editor.
    const auto background = [&box] { return box->grab().toImage().pixelColor(2, 2); };
    QCOMPARE(background(), ColourTable::dark().colour(ColourRole::WindowBackground));
    editor.findChildren<QRadioButton*>().at(1)->click();
    QTRY_COMPARE(background(), ColourTable::light().colour(ColourRole::WindowBackground));
    if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty()) {
        editor.grab().save(folder + QStringLiteral("/about-button-editor.png"));
        box->grab().save(folder + QStringLiteral("/about-button-box.png"));
    }
    // Covered or minimised, the button brings the same one back.
    editor.activateWindow();
    QTRY_VERIFY(editor.isActiveWindow());
    QTest::mouseClick(button, Qt::LeftButton);
    QTRY_VERIFY(box->isActiveWindow());
    box->showMinimized();
    QTRY_VERIFY(box->isMinimized());
    QTest::mouseClick(button, Qt::LeftButton);
    QTRY_VERIFY(!box->isMinimized() && box->isActiveWindow());
    QCOMPARE(boxes(), QList<CAboutBox*>{box});
    // The sample main window opens, is minimised and closes: the box stays, and Help > About shows this one.
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    showSampleAbout(&mainWindow);
    QCOMPARE(boxes(), QList<CAboutBox*>{box});
    mainWindow.showMinimized();
    QTRY_VERIFY(mainWindow.isMinimized());
    QTest::mouseClick(button, Qt::LeftButton);
    QVERIFY(mainWindow.isMinimized());
    mainWindow.close();
    QCoreApplication::processEvents();
    QVERIFY(!box.isNull() && box->isVisible());
    // Its close button closes it, the button opens a new one, and that closes with the editor.
    QVERIFY(box->close());
    QTRY_VERIFY(box.isNull());
    QTest::mouseClick(button, Qt::LeftButton);
    QCOMPARE(boxes().size(), 1);
    const QPointer<CAboutBox> second = boxes().constFirst();
    // No question about changes not saved: the switch to Light changed nothing.
    editor.close();
    QTRY_VERIFY(second.isNull());
}

void TestUiThemeEditor::theAboutBoxOfTheSampleMainWindowCanLeaveIt()
{
    QSettings settings(m_folder.filePath(QStringLiteral("about-leaves.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    ColourEditorWindow editor(true);
    editor.show();
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    const auto closing = qScopeGuard([] { closeSampleAbout(); });
    showSampleAbout(&mainWindow);
    QPointer<CAboutBox> box = mainWindow.findChild<CAboutBox*>();
    QVERIFY(box != nullptr);
    QVERIFY(QTest::qWaitForWindowExposed(box));
    box->move(40, 50);
    const QRect place = box->geometry();
    // The button: one box, in the same place, on its own from then on.
    QTest::mouseClick(editor.findChild<QPushButton*>(QStringLiteral("showAboutBox")), Qt::LeftButton);
    QTRY_VERIFY(box.isNull());
    for (QWidget* window : QApplication::topLevelWidgets()) {
        if (isSampleAbout(window)) {
            QVERIFY(box.isNull());
            box = qobject_cast<CAboutBox*>(window);
        }
    }
    QVERIFY(!box.isNull() && box->isVisible());
    QTRY_VERIFY(box->isActiveWindow());
    QVERIFY(box->parentWidget() == nullptr && box->windowHandle()->transientParent() == nullptr);
    QCOMPARE(box->geometry(), place);
    mainWindow.close();
    QCoreApplication::processEvents();
    QVERIFY(!box.isNull() && box->isVisible());
}

void TestUiThemeEditor::theNameOfARowShowsWhetherItIsTicked()
{
    const auto restore = qScopeGuard([] { chrono::useColours(ColourTable::dark()); });
    for (const bool dark : {true, false}) {
        // The editor in one theme, the samples in the other: its names follow its own.
        const ColourTable own = dark ? ColourTable::dark() : ColourTable::light();
        const ColourTable other = dark ? ColourTable::light() : ColourTable::dark();
        chrono::useColours(other);
        ColourEditorWindow editor(!dark);
        chrono::giveOwnColours(&editor, own);
        editor.resize(editorFirstSize);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        // The strongest pixel of a name, next to its background, is its colour; the edges of its letters are weaker.
        const auto isIn = [](QWidget* name, const ColourTable& colours, bool ticked) {
            const int background = qGray(colours.colour(ColourRole::WindowBackground).rgb());
            const QImage image = name->grab().toImage();
            int strongest = background;
            for (int y = 0; y < image.height(); ++y) {
                for (int x = 0; x < image.width(); ++x) {
                    const int grey = qGray(image.pixel(x, y));
                    if (std::abs(grey - background) > std::abs(strongest - background))
                        strongest = grey;
                }
            }
            const int expected = qGray((ticked ? colours.colour(ColourRole::Text) : colours.base(BaseColour::TextMuted)).rgb());
            return name->isEnabled() && std::abs(strongest - expected) <= 12;
        };
        // A base colour has no tick box: Text.
        QVERIFY(isIn(editor.baseLabel(BaseColour::Accent), own, true));
        editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::Text));
        QCoreApplication::processEvents();
        QWidget* name = editor.roleLabel(ColourRole::Text);
        auto* tick = name->parentWidget()->findChild<QCheckBox*>(QStringLiteral("ownColours"));
        QVERIFY(tick != nullptr);
        tick->setChecked(false);
        QVERIFY(isIn(name, own, false));
        QWidget* preview = editor.findChild<QWidget*>(QStringLiteral("textPreview"));
        QVERIFY(preview != nullptr && preview->isEnabled());
        const QImage before = preview->grab().toImage();
        tick->setChecked(true);
        QVERIFY(isIn(name, own, true));
        QCOMPARE(preview->grab().toImage(), before);
        if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty())
            editor.grab().save(folder + QStringLiteral("/row-names-%1.png").arg(dark ? QStringLiteral("dark") : QStringLiteral("light")));
        // The editor's own theme changes while it is open.
        chrono::giveOwnColours(&editor, other);
        QVERIFY(isIn(name, other, true));
        tick->setChecked(false);
        QVERIFY(isIn(name, other, false));
        // Without the code names too.
        editor.showCodeNames(false);
        QVERIFY(isIn(editor.roleLabel(ColourRole::Text), other, false));
    }
}

namespace {

// A theme file whose Accent is `accent`.
void writeTheme(const QString& path, bool dark, const QColor& accent)
{
    ColourTable colours = dark ? ColourTable::dark() : ColourTable::light();
    colours.setBase(BaseColour::Accent, accent);
    QString problem;
    QVERIFY2(chrono::saveUiTheme(path, colours, QStringLiteral("test"), QStringLiteral("1"), &problem), qPrintable(problem));
}

QColor accentOf(const ColourEditorWindow& editor)
{
    return editor.colours().base(BaseColour::Accent);
}

QRadioButton* sideOf(const ColourEditorWindow& editor, bool dark)
{
    return editor.findChildren<QRadioButton*>().at(dark ? 0 : 1);
}

// The first role ticked or unticked by hand: a change not saved.
void changeFirstRole(ColourEditorWindow& editor)
{
    editor.findChild<QListWidget*>()->setCurrentRow(1);
    QCheckBox* own = editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).constFirst();
    own->setChecked(!own->isChecked());
}

const QColor darkAccent(0x12, 0x34, 0x56);
const QColor lightAccent(0x65, 0x43, 0x21);

} // namespace

void TestUiThemeEditor::theLastThemesAreLoadedByThemselves()
{
    QTemporaryDir folder;
    const QString darkFile = folder.filePath(QStringLiteral("one-dark.json"));
    const QString lightFile = folder.filePath(QStringLiteral("one-light.json"));
    writeTheme(darkFile, true, darkAccent);
    writeTheme(lightFile, false, lightAccent);
    QSettings settings(folder.filePath(QStringLiteral("kept.ini")), QSettings::IniFormat);
    {
        LastThemes last(settings);
        QVERIFY(last.isDark() && last.file(true).isEmpty() && last.file(false).isEmpty());
        last.setFile(true, darkFile);
        last.setFile(false, lightFile);
        last.setDark(false);
    }
    // A window that opens would be answered, and noted.
    Answers answers({QStringLiteral("no-file"), QStringLiteral("no-file")});
    ColourTable shown = ColourTable::dark();
    {
        // On the side in use the last time, its theme there before the window shows; nothing to save or undo.
        ColourEditorWindow editor(LastThemes(settings).isDark());
        editor.setWhenChanged([&shown](const ColourTable& colours) { shown = colours; });
        editor.rememberThemesIn(&settings);
        QVERIFY(!editor.colours().isDark());
        QCOMPARE(accentOf(editor), lightAccent);
        QCOMPARE(shown.base(BaseColour::Accent), lightAccent);
        QCOMPARE(editor.windowTitle(), QStringLiteral("one-light.json - UI Theme Editor"));
        editor.show();
        editor.askForMissingTheme();
        QVERIFY(!editor.hasUnsavedChanges());
        QVERIFY(!menuItem(editor, "Undo")->isEnabled() && !menuItem(editor, "Reset defaults")->isEnabled());
        changeFirstRole(editor);
        QVERIFY(editor.hasUnsavedChanges());
        const ColourTable changed = editor.colours();
        // The first switch loads the other one.
        sideOf(editor, true)->click();
        QTest::qWait(60);
        QCOMPARE(accentOf(editor), darkAccent);
        QCOMPARE(editor.windowTitle(), QStringLiteral("one-dark.json - UI Theme Editor"));
        QVERIFY(!menuItem(editor, "Undo")->isEnabled());
        // From then on both stay as they are, without reading their files again.
        writeTheme(lightFile, false, QColor(1, 2, 3));
        writeTheme(darkFile, true, QColor(4, 5, 6));
        sideOf(editor, false)->click();
        QTest::qWait(60);
        QCOMPARE(editor.colours(), changed);
        QVERIFY(menuItem(editor, "Undo")->isEnabled());
        editor.resetToDefaults();
        QCOMPARE(accentOf(editor), lightAccent);
        sideOf(editor, true)->click();
        QCOMPARE(accentOf(editor), darkAccent);
    }
    // The side in use is remembered.
    QVERIFY(LastThemes(settings).isDark());
    QCOMPARE(answers.asked, QStringList());
    // A theme with an HSV table, in both color spaces: no question.
    const QString withHsv = folder.filePath(QStringLiteral("hsv.json"));
    {
        ColourEditorWindow editor(true);
        QString problem;
        QVERIFY(editor.save(withHsv, &problem, ColourSpace::Hsv));
    }
    LastThemes(settings).setFile(true, withHsv);
    for (const ColourSpace space : {ColourSpace::Hsv, ColourSpace::Rgb}) {
        ColourEditorWindow editor(true);
        editor.setColourSpace(space);
        editor.rememberThemesIn(&settings);
        QCOMPARE(editor.windowTitle(), QStringLiteral("hsv.json - UI Theme Editor"));
        // The other side was never needed: nothing to ask about at closing.
        editor.show();
        QVERIFY(editor.close());
    }
    QCOMPARE(answers.asked, QStringList());
    // Factory reset removes the whole settings file: with it empty nothing is remembered.
    settings.clear();
    QVERIFY(LastThemes(settings).isDark() && LastThemes(settings).file(true).isEmpty() && LastThemes(settings).file(false).isEmpty());
}

void TestUiThemeEditor::aSideWithoutAThemeShowsTheOpenWindow()
{
    QTemporaryDir folder;
    const QString darkFile = folder.filePath(QStringLiteral("one-dark.json"));
    const QString lightFile = folder.filePath(QStringLiteral("one-light.json"));
    const QString noTheme = folder.filePath(QStringLiteral("no-theme.json"));
    writeTheme(darkFile, true, darkAccent);
    writeTheme(lightFile, false, lightAccent);
    QFile other(noTheme);
    QVERIFY(other.open(QIODevice::WriteOnly) && other.write("nothing") > 0);
    other.close();
    const QString openWindow = QStringLiteral("file dialog");
    {
        QSettings settings(folder.filePath(QStringLiteral("cancel.ini")), QSettings::IniFormat);
        ColourEditorWindow editor(true);
        editor.setColourSpace(ColourSpace::Rgb);  // the files here have no HSV table, which Open... asks about
        editor.rememberThemesIn(&settings);
        editor.show();
        // At the start: the Open window at once, no message. Cancel: the built-in theme.
        Answers answers({QStringLiteral("no-file"), QStringLiteral("no-file"), QStringLiteral("no-file")});
        editor.askForMissingTheme();
        QCOMPARE(answers.asked, QStringList({openWindow}));
        QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-dark.json (Library) - UI Theme Editor"));
        // The same at the switch.
        sideOf(editor, false)->click();
        QTRY_COMPARE(answers.asked, QStringList({openWindow, openWindow}));
        QTRY_VERIFY(CWindowBlocker::current() == nullptr);
        QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-light.json (Library) - UI Theme Editor"));
        // Away and back: nothing is asked any more.
        for (const bool dark : {true, false, true}) {
            sideOf(editor, dark)->click();
            QTest::qWait(60);
        }
        QCOMPARE(answers.asked.size(), 2);
        QVERIFY(!editor.hasUnsavedChanges());
    }
    {
        QSettings settings(folder.filePath(QStringLiteral("other-kind.ini")), QSettings::IniFormat);
        LastThemes(settings).setFile(true, darkFile);
        ColourEditorWindow editor(true);
        editor.setColourSpace(ColourSpace::Rgb);  // the files here have no HSV table, which Open... asks about
        editor.rememberThemesIn(&settings);
        editor.show();
        changeFirstRole(editor);
        // Light, and a dark theme chosen: Dark first asks about its changes, Cancel leaves Light with the built-in theme.
        {
            Answers answers({QStringLiteral("file:") + darkFile, QStringLiteral("cancel")});
            sideOf(editor, false)->click();
            QTRY_COMPARE(answers.asked.size(), 2);
            QTRY_VERIFY(CWindowBlocker::current() == nullptr);
            QTRY_COMPARE(editor.windowTitle(), QStringLiteral("ui-theme-light.json (Library) - UI Theme Editor"));
        }
        QVERIFY(editor.hasUnsavedChanges());
    }
    {
        QSettings settings(folder.filePath(QStringLiteral("other-kind-taken.ini")), QSettings::IniFormat);
        LastThemes(settings).setFile(true, darkFile);
        ColourEditorWindow editor(true);
        editor.setColourSpace(ColourSpace::Rgb);  // the files here have no HSV table, which Open... asks about
        editor.rememberThemesIn(&settings);
        editor.show();
        // A dark theme chosen for Light goes to Dark; Light still has none, so its next click asks again. A file that is no
        // theme says so, and the Open window comes back.
        Answers answers({QStringLiteral("file:") + darkFile, QStringLiteral("file:") + noTheme, QStringLiteral("ok"),
                         QStringLiteral("file:") + lightFile});
        sideOf(editor, false)->click();
        QTRY_COMPARE(answers.asked, QStringList({openWindow}));
        QTRY_VERIFY(editor.colours().isDark() && CWindowBlocker::current() == nullptr);
        QVERIFY(sideOf(editor, true)->isChecked());
        sideOf(editor, false)->click();
        QTRY_COMPARE(answers.asked.size(), 4);
        QVERIFY(answers.asked.at(2).contains(noTheme));
        QTRY_COMPARE(accentOf(editor), lightAccent);
        QTRY_VERIFY(CWindowBlocker::current() == nullptr);
        QCOMPARE(LastThemes(settings).file(false), lightFile);
        QVERIFY(!LastThemes(settings).isDark());
    }
}

void TestUiThemeEditor::theBuiltInThemeIsLoadedFromTheMenu()
{
    const QTemporaryDir folder;
    const QString question = QStringLiteral("Save the changes to the UI theme?");
    const QString files = QStringLiteral("file dialog");
    const QString builtIn = QStringLiteral("ui-theme-dark.json (Library) - UI Theme Editor");
    const ColourTable dark = ColourTable::dark();
    const QString mine = folder.filePath(QStringLiteral("mine.json"));
    writeTheme(mine, true, darkAccent);
    const auto inFile = [](const QString& path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    };
    const QByteArray before = inFile(mine);

    ColourEditorWindow editor(true);
    QString problem;
    editor.show();
    changeFirstRole(editor);
    sideOf(editor, false)->click();
    changeFirstRole(editor);
    const ColourTable light = editor.colours();
    sideOf(editor, true)->click();
    QVERIFY(editor.load(mine, &problem, ColourSpace::Rgb));
    changeFirstRole(editor);
    const ColourTable changed = editor.colours();
    {
        // Cancel: everything as it was.
        Answers answers({QStringLiteral("cancel")});
        menuItem(editor, "Load library theme")->trigger();
        QCOMPARE(answers.asked, QStringList({question}));
        QVERIFY(editor.colours() == changed && editor.hasUnsavedChanges());
        QCOMPARE(editor.windowTitle(), QStringLiteral("mine.json - UI Theme Editor"));
    }
    {
        // Discard: the built-in theme, no file, nothing to save, nothing to undo.
        Answers answers({QStringLiteral("dont-save")});
        menuItem(editor, "Load library theme")->trigger();
        QCOMPARE(answers.asked, QStringList({question}));
    }
    QVERIFY(editor.colours() == dark);
    QCOMPARE(editor.windowTitle(), builtIn);
    QVERIFY(!menuItem(editor, "Undo")->isEnabled() && !menuItem(editor, "Redo")->isEnabled());
    QVERIFY(!menuItem(editor, "Reset defaults")->isEnabled());
    QCOMPARE(inFile(mine), before);
    // The other side kept its colours and its changes.
    sideOf(editor, false)->click();
    QVERIFY(editor.colours() == light && editor.hasUnsavedChanges());
    sideOf(editor, true)->click();

    // Without changes nothing is asked.
    menuItem(editor, "Load library theme")->trigger();
    QVERIFY(editor.colours() == dark);
    // Changed: Save, Save as..., Open..., Load library theme and quitting all offer an empty name, and Cancel there stops it all.
    changeFirstRole(editor);
    const ColourTable own = editor.colours();
    for (const char* name : {"Save", "Save as..."}) {
        Answers answers({QStringLiteral("no-file")});
        menuItem(editor, name)->trigger();
        QCOMPARE(answers.names, QStringList({QString()}));
        QVERIFY(editor.colours() == own && editor.hasUnsavedChanges());
    }
    {
        Answers answers({QStringLiteral("rgb:file:") + mine, QStringLiteral("save"), QStringLiteral("no-file")});
        menuItem(editor, "Open...")->trigger();
        QCOMPARE(answers.asked, QStringList({files, question, files}));
        QCOMPARE(answers.names.constLast(), QString());
        QVERIFY(editor.colours() == own && editor.hasUnsavedChanges());
        QCOMPARE(editor.windowTitle(), builtIn);
    }
    {
        Answers answers({QStringLiteral("save"), QStringLiteral("no-file")});
        menuItem(editor, "Load library theme")->trigger();
        QCOMPARE(answers.asked, QStringList({question, files}));
        QCOMPARE(answers.names, QStringList({QString()}));
        QVERIFY(editor.colours() == own && editor.hasUnsavedChanges());
    }
    {
        Answers answers({QStringLiteral("save"), QStringLiteral("no-file")});
        QVERIFY(!editor.close());
        QCOMPARE(answers.asked, QStringList({question, files}));
        QCOMPARE(answers.names, QStringList({QString()}));
        QVERIFY(editor.isVisible() && editor.colours() == own);
    }
    // Saved there: the file holds the changes, and the built-in theme comes in their place.
    const QString saved = folder.filePath(QStringLiteral("saved.json"));
    Answers answers({QStringLiteral("save"), QStringLiteral("file:") + saved});
    menuItem(editor, "Load library theme")->trigger();
    QVERIFY(chrono::loadUiTheme(saved, &problem) == own);
    QVERIFY(editor.colours() == dark);
    QCOMPARE(editor.windowTitle(), builtIn);
    QCOMPARE(inFile(mine), before);
}

void TestUiThemeEditor::theBuiltInThemeComesBackOnlyOnceSaved()
{
    const QTemporaryDir folder;
    const QString mine = folder.filePath(QStringLiteral("mine.json"));
    const QString saved = folder.filePath(QStringLiteral("saved.json"));
    writeTheme(mine, true, darkAccent);
    QSettings settings(folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    LastThemes(settings).setFile(true, mine);
    const auto titleAtStart = [&settings] {
        ColourEditorWindow editor(true);
        editor.rememberThemesIn(&settings);
        return editor.windowTitle();
    };
    {
        ColourEditorWindow editor(true);
        editor.rememberThemesIn(&settings);
        editor.show();
        menuItem(editor, "Load library theme")->trigger();
        QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-dark.json (Library) - UI Theme Editor"));
        // Not saved: the file of before is the one of the next start.
        QCOMPARE(LastThemes(settings).file(true), mine);
        QCOMPARE(titleAtStart(), QStringLiteral("mine.json - UI Theme Editor"));
        // Saved: the new file is.
        Answers answers({QStringLiteral("file:") + saved});
        menuItem(editor, "Save as...")->trigger();
        QCOMPARE(editor.windowTitle(), QStringLiteral("saved.json - UI Theme Editor"));
    }
    QCOMPARE(LastThemes(settings).file(true), saved);
    QCOMPARE(titleAtStart(), QStringLiteral("saved.json - UI Theme Editor"));
}

namespace {

// The theme files of an application made for a test: "my-program", with the standard folder below `folder`.
const char* const applicationThemeText = R"({
    "ui-theme": {
        "theme": "%1",
        "applications": {
            "my-program": {
                "toolbar_red": "%2",
                "unsaved_dot": "accent"
            }
        }
    },
    "something-else": { "toolbar_red": "#010203", "list": [1, "two", { "a": "b" }] }
}
)";

QString themeFileIn(const QString& folder, bool dark)
{
    return folder + (dark ? QStringLiteral("/src/ui-themes/ui-theme-dark.json") : QStringLiteral("/src/ui-themes/ui-theme-light.json"));
}

QByteArray applicationTheme(bool dark, const QString& red)
{
    return QString::fromLatin1(applicationThemeText).arg(dark ? QStringLiteral("dark") : QStringLiteral("light"), red).toUtf8();
}

void writeBytes(const QString& path, const QByteArray& content)
{
    QVERIFY(QDir().mkpath(QFileInfo(path).absolutePath()));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly) && file.write(content) == content.size());
}

QByteArray bytesIn(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

void writeApplication(const QString& folder)
{
    writeBytes(themeFileIn(folder, true), applicationTheme(true, QStringLiteral("#ff7b7b")));
    writeBytes(themeFileIn(folder, false), applicationTheme(false, QStringLiteral("#c02020")));
}

QStringList sectionsOf(const ColourEditorWindow& editor)
{
    QStringList names;
    const auto* list = editor.findChild<QListWidget*>();
    for (int i = 0; i < list->count(); ++i)
        names.append(list->item(i)->text());
    return names;
}

// The colour a row of the application's section comes to.
QColor applicationColour(const ColourEditorWindow& editor, const char* name)
{
    return editor.colours().colour(QStringLiteral("my-program"), QLatin1String(name));
}

const QString applicationTitle = QStringLiteral("Load application theme");

} // namespace

void TestUiThemeEditor::anApplicationsThemeIsLoadedChangedAndSaved()
{
    const QTemporaryDir folder;
    const QString program = folder.filePath(QStringLiteral("my program"));
    writeApplication(program);
    QSettings settings(folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    ColourEditorWindow editor(true);
    editor.keepPlacesIn(&settings);
    editor.show();
    const QStringList before = sectionsOf(editor);
    {
        Answers answers({QStringLiteral("file:") + program});
        menuItem(editor, "Load application theme...")->trigger();
        QCOMPARE(answers.asked, QStringList({QStringLiteral("file dialog")}));
    }
    // Its section, in words, with a row per colour; the library's colours are those of the library's theme.
    auto* list = editor.findChild<QListWidget*>();
    QCOMPARE(sectionsOf(editor), before + QStringList({QStringLiteral("My Program")}));
    QCOMPARE(list->currentRow(), before.size());
    QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-dark.json (My Program) - UI Theme Editor"));
    QVERIFY(!editor.hasUnsavedChanges() && !menuItem(editor, "Save as...")->isEnabled());
    QCOMPARE(editor.colours().base(BaseColour::Accent), ColourTable::dark().base(BaseColour::Accent));
    const auto rows = [&editor] { return editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")); };
    QCOMPARE(rows().size(), 2);
    QStringList texts;
    for (const QLabel* label : editor.findChildren<QLabel*>())
        texts.append(label->text());
    QVERIFY(texts.contains(QStringLiteral("Toolbar red (toolbar_red)")) && texts.contains(QStringLiteral("Unsaved dot (unsaved_dot)")));
    QVERIFY(rows().at(0)->isChecked() && rows().at(0)->isEnabled() && !rows().at(1)->isChecked());
    QCOMPARE(applicationColour(editor, "toolbar_red"), QColor(0xff, 0x7b, 0x7b));
    QCOMPARE(applicationColour(editor, "unsaved_dot"), ColourTable::dark().base(BaseColour::Accent));
    // Dark and Light switch between the two files.
    sideOf(editor, false)->click();
    QCOMPARE(applicationColour(editor, "toolbar_red"), QColor(0xc0, 0x20, 0x20));
    QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-light.json (My Program) - UI Theme Editor"));
    sideOf(editor, true)->click();
    // The line below the sections says only what is true there, and its room stays.
    const auto hint = [&editor] {
        for (const QLabel* label : editor.findChildren<QLabel*>()) {
            if (label->isVisible() && label->text().startsWith(QStringLiteral("Click a colour to choose it.")))
                return label->text();
        }
        return QString();
    };
    QCOMPARE(hint(), QStringLiteral("Click a colour to choose it."));
    const QSize room = list->size();
    // The library's colours are there, and can't be changed.
    list->setCurrentRow(1);
    QCoreApplication::processEvents();
    QCOMPARE(hint(), QString());
    QCOMPARE(list->size(), room);
    QVERIFY(!rows().isEmpty() && !rows().constFirst()->isEnabled() && !menuItem(editor, "Tick all")->isEnabled());
    list->setCurrentRow(0);
    for (const QPushButton* patch : editor.findChildren<QPushButton*>())
        QVERIFY(patch->toolTip() != QStringLiteral("Choose the colour") || !patch->isEnabled());
    editor.showRoles({ColourRole::Tab});
    QVERIFY(!rows().constFirst()->isEnabled() && !menuItem(editor, "Tick all")->isEnabled());
    list->setCurrentRow(static_cast<int>(before.size()));

    // The red one follows a base colour, and Undo and Redo know it.
    const ColourTable loaded = editor.colours();
    rows().at(0)->click();
    auto* picker = editor.findChildren<FollowPicker*>().at(0);
    QVERIFY(picker->isVisible());
    picker->setCurrentIndex(picker->findData(static_cast<int>(BaseColour::Critical)));
    emit picker->activated(picker->currentIndex());
    QCOMPARE(applicationColour(editor, "toolbar_red"), ColourTable::dark().base(BaseColour::Critical));
    const ColourTable changed = editor.colours();
    menuItem(editor, "Undo")->trigger();
    menuItem(editor, "Undo")->trigger();
    QVERIFY(editor.colours() == loaded && !editor.hasUnsavedChanges());
    menuItem(editor, "Redo")->trigger();
    menuItem(editor, "Redo")->trigger();
    QVERIFY(editor.colours() == changed && editor.hasUnsavedChanges());
    // The dot of the light one gets a colour of its own: at first the one it showed.
    sideOf(editor, false)->click();
    rows().at(1)->click();
    // Save: both files, and of each only the value that changed.
    menuItem(editor, "Save")->trigger();
    QVERIFY(!editor.hasUnsavedChanges());
    QCOMPARE(bytesIn(themeFileIn(program, true)), applicationTheme(true, QStringLiteral("critical")));
    const QString accent = chrono::uiThemeColourText(ColourTable::light().base(BaseColour::Accent));
    QCOMPARE(bytesIn(themeFileIn(program, false)),
             applicationTheme(false, QStringLiteral("#c02020")).replace("\"accent\"", '"' + accent.toUtf8() + '"'));
    // Next time the window starts beside this application.
    Answers answers({QStringLiteral("no-file")});
    menuItem(editor, "Load application theme...")->trigger();
    QCOMPARE(answers.folders, QStringList({QDir(folder.path()).absolutePath()}));
    QCOMPARE(sectionsOf(editor).size(), before.size() + 1);
}

void TestUiThemeEditor::anApplicationWithoutItsThemeFilesIsTold()
{
    const QTemporaryDir folder;
    const QString program = folder.filePath(QStringLiteral("program"));
    QVERIFY(QDir().mkpath(program));
    ColourEditorWindow editor(true);
    editor.show();
    changeFirstRole(editor);
    const ColourTable shown = editor.colours();
    const QStringList before = sectionsOf(editor);
    const QString message = QStringLiteral("The theme files were not found in %1. This application may not have been converted yet.").arg(QDir::toNativeSeparators(program + QStringLiteral("/src/ui-themes")));
    const auto load = [&editor](const QStringList& steps) {
        Answers answers(steps);
        menuItem(editor, "Load application theme...")->trigger();
        return std::pair(answers.asked, answers.titles);
    };
    const QStringList steps{QStringLiteral("file:") + program, QStringLiteral("ok")};
    // None there, and only one.
    for (const bool hasOne : {false, true}) {
        if (hasOne)
            writeBytes(themeFileIn(program, true), applicationTheme(true, QStringLiteral("#ff7b7b")));
        const auto [asked, titles] = load(steps);
        QCOMPARE(asked, QStringList({QStringLiteral("file dialog"), message}));
        QCOMPARE(titles, QStringList({applicationTitle}));
        QVERIFY(editor.colours() == shown && editor.hasUnsavedChanges() && sectionsOf(editor) == before);
    }
    // A damaged one: what is wrong with it, before any question about the changes.
    writeBytes(themeFileIn(program, false), applicationTheme(false, QStringLiteral("no colour")));
    QString problem;
    QVERIFY(!chrono::loadUiTheme(themeFileIn(program, false), &problem));
    QCOMPARE(load(steps).first, QStringList({QStringLiteral("file dialog"), problem}));
    QVERIFY(editor.colours() == shown && editor.hasUnsavedChanges() && sectionsOf(editor) == before);
    // Two good ones: the changes are asked about first, and Cancel keeps them.
    writeApplication(program);
    const QString question = QStringLiteral("Save the changes to the UI theme?");
    QCOMPARE(load({steps.constFirst(), QStringLiteral("cancel")}).first, QStringList({QStringLiteral("file dialog"), question}));
    QVERIFY(editor.colours() == shown && editor.hasUnsavedChanges() && sectionsOf(editor) == before);
    QCOMPARE(load({steps.constFirst(), QStringLiteral("dont-save")}).first, QStringList({QStringLiteral("file dialog"), question}));
    QVERIFY(!editor.hasUnsavedChanges() && sectionsOf(editor).size() == before.size() + 1);
}

void TestUiThemeEditor::anotherThemeEndsTheApplicationsTheme()
{
    const QTemporaryDir folder;
    const QString program = folder.filePath(QStringLiteral("program"));
    const QString mine = folder.filePath(QStringLiteral("mine.json"));
    writeApplication(program);
    writeTheme(mine, true, darkAccent);
    const QByteArray darkBefore = bytesIn(themeFileIn(program, true));
    const QByteArray lightBefore = bytesIn(themeFileIn(program, false));
    ColourEditorWindow editor(true);
    editor.show();
    const QStringList before = sectionsOf(editor);
    for (const bool opens : {false, true}) {
        {
            Answers answers({QStringLiteral("file:") + program});
            menuItem(editor, "Load application theme...")->trigger();
        }
        QCOMPARE(sectionsOf(editor).size(), before.size() + 1);
        // A change on the other side is asked about too.
        sideOf(editor, false)->click();
        editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).at(0)->click();
        sideOf(editor, true)->click();
        QStringList steps{QStringLiteral("dont-save")};
        if (opens)
            steps.prepend(QStringLiteral("rgb:file:") + mine);
        {
            Answers answers(steps);
            menuItem(editor, opens ? "Open..." : "Load library theme")->trigger();
            QCOMPARE(answers.asked.constLast(), QStringLiteral("Save the changes to the UI theme?"));
        }
        QCOMPARE(sectionsOf(editor), before);
        QVERIFY(editor.colours().isDark() && editor.colours().applicationColours().isEmpty() && !editor.hasUnsavedChanges());
        QCOMPARE(accentOf(editor), opens ? darkAccent : ColourTable::dark().base(BaseColour::Accent));
        QVERIFY(menuItem(editor, "Save as...")->isEnabled());
        int hints = 0;
        for (const QLabel* label : editor.findChildren<QLabel*>())
            hints += label->isVisible() && label->text() == QStringLiteral("Click a colour to choose it. Every change shows at once in the sample windows.");
        QCOMPARE(hints, 1);
        editor.findChild<QListWidget*>()->setCurrentRow(1);
        QVERIFY(editor.findChildren<QCheckBox*>(QStringLiteral("ownColours")).constFirst()->isEnabled());
        sideOf(editor, false)->click();
        QVERIFY(editor.colours() == ColourTable::light());
        sideOf(editor, true)->click();
    }
    QCOMPARE(bytesIn(themeFileIn(program, true)), darkBefore);
    QCOMPARE(bytesIn(themeFileIn(program, false)), lightBefore);
}

void TestUiThemeEditor::aRememberedThemeThatIsGoneIsTold()
{
    QTemporaryDir folder;
    const QString gone = folder.filePath(QStringLiteral("gone.json"));
    const QString nowLight = folder.filePath(QStringLiteral("now-light.json"));
    const QString darkFile = folder.filePath(QStringLiteral("one-dark.json"));
    writeTheme(nowLight, false, lightAccent);
    writeTheme(darkFile, true, darkAccent);
    QSettings settings(folder.filePath(QStringLiteral("kept.ini")), QSettings::IniFormat);
    for (const QString& file : {gone, nowLight}) {
        LastThemes(settings).setFile(true, file);
        ColourEditorWindow editor(true);
        editor.setColourSpace(ColourSpace::Rgb);  // the files here have no HSV table, which Open... asks about
        editor.rememberThemesIn(&settings);
        editor.show();
        Answers answers({QStringLiteral("ok"), QStringLiteral("no-file")});
        editor.askForMissingTheme();
        // A message with the file, then the Open window; Cancel: the built-in theme, and the file stays remembered.
        QCOMPARE(answers.asked.size(), 2);
        QVERIFY2(answers.asked.at(0).contains(file), qPrintable(answers.asked.at(0)));
        QCOMPARE(answers.asked.at(0).contains(QStringLiteral("is a light UI theme now")), file == nowLight);
        QCOMPARE(answers.asked.at(1), QStringLiteral("file dialog"));
        QCOMPARE(editor.windowTitle(), QStringLiteral("ui-theme-dark.json (Library) - UI Theme Editor"));
        QCOMPARE(LastThemes(settings).file(true), file);
    }
    // At the switch too; a theme opened there takes its place.
    LastThemes(settings).setFile(true, gone);
    LastThemes(settings).setFile(false, nowLight);
    ColourEditorWindow editor(false);
    editor.setColourSpace(ColourSpace::Rgb);
    editor.rememberThemesIn(&settings);
    editor.show();
    Answers answers({QStringLiteral("ok"), QStringLiteral("file:") + darkFile});
    sideOf(editor, true)->click();
    QTRY_COMPARE(answers.asked.size(), 2);
    QTRY_COMPARE(accentOf(editor), darkAccent);
    QCOMPARE(LastThemes(settings).file(true), darkFile);
}

void TestUiThemeEditor::theLastThemesFollowOpenAndSave()
{
    QTemporaryDir folder;
    const QString darkFile = folder.filePath(QStringLiteral("one-dark.json"));
    const QString lightFile = folder.filePath(QStringLiteral("one-light.json"));
    const QString otherLight = folder.filePath(QStringLiteral("other-light.json"));
    const QString copy = folder.filePath(QStringLiteral("copy.json"));
    writeTheme(darkFile, true, darkAccent);
    writeTheme(lightFile, false, lightAccent);
    writeTheme(otherLight, false, QColor(9, 8, 7));
    // A read-only file is remembered as any other.
    QVERIFY(QFile::setPermissions(darkFile, QFileDevice::ReadOwner));
    QSettings settings(folder.filePath(QStringLiteral("kept.ini")), QSettings::IniFormat);
    LastThemes last(settings);
    last.setFile(false, lightFile);
    ColourEditorWindow editor(true);
    QString problem;
    editor.rememberThemesIn(&settings);
    QVERIFY(editor.load(darkFile, &problem));
    QCOMPARE(last.file(true), darkFile);
    // Save as: the new file.
    QVERIFY(editor.save(copy, &problem));
    QCOMPARE(last.file(true), copy);
    // Reset defaults leaves it.
    editor.resetToDefaults();
    QCOMPARE(last.file(true), copy);
    // A theme of the other kind opened from here: that one, and not the remembered one of its side.
    editor.show();
    Answers answers({QStringLiteral("no-file")});
    QVERIFY(editor.load(otherLight, &problem));
    QTest::qWait(60);
    QCOMPARE(accentOf(editor), QColor(9, 8, 7));
    QCOMPARE(last.file(false), otherLight);
    QCOMPARE(last.file(true), copy);
    QCOMPARE(answers.asked, QStringList());
}

void TestUiThemeEditor::theSampleMainWindowKeepsItsWidth_data()
{
    QTest::addColumn<QSize>("size");
    QTest::newRow("first size") << QSize(1000, 680);
    QTest::newRow("smallest size") << QSize();
}

void TestUiThemeEditor::theSampleMainWindowKeepsItsWidth()
{
    QFETCH(QSize, size);
    QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("main.ini")), QSettings::IniFormat);
    SampleMainWindow mainWindow(settings);
    mainWindow.show();
    QVERIFY(QTest::qWaitForWindowExposed(&mainWindow));
    QToolButton* details = mainWindow.detailsButton();
    details->setChecked(false);
    QTest::qWait(30);
    // As small as it can be made with the panel closed.
    if (size.isEmpty())
        size = mainWindow.minimumSize().expandedTo(mainWindow.minimumSizeHint());
    mainWindow.resize(size);
    QTest::qWait(30);
    QCOMPARE(mainWindow.size(), size);
    const QRect screen = mainWindow.screen()->availableGeometry();
    mainWindow.move(screen.right() + 1 - size.width(), screen.top());
    QTest::qWait(30);
    const QRect place = mainWindow.geometry();
    if (const QString pictures = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !pictures.isEmpty()) {
        const QString name = pictures + QStringLiteral("/main-%1-").arg(size.width());
        mainWindow.grab().save(name + QStringLiteral("closed.png"));
        details->setChecked(true);
        QTest::qWait(30);
        mainWindow.grab().save(name + QStringLiteral("open.png"));
        details->setChecked(false);
        QTest::qWait(30);
    }
    for (int tab = 0; tab < 2; ++tab) {
        mainWindow.tabs()->setCurrentIndex(tab);
        CPreviewPanel* preview = mainWindow.previewPanel(tab);
        QWidget* panel = preview->splitter()->widget(1);
        CPreviewHandleBar* bar = preview->handleBar();
        const std::function<void()> switches[] = {
            [details] { details->click(); },
            [&mainWindow] { mainWindow.showDetails()->trigger(); },
            [bar] { QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center()); },
        };
        // Each opens it, and closes it.
        for (const auto& turn : switches) {
            for (const bool open : {true, false}) {
                turn();
                QTRY_COMPARE(panel->isVisible(), open);
                QTest::qWait(30);
                QCOMPARE(mainWindow.geometry(), place);
            }
        }
        // Open, the other tab and back.
        details->click();
        QTRY_VERIFY(panel->isVisible());
        for (const int other : {1 - tab, tab}) {
            mainWindow.tabs()->setCurrentIndex(other);
            QTest::qWait(30);
            QVERIFY(mainWindow.previewPanel(other)->splitter()->widget(1)->isVisible());
            QCOMPARE(mainWindow.geometry(), place);
        }
        // Dragged shut.
        QSplitterHandle* handle = preview->splitter()->handle(1);
        const QPoint start = handle->rect().center();
        QTest::mousePress(handle, Qt::LeftButton, {}, start);
        QTest::mouseMove(handle, start + QPoint(size.width(), 0));
        QTest::mouseRelease(handle, Qt::LeftButton, {}, start + QPoint(size.width(), 0));
        QTRY_VERIFY(!panel->isVisible());
        QTest::qWait(30);
        QCOMPARE(mainWindow.geometry(), place);
    }
}

void TestUiThemeEditor::theNumberBoxesOfTheSampleWindowAreInTheFieldBackground()
{
    QSettings settings(m_folder.filePath(QStringLiteral("number-boxes.ini")), QSettings::IniFormat);
    ColourTable colours = ColourTable::dark();
    const QColor field(0x20, 0x40, 0x70);
    colours.setColour(ColourRole::FieldBackground, field);
    colours.setColour(ColourRole::ListRowBackground, QColor(0x70, 0x30, 0x20));
    const auto restore = qScopeGuard([] { chrono::useColours(ColourTable::dark()); });
    chrono::useColours(colours);
    SampleSettingsWindow settingsWindow(&settings);
    settingsWindow.show();
    settingsWindow.setCurrentSection(0);
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    QTest::qWait(30);  // the page gets its places
    const QList<QAbstractSpinBox*> boxes = settingsWindow.findChildren<QAbstractSpinBox*>();
    QCOMPARE(boxes.size(), 2);
    for (QAbstractSpinBox* box : boxes) {
        QVERIFY(box->isVisible());
        const QRect text = box->findChild<QLineEdit*>()->geometry();
        const QImage image = box->grab().toImage();
        QCOMPARE(image.pixelColor(QPoint(text.right() - 1, text.top() + 2) * image.devicePixelRatio()), field);
    }
    if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty())
        QVERIFY(settingsWindow.grab().save(folder + QStringLiteral("/number-boxes.png")));
}

void TestUiThemeEditor::theColourButtonsShowTheMessageColours()
{
    QSettings settings(m_folder.filePath(QStringLiteral("colour-buttons.ini")), QSettings::IniFormat);
    SampleSettingsWindow settingsWindow(&settings);
    ColourEditorWindow editor(true);
    ClickToFind clickToFind(&editor, {&settingsWindow});
    editor.setWhenChanged([](const ColourTable& colours) { chrono::useColours(colours); });
    const auto restore = qScopeGuard([] { chrono::useColours(ColourTable::dark()); });
    chrono::useColours(ColourTable::dark());
    chrono::giveOwnColours(&editor, ColourTable::dark());
    editor.resize(editorFirstSize);
    editor.show();
    settingsWindow.show();
    settingsWindow.setCurrentSection(2);
    QVERIFY(QTest::qWaitForWindowExposed(&settingsWindow));
    QWidget* group = nullptr;
    for (QLabel* label : settingsWindow.findChildren<QLabel*>()) {
        if (label->text() == QStringLiteral("Success"))
            group = label->parentWidget();
    }
    QVERIFY(group != nullptr);
    const QList<QPushButton*> buttons = group->findChildren<QPushButton*>();
    const QList<QLabel*> names = group->findChildren<QLabel*>();
    const QList<BaseColour> colours{BaseColour::Information, BaseColour::Question, BaseColour::Success, BaseColour::Warning, BaseColour::Critical};
    const QStringList words{QStringLiteral("Information"), QStringLiteral("Question"), QStringLiteral("Success"), QStringLiteral("Warning"),
                            QStringLiteral("Critical")};
    QCOMPARE(buttons.size(), 5);
    const auto inside = [](QPushButton* button) {
        const QImage image = button->grab().toImage();
        return image.pixelColor(image.rect().center());
    };
    const auto wordsOf = [](const QWidget* parent) {
        QStringList texts;
        for (const QLabel* label : parent->findChildren<QLabel*>())
            texts.append(label->text());
        return texts;
    };
    QCOMPARE(wordsOf(group), words);
    for (int i = 0; i < 5; ++i) {
        // Below each other, each with its name to the right.
        if (i > 0)
            QVERIFY(buttons.at(i)->mapTo(group, QPoint(0, 0)).y() >= buttons.at(i - 1)->geometry().bottom());
        QVERIFY(names.at(i)->geometry().left() > buttons.at(i)->geometry().right());
        QVERIFY(std::abs(names.at(i)->geometry().center().y() - buttons.at(i)->geometry().center().y()) <= 1);
        QCOMPARE(inside(buttons.at(i)), ColourTable::dark().base(colours.at(i)));
        // A click: its base colour at the top, framed, and the rows of the button below it.
        QTest::mouseClick(buttons.at(i), Qt::LeftButton);
        QTest::qWait(30);  // the rows get their places
        QVERIFY(editor.showsClickedItem());
        QWidget* base = editor.baseLabel(colours.at(i));
        QVERIFY(base != nullptr && isFramed(base));
        QCOMPARE(qobject_cast<QLabel*>(base)->text(), words.at(i));
        QWidget* row = editor.roleLabel(ColourRole::ButtonBorder);
        QVERIFY(row != nullptr && isFramed(row));
        QVERIFY(base->mapTo(&editor, QPoint(0, 0)).y() < row->mapTo(&editor, QPoint(0, 0)).y());
        QVERIFY(editor.findChild<QListWidget*>()->item(0)->font().bold());
        if (const QString folder = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !folder.isEmpty() && i == 2) {
            settingsWindow.grab().save(folder + QStringLiteral("/colour-buttons.png"));
            editor.grab().save(folder + QStringLiteral("/clicked-success.png"));
        }
    }
    // The border of a button follows Success; then Success is changed at the top of the view.
    QTest::mouseClick(buttons.at(2), Qt::LeftButton);
    QWidget* border = editor.roleLabel(ColourRole::ButtonBorder);
    if (QCheckBox* own = border->parentWidget()->findChild<QCheckBox*>(QStringLiteral("ownColours")); own->isChecked())
        own->setChecked(false);
    // Of its places the last one is the border's.
    QComboBox* picker = pickersBeside(border).constLast();
    const int success = picker->findData(static_cast<int>(BaseColour::Success));
    // In the dropdown between Question and Warning.
    QCOMPARE(picker->itemText(success - 1), QStringLiteral("Question"));
    QCOMPARE(picker->itemText(success + 1), QStringLiteral("Warning"));
    picker->setCurrentIndex(success);
    emit picker->activated(success);
    QCOMPARE(editor.colours().colour(ColourRole::ButtonBorder), QColor(0x27, 0xae, 0x60));
    const QImage before = picker->itemIcon(success).pixmap(16, 16).toImage();
    auto* patch = editor.baseLabel(BaseColour::Success)->parentWidget()->findChild<QPushButton*>();
    QVERIFY(patch != nullptr);
    pickColour(patch, QColor(0xc0, 0x20, 0xd0));
    QCOMPARE(editor.colours().base(BaseColour::Success), QColor(0xc0, 0x20, 0xd0));
    QCOMPARE(inside(buttons.at(2)), QColor(0xc0, 0x20, 0xd0));
    QVERIFY(picker->itemIcon(success).pixmap(16, 16).toImage() != before);
    QCOMPARE(editor.colours().colour(ColourRole::ButtonBorder), QColor(0xc0, 0x20, 0xd0));
    // Undo and Redo in this view, which stays.
    menuItem(editor, "Undo")->trigger();
    QCOMPARE(inside(buttons.at(2)), QColor(0x27, 0xae, 0x60));
    QVERIFY(editor.showsClickedItem() && editor.baseLabel(BaseColour::Success) != nullptr);
    menuItem(editor, "Redo")->trigger();
    QCOMPARE(inside(buttons.at(2)), QColor(0xc0, 0x20, 0xd0));
    // Another element has no base colour at the top.
    settingsWindow.setCurrentSection(0);
    QTest::mouseClick(settingsWindow.findChild<QSpinBox*>(), Qt::LeftButton);
    QVERIFY(editor.showsClickedItem() && editor.baseLabel(BaseColour::Success) == nullptr);
    QVERIFY(!editor.findChild<QListWidget*>()->item(0)->font().bold());
}

void TestUiThemeEditor::aThemeFileWithoutSuccessGetsTheGreen()
{
    QTemporaryDir folder;
    for (const bool dark : {true, false}) {
        const QColor green = dark ? QColor(0x27, 0xae, 0x60) : QColor(0x1e, 0x84, 0x49);
        const QString path = folder.filePath(QStringLiteral("before.json"));
        QString problem;
        {
            ColourEditorWindow writer(dark);
            QVERIFY(writer.save(path, &problem, ColourSpace::Hsv));
        }
        // As a file from before Success: its lines go, from the RGB and the HSV table.
        QFile file(path);
        QVERIFY(file.open(QIODevice::ReadOnly));
        QByteArrayList lines = file.readAll().split('\n');
        file.close();
        const qsizetype all = lines.size();
        lines.removeIf([](const QByteArray& line) { return line.contains("\"success\""); });
        QCOMPARE(lines.size(), all - 2);
        QVERIFY(file.open(QIODevice::WriteOnly) && file.write(lines.join('\n')) > 0);
        file.close();
        for (const ColourSpace space : {ColourSpace::Hsv, ColourSpace::Rgb}) {
            ColourEditorWindow editor(dark);
            QVERIFY2(editor.load(path, &problem, space), qPrintable(problem));
            QCOMPARE(editor.colours().base(BaseColour::Success), green);
            QVERIFY(!editor.hasUnsavedChanges());
            const QString saved = folder.filePath(QStringLiteral("after.json"));
            QVERIFY(editor.save(saved, &problem, space));
            QFile after(saved);
            QVERIFY(after.open(QIODevice::ReadOnly));
            QCOMPARE(after.readAll().count("\"success\""), 2);
        }
    }
}

void TestUiThemeEditor::aThemeFileWithTheOlderShadesKeepsItsLook_data()
{
    QTest::addColumn<QString>("version");
    QTest::addColumn<QString>("name");
    QTest::newRow("4.0.68") << QStringLiteral("4.0.68") << QStringLiteral("links-and-own-colours.json");
    QTest::newRow("4.0.70") << QStringLiteral("4.0.70") << QStringLiteral("links-and-own-colours.json");
    QTest::newRow("4.0.70, no row") << QStringLiteral("4.0.70") << QStringLiteral("no-row-follows-prominent.json");
}

void TestUiThemeEditor::aThemeFileWithTheOlderShadesKeepsItsLook()
{
    // Saved by an older version, with HSV numbers that do not follow from the RGB colours (D-062, D-064).
    QFETCH(QString, version);
    QFETCH(QString, name);
    const QString folder = QFINDTESTDATA("ui-themes-" + version);
    const QString path = folder + QLatin1Char('/') + name;
    const auto objectOf = [](const QString& file) {
        QFile open(file);
        return open.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(open.readAll()).object() : QJsonObject();
    };
    const QJsonObject look = objectOf(folder + QStringLiteral("/looks.json")).value(name).toObject();
    const QJsonObject before = themeIn(path);
    const QJsonObject numbers = before.value(QStringLiteral("hsv")).toObject();
    const QJsonObject numbersOfBases = numbers.value(QStringLiteral("base")).toObject();
    QHash<QString, QString> moved;
    if (version == QStringLiteral("4.0.68"))
        moved = {{QStringLiteral("subdued"), QStringLiteral("secluded")},
                 {QStringLiteral("neutral"), QStringLiteral("background")},
                 {QStringLiteral("present"), QStringLiteral("neutral")}};
    const QStringList gone{QStringLiteral("emphasized"), QStringLiteral("prominent")};
    QString problem;
    for (const ColourSpace space : {ColourSpace::Hsv, ColourSpace::Rgb}) {
        ColourEditorWindow editor(true);
        QVERIFY2(editor.load(path, &problem, space), qPrintable(problem));
        QVERIFY(!editor.hasUnsavedChanges());
        for (int i = 0; i < chrono::colourRoleCount; ++i) {
            const auto role = static_cast<ColourRole>(i);
            const QString key = chrono::colourRoleKey(role);
            QVERIFY2(chrono::uiThemeColourText(editor.colours().colour(role)) == look.value(key).toString(), qPrintable(key));
        }
        QCOMPARE(themeIn(path), before);
        // Saved in the new form, in the RGB and the HSV table, each number as it was.
        const QString saved = m_folder.filePath(QStringLiteral("shades-saved.json"));
        QVERIFY(editor.save(saved, &problem, space));
        const QJsonObject after = themeIn(saved);
        const QJsonObject savedBases = after.value(QStringLiteral("hsv")).toObject().value(QStringLiteral("base")).toObject();
        QCOMPARE(savedBases.size(), chrono::baseColourCount);
        QCOMPARE(savedBases.keys(), after.value(QStringLiteral("base")).toObject().keys());
        for (auto number = numbersOfBases.begin(); number != numbersOfBases.end(); ++number) {
            if (!gone.contains(number.key()))
                QCOMPARE(savedBases.value(moved.value(number.key(), number.key())), number.value());
        }
        // What followed Emphasized or Prominent has its numbers; the other own colours are as they were.
        QJsonObject own = numbers.value(QStringLiteral("own")).toObject();
        const QJsonObject follow = before.value(QStringLiteral("follow")).toObject();
        for (auto link = follow.begin(); link != follow.end(); ++link) {
            if (gone.contains(link.value().toString()) && !own.contains(link.key()))
                own.insert(link.key(), numbersOfBases.value(link.value().toString()));
        }
        QCOMPARE(after.value(QStringLiteral("hsv")).toObject().value(QStringLiteral("own")).toObject(), own);
        ColourEditorWindow again(true);
        QVERIFY2(again.load(saved, &problem, space), qPrintable(problem));
        QVERIFY(again.colours() == editor.colours());
    }
    if (const QString pictures = qEnvironmentVariable("CHRONO_TEST_PICTURES"); !pictures.isEmpty()) {
        for (const bool dark : {true, false}) {
            const QString kind = dark ? QStringLiteral("dark") : QStringLiteral("light");
            ColourEditorWindow editor(dark);
            chrono::giveOwnColours(&editor, dark ? ColourTable::dark() : ColourTable::light());
            editor.resize(editorFirstSize);
            editor.show();
            QVERIFY(QTest::qWaitForWindowExposed(&editor));
            editor.findChild<QListWidget*>()->setCurrentRow(0);
            QTest::qWait(30);
            editor.grab().save(pictures + QStringLiteral("/shades-%1.png").arg(kind));
            editor.findChild<QListWidget*>()->setCurrentRow(groupOf(ColourRole::TickOnBackground));
            QTest::qWait(30);
            FollowPicker* picker = pickersBeside(editor.roleLabel(ColourRole::TickOnBackground)).at(1);
            picker->showPopup();
            QTest::qWait(50);
            picker->view()->window()->grab().save(pictures + QStringLiteral("/dropdown-%1.png").arg(kind));
            picker->hidePopup();
        }
    }
}

QTEST_MAIN(TestUiThemeEditor)
#include "test_ui_theme_editor.moc"
