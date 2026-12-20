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

#include <QAbstractButton>
#include <QSplitter>
#include <QSplitterHandle>
#include <QWidget>

// --- Version ------------------------------------------------------------
// preview_panel.h 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: Initial release: the preview panel of the sample windows, its splitter bar and its handle bar

// A line of words in the colour of a role, painted from the colours of its window, so a change shows at once.
class RoleText : public QWidget
{
public:
    RoleText(const QString& text, chrono::ColourRole role, QWidget* parent = nullptr);
    void setBold(bool bold);
    void setUnderlined(bool underlined);
    void setWrapped(bool wrapped);

    QSize sizeHint() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_text;
    chrono::ColourRole m_role;
    bool m_wrapped = false;
};

// The panel at the right of a window: a title, a grey subtitle, labels with values, headings, grey explanation, links
// and a small table with a header, on the background of a field or list.
class PreviewPanel : public QWidget
{
public:
    explicit PreviewPanel(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
};

// The full-height bar between the window's content and the panel, with its grip dots.
class PreviewSplitterHandle : public QSplitterHandle
{
public:
    using QSplitterHandle::QSplitterHandle;

protected:
    void paintEvent(QPaintEvent* event) override;
};

class PreviewSplitter : public QSplitter
{
public:
    explicit PreviewSplitter(QWidget* parent = nullptr);

protected:
    QSplitterHandle* createHandle() override;
};

// The handle bar at the right edge, which expands and collapses the panel: a button colour, its arrow the icon colour.
class PreviewToggle : public QAbstractButton
{
public:
    explicit PreviewToggle(QWidget* panel, QWidget* parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QWidget* m_panel;
};

// The content with the preview panel at its right, the splitter bar between them and the handle bar at the edge.
QWidget* withPreview(QWidget* content, QWidget* parent = nullptr);
