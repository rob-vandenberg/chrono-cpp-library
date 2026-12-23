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
#include "colour_field.h"
#include "editor_colours.h"

#include "colour_grid.h"

#include "chrono/look/program_scale.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPolygon>

// --- Version ------------------------------------------------------------
// colour_field.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: No colour of the interface in the code (D-077)
// v3.1.41: Initial release: the hue and saturation field and the value strip of the colour picker (D-030)

using chrono::scaledSize;

namespace {

// The frame around the inside of the field and the strip.
constexpr int frame = 1;

} // namespace

HueSaturationField::HueSaturationField(QWidget* parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

QSize HueSaturationField::sizeHint() const
{
    return {scaledSize(220) + 2 * frame, scaledSize(200) + 2 * frame};
}

QSize HueSaturationField::minimumSizeHint() const
{
    return sizeHint();
}

QRect HueSaturationField::inside() const
{
    return rect().adjusted(frame, frame, -frame, -frame);
}

void HueSaturationField::resizeEvent(QResizeEvent* event)
{
    // Every point in its hue and saturation, at value 200.
    const QRect area = inside();
    m_field = QImage(area.size(), QImage::Format_RGB32);
    const int right = std::max(1, area.width() - 1);
    const int bottom = std::max(1, area.height() - 1);
    for (int y = 0; y < area.height(); ++y) {
        const int saturation = 255 - y * 255 / bottom;
        for (int x = 0; x < area.width(); ++x) {
            const int hue = std::min(359, 360 - x * 360 / right);
            m_field.setPixelColor(x, y, QColor::fromHsv(hue, saturation, 200));
        }
    }
    QWidget::resizeEvent(event);
}

QPoint HueSaturationField::placeOf(int hue, int saturation) const
{
    const QRect area = inside();
    const int right = std::max(1, area.width() - 1);
    const int bottom = std::max(1, area.height() - 1);
    return {area.left() + (360 - hue) * right / 360, area.top() + (255 - saturation) * bottom / 255};
}

void HueSaturationField::setHueSaturation(int hue, int saturation)
{
    m_hue = hue;
    m_saturation = saturation;
    update();
}

void HueSaturationField::setCrossHidden(bool hidden)
{
    m_crossHidden = hidden;
    update();
}

void HueSaturationField::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    drawSunkenFrame(painter, rect(), this);
    painter.drawImage(inside().topLeft(), m_field);
    if (m_crossHidden)
        return;
    // Two bars of 20 by 2 crossing at the point, kept inside the field.
    painter.setClipRect(inside());
    const QPoint point = placeOf(m_hue, m_saturation);
    const int half = scaledSize(20) / 2;
    const int thick = scaledSize(2);
    const QColor cross = editorColour("picker_cross");
    painter.fillRect(QRect(point.x() - half, point.y() - thick / 2, 2 * half, thick), cross);
    painter.fillRect(QRect(point.x() - thick / 2, point.y() - half, thick, 2 * half), cross);
}

void HueSaturationField::pick(const QPoint& place)
{
    const QRect area = inside();
    const int right = std::max(1, area.width() - 1);
    const int bottom = std::max(1, area.height() - 1);
    const int x = place.x() - area.left();
    const int y = place.y() - area.top();
    // Outside the field: its edges.
    m_hue = std::clamp(360 - x * 360 / right, 0, 359);
    m_saturation = std::clamp(255 - y * 255 / bottom, 0, 255);
    update();
    emit hueSaturationPicked(m_hue, m_saturation);
}

void HueSaturationField::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
        pick(event->position().toPoint());
}

void HueSaturationField::mouseMoveEvent(QMouseEvent* event)
{
    if ((event->buttons() & Qt::LeftButton) != 0)
        pick(event->position().toPoint());
}

ValueStrip::ValueStrip(QWidget* parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
}

QSize ValueStrip::sizeHint() const
{
    // The strip, and right of it room for the triangle.
    return {scaledSize(20) + scaledSize(5) + 1, scaledSize(200) + 2 * frame};
}

QSize ValueStrip::minimumSizeHint() const
{
    return sizeHint();
}

QRect ValueStrip::inside() const
{
    return QRect(frame, frame, scaledSize(20) - 2 * frame, height() - 2 * frame);
}

int ValueStrip::heightOf(int value) const
{
    const QRect area = inside();
    return area.top() + (255 - value) * std::max(1, area.height() - 1) / 255;
}

void ValueStrip::setColour(int hue, int saturation, int value)
{
    m_hue = hue;
    m_saturation = saturation;
    m_value = value;
    update();
}

void ValueStrip::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    const QRect area = inside();
    drawSunkenFrame(painter, area.adjusted(-frame, -frame, frame, frame), this);
    const int bottom = std::max(1, area.height() - 1);
    for (int y = 0; y < area.height(); ++y) {
        painter.setPen(QColor::fromHsv(m_hue, m_saturation, 255 - y * 255 / bottom));
        painter.drawLine(area.left(), area.top() + y, area.right(), area.top() + y);
    }
    // The triangle, 5 deep, pointing left at the value, in the window's text colour.
    const int deep = scaledSize(5);
    const int y = heightOf(m_value);
    const int left = area.right() + frame + 1;
    painter.setPen(Qt::NoPen);
    painter.setBrush(palette().color(QPalette::WindowText));
    painter.setRenderHint(QPainter::Antialiasing);
    painter.drawPolygon(QPolygon({QPoint(left, y), QPoint(left + deep, y - deep), QPoint(left + deep, y + deep)}));
}

void ValueStrip::pick(int y)
{
    const QRect area = inside();
    m_value = std::clamp(255 - (y - area.top()) * 255 / std::max(1, area.height() - 1), 0, 255);
    update();
    emit valuePicked(m_value);
}

void ValueStrip::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
        pick(event->position().toPoint().y());
}

void ValueStrip::mouseMoveEvent(QMouseEvent* event)
{
    if ((event->buttons() & Qt::LeftButton) != 0)
        pick(event->position().toPoint().y());
}
