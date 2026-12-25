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


#include "chrono/preview_panel/c_preview_panel.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/role_background.h"
#include "chrono/look/window_colours.h"
#include "chrono/look/window_place.h"

#include <QAbstractButton>
#include <QCoreApplication>
#include <QEvent>
#include <QWindow>
#include <QLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QSplitterHandle>
#include <QToolButton>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_preview_panel.cpp 7.1.100

// --- Version history ----------------------------------------------------
// v7.1.100: The first time as wide as it is kept, also when the page gets wider or narrower while its window opens
// v7.0.85: The window is called Preferences (D-079)
// v4.0.68: The room of a panel that follows its page is not in the size its window keeps (D-061)
// v4.0.67: keepWindowWidth(): a panel that leaves its window as wide as it is (D-059)
// v3.1.35: The panel in the preview background
// v3.1.15: As Chrono IP Scanner's pane: a switch shared by several panels, the handle bar right of the list, the window
//          given back its room when dragged shut, opened outward at start, the room following a page of Settings
// v3.1.14: Initial release: the preview panel beside a list, as in Chrono IP Scanner

using chrono::ColourRole;
using chrono::coloursOf;
using chrono::scaledSize;

namespace {

constexpr int splitterWidth = 8; // pixels at 100%, where the mouse takes the bar
constexpr int marginWidth = 12;  // pixels at 100%: the window's right margin, where the handle bar stands
constexpr int besideTab = 1;     // pixels at 100% free left and right of the tab
constexpr int firstWidthInLines = 16;

class PreviewSplitterHandle : public QSplitterHandle
{
public:
    using QSplitterHandle::QSplitterHandle;

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        const chrono::ColourTable& colours = coloursOf(this);
        painter.fillRect(rect(), colours.colour(ColourRole::SplitterBar));
        painter.setRenderHint(QPainter::Antialiasing);
        const qreal dot = std::max(1.5, scaledSize(2) / 1.2);
        const qreal gap = dot * 2.5;
        painter.setPen(Qt::NoPen);
        painter.setBrush(colours.colour(ColourRole::SplitterGrip));
        for (int at = -2; at <= 2; ++at)
            painter.drawEllipse(QPointF(width() / 2.0, height() / 2.0 + at * gap), dot / 2, dot / 2);
    }
};

// Kept on the window, which several panels may share (a main window's tabs).
const char* const widenedProperty = "chronoPreviewWidened"; // a panel is open on it
const char* const extraProperty = "chronoPreviewExtra";     // pixels it is wider than without the panel
const char* const inwardProperty = "chronoPreviewInward";   // pixels the panel took from the list for want of room

} // namespace

CPreviewSplitter::CPreviewSplitter(QWidget* parent)
    : QSplitter(Qt::Horizontal, parent)
{
    chrono::whenScaled(this, [this] { setHandleWidth(scaledSize(splitterWidth)); });
}

QSplitterHandle* CPreviewSplitter::createHandle()
{
    return new PreviewSplitterHandle(orientation(), this);
}

CPreviewHandleBar::CPreviewHandleBar(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setToolTip(tr("Details"));
}

void CPreviewHandleBar::setPanelOpen(bool open)
{
    if (m_panelOpen != open) {
        m_panelOpen = open;
        update();
    }
}

bool CPreviewHandleBar::isPanelOpen() const
{
    return m_panelOpen;
}

QRect CPreviewHandleBar::tab() const
{
    const int gap = scaledSize(besideTab);
    const int wide = std::max(1, width() - 2 * gap);
    const int high = std::min(height(), fontMetrics().height() * 2);
    return {gap, (height() - high) / 2, wide, high};
}

void CPreviewHandleBar::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const chrono::ColourTable& colours = coloursOf(this);
    const QRect place = tab();
    painter.fillRect(place, colours.colour(ColourRole::PreviewTab));
    // Pointing right: a click opens the panel outward; pointing left while it is open: a click closes it.
    const qreal size = place.width() * 0.45;
    const qreal tip = m_panelOpen ? -size / 2 : size / 2;
    const QPointF centre = QRectF(place).center();
    QPainterPath arrow;
    arrow.moveTo(centre.x() + tip, centre.y());
    arrow.lineTo(centre.x() - tip, centre.y() - size);
    arrow.lineTo(centre.x() - tip, centre.y() + size);
    arrow.closeSubpath();
    painter.fillPath(arrow, colours.colour(ColourRole::PreviewTabArrow));
}

void CPreviewHandleBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
        m_pressAt = event->position().toPoint();
}

void CPreviewHandleBar::mouseMoveEvent(QMouseEvent* event)
{
    // The tab is clicked; the rest of the bar is only margin.
    setCursor(tab().contains(event->position().toPoint()) ? Qt::PointingHandCursor : Qt::ArrowCursor);
}

void CPreviewHandleBar::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton || m_pressAt.x() < 0)
        return;
    const bool onTab = tab().contains(m_pressAt) && tab().contains(event->position().toPoint());
    m_pressAt = QPoint(-1, -1);
    if (onTab)
        emit clicked();
}

void CPreviewHandleBar::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::LanguageChange)
        setToolTip(tr("Details"));
    QWidget::changeEvent(event);
}

int CPreviewPanel::extraWidth(const QWidget* window)
{
    return window->property(widenedProperty).toBool() ? window->property(extraProperty).toInt() : 0;
}

bool CPreviewPanel::widensWindow(const QWidget* window)
{
    return window->property(widenedProperty).toBool();
}

CPreviewPanel::CPreviewPanel(QWidget* section, QWidget* list, QWidget* panel, QAbstractButton* button,
                             QSettings& settings, const QString& key, bool openAtFirst)
    : QObject(section)
    , m_section(section)
    , m_settings(settings)
    , m_openKey(key + QStringLiteral("-open"))
    , m_widthKey(key + QStringLiteral("-width"))
    , m_button(button)
    , m_panel(panel)
    , m_splitter(new CPreviewSplitter)
    , m_handleBar(new CPreviewHandleBar(section))
{
    if (m_button == nullptr) {
        // Its own switch, never seen: the handle bar opens and closes the panel.
        m_button = new QToolButton(section);
        m_button->hide();
    }
    m_button->setCheckable(true);
    m_button->setChecked(m_settings.value(m_openKey, openAtFirst).toBool());
    if (m_panel->minimumWidth() == 0)
        m_panel->setMinimumWidth(section->fontMetrics().averageCharWidth() * 14);
    m_panel->setVisible(m_button->isChecked());
    // The panel in its own background, in every program (D-022).
    chrono::fillWithRole(m_panel, ColourRole::PreviewBackground);
    m_splitter->addWidget(list);
    m_splitter->addWidget(m_panel);
    m_splitter->setCollapsible(0, false);
    // A wider or narrower window goes to the panel; with the panel closed the list is all there is.
    m_splitter->setStretchFactor(0, 0);
    m_splitter->setStretchFactor(1, 1);
    m_splitter->installEventFilter(this);
    m_splitter->handle(1)->installEventFilter(this);
    section->installEventFilter(this);
    connect(m_button, &QAbstractButton::toggled, this, [this](bool open) {
        if (!m_quiet)
            show(open);
        emit openChanged(open);
    });
    // Its tab opens the panel, or closes it while it is open.
    connect(m_handleBar, &CPreviewHandleBar::clicked, this, [this] { m_button->setChecked(!m_button->isChecked()); });
    // Dragged shut past its least width: closed, as the switch says; dragged wider or narrower: kept.
    connect(m_splitter, &QSplitter::splitterMoved, this, [this] {
        keepExtra();
        const int width = m_splitter->sizes().value(1);
        if (width > 0)
            m_settings.setValue(m_widthKey, double(width) / m_section->fontMetrics().height());
        if (m_button->isChecked() != (width > 0)) {
            setButton(width > 0);
            m_settings.setValue(m_openKey, width > 0);
        }
    });
}

CPreviewPanel::~CPreviewPanel()
{
    // The handle bar stands in the window, which may outlive the section.
    delete m_handleBar;
}

CPreviewSplitter* CPreviewPanel::splitter() const
{
    return m_splitter;
}

CPreviewHandleBar* CPreviewPanel::handleBar() const
{
    return m_handleBar;
}

QAbstractButton* CPreviewPanel::button() const
{
    return m_button;
}

