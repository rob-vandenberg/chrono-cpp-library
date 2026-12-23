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

#include <QDialog>
#include <QDialogButtonBox>
#include <QList>
#include <QString>

#include <concepts>
#include <utility>

class QHBoxLayout;
class QPushButton;

// --- Version ------------------------------------------------------------
// c_dialog.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: A predefined button with the program's own words keeps its icon (D-080)
// v5.1.79: Our own modal (setBlocking); the row of buttons, for CDialogBox and CDialogWindow alike (D-073)
// v5.1.75: New: what dialog boxes and windows share (D-070)

// What every dialog box (CDialogBox) and every window built on QDialog (CDialogWindow) share: the UI scaling, the
// spacing standard, the main application window, the row of buttons, and our own modal: exec(), open() and show() are
// QDialog's, but nothing is ever modal for Qt (CWindowBlocker).
class CDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CDialog(QWidget* parent = nullptr);

    // The spacing standard, in pixels at 100%.
    static constexpr int edge = 12;          // around the contents, on all four sides
    static constexpr int besideIcon = 18;    // between an icon and the text
    static constexpr int betweenParts = 6;
    static constexpr int aboveButtons = 24;  // between the lowest of the contents and the buttons

    // A size at 100% as it is at the UI scaling in use.
    static int scaled(int pixelsAtFullSize);
    // The main application window, also when Preferences or another window opened this one. Null when there is none.
    QWidget* mainWindow() const;

    // Whether everything behind it waits while it is open. Set before it is shown; set later, it blocks from then on. exec()
    // and open() always block.
    virtual void setBlocking(bool isBlocking);
    bool isBlocking() const { return m_isBlocking; }
    int exec() override;
    void open() override;
    void setVisible(bool isVisible) override;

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

    // A predefined button, one with words of the program's own, or a predefined one with the program's own words: it has the
    // icon and the meaning of the predefined one, and is found by it: pushButton(Cancel).
    class Button
    {
    public:
        Button() : m_standard(NoButton) {}  // none
        Button(StandardButton standard) : m_standard(standard) {}
        Button(const QString& words) : m_standard(NoButton), m_words(words) {}
        Button(StandardButton standard, const QString& words) : m_standard(standard), m_words(words) {}

        StandardButton standard() const { return m_standard; }
        QString words() const { return m_words; }
        bool isNone() const { return m_standard == NoButton && m_words.isEmpty(); }
        friend bool operator==(const Button& one, const Button& other)
        {
            return one.m_standard == other.m_standard && (one.m_standard != NoButton || one.m_words == other.m_words);
        }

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

    // From left to right.
    QList<Button> buttons() const;
    // Null when the dialog doesn't have it.
    QPushButton* pushButton(const Button& button) const;
    void setDefaultButton(const Button& button);
    Button defaultButton() const { return m_default; }
    // Without it, as in CMessageBox: Cancel; else the only button; else the only one that rejects; else the only one that
    // says no. When none is found, Esc and the close button leave the dialog open.
    void setEscapeButton(const Button& button);
    Button escapeButton() const;
    // The button that was clicked, once the dialog has closed; none before.
    Button clickedButton() const { return m_clicked; }

signals:
    void buttonClicked(const CDialog::Button& button);

protected:
    struct Shown {
        Button button;
        QPushButton* widget;
    };

    // The row with these buttons; the class that calls this puts it in its layout. Once for each dialog.
    QWidget* makeButtonRow(const Buttons& buttons);
    QWidget* buttonRow() const { return m_row; }
    const QList<Shown>& shownButtons() const { return m_shown; }
    void setClickedButton(const Button& button) { m_clicked = button; }
    // The icon of a predefined button in the style in use, and its words in the language in use unless it has its own.
    static void dress(QPushButton* widget, const Button& button);
    static QDialogButtonBox::ButtonRole roleOf(const Button& button);
    // A button was clicked: says so (buttonClicked). The class that has the row closes the dialog.
    virtual void press(const Button& button);
    void changeEvent(QEvent* event) override;

private:
    void addButton(const Button& button);

    bool m_isBlocking = false;
    QWidget* m_row = nullptr;  // of the buttons
    QHBoxLayout* m_inRow = nullptr;
    QList<Shown> m_shown;
    Button m_default;
    Button m_escape;
    Button m_clicked;
};
