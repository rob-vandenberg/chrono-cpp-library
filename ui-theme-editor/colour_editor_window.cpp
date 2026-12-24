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


#include "colour_editor_window.h"

#include "application_theme.h"
#include "colour_names.h"
#include "colour_patch.h"
#include "colour_picker.h"
#include "code_name_tip.h"
#include "editor_about.h"
#include "follow_picker.h"
#include "hsv_table_file.h"
#include "role_layout.h"
#include "sample_about.h"
#include "theme_file_dialog.h"
#include "chrono/look/window_place.h"

#include "chrono/dialog/c_window_blocker.h"
#include "chrono/look/window_centring.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/window_colours.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QCloseEvent>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QSignalBlocker>
#include <QUndoStack>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <array>

// --- Version ------------------------------------------------------------
// colour_editor_window.cpp 7.0.92

// --- Version history ----------------------------------------------------
// v7.0.92: The title says what is loaded (D-083)
// v7.0.90: The line below the sections says only what is true there (D-082)
// v7.0.89: The theme of an application (D-082)
// v7.0.85: The window is called Preferences (D-079)
// v7.0.83: Files with clear names and places (D-076)
// v5.1.79: The color picker and the windows for files go by our own modal (D-073)
// v5.1.77: File > Load built-in theme; a theme without a file gets no file name of its own (D-072)
// v5.1.75: Its questions and warnings are a CDialogBox; the About window keeps its place (D-070)
// v5.0.72: The built-in themes show the HSV numbers of their files (D-066)
// v4.0.67: Clicked item: the base colour an element shows stands above its rows (D-059)
// v4.0.66: The last dark and the last light theme, loaded by themselves (D-058)
// v4.0.65: The button About box above the section; the name of an unticked row in Text muted, not disabled (D-057)
// v4.0.59: The group boxes have their usual margins back (D-051)
// v4.0.58: "Sample text" before the colours, in a column of its own (D-051)
// v4.0.57: A row on two lines: the name above, one control per colour below it; no greyed patches, no "follows" (D-050)
// v4.0.56: The buttons Main window and Settings window above the section (D-049)
// v4.0.55: Help > About... and F1 (D-048)
// v4.0.54: A menu bar; Save at once and Save as; the picker and the file windows keep their places (D-047)
// v4.0.53: HSV or RGB: the numbers entered for a colour are kept; the choice at Load and Save, in windows of our own (D-046)
// v4.0.52: After "follows" a dropdown per colour with the base colour it follows (D-045)
// v4.0.51: Three gradients on the page Base colours (D-044)
// v3.1.50: Themes are saved as .json; Load also offers .xml and .ini (D-043)
// v3.1.49: A box per element in every section, with its own column names (D-039); the label "Theme:"
// v3.1.47: "follows" names the row followed, never the row itself (D-036)
// v3.1.46: A third column, Border, for the states of a tick box and a radio button (D-035)
// v3.1.45: The rows come from RoleRow, a text and a gradient behind it on one row (D-034)
// v3.1.43: Base colour patches in one column; the file name in the title; code names and "follows …" can be hidden, the code names then in a tooltip a click copies (D-032)
// v3.1.41: The colour patches open the editor's own colour picker (D-030)
// v3.1.36: The title names the clicked element; a progress bar shows all its colours, its part clicked framed
// v3.1.35: Click to find shows one view, "Clicked item", of every row the item uses, in blocks per group; Reset
//          Defaults; Undo and Redo per theme (10 steps); Ctrl+A and Ctrl+Shift+A; a role that follows a role names it
// v3.1.32: Hover's fill and border on one row, like Selected
// v3.1.31: A found row is framed in 1 px inside its name, blue when ticked, grey when not; no fill, no bold
//          The selected row's fill and border stand on one row, "Selected"
// v3.1.29: The question about changes not saved is CMessageBox::discard: OK saves, Discard leaves them
// v3.1.28: Click to find: showBase opens the base colours with the row of one highlighted; six base boxes
// v3.1.26: Base colours in four group boxes; gradient rows; a tick box per role row for its own colours; the picker
//          shows opacity, a see-through patch on a chequerboard
// v3.1.22: The four buttons back in the top row, from the section's left edge
// v3.1.21: The colour picker shows every change at once; Cancel puts the old colour back
// v3.1.20: The four buttons above the section; the cogwheel opens the editor's own Settings window
// v3.1.18: Foreground and Background columns, named once; the code names in each caption
// v3.1.17: A text and its background on one row; a preview of each text
// v3.1.16: Every role row is its name and one colour patch; a click chooses its colour
// v3.1.15: Buttons that bring back the sample windows; closing closes the program, asking to save changes first
// v3.1.14: Click to find: showRoles highlights the colours of a clicked sample element
// v3.1.13: Initial release: the colour editor of the UI Theme Editor

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::ColourTable;
using chrono::coloursOf;
using chrono::scaledSize;

namespace {

const QString folderKey = QStringLiteral("ui-theme-files/last-used-folder");
const QString applicationsFolderKey = QStringLiteral("ui-theme-files/last-applications-folder");

constexpr int baseGroup = 0;
constexpr int undoSteps = 10;
// The columns of a box: below the tick box nothing, below the name the preview of a text, where the section has one, then the
// colours, and the space left over (D-050, D-051). Between two of them stands an empty column, in place of the grid's own
// spacing, which the space left over would get too.
constexpr int previewColumn = 1;
constexpr int foregroundColumn = 3;
constexpr int backgroundColumn = 5;
constexpr int borderColumn = 7;
constexpr int spareColumn = 8;
constexpr int columnGap = 6;
// The first line of a row: its tick box and its name, over all columns.
constexpr const char* rowLineName = "rowLine";
// Above every row, in pixels at 100%, so that its two lines stand closer to each other than to the next row.
constexpr int aboveRow = 6;
// Half a row, in pixels at 100%: between the states of an element and its disabled ones.
constexpr int rowGap = 12;

// One step of Undo: the theme before and after a change by hand. The change is made already when the step is kept.
class TableStep : public QUndoCommand
{
public:
    TableStep(EditedTheme before, EditedTheme after, std::function<void(const EditedTheme&)> apply)
        : m_before(std::move(before))
        , m_after(std::move(after))
        , m_apply(std::move(apply))
    {
    }

    void undo() override { m_apply(m_before); }
    void redo() override
    {
        if (m_first) {
            m_first = false;
            return;
        }
        m_apply(m_after);
    }

private:
    EditedTheme m_before;
    EditedTheme m_after;
    std::function<void(const EditedTheme&)> m_apply;
    bool m_first = true;
};

// The name of a row; a row the click to find found has a frame of 1 pixel around it, inside its own rectangle, so
// that no row changes its height. The frame's colour is the property "frame"; none without it.
class RowName : public QLabel
{
public:
    RowName(const QString& text, QWidget* parent)
        : QLabel(text, parent)
    {
    }

    // Whether the row follows its base colours: not ticked.
    void setFollows(bool follows)
    {
        m_follows = follows;
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        const int flags = static_cast<int>(alignment()) | Qt::TextWordWrap;
        const ColourTable& colours = coloursOf(this);
        QPainter painter(this);
        // The editor's own colours: Text for a row with its own colours, Text muted for one that follows (D-057).
        // Text disabled for one that can't be changed now (D-082).
        painter.setPen(!isEnabled() ? colours.colour(ColourRole::TextDisabled)
                       : m_follows  ? colours.base(BaseColour::TextMuted)
                                    : colours.colour(ColourRole::Text));
        painter.drawText(contentsRect(), flags, text());
        const QColor frame = property("frame").value<QColor>();
        if (!frame.isValid())
            return;
        painter.setPen(QPen(frame, 0));
        // Around the words alone: the label is as wide as its line.
        const QRect words = fontMetrics().boundingRect(contentsRect(), flags, text());
        painter.drawRect(words.adjusted(0, 0, 1, 0).intersected(rect().adjusted(0, 0, -1, -1)));
    }

private:
    bool m_follows = false;
};

// A row the click to find found: framed in the editor's own colours, blue (Accent) when it has its own colours,
// grey when it follows its base colours.
void highlight(QLabel* name, const ColourTable& colours, bool ticked)
{
    name->setProperty("frame", ticked ? colours.base(BaseColour::Accent) : colours.base(BaseColour::Line));
    name->update();
}

// The colour a row comes to, outlined like a field.
// A cogwheel, drawn in the icon colour of the editor's own colours.
class CogwheelButton : public QToolButton
{
public:
    explicit CogwheelButton(QWidget* parent)
        : QToolButton(parent)
    {
        setAutoRaise(true);
        setFixedSize(scaledSize(28), scaledSize(28));
    }

