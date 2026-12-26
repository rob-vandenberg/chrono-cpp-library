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


#include "chrono/look/scaled_style.h"
#include <QAbstractItemView>
#include "chrono/look/indented_menu_style.h"
#include "chrono/look/toolbar_icon.h"

#include "chrono/look/busy_progress.h"
#include "chrono/look/exact_font.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/theme_painter.h"
#include "chrono/look/underlined_letters.h"
#include "chrono/sections_window/pages/c_key_question.h"

#include <QCoreApplication>
#include <QEvent>
#include <QMenu>
#include <QApplication>
#include <QComboBox>
#include <QCursor>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHash>
#include <QKeySequence>
#include <QListView>
#include <QTreeView>
#include <QPainter>
#include <QProgressBar>
#include <QStyleHints>
#include <QStyleOption>
#include <QToolBar>
#include <QtMath>
#include <QToolButton>
#include <QTransform>
#include <QWidget>

#include <array>
#include <cmath>

// --- Version ------------------------------------------------------------
// scaled_style.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v7.1.102: Two kinds of high contrast and Custom (D-084)
// v7.0.85: The window is called Preferences (D-079)
// v4.0.70: An editable dropdown is painted from the colour table (D-063)
// v4.0.63: The standard icons follow the background they stand on, in the colours of their own window (D-055)
// v3.1.49: The text of disabled buttons and dropdowns, and the title of a group box, in their own colours (D-041, D-042)
// v3.1.45: Header labels and arrows in Header text; a grey selected row without a border (D-034)
// v3.1.40: A view with the property chronoShowsFocus shows its current row as the focused row
// v3.1.37: A busy progress bar's block moves
// v3.1.35: Table grid lines in the header border colour; the hovered menu item flat in the selection colours
// v3.1.34: Row mode: a tree shows its focus on the whole row (allColumnsShowFocus), so Qt repaints the whole old and
//          new row at once; Qt gives the selected and under-the-mouse state per row itself, so only the focused row
//          is found here; no focus frame over the row
// v3.1.33: Row mode: every cell and the indent of a row in the one state of the row; cell mode: each cell its own,
//          the focused cell flat blue without Qt's focus box
// v3.1.32: A disabled icon is its shape in the disabled text colour; a row is a row: no focus box on one
//          column where the whole row is the target; a list's rows learn when the mouse is on them
// v3.1.31: A selected row that is not the focused row is drawn grey by the theme painter
// v3.0.12: Each style holds its own colour table and paints with it
// v2.2.11: List rows divide the room their window states (heightAtFullSize, listRoomAtFullSizeProperty)
// v2.2.10: List and tree rows are their height at 100% scaled; list rows end at their exact place, rounded down
// v1.0.0: Moved into the Chrono C++ library
// v0.2.120: A menu names a key of the number pad as everywhere else
// v0.2.112: The underlined letters show only while Alt is held
// v0.1.56: A menu can scroll instead of breaking into columns
// v0.1.45: The frame of a group box stays whole at every scale
// v0.0.37: setStyleHintAnswer and setTabColour
// v0.0.9: CHANGED FROM THE SHARED COPY: the room around a menu bar item and a menu row is measured at 100% and
//         scaled once, like every other control (CT_MenuBarItem and CT_MenuItem left isMeasuredDirectly); a menu
//         row's icon column and shortcut column, which Qt measures at the real size, are reduced to 100% while the
//         room is measured (AsAtFullSize), and so are its words, because Fusion takes a row's height from its
//         font's line height (scaledSizeFromContents). Before, Fusion's fixed room stayed the same at every scale
// v0.0.6: Copied from Chrono IP Scanner 1.5.160

namespace chrono {

namespace {

// True while the style is asked at 100% - its sizes, where it puts the parts
// of a control, or how it draws one - to be scaled as a whole afterwards.
thread_local bool measuringAtFullSize = false;

// While a control is drawn scaled: the scale of the painter, and the
// font the words are really drawn in, which the control measured itself with.
thread_local double scaledFactor = 1.0;
thread_local QFont* scaledWords = nullptr;
thread_local QTransform scaledMapping;

// The least height Qt gives the line of words in a dropdown or a field.
constexpr int leastLineHeight = 14;
constexpr const char* scrollsProperty = "scrollsWhenTooHigh";

// How many parts of a tab are rounded: its ends, its icon and its button.
constexpr int roundedParts = 3;
// A horizontal slider, as in Chrono Thumbnails (changelist DI): 19 pixels high at 100%, from the top of its longest tick
// mark to the bottom of its handle, so the gaps around it are measured from what is drawn; its handle 13 pixels high
// at its bottom.
constexpr int sliderHeight = 19;
constexpr int sliderHandleHeight = 13;

double scaleFactor()
{
    return programScale() / 100.0;
}

QRect scaledRect(const QRect& rect, double factor)
{
    return QRectF(rect.x() * factor, rect.y() * factor, rect.width() * factor, rect.height() * factor)
        .toAlignedRect();
}

QRect atFullSizeRect(const QRect& rect, double factor)
{
    return QRectF(rect.x() / factor, rect.y() / factor, rect.width() / factor, rect.height() / factor)
        .toAlignedRect();
}

QFont atFullSizeFont(const QFont& font, double factor)
{
    return exactFont(font, exactPixelSize(font) / factor);
}

// The style is asked as though the program stood at 100%: the option it
// is given is made the size it would have at 100% - its rectangle, its
// words and its icons - and every size the style looks up is its own,
// unscaled. Everything is put back as it was when this ends. The option is
// the caller's own, made for this one call.
class AsAtFullSize
{
public:
    AsAtFullSize(const QStyleOption* option, double factor, const QWidget* widget)
        : m_option(const_cast<QStyleOption*>(option))
    {
        measuringAtFullSize = true;
        if (m_option == nullptr) {
            return;
        }
        m_rect = m_option->rect;
        m_metrics = m_option->fontMetrics;
        m_option->rect = atFullSizeRect(m_rect, factor);
        m_option->fontMetrics = QFontMetrics(
            atFullSizeFont(widget != nullptr ? widget->font() : QApplication::font(), factor));
        if (auto* button = qstyleoption_cast<QStyleOptionButton*>(m_option)) {
            m_icon = &button->iconSize;
        } else if (auto* box = qstyleoption_cast<QStyleOptionComboBox*>(m_option)) {
            m_icon = &box->iconSize;
        } else if (auto* tool = qstyleoption_cast<QStyleOptionToolButton*>(m_option)) {
            m_icon = &tool->iconSize;
        } else if (auto* frame = qstyleoption_cast<QStyleOptionTabWidgetFrame*>(m_option)) {
            // The sizes of the tab bar and the corner widgets the tab widget passes in are already scaled: asked at
            // 100% they are made 100% too, or the tab bar's place came back scaled a second time.
            m_frame = frame;
            m_tabBarWas = frame->tabBarSize;
            m_leftCornerWas = frame->leftCornerWidgetSize;
            m_rightCornerWas = frame->rightCornerWidgetSize;
            frame->tabBarSize = (QSizeF(m_tabBarWas) / factor).toSize();
            frame->leftCornerWidgetSize = (QSizeF(m_leftCornerWas) / factor).toSize();
            frame->rightCornerWidgetSize = (QSizeF(m_rightCornerWas) / factor).toSize();
        } else if (auto* item = qstyleoption_cast<QStyleOptionMenuItem*>(m_option)) {
            // The icon column and the shortcut column of a menu row come measured at the real size: at 100% too
            // while the room around the row is measured, or they came back scaled a second time.
            m_menuItem = item;
            m_iconColumnWas = item->maxIconWidth;
            m_shortcutColumnWas = item->reservedShortcutWidth;
            item->maxIconWidth = qRound(m_iconColumnWas / factor);
            item->reservedShortcutWidth = qRound(m_shortcutColumnWas / factor);
        } else if (auto* tab = qstyleoption_cast<QStyleOptionTab*>(m_option)) {
            m_icon = &tab->iconSize;
            m_tab = tab;
            m_leftButtonWas = tab->leftButtonSize;
            m_rightButtonWas = tab->rightButtonSize;
            tab->leftButtonSize = (QSizeF(m_leftButtonWas) / factor).toSize();
            tab->rightButtonSize = (QSizeF(m_rightButtonWas) / factor).toSize();
        }
        if (m_icon != nullptr) {
            m_iconWas = *m_icon;
            *m_icon = (QSizeF(m_iconWas) / factor).toSize();
        }
    }

