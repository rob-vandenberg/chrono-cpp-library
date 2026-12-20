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
#include "colour_picker.h"

#include "colour_code_field.h"
#include "colour_field.h"
#include "colour_grid.h"
#include "colour_preview.h"
#include "custom_colours.h"
#include "screen_colour_picking.h"

#include "chrono/look/program_scale.h"

#include <QColorDialog>
#include <QDialogButtonBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// colour_picker.cpp 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the editor's own colour picker (D-030)

using chrono::scaledSize;

namespace {

constexpr int basicRows = 6;
constexpr int customRows = 2;
constexpr int gridColumns = 8;

QSpinBox* numberBox(int highest, const char* name, QWidget* parent)
{
    auto* box = new QSpinBox(parent);
    box->setRange(0, highest);
    box->setObjectName(QLatin1String(name));
    return box;
}

QLabel* labelFor(const QString& text, QWidget* buddy, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setBuddy(buddy);
    label->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    return label;
}

} // namespace

ColourPicker::ColourPicker(const QColor& old, const QString& title, QWidget* parent)
    : QDialog(parent)
    , m_colour(old)
    , m_picking(new ScreenColourPicking(this))
{
    setObjectName(QStringLiteral("colourPicker"));
    setWindowTitle(title);
    setModal(true);
    build();
    connectParts();
    setColour(old, Source::None);
    selectOpeningCell();
}

ColourPicker::~ColourPicker() = default;

void ColourPicker::build()
{
    // Left: basic colours, Pick Screen Color, custom colours.
    m_basic = new ColourGrid(basicRows, gridColumns, [](int cell) { return QColorDialog::standardColor(cell); }, false,
                             this);
    m_basic->setObjectName(QStringLiteral("basicColours"));
    m_custom = new ColourGrid(customRows, gridColumns, [](int cell) { return customColour(cell); }, true,
                              this);
    m_custom->setObjectName(QStringLiteral("customColours"));
    m_pickScreen = new QPushButton(tr("&Pick Screen Color"), this);
    m_pickScreen->setObjectName(QStringLiteral("pickScreenColour"));
    m_pickScreen->setVisible(canReadScreen());
    m_pickText = new QLabel(this);
    m_pickText->setObjectName(QStringLiteral("pickScreenText"));
    m_pickText->setMinimumHeight(2 * fontMetrics().lineSpacing());
    m_addCustom = new QPushButton(tr("&Add to Custom Colors"), this);
    m_addCustom->setObjectName(QStringLiteral("addToCustomColours"));
    auto* basicLabel = new QLabel(tr("&Basic colors"), this);
    basicLabel->setBuddy(m_basic);
    auto* customLabel = new QLabel(tr("&Custom colors"), this);
    customLabel->setBuddy(m_custom);
    auto* left = new QVBoxLayout;
    left->addWidget(basicLabel);
    left->addWidget(m_basic);
    left->addWidget(m_pickScreen);
    left->addWidget(m_pickText);
    left->addStretch(1);
    left->addWidget(customLabel);
    left->addWidget(m_custom);
    left->addWidget(m_addCustom);

    // Right: the colour field and the value strip, then the number block.
    m_field = new HueSaturationField(this);
    m_field->setObjectName(QStringLiteral("hueSaturationField"));
    m_strip = new ValueStrip(this);
    m_strip->setObjectName(QStringLiteral("valueStrip"));
    auto* fieldRow = new QHBoxLayout;
    fieldRow->setSpacing(scaledSize(10));
    fieldRow->addWidget(m_field);
    fieldRow->addWidget(m_strip);
    fieldRow->addStretch(1);

    m_preview = new ColourPreview(m_colour, this);
    m_preview->setObjectName(QStringLiteral("colourPreview"));
    m_hueBox = numberBox(359, "hue", this);
    m_saturationBox = numberBox(255, "saturation", this);
    m_valueBox = numberBox(255, "value", this);
    m_redBox = numberBox(255, "red", this);
    m_greenBox = numberBox(255, "green", this);
    m_blueBox = numberBox(255, "blue", this);
    m_alphaBox = numberBox(255, "alpha", this);
    m_code = new ColourCodeField(this);
    m_code->setObjectName(QStringLiteral("htmlCode"));
    auto* numbers = new QGridLayout;
    numbers->addWidget(labelFor(tr("Hu&e:"), m_hueBox, this), 0, 0);
    numbers->addWidget(m_hueBox, 0, 1);
    numbers->addWidget(labelFor(tr("&Red:"), m_redBox, this), 0, 2);
    numbers->addWidget(m_redBox, 0, 3);
    numbers->addWidget(labelFor(tr("&Sat:"), m_saturationBox, this), 1, 0);
    numbers->addWidget(m_saturationBox, 1, 1);
    numbers->addWidget(labelFor(tr("&Green:"), m_greenBox, this), 1, 2);
    numbers->addWidget(m_greenBox, 1, 3);
    numbers->addWidget(labelFor(tr("&Val:"), m_valueBox, this), 2, 0);
    numbers->addWidget(m_valueBox, 2, 1);
    numbers->addWidget(labelFor(tr("Bl&ue:"), m_blueBox, this), 2, 2);
    numbers->addWidget(m_blueBox, 2, 3);
    numbers->addWidget(labelFor(tr("A&lpha channel:"), m_alphaBox, this), 3, 0, 1, 3);
    numbers->addWidget(m_alphaBox, 3, 3);
    numbers->addWidget(labelFor(tr("&HTML:"), m_code, this), 4, 0);
    numbers->addWidget(m_code, 4, 1, 1, 3);
    auto* numberBlock = new QHBoxLayout;
    numberBlock->addWidget(m_preview);
    numberBlock->addLayout(numbers);

    auto* right = new QVBoxLayout;
    right->addLayout(fieldRow);
    right->addStretch(1);
    right->addLayout(numberBlock);

    auto* columns = new QHBoxLayout;
    columns->addLayout(left);
    columns->addLayout(right);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_ok = buttons->button(QDialogButtonBox::Ok);
    m_cancel = buttons->button(QDialogButtonBox::Cancel);
    m_ok->setDefault(true);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* whole = new QVBoxLayout(this);
    whole->addLayout(columns);
    whole->addWidget(buttons);
    // The size follows the contents and cannot be changed.
    whole->setSizeConstraint(QLayout::SetFixedSize);
    setSizeGripEnabled(false);
}

