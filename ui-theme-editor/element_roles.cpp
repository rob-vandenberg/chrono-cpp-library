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

#include "round_button.h"
#include "sample_tree.h"

#include "chrono/message_box/c_message_box.h"
#include "chrono/preview_panel/c_preview_panel.h"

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
#include <QToolBar>
#include <QToolButton>
#include <QTreeView>
#include <QVariant>

#include <algorithm>

// --- Version ------------------------------------------------------------
// element_roles.cpp 3.1.35

// --- Version history ----------------------------------------------------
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

using Roles = QList<ColourRole>;

const Roles frameRoles{ColourRole::FrameLight, ColourRole::FrameDark};
const Roles buttonRoles{ColourRole::ButtonTop,    ColourRole::ButtonBottom, ColourRole::ButtonPressed,
                        ColourRole::ButtonBorder, ColourRole::ButtonText,   ColourRole::FocusRing};
const Roles fieldRoles{ColourRole::FieldBackground,     ColourRole::TextInFields,  ColourRole::TextPlaceholder,
                       ColourRole::FieldBorder,         ColourRole::FocusRing,     ColourRole::SelectionBackground,
                       ColourRole::SelectionText};

void add(Roles& roles, const Roles& more)
{
    for (const ColourRole role : more) {
        if (!roles.contains(role))
            roles.append(role);
    }
}

// The roles of a row of a list, a table or a tree at `place` in its viewport.
Roles itemViewRoles(const QAbstractItemView* view, const QPoint& place)
{
    const QModelIndex index = view->indexAt(place);
    // The selected row: its selection colours, so the group "Selection and focus" opens.
    // A selected row that is not the focused row is grey: Selected.
    if (index.isValid() && view->selectionModel() != nullptr && view->selectionModel()->isSelected(index)) {
        if (view->hasFocus() && view->currentIndex().row() == index.row() && view->currentIndex().parent() == index.parent())
            return {ColourRole::SelectionBackground, ColourRole::SelectionText};
        // A click has the mouse on the row, so it shows in Hover; Selected is its colour when the mouse leaves.
        return {ColourRole::HoverFill, ColourRole::HoverBorder, ColourRole::SelectedFill, ColourRole::SelectedBorder,
                ColourRole::TextInFields};
    }
    // The sidebar of a window of sections has a background of its own; every other list its rows' background.
    Roles roles{view->objectName() == QLatin1String("sections") ? ColourRole::SidebarBackground : ColourRole::ListRowBackground,
                ColourRole::TextInFields, ColourRole::ListBorder};
    if (index.isValid() && (index.flags() & Qt::ItemIsUserCheckable) != 0)
        add(roles, {ColourRole::IndicatorBorder, ColourRole::IndicatorInside, ColourRole::IndicatorMark});
    // The rows of the sample tree: a group row, and a device that does not answer in grey.
    if (index.isValid() && qobject_cast<const QTreeView*>(view) != nullptr && !index.parent().isValid()
        && view->model()->hasChildren(index))
        add(roles, {ColourRole::GroupRowBackground});
    if (index.data(SampleRowsDelegate::greyRole).toBool())
        add(roles, {ColourRole::TextSecondary});
    if (view->alternatingRowColors())
        add(roles, {ColourRole::FieldAlternateRow});
    return roles;
}

