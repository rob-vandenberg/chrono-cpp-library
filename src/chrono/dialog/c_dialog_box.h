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

#include <QDialogButtonBox>
#include <QList>
#include <QPointer>
#include <QString>

#include <concepts>
#include <utility>

class QGridLayout;
class QHBoxLayout;
class QLabel;
class QPushButton;

// --- Version ------------------------------------------------------------
// c_dialog_box.h 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: New: the dialog box of every Chrono program (D-070)

// The dialog box of every Chrono program: a title, a text, an icon by its type, and the buttons.
//
//     CDialogBox box(tr("Unsaved changes"), tr("Save the changes?"), CDialogBox::Type::Confirmation,
//                    {{CDialogBox::Discard}, {CDialogBox::Ok, CDialogBox::Cancel}}, this);
//     if (box.ask() == CDialogBox::Ok) ...
//
// It has a fixed size and only a close button, and opens centred on the main application window, or on the screen while
// that is not visible. For the rest it behaves as CMessageBox: modal, Esc and the close button click the escape button,
// Enter the default button, Ctrl+C copies the box. See docs/dialog-box.md.
class CDialogBox : public CDialog
{
    Q_OBJECT

public:
    enum class Type { Information, Confirmation, Success, Warning, Critical, Generic };
    Q_ENUM(Type)

    // The predefined buttons, those of CMessageBox, with Qt's own words in the language in use.
    enum StandardButton {
        NoButton = QDialogButtonBox::NoButton,
        Ok = QDialogButtonBox::Ok,
        Save = QDialogButtonBox::Save,
        SaveAll = QDialogButtonBox::SaveAll,
        Open = QDialogButtonBox::Open,
        Yes = QDialogButtonBox::Yes,
        YesToAll = QDialogButtonBox::YesToAll,
        No = QDialogButtonBox::No,
        NoToAll = QDialogButtonBox::NoToAll,
        Abort = QDialogButtonBox::Abort,
        Retry = QDialogButtonBox::Retry,
        Ignore = QDialogButtonBox::Ignore,
        Close = QDialogButtonBox::Close,
        Cancel = QDialogButtonBox::Cancel,
        Discard = QDialogButtonBox::Discard,
        Help = QDialogButtonBox::Help,
        Apply = QDialogButtonBox::Apply,
        Reset = QDialogButtonBox::Reset,
        RestoreDefaults = QDialogButtonBox::RestoreDefaults,
    };
    Q_ENUM(StandardButton)

    // A predefined button, or one with words of the program's own.
    class Button
    {
    public:
        Button() : m_standard(NoButton) {}  // none
        Button(StandardButton standard) : m_standard(standard) {}
        Button(const QString& words) : m_standard(NoButton), m_words(words) {}

        StandardButton standard() const { return m_standard; }
        QString words() const { return m_words; }
        bool isNone() const { return m_standard == NoButton && m_words.isEmpty(); }
        friend bool operator==(const Button& one, const Button& other) = default;

    private:
        StandardButton m_standard;
        QString m_words;
    };

    // {Ok, Cancel}: one group, at the right. {{Discard}, {Ok, Cancel}}: the first group at the left, the second at the
    // right. The order of the list is the order on the screen.
    class Buttons
    {
    public:
        using Group = QList<Button>;

        template <typename... Each>
            requires(sizeof...(Each) > 0 && (std::convertible_to<Each, Button> && ...))
        Buttons(Each&&... each) : right{Button(std::forward<Each>(each))...}
        {
        }
        Buttons(const Group& atTheLeft, const Group& atTheRight) : left(atTheLeft), right(atTheRight) {}

        Group left;
        Group right;
    };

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

    // From left to right.
    QList<Button> buttons() const;
    // Null when the box doesn't have it.
    QPushButton* pushButton(const Button& button) const;
    void setDefaultButton(const Button& button);
    Button defaultButton() const { return m_default; }
    // Without it, as in CMessageBox: Cancel; else the only button; else the only one that rejects; else the only one that
    // says no. When none is found, Esc and the close button leave the box open.
    void setEscapeButton(const Button& button);
    Button escapeButton() const;
    // The button that was clicked, once the box has closed; none before.
    Button clickedButton() const { return m_clicked; }

    // A part of the box's own between the text and the buttons, such as a progress bar or fields. The box owns it.
    void setPart(QWidget* part);
    QWidget* part() const { return m_part; }
    // The size again, after the part changed its own.
    void refit();

public slots:
    // Every way the box closes comes here. A box with fields of its own overrides it to refuse a click.
    void done(int result) override;

signals:
    void buttonClicked(const CDialogBox::Button& button);

protected:
    void showEvent(QShowEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void changeEvent(QEvent* event) override;

private:
    struct Shown {
        Button button;
        QPushButton* widget;
    };

    void addButton(const Button& button);
    // The words and the icon of a predefined button, in the language and the style in use.
    static void dress(QPushButton* widget, StandardButton standard);
    static QDialogButtonBox::ButtonRole roleOf(const Button& button);
    void press(const Button& button);
    int resultOf(const Button& button) const;
    QPixmap icon() const;
    QString copiedText() const;
    void layOut();
    void fit();
    void placeAt(int width);
    int layoutMinimumWidth();

    Type m_type;
    QLabel* m_icon;
    QLabel* m_text;
    bool m_isTextVisible = true;
    int m_textWidth;
    QPointer<QWidget> m_part;
    QWidget* m_row;  // of the buttons
    QHBoxLayout* m_inRow;
    QGridLayout* m_grid = nullptr;
    QList<Shown> m_shown;
    Button m_default;
    Button m_escape;
    Button m_clicked;
};
