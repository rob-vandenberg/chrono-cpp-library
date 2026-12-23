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

#include "chrono/dialog/c_wrapped_label.h"

#include "chrono/look/program_scale.h"

#include <QPainter>
#include <QTextDocument>
#include <QTextOption>

#include <algorithm>
#include <cmath>

// --- Version ------------------------------------------------------------
// c_wrapped_label.cpp 5.1.79

// --- Version history ----------------------------------------------------
// v5.1.79: New: a label whose long words wrap too (D-073)

namespace {

// A word is broken only when it is wider than this, at 100%: the label never makes a window wider for it.
constexpr int leastWidth = 160;

} // namespace

CWrappedLabel::CWrappedLabel(QWidget* parent)
    : CWrappedLabel(QString(), parent)
{
}

CWrappedLabel::CWrappedLabel(const QString& text, QWidget* parent)
    : QLabel(text, parent)
{
    setWordWrap(true);
}

void CWrappedLabel::prepare(QTextDocument& document, bool isBroken) const
{
    document.setDocumentMargin(0);
    document.setDefaultFont(font());
    const bool isRich = textFormat() == Qt::RichText || (textFormat() == Qt::AutoText && Qt::mightBeRichText(text()));
    if (isRich)
        document.setHtml(text());
    else
        document.setPlainText(text());
    QTextOption option = document.defaultTextOption();
    option.setWrapMode(isBroken ? QTextOption::WrapAtWordBoundaryOrAnywhere : QTextOption::WordWrap);
    document.setDefaultTextOption(option);
}

int CWrappedLabel::widestWord() const
{
    QTextDocument document;
    prepare(document, false);
    document.setTextWidth(1);
    return int(std::ceil(document.idealWidth()));
}

bool CWrappedLabel::breaksWords(int width) const
{
    return wordWrap() && !text().isEmpty() && widestWord() > width - 2 * margin();
}

QSize CWrappedLabel::minimumSizeHint() const
{
    QSize size = QLabel::minimumSizeHint();
    if (wordWrap())
        size.setWidth(std::min(size.width(), chrono::scaledSize(leastWidth)));
    return size;
}

int CWrappedLabel::heightForWidth(int width) const
{
    if (!breaksWords(width))
        return QLabel::heightForWidth(width);
    QTextDocument document;
    prepare(document, true);
    document.setTextWidth(std::max(1, width - 2 * margin()));
    return int(std::ceil(document.size().height())) + 2 * margin();
}

void CWrappedLabel::paintEvent(QPaintEvent* event)
{
    if (!breaksWords(width())) {
        QLabel::paintEvent(event);
        return;
    }
    // A text that can be selected is a document inside QLabel, which wraps at words alone each time it is laid out again.
    if (auto* shown = findChild<QTextDocument*>(); shown != nullptr) {
        QLabel::heightForWidth(width());  // lays it out, so that the painting doesn't do it once more
        QTextOption option = shown->defaultTextOption();
        if (option.wrapMode() != QTextOption::WrapAtWordBoundaryOrAnywhere) {
            option.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
            shown->setDefaultTextOption(option);
        }
        QLabel::paintEvent(event);
        return;
    }
    QPainter painter(this);
    painter.setPen(palette().color(foregroundRole()));
    QTextOption option(Qt::AlignLeft | Qt::AlignTop);
    option.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    painter.drawText(QRectF(contentsRect()).marginsRemoved(QMarginsF(margin(), margin(), margin(), margin())), text(), option);
}
