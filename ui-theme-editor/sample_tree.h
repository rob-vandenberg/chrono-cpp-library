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

#include <QAbstractButton>
#include <QHeaderView>
#include <QStyledItemDelegate>
#include <QTreeWidget>

// --- Version ------------------------------------------------------------
// sample_tree.h 3.1.35

// --- Version history ----------------------------------------------------
// v3.1.35: A group row's indent in the group row background
// v3.1.13: Initial release: the tree of the sample windows, with group rows, grey rows and the header toggle

// The button at the left end of the header that expands or collapses every group: the header's colours, its arrows
// the icon colour, the outline of the focus under the mouse.
class HeaderToggle : public QAbstractButton
{
public:
    HeaderToggle(QTreeView* tree, QHeaderView* header);

protected:
    void paintEvent(QPaintEvent* event) override;
    bool event(QEvent* event) override;

private:
    QTreeView* m_tree;
    bool m_expanded = true;
};

// A header whose first section starts after the toggle.
class ToggleHeader : public QHeaderView
{
public:
    explicit ToggleHeader(QTreeView* tree);
    int toggleWidth() const;

protected:
    void paintSection(QPainter* painter, const QRect& rect, int logicalIndex) const override;
    void resizeEvent(QResizeEvent* event) override;

private:
    HeaderToggle* m_toggle;
};

// Group rows in bold on their own background; a row marked grey in the secondary text colour.
class SampleRowsDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    static constexpr int greyRole = Qt::UserRole + 1;

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
};

// The tree of a sample window, filled with sample rows; with tick boxes for the Settings window.
class SampleTree : public QTreeWidget
{
public:
    explicit SampleTree(bool withTickBoxes, QWidget* parent = nullptr);

protected:
    // A group row's indent in the group row background too, as the rest of the row.
    void drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const override;
};
