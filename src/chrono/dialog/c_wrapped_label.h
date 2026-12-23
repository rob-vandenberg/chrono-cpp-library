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

#include <QLabel>

class QTextDocument;

// --- Version ------------------------------------------------------------
// c_wrapped_label.h 5.1.79

// --- Version history ----------------------------------------------------
// v5.1.79: New: a label whose long words wrap too (D-073)

// A QLabel whose text always wraps, also a word without spaces that is wider than the label, such as a long file name:
// QLabel makes itself as wide as the longest word. Selecting and copying give the text as it is.
class CWrappedLabel : public QLabel
{
    Q_OBJECT

public:
    explicit CWrappedLabel(QWidget* parent = nullptr);
    explicit CWrappedLabel(const QString& text, QWidget* parent = nullptr);

    QSize minimumSizeHint() const override;
    int heightForWidth(int width) const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    // The text in the label's own font; in `isBroken` a word breaks where it has to.
    void prepare(QTextDocument& document, bool isBroken) const;
    int widestWord() const;
    bool breaksWords(int width) const;
};