    // The menu bar gives its corner the size asked for here.
    QSize sizeHint() const override { return minimumSize(); }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        QToolButton::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QPointF centre = QRectF(rect()).center();
        const qreal outer = width() * 0.36;
        const qreal tooth = outer * 0.28;
        QPainterPath wheel;
        wheel.addEllipse(centre, outer - tooth, outer - tooth);
        for (int i = 0; i < 8; ++i) {
            QTransform turn;
            turn.translate(centre.x(), centre.y());
            turn.rotate(i * 45.0);
            QPainterPath one;
            one.addRect(QRectF(-tooth * 0.8, -outer, tooth * 1.6, tooth * 1.6));
            wheel = wheel.united(turn.map(one));
        }
        QPainterPath hole;
        hole.addEllipse(centre, outer * 0.32, outer * 0.32);
        painter.fillPath(wheel.subtracted(hole), coloursOf(this).colour(ColourRole::Icon));
    }
};

// "Sample text" in a text colour on the background that text sits on.
class TextPreview : public QWidget
{
public:
    explicit TextPreview(QWidget* parent)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("textPreview"));
        setFixedSize(fontMetrics().horizontalAdvance(sampleText()) + scaledSize(16), scaledSize(24));
    }

    void setColours(const QColor& text, const QColor& background)
    {
        setProperty("textColour", text);
        setProperty("backgroundColour", background);
        update();
    }

    static QString sampleText() { return QStringLiteral("Sample text"); }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), property("backgroundColour").value<QColor>());
        painter.setPen(property("textColour").value<QColor>());
        painter.drawText(rect(), Qt::AlignCenter, sampleText());
    }
};

class Swatch : public QPushButton
{
public:
    explicit Swatch(QWidget* parent)
        : QPushButton(parent)
    {
        setFixedSize(scaledSize(56), scaledSize(24));
    }

    // As large as the place it stands in, in place of its own size.
    void fillPlace()
    {
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    void setColour(const QColor& colour)
    {
        m_colour = colour;
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        if (isFlat()) {
            QPainter painter(this);
            paintColourPatch(painter, rect(), m_colour);
            painter.setPen(QPen(coloursOf(this).colour(ColourRole::FieldBorder), 1));
            painter.drawRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5));
            return;
        }
        QPushButton::paintEvent(event);
        QPainter painter(this);
        paintColourPatch(painter, rect().adjusted(scaledSize(6), scaledSize(5), -scaledSize(6), -scaledSize(5)), m_colour);
    }

private:
    QColor m_colour;
};

// The columns of a box or of the view of a clicked item.
void prepareColumns(QGridLayout* grid)
{
    grid->setHorizontalSpacing(0);
    for (const int gap : {foregroundColumn + 1, backgroundColumn + 1})
        grid->setColumnMinimumWidth(gap, scaledSize(columnGap));
    grid->setColumnStretch(spareColumn, 1);
}

// The columns of the boxes of a section, each as wide as its widest control in any of them, so that they stand at the same
// place. A column a box does not use holds an empty widget there: a grid leaves out the space beside an empty column.
void alignColumns(const QList<QGridLayout*>& grids)
{
    // What stands in one column alone: not the first line of a row, or a heading.
    const auto cellsOf = [](QGridLayout* grid, int column) {
        QList<QWidget*> cells;
        for (int i = 0; i < grid->count(); ++i) {
            int row = 0, itsColumn = 0, rows = 0, columns = 0;
            grid->getItemPosition(i, &row, &itsColumn, &rows, &columns);
            if (itsColumn == column && columns == 1 && grid->itemAt(i)->widget() != nullptr)
                cells.append(grid->itemAt(i)->widget());
        }
        return cells;
    };
    for (const int column : {previewColumn, foregroundColumn, backgroundColumn, borderColumn}) {
        int widest = 0;
        for (QGridLayout* grid : grids) {
            for (const QWidget* cell : cellsOf(grid, column))
                widest = std::max(widest, cell->sizeHint().expandedTo(cell->minimumSize()).width());
        }
        if (widest == 0)
            continue;
        for (QGridLayout* grid : grids) {
            grid->setColumnMinimumWidth(column, widest);
            if (column == previewColumn)
                grid->setColumnMinimumWidth(column + 1, scaledSize(columnGap));
            if (cellsOf(grid, column).isEmpty())
                grid->addWidget(new QWidget(grid->parentWidget()), 0, column);
        }
    }
}

} // namespace

ColourEditorWindow::ColourEditorWindow(bool startDark, QWidget* parent)
    : QWidget(parent)
    , m_dark(builtInTheme(true))
    , m_light(builtInTheme(false))
    , m_isDark(startDark)
    , m_darkChoice(new QRadioButton(QStringLiteral("&Dark"), this))
    , m_lightChoice(new QRadioButton(QStringLiteral("&Light"), this))
    , m_groups(new QListWidget(this))
    , m_darkHistory(new QUndoStack(this))
    , m_lightHistory(new QUndoStack(this))
    , m_lastDark(m_dark)
    , m_lastLight(m_light)
    , m_defaultDark(m_dark)
    , m_defaultLight(m_light)
{
    m_darkHistory->setUndoLimit(undoSteps);
    m_lightHistory->setUndoLimit(undoSteps);
    updateTitle();
    auto* column = new QVBoxLayout(this);
    auto* top = new QHBoxLayout;
    // Above the list of groups, the choice of UI theme; the buttons start where the section starts.
    auto* themeChoice = new QWidget(this);
    m_themeChoice = themeChoice;
    auto* themeRow = new QHBoxLayout(themeChoice);
    themeRow->setContentsMargins(0, 0, 0, 0);
    themeRow->addWidget(new QLabel(QStringLiteral("Theme:"), themeChoice));
    auto* choices = new QButtonGroup(this);
    choices->addButton(m_darkChoice);
    choices->addButton(m_lightChoice);
    (startDark ? m_darkChoice : m_lightChoice)->setChecked(true);
    themeRow->addWidget(m_darkChoice);
    themeRow->addWidget(m_lightChoice);
    themeRow->addStretch();
    top->addWidget(themeChoice);
    // Above the section, the quick way to the sample windows: the same as their items under View (D-049), and to the sample
    // About window (D-057).
    const auto windowButton = [this, top](const QString& text, const QString& name, const std::function<void()>& work) {
        auto* button = new QPushButton(text, this);
        button->setObjectName(name);
        connect(button, &QPushButton::clicked, this, work);
        top->addWidget(button);
    };
    windowButton(QStringLiteral("Main window"), QStringLiteral("showMainWindow"), [this] { bringBack(m_mainWindow); });
    windowButton(QStringLiteral("Preferences window"), QStringLiteral("showSettingsWindow"), [this] { bringBack(m_settingsWindow); });
    windowButton(QStringLiteral("About box"), QStringLiteral("showAboutBox"), [this] { showSampleAboutAlone(this); });
    top->addStretch();
    column->addLayout(top);
    // In the upper right corner, the cogwheel: the editor's own settings.
    m_editorSettingsButton = new CogwheelButton(this);
    m_editorSettingsButton->setObjectName(QStringLiteral("editorSettings"));
    m_editorSettingsButton->setToolTip(QStringLiteral("Preferences"));
    connect(m_editorSettingsButton, &QToolButton::clicked, this, [this] { bringBack(m_editorSettings); });
    makeMenus();
    m_menuBar->setCornerWidget(m_editorSettingsButton);
    column->setMenuBar(m_menuBar);
    auto* middle = new QHBoxLayout;
    m_groups->addItem(QStringLiteral("Base colours"));
    for (const RoleGroup& group : roleGroups())
        m_groups->addItem(group.name);
    fitGroups();
    middle->addWidget(m_groups);
    auto* scroll = new QScrollArea(this);
    m_scroll = scroll;
    scroll->setWidgetResizable(true);
    m_page = new QWidget(scroll);
    m_rows = new QGridLayout(m_page);
    m_rows->setAlignment(Qt::AlignTop);
    scroll->setWidget(m_page);
    middle->addWidget(scroll, 1);
    column->addLayout(middle, 1);
    auto* hints = new QGridLayout;
    m_hint = new QLabel(QStringLiteral("Click a colour to choose it. Every change shows at once in the sample windows."), this);
    // The sample windows don't show the colours of an application (D-082).
    m_applicationHint = new QLabel(QStringLiteral("Click a colour to choose it."), this);
    for (QLabel* hint : {m_hint, m_applicationHint}) {
        hint->setWordWrap(true);
        QSizePolicy policy = hint->sizePolicy();
        policy.setRetainSizeWhenHidden(true);
        hint->setSizePolicy(policy);
        hints->addWidget(hint, 0, 0);
    }
    column->addLayout(hints);
    // A click in the list leaves the view of a clicked item.
    connect(m_groups, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row >= 0)
            m_combined = false;
        showGroup(row);
    });
    connect(m_darkChoice, &QRadioButton::toggled, this, [this](bool dark) {
        m_isDark = dark;
        if (m_lastThemes) {
            m_lastThemes->setDark(dark);
            // Needed for the first time: its last file.
            if (!(dark ? m_darkSettled : m_lightSettled)) {
                if (loadLast(&m_lastProblem))
                    return;
                // Asked once the switch is on screen.
                QMetaObject::invokeMethod(this, &ColourEditorWindow::askForMissingTheme, Qt::QueuedConnection);
            }
        }
        updateTitle();
        showGroup(m_groups->currentRow());
        changed();
    });
    m_groups->setCurrentRow(baseGroup);
    updateMenus();
}

