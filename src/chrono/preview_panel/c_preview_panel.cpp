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
#include "chrono/look/window_colours.h"

#include <QCoreApplication>
#include <QEvent>
#include <QLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QSettings>
#include <QSplitterHandle>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_preview_panel.cpp 3.1.14

// --- Version history ----------------------------------------------------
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

// The layouts from the window down to the widget, so that it has its width now.
void activateLayouts(QWidget* widget)
{
    QList<QLayout*> layouts;
    for (QWidget* up = widget->parentWidget(); up != nullptr; up = up->parentWidget()) {
        if (up->layout() != nullptr)
            layouts.prepend(up->layout());
        if (up->isWindow())
            break;
    }
    for (QLayout* layout : std::as_const(layouts))
        layout->activate();
}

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

CPreviewPanel::CPreviewPanel(QWidget* list, QWidget* panel, QSettings& settings, const QString& key, bool openAtFirst,
                             QObject* parent)
    : QObject(parent)
    , m_list(list)
    , m_panel(panel)
    , m_settings(settings)
    , m_key(key)
    , m_splitter(new CPreviewSplitter)
    , m_handleBar(new CPreviewHandleBar)
{
    if (m_panel->minimumWidth() == 0)
        m_panel->setMinimumWidth(m_list->fontMetrics().averageCharWidth() * 14);
    m_splitter->addWidget(m_list);
    m_splitter->addWidget(m_panel);
    m_splitter->setCollapsible(0, false);
    m_splitter->setCollapsible(1, true);
    // A wider or narrower window goes to the panel; with the panel closed the list is all there is.
    m_splitter->setStretchFactor(0, 0);
    m_splitter->setStretchFactor(1, 1);
    m_open = m_settings.value(m_key + QStringLiteral("-open"), openAtFirst).toBool();
    m_panel->setVisible(m_open);
    m_handleBar->setPanelOpen(m_open);
    m_splitter->installEventFilter(this);
    connect(m_splitter, &QObject::destroyed, m_handleBar, &QObject::deleteLater);
    connect(m_handleBar, &CPreviewHandleBar::clicked, this, [this] { setOpen(!m_open); });
    // Dragged all the way shut: closed, and the window keeps its width; dragged wider or narrower: kept.
    connect(m_splitter, &QSplitter::splitterMoved, this, [this] {
        const int width = m_splitter->sizes().value(1);
        if (width > 0) {
            keepWidth();
            return;
        }
        if (m_open) {
            m_open = false;
            m_grown = 0;
            m_panel->hide();
            m_settings.setValue(m_key + QStringLiteral("-open"), false);
            m_handleBar->setPanelOpen(false);
            emit openChanged(false);
        }
    });
}

QWidget* CPreviewPanel::widget() const
{
    return m_splitter;
}

CPreviewHandleBar* CPreviewPanel::handleBar() const
{
    return m_handleBar;
}

bool CPreviewPanel::isOpen() const
{
    return m_open;
}

void CPreviewPanel::setOpen(bool open)
{
    if (open == m_open)
        return;
    m_open = open;
    if (open)
        openOutward();
    else
        close();
    m_settings.setValue(m_key + QStringLiteral("-open"), open);
    m_handleBar->setPanelOpen(open);
    placeHandleBar();
    emit openChanged(open);
}

int CPreviewPanel::keptWidth() const
{
    // In lines of text, so it grows with the program's scale.
    const double lines = m_settings.value(m_key + QStringLiteral("-width"), 0.0).toDouble();
    const int line = m_list->fontMetrics().height();
    return qRound((lines > 0 ? lines : firstWidthInLines) * line);
}

void CPreviewPanel::keepWidth()
{
    const int width = m_splitter->sizes().value(1);
    if (m_panel->isVisible() && width > 0)
        m_settings.setValue(m_key + QStringLiteral("-width"), double(width) / m_list->fontMetrics().height());
}

