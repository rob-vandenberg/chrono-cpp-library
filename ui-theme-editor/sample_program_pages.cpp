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


#include "sample_program_pages.h"

#include "chrono/sections_window/c_settings_file.h"
#include "chrono/sections_window/pages/c_general_section.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"
#include "chrono/sections_window/pages/c_regional_formats_section.h"

#include <QBoxLayout>
#include <QComboBox>
#include <QPushButton>

// --- Version ------------------------------------------------------------
// sample_program_pages.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v5.0.73: Initial release (D-069)

namespace {

// Holds what a page needs; a base of the page, so that it is there before the page and stays longer.
template <typename Data>
struct Holder {
    Data held;
};

class SampleGeneralProgram : public CGeneralProgram
{
public:
    QList<Language> languages() const override
    {
        return {{QStringLiteral("en"), QStringLiteral("English (US)")},
                {QStringLiteral("de"), QStringLiteral("Deutsch")},
                {QStringLiteral("nl"), QStringLiteral("Nederlands")}};
    }
    QString language() const override { return m_language; }
    QString defaultLanguage() const override { return QStringLiteral("en"); }
    void setLanguage(const QString& code) override { m_language = code; }
    Theme theme() const override { return m_theme; }
    void setTheme(Theme theme) override { m_theme = theme; }
    CCustomUiTheme& customTheme() override { return m_custom; }
    int scale() const override { return m_scale; }
    void setScale(int percent) override { m_scale = percent; }
    void save() override {}
    QString factoryResetText() const override { return QStringLiteral("This is a sample: nothing is deleted."); }
    bool exportFirst(QWidget*) override { return true; }
    void factoryReset() override {}

private:
    QString m_language = QStringLiteral("en");
    Theme m_theme = Theme::System;
    CCustomUiTheme m_custom;
    int m_scale = 100;
};

class SampleGeneral : private Holder<SampleGeneralProgram>, public CGeneralSection
{
public:
    SampleGeneral()
        : CGeneralSection(held)
    {
        // As a program with an update has it, before Factory reset; without one that could search.
        auto* row = new QHBoxLayout;
        insertGroup(groupCount() - 1, QStringLiteral("Check for updates"))->addLayout(row);
        auto* howOften = new QComboBox;
        howOften->addItems({QStringLiteral("Daily"), QStringLiteral("Weekly"), QStringLiteral("Monthly"), QStringLiteral("Quarterly"), QStringLiteral("Never")});
        row->addWidget(howOften);
        auto* checkNow = new QPushButton(QStringLiteral("Check Now"));
        checkNow->setAutoDefault(false);
        row->addWidget(checkNow);
        row->addStretch();
    }
};

class SampleRegionalFormats : private Holder<CPassingSettings>, public CRegionalFormatsSection
{
    using Group = CRegionalFormats::Group;

public:
    SampleRegionalFormats()
        : CRegionalFormatsSection({.groups = {Group::Date, Group::Time, Group::Numbers, Group::FirstDay, Group::Measurement, Group::Temperature}, .hasLongDate = true},
                                  held.settings(), [](const CRegionalFormats&) {})
    {
    }
};

class SampleShortcutProgram : public CShortcutProgram
{
public:
    QList<Action> actions() const override
    {
        const QString file = QStringLiteral("File");
        const QString edit = QStringLiteral("Edit");
        const QString view = QStringLiteral("View");
        return {{QStringLiteral("new"), file, QStringLiteral("New")},
                {QStringLiteral("open"), file, QStringLiteral("Open")},
                {QStringLiteral("save"), file, QStringLiteral("Save")},
                {QStringLiteral("print"), file, QStringLiteral("Print")},
                {QStringLiteral("undo"), edit, QStringLiteral("Undo")},
                {QStringLiteral("redo"), edit, QStringLiteral("Redo")},
                {QStringLiteral("find"), edit, QStringLiteral("Find")},
                {QStringLiteral("toolbar"), view, QStringLiteral("Toolbar")},
                {QStringLiteral("full-screen"), view, QStringLiteral("Full screen")}};
    }
    QList<QKeySequence> keys(const QString& id) const override { return m_keys.contains(id) ? m_keys.value(id) : defaultKeys(id); }
    QList<QKeySequence> defaultKeys(const QString& id) const override
    {
        static const Keys keys{{QStringLiteral("new"), {QKeySequence(Qt::CTRL | Qt::Key_N)}},
                               {QStringLiteral("open"), {QKeySequence(Qt::CTRL | Qt::Key_O)}},
                               {QStringLiteral("save"), {QKeySequence(Qt::CTRL | Qt::Key_S)}},
                               {QStringLiteral("print"), {QKeySequence(Qt::CTRL | Qt::Key_P)}},
                               {QStringLiteral("undo"), {QKeySequence(Qt::CTRL | Qt::Key_Z)}},
                               {QStringLiteral("redo"), {QKeySequence(Qt::CTRL | Qt::Key_Y), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Z)}},
                               {QStringLiteral("find"), {QKeySequence(Qt::CTRL | Qt::Key_F)}},
                               {QStringLiteral("full-screen"), {QKeySequence(Qt::Key_F11)}}};
        return keys.value(id);
    }
    void setKeys(const Keys& keys) override
    {
        for (auto each = keys.cbegin(); each != keys.cend(); ++each)
            m_keys.insert(each.key(), each.value());
    }
    void saveKeys() override {}

private:
    Keys m_keys;
};

class SampleKeyboardShortcuts : private Holder<SampleShortcutProgram>, public CKeyboardShortcutsSection
{
public:
    SampleKeyboardShortcuts()
        : CKeyboardShortcutsSection(held)
    {
    }
};

} // namespace

CSettingsSection* sampleGeneral()
{
    return new SampleGeneral;
}

CSettingsSection* sampleRegionalFormats()
{
    return new SampleRegionalFormats;
}

CSettingsSection* sampleKeyboardShortcuts()
{
    return new SampleKeyboardShortcuts;
}
