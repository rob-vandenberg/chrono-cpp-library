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

#include "chrono/sections_window/pages/c_general_section.h"

#include "chrono/dialog/c_dialog_box.h"
#include "chrono/sections_window/c_scale_slider.h"
#include "chrono/sections_window/c_window_look.h"
#include "chrono/updates/c_updater.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QDir>
#include <QEvent>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QResizeEvent>
#include <QSignalBlocker>
#include <QSlider>
#include <QVBoxLayout>

#include <algorithm>
#include <utility>

// --- Version ------------------------------------------------------------
// c_general_section.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v7.0.85: The window is called Preferences (D-079)
// v5.1.75: The question of the factory reset is a CDialogBox (D-070)
// v4.0.54: askFactoryReset over a window of the program (D-047)
// v1.1.0: Check for updates: how often, Check Now and its answer, when the program has an updater
// v1.0.0: Moved into the Chrono C++ library
// v0.2.122: The slider of User-interface scaling is a CScaleSlider, shared with Text area scaling
// v0.2.97: A program can have its own window for Export First...
// v0.1.66: Export First before the factory reset
// v0.1.59: User-interface theme and User-interface scaling
// v0.0.37: stepScale
// v0.0.35: Only the arrow keys move the slider of the UI scaling
// v0.0.34: The percentage is no part of a search
// v0.0.32: Each program hands in the text of its factory reset warning
// v0.0.29: Initial release

namespace {

constexpr int step = 5;  // percent
constexpr int smallestScale = 50;
constexpr int largestScale = 200;
constexpr int standardScale = 100;
constexpr int betweenTicks = 25;
constexpr int languagesShown = 20;
// The list of how often is 30% wider than its longest item needs (section 11.1).
constexpr double updatesWider = 1.3;

QString percentage(int percent)
{
    return QStringLiteral("%1%").arg(percent);
}

// **The answer of Check Now asks for the height it needs at the width it really has.** Qt measures a wrapping text
// at a guessed, narrower width, and its smallest height at its narrowest, one word to a line: the section asked for
// more height than it shows, and the window grew at the answer.
class AnswerAtItsWidth : public QLabel
{
public:
    bool hasHeightForWidth() const override { return false; }
    QSize sizeHint() const override { return atItsWidth(QLabel::sizeHint()); }
    QSize minimumSizeHint() const override { return atItsWidth(QLabel::minimumSizeHint()); }

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        QLabel::resizeEvent(event);
        if (event->size().width() != event->oldSize().width())
            updateGeometry();
    }

private:
    QSize atItsWidth(QSize size) const
    {
        if (!text().isEmpty())
            size.setHeight(QLabel::heightForWidth(width()));
        return size;
    }
};
} // namespace

