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

class QAbstractButton;
class QScrollArea;
class QSettings;

// --- Version ------------------------------------------------------------
// c_preview_panel.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v4.0.68: The room of a panel that follows its page is not in the size its window keeps (D-061)
// v4.0.67: keepWindowWidth(): a panel that leaves its window as wide as it is (D-059)
// v3.1.15: As Chrono IP Scanner's pane: a switch shared by several panels, the handle bar right of the list, the window
//          given back its room when dragged shut, opened outward at start, the room following a page of Settings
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

// A list with its preview panel at the right, as the Details pane of Chrono IP Scanner: the splitter between them, and
// the handle bar in the margin the window's layout leaves right of the list. A switch (a checkable button, such as a
// round (i)) opens and closes it; several panels may share one switch, each opens and closes with it. The panel opens
// outward: the window grows to the right by its width, moves left when the screen has no room there, and only the rest
// is taken from the list; closing, or dragging the splitter shut, makes the window narrower again and never moves it
// back. Open or closed, and its width in lines of text, are kept in `settings` under `key` ("<key>-open", "<key>-width").
// Put splitter() in `section`'s layout, which leaves 12 pixels free right of it for the handle bar; in a page that
// scrolls, the handle bar stands right of the scroll area.
class CPreviewPanel : public QObject
{
    Q_OBJECT

public:
    // `button` is the switch; without one the panel has its own, opened and closed by the handle bar alone.
    CPreviewPanel(QWidget* section, QWidget* list, QWidget* panel, QAbstractButton* button, QSettings& settings,
                  const QString& key, bool openAtFirst = false);
    ~CPreviewPanel() override;

    CPreviewSplitter* splitter() const;
    CPreviewHandleBar* handleBar() const;
    QAbstractButton* button() const;
    bool isOpen() const;
    void setOpen(bool open);
    // How much wider the window stands because of an open panel, and whether a panel has widened it.
    static int extraWidth(const QWidget* window);
    static bool widensWindow(const QWidget* window);
    // In a window of pages: the room comes and goes as the section is shown and hidden (a Preferences window).
    void followSection();
    // The panel never changes the width or the place of its window: it takes its room from the list, and gives it back (D-059).
    void keepWindowWidth();
    // The panel at the width kept for it, when open: another panel on the same switch may have set it (another tab).
    void showKeptWidth();

signals:
    void openChanged(bool open);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void show(bool open);
    // Open at this width outward, as far as the screen allows; again with the panel open it only adjusts.
    void openInside(int wanted);
    void openOutward(int wanted);
    // The window as wide as without the panel, where it stands now.
    void giveBackRoom();
    // The window is so much wider because of the panel.
    void setExtra(int extra);
    // The list's width before the panel took any room from it.
    int contentWidth() const;
    // The sizes the window's growth asked for, once the splitter has the width.
    void applyPlan();
    void activateLayouts();
    void keepExtra();
    void refreshExtra();
    // The switch set to what the panel already is, without this panel following it.
    void setButton(bool open);
    void placeHandleBar();
    int width() const;

    QWidget* m_section;
    QSettings& m_settings;
    QString m_openKey;
    QString m_widthKey;
    QAbstractButton* m_button;
    QWidget* m_panel;
    CPreviewSplitter* m_splitter;
    QPointer<CPreviewHandleBar> m_handleBar;
    bool m_quiet = false;              // the switch is being set to match the panel
    QPointer<QScrollArea> m_area;      // the page the section scrolls in, once it is in the window
    bool m_shown = false;              // opened or closed as it was left, once the list had its width
    bool m_followsSection = false;
    bool m_keepsWindowWidth = false;
    int m_openedAt = -1;               // the splitter's width the panel opened at
    int m_plannedSplit = -1;           // the splitter's width the growth waits for, and the list's width then
    int m_plannedList = 0;
};