bool CPreviewPanel::isOpen() const
{
    return m_button->isChecked();
}

void CPreviewPanel::setOpen(bool open)
{
    m_button->setChecked(open);
}

void CPreviewPanel::followSection()
{
    m_followsSection = true;
}

void CPreviewPanel::keepWindowWidth()
{
    m_keepsWindowWidth = true;
}

void CPreviewPanel::setButton(bool open)
{
    // The other panels on the switch follow it; this one already is as the mouse left it.
    m_quiet = true;
    m_button->setChecked(open);
    m_quiet = false;
}

void CPreviewPanel::showKeptWidth()
{
    // Another tab of the same window: the window is already as wide as it needs, the panel only takes its width.
    if (m_button->isChecked() && m_splitter->width() > 0) {
        m_panel->show();
        const int panel = std::clamp(width(), m_panel->minimumWidth(),
                                     std::max(m_panel->minimumWidth(), m_panel->maximumWidth()));
        m_splitter->setSizes({std::max(0, m_splitter->width() - m_splitter->handleWidth() - panel), panel});
        placeHandleBar();
    }
}

int CPreviewPanel::width() const
{
    // Its width in lines of text, so it grows with the program's scale.
    const double lines = m_settings.value(m_widthKey, 0.0).toDouble();
    return qRound((lines > 0 ? lines : firstWidthInLines) * m_section->fontMetrics().height());
}

void CPreviewPanel::show(bool open)
{
    // Closed, the panel is hidden with its handle, so the list runs to the edge.
    if (open) {
        openOutward(width());
    } else {
        refreshExtra();
        m_panel->hide();
        if (m_section->isVisibleTo(m_section->window()))
            giveBackRoom();
    }
    m_settings.setValue(m_openKey, open);
    placeHandleBar();
}

int CPreviewPanel::contentWidth() const
{
    const QWidget* window = m_section->window();
    if (!m_panel->isVisible() || m_keepsWindowWidth)
        return m_splitter->width();
    // What the window grew by is the panel's, all the rest the list's. Not the list's width now: a splitter that got wider or
    // narrower since, for another reason, gave that to the panel.
    return m_splitter->width() - extraWidth(window);
}

void CPreviewPanel::openOutward(int wanted)
{
    QWidget* window = m_section->window();
    // A tab not in view: the window is widened by the tab that is; this panel takes its width when its tab shows.
    if (window != m_section && !m_section->isVisibleTo(window)) {
        m_panel->show();
        return;
    }
    activateLayouts();
    const int handle = m_splitter->handleWidth();
    const int content = contentWidth();
    // At least its least width, at most half the list as it is without the panel.
    const int least = m_panel->minimumWidth();
    const int most = std::max(least, content / 2);
    const int panel = std::clamp(wanted, least, most);
    m_panel->setMaximumWidth(most);
    const int base = window->width() - extraWidth(window);
    int grow = panel + handle;
    if (m_keepsWindowWidth || window == m_section || window->isMaximized() || window->isFullScreen() || window->screen() == nullptr) {
        grow = 0;
    } else {
        // To the right as far as the screen has room; then the whole window moves left; only then the list gives.
        const QRect frame = window->frameGeometry();
        const int frameWidth = frame.width() - window->width();
        const QRect room = window->screen()->availableGeometry();
        grow = std::clamp(grow, 0, std::max(0, room.width() - frameWidth - base));
        const int right = frame.left() + frameWidth + base + grow - 1;
        if (right > room.right())
            window->move(window->pos() - QPoint(std::min(right - room.right(), frame.left() - room.left()), 0));
    }
    const int inward = panel + handle - grow;
    window->setProperty(widenedProperty, true);
    window->setProperty(inwardProperty, inward);
    setExtra(grow);
    m_panel->show();
    // The splitter shows the panel's handle when it handles its layout request: now, before the sizes are given.
    QCoreApplication::sendPostedEvents(m_splitter, QEvent::LayoutRequest);
    m_plannedList = std::max(0, content - inward);
    m_plannedSplit = content + grow;
    if (window->width() != base + grow)
        window->resize(base + grow, window->height());
    applyPlan();
}

