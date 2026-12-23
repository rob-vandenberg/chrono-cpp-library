// SPDX-License-Identifier: AGPL-3.0-only
//
// CIconButton, a small round button with an icon or a symbol.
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

#include "chrono/icon_button/c_icon_button.h"

#include "chrono/look/window_colours.h"

#include <QFontMetricsF>
#include <QHash>
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QRawFont>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_icon_button.cpp 7.0.87

// --- Version history ----------------------------------------------------
// v7.0.87: A comment says why this colour stands in the code
// v4.0.64: A plain symbol comes from the Noto Sans of the library, its centre of gravity in the middle (D-056)
// v4.0.62: Initial release: the UI Theme Editor's round button with nine colours, showing an icon or a symbol (D-054)

using chrono::ColourRole;

namespace {

// The part of the icon's square a symbol fills, as the round icons of the library do.
constexpr qreal symbolShare = 0.875;
// The size a symbol is measured at, in pixels.
constexpr int measuredAt = 100;

struct Symbol
{
    // The shape of a plain symbol; empty for a coloured one.
    QPainterPath shape;
    // The room a coloured symbol takes, the same for every symbol of its font.
    QRectF room;
    // What stands in the middle of the button, from left to right: for a symbol of our own font its centre of gravity.
    qreal middle = 0;
};

// The centre of gravity of a shape, from left to right: a triangle that points right has its tip further from it than its side.
qreal gravityOf(const QPainterPath& shape)
{
    qreal area = 0;
    qreal moment = 0;
    for (const QPolygonF& outline : shape.toSubpathPolygons()) {
        for (qsizetype i = 0; i < outline.size(); ++i) {
            const QPointF& one = outline.at(i);
            const QPointF& next = outline.at((i + 1) % outline.size());
            const qreal cross = one.x() * next.y() - next.x() * one.y();
            area += cross;
            moment += (one.x() + next.x()) * cross;
        }
    }
    return qFuzzyIsNull(area) ? shape.boundingRect().center().x() : moment / (3 * area);
}

// The symbol from the Noto Sans in the library itself, whatever fonts the computer has; nothing when that font does not have it,
// or when the text asks for the coloured form with U+FE0F (D-056).
QPainterPath fromOurFont(const QString& symbol)
{
    if (symbol.contains(QChar(0xFE0F)))
        return {};
    static const QRawFont font(QStringLiteral(":/fonts/NotoSans-Bold.ttf"), measuredAt, QFont::PreferNoHinting);
    const QList<quint32> glyphs = font.isValid() ? font.glyphIndexesForString(symbol) : QList<quint32>();
    if (glyphs.isEmpty() || glyphs.contains(0))
        return {};
    const QList<QPointF> widths = font.advancesForGlyphIndexes(glyphs);
    QPainterPath shape;
    QPointF place;
    for (qsizetype i = 0; i < glyphs.size(); ++i) {
        shape.addPath(font.pathForGlyph(glyphs.at(i)).translated(place));
        place += widths.at(i);
    }
    return shape;
}

// Whether the font draws `symbol` in colours of its own: drawn with a pen of one colour, it shows another one.
bool isColoured(const QString& symbol, const QFont& font)
{
    QImage image(3 * measuredAt, 3 * measuredAt, QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    const QColor pen(Qt::magenta);  // only to measure with, in a picture that nobody sees
    {
        QPainter painter(&image);
        painter.setFont(font);
        painter.setPen(pen);
        painter.drawText(QPoint(measuredAt / 2, 2 * measuredAt), symbol);
    }
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            if (pixel.alpha() > 200 && (pixel.green() > 40 || pixel.red() < 215 || pixel.blue() < 215))
                return true;
        }
    }
    return false;
}

Symbol measured(const QString& symbol, QFont font)
{
    static QHash<QString, Symbol> known;
    const QString key = font.family() + QLatin1Char('\n') + symbol;
    if (const auto found = known.constFind(key); found != known.constEnd())
        return *found;
    font.setStyle(QFont::StyleNormal);
    font.setWeight(QFont::Normal);
    font.setPixelSize(measuredAt);
    Symbol result;
    result.shape = fromOurFont(symbol);
    if (!result.shape.isEmpty()) {
        result.middle = gravityOf(result.shape);
    } else if (isColoured(symbol, font)) {
        result.room = QFontMetricsF(font).tightBoundingRect(symbol);
    } else {
        result.shape.addText(QPointF(0, 0), font, symbol);
        result.middle = result.shape.boundingRect().center().x();
    }
    return *known.insert(key, result);
}

// Where the pixels of a coloured symbol are, seen from the point it is written at; at `scale` pixels of the screen to one.
QRectF pixelsOf(const QString& symbol, const QFont& font, qreal scale)
{
    static QHash<QString, QRectF> known;
    const QString key = QStringLiteral("%1\n%2\n%3\n%4").arg(font.family(), symbol).arg(font.pixelSize()).arg(scale);
    if (const auto found = known.constFind(key); found != known.constEnd())
        return *found;
    const int room = 2 * font.pixelSize();
    QImage image(QSize(2 * room, 2 * room) * scale, QImage::Format_ARGB32);
    image.setDevicePixelRatio(scale);
    image.fill(Qt::transparent);
    {
        QPainter painter(&image);
        painter.setFont(font);
        painter.drawText(QPoint(room, room), symbol);
    }
    QRect pixels;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            if (image.pixelColor(x, y).alpha() > 40)
                pixels |= QRect(x, y, 1, 1);
        }
    }
    const QRectF place(QPointF(pixels.topLeft()) / scale - QPointF(room, room), QSizeF(pixels.size()) / scale);
    return *known.insert(key, place);
}

