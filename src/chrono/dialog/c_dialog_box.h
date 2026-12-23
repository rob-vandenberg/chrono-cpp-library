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

#include <QPointer>
#include <QString>

class QGridLayout;
class CWrappedLabel;
class QLabel;

// --- Version ------------------------------------------------------------
// c_dialog_box.h 5.1.79

// --- Version history ----------------------------------------------------
// v5.1.79: Modal without Qt (CWindowBlocker); the buttons moved to CDialog; a long word wraps too (D-073)
// v5.1.75: New: the dialog box of every Chrono program (D-070)

// The dialog box of every Chrono program: a title, a text, an icon by its type, and the buttons.
//
//     CDialogBox box(tr("Unsaved changes"), tr("Save the changes?"), CDialogBox::Type::Confirmation,
//                    {{CDialogBox::Discard}, {CDialogBox::Ok, CDialogBox::Cancel}}, this);
//     if (box.ask() == CDialogBox::Ok) ...
//
// It has a fixed size and only a close button, and opens centred on the main application window, or on the screen while
// that is not visible. A long text makes it higher, not wider. For the rest it behaves as CMessageBox: modal (our own,
// CWindowBlocker), Esc and the close button click the escape button,
// Enter the default button, Ctrl+C copies the box. See docs/dialog-box.md.
class CDialogBox : public CDialog
{
    Q_OBJECT

public:
    enum class Type { Information, Confirmation, Success, Warning, Critical, Generic };
    Q_ENUM(Type)

    CDialogBox(const QString& title, const QString& text, Type type, const Buttons& buttons, QWidget* parent = nullptr);

    // exec(), and then the button that was clicked; with Esc and the close button the escape button.
    Button ask();
    // The same for a box that needs no more. Without `defaultButton` the first that accepts, such as Ok, is the default.
    static Button ask(const QString& title, const QString& text, Type type, const Buttons& buttons, QWidget* parent,
                      const Button& defaultButton = {});

    Type type() const { return m_type; }
    QString text() const;
    void setText(const QString& text);
    void setTextFormat(Qt::TextFormat format);
    // A part of the box's own can show the text in its own way; Ctrl+C goes on copying it.
    void setTextVisible(bool isVisible);
    // The width of a box whose text wraps, at 100%.
    void setTextWidth(int pixelsAtFullSize);

    // A part of the box's own between the text and the buttons, such as a progress bar or fields. The box owns it.
    void setPart(QWidget* part);
    QWidget* part() const { return m_part; }
    // The size again, after the part changed its own.
    void refit();

public slots:
    // Every way the box closes comes here. A box with fields of its own overrides it to refuse a click.
    void done(int result) override;

protected:
    void showEvent(QShowEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void changeEvent(QEvent* event) override;
    void press(const Button& button) override;

private:
    int resultOf(const Button& button) const;
    QPixmap icon() const;
    QString copiedText() const;
    void layOut();
    void fit();
    void placeAt(int width);
    int layoutMinimumWidth();

    Type m_type;
    QLabel* m_icon;
    CWrappedLabel* m_text;
    bool m_isTextVisible = true;
    int m_textWidth;
    QPointer<QWidget> m_part;
    QGridLayout* m_grid = nullptr;
};
