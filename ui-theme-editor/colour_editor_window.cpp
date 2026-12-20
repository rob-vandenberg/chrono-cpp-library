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

#include "colour_names.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/window_colours.h"
#include "chrono/message_box/c_message_box.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QCloseEvent>
#include <QColorDialog>
#include <QDir>
#include <QFileDialog>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QToolButton>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// colour_editor_window.cpp 3.1.32

// --- Version history ----------------------------------------------------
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

constexpr int baseGroup = 0;

// The name of a row; a row the click to find found has a frame of 1 pixel around it, inside its own rectangle, so
// that no row changes its height. The frame's colour is the property "frame"; none without it.
class RowName : public QLabel
{
public:
    RowName(const QString& text, QWidget* parent)
        : QLabel(text, parent)
    {
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        QLabel::paintEvent(event);
        const QColor frame = property("frame").value<QColor>();
        if (!frame.isValid())
            return;
        QPainter painter(this);
        painter.setPen(QPen(frame, 0));
        painter.drawRect(rect().adjusted(0, 0, -1, -1));
    }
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
            paintColour(painter, rect());
            painter.setPen(QPen(coloursOf(this).colour(ColourRole::FieldBorder), 1));
            painter.drawRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5));
            return;
        }
        QPushButton::paintEvent(event);
        QPainter painter(this);
        paintColour(painter, rect().adjusted(scaledSize(6), scaledSize(5), -scaledSize(6), -scaledSize(5)));
    }

    // The colour, on a chequerboard where it is see-through.
    void paintColour(QPainter& painter, const QRect& place) const
    {
        if (m_colour.alpha() < 255) {
            const int square = scaledSize(6);
            painter.save();
            painter.setClipRect(place);
            for (int y = place.top(); y <= place.bottom(); y += square) {
                for (int x = place.left(); x <= place.right(); x += square) {
                    const bool light = ((x - place.left()) / square + (y - place.top()) / square) % 2 == 0;
                    painter.fillRect(QRect(x, y, square, square), light ? QColor(0xff, 0xff, 0xff) : QColor(0xc0, 0xc0, 0xc0));
                }
            }
            painter.restore();
        }
        painter.fillRect(place, m_colour);
    }

private:
    QColor m_colour;
};

} // namespace

