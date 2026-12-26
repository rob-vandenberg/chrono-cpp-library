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


#include "chrono/look/busy_progress.h"

#include <QEvent>
#include <QProgressBar>
#include <QTimer>
#include <QVariant>

// --- Version ------------------------------------------------------------
// busy_progress.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v3.1.37: New: a busy progress bar's block moves

namespace {

constexpr const char* moverName = "chronoBusyMover";
constexpr const char* stepName = "chronoBusyStep";
constexpr int stepTime = 20;   // milliseconds between two steps of the stripes

bool isBusy(const QProgressBar* bar)
{
    return bar->maximum() <= bar->minimum();
}

// Moves the stripes of its progress bar while the bar is shown and busy; stops when it is hidden or gets an end.
class BusyMover : public QObject
{
public:
    explicit BusyMover(QProgressBar* bar)
        : QObject(bar)
        , m_bar(bar)
    {
        setObjectName(QLatin1String(moverName));
        m_timer.setInterval(stepTime);
        QObject::connect(&m_timer, &QTimer::timeout, this, [this] { step(); });
        bar->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        // A busy bar that paints while shown starts moving; a range set later repaints it, so it starts then too.
        if (watched == m_bar && event->type() == QEvent::Paint && !m_timer.isActive() && isBusy(m_bar))
            m_timer.start();
        return false;
    }

private:
    void step()
    {
        if (!m_bar->isVisible() || !isBusy(m_bar)) {
            m_timer.stop();
            return;
        }
        m_bar->setProperty(stepName, m_bar->property(stepName).toInt() + 1);
        m_bar->update();
    }

    QProgressBar* m_bar;
    QTimer m_timer;
};

} // namespace

namespace chrono {

void animateWhenBusy(QProgressBar* bar)
{
    if (bar != nullptr && bar->findChild<QObject*>(QLatin1String(moverName), Qt::FindDirectChildrenOnly) == nullptr)
        new BusyMover(bar);
}

int busyStep(const QWidget* bar)
{
    return bar != nullptr ? bar->property(stepName).toInt() : 0;
}

} // namespace chrono
