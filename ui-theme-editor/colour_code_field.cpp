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
#include "colour_code_field.h"

#include "chrono/look/ui_theme_file.h"

#include <QKeyEvent>
#include <QRegularExpression>
#include <QValidator>

// --- Version ------------------------------------------------------------
// colour_code_field.cpp 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the HTML field of the colour picker, with #rrggbbaa (D-030)

namespace {

// Only one leading "#" and at most 8 hex digits; spaces around a pasted code are dropped.
class ColourCodeValidator : public QValidator
{
public:
    using QValidator::QValidator;

    State validate(QString& input, int& position) const override
    {
        const QString trimmed = input.trimmed();
        if (trimmed != input) {
            position = std::max(0, std::min(int(trimmed.size()), position - int(input.indexOf(trimmed))));
            input = trimmed;
        }
        static const QRegularExpression allowed(QStringLiteral("^#?[0-9A-Fa-f]{0,8}$"));
        if (!allowed.match(input).hasMatch())
            return Invalid;
        return colourFromCode(input) ? Acceptable : Intermediate;
    }
};

} // namespace

std::optional<QColor> colourFromCode(const QString& code)
{
    QString digits = code.trimmed();
    if (digits.startsWith(QLatin1Char('#')))
        digits.remove(0, 1);
    static const QRegularExpression hex(QStringLiteral("^[0-9A-Fa-f]*$"));
    if (!hex.match(digits).hasMatch())
        return std::nullopt;
    if (digits.size() == 3)
        digits = QString(digits[0]) + digits[0] + digits[1] + digits[1] + digits[2] + digits[2];
    if (digits.size() != 6 && digits.size() != 8)
        return std::nullopt;
    const int alpha = digits.size() == 8 ? digits.mid(6, 2).toInt(nullptr, 16) : 255;
    return QColor(digits.mid(0, 2).toInt(nullptr, 16), digits.mid(2, 2).toInt(nullptr, 16),
                  digits.mid(4, 2).toInt(nullptr, 16), alpha);
}

ColourCodeField::ColourCodeField(QWidget* parent)
    : QLineEdit(parent)
{
    setValidator(new ColourCodeValidator(this));
    connect(this, &QLineEdit::textEdited, this, [this](const QString& text) {
        if (const std::optional<QColor> colour = colourFromCode(text); colour && *colour != m_colour) {
            m_colour = *colour;
            emit colourTyped(m_colour);
        }
    });
}

void ColourCodeField::setColour(const QColor& colour)
{
    m_colour = colour;
    showColour();
}

void ColourCodeField::showColour()
{
    // The theme files' form: lower case #rrggbb, plus aa when not opaque.
    setText(chrono::uiThemeColourText(m_colour).toLower());
}

void ColourCodeField::keyPressEvent(QKeyEvent* event)
{
    // Enter puts the code back and does not close the picker.
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        showColour();
        event->accept();
        return;
    }
    QLineEdit::keyPressEvent(event);
}

void ColourCodeField::focusOutEvent(QFocusEvent* event)
{
    showColour();
    QLineEdit::focusOutEvent(event);
}
