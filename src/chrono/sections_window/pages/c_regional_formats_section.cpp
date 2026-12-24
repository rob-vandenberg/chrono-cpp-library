// SPDX-License-Identifier: AGPL-3.0-only
//
// CRegionalFormatsSection, the Regional Formats section of the Preferences window of every Chrono program.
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

#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include "chrono/sections_window/c_page_search.h"
#include "chrono/sections_window/c_settings_file.h"
#include "chrono/sections_window/c_window_look.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QEvent>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QRadioButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QTime>
#include <QVBoxLayout>

#include <array>
#include <utility>

// --- Version ------------------------------------------------------------
// c_regional_formats_section.cpp 7.0.92

// --- Version history ----------------------------------------------------
// v7.0.92: The dates are as high as the legend (D-081)
// v7.0.91: The same gap above both headings of the dates (D-081)
// v7.0.90: The fields of both dates start at one place; the frame keeps its height
// v7.0.88: One Follow the system for the short and the long date (D-081)
// v7.0.85: The window is called Preferences (D-079)
// v2.2.8: The legend's names in the program's language; the date stays together at the top, the legend against the
//         right edge; the heading Short date always
// v2.1.4: Custom short date, the long date when a program asks for it, the legend of the letters
// v2.0.3: An Import of an older file doesn't count its old keys as skipped
// v2.0.2: Renamed from CLocalizationSection (c_localization_section); the title is "Regional Formats"
// v1.0.0: Moved into the Chrono C++ library
// v0.2.98: A program says whether it shows the currency; what is not shown keeps its values
// v0.1.66: Import and Export
// v0.0.35: Before and After stand in one row
// v0.0.34: The examples are no part of a search
// v0.0.33: Initial release

namespace {

using Kind = CRegionalFormats::Group;

constexpr int betweenChoices = 18;  // between two round buttons in one row
constexpr int betweenControls = 6;
// With this gap above both headings the two dates are exactly as high as the legend beside them, so the frame has one height (D-081).
constexpr int aboveHeading = 12;
constexpr int separatorWidth = 48;
constexpr int currencyWidth = 72;
constexpr int formatWidth = 160;
// The date of the examples (section 13.3): a Saturday.
const QDate exampleDate(2026, 4, 25);
constexpr std::array<Kind, 6> everyGroup{Kind::Date, Kind::Time, Kind::Numbers, Kind::FirstDay, Kind::Measurement, Kind::Temperature};

constexpr int twelveHours = 12;
constexpr int twentyFourHours = 24;
// What the examples show (section 13.3).
constexpr double exampleNumber = 1000000.0;
constexpr int exampleDecimals = 2;
constexpr double exampleDistance = 10.0;
constexpr double exampleWeight = 5.0;
constexpr double exampleTemperature = 21.0;

} // namespace

