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


#include "sample_main_window.h"

#include "more_button.h"
#include "sample_preview_panel.h"
#include "sample_about.h"
#include "sample_menus.h"
#include "sample_message.h"
#include "sample_tree.h"

#include "chrono/icon_button/c_icon_button.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_place.h"
#include "chrono/preview_panel/c_preview_panel.h"
#include "chrono/sections_window/c_search_field.h"

#include <QActionGroup>
#include <QComboBox>
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenuBar>
#include <QProgressBar>
#include <QStyleOptionTabWidgetFrame>
#include <QPushButton>
#include <QStatusBar>
#include <QTabBar>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

#include <functional>

// --- Version ------------------------------------------------------------
// sample_main_window.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v7.0.83: Files with clear names and places (D-076)
// v4.0.68: The window keeps its width and place when its preview panel opens or closes (D-060)
// v4.0.64: A Play triangle in place of the star (D-056)
// v4.0.63: The icons follow the background they stand on (D-055)
// v4.0.62: Five Icon buttons right of the tabs (D-054)
// v4.0.61: The items that do nothing leave their menu open (D-053)
// v4.0.55: F1 opens the About window (D-048)
// v3.1.49: Help > About opens the sample About window (D-038)
// v3.1.48: A disabled menu in the menu bar (D-037)
// v3.1.40: The status bar and the history count the devices of the fixed tree (D-029)
// v3.1.38: The sample message boxes do not block (D-027)
// v3.1.30: The message buttons hold the five of the Dialogs menu, in its order
// v3.1.29: Discard... in the Dialogs menu
// v3.1.28: A Dialogs menu with each kind of message box
// v3.1.25: The 3-dot menu button right of the (i)
// v3.1.19: A click on the history list does not select a row
// v3.1.15: The round (i) and View > Show details open the preview panel on both tabs, 12 pixels round the list
// v3.1.14: The library's preview panel; keeps its size and place
// v3.1.13: Initial release: the sample main window of the UI Theme Editor

using chrono::ColourRole;
using chrono::scaledSize;
using chrono::toolbarIconFor;

