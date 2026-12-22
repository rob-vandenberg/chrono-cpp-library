// SPDX-License-Identifier: AGPL-3.0-only
//
// CIconButton, a small round button with an icon or a symbol.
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

#include <QColor>
#include <QString>
#include <QToolButton>

// --- Version ------------------------------------------------------------
// c_icon_button.h 4.0.64

// --- Version history ----------------------------------------------------
// v4.0.64: A plain symbol comes from the Noto Sans of the library (D-056)
// v4.0.62: Initial release: the UI Theme Editor's round button with nine colours, showing an icon or a symbol (D-054)

// A small button drawn as a circle, with an icon or a symbol in its middle, and three sets of colours of the UI theme for its
// icon, its background and its border:
//   - normal;
//   - active: pressed, or switched on (checked);
//   - hover: the mouse is on it, or it is reached with the keyboard. One that is switched on keeps its active border.
//
// It shows a QIcon as any button does, in the icon's own colours, or a symbol: text, mostly one character. A plain symbol is
// drawn in the icon colour, from the Noto Sans in the library, so it is the same on every computer (D-056); a coloured one keeps
// its colours, and depends on the fonts of the computer. U+FE0F after a symbol asks for its coloured form. A program that wants the icon colour for a drawing of its own asks iconColour.
class CIconButton : public QToolButton
{
    Q_OBJECT

public:
    explicit CIconButton(QWidget* parent = nullptr);

    // One symbol for every state, in place of an icon; or one for a button that is off and one for a button that is on.
    void setSymbol(const QString& symbol);
    void setSymbols(const QString& off, const QString& on);

    // The colour of the icon in the state the button has now.
    QColor iconColour() const;

protected:
    void paintEvent(QPaintEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    struct Colours
    {
        QColor icon;
        QColor background;
        QColor border;
    };
    Colours coloursNow() const;

    QString m_symbolOff;
    QString m_symbolOn;
};
