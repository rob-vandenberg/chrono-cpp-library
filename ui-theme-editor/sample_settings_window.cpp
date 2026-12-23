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


#include "sample_settings_window.h"

#include "colour_names.h"
#include "element_roles.h"
#include "more_button.h"
#include "sample_preview_panel.h"
#include "sample_program_pages.h"
#include "sample_menus.h"
#include "sample_tree.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"
#include "chrono/preview_panel/c_preview_panel.h"
#include "chrono/sections_window/c_scale_slider.h"
#include "chrono/sections_window/c_search_field.h"
#include "chrono/sections_window/c_settings_buttons.h"
#include "chrono/sections_window/c_settings_section.h"

#include <QBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPainter>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QStyleOptionButton>
#include <QToolButton>

// --- Version ------------------------------------------------------------
// sample_settings_window.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v7.0.83: Files with clear names and places (D-076)
// v5.0.73: A divider, and the pages General, Regional formats and Keyboard shortcuts (D-069)
// v4.0.67: The five message colours as buttons with their names; the window keeps its width (D-059)
// v4.0.63: The icon of New follows the background it stands on (D-055)
// v4.0.61: The items that do nothing leave their menu open (D-053)
// v3.1.49: Both colours of a pressed button (D-042)
// v3.1.36: The names of the shortcut key and the colour button, for the Clicked item view
// v3.1.25: The 3-dot menu button in the upper right corner, with the library icon
// v3.1.15: The preview panel follows its page: arriving widens the window, leaving narrows it
// v3.1.14: The library's preview panel; click to find
// v3.1.13: Initial release: the sample Settings window of the UI Theme Editor

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::coloursOf;
using chrono::scaledSize;
using chrono::toolbarIconFor;

namespace {

// A page of the sample window: it shows, it saves nothing.
class SamplePage : public CSettingsSection
{
public:
    explicit SamplePage(const QString& title)
        : m_title(title)
    {
    }