CGeneralSection::CGeneralSection(CGeneralProgram &program, QWidget *parent)
    : CSettingsSection(parent)
    , m_program(program)
    , m_language(new QComboBox)
    , m_theme(new QButtonGroup(this))
    , m_importTheme(new QPushButton)
    , m_scaleRow(new CScaleSlider(smallestScale / step, largestScale / step, betweenTicks / step, [](int value) { return percentage(value * step); }))
    , m_scale(m_scaleRow->slider())
    , m_percentage(m_scaleRow->valueLabel())
    , m_reset(new QPushButton)
{
    m_language->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_language->setMaxVisibleItems(languagesShown);
    addGroup(QString())->addWidget(m_language, 0, Qt::AlignLeft);

    // Two columns of the same width, with their rows beside each other.
    auto *themes = new QGridLayout;
    themes->setColumnStretch(0, 1);
    themes->setColumnStretch(1, 1);
    addGroup(QString())->addLayout(themes);
    using Theme = CGeneralProgram::Theme;
    int column = 0;
    for (const QList<Theme> &each : {QList<Theme>{Theme::Light, Theme::Dark, Theme::System}, QList<Theme>{Theme::HighContrastLight, Theme::HighContrastDark, Theme::Custom}}) {
        for (int place = 0; place < each.size(); ++place) {
            auto *button = new QRadioButton;
            m_theme->addButton(button, static_cast<int>(each[place]));
            auto *row = new QHBoxLayout;
            themes->addLayout(row, place, column);
            addChoice(row, button);
            if (each[place] == Theme::Custom)
                row->addWidget(m_importTheme);
            row->addStretch();
        }
        ++column;
    }
    m_importTheme->setAutoDefault(false);
    connect(m_importTheme, &QPushButton::clicked, this, &CSettingsSection::importThemeAsked);

    // Nothing is scaled while the slider is dragged: the value changes when it is released.
    m_scale->setTracking(false);
    addGroup(QString())->addWidget(m_scaleRow);
    if (m_program.updater() != nullptr)
        addTheUpdates();
    m_reset->setAutoDefault(false);
    addGroup(QString())->addWidget(m_reset, 0, Qt::AlignLeft);

    connect(m_language, &QComboBox::activated, this, [this](int index) {
        m_program.setLanguage(m_language->itemData(index).toString());
        showValues();
        emit changed();
    });
    connect(m_theme, &QButtonGroup::idClicked, this, [this](int id) {
        m_program.setTheme(static_cast<CGeneralProgram::Theme>(id));
        emit changed();
    });
    connect(m_scale, &QSlider::valueChanged, this, [this](int value) {
        Values values = inUse();
        values.scale = value * step;
        use(values);
        emit changed();
    });
    connect(m_reset, &QPushButton::clicked, this, [this] { askFactoryReset(this); });
    CWindowLook::whenScaled(this, [this] {
        // The program changed the scale itself (its own keys, which keep it at once): nothing to save or put back.
        if (!m_scaling)
            m_saved.scale = m_program.scale();
        showValues();
        emit changed();
    });
    showTexts();
    showValues();
    m_saved = inUse();
}

CGeneralProgram::Values CGeneralProgram::read(const QSettings &) const
{
    const CUpdater *update = updater();
    return {language(), theme(), scale(), update != nullptr ? update->howOften() : CUpdateCheck::HowOften::Daily};
}

void CGeneralSection::addTheUpdates()
{
    // The list of how often, Check Now to its right, and Check Now's answer to the right of that, wrapping when long
    // (section 11.1).
    CUpdater *updater = m_program.updater();
    m_howOften = new QComboBox;
    m_howOften->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    for (const auto how : {CUpdateCheck::HowOften::Daily, CUpdateCheck::HowOften::Weekly, CUpdateCheck::HowOften::Monthly,
                           CUpdateCheck::HowOften::Quarterly, CUpdateCheck::HowOften::Never})
        m_howOften->addItem(QString(), static_cast<int>(how));
    m_howOften->setCurrentIndex(qMax(0, m_howOften->findData(static_cast<int>(updater->howOften()))));
    m_checkNow = new QPushButton;
    m_checkNow->setAutoDefault(false);
    m_updateAnswer = new AnswerAtItsWidth;
    m_updateAnswer->setTextFormat(Qt::PlainText);
    m_updateAnswer->setWordWrap(true);
    auto *row = new QHBoxLayout;
    row->setContentsMargins(0, 0, 0, 0);
    row->addWidget(m_howOften);
    row->addWidget(m_checkNow);
    row->addWidget(m_updateAnswer, 1);
    addGroup(QString())->addLayout(row);
    connect(m_howOften, &QComboBox::activated, this, [this] { emit changed(); });
    connect(m_checkNow, &QPushButton::clicked, updater, &CUpdater::checkNow);
    connect(updater, &CUpdater::stateChanged, this, &CGeneralSection::showTheUpdateAnswer);
    CWindowLook::whenScaled(this, [this] { QMetaObject::invokeMethod(this, &CGeneralSection::fitTheUpdates, Qt::QueuedConnection); });
    // **The answer belongs to one opening of the window**: a new window starts without the answer an earlier one
    // showed. Only a copy that cannot update itself says so at once, which is a fact and no answer.
    if (!updater->canUpdateItself())
        showTheUpdateAnswer();
    else
        m_checkNow->setEnabled(updater->state() != CUpdater::State::Checking);
}

