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

#include "chrono/dialog/c_window_blocker.h"
#include "chrono/dialog/c_dialog_box.h"
#include "chrono/look/library_look.h"
#include "chrono/sections_window/c_preferences_window.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"

#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QTimer>
#include <QtTest>

#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// test_keyboard_shortcuts.cpp 6.0.82

// --- Version history ----------------------------------------------------
// v6.0.82: The window Settings is a CPreferencesWindow (D-075)
// v5.1.79: The library's own modal (D-073)
// v5.1.75: The box in which the new key is pressed (D-070)
// v1.1.1: Initial release: the Keyboard shortcuts page of the library, with three commands of a made-up program

namespace {

// Three commands with a key each; Ctrl+Q is reserved for something else of the program.
class Shortcuts : public CShortcutProgram
{
public:
    QList<Action> actions() const override
    {
        return {{.id = QStringLiteral("open"), .group = QStringLiteral("File"), .name = QStringLiteral("Open")},
                {.id = QStringLiteral("save"), .group = QStringLiteral("File"), .name = QStringLiteral("Save")},
                {.id = QStringLiteral("close"), .group = QStringLiteral("File"), .name = QStringLiteral("Close")}};
    }
    QList<QKeySequence> keys(const QString &id) const override { return inUse.contains(id) ? inUse.value(id) : defaultKeys(id); }
    QList<QKeySequence> defaultKeys(const QString &id) const override
    {
        if (id == QLatin1String("open"))
            return {QKeySequence(QStringLiteral("Ctrl+O"))};
        if (id == QLatin1String("save"))
            return {QKeySequence(QStringLiteral("Ctrl+S"))};
        return {QKeySequence(QStringLiteral("Ctrl+W"))};
    }
    void setKeys(const Keys &keys) override
    {
        for (auto key = keys.cbegin(); key != keys.cend(); ++key)
            inUse.insert(key.key(), key.value());
    }
    void saveKeys() override { ++saves; }
    bool isReserved(const QString &, const QKeySequence &key) const override { return key == QKeySequence(QStringLiteral("Ctrl+Q")); }

    Keys inUse;
    int saves = 0;
};

// Clicks the button `text` of the question that opens next.
void answer(const QString &text)
{
    QTimer::singleShot(0, [text] {
        QWidget *question = CWindowBlocker::current();
        QVERIFY(question != nullptr);
        for (QPushButton *button : question->findChildren<QPushButton *>())
            if (button->text() == text) {
                button->click();
                return;
            }
        QFAIL("The question has no such button");
    });
}

} // namespace

class TestKeyboardShortcuts : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanup();
    void everyCommandShowsItsKeys();
    void aNewKeyIsUsedAtOnceAndKeptWithSave();
    void aKeyInUseIsReassignedOnlyWhenAsked();
    void aReservedKeyIsRefused();
    void theKeyBoxTakesEveryKey();
    void theRemoveButtonTakesAKeyAway();
    void revertPutsBackAndRestoreDefaultsGivesTheDefaults();
    void addToPutsThePageInASettingsWindow();

private:
    Shortcuts m_program;
    std::unique_ptr<CKeyboardShortcutsSection> m_page;
};

void TestKeyboardShortcuts::initTestCase()
{
    chrono::useLibraryLook();
}

void TestKeyboardShortcuts::init()
{
    m_program = {};
    m_page = std::make_unique<CKeyboardShortcutsSection>(m_program);
    m_page->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_page.get()));
}

void TestKeyboardShortcuts::cleanup()
{
    m_page.reset();
}

void TestKeyboardShortcuts::everyCommandShowsItsKeys()
{
    QCOMPARE(m_page->shownKeys(QStringLiteral("open")), QStringList{QStringLiteral("Ctrl+O")});
    QCOMPARE(m_page->shownKeys(QStringLiteral("save")), QStringList{QStringLiteral("Ctrl+S")});
    QCOMPARE(m_page->shownKeys(QStringLiteral("close")), QStringList{QStringLiteral("Ctrl+W")});
    QVERIFY(!m_page->hasChanges());
}

void TestKeyboardShortcuts::aNewKeyIsUsedAtOnceAndKeptWithSave()
{
    m_page->assign(QStringLiteral("close"), QKeySequence(QStringLiteral("Ctrl+F4")));
    QVERIFY(m_page->shownKeys(QStringLiteral("close")).contains(QStringLiteral("Ctrl+F4")));
    QVERIFY(m_program.keys(QStringLiteral("close")).contains(QKeySequence(QStringLiteral("Ctrl+F4"))));
    QVERIFY(m_page->hasChanges());
    m_page->save();
    QCOMPARE(m_program.saves, 1);
    QVERIFY(!m_page->hasChanges());
}

void TestKeyboardShortcuts::aKeyInUseIsReassignedOnlyWhenAsked()
{
    answer(QStringLiteral("Cancel"));
    m_page->assign(QStringLiteral("close"), QKeySequence(QStringLiteral("Ctrl+S")));
    QCOMPARE(m_page->shownKeys(QStringLiteral("save")), QStringList{QStringLiteral("Ctrl+S")});
    QVERIFY(!m_page->shownKeys(QStringLiteral("close")).contains(QStringLiteral("Ctrl+S")));

    answer(QStringLiteral("OK"));
    m_page->assign(QStringLiteral("close"), QKeySequence(QStringLiteral("Ctrl+S")));
    QVERIFY(m_page->shownKeys(QStringLiteral("save")).isEmpty());
    QVERIFY(m_page->shownKeys(QStringLiteral("close")).contains(QStringLiteral("Ctrl+S")));
}

