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


#include "chrono/look/window_colours.h"
#include "chrono/look/scaled_style.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QChildEvent>
#include <QMenu>
#include <QPlainTextEdit>
#include <QPointer>
#include <QStyleFactory>
#include <QTextEdit>
#include <QWidget>

// --- Version ------------------------------------------------------------
// window_colours.cpp 4.0.71

// --- Version history ----------------------------------------------------
// v4.0.71: A text box of several lines has the background of fields (D-065)
// v3.1.44: A list, a tree or a table has the text colour of lists, ListText (D-033)
// v3.0.12: New: per-window colours, a window keeps a colour table of its own (decision 272)

namespace chrono {

namespace {

constexpr const char* ownColoursName = "chronoOwnColours";

bool isMenuOrDropdownList(const QWidget* widget)
{
    return qobject_cast<const QMenu*>(widget) != nullptr || widget->inherits("QComboBoxPrivateContainer")
        || widget->inherits("QComboBoxListView");
}

// Keeps a window in its own colours: its own style, holding its table, for the window and every widget in it.
// Qt gives a widget's style to none of its children, so each child gets it as it comes, when it is polished.
class OwnColours : public QObject
{
public:
    OwnColours(QWidget* window)
        : QObject(window)
        , m_window(window)
        , m_style(new ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))))
    {
        setObjectName(QLatin1String(ownColoursName));
        // The style outlives the window's children, which still ask it while they are taken down.
        connect(window, &QObject::destroyed, m_style, &QObject::deleteLater);
    }

    void use(const ColourTable& colours)
    {
        m_style->setColours(colours);
        take(m_window);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() == QEvent::ChildPolished) {
            if (auto* child = qobject_cast<QWidget*>(static_cast<QChildEvent*>(event)->child()))
                take(child);
        }
        return QObject::eventFilter(watched, event);
    }

private:
    void take(QWidget* widget)
    {
        if (widget->style() != m_style)
            widget->setStyle(m_style);
        const ColourTable& colours = m_style->colours();
        // The window's palette reaches every child but the windows in it: menus, dropdown lists and dialogs.
        if (widget == m_window || (widget->isWindow() && !isMenuOrDropdownList(widget)))
            widget->setPalette(colours.palette());
        else if (isMenuOrDropdownList(widget))
            widget->setPalette(colours.menuPalette());
        else if (qobject_cast<QAbstractItemView*>(widget) != nullptr)
            widget->setPalette(colours.listPalette());
        else if (qobject_cast<QTextEdit*>(widget) != nullptr || qobject_cast<QPlainTextEdit*>(widget) != nullptr)
            widget->setPalette(colours.textBoxPalette());
        widget->installEventFilter(this);
        for (QObject* child : widget->children()) {
            if (auto* childWidget = qobject_cast<QWidget*>(child))
                take(childWidget);
        }
        widget->update();
    }

    QWidget* m_window;
    QPointer<ScaledStyle> m_style;
};

} // namespace

const ColourTable& coloursOf(const QWidget* widget)
{
    if (widget != nullptr) {
        if (const auto* style = qobject_cast<const ScaledStyle*>(widget->style()))
            return style->colours();
    }
    if (const auto* style = qobject_cast<const ScaledStyle*>(QApplication::style()))
        return style->colours();
    static const ColourTable light = ColourTable::light();
    return light;
}

void giveOwnColours(QWidget* window, const ColourTable& colours)
{
    auto* own = static_cast<OwnColours*>(
        window->findChild<QObject*>(QLatin1String(ownColoursName), Qt::FindDirectChildrenOnly));
    if (own == nullptr)
        own = new OwnColours(window);
    own->use(colours);
}

} // namespace chrono
