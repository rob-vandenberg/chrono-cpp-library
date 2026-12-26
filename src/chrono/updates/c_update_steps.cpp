// SPDX-License-Identifier: AGPL-3.0-only
//
// CUpdateSteps, the boxes of the update in every Chrono program.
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

#include "chrono/updates/c_update_steps.h"

#include "chrono/about_box/c_about_box.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/sections_window/c_window_look.h"
#include "chrono/updates/c_updater.h"

#include <QApplication>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QEvent>
#include <QKeyEvent>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QStyle>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

#include <functional>
#include <utility>

// --- Version ------------------------------------------------------------
// c_update_steps.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v7.0.86: Cancel has its icon while an update is installed
// v5.1.79: The steps go by our own modal (D-073)
// v5.1.76: CUpdateSteps, a dialog box for each step, in place of the one window CUpdateDialog (D-071)
// v1.1.0: Initial release in the library: the update window of every Chrono program

namespace {

using State = CUpdater::State;

// Of the progress bar and of a problem's lines, in pixels at 100%.
constexpr int partWidth = 420;
constexpr int progressSteps = 1000;
// How often a found update looks again whether it can be shown.
constexpr int lookAgainMilliseconds = 1000;

bool hasBox(State state)
{
    return state == State::Available || state == State::Downloading || state == State::Downloaded || state == State::Installing
           || state == State::Installed;
}

// Only Stop while it downloads, only Cancel while it installs: Esc and the close button do nothing then.
bool isBusy(State state)
{
    return state == State::Downloading || state == State::Installing;
}

QString link(const QString &address, const QString &text)
{
    return QStringLiteral("<a href=\"%1\">%2</a>").arg(address.toHtmlEscaped(), text.toHtmlEscaped());
}

// What stands between the text and the buttons: a link, the progress and what went wrong, each where the step has it.
class StepPart : public QWidget
{
public:
    explicit StepPart(CUpdater &updater)
        : m_updater(updater)
        , m_link(new QLabel)
        , m_problem(new QLabel)
    {
        const State state = updater.state();
        auto *column = new QVBoxLayout(this);
        column->setContentsMargins(0, 0, 0, 0);
        // The address of the release notes is this program's own, and the folder is the one the update was saved in.
        m_link->setObjectName(state == State::Downloaded ? QStringLiteral("the_download_folder") : QStringLiteral("the_release_notes"));
        m_link->setTextFormat(Qt::RichText);
        m_link->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
        connect(m_link, &QLabel::linkActivated, this, [](const QString &address) {
            QDesktopServices::openUrl(address.startsWith(QLatin1String("https://")) ? QUrl(address) : QUrl::fromLocalFile(address));
        });
        column->addWidget(m_link);
        if (state == State::Downloading) {
            m_progress = new QProgressBar;
            m_progress->setRange(0, progressSteps);
            const auto showProgress = [this] { m_progress->setValue(int(m_updater.progress() * progressSteps)); };
            connect(&updater, &CUpdater::progressChanged, m_progress, showProgress);
            showProgress();
            column->addWidget(m_progress);
        }
        // How far an installation is isn't known: the bar is busy.
        if (state == State::Installing) {
            m_progress = new QProgressBar;
            m_progress->setRange(0, 0);
            column->addWidget(m_progress);
        }
        m_problem->setObjectName(QStringLiteral("the_update_problem"));
        m_problem->setTextFormat(Qt::PlainText);
        m_problem->setWordWrap(true);
        column->addWidget(m_problem);
        CWindowLook::whenScaled(this, [this, column] {
            column->setSpacing(CDialogBox::scaled(CDialogBox::betweenParts));
            m_problem->setFixedWidth(CDialogBox::scaled(partWidth));
            if (m_progress != nullptr)
                m_progress->setFixedWidth(CDialogBox::scaled(partWidth));
        });
    }