    ~AsAtFullSize()
    {
        measuringAtFullSize = false;
        if (m_option == nullptr) {
            return;
        }
        m_option->rect = m_rect;
        m_option->fontMetrics = m_metrics;
        if (m_icon != nullptr) {
            *m_icon = m_iconWas;
        }
        if (m_menuItem != nullptr) {
            m_menuItem->maxIconWidth = m_iconColumnWas;
            m_menuItem->reservedShortcutWidth = m_shortcutColumnWas;
        }
        if (m_tab != nullptr) {
            m_tab->leftButtonSize = m_leftButtonWas;
            m_tab->rightButtonSize = m_rightButtonWas;
        }
        if (m_frame != nullptr) {
            m_frame->tabBarSize = m_tabBarWas;
            m_frame->leftCornerWidgetSize = m_leftCornerWas;
            m_frame->rightCornerWidgetSize = m_rightCornerWas;
        }
    }

    AsAtFullSize(const AsAtFullSize&) = delete;
    AsAtFullSize& operator=(const AsAtFullSize&) = delete;

    // The rectangle as it really is, and as the style is told it is at 100%.
    QRect real() const { return m_rect; }
    QRect atFullSize() const { return m_option != nullptr ? m_option->rect : QRect(); }

private:
    QStyleOption* m_option;
    QRect m_rect;
    QFontMetrics m_metrics{QFont()};
    QSize* m_icon = nullptr;
    QSize m_iconWas;
    QStyleOptionTab* m_tab = nullptr;
    QStyleOptionMenuItem* m_menuItem = nullptr;
    int m_iconColumnWas = 0;
    int m_shortcutColumnWas = 0;
    QSize m_leftButtonWas;
    QSize m_rightButtonWas;
    QStyleOptionTabWidgetFrame* m_frame = nullptr;
    QSize m_tabBarWas;
    QSize m_leftCornerWas;
    QSize m_rightCornerWas;
};

// The style draws the control at its 100% size
// into a painter enlarged or reduced by the scale, so every line, arrow,
// circle and gap of it is as large as the program draws itself, and keeps
// its shape. The words in it are drawn at their 100% size into that painter,
// so they come out at the size of the words around them.
class DrawnScaled
{
public:
    DrawnScaled(const QStyleOption* option, QPainter* painter, double factor, const QWidget* widget)
        : m_atFullSize(option, factor, widget)
        , m_painter(painter)
    {
        if (m_painter == nullptr) {
            return;
        }
        m_words = m_painter->font();
        m_wordsWere = scaledWords;
        m_factorWas = scaledFactor;
        m_mappingWas = scaledMapping;

        // The 100% rectangle is laid onto the real one, across and down
        // each by its own measure: by the bare percentage, the rounding of
        // the 100% rectangle drew a control a pixel or more larger than its
        // place, and its right and bottom edge were cut off. The middle of
        // its first and last pixel lands on the middle of the real first and
        // last pixel, so a frame line on its edge is drawn on a whole pixel
        // inside the control: stretched edge to edge, it fell between two
        // pixels at a screen ratio of 1, blended or cut off.
        QTransform mapping = QTransform::fromScale(factor, factor);
        const QRect real = m_atFullSize.real();
        const QRect atFullSize = m_atFullSize.atFullSize();
        if (atFullSize.width() > 1 && atFullSize.height() > 1 && real.width() > 1 && real.height() > 1) {
            const double across = (real.width() - 1.0) / (atFullSize.width() - 1.0);
            const double down = (real.height() - 1.0) / (atFullSize.height() - 1.0);
            mapping = QTransform(across, 0, 0, down, real.x() + 0.5 - (atFullSize.x() + 0.5) * across,
                                 real.y() + 0.5 - (atFullSize.y() + 0.5) * down);
        }
        scaledWords = &m_words;
        scaledFactor = factor;
        scaledMapping = mapping;
        m_painter->save();
        m_painter->setTransform(mapping, true);
        m_painter->setRenderHint(QPainter::SmoothPixmapTransform);
        m_painter->setFont(atFullSizeFont(m_words, factor));
    }

    ~DrawnScaled()
    {
        if (m_painter == nullptr) {
            return;
        }
        m_painter->restore();
        scaledWords = m_wordsWere;
        scaledFactor = m_factorWas;
        scaledMapping = m_mappingWas;
    }

