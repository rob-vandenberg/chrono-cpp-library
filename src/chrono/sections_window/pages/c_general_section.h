// SPDX-License-Identifier: AGPL-3.0-only
//
// CGeneralSection, the General section of the Preferences window of every Chrono program.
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

#include "chrono/sections_window/c_settings_section.h"
#include "chrono/updates/c_update_check.h"

#include <QList>
#include <QString>

class QButtonGroup;
class QComboBox;
class QLabel;
class QPushButton;
class QSlider;
class CScaleSlider;
class CUpdater;

// --- Version ------------------------------------------------------------
// c_general_section.h 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.0.85: The window is called Preferences (D-079)
// v4.0.54: askFactoryReset over a window of the program (D-047)
// v1.1.0: Check for updates: how often, Check Now and its answer, when the program has an updater
// v1.0.0: Moved into the Chrono C++ library
// v0.2.122: The slider of User-interface scaling is a CScaleSlider
// v0.2.97: A program can have its own window for Export First...
// v0.1.66: Import and Export; Export First before the factory reset
// v0.0.37: stepScale
// v0.0.32: Each program hands in the text of its factory reset warning
// v0.0.29: Initial release

// What a program hands to its General section: its languages, theme and UI scaling, each shown in the whole program
// the moment it is set, and its factory reset.
class CGeneralProgram
{
public:
    struct Language {
        QString code;
        QString name;  // in the language itself, never translated
    };
    // The numbers are kept in settings: a new one comes last.
    enum class Theme { Light, Dark, System, HighContrastLight, HighContrastDark, Custom };
    // Whether the program can import the colours of its interface (chrono::setCustomColours), and whether it has them now. Without that the
    // section has no Custom; without colours it is gray.
    enum class CustomTheme { NotOffered, Empty, There };

    virtual ~CGeneralProgram() = default;

    // The languages the program carries.
    virtual QList<Language> languages() const = 0;
    virtual QString language() const = 0;
    virtual QString defaultLanguage() const = 0;
    virtual void setLanguage(const QString &code) = 0;
    virtual Theme theme() const = 0;
    virtual void setTheme(Theme theme) = 0;
    virtual CustomTheme customTheme() const { return CustomTheme::NotOffered; }
    // Whether the colours of Custom are others than those that were saved, by an import; save() keeps them, and putBackCustomTheme() brings the
    // former ones back, before the section sets the former theme.
    virtual bool isCustomThemeNew() const { return false; }
    virtual void putBackCustomTheme() {}
    // A whole percentage.
    virtual int scale() const = 0;
    virtual void setScale(int percent) = 0;
    // Keeps the language, the theme and the scaling in use for the next start.
    virtual void save() = 0;
    // What the factory reset deletes and what it keeps, in the language in use: the text of its warning.
    virtual QString factoryResetText() const = 0;
    // The same three values in other settings than those of the program, for Export and Import.
    struct Values {
        QString language;
        Theme theme;
        int scale;
        CUpdateCheck::HowOften howOften = CUpdateCheck::HowOften::Daily;  // with an updater only
        bool operator==(const Values &) const = default;
    };
    virtual void write(QSettings &) const {}
    virtual Values read(const QSettings &) const;
    // Lets the user export before a reset, with a window of the program's own; false when it has none, and the Preferences window exports.
    virtual bool exportFirst(QWidget *) { return false; }
    // The user chose Reset: deletes the settings and starts the program again.
    virtual void factoryReset() = 0;
    // The program's update (CUpdater): with one, the section shows Check for updates before Factory reset.
    virtual CUpdater *updater() const { return nullptr; }
};

// The General section (cpp-application-requirements.md, section 7): Language, Theme, UI scaling, Check for updates when the
// program has an updater and, always last, Factory reset. A program with General settings of its own derives from it, puts them in with insertGroup, and adds them to
// hasChanges, save, revert and restoreDefaults.
class CGeneralSection : public CSettingsSection
{
    Q_OBJECT

public:
    explicit CGeneralSection(CGeneralProgram &program, QWidget *parent = nullptr);

    QString title() const override;
    bool hasChanges() const override;
    void save() override;
    void revert() override;
    void restoreDefaults() override;
    void write(QSettings &settings) const override { m_program.write(settings); }
    void load(const QSettings &settings) override { use(m_program.read(settings)); }

    QComboBox *languageList() const;
    QButtonGroup *themeButtons() const;  // the numbers are CGeneralProgram::Theme
    QSlider *scaleSlider() const;        // in steps of 5%: 10 is 50%, 40 is 200%
    QLabel *scaleText() const;
    QPushButton *factoryResetButton() const;
    // Check for updates; null without an updater.
    QComboBox *howOftenList() const { return m_howOften; }  // the data are CUpdateCheck::HowOften
    QPushButton *checkNowButton() const { return m_checkNow; }
    QLabel *updateAnswer() const { return m_updateAnswer; }

    // The warning of Factory reset, over `owner`, and the reset: what the button does, for a program that offers it elsewhere too.
    void askFactoryReset(QWidget *owner);

    // The program changed its theme or the colours of Custom itself, by an import: shows it, as a change to save or put back.
    void showTheme();

    // For a program with keys for the UI scaling: what the slider does, one step down (-1) or up (1), or back to 100% (0).
    void stepScale(int direction);

protected:
    void changeEvent(QEvent *event) override;

private:
    using Values = CGeneralProgram::Values;

    Values inUse() const;
    void use(const Values &values);
    void showValues();
    void showTexts();
    void addTheUpdates();
    void fitTheUpdates();
    void showTheUpdateAnswer();

    CGeneralProgram &m_program;
    Values m_saved;
    QComboBox *m_language;
    QButtonGroup *m_theme;
    CScaleSlider *m_scaleRow;
    QSlider *m_scale;
    QLabel *m_percentage;
    QPushButton *m_reset;
    QComboBox *m_howOften = nullptr;
    QPushButton *m_checkNow = nullptr;
    QLabel *m_updateAnswer = nullptr;
    bool m_scaling = false;  // this section is setting the scale
};