ColourEditorWindow::ColourEditorWindow(bool startDark, QWidget* parent)
    : QWidget(parent)
    , m_dark(ColourTable::dark())
    , m_light(ColourTable::light())
    , m_isDark(startDark)
    , m_darkChoice(new QRadioButton(QStringLiteral("&Dark"), this))
    , m_lightChoice(new QRadioButton(QStringLiteral("&Light"), this))
    , m_groups(new QListWidget(this))
{
    setWindowTitle(QStringLiteral("Colours - UI Theme Editor"));
    auto* column = new QVBoxLayout(this);
    auto* top = new QHBoxLayout;
    // Above the list of groups, the choice of UI theme; the buttons start where the section starts.
    auto* themeChoice = new QWidget(this);
    themeChoice->setFixedWidth(scaledSize(190));
    auto* themeRow = new QHBoxLayout(themeChoice);
    themeRow->setContentsMargins(0, 0, 0, 0);
    themeRow->addWidget(new QLabel(QStringLiteral("UI theme:"), themeChoice));
    auto* choices = new QButtonGroup(this);
    choices->addButton(m_darkChoice);
    choices->addButton(m_lightChoice);
    (startDark ? m_darkChoice : m_lightChoice)->setChecked(true);
    themeRow->addWidget(m_darkChoice);
    themeRow->addWidget(m_lightChoice);
    themeRow->addStretch();
    top->addWidget(themeChoice);
    // The file buttons, then those that bring a sample window back.
    QHBoxLayout* buttons = top;
    auto* load = new QPushButton(QStringLiteral("L&oad..."), this);
    auto* save = new QPushButton(QStringLiteral("&Save..."), this);
    buttons->addWidget(load);
    buttons->addWidget(save);
    // Each brings its sample window back: opened again when it was closed, to the front when it is open.
    m_mainWindowButton = new QPushButton(QStringLiteral("&Main window"), this);
    m_settingsWindowButton = new QPushButton(QStringLiteral("Se&ttings window"), this);
    buttons->addWidget(m_mainWindowButton);
    buttons->addWidget(m_settingsWindowButton);
    top->addStretch();
    // In the upper right corner, the cogwheel: the editor's own settings.
    m_editorSettingsButton = new CogwheelButton(this);
    m_editorSettingsButton->setObjectName(QStringLiteral("editorSettings"));
    m_editorSettingsButton->setToolTip(QStringLiteral("Settings"));
    top->addWidget(m_editorSettingsButton);
    connect(m_editorSettingsButton, &QToolButton::clicked, this, [this] { bringBack(m_editorSettings); });
    column->addLayout(top);
    // The row fits at the editor's first width: a button narrows to its text, never below it.
    for (QPushButton* button : {load, save, m_mainWindowButton, m_settingsWindowButton}) {
        button->setSizePolicy(QSizePolicy::Preferred, button->sizePolicy().verticalPolicy());
        button->setMinimumWidth(button->fontMetrics().horizontalAdvance(button->text().remove(QLatin1Char('&')))
                                + scaledSize(16));
    }
    auto* middle = new QHBoxLayout;
    m_groups->addItem(QStringLiteral("Base colours"));
    for (const RoleGroup& group : roleGroups())
        m_groups->addItem(group.name);
    m_groups->setFixedWidth(scaledSize(190));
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
    auto* hint = new QLabel(QStringLiteral("Click a colour to choose it. Every change shows at once in the sample windows."),
                            this);
    hint->setWordWrap(true);
    column->addWidget(hint);
    connect(m_groups, &QListWidget::currentRowChanged, this, &ColourEditorWindow::showGroup);
    connect(m_darkChoice, &QRadioButton::toggled, this, [this](bool dark) {
        m_isDark = dark;
        showGroup(m_groups->currentRow());
        changed();
    });
    connect(load, &QPushButton::clicked, this, &ColourEditorWindow::askLoad);
    connect(save, &QPushButton::clicked, this, &ColourEditorWindow::askSave);
    connect(m_mainWindowButton, &QPushButton::clicked, this, [this] { bringBack(m_mainWindow); });
    connect(m_settingsWindowButton, &QPushButton::clicked, this, [this] { bringBack(m_settingsWindow); });
    m_groups->setCurrentRow(baseGroup);
}

const ColourTable& ColourEditorWindow::colours() const
{
    return m_isDark ? m_dark : m_light;
}

ColourTable& ColourEditorWindow::edited()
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

QPushButton* ColourEditorWindow::mainWindowButton() const
{
    return m_mainWindowButton;
}

QPushButton* ColourEditorWindow::settingsWindowButton() const
{
    return m_settingsWindowButton;
}

bool ColourEditorWindow::hasUnsavedChanges() const
{
    return m_unsavedDark || m_unsavedLight;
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
}

QToolButton* ColourEditorWindow::editorSettingsButton() const
{
    return m_editorSettingsButton;
}

bool ColourEditorWindow::settleUnsavedChanges()
{
    // Changes not saved: saved first, left, or kept as they are (Cancel, or a Save that does not happen).
    for (const bool dark : {true, false}) {
        if (!(dark ? m_unsavedDark : m_unsavedLight))
            continue;
        // The UI theme the question is about is the one shown.
        (dark ? m_darkChoice : m_lightChoice)->setChecked(true);
        const CMessageBox::StandardButton answer = CMessageBox::discard(
            this, QStringLiteral("Colours - UI Theme Editor"), QStringLiteral("Save the changes to the UI theme?"));
        if (answer == CMessageBox::Ok && askSave())
            continue;
        if (answer == CMessageBox::Discard)
            continue;
        return false;
    }
    return true;
}

void ColourEditorWindow::closeEvent(QCloseEvent* event)
{
    // Changes not saved: the program stays open on Cancel, or a Save that does not happen.
    if (!settleUnsavedChanges()) {
        event->ignore();
        return;
    }
    // Closing the editor closes the program: the sample windows close with it, keeping their places.
    for (QWidget* window : {m_mainWindow.data(), m_settingsWindow.data()}) {
        if (window != nullptr)
            window->close();
    }
    event->accept();
}