void CGeneralSection::fitTheUpdates()
{
    m_howOften->setMinimumWidth(0);
    m_howOften->setMaximumWidth(QWIDGETSIZE_MAX);
    m_howOften->setFixedWidth(qRound(m_howOften->QComboBox::sizeHint().width() * updatesWider));
}

void CGeneralSection::showTheUpdateAnswer()
{
    const CUpdater *updater = m_program.updater();
    // A copy not installed from a package has no Check Now: it says so where the answer stands.
    if (!updater->canUpdateItself()) {
        m_checkNow->setEnabled(false);
        m_updateAnswer->setText(updater->notInstalledText());
        return;
    }
    m_checkNow->setEnabled(updater->state() != CUpdater::State::Checking);
    // A found update is offered in its own window; the other answers stand here (section 11.1 item 5).
    m_updateAnswer->setText(updater->hasCheckAnswer() ? updater->message() : QString());
}
QString CGeneralSection::title() const
{
    return tr("General");
}

bool CGeneralSection::hasChanges() const
{
    return inUse() != m_saved || m_program.customTheme().isNew();
}

void CGeneralSection::save()
{
    if (m_howOften != nullptr)
        m_program.updater()->setHowOften(inUse().howOften);
    const bool isKept = m_program.customTheme().keep();
    m_program.save();
    const CGeneralProgram::Theme before = m_saved.theme;
    m_saved = inUse();
    if (isKept)
        return;
    m_saved.theme = before;  // it still waits to be saved or put back
    CDialogBox::ask(tr("User-interface theme"),
                    tr("The imported colors can't be saved in the file %1. They are still shown.").arg(QDir::toNativeSeparators(m_program.customTheme().file())),
                    CDialogBox::Type::Critical, CDialogBox::Ok, this);
}

void CGeneralSection::revert()
{
    if (m_program.customTheme().isNew()) {
        m_program.customTheme().putBack();
        // The same choice shows the former colours again.
        m_program.setTheme(m_saved.theme);
    }
    use(m_saved);
}

void CGeneralSection::restoreDefaults()
{
    use({m_program.defaultLanguage(), CGeneralProgram::Theme::System, standardScale, CUpdateCheck::HowOften::Daily});
}

QComboBox *CGeneralSection::languageList() const
{
    return m_language;
}

QButtonGroup *CGeneralSection::themeButtons() const
{
    return m_theme;
}

QSlider *CGeneralSection::scaleSlider() const
{
    return m_scale;
}

QLabel *CGeneralSection::scaleText() const
{
    return m_percentage;
}

QPushButton *CGeneralSection::factoryResetButton() const
{
    return m_reset;
}

void CGeneralSection::showTheme()
{
    showValues();
    emit changed();
}

void CGeneralSection::showImportedTheme(const chrono::ColourTable &colours)
{
    m_program.customTheme().use(colours);
    m_program.setTheme(CGeneralProgram::Theme::Custom);
    showTheme();
}

void CGeneralSection::load(const QSettings &settings)
{
    Values values = m_program.read(settings);
    if (values.theme == CGeneralProgram::Theme::Custom && !m_program.customTheme().isThere())
        values.theme = CGeneralProgram::Theme::System;
    use(values);
}

void CGeneralSection::stepScale(int direction)
{
    Values values = inUse();
    values.scale = direction == 0 ? standardScale : std::clamp(values.scale + direction * step, smallestScale, largestScale);
    if (values == inUse())
        return;
    use(values);
    emit changed();
}

void CGeneralSection::changeEvent(QEvent *event)
{
    CSettingsSection::changeEvent(event);
    if (event->type() == QEvent::LanguageChange)
        showTexts();
}

