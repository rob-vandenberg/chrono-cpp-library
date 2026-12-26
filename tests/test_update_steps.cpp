// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono C++ library: the tests of the update boxes.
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

#include "chrono/dialog/c_window_blocker.h"
#include "chrono/about_box/c_about_box.h"
#include "chrono/look/busy_progress.h"
#include "chrono/look/library_look.h"
#include "chrono/look/scaled_style.h"
#include "chrono/updates/c_update_steps.h"
#include "chrono/updates/c_updater.h"

#include <QApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QScopeGuard>
#include <QSettings>
#include <QMainWindow>
#include <QSignalSpy>
#include <QStyleFactory>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QUrl>
#include <QWindow>

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// test_update_steps.cpp 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v7.1.97: On Windows the program closes for the setup, and Install stays when it doesn't
// v5.1.79: The library's own modal (D-073); the download folder as Windows writes it
// v5.1.76: A dialog box for each step (D-071)
// v1.1.0: Initial release in the library: the tests of the update window

using namespace CUpdateCheck;

namespace {

CUpdater::Program theProgram()
{
    return {QStringLiteral("Chrono Example"), QStringLiteral("rob-vandenberg/chrono-example"), QStringLiteral("1.0.0")};
}

const QString kSomeFingerprint = QStringLiteral("0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef");

// GitHub's list with one release above every version this program will have
// for a long time, carrying both Linux packages.
QByteArray aNewerRelease()
{
    const QString file = QStringLiteral("{\"name\":\"chrono-example-99.0.0-%1\",\"browser_download_url\":"
                                        "\"https://github.com/x/chrono-example-99.0.0-%1\",\"digest\":\"sha256:%2\","
                                        "\"size\":5}");
    return QStringLiteral("[{\"tag_name\":\"99.0.0\",\"html_url\":"
                          "\"https://github.com/rob-vandenberg/chrono-example/releases/tag/99.0.0\",\"assets\":[%1,%2]}]")
        .arg(file.arg(QStringLiteral("amd64.deb"), kSomeFingerprint),
             file.arg(QStringLiteral("x86_64.rpm"), kSomeFingerprint))
        .toUtf8();
}

QPushButton *buttonOf(const CDialogBox *box, const QString &words)
{
    for (QPushButton *button : box->findChildren<QPushButton *>()) {
        if (button->text() == words)
            return button;
    }
    return nullptr;
}

QStringList buttonsOf(const CDialogBox *box)
{
    QList<QPushButton *> buttons = box->findChildren<QPushButton *>();
    std::sort(buttons.begin(), buttons.end(), [box](const QPushButton *a, const QPushButton *b) {
        return a->mapTo(box, QPoint(0, 0)).x() < b->mapTo(box, QPoint(0, 0)).x();
    });
    QStringList words;
    for (const QPushButton *button : buttons)
        words << button->text();
    return words;
}

bool isCentredOn(const QWidget *window, const QRect &over)
{
    const QPoint off = window->geometry().center() - over.center();
    return std::abs(off.x()) <= 1 && std::abs(off.y()) <= 1;
}

// The box asks the desktop to show it without the keyboard. The offscreen screen of the tests gives it to every window all the same.
bool leavesTheKeyboard(const QWidget *box)
{
    return box->windowHandle()->property("_q_showWithoutActivating").toBool();
}

} // namespace

// Stands for Windows, which starts the setup: the screen of the tests can't.
class SetupStarter : public QObject
{
    Q_OBJECT

public:
    QList<QUrl> started;

public slots:
    void start(const QUrl &setup) { started << setup; }
};

class TestUpdateSteps : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        // As every program has it: the style moves a busy progress bar.
        QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
        chrono::useLibraryLook();
    }
    void init();
    void cleanup();

    void eachStepHasItsBox();
    void skipKeepsItFromTheAutomaticCheckAndCloseAndEscPutItAside();
    void escAndTheCloseButtonDoNothingWhileItIsBusy();
    void aProblemShowsInTheBoxOfItsStep();
    void anUnaskedOfferTakesNoKeyboardAndWaits();
    void aFollowingBoxHasTheKeyboardOnlyWhenTheOneBeforeHadIt();
    void aClosedBoxDoesNotComeBackByItself();
    void laterClosesItAndRestartAsksForTheRestart();
    void cancelIsGrayWhileTheInstallCannotBeCancelled();
    void checkForUpdateInTheAboutBox();