    void showWords()
    {
        const State state = m_updater.state();
        const QString page = m_updater.releasePage();
        const QString folder = m_updater.downloadFolder();
        QString shown;
        if (state == State::Available && !page.isEmpty())
            shown = link(page, CUpdateSteps::tr("What is new in version %1 (on GitHub)").arg(m_updater.newVersion()));
        else if (state == State::Downloaded && !folder.isEmpty())
            shown = link(folder, CUpdateSteps::tr("Saved in %1").arg(folder));
        m_link->setText(shown);
        m_link->setVisible(!shown.isEmpty());
        m_problem->setText(m_updater.problem());
        m_problem->setVisible(!m_problem->text().isEmpty());
    }

    // Nothing in it: the box has no room for it either.
    bool isEmpty() const { return m_progress == nullptr && m_link->isHidden() && m_problem->isHidden(); }

private:
    CUpdater &m_updater;
    QLabel *m_link;
    QProgressBar *m_progress = nullptr;
    QLabel *m_problem;
};

// The box of one step. It asks CUpdateSteps whether an answer closes it, and says its words again in another language.
class StepBox : public CDialogBox
{
public:
    using Words = QList<std::pair<QPushButton *, std::function<QString()>>>;

    StepBox(CUpdater &updater, Type type, const Buttons &buttons, QWidget *mainWindow)
        : CDialogBox(QString(), QString(), type, buttons, mainWindow)
        , m_updater(updater)
        , m_isBusy(isBusy(updater.state()))
        , m_part(new StepPart(updater))
    {
        setObjectName(QStringLiteral("the_update_box"));
        setTextFormat(Qt::PlainText);
        setPart(m_part);
    }

    void setWords(const std::function<QString()> &title, const Words &buttons)
    {
        m_title = title;
        m_buttons = buttons;
        showWords();
    }
    // The button with the icon Qt gives Close, where the style shows icons, and the words of the program.
    void setCloseButton(QPushButton *button)
    {
        m_close = button;
        giveCloseIcon();
    }
    void setAct(const std::function<bool(const Button &)> &act) { m_act = act; }

    void showWords()
    {
        setWindowTitle(m_title());
        for (const auto &[button, words] : std::as_const(m_buttons))
            button->setText(words());
        m_part->showWords();
        m_part->setVisible(!m_part->isEmpty());
        setText(m_updater.message());
    }

    void done(int result) override
    {
        if (!m_act || m_act(clickedButton()))
            CDialogBox::done(result);
    }

protected:
    void changeEvent(QEvent *event) override
    {
        CDialogBox::changeEvent(event);
        if (event->type() == QEvent::LanguageChange && m_title)
            showWords();
        if (event->type() == QEvent::StyleChange)
            giveCloseIcon();
    }
    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_Escape && m_isBusy) {
            event->accept();
            return;
        }
        CDialogBox::keyPressEvent(event);
    }
    void closeEvent(QCloseEvent *event) override
    {
        if (m_isBusy) {
            event->ignore();
            return;
        }
        CDialogBox::closeEvent(event);
    }

private:
    void giveCloseIcon()
    {
        if (m_close == nullptr)
            return;
        const bool hasIcon = m_close->style()->styleHint(QStyle::SH_DialogButtonBox_ButtonsHaveIcons, nullptr, m_close) != 0;
        m_close->setIcon(hasIcon ? m_close->style()->standardIcon(QStyle::SP_DialogCloseButton, nullptr, m_close) : QIcon());
    }

    CUpdater &m_updater;
    bool m_isBusy;
    StepPart *m_part;
    std::function<QString()> m_title;
    Words m_buttons;
    QPushButton *m_close = nullptr;
    std::function<bool(const Button &)> m_act;
};

// The buttons, known by these names in the code; the words on the screen are translated.
const CDialogBox::Button skipButton(QStringLiteral("skip"));
const CDialogBox::Button updateButton(QStringLiteral("update"));
const CDialogBox::Button stopButton(QStringLiteral("stop"));
const CDialogBox::Button installButton(QStringLiteral("install"));
const CDialogBox::Button cancelButton(CDialogBox::Cancel, QStringLiteral("cancel"));
const CDialogBox::Button restartButton(QStringLiteral("restart"));
const CDialogBox::Button closeButton(QStringLiteral("close"));

} // namespace

