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


#include "colour_editor_window.h"

#include "colour_names.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/window_colours.h"
#include "chrono/message_box/c_message_box.h"

#include <QButtonGroup>
#include <QCloseEvent>
#include <QColorDialog>
#include <QComboBox>
#include <QDir>
#include <QFileDialog>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// colour_editor_window.cpp 3.1.15

// --- Version history ----------------------------------------------------
// v3.1.15: Buttons that bring back the sample windows; closing closes the program, asking to save changes first
// v3.1.14: Click to find: showRoles highlights the colours of a clicked sample element
// v3.1.13: Initial release: the colour editor of the UI Theme Editor

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::ColourTable;
using chrono::coloursOf;
using chrono::scaledSize;

namespace {

constexpr int baseGroup = 0;

// The colour a row comes to, outlined like a field.
class Swatch : public QPushButton
{
public:
    explicit Swatch(QWidget* parent)
        : QPushButton(parent)
    {
        setFixedSize(scaledSize(56), scaledSize(24));
    }

    void setColour(const QColor& colour)
    {
        m_colour = colour;
        setToolTip(colour.name());
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        if (isFlat()) {
            QPainter painter(this);
            painter.fillRect(rect(), m_colour);
            painter.setPen(QPen(coloursOf(this).colour(ColourRole::FieldBorder), 1));
            painter.drawRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5));
            return;
        }
        QPushButton::paintEvent(event);
        QPainter painter(this);
        painter.fillRect(rect().adjusted(scaledSize(6), scaledSize(5), -scaledSize(6), -scaledSize(5)), m_colour);
    }

private:
    QColor m_colour;
};

} // namespace

ColourEditorWindow::ColourEditorWindow(bool startDark, QWidget* parent)
    : QWidget(parent)
    , m_dark(ColourTable::dark())
    , m_light(ColourTable::light())
    , m_isDark(startDark)
    , m_darkChoice(new QRadioButton(QStringLiteral("&Dark"), this))
    , m_lightChoice(new QRadioButton(QStringLiteral("&Light"), this))
    , m_groups(new QListWidget(this))
{
    setWindowTitle(QStringLiteral("Colours - UI Theme Editor"));
    auto* column = new QVBoxLayout(this);
    auto* top = new QHBoxLayout;
    top->addWidget(new QLabel(QStringLiteral("UI theme:"), this));
    auto* choices = new QButtonGroup(this);
    choices->addButton(m_darkChoice);
    choices->addButton(m_lightChoice);
    (startDark ? m_darkChoice : m_lightChoice)->setChecked(true);
    top->addWidget(m_darkChoice);
    top->addWidget(m_lightChoice);
    top->addStretch();
    auto* load = new QPushButton(QStringLiteral("L&oad..."), this);
    auto* save = new QPushButton(QStringLiteral("&Save..."), this);
    top->addWidget(load);
    top->addWidget(save);
    // Each brings its sample window back: opened again when it was closed, to the front when it is open.
    m_mainWindowButton = new QPushButton(QStringLiteral("&Main window"), this);
    m_settingsWindowButton = new QPushButton(QStringLiteral("Se&ttings window"), this);
    top->addWidget(m_mainWindowButton);
    top->addWidget(m_settingsWindowButton);
    column->addLayout(top);
    auto* middle = new QHBoxLayout;
    m_groups->addItem(QStringLiteral("Base colours"));
    for (const RoleGroup& group : roleGroups())
        m_groups->addItem(group.name);
    m_groups->setFixedWidth(scaledSize(190));
    middle->addWidget(m_groups);
    auto* scroll = new QScrollArea(this);
    m_scroll = scroll;
    scroll->setWidgetResizable(true);
    m_page = new QWidget(scroll);
    m_rows = new QGridLayout(m_page);
    m_rows->setAlignment(Qt::AlignTop);
    scroll->setWidget(m_page);
    middle->addWidget(scroll, 1);
    column->addLayout(middle, 1);
    auto* hint = new QLabel(QStringLiteral("A role is a base colour, or a shade of one: above 0% lighter (towards white), "
                                           "below 0% darker (towards black). Every change shows at once in the sample windows."),
                            this);
    hint->setWordWrap(true);
    column->addWidget(hint);
    connect(m_groups, &QListWidget::currentRowChanged, this, &ColourEditorWindow::showGroup);
    connect(m_darkChoice, &QRadioButton::toggled, this, [this](bool dark) {
        m_isDark = dark;
        showGroup(m_groups->currentRow());
        changed();
    });
    connect(load, &QPushButton::clicked, this, &ColourEditorWindow::askLoad);
    connect(save, &QPushButton::clicked, this, &ColourEditorWindow::askSave);
    connect(m_mainWindowButton, &QPushButton::clicked, this, [this] { bringBack(m_mainWindow); });
    connect(m_settingsWindowButton, &QPushButton::clicked, this, [this] { bringBack(m_settingsWindow); });
    m_groups->setCurrentRow(baseGroup);
}

