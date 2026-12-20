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
#include <QDir>
#include <QFileDialog>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QToolButton>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// colour_editor_window.cpp 3.1.22

// --- Version history ----------------------------------------------------
// v3.1.22: The four buttons back in the top row, from the section's left edge
// v3.1.21: The colour picker shows every change at once; Cancel puts the old colour back
// v3.1.20: The four buttons above the section; the cogwheel opens the editor's own Settings window
// v3.1.18: Foreground and Background columns, named once; the code names in each caption
// v3.1.17: A text and its background on one row; a preview of each text
// v3.1.16: Every role row is its name and one colour patch; a click chooses its colour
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
// A cogwheel, drawn in the icon colour of the editor's own colours.
class CogwheelButton : public QToolButton
{
public:
    explicit CogwheelButton(QWidget* parent)
        : QToolButton(parent)
    {
        setAutoRaise(true);
        setFixedSize(scaledSize(28), scaledSize(28));
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        QToolButton::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QPointF centre = QRectF(rect()).center();
        const qreal outer = width() * 0.36;
        const qreal tooth = outer * 0.28;
        QPainterPath wheel;
        wheel.addEllipse(centre, outer - tooth, outer - tooth);
        for (int i = 0; i < 8; ++i) {
            QTransform turn;
            turn.translate(centre.x(), centre.y());
            turn.rotate(i * 45.0);
            QPainterPath one;
            one.addRect(QRectF(-tooth * 0.8, -outer, tooth * 1.6, tooth * 1.6));
            wheel = wheel.united(turn.map(one));
        }
        QPainterPath hole;
        hole.addEllipse(centre, outer * 0.32, outer * 0.32);
        painter.fillPath(wheel.subtracted(hole), coloursOf(this).colour(ColourRole::Icon));
    }
};

// "Sample text" in a text colour on the background that text sits on.
class TextPreview : public QWidget
{
public:
    explicit TextPreview(QWidget* parent)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("textPreview"));
        setFixedSize(fontMetrics().horizontalAdvance(sampleText()) + scaledSize(16), scaledSize(24));
    }

    void setColours(const QColor& text, const QColor& background)
    {
        setProperty("textColour", text);
        setProperty("backgroundColour", background);
        update();
    }

    static QString sampleText() { return QStringLiteral("Sample text"); }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), property("backgroundColour").value<QColor>());
        painter.setPen(property("textColour").value<QColor>());
        painter.drawText(rect(), Qt::AlignCenter, sampleText());
    }
};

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
    // Above the list of groups, the choice of UI theme; the buttons start where the section starts.
    auto* themeChoice = new QWidget(this);
    themeChoice->setFixedWidth(scaledSize(190));
    auto* themeRow = new QHBoxLayout(themeChoice);
    themeRow->setContentsMargins(0, 0, 0, 0);
    themeRow->addWidget(new QLabel(QStringLiteral("UI theme:"), themeChoice));
    auto* choices = new QButtonGroup(this);
    choices->addButton(m_darkChoice);
    choices->addButton(m_lightChoice);
    (startDark ? m_darkChoice : m_lightChoice)->setChecked(true);
    themeRow->addWidget(m_darkChoice);
    themeRow->addWidget(m_lightChoice);
    themeRow->addStretch();
    top->addWidget(themeChoice);
    // The file buttons, then those that bring a sample window back.
    QHBoxLayout* buttons = top;
    auto* load = new QPushButton(QStringLiteral("L&oad..."), this);
    auto* save = new QPushButton(QStringLiteral("&Save..."), this);
    buttons->addWidget(load);
    buttons->addWidget(save);
    // Each brings its sample window back: opened again when it was closed, to the front when it is open.
    m_mainWindowButton = new QPushButton(QStringLiteral("&Main window"), this);
    m_settingsWindowButton = new QPushButton(QStringLiteral("Se&ttings window"), this);
    buttons->addWidget(m_mainWindowButton);
    buttons->addWidget(m_settingsWindowButton);
    top->addStretch();
    // In the upper right corner, the cogwheel: the editor's own settings.
    m_editorSettingsButton = new CogwheelButton(this);
    m_editorSettingsButton->setObjectName(QStringLiteral("editorSettings"));
    m_editorSettingsButton->setToolTip(QStringLiteral("Settings"));
    top->addWidget(m_editorSettingsButton);
    connect(m_editorSettingsButton, &QToolButton::clicked, this, [this] { bringBack(m_editorSettings); });
    column->addLayout(top);
    // The row fits at the editor's first width: a button narrows to its text, never below it.
    for (QPushButton* button : {load, save, m_mainWindowButton, m_settingsWindowButton}) {
        button->setSizePolicy(QSizePolicy::Preferred, button->sizePolicy().verticalPolicy());
        button->setMinimumWidth(button->fontMetrics().horizontalAdvance(button->text().remove(QLatin1Char('&')))
                                + scaledSize(16));
    }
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
    auto* hint = new QLabel(QStringLiteral("Click a colour to choose it. Every change shows at once in the sample windows."),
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

void ColourEditorWindow::setEditorSettings(QWidget* window)
{
    m_editorSettings = window;
}

QToolButton* ColourEditorWindow::editorSettingsButton() const
{
    return m_editorSettingsButton;
}

bool ColourEditorWindow::settleUnsavedChanges()
{
    // Changes not saved: saved first, left, or kept as they are (Cancel, or a Save that does not happen).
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
        return false;
    }
    return true;
}