void ColourEditorWindow::changedByHand()
{
    (m_isDark ? m_unsavedDark : m_unsavedLight) = true;
    changed();
}

QColor ColourEditorWindow::chooseColour(const QColor& old, const QString& title,
                                        const std::function<void(const QColor&)>& show)
{
    QColorDialog picker(old, this);
    picker.setWindowTitle(title);
    // Any colour may be partly see-through.
    picker.setOption(QColorDialog::ShowAlphaChannel);
    // Every colour the picker shows, shown at once in the editor and the sample windows.
    connect(&picker, &QColorDialog::currentColorChanged, this, [this, &show](const QColor& colour) {
        show(colour);
        changed();
    });
    if (picker.exec() == QDialog::Accepted)
        return picker.selectedColor();
    // Cancel, or the picker closed: the old colour back everywhere.
    show(old);
    changed();
    return {};
}

void ColourEditorWindow::changed()
{
    if (m_whenChanged)
        m_whenChanged(colours());
}

void ColourEditorWindow::showRoles(const QList<ColourRole>& roles)
{
    m_found = roles;
    m_foundBase.reset();
    // The groups that hold any of them are marked; the one that holds most opens.
    const QList<RoleGroup> groups = roleGroups();
    int best = -1;
    qsizetype bestCount = 0;
    for (int i = 0; i < groups.size(); ++i) {
        qsizetype count = 0;
        for (const ColourRole role : roles)
            count += groups.at(i).roles.contains(role) ? 1 : 0;
        QListWidgetItem* item = m_groups->item(i + 1);
        QFont font = item->font();
        font.setBold(count > 0);
        item->setFont(font);
        if (count > bestCount) {
            best = i;
            bestCount = count;
        }
    }
    if (best < 0)
        return;
    if (m_groups->currentRow() == best + 1)
        showGroup(best + 1);
    else
        m_groups->setCurrentRow(best + 1);
}

const QList<ColourRole>& ColourEditorWindow::shownRoles() const
{
    return m_found;
}