const ColourTable& ColourEditorWindow::colours() const
{
    return m_isDark ? m_dark : m_light;
}

ColourTable& ColourEditorWindow::edited()
{
    return m_isDark ? m_dark : m_light;
}

void ColourEditorWindow::setWhenChanged(std::function<void(const ColourTable&)> whenChanged)
{
    m_whenChanged = std::move(whenChanged);
}

void ColourEditorWindow::setSampleWindows(QWidget* mainWindow, QWidget* settingsWindow)
{
    m_mainWindow = mainWindow;
    m_settingsWindow = settingsWindow;
}

QPushButton* ColourEditorWindow::mainWindowButton() const
{
    return m_mainWindowButton;
}

QPushButton* ColourEditorWindow::settingsWindowButton() const
{
    return m_settingsWindowButton;
}

bool ColourEditorWindow::hasUnsavedChanges() const
{
    return m_unsavedDark || m_unsavedLight;
}

void ColourEditorWindow::bringBack(QWidget* window)
{
    if (window == nullptr)
        return;
    if (window->isMinimized())
        window->showNormal();
    window->show();
    window->raise();
    window->activateWindow();
}

void ColourEditorWindow::closeEvent(QCloseEvent* event)
{
    // Changes not saved: saved first, left, or the program stays open (Cancel, or a Save that does not happen).
    for (const bool dark : {true, false}) {
        if (!(dark ? m_unsavedDark : m_unsavedLight))
            continue;
        // The UI theme the question is about is the one shown.
        (dark ? m_darkChoice : m_lightChoice)->setChecked(true);
        CMessageBox question(CMessageBox::Question, QStringLiteral("Colours - UI Theme Editor"),
                             QStringLiteral("Save the changes to the UI theme?"),
                             CMessageBox::Save | CMessageBox::Discard | CMessageBox::Cancel, this);
        question.button(CMessageBox::Discard)->setText(QStringLiteral("Don't save"));
        question.setDefaultButton(CMessageBox::Save);
        question.setEscapeButton(CMessageBox::Cancel);
        const int answer = question.exec();
        if (answer == CMessageBox::Save && askSave())
            continue;
        if (answer == CMessageBox::Discard)
            continue;
        event->ignore();
        return;
    }
    // Closing the editor closes the program: the sample windows close with it, keeping their places.
    for (QWidget* window : {m_mainWindow.data(), m_settingsWindow.data()}) {
        if (window != nullptr)
            window->close();
    }
    event->accept();
}

void ColourEditorWindow::changedByHand()
{
    (m_isDark ? m_unsavedDark : m_unsavedLight) = true;
    changed();
}

void ColourEditorWindow::changed()
{
    if (m_whenChanged)
        m_whenChanged(colours());
}

