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

#include "follow_picker.h"

#include "colour_names.h"
#include "colour_patch.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"

#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QStandardItemModel>
#include <QWheelEvent>

#include <algorithm>

// --- Version ------------------------------------------------------------
// follow_picker.cpp 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: The theme of an application (D-082)
// v4.0.67: The patches can be shown again (D-059)
// v4.0.57: It keeps the width its layout gives it (D-050)
// v4.0.52: Initial release: the dropdown with the base colour a colour follows (D-045)

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::ColourTable;
using chrono::coloursOf;
using chrono::scaledSize;

namespace {

// A patch with a border, the same whatever state its row is in.
QIcon patchOf(const QWidget* widget, const QColor& top, const QColor& bottom)
{
    const int side = scaledSize(16);
    const qreal ratio = widget->devicePixelRatioF();
    QPixmap patch((QSizeF(side, side) * ratio).toSize());
    patch.setDevicePixelRatio(ratio);
    patch.fill(Qt::transparent);
    QPainter painter(&patch);
    paintColourPatch(painter, QRect(0, 0, side, side), top, bottom);
    painter.setPen(QPen(coloursOf(widget).colour(ColourRole::FieldBorder), 1));
    painter.drawRect(QRectF(0.5, 0.5, side - 1, side - 1));
    painter.end();
    QIcon icon;
    for (const QIcon::Mode mode : {QIcon::Normal, QIcon::Active, QIcon::Selected, QIcon::Disabled})
        icon.addPixmap(patch, mode);
    return icon;
}

} // namespace

FollowPicker::FollowPicker(const ColourTable& table, ColourRole role, QWidget* parent)
    : FollowPicker(table, table.followed(role), parent)
{
}

FollowPicker::FollowPicker(const ColourTable& table, BaseColour followed, QWidget* parent)
    : QComboBox(parent)
{
    setObjectName(QStringLiteral("followPicker"));
    // As wide as its widest name, worked out once: the list never changes. With AdjustToContents, Qt also sets the dropdown
    // back to that width by a timer, past the layout, and it would no longer fill its column.
    setSizeAdjustPolicy(QComboBox::AdjustToContentsOnFirstShow);
    setIconSize(QSize(scaledSize(16), scaledSize(16)));
    // Not Qt::WheelFocus: the wheel is the page's.
    setFocusPolicy(Qt::StrongFocus);
    auto* rows = new QStandardItemModel(this);
    const bool isGradient = pairedBase(followed).has_value();
    for (const BaseGroup& group : baseGroups()) {
        // A group is all gradients or has none.
        if (pairedBase(group.bases.constFirst()).has_value() != isGradient)
            continue;
        if (!isGradient) {
            auto* heading = new QStandardItem(group.name);
            heading->setFlags(Qt::NoItemFlags);
            QFont bold = font();
            bold.setBold(true);
            heading->setFont(bold);
            rows->appendRow(heading);
        }
        for (const BaseColour base : group.bases) {
            const BaseColour bottom = pairedBase(base).value_or(base);
            auto* row = new QStandardItem(patchOf(this, table.base(base), table.base(bottom)), baseRowName(base));
            row->setData(static_cast<int>(base), Qt::UserRole);
            rows->appendRow(row);
        }
    }
    setModel(rows);
    // The whole list at once, as far as the screen has room.
    setMaxVisibleItems(std::max(rows->rowCount(), 1));
    setCurrentIndex(findData(static_cast<int>(followed)));
}

BaseColour FollowPicker::chosen() const
{
    return static_cast<BaseColour>(currentData().toInt());
}

void FollowPicker::showColours(const ColourTable& table)
{
    for (int row = 0; row < count(); ++row) {
        const QVariant data = itemData(row);
        if (!data.isValid())  // the name of a group
            continue;
        const auto base = static_cast<BaseColour>(data.toInt());
        setItemIcon(row, patchOf(this, table.base(base), table.base(pairedBase(base).value_or(base))));
    }
}

void FollowPicker::wheelEvent(QWheelEvent* event)
{
    event->ignore();
}