void ColourPicker::connectParts()
{
    // A cell picked from a grid gives red, green and blue; the alpha stays.
    const auto fromGrid = [this](ColourGrid* grid, ColourGrid* other, int cell) {
        QColor colour = grid->colourOf(cell);
        colour.setAlpha(m_colour.alpha());
        other->clearSelection();
        setColour(colour, Source::None);
    };
    connect(m_basic, &ColourGrid::cellSelected, this, [this, fromGrid](int cell) { fromGrid(m_basic, m_custom, cell); });
    connect(m_custom, &ColourGrid::cellSelected, this, [this, fromGrid](int cell) { fromGrid(m_custom, m_basic, cell); });
    connect(m_custom, &ColourGrid::currentChosen, this, [this](int cell) { m_nextCustom = cell; });
    connect(m_custom, &ColourGrid::colourDropped, this, [this](int cell, const QColor& colour) {
        setCustomColour(cell, colour);
        m_custom->update();
    });
    connect(m_addCustom, &QPushButton::clicked, this, &ColourPicker::addToCustomColours);

    connect(m_field, &HueSaturationField::hueSaturationPicked, this,
            [this](int hue, int saturation) { setHsv(hue, saturation, m_value, Source::Field); });
    connect(m_strip, &ValueStrip::valuePicked, this,
            [this](int value) { setHsv(m_hue, m_saturation, value, Source::Strip); });

    const auto hsvChanged = [this] {
        setHsv(m_hueBox->value(), m_saturationBox->value(), m_valueBox->value(), Source::Hsv);
    };
    for (QSpinBox* box : {m_hueBox, m_saturationBox, m_valueBox})
        connect(box, &QSpinBox::valueChanged, this, hsvChanged);
    const auto rgbChanged = [this] {
        setColour(QColor(m_redBox->value(), m_greenBox->value(), m_blueBox->value(), m_alphaBox->value()), Source::Rgb);
    };
    for (QSpinBox* box : {m_redBox, m_greenBox, m_blueBox, m_alphaBox})
        connect(box, &QSpinBox::valueChanged, this, rgbChanged);
    connect(m_code, &ColourCodeField::colourTyped, this, [this](const QColor& colour) { setColour(colour, Source::Code); });

    connect(m_preview, &ColourPreview::oldColourAsked, this, [this] { setColour(m_preview->old(), Source::None); });
    connect(m_preview, &ColourPreview::colourDropped, this, [this](QColor colour) {
        colour.setAlpha(m_colour.alpha());
        setColour(colour, Source::None);
    });

    connect(m_pickScreen, &QPushButton::clicked, this, &ColourPicker::startPicking);
    connect(m_picking, &ScreenColourPicking::colourUnderPointer, this, [this](QColor colour, const QPoint& place) {
        m_pickText->setText(tr("Cursor at %1, %2\nPress ESC to cancel").arg(place.x()).arg(place.y()));
        m_field->setCrossHidden(m_field->rect().contains(m_field->mapFromGlobal(place)));
        colour.setAlpha(m_colour.alpha());
        setColour(colour, Source::None);
    });
    connect(m_picking, &ScreenColourPicking::finished, this, &ColourPicker::stopPicking);
}