#ifdef Q_OS_WIN
    void theProgramClosesForTheSetup();
#endif

private:
    CDialogBox *box() const { return m_steps->box(); }
    void offer(bool byHand) { m_updater->answerForTests(aNewerRelease(), byHand); }

    std::unique_ptr<QTemporaryDir> m_folder;
    std::unique_ptr<QSettings> m_settings;
    std::unique_ptr<QMainWindow> m_main;
    std::unique_ptr<CUpdater> m_updater;
    CUpdateSteps *m_steps = nullptr;
};

void TestUpdateSteps::init()
{
    // A settings file of its own, never the person's.
    m_folder = std::make_unique<QTemporaryDir>();
    m_settings = std::make_unique<QSettings>(m_folder->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    m_main = std::make_unique<QMainWindow>();
    m_main->setGeometry(20, 20, 760, 560);
    m_main->show();
    m_main->activateWindow();
    QTRY_COMPARE(QApplication::activeWindow(), m_main.get());
    m_updater = std::make_unique<CUpdater>(theProgram(), *m_settings);
    m_updater->setInstallKindForTests(InstallKind::Deb);
    m_steps = new CUpdateSteps(*m_updater, m_main.get());
    m_steps->offerWhenFound();
}

void TestUpdateSteps::cleanup()
{
    delete m_steps;
    m_updater.reset();
    m_main.reset();
    m_settings.reset();
    m_folder.reset();
}

void TestUpdateSteps::eachStepHasItsBox()
{
    const auto text = [this](const char *name) { return box()->findChild<QLabel *>(QLatin1String(name)); };
    const auto isDefault = [this](const char *words) {
        const QPushButton *button = buttonOf(box(), QLatin1String(words));
        return button != nullptr && button->isDefault() && box()->focusWidget() == button;
    };
    const auto isPlaced = [this] { return box()->isVisible() && box()->isBlocking() && isCentredOn(box(), m_main->geometry()); };

    offer(true);
    QVERIFY(box() != nullptr && isPlaced());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update available"));
    QCOMPARE(box()->type(), CDialogBox::Type::Information);
    QCOMPARE(buttonsOf(box()), QStringList({QStringLiteral("Skip This Update"), QStringLiteral("Update"), QStringLiteral("Close")}));
    QCOMPARE(box()->text(), QStringLiteral("Version 99.0.0 is available. You have version 1.0.0."));
    QVERIFY(text("the_release_notes")->text().contains(QStringLiteral("What is new in version 99.0.0 (on GitHub)")));
    QVERIFY(text("the_release_notes")->text().contains(QStringLiteral("https://github.com/rob-vandenberg/chrono-example/releases/tag/99.0.0")));
    QVERIFY(text("the_release_notes")->isVisible() && !text("the_update_problem")->isVisible());
    QVERIFY(isDefault("Update"));
    const QPointer<CDialogBox> available = box();

    m_updater->downloadingForTests(0.5);
    QVERIFY(box() != available && isPlaced());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Downloading update"));
    QCOMPARE(box()->type(), CDialogBox::Type::Information);
    QCOMPARE(buttonsOf(box()), QStringList{QStringLiteral("Stop")});
    auto *progress = box()->findChild<QProgressBar *>();
    QVERIFY(progress != nullptr && progress->isVisible());
    QCOMPARE(progress->width(), 420);
    QCOMPARE(progress->value(), 500);
    const QRect place(progress->mapTo(box(), QPoint()), progress->size());
    QVERIFY(isDefault("Stop"));
    // The box before it is gone.
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(available.isNull());

    m_updater->downloadedForTests(m_folder->filePath(QStringLiteral("chrono-example.deb")));
    QVERIFY(isPlaced());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update downloaded"));
    QCOMPARE(box()->type(), CDialogBox::Type::Confirmation);
    QCOMPARE(box()->text(), QStringLiteral("Version 99.0.0 was downloaded and verified."));
    QCOMPARE(buttonsOf(box()), QStringList({QStringLiteral("Install"), QStringLiteral("Close")}));
    QVERIFY(text("the_download_folder")->text().contains(QStringLiteral("Saved in %1").arg(QDir::toNativeSeparators(m_folder->path()))));
    QVERIFY(isDefault("Install"));

    m_updater->installingForTests();
    QVERIFY(isPlaced());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Installing update"));
    QCOMPARE(box()->type(), CDialogBox::Type::Information);
    QCOMPARE(box()->text(), QStringLiteral("Installing version 99.0.0."));
    // A busy bar, where that of the download was.
    progress = box()->findChild<QProgressBar *>();
    QVERIFY(progress != nullptr && progress->isVisible());
    QCOMPARE(QRect(progress->mapTo(box(), QPoint()), progress->size()), place);
    QCOMPARE(progress->maximum(), progress->minimum());
    QTRY_VERIFY(chrono::busyStep(progress) > 1);
    QCOMPARE(buttonsOf(box()), QStringList{QStringLiteral("Cancel")});
    QVERIFY(isDefault("Cancel"));

    m_updater->installAnsweredForTests(true, QString());
    QVERIFY(isPlaced());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update complete"));
    QCOMPARE(box()->type(), CDialogBox::Type::Success);
    QVERIFY(box()->findChild<QProgressBar *>() == nullptr);
    QCOMPARE(buttonsOf(box()), QStringList({QStringLiteral("Restart"), QStringLiteral("Later")}));
    QVERIFY(isDefault("Restart"));
}

void TestUpdateSteps::skipKeepsItFromTheAutomaticCheckAndCloseAndEscPutItAside()
{
    // Skip This Update: the box goes, and the automatic check never offers that version again.
    offer(true);
    QPointer<CDialogBox> first = box();
    buttonOf(box(), QStringLiteral("Skip This Update"))->click();
    QVERIFY(box() == nullptr && !first->isVisible());
    QCOMPARE(m_settings->value(QStringLiteral("update/the_skipped_version")).toString(), QStringLiteral("99.0.0"));
    offer(false);
    QCOMPARE(m_updater->state(), CUpdater::State::Idle);
    QVERIFY(box() == nullptr);
    // A check by hand does; Close, Esc and the close button put it aside until the next one.
    const QList<std::function<void()>> closings{[this] { buttonOf(box(), QStringLiteral("Close"))->click(); },
                                                [this] { QTest::keyClick(box(), Qt::Key_Escape); }, [this] { box()->close(); }};
    for (const auto &closing : closings) {
        offer(true);
        QCOMPARE(m_updater->state(), CUpdater::State::Available);
        first = box();
        closing();
        QVERIFY(box() == nullptr && !first->isVisible());
        QCOMPARE(m_updater->state(), CUpdater::State::Idle);
    }
}

void TestUpdateSteps::escAndTheCloseButtonDoNothingWhileItIsBusy()
{
    offer(true);
    for (const bool installs : {false, true}) {
        if (installs)
            m_updater->installingForTests();
        else
            m_updater->downloadingForTests(0);
        const QPointer<CDialogBox> busy = box();
        QTest::keyClick(busy, Qt::Key_Escape);
        QVERIFY(!busy->close());
        QVERIFY(busy == box() && busy->isVisible());
    }
}

void TestUpdateSteps::aProblemShowsInTheBoxOfItsStep()
{
    const auto problem = [this] { return box()->findChild<QLabel *>(QStringLiteral("the_update_problem")); };
    // The download could not be written: back in "Update available".
    offer(true);
    m_updater->downloadingForTests(0.2);
    m_updater->downloadFailedForTests();
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update available"));
    QVERIFY(problem()->isVisible() && problem()->text().contains(QStringLiteral("The download did not complete")));
    QCOMPARE(problem()->width(), 420);
    QVERIFY(problem()->height() >= problem()->heightForWidth(420));
    QVERIFY(box()->rect().contains(QRect(problem()->mapTo(box(), QPoint(0, 0)), problem()->size())));
    // The installer refused: back in "Update downloaded", and Install can be tried again.
    m_updater->installAnsweredForTests(false, QStringLiteral("Not authorized"));
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update downloaded"));
    QVERIFY(problem()->isVisible() && problem()->text().contains(QStringLiteral("Not authorized")));
    QVERIFY(buttonOf(box(), QStringLiteral("Install"))->isEnabled());
}

void TestUpdateSteps::anUnaskedOfferTakesNoKeyboardAndWaits()
{
    // Not while the main window is minimized; it looks again.
    m_main->showMinimized();
    offer(false);
    QVERIFY(box() == nullptr);
    m_main->showNormal();
    m_main->activateWindow();
    QTRY_VERIFY(box() != nullptr && box()->isVisible());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update available"));
    QVERIFY(!box()->isBlocking());
    QCOMPARE(CWindowBlocker::current(), nullptr);
    QVERIFY(leavesTheKeyboard(box()));
    QVERIFY(isCentredOn(box(), m_main->geometry()));
    // Asked for by hand now, the same box comes forward, modal and with the keyboard.
    const QPointer<CDialogBox> quiet = box();
    m_updater->checkNow();
    QVERIFY(box() == quiet && box()->isBlocking());
    QTRY_VERIFY(box()->isActiveWindow());
}

void TestUpdateSteps::aFollowingBoxHasTheKeyboardOnlyWhenTheOneBeforeHadIt()
{
    offer(false);
    QVERIFY(box() != nullptr && !box()->isBlocking());
    box()->activateWindow();
    QTRY_VERIFY(box()->isActiveWindow());
    m_updater->downloadingForTests(0);
    QVERIFY(box()->isBlocking());
    QVERIFY(!leavesTheKeyboard(box()));
    // The user went on in another window: the next box leaves the keyboard there.
    QWidget other;
    other.show();
    other.activateWindow();
    QTRY_COMPARE(QApplication::activeWindow(), &other);
    m_updater->downloadedForTests(m_folder->filePath(QStringLiteral("chrono-example.deb")));
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update downloaded"));
    QVERIFY(box()->isVisible() && box()->isBlocking());
    QVERIFY(leavesTheKeyboard(box()));
}

void TestUpdateSteps::aClosedBoxDoesNotComeBackByItself()
{
    // Nothing to offer any more: the box goes by itself.
    offer(true);
    m_updater->answerForTests("[]", true);
    QCOMPARE(m_updater->state(), CUpdater::State::Current);
    QVERIFY(box() == nullptr);
    // Stop: the box closes, a message says so, and the offer doesn't come back by itself.
    offer(true);
    m_updater->downloadingForTests(0.3);
    QString said;
    QTimer::singleShot(0, this, [&said, this] {
        auto *message = qobject_cast<CDialogBox *>(CWindowBlocker::current());
        QVERIFY(message != nullptr);
        said = message->objectName() + QLatin1Char(' ') + message->windowTitle();
        QVERIFY(message->type() == CDialogBox::Type::Information && isCentredOn(message, m_main->geometry()));
        message->close();
    });
    buttonOf(box(), QStringLiteral("Stop"))->click();
    QCOMPARE(said, QStringLiteral("the_download_stopped Download stopped"));
    QVERIFY(box() == nullptr);
    m_updater->downloadFailedForTests();
    QVERIFY(box() == nullptr);
    // Asked for by hand it does.
    m_updater->checkNow();
    QVERIFY(box() != nullptr && box()->isVisible());
}

#ifdef Q_OS_WIN
void TestUpdateSteps::theProgramClosesForTheSetup()
{
    SetupStarter windows;
    QDesktopServices::setUrlHandler(QStringLiteral("file"), &windows, "start");
    const auto putBack = qScopeGuard([] { QDesktopServices::unsetUrlHandler(QStringLiteral("file")); });
    const QByteArray content("the setup");
    const QString setup = m_folder->filePath(QStringLiteral("chrono-example-setup.exe"));
    QFile file(setup);
    QVERIFY(file.open(QIODevice::WriteOnly) && file.write(content) == content.size());
    file.close();
    m_updater->setInstallKindForTests(InstallKind::Setup);
    m_updater->answerForTests(aNewerRelease().replace("amd64.deb", "x64-setup.exe")
                                  .replace(kSomeFingerprint.toLatin1(), QCryptographicHash::hash(content, QCryptographicHash::Sha256).toHex()), true);
    m_updater->downloadedForTests(setup);
    // The person keeps the program open: the box of this step is still there, with Install.
    QSignalSpy quit(m_updater.get(), &CUpdater::quitRequested);
    buttonOf(box(), QStringLiteral("Install"))->click();
    QTRY_COMPARE(quit.count(), 1);
    QCOMPARE(windows.started, QList<QUrl>{QUrl::fromLocalFile(setup)});
    QVERIFY(box() != nullptr && box()->isVisible());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update downloaded"));
    // The program closes: every window goes, the box too, and it ends.
    connect(m_updater.get(), &CUpdater::quitRequested, m_main.get(), [this] {
        QVERIFY(CWindowBlocker::close(m_main.get()));
        QApplication::quit();
    });
    QSignalSpy ends(qApp, &QCoreApplication::aboutToQuit);
    buttonOf(box(), QStringLiteral("Install"))->click();
    QTimer::singleShot(8000, qApp, [] { QCoreApplication::exit(1); });
    QCOMPARE(QCoreApplication::exec(), 0);
    QVERIFY(box() == nullptr);
    QVERIFY(!m_main->isVisible());
}
#endif

void TestUpdateSteps::laterClosesItAndRestartAsksForTheRestart()
{
    offer(true);
    m_updater->installAnsweredForTests(true, QString());
    QSignalSpy restart(m_updater.get(), &CUpdater::restartRequested);
    buttonOf(box(), QStringLiteral("Later"))->click();
    QVERIFY(box() == nullptr);
    QCOMPARE(m_updater->state(), CUpdater::State::Installed);
    // A later automatic check brings it back, not modal, once How often allows; then not again.
    m_settings->setValue(QStringLiteral("update/when_the_last_check_was_answered"), QDateTime::currentDateTime().addDays(-2).toString(Qt::ISODate));
    m_updater->checkAutomaticallyForTests();
    QVERIFY(box() != nullptr && box()->isVisible() && !box()->isBlocking());
    QCOMPARE(box()->windowTitle(), QStringLiteral("Update complete"));
    buttonOf(box(), QStringLiteral("Later"))->click();
    m_updater->checkAutomaticallyForTests();
    QVERIFY(box() == nullptr);
    m_updater->checkNow();
    QCOMPARE(restart.count(), 0);
    buttonOf(box(), QStringLiteral("Restart"))->click();
    QCOMPARE(restart.count(), 1);
}

void TestUpdateSteps::cancelIsGrayWhileTheInstallCannotBeCancelled()
{
    const auto cancel = [this] { return box()->findChild<QPushButton *>(QStringLiteral("cancel_the_install")); };
    offer(true);
    m_updater->installingForTests();
    QVERIFY(cancel()->isEnabled());
    m_updater->installerAllowsCancelForTests(false);
    QVERIFY(!cancel()->isEnabled());
    m_updater->installerAllowsCancelForTests(true);
    QVERIFY(cancel()->isEnabled());
    // The installer refuses the click (here there is none to ask): the box stays, and the button is gray from then on.
    cancel()->click();
    QVERIFY(box()->isVisible());
    QVERIFY(!cancel()->isEnabled());
    m_updater->installerAllowsCancelForTests(true);
    QVERIFY(!cancel()->isEnabled());
    // Another install starts afresh.
    m_updater->installAnsweredForTests(false, QString());
    m_updater->installingForTests();
    QVERIFY(cancel()->isEnabled());
}

void TestUpdateSteps::checkForUpdateInTheAboutBox()
{
    CAboutBox about({.displayName = QStringLiteral("Example"), .version = QStringLiteral("1.0.0"), .firstReleaseYear = 2026,
                     .repositoryUrl = QStringLiteral("https://example.org/example"), .icon = {}, .licenseFile = {}}, m_main.get());
    m_steps->serve(&about);
    about.show();
    m_updater->answerForTests("[]", true);
    const QList<QLabel *> labels = about.findChildren<QLabel *>();
    QVERIFY(std::any_of(labels.begin(), labels.end(),
                        [](const QLabel *label) { return label->text() == QStringLiteral("You have the newest version, 1.0.0."); }));
    // An update found by hand closes it, and comes forward.
    offer(true);
    QVERIFY(!about.isVisible());
    QVERIFY(box() != nullptr && box()->isVisible());
}

QTEST_MAIN(TestUpdateSteps)

#include "test_update_steps.moc"