void CPreviewPanel::openOutward()
{
    QWidget* window = m_splitter->window();
    activateLayouts(m_splitter);
    const int handle = m_splitter->handleWidth();
    const int content = m_splitter->width();
    // At least its least width, at most half the list as it is without the panel.
    const int least = m_panel->minimumWidth();
    const int most = std::max(least, content / 2);
    const int wanted = std::clamp(keptWidth(), least, most);
    m_panel->setMaximumWidth(most);
    int grow = wanted + handle;
    if (window == m_splitter || !window->isVisible() || window->isMaximized() || window->isFullScreen()
        || window->screen() == nullptr) {
        grow = 0;
    } else {
        // To the right as far as the screen has room; then the whole window moves left; only then the list gives.
        const QRect frame = window->frameGeometry();
        const int frameWidth = frame.width() - window->width();
        const QRect room = window->screen()->availableGeometry();
        grow = std::clamp(grow, 0, std::max(0, room.width() - frameWidth - window->width()));
        const int right = frame.left() + frameWidth + window->width() + grow - 1;
        if (right > room.right())
            window->move(window->pos() - QPoint(std::min(right - room.right(), frame.left() - room.left()), 0));
    }
    m_grown = grow;
    m_panel->show();
    // The splitter shows the panel's bar when it handles its layout request: now, before the sizes are given.
    QCoreApplication::sendPostedEvents(m_splitter, QEvent::LayoutRequest);
    m_plannedList = std::max(0, content - (wanted + handle - grow));
    m_plannedSplit = content + grow;
    if (grow > 0)
        window->resize(window->width() + grow, window->height());
    applyPlan();
}

void CPreviewPanel::applyPlan()
{
    if (m_plannedSplit < 0)
        return;
    activateLayouts(m_splitter);
    if (m_splitter->width() != m_plannedSplit)
        return; // the window system has not given the size yet: the splitter's resize brings it here again
    m_plannedSplit = -1;
    m_splitter->setSizes({m_plannedList, std::max(0, m_splitter->width() - m_splitter->handleWidth() - m_plannedList)});
    keepWidth();
    placeHandleBar();
}

void CPreviewPanel::close()
{
    keepWidth();
    m_plannedSplit = -1;
    m_panel->hide();
    QWidget* window = m_splitter->window();
    // Narrower by what the panel added, where the window stands now: it never moves back.
    if (m_grown > 0 && window != m_splitter && !window->isMaximized() && !window->isFullScreen())
        window->resize(window->width() - m_grown, window->height());
    m_grown = 0;
}

void CPreviewPanel::placeHandleBar()
{
    QWidget* window = m_splitter->window();
    if (window == m_splitter) {
        m_handleBar->hide();
        return;
    }
    if (m_window != window) {
        if (m_window != nullptr)
            m_window->removeEventFilter(this);
        m_window = window;
        m_handleBar->setParent(window);
        window->installEventFilter(this);
    }
    if (!m_splitter->isVisible()) {
        m_handleBar->hide();
        return;
    }
    // In the window's right margin, as tall as the list.
    const QPoint top = m_splitter->mapTo(window, QPoint(0, 0));
    const int width = scaledSize(marginWidth);
    m_handleBar->setGeometry(window->width() - width, top.y(), width, m_splitter->height());
    m_handleBar->setPanelOpen(m_open);
    m_handleBar->show();
    m_handleBar->raise();
}

bool CPreviewPanel::eventFilter(QObject* watched, QEvent* event)
{
    switch (event->type()) {
    case QEvent::Resize:
        if (watched == m_splitter) {
            applyPlan();
            // The first time it shows, an open panel takes its kept width; the list has the rest.
            if (!m_sized && m_splitter->isVisible()) {
                m_sized = true;
                if (m_open) {
                    const int handle = m_splitter->handleWidth();
                    const int room = m_splitter->width() - handle;
                    const int least = m_panel->minimumWidth();
                    const int wanted = std::clamp(keptWidth(), least, std::max(least, room / 2));
                    m_splitter->setSizes({std::max(0, room - wanted), wanted});
                }
            }
        }
        placeHandleBar();
        break;
    case QEvent::Move:
    case QEvent::Show:
    case QEvent::Hide:
    case QEvent::ParentChange:
        if (watched == m_splitter)
            placeHandleBar();
        break;
    default:
        break;
    }
    return QObject::eventFilter(watched, event);
}
