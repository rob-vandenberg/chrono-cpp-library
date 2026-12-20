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

#include "preview_panel.h"
#include "sample_tree.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_place.h"
#include "chrono/message_box/c_message_box.h"
#include "chrono/sections_window/c_search_field.h"

#include <QActionGroup>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenuBar>
#include <QProgressBar>
#include <QPushButton>
#include <QStatusBar>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

#include <functional>

// --- Version ------------------------------------------------------------
// sample_main_window.cpp 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: The library's preview panel; keeps its size and place
// v3.1.13: Initial release: the sample main window of the UI Theme Editor

using chrono::scaledSize;
using chrono::toolbarIcon;

namespace {

void addMenus(QMainWindow* window)
{
    QMenu* file = window->menuBar()->addMenu(QStringLiteral("&File"));
    file->addAction(toolbarIcon(QStringLiteral("folder")), QStringLiteral("&Open list..."));
    file->addAction(toolbarIcon(QStringLiteral("file")), QStringLiteral("&Save list"));
    file->addSeparator();
    QMenu* recent = file->addMenu(QStringLiteral("&Recent lists"));
    recent->addAction(QStringLiteral("home.list"));
    recent->addAction(QStringLiteral("office.list"));
    file->addSeparator();
    file->addAction(QStringLiteral("&Quit"))->setEnabled(false);
    QMenu* view = window->menuBar()->addMenu(QStringLiteral("&View"));
    for (const QString& name : {QStringLiteral("&Toolbar"), QStringLiteral("&Status bar"), QStringLiteral("&Preview")}) {
        QAction* shown = view->addAction(name);
        shown->setCheckable(true);
        shown->setChecked(true);
    }
    view->addSeparator();
    auto* sizes = new QActionGroup(view);
    for (const QString& name : {QStringLiteral("S&mall icons"), QStringLiteral("&Large icons")}) {
        QAction* size = view->addAction(name);
        size->setCheckable(true);
        sizes->addAction(size);
    }
    sizes->actions().constFirst()->setChecked(true);
    window->menuBar()->addMenu(QStringLiteral("&Help"))->addAction(QStringLiteral("&About"));
}

QToolBar* toolbar(QMainWindow* window)
{
    QToolBar* bar = window->addToolBar(QStringLiteral("Main"));
    bar->setMovable(false);
    QAction* scan = bar->addAction(QStringLiteral("Scan"));
    scan->setToolTip(QStringLiteral("Scan the address range"));
    QAction* search = bar->addAction(toolbarIcon(QStringLiteral("search")), QStringLiteral("Find"));
    search->setToolTip(QStringLiteral("Find a device"));
    QAction* live = bar->addAction(toolbarIcon(QStringLiteral("view-detail")), QStringLiteral("Live"));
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

QWidget* tabs(QWidget* parent, QSettings& settings)
{
    auto* tabs = new QTabWidget(parent);
    auto* tree = new SampleTree(false);
    tree->setContextMenuPolicy(Qt::CustomContextMenu);
    QObject::connect(tree, &QWidget::customContextMenuRequested, tree, [tree](const QPoint& place) {
        QMenu menu(tree);
        menu.addAction(toolbarIcon(QStringLiteral("search")), QStringLiteral("&Check again"));
        menu.addAction(QStringLiteral("Copy &address"));
        menu.addSeparator();
        menu.addAction(toolbarIcon(QStringLiteral("delete")), QStringLiteral("&Remove"))->setEnabled(false);
        menu.exec(tree->viewport()->mapToGlobal(place));
    });
    tabs->addTab(withPreview(tree, settings, QStringLiteral("sample-main-window-preview")), QStringLiteral("Devices"));
    auto* history = new QListWidget;
    history->addItems({QStringLiteral("Today 10:12, 62 devices"), QStringLiteral("Yesterday 18:40, 41 devices")});
    tabs->addTab(history, QStringLiteral("History"));
    auto* corner = new QWidget(tabs);
    auto* buttons = new QHBoxLayout(corner);
    buttons->setContentsMargins(0, 0, 0, 0);
    for (const QString& icon : {QStringLiteral("folder-new"), QStringLiteral("close")}) {
        auto* button = new QToolButton(corner);
        button->setIcon(toolbarIcon(icon));
        button->setAutoRaise(true);
        button->setToolTip(icon == QLatin1String("close") ? QStringLiteral("Close the tab") : QStringLiteral("New tab"));
        buttons->addWidget(button);
    }
    tabs->setCornerWidget(corner);
    return tabs;
}

QWidget* messageButtons(QWidget* parent)
{
    auto* row = new QWidget(parent);
    auto* buttons = new QHBoxLayout(row);
    buttons->setContentsMargins(0, 0, 0, 0);
    const QString title = QStringLiteral("Sample message");
    const auto add = [&](const QString& text, const std::function<void()>& open) {
        auto* button = new QPushButton(text, row);
        QObject::connect(button, &QPushButton::clicked, row, open);
        buttons->addWidget(button);
    };
    add(QStringLiteral("Warning..."), [row, title] {
        CMessageBox::warning(row->window(), title, QStringLiteral("The list has changes that are not saved."));
    });
    add(QStringLiteral("Question..."), [row, title] {
        CMessageBox::question(row->window(), title, QStringLiteral("Remove the device from the list?"));
    });
    add(QStringLiteral("Information..."), [row, title] {
        CMessageBox::information(row->window(), title, QStringLiteral("The scan found 62 devices."));
    });
    add(QStringLiteral("Error..."), [row, title] {
        CMessageBox::critical(row->window(), title, QStringLiteral("The list cannot be saved: the disk is full."));
    });
    buttons->addStretch();
    return row;
}

} // namespace

SampleMainWindow::SampleMainWindow(QSettings& settings, QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("Sample main window - UI Theme Editor"));
    addMenus(this);
    toolbar(this);
    auto* centre = new QWidget(this);
    auto* column = new QVBoxLayout(centre);
    // The right margin holds the preview panel's handle bar.
    chrono::whenScaled(centre, [column] {
        const QMargins margins = column->contentsMargins();
        column->setContentsMargins(margins.left(), margins.top(), scaledSize(12), margins.bottom());
    });
    column->addWidget(tabs(centre, settings), 1);
    column->addWidget(messageButtons(centre));
    setCentralWidget(centre);
    statusBar()->addWidget(new QLabel(QStringLiteral("62 devices, 60 answering")));
    statusBar()->addWidget(new RoleText(QStringLiteral("2 devices stopped answering"), chrono::ColourRole::TextAlarm), 1);
    auto* progress = new QProgressBar(statusBar());
    progress->setRange(0, 100);
    progress->setValue(60);
    progress->setMaximumWidth(scaledSize(160));
    statusBar()->addPermanentWidget(progress);
    statusBar()->setSizeGripEnabled(true);
    new chrono::WindowPlace(this, settings, QStringLiteral("sample-main-window"), QSize(1000, 680));
}