void ColourEditorWindow::fitGroups()
{
    // Bold, as a clicked item makes it.
    QFont boldName = m_groups->font();
    boldName.setBold(true);
    int longest = 0;
    for (int i = 0; i < m_groups->count(); ++i)
        longest = std::max(longest, QFontMetrics(boldName).horizontalAdvance(m_groups->item(i)->text()));
    m_groups->setFixedWidth(std::max(scaledSize(190), longest + 2 * m_groups->frameWidth() + scaledSize(12)));
    m_themeChoice->setFixedWidth(m_groups->width());
}

void ColourEditorWindow::makeMenus()
{
    // The words, their order and the lines are the owner's (D-047). The keys work in the editor window only.
    m_menuBar = new QMenuBar(this);
    const auto item = [this](QMenu* menu, const QString& text, const QList<QKeySequence>& keys, const std::function<void()>& work) {
        QAction* action = menu->addAction(text);
        action->setShortcuts(keys);
        connect(action, &QAction::triggered, this, work);
        return action;
    };
    QMenu* file = m_menuBar->addMenu(QStringLiteral("&File"));
    item(file, QStringLiteral("&Open..."), {Qt::CTRL | Qt::Key_O}, [this] { askOpen(); });
    item(file, QStringLiteral("&Load library theme"), {}, [this] { askLoadBuiltIn(); });
    item(file, QStringLiteral("Load a&pplication theme..."), {}, [this] { askLoadApplication(); });
    item(file, QStringLiteral("&Save"), {Qt::CTRL | Qt::Key_S}, [this] {
        if (!editsApplication()) {
            saveNow();
            return;
        }
        // Both its files, each when it has changes.
        for (const bool dark : {true, false}) {
            if (unsaved(dark) && !writeApplication(dark))
                return;
        }
    });
    m_saveAs = item(file, QStringLiteral("Save &as..."), {Qt::CTRL | Qt::SHIFT | Qt::Key_S}, [this] { askSaveAs(); });
    file->addSeparator();
    item(file, QStringLiteral("&Factory reset"), {}, [this] {
        if (m_askFactoryReset)
            m_askFactoryReset();
    });
    file->addSeparator();
    item(file, QStringLiteral("&Quit"), {Qt::CTRL | Qt::Key_Q}, [this] { close(); });
    QMenu* edit = m_menuBar->addMenu(QStringLiteral("&Edit"));
    m_undo = item(edit, QStringLiteral("&Undo"), {Qt::CTRL | Qt::Key_Z}, [this] {
        history()->undo();
        updateMenus();
    });
    m_redo = item(edit, QStringLiteral("&Redo"), {Qt::CTRL | Qt::Key_Y, Qt::CTRL | Qt::SHIFT | Qt::Key_Z}, [this] {
        history()->redo();
        updateMenus();
    });
    edit->addSeparator();
    m_tickAll = item(edit, QStringLiteral("&Tick all"), {Qt::CTRL | Qt::Key_A}, [this] { tickAll(true); });
    m_untickAll = item(edit, QStringLiteral("U&ntick all"), {Qt::CTRL | Qt::SHIFT | Qt::Key_A}, [this] { tickAll(false); });
    edit->addSeparator();
    m_reset = item(edit, QStringLiteral("Reset &defaults"), {}, [this] { askResetDefaults(); });
    edit->addSeparator();
    item(edit, QStringLiteral("&Preferences"), {}, [this] { bringBack(m_editorSettings); });
    // Each brings its sample window back: opened again when it was closed, to the front when it is open.
    QMenu* view = m_menuBar->addMenu(QStringLiteral("&View"));
    item(view, QStringLiteral("&Main window"), {}, [this] { bringBack(m_mainWindow); });
    item(view, QStringLiteral("&Preferences window"), {}, [this] { bringBack(m_settingsWindow); });
    QMenu* help = m_menuBar->addMenu(QStringLiteral("&Help"));
    item(help, QStringLiteral("&About..."), {Qt::Key_F1}, [this] { showEditorAbout(this, m_settings); });
}

const ColourTable& ColourEditorWindow::colours() const
{
    return m_isDark ? m_dark : m_light;
}

EditedTheme& ColourEditorWindow::edited()
{
    return m_isDark ? m_dark : m_light;
}

void ColourEditorWindow::setWhenChanged(std::function<void(const ColourTable&)> whenChanged)
{
    m_whenChanged = std::move(whenChanged);
}

void ColourEditorWindow::setSampleWindows(QWidget* mainWindow, QWidget* settingsWindow)
{
    m_mainWindow = mainWindow;
    m_settingsWindow = settingsWindow;
}

void ColourEditorWindow::keepPlacesIn(QSettings* settings)
{
    m_settings = settings;
    m_lastFolder = settings->value(folderKey).toString();
    m_applicationsFolder = settings->value(applicationsFolderKey).toString();
}

void ColourEditorWindow::rememberThemesIn(QSettings* settings)
{
    m_lastThemes.emplace(*settings);
    m_lastThemes->setDark(m_isDark);
    loadLast(&m_lastProblem);
}

bool ColourEditorWindow::loadLast(QString* problem)
{
    problem->clear();
    const QString path = m_lastThemes->file(m_isDark);
    if (path.isEmpty())
        return false;
    // No question about its colour tables: the one of the color space in use, else the RGB table every file has.
    const ColourSpace table = m_space == ColourSpace::Hsv && spacesOf(path).hasHsvTable ? ColourSpace::Hsv : ColourSpace::Rgb;
    const std::optional<EditedTheme> found = themeIn(path, table, problem);
    if (!found)
        return false;
    if (found->isDark() != m_isDark) {
        *problem = found->isDark() ? QStringLiteral("%1 is a dark UI theme now, not a light one.").arg(path)
                                   : QStringLiteral("%1 is a light UI theme now, not a dark one.").arg(path);
        return false;
    }
    return load(path, problem, table);
}

void ColourEditorWindow::askForMissingTheme()
{
    const bool dark = m_isDark;
    bool& settled = dark ? m_darkSettled : m_lightSettled;
    if (!m_lastThemes || settled || !isVisible())
        return;
    // From here on Cancel leaves it with the built-in theme.
    settled = true;
    if (!m_lastProblem.isEmpty())
        CDialogBox::ask(QStringLiteral("Open a UI theme"), m_lastProblem, CDialogBox::Type::Warning, {CDialogBox::Ok}, this);
    // A file that is no UI theme says so, and the Open window comes back.
    while (askOpen() == OpenEnd::Failed) {
    }
    // A theme of the other kind was chosen: this side still has none.
    if (m_isDark != dark)
        settled = false;
}

void ColourEditorWindow::keepPlace(QWidget* window, const QString& key)
{
    if (m_settings != nullptr)
        new chrono::WindowPlace(window, *m_settings, key);
}

QString ColourEditorWindow::lastFolder() const
{
    return !m_lastFolder.isEmpty() && QFileInfo(m_lastFolder).isDir() ? m_lastFolder : QDir::homePath();
}

void ColourEditorWindow::keepFolder(const QString& folder)
{
    m_lastFolder = folder;
    if (m_settings != nullptr)
        m_settings->setValue(folderKey, folder);
}