// The one role of the part of a progress bar at `place`: the done part, or the frame and the empty part. A click on its
// text counts as the part under it.
ColourRole progressBarRole(const QProgressBar* bar, const QPoint& place)
{
    if (bar->maximum() <= bar->minimum())
        return ColourRole::FieldBackground;
    const qreal share = std::clamp(qreal(qint64(bar->value()) - bar->minimum()) / (qint64(bar->maximum()) - bar->minimum()),
                                   qreal(0), qreal(1));
    const QRect inside = bar->rect().adjusted(1, 1, -1, -1);
    if (!inside.contains(place))
        return ColourRole::FieldBackground;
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

// The roles of the menu bar at `place`: its own background, an item under the mouse, or the item whose menu is open.
Roles menuBarRoles(const QMenuBar* bar, const QPoint& place)
{
    QAction* action = bar->actionAt(place);
    if (action == nullptr)
        return {ColourRole::MenuBarBackground, ColourRole::WindowSeparator};
    if (action == bar->activeAction() && action->menu() != nullptr && action->menu()->isVisible())
        return {ColourRole::SelectionBackground, ColourRole::SelectionText};
    return {ColourRole::HoverFill, ColourRole::Text};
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

// Whether `place` is inside a group box's frame, not on its title above it.
bool insideGroupFrame(const QGroupBox* box, const QPoint& place)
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
    return box->style()->subControlRect(QStyle::CC_GroupBox, &option, QStyle::SC_GroupBoxFrame, box).contains(place);
}

// The roles of the widget for its kind; none for a kind that is not known.
Roles kindRoles(const QWidget* widget, const QPoint& globalPlace)
{
    const bool disabled = !widget->isEnabled();
    Roles roles;
    const auto* area = qobject_cast<const QAbstractScrollArea*>(widget);
    if (area != nullptr && onScrollCorner(area, widget->mapFromGlobal(globalPlace))) {
        roles = {ColourRole::ScrollbarGroove};
    } else if (qobject_cast<const QSplitterHandle*>(widget) != nullptr) {
        roles = {ColourRole::SplitterBar, ColourRole::SplitterGrip};
    } else if (qobject_cast<const CPreviewHandleBar*>(widget) != nullptr) {
        roles = {ColourRole::PreviewTab, ColourRole::PreviewTabArrow};
    } else if (qobject_cast<const QScrollBar*>(widget) != nullptr) {
        roles = {ColourRole::ScrollbarGroove, ColourRole::ScrollbarHandle, ColourRole::ScrollbarHandleHover};
    } else if (qobject_cast<const QHeaderView*>(widget) != nullptr) {
        roles = {ColourRole::HeaderTop, ColourRole::HeaderBottom, ColourRole::HeaderBorder, ColourRole::ButtonText};
    } else if (qobject_cast<const QAbstractSlider*>(widget) != nullptr) {
        roles = {ColourRole::SliderGroove, ColourRole::SliderFill,   ColourRole::SliderHandle,
                 ColourRole::SliderTick,   ColourRole::ButtonBorder, ColourRole::FocusRing};
    } else if (qobject_cast<const QCheckBox*>(widget) != nullptr || qobject_cast<const QRadioButton*>(widget) != nullptr) {
        roles = {ColourRole::IndicatorBorder, ColourRole::IndicatorInside, ColourRole::IndicatorMark, ColourRole::Text,
                 ColourRole::FocusRing};
    } else if (qobject_cast<const QAbstractSpinBox*>(widget) != nullptr) {
        roles = fieldRoles;
        add(roles, {ColourRole::Icon});
    } else if (const auto* box = qobject_cast<const QComboBox*>(widget)) {
        roles = box->isEditable() ? fieldRoles : buttonRoles;
        add(roles, {ColourRole::Icon, ColourRole::MenuBackground});
    } else if (qobject_cast<const QLineEdit*>(widget) != nullptr) {
        // The field of a dropdown or a number box belongs to it.
        if (widget->parentWidget() != nullptr
            && (qobject_cast<const QComboBox*>(widget->parentWidget()) != nullptr
                || qobject_cast<const QAbstractSpinBox*>(widget->parentWidget()) != nullptr))
            return kindRoles(widget->parentWidget(), globalPlace);
        roles = fieldRoles;
    } else if (const auto* button = qobject_cast<const QAbstractButton*>(widget)) {
        const auto* tool = qobject_cast<const QToolButton*>(widget);
        roles = dynamic_cast<const RoundButton*>(widget) != nullptr
                    ? Roles{ColourRole::CircleBackground, ColourRole::CircleBorder}
                : tool != nullptr && tool->autoRaise() ? Roles{ColourRole::ButtonTop, ColourRole::ButtonBottom,
                                                             ColourRole::ButtonBorder, ColourRole::ButtonText}
                                                     : buttonRoles;
        if (!button->icon().isNull() || (tool != nullptr && tool->arrowType() != Qt::NoArrow))
            add(roles, {ColourRole::Icon});
        if (tool != nullptr && tool->menu() != nullptr)
            add(roles, {ColourRole::MenuBackground});
    } else if (const auto* view = qobject_cast<const QAbstractItemView*>(widget)) {
        roles = itemViewRoles(view, view->viewport()->mapFromGlobal(globalPlace));
    } else if (const auto* tabs = qobject_cast<const QTabBar*>(widget)) {
        // The tab under the mouse: the selected tab or another one.
        const int tab = tabs->tabAt(tabs->mapFromGlobal(globalPlace));
        roles = {tab >= 0 && tab == tabs->currentIndex() ? ColourRole::SelectedTab : ColourRole::Tab, ColourRole::Text,
                 ColourRole::GroupBorder};
    } else if (const auto* progress = qobject_cast<const QProgressBar*>(widget)) {
        // One role alone: the part under the click (D-022).
        roles = {progressBarRole(progress, progress->mapFromGlobal(globalPlace))};
    } else if (qobject_cast<const QMenu*>(widget) != nullptr) {
        roles = {ColourRole::MenuBackground,      ColourRole::Text,          ColourRole::SelectionBackground,
                 ColourRole::SelectionText,       ColourRole::WindowSeparator, ColourRole::Icon};
    } else if (const auto* menuBar = qobject_cast<const QMenuBar*>(widget)) {
        roles = menuBarRoles(menuBar, menuBar->mapFromGlobal(globalPlace));
    } else if (qobject_cast<const QToolBar*>(widget) != nullptr || qobject_cast<const QStatusBar*>(widget) != nullptr) {
        roles = {qobject_cast<const QToolBar*>(widget) != nullptr ? ColourRole::ToolbarBackground : ColourRole::WindowBackground,
                 ColourRole::WindowSeparator, ColourRole::Text};
    } else if (const auto* label = qobject_cast<const QLabel*>(widget)) {
        roles = {label->textFormat() == Qt::RichText || label->text().contains(QLatin1String("<a ")) ? ColourRole::TextLink
                                                                                                    : ColourRole::Text};
        if (label->frameShadow() != QFrame::Plain && label->frameShape() != QFrame::NoFrame)
            add(roles, frameRoles);
    } else if (const auto* frame = qobject_cast<const QFrame*>(widget);
               frame != nullptr && frame->frameShape() != QFrame::NoFrame && frame->frameShadow() != QFrame::Plain) {
        roles = frameRoles;
    } else if (widget->objectName() == QLatin1String("settingsGroupFrame")) {
        // Inside a settings group's frame: its own background; the heading above it stands on the window.
        roles = {ColourRole::GroupBackground, ColourRole::GroupBorder, ColourRole::Text};
    } else if (const auto* group = qobject_cast<const QGroupBox*>(widget);
               group != nullptr && insideGroupFrame(group, group->mapFromGlobal(globalPlace))) {
        roles = {ColourRole::GroupBackground, ColourRole::GroupBorder, ColourRole::Text};
    } else if (widget->inherits("CSettingsSection")) {
        roles = {ColourRole::WindowBackground, ColourRole::GroupBorder, ColourRole::Text};
    } else if (widget->isWindow()) {
        roles = {ColourRole::WindowBackground, ColourRole::Text};
    }
    if (disabled && !roles.isEmpty())
        add(roles, {ColourRole::TextDisabled});
    return roles;
}

} // namespace

