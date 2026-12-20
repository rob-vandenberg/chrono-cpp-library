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

#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_sizes.h"
#include "chrono/look/colour_table.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QSlider>
#include <QTransform>
#include <QTreeView>
#include <QTabBar>
#include <QHeaderView>
#include <QVariant>
#include <QStyleOption>
#include <QWidget>

// --- Version ------------------------------------------------------------
// theme_painter.cpp 3.1.32

// --- Version history ----------------------------------------------------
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

private:
    QPainter& m_painter;
    QRect m_rect;
    QTransform m_mapping;
};

void fillAndOutline(QPainter& painter, const QRectF& outline, qreal rounding, const QBrush& fill, const QColor& line)
{
    painter.setPen(QPen(line, 1));
    painter.setBrush(fill);
    painter.drawRoundedRect(outline, rounding, rounding);
}

void paintButton(const ColourTable& colours, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRectF outline = real.outline();
    QBrush fill;
    if ((option.state & (QStyle::State_Sunken | QStyle::State_On)) != 0) {
        fill = colours.colour(ColourRole::ButtonPressed);
    } else {
        QLinearGradient gradient(outline.topLeft(), outline.bottomLeft());
        gradient.setColorAt(0, colours.colour(ColourRole::ButtonTop));
        gradient.setColorAt(1, colours.colour(ColourRole::ButtonBottom));
        fill = gradient;
    }
    const QColor line = hasFocusOrHover(option) ? colours.colour(ColourRole::FocusRing) : colours.colour(ColourRole::ButtonBorder);
    fillAndOutline(painter, outline, scaledSize(buttonRounding), fill, line);
}

void paintField(const ColourTable& colours, const QStyleOption& option, QPainter& painter, bool withFill)
{
    const RealPixels real(painter, option.rect);
    const QColor line = (option.state & QStyle::State_HasFocus) != 0 && enabled(option) ? colours.colour(ColourRole::FocusRing)
                                                                                         : colours.colour(ColourRole::FieldBorder);
    fillAndOutline(painter, real.outline(), scaledSize(fieldRounding),
                   withFill ? QBrush(option.palette.base()) : QBrush(Qt::NoBrush), line);
}