void ColourPicker::selectOpeningCell()
{
    // Opening on exactly a basic or a custom colour (red, green and blue; basic first) selects that cell.
    for (ColourGrid* grid : {m_basic, m_custom}) {
        for (int cell = 0; cell < grid->cellCount(); ++cell) {
            if (grid->colourOf(cell).rgb() == m_colour.rgb()) {
                grid->setCurrent(cell);
                grid->setSelected(cell);
                if (grid == m_custom)
                    m_nextCustom = cell;
                grid->setFocus();
                return;
            }
        }
    }
}

void ColourPicker::setHsv(int hue, int saturation, int value, Source source)
{
    m_hue = hue;
    m_saturation = saturation;
    m_value = value;
    m_colour = QColor::fromHsv(hue, saturation, value, m_colour.alpha());
    showEverywhere(source);
}

void ColourPicker::setColour(const QColor& colour, Source source)
{
    m_colour = colour.toRgb();
    // A grey has no hue: hue 0, the right edge of the field.
    m_hue = std::max(0, m_colour.hsvHue());
    m_saturation = m_colour.hsvSaturation();
    m_value = m_colour.value();
    showEverywhere(source);
}

void ColourPicker::showEverywhere(Source source)
{
    // One part updated from another never counts as a change of that part.
    const auto put = [](QSpinBox* box, int value) {
        const QSignalBlocker quiet(box);
        box->setValue(value);
    };
    if (source != Source::Hsv) {
        put(m_hueBox, m_hue);
        put(m_saturationBox, m_saturation);
        put(m_valueBox, m_value);
    }
    if (source != Source::Rgb) {
        put(m_redBox, m_colour.red());
        put(m_greenBox, m_colour.green());
        put(m_blueBox, m_colour.blue());
        put(m_alphaBox, m_colour.alpha());
    }
    if (source != Source::Code)
        m_code->setColour(m_colour);
    m_field->setHueSaturation(m_hue, m_saturation);
    m_strip->setColour(m_hue, m_saturation, m_value);
    m_preview->setColour(m_colour);
    emit colourChanged(m_colour);
}

void ColourPicker::addToCustomColours()
{
    setCustomColour(m_nextCustom, m_colour);
    m_nextCustom = (m_nextCustom + 1) % m_custom->cellCount();
    m_custom->update();
}

void ColourPicker::startPicking()
{
    m_beforePicking = m_colour;
    for (QPushButton* button : {m_pickScreen, m_addCustom, m_ok, m_cancel})
        button->setEnabled(false);
    m_picking->start(this);
}

void ColourPicker::stopPicking(bool taken)
{
    if (!taken)
        setColour(m_beforePicking, Source::None);
    m_pickText->clear();
    m_field->setCrossHidden(false);
    for (QPushButton* button : {m_pickScreen, m_addCustom, m_ok, m_cancel})
        button->setEnabled(true);
}