void ColourEditorWindow::closeEvent(QCloseEvent* event)
{
    // Changes not saved: the program stays open on Cancel, or a Save that does not happen.
    if (!settleUnsavedChanges()) {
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

QColor ColourEditorWindow::chooseColour(const QColor& old, const QString& title,
                                        const std::function<void(const QColor&)>& show)
{
    QColorDialog picker(old, this);
    picker.setWindowTitle(title);
    // Every colour the picker shows, shown at once in the editor and the sample windows.
    connect(&picker, &QColorDialog::currentColorChanged, this, [this, &show](const QColor& colour) {
        show(colour);
        changed();
    });
    if (picker.exec() == QDialog::Accepted)
        return picker.selectedColor();
    // Cancel, or the picker closed: the old colour back everywhere.
    show(old);
    changed();
    return {};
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
        // A text and its background on one row, where the first of the two stands.
        QList<ColourRole> rows;
        for (const ColourRole role : roles) {
            ColourRole text = role;
            for (const ColourRole other : roles) {
                if (pairedBackground(other) == role)
                    text = other;
            }
            if (!rows.contains(text))
                rows.append(text);
        }
        // The two patch columns, named once at the top.
        m_rows->addWidget(new QLabel(QStringLiteral("Foreground"), m_page), 0, 1, Qt::AlignHCenter);
        m_rows->addWidget(new QLabel(QStringLiteral("Background"), m_page), 0, 2, Qt::AlignHCenter);
        for (int i = 0; i < rows.size(); ++i)
            addRoleRow(i + 1, rows.at(i));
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
        const auto show = [this, base, swatch, value](const QColor& colour) {
            edited().setBase(base, colour);
            swatch->setColour(colour);
            value->setText(colour.name());
        };
        const QColor chosen = chooseColour(edited().base(base), baseColourName(base), show);
        if (!chosen.isValid())
            return;
        show(chosen);
        changedByHand();
    });
}

void ColourEditorWindow::addRoleRow(int row, ColourRole role)
{
    const std::optional<ColourRole> background = pairedBackground(role);
    // The name, and after it the role's name in the code.
    const QString codes = background ? roleCodeName(role) + QStringLiteral(", ") + roleCodeName(*background)
                                     : roleCodeName(role);
    auto* name = new QLabel(QStringLiteral("%1 (%2)").arg(background ? pairName(role) : roleName(role), codes), m_page);
    m_roleLabels.insert(role, name);
    if (background)
        m_roleLabels.insert(*background, name);
    if (m_found.contains(role) || (background && m_found.contains(*background))) {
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
    // A text, its preview in its own colour on the background it sits on.
    const std::optional<ColourRole> sitsOn = backgroundOfText(role);
    TextPreview* preview = nullptr;
    if (sitsOn) {
        preview = new TextPreview(m_page);
        preview->setColours(edited().colour(role), edited().colour(*sitsOn));
        m_rows->addWidget(preview, row, 3);
    }
    const auto showPreview = [this, preview, role, sitsOn] {
        if (preview != nullptr)
            preview->setColours(edited().colour(role), edited().colour(*sitsOn));
    };
    // One colour patch per colour, each in its column: a click chooses that role's own colour.
    QList<std::pair<ColourRole, bool>> patches;
    if (background)
        patches = {{role, true}, {*background, false}};
    else
        patches = {{role, isForeground(role)}};
    for (const auto& [patched, foreground] : patches) {
        auto* swatch = new Swatch(m_page);
        swatch->setColour(edited().colour(patched));
        swatch->setToolTip(foreground ? QStringLiteral("Foreground colour") : QStringLiteral("Background colour"));
        m_rows->addWidget(swatch, row, foreground ? 1 : 2, Qt::AlignHCenter);
        connect(swatch, &QPushButton::clicked, this, [this, patched, swatch, showPreview] {
            const auto show = [this, patched, swatch, showPreview](const QColor& colour) {
                edited().setColour(patched, colour);
                swatch->setColour(colour);
                showPreview();
            };
            const QColor chosen = chooseColour(edited().colour(patched), roleName(patched), show);
            if (!chosen.isValid())
                return;
            show(chosen);
            changedByHand();
        });
    }
    m_rows->setColumnStretch(4, 1);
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
