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


#include "preview_panel.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QPainter>
#include <QPainterPath>
#include <QTableWidget>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// preview_panel.cpp 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: Initial release: the preview panel of the sample windows, its splitter bar and its handle bar

using chrono::ColourRole;
using chrono::coloursOf;
using chrono::scaledSize;

RoleText::RoleText(const QString& text, ColourRole role, QWidget* parent)
    : QWidget(parent)
    , m_text(text)
    , m_role(role)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

void RoleText::setBold(bool bold)
{
    QFont bolder = font();
    bolder.setBold(bold);
    setFont(bolder);
}

void RoleText::setUnderlined(bool underlined)
{
    QFont lined = font();
    lined.setUnderline(underlined);
    setFont(lined);
}

void RoleText::setWrapped(bool wrapped)
{
    m_wrapped = wrapped;
    QSizePolicy policy = sizePolicy();
    policy.setHeightForWidth(wrapped);
    setSizePolicy(policy);
    updateGeometry();
}

QSize RoleText::sizeHint() const
{
    const QFontMetrics metrics(font());
    if (m_wrapped)
        return {metrics.averageCharWidth() * 30, heightForWidth(metrics.averageCharWidth() * 30)};
    return {metrics.horizontalAdvance(m_text), metrics.height()};
}

bool RoleText::hasHeightForWidth() const
{
    return m_wrapped;
}

int RoleText::heightForWidth(int width) const
{
    return QFontMetrics(font()).boundingRect(QRect(0, 0, width, 100000), Qt::TextWordWrap, m_text).height();
}

void RoleText::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setPen(coloursOf(this).colour(m_role));
    painter.drawText(rect(), Qt::AlignLeft | Qt::AlignTop | (m_wrapped ? Qt::TextWordWrap : 0), m_text);
}

namespace {

RoleText* text(const QString& words, ColourRole role, QWidget* parent, bool bold = false)
{
    auto* line = new RoleText(words, role, parent);
    line->setBold(bold);
    return line;
}

} // namespace

PreviewPanel::PreviewPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* column = new QVBoxLayout(this);
    column->setContentsMargins(scaledSize(12), scaledSize(12), scaledSize(12), scaledSize(12));
    column->setSpacing(scaledSize(6));
    auto* title = text(QStringLiteral("192.0.2.20"), ColourRole::Text, this, true);
    QFont larger = title->font();
    larger.setPointSizeF(larger.pointSizeF() * 1.3);
    title->setFont(larger);
    column->addWidget(title);
    column->addWidget(text(QStringLiteral("Printer in the hall, answered 2 minutes ago"), ColourRole::TextSecondary, this));
    column->addSpacing(scaledSize(6));
    column->addWidget(text(QStringLiteral("Details"), ColourRole::Text, this, true));
    auto* values = new QGridLayout;
    values->setHorizontalSpacing(scaledSize(12));
    const QList<QPair<QString, QString>> rows{{QStringLiteral("Name"), QStringLiteral("hall-printer")},
                                              {QStringLiteral("Address"), QStringLiteral("192.0.2.20")},
                                              {QStringLiteral("Answer time"), QStringLiteral("4 ms")}};
    for (int i = 0; i < rows.size(); ++i) {
        values->addWidget(text(rows.at(i).first, ColourRole::Text, this, true), i, 0);
        values->addWidget(text(rows.at(i).second, ColourRole::Text, this), i, 1);
    }
    values->setColumnStretch(1, 1);
    column->addLayout(values);
    auto* explanation = text(QStringLiteral("The answer time is how long the device took to answer the last check. "
                                            "A device that does not answer is shown in grey."),
                             ColourRole::TextSecondary, this);
    explanation->setWrapped(true);
    column->addWidget(explanation);
    auto* link = text(QStringLiteral("Open the device's web page"), ColourRole::TextLink, this);
    link->setUnderlined(true);
    link->setCursor(Qt::PointingHandCursor);
    column->addWidget(link);
    auto* visited = text(QStringLiteral("Help on answer times (visited)"), ColourRole::TextVisited, this);
    visited->setUnderlined(true);
    column->addWidget(visited);
    column->addWidget(text(QStringLiteral("Port 21 is open: files are sent without a password"), ColourRole::MessageDanger, this));
    column->addSpacing(scaledSize(6));
    column->addWidget(text(QStringLiteral("Open ports"), ColourRole::Text, this, true));
    auto* table = new QTableWidget(3, 2, this);
    table->setHorizontalHeaderLabels({QStringLiteral("Port"), QStringLiteral("Service")});
    const QStringList ports{QStringLiteral("80"), QStringLiteral("443"), QStringLiteral("631")};
    const QStringList services{QStringLiteral("Web page"), QStringLiteral("Secure web page"), QStringLiteral("Printing")};
    for (int i = 0; i < ports.size(); ++i) {
        table->setItem(i, 0, new QTableWidgetItem(ports.at(i)));
        table->setItem(i, 1, new QTableWidgetItem(services.at(i)));
    }
    table->verticalHeader()->hide();
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    column->addWidget(table);
    column->addStretch();
    setMinimumWidth(scaledSize(220));
}