    QString title() const override { return m_title; }
    void restoreDefaults() override {}
    bool hasChanges() const override { return false; }
    void save() override {}
    void revert() override {}

private:
    QString m_title;
};

// A keyboard shortcut button, its key in the key dialog's orange or red, or in the button text colour.
class KeyButton : public QPushButton
{
public:
    KeyButton(const QString& key, std::optional<ColourRole> role, QWidget* parent)
        : QPushButton(key, parent)
        , m_role(role)
    {
        QList<ColourRole> roles{ColourRole::ButtonTop,           ColourRole::ButtonBottom, ColourRole::ButtonPressed,
                                ColourRole::ButtonPressedBottom, ColourRole::ButtonBorder, ColourRole::ButtonText,
                                ColourRole::FocusRing};
        if (role.has_value())
            roles.append(*role);
        giveColourRoles(this, roles, QStringLiteral("Shortcut key"));
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QStyleOptionButton option;
        initStyleOption(&option);
        if (m_role)
            option.palette.setColor(QPalette::ButtonText, coloursOf(this).colour(*m_role));
        QPainter painter(this);
        style()->drawControl(QStyle::CE_PushButton, &option, &painter, this);
    }

private:
    std::optional<ColourRole> m_role;
};

// A colour button: a base colour inside, as it is now, outlined like a field.
class ColourButton : public QPushButton
{
public:
    ColourButton(BaseColour colour, QWidget* parent)
        : QPushButton(parent)
        , m_colour(colour)
    {
        giveColourRoles(this, {ColourRole::ButtonTop, ColourRole::ButtonBottom, ColourRole::ButtonPressed, ColourRole::ButtonPressedBottom,
                               ColourRole::ButtonBorder, ColourRole::FocusRing, ColourRole::FieldBorder},
                        QStringLiteral("Colour button"));
        giveBaseColour(this, colour);
        setFixedWidth(scaledSize(60));
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        QPushButton::paintEvent(event);
        QPainter painter(this);
        const QRectF swatch = QRectF(rect()).adjusted(scaledSize(8), scaledSize(6), -scaledSize(8), -scaledSize(6));
        painter.fillRect(swatch, coloursOf(this).base(m_colour));
        painter.setPen(QPen(coloursOf(this).colour(ColourRole::FieldBorder), 1));
        painter.drawRect(swatch.adjusted(0.5, 0.5, -0.5, -0.5));
    }

private:
    BaseColour m_colour;
};

QHBoxLayout* rowIn(QVBoxLayout* group)
{
    auto* row = new QHBoxLayout;
    group->addLayout(row);
    return row;
}

SamplePage* buttonsAndFields()
{
    auto* page = new SamplePage(QStringLiteral("Buttons and fields"));
    QHBoxLayout* buttons = rowIn(page->addGroup(QStringLiteral("Buttons")));
    auto* add = new QPushButton(QStringLiteral("New"), page);
    add->setIcon(toolbarIconFor(add, ColourRole::ButtonTop, QStringLiteral("folder-new"), ColourRole::ButtonPressed));
    auto* kinds = new QMenu(add);
    doesNothing(kinds->addAction(QStringLiteral("Profile")));
    doesNothing(kinds->addAction(QStringLiteral("Service")));
    add->setMenu(kinds);
    buttons->addWidget(add);
    auto* off = new QPushButton(QStringLiteral("Disabled button"), page);
    off->setEnabled(false);
    buttons->addWidget(off);
    buttons->addStretch();
    QVBoxLayout* fields = page->addGroup(QStringLiteral("Fields"));
    auto* name = new QLineEdit(page);
    name->setPlaceholderText(QStringLiteral("Name of the profile"));
    fields->addWidget(name);
    auto* fixed = new QLineEdit(QStringLiteral("A disabled field"), page);
    fixed->setEnabled(false);
    fields->addWidget(fixed);
    QHBoxLayout* numbers = rowIn(fields);
    auto* whole = new QSpinBox(page);
    whole->setRange(1, 65535);
    whole->setValue(443);
    numbers->addWidget(whole);
    auto* part = new QDoubleSpinBox(page);
    part->setValue(1.5);
    part->setSuffix(QStringLiteral(" s"));
    numbers->addWidget(part);
    numbers->addStretch();
    QHBoxLayout* lists = rowIn(fields);
    auto* choice = new QComboBox(page);
    choice->addItems({QStringLiteral("Every 5 minutes"), QStringLiteral("Every hour"), QStringLiteral("Never")});
    lists->addWidget(choice);
    auto* none = new QComboBox(page);
    none->addItem(QStringLiteral("Disabled dropdown"));
    none->setEnabled(false);
    lists->addWidget(none);
    lists->addStretch();
    // The 3D edges of the old style of lines and frames, which some programs still use.
    QVBoxLayout* edges = page->addGroup(QStringLiteral("Lines and frames"));
    auto* line = new QFrame(page);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setLineWidth(1);
    line->setMidLineWidth(1);
    edges->addWidget(line);
    auto* panel = new QLabel(QStringLiteral("A sunken panel"), page);
    panel->setFrameShape(QFrame::WinPanel);
    panel->setFrameShadow(QFrame::Sunken);
    panel->setMargin(scaledSize(4));
    edges->addWidget(panel);
    return page;
}

SamplePage* choices()
{
    auto* page = new SamplePage(QStringLiteral("Sliders and choices"));
    QVBoxLayout* sliders = page->addGroup(QStringLiteral("Sliders"));
    auto* scale = new CScaleSlider(50, 200, 25, [](int value) { return QStringLiteral("%1%").arg(value); }, page);
    scale->slider()->setLargerTick(100);
    scale->slider()->setValue(125);
    sliders->addWidget(scale);
    auto* off = new CScaleSlider(50, 200, 25, [](int value) { return QStringLiteral("%1%").arg(value); }, page);
    off->slider()->setValue(100);
    off->setEnabled(false);
    sliders->addWidget(off);
    QVBoxLayout* radios = page->addGroup(QStringLiteral("Round buttons"));
    const QStringList names{QStringLiteral("Light"), QStringLiteral("Dark"), QStringLiteral("As the desktop (disabled)")};
    for (const QString& text : names) {
        auto* radio = new QRadioButton(text, page);
        radio->setChecked(text == names.at(1));
        radio->setEnabled(text != names.at(2));
        CSettingsSection::addChoice(radios, radio);
    }
    QVBoxLayout* ticks = page->addGroup(QStringLiteral("Tick boxes"));
    const QStringList boxes{QStringLiteral("Check for updates"), QStringLiteral("Show the preview"),
                            QStringLiteral("Disabled tick box")};
    for (const QString& text : boxes) {
        auto* box = new QCheckBox(text, page);
        box->setChecked(text == boxes.at(0) || text == boxes.at(2));
        box->setEnabled(text != boxes.at(2));
        CSettingsSection::addChoice(ticks, box);
    }
    return page;
}

SamplePage* keysAndColours()
{
    auto* page = new SamplePage(QStringLiteral("Keys and colours"));
    QVBoxLayout* keys = page->addGroup(QStringLiteral("Keyboard shortcuts"));
    QHBoxLayout* keyRow = rowIn(keys);
    keyRow->addWidget(new KeyButton(QStringLiteral("Ctrl+O"), std::nullopt, page));
    keyRow->addWidget(new KeyButton(QStringLiteral("Ctrl+K (can be taken)"), ColourRole::KeyFree, page));
    keyRow->addWidget(new KeyButton(QStringLiteral("Ctrl+S (in use)"), ColourRole::KeyTaken, page));
    keyRow->addStretch();
    // The message colours, below each other, each with its name.
    QVBoxLayout* colours = page->addGroup(QStringLiteral("Colours"));
    for (const BaseColour colour : {BaseColour::Information, BaseColour::Question, BaseColour::Success, BaseColour::Warning, BaseColour::Critical}) {
        QHBoxLayout* row = rowIn(colours);
        row->addWidget(new ColourButton(colour, page));
        row->addWidget(new QLabel(baseColourName(colour), page));
        row->addStretch();
    }
    return page;
}

SamplePage* services(QSettings& settings)
{
    auto* page = new SamplePage(QStringLiteral("Services"));
    QVBoxLayout* group = page->addGroup(QStringLiteral("Services to check"));
    CPreviewPanel* preview = withPreview(new SampleTree(true), settings, QStringLiteral("sample-settings-window-preview"));
    // The sample windows stand where the person put them: the panel takes its room from the list (D-059).
    preview->keepWindowWidth();
    preview->followSection();
    group->addWidget(preview->splitter()->parentWidget());
    page->letGroupGrow(0);
    return page;
}

} // namespace

