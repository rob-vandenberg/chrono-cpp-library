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
#pragma once

#include <QImage>
#include <QWidget>

// --- Version ------------------------------------------------------------
// colour_field.h 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the hue and saturation field and the value strip of the colour picker (D-030)

// The colour field of the colour picker: hue across, from 360 at the left down to 0 at the right; saturation down, from
// 255 at the top to 0 at the bottom; every point at value 200. A black cross marks the current hue and saturation.
class HueSaturationField : public QWidget
{
    Q_OBJECT

public:
    explicit HueSaturationField(QWidget* parent = nullptr);

    // Without a signal.
    void setHueSaturation(int hue, int saturation);
    int hue() const { return m_hue; }
    int saturation() const { return m_saturation; }
    // The cross is hidden while the screen is picked from with the mouse over the field.
    void setCrossHidden(bool hidden);
    // The place in the widget of a hue and saturation, and back.
    QPoint placeOf(int hue, int saturation) const;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void hueSaturationPicked(int hue, int saturation);

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    QRect inside() const;
    void pick(const QPoint& place);

    QImage m_field;
    int m_hue = 0;
    int m_saturation = 0;
    bool m_crossHidden = false;
};

// The value strip right of the colour field: the current hue and saturation from value 255 at the top to 0 at the
// bottom, and a triangle at its right pointing at the current value.
class ValueStrip : public QWidget
{
    Q_OBJECT

public:
    explicit ValueStrip(QWidget* parent = nullptr);

    // Without a signal.
    void setColour(int hue, int saturation, int value);
    int value() const { return m_value; }
    // The height in the widget of a value.
    int heightOf(int value) const;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void valuePicked(int value);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    QRect inside() const;
    void pick(int y);

    int m_hue = 0;
    int m_saturation = 0;
    int m_value = 0;
};