namespace {

// The menus; View > Show details is given back, to be one switch with the round (i).
QAction* addMenus(QMainWindow* window)
{
    QMenu* file = window->menuBar()->addMenu(QStringLiteral("&File"));
    doesNothing(file->addAction(toolbarIconFor(file, ColourRole::MenuBackground, QStringLiteral("folder")), QStringLiteral("&Open list...")));
    doesNothing(file->addAction(toolbarIconFor(file, ColourRole::MenuBackground, QStringLiteral("file")), QStringLiteral("&Save list")));
    file->addSeparator();
    QMenu* recent = file->addMenu(QStringLiteral("&Recent lists"));
    doesNothing(recent->addAction(QStringLiteral("home.list")));
    doesNothing(recent->addAction(QStringLiteral("office.list")));
    file->addSeparator();
    file->addAction(QStringLiteral("&Quit"))->setEnabled(false);
    QMenu* view = window->menuBar()->addMenu(QStringLiteral("&View"));
    for (const QString& name : {QStringLiteral("&Toolbar"), QStringLiteral("&Status bar")}) {
        QAction* shown = view->addAction(name);
        shown->setCheckable(true);
        shown->setChecked(true);
    }
    QAction* details = view->addAction(QStringLiteral("Show &details"));
    details->setCheckable(true);
    view->addSeparator();
    auto* sizes = new QActionGroup(view);
    for (const QString& name : {QStringLiteral("S&mall icons"), QStringLiteral("&Large icons")}) {
        QAction* size = view->addAction(name);
        size->setCheckable(true);
        sizes->addAction(size);
    }
    sizes->actions().constFirst()->setChecked(true);
    // Each kind of message box, as the program shows it.
    QMenu* dialogs = window->menuBar()->addMenu(QStringLiteral("&Dialogs"));
    QObject::connect(dialogs->addAction(QStringLiteral("&Information...")), &QAction::triggered, window, [window] {
        showSampleMessage(window, SampleMessage::Information);
    });
    QObject::connect(dialogs->addAction(QStringLiteral("&Question...")), &QAction::triggered, window, [window] {
        showSampleMessage(window, SampleMessage::Question);
    });
    QObject::connect(dialogs->addAction(QStringLiteral("&Discard...")), &QAction::triggered, window, [window] {
        showSampleMessage(window, SampleMessage::Discard);
    });
    QObject::connect(dialogs->addAction(QStringLiteral("&Warning...")), &QAction::triggered, window, [window] {
        showSampleMessage(window, SampleMessage::Warning);
    });
    QObject::connect(dialogs->addAction(QStringLiteral("&Critical...")), &QAction::triggered, window, [window] {
        showSampleMessage(window, SampleMessage::Critical);
    });
    QAction* about = window->menuBar()->addMenu(QStringLiteral("&Help"))->addAction(QStringLiteral("&About"));
    about->setShortcut(Qt::Key_F1);
    QObject::connect(about, &QAction::triggered, window, [window] { showSampleAbout(window); });
    QMenu* off = window->menuBar()->addMenu(QStringLiteral("Disa&bled menu"));
    off->addAction(QStringLiteral("&Nothing"));
    off->setEnabled(false);
    return details;
}

// From the tab page's frame line to the list's frame line on every side, in pixels at 100%, as in Chrono IP Scanner.
constexpr int listGap = 12;

QToolBar* toolbar(QMainWindow* window)
{
    QToolBar* bar = window->addToolBar(QStringLiteral("Main"));
    bar->setMovable(false);
    QAction* scan = bar->addAction(QStringLiteral("Scan"));
    scan->setToolTip(QStringLiteral("Scan the address range"));
    QAction* search = bar->addAction(toolbarIconFor(bar, ColourRole::ToolbarBackground, QStringLiteral("search")), QStringLiteral("Find"));
    search->setToolTip(QStringLiteral("Find a device"));
    QAction* live = bar->addAction(toolbarIconFor(bar, ColourRole::ToolbarBackground, QStringLiteral("view-detail"), ColourRole::ButtonPressed), QStringLiteral("Live"));
    live->setCheckable(true);
    live->setChecked(true);
    live->setToolTip(QStringLiteral("Keep checking the devices"));
    bar->addSeparator();
    auto* range = new QLineEdit(bar);
    range->setPlaceholderText(QStringLiteral("Address range"));
    range->setMaximumWidth(scaledSize(180));
    bar->addWidget(range);
    auto* show = new QComboBox(bar);
    show->addItems({QStringLiteral("All devices"), QStringLiteral("Only answering"), QStringLiteral("Only new")});
    bar->addWidget(show);
    auto* off = new QComboBox(bar);
    off->addItem(QStringLiteral("Disabled dropdown"));
    off->setEnabled(false);
    bar->addWidget(off);
    auto* find = new CSearchField(bar);
    find->setMaximumWidth(scaledSize(160));
    bar->addWidget(find);
    return bar;
}

QWidget* messageButtons(QWidget* parent)
{
    auto* row = new QWidget(parent);
    auto* buttons = new QHBoxLayout(row);
    buttons->setContentsMargins(0, 0, 0, 0);
    const auto add = [&](const QString& text, const std::function<void()>& open) {
        auto* button = new QPushButton(text, row);
        QObject::connect(button, &QPushButton::clicked, row, open);
        buttons->addWidget(button);
    };
    add(QStringLiteral("Information..."), [row] {
        showSampleMessage(row->window(), SampleMessage::Information);
    });
    add(QStringLiteral("Question..."), [row] {
        showSampleMessage(row->window(), SampleMessage::Question);
    });
    add(QStringLiteral("Discard..."), [row] {
        showSampleMessage(row->window(), SampleMessage::Discard);
    });
    add(QStringLiteral("Warning..."), [row] {
        showSampleMessage(row->window(), SampleMessage::Warning);
    });
    add(QStringLiteral("Critical..."), [row] {
        showSampleMessage(row->window(), SampleMessage::Critical);
    });
    buttons->addStretch();
    return row;
}

} // namespace

