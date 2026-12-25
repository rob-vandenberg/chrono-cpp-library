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

#include "hsv_colour.h"
#include "chrono/look/colour_table.h"
#include "chrono/sections_window/pages/c_general_section.h"

#include <QObject>
#include <QSettings>
#include <QSize>
#include <QTranslator>

#include <functional>

// --- Version ------------------------------------------------------------
// editor_general.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.0.85: The window is called Preferences (D-079)
// v7.0.83: Its hooks may be left out one by one
// v4.0.57: No setting for "follows …" any more (D-050)
// v4.0.54: The export before a factory reset, over the window that asks (D-047)
// v4.0.53: The color space, HSV or RGB (D-046)
// v3.1.43: Whether the colour editor shows the code names and the "follows …" texts (D-032)
// v3.1.20: Initial release: the UI Theme Editor's own Language, Theme, UI scaling and Factory reset

class CSettingsWindow;

// The General page of the editor's own Preferences window. Language and UI scaling apply to the editor and its two
// sample windows; the theme only to the editor's own windows, as the samples show the UI theme being edited.
class EditorGeneral : public CGeneralProgram
{
public:
    struct Hooks {
        // Gives the editor's own windows their colours.
        std::function<void(const chrono::ColourTable& colours)> showTheme{};
        // Settles unsaved changes to the UI themes first; false when the user wants to go on as it was.
        std::function<bool()> mayReset{};
        // Ends the program, to start it again without its settings.
        std::function<void()> restart{};
        // Shows or hides, in every section of the colour editor, the code names (D-032).
        std::function<void(bool shown)> showCodeNames{};
        // What the colour editor works with: HSV or RGB (D-046).
        std::function<void(ColourSpace space)> useColourSpace{};
        // Exports the settings before a reset, with its windows over `owner`.
        std::function<void(QWidget* owner)> exportOver{};
    };
    // Puts the kept language, theme and scaling in use.
    EditorGeneral(QSettings& settings, Hooks hooks);

    QList<Language> languages() const override;
    QString language() const override { return m_language; }
    QString defaultLanguage() const override { return QStringLiteral("en_US"); }
    void setLanguage(const QString& code) override;
    Theme theme() const override { return m_theme; }
    void setTheme(Theme theme) override;
    CCustomUiTheme& customTheme() override { return m_custom; }
    int scale() const override { return m_scale; }
    void setScale(int percent) override;
    void save() override;
    // For Export and Import.
    void write(QSettings& settings) const override;
    Values read(const QSettings& settings) const override;
    // The code names and the color space, which only this editor has.
    void readColourEditor(const QSettings& settings);
    QString factoryResetText() const override;
    bool exportFirst(QWidget* owner) override;
    void factoryReset() override;

    // Whether the colour editor's rows show their code names; by default they do (D-032).
    bool showsCodeNames() const { return m_showCodeNames; }
    // In use at once; save() keeps it.
    void setCodeNames(bool shown);
    // HSV or RGB; HSV by default (D-046). In use at once; save() keeps it.
    ColourSpace colourSpace() const { return m_space; }
    void setColourSpace(ColourSpace space);

private:
    // Whether it can be shown: Custom only with colours.
    bool isTheme(int kept) const;
    bool isKnown(const QString& code) const;
    void showTheme() const;

    QSettings& m_settings;
    Hooks m_hooks;
    QObject m_receiver;  // ends the following of the desktop with this object
    QTranslator m_libraryTexts;
    QTranslator m_qtTexts;
    QString m_language = QStringLiteral("en_US");
    bool m_showCodeNames = true;
    ColourSpace m_space = ColourSpace::Hsv;
    Theme m_theme = Theme::System;
    CCustomUiTheme m_custom;
    int m_scale = 100;
};

// The editor's own Preferences window, with the General page.
CSettingsWindow* makeEditorSettings(QSettings* settings, EditorGeneral& general, QWidget* parent = nullptr);
// The Factory reset of its General page, with the same warning, over `owner`.
void askFactoryReset(const CSettingsWindow& editorSettings, QWidget* owner);