// Draws `text` in the middle of `place`, by what is really drawn of it: a plain symbol in `colour`. `other` is what the button
// shows when it is switched the other way: the two have one size and one place, so nothing jumps.
void drawSymbol(QPainter& painter, const QRectF& place, const QString& text, const QString& other, QFont font, const QColor& colour, bool isEnabled)
{
    const Symbol symbol = measured(text, font);
    const Symbol second = measured(other, font);
    const bool isPlain = !symbol.shape.isEmpty();
    const bool areAlike = isPlain == !second.shape.isEmpty();
    QRectF drawn = isPlain ? symbol.shape.boundingRect() : symbol.room;
    if (areAlike)
        drawn |= isPlain ? second.shape.boundingRect() : second.room;
    if (drawn.isEmpty())
        return;
    painter.save();
    if (isPlain) {
        const qreal scale = symbolShare * std::min(place.width() / drawn.width(), place.height() / drawn.height());
        painter.translate(place.center());
        painter.scale(scale, scale);
        painter.translate(-(areAlike ? (symbol.middle + second.middle) / 2 : symbol.middle), -drawn.center().y());
        painter.fillPath(symbol.shape, colour);
    } else {
        // The room is a little larger than the symbol in it, so it fills the whole square.
        const qreal scale = std::min(place.width() / drawn.width(), place.height() / drawn.height());
        font.setStyle(QFont::StyleNormal);
        font.setWeight(QFont::Normal);
        font.setPixelSize(std::max(1, qRound(measuredAt * scale)));
        const qreal screen = painter.device()->devicePixelRatioF();
        QRectF pixels = pixelsOf(text, font, screen);
        if (areAlike)
            pixels |= pixelsOf(other, font, screen);
        // On whole pixels of the screen, as it was measured.
        const QPointF start = (place.center() - pixels.center()) * screen;
        if (!isEnabled)
            painter.setOpacity(0.4);
        // Without a pen, as after a circle without a border, Qt draws no text.
        painter.setPen(colour);
        painter.setFont(font);
        painter.drawText(QPointF(qRound(start.x()), qRound(start.y())) / screen, text);
    }
    painter.restore();
}

} // namespace

CIconButton::CIconButton(QWidget* parent)
    : QToolButton(parent)
{
    setAutoRaise(true);
    setAttribute(Qt::WA_Hover);
}

void CIconButton::setSymbol(const QString& symbol)
{
    setSymbols(symbol, symbol);
}

void CIconButton::setSymbols(const QString& off, const QString& on)
{
    m_symbolOff = off;
    m_symbolOn = on;
    update();
}

QColor CIconButton::iconColour() const
{
    return coloursNow().icon;
}

CIconButton::Colours CIconButton::coloursNow() const
{
    const chrono::ColourTable colours = chrono::coloursOf(this);
    const Colours normal{colours.colour(ColourRole::IconButtonIcon), colours.colour(ColourRole::IconButtonBackground),
                         colours.colour(ColourRole::IconButtonBorder)};
    const Colours active{colours.colour(ColourRole::IconButtonActiveIcon), colours.colour(ColourRole::IconButtonActiveBackground),
                         colours.colour(ColourRole::IconButtonActiveBorder)};
    if (!isEnabled()) {
        Colours disabled = isChecked() ? active : normal;
        disabled.icon = colours.colour(ColourRole::TextDisabled);
        return disabled;
    }
    if (isDown())
        return active;
    // Focus reached with the keyboard shows as the mouse does, so a person who tabs here sees where they are.
    if (underMouse() || (hasFocus() && window()->testAttribute(Qt::WA_KeyboardFocusChange)))
        return {colours.colour(ColourRole::IconButtonHoverIcon), colours.colour(ColourRole::IconButtonHoverBackground),
                isChecked() ? active.border : colours.colour(ColourRole::IconButtonHoverBorder)};
    return isChecked() ? active : normal;
}

void CIconButton::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const Colours colours = coloursNow();
    const int side = std::min(width(), height());
    const QRectF circle(QPointF((width() - side) / 2.0, (height() - side) / 2.0), QSizeF(side, side));
    painter.setPen(Qt::NoPen);
    painter.setBrush(colours.background);
    painter.drawEllipse(circle.adjusted(0.5, 0.5, -0.5, -0.5));
    // A border in the colour of the background is no border: drawn, it would only make the circle a little larger.
    if (colours.border != colours.background) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(colours.border, std::max(1.0, side / 18.0)));
        painter.drawEllipse(circle.adjusted(1, 1, -1, -1));
    }
    const QSize size = iconSize();
    const QRect place(QPoint((width() - size.width()) / 2, (height() - size.height()) / 2), size);
    const QString symbol = isChecked() ? m_symbolOn : m_symbolOff;
    if (symbol.isEmpty())
        icon().paint(&painter, place, Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
    else
        drawSymbol(painter, place, symbol, isChecked() ? m_symbolOff : m_symbolOn, font(), colours.icon, isEnabled());
}

void CIconButton::focusInEvent(QFocusEvent* event)
{
    QToolButton::focusInEvent(event);
    update();
}

void CIconButton::focusOutEvent(QFocusEvent* event)
{
    QToolButton::focusOutEvent(event);
    update();
}

void CIconButton::enterEvent(QEnterEvent* event)
{
    QToolButton::enterEvent(event);
    update();
}

void CIconButton::leaveEvent(QEvent* event)
{
    QToolButton::leaveEvent(event);
    update();
}
