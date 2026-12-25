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
#include "chrono/look/scaled_style.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QFile>
#include <QHash>
#include <QIconEngine>
#include <QPainter>
#include <QPalette>
#include <QPointer>
#include <QRegularExpression>
#include <QSvgRenderer>
#include <QWidget>

// --- Version ------------------------------------------------------------
// toolbar_icon.cpp 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: Two kinds of high contrast and Custom (D-084)
// v4.0.63: An icon that follows the background it stands on (D-055)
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

// The colours a widget is painted with, or none where nothing of the library's style is in use.
const ColourTable* tableOf(const QWidget* widget)
{
    const auto* own = widget != nullptr ? qobject_cast<const ScaledStyle*>(widget->style()) : nullptr;
    const auto* style = own != nullptr ? own : qobject_cast<const ScaledStyle*>(QApplication::style());
    return style != nullptr ? &style->colours() : nullptr;
}

// An icon that chooses its dark or light version every time it is asked for (toolbarIconFor).
class FollowingIconEngine : public QIconEngine
{
public:
    FollowingIconEngine(const QWidget* widget, ColourRole background, QString name, std::optional<ColourRole> backgroundWhenOn)
        : m_widget(widget)
        , m_background(background)
        , m_name(std::move(name))
        , m_backgroundWhenOn(backgroundWhenOn)
    {
    }

    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override
    {
        painter->drawPixmap(rect, scaledPixmap(rect.size(), mode, state, painter->device()->devicePixelRatioF()));
    }

    QIconEngine* clone() const override { return new FollowingIconEngine(*this); }

    QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override
    {
        return scaledPixmap(size, mode, state, 1.0);
    }

    QPixmap scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State state, qreal scale) override
    {
        const ColourTable* colours = tableOf(m_widget);
        if (colours == nullptr)
            return fileIcon(iconFile(QApplication::palette().color(QPalette::Window), m_name)).pixmap(size, scale, mode);
        const ColourRole role = state == QIcon::On ? m_backgroundWhenOn.value_or(m_background) : m_background;
        const QPixmap picture = fileIcon(iconFile(seen(*colours, role), m_name)).pixmap(size, scale);
        // In the disabled text colour of its own window, not of the program's.
        return mode == QIcon::Disabled ? disabledIconPixmap(picture, colours->colour(ColourRole::TextDisabled)) : picture;
    }

private:
    // One per file, so that painting does not read the file again.
    static QIcon fileIcon(const QString& file)
    {
        static QHash<QString, QIcon> icons;
        if (!icons.contains(file))
            icons.insert(file, QIcon(file));
        return icons.value(file);
    }

    // A colour with opacity as it is seen, over the window's background.
    static QColor seen(const ColourTable& colours, ColourRole role)
    {
        const QColor colour = colours.colour(role);
        const QColor under = colours.colour(ColourRole::WindowBackground);
        const auto mix = [&](int above, int below) { return qRound(above * colour.alphaF() + below * (1 - colour.alphaF())); };
        return {mix(colour.red(), under.red()), mix(colour.green(), under.green()), mix(colour.blue(), under.blue())};
    }

    QPointer<const QWidget> m_widget;
    ColourRole m_background;
    QString m_name;
    std::optional<ColourRole> m_backgroundWhenOn;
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

QIcon toolbarIconFor(const QWidget* widget, ColourRole background, const QString& name, std::optional<ColourRole> backgroundWhenOn)
{
    return QIcon(new FollowingIconEngine(widget, background, name, backgroundWhenOn));
}

QIcon messageIcon(MessageKind kind, const ColourTable& colours)
{
    const QColor sign = colours.isHighContrast() ? colours.colour(ColourRole::WindowBackground) : QColor();
    const auto drawn = [&](const char* name, BaseColour colour) { return toolbarIconIn(QLatin1String(name), colours.base(colour), sign); };
    switch (kind) {
    case MessageKind::Information: return drawn("message-information", BaseColour::Information);
    case MessageKind::Question: return drawn("message-question", BaseColour::Question);
    case MessageKind::Success: return drawn("message-success", BaseColour::Success);
    case MessageKind::Warning: return drawn("message-warning", BaseColour::Warning);
    case MessageKind::Critical: return drawn("message-critical", BaseColour::Critical);
    }
    return {};
}

QIcon toolbarIconIn(const QString& name, const QColor& colour, const QColor& sign)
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
    if (sign.isValid()) {
        static const QRegularExpression stroke(QStringLiteral("stroke=\"#[0-9a-fA-F]{6}\""));
        svg.replace(stroke, QStringLiteral("stroke=\"%1\"").arg(sign.name(QColor::HexRgb)));
    }
    return QIcon(new SvgTextIconEngine(svg.toUtf8()));
}

} // namespace chrono