void PreviewPanel::paintEvent(QPaintEvent*)
{
    QPainter(this).fillRect(rect(), coloursOf(this).colour(ColourRole::FieldBackground));
}

void PreviewSplitterHandle::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    const chrono::ColourTable& colours = coloursOf(this);
    painter.fillRect(rect(), colours.colour(ColourRole::SplitterBar));
    // The grip: five dots in the middle.
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(colours.colour(ColourRole::WindowSeparator));
    const qreal dot = scaledSize(3);
    const qreal step = scaledSize(6);
    const QPointF middle = QRectF(rect()).center();
    for (int i = -2; i <= 2; ++i)
        painter.drawEllipse(QPointF(middle.x(), middle.y() + i * step), dot / 2, dot / 2);
}

PreviewSplitter::PreviewSplitter(QWidget* parent)
    : QSplitter(Qt::Horizontal, parent)
{
    setHandleWidth(scaledSize(8));
    setChildrenCollapsible(false);
}

QSplitterHandle* PreviewSplitter::createHandle()
{
    return new PreviewSplitterHandle(orientation(), this);
}

PreviewToggle::PreviewToggle(QWidget* panel, QWidget* parent)
    : QAbstractButton(parent)
    , m_panel(panel)
{
    setToolTip(QStringLiteral("Show or hide the preview"));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    setAttribute(Qt::WA_Hover);
    connect(this, &QAbstractButton::clicked, this, [this] {
        m_panel->setVisible(!m_panel->isVisible());
        update();
    });
}

QSize PreviewToggle::sizeHint() const
{
    return {scaledSize(14), scaledSize(60)};
}

void PreviewToggle::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const chrono::ColourTable& colours = coloursOf(this);
    const QRectF outline = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    painter.setPen(QPen(underMouse() ? colours.colour(ColourRole::FocusRing) : colours.colour(ColourRole::ButtonBorder), 1));
    painter.setBrush(isDown() ? colours.colour(ColourRole::ButtonPressed) : colours.colour(ColourRole::ButtonBackground));
    painter.drawRoundedRect(outline, scaledSize(3), scaledSize(3));
    // The arrow points where the panel goes: right to hide it, left to show it.
    const qreal size = scaledSize(4);
    const QPointF middle = outline.center();
    const qreal direction = m_panel->isVisible() ? 1 : -1;
    QPainterPath arrow;
    arrow.moveTo(middle.x() - direction * size / 2, middle.y() - size);
    arrow.lineTo(middle.x() + direction * size / 2, middle.y());
    arrow.lineTo(middle.x() - direction * size / 2, middle.y() + size);
    arrow.closeSubpath();
    painter.setPen(Qt::NoPen);
    painter.setBrush(colours.colour(ColourRole::Icon));
    painter.drawPath(arrow);
}

void PreviewToggle::enterEvent(QEnterEvent* event)
{
    update();
    QAbstractButton::enterEvent(event);
}

void PreviewToggle::leaveEvent(QEvent* event)
{
    update();
    QAbstractButton::leaveEvent(event);
}

QWidget* withPreview(QWidget* content, QWidget* parent)
{
    auto* whole = new QWidget(parent);
    auto* row = new QHBoxLayout(whole);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(0);
    auto* splitter = new PreviewSplitter(whole);
    auto* panel = new PreviewPanel(splitter);
    splitter->addWidget(content);
    splitter->addWidget(panel);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 1);
    row->addWidget(splitter, 1);
    row->addWidget(new PreviewToggle(panel, whole));
    return whole;
}