void giveColourRoles(QWidget* element, const QList<ColourRole>& roles)
{
    QVariantList values;
    for (const ColourRole role : roles)
        values.append(static_cast<int>(role));
    element->setProperty(rolesName, values);
}

std::optional<chrono::BaseColour> messageColourOf(const QWidget* clicked)
{
    if (clicked == nullptr || clicked->objectName() != QLatin1String("qt_msgboxex_icon_label"))
        return std::nullopt;
    const auto* box = qobject_cast<const CMessageBox*>(clicked->parentWidget());
    if (box == nullptr)
        return std::nullopt;
    switch (box->icon()) {
    case CMessageBox::Information: return chrono::BaseColour::Information;
    case CMessageBox::Question: return chrono::BaseColour::Question;
    case CMessageBox::Warning: return chrono::BaseColour::Warning;
    case CMessageBox::Critical: return chrono::BaseColour::Critical;
    case CMessageBox::NoIcon: break;
    }
    return std::nullopt;
}

QList<ColourRole> rolesOf(const QWidget* clicked, const QPoint& globalPlace)
{
    for (const QWidget* widget = clicked; widget != nullptr; widget = widget->parentWidget()) {
        // An element that paints itself names its colours; they are all it uses.
        const QVariantList own = widget->property(rolesName).toList();
        Roles roles;
        for (const QVariant& value : own)
            add(roles, {static_cast<ColourRole>(value.toInt())});
        if (roles.isEmpty())
            roles = kindRoles(widget, globalPlace);
        if (!roles.isEmpty())
            return roles;
        if (widget->isWindow())
            break;
    }
    return {};
}
