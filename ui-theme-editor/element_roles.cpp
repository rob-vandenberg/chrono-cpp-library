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


#include "element_roles.h"

#include "sample_tree.h"

#include "chrono/icon_button/c_icon_button.h"
#include "chrono/dialog/c_dialog_box.h"
#include "chrono/preview_panel/c_preview_panel.h"
#include "chrono/sections_window/c_section_divider.h"

#include <QAbstractButton>
#include <QAction>
#include <QAbstractItemView>
#include <QAbstractSlider>
#include <QAbstractScrollArea>
#include <QAbstractSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QProgressBar>
#include <QRadioButton>
#include <QScrollBar>
#include <QSplitterHandle>
#include <QStatusBar>
#include <QStyle>
#include <QStyleOptionGroupBox>
#include <QTabBar>
#include <QTableView>
#include <QToolBar>
#include <QToolButton>
#include <QTreeView>
#include <QVariant>

#include <algorithm>

// --- Version ------------------------------------------------------------
// element_roles.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v7.0.85: The window is called Preferences (D-079)
// v5.1.75: The sample message boxes are a CDialogBox (D-070)
// v5.0.73: The divider in the sidebar of the sample Settings window (D-069)
// v4.0.67: An element can show a base colour beside its roles (D-059)
// v4.0.62: A click on an Icon button shows its nine colours (D-054)
// v4.0.61: A click on the menu bar, a menu or an opened dropdown list shows all their colours (D-053)
// v3.1.49: Group title; the disabled colours of buttons; both colours of a pressed button (D-041, D-042)
// v3.1.48: Menus, the main menu and opened dropdown lists with their text colours; disabled items their own (D-037)
// v3.1.47: A slider lists its own handle border and larger tick mark; a disabled one its disabled colours (D-036)
// v3.1.46: A tick box and a radio button list every state, the one after the click framed (D-035)
// v3.1.45: No row borders; a header lists Header text; an element that names its colours can name those to frame (D-034)
// v3.1.44: The text of fields and the text of lists are separate roles, FieldText and ListText (D-033)
// v3.1.42: A click on a table row is named "Table row" (D-031)
// v3.1.40: The fixed sample tree: its blue row frames Selection; the empty part frames the list background (D-029)
// v3.1.39: A row, a tab and a menu bar item show all their colours; the state after the click is framed (D-028)
// v3.1.38: A disabled button or dropdown gives the disabled border (D-026)
// v3.1.37: A click on a busy progress bar's frame finds the frame
// v3.1.36: The name of the clicked element; a progress bar gives all its colours, its part clicked framed
// v3.1.35: Lists to List row background, the sidebar to Sidebar background, inside a settings group to Group
//          background; the menu bar by its state; the progress bar by the part clicked; the scroll corner
// v3.1.32: A tab points to Tab or Selected tab, a toolbar to Toolbar background; a grey row also to Hover
// v3.1.31: A selected row that is not the focused row points to Selected
// v3.1.28: The base colour of a message box's icon
// v3.1.27: A sunken or raised frame shows the frame colours
// v3.1.26: No edge roles: a framed element shows only its other roles; a round button shows its circle colours
// v3.1.23: A click on the selected row of a list shows only its selection colours
// v3.1.14: Initial release: the colours an element of the sample windows uses, for click to find

using chrono::ColourRole;