    DrawnScaled(const DrawnScaled&) = delete;
    DrawnScaled& operator=(const DrawnScaled&) = delete;

private:
    AsAtFullSize m_atFullSize;
    QPainter* m_painter;
    QFont m_words;
    QFont* m_wordsWere = nullptr;
    double m_factorWas = 1.0;
    QTransform m_mappingWas;
};

// Rows of lists and menus are the exception: Qt works out and draws them
// from the words and the sizes of this style, which are already as large as
// the program draws them, and they carry a font of their own that would
// be reduced a second time.
bool isDrawnDirectly(QStyle::PrimitiveElement element)
{
    switch (element) {
    // Tick boxes and round buttons are drawn at their scaled size
    // directly: drawn at 100% into a reduced painter their one-pixel
    // outlines became half a pixel and faded out.
    case QStyle::PE_IndicatorCheckBox:
    case QStyle::PE_IndicatorRadioButton:
    case QStyle::PE_IndicatorItemViewItemCheck:
    case QStyle::PE_FrameFocusRect:
    // The frames of lists and text boxes too: drawn at 100% into an enlarged painter, their right and bottom lines
    // fell outside the box at most scales and were cut off (the owner's screenshot of 1.0.58).
    case QStyle::PE_Frame:
    // The tab pane's frame likewise: its one-pixel pen, reduced or enlarged with the painter, was drawn lighter
    // below 100% and two pixels wide above it, at a screen ratio of 1 (the owner's screenshots on Windows).
    case QStyle::PE_FrameTabWidget:
    case QStyle::PE_PanelLineEdit:
    case QStyle::PE_FrameLineEdit:
    case QStyle::PE_PanelItemViewItem:
    case QStyle::PE_PanelItemViewRow:
    case QStyle::PE_PanelMenu:
    case QStyle::PE_FrameMenu:
    case QStyle::PE_PanelMenuBar:
        return true;
    default:
        return false;
    }
}

// A list whose rows, not single cells, are chosen: every list, and a table or tree that selects whole rows.
bool isRowTarget(const QWidget* widget)
{
    if (qobject_cast<const QListView*>(widget) != nullptr)
        return true;
    const auto* view = qobject_cast<const QAbstractItemView*>(widget);
    return view != nullptr && view->selectionBehavior() == QAbstractItemView::SelectRows;
}

// Row mode: Qt itself gives every cell and the panel under a tree row's branches the selected and under-the-mouse state
// of the row, and repaints the whole row when either changes. A tree shows its focus on the whole row
// (allColumnsShowFocus, switched on in polish), so Qt repaints the whole old and new row when the current cell moves,
// but it marks no cell as focused. The focused row, the one holding the current cell of the list that has the focus, is
// found here, for every cell and the panel alike. False in cell mode.
// The list a part is drawn for: the widget named, or else the list whose viewport the painter paints on.
const QWidget* listPaintedOn(const QWidget* widget, const QPainter* painter)
{
    if (qobject_cast<const QAbstractItemView*>(widget) != nullptr)
        return widget;
    const auto* surface = painter != nullptr ? dynamic_cast<const QWidget*>(painter->device()) : nullptr;
    const auto* view = surface != nullptr ? qobject_cast<const QAbstractItemView*>(surface->parentWidget()) : nullptr;
    return view != nullptr && view->viewport() == surface ? view : nullptr;
}

bool focusedRowOf(const QStyleOption* option, const QWidget* widget, QStyleOptionViewItem* row)
{
    const auto* item = qstyleoption_cast<const QStyleOptionViewItem*>(option);
    const auto* view = qobject_cast<const QAbstractItemView*>(widget);
    if (item == nullptr || view == nullptr || view->model() == nullptr || !isRowTarget(widget))
        return false;
    QModelIndex index = item->index;
    // The panel under a tree row's branches has no cell: its row starts right of it.
    if (!index.isValid())
        index = view->indexAt(QPoint(item->rect.right() + 1, item->rect.center().y()));
    if (!index.isValid())
        return false;
    const QModelIndex current = view->currentIndex();
    // A view with the property chronoShowsFocus shows its current row as focused, with the focus anywhere.
    const bool showsFocus = view->hasFocus() || view->property("chronoShowsFocus").toBool();
    const bool focused = showsFocus && current.isValid() && current.row() == index.row()
                         && current.parent() == index.parent();
    *row = *item;
    row->state.setFlag(QStyle::State_HasFocus, focused);
    return true;
}

bool isDrawnDirectly(QStyle::ControlElement element)
{
    switch (element) {
    case QStyle::CE_ShapedFrame:
    case QStyle::CE_CheckBox:
    case QStyle::CE_CheckBoxLabel:
    case QStyle::CE_RadioButton:
    case QStyle::CE_RadioButtonLabel:
    case QStyle::CE_ItemViewItem:
    case QStyle::CE_MenuItem:
    case QStyle::CE_MenuBarItem:
    case QStyle::CE_MenuBarEmptyArea:
    case QStyle::CE_MenuEmptyArea:
    case QStyle::CE_MenuScroller:
    case QStyle::CE_MenuTearoff:
        return true;
    default:
        return false;
    }
}

bool isMeasuredDirectly(QStyle::ContentsType type)
{
    switch (type) {
    case QStyle::CT_ItemViewItem:
    case QStyle::CT_Menu:
    case QStyle::CT_MenuBar:
        return true;
    default:
        return false;
    }
}

bool isPlacedDirectly(QStyle::SubElement element)
{
    switch (element) {
    // Where a frame's contents go: asked at 100% and enlarged, the rounding gave a frame of -1 pixel on the right
    // and below at scales like 105% and 150%, so every list and page stood a pixel outside its parent and its
    // last column and row were cut off (the owner's screenshot of 1.0.58).
    case QStyle::SE_ShapedFrameContents:
    case QStyle::SE_FrameContents:
    // The tab pane and its page likewise: rounded outward, the pane stood a pixel past the tab widget on the right at
    // scales like 85%, and its right line was cut off.
    case QStyle::SE_TabWidgetTabPane:
    case QStyle::SE_TabWidgetTabContents:
    case QStyle::SE_ItemViewItemCheckIndicator:
    case QStyle::SE_ItemViewItemDecoration:
    case QStyle::SE_ItemViewItemText:
    case QStyle::SE_ItemViewItemFocusRect:
        return true;
    default:
        return false;
    }
}

} // namespace


namespace {

// A menu names the key of an item as every other place does: Qt names one of the number pad "Ctrl+Num++".
const QStyleOption* withKeyName(const QStyleOption* option, QStyleOptionMenuItem* named)
{
    const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
    const qsizetype tab = item == nullptr ? -1 : item->text.indexOf(QLatin1Char('\t'));
    if (tab < 0 || !item->text.mid(tab + 1).contains(QLatin1String("Num"))) {
        return option;
    }
    const QKeySequence key(item->text.mid(tab + 1), QKeySequence::NativeText);
    if (key.isEmpty()) {
        return option;
    }
    *named = *item;
    named->text = item->text.left(tab + 1) + CKeyQuestion::text(key);
    return named;
}

// A button of a toolbar's own, not the one that shows what does not fit.
bool isToolbarButton(const QWidget* widget)
{
    return qobject_cast<const QToolButton*>(widget) != nullptr
           && qobject_cast<const QToolBar*>(widget->parentWidget()) != nullptr
           && widget->objectName() != QLatin1String("qt_toolbar_ext_button");
}

// A tool button with its word beside its icon (Scan) has both together in its middle, not on its left (the owner's
// mockup, 30 November 2026). The style draws them from the left edge of the place it is given, so that edge moves
// right by half the room left over, measured with the real icon, gap and font: the right edge stays, so the word
// keeps all the room it had and is never shortened.
void centreBesideIcon(QStyleOptionToolButton& tool)
{
    if (tool.toolButtonStyle != Qt::ToolButtonTextBesideIcon || tool.icon.isNull() || tool.text.isEmpty()) {
        return;
    }
    constexpr int iconGap = 4; // Qt's own gap between the icon and the word, in real pixels at every scale
    const int content = tool.iconSize.width() + iconGap + tool.fontMetrics.horizontalAdvance(tool.text);
    if (content < tool.rect.width()) {
        tool.rect.setLeft(tool.rect.left() + (tool.rect.width() - content) / 2);
    }
}

} // namespace

bool isMeasuringAtFullSize()
{
    return measuringAtFullSize;
}

double drawnScale()
{
    return scaledWords == nullptr ? 1.0 : scaledFactor;
}

ScaledStyle::ScaledStyle(QStyle* underneath)
    : QProxyStyle(underneath)
{
}

const ColourTable& ScaledStyle::colours() const
{
    return m_colours;
}

void ScaledStyle::setColours(const ColourTable& colours)
{
    m_colours = colours;
}

int ScaledStyle::pixelMetric(PixelMetric metric, const QStyleOption* option, const QWidget* widget) const
{
    // Every metric of a style is a size in pixels, and every one of them is
    // drawn larger or smaller with the program.
    // It is asked unscaled, because the style works out some from others, which would be scaled twice.
    if (measuringAtFullSize) {
        return QProxyStyle::pixelMetric(metric, option, widget);
    }
    measuringAtFullSize = true;
    const int atFullSize = QProxyStyle::pixelMetric(metric, option, widget);
    measuringAtFullSize = false;
    return scaledSize(atFullSize);
}

int ScaledStyle::layoutSpacing(QSizePolicy::ControlType first, QSizePolicy::ControlType second,
                               Qt::Orientation orientation, const QStyleOption* option,
                               const QWidget* widget) const
{
    return scaledSize(QProxyStyle::layoutSpacing(first, second, orientation, option, widget));
}

QSize ScaledStyle::sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& contents,
                                    const QWidget* widget) const
{
    QStyleOptionMenuItem named;
    if (type == CT_MenuItem) {
        option = withKeyName(option, &named);
    }
    const QSize size = scaledSizeFromContents(type, option, contents, widget);
    if (const auto* slider = qstyleoption_cast<const QStyleOptionSlider*>(option); type == CT_Slider && slider != nullptr) {
        return roomForTheHandle(*slider, size, widget);
    }
    const auto* button = qstyleoption_cast<const QStyleOptionToolButton*>(option);
    if (type != CT_ToolButton || button == nullptr || !isToolbarButton(widget)) {
        return size;
    }
    // At least a square; the arrow of a button with a menu of its own comes on top of it.
    const bool hasArrow = (button->features & QStyleOptionToolButton::MenuButtonPopup) != 0;
    const int arrow = hasArrow ? pixelMetric(PM_MenuButtonIndicator, option, widget) : 0;
    return {qMax(size.width(), size.height() + arrow), size.height()};
}

