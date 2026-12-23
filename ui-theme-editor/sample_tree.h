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
// sample_tree.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v3.1.45: The header toggle is on or off, in the alternate header colours while it is on (D-034)
// v3.1.40: The tree of the sample main window is a fixed showcase (D-029)
// v3.1.35: A group row's indent in the group row background
// v3.1.13: Initial release: the tree of the sample windows, with group rows, grey rows and the header toggle

// The button at the left end of the header that expands or collapses every group: the header's colours while it
// is off, the alternate ones while it is on, the outline of the focus under the mouse. On is collapsed (D-034).
class HeaderToggle : public QAbstractButton
{
public:
    HeaderToggle(QTreeView* tree, QHeaderView* header);

protected:
    void paintEvent(QPaintEvent* event) override;
    bool event(QEvent* event) override;

private:
    // Names its colours for click to find; those after the next click are framed (D-028).
    void nameColours();

    QTreeView* m_tree;
    bool m_on = false;
};

// A header whose first section starts after the toggle.
class ToggleHeader : public QHeaderView
{
public:
    explicit ToggleHeader(QTreeView* tree);
    int toggleWidth() const;
    HeaderToggle* toggle() const { return m_toggle; }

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

// The tree of a sample window, filled with sample rows; with tick boxes for the Preferences window.
// Without tick boxes it is the fixed showcase of the sample main window (D-029): five selected rows, one of them always
// the blue focused row, and nothing a click or a key changes; a click only shows colours.
class SampleTree : public QTreeWidget
{
public:
    explicit SampleTree(bool withTickBoxes, QWidget* parent = nullptr);

    // The devices of the showcase: all of them and the answering ones, as the status bar counts them.
    static constexpr int answeringDevices = 19;
    static constexpr int devices = answeringDevices + 2;

    // Whether the tree is the fixed showcase.
    bool isFixed() const { return m_fixed; }
    // The row that is always blue in the showcase; invalid in a tree that is not fixed.
    QModelIndex blueRow() const { return m_blue; }

protected:
    // A group row's indent in the group row background too, as the rest of the row.
    void drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const override;
    // In the showcase a click or a key changes nothing.
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    bool m_fixed = false;
    QPersistentModelIndex m_blue;
};