CRegionalFormatsSection::CRegionalFormatsSection(const Shown &shown, QSettings &settings, std::function<void(const CRegionalFormats &)> use,
                                                 QWidget *parent)
    : CSettingsSection(parent)
    , m_shown(shown)
    , m_settings(settings)
    , m_use(std::move(use))
{
    m_regionalFormats.read(m_settings);
    m_saved = m_regionalFormats;
    for (const Kind group : everyGroup) {
        if (!m_shown.groups.contains(group))
            continue;
        Parts parts;
        parts.frame = addGroup(QString());
        if (group == Kind::Date) {
            // The date stands left, the legend of the letters right of it.
            auto *beside = new QHBoxLayout;
            parts.frame->addLayout(beside);
            parts.frame = new QVBoxLayout;
            CWindowLook::whenScaled(this, [column = parts.frame] { column->setSpacing(CWindowLook::scaledSize(betweenControls)); });
            beside->addLayout(parts.frame);
            beside->setAlignment(parts.frame, Qt::AlignTop);  // the legend beside it never stretches the date
            beside->addSpacing(CWindowLook::scaledSize(betweenChoices));
            beside->addStretch();  // the legend stands against the right edge of the group
            beside->addWidget(addLegend(), 0, m_shown.hasLongDate ? Qt::Alignment() : Qt::AlignTop);
        }
        if (CRegionalFormats::isSupplied(group)) {
            parts.follow = new QCheckBox;
            addChoice(parts.frame, parts.follow);
            connect(parts.follow, &QCheckBox::clicked, this, [this, group](bool follows) {
                CRegionalFormats formats = m_regionalFormats;
                formats.setFollowsSystem(group, follows);
                put(formats);
                emit changed();
            });
        }
        // Greyed as one while the group follows the computer.
        parts.controls = new QWidget;
        auto *inside = new QVBoxLayout(parts.controls);
        inside->setContentsMargins(0, 0, 0, 0);
        CWindowLook::whenScaled(parts.controls, [inside] { inside->setSpacing(CWindowLook::scaledSize(betweenControls)); });
        parts.frame->addWidget(parts.controls);
        switch (group) {
        case Kind::Date:
            addDate(inside, parts);
            break;
        case Kind::Time:
            m_clock = addChoices(inside, {twelveHours, twentyFourHours});
            connect(m_clock, &QButtonGroup::idClicked, this,
                    [this](int id) { change([id](CRegionalFormats::Values &values) { values.is24Hour = id == twentyFourHours; }); });
            break;
        case Kind::Numbers:
            addNumbers(inside);
            break;
        case Kind::FirstDay:
            m_firstDay = addChoices(inside, {Qt::Saturday, Qt::Sunday, Qt::Monday});
            connect(m_firstDay, &QButtonGroup::idClicked, this,
                    [this](int id) { change([id](CRegionalFormats::Values &values) { values.firstDay = static_cast<Qt::DayOfWeek>(id); }); });
            break;
        case Kind::Measurement:
            m_measurement = addChoices(inside, {0, 1});
            connect(m_measurement, &QButtonGroup::idClicked, this,
                    [this](int id) { change([id](CRegionalFormats::Values &values) { values.isMetric = id == 0; }); });
            break;
        case Kind::Temperature:
            m_temperature = addChoices(inside, {static_cast<int>(CRegionalFormats::TemperatureUnit::Celsius),
                                                static_cast<int>(CRegionalFormats::TemperatureUnit::Fahrenheit),
                                                static_cast<int>(CRegionalFormats::TemperatureUnit::Kelvin)});
            connect(m_temperature, &QButtonGroup::idClicked, this, [this](int id) {
                change([id](CRegionalFormats::Values &values) { values.temperature = static_cast<CRegionalFormats::TemperatureUnit>(id); });
            });
            break;
        case Kind::LongDate:
            break;  // a part of Date (addLongDate)
        }
        if (group != Kind::FirstDay && group != Kind::Date) {
            parts.example = newExample();
            parts.frame->addWidget(parts.example);
        }
        m_parts.insert(static_cast<int>(group), parts);
    }
    showTexts();
    showValues();
}

QString CRegionalFormatsSection::title() const
{
    return tr("Regional Formats");
}

bool CRegionalFormatsSection::hasChanges() const
{
    return m_regionalFormats != m_saved;
}

void CRegionalFormatsSection::save()
{
    write(m_settings);
    m_saved = m_regionalFormats;
}

void CRegionalFormatsSection::revert()
{
    put(m_saved);
}

void CRegionalFormatsSection::restoreDefaults()
{
    CRegionalFormats defaults;
    // A group that isn't shown keeps its values.
    CRegionalFormats::Values values = m_regionalFormats.values();
    if (m_shown.groups.contains(Kind::Temperature))
        values.temperature = defaults.values().temperature;
    for (const Kind group : everyGroup) {
        if (!m_shown.groups.contains(group) && !m_regionalFormats.followsSystem(group))
            defaults.setFollowsSystem(group, false);
    }
    defaults.setValues(values);
    put(defaults);
}

