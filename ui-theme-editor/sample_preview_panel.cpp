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


#include "sample_preview_panel.h"

#include "element_roles.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"
#include "chrono/preview_panel/c_preview_panel.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QPainter>
#include <QTableWidget>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// sample_preview_panel.cpp 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: Files with clear names and places (D-076)
// v3.1.42: The Open ports table selects whole rows (D-031)
// v3.1.36: The names of the details text and panel, for the Clicked item view
// v3.1.35: The sample panel in the preview background
// v3.1.15: withPreview gives the panel in a section of its own, on a switch that may be shared
// v3.1.14: The splitter bar and the handle bar are the library's preview panel part; click to find
// v3.1.13: Initial release: the preview panel of the sample windows, its splitter bar and its handle bar

using chrono::ColourRole;
using chrono::coloursOf;
using chrono::scaledSize;

RoleText::RoleText(const QString& text, ColourRole role, QWidget* parent)
    : QWidget(parent)
    , m_text(text)
    , m_role(role)
{
    giveColourRoles(this, {role}, QStringLiteral("Details text"));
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

SamplePreviewPanel::SamplePreviewPanel(QWidget* parent)
    : QWidget(parent)
{
    giveColourRoles(this, {ColourRole::PreviewBackground}, QStringLiteral("Details panel"));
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
    table->setObjectName(QStringLiteral("openPorts"));
    // A row is a row: a click selects the whole row, one row at a time (D-031).
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->verticalHeader()->hide();
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    column->addWidget(table);
    column->addStretch();
    setMinimumWidth(scaledSize(220));
}

void SamplePreviewPanel::paintEvent(QPaintEvent*)
{
    QPainter(this).fillRect(rect(), coloursOf(this).colour(ColourRole::PreviewBackground));
}

CPreviewPanel* withPreview(QWidget* content, QSettings& settings, const QString& key, QAbstractButton* button)
{
    auto* section = new QWidget;
    auto* row = new QHBoxLayout(section);
    row->setContentsMargins(0, 0, 0, 0);
    auto* preview = new CPreviewPanel(section, content, new SamplePreviewPanel, button, settings, key, true);
    row->addWidget(preview->splitter(), 1);
    return preview;
}
