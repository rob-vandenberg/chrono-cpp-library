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

#include "chrono/look/theme_painter.h"

#include "chrono/look/busy_progress.h"
#include "chrono/look/contrast.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_sizes.h"
#include "chrono/look/colour_table.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHash>
#include <QHeaderView>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QSlider>
#include <QTransform>
#include <QTabBar>
#include <QTableView>
#include <QTreeView>
#include <QTextEdit>
#include <QVariant>
#include <QStyleOption>
#include <QIcon>
#include <QPixmap>
#include <QRegion>
#include <QWidget>

#include <algorithm>

// --- Version ------------------------------------------------------------
// theme_painter.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.0.85: The window is called Preferences (D-079)
// v5.0.72: A text box of several lines has the border and the focus outline of a field (D-067)
// v4.0.70: A number box and an editable dropdown are wholly in the field background, their text part included (D-063)
// v3.1.49: A pressed and a disabled button each in a gradient of their own (D-042)
// v3.1.48: The menu bar in its own text colours (D-037)
// v3.1.47: A slider with its own handle border, larger tick mark and disabled colours (D-036)
// v3.1.46: A tick box and a radio button in the colours of their state (D-035)
// v3.1.45: A grey selected row is flat, without a border (D-034)
// v3.1.38: A disabled button or dropdown in the disabled border (D-026)
// v3.1.37: The busy progress bar drawn by us: a block in the selection colour that moves
// v3.1.35: Fields in the field background, a settings group inside its frame in the group background; the menu bar,
//          the progress bar, the scroll corner, the size grip and the toolbar separator flat in their roles
// v3.1.33: paintSelectedRow reads the state it is given; in cell mode each cell has its own border
// v3.1.32: The menu panel in exactly the menu background; the toolbar and the tabs flat in their own colours;
//          a grey selected row under the mouse in Hover
// v3.1.31: A selected row that is not the focused row is grey with a border
// v3.1.27: Sunken and raised frames in the frame colours, in whole pixels at every scale
// v3.0.12: Paints with the colour table of the style that asks, not with a global theme colour
// v2.2.11: The tick loop draws the larger tick mark too, at the place of its value's mark
// v1.0.0: Moved into the Chrono C++ library
// v0.0.30: CHANGED FROM THE SHARED COPY: the outline of a button, field and list stays inside it above 100%
// v0.0.6: Copied from Chrono IP Scanner 1.5.160

namespace chrono {

namespace {

constexpr int buttonRounding = 3;
constexpr int fieldRounding = 3;
constexpr int indicatorRounding = 2;

bool enabled(const QStyleOption& option)
{
    return (option.state & QStyle::State_Enabled) != 0;
}

bool hasFocusOrHover(const QStyleOption& option)
{
    return enabled(option) && (option.state & (QStyle::State_HasFocus | QStyle::State_MouseOver)) != 0;
}

// Draws in device pixels: a painter enlarged or reduced (the copier of ScaledStyle) is undone for the drawing, so a
// one-pixel line stays one whole pixel. The rectangle given is in the painter's own coordinates.
// DrawnScaled lays the middle of a control's first and last pixel onto the middle of its real first and last pixel, so
// that is how a rectangle is mapped back. Mapped by its edges it came out up to half a pixel larger on every side when
// enlarged, and rounded outward its outline fell just outside the control, where it is cut off.
QRect inRealPixels(const QTransform& mapping, const QRect& rect)
{
    return mapping.mapRect(QRectF(rect).adjusted(0.5, 0.5, -0.5, -0.5)).adjusted(-0.5, -0.5, 0.5, 0.5).toRect();
}

class RealPixels
{
public:
    RealPixels(QPainter& painter, const QRect& rect)
        : m_painter(painter)
        , m_rect(inRealPixels(painter.transform(), rect))
        , m_mapping(painter.transform())
    {
        m_painter.save();
        m_painter.resetTransform();
        m_painter.setRenderHint(QPainter::Antialiasing);
    }
    ~RealPixels() { m_painter.restore(); }
    RealPixels(const RealPixels&) = delete;
    RealPixels& operator=(const RealPixels&) = delete;

