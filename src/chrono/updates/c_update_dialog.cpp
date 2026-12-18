// SPDX-License-Identifier: AGPL-3.0-only
//
// CUpdateDialog, the update window of every Chrono program.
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


#include "chrono/updates/c_update_dialog.h"

#include "chrono/about_box/c_about_box.h"
#include "chrono/message_box/c_message_box.h"
#include "chrono/sections_window/c_window_look.h"
#include "chrono/updates/c_updater.h"

#include <QApplication>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QEvent>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLayout>
#include <QProgressBar>
#include <QPushButton>
#include <QScreen>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// c_update_dialog.cpp 1.1.0

// --- Version history ----------------------------------------------------
// v1.1.0: Initial release in the library: the update window of every Chrono program

namespace {

// The width of its text, in pixels at 100%, so the box keeps its width from
// step to step.
constexpr int kTextWidth = 420;
constexpr int kProgressSteps = 1000;

QString link(const QString &address, const QString &text)
{
    return QStringLiteral("<a href=\"%1\">%2</a>").arg(address.toHtmlEscaped(), text.toHtmlEscaped());
}

// How often a found update looks again whether it can be shown.
constexpr int lookAgainMilliseconds = 1000;

} // namespace

CUpdateDialog::CUpdateDialog(CUpdater &updater, QWidget *parent)
    : QDialog(parent)
    , m_updater(updater)
    , m_message(new QLabel)
    , m_notes(new QLabel)
    , m_folder(new QLabel)
    , m_progress(new QProgressBar)
    , m_problem(new QLabel)
    , m_buttons(new QDialogButtonBox)
    , m_skip(new QPushButton)
    , m_download(new QPushButton)
    , m_stop(new QPushButton)
    , m_install(new QPushButton)
    , m_restart(new QPushButton)
    , m_cancelInstall(new QPushButton)
    , m_close(nullptr)
{
    setObjectName(QStringLiteral("the_update_box"));
    setWindowFlags(Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
    for (QLabel *label : {m_message, m_problem}) {
        label->setTextFormat(Qt::PlainText);
        label->setWordWrap(true);
    }
    // The address of the release notes is this program's own,
    // and the folder is the one the update was saved in.
    for (QLabel *label : {m_notes, m_folder}) {
        label->setTextFormat(Qt::RichText);
        label->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
        connect(label, &QLabel::linkActivated, this, [](const QString &address) {
            QDesktopServices::openUrl(address.startsWith(QLatin1String("https://")) ? QUrl(address)
                                                                                     : QUrl::fromLocalFile(address));
        });
    }
    m_message->setObjectName(QStringLiteral("the_update_message"));
    m_notes->setObjectName(QStringLiteral("the_release_notes"));
    m_folder->setObjectName(QStringLiteral("the_download_folder"));
    m_problem->setObjectName(QStringLiteral("the_update_problem"));
    m_progress->setRange(0, kProgressSteps);

    // **Skip This Update alone at the left**; the others at the right.
    m_buttons->addButton(m_download, QDialogButtonBox::AcceptRole);
    m_buttons->addButton(m_stop, QDialogButtonBox::ActionRole);
    m_buttons->addButton(m_install, QDialogButtonBox::AcceptRole);
    m_buttons->addButton(m_restart, QDialogButtonBox::AcceptRole);
    m_buttons->addButton(m_cancelInstall, QDialogButtonBox::RejectRole);
    m_close = m_buttons->addButton(QDialogButtonBox::Close);
    showTexts();
    m_cancelInstall->setObjectName(QStringLiteral("cancel_the_install"));
    connect(m_skip, &QPushButton::clicked, this, [this] {
        m_updater.skipThisVersion();
        hide();
    });
    // **The next step is modal**: an offer that came unasked
    // stops waiting quietly the moment one of its buttons is clicked.
    connect(m_download, &QPushButton::clicked, this, [this] {
        becomeModal();
        m_updater.download();
    });
    connect(m_stop, &QPushButton::clicked, this, &CUpdateDialog::stopTheDownload);
    connect(m_install, &QPushButton::clicked, this, [this] {
        becomeModal();
        m_updater.install();
    });
    connect(m_cancelInstall, &QPushButton::clicked, this, &CUpdateDialog::cancelTheInstall);
    connect(m_restart, &QPushButton::clicked, this, [this] { m_updater.restart(); });
    connect(m_close, &QPushButton::clicked, this, &CUpdateDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_message);
    layout->addWidget(m_notes);
    layout->addWidget(m_folder);
    layout->addWidget(m_progress);
    layout->addWidget(m_problem);
    auto *buttonRow = new QHBoxLayout;
    buttonRow->addWidget(m_skip);
    buttonRow->addStretch(1);
    buttonRow->addWidget(m_buttons);
    layout->addLayout(buttonRow);

    connect(&m_updater, &CUpdater::stateChanged, this, &CUpdateDialog::showState);
    connect(&m_updater, &CUpdater::progressChanged, this,
            [this] { m_progress->setValue(int(m_updater.progress() * kProgressSteps)); });
    measureAgain();
    showState();
}

void CUpdateDialog::offerWhenFound()
{
    connect(&m_updater, &CUpdater::offered, this, &CUpdateDialog::offer);
}

void CUpdateDialog::serve(CAboutBox *aboutBox)
{
    connect(aboutBox, &CAboutBox::checkForUpdateRequested, &m_updater, &CUpdater::checkNow);
    const auto showTheAnswer = [this, aboutBox] {
        aboutBox->setUpdateAnswer(m_updater.hasCheckAnswer() ? m_updater.message() : QString());
    };
    connect(&m_updater, &CUpdater::stateChanged, aboutBox, showTheAnswer);
    showTheAnswer();
}

void CUpdateDialog::offer(bool byHand)
{
    if (byHand) {
        // Asked for in the About box: it closes, and the update comes forward, in front and modal.
        if (QWidget *main = parentWidget() != nullptr ? parentWidget()->window() : nullptr; main != nullptr) {
            for (CAboutBox *aboutBox : main->findChildren<CAboutBox *>()) {
                if (aboutBox->isVisible())
                    aboutBox->close();
            }
        }
        m_waiting = false;
        open();
        raise();
        activateWindow();
        return;
    }
    if (!isVisible()) {
        m_waiting = true;
        offerWaiting();
    }
}

void CUpdateDialog::offerWaiting()
{
    if (!m_waiting
        || (m_updater.state() != CUpdater::State::Available && m_updater.state() != CUpdater::State::Installed)) {
        m_waiting = false;
        return;
    }
    // Only while the main window is on the screen and no other window waits for an answer.
    const QWidget *main = parentWidget() != nullptr ? parentWidget()->window() : nullptr;
    if (main == nullptr || !main->isVisible() || main->isMinimized() || QApplication::activeModalWidget() != nullptr) {
        QTimer::singleShot(lookAgainMilliseconds, this, &CUpdateDialog::offerWaiting);
        return;
    }
    m_waiting = false;
    showQuietly();
}

void CUpdateDialog::showTexts()
{
    m_skip->setText(tr("Skip This Update"));
    m_download->setText(tr("Update"));
    m_stop->setText(tr("Stop"));
    m_install->setText(tr("Install"));
    m_restart->setText(tr("Restart"));
    m_cancelInstall->setText(tr("Cancel"));
}

void CUpdateDialog::showQuietly()
{
    // **Unasked, it waits without blocking and without taking the keyboard**
    // until one of its buttons is
    // clicked.
    setWindowModality(Qt::NonModal);
    setAttribute(Qt::WA_ShowWithoutActivating, true);
    show();
    setAttribute(Qt::WA_ShowWithoutActivating, false);
}

void CUpdateDialog::showState()
{
    using State = CUpdater::State;
    const State state = m_updater.state();
    if (state != State::Available && state != State::Downloading && state != State::Downloaded
        && state != State::Installing && state != State::Installed) {
        hide();
        return;
    }
    const QString version = m_updater.newVersion();
    setWindowTitle(state == State::Installed    ? tr("Update complete")
                   : state == State::Installing ? tr("Installing update")
                   : state == State::Downloaded ? tr("Update downloaded")
                                                : tr("Update available"));
    m_message->setText(m_updater.message());
    const QString page = m_updater.releasePage();
    m_notes->setText(page.isEmpty() ? QString() : link(page, tr("What is new in version %1 (on GitHub)").arg(version)));
    m_notes->setVisible(!page.isEmpty() && state == State::Available);
    const QString folder = m_updater.downloadFolder();
    m_folder->setText(link(folder, tr("Saved in %1").arg(folder)));
    // Never while it installs.
    m_folder->setVisible(!folder.isEmpty() && state == State::Downloaded);
    m_progress->setVisible(state == State::Downloading);
    m_problem->setText(m_updater.problem());
    m_problem->setVisible(!m_updater.problem().isEmpty());

    m_skip->setVisible(state == State::Available);
    m_download->setVisible(state == State::Available);
    m_stop->setVisible(state == State::Downloading);
    m_install->setVisible(state == State::Downloaded);
    m_restart->setVisible(state == State::Installed);
    m_cancelInstall->setVisible(state == State::Installing);
    // **Only Stop while it downloads, only Cancel while it installs**; Close
    // on the offer and when downloaded, Later at the end.
    m_close->setVisible(state == State::Available || state == State::Downloaded || state == State::Installed);
    m_close->setText(state == State::Installed ? tr("Later") : tr("Close"));
    QPushButton *first = state == State::Available    ? m_download
                         : state == State::Downloaded ? m_install
                         : state == State::Installed  ? m_restart
                                                      : nullptr;
    for (QPushButton *button : {m_download, m_install, m_restart}) {
        button->setDefault(button == first);
        button->setAutoDefault(button == first);
    }
    if (first != nullptr && isActiveWindow())
        first->setFocus();
    refit();
}

void CUpdateDialog::measureAgain()
{
    // The words keep their width from step to step, as large as the program
    // draws itself.
    for (QLabel *label : {m_message, m_problem})
        label->setFixedWidth(CWindowLook::scaledSize(kTextWidth));
}

void CUpdateDialog::refit()
{
    if (!isVisible())
        return; // it is fitted and placed as it shows
    layout()->activate();
    setFixedSize(sizeHint());
}

void CUpdateDialog::centreOnTheMainWindow()
{
    const QWidget *main = parentWidget() != nullptr ? parentWidget()->window() : nullptr;
    QRect over;
    if (main != nullptr && main->isVisible() && !main->isMinimized()) {
        over = main->frameGeometry();
    } else if (const QScreen *screen = QGuiApplication::primaryScreen()) {
        over = screen->availableGeometry();
    }
    if (!over.isValid())
        return;
    const QSize outer = frameGeometry().size();
    move(over.center() - QPoint(outer.width() / 2, outer.height() / 2));
}

void CUpdateDialog::showEvent(QShowEvent *event)
{
    layout()->activate();
    setFixedSize(sizeHint());
    centreOnTheMainWindow();
    QDialog::showEvent(event);

    // **Its outer size is known only once it is on the screen**, title bar
    // included, so it is put in the middle once more at that size.
    QTimer::singleShot(0, this, [this] {
        if (isVisible())
            centreOnTheMainWindow();
    });
}

void CUpdateDialog::changeEvent(QEvent *event)
{
    QDialog::changeEvent(event);

    // **The program's own size has changed**: the box is as large
    // as what it holds at the new size, once every part of it has its new
    // font.
    if (event->type() == QEvent::FontChange) {
        measureAgain();
        QMetaObject::invokeMethod(this, &CUpdateDialog::refit, Qt::QueuedConnection);
    }

    // **A language has been chosen**: every word is said again in it.
    if (event->type() == QEvent::LanguageChange) {
        showTexts();
        showState();
    }
}

void CUpdateDialog::becomeModal()
{
    if (isModal())
        return;
    hide();
    open();
    activateWindow();
}

void CUpdateDialog::stopTheDownload()
{
    // **Stop removes the part and closes the box; a confirmation says so**.
    m_updater.stopDownload();
    hide();
    CMessageBox said(CMessageBox::Information, tr("Download stopped"),
                     tr("The download has been stopped.\nThe partially downloaded file has been removed."),
                     CMessageBox::Close, parentWidget());
    said.setObjectName(QStringLiteral("the_download_stopped"));
    said.exec();
}

void CUpdateDialog::cancelTheInstall()
{
    // **Gone too far to be cancelled: the click does nothing**.
    if (!m_updater.cancelInstall())
        return;
    hide();
    CMessageBox said(CMessageBox::Information, tr("Installation cancelled"),
                     tr("The installation has been cancelled.\nThe update has not been installed."),
                     CMessageBox::Close, parentWidget());
    said.setObjectName(QStringLiteral("the_install_cancelled"));
    said.exec();
}

void CUpdateDialog::keyPressEvent(QKeyEvent *event)
{
    // **Esc does nothing while it downloads or installs**.
    const CUpdater::State state = m_updater.state();
    if (event->key() == Qt::Key_Escape
        && (state == CUpdater::State::Downloading || state == CUpdater::State::Installing)) {
        event->accept();
        return;
    }
    QDialog::keyPressEvent(event);
}

void CUpdateDialog::closeEvent(QCloseEvent *event)
{
    // **The close button does nothing while it downloads or installs**; at
    // the end it does what Later does.
    const CUpdater::State state = m_updater.state();
    if (state == CUpdater::State::Downloading || state == CUpdater::State::Installing) {
        event->ignore();
        return;
    }
    QDialog::closeEvent(event);
}

void CUpdateDialog::reject()
{
    switch (m_updater.state()) {
    case CUpdater::State::Installing:
    case CUpdater::State::Downloading:
        return; // Stop or Cancel only
    case CUpdater::State::Installed:
        break; // the new version runs after a restart; until then this one goes on
    default:
        m_updater.putAside();
        break;
    }
    QDialog::reject();
}