CUpdateSteps::CUpdateSteps(CUpdater &updater, QWidget *mainWindow)
    : QObject(mainWindow)
    , m_updater(updater)
    , m_mainWindow(mainWindow)
{
    connect(&m_updater, &CUpdater::stateChanged, this, &CUpdateSteps::follow);
    connect(&m_updater, &CUpdater::canCancelInstallChanged, this, [this] {
        if (m_box != nullptr && m_step == int(State::Installing))
            m_box->pushButton(cancelButton)->setEnabled(m_updater.canCancelInstall());
    });
}

CUpdateSteps::~CUpdateSteps()
{
    delete m_box;
}

void CUpdateSteps::offerWhenFound()
{
    connect(&m_updater, &CUpdater::offered, this, &CUpdateSteps::offer);
}

void CUpdateSteps::serve(CAboutBox *aboutBox)
{
    connect(aboutBox, &CAboutBox::checkForUpdateRequested, &m_updater, &CUpdater::checkNow);
    const auto showTheAnswer = [this, aboutBox] {
        aboutBox->setUpdateAnswer(m_updater.hasCheckAnswer() ? m_updater.message() : QString());
    };
    connect(&m_updater, &CUpdater::stateChanged, aboutBox, showTheAnswer);
    showTheAnswer();
}

void CUpdateSteps::offer(bool byHand)
{
    if (byHand) {
        // Asked for in the About box: it closes, and the update comes forward, in front and modal.
        if (QWidget *main = m_mainWindow != nullptr ? m_mainWindow->window() : nullptr; main != nullptr) {
            for (CAboutBox *aboutBox : main->findChildren<CAboutBox *>()) {
                if (aboutBox->isVisible())
                    aboutBox->close();
            }
        }
        m_waiting = false;
        if (m_box == nullptr)
            m_box = makeBox();
        m_box->open();
        m_box->raise();
        m_box->activateWindow();
        return;
    }
    if (m_box == nullptr) {
        m_waiting = true;
        offerWaiting();
    }
}

void CUpdateSteps::offerWaiting()
{
    if (!m_waiting || (m_updater.state() != State::Available && m_updater.state() != State::Installed)) {
        m_waiting = false;
        return;
    }
    // Only while the main window is on the screen and no other window waits for an answer.
    const QWidget *main = m_mainWindow != nullptr ? m_mainWindow->window() : nullptr;
    if (main == nullptr || !main->isVisible() || main->isMinimized() || CWindowBlocker::current() != nullptr) {
        QTimer::singleShot(lookAgainMilliseconds, this, &CUpdateSteps::offerWaiting);
        return;
    }
    m_waiting = false;
    // **Unasked, it waits without blocking and without taking the keyboard** until one of its buttons is clicked.
    m_box = makeBox();
    m_box->setBlocking(false);
    m_box->setAttribute(Qt::WA_ShowWithoutActivating, true);
    m_box->show();
    m_box->setAttribute(Qt::WA_ShowWithoutActivating, false);
}

void CUpdateSteps::follow()
{
    if (m_box == nullptr)
        return;  // closed or put aside: only an offer brings it back
    const State state = m_updater.state();
    if (int(state) == m_step) {
        static_cast<StepBox *>(m_box.data())->showWords();
        return;
    }
    const QPointer<CDialogBox> before = m_box;
    if (hasBox(state)) {
        // The next step, modal: with the keyboard only when the box before it had it, and never in front of another program.
        const bool hadKeyboard = before->isActiveWindow();
        m_box = makeBox();
        m_box->setAttribute(Qt::WA_ShowWithoutActivating, !hadKeyboard);
        m_box->open();
        m_box->setAttribute(Qt::WA_ShowWithoutActivating, false);
    } else {
        m_box = nullptr;
    }
    before->hide();
    before->deleteLater();
}