namespace {

constexpr const char* rolesName = "chronoColourRoles";
constexpr const char* elementName = "chronoElementName";
constexpr const char* partName = "chronoColourPart";
constexpr const char* baseName = "chronoBaseColour";

using Roles = QList<ColourRole>;

const Roles frameRoles{ColourRole::FrameLight, ColourRole::FrameDark};
const Roles buttonRoles{ColourRole::ButtonTop,    ColourRole::ButtonBottom, ColourRole::ButtonPressed,
                        ColourRole::ButtonPressedBottom, ColourRole::ButtonBorder, ColourRole::ButtonText,
                        ColourRole::FocusRing};
const Roles fieldRoles{ColourRole::FieldBackground,     ColourRole::FieldText,     ColourRole::TextPlaceholder,
                       ColourRole::FieldBorder,         ColourRole::FocusRing,     ColourRole::SelectionBackground,
                       ColourRole::SelectionText};

// The menu bar, the menus and the opened dropdown lists: a click on any of them shows this one list (D-053).
const Roles menuColours{ColourRole::MenuBarText,         ColourRole::MenuBarBackground, ColourRole::MenuBarTextDisabled,
                        ColourRole::MenuText,            ColourRole::MenuBackground,    ColourRole::MenuTextDisabled,
                        ColourRole::SelectionBackground, ColourRole::SelectionText,     ColourRole::HoverFill,
                        ColourRole::WindowSeparator,     ColourRole::Icon};

const Roles iconButtonRoles{ColourRole::IconButtonIcon,       ColourRole::IconButtonBackground,       ColourRole::IconButtonBorder,
                            ColourRole::IconButtonActiveIcon, ColourRole::IconButtonActiveBackground, ColourRole::IconButtonActiveBorder,
                            ColourRole::IconButtonHoverIcon,  ColourRole::IconButtonHoverBackground,  ColourRole::IconButtonHoverBorder};

// Every state of a radio button and of a tick box.
const Roles radioRoles{ColourRole::RadioOffBackground, ColourRole::RadioOffBorder, ColourRole::RadioOnMark,
                       ColourRole::RadioOnBackground, ColourRole::RadioOnBorder, ColourRole::RadioOffDisabledBackground,
                       ColourRole::RadioOffDisabledBorder, ColourRole::RadioOnDisabledMark, ColourRole::RadioOnDisabledBackground,
                       ColourRole::RadioOnDisabledBorder};
const Roles tickRoles{ColourRole::TickOffBackground, ColourRole::TickOffBorder, ColourRole::TickOnMark,
                       ColourRole::TickOnBackground, ColourRole::TickOnBorder, ColourRole::TickOffDisabledBackground,
                       ColourRole::TickOffDisabledBorder, ColourRole::TickOnDisabledMark, ColourRole::TickOnDisabledBackground,
                       ColourRole::TickOnDisabledBorder};

// The colours of a radio button or a tick box in one state; a partly ticked box is on.
Roles indicatorState(bool radio, bool on, bool enabled)
{
    using enum ColourRole;
    if (radio && enabled)
        return on ? Roles{RadioOnMark, RadioOnBackground, RadioOnBorder} : Roles{RadioOffBackground, RadioOffBorder};
    if (radio)
        return on ? Roles{RadioOnDisabledMark, RadioOnDisabledBackground, RadioOnDisabledBorder}
                  : Roles{RadioOffDisabledBackground, RadioOffDisabledBorder};
    if (enabled)
        return on ? Roles{TickOnMark, TickOnBackground, TickOnBorder} : Roles{TickOffBackground, TickOffBorder};
    return on ? Roles{TickOnDisabledMark, TickOnDisabledBackground, TickOnDisabledBorder}
              : Roles{TickOffDisabledBackground, TickOffDisabledBorder};
}

// The colours of a tick box or a radio button after a click on it (D-028); a disabled one stays as it is.
Roles indicatorAfterClick(const QAbstractButton* button)
{
    const auto* tick = qobject_cast<const QCheckBox*>(button);
    if (!button->isEnabled())
        return indicatorState(tick == nullptr, tick != nullptr ? tick->checkState() != Qt::Unchecked : button->isChecked(), false);
    if (tick == nullptr)
        return indicatorState(true, true, true);
    // Partly ticked goes on to ticked, ticked to not ticked; a box of three states goes from not ticked to partly.
    const bool on = tick->isTristate() ? tick->checkState() != Qt::Checked : !tick->isChecked();
    return indicatorState(false, on, true);
}

// Whether `place` in the viewport of a list is on the tick box of the row `index`.
bool onRowTickBox(const QAbstractItemView* view, const QModelIndex& index, const QPoint& place)
{
    QStyleOptionViewItem option;
    option.initFrom(view);
    option.widget = view;
    option.rect = view->visualRect(index);
    option.index = index;
    option.features = QStyleOptionViewItem::HasCheckIndicator | QStyleOptionViewItem::HasDisplay;
    option.text = index.data().toString();
    return view->style()->subElementRect(QStyle::SE_ItemViewItemCheckIndicator, &option, view).contains(place);
}

void add(Roles& roles, const Roles& more)
{
    for (const ColourRole role : more) {
        if (!roles.contains(role))
            roles.append(role);
    }
}

// The roles of a row of a list, a table or a tree at `place` in its viewport: every colour a row can have, and in
// `part` those of the state the row has after the click (D-028). The finder runs as the mouse goes down, before the
// click selects the row or gives the view the focus, so nothing here depends on the selection or focus of before.
Roles itemViewRoles(const QAbstractItemView* view, const QPoint& place, QString* name, Roles* part)
{
    const QModelIndex index = view->indexAt(place);
    // The opened list of a dropdown has the colours of menus (D-037); a click on a row chooses it.
    if (view->window()->inherits("QComboBoxPrivateContainer")) {
        *name = QStringLiteral("Dropdown list row");
        if (index.isValid() && (index.flags() & Qt::ItemIsEnabled) == 0) {
            *name = QStringLiteral("Disabled dropdown list row");
            *part = {ColourRole::MenuTextDisabled};
            return menuColours;
        }
        *part = index.isValid() ? Roles{ColourRole::SelectionBackground, ColourRole::SelectionText} : Roles{ColourRole::MenuBackground};
        return menuColours;
    }
    const bool sidebar = view->objectName() == QLatin1String("sections");
    if (CSectionDivider::isOn(index)) {
        *name = QStringLiteral("Sidebar divider");
        *part = {ColourRole::WindowSeparator};
        return {ColourRole::WindowSeparator, ColourRole::SidebarBackground};
    }
    // The sidebar of a window of sections has a background of its own; every other list its rows' background.
    const ColourRole background = sidebar ? ColourRole::SidebarBackground : ColourRole::ListRowBackground;
    Roles roles{background, ColourRole::ListText, ColourRole::ListBorder};
    // A table row is named as such (D-031).
    *name = sidebar                                          ? QStringLiteral("Sidebar")
            : qobject_cast<const QTableView*>(view) != nullptr ? QStringLiteral("Table row")
                                                             : QStringLiteral("List row");
    if (!index.isValid()) {
        if (view->alternatingRowColors())
            add(roles, {ColourRole::FieldAlternateRow});
        // The empty part below the rows: the list's background.
        *part = {background};
        return roles;
    }
    // The rows of the sample tree: a group row, and a device that does not answer in grey.
    const bool group = qobject_cast<const QTreeView*>(view) != nullptr && !index.parent().isValid()
                       && view->model()->hasChildren(index);
    if (group) {
        add(roles, {ColourRole::GroupRowBackground});
        *name = QStringLiteral("Group row");
    }
    if (index.data(SampleRowsDelegate::greyRole).toBool())
        add(roles, {ColourRole::TextSecondary});
    if (view->alternatingRowColors())
        add(roles, {ColourRole::FieldAlternateRow});
    // Every state of a row: under the mouse, selected without the focus (grey), selected with the focus (blue).
    add(roles, {ColourRole::HoverFill, ColourRole::SelectedFill, ColourRole::SelectionBackground, ColourRole::SelectionText});
    const bool tickable = (index.flags() & Qt::ItemIsUserCheckable) != 0 && index.data(Qt::CheckStateRole).isValid();
    if (tickable)
        add(roles, tickRoles);
    // After the click the row is the current row and selected: by the click, or, in a view a click does not select
    // in, as it was. A selected current row is blue when the view has the focus after the click, else grey.
    const bool selected = view->selectionMode() == QAbstractItemView::NoSelection
                              ? view->selectionModel() != nullptr && view->selectionModel()->isSelected(index)
                              : (index.flags() & Qt::ItemIsSelectable) != 0;
    // The fixed tree of the sample main window has one blue row, whatever has the focus (D-029).
    const auto* sample = dynamic_cast<const SampleTree*>(view);
    const bool focused = sample != nullptr && sample->isFixed()
                             ? index.row() == sample->blueRow().row() && index.parent() == sample->blueRow().parent()
                             : view->hasFocus() || (view->focusPolicy() & Qt::ClickFocus) != 0;
    if (selected && focused)
        *part = {ColourRole::SelectionBackground, ColourRole::SelectionText};
    else if (selected)
        *part = {ColourRole::SelectedFill, ColourRole::ListText};
    else
        *part = {group ? ColourRole::GroupRowBackground : background, ColourRole::ListText};
    // A click on the row's tick box flips it; partly ticked becomes ticked.
    if (tickable && onRowTickBox(view, index, place)) {
        const bool enabled = view->isEnabled() && (index.flags() & Qt::ItemIsEnabled) != 0;
        const auto now = static_cast<Qt::CheckState>(index.data(Qt::CheckStateRole).toInt());
        add(*part, indicatorState(false, enabled ? now != Qt::Checked : now != Qt::Unchecked, enabled));
    }
    return roles;
}

// The role of the part of a progress bar at `place`: its frame, the done part or the empty part. A click on its text
// counts as the part under it.
ColourRole progressBarRole(const QProgressBar* bar, const QPoint& place)
{
    const QRect inside = bar->rect().adjusted(1, 1, -1, -1);
    if (!inside.contains(place))
        return ColourRole::FieldBorder;
    // A busy bar is full.
    if (bar->maximum() <= bar->minimum())
        return ColourRole::SelectionBackground;
    const qreal share = std::clamp(qreal(qint64(bar->value()) - bar->minimum()) / (qint64(bar->maximum()) - bar->minimum()),
                                   qreal(0), qreal(1));
    if (bar->orientation() == Qt::Vertical) {
        const int high = qRound(inside.height() * share);
        const bool done = bar->invertedAppearance() ? place.y() < inside.top() + high : place.y() > inside.bottom() - high;
        return done ? ColourRole::SelectionBackground : ColourRole::FieldBackground;
    }
    const int wide = qRound(inside.width() * share);
    const bool fromRight = (bar->layoutDirection() == Qt::RightToLeft) != bar->invertedAppearance();
    const bool done = fromRight ? place.x() > inside.right() - wide : place.x() < inside.left() + wide;
    return done ? ColourRole::SelectionBackground : ColourRole::FieldBackground;
}

// The roles of the menu bar at `place`; in `part` its own background, or the state of the item after the click: open
// when it has a menu (D-028). A disabled item stays as it is.
Roles menuBarRoles(const QMenuBar* bar, const QPoint& place, QString* name, Roles* part)
{
    QAction* action = bar->actionAt(place);
    *name = QStringLiteral("Main menu");
    if (action == nullptr) {
        *part = {ColourRole::MenuBarBackground, ColourRole::WindowSeparator};
        return menuColours;
    }
    if (!action->isEnabled()) {
        *name = QStringLiteral("Disabled main menu item");
        *part = {ColourRole::MenuBarTextDisabled};
        return menuColours;
    }
    *name = QStringLiteral("Main menu item");
    if (action->menu() != nullptr)
        *part = {ColourRole::SelectionBackground, ColourRole::SelectionText};
    else
        *part = {ColourRole::HoverFill, ColourRole::MenuBarText};
    return menuColours;
}

// The roles of a menu at `place`; in `part` those the clicked item uses, of a disabled one only its own (D-037).
Roles menuRoles(const QMenu* menu, const QPoint& place, QString* name, Roles* part)
{
    const QAction* action = menu->actionAt(place);
    if (action != nullptr && !action->isSeparator() && !action->isEnabled()) {
        *name = QStringLiteral("Disabled menu item");
        *part = {ColourRole::MenuTextDisabled};
        return menuColours;
    }
    *name = QStringLiteral("Menu");
    *part = {ColourRole::MenuBackground, ColourRole::MenuText,        ColourRole::SelectionBackground,
             ColourRole::SelectionText,  ColourRole::WindowSeparator, ColourRole::Icon};
    return menuColours;
}

// Whether `place` is on the square where a scroll area's two scroll bars meet.
bool onScrollCorner(const QAbstractScrollArea* area, const QPoint& place)
{
    const QScrollBar* across = area->horizontalScrollBar();
    const QScrollBar* down = area->verticalScrollBar();
    if (across == nullptr || down == nullptr || !across->isVisible() || !down->isVisible())
        return false;
    // The bars stand in containers of their own: their places in the scroll area.
    const QRect acrossPlace(across->mapTo(area, QPoint(0, 0)), across->size());
    const QRect downPlace(down->mapTo(area, QPoint(0, 0)), down->size());
    return place.y() >= acrossPlace.top() && place.y() <= acrossPlace.bottom()
        && place.x() >= downPlace.left() && place.x() <= downPlace.right();
}

// A group box as its style is asked about its parts.
QStyleOptionGroupBox groupOption(const QGroupBox* box)
{
    QStyleOptionGroupBox option;
    option.initFrom(box);
    option.text = box->title();
    option.lineWidth = 1;
    option.subControls = QStyle::SC_GroupBoxFrame | QStyle::SC_GroupBoxLabel;
    if (box->isCheckable())
        option.subControls |= QStyle::SC_GroupBoxCheckBox;
    if (box->isFlat())
        option.features |= QStyleOptionFrame::Flat;
    return option;
}

// Whether `place` is inside a group box's frame, not on its title above it.
bool insideGroupFrame(const QGroupBox* box, const QPoint& place)
{
    const QStyleOptionGroupBox option = groupOption(box);
    return box->style()->subControlRect(QStyle::CC_GroupBox, &option, QStyle::SC_GroupBoxFrame, box).contains(place);
}

// A disabled button or dropdown: its disabled background, text and border in place of its own (D-026, D-042).
void useDisabledColours(Roles& roles)
{
    for (ColourRole& role : roles) {
        switch (role) {
        case ColourRole::ButtonTop: role = ColourRole::ButtonDisabledTop; break;
        case ColourRole::ButtonBottom: role = ColourRole::ButtonDisabledBottom; break;
        case ColourRole::ButtonText: role = ColourRole::ButtonTextDisabled; break;
        case ColourRole::ButtonBorder:
        case ColourRole::FieldBorder: role = ColourRole::DisabledBorder; break;
        default: break;
        }
    }
}

// Whether `place` is on the title of a group box.
bool onGroupTitle(const QGroupBox* box, const QPoint& place)
{
    QStyleOptionGroupBox option = groupOption(box);
    return !box->title().isEmpty()
        && box->style()->subControlRect(QStyle::CC_GroupBox, &option, QStyle::SC_GroupBoxLabel, box).contains(place);
}

// The element for its kind: its name and roles; no roles for a kind that is not known.
ClickedElement kindElement(const QWidget* widget, const QPoint& globalPlace)
{
    const bool disabled = !widget->isEnabled();
    Roles roles;
    Roles part;
    QString name;
    const auto* area = qobject_cast<const QAbstractScrollArea*>(widget);
    if (area != nullptr && onScrollCorner(area, widget->mapFromGlobal(globalPlace))) {
        roles = {ColourRole::ScrollbarGroove};
        name = QStringLiteral("Scroll bar corner");
    } else if (qobject_cast<const QSplitterHandle*>(widget) != nullptr) {
        roles = {ColourRole::SplitterBar, ColourRole::SplitterGrip};
        name = QStringLiteral("Splitter bar");
    } else if (qobject_cast<const CPreviewHandleBar*>(widget) != nullptr) {
        roles = {ColourRole::PreviewTab, ColourRole::PreviewTabArrow};
        name = QStringLiteral("Details panel tab");
    } else if (qobject_cast<const QScrollBar*>(widget) != nullptr) {
        roles = {ColourRole::ScrollbarGroove, ColourRole::ScrollbarHandle, ColourRole::ScrollbarHandleHover};
        name = QStringLiteral("Scroll bar");
    } else if (qobject_cast<const QHeaderView*>(widget) != nullptr) {
        roles = {ColourRole::HeaderText, ColourRole::HeaderTop, ColourRole::HeaderBottom, ColourRole::HeaderBorder};
        name = QStringLiteral("Header");
    } else if (qobject_cast<const QAbstractSlider*>(widget) != nullptr) {
        if (widget->isEnabled())
            roles = {ColourRole::SliderGroove,       ColourRole::SliderFill, ColourRole::SliderHandle,
                     ColourRole::SliderHandleBorder, ColourRole::SliderTick, ColourRole::SliderTickAlternate,
                     ColourRole::FocusRing};
        else
            roles = {ColourRole::SliderGrooveDisabled,       ColourRole::SliderFillDisabled,
                     ColourRole::SliderHandleDisabled,       ColourRole::SliderHandleBorderDisabled,
                     ColourRole::SliderTickDisabled,         ColourRole::SliderTickAlternateDisabled};
        name = QStringLiteral("Slider");
    } else if (qobject_cast<const QCheckBox*>(widget) != nullptr || qobject_cast<const QRadioButton*>(widget) != nullptr) {
        const bool tick = qobject_cast<const QCheckBox*>(widget) != nullptr;
        roles = tick ? tickRoles : radioRoles;
        add(roles, {ColourRole::Text, ColourRole::FocusRing});
        part = indicatorAfterClick(static_cast<const QAbstractButton*>(widget));
        name = tick ? QStringLiteral("Tick box") : QStringLiteral("Choice button");
    } else if (qobject_cast<const QAbstractSpinBox*>(widget) != nullptr) {
        roles = fieldRoles;
        add(roles, {ColourRole::Icon});
        name = QStringLiteral("Number box");
    } else if (const auto* box = qobject_cast<const QComboBox*>(widget)) {
        roles = box->isEditable() ? fieldRoles : buttonRoles;
        add(roles, {ColourRole::Icon, ColourRole::MenuBackground, ColourRole::MenuText});
        name = box->isEditable() ? QStringLiteral("Editable dropdown") : QStringLiteral("Dropdown");
    } else if (qobject_cast<const QLineEdit*>(widget) != nullptr) {
        // The field of a dropdown or a number box belongs to it.
        if (widget->parentWidget() != nullptr
            && (qobject_cast<const QComboBox*>(widget->parentWidget()) != nullptr
                || qobject_cast<const QAbstractSpinBox*>(widget->parentWidget()) != nullptr))
            return kindElement(widget->parentWidget(), globalPlace);
        roles = fieldRoles;
        name = QStringLiteral("Field");
    } else if (const auto* iconButton = qobject_cast<const CIconButton*>(widget)) {
        // The mouse is still on it after the click: hover, with the active border when the click switched it on (D-054).
        roles = iconButtonRoles;
        const bool isOn = iconButton->isCheckable() && !iconButton->isChecked();
        part = {ColourRole::IconButtonHoverIcon, ColourRole::IconButtonHoverBackground,
                isOn ? ColourRole::IconButtonActiveBorder : ColourRole::IconButtonHoverBorder};
        name = QStringLiteral("Icon button");
        if (iconButton->menu() != nullptr)
            add(roles, {ColourRole::MenuBackground, ColourRole::MenuText});
    } else if (const auto* button = qobject_cast<const QAbstractButton*>(widget)) {
        const auto* tool = qobject_cast<const QToolButton*>(widget);
        const bool flat = tool != nullptr && tool->autoRaise();
        roles = flat ? Roles{ColourRole::ButtonTop, ColourRole::ButtonBottom, ColourRole::ButtonBorder, ColourRole::ButtonText}
                     : buttonRoles;
        name = flat ? QStringLiteral("Toolbar button") : QStringLiteral("Button");
        if (!button->icon().isNull() || (tool != nullptr && tool->arrowType() != Qt::NoArrow))
            add(roles, {ColourRole::Icon});
        if (tool != nullptr && tool->menu() != nullptr)
            add(roles, {ColourRole::MenuBackground, ColourRole::MenuText});
    } else if (const auto* view = qobject_cast<const QAbstractItemView*>(widget)) {
        roles = itemViewRoles(view, view->viewport()->mapFromGlobal(globalPlace), &name, &part);
    } else if (const auto* tabs = qobject_cast<const QTabBar*>(widget)) {
        // A tab with both its states; a click selects it, so Selected tab is the state after the click (D-028).
        roles = {ColourRole::Tab, ColourRole::SelectedTab, ColourRole::Text, ColourRole::GroupBorder};
        name = QStringLiteral("Tab");
        if (tabs->tabAt(tabs->mapFromGlobal(globalPlace)) >= 0)
            part = {ColourRole::SelectedTab, ColourRole::Text};
    } else if (const auto* progress = qobject_cast<const QProgressBar*>(widget)) {
        // Every colour of the bar; the part under the click is the one framed (D-022).
        roles = {ColourRole::FieldBorder, ColourRole::FieldBackground, ColourRole::SelectionBackground,
                 ColourRole::SelectionText, ColourRole::Text};
        part = {progressBarRole(progress, progress->mapFromGlobal(globalPlace))};
        name = QStringLiteral("Progress bar");
    } else if (const auto* menu = qobject_cast<const QMenu*>(widget)) {
        roles = menuRoles(menu, menu->mapFromGlobal(globalPlace), &name, &part);
    } else if (const auto* menuBar = qobject_cast<const QMenuBar*>(widget)) {
        roles = menuBarRoles(menuBar, menuBar->mapFromGlobal(globalPlace), &name, &part);
    } else if (qobject_cast<const QToolBar*>(widget) != nullptr || qobject_cast<const QStatusBar*>(widget) != nullptr) {
        const bool toolbar = qobject_cast<const QToolBar*>(widget) != nullptr;
        roles = {toolbar ? ColourRole::ToolbarBackground : ColourRole::WindowBackground, ColourRole::WindowSeparator,
                 ColourRole::Text};
        name = toolbar ? QStringLiteral("Toolbar") : QStringLiteral("Status bar");
    } else if (widget->objectName() == QLatin1String("settingsGroupHeading")) {
        roles = {disabled ? ColourRole::TextDisabled : ColourRole::GroupTitle};
        name = QStringLiteral("Group title");
    } else if (const auto* label = qobject_cast<const QLabel*>(widget)) {
        const bool link = label->textFormat() == Qt::RichText || label->text().contains(QLatin1String("<a "));
        roles = {link ? ColourRole::TextLink : ColourRole::Text};
        name = link ? QStringLiteral("Link") : QStringLiteral("Text");
        if (label->frameShadow() != QFrame::Plain && label->frameShape() != QFrame::NoFrame) {
            add(roles, frameRoles);
            name = QStringLiteral("Framed text");
        }
    } else if (const auto* frame = qobject_cast<const QFrame*>(widget);
               frame != nullptr && frame->frameShape() != QFrame::NoFrame && frame->frameShadow() != QFrame::Plain) {
        roles = frameRoles;
        name = frame->frameShadow() == QFrame::Sunken ? QStringLiteral("Sunken frame") : QStringLiteral("Raised frame");
    } else if (widget->objectName() == QLatin1String("settingsGroupFrame")) {
        // Inside a settings group's frame: its own background; the heading above it stands on the window.
        roles = {ColourRole::GroupTitle, ColourRole::GroupBackground, ColourRole::GroupBorder};
        name = QStringLiteral("Settings group");
    } else if (const auto* group = qobject_cast<const QGroupBox*>(widget);
               group != nullptr && insideGroupFrame(group, group->mapFromGlobal(globalPlace))) {
        roles = {ColourRole::GroupTitle, ColourRole::GroupBackground, ColourRole::GroupBorder};
        name = QStringLiteral("Settings group");
    } else if (const auto* titled = qobject_cast<const QGroupBox*>(widget);
               titled != nullptr && onGroupTitle(titled, titled->mapFromGlobal(globalPlace))) {
        roles = {disabled ? ColourRole::TextDisabled : ColourRole::GroupTitle};
        name = QStringLiteral("Group title");
    } else if (widget->inherits("CSettingsSection")) {
        roles = {ColourRole::WindowBackground, ColourRole::GroupBorder, ColourRole::Text};
        name = QStringLiteral("Preferences page");
    } else if (widget->isWindow()) {
        roles = {ColourRole::WindowBackground, ColourRole::Text};
        name = QStringLiteral("Window");
    }
    if (disabled && !roles.isEmpty()) {
        // A disabled button or dropdown has colours of its own (D-026, D-042).
        if (name == QLatin1String("Button") || name == QLatin1String("Toolbar button") || name == QLatin1String("Dropdown")
            || name == QLatin1String("Editable dropdown"))
            useDisabledColours(roles);
        // A slider has no text; its parts have disabled colours of their own (D-036).
        if (qobject_cast<const QAbstractSlider*>(widget) == nullptr && !roles.contains(ColourRole::ButtonTextDisabled))
            add(roles, {ColourRole::TextDisabled});
        name = QStringLiteral("Disabled ") + name.left(1).toLower() + name.mid(1);
    }
    return {name, roles, part};
}

QVariantList valuesOf(const Roles& roles)
{
    QVariantList values;
    for (const ColourRole role : roles)
        values.append(static_cast<int>(role));
    return values;
}

} // namespace