void CRegionalFormatsSection::write(QSettings &settings) const
{
    // Numbers that follow the computer are not kept, but the user can't see here that the currency goes with them.
    QList<std::pair<QString, QVariant>> currency;
    if (!m_shown.hasCurrency && m_regionalFormats.followsSystem(Kind::Numbers)) {
        for (const QString &key : {QStringLiteral("regional-formats/currency"), QStringLiteral("regional-formats/currency-before"), QStringLiteral("regional-formats/currency-space")}) {
            if (m_settings.contains(key))
                currency.append({key, m_settings.value(key)});
        }
    }
    m_regionalFormats.write(settings);
    for (const auto &[key, value] : currency)
        settings.setValue(key, value);
}

void CRegionalFormatsSection::load(const QSettings &settings)
{
    CRegionalFormats formats;
    formats.read(settings);
    put(formats);
    CPassingSettings taken;
    write(taken.settings());
    m_oldKeysTakenOver = CRegionalFormats::oldKeysTakenOver(settings, taken.settings());
}

int CRegionalFormatsSection::importNoteSettings() const
{
    return m_oldKeysTakenOver;
}

const CRegionalFormats &CRegionalFormatsSection::regionalFormats() const
{
    return m_regionalFormats;
}

QCheckBox *CRegionalFormatsSection::followSystem(Kind group) const
{
    return m_parts.value(static_cast<int>(group)).follow;
}

QLabel *CRegionalFormatsSection::example(Kind group) const
{
    return m_parts.value(static_cast<int>(group)).example;
}

QComboBox *CRegionalFormatsSection::dateOrder() const
{
    return m_dateOrder;
}

QLineEdit *CRegionalFormatsSection::dateSeparator() const
{
    return m_dateSeparator;
}

QLineEdit *CRegionalFormatsSection::dateFormat() const
{
    return m_dateFormat;
}

QLineEdit *CRegionalFormatsSection::longDateFormat() const
{
    return m_longDateFormat;
}

QWidget *CRegionalFormatsSection::legend() const
{
    return m_legend;
}

QButtonGroup *CRegionalFormatsSection::clock() const
{
    return m_clock;
}

QLineEdit *CRegionalFormatsSection::thousandsSeparator() const
{
    return m_thousands;
}

QLineEdit *CRegionalFormatsSection::decimalSeparator() const
{
    return m_decimal;
}

QLineEdit *CRegionalFormatsSection::currency() const
{
    return m_currency;
}

QButtonGroup *CRegionalFormatsSection::currencyPosition() const
{
    return m_currencyPosition;
}

QCheckBox *CRegionalFormatsSection::currencySpace() const
{
    return m_currencySpace;
}

QButtonGroup *CRegionalFormatsSection::firstDay() const
{
    return m_firstDay;
}

QButtonGroup *CRegionalFormatsSection::measurement() const
{
    return m_measurement;
}

QButtonGroup *CRegionalFormatsSection::temperature() const
{
    return m_temperature;
}

void CRegionalFormatsSection::changeEvent(QEvent *event)
{
    CSettingsSection::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) {
        showTexts();
        showExamples();
    } else if (event->type() == QEvent::LocaleChange) {
        // The computer's own settings have changed: nothing the user has to save.
        m_saved.takeSystem();
        CRegionalFormats formats = m_regionalFormats;
        formats.takeSystem();
        put(formats);
    }
}

