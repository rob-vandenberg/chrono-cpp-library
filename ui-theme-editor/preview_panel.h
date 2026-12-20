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

#include <QWidget>

class QSettings;

// --- Version ------------------------------------------------------------
// preview_panel.h 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: The splitter bar and the handle bar are the library's preview panel part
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

// The content with the preview panel at its right, in the library's preview panel part; whether it is open and its
// width are kept in `settings` under `key`. The window leaves its right margin of 12 pixels free beside it.
QWidget* withPreview(QWidget* content, QSettings& settings, const QString& key);
