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

#include "hsv_colour.h"

#include <QColor>
#include <QDialog>

class ColourCodeField;
class ColourGrid;
class ColourPreview;
class HueSaturationField;
class QLabel;
class QPushButton;
class QSpinBox;
class ScreenColourPicking;
class ValueStrip;

// --- Version ------------------------------------------------------------
// colour_picker.h 4.0.53

// --- Version history ----------------------------------------------------
// v4.0.53: Working with HSV or RGB; picked (D-046)
// v3.1.41: Initial release: the editor's own colour picker (D-030)

// The UI Theme Editor's own colour picker (D-030): basic and custom colours, the hue and saturation field with the
// value strip, the number fields, the new and old preview box, the HTML field with #rrggbbaa, and Pick Screen Color.
// It blocks the editor while open and reports every change of the picked colour at once.
class ColourPicker : public QDialog
{
    Q_OBJECT

public:
    // Working with HSV, the numbers entered are what counts, and the picker opens on those of the old colour. Working with
    // RGB, Hue, Sat and Val are calculated from red, green and blue (D-046).
    ColourPicker(const HsvColour& old, ColourSpace space, const QString& title, QWidget* parent = nullptr);
    // Working with RGB.
    ColourPicker(const QColor& old, const QString& title, QWidget* parent = nullptr);
    ~ColourPicker() override;

    QColor colour() const { return m_colour; }
    // The colour with its Hue, Sat and Val.
    HsvColour picked() const;

signals:
    // Every change of the picked colour while open.
    void colourChanged(const QColor& colour);

private:
    // Where a change came from: that part keeps what it shows.
    enum class Source { None, Field, Strip, Hsv, Rgb, Code };

    void build();
    void connectParts();
    void selectOpeningCell();
    void setHsv(const HsvColour& colour, Source source);
    void setColour(const QColor& colour, Source source);
    void showEverywhere(Source source);
    void addToCustomColours();
    void startPicking();
    void stopPicking(bool taken);

    HsvColour m_old;
    ColourSpace m_space;
    QColor m_colour;
    // The numbers of the colour, exact while working with HSV; the boxes show them in whole numbers.
    HsvColour m_hsv;
    QColor m_beforePicking;
    HsvColour m_hsvBeforePicking;
    int m_nextCustom = 0;
    ColourGrid* m_basic = nullptr;
    ColourGrid* m_custom = nullptr;
    QPushButton* m_pickScreen = nullptr;
    QLabel* m_pickText = nullptr;
    QPushButton* m_addCustom = nullptr;
    HueSaturationField* m_field = nullptr;
    ValueStrip* m_strip = nullptr;
    ColourPreview* m_preview = nullptr;
    QSpinBox* m_hueBox = nullptr;
    QSpinBox* m_saturationBox = nullptr;
    QSpinBox* m_valueBox = nullptr;
    QSpinBox* m_redBox = nullptr;
    QSpinBox* m_greenBox = nullptr;
    QSpinBox* m_blueBox = nullptr;
    QSpinBox* m_alphaBox = nullptr;
    ColourCodeField* m_code = nullptr;
    QPushButton* m_ok = nullptr;
    QPushButton* m_cancel = nullptr;
    ScreenColourPicking* m_picking = nullptr;
};