QSize ScaledStyle::roomForTheHandle(const QStyleOptionSlider& slider, QSize size, const QWidget* widget) const
{
    // A horizontal slider has its own height, scaled once (as in Chrono Thumbnails, changelist DI).
    if (slider.orientation == Qt::Horizontal) {
        return {size.width(), scaledSize(sliderHeight)};
    }
    // A slider at least as thick as its handle reaches: with tick marks Qt asks for less room than the style puts the
    // handle in, which cut off the handle's last row of pixels (the owner, changelist CR, as in Chrono Thumbnails
    // 3.1.152). The handle stays where the style puts it, on the groove; a few turns are enough to settle.
    constexpr int mostSteps = 4;
    const bool horizontal = slider.orientation == Qt::Horizontal;
    QStyleOptionSlider placed(slider);
    for (int step = 0; step < mostSteps; ++step) {
        placed.rect = QRect(QPoint(0, 0), size);
        const QRect handle = subControlRect(CC_Slider, &placed, SC_SliderHandle, widget);
        const int reach = horizontal ? handle.bottom() + 1 : handle.right() + 1;
        const int have = horizontal ? size.height() : size.width();
        if (reach <= have) {
            break;
        }
        size = horizontal ? QSize(size.width(), reach) : QSize(reach, size.height());
    }
    return size;
}

QSize ScaledStyle::rowSize(const QStyleOption* option, const QSize& contents, const QWidget* widget) const
{
    // A row is as wide as its words in the real font, which it is drawn in. Its height is not the line height of
    // that font: the real font is the nearest size there is, often taller than the exact one, and every row rounded
    // up on its own made a list of 26 rows 29 pixels too tall at 105%. The height is that of the row at 100%, scaled.
    QSize size = QProxyStyle::sizeFromContents(CT_ItemViewItem, option, contents, widget);
    const auto* item = qstyleoption_cast<const QStyleOptionViewItem*>(option);
    if (item == nullptr || !size.isValid()) {
        return size;
    }
    QStyleOptionViewItem atFullSize(*item);
    atFullSize.font = atFullSizeFont(item->font, scaleFactor());
    atFullSize.decorationSize = (QSizeF(item->decorationSize) / scaleFactor()).toSize();
    int full = 0;
    {
        const AsAtFullSize asked(&atFullSize, scaleFactor(), widget);
        atFullSize.fontMetrics = QFontMetrics(atFullSize.font);
        full = QProxyStyle::sizeFromContents(CT_ItemViewItem, &atFullSize, contents, widget).height();
    }
    // In a list each row ends where it ends exactly, rounded down, so the list is never taller than exactly its rows
    // at 100% scaled: at 105% rows of 18 become 18, 19, 19, ... The place counts the rows above as high as this one, so
    // this holds exactly for rows of one height; where they differ, a row is still its height scaled, within a pixel.
    // In a tree a row does not know its place from the top,
    // and in a list of one row size only the first row is asked: there a row is its height at 100% scaled once.
    const auto* list = qobject_cast<const QListView*>(widget);
    const bool isPlaced = list != nullptr && !list->uniformItemSizes() && list->viewMode() == QListView::ListMode
        && !list->isWrapping() && item->index.isValid();
    // When the list's window states the list's room at 100%, the rows divide the room the list really has in that
    // proportion: as many rows of 100% fit in it as fit in the room at 100%, a fraction too, at every scale and at
    // every height of the window (cpp-application-requirements.md, 10.5.7). The other parts of the window, each rounded
    // on its own, then never take a row's pixel.
    const double roomAtFullSize = list != nullptr ? list->property(listRoomAtFullSizeProperty).toDouble() : 0.0;
    if (isPlaced && roomAtFullSize > 0.0) {
        const double share = list->viewport()->height() / roomAtFullSize;
        const qint64 row = item->index.row();
        // A hair over, so a place that comes out whole is not taken a pixel short by the doubles.
        const auto place = [&](qint64 rows) { return static_cast<qint64>(std::floor(rows * full * share + 1e-9)); };
        size.setHeight(static_cast<int>(place(row + 1) - place(row)));
    } else if (isPlaced) {
        const qint64 row = item->index.row();
        const qint64 scale = programScale();
        size.setHeight(static_cast<int>(((row + 1) * full * scale) / 100 - (row * full * scale) / 100));
    } else {
        size.setHeight(scaledSize(full));
    }
    return size;
}

int ScaledStyle::heightAtFullSize(const QWidget* widget) const
{
    // Each as Qt measures it: the line of words (at least 14 pixels, Qt's own least) and Qt's own margins around it,
    // then the style's room around that, all at 100%.
    const double factor = scaleFactor();
    if (const auto* button = qobject_cast<const QPushButton*>(widget)) {
        QStyleOptionButton option;
        option.initFrom(button);
        option.text = button->text();
        option.icon = button->icon();
        option.iconSize = button->iconSize();
        option.features = QStyleOptionButton::None;
        if (button->isFlat()) {
            option.features |= QStyleOptionButton::Flat;
        }
        if (button->menu() != nullptr) {
            option.features |= QStyleOptionButton::HasMenu;
        }
        if (button->autoDefault()) {
            option.features |= QStyleOptionButton::AutoDefaultButton;
        }
        if (button->isDefault()) {
            option.features |= QStyleOptionButton::DefaultButton;
        }
        const AsAtFullSize asked(&option, factor, widget);
        const QString words = option.text.isEmpty() ? QStringLiteral("XXXX") : option.text;
        int height = option.fontMetrics.size(Qt::TextShowMnemonic, words).height();
        if (!option.icon.isNull()) {
            height = qMax(height, option.iconSize.height());
        }
        return QProxyStyle::sizeFromContents(CT_PushButton, &option, QSize(0, height), widget).height();
    }
    if (const auto* field = qobject_cast<const QLineEdit*>(widget)) {
        QStyleOptionFrame option;
        option.initFrom(field);
        option.state |= State_Sunken;
        const AsAtFullSize asked(&option, factor, widget);
        option.lineWidth = field->hasFrame() ? QProxyStyle::pixelMetric(PM_DefaultFrameWidth, &option, widget) : 0;
        const QMargins margins = field->textMargins();
        constexpr int qtLeast = 14;
        constexpr int qtMargin = 1;
        const int icon = QProxyStyle::pixelMetric(PM_SmallIconSize, nullptr, widget);
        const int height = qMax(option.fontMetrics.height(), qMax(qtLeast, icon - 2)) + 2 * qtMargin
            + qRound((margins.top() + margins.bottom()) / factor);
        return QProxyStyle::sizeFromContents(CT_LineEdit, &option, QSize(0, height), widget).height();
    }
    if (const auto* box = qobject_cast<const QComboBox*>(widget)) {
        QStyleOptionComboBox option;
        option.initFrom(box);
        option.editable = box->isEditable();
        option.frame = box->hasFrame();
        option.currentText = box->currentText();
        option.iconSize = box->iconSize();
        const AsAtFullSize asked(&option, factor, widget);
        constexpr int qtLeast = 14;
        constexpr int qtMargin = 2;
        const QFontMetricsF words(atFullSizeFont(box->font(), factor));
        int height = qMax(qCeil(words.height()), qtLeast) + qtMargin;
        bool hasIcon = false;
        for (int each = 0; each < box->count() && !hasIcon; ++each) {
            hasIcon = !box->itemIcon(each).isNull();
        }
        if (hasIcon) {
            height = qMax(height, option.iconSize.height() + qtMargin);
        }
        return QProxyStyle::sizeFromContents(CT_ComboBox, &option, QSize(0, height), widget).height();
    }
    if (const auto* label = qobject_cast<const QLabel*>(widget)) {
        // A line of words: its font's line height at 100%, and what the label has around it scaled back.
        const QFontMetrics words(atFullSizeFont(label->font(), factor));
        return words.height() + qRound((label->sizeHint().height() - label->fontMetrics().height()) / factor);
    }
    return qRound(widget->sizeHint().height() / factor);
}