void ColourEditorWindow::setFactoryReset(std::function<void()> askFactoryReset)
{
    m_askFactoryReset = std::move(askFactoryReset);
}

bool ColourEditorWindow::hasUnsavedChanges() const
{
    return unsaved(true) || unsaved(false);
}

QUndoStack* ColourEditorWindow::history() const
{
    return m_isDark ? m_darkHistory : m_lightHistory;
}

bool ColourEditorWindow::unsaved(bool dark) const
{
    // Back at the state loaded or saved, by Undo or Redo, counts as saved.
    return !(dark ? m_darkHistory : m_lightHistory)->isClean();
}

void ColourEditorWindow::updateMenus()
{
    m_undo->setEnabled(history()->canUndo());
    m_redo->setEnabled(history()->canRedo());
    m_reset->setEnabled(unsaved(m_isDark));
    m_tickAll->setEnabled(canTick());
    m_untickAll->setEnabled(canTick());
    // The theme of an application is saved to its own two files.
    m_saveAs->setEnabled(!editsApplication());
}

bool ColourEditorWindow::canTick() const
{
    if (editsApplication())
        return m_groups->currentRow() > roleGroups().size();
    return m_combined || m_groups->currentRow() != baseGroup;
}

void ColourEditorWindow::record()
{
    EditedTheme& last = m_isDark ? m_lastDark : m_lastLight;
    if (edited() == last)
        return;
    const bool dark = m_isDark;
    history()->push(new TableStep(last, edited(), [this, dark](const EditedTheme& table) { setTable(dark, table); }));
    last = edited();
    updateMenus();
}

void ColourEditorWindow::setTable(bool dark, const EditedTheme& table)
{
    (dark ? m_dark : m_light) = table;
    (dark ? m_lastDark : m_lastLight) = table;
    if (dark != m_isDark)
        return;
    // The rows shown again with their new colours, where they stood.
    const int scrolled = m_scroll->verticalScrollBar()->value();
    showGroup(m_groups->currentRow());
    m_rows->activate();
    m_scroll->verticalScrollBar()->setValue(scrolled);
    changed();
}

void ColourEditorWindow::tickAll(bool ticked)
{
    if (!canTick())
        return;
    m_batching = true;
    for (QCheckBox* own : m_page->findChildren<QCheckBox*>(QStringLiteral("ownColours")))
        own->setChecked(ticked);
    m_batching = false;
    record();
}

void ColourEditorWindow::askResetDefaults()
{
    // As every question about changes not saved: OK saves them first, Discard leaves them, Cancel keeps them.
    const CDialogBox::Button answer = askToSave(QStringLiteral("Save the changes to the UI theme before it goes back to its defaults?"));
    if (answer == CDialogBox::Discard || (answer == CDialogBox::Ok && saveNow()))
        resetToDefaults();
}

CDialogBox::Button ColourEditorWindow::askToSave(const QString& question)
{
    return CDialogBox::ask(QStringLiteral("UI Theme Editor"), question, CDialogBox::Type::Confirmation,
                           {{CDialogBox::Discard}, {CDialogBox::Ok, CDialogBox::Cancel}}, this, CDialogBox::Ok);
}

void ColourEditorWindow::resetToDefaults()
{
    edited() = m_isDark ? m_defaultDark : m_defaultLight;
    record();
    history()->setClean();
    setTable(m_isDark, edited());
    updateMenus();
}

void ColourEditorWindow::bringBack(QWidget* window)
{
    if (window == nullptr)
        return;
    if (window->isMinimized())
        window->showNormal();
    window->show();
    window->raise();
    window->activateWindow();
}

void ColourEditorWindow::setEditorSettings(QWidget* window)
{
    m_editorSettings = window;
    // It has no parent; its dialog boxes open in the middle of the editor.
    chrono::setMainWindowOf(window, this);
}

QToolButton* ColourEditorWindow::editorSettingsButton() const
{
    return m_editorSettingsButton;
}

bool ColourEditorWindow::settle(bool dark)
{
    if (!unsaved(dark))
        return true;
    // The UI theme the question is about is the one shown.
    (dark ? m_darkChoice : m_lightChoice)->setChecked(true);
    const CDialogBox::Button answer = askToSave(QStringLiteral("Save the changes to the UI theme?"));
    return answer == CDialogBox::Discard || (answer == CDialogBox::Ok && saveNow());
}

bool ColourEditorWindow::settleUnsavedChanges()
{
    // Changes not saved: saved first, left, or kept as they are (Cancel, or a Save that does not happen).
    return settle(true) && settle(false);
}

void ColourEditorWindow::closeEvent(QCloseEvent* event)
{
    // Changes not saved: the program stays open on Cancel, or a Save that does not happen.
    if (!settleUnsavedChanges()) {
        event->ignore();
        return;
    }
    closeEditorAbout(this);
    closeSampleAbout();
    // Closing the editor closes the program: the sample windows close with it, keeping their places.
    for (QWidget* window : {m_mainWindow.data(), m_settingsWindow.data()}) {
        if (window != nullptr)
            window->close();
    }
    event->accept();
}

void ColourEditorWindow::changedByHand()
{
    // While every tick box is set at once, the whole is one step, kept afterwards.
    if (!m_batching)
        record();
    changed();
}

std::optional<HsvColour> ColourEditorWindow::chooseColour(const HsvColour& old, const QString& title,
                                                          const std::function<void(const HsvColour&)>& show)
{
    // The editor's own picker (D-030): any colour may be partly see-through.
    ColourPicker picker(old, m_space, title, this);
    keepPlace(&picker, QStringLiteral("colour-picker-window"));
    // Every colour the picker shows, shown at once in the editor and the sample windows.
    connect(&picker, &ColourPicker::colourChanged, this, [this, &show, &picker] {
        show(picker.picked());
        changed();
    });
    if (CWindowBlocker::ask(&picker) == QDialog::Accepted)
        return picker.picked();
    // Cancel, or the picker closed: the old colour back everywhere.
    show(old);
    changed();
    return {};
}

void ColourEditorWindow::changed()
{
    if (m_whenChanged)
        m_whenChanged(colours());
    updateMenus();
}

void ColourEditorWindow::showRoles(const QList<ColourRole>& roles)
{
    showElement({QString(), roles, {}});
}

void ColourEditorWindow::showElement(const ClickedElement& element)
{
    const QList<ColourRole>& roles = element.roles;
    m_found = roles;
    m_framed = element.part.isEmpty() ? roles : element.part;
    m_clickedName = element.name;
    m_foundBase = element.base;
    {
        QListWidgetItem* bases = m_groups->item(baseGroup);
        QFont font = bases->font();
        font.setBold(element.base.has_value());
        bases->setFont(font);
    }
    // The groups that hold any of them are marked.
    const QList<RoleGroup> groups = roleGroups();
    bool any = false;
    for (int i = 0; i < groups.size(); ++i) {
        bool holds = false;
        for (const ColourRole role : roles)
            holds = holds || groups.at(i).roles().contains(role);
        QListWidgetItem* item = m_groups->item(i + 1);
        QFont font = item->font();
        font.setBold(holds);
        item->setFont(font);
        any = any || holds;
    }
    if (!any)
        return;
    // One view of them all; the list has no current row, so a click on any group shows that group again.
    m_combined = true;
    {
        const QSignalBlocker quiet(m_groups);
        m_groups->setCurrentRow(-1);
        m_groups->clearSelection();
    }
    showGroup(-1);
}

bool ColourEditorWindow::showsClickedItem() const
{
    return m_combined;
}