void giveColourRoles(QWidget* element, const QList<ColourRole>& roles, const QString& name, const QList<ColourRole>& part)
{
    element->setProperty(elementName, name);
    element->setProperty(rolesName, valuesOf(roles));
    element->setProperty(partName, valuesOf(part));
}

void giveBaseColour(QWidget* element, chrono::BaseColour base)
{
    element->setProperty(baseName, static_cast<int>(base));
}

std::optional<chrono::BaseColour> messageColourOf(const QWidget* clicked)
{
    // The icon of the sample About window is the information icon.
    if (clicked != nullptr && clicked->objectName() == QLatin1String("sampleAboutIcon"))
        return chrono::BaseColour::Information;
    if (clicked == nullptr || clicked->objectName() != QLatin1String("qt_msgboxex_icon_label"))
        return std::nullopt;
    const auto* box = qobject_cast<const CDialogBox*>(clicked->parentWidget());
    if (box == nullptr)
        return std::nullopt;
    switch (box->type()) {
    case CDialogBox::Type::Information: return chrono::BaseColour::Information;
    case CDialogBox::Type::Confirmation: return chrono::BaseColour::Question;
    case CDialogBox::Type::Success: return chrono::BaseColour::Success;
    case CDialogBox::Type::Warning: return chrono::BaseColour::Warning;
    case CDialogBox::Type::Critical: return chrono::BaseColour::Critical;
    case CDialogBox::Type::Generic: break;
    }
    return std::nullopt;
}