CDialogBox *CUpdateSteps::makeBox()
{
    using Type = CDialogBox::Type;
    using Buttons = CDialogBox::Buttons;
    const State state = m_updater.state();
    m_step = int(state);
    const auto boxOf = [this](Type type, const Buttons &buttons, const CDialogBox::Button &first) {
        auto *box = new StepBox(m_updater, type, buttons, m_mainWindow);
        box->setDefaultButton(first);
        if (QPushButton *close = box->pushButton(closeButton); close != nullptr) {
            box->setEscapeButton(closeButton);
            box->setCloseButton(close);
        }
        box->setAct([this](const CDialogBox::Button &clicked) { return act(clicked); });
        return box;
    };
    StepBox *box = nullptr;
    switch (state) {
    case State::Downloading:
        box = boxOf(Type::Information, {stopButton}, stopButton);
        box->setWords([] { return tr("Downloading update"); }, {{box->pushButton(stopButton), [] { return tr("Stop"); }}});
        break;
    case State::Downloaded:
        box = boxOf(Type::Confirmation, {installButton, closeButton}, installButton);
        box->setWords([] { return tr("Update downloaded"); }, {{box->pushButton(installButton), [] { return tr("Install"); }},
                                                               {box->pushButton(closeButton), [] { return tr("Close"); }}});
        break;
    case State::Installing:
        box = boxOf(Type::Information, {cancelButton}, cancelButton);
        box->setWords([] { return tr("Installing update"); }, {{box->pushButton(cancelButton), [] { return tr("Cancel"); }}});
        box->pushButton(cancelButton)->setObjectName(QStringLiteral("cancel_the_install"));
        box->pushButton(cancelButton)->setEnabled(m_updater.canCancelInstall());
        break;
    case State::Installed:
        box = boxOf(Type::Success, {restartButton, closeButton}, restartButton);
        box->setWords([] { return tr("Update complete"); }, {{box->pushButton(restartButton), [] { return tr("Restart"); }},
                                                             {box->pushButton(closeButton), [] { return tr("Later"); }}});
        break;
    default:
        // **Skip This Update alone at the left**; the others at the right.
        box = boxOf(Type::Information, {{skipButton}, {updateButton, closeButton}}, updateButton);
        box->setWords([] { return tr("Update available"); }, {{box->pushButton(skipButton), [] { return tr("Skip This Update"); }},
                                                              {box->pushButton(updateButton), [] { return tr("Update"); }},
                                                              {box->pushButton(closeButton), [] { return tr("Close"); }}});
        break;
    }
    return box;
}

bool CUpdateSteps::act(const CDialogBox::Button &clicked)
{
    const QPointer<CDialogBox> box = m_box;
    if (box == nullptr)
        return true;
    // From here on the box is on its way out: what the updater does now brings no other in its place.
    const auto letGo = [this, box] {
        m_box = nullptr;
        box->deleteLater();
    };
    if (clicked == updateButton || clicked == installButton) {
        // The box of the next step takes its place. Until then, or when it can't go on, this one stays, and is modal from
        // now on when it came unasked.
        if (clicked == updateButton)
            m_updater.download();
        else
            m_updater.install();
        if (box == m_box && !box->isBlocking())
            box->setBlocking(true);
        return false;
    }
    if (clicked == restartButton) {
        m_updater.restart();
        return false;
    }
    if (clicked == skipButton) {
        letGo();
        m_updater.skipThisVersion();
        return true;
    }
    if (clicked == stopButton) {
        // **Stop removes the part and closes the box; a confirmation says so**.
        letGo();
        m_updater.stopDownload();
        box->hide();
        tell(tr("Download stopped"), tr("The download has been stopped.\nThe partially downloaded file has been removed."),
             QStringLiteral("the_download_stopped"));
        return false;
    }
    if (clicked == cancelButton) {
        // **Gone too far to be cancelled**: the box stays, and the button is gray from now on.
        if (!m_updater.cancelInstall())
            return false;
        letGo();
        box->hide();
        tell(tr("Installation cancelled"), tr("The installation has been cancelled.\nThe update has not been installed."),
             QStringLiteral("the_install_cancelled"));
        return false;
    }
    // Close, Later, Esc or the close button: the offer is put aside. After the install only the box closes, and Check for
    // Update brings it back with Restart: the new version runs after a restart, and until then this one goes on.
    letGo();
    if (m_updater.state() != State::Installed)
        m_updater.putAside();
    return true;
}

void CUpdateSteps::tell(const QString &title, const QString &text, const QString &name)
{
    CDialogBox said(title, text, CDialogBox::Type::Information, {CDialogBox::Close}, m_mainWindow);
    said.setObjectName(name);
    said.exec();
}