int ScaledStyle::pixelMetricAtFullSize(PixelMetric metric, const QStyleOption* option, const QWidget* widget) const
{
    const bool measuringWas = measuringAtFullSize;
    measuringAtFullSize = true;
    const int atFullSize = QProxyStyle::pixelMetric(metric, option, widget);
    measuringAtFullSize = measuringWas;
    return atFullSize;
}

QSize ScaledStyle::scaledSizeFromContents(ContentsType type, const QStyleOption* option, const QSize& contents,
                                          const QWidget* widget) const
{
    // A control is its words - already as large as the program draws them
    // - plus the room the style puts around them, part of it fixed in the
    // style itself. That room is measured at 100% and scaled as a whole, in
    // both directions.
    if (type == CT_ItemViewItem && programScale() != 100 && !measuringAtFullSize) {
        return rowSize(option, contents, widget);
    }
    if (programScale() == 100 || measuringAtFullSize || isMeasuredDirectly(type)) {
        return QProxyStyle::sizeFromContents(type, option, contents, widget);
    }

    // Qt holds the line of words in a dropdown or a field at least 14
    // pixels high, a height made for 100%, so that least height is scaled
    // with the words. A number box is a field inside, and its field has
    // already been measured this way.
    QSize inside = contents;
    if (widget != nullptr && (type == CT_ComboBox || type == CT_LineEdit)) {
        const int words = widget->fontMetrics().height();
        if (words < leastLineHeight) {
            inside.rheight() -= leastLineHeight - qMax(words, scaledSize(leastLineHeight));
        }
    }

    // A menu row's height is the line height of its font, not its words: its words are asked at 100% as well.
    const QSize given = type == CT_MenuItem ? (QSizeF(inside) / scaleFactor()).toSize() : inside;
    QSize atFullSize;
    {
        const AsAtFullSize asked(option, scaleFactor(), widget);
        atFullSize = QProxyStyle::sizeFromContents(type, option, given, widget);
    }
    if (!atFullSize.isValid()) {
        return atFullSize;
    }

    // A side the style makes smaller than its contents is the style's own
    // business and is left as it says.
    QSize around = atFullSize - given;
    if (type == CT_TabBarTab) {
        // Its text, icon and buttons are placed one after the other at 100%, each rounded there.
        around.rwidth() += scaledSize(roundedParts);
    }
    return QSize(around.width() > 0 ? inside.width() + scaledSize(around.width()) : atFullSize.width(),
                 around.height() > 0 ? inside.height() + scaledSize(around.height()) : atFullSize.height());
}

QRect ScaledStyle::subControlRect(ComplexControl control, const QStyleOptionComplex* option, SubControl part,
                                  const QWidget* widget) const
{
    // A scroll bar of section 2.6: no arrows, the groove over the whole bar, the handle running its whole length.
    if (const auto* bar = qstyleoption_cast<const QStyleOptionSlider*>(option); control == CC_ScrollBar && bar != nullptr) {
        return scrollBarPart(*bar, part, widget);
    }
    const QRect place = styledPart(control, option, part, widget);
    // The handle of a horizontal slider at the slider's bottom, the tick marks above it (as in Chrono Thumbnails,
    // changelist DI).
    const auto* slider = qstyleoption_cast<const QStyleOptionSlider*>(option);
    if (control == CC_Slider && part == SC_SliderHandle && slider != nullptr && slider->orientation == Qt::Horizontal) {
        const int bottom = slider->rect.top() + scaledSize(sliderHeight);
        return {place.left(), bottom - scaledSize(sliderHandleHeight), place.width(), scaledSize(sliderHandleHeight)};
    }
    return place;
}

QRect ScaledStyle::scrollBarPart(const QStyleOptionSlider& bar, SubControl part, const QWidget* widget) const
{
    const QRect all = bar.rect;
    const bool vertical = bar.orientation == Qt::Vertical;
    const int length = vertical ? all.height() : all.width();
    const qint64 range = static_cast<qint64>(bar.maximum) - bar.minimum;
    int handle = length;
    if (range > 0) {
        handle = static_cast<int>(static_cast<qint64>(bar.pageStep) * length / (range + bar.pageStep));
        handle = qBound(qMin(pixelMetric(PM_ScrollBarSliderMin, &bar, widget), length), handle, length);
    }
    const int start = sliderPositionFromValue(bar.minimum, bar.maximum, bar.sliderPosition, length - handle,
                                              bar.upsideDown);
    const auto along = [&](int from, int size) {
        return vertical ? QRect(all.x(), all.y() + from, all.width(), size)
                        : QRect(all.x() + from, all.y(), size, all.height());
    };
    switch (part) {
    case SC_ScrollBarSubPage:
        return along(0, start);
    case SC_ScrollBarAddPage:
        return along(start + handle, length - start - handle);
    case SC_ScrollBarSlider:
        return along(start, handle);
    case SC_ScrollBarGroove:
        return all;
    default:
        return {}; // no arrows (SC_ScrollBarSubLine, SC_ScrollBarAddLine) and no first or last buttons
    }
}

QRect ScaledStyle::styledPart(ComplexControl control, const QStyleOptionComplex* option, SubControl part,
                              const QWidget* widget) const
{
    // Where the style puts the parts of a control - the arrow of a
    // dropdown, the buttons of a number box, the handle of a slider - is
    // asked at 100% and scaled, so it matches what is drawn.
    const double factor = scaleFactor();
    if (factor == 1.0 || measuringAtFullSize) {
        return QProxyStyle::subControlRect(control, option, part, widget);
    }
    QRect atFullSize;
    {
        const AsAtFullSize asked(option, factor, widget);
        atFullSize = QProxyStyle::subControlRect(control, option, part, widget);
    }
    const QRect scaled = scaledRect(atFullSize, factor);
    // Rounded up, a frame would be a pixel larger than its box, and lose its right or bottom line.
    return control == CC_GroupBox && part == SC_GroupBoxFrame ? scaled.intersected(option->rect) : scaled;
}

