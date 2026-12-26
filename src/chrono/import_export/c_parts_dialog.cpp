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

#include "chrono/import_export/c_parts_dialog.h"

#include "chrono/dialog/c_wrapped_label.h"

#include <QCheckBox>
#include <QPushButton>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// c_parts_dialog.cpp 7.1.104

// --- Version history ----------------------------------------------------
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: one import and one export for every Chrono program (D-085)

namespace {

constexpr int firstWidth = 420;

CWrappedLabel *plainText(const QString &text)
{
    auto *label = new CWrappedLabel(text);
    label->setTextFormat(Qt::PlainText);
    return label;
}

} // namespace

CPartsDialog::CPartsDialog(const Texts &texts, const QList<Part> &parts, QWidget *parent)
    : CDialogWindow(parent)
{
    setWindowTitle(texts.title);
    setBlocking(true);
    auto *column = new QVBoxLayout;
    column->addWidget(plainText(texts.sentence));
    for (const Part &part : parts) {
        auto *box = new QCheckBox(part.name);
        box->setChecked(part.isTicked);
        column->addWidget(box);
        m_boxes.append({part.part, box});
        connect(box, &QCheckBox::toggled, this, [this] { m_button->setEnabled(!chosen().isEmpty()); });
    }
    if (!texts.below.isEmpty())
        column->addWidget(plainText(texts.below));
    const Button action(Ok, texts.action);
    setContents(column, {action, Cancel});
    setFirstSize(QSize(firstWidth, 0));
    m_button = pushButton(action);
    m_button->setEnabled(!chosen().isEmpty());
}

void CPartsDialog::setPreview(const QList<chrono::FilePart> &parts, bool isOn, std::function<void(const QList<chrono::FilePart> &parts)> show)
{
    m_toPreview = parts;
    m_show = std::move(show);
    m_preview = new QCheckBox(tr("Preview"));
    m_preview->setChecked(isOn);
    qobject_cast<QHBoxLayout *>(buttonRow()->layout())->insertWidget(0, m_preview);
    setTabOrder(m_boxes.last().second, m_preview);
    setTabOrder(m_preview, m_button);
    connect(m_preview, &QCheckBox::toggled, this, &CPartsDialog::showPreview);
    for (const auto &[part, box] : std::as_const(m_boxes))
        connect(box, &QCheckBox::toggled, this, &CPartsDialog::showPreview);
    showPreview();
}

void CPartsDialog::showPreview()
{
    if (m_preview == nullptr)
        return;
    QList<chrono::FilePart> parts = chosen();
    parts.removeIf([this](chrono::FilePart part) { return !m_toPreview.contains(part); });
    m_preview->setEnabled(!parts.isEmpty());
    m_show(m_preview->isChecked() ? parts : QList<chrono::FilePart>());
}

QList<chrono::FilePart> CPartsDialog::chosen() const
{
    QList<chrono::FilePart> parts;
    for (const auto &[part, box] : m_boxes) {
        if (box->isChecked())
            parts.append(part);
    }
    return parts;
}

QCheckBox *CPartsDialog::box(chrono::FilePart part) const
{
    for (const auto &[own, box] : m_boxes) {
        if (own == part)
            return box;
    }
    return nullptr;
}

void CPartsDialog::accept()
{
    // The action finds everything as it was, so that it does the same with a preview and without one.
    if (m_preview != nullptr)
        m_show({});
    if (!m_action || m_action())
        CDialogWindow::accept();
    else
        showPreview();
}