void ColourEditorWindow::showBase(BaseColour base)
{
    m_found.clear();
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
    m_roleLabels.clear();
    m_baseLabels.clear();
    while (QLayoutItem* item = m_rows->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    for (int column = 0; column < m_rows->columnCount(); ++column)
        m_rows->setColumnStretch(column, 0);
    if (group < 0)
        return;
    if (group == baseGroup) {
        // Group boxes, each dark to light.
        const QList<BaseGroup> groups = baseGroups();
        for (int i = 0; i < groups.size(); ++i) {
            auto* box = new QGroupBox(groups.at(i).name, m_page);
            auto* grid = new QGridLayout(box);
            for (int row = 0; row < groups.at(i).bases.size(); ++row)
                addBaseRow(grid, row, groups.at(i).bases.at(row));
            grid->setColumnStretch(3, 1);
            m_rows->addWidget(box, i, 0);
        }
        // Scrolled to the highlighted row, once the page has its rows.
        if (m_foundBase && m_baseLabels.contains(*m_foundBase)) {
            m_rows->activate();
            m_scroll->ensureWidgetVisible(m_baseLabels.value(*m_foundBase));
        }
    } else {
        const QList<ColourRole> roles = roleGroups().at(group - 1).roles;
        // A text and its background on one row, and a gradient's top and bottom, where the first of the two stands.
        QList<ColourRole> rows;
        for (const ColourRole role : roles) {
            ColourRole first = role;
            for (const ColourRole other : roles) {
                if (pairedBackground(other) == role || pairedRole(other) == role)
                    first = other;
            }
            if (!rows.contains(first))
                rows.append(first);
        }
        // The two patch columns, named once at the top.
        m_rows->addWidget(new QLabel(QStringLiteral("Foreground"), m_page), 0, 2, Qt::AlignHCenter);
        m_rows->addWidget(new QLabel(QStringLiteral("Background"), m_page), 0, 3, Qt::AlignHCenter);
        for (int i = 0; i < rows.size(); ++i)
            addRoleRow(i + 1, rows.at(i));
        m_rows->setColumnStretch(6, 1);
        // Scrolled to the first highlighted row, once the page has its rows.
        for (const ColourRole role : roles) {
            if (m_found.contains(role)) {
                m_rows->activate();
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
    auto* name = new RowName(bases.size() > 1 ? QStringLiteral("Gradient") : baseColourName(base), box);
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
            const auto show = [this, one, swatch, value](const QColor& colour) {
                edited().setBase(one, colour);
                swatch->setColour(colour);
                value->setText(chrono::uiThemeColourText(colour));
            };
            const QColor chosen = chooseColour(edited().base(one), baseColourName(one), show);
            if (!chosen.isValid())
                return;
            show(chosen);
            changedByHand();
        });
    }
    swatchRow->addStretch();
    valueRow->addStretch();
    grid->addWidget(swatches, row, 1);
    grid->addWidget(values, row, 2);
}

void ColourEditorWindow::addRoleRow(int row, ColourRole role)
{
    const std::optional<ColourRole> background = pairedBackground(role);
    const std::optional<ColourRole> bottom = pairedRole(role);
    // The roles of the row: a text and its background, a gradient's top and bottom, or one role.
    QList<ColourRole> rowRoles{role};
    if (background)
        rowRoles.append(*background);
    if (bottom)
        rowRoles.append(*bottom);
    // The name, and after it the roles' names in the code.
    QStringList codes;
    QStringList follows;
    for (const ColourRole one : rowRoles) {
        codes.append(roleCodeName(one));
        if (!follows.contains(baseColourName(chrono::baseOf(one))))
            follows.append(baseColourName(chrono::baseOf(one)));
    }
    // A row's fill and border stand on one row as "Selected" or "Hover"; any other pair is a gradient.
    const bool selected = role == ColourRole::SelectedFill || role == ColourRole::HoverFill;
    const QString title = background ? pairName(role) : bottom && !selected ? QStringLiteral("Gradient") : roleName(role);
    auto* name = new RowName(QStringLiteral("%1 (%2)").arg(title, codes.join(QStringLiteral(", "))), m_page);
    bool found = false;
    for (const ColourRole one : rowRoles) {
        m_roleLabels.insert(one, name);
        found = found || m_found.contains(one);
    }
    // Ticked: the row has its own colours. Not ticked: it follows its base colours.
    auto* own = new QCheckBox(m_page);
    own->setObjectName(QStringLiteral("ownColours"));
    for (const ColourRole one : rowRoles)
        own->setChecked(own->isChecked() || edited().ownColour(one).isValid());
    m_rows->addWidget(own, row, 0);
    m_rows->addWidget(name, row, 1);
    // A text, its preview in its own colour on the background it sits on.
    const std::optional<ColourRole> sitsOn = backgroundOfText(role);
    TextPreview* preview = nullptr;
    if (sitsOn) {
        preview = new TextPreview(m_page);
        m_rows->addWidget(preview, row, 4);
    }
    auto* caption = new QLabel(QStringLiteral("follows ") + follows.join(QStringLiteral(", ")), m_page);
    caption->setObjectName(QStringLiteral("follows"));
    m_rows->addWidget(caption, row, 5);
    // One colour patch per colour, each in its column; a gradient's two side by side, top first.
    QList<std::pair<ColourRole, Swatch*>> patches;
    QWidget* gradient = nullptr;
    if (bottom) {
        gradient = new QWidget(m_page);
        auto* pair = new QHBoxLayout(gradient);
        pair->setContentsMargins(0, 0, 0, 0);
        for (const ColourRole one : {role, *bottom}) {
            auto* swatch = new Swatch(gradient);
            if (selected)
                swatch->setToolTip(one == role ? QStringLiteral("Fill colour") : QStringLiteral("Border colour"));
            else
                swatch->setToolTip(one == role ? QStringLiteral("Top colour") : QStringLiteral("Bottom colour"));
            pair->addWidget(swatch);
            patches.append({one, swatch});
        }
        m_rows->addWidget(gradient, row, 3, Qt::AlignHCenter);
    } else {
        QList<std::pair<ColourRole, bool>> columns;
        if (background)
            columns = {{role, true}, {*background, false}};
        else
            columns = {{role, isForeground(role)}};
        for (const auto& [one, foreground] : columns) {
            auto* swatch = new Swatch(m_page);
            swatch->setToolTip(foreground ? QStringLiteral("Foreground colour") : QStringLiteral("Background colour"));
            m_rows->addWidget(swatch, row, foreground ? 2 : 3, Qt::AlignHCenter);
            patches.append({one, swatch});
        }
    }
    // What the row shows: its colours, greyed and with its base colours named when it follows them.
    const auto refresh = [this, patches, preview, role, sitsOn, own, name, caption, found] {
        if (found)
            highlight(name, coloursOf(this), own->isChecked());
        for (const auto& [one, swatch] : patches) {
            swatch->setColour(edited().colour(one));
            swatch->setEnabled(own->isChecked());
        }
        if (preview != nullptr) {
            preview->setColours(edited().colour(role), edited().colour(*sitsOn));
            preview->setEnabled(own->isChecked());
        }
        name->setEnabled(own->isChecked());
        caption->setVisible(!own->isChecked());
    };
    refresh();
    connect(own, &QCheckBox::toggled, this, [this, rowRoles, refresh](bool ticked) {
        // Ticked, the row starts on what it shows; not ticked, its own colours are dropped.
        for (const ColourRole one : rowRoles)
            edited().setColour(one, ticked ? edited().colour(one) : QColor());
        refresh();
        changedByHand();
    });
    for (const auto& [one, swatch] : patches) {
        connect(swatch, &QPushButton::clicked, this, [this, one, refresh] {
            const auto show = [this, one, refresh](const QColor& colour) {
                edited().setColour(one, colour);
                refresh();
            };
            const QColor chosen = chooseColour(edited().colour(one), roleName(one), show);
            if (!chosen.isValid())
                return;
            show(chosen);
            changedByHand();
        });
    }
}

bool ColourEditorWindow::load(const QString& path, QString* problem)
{
    const std::optional<ColourTable> loaded = chrono::loadUiTheme(path, problem);
    if (!loaded)
        return false;
    (loaded->isDark() ? m_dark : m_light) = *loaded;
    // As it is in the file: nothing to save.
    (loaded->isDark() ? m_unsavedDark : m_unsavedLight) = false;
    const bool switches = loaded->isDark() != m_isDark;
    (loaded->isDark() ? m_darkChoice : m_lightChoice)->setChecked(true);
    if (!switches) {
        showGroup(m_groups->currentRow());
        changed();
    }
    return true;
}

bool ColourEditorWindow::save(const QString& path, QString* problem) const
{
    return chrono::saveUiTheme(path, colours(), QStringLiteral("Chrono UI Theme Editor"),
                               QStringLiteral(UI_THEME_EDITOR_VERSION), problem);
}

void ColourEditorWindow::askLoad()
{
    const QString path = QFileDialog::getOpenFileName(this, QStringLiteral("Load a UI theme"), QDir::homePath(),
                                                      QStringLiteral("UI theme files (*.ini);;All files (*)"));
    if (path.isEmpty())
        return;
    QString problem;
    if (!load(path, &problem))
        CMessageBox::warning(this, QStringLiteral("Load a UI theme"), problem);
}

bool ColourEditorWindow::askSave()
{
    const QString first = QDir::home().filePath(m_isDark ? QStringLiteral("my-dark-ui-theme.ini")
                                                         : QStringLiteral("my-light-ui-theme.ini"));
    const QString path = QFileDialog::getSaveFileName(this, QStringLiteral("Save the UI theme"), first,
                                                      QStringLiteral("UI theme files (*.ini);;All files (*)"));
    if (path.isEmpty())
        return false;
    QString problem;
    if (!save(path, &problem)) {
        CMessageBox::warning(this, QStringLiteral("Save the UI theme"), problem);
        return false;
    }
    (m_isDark ? m_unsavedDark : m_unsavedLight) = false;
    return true;
}