QRect ScaledStyle::subElementRect(SubElement element, const QStyleOption* option, const QWidget* widget) const
{
    const double factor = scaleFactor();
    if (factor == 1.0 || measuringAtFullSize || isPlacedDirectly(element)) {
        return QProxyStyle::subElementRect(element, option, widget);
    }
    QRect atFullSize;
    {
        const AsAtFullSize asked(option, factor, widget);
        atFullSize = QProxyStyle::subElementRect(element, option, widget);
    }
    return scaledRect(atFullSize, factor);
}

QStyle::SubControl ScaledStyle::hitTestComplexControl(ComplexControl control, const QStyleOptionComplex* option,
                                                      const QPoint& position, const QWidget* widget) const
{
    // A scroll bar's parts are placed at their real size (scrollBarPart): asked there, at the real position.
    if (const auto* bar = qstyleoption_cast<const QStyleOptionSlider*>(option); control == CC_ScrollBar && bar != nullptr) {
        for (const SubControl part : {SC_ScrollBarSlider, SC_ScrollBarSubPage, SC_ScrollBarAddPage}) {
            if (scrollBarPart(*bar, part, widget).contains(position)) {
                return part;
            }
        }
        return bar->rect.contains(position) ? SC_ScrollBarGroove : SC_None;
    }
    const double factor = scaleFactor();
    if (factor == 1.0 || measuringAtFullSize) {
        return QProxyStyle::hitTestComplexControl(control, option, position, widget);
    }
    const AsAtFullSize asked(option, factor, widget);
    return QProxyStyle::hitTestComplexControl(control, option, (QPointF(position) / factor).toPoint(), widget);
}

namespace {

StyleHintAnswer& hintAnswer()
{
    static StyleHintAnswer answer;
    return answer;
}

QHash<const QObject*, TabColour>& tabColours()
{
    static QHash<const QObject*, TabColour> colours;
    return colours;
}

// The words of a disabled button in its own text colour; a colour a program gave the button itself stays.
void giveDisabledButtonText(const ColourTable& colours, QStyleOption& option)
{
    const QColor before = colours.colour(ColourRole::TextDisabled);
    for (const QPalette::ColorRole role : {QPalette::ButtonText, QPalette::WindowText, QPalette::Text}) {
        if (option.palette.color(role) == before)
            option.palette.setColor(role, colours.colour(ColourRole::ButtonTextDisabled));
    }
}

} // namespace

void letScroll(QMenu* menu)
{
    menu->setProperty(scrollsProperty, true);
    // A menu asks its style for this when it is made, and then only when the style changes.
    QEvent styleChange(QEvent::StyleChange);
    QCoreApplication::sendEvent(menu, &styleChange);
}

void setStyleHintAnswer(StyleHintAnswer answer)
{
    hintAnswer() = std::move(answer);
}

void setTabColour(const QWidget* tabBar, TabColour colour)
{
    tabColours().insert(tabBar, std::move(colour));
    QObject::connect(tabBar, &QObject::destroyed, tabBar, [tabBar] { tabColours().remove(tabBar); });
}

int ScaledStyle::styleHint(StyleHint hint, const QStyleOption* option, const QWidget* widget,
                           QStyleHintReturn* returnData) const
{
    if (hint == SH_ComboBox_Popup) {
        return 0;
    }
    if (hint == SH_Menu_Scrollable && widget != nullptr && widget->property(scrollsProperty).toBool()) {
        return 1;
    }
    if (hintAnswer()) {
        if (const std::optional<int> answer = hintAnswer()(hint, widget)) {
            return *answer;
        }
    }
    // The grid lines of a table in the header border colour, not one the style calculates (D-022).
    if (hint == SH_Table_GridLineColor) {
        return static_cast<int>(m_colours.colour(ColourRole::HeaderBorder).rgba());
    }
    if (hint == SH_UnderlineShortcut) {
        return UnderlinedLetters::showIn(widget) ? 1 : 0;
    }
    return QProxyStyle::styleHint(hint, option, widget, returnData);
}

void ScaledStyle::drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter,
                                const QWidget* widget) const
{
    // The parts Fusion would shade itself are drawn from the style's colour table (cpp-application-requirements.md,
    // section 9.3 item 3), at their real size.
    // The panel under a tree row's branches, in the state of its row: grey as the rest of a selected row that is not
    // the focused row.
    QStyleOptionViewItem panelRow;
    if (element == PE_PanelItemViewRow && focusedRowOf(option, widget, &panelRow)) {
        option = &panelRow;
    }
    // No focus box: in row mode the focused row shows as a whole in the flat selection blue. A tree draws the box over
    // its focused row without naming itself: it is found from the viewport the box is painted on.
    if (element == PE_FrameFocusRect && isRowTarget(listPaintedOn(widget, painter))) {
        return;
    }
    if (paintClearArrow(m_colours, element, option, painter)) {
        return;
    }
    if (element == PE_PanelItemViewRow && paintSelectedRow(m_colours, option, painter, widget)) {
        return;
    }
    if (paintThemedPrimitive(m_colours, element, option, painter, widget)) {
        return;
    }
    const double factor = scaleFactor();
    if (factor == 1.0 || measuringAtFullSize || isDrawnDirectly(element)) {
        QProxyStyle::drawPrimitive(element, option, painter, widget);
        return;
    }
    const DrawnScaled scaled(option, painter, factor, widget);
    QProxyStyle::drawPrimitive(element, option, painter, widget);
}

void ScaledStyle::drawControl(ControlElement element, const QStyleOption* option, QPainter* painter,
                              const QWidget* widget) const
{
    // The name chosen with the keyboard looks as that of an open menu: the style itself shows only the open one. In a
    // program that decides the hints of its menus itself.
    QStyleOptionMenuItem named;
    if (element == CE_MenuItem) {
        option = withKeyName(option, &named);
    }
    QStyleOptionMenuItem chosen;
    if (const auto* name = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
        element == CE_MenuBarItem && name != nullptr && hintAnswer() && widget != nullptr && widget->hasFocus()
        && (name->state & State_Selected) != 0) {
        chosen = *name;
        chosen.state |= State_Sunken;
        option = &chosen;
    }
    drawStyledControl(element, option, painter, widget);
    if (element != CE_TabBarTabShape || !tabColours().contains(widget)) {
        return;
    }
    const QColor colour = tabColours().value(widget)((option->state & State_Selected) != 0);
    if (colour.isValid()) {
        const int outline = std::max(1, qRound(scaleFactor()));
        painter->fillRect(option->rect.adjusted(outline, outline, -outline, 0), colour);
    }
}