    [[nodiscard]] QRect rect() const { return m_rect; }
    // Another rectangle in the same painter coordinates as the one given, in device pixels.
    [[nodiscard]] QRect map(const QRect& rect) const { return m_mapping.mapRect(QRectF(rect)).toAlignedRect(); }
    // The rectangle moved in by half a pixel on each side: a 1 pixel pen on it covers whole pixels.
    [[nodiscard]] QRectF outline() const { return QRectF(m_rect).adjusted(0.5, 0.5, -0.5, -0.5); }
    // The painter's own mapping, from its coordinates to device pixels.
    [[nodiscard]] QTransform mapping() const { return m_mapping; }

private:
    QPainter& m_painter;
    QRect m_rect;
    QTransform m_mapping;
};

// The line of the focus: one pixel, in high contrast two or more, so that it is found at once.
int focusWidth(const ColourTable& colours)
{
    return colours.isHighContrast() ? std::max(2, scaledSize(2)) : 1;
}

constexpr int leastClearArrow = 4;  // half its width: the place that Qt gives the arrow of a submenu is small

// In high contrast no background can be seen well beside black and carry white text too, or beside white and carry black text, so what is selected has an outline: these sides of it.
void paintSelectedOutline(const ColourTable& colours, QPainter& painter, const QRect& shape, Qt::Edges sides)
{
    const QColor line = colours.colour(ColourRole::IconButtonActiveBorder);
    const int width = focusWidth(colours);
    if (sides.testFlag(Qt::TopEdge))
        painter.fillRect(QRect(shape.left(), shape.top(), shape.width(), width), line);
    if (sides.testFlag(Qt::BottomEdge))
        painter.fillRect(QRect(shape.left(), shape.bottom() + 1 - width, shape.width(), width), line);
    if (sides.testFlag(Qt::LeftEdge))
        painter.fillRect(QRect(shape.left(), shape.top(), width, shape.height()), line);
    if (sides.testFlag(Qt::RightEdge))
        painter.fillRect(QRect(shape.right() + 1 - width, shape.top(), width, shape.height()), line);
}

// The sides of a selected row that this part of it has: a row of a table or a tree is painted cell by cell.
Qt::Edges sidesOf(const QStyleOptionViewItem& item, const QWidget* widget)
{
    const Qt::Edges across = Qt::TopEdge | Qt::BottomEdge;
    const auto* tree = qobject_cast<const QTreeView*>(widget);
    const auto* table = qobject_cast<const QTableView*>(widget);
    const QHeaderView* header = tree != nullptr ? tree->header() : table != nullptr ? table->horizontalHeader() : nullptr;
    if (header == nullptr)
        return across | Qt::LeftEdge | Qt::RightEdge;
    if (!item.index.isValid())
        return across | Qt::LeftEdge;  // under the branches of a tree
    const int section = item.index.column();
    const int left = header->sectionViewportPosition(section);
    Qt::Edges sides = across;
    // Right of the branches the row has begun already.
    if (left + header->offset() == 0 && (tree == nullptr || item.rect.left() <= left))
        sides |= Qt::LeftEdge;
    if (left + header->offset() + header->sectionSize(section) >= header->length())
        sides |= Qt::RightEdge;
    return sides;
}

// The outline is that of a line of one pixel; a wider one goes further inside.
void fillAndOutline(QPainter& painter, const QRectF& outline, qreal rounding, const QBrush& fill, const QColor& line, int width = 1)
{
    const qreal inside = (width - 1) / 2.0;
    painter.setPen(QPen(line, width));
    painter.setBrush(fill);
    painter.drawRoundedRect(outline.adjusted(inside, inside, -inside, -inside), rounding, rounding);
}

void paintButton(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRectF outline = real.outline();
    // Pressed or on, also when disabled; disabled; or as it stands: each a gradient of its own (D-042).
    const bool pressed = (option.state & (QStyle::State_Sunken | QStyle::State_On)) != 0;
    const ColourRole top = pressed           ? ColourRole::ButtonPressed
                           : enabled(option) ? ColourRole::ButtonTop
                                             : ColourRole::ButtonDisabledTop;
    const ColourRole bottom = pressed           ? ColourRole::ButtonPressedBottom
                              : enabled(option) ? ColourRole::ButtonBottom
                                                : ColourRole::ButtonDisabledBottom;
    QLinearGradient fill(outline.topLeft(), outline.bottomLeft());
    fill.setColorAt(0, colours.colour(top));
    fill.setColorAt(1, colours.colour(bottom));
    // A disabled button or dropdown has a border of its own (D-026).
    const QColor line = hasFocusOrHover(option) ? colours.colour(ColourRole::FocusRing)
                        : enabled(option)       ? colours.colour(ColourRole::ButtonBorder)
                                                : colours.colour(ColourRole::DisabledBorder);
    fillAndOutline(painter, outline, scaledSize(buttonRounding), fill, line, hasFocusOrHover(option) ? focusWidth(colours) : 1);
}

// A field: its background and its border; the border of a disabled editable dropdown is the disabled border (D-026).
void paintField(const ColourTable& colours, const QStyleOption& option, QPainter& painter, bool withFill, bool dropdown = false)
{
    const RealPixels real(painter, option.rect);
    const bool hasFocus = (option.state & QStyle::State_HasFocus) != 0 && enabled(option);
    const QColor line = hasFocus                       ? colours.colour(ColourRole::FocusRing)
                        : dropdown && !enabled(option) ? colours.colour(ColourRole::DisabledBorder)
                                                       : colours.colour(ColourRole::FieldBorder);
    fillAndOutline(painter, real.outline(), scaledSize(fieldRounding),
                   withFill ? QBrush(colours.colour(ColourRole::FieldBackground)) : QBrush(Qt::NoBrush), line, hasFocus ? focusWidth(colours) : 1);
}

// The border of a frame: of a list, of a text box of several lines, which has that of a field, the focus outline included (D-067), or of
// a group.
ColourRole frameBorder(const QStyleOption& option, const QWidget* widget)
{
    if (qobject_cast<const QAbstractItemView*>(widget) != nullptr)
        return ColourRole::ListBorder;
    if (qobject_cast<const QTextEdit*>(widget) != nullptr || qobject_cast<const QPlainTextEdit*>(widget) != nullptr)
        return (option.state & QStyle::State_HasFocus) != 0 && enabled(option) ? ColourRole::FocusRing : ColourRole::FieldBorder;
    return ColourRole::GroupBorder;
}

void paintFrame(const ColourTable& colours, const QStyleOption& option, QPainter& painter, ColourRole name,
                QBrush fill = Qt::NoBrush)
{
    const RealPixels real(painter, option.rect);
    const int width = name == ColourRole::FocusRing ? focusWidth(colours) : 1;
    const qreal inside = (width - 1) / 2.0;
    painter.setPen(QPen(colours.colour(name), width));
    painter.setBrush(fill);
    painter.drawRect(real.outline().adjusted(inside, inside, -inside, -inside));
}

// The toolbar flat in its own colour, with a line in the window separator colour on the side of the window's content.
void paintToolBar(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRect bar = real.rect();
    painter.fillRect(bar, colours.colour(ColourRole::ToolbarBackground));
    const auto* tool = qstyleoption_cast<const QStyleOptionToolBar*>(&option);
    const Qt::ToolBarArea area = tool != nullptr ? tool->toolBarArea : Qt::TopToolBarArea;
    QRect line(bar.left(), bar.bottom(), bar.width(), 1);
    if (area == Qt::BottomToolBarArea)
        line = QRect(bar.left(), bar.top(), bar.width(), 1);
    else if (area == Qt::LeftToolBarArea)
        line = QRect(bar.right(), bar.top(), 1, bar.height());
    else if (area == Qt::RightToolBarArea)
        line = QRect(bar.left(), bar.top(), 1, bar.height());
    painter.fillRect(line, colours.colour(ColourRole::WindowSeparator));
}

// A tab at the top, flat: the selected tab in its own colour and open towards its page, another tab lower and in the
// tab colour; the outline in the colour of the tab page's frame. False for a tab on another side.
bool paintTabShape(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const auto* tab = qstyleoption_cast<const QStyleOptionTab*>(&option);
    if (tab == nullptr || (tab->shape != QTabBar::RoundedNorth && tab->shape != QTabBar::TriangularNorth))
        return false;
    const bool selected = (option.state & QStyle::State_Selected) != 0;
    const RealPixels real(painter, option.rect);
    QRect shape = real.rect();
    if (!selected)
        shape.setTop(shape.top() + 2);
    painter.fillRect(shape, colours.colour(selected ? ColourRole::SelectedTab : ColourRole::Tab));
    const QColor outline = colours.colour(ColourRole::GroupBorder);
    if (selected && colours.isHighContrast()) {
        paintSelectedOutline(colours, painter, shape, Qt::TopEdge | Qt::LeftEdge | Qt::RightEdge);
        return true;
    }
    painter.fillRect(QRect(shape.left(), shape.top(), shape.width(), 1), outline);
    // Where two tabs meet the line is drawn once: by the selected tab, else by the tab on the left.
    const bool first = tab->position == QStyleOptionTab::Beginning || tab->position == QStyleOptionTab::OnlyOneTab;
    if (selected || first)
        painter.fillRect(QRect(shape.left(), shape.top(), 1, shape.height()), outline);
    if (selected || tab->selectedPosition != QStyleOptionTab::NextIsSelected)
        painter.fillRect(QRect(shape.right(), shape.top(), 1, shape.height()), outline);
    if (!selected)
        painter.fillRect(QRect(shape.left(), shape.bottom(), shape.width(), 1), outline);
    return true;
}

void paintMenuPanel(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    {
        const RealPixels real(painter, option.rect);
        painter.fillRect(real.rect(), colours.colour(ColourRole::MenuBackground));
    }
    paintFrame(colours, option, painter, ColourRole::GroupBorder);
}

// A sunken or raised frame, line or panel, in whole device pixels at every scale: sunken is dark at the top and left
// and light at the bottom and right, raised the other way round. False for a frame this does not draw.
bool paintShapedFrame(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const auto* frame = qstyleoption_cast<const QStyleOptionFrame*>(&option);
    const bool sunken = (option.state & QStyle::State_Sunken) != 0;
    const bool raised = (option.state & QStyle::State_Raised) != 0;
    if (frame == nullptr || (!sunken && !raised)) {
        return false;
    }
    const QFrame::Shape shape = frame->frameShape;
    if (shape != QFrame::Box && shape != QFrame::Panel && shape != QFrame::WinPanel && shape != QFrame::HLine
        && shape != QFrame::VLine) {
        return false;
    }
    const RealPixels real(painter, option.rect);
    painter.setRenderHint(QPainter::Antialiasing, false);
    const QRect box = real.rect();
    const int line = std::max(1, frame->lineWidth);
    const QColor first = colours.colour(sunken ? ColourRole::FrameDark : ColourRole::FrameLight);
    const QColor second = colours.colour(sunken ? ColourRole::FrameLight : ColourRole::FrameDark);
    if (shape == QFrame::HLine) {
        const int top = box.top() + (box.height() - 2 * line) / 2;
        painter.fillRect(QRect(box.left(), top, box.width(), line), first);
        painter.fillRect(QRect(box.left(), top + line, box.width(), line), second);
    } else if (shape == QFrame::VLine) {
        const int left = box.left() + (box.width() - 2 * line) / 2;
        painter.fillRect(QRect(left, box.top(), line, box.height()), first);
        painter.fillRect(QRect(left + line, box.top(), line, box.height()), second);
    } else {
        // Top and left first, then bottom and right over the corners they share.
        painter.fillRect(QRect(box.left(), box.top(), box.width(), line), first);
        painter.fillRect(QRect(box.left(), box.top(), line, box.height()), first);
        painter.fillRect(QRect(box.left(), box.bottom() + 1 - line, box.width(), line), second);
        painter.fillRect(QRect(box.right() + 1 - line, box.top(), line, box.height()), second);
    }
    return true;
}

// The colours of one state of a tick box or a radio button. The mark of a state without one is not used.
struct IndicatorColours {
    ColourRole mark;
    ColourRole background;
    ColourRole border;
};

IndicatorColours indicatorColours(bool round, bool on, bool isEnabled)
{
    using enum ColourRole;
    if (round) {
        if (isEnabled)
            return on ? IndicatorColours{RadioOnMark, RadioOnBackground, RadioOnBorder}
                      : IndicatorColours{RadioOnMark, RadioOffBackground, RadioOffBorder};
        return on ? IndicatorColours{RadioOnDisabledMark, RadioOnDisabledBackground, RadioOnDisabledBorder}
                  : IndicatorColours{RadioOnDisabledMark, RadioOffDisabledBackground, RadioOffDisabledBorder};
    }
    if (isEnabled)
        return on ? IndicatorColours{TickOnMark, TickOnBackground, TickOnBorder}
                  : IndicatorColours{TickOnMark, TickOffBackground, TickOffBorder};
    return on ? IndicatorColours{TickOnDisabledMark, TickOnDisabledBackground, TickOnDisabledBorder}
              : IndicatorColours{TickOnDisabledMark, TickOffDisabledBackground, TickOffDisabledBorder};
}

void paintIndicator(const ColourTable& colours, QStyle::PrimitiveElement element, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRectF outline = real.outline();
    const bool round = element == QStyle::PE_IndicatorRadioButton;
    // Partly ticked has the colours of ticked.
    const bool on = (option.state & (QStyle::State_On | QStyle::State_NoChange)) != 0;
    const IndicatorColours state = indicatorColours(round, on, enabled(option));
    painter.setPen(QPen(colours.colour(state.border), 1));
    painter.setBrush(colours.colour(state.background));
    if (round) {
        painter.drawEllipse(outline);
    } else {
        painter.drawRoundedRect(outline, scaledSize(indicatorRounding), scaledSize(indicatorRounding));
    }
    const QColor mark = colours.colour(state.mark);
    const QRectF inside = QRectF(real.rect());
    if (round) {
        if ((option.state & QStyle::State_On) != 0) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(mark);
            const qreal dot = inside.width() * 0.5;
            painter.drawEllipse(QRectF(0, 0, dot, dot).translated(inside.center() - QPointF(dot / 2, dot / 2)));
        }
        return;
    }
    if ((option.state & QStyle::State_NoChange) != 0) {
        painter.setPen(QPen(mark, qMax(1.0, inside.height() / 8.0), Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(inside.left() + inside.width() * 0.28, inside.center().y()),
                         QPointF(inside.right() - inside.width() * 0.28, inside.center().y()));
    } else if ((option.state & QStyle::State_On) != 0) {
        QPainterPath tick;
        tick.moveTo(inside.left() + inside.width() * 0.24, inside.top() + inside.height() * 0.52);
        tick.lineTo(inside.left() + inside.width() * 0.43, inside.top() + inside.height() * 0.72);
        tick.lineTo(inside.left() + inside.width() * 0.77, inside.top() + inside.height() * 0.30);
        painter.setPen(QPen(mark, qMax(1.0, inside.height() / 7.0), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(Qt::NoBrush);
        painter.drawPath(tick);
    }
}

void paintHeaderSection(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRectF area(real.rect());
    QLinearGradient gradient(area.topLeft(), area.bottomLeft());
    gradient.setColorAt(0, colours.colour(ColourRole::HeaderTop));
    gradient.setColorAt(1, colours.colour(ColourRole::HeaderBottom));
    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawRect(area);
    // The line under every header and the line between two of them, through the middle of whole pixels.
    painter.setPen(QPen(colours.colour(ColourRole::HeaderBorder), 1));
    const qreal bottom = area.bottom() - 0.5;
    const qreal right = area.right() - 0.5;
    painter.drawLine(QPointF(area.left(), bottom), QPointF(area.right(), bottom));
    painter.drawLine(QPointF(right, area.top()), QPointF(right, area.bottom()));
}

void paintMenuSeparator(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRectF area(real.rect());
    const qreal middle = qFloor(area.center().y()) + 0.5;
    painter.setPen(QPen(colours.colour(ColourRole::WindowSeparator), 1));
    painter.drawLine(QPointF(area.left() + scaledSize(6), middle), QPointF(area.right() - scaledSize(6), middle));
}

void paintArrow(QPainter& painter, const QRectF& area, Qt::ArrowType direction, const QColor& colour, qreal least = 0)
{
    const qreal size = qMax(qMin(area.width(), area.height()) * 0.3, least);
    const QPointF centre = area.center();
    QPolygonF arrow;
    switch (direction) {
    case Qt::UpArrow:
        arrow << centre + QPointF(-size, size / 2) << centre + QPointF(size, size / 2) << centre + QPointF(0, -size / 2);
        break;
    case Qt::DownArrow:
        arrow << centre + QPointF(-size, -size / 2) << centre + QPointF(size, -size / 2) << centre + QPointF(0, size / 2);
        break;
    case Qt::LeftArrow:
        arrow << centre + QPointF(size / 2, -size) << centre + QPointF(size / 2, size) << centre + QPointF(-size / 2, 0);
        break;
    default:
        arrow << centre + QPointF(-size / 2, -size) << centre + QPointF(-size / 2, size) << centre + QPointF(size / 2, 0);
        break;
    }
    painter.setPen(Qt::NoPen);
    painter.setBrush(colour);
    painter.drawPolygon(arrow);
}

void paintScrollBar(const ColourTable& colours, const QStyle& style, const QStyleOptionSlider& bar, QPainter& painter, const QWidget* widget)
{
    // Section 2.6: no border and no arrows; the groove over the whole bar with 4 px rounded end corners; the handle a
    // pill 2 px in from the sides and none at the ends, in scrollbar_handle, under the mouse or dragged in the hover
    // colour.
    const QRect handle = style.subControlRect(QStyle::CC_ScrollBar, &bar, QStyle::SC_ScrollBarSlider, widget);
    const bool horizontal = bar.orientation == Qt::Horizontal;
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    const qreal corner = scaledSize(4);
    painter.setBrush(colours.colour(ColourRole::ScrollbarGroove));
    painter.drawRoundedRect(QRectF(bar.rect), corner, corner);
    if (!handle.isEmpty() && bar.maximum > bar.minimum) {
        const qreal side = scaledSize(2);
        const QRectF shown = horizontal ? QRectF(handle).adjusted(0, side, 0, -side)
                                        : QRectF(handle).adjusted(side, 0, -side, 0);
        const bool active = (bar.activeSubControls & QStyle::SC_ScrollBarSlider) != 0
                            && (bar.state & (QStyle::State_MouseOver | QStyle::State_Sunken)) != 0;
        painter.setBrush(active ? colours.colour(ColourRole::ScrollbarHandleHover) : colours.colour(ColourRole::ScrollbarHandle));
        const qreal rounding = qMin(shown.width(), shown.height()) / 2;
        painter.drawRoundedRect(shown, rounding, rounding);
    }
    painter.restore();
}

void paintSlider(const ColourTable& colours, const QStyle& style, const QStyleOptionSlider& slider, QPainter& painter, const QWidget* widget)
{
    using enum ColourRole;
    const bool isEnabled = enabled(slider);
    // The groove, its filled part up to the handle, the tick marks and the handle (cpp-application-requirements.md,
    // section 9.3 item 3, and the palette's slider_groove, slider_fill, slider_handle and slider_tick).
    const QRect groove = style.subControlRect(QStyle::CC_Slider, &slider, QStyle::SC_SliderGroove, widget);
    const QRect handle = style.subControlRect(QStyle::CC_Slider, &slider, QStyle::SC_SliderHandle, widget);
    const bool horizontal = slider.orientation == Qt::Horizontal;
    const qreal thickness = scaledSize(4);
    {
        const RealPixels real(painter, groove);
        const QRectF area(real.rect());
        // A horizontal groove runs through the handle's middle (as in Chrono Thumbnails, changelist DI).
        const qreal middle = horizontal ? QRectF(real.map(handle)).center().y() : area.center().x();
        const QRectF track = horizontal ? QRectF(area.left(), middle - thickness / 2, area.width(), thickness)
                                        : QRectF(middle - thickness / 2, area.top(), thickness, area.height());
        painter.setPen(Qt::NoPen);
        painter.setBrush(colours.colour(isEnabled ? SliderGroove : SliderGrooveDisabled));
        painter.drawRoundedRect(track, thickness / 2, thickness / 2);
        // The filled part, from the start of the groove to the middle of the handle.
        const QRectF realHandle = QRectF(real.map(handle));
        QRectF filled = track;
        if (horizontal) {
            (slider.upsideDown ? filled.setLeft(realHandle.center().x()) : filled.setRight(realHandle.center().x()));
        } else {
            (slider.upsideDown ? filled.setBottom(realHandle.center().y()) : filled.setTop(realHandle.center().y()));
        }
        painter.setBrush(colours.colour(isEnabled ? SliderFill : SliderFillDisabled));
        painter.drawRoundedRect(filled, thickness / 2, thickness / 2);
    }
    // The tick marks: one at every tick interval, above (or below) the groove, through the middle of whole pixels.
    if (slider.tickPosition != QSlider::NoTicks && slider.tickInterval > 0 && horizontal) {
        const RealPixels real(painter, slider.rect);
        const QRectF whole(real.rect());
        const QRectF realGroove = QRectF(real.map(groove));
        const QRectF realHandle = QRectF(real.map(handle));
        // 3 pixels long; the first and the last a pixel longer, upwards from the slider's top, all ending on the same
        // row (as in Chrono Thumbnails, changelist DI).
        const qreal length = scaledSize(3);
        const qreal endLength = scaledSize(4);
        const qreal span = realGroove.width() - realHandle.width();
        // The larger mark, at one value a slider may name, goes on from its mark's end towards the groove.
        const QVariant larger = widget != nullptr ? widget->property(largerTickProperty) : QVariant();
        const qreal largerExtra = scaledSize(3);
        // Flat ends: exactly as long as the mark, never half a pixel past them (as in Chrono Thumbnails 3.1.152).
        QPen tickPen(colours.colour(isEnabled ? SliderTick : SliderTickDisabled), 1);
        tickPen.setCapStyle(Qt::FlatCap);
        QPen alternatePen = tickPen;
        alternatePen.setColor(colours.colour(isEnabled ? SliderTickAlternate : SliderTickAlternateDisabled));
        for (int value = slider.minimum; value <= slider.maximum; value += slider.tickInterval) {
            const qreal x = qFloor(realGroove.left() + realHandle.width() / 2
                                   + QStyle::sliderPositionFromValue(slider.minimum, slider.maximum, value,
                                                                     qRound(span), slider.upsideDown))
                            + 0.5;
            const bool atAnEnd = value == slider.minimum || value + slider.tickInterval > slider.maximum;
            const qreal mark = atAnEnd ? endLength : length;
            const bool isLarger = larger.isValid() && larger.toInt() == value;
            painter.setPen(isLarger ? alternatePen : tickPen);
            if ((slider.tickPosition & QSlider::TicksAbove) != 0) {
                const qreal start = whole.top() + endLength - mark;
                const qreal end = isLarger ? qMin(whole.top() + endLength + largerExtra, realGroove.top())
                                           : start + mark;
                painter.drawLine(QPointF(x, isLarger ? whole.top() : start), QPointF(x, end));
            }
            if ((slider.tickPosition & QSlider::TicksBelow) != 0) {
                const qreal end = whole.bottom() - endLength + mark;
                const qreal start = isLarger ? qMax(whole.bottom() - endLength - largerExtra, realGroove.bottom())
                                             : end - mark;
                painter.drawLine(QPointF(x, start), QPointF(x, isLarger ? whole.bottom() : end));
            }
        }
    }
    // The handle and its outline.
    {
        const RealPixels real(painter, handle);
        // Its corners rounded by 4 pixels (as in Chrono Thumbnails, changelist DI).
        fillAndOutline(painter, real.outline(), scaledSize(4),
                       colours.colour(isEnabled ? SliderHandle : SliderHandleDisabled),
                       colours.colour(hasFocusOrHover(slider) ? FocusRing
                                      : isEnabled             ? SliderHandleBorder
                                                              : SliderHandleBorderDisabled),
                       hasFocusOrHover(slider) ? focusWidth(colours) : 1);
    }
}

void paintSpinBox(const ColourTable& colours, const QStyle& style, const QStyleOptionSpinBox& box, QPainter& painter, const QWidget* widget)
{
    // A field: a base fill and a field_border outline (focus while it has the keyboard); the arrows in icon colour.
    paintField(colours, box, painter, true);
    const QColor arrows = enabled(box) ? colours.colour(ColourRole::Icon) : colours.colour(ColourRole::TextDisabled);
    const QRect up = style.subControlRect(QStyle::CC_SpinBox, &box, QStyle::SC_SpinBoxUp, widget);
    const QRect down = style.subControlRect(QStyle::CC_SpinBox, &box, QStyle::SC_SpinBoxDown, widget);
    if (!up.isEmpty()) {
        const RealPixels real(painter, up);
        paintArrow(painter, QRectF(real.rect()), Qt::UpArrow, arrows);
    }
    if (!down.isEmpty()) {
        const RealPixels real(painter, down);
        paintArrow(painter, QRectF(real.rect()), Qt::DownArrow, arrows);
    }
}

// An editable dropdown is one field, like a number box, the part with its arrow included (D-063); the arrow is Qt's.
void paintEditableDropdown(const ColourTable& colours, const QStyle& style, const QStyleOptionComboBox& box, QPainter& painter,
                           const QWidget* widget)
{
    if (box.frame)
        paintField(colours, box, painter, true, true);
    else
        painter.fillRect(box.rect, colours.colour(ColourRole::FieldBackground));
    QStyleOption arrow = box;
    arrow.rect = style.subControlRect(QStyle::CC_ComboBox, &box, QStyle::SC_ComboBoxArrow, widget);
    style.drawPrimitive(QStyle::PE_IndicatorArrowDown, &arrow, &painter, widget);
}

// The menu bar flat in its own colour, with a line in the window separator colour along its bottom.
void paintMenuBarArea(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRect bar = real.rect();
    painter.fillRect(bar, colours.colour(ColourRole::MenuBarBackground));
    painter.fillRect(QRect(bar.left(), bar.bottom(), bar.width(), 1), colours.colour(ColourRole::WindowSeparator));
}

// A menu bar item: idle on the bar's colour, under the mouse in the hover colour without a border, open in the
// selection colours. Its name in one colour, its shortcut letter underlined as the style says.
void paintMenuBarItem(const ColourTable& colours, const QStyleOption& option, QPainter& painter, const QWidget* widget)
{
    const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(&option);
    paintMenuBarArea(colours, option, painter);
    if (item == nullptr)
        return;
    const bool enabledItem = enabled(option);
    const bool selected = enabledItem && (option.state & QStyle::State_Selected) != 0;
    const bool open = selected && (option.state & QStyle::State_Sunken) != 0;
    QColor text = colours.colour(enabledItem ? ColourRole::MenuBarText : ColourRole::MenuBarTextDisabled);
    {
        const RealPixels real(painter, option.rect);
        const QRect place = real.rect().adjusted(0, 0, 0, -1);  // the bottom line stays
        if (open) {
            painter.fillRect(place, colours.colour(ColourRole::SelectionBackground));
            text = colours.colour(ColourRole::SelectionText);
        } else if (selected) {
            painter.fillRect(place, colours.colour(ColourRole::HoverFill));
        }
    }
    int flags = Qt::AlignCenter | Qt::TextShowMnemonic | Qt::TextDontClip | Qt::TextSingleLine;
    const QStyle* style = widget != nullptr ? widget->style() : nullptr;
    if (style != nullptr && style->styleHint(QStyle::SH_UnderlineShortcut, &option, widget) == 0)
        flags |= Qt::TextHideMnemonic;
    if (!item->icon.isNull()) {
        const int size = style != nullptr ? style->pixelMetric(QStyle::PM_SmallIconSize, &option, widget) : 16;
        const QPixmap pixmap = item->icon.pixmap(QSize(size, size), painter.device()->devicePixelRatio(),
                                                 enabledItem ? QIcon::Normal : QIcon::Disabled);
        const QRect place = QStyle::alignedRect(option.direction, Qt::AlignCenter, QSize(size, size), option.rect);
        painter.drawPixmap(place, pixmap);
        return;
    }
    painter.save();
    painter.setPen(text);
    painter.drawText(option.rect, flags, item->text);
    painter.restore();
}

// Diagonal stripes over the selection colour of a busy progress bar, in a shade between that and the colour of its text; in high contrast they stand
// out clearly. They move to the right, from right to left to the left, and in a vertical bar up.
void paintStripes(const ColourTable& colours, QPainter& painter, const QRect& inside, bool isVertical, bool isToTheLeft, int step)
{
    constexpr double leastContrast = 1.28;
    constexpr double leastInHighContrast = 3;
    if (inside.isEmpty())
        return;
    const QColor stripe = standingOut(colours.colour(ColourRole::SelectionBackground), colours.colour(ColourRole::SelectionText),
                                      colours.isHighContrast() ? leastInHighContrast : leastContrast);
    // Each stripe takes two fifths of the way to the next one, and leans as far as the bar is thick.
    const qreal thickness = isVertical ? inside.width() : inside.height();
    const qreal length = isVertical ? inside.height() : inside.width();
    const qreal way = std::max(thickness * 5 / 6, qreal(5));
    const qreal wide = way * 2 / 5;
    const qreal moved = way * (step % busySteps) / busySteps;
    painter.save();
    painter.setClipRect(inside, Qt::IntersectClip);
    // Along the bar, with its start at 0 and its thickness upwards.
    painter.translate(isToTheLeft && !isVertical ? QPointF(inside.x() + length, inside.y() + thickness)
                                                 : QPointF(inside.x(), inside.y() + (isVertical ? length : thickness)));
    if (isVertical)
        painter.rotate(-90);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(stripe);
    const qreal direction = isToTheLeft && !isVertical ? -1 : 1;
    const qreal across = isVertical ? thickness : -thickness;
    for (qreal at = moved - thickness - way; at < length + thickness; at += way) {
        const qreal start = direction * at;
        const qreal end = direction * (at + wide);
        painter.drawPolygon(QPolygonF({QPointF(start, 0), QPointF(end, 0), QPointF(end + thickness, across), QPointF(start + thickness, across)}));
    }
    painter.restore();
}

// The progress bar flat: a frame in the field border colour, the empty part in the field background, the done part in
// the selection colour from the start; its text in the selection text over the done part and in the text colour over
// the empty part. A busy bar, with no known end, is full of the selection colour with diagonal stripes that move along it
// (busy_progress.h).
bool paintProgressBar(const ColourTable& colours, const QStyleOption& option, QPainter& painter, const QWidget* widget)
{
    const auto* bar = qstyleoption_cast<const QStyleOptionProgressBar*>(&option);
    if (bar == nullptr)
        return false;
    const bool busy = bar->maximum <= bar->minimum;
    const bool vertical = (bar->state & QStyle::State_Horizontal) == 0;
    const qreal share = busy ? 0
                             : std::clamp(qreal(qint64(bar->progress) - bar->minimum) / (qint64(bar->maximum) - bar->minimum),
                                          qreal(0), qreal(1));
    QRect done;
    QRect inside;
    {
        const RealPixels real(painter, option.rect);
        const QRect whole = real.rect();
        painter.setPen(QPen(colours.colour(ColourRole::FieldBorder), 1));
        painter.setBrush(colours.colour(ColourRole::FieldBackground));
        painter.setRenderHint(QPainter::Antialiasing, false);
        painter.drawRect(whole.adjusted(0, 0, -1, -1));
        inside = whole.adjusted(1, 1, -1, -1);
        done = inside;
        if (!busy && vertical) {
            const int high = qRound(inside.height() * share);
            done.setTop(bar->invertedAppearance ? inside.top() : inside.bottom() + 1 - high);
            done.setHeight(high);
        } else if (!busy) {
            const int wide = qRound(inside.width() * share);
            const bool fromRight = (option.direction == Qt::RightToLeft) != bar->invertedAppearance;
            done.setLeft(fromRight ? inside.right() + 1 - wide : inside.left());
            done.setWidth(wide);
        }
        if (!done.isEmpty())
            painter.fillRect(done, colours.colour(ColourRole::SelectionBackground));
        if (busy)
            paintStripes(colours, painter, inside, vertical, option.direction == Qt::RightToLeft, busyStep(widget));
        // Back into the painter's own coordinates, for the text.
        const QTransform back = real.mapping().inverted();
        done = back.mapRect(QRectF(done)).toAlignedRect();
        inside = back.mapRect(QRectF(inside)).toAlignedRect();
    }
    if (!bar->textVisible || bar->text.isEmpty() || vertical)
        return true;
    const int flags = Qt::AlignCenter | Qt::TextSingleLine;
    painter.save();
    painter.setPen(colours.colour(ColourRole::Text));
    painter.setClipRegion(QRegion(inside).subtracted(QRegion(done)));
    painter.drawText(inside, flags, bar->text);
    painter.setPen(colours.colour(ColourRole::SelectionText));
    painter.setClipRect(done);
    painter.drawText(inside, flags, bar->text);
    painter.restore();
    return true;
}

// The size grip: its dots in the splitter grip colour, in a triangle towards its corner.
void paintSizeGrip(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const auto* grip = qstyleoption_cast<const QStyleOptionSizeGrip*>(&option);
    const Qt::Corner corner = grip != nullptr ? grip->corner : Qt::BottomRightCorner;
    const RealPixels real(painter, option.rect);
    const QRect place = real.rect();
    const int dot = std::max(2, scaledSize(2));
    const int step = dot * 2;
    const bool right = corner == Qt::BottomRightCorner || corner == Qt::TopRightCorner;
    const bool bottom = corner == Qt::BottomRightCorner || corner == Qt::BottomLeftCorner;
    painter.setRenderHint(QPainter::Antialiasing, false);
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column <= row; ++column) {
            const int x = right ? place.right() + 1 - (column + 1) * step + dot / 2 : place.left() + column * step + dot / 2;
            const int y = bottom ? place.bottom() + 1 - (3 - row) * step + dot / 2 : place.top() + (2 - row) * step + dot / 2;
            painter.fillRect(QRect(x, y, dot, dot), colours.colour(ColourRole::SplitterGrip));
        }
    }
}

// The toolbar separator: one line in the window separator colour, across the toolbar.
void paintToolBarSeparator(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRect place = real.rect();
    if ((option.state & QStyle::State_Horizontal) != 0)
        painter.fillRect(QRect(place.center().x(), place.top() + 2, 1, std::max(0, place.height() - 4)),
                         colours.colour(ColourRole::WindowSeparator));
    else
        painter.fillRect(QRect(place.left() + 2, place.center().y(), std::max(0, place.width() - 4), 1),
                         colours.colour(ColourRole::WindowSeparator));
}

} // namespace

bool paintThemedPrimitive(const ColourTable& colours, QStyle::PrimitiveElement element, const QStyleOption* option, QPainter* painter,
                          const QWidget* widget)
{
    if (option == nullptr || painter == nullptr) {
        return false;
    }
    switch (element) {
    case QStyle::PE_PanelButtonCommand:
    case QStyle::PE_PanelButtonBevel:
        paintButton(colours, *option, *painter);
        return true;
    case QStyle::PE_PanelLineEdit:
        // The field inside a dropdown or a number box draws nothing: its parent has painted the whole box, this part included.
        // Left to Qt it was filled with the palette's Base, the background of lists (D-063).
        if (widget != nullptr && qobject_cast<const QWidget*>(widget->parentWidget()) != nullptr
            && (widget->parentWidget()->inherits("QComboBox") || widget->parentWidget()->inherits("QAbstractSpinBox"))) {
            return true;
        }
        paintField(colours, *option, *painter, true);
        return true;
    case QStyle::PE_FrameLineEdit:
        paintField(colours, *option, *painter, false);
        return true;
    case QStyle::PE_Frame:
        paintFrame(colours, *option, *painter, frameBorder(*option, widget));
        return true;
    case QStyle::PE_PanelMenu:
        // The menu panel in exactly the menu background, with the outline of every menu frame.
        paintMenuPanel(colours, *option, *painter);
        return true;
    case QStyle::PE_FrameGroupBox:
        // Inside a settings group's frame its own background; the title stays on the window (D-022).
        paintFrame(colours, *option, *painter, ColourRole::GroupBorder, colours.colour(ColourRole::GroupBackground));
        return true;
    case QStyle::PE_FrameTabWidget:
    case QStyle::PE_FrameMenu:
        paintFrame(colours, *option, *painter, ColourRole::GroupBorder);
        return true;
    case QStyle::PE_PanelMenuBar:
        paintMenuBarArea(colours, *option, *painter);
        return true;
    case QStyle::PE_PanelScrollAreaCorner:
        painter->fillRect(option->rect, colours.colour(ColourRole::ScrollbarGroove));
        return true;
    case QStyle::PE_IndicatorToolBarSeparator:
        paintToolBarSeparator(colours, *option, *painter);
        return true;
    case QStyle::PE_IndicatorCheckBox:
    case QStyle::PE_IndicatorRadioButton:
    case QStyle::PE_IndicatorItemViewItemCheck:
        paintIndicator(colours, element, *option, *painter);
        return true;
    default:
        return false;
    }
}

bool paintThemedControl(const ColourTable& colours, QStyle::ControlElement element, const QStyleOption* option, QPainter* painter,
                        const QWidget* widget)
{
    if (option == nullptr || painter == nullptr) {
        return false;
    }
    if (element == QStyle::CE_HeaderSection) {
        paintHeaderSection(colours, *option, *painter);
        return true;
    }
    if (element == QStyle::CE_ShapedFrame) {
        return paintShapedFrame(colours, *option, *painter);
    }
    if (element == QStyle::CE_ToolBar) {
        paintToolBar(colours, *option, *painter);
        return true;
    }
    if (element == QStyle::CE_TabBarTabShape) {
        return paintTabShape(colours, *option, *painter);
    }
    if (element == QStyle::CE_MenuBarEmptyArea) {
        paintMenuBarArea(colours, *option, *painter);
        return true;
    }
    if (element == QStyle::CE_MenuBarItem) {
        paintMenuBarItem(colours, *option, *painter, widget);
        return true;
    }
    if (element == QStyle::CE_ProgressBar) {
        return paintProgressBar(colours, *option, *painter, widget);
    }
    if (element == QStyle::CE_SizeGrip) {
        paintSizeGrip(colours, *option, *painter);
        return true;
    }
    if (element == QStyle::CE_MenuItem) {
        const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
        if (item != nullptr && item->menuItemType == QStyleOptionMenuItem::Separator) {
            paintMenuSeparator(colours, *option, *painter);
            return true;
        }
    }
    return false;
}

bool paintClearArrow(const ColourTable& colours, QStyle::PrimitiveElement element, const QStyleOption* option, QPainter* painter)
{
    static const QHash<QStyle::PrimitiveElement, Qt::ArrowType> arrows{{QStyle::PE_IndicatorArrowUp, Qt::UpArrow},
                                                                       {QStyle::PE_IndicatorArrowDown, Qt::DownArrow},
                                                                       {QStyle::PE_IndicatorArrowLeft, Qt::LeftArrow},
                                                                       {QStyle::PE_IndicatorArrowRight, Qt::RightArrow}};
    const auto arrow = arrows.constFind(element);
    if (!colours.isHighContrast() || arrow == arrows.constEnd() || option == nullptr || painter == nullptr)
        return false;
    const RealPixels real(*painter, option->rect);
    paintArrow(*painter, QRectF(real.rect()), arrow.value(),
               option->palette.color(enabled(*option) ? QPalette::Active : QPalette::Disabled, QPalette::ButtonText), scaledSize(leastClearArrow));
    return true;
}

bool paintSelectedRow(const ColourTable& colours, const QStyleOption* option, QPainter* painter, const QWidget* widget)
{
    // The state is the one given: in row mode the caller gave every cell of the row the state of the row.
    const auto* item = qstyleoption_cast<const QStyleOptionViewItem*>(option);
    if (item == nullptr || painter == nullptr || (item->state & QStyle::State_Selected) == 0
        || (item->state & QStyle::State_HasFocus) != 0) {
        return false;
    }
    // Flat, without a border but in high contrast; under the mouse the slightly lighter grey of Hover.
    const bool hovered = (item->state & QStyle::State_MouseOver) != 0;
    const RealPixels real(*painter, item->rect);
    painter->fillRect(real.rect(), colours.colour(hovered ? ColourRole::HoverFill : ColourRole::SelectedFill));
    if (colours.isHighContrast())
        paintSelectedOutline(colours, *painter, real.rect(), sidesOf(*item, widget));
    return true;
}

bool paintThemedComplex(const ColourTable& colours, const QStyle* style, QStyle::ComplexControl control, const QStyleOptionComplex* option,
                        QPainter* painter, const QWidget* widget)
{
    if (style == nullptr || option == nullptr || painter == nullptr) {
        return false;
    }
    if (const auto* box = qstyleoption_cast<const QStyleOptionSpinBox*>(option); control == QStyle::CC_SpinBox && box != nullptr) {
        paintSpinBox(colours, *style, *box, *painter, widget);
        return true;
    }
    if (const auto* box = qstyleoption_cast<const QStyleOptionComboBox*>(option);
        control == QStyle::CC_ComboBox && box != nullptr && box->editable) {
        paintEditableDropdown(colours, *style, *box, *painter, widget);
        return true;
    }
    const auto* slider = qstyleoption_cast<const QStyleOptionSlider*>(option);
    if (slider == nullptr) {
        return false;
    }
    if (control == QStyle::CC_ScrollBar) {
        paintScrollBar(colours, *style, *slider, *painter, widget);
        return true;
    }
    if (control == QStyle::CC_Slider) {
        paintSlider(colours, *style, *slider, *painter, widget);
        return true;
    }
    return false;
}

} // namespace chrono
