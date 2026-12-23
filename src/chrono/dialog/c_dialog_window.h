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

#include "chrono/dialog/c_dialog.h"

#include <QSize>

class QLabel;
class QLayout;
class QSettings;
class QSpacerItem;
class QVBoxLayout;

// --- Version ------------------------------------------------------------
// c_dialog_window.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: A line for messages in the room above the buttons (D-080)
// v5.1.79: Two kinds: a window beside the main window, and a window with fields that blocks it; contents and buttons;
//          no minimize button (D-073)
// v5.1.75: New: every window built on QDialog (D-070)

// A window built on QDialog that can be resized. It stands on top of the main application window, never on top of another
// program, and has no minimize button. There are two kinds:
//
// 1. Beside the main window, which stays usable, such as CAboutBox and CSettingsWindow: it can be maximized, and keeps its
//    size and place (keepPlace).
// 2. A window with fields, setBlocking(true): the main window waits for its answer. It opens centred each time, as large as
//    the program says (setFirstSize), and remembers nothing. It is never smaller than what shows everything: a text that
//    wraps makes it higher, also while the user drags it narrower. Its contents and buttons come from setContents.
//
// See docs/dialog-window.md.
class CDialogWindow : public CDialog
{
    Q_OBJECT

public:
    explicit CDialogWindow(QWidget* parent = nullptr);

    // Keeps its size, at 100%, and its place under `key`, also for the next start. Called once its contents are there.
    // `first` and `smallest` are at 100%, the title bar included; an empty one is the window's own.
    void keepPlace(QSettings& settings, const QString& key, QSize first = {}, QSize smallest = {});

    // The window's contents, complete when they come here, and the buttons under them; both with the room of the spacing
    // standard. A click on the escape button is reject(), on every other one accept(). The first of `buttons` is the
    // default button, and Cancel, or else the last one, the escape button; setDefaultButton and setEscapeButton choose others.
    void setContents(QLayout* contents, const Buttons& buttons);
    // A line for messages, such as why OK can't be clicked, in the room above the buttons: that room stays 24 px, with and
    // without a message, and only a message of more than one line makes it higher. Called after setContents.
    void setMessageLine(QLabel* line);
    // The first size of the contents, at 100% and without the buttons; what is 0 or too small is as small as it can be.
    void setFirstSize(QSize contents);
    // As small as the contents ask for, once they changed; it happens by itself when a part tells its layout.
    void refit();

    void setBlocking(bool isBlocking) override;
    void setVisible(bool isVisible) override;

protected:
    void showEvent(QShowEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool event(QEvent* event) override;
    void press(const Button& button) override;

private:
    void scaleContents();
    int roomAboveButtons() const;
    int heightNeeded(int width) const;
    QSize openingSize() const;
    // The first of the contents that Tab reaches; null without one.
    QWidget* firstField() const;

    QWidget* m_contents = nullptr;
    QVBoxLayout* m_column = nullptr;
    QSpacerItem* m_gap = nullptr;
    QLabel* m_message = nullptr;
    QSpacerItem* m_underMessage = nullptr;
    QSize m_firstContents;
    int m_leastHeight = 0;
    double m_scale = 1.0;
    bool m_isFitting = false;
};