void CPreviewPanel::openInside(int wanted)
{
    // At the start the window's size, kept or first, already holds the open panel: the panel takes its room from the
    // list, and the window counts that room as added, so closing makes it narrower by it.
    QWidget* window = m_section->window();
    if (window != m_section && !m_section->isVisibleTo(window)) {
        m_panel->show();
        return;
    }
    activateLayouts();
    const int handle = m_splitter->handleWidth();
    const int split = m_splitter->width();
    // At least its least width, at most half the list as it is once the panel is closed.
    const int least = m_panel->minimumWidth();
    const int most = std::max(least, (split - handle) / 3);
    const int panel = std::clamp(wanted, least, most);
    m_panel->setMaximumWidth(std::max(panel, (split - handle - panel) / 2));
    const bool fixed = m_keepsWindowWidth || window == m_section || window->isMaximized() || window->isFullScreen();
    const int grow = fixed ? 0 : panel + handle;
    window->setProperty(widenedProperty, true);
    window->setProperty(inwardProperty, panel + handle - grow);
    setExtra(grow);
    m_panel->show();
    QCoreApplication::sendPostedEvents(m_splitter, QEvent::LayoutRequest);
    m_plannedList = std::max(0, split - handle - panel);
    m_plannedSplit = split;
    applyPlan();
}

void CPreviewPanel::activateLayouts()
{
    // The layouts from the window down to the splitter, so that it has its width now.
    QList<QLayout*> layouts;
    for (QWidget* up = m_splitter->parentWidget(); up != nullptr; up = up->parentWidget()) {
        if (up->layout() != nullptr)
            layouts.prepend(up->layout());
        if (up->isWindow())
            break;
    }
    for (QLayout* layout : std::as_const(layouts))
        layout->activate();
}

void CPreviewPanel::applyPlan()
{
    if (m_plannedSplit < 0)
        return;
    activateLayouts();
    if (m_splitter->width() != m_plannedSplit)
        return; // the window system has not given the size yet: the splitter's resize brings it here again
    const int panel = m_splitter->width() - m_splitter->handleWidth() - m_plannedList;
    m_openedAt = m_plannedSplit;
    m_plannedSplit = -1;
    m_splitter->setSizes({m_plannedList, std::max(0, panel)});
    keepExtra();
    placeHandleBar();
}

void CPreviewPanel::refreshExtra()
{
    // The panel's width as the splitter has it now, also while the section is being hidden.
    QWidget* window = m_section->window();
    if (m_panel->isHidden() || !widensWindow(window) || m_plannedSplit >= 0 || m_keepsWindowWidth)
        return;
    setExtra(std::max(0, m_splitter->sizes().value(1) + m_splitter->handleWidth() - window->property(inwardProperty).toInt()));
}

void CPreviewPanel::keepExtra()
{
    // Open and in view: the window is wider by the panel and its handle, less what the list gave up.
    QWidget* window = m_section->window();
    if (!m_panel->isVisible() || !widensWindow(window) || !m_section->isVisible() || m_plannedSplit >= 0)
        return;
    const int panel = m_splitter->sizes().value(1);
    if (m_keepsWindowWidth) {
        // Opened in a window without room for the kept width, it is narrower: that is no new width to keep.
        if (m_splitter->width() == m_openedAt)
            return;
    } else {
        setExtra(std::max(0, panel + m_splitter->handleWidth() - window->property(inwardProperty).toInt()));
    }
    if (panel > 0)
        m_settings.setValue(m_widthKey, double(panel) / m_section->fontMetrics().height());
}

void CPreviewPanel::setExtra(int extra)
{
    QWidget* window = m_section->window();
    window->setProperty(extraProperty, extra);
    // The room comes and goes with the page, so it is not part of the size the window keeps. Maximized, the size the window goes
    // back to has the room it had before.
    if (m_followsSection && !window->isMaximized() && !window->isFullScreen())
        chrono::WindowPlace::leaveOut(window, extra);
}

void CPreviewPanel::giveBackRoom()
{
    // Narrower by what the panel added, where the window stands now: it never moves back.
    QWidget* window = m_section->window();
    m_plannedSplit = -1;
    if (!widensWindow(window))
        return;
    const int extra = extraWidth(window);
    window->setProperty(widenedProperty, false);
    setExtra(0);
    window->setProperty(inwardProperty, 0);
    if (extra > 0 && !window->isMaximized() && !window->isFullScreen())
        window->resize(window->width() - extra, window->height());
}