ClickedElement elementAt(const QWidget* clicked, const QPoint& globalPlace)
{
    for (const QWidget* widget = clicked; widget != nullptr; widget = widget->parentWidget()) {
        // An element that paints itself names its colours; they are all it uses.
        const QVariantList own = widget->property(rolesName).toList();
        ClickedElement element;
        for (const QVariant& value : own)
            add(element.roles, {static_cast<ColourRole>(value.toInt())});
        if (!element.roles.isEmpty()) {
            element.name = widget->property(elementName).toString();
            for (const QVariant& value : widget->property(partName).toList())
                element.part.append(static_cast<ColourRole>(value.toInt()));
            if (const QVariant base = widget->property(baseName); base.isValid())
                element.base = static_cast<chrono::BaseColour>(base.toInt());
            if (!widget->isEnabled() && qobject_cast<const QAbstractButton*>(widget) != nullptr) {
                useDisabledColours(element.roles);
                if (!element.roles.contains(ColourRole::ButtonTextDisabled))
                    add(element.roles, {ColourRole::TextDisabled});
                element.name = QStringLiteral("Disabled ") + element.name.left(1).toLower() + element.name.mid(1);
            }
        }
        else
            element = kindElement(widget, globalPlace);
        if (!element.roles.isEmpty())
            return element;
        if (widget->isWindow())
            break;
    }
    return {};
}

QList<ColourRole> rolesOf(const QWidget* clicked, const QPoint& globalPlace)
{
    return elementAt(clicked, globalPlace).roles;
}