void ColourEditorWindow::showRoles(const QList<ColourRole>& roles)
{
    m_found = roles;
    // The groups that hold any of them are marked; the one that holds most opens.
    const QList<RoleGroup> groups = roleGroups();
    int best = -1;
    qsizetype bestCount = 0;
    for (int i = 0; i < groups.size(); ++i) {
        qsizetype count = 0;
        for (const ColourRole role : roles)
            count += groups.at(i).roles.contains(role) ? 1 : 0;
        QListWidgetItem* item = m_groups->item(i + 1);
        QFont font = item->font();
        font.setBold(count > 0);
        item->setFont(font);
        if (count > bestCount) {
            best = i;
            bestCount = count;
        }
    }
    if (best < 0)
        return;
    if (m_groups->currentRow() == best + 1)
        showGroup(best + 1);
    else
        m_groups->setCurrentRow(best + 1);
}

const QList<ColourRole>& ColourEditorWindow::shownRoles() const
{
    return m_found;
}

QWidget* ColourEditorWindow::roleLabel(ColourRole role) const
{
    return m_roleLabels.value(role, nullptr);
}

int ColourEditorWindow::openGroup() const
{
    return m_groups->currentRow();
}

void ColourEditorWindow::showGroup(int group)
{
    m_roleLabels.clear();
    while (QLayoutItem* item = m_rows->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    if (group < 0)
        return;
    if (group == baseGroup) {
        for (int i = 0; i < chrono::baseColourCount; ++i)
            addBaseRow(i, static_cast<BaseColour>(i));
    } else {
        const QList<ColourRole> roles = roleGroups().at(group - 1).roles;
        for (int i = 0; i < roles.size(); ++i)
            addRoleRow(i, roles.at(i));
        // Scrolled to the first highlighted row, once the page has its rows.
        for (const ColourRole role : roles) {
            if (m_found.contains(role)) {
                m_rows->activate();
                m_scroll->ensureWidgetVisible(m_roleLabels.value(role));
                break;
            }
        }
    }
}

void ColourEditorWindow::addBaseRow(int row, BaseColour base)
{
    m_rows->addWidget(new QLabel(baseColourName(base), m_page), row, 0);
    auto* swatch = new Swatch(m_page);
    swatch->setColour(edited().base(base));
    swatch->setToolTip(QStringLiteral("Choose the colour"));
    m_rows->addWidget(swatch, row, 1);
    auto* value = new QLabel(edited().base(base).name(), m_page);
    value->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_rows->addWidget(value, row, 2);
    m_rows->setColumnStretch(3, 1);
    connect(swatch, &QPushButton::clicked, this, [this, base, swatch, value] {
        const QColor chosen = QColorDialog::getColor(edited().base(base), this, baseColourName(base));
        if (!chosen.isValid())
            return;
        edited().setBase(base, chosen);
        swatch->setColour(chosen);
        value->setText(chosen.name());
        changedByHand();
    });
}

void ColourEditorWindow::addRoleRow(int row, ColourRole role)
{
    auto* name = new QLabel(roleName(role), m_page);
    m_roleLabels.insert(role, name);
    if (m_found.contains(role)) {
        // Highlighted in the selection colours of the editor's own colours.
        QFont font = name->font();
        font.setBold(true);
        name->setFont(font);
        QPalette look = name->palette();
        look.setColor(QPalette::Window, coloursOf(this).colour(ColourRole::SelectionBackground));
        look.setColor(QPalette::WindowText, coloursOf(this).colour(ColourRole::SelectionText));
        name->setPalette(look);
        name->setAutoFillBackground(true);
    }
    m_rows->addWidget(name, row, 0);
    auto* base = new QComboBox(m_page);
    for (int i = 0; i < chrono::baseColourCount; ++i)
        base->addItem(baseColourName(static_cast<BaseColour>(i)));
    base->setCurrentIndex(static_cast<int>(edited().shade(role).base));
    m_rows->addWidget(base, row, 1);
    auto* lighter = new QSpinBox(m_page);
    lighter->setRange(-99, 99);
    lighter->setSuffix(QStringLiteral("%"));
    lighter->setValue(edited().shade(role).lighter);
    lighter->setToolTip(QStringLiteral("Above 0 lighter, below 0 darker"));
    m_rows->addWidget(lighter, row, 2);
    auto* swatch = new Swatch(m_page);
    swatch->setFlat(true);
    swatch->setColour(edited().colour(role));
    m_rows->addWidget(swatch, row, 3);
    // A colour given alone (in a loaded file) wins over the shade until it is taken away, here or by a new shade.
    auto* alone = new QPushButton(QStringLiteral("Use the shade"), m_page);
    alone->setToolTip(QStringLiteral("This role was given a colour of its own; take it away"));
    ColourTable shadeOnly = edited();
    shadeOnly.setColour(role, QColor());
    alone->setVisible(shadeOnly.colour(role) != edited().colour(role));
    m_rows->addWidget(alone, row, 4);
    m_rows->setColumnStretch(5, 1);
    // A change of the shade is what the person wants to see: a colour the role was given alone goes.
    const auto apply = [this, role, base, lighter, swatch, alone] {
        edited().setColour(role, QColor());
        edited().setShade(role, chrono::Shade{static_cast<BaseColour>(base->currentIndex()), lighter->value()});
        swatch->setColour(edited().colour(role));
        alone->hide();
        changedByHand();
    };
    connect(base, &QComboBox::currentIndexChanged, this, apply);
    connect(lighter, &QSpinBox::valueChanged, this, apply);
    connect(alone, &QPushButton::clicked, this, [this, role, swatch, alone] {
        edited().setColour(role, QColor());
        swatch->setColour(edited().colour(role));
        alone->hide();
        changedByHand();
    });
}

bool ColourEditorWindow::load(const QString& path, QString* problem)
{
    const std::optional<ColourTable> loaded = chrono::loadUiTheme(path, problem);
    if (!loaded)
        return false;
    (loaded->isDark() ? m_dark : m_light) = *loaded;
    // As it is in the file: nothing to save.
    (loaded->isDark() ? m_unsavedDark : m_unsavedLight) = false;
    const bool switches = loaded->isDark() != m_isDark;
    (loaded->isDark() ? m_darkChoice : m_lightChoice)->setChecked(true);
    if (!switches) {
        showGroup(m_groups->currentRow());
        changed();
    }
    return true;
}

bool ColourEditorWindow::save(const QString& path, QString* problem) const
{
    return chrono::saveUiTheme(path, colours(), QStringLiteral("Chrono UI Theme Editor"),
                               QStringLiteral(UI_THEME_EDITOR_VERSION), problem);
}

void ColourEditorWindow::askLoad()
{
    const QString path = QFileDialog::getOpenFileName(this, QStringLiteral("Load a UI theme"), QDir::homePath(),
                                                      QStringLiteral("UI theme files (*.ini);;All files (*)"));
    if (path.isEmpty())
        return;
    QString problem;
    if (!load(path, &problem))
        CMessageBox::warning(this, QStringLiteral("Load a UI theme"), problem);
}

bool ColourEditorWindow::askSave()
{
    const QString first = QDir::home().filePath(m_isDark ? QStringLiteral("my-dark-ui-theme.ini")
                                                         : QStringLiteral("my-light-ui-theme.ini"));
    const QString path = QFileDialog::getSaveFileName(this, QStringLiteral("Save the UI theme"), first,
                                                      QStringLiteral("UI theme files (*.ini);;All files (*)"));
    if (path.isEmpty())
        return false;
    QString problem;
    if (!save(path, &problem)) {
        CMessageBox::warning(this, QStringLiteral("Save the UI theme"), problem);
        return false;
    }
    (m_isDark ? m_unsavedDark : m_unsavedLight) = false;
    return true;
}
