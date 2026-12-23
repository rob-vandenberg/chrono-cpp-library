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

#include "chrono/look/colour_table.h"

#include <QColor>
#include <QProxyStyle>

#include <functional>
#include <optional>

// --- Version ------------------------------------------------------------
// scaled_style.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v3.1.32: generatedIconPixmap; polish
// v3.0.12: Each style holds its own colour table (colours, setColours)
// v2.2.11: heightAtFullSize, pixelMetricAtFullSize and listRoomAtFullSizeProperty: list rows divide the room the list's window states
// v2.2.10: rowSize
// v1.0.0: Moved into the Chrono C++ library
// v0.1.56: A menu can scroll instead of breaking into columns
// v0.0.37: setStyleHintAnswer and setTabColour
// v0.0.6: Copied from Chrono IP Scanner 1.5.160

class QMenu;
class QStyleOptionSlider;

namespace chrono {

// UI scaling scales everything, not only the words: the circles and boxes, the padding of
// buttons and dropdowns, the slider, the scroll bars, the spacing and the
// margins are all as large as the scale in use says. A layer over the style
// the program draws with, so whatever fits at 100% fits at every scale. It
// asks the scale in use each time, so a change takes effect at once.
// The property, a double, by which the window of a list states the list's room at 100%: the height its rows would
// share if the program stood at 100%, for the window as large as it is now. The list's rows then divide the room the
// list really has in that proportion (cpp-application-requirements.md, 10.5.7). A list without it keeps its rows at their
// height at 100% scaled.
inline constexpr const char* listRoomAtFullSizeProperty = "roomAtFullSize";

class ScaledStyle : public QProxyStyle
{
    Q_OBJECT

public:
    explicit ScaledStyle(QStyle* underneath);

    // The colours this style paints with (colour_table.h): those of the program's theme (useTheme) for the program's
    // style, a window's own for the style of a window with colours of its own (giveOwnColours). Light until set.
    const ColourTable& colours() const;
    void setColours(const ColourTable& colours);

    // A dropdown's list opens below it, not over it around the chosen item (the owner, 2 December 2026).
    int styleHint(StyleHint hint, const QStyleOption* option = nullptr, const QWidget* widget = nullptr,
                  QStyleHintReturn* returnData = nullptr) const override;
    int pixelMetric(PixelMetric metric, const QStyleOption* option = nullptr,
                    const QWidget* widget = nullptr) const override;
    int layoutSpacing(QSizePolicy::ControlType first, QSizePolicy::ControlType second,
                      Qt::Orientation orientation, const QStyleOption* option = nullptr,
                      const QWidget* widget = nullptr) const override;
    QSize sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& contents,
                           const QWidget* widget) const override;
    QRect subControlRect(ComplexControl control, const QStyleOptionComplex* option, SubControl part,
                         const QWidget* widget = nullptr) const override;
    QRect subElementRect(SubElement element, const QStyleOption* option,
                         const QWidget* widget = nullptr) const override;
    SubControl hitTestComplexControl(ComplexControl control, const QStyleOptionComplex* option,
                                     const QPoint& position, const QWidget* widget = nullptr) const override;
    void drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter,
                       const QWidget* widget = nullptr) const override;
    void drawControl(ControlElement element, const QStyleOption* option, QPainter* painter,
                     const QWidget* widget = nullptr) const override;
    void drawComplexControl(ComplexControl control, const QStyleOptionComplex* option, QPainter* painter,
                            const QWidget* widget = nullptr) const override;
    void drawItemText(QPainter* painter, const QRect& rect, int alignment, const QPalette& palette, bool enabled,
                      const QString& text, QPalette::ColorRole textRole = QPalette::NoRole) const override;
    QIcon standardIcon(StandardPixmap icon, const QStyleOption* option = nullptr,
                       const QWidget* widget = nullptr) const override;
    // A list's rows learn when the mouse is on them, so a grey selected row can show it; the rest as the base style.
    void polish(QWidget* widget) override;
    using QProxyStyle::polish;
    // A disabled icon in the disabled text colour of the style's colour table; the other modes as the base style.
    QPixmap generatedIconPixmap(QIcon::Mode mode, const QPixmap& pixmap, const QStyleOption* option) const override;

    // The height a field, a button, a dropdown or a line of words would have at 100%: asked of the style at 100%, with
    // its words in their font at 100%, as Qt measures the widget. Any other widget: its height now, scaled back.
    int heightAtFullSize(const QWidget* widget) const;
    // A metric of the style at 100%, unscaled.
    int pixelMetricAtFullSize(PixelMetric metric, const QStyleOption* option, const QWidget* widget) const;

private:
    void drawStyledControl(ControlElement element, const QStyleOption* option, QPainter* painter,
                           const QWidget* widget) const;
    // A slider grows until its handle fits inside it.
    QSize roomForTheHandle(const QStyleOptionSlider& slider, QSize size, const QWidget* widget) const;
    // A part of a scroll bar of section 2.6, at its real size: no arrows, the handle along the whole bar.
    QRect scrollBarPart(const QStyleOptionSlider& bar, SubControl part, const QWidget* widget) const;
    // Where the style puts a part of a complex control, asked at 100% and scaled.
    QRect styledPart(ComplexControl control, const QStyleOptionComplex* option, SubControl part,
                     const QWidget* widget) const;
    // The size of a row of a list or a tree (cpp-application-requirements.md, 10.5.7): its height is that at 100%, scaled.
    QSize rowSize(const QStyleOption* option, const QSize& contents, const QWidget* widget) const;
    QSize scaledSizeFromContents(ContentsType type, const QStyleOption* option, const QSize& contents,
                                 const QWidget* widget) const;

    ColourTable m_colours = ColourTable::light();
};

// A program that decides some hints itself answers them here, before the style does: nothing when it leaves the hint to
// the style. An empty function takes the answers away.
using StyleHintAnswer = std::function<std::optional<int>(QStyle::StyleHint hint, const QWidget* widget)>;
void setStyleHintAnswer(StyleHintAnswer answer);

// A menu higher than the screen scrolls; without this it breaks into columns.
void letScroll(QMenu* menu);

// The background of a tab of this bar, chosen or not; an invalid colour leaves the style's own. The outline stays.
using TabColour = std::function<QColor(bool isChosen)>;
void setTabColour(const QWidget* tabBar, TabColour colour);

// While the style is asked at 100%, to be scaled as a whole afterwards.
bool isMeasuringAtFullSize();
// How much larger than it says a control is drawn at this moment; 1 when it is drawn as it is.
double drawnScale();

} // namespace chrono