void CPreviewPanel::placeHandleBar()
{
    // In the window's margin right of the list or of the open panel, as tall as their part in view, while the section
    // is shown.
    QWidget* host = m_section->window();
    if (m_handleBar == nullptr)
        return;
    if (host == m_section) {
        m_handleBar->hide();
        return;
    }
    if (m_handleBar->parentWidget() != host) {
        m_handleBar->setParent(host);
        for (QWidget* up = m_section->parentWidget(); up != nullptr; up = up->parentWidget()) {
            if (auto* area = qobject_cast<QScrollArea*>(up)) {
                m_area = area;
                connect(area->verticalScrollBar(), &QScrollBar::valueChanged, this, &CPreviewPanel::placeHandleBar);
                break;
            }
        }
    }
    const bool open = m_panel->isVisible() && m_splitter->sizes().value(1) > 0;
    m_handleBar->setPanelOpen(open);
    const QRect list(m_splitter->mapTo(host, QPoint(0, 0)), m_splitter->size());
    QRect bar(list.right() + 1, list.top(), scaledSize(marginWidth), list.height());
    if (m_area != nullptr) {
        bar.moveLeft(m_area->mapTo(host, QPoint(m_area->width(), 0)).x());
        const QRect view(m_area->viewport()->mapTo(host, QPoint(0, 0)), m_area->viewport()->size());
        bar.setTop(std::max(bar.top(), view.top()));
        bar.setBottom(std::min(bar.bottom(), view.bottom()));
    }
    m_handleBar->setGeometry(bar);
    m_handleBar->setVisible(m_section->isVisible() && bar.height() > 0);
    m_handleBar->raise();
}

bool CPreviewPanel::eventFilter(QObject* watched, QEvent* event)
{
    // Open or closed as it was left, once the list has its width: open, it opens outward.
    if (watched == m_splitter && event->type() == QEvent::Resize && !m_shown && m_splitter->width() > 0) {
        m_shown = true;
        // While the window first shows, its size holds the panel; a page that shows later widens it. The size of a window with a
        // panel that follows its page never holds it.
        const QWindow* handle = m_section->window()->windowHandle();
        const bool holdsPanel = (handle == nullptr || !handle->isVisible()) && (!m_followsSection || m_keepsWindowWidth);
        if (m_button->isChecked() && holdsPanel)
            openInside(width());
        else if (m_button->isChecked())
            openOutward(width());
        else
            m_panel->hide();
    } else if (watched == m_splitter && event->type() == QEvent::Resize) {
        // After the splitter has shared out its new width itself.
        QMetaObject::invokeMethod(this, [this] {
            applyPlan();
            keepExtra();
        }, Qt::QueuedConnection);
    }
    // A page of a Preferences window: arriving on it with the panel open widens the window, leaving it narrows it again.
    if (m_followsSection && watched == m_section && !event->spontaneous()) {
        if (event->type() == QEvent::Hide && !m_panel->isHidden()) {
            refreshExtra();
            giveBackRoom();
            m_panel->hide();
        } else if (event->type() == QEvent::Show && m_shown && m_button->isChecked()) {
            QMetaObject::invokeMethod(this, [this] {
                if (m_section->isVisible() && m_button->isChecked()) {
                    openOutward(width());
                    placeHandleBar();
                }
            }, Qt::QueuedConnection);
        }
    }
    if ((watched == m_splitter && (event->type() == QEvent::Resize || event->type() == QEvent::Move))
        || (watched == m_section && (event->type() == QEvent::Show || event->type() == QEvent::Hide)))
        placeHandleBar();
    // The handle let go with the panel dragged shut: the panel and its handle out of the way, the window narrower, and
    // the handle bar in their place.
    if (watched == m_splitter->handle(1) && event->type() == QEvent::MouseButtonRelease
        && m_splitter->sizes().value(1) == 0) {
        QMetaObject::invokeMethod(this, [this] {
            m_panel->hide();
            giveBackRoom();
            placeHandleBar();
        }, Qt::QueuedConnection);
    }
    return QObject::eventFilter(watched, event);
}