void ColourEditorWindow::showClickedItem()
{
    auto* title = new QLabel(m_clickedName.isEmpty() ? QStringLiteral("Clicked item")
                                                     : QStringLiteral("Clicked item: ") + m_clickedName,
                             m_page);
    QFont bold = title->font();
    bold.setBold(true);
    title->setFont(bold);
    title->setObjectName(QStringLiteral("clickedItemTitle"));
    m_rows->addWidget(title, 0, 0, 1, spareColumn + 1);
    const auto addHeading = [this](const QString& text, int row) {
        auto* heading = new QLabel(text, m_page);
        heading->setObjectName(QStringLiteral("clickedItemGroup"));
        QFont small = heading->font();
        small.setBold(true);
        small.setPointSizeF(small.pointSizeF() * 0.9);
        heading->setFont(small);
        m_rows->addWidget(heading, row, 0, 1, spareColumn + 1);
    };
    int row = 1;
    // The base colour it shows first, as in the base colours.
    if (m_foundBase) {
        for (const BaseGroup& group : baseGroups()) {
            if (group.bases.contains(*m_foundBase))
                addHeading(group.name, row++);
        }
        auto* line = new QWidget(m_page);
        auto* grid = new QGridLayout(line);
        grid->setContentsMargins(0, 0, 0, 0);
        grid->setColumnStretch(3, 1);
        addBaseRow(grid, 0, *m_foundBase);
        m_rows->addWidget(line, row++, 0, 1, spareColumn + 1);
    }
    const int columnNames = row++;
    QList<RoleRow> allRows;
    // A block per box, in the order of the list on the left.
    for (const RoleGroup& group : roleGroups()) {
        for (const RoleBox& box : group.boxes) {
            QList<RoleRow> block;
            for (const RoleRow& line : box.rows) {
                const QList<ColourRole> roles = line.roles();
                if (std::any_of(roles.begin(), roles.end(), [this](ColourRole one) { return m_found.contains(one); }))
                    block.append(line);
            }
            if (block.isEmpty())
                continue;
            addHeading(box.name, row++);
            for (const RoleRow& line : block) {
                addRoleRow(m_rows, row, line);
                row += 2;
            }
            allRows.append(block);
        }
    }
    addColumnNames(m_rows, columnNames, allRows);
    prepareColumns(m_rows);
    alignColumns({m_rows});
}

