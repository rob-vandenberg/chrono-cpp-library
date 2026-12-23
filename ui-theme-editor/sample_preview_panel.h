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

class CPreviewPanel;
class QAbstractButton;
class QSettings;

// --- Version ------------------------------------------------------------
// sample_preview_panel.h 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: Files with clear names and places (D-076)
// v3.1.15: withPreview gives the panel in a section of its own, on a switch that may be shared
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
class SamplePreviewPanel : public QWidget
{
public:
    explicit SamplePreviewPanel(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
};

// The content with the preview panel at its right, in the library's preview panel part, in a section of its own:
// panel->splitter()->parentWidget(), whose layout holds the splitter. `button` is the switch, which several panels may
// share; without one the handle bar alone opens and closes it. Whether it is open and its width are kept in `settings`
// under `key`; it is open at the first start, so its colours show.
CPreviewPanel* withPreview(QWidget* content, QSettings& settings, const QString& key, QAbstractButton* button = nullptr);
