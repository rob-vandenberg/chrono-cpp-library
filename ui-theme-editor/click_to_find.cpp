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


#include "click_to_find.h"

#include "colour_editor_window.h"
#include "element_roles.h"
#include "sample_about.h"

#include <QApplication>
#include <QMouseEvent>
#include <QWidget>

// --- Version ------------------------------------------------------------
// click_to_find.cpp 4.0.65

// --- Version history ----------------------------------------------------
// v4.0.65: The sample About window on its own (D-057)
// v3.1.36: The clicked element with its name and part
// v3.1.28: A message box's icon shows its Messages colour
// v3.1.14: Initial release: a click on an element of a sample window shows its colours in the colour editor

ClickToFind::ClickToFind(ColourEditorWindow* editor, const QList<QWidget*>& samples, QObject* parent)
    : QObject(parent)
    , m_editor(editor)
{
    for (QWidget* sample : samples)
        m_samples.append(sample);
    qApp->installEventFilter(this);
}

bool ClickToFind::isInSample(const QWidget* widget) const
{
    // A menu or the list of a dropdown is a window of its own, opened from an element of the sample window.
    for (const QWidget* window = widget->window(); window != nullptr;
         window = window->parentWidget() != nullptr ? window->parentWidget()->window() : nullptr) {
        // The sample About window can stand on its own.
        if (isSampleAbout(window))
            return true;
        for (const QPointer<QWidget>& sample : m_samples) {
            if (sample == window)
                return true;
        }
    }
    return false;
}

bool ClickToFind::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::MouseButtonPress || !watched->isWidgetType())
        return false;
    const auto* press = static_cast<QMouseEvent*>(event);
    if (press->button() != Qt::LeftButton)
        return false;
    // A press a widget does not take goes on to its parent: the first widget it reaches is the element.
    if (press->timestamp() == m_lastClick && press->globalPosition() == m_lastPlace)
        return false;
    const auto* widget = static_cast<QWidget*>(watched);
    if (!isInSample(widget))
        return false;
    m_lastClick = press->timestamp();
    m_lastPlace = press->globalPosition();
    if (const std::optional<chrono::BaseColour> base = messageColourOf(widget))
        m_editor->showBase(*base);
    else
        m_editor->showElement(elementAt(widget, press->globalPosition().toPoint()));
    // The click goes on to the element.
    return false;
}