void paintFrame(const ColourTable& colours, const QStyleOption& option, QPainter& painter, ColourRole name)
{
    const RealPixels real(painter, option.rect);
    painter.setPen(QPen(colours.colour(name), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(real.outline());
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

void paintIndicator(const ColourTable& colours, QStyle::PrimitiveElement element, const QStyleOption& option, QPainter& painter)
{
    const RealPixels real(painter, option.rect);
    const QRectF outline = real.outline();
    const bool round = element == QStyle::PE_IndicatorRadioButton;
    painter.setPen(QPen(colours.colour(ColourRole::IndicatorBorder), 1));
    painter.setBrush(colours.colour(ColourRole::IndicatorInside));
    if (round) {
        painter.drawEllipse(outline);
    } else {
        painter.drawRoundedRect(outline, scaledSize(indicatorRounding), scaledSize(indicatorRounding));
    }
    const QColor mark = enabled(option) ? colours.colour(ColourRole::IndicatorMark) : colours.colour(ColourRole::TextDisabled);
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

void paintArrow(QPainter& painter, const QRectF& area, Qt::ArrowType direction, const QColor& colour)
{
    const qreal size = qMin(area.width(), area.height()) * 0.3;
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
    // The groove, its filled part up to the handle, the tick marks and the handle (application-requirements.md,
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
        painter.setBrush(colours.colour(ColourRole::SliderGroove));
        painter.drawRoundedRect(track, thickness / 2, thickness / 2);
        // The filled part, from the start of the groove to the middle of the handle.
        const QRectF realHandle = QRectF(real.map(handle));
        QRectF filled = track;
        if (horizontal) {
            (slider.upsideDown ? filled.setLeft(realHandle.center().x()) : filled.setRight(realHandle.center().x()));
        } else {
            (slider.upsideDown ? filled.setBottom(realHandle.center().y()) : filled.setTop(realHandle.center().y()));
        }
        painter.setBrush(enabled(slider) ? colours.colour(ColourRole::SliderFill) : colours.colour(ColourRole::SliderGroove));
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
        QPen tickPen(colours.colour(ColourRole::SliderTick), 1);
        tickPen.setCapStyle(Qt::FlatCap);
        painter.setPen(tickPen);
        for (int value = slider.minimum; value <= slider.maximum; value += slider.tickInterval) {
            const qreal x = qFloor(realGroove.left() + realHandle.width() / 2
                                   + QStyle::sliderPositionFromValue(slider.minimum, slider.maximum, value,
                                                                     qRound(span), slider.upsideDown))
                            + 0.5;
            const bool atAnEnd = value == slider.minimum || value + slider.tickInterval > slider.maximum;
            const qreal mark = atAnEnd ? endLength : length;
            const bool isLarger = larger.isValid() && larger.toInt() == value;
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
    // The handle, with a button_border outline.
    {
        const RealPixels real(painter, handle);
        // Its corners rounded by 4 pixels (as in Chrono Thumbnails, changelist DI).
        fillAndOutline(painter, real.outline(), scaledSize(4), colours.colour(ColourRole::SliderHandle),
                       hasFocusOrHover(slider) ? colours.colour(ColourRole::FocusRing) : colours.colour(ColourRole::ButtonBorder));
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
        // A field inside a dropdown or a number box keeps the outline its parent draws.
        if (widget != nullptr && qobject_cast<const QWidget*>(widget->parentWidget()) != nullptr
            && (widget->parentWidget()->inherits("QComboBox") || widget->parentWidget()->inherits("QAbstractSpinBox"))) {
            return false;
        }
        paintField(colours, *option, *painter, true);
        return true;
    case QStyle::PE_FrameLineEdit:
        paintField(colours, *option, *painter, false);
        return true;
    case QStyle::PE_Frame:
        paintFrame(colours, *option, *painter,
                   qobject_cast<const QAbstractItemView*>(widget) != nullptr ? ColourRole::ListBorder : ColourRole::GroupBorder);
        return true;
    case QStyle::PE_PanelMenu:
        // The menu panel in exactly the menu background, with the outline of every menu frame.
        paintMenuPanel(colours, *option, *painter);
        return true;
    case QStyle::PE_FrameGroupBox:
    case QStyle::PE_FrameTabWidget:
    case QStyle::PE_FrameMenu:
        paintFrame(colours, *option, *painter, ColourRole::GroupBorder);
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
                        const QWidget* /*widget*/)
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
    if (element == QStyle::CE_MenuItem) {
        const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
        if (item != nullptr && item->menuItemType == QStyleOptionMenuItem::Separator) {
            paintMenuSeparator(colours, *option, *painter);
            return true;
        }
    }
    return false;
}

bool paintSelectedRow(const ColourTable& colours, const QStyleOption* option, QPainter* painter, const QWidget* widget)
{
    const auto* item = qstyleoption_cast<const QStyleOptionViewItem*>(option);
    if (item == nullptr || painter == nullptr || (item->state & QStyle::State_Selected) == 0
        || (item->state & QStyle::State_HasFocus) != 0) {
        return false;
    }
    // Qt marks only the current cell as focused; every column of the focused row stays blue.
    // The panel left of a tree row, under its branches, has no index: Qt marks it focused itself.
    if (const auto* view = qobject_cast<const QAbstractItemView*>(widget);
        view != nullptr && view->hasFocus() && item->index.isValid()) {
        const QModelIndex current = view->currentIndex();
        if (current.isValid() && current.row() == item->index.row() && current.parent() == item->index.parent()) {
            return false;
        }
    }
    // Under the mouse the slightly lighter grey of Hover, around the whole row as well.
    const bool hovered = (item->state & QStyle::State_MouseOver) != 0;
    const RealPixels real(*painter, item->rect);
    const QRect row = real.rect();
    painter->fillRect(row, colours.colour(hovered ? ColourRole::HoverFill : ColourRole::SelectedFill));
    // A row of several columns is one framed band: the inner column edges get no line.
    const QColor border = colours.colour(hovered ? ColourRole::HoverBorder : ColourRole::SelectedBorder);
    const auto position = item->viewItemPosition;
    bool first = position != QStyleOptionViewItem::Middle && position != QStyleOptionViewItem::End;
    // In a tree the panel under the branches starts the band, so its first column has no left line.
    if (const auto* tree = qobject_cast<const QTreeView*>(widget);
        tree != nullptr && item->index.isValid() && tree->header()->visualIndex(item->index.column()) == 0) {
        first = false;
    }
    const bool last = position != QStyleOptionViewItem::Middle && position != QStyleOptionViewItem::Beginning;
    painter->fillRect(QRect(row.left(), row.top(), row.width(), 1), border);
    painter->fillRect(QRect(row.left(), row.bottom(), row.width(), 1), border);
    if (first) {
        painter->fillRect(QRect(row.left(), row.top(), 1, row.height()), border);
    }
    if (last) {
        painter->fillRect(QRect(row.right(), row.top(), 1, row.height()), border);
    }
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
