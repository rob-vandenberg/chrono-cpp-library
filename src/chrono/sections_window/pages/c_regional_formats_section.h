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

#pragma once

#include "chrono/regional_formats/c_regional_formats.h"
#include "chrono/sections_window/c_settings_section.h"

#include <QHash>
#include <QList>

#include <functional>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QGridLayout;
class QLineEdit;
class QSettings;

// --- Version ------------------------------------------------------------
// c_regional_formats_section.h 7.0.91

// --- Version history ----------------------------------------------------
// v7.0.91: The same gap above both headings of the dates (D-081)
// v7.0.90: The fields of both dates start at one place; the frame keeps its height
// v7.0.88: One Follow the system for the short and the long date (D-081)
// v7.0.85: The window is called Preferences (D-079)
// v2.2.8: The headings Short date and Long date over their parts
// v2.1.4: Custom short date, the long date when a program asks for it, the legend of the letters
// v2.0.3: An Import of an older file doesn't count its old keys as skipped
// v2.0.2: Renamed from CLocalizationSection (c_localization_section); the title is "Regional Formats"
// v1.0.0: Moved into the Chrono C++ library
// v0.2.98: A program says whether it shows the currency; what is not shown keeps its values
// v0.1.66: Import and Export
// v0.0.35: addChoices fills any row or column
// v0.0.33: Initial release

// The Regional Formats section (cpp-application-requirements.md, section 13): how the program writes dates, times, numbers
// and measurements. It shows only the groups the program uses, and keeps them in the program's settings.
class CRegionalFormatsSection : public CSettingsSection
{
    Q_OBJECT

public:
    // What a program shows here: the groups it uses, whether Numbers has the currency, and whether Date has the long date.
    struct Shown {
        QList<CRegionalFormats::Group> groups;
        bool hasCurrency = true;
        bool hasLongDate = false;
    };

    // `use` puts the settings in use in the whole program, at every change.
    CRegionalFormatsSection(const Shown &shown, QSettings &settings, std::function<void(const CRegionalFormats &)> use,
                         QWidget *parent = nullptr);

    QString title() const override;
    bool hasChanges() const override;
    void save() override;
    void revert() override;
    void restoreDefaults() override;
    void write(QSettings &settings) const override;
    void load(const QSettings &settings) override;
    // The old keys of an imported file of an older version that were taken over: not skipped.
    int importNoteSettings() const override;

    const CRegionalFormats &regionalFormats() const;

    // The controls; null for a group the program does not use, and those of the currency when it isn't shown.
    // Null too when the computer does not supply it, and for the long date: the box of Date holds for both dates.
    QCheckBox *followSystem(CRegionalFormats::Group group) const;
    QLabel *example(CRegionalFormats::Group group) const;
    QComboBox *dateOrder() const;
    QLineEdit *dateSeparator() const;
    QLineEdit *dateFormat() const;      // the short date with Custom
    QLineEdit *longDateFormat() const;  // null when the long date isn't shown
    // The letters of a date format with what they give; shown while there is a date format to type.
    QWidget *legend() const;
    QButtonGroup *clock() const;             // 12 and 24
    QLineEdit *thousandsSeparator() const;
    QLineEdit *decimalSeparator() const;
    QLineEdit *currency() const;
    QButtonGroup *currencyPosition() const;  // 0 before, 1 after
    QCheckBox *currencySpace() const;
    QButtonGroup *firstDay() const;          // Qt::DayOfWeek
    QButtonGroup *measurement() const;       // 0 metric, 1 imperial
    QButtonGroup *temperature() const;       // CRegionalFormats::TemperatureUnit

protected:
    void changeEvent(QEvent *event) override;

private:
    struct Parts {
        QVBoxLayout *frame = nullptr;
        QCheckBox *follow = nullptr;
        QWidget *controls = nullptr;
        // What is greyed while the group follows the computer, when that isn't all of `controls`.
        QList<QWidget *> fields = {};
        QLabel *example = nullptr;
    };

    // Both dates stand in one grid, so that all their fields start at the same place.
    void addDate(QVBoxLayout *inside, Parts &parts);
    void addLongDate(QGridLayout *grid, int row, const Parts &date);
    QWidget *addLegend();
    // A heading in `row`, with the gap above it in the row before.
    QLabel *addPartHeading(QGridLayout *grid, int row);
    static QLabel *newExample();
    void showDateParts();
    void addNumbers(QVBoxLayout *inside);
    QButtonGroup *addChoices(QBoxLayout *inside, const QList<int> &ids);
    QLineEdit *addField(QGridLayout *grid, int row, int width, QString CRegionalFormats::Values::*value, bool mayBeEmpty);
    QLabel *addLabel(QGridLayout *grid, int row);
    void change(const std::function<void(CRegionalFormats::Values &)> &how);
    void put(const CRegionalFormats &formats);
    void showValues();
    void showExamples();
    void showTexts();

    Shown m_shown;
    QSettings &m_settings;
    std::function<void(const CRegionalFormats &)> m_use;
    CRegionalFormats m_regionalFormats;
    CRegionalFormats m_saved;
    int m_oldKeysTakenOver = 0;
    QHash<int, Parts> m_parts;
    QComboBox *m_dateOrder = nullptr;
    QLineEdit *m_dateSeparator = nullptr;
    QLineEdit *m_dateFormat = nullptr;
    QLineEdit *m_longDateFormat = nullptr;
    QWidget *m_legend = nullptr;
    QList<QLabel *> m_legendNames;  // ddd, dddd, mmm, mmmm: in the language of the program
    QLabel *m_shortDateHeading = nullptr;
    QLabel *m_longDateHeading = nullptr;
    QLabel *m_longDateLabel = nullptr;
    QButtonGroup *m_clock = nullptr;
    QLineEdit *m_thousands = nullptr;
    QLineEdit *m_decimal = nullptr;
    QLineEdit *m_currency = nullptr;
    QButtonGroup *m_currencyPosition = nullptr;
    QCheckBox *m_currencySpace = nullptr;
    QButtonGroup *m_firstDay = nullptr;
    QButtonGroup *m_measurement = nullptr;
    QButtonGroup *m_temperature = nullptr;
    QList<QLabel *> m_dateLabels;
    QList<QLabel *> m_numberLabels;
};