SampleSettingsWindow::SampleSettingsWindow(QSettings* settings, QWidget* parent)
    : CSectionsWindow(settings, QStringLiteral("sample-settings-window"), QSize(900, 600), QSize(640, 420), parent)
{
    setWindowTitle(QStringLiteral("Sample Preferences window - UI Theme Editor"));
    addSection(QStringLiteral("Buttons and fields"), buttonsAndFields());
    addSection(QStringLiteral("Sliders and choices"), choices());
    addSection(QStringLiteral("Keys and colours"), keysAndColours());
    addSection(QStringLiteral("Services"), services(*settings));
    addDivider();
    addSection(QStringLiteral("General"), sampleGeneral());
    addSection(QStringLiteral("Regional formats"), sampleRegionalFormats());
    addSection(QStringLiteral("Keyboard shortcuts"), sampleKeyboardShortcuts());
    enableSearch();
    // In the upper right corner, level with the search field: the 3-dot menu.
    QToolButton* more = makeMoreButton(this);
    abovePage()->addStretch();
    abovePage()->addWidget(more);
    chrono::whenScaled(more, [more] { more->setIconSize(QSize(scaledSize(16), scaledSize(16))); });
    auto* buttons = new CSettingsButtons(this);
    buttons->applyButton()->setEnabled(false);
    rightButtons()->addWidget(buttons);
}