void ScaledStyle::drawStyledControl(ControlElement element, const QStyleOption* option, QPainter* painter,
                                    const QWidget* widget) const
{
    // The View menu's Only ticks one or two steps in, drawn by this style so they keep the outlined tick boxes.
    QStyleOptionMenuItem indented;
    if (element == CE_MenuItem && indentedMenuItem(*this, option, widget, &indented)) {
        option = &indented;
    }
    // The menu item under the mouse flat in the selection colours, not shaded by the style (D-022): the fill first,
    // then the item as not selected, its text, tick and arrow in the selection text colour.
    QStyleOptionMenuItem flatItem;
    if (const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
        element == CE_MenuItem && item != nullptr && painter != nullptr && (item->state & State_Selected) != 0
        && (item->state & State_Enabled) != 0 && item->menuItemType != QStyleOptionMenuItem::Separator) {
        painter->fillRect(item->rect, m_colours.colour(ColourRole::SelectionBackground));
        flatItem = *item;
        flatItem.state &= ~State_Selected;
        const QColor text = m_colours.colour(ColourRole::SelectionText);
        for (const QPalette::ColorRole role : {QPalette::Text, QPalette::WindowText, QPalette::ButtonText, QPalette::HighlightedText})
            flatItem.palette.setColor(role, text);
        option = &flatItem;
    }
    // The text and the arrow of a header in Header text; a colour a program gave a header itself stays.
    QStyleOptionHeaderV2 header;
    if (element == CE_Header || element == CE_HeaderLabel) {
        if (const auto* given = qstyleoption_cast<const QStyleOptionHeader*>(option);
            given != nullptr && (given->state & State_Enabled) != 0
            && given->palette.color(QPalette::ButtonText) == m_colours.colour(ColourRole::ButtonText)) {
            if (const auto* newer = qstyleoption_cast<const QStyleOptionHeaderV2*>(option); newer != nullptr)
                header = *newer;
            else
                static_cast<QStyleOptionHeader&>(header) = *given;
            for (const QPalette::ColorRole role : {QPalette::Text, QPalette::WindowText, QPalette::ButtonText})
                header.palette.setColor(role, m_colours.colour(ColourRole::HeaderText));
            option = &header;
        }
    }
    // The text of a disabled button, tool button or closed dropdown in its own colour (D-042).
    QStyleOptionButton button;
    QStyleOptionToolButton toolButton;
    QStyleOptionComboBox dropdown;
    if (option != nullptr && painter != nullptr && (option->state & State_Enabled) == 0) {
        if (const auto* push = qstyleoption_cast<const QStyleOptionButton*>(option); element == CE_PushButtonLabel && push != nullptr) {
            button = *push;
            giveDisabledButtonText(m_colours, button);
            option = &button;
        } else if (const auto* tool = qstyleoption_cast<const QStyleOptionToolButton*>(option);
                   element == CE_ToolButtonLabel && tool != nullptr) {
            toolButton = *tool;
            giveDisabledButtonText(m_colours, toolButton);
            option = &toolButton;
        } else if (const auto* box = qstyleoption_cast<const QStyleOptionComboBox*>(option);
                   element == CE_ComboBoxLabel && box != nullptr && !box->editable) {
            dropdown = *box;
            giveDisabledButtonText(m_colours, dropdown);
            option = &dropdown;
            // The dropdown gives the painter its text colour before it asks for its label.
            painter->setPen(dropdown.palette.color(QPalette::Disabled, QPalette::Text));
        }
    }
    // A selected row that is not the focused row: the grey background first, then the row as not selected, so its
    // text keeps the list's own text colour.
    // In row mode every cell is focused when its row is; in cell mode each cell keeps its own state.
    QStyleOptionViewItem row;
    const bool rowMode = element == CE_ItemViewItem && focusedRowOf(option, widget, &row);
    if (rowMode) {
        option = &row;
    }
    QStyleOptionViewItem unselected;
    if (element == CE_ItemViewItem && paintSelectedRow(m_colours, option, painter, widget)) {
        unselected = *qstyleoption_cast<const QStyleOptionViewItem*>(option);
        unselected.state &= ~State_Selected;
        option = &unselected;
    }
    // No focus box Qt calculates: in row mode the focused row shows as a whole, in cell mode the focused cell on its own,
    // both in the flat selection blue.
    QStyleOptionViewItem wholeRow;
    if (element == CE_ItemViewItem && qstyleoption_cast<const QStyleOptionViewItem*>(option) != nullptr) {
        wholeRow = *qstyleoption_cast<const QStyleOptionViewItem*>(option);
        wholeRow.state &= ~State_HasFocus;
        option = &wholeRow;
    }
    if (paintThemedControl(m_colours, element, option, painter, widget)) {
        return;
    }
    if (element == CE_ToolButtonLabel && scaledWords != nullptr && scaledFactor != 1.0 && painter != nullptr) {
        if (const auto* tool = qstyleoption_cast<const QStyleOptionToolButton*>(option)) {
            QStyleOptionToolButton real(*tool);
            const QTransform mapping = scaledMapping;
            real.rect = mapping.mapRect(tool->rect);
            const auto* button = qobject_cast<const QToolButton*>(widget);
            real.iconSize = button != nullptr ? button->iconSize()
                                              : QSize(qRound(tool->iconSize.width() * scaledFactor),
                                                      qRound(tool->iconSize.height() * scaledFactor));
            QFont* words = scaledWords;
            real.fontMetrics = QFontMetrics(*words);
            centreBesideIcon(real);
            const bool measuringWas = measuringAtFullSize;
            scaledWords = nullptr;
            measuringAtFullSize = false;
            painter->save();
            painter->setTransform(mapping.inverted() * painter->transform());
            painter->setFont(*words);
            QProxyStyle::drawControl(element, &real, painter, widget);
            painter->restore();
            measuringAtFullSize = measuringWas;
            scaledWords = words;
            return;
        }
    }
    const double factor = scaleFactor();
    if (factor == 1.0 || measuringAtFullSize || isDrawnDirectly(element)) {
        if (const auto* tool = qstyleoption_cast<const QStyleOptionToolButton*>(option);
            element == CE_ToolButtonLabel && tool != nullptr && !measuringAtFullSize) {
            QStyleOptionToolButton centred(*tool);
            centreBesideIcon(centred);
            QProxyStyle::drawControl(element, &centred, painter, widget);
            return;
        }
        QProxyStyle::drawControl(element, option, painter, widget);
        return;
    }
    const DrawnScaled scaled(option, painter, factor, widget);
    QProxyStyle::drawControl(element, option, painter, widget);
}

void ScaledStyle::drawComplexControl(ComplexControl control, const QStyleOptionComplex* option, QPainter* painter,
                                     const QWidget* widget) const
{
    // A group box is drawn at its scaled parts directly: the tick box in
    // its title would otherwise fade out like any one-pixel outline in a
    // reduced painter. Its frame is a line, its title words, and both are
    // as large as the program draws them already.
    // The scroll bar, the slider, the number boxes and the editable dropdowns from the style's colour table.
    if (paintThemedComplex(m_colours, this, control, option, painter, widget)) {
        return;
    }
    // The title of a group box in Group title; a colour a program gave the title itself stays (D-041).
    QStyleOptionGroupBox group;
    if (const auto* box = qstyleoption_cast<const QStyleOptionGroupBox*>(option);
        control == CC_GroupBox && box != nullptr && (box->state & State_Enabled) != 0
        && box->palette.color(QPalette::WindowText) == m_colours.colour(ColourRole::Text)) {
        group = *box;
        group.textColor = m_colours.colour(ColourRole::GroupTitle);
        group.palette.setColor(QPalette::WindowText, group.textColor);
        option = &group;
    }
    // In high contrast a closed dropdown is drawn without its pale arrow, and gets a clear one.
    QStyleOptionComboBox closed;
    if (const auto* box = qstyleoption_cast<const QStyleOptionComboBox*>(option);
        control == CC_ComboBox && box != nullptr && m_colours.isHighContrast() && (box->subControls & SC_ComboBoxArrow) != 0) {
        closed = *box;
        closed.subControls &= ~SC_ComboBoxArrow;
        drawComplexControl(control, &closed, painter, widget);
        QStyleOption arrow = *box;
        arrow.rect = subControlRect(CC_ComboBox, box, SC_ComboBoxArrow, widget);
        paintClearArrow(m_colours, PE_IndicatorArrowDown, &arrow, painter);
        return;
    }
    const double factor = scaleFactor();
    if (factor == 1.0 || measuringAtFullSize || control == CC_GroupBox) {
        QProxyStyle::drawComplexControl(control, option, painter, widget);
        return;
    }
    const DrawnScaled scaled(option, painter, factor, widget);
    QProxyStyle::drawComplexControl(control, option, painter, widget);
}