void CRegionalFormatsSection::addDate(QVBoxLayout *inside, Parts &parts)
{
    auto *grid = new QGridLayout;
    inside->addLayout(grid);
    CWindowLook::whenScaled(this, [grid] { grid->setSpacing(CWindowLook::scaledSize(betweenControls)); });
    grid->setColumnStretch(2, 1);
    m_shortDateHeading = addPartHeading(grid, 1);
    // With Custom the format takes the place of the separator. The label that is hidden keeps its room, so the fields never move.
    m_dateLabels = {addLabel(grid, 2), addLabel(grid, 3), addLabel(grid, 3)};
    for (QLabel *label : {m_dateLabels[1], m_dateLabels[2]}) {
        QSizePolicy policy = label->sizePolicy();
        policy.setRetainSizeWhenHidden(true);
        label->setSizePolicy(policy);
    }
    m_dateOrder = new QComboBox;
    m_dateOrder->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_dateOrder->addItem(QString(), static_cast<int>(CRegionalFormats::DateOrder::DayMonthYear));
    m_dateOrder->addItem(QString(), static_cast<int>(CRegionalFormats::DateOrder::MonthDayYear));
    m_dateOrder->addItem(QString(), static_cast<int>(CRegionalFormats::DateOrder::YearMonthDay));
    m_dateOrder->addItem(QString(), static_cast<int>(CRegionalFormats::DateOrder::Custom));
    grid->addWidget(m_dateOrder, 2, 1, Qt::AlignLeft);
    connect(m_dateOrder, &QComboBox::activated, this, [this](int index) {
        const auto order = static_cast<CRegionalFormats::DateOrder>(m_dateOrder->itemData(index).toInt());
        change([order](CRegionalFormats::Values &values) {
            // Custom starts from the order and the separator on the screen, so the date stays as it was.
            if (order == CRegionalFormats::DateOrder::Custom && values.dateOrder != order)
                values.dateFormat = CRegionalFormats::orderFormat(values.dateOrder, values.dateSeparator);
            values.dateOrder = order;
        });
        m_dateFormat->setText(m_regionalFormats.values().dateFormat);
    });
    m_dateSeparator = addField(grid, 3, separatorWidth, &CRegionalFormats::Values::dateSeparator, false);
    m_dateFormat = addField(grid, 3, formatWidth, &CRegionalFormats::Values::dateFormat, false);
    parts.fields = {m_dateLabels[0], m_dateLabels[1], m_dateLabels[2], m_dateOrder, m_dateSeparator, m_dateFormat};
    parts.example = newExample();
    grid->addWidget(parts.example, 4, 0, 1, 3);
    if (m_shown.hasLongDate)
        addLongDate(grid, 5, parts);
}

void CRegionalFormatsSection::addLongDate(QGridLayout *grid, int row, const Parts &date)
{
    Parts parts;
    parts.frame = date.frame;
    parts.controls = date.controls;
    m_longDateHeading = addPartHeading(grid, row + 1);
    m_longDateLabel = addLabel(grid, row + 2);
    m_longDateFormat = addField(grid, row + 2, formatWidth, &CRegionalFormats::Values::longDateFormat, false);
    parts.fields = {m_longDateLabel, m_longDateFormat};
    parts.example = newExample();
    grid->addWidget(parts.example, row + 3, 0, 1, 3);
    m_parts.insert(static_cast<int>(Kind::LongDate), parts);
}

QLabel *CRegionalFormatsSection::newExample()
{
    auto *example = new QLabel;
    example->setTextFormat(Qt::PlainText);
    CPageSearch::leaveOut(example);
    return example;
}

QLabel *CRegionalFormatsSection::addPartHeading(QGridLayout *grid, int row)
{
    // A little more room above a heading than between the lines, the same above both.
    CWindowLook::whenScaled(this, [grid, row] { grid->setRowMinimumHeight(row - 1, CWindowLook::scaledSize(aboveHeading)); });
    auto *heading = new QLabel;
    QFont bold = heading->font();
    bold.setBold(true);
    heading->setFont(bold);
    grid->addWidget(heading, row, 0, 1, 3);
    return heading;
}

