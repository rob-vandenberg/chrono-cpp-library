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

#include <QPoint>
#include <QPointer>
#include <QSplitter>
#include <QString>

class QSettings;

// --- Version ------------------------------------------------------------
// c_preview_panel.h 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: Initial release: the preview panel beside a list, as in Chrono IP Scanner

// The bar between a list and its preview panel: 8 pixels wide at 100%, in the splitter bar colour, with five round
// dots in its middle in the splitter grip colour. Dragged all the way to the right, it closes the panel.
class CPreviewSplitter : public QSplitter
{
    Q_OBJECT

public:
    explicit CPreviewSplitter(QWidget* parent = nullptr);

protected:
    QSplitterHandle* createHandle() override;
};

// The handle bar in the window's 12-pixel right margin, beside the list: a tab 10 pixels wide with 1 pixel free on each
// side, two lines of text tall, in the middle of the list's height. Its triangle points right while the panel is closed
// (a click opens it) and left while it is open (a click closes it). It is clicked only, never dragged.
class CPreviewHandleBar : public QWidget
{
    Q_OBJECT

public:
    explicit CPreviewHandleBar(QWidget* parent = nullptr);

    void setPanelOpen(bool open);
    bool isPanelOpen() const;
    // The tab, in the handle bar's own coordinates.
    QRect tab() const;

signals:
    void clicked();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void changeEvent(QEvent* event) override;

private:
    QPoint m_pressAt{-1, -1};
    bool m_panelOpen = false;
};

// A list with its preview panel at the right: the splitter between them, and the handle bar in the window's right
// margin. The panel opens outward: the window grows wider by the panel, and narrower again when it closes. Whether it is
// open, and its width in lines of text, are kept in `settings` under `key` ("<key>-open", "<key>-width"). Put
// widget() in a layout that leaves the window's right margin of 12 pixels free beside it.
class CPreviewPanel : public QObject
{
    Q_OBJECT

public:
    CPreviewPanel(QWidget* list, QWidget* panel, QSettings& settings, const QString& key, bool openAtFirst = false,
                  QObject* parent = nullptr);

    QWidget* widget() const;
    CPreviewHandleBar* handleBar() const;
    bool isOpen() const;
    void setOpen(bool open);

signals:
    void openChanged(bool open);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    int keptWidth() const;
    void keepWidth();
    void placeHandleBar();
    void applyPlan();
    void openOutward();
    void close();

    QWidget* m_list;
    QWidget* m_panel;
    QSettings& m_settings;
    QString m_key;
    CPreviewSplitter* m_splitter;
    CPreviewHandleBar* m_handleBar;
    QPointer<QWidget> m_window;
    bool m_open = false;
    bool m_sized = false;
    int m_grown = 0;
    int m_plannedList = -1;
    int m_plannedSplit = -1;
};
