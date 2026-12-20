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
#include <QObject>
#include <QPointF>
#include <QPointer>

class ColourEditorWindow;
class QWidget;

// --- Version ------------------------------------------------------------
// click_to_find.h 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: Initial release: a click on an element of a sample window shows its colours in the colour editor

// Watches every click in the sample windows, their menus and lists included, and shows the colours of the element
// clicked in the colour editor. The click itself goes on as always: a button still opens its message box.
class ClickToFind : public QObject
{
public:
    ClickToFind(ColourEditorWindow* editor, const QList<QWidget*>& samples, QObject* parent = nullptr);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    bool isInSample(const QWidget* widget) const;

    ColourEditorWindow* m_editor;
    QList<QPointer<QWidget>> m_samples;
    quint64 m_lastClick = 0;
    QPointF m_lastPlace;
};
