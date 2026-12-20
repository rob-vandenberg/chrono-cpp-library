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

#include <QList>
#include <QMainWindow>

class CPreviewPanel;
class QAction;
class QHBoxLayout;
class QSettings;
class QTabWidget;
class QToolButton;

// --- Version ------------------------------------------------------------
// sample_main_window.h 3.1.15

// --- Version history ----------------------------------------------------
// v3.1.15: The round (i) and View > Show details open the preview panel on both tabs, 12 pixels round the list
// v3.1.14: The library's preview panel; keeps its size and place
// v3.1.13: Initial release: the sample main window of the UI Theme Editor

// A main window with every element a Chrono program's main window has, in the colours being edited. As Chrono IP
// Scanner's: the round (i) at the far right of the tab bar, View > Show details and the handle bar beside the list are
// one switch of the preview panel on both tabs; the list stands 12 pixels from the tab page's frame on every side.
class SampleMainWindow : public QMainWindow
{
public:
    // Its size and place, and its preview panel, are kept in `settings`.
    explicit SampleMainWindow(QSettings& settings, QWidget* parent = nullptr);

    QTabWidget* tabs() const;
    QToolButton* detailsButton() const;
    QAction* showDetails() const;
    CPreviewPanel* previewPanel(int tab) const;

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QWidget* makeTabs(QSettings& settings);
    QRect tabPane() const;
    void placeLists();

    QTabWidget* m_tabs = nullptr;
    QToolButton* m_detailsButton = nullptr;
    QAction* m_showDetails = nullptr;
    QList<CPreviewPanel*> m_panels;
    QList<QHBoxLayout*> m_pageLayouts;
};