void ColourEditorWindow::clearRows()
{
    m_roleLabels.clear();
    m_rolePlaces.clear();
    m_baseLabels.clear();
    m_refreshRows.clear();
    while (QLayoutItem* item = m_rows->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    // As it was before a view set its columns.
    m_rows->setHorizontalSpacing(-1);
    for (int column = 0; column < m_rows->columnCount(); ++column) {
        m_rows->setColumnStretch(column, 0);
        m_rows->setColumnMinimumWidth(column, 0);
    }
}

const QList<ColourRole>& ColourEditorWindow::shownRoles() const
{
    return m_found;
}

void ColourEditorWindow::showBase(BaseColour base)
{
    m_combined = false;
    m_found.clear();
    m_framed.clear();
    m_foundBase = base;
    for (int i = 0; i < m_groups->count(); ++i) {
        QListWidgetItem* item = m_groups->item(i);
        QFont font = item->font();
        font.setBold(i == baseGroup);
        item->setFont(font);
    }
    if (m_groups->currentRow() == baseGroup)
        showGroup(baseGroup);
    else
        m_groups->setCurrentRow(baseGroup);
}

QWidget* ColourEditorWindow::baseLabel(BaseColour base) const
{
    return m_baseLabels.value(base, nullptr);
}

QWidget* ColourEditorWindow::roleLabel(ColourRole role) const
{
    return m_roleLabels.value(role, nullptr);
}

int ColourEditorWindow::openGroup() const
{
    return m_groups->currentRow();
}

void ColourEditorWindow::showGroup(int group)
{
    updateMenus();
    clearRows();
    // The library's colours are shown and can't be changed while an application's theme is open.
    const bool isApplication = group > roleGroups().size();
    m_page->setEnabled(!editsApplication() || isApplication);
    m_hint->setVisible(!editsApplication());
    m_applicationHint->setVisible(isApplication);
    if (group < 0) {
        if (m_combined) {
            showClickedItem();
            m_rows->activate();
            m_scroll->verticalScrollBar()->setValue(0);
        }
        return;
    }
    if (group == baseGroup) {
        // Group boxes, in the order of baseGroups().
        const QList<BaseGroup> groups = baseGroups();
        QList<QGridLayout*> grids;
        for (int i = 0; i < groups.size(); ++i) {
            auto* box = new QGroupBox(groups.at(i).name, m_page);
            auto* grid = new QGridLayout(box);
            for (int row = 0; row < groups.at(i).bases.size(); ++row)
                addBaseRow(grid, row, groups.at(i).bases.at(row));
            grid->setColumnStretch(3, 1);
            m_rows->addWidget(box, i, 0);
            grids.append(grid);
        }
        // The names of every group as wide as the widest of all, so all colour patches stand in one column.
        int widest = 0;
        for (const QWidget* name : std::as_const(m_baseLabels))
            widest = std::max(widest, name->sizeHint().width());
        for (QGridLayout* grid : grids)
            grid->setColumnMinimumWidth(0, widest);
        // Scrolled to the highlighted row, once the page has its rows.
        if (m_foundBase && m_baseLabels.contains(*m_foundBase)) {
            m_rows->activate();
            m_scroll->ensureWidgetVisible(m_baseLabels.value(*m_foundBase));
        }
    } else if (group > roleGroups().size()) {
        showApplication(m_applications.at(group - 1 - static_cast<int>(roleGroups().size())));
    } else {
        const RoleGroup& section = roleGroups().at(group - 1);
        const QList<ColourRole> roles = section.roles();
        QList<QGridLayout*> grids;
        for (int i = 0; i < section.boxes.size(); ++i) {
            auto* box = new QGroupBox(section.boxes.at(i).name, m_page);
            auto* grid = new QGridLayout(box);
            // The patch columns, named once at the top of the box.
            addColumnNames(grid, 0, section.boxes.at(i).rows);
            int row = 1;
            for (const RoleRow& line : section.boxes.at(i).rows) {
                if (line.gapBefore)
                    grid->setRowMinimumHeight(row++, scaledSize(rowGap));
                addRoleRow(grid, row, line);
                row += 2;
            }
            prepareColumns(grid);
            m_rows->addWidget(box, i, 0);
            grids.append(grid);
        }
        alignColumns(grids);
        // Shown now: a box not yet shown has no place, and the page could not scroll to a row in it.
        for (QGridLayout* grid : grids)
            grid->parentWidget()->show();
        // Scrolled to the first highlighted row, once the page has its rows.
        for (const ColourRole role : roles) {
            if (m_framed.contains(role)) {
                m_rows->activate();
                // Both its lines, the name last.
                m_scroll->ensureWidgetVisible(m_rolePlaces.value(role));
                m_scroll->ensureWidgetVisible(m_roleLabels.value(role));
                break;
            }
        }
    }
}

void ColourEditorWindow::addBaseRow(QGridLayout* grid, int row, BaseColour base)
{
    QWidget* box = grid->parentWidget();
    // A gradient is one row: its top, then its bottom.
    QList<BaseColour> bases{base};
    if (const std::optional<BaseColour> bottom = pairedBase(base))
        bases.append(*bottom);
    auto* name = new RowName(baseRowName(base), box);
    for (const BaseColour one : bases)
        m_baseLabels.insert(one, name);
    // A base colour is always the theme's own: framed in blue.
    if (m_foundBase && bases.contains(*m_foundBase))
        highlight(name, coloursOf(this), true);
    grid->addWidget(name, row, 0);
    auto* swatches = new QWidget(box);
    auto* swatchRow = new QHBoxLayout(swatches);
    swatchRow->setContentsMargins(0, 0, 0, 0);
    auto* values = new QWidget(box);
    auto* valueRow = new QHBoxLayout(values);
    valueRow->setContentsMargins(0, 0, 0, 0);
    for (const BaseColour one : bases) {
        auto* swatch = new Swatch(swatches);
        swatch->setColour(edited().base(one));
        swatch->setToolTip(QStringLiteral("Choose the colour"));
        swatchRow->addWidget(swatch);
        auto* value = new QLabel(chrono::uiThemeColourText(edited().base(one)), values);
        value->setTextInteractionFlags(Qt::TextSelectableByMouse);
        valueRow->addWidget(value);
        connect(swatch, &QPushButton::clicked, this, [this, one, swatch, value] {
            const auto show = [this, one, swatch, value](const HsvColour& colour) {
                edited().setBase(one, colour);
                swatch->setColour(colour.colour());
                value->setText(chrono::uiThemeColourText(colour.colour()));
                for (const std::function<void()>& refresh : std::as_const(m_refreshRows))
                    refresh();
            };
            const std::optional<HsvColour> chosen = chooseColour(edited().baseHsv(one), baseColourName(one), show);
            if (!chosen)
                return;
            show(*chosen);
            changedByHand();
        });
    }
    swatchRow->addStretch();
    valueRow->addStretch();
    grid->addWidget(swatches, row, 1);
    grid->addWidget(values, row, 2);
}

void ColourEditorWindow::addColumnNames(QGridLayout* grid, int row, const QList<RoleRow>& rows)
{
    // Only the columns a row has a colour in.
    const auto add = [&](const QString& name, int column, QList<ColourRole> RoleRow::* colours) {
        if (std::any_of(rows.begin(), rows.end(), [colours](const RoleRow& one) { return !(one.*colours).isEmpty(); }))
            grid->addWidget(new QLabel(name, grid->parentWidget()), row, column, Qt::AlignHCenter);
    };
    add(QStringLiteral("Foreground"), foregroundColumn, &RoleRow::foreground);
    add(QStringLiteral("Background"), backgroundColumn, &RoleRow::background);
    add(QStringLiteral("Border"), borderColumn, &RoleRow::border);
}

void ColourEditorWindow::addRoleRow(QGridLayout* grid, int row, const RoleRow& roleRow)
{
    QWidget* box = grid->parentWidget();
    const QList<ColourRole> rowRoles = roleRow.roles();
    // The name, and after it the roles' names in the code.
    QStringList codes;
    for (const ColourRole one : rowRoles)
        codes.append(roleCodeName(one));
    // Line 1 (D-050): the tick box and the name.
    auto* line = new QWidget(box);
    line->setObjectName(QLatin1String(rowLineName));
    auto* inLine = new QHBoxLayout(line);
    inLine->setContentsMargins(0, scaledSize(aboveRow), 0, 0);
    inLine->setSpacing(scaledSize(columnGap));
    grid->addWidget(line, row, 0, 1, spareColumn + 1);
    // Ticked: the row has its own colours. Not ticked: it follows its base colours.
    auto* own = new QCheckBox(line);
    own->setObjectName(QStringLiteral("ownColours"));
    for (const ColourRole one : rowRoles)
        own->setChecked(own->isChecked() || edited().ownColour(one).isValid());
    inLine->addWidget(own, 0, Qt::AlignTop);
    // Line 2 starts below the name.
    grid->setColumnMinimumWidth(0, own->sizeHint().width() + scaledSize(columnGap));
    // The code names after the name, or, when they are not shown, in a tooltip a click copies (D-032).
    const QString codeText = codes.join(QStringLiteral(", "));
    auto* name = new RowName(m_showCodeNames ? QStringLiteral("%1 (%2)").arg(roleRow.name, codeText) : roleRow.name, line);
    name->setWordWrap(true);
    name->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    if (!m_showCodeNames)
        giveCodeNameTip(name, codeText);
    inLine->addWidget(name, 1);
    bool found = false;
    for (const ColourRole one : rowRoles) {
        m_roleLabels.insert(one, name);
        found = found || m_framed.contains(one);
    }
    // The tick box stands level with the first line of the name.
    own->setFixedHeight(name->fontMetrics().height());
    // Line 2: in the column of each colour one place, with the dropdown of what it follows or, ticked, the row's own
    // colour. It is as large as the larger of the two, so nothing moves with a tick. A gradient is one place: one dropdown,
    // or its two patches side by side, top first.
    QList<std::pair<QWidget*, QWidget*>> choices;  // the dropdown and the patches of each place
    QList<std::pair<FollowPicker*, QList<ColourRole>>> pickers;
    QList<std::pair<ColourRole, Swatch*>> patches;
    const auto addPlace = [&](int column, const QList<ColourRole>& roles, const QString& tip) {
        if (roles.isEmpty())
            return;
        auto* place = new QWidget(box);
        place->setObjectName(QStringLiteral("colourPlace"));
        place->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        // Both in one cell, and the hidden one keeps its room, so each always has the size of the place.
        auto* inPlace = new QGridLayout(place);
        inPlace->setContentsMargins(0, 0, 0, 0);
        const auto put = [inPlace](QWidget* choice) {
            QSizePolicy policy = choice->sizePolicy();
            policy.setRetainSizeWhenHidden(true);
            choice->setSizePolicy(policy);
            inPlace->addWidget(choice, 0, 0);
        };
        auto* picker = new FollowPicker(edited(), roles.constFirst(), place);
        put(picker);
        pickers.append({picker, roles});
        auto* ownPatches = new QWidget(place);
        auto* side = new QHBoxLayout(ownPatches);
        side->setContentsMargins(0, 0, 0, 0);
        for (const ColourRole one : roles) {
            auto* swatch = new Swatch(ownPatches);
            swatch->fillPlace();
            swatch->setToolTip(roles.size() == 1         ? tip
                               : one == roles.constFirst() ? QStringLiteral("Top colour")
                                                           : QStringLiteral("Bottom colour"));
            side->addWidget(swatch);
            patches.append({one, swatch});
        }
        put(ownPatches);
        choices.append({picker, ownPatches});
        grid->addWidget(place, row + 1, column);
        for (const ColourRole one : roles)
            m_rolePlaces.insert(one, place);
    };
    addPlace(foregroundColumn, roleRow.foreground, QStringLiteral("Foreground colour"));
    addPlace(backgroundColumn, roleRow.background, QStringLiteral("Background colour"));
    addPlace(borderColumn, roleRow.border, QStringLiteral("Border colour"));
    // A text, before its colours: its preview in its own colour on the background it sits on, as high as they are (D-051).
    const ColourRole first = rowRoles.constFirst();
    const std::optional<ColourRole> sitsOn = backgroundOfText(first);
    TextPreview* preview = nullptr;
    if (sitsOn) {
        preview = new TextPreview(box);
        preview->setFixedHeight(m_rolePlaces.value(first)->sizeHint().height());
        grid->addWidget(preview, row + 1, previewColumn);
    }
    // What the row shows: its own colours, or what it follows, with its name in Text muted.
    const auto refresh = [this, choices, patches, preview, first, sitsOn, own, name, found] {
        if (found)
            highlight(name, coloursOf(this), own->isChecked());
        for (const auto& [one, swatch] : patches)
            swatch->setColour(edited().colour(one));
        for (const auto& [picker, ownPatches] : choices) {
            picker->setVisible(!own->isChecked());
            ownPatches->setVisible(own->isChecked());
        }
        if (preview != nullptr)
            preview->setColours(edited().colour(first), edited().colour(*sitsOn));
        name->setFollows(!own->isChecked());
    };
    refresh();
    m_refreshRows.append([this, refresh, pickers] {
        for (const auto& [picker, roles] : pickers)
            picker->showColours(edited());
        refresh();
    });
    connect(own, &QCheckBox::toggled, this, [this, rowRoles, refresh](bool ticked) {
        // Ticked, the row starts on what it shows; not ticked, its own colours are dropped.
        for (const ColourRole one : rowRoles)
            if (ticked)
                edited().setColour(one, edited().roleHsv(one));
            else
                edited().clearColour(one);
        refresh();
        changedByHand();
    });
    for (const auto& [picker, roles] : pickers) {
        connect(picker, &QComboBox::activated, this, [this, picker, roles, refresh] {
            const BaseColour base = picker->chosen();
            edited().setFollowed(roles.constFirst(), base);
            if (const std::optional<BaseColour> bottom = pairedBase(base))
                edited().setFollowed(roles.constLast(), *bottom);
            refresh();
            changedByHand();
        });
    }
    for (const auto& [one, swatch] : patches) {
        connect(swatch, &QPushButton::clicked, this, [this, one, refresh] {
            const auto show = [this, one, refresh](const HsvColour& colour) {
                edited().setColour(one, colour);
                refresh();
            };
            const std::optional<HsvColour> chosen = chooseColour(edited().roleHsv(one), roleName(one), show);
            if (!chosen)
                return;
            show(*chosen);
            changedByHand();
        });
    }
}

void ColourEditorWindow::showApplication(const QString& application)
{
    auto* box = new QGroupBox(applicationInWords(application), m_page);
    auto* grid = new QGridLayout(box);
    int row = 0;
    for (const QString& colour : coloursOfApplication(edited(), application)) {
        addApplicationRow(grid, row, application, colour);
        row += 2;
    }
    prepareColumns(grid);
    m_rows->addWidget(box, 0, 0);
    alignColumns({grid});
    box->show();
}

void ColourEditorWindow::addApplicationRow(QGridLayout* grid, int row, const QString& application, const QString& colour)
{
    // As a row of the library's colours: the tick box and the name, and below them the dropdown or the colour patch.
    QWidget* box = grid->parentWidget();
    const QString words = applicationColourInWords(colour);
    auto* line = new QWidget(box);
    line->setObjectName(QLatin1String(rowLineName));
    auto* inLine = new QHBoxLayout(line);
    inLine->setContentsMargins(0, scaledSize(aboveRow), 0, 0);
    inLine->setSpacing(scaledSize(columnGap));
    grid->addWidget(line, row, 0, 1, spareColumn + 1);
    auto* own = new QCheckBox(line);
    own->setObjectName(QStringLiteral("ownColours"));
    own->setChecked(!edited().applicationColours().value(application + QLatin1Char('/') + colour).followed);
    inLine->addWidget(own, 0, Qt::AlignTop);
    grid->setColumnMinimumWidth(0, own->sizeHint().width() + scaledSize(columnGap));
    auto* name = new RowName(m_showCodeNames ? QStringLiteral("%1 (%2)").arg(words, colour) : words, line);
    name->setWordWrap(true);
    name->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    if (!m_showCodeNames)
        giveCodeNameTip(name, colour);
    inLine->addWidget(name, 1);
    own->setFixedHeight(name->fontMetrics().height());
    auto* place = new QWidget(box);
    place->setObjectName(QStringLiteral("colourPlace"));
    place->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    auto* inPlace = new QGridLayout(place);
    inPlace->setContentsMargins(0, 0, 0, 0);
    auto* picker = new FollowPicker(edited(), edited().applicationFollowed(application, colour), place);
    auto* swatch = new Swatch(place);
    swatch->fillPlace();
    swatch->setToolTip(QStringLiteral("Choose the colour"));
    for (QWidget* choice : {static_cast<QWidget*>(picker), static_cast<QWidget*>(swatch)}) {
        // The hidden one keeps its room, so nothing moves with a tick.
        QSizePolicy policy = choice->sizePolicy();
        policy.setRetainSizeWhenHidden(true);
        choice->setSizePolicy(policy);
        inPlace->addWidget(choice, 0, 0);
    }
    grid->addWidget(place, row + 1, foregroundColumn);
    const auto refresh = [this, application, colour, own, name, picker, swatch] {
        swatch->setColour(edited().applicationHsv(application, colour).colour());
        picker->setVisible(!own->isChecked());
        swatch->setVisible(own->isChecked());
        name->setFollows(!own->isChecked());
    };
    refresh();
    connect(own, &QCheckBox::toggled, this, [this, application, colour, picker, refresh](bool ticked) {
        // Ticked, the row starts on what it shows.
        if (ticked)
            edited().setApplicationColour(application, colour, edited().applicationHsv(application, colour));
        else
            edited().setApplicationFollowed(application, colour, picker->chosen());
        refresh();
        changedByHand();
    });
    connect(picker, &QComboBox::activated, this, [this, application, colour, picker, refresh] {
        edited().setApplicationFollowed(application, colour, picker->chosen());
        refresh();
        changedByHand();
    });
    connect(swatch, &QPushButton::clicked, this, [this, application, colour, words, refresh] {
        const auto show = [this, application, colour, refresh](const HsvColour& chosen) {
            edited().setApplicationColour(application, colour, chosen);
            refresh();
        };
        const std::optional<HsvColour> chosen = chooseColour(edited().applicationHsv(application, colour), words, show);
        if (!chosen)
            return;
        show(*chosen);
        changedByHand();
    });
}

namespace {

// A UI theme is saved as JSON (D-043): a name without .json gets it, in place of the ending of an older or XML file, so
// such a file is never written over.
QString jsonPath(const QString& chosen)
{
    QString path = chosen;
    for (const QString& other : {QStringLiteral(".ini"), QStringLiteral(".xml")}) {
        if (path.endsWith(other, Qt::CaseInsensitive))
            path.chop(other.size());
    }
    return path.endsWith(QStringLiteral(".json"), Qt::CaseInsensitive) ? path : path + QStringLiteral(".json");
}

bool confirmed(QWidget* parent, const QString& situation, const QString& question)
{
    return CDialogBox::ask(QStringLiteral("Confirmation"), situation + QLatin1Char('\n') + question, CDialogBox::Type::Confirmation,
                           {CDialogBox::Ok, CDialogBox::Cancel}, parent, CDialogBox::Ok) == CDialogBox::Ok;
}

// Asks when the file has no HSV table to load, or was saved in the other color space: one question at most.
bool mayLoad(QWidget* parent, const ThemeFileSpaces& file, ColourSpace table)
{
    if (table == ColourSpace::Hsv && !file.hasHsvTable)
        return confirmed(parent, QStringLiteral("This UI theme file does not have an HSV color table."),
                         QStringLiteral("Do you want to import the RGB table instead?"));
    if (file.savedIn && *file.savedIn != table)
        return confirmed(parent, QStringLiteral("This theme was created using the %1 color space.").arg(colourSpaceName(*file.savedIn)),
                         QStringLiteral("Are you sure you want to import it using the %1 color space?").arg(colourSpaceName(table)));
    return true;
}

} // namespace

std::optional<EditedTheme> ColourEditorWindow::themeIn(const QString& path, ColourSpace table, QString* problem) const
{
    const std::optional<ColourTable> inRgb = chrono::loadUiTheme(path, problem);
    if (!inRgb)
        return {};
    std::optional<EditedTheme> theme(*inRgb);
    if (!readHsvTable(path, table, *theme, problem))
        return {};
    return theme;
}

bool ColourEditorWindow::load(const QString& path, QString* problem, ColourSpace table)
{
    const std::optional<EditedTheme> loaded = themeIn(path, table, problem);
    if (!loaded)
        return false;
    if (m_lastThemes)
        m_lastThemes->setFile(loaded->isDark(), QFileInfo(path).absoluteFilePath());
    startWith(*loaded, QFileInfo(path).absoluteFilePath());
    return true;
}

void ColourEditorWindow::setSide(const EditedTheme& theme, const QString& file)
{
    const bool dark = theme.isDark();
    (dark ? m_darkSettled : m_lightSettled) = true;
    (dark ? m_dark : m_light) = theme;
    // As it was loaded: nothing to save, a fresh Undo history, and Reset defaults comes back to it.
    (dark ? m_lastDark : m_lastLight) = theme;
    (dark ? m_defaultDark : m_defaultLight) = theme;
    (dark ? m_darkFile : m_lightFile) = file;
    (dark ? m_darkHistory : m_lightHistory)->clear();
}

void ColourEditorWindow::startWith(const EditedTheme& theme, const QString& file)
{
    const bool dark = theme.isDark();
    leaveApplication(dark);
    setSide(theme, file);
    updateTitle();
    const bool switches = dark != m_isDark;
    (dark ? m_darkChoice : m_lightChoice)->setChecked(true);
    if (!switches) {
        showGroup(m_groups->currentRow());
        changed();
    }
}

void ColourEditorWindow::askLoadBuiltIn()
{
    // The file that was open stays the one remembered for the next start, until this theme is saved.
    const bool dark = m_isDark;
    if (settleBeforeLoading(dark, editsApplication()))
        startWith(builtInTheme(dark), QString());
}

bool ColourEditorWindow::settleBeforeLoading(bool dark, bool both)
{
    const bool shown = m_isDark;
    if (both ? settleUnsavedChanges() : settle(dark))
        return true;
    (shown ? m_darkChoice : m_lightChoice)->setChecked(true);
    return false;
}

void ColourEditorWindow::askLoadApplication()
{
    const QString title = QStringLiteral("Load application theme");
    const auto tell = [this, &title](const QString& text) {
        CDialogBox::ask(title, text, CDialogBox::Type::Warning, {CDialogBox::Ok}, this);
    };
    QString folder;
    {
        ApplicationFolderDialog dialog(this);
        dialog.setDirectory(!m_applicationsFolder.isEmpty() && QFileInfo(m_applicationsFolder).isDir() ? m_applicationsFolder : QDir::homePath());
        keepPlace(&dialog, QStringLiteral("application-folder-window"));
        if (CWindowBlocker::ask(&dialog) != QDialog::Accepted)
            return;
        folder = QDir::cleanPath(dialog.folder());
    }
    const QString darkFile = applicationThemeFile(folder, true);
    const QString lightFile = applicationThemeFile(folder, false);
    if (!QFileInfo(darkFile).isFile() || !QFileInfo(lightFile).isFile()) {
        tell(QStringLiteral("The theme files were not found in %1. This application may not have been converted yet.")
                 .arg(QDir::toNativeSeparators(applicationThemeFolder(folder))));
        return;
    }
    // Next time the window starts beside this application.
    m_applicationsFolder = QFileInfo(folder).absolutePath();
    if (m_settings != nullptr)
        m_settings->setValue(applicationsFolderKey, m_applicationsFolder);
    // A damaged file is told before any question about changes. After the question both are read again: the changes may just have been
    // saved to these very files.
    for (const bool isAsked : {false, true}) {
        QString problem;
        const std::optional<EditedTheme> dark = loadApplicationTheme(darkFile, true, &problem);
        const std::optional<EditedTheme> light = dark ? loadApplicationTheme(lightFile, false, &problem) : std::nullopt;
        if (!light) {
            tell(problem);
            return;
        }
        if (isAsked)
            startApplication(folder, *dark, *light);
        else if (!settleBeforeLoading(m_isDark, true))
            return;
    }
}

void ColourEditorWindow::startApplication(const QString& folder, const EditedTheme& dark, const EditedTheme& light)
{
    leaveApplication(m_isDark);
    setSide(dark, applicationThemeFile(folder, true));
    setSide(light, applicationThemeFile(folder, false));
    m_applications = applicationsIn(dark) + applicationsIn(light);
    m_applications.sort();
    m_applications.removeDuplicates();
    // Files that give no colour of its own: the section has the name of the folder, and no rows.
    if (m_applications.isEmpty())
        m_applications.append(QFileInfo(folder).fileName());
    for (const QString& application : std::as_const(m_applications))
        m_groups->addItem(applicationInWords(application));
    fitGroups();
    updateTitle();
    m_combined = false;
    m_groups->setCurrentRow(static_cast<int>(roleGroups().size()) + 1);
    changed();
}

void ColourEditorWindow::leaveApplication(bool newIsDark)
{
    if (!editsApplication())
        return;
    m_applications.clear();
    {
        const QSignalBlocker quiet(m_groups);
        if (m_groups->currentRow() > roleGroups().size())
            m_groups->setCurrentRow(baseGroup);
        while (m_groups->count() > roleGroups().size() + 1)
            delete m_groups->takeItem(m_groups->count() - 1);
    }
    fitGroups();
    setSide(builtInTheme(!newIsDark), QString());
    (newIsDark ? m_lightSettled : m_darkSettled) = false;
}

bool ColourEditorWindow::writeApplication(bool dark)
{
    QString problem;
    const EditedTheme& theme = dark ? m_dark : m_light;
    if (!saveApplicationColours(dark ? m_darkFile : m_lightFile, theme, &problem)) {
        CDialogBox::ask(QStringLiteral("Save the UI theme"), problem, CDialogBox::Type::Warning, {CDialogBox::Ok}, this);
        return false;
    }
    (dark ? m_defaultDark : m_defaultLight) = theme;
    (dark ? m_darkHistory : m_lightHistory)->setClean();
    updateMenus();
    return true;
}

bool ColourEditorWindow::save(const QString& path, QString* problem, ColourSpace savedIn)
{
    if (!chrono::saveUiTheme(path, colours(), QStringLiteral("Chrono UI Theme Editor"),
                             QStringLiteral(UI_THEME_EDITOR_VERSION), problem,
                             hsvParts(m_isDark ? m_dark : m_light, savedIn)))
        return false;
    (m_isDark ? m_darkFile : m_lightFile) = QFileInfo(path).absoluteFilePath();
    if (m_lastThemes)
        m_lastThemes->setFile(m_isDark, QFileInfo(path).absoluteFilePath());
    // Reset defaults goes back to what is in the file now.
    (m_isDark ? m_defaultDark : m_defaultLight) = edited();
    updateTitle();
    return true;
}

void ColourEditorWindow::setColourSpace(ColourSpace space)
{
    m_space = space;
}

ColourEditorWindow::OpenEnd ColourEditorWindow::askOpen()
{
    ColourSpace table = m_space;
    QString path;
    while (true) {
        ThemeFileDialog dialog(ThemeFileDialog::Purpose::Open, table, this);
        dialog.setDirectory(lastFolder());
        keepPlace(&dialog, QStringLiteral("open-theme-window"));
        if (CWindowBlocker::ask(&dialog) != QDialog::Accepted)
            return OpenEnd::Cancelled;
        path = dialog.path();
        table = dialog.space();
        keepFolder(QFileInfo(path).absolutePath());
        // A file that is no UI theme is refused before any question about its tables.
        QString problem;
        if (!chrono::loadUiTheme(path, &problem) || mayLoad(this, spacesOf(path), table))
            break;
    }
    // The theme it takes the place of may have changes not saved; Cancel leaves everything as it was.
    QString problem;
    const std::optional<EditedTheme> found = themeIn(path, table, &problem);
    if (found && !settleBeforeLoading(found->isDark(), editsApplication()))
        return OpenEnd::Cancelled;
    // Read again: the changes may just have been saved to this very file.
    if (found && load(path, &problem, table))
        return OpenEnd::Opened;
    CDialogBox::ask(QStringLiteral("Open a UI theme"), problem, CDialogBox::Type::Warning, {CDialogBox::Ok}, this);
    return OpenEnd::Failed;
}

bool ColourEditorWindow::saveNow()
{
    if (editsApplication())
        return writeApplication(m_isDark);
    // An .ini or .xml is never written over, so it has no file to save to yet.
    const QString file = openedFile();
    return !file.isEmpty() && jsonPath(file) == file ? write(file, m_space) : askSaveAs();
}

bool ColourEditorWindow::askSaveAs()
{
    ColourSpace savedIn = m_space;
    // The name and folder of the opened file, as the .json it is written as. A theme without a file has no name yet.
    const QString file = openedFile();
    QString name = !file.isEmpty() ? QFileInfo(jsonPath(file)).fileName() : QString();
    QString folder = !file.isEmpty() && QFileInfo(file).dir().exists() ? QFileInfo(file).absolutePath() : lastFolder();
    QString path;
    while (true) {
        ThemeFileDialog dialog(ThemeFileDialog::Purpose::Save, savedIn, this);
        dialog.setDirectory(folder);
        if (!name.isEmpty())
            dialog.selectFile(name);
        keepPlace(&dialog, QStringLiteral("save-theme-window"));
        if (CWindowBlocker::ask(&dialog) != QDialog::Accepted)
            return false;
        // The file really written; back in the window after Cancel, it has that name.
        path = jsonPath(dialog.path());
        name = QFileInfo(path).fileName();
        folder = QFileInfo(path).absolutePath();
        keepFolder(folder);
        savedIn = dialog.space();
        if (savedIn != m_space
            && !confirmed(this, QStringLiteral("You are working in the %1 color space.").arg(colourSpaceName(m_space)),
                          QStringLiteral("Are you sure you want to save this theme using the %1 color space?")
                              .arg(colourSpaceName(savedIn))))
            continue;
        if (!QFileInfo::exists(path)
            || CDialogBox::ask(QStringLiteral("Save the UI theme"), QStringLiteral("%1 already exists. Do you want to replace it?").arg(name),
                               CDialogBox::Type::Confirmation, {CDialogBox::Ok, CDialogBox::Cancel}, this, CDialogBox::Cancel)
                   == CDialogBox::Ok)
            break;
    }
    return write(path, savedIn);
}

bool ColourEditorWindow::write(const QString& path, ColourSpace savedIn)
{
    QString problem;
    if (!save(path, &problem, savedIn)) {
        CDialogBox::ask(QStringLiteral("Save the UI theme"), problem, CDialogBox::Type::Warning, {CDialogBox::Ok}, this);
        return false;
    }
    // The saved point: Undo and Redo back to it count as saved.
    history()->setClean();
    updateMenus();
    return true;
}

void ColourEditorWindow::showCodeNames(bool shown)
{
    if (shown == m_showCodeNames)
        return;
    m_showCodeNames = shown;
    // Every section is built when it is shown: the one on screen, built again.
    const int scrolled = m_scroll->verticalScrollBar()->value();
    showGroup(m_groups->currentRow());
    m_rows->activate();
    m_scroll->verticalScrollBar()->setValue(scrolled);
}

void ColourEditorWindow::updateTitle()
{
    const QString file = QFileInfo(openedFile()).fileName();
    QString theme = file;
    if (editsApplication()) {
        QStringList names;
        for (const QString& application : std::as_const(m_applications))
            names.append(applicationInWords(application));
        theme = QStringLiteral("%1 (%2)").arg(file, names.join(QStringLiteral(", ")));
    } else if (file.isEmpty()) {
        theme = m_isDark ? QStringLiteral("ui-theme-dark.json (Library)") : QStringLiteral("ui-theme-light.json (Library)");
    }
    setWindowTitle(theme + QStringLiteral(" - UI Theme Editor"));
}