QWidget *CRegionalFormatsSection::addLegend()
{
    m_legend = new QWidget;
    auto *grid = new QGridLayout(m_legend);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setVerticalSpacing(0);  // between the rows stand rows of their own
    CWindowLook::whenScaled(m_legend, [grid] { grid->setHorizontalSpacing(CWindowLook::scaledSize(betweenChoices)); });
    // Fixed values, never those of today. The names are written in showTexts(), in the language of the program.
    const QList<std::pair<QString, QString>> rows{
        {QStringLiteral("d"), QStringLiteral("1 \u2026 31")},   {QStringLiteral("dd"), QStringLiteral("01 \u2026 31")},
        {QStringLiteral("ddd"), QString()},                     {QStringLiteral("dddd"), QString()},
        {QStringLiteral("m"), QStringLiteral("1 \u2026 12")},   {QStringLiteral("mm"), QStringLiteral("01 \u2026 12")},
        {QStringLiteral("mmm"), QString()},                     {QStringLiteral("mmmm"), QString()},
        {QStringLiteral("yy"), QStringLiteral("26")},           {QStringLiteral("yyyy"), QStringLiteral("2026")}};
    for (int row = 0; row < rows.size(); ++row) {
        auto *letters = new QLabel(rows[row].first);
        auto *value = new QLabel(rows[row].second);
        for (QLabel *label : {letters, value}) {
            label->setTextFormat(Qt::PlainText);
            CPageSearch::leaveOut(label);
        }
        grid->addWidget(letters, 2 * row, 0);
        grid->addWidget(value, 2 * row, 1);
        // Exactly as high as the two dates beside it: the gaps between the rows divide what is left of that height. With a fixed gap
        // every row would round its height for itself, and the two sides would differ by some pixels (D-081).
        if (row > 0 && m_shown.hasLongDate)
            grid->setRowStretch(2 * row - 1, 1);
        else if (row > 0)
            CWindowLook::whenScaled(letters, [grid, row] { grid->setRowMinimumHeight(2 * row - 1, CWindowLook::scaledSize(betweenControls)); });
        if (rows[row].second.isEmpty())
            m_legendNames.append(value);
    }
    return m_legend;
}

void CRegionalFormatsSection::showDateParts()
{
    if (m_dateOrder == nullptr)
        return;
    const CRegionalFormats::Values &values = m_regionalFormats.values();
    const bool isCustom = values.dateOrder == CRegionalFormats::DateOrder::Custom;
    m_dateLabels[1]->setVisible(!isCustom);
    m_dateSeparator->setVisible(!isCustom);
    m_dateLabels[2]->setVisible(isCustom);
    m_dateFormat->setVisible(isCustom);
    // While the dates follow the computer no format can be typed.
    m_legend->setVisible(!m_regionalFormats.followsSystem(Kind::Date) && (isCustom || m_longDateFormat != nullptr));
}

void CRegionalFormatsSection::addNumbers(QVBoxLayout *inside)
{
    auto *grid = new QGridLayout;
    inside->addLayout(grid);
    CWindowLook::whenScaled(this, [grid] { grid->setSpacing(CWindowLook::scaledSize(betweenControls)); });
    grid->setColumnStretch(2, 1);
    m_numberLabels = {addLabel(grid, 0), addLabel(grid, 1)};
    m_thousands = addField(grid, 0, separatorWidth, &CRegionalFormats::Values::thousands, true);
    m_decimal = addField(grid, 1, separatorWidth, &CRegionalFormats::Values::decimal, false);
    if (!m_shown.hasCurrency)
        return;
    m_numberLabels << addLabel(grid, 2) << addLabel(grid, 3);
    m_currency = addField(grid, 2, currencyWidth, &CRegionalFormats::Values::currency, false);
    // Two short choices behind a label stand in one row.
    auto *positions = new QHBoxLayout;
    CWindowLook::whenScaled(this, [positions] { positions->setSpacing(CWindowLook::scaledSize(betweenChoices)); });
    grid->addLayout(positions, 3, 1);
    m_currencyPosition = addChoices(positions, {0, 1});
    connect(m_currencyPosition, &QButtonGroup::idClicked, this,
            [this](int id) { change([id](CRegionalFormats::Values &values) { values.currencyBefore = id == 0; }); });
    m_currencySpace = new QCheckBox;
    addChoice(inside, m_currencySpace);
    connect(m_currencySpace, &QCheckBox::clicked, this,
            [this](bool checked) { change([checked](CRegionalFormats::Values &values) { values.currencySpace = checked; }); });
}

QButtonGroup *CRegionalFormatsSection::addChoices(QBoxLayout *inside, const QList<int> &ids)
{
    auto *group = new QButtonGroup(this);
    for (const int id : ids) {
        auto *button = new QRadioButton;
        group->addButton(button, id);
        addChoice(inside, button);
    }
    return group;
}

