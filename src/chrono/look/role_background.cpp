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


#include "chrono/look/role_background.h"

#include "chrono/look/window_colours.h"

#include <QEvent>
#include <QPainter>
#include <QWidget>

// --- Version ------------------------------------------------------------
// role_background.cpp 3.1.35

// --- Version history ----------------------------------------------------
// v3.1.35: New: a widget's background in one colour role (D-022)

namespace chrono {
namespace {

constexpr const char* fillName = "chronoRoleBackground";

class RoleFill : public QObject
{
public:
    RoleFill(QWidget* widget, ColourRole role)
        : QObject(widget)
        , m_role(role)
    {
        setObjectName(QLatin1String(fillName));
        widget->installEventFilter(this);
    }

    void setRole(ColourRole role) { m_role = role; }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        // The paint event reaches the filter before the widget: the widget paints its own parts over this.
        if (event->type() == QEvent::Paint) {
            auto* widget = static_cast<QWidget*>(watched);
            QPainter(widget).fillRect(widget->rect(), coloursOf(widget).colour(m_role));
        }
        return QObject::eventFilter(watched, event);
    }

private:
    ColourRole m_role;
};

} // namespace

void fillWithRole(QWidget* widget, ColourRole role)
{
    if (auto* fill = static_cast<RoleFill*>(widget->findChild<QObject*>(QLatin1String(fillName), Qt::FindDirectChildrenOnly)))
        fill->setRole(role);
    else
        new RoleFill(widget, role);
    widget->update();
}

} // namespace chrono