void ScaledStyle::polish(QWidget* widget)
{
    QProxyStyle::polish(widget);
    // Qt marks a row as under the mouse only where its viewport gets hover events.
    if (auto* view = qobject_cast<QAbstractItemView*>(widget))
        view->viewport()->setAttribute(Qt::WA_Hover);
    // A tree in row mode shows its focus on the whole row: Qt then repaints the whole old and new row, indent included,
    // when the current cell moves, not only the two cells.
    if (auto* tree = qobject_cast<QTreeView*>(widget); tree != nullptr && isRowTarget(tree))
        tree->setAllColumnsShowFocus(true);
    // The stripes of a busy progress bar move while it is shown.
    if (auto* bar = qobject_cast<QProgressBar*>(widget))
        animateWhenBusy(bar);
}

QPixmap ScaledStyle::generatedIconPixmap(QIcon::Mode mode, const QPixmap& pixmap, const QStyleOption* option) const
{
    if (mode == QIcon::Disabled)
        return disabledIconPixmap(pixmap, m_colours.colour(ColourRole::TextDisabled));
    return QProxyStyle::generatedIconPixmap(mode, pixmap, option);
}

QIcon ScaledStyle::standardIcon(StandardPixmap icon, const QStyleOption* option, const QWidget* widget) const
{
    // For the background it stands on in the colours of the widget's window (D-055); without a widget, the program's.
    const auto toolbarIcon = [widget](const QString& name, ColourRole background) {
        return widget != nullptr ? toolbarIconFor(widget, background, name, ColourRole::ButtonPressed) : chrono::toolbarIcon(name);
    };
    // Qt's own is black in both themes.
    if (icon == SP_ToolBarHorizontalExtensionButton) {
        return toolbarIcon(QStringLiteral("toolbar-more"), ColourRole::ToolbarBackground);
    }
    // The OK, Cancel, Yes, No and Close buttons of every window and dialog box carry our own icons in the program's
    // theme: the desktop's are coloured for the desktop's theme and could not be seen on a light window (the owner).
    if (icon == SP_DialogOkButton || icon == SP_DialogApplyButton || icon == SP_DialogYesButton) {
        return toolbarIcon(QStringLiteral("ok"), ColourRole::ButtonTop);
    }
    if (icon == SP_DialogCancelButton || icon == SP_DialogNoButton) {
        return toolbarIcon(QStringLiteral("cancel"), ColourRole::ButtonTop);
    }
    if (icon == SP_DialogCloseButton) {
        return toolbarIcon(QStringLiteral("close"), ColourRole::ButtonTop);
    }
    // The message boxes and the file dialogs carry the program's own icons too, never the desktop's
    // (cpp-application-requirements.md, section 9.4).
    if (m_colours.isHighContrast()) {
        const std::array<std::pair<StandardPixmap, MessageKind>, 4> signs{{{SP_MessageBoxInformation, MessageKind::Information},
                                                                            {SP_MessageBoxWarning, MessageKind::Warning},
                                                                            {SP_MessageBoxCritical, MessageKind::Critical},
                                                                            {SP_MessageBoxQuestion, MessageKind::Question}}};
        for (const auto& [wanted, kind] : signs) {
            if (icon == wanted)
                return messageIcon(kind, m_colours);
        }
    }
    switch (icon) {
    case SP_MessageBoxInformation:
        return toolbarIcon(QStringLiteral("message-information"), ColourRole::WindowBackground);
    case SP_MessageBoxWarning:
        return toolbarIcon(QStringLiteral("message-warning"), ColourRole::WindowBackground);
    case SP_MessageBoxCritical:
        return toolbarIcon(QStringLiteral("message-critical"), ColourRole::WindowBackground);
    case SP_MessageBoxQuestion:
        return toolbarIcon(QStringLiteral("message-question"), ColourRole::WindowBackground);
    case SP_DirIcon:
    case SP_DirOpenIcon:
    case SP_DirClosedIcon:
    case SP_DirHomeIcon:
    case SP_DesktopIcon:
    case SP_DirLinkIcon:
    case SP_DirLinkOpenIcon:
        return toolbarIcon(QStringLiteral("folder"), ColourRole::ListRowBackground);
    case SP_FileIcon:
    case SP_FileLinkIcon:
        return toolbarIcon(QStringLiteral("file"), ColourRole::ListRowBackground);
    case SP_DriveHDIcon:
    case SP_DriveFDIcon:
    case SP_DriveCDIcon:
    case SP_DriveDVDIcon:
    case SP_DriveNetIcon:
    case SP_ComputerIcon:
        return toolbarIcon(QStringLiteral("drive"), ColourRole::ListRowBackground);
    case SP_FileDialogToParent:
        return toolbarIcon(QStringLiteral("folder-up"), ColourRole::WindowBackground);
    case SP_FileDialogNewFolder:
        return toolbarIcon(QStringLiteral("folder-new"), ColourRole::WindowBackground);
    case SP_FileDialogListView:
        return toolbarIcon(QStringLiteral("view-list"), ColourRole::WindowBackground);
    case SP_FileDialogDetailedView:
        return toolbarIcon(QStringLiteral("view-detail"), ColourRole::WindowBackground);
    case SP_ArrowBack:
    case SP_FileDialogBack:
        return toolbarIcon(QStringLiteral("go-back"), ColourRole::WindowBackground);
    case SP_ArrowForward:
        return toolbarIcon(QStringLiteral("go-forward"), ColourRole::WindowBackground);
    default:
        break;
    }
    return QProxyStyle::standardIcon(icon, option, widget);
}

void ScaledStyle::drawItemText(QPainter* painter, const QRect& rect, int alignment, const QPalette& palette,
                               bool enabled, const QString& text, QPalette::ColorRole textRole) const
{
    // The words in a control drawn scaled are drawn in the font the
    // control measured itself with, at their real size and not reduced:
    // words drawn at 100% and reduced came out a little wider than the same
    // words in the smaller font, and the end of them was cut off.
    if (scaledWords == nullptr || painter == nullptr || scaledFactor == 1.0) {
        QProxyStyle::drawItemText(painter, rect, alignment, palette, enabled, text, textRole);
        return;
    }
    QFont* words = scaledWords;
    const QTransform mapping = scaledMapping;
    scaledWords = nullptr;
    // The copier laid the painter over the control on top of what it was;
    // that alone is taken off again, and the place of the words is laid
    // over the control instead.
    painter->save();
    painter->setTransform(mapping.inverted() * painter->transform());
    painter->setFont(*words);
    QProxyStyle::drawItemText(painter, mapping.mapRect(rect), alignment, palette, enabled, text, textRole);
    painter->restore();
    scaledWords = words;
}

} // namespace chrono