QLineEdit *CRegionalFormatsSection::addField(QGridLayout *grid, int row, int width, QString CRegionalFormats::Values::*value, bool mayBeEmpty)
{
    auto *field = new QLineEdit;
    CWindowLook::whenScaled(field, [field, width] { field->setFixedWidth(CWindowLook::scaledSize(width)); });
    grid->addWidget(field, row, 1, Qt::AlignLeft);
    // While a field that must hold something is empty, the last value stays in use; it is back when the field is left.
    connect(field, &QLineEdit::textEdited, this, [this, value, mayBeEmpty](const QString &text) {
        if (mayBeEmpty || !text.isEmpty())
            change([value, &text](CRegionalFormats::Values &values) { values.*value = text; });
    });
    connect(field, &QLineEdit::editingFinished, this, [this, field, value] {
        if (field->text() != m_regionalFormats.values().*value)
            field->setText(m_regionalFormats.values().*value);
    });
    return field;
}

QLabel *CRegionalFormatsSection::addLabel(QGridLayout *grid, int row)
{
    auto *label = new QLabel;
    grid->addWidget(label, row, 0);
    return label;
}

void CRegionalFormatsSection::change(const std::function<void(CRegionalFormats::Values &)> &how)
{
    CRegionalFormats::Values values = m_regionalFormats.values();
    how(values);
    m_regionalFormats.setValues(values);
    m_use(m_regionalFormats);
    showDateParts();
    showExamples();
    emit changed();
}

void CRegionalFormatsSection::put(const CRegionalFormats &formats)
{
    m_regionalFormats = formats;
    m_use(m_regionalFormats);
    showValues();
}

void CRegionalFormatsSection::showValues()
{
    const CRegionalFormats::Values &values = m_regionalFormats.values();
    for (auto part = m_parts.cbegin(); part != m_parts.cend(); ++part) {
        const bool follows = m_regionalFormats.followsSystem(static_cast<Kind>(part.key()));
        if (part->follow != nullptr)
            part->follow->setChecked(follows);
        if (part->fields.isEmpty())
            part->controls->setEnabled(!follows);
        for (QWidget *field : part->fields)
            field->setEnabled(!follows);
    }
    const auto check = [](const QButtonGroup *group, int id) {
        if (group != nullptr)
            group->button(id)->setChecked(true);
    };
    if (m_dateOrder != nullptr) {
        const QSignalBlocker quiet(m_dateOrder);
        m_dateOrder->setCurrentIndex(m_dateOrder->findData(static_cast<int>(values.dateOrder)));
        m_dateSeparator->setText(values.dateSeparator);
        m_dateFormat->setText(values.dateFormat);
    }
    if (m_longDateFormat != nullptr)
        m_longDateFormat->setText(values.longDateFormat);
    showDateParts();
    check(m_clock, values.is24Hour ? twentyFourHours : twelveHours);
    if (m_thousands != nullptr) {
        m_thousands->setText(values.thousands);
        m_decimal->setText(values.decimal);
    }
    if (m_currency != nullptr) {
        m_currency->setText(values.currency);
        m_currencySpace->setChecked(values.currencySpace);
    }
    check(m_currencyPosition, values.currencyBefore ? 0 : 1);
    check(m_firstDay, values.firstDay);
    check(m_measurement, values.isMetric ? 0 : 1);
    check(m_temperature, static_cast<int>(values.temperature));
    showExamples();
}

void CRegionalFormatsSection::showExamples()
{
    const auto show = [this](Kind group, const QString &text) {
        if (QLabel *label = example(group); label != nullptr)
            label->setText(tr("Example: %1").arg(text));
    };
    show(Kind::Date, m_regionalFormats.shortDate(exampleDate));
    show(Kind::LongDate, m_regionalFormats.longDate(exampleDate));
    show(Kind::Time, m_regionalFormats.time(QTime(14, 30)));
    const QString number = m_regionalFormats.number(exampleNumber, exampleDecimals);
    show(Kind::Numbers, m_shown.hasCurrency ? number + QStringLiteral("   ") + m_regionalFormats.money(exampleNumber) : number);
    show(Kind::Measurement, m_regionalFormats.distance(exampleDistance) + QStringLiteral(", ") + m_regionalFormats.weight(exampleWeight));
    show(Kind::Temperature, m_regionalFormats.temperature(exampleTemperature));
}

