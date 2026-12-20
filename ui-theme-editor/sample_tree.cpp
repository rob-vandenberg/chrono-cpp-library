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


#include "sample_tree.h"

#include "element_roles.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"

#include <QEvent>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>

// --- Version ------------------------------------------------------------
// sample_tree.cpp 3.1.36

// --- Version history ----------------------------------------------------
// v3.1.36: The name of the expand and collapse button, for the Clicked item view
// v3.1.35: A group row's indent in the group row background
// v3.1.19: One row stays selected; a click does not change the selection
// v3.1.14: Click to find: the header toggle names its colours
// v3.1.13: Initial release: the tree of the sample windows, with group rows, grey rows and the header toggle

using chrono::ColourRole;
using chrono::coloursOf;
using chrono::scaledSize;

HeaderToggle::HeaderToggle(QTreeView* tree, QHeaderView* header)
    : QAbstractButton(header)
    , m_tree(tree)
{
    giveColourRoles(this, {ColourRole::HeaderTop, ColourRole::HeaderBottom, ColourRole::HeaderBorder, ColourRole::FocusRing,
                           ColourRole::Icon},
                    QStringLiteral("Expand and collapse button"));
    setToolTip(QStringLiteral("Expand or collapse every group"));
    setAttribute(Qt::WA_Hover);
    connect(this, &QAbstractButton::clicked, this, [this] {
        m_expanded = !m_expanded;
        if (m_expanded)
            m_tree->expandAll();
        else
            m_tree->collapseAll();
    });
}

bool HeaderToggle::event(QEvent* event)
{
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave)
        update();
    return QAbstractButton::event(event);
}

void HeaderToggle::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    const chrono::ColourTable& colours = coloursOf(this);
    QLinearGradient gradient(0, 0, 0, height());
    gradient.setColorAt(0, colours.colour(ColourRole::HeaderTop));
    gradient.setColorAt(1, colours.colour(ColourRole::HeaderBottom));
    painter.fillRect(rect(), gradient);
    painter.setPen(QPen(colours.colour(ColourRole::HeaderBorder), 1));
    painter.drawLine(QPointF(width() - 0.5, 0), QPointF(width() - 0.5, height()));
    painter.drawLine(QPointF(0, height() - 0.5), QPointF(width(), height() - 0.5));
    painter.setRenderHint(QPainter::Antialiasing);
    if (underMouse()) {
        painter.setPen(QPen(colours.colour(ColourRole::FocusRing), 1));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(QRectF(rect()).adjusted(1.5, 1.5, -1.5, -1.5), 2, 2);
    }
    // An arrow up and an arrow down.
    const qreal size = scaledSize(3);
    const QPointF middle = QRectF(rect()).center();
    QPainterPath arrows;
    arrows.moveTo(middle.x() - size, middle.y() - size / 2);
    arrows.lineTo(middle.x(), middle.y() - size * 1.5);
    arrows.lineTo(middle.x() + size, middle.y() - size / 2);
    arrows.closeSubpath();
    arrows.moveTo(middle.x() - size, middle.y() + size / 2);
    arrows.lineTo(middle.x(), middle.y() + size * 1.5);
    arrows.lineTo(middle.x() + size, middle.y() + size / 2);
    arrows.closeSubpath();
    painter.setPen(Qt::NoPen);
    painter.setBrush(colours.colour(ColourRole::Icon));
    painter.drawPath(arrows);
}

ToggleHeader::ToggleHeader(QTreeView* tree)
    : QHeaderView(Qt::Horizontal, tree)
    , m_toggle(new HeaderToggle(tree, this))
{
    setSectionsClickable(true);
    setStretchLastSection(true);
    setSortIndicatorShown(true);
}

int ToggleHeader::toggleWidth() const
{
    return height();
}

void ToggleHeader::paintSection(QPainter* painter, const QRect& rect, int logicalIndex) const
{
    if (visualIndex(logicalIndex) == 0)
        QHeaderView::paintSection(painter, rect.adjusted(toggleWidth(), 0, 0, 0), logicalIndex);
    else
        QHeaderView::paintSection(painter, rect, logicalIndex);
}

void ToggleHeader::resizeEvent(QResizeEvent* event)
{
    QHeaderView::resizeEvent(event);
    m_toggle->setGeometry(0, 0, toggleWidth(), height());
}

void SampleRowsDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
    QStyleOptionViewItem look(option);
    const chrono::ColourTable& colours = coloursOf(option.widget);
    const bool isGroup = !index.parent().isValid() && index.model()->hasChildren(index);
    if (isGroup) {
        look.font.setBold(true);
        if ((option.state & QStyle::State_Selected) == 0)
            painter->fillRect(option.rect, colours.colour(ColourRole::GroupRowBackground));
    }
    if (index.data(greyRole).toBool())
        look.palette.setColor(QPalette::Text, colours.colour(ColourRole::TextSecondary));
    QStyledItemDelegate::paint(painter, look, index);
}

void SampleTree::drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const
{
    const bool isGroup = !index.parent().isValid() && model()->hasChildren(index);
    if (isGroup && !selectionModel()->isSelected(index))
        painter->fillRect(rect, coloursOf(this).colour(ColourRole::GroupRowBackground));
    QTreeWidget::drawBranches(painter, rect, index);
}

namespace {

QTreeWidgetItem* group(QTreeWidget* tree, const QString& name, bool withTickBox)
{
    auto* item = new QTreeWidgetItem(tree, {name});
    item->setFirstColumnSpanned(true);
    if (withTickBox)
        item->setCheckState(0, Qt::PartiallyChecked);
    return item;
}

QTreeWidgetItem* row(QTreeWidgetItem* parent, const QStringList& texts, bool grey, bool withTickBox, bool ticked)
{
    auto* item = new QTreeWidgetItem(parent, texts);
    for (int column = 0; column < texts.size(); ++column)
        item->setData(column, SampleRowsDelegate::greyRole, grey);
    if (withTickBox)
        item->setCheckState(0, ticked ? Qt::Checked : Qt::Unchecked);
    return item;
}

} // namespace

SampleTree::SampleTree(bool withTickBoxes, QWidget* parent)
    : QTreeWidget(parent)
{
    setHeader(new ToggleHeader(this));
    setItemDelegate(new SampleRowsDelegate(this));
    setAlternatingRowColors(true);
    setUniformRowHeights(true);
    if (withTickBoxes) {
        setHeaderLabels({QStringLiteral("Service"), QStringLiteral("Port")});
        QTreeWidgetItem* web = group(this, QStringLiteral("Web"), true);
        QTreeWidgetItem* chosen = row(web, {QStringLiteral("Web page"), QStringLiteral("80")}, false, true, true);
        setCurrentItem(chosen);
        row(web, {QStringLiteral("Secure web page"), QStringLiteral("443")}, false, true, false);
        QTreeWidgetItem* files = group(this, QStringLiteral("Files"), true);
        row(files, {QStringLiteral("Shared folders"), QStringLiteral("445")}, false, true, true);
        row(files, {QStringLiteral("File transfer (not in use)"), QStringLiteral("21")}, true, true, false);
    } else {
        setHeaderLabels({QStringLiteral("Address"), QStringLiteral("Name"), QStringLiteral("Answer time")});
        QTreeWidgetItem* online = group(this, QStringLiteral("Answering"), false);
        row(online, {QStringLiteral("192.0.2.1"), QStringLiteral("router"), QStringLiteral("1 ms")}, false, false, false);
        QTreeWidgetItem* chosen = row(online, {QStringLiteral("192.0.2.20"), QStringLiteral("hall-printer"),
                                               QStringLiteral("4 ms")}, false, false, false);
        for (int i = 30; i < 70; ++i)
            row(online, {QStringLiteral("192.0.2.%1").arg(i), QStringLiteral("laptop-%1").arg(i), QStringLiteral("%1 ms").arg(i % 7 + 2)}, false, false, false);
        QTreeWidgetItem* offline = group(this, QStringLiteral("Not answering"), false);
        row(offline, {QStringLiteral("192.0.2.80"), QStringLiteral("old-phone"), QStringLiteral("-")}, true, false, false);
        row(offline, {QStringLiteral("192.0.2.81"), QStringLiteral("tv"), QStringLiteral("-")}, true, false, false);
        setSortingEnabled(true);
        sortByColumn(0, Qt::AscendingOrder);
        setCurrentItem(chosen);
    }
    // One row stays selected: a click shows the colours of a row, it does not change which row is selected.
    setSelectionMode(QAbstractItemView::NoSelection);
    expandAll();
    for (int column = 0; column < columnCount(); ++column)
        resizeColumnToContents(column);
    setColumnWidth(0, columnWidth(0) + scaledSize(40));
}
