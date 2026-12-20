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

#include "chrono/look/toolbar_icon.h"
#include "chrono/look/colour_table.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QFile>
#include <QIconEngine>
#include <QPainter>
#include <QPalette>
#include <QRegularExpression>
#include <QSvgRenderer>

// --- Version ------------------------------------------------------------
// toolbar_icon.cpp 3.1.32

// --- Version history ----------------------------------------------------
// v3.1.32: A disabled icon is its shape in the disabled text colour, also a message box icon
// v3.1.28: An icon in a colour of choice, drawn sharp at every size
// v1.0.0: Moved into the Chrono C++ library
// v0.2.99: An icon for a background of its own
// v0.0.6: Copied from Chrono IP Scanner 0.0.3

namespace chrono {

namespace {

QString iconFile(const QColor& background, const QString& name)
{
    const QString shade = background.lightness() < 128 ? QStringLiteral("dark") : QStringLiteral("light");
    // The program's own icon of that name, or else the library's.
    const QString own = QStringLiteral(":/art/icons-%1/%2.svg").arg(shade, name);
    return QFile::exists(own) ? own : QStringLiteral(":/chrono/icons-%1/%2.svg").arg(shade, name);
}

// An icon of SVG text, drawn anew for every size it is asked for.
class SvgTextIconEngine : public QIconEngine
{
public:
    explicit SvgTextIconEngine(QByteArray svg) : m_svg(std::move(svg)) {}

    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override
    {
        if (mode == QIcon::Disabled) {
            painter->drawPixmap(rect, scaledPixmap(rect.size(), mode, state, painter->device()->devicePixelRatioF()));
            return;
        }
        QSvgRenderer renderer(m_svg);
        renderer.render(painter, rect);
    }

    QIconEngine* clone() const override { return new SvgTextIconEngine(m_svg); }

    QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override
    {
        return scaledPixmap(size, mode, state, 1.0);
    }

    QPixmap scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State state, qreal scale) override
    {
        QPixmap picture(size * scale);
        picture.fill(Qt::transparent);
        picture.setDevicePixelRatio(scale);
        {
            QPainter painter(&picture);
            // The icon itself; a disabled one is then made one colour below.
            paint(&painter, QRect(QPoint(0, 0), size), QIcon::Normal, state);
        }
        if (mode == QIcon::Disabled)
            return disabledIconPixmap(picture, coloursOf(nullptr).colour(ColourRole::TextDisabled));
        return picture;
    }

private:
    QByteArray m_svg;
};

} // namespace

QPixmap disabledIconPixmap(const QPixmap& pixmap, const QColor& colour)
{
    // Every pixel of the shape in the one colour, its edge as soft as before.
    QPixmap shape = pixmap;
    QPainter painter(&shape);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(QRect(QPoint(0, 0), pixmap.size()), colour);
    return shape;
}

QIcon toolbarIcon(const QString& name)
{
    return toolbarIconOn(QApplication::palette().color(QPalette::Window), name);
}

QIcon toolbarIconOn(const QColor& background, const QString& name, const QColor& chosen)
{
    QIcon icon(iconFile(background, name));
    if (chosen.isValid())
        icon.addFile(iconFile(chosen, name), {}, QIcon::Selected);
    return icon;
}

QIcon toolbarIconIn(const QString& name, const QColor& colour)
{
    QFile file(iconFile(QApplication::palette().color(QPalette::Window), name));
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QString svg = QString::fromUtf8(file.readAll());
    static const QRegularExpression firstFill(QStringLiteral("fill=\"#[0-9a-fA-F]{6}\""));
    const QRegularExpressionMatch match = firstFill.match(svg);
    if (!match.hasMatch())
        return {};
    svg.replace(match.capturedStart(), match.capturedLength(),
                QStringLiteral("fill=\"%1\" fill-opacity=\"%2\"").arg(colour.name(QColor::HexRgb)).arg(colour.alphaF()));
    return QIcon(new SvgTextIconEngine(svg.toUtf8()));
}

} // namespace chrono