void CRegionalFormatsSection::showTexts()
{
    const QHash<int, QString> headings{
        {static_cast<int>(Kind::Date), tr("Date")},
        {static_cast<int>(Kind::Time), tr("Time")},
        {static_cast<int>(Kind::Numbers), tr("Numbers")},
        {static_cast<int>(Kind::FirstDay), tr("First day of the week")},
        {static_cast<int>(Kind::Measurement), tr("Measurement system")},
        {static_cast<int>(Kind::Temperature), tr("Temperature")},
    };
    for (auto part = m_parts.cbegin(); part != m_parts.cend(); ++part) {
        if (headings.contains(part.key()))  // the long date is a part of Date
            setGroupHeading(part->controls, headings.value(part.key()));
        if (part->follow != nullptr)
            part->follow->setText(tr("Follow the system"));
    }
    if (m_dateOrder != nullptr) {
        m_dateLabels[0]->setText(tr("Order"));
        m_dateLabels[1]->setText(tr("Separator"));
        m_dateOrder->setItemText(0, tr("DD-MM-YYYY"));
        m_dateOrder->setItemText(1, tr("MM-DD-YYYY"));
        m_dateOrder->setItemText(2, tr("YYYY-MM-DD"));
        m_dateOrder->setItemText(3, tr("Custom"));
        m_dateLabels[2]->setText(tr("Format"));
        // The names as a date format writes them: Monday, January.
        const QLocale names = CRegionalFormats::programLanguage();
        m_legendNames[0]->setText(names.dayName(Qt::Monday, QLocale::ShortFormat));
        m_legendNames[1]->setText(names.dayName(Qt::Monday, QLocale::LongFormat));
        m_legendNames[2]->setText(names.monthName(1, QLocale::ShortFormat));
        m_legendNames[3]->setText(names.monthName(1, QLocale::LongFormat));
    }
    if (m_shortDateHeading != nullptr)
        m_shortDateHeading->setText(tr("Short date"));
    if (m_longDateHeading != nullptr) {
        m_longDateHeading->setText(tr("Long date"));
        m_longDateLabel->setText(tr("Format"));
    }
    if (m_clock != nullptr) {
        m_clock->button(twelveHours)->setText(tr("12-hour clock"));
        m_clock->button(twentyFourHours)->setText(tr("24-hour clock"));
    }
    if (m_thousands != nullptr) {
        m_numberLabels[0]->setText(tr("Thousands separator"));
        m_numberLabels[1]->setText(tr("Decimal separator"));
    }
    if (m_currency != nullptr) {
        m_numberLabels[2]->setText(tr("Currency"));
        m_numberLabels[3]->setText(tr("Currency position"));
        m_currencyPosition->button(0)->setText(tr("Before"));
        m_currencyPosition->button(1)->setText(tr("After"));
        m_currencySpace->setText(tr("Space between currency and number"));
    }
    if (m_firstDay != nullptr) {
        m_firstDay->button(Qt::Saturday)->setText(tr("Saturday"));
        m_firstDay->button(Qt::Sunday)->setText(tr("Sunday"));
        m_firstDay->button(Qt::Monday)->setText(tr("Monday"));
    }
    if (m_measurement != nullptr) {
        m_measurement->button(0)->setText(tr("Metric system"));
        m_measurement->button(1)->setText(tr("Imperial system"));
    }
    if (m_temperature != nullptr) {
        m_temperature->button(static_cast<int>(CRegionalFormats::TemperatureUnit::Celsius))->setText(tr("Celsius"));
        m_temperature->button(static_cast<int>(CRegionalFormats::TemperatureUnit::Fahrenheit))->setText(tr("Fahrenheit"));
        m_temperature->button(static_cast<int>(CRegionalFormats::TemperatureUnit::Kelvin))->setText(tr("Kelvin"));
    }
}