CGeneralSection::Values CGeneralSection::inUse() const
{
    const auto howOften = m_howOften != nullptr ? static_cast<CUpdateCheck::HowOften>(m_howOften->currentData().toInt())
                                                : CUpdateCheck::HowOften::Daily;
    return {m_program.language(), m_program.theme(), m_program.scale(), howOften};
}

void CGeneralSection::use(const Values &values)
{
    if (values.language != m_program.language())
        m_program.setLanguage(values.language);
    if (values.theme != m_program.theme())
        m_program.setTheme(values.theme);
    if (values.scale != m_program.scale()) {
        m_scaling = true;
        m_program.setScale(values.scale);
        m_scaling = false;
    }
    if (m_howOften != nullptr) {
        const QSignalBlocker quiet(m_howOften);
        m_howOften->setCurrentIndex(qMax(0, m_howOften->findData(static_cast<int>(values.howOften))));
    }
    showValues();
}

void CGeneralSection::showValues()
{
    const QSignalBlocker quietLanguage(m_language);
    const QSignalBlocker quietScale(m_scale);
    // By name, with the language in use at the top.
    QList<CGeneralProgram::Language> languages = m_program.languages();
    const QString current = m_program.language();
    std::sort(languages.begin(), languages.end(), [&current](const auto &a, const auto &b) {
        if ((a.code == current) != (b.code == current))
            return a.code == current;
        return QString::localeAwareCompare(a.name, b.name) < 0;
    });
    m_language->clear();
    for (const CGeneralProgram::Language &language : languages)
        m_language->addItem(language.name, language.code);
    m_language->setCurrentIndex(m_language->findData(current));
    if (QAbstractButton *button = m_theme->button(static_cast<int>(m_program.theme())); button != nullptr)
        button->setChecked(true);
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::Custom))->setEnabled(m_program.customTheme().isThere());
    m_scale->setValue(m_program.scale() / step);
    m_scaleRow->showValue();
}

void CGeneralSection::showTexts()
{
    setGroupHeading(m_language, tr("Language"));
    setGroupHeading(m_theme->button(0), tr("User-interface theme"));
    setGroupHeading(m_scale, tr("User-interface scaling"));
    setGroupHeading(m_reset, tr("Factory reset"));
    if (m_howOften != nullptr) {
        setGroupHeading(m_howOften, tr("Check for updates"));
        const QStringList names{tr("Daily"), tr("Weekly"), tr("Monthly"), tr("Quarterly"), tr("Never")};
        for (int index = 0; index < names.size(); ++index)
            m_howOften->setItemText(index, names.at(index));
        m_checkNow->setText(tr("Check Now"));
        // An answer on the screen is told again in the new language; an opening window starts without one.
        if (!m_updateAnswer->text().isEmpty())
            showTheUpdateAnswer();
        QMetaObject::invokeMethod(this, &CGeneralSection::fitTheUpdates, Qt::QueuedConnection);
    }
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::Light))->setText(tr("Light"));
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::Dark))->setText(tr("Dark"));
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::System))->setText(tr("Follow the system"));
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::HighContrastLight))->setText(tr("High-contrast light"));
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::HighContrastDark))->setText(tr("High-contrast dark"));
    m_theme->button(static_cast<int>(CGeneralProgram::Theme::Custom))->setText(tr("Custom"));
    m_importTheme->setText(tr("Import Theme..."));
    m_reset->setText(tr("Delete All Settings"));
}

void CGeneralSection::askFactoryReset(QWidget *owner)
{
    // An export comes back to the question.
    for (;;) {
        const CDialogBox::Button reset(tr("Reset"));
        const CDialogBox::Button first(tr("Export First..."));
        const CDialogBox::Button clicked = CDialogBox::ask(tr("Factory reset"), m_program.factoryResetText(), CDialogBox::Type::Warning,
                                                           {{reset}, {first, CDialogBox::Cancel}}, owner, CDialogBox::Cancel);
        if (clicked == first) {
            if (!m_program.exportFirst(owner))
                emit exportAsked();
            continue;
        }
        if (clicked == reset)
            m_program.factoryReset();
        return;
    }
}