void TestKeyboardShortcuts::aReservedKeyIsRefused()
{
    m_page->assign(QStringLiteral("close"), QKeySequence(QStringLiteral("Ctrl+Q")));
    QVERIFY(!m_page->shownKeys(QStringLiteral("close")).contains(QStringLiteral("Ctrl+Q")));
    QVERIFY(!m_page->hasChanges());
}

void TestKeyboardShortcuts::theKeyBoxTakesEveryKey()
{
    const auto judge = [](const QKeySequence &key) {
        CKeyQuestion::Obstacle obstacle;
        if (key == QKeySequence(QStringLiteral("Ctrl+Q")))
            obstacle.kind = CKeyQuestion::Obstacle::Kind::Reserved;
        if (key == QKeySequence(Qt::Key_F5)) {
            obstacle.kind = CKeyQuestion::Obstacle::Kind::Taken;
            obstacle.names = QStringList{QString(QStringLiteral("a very long name ")).repeated(20)};
        }
        return obstacle;
    };
    const auto ask = [&](const std::function<void(CDialogBox *)> &act) {
        QTimer::singleShot(0, this, [act] {
            auto *box = qobject_cast<CDialogBox *>(CWindowBlocker::current());
            QVERIFY(box != nullptr);
            act(box);
            if (box->isVisible())
                box->close();
        });
        return CKeyQuestion::newKey(m_page.get(), QStringLiteral("Open"), judge);
    };
    // Tab, Ctrl+C and a second key count too; Enter means OK once a key stands there.
    QCOMPARE(ask([](CDialogBox *box) {
                 QCOMPARE(box->minimumSize(), box->maximumSize());
                 QCOMPARE(box->findChild<QLabel *>(QStringLiteral("keys"))->minimumWidth(), 420);
                 QTest::keyClick(box, Qt::Key_C, Qt::ControlModifier);
                 QTest::keyClick(box, Qt::Key_Tab);
                 QTest::keyClick(box, Qt::Key_Return);
             }),
             QKeySequence(Qt::CTRL | Qt::Key_C, QKeyCombination(Qt::Key_Tab)));
    // Esc and the close button cancel.
    QCOMPARE(ask([](CDialogBox *box) {
                 QTest::keyClick(box, Qt::Key_F2);
                 QTest::keyClick(box, Qt::Key_Escape);
             }),
             QKeySequence());
    QCOMPARE(ask([](CDialogBox *box) { QTest::keyClick(box, Qt::Key_F2); }), QKeySequence());
    // A key that can't be used leaves OK grey, and a long problem makes the box higher.
    QCOMPARE(ask([](CDialogBox *box) {
                 QTest::keyClick(box, Qt::Key_Q, Qt::ControlModifier);
                 QTest::keyClick(box, Qt::Key_Return);
                 QVERIFY(box->isVisible());
                 const int usual = box->height();
                 QTest::keyClick(box, Qt::Key_F5);
                 QTest::keyClick(box, Qt::Key_F5);
                 QTest::keyClick(box, Qt::Key_F5);
                 QVERIFY(box->height() > usual);
             }),
             QKeySequence());
}

void TestKeyboardShortcuts::theRemoveButtonTakesAKeyAway()
{
    m_page->removeButton(QStringLiteral("open"), 0)->click();
    QTRY_VERIFY(m_page->shownKeys(QStringLiteral("open")).isEmpty());
    QVERIFY(m_program.keys(QStringLiteral("open")).isEmpty());
    QVERIFY(m_page->hasChanges());
}

void TestKeyboardShortcuts::revertPutsBackAndRestoreDefaultsGivesTheDefaults()
{
    m_page->assign(QStringLiteral("open"), QKeySequence(QStringLiteral("Ctrl+F2")));
    m_page->revert();
    QCOMPARE(m_page->shownKeys(QStringLiteral("open")), QStringList{QStringLiteral("Ctrl+O")});
    QCOMPARE(m_program.keys(QStringLiteral("open")), QList<QKeySequence>{QKeySequence(QStringLiteral("Ctrl+O"))});

    m_page->assign(QStringLiteral("open"), QKeySequence(QStringLiteral("Ctrl+F2")));
    m_page->save();
    m_page->restoreDefaults();
    QCOMPARE(m_page->shownKeys(QStringLiteral("open")), QStringList{QStringLiteral("Ctrl+O")});
}

void TestKeyboardShortcuts::addToPutsThePageInASettingsWindow()
{
    QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CPreferencesWindow window(QStringLiteral("Example"), &settings, QSize(760, 600), QSize(760, 600));
    CKeyboardShortcutsSection::addTo(window, m_program);
    QCOMPARE(window.sectionCount(), 1);
    QVERIFY(qobject_cast<CKeyboardShortcutsSection *>(window.page(0)) != nullptr);
}

QTEST_MAIN(TestKeyboardShortcuts)

#include "test_keyboard_shortcuts.moc"