SampleMainWindow::SampleMainWindow(QSettings& settings, QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("Sample main window - UI Theme Editor"));
    m_showDetails = addMenus(this);
    toolbar(this);
    auto* centre = new QWidget(this);
    auto* column = new QVBoxLayout(centre);
    column->addWidget(makeTabs(settings), 1);
    column->addWidget(messageButtons(centre));
    setCentralWidget(centre);
    statusBar()->addWidget(new QLabel(QStringLiteral("%1 devices, %2 answering").arg(SampleTree::devices).arg(SampleTree::answeringDevices)));
    statusBar()->addWidget(new RoleText(QStringLiteral("2 devices stopped answering"), chrono::ColourRole::TextAlarm), 1);
    auto* progress = new QProgressBar(statusBar());
    progress->setRange(0, 100);
    progress->setValue(60);
    progress->setMaximumWidth(scaledSize(160));
    statusBar()->addPermanentWidget(progress);
    statusBar()->setSizeGripEnabled(true);
    // View > Show details and the round (i) are one switch; the panels on both tabs follow the (i).
    m_showDetails->setChecked(m_detailsButton->isChecked());
    connect(m_showDetails, &QAction::toggled, m_detailsButton, &QToolButton::setChecked);
    connect(m_detailsButton, &QToolButton::toggled, m_showDetails, &QAction::setChecked);
    new chrono::WindowPlace(this, settings, QStringLiteral("sample-main-window"), QSize(1000, 680));
}

QWidget* SampleMainWindow::makeTabs(QSettings& settings)
{
    m_tabs = new QTabWidget;
    auto* tree = new SampleTree(false);
    tree->setContextMenuPolicy(Qt::CustomContextMenu);
    auto* menu = new QMenu(tree);
    menu->setObjectName(QStringLiteral("rightClickMenu"));
    doesNothing(menu->addAction(toolbarIconFor(menu, ColourRole::MenuBackground, QStringLiteral("search")), QStringLiteral("&Check again")));
    doesNothing(menu->addAction(QStringLiteral("Copy &address")));
    menu->addSeparator();
    menu->addAction(toolbarIconFor(menu, ColourRole::MenuBackground, QStringLiteral("delete")), QStringLiteral("&Remove"))->setEnabled(false);
    QObject::connect(tree, &QWidget::customContextMenuRequested, menu, [tree, menu](const QPoint& place) {
        menu->popup(tree->viewport()->mapToGlobal(place));
    });
    auto* history = new QListWidget;
    history->addItems({QStringLiteral("Today 10:12, %1 devices").arg(SampleTree::devices), QStringLiteral("Yesterday 18:40, 41 devices")});
    // A click shows the colours of a row, it does not select it.
    history->setSelectionMode(QAbstractItemView::NoSelection);
    // At the far right of the tab bar five Icon buttons; the (i) opens and closes the preview panel on both tabs.
    auto* corner = new QWidget;
    auto* buttons = new QHBoxLayout(corner);
    buttons->setContentsMargins(0, 0, 0, 0);
    // Each kind of Icon button (D-054): a plain symbol, coloured ones, an icon, and a menu, as in the sample Preferences window.
    const auto add = [corner](const QString& name, const QString& toolTip) {
        auto* button = new CIconButton(corner);
        button->setObjectName(name);
        button->setToolTip(toolTip);
        return button;
    };
    CIconButton* play = add(QStringLiteral("play"), QStringLiteral("Play"));
    play->setSymbol(QStringLiteral("\u2023"));
    play->setCheckable(true);
    CIconButton* lock = add(QStringLiteral("lock"), QStringLiteral("Lock"));
    lock->setSymbols(QStringLiteral("\U0001F513"), QStringLiteral("\U0001F512"));
    lock->setCheckable(true);
    CIconButton* print = add(QStringLiteral("print"), QStringLiteral("Print"));
    print->setSymbol(QStringLiteral("\U0001F5A8\uFE0F"));
    m_detailsButton = add(QStringLiteral("details"), QStringLiteral("Details"));
    m_detailsButton->setIcon(toolbarIconFor(m_detailsButton, ColourRole::IconButtonBackground, QStringLiteral("message-information"), ColourRole::IconButtonActiveBackground));
    const QList<QToolButton*> cornerButtons{play, lock, print, m_detailsButton, makeMoreButton(corner)};
    for (QToolButton* button : cornerButtons)
        buttons->addWidget(button);
    chrono::whenScaled(corner, [buttons, cornerButtons] {
        buttons->setSpacing(scaledSize(2));
        for (QToolButton* button : cornerButtons)
            button->setIconSize(QSize(scaledSize(16), scaledSize(16)));
    });
    m_tabs->setCornerWidget(corner, Qt::TopRightCorner);
    const std::pair<QWidget*, QString> pages[] = {{tree, QStringLiteral("Devices")}, {history, QStringLiteral("History")}};
    for (const auto& [list, name] : pages) {
        // The two tabs share one switch and one key, so switching tabs never makes the window jump.
        CPreviewPanel* panel = withPreview(list, settings, QStringLiteral("sample-main-window-preview"), m_detailsButton);
        QWidget* page = panel->splitter()->parentWidget();
        // The sample windows stand where the person put them: the panel takes its room from the list (D-060).
        panel->keepWindowWidth();
        m_panels.append(panel);
        m_pageLayouts.append(qobject_cast<QHBoxLayout*>(page->layout()));
        // Where the tab widget puts its page decides the margins round the list.
        page->installEventFilter(this);
        m_tabs->addTab(page, name);
    }
    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int tab) {
        // The panel at the width last given to it, on either tab.
        if (CPreviewPanel* panel = previewPanel(tab))
            panel->showKeptWidth();
    });
    chrono::whenScaled(m_tabs, [this] { placeLists(); });
    return m_tabs;
}

QTabWidget* SampleMainWindow::tabs() const
{
    return m_tabs;
}

QToolButton* SampleMainWindow::detailsButton() const
{
    return m_detailsButton;
}

QAction* SampleMainWindow::showDetails() const
{
    return m_showDetails;
}

CPreviewPanel* SampleMainWindow::previewPanel(int tab) const
{
    return m_panels.value(tab, nullptr);
}

QRect SampleMainWindow::tabPane() const
{
    // The frame the style draws round the tab pages, asked as the tab widget asks it: with the tab bar and the corner
    // buttons.
    QStyleOptionTabWidgetFrame option;
    option.initFrom(m_tabs);
    option.shape = m_tabs->tabBar()->shape();
    option.lineWidth = m_tabs->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, nullptr, m_tabs);
    option.tabBarSize = m_tabs->tabBar()->sizeHint();
    option.tabBarRect = m_tabs->tabBar()->geometry();
    option.selectedTabRect = m_tabs->tabBar()->tabRect(m_tabs->currentIndex()).translated(option.tabBarRect.topLeft());
    if (QWidget* corner = m_tabs->cornerWidget(Qt::TopRightCorner); corner != nullptr && corner->isVisible())
        option.rightCornerWidgetSize = corner->sizeHint();
    return m_tabs->style()->subElementRect(QStyle::SE_TabWidgetTabPane, &option, m_tabs);
}

void SampleMainWindow::placeLists()
{
    // 12 pixels from the tab page's frame line to the list's, on every side: what the style puts between its frame and
    // the page is taken off. The right margin holds the handle bar.
    QWidget* shown = m_tabs->currentWidget();
    if (shown == nullptr)
        return;
    const QRect pane = tabPane();
    const int line = m_tabs->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, nullptr, m_tabs);
    const QRect page(shown->mapTo(m_tabs, QPoint(0, 0)), shown->size());
    const int gap = scaledSize(listGap);
    const QMargins margins(std::max(gap - (page.left() - pane.left() - line), 0),
                           std::max(gap - (page.top() - pane.top() - line), 0),
                           std::max(gap - (pane.right() - line - page.right()), 0),
                           std::max(gap - (pane.bottom() - line - page.bottom()), 0));
    for (QHBoxLayout* layout : std::as_const(m_pageLayouts)) {
        if (layout->contentsMargins() != margins)
            layout->setContentsMargins(margins);
    }
}

bool SampleMainWindow::eventFilter(QObject* watched, QEvent* event)
{
    if (m_tabs != nullptr && watched == m_tabs->currentWidget()
        && (event->type() == QEvent::Resize || event->type() == QEvent::Move))
        placeLists();
    return QMainWindow::eventFilter(watched, event);
}
