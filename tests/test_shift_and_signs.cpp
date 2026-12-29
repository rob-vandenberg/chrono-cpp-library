// SPDX-License-Identifier: AGPL-3.0-only
//
// Test of shortcuts with Shift and a sign, in every Chrono program.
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

#include "us_keyboard.h"

#include "chrono/dialog/c_window_blocker.h"
#include "chrono/sections_window/c_key_pairs.h"
#include "chrono/sections_window/c_section_keys.h"
#include "chrono/sections_window/pages/c_key_catcher.h"
#include "chrono/sections_window/pages/c_keyboard_shortcuts_section.h"

#include <QLabel>
#include <QSignalSpy>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_shift_and_signs.cpp 7.1.114

// --- Version history ----------------------------------------------------
// v7.1.114: A digit that needs Shift: Ctrl+1 before Ctrl+Shift+1 (a French keyboard)
// v7.1.113: Initial release

namespace {

constexpr Qt::KeyboardModifiers both = Qt::ControlModifier | Qt::ShiftModifier;

QKeySequence key(const char *text)
{
    return QKeySequence::fromString(QString::fromUtf8(text), QKeySequence::PortableText);
}

QString text(const QKeySequence &keys)
{
    return keys.toString(QKeySequence::PortableText);
}

// Two commands, and how a program answers when it leaves isSameKey() to the library.
class Shortcuts : public CShortcutProgram
{
public:
    QList<Action> actions() const override
    {
        return {{.id = QStringLiteral("zoom"), .group = QStringLiteral("View"), .name = QStringLiteral("Zoom In")},
                {.id = QStringLiteral("other"), .group = QStringLiteral("View"), .name = QStringLiteral("Other")}};
    }
    QList<QKeySequence> keys(const QString &id) const override { return defaultKeys(id); }
    QList<QKeySequence> defaultKeys(const QString &id) const override { return id == QLatin1String("zoom") ? QList<QKeySequence>{key("Ctrl++")} : QList<QKeySequence>(); }
    void setKeys(const Keys &) override {}
    void saveKeys() override {}
};

} // namespace

// A key with Shift and a sign goes by the key without Shift, on the keyboard in use: Ctrl+Shift+8, never Ctrl+Shift+*, which Qt doesn't run.
class TestShiftAndSigns : public QObject
{
    Q_OBJECT

private slots:
    void init() { test_keyboards::use(test_keyboards::us()); }
    void cleanup() { CKeyboardLayout::useForTests(nullptr); }
    void aPressIsNamedByItsKey();
    void theSystemTellsTheLayoutInUse();
    void theQuestionForAKeyKeepsBothKeysOfAPairSo();
    void itRunsInAPair();
    void itRunsInAWindowWithSections();
    void keptKeysAreCorrected();
    void twoWaysToWriteAPressAreTheSameKey();
    void aDigitWithAndWithoutShiftStaysTwoKeys();
    void whoWaitsForTheKeyboardIsToldOnce();
};

void TestShiftAndSigns::aPressIsNamedByItsKey()
{
    const auto named = [](Qt::KeyboardModifiers modifiers, Qt::Key pressed) { return text(QKeySequence(CKeyPairs::pressed(QKeyEvent(QEvent::KeyPress, pressed, modifiers)))); };
    QCOMPARE(named(both, Qt::Key_Asterisk), QStringLiteral("Ctrl+Shift+8"));
    QCOMPARE(named(both, Qt::Key_Plus), QStringLiteral("Ctrl+Shift+="));
    QCOMPARE(named(both, Qt::Key_S), QStringLiteral("Ctrl+Shift+S"));
    QCOMPARE(named(both, Qt::Key_F5), QStringLiteral("Ctrl+Shift+F5"));
    QCOMPARE(named(Qt::ControlModifier, Qt::Key_8), QStringLiteral("Ctrl+8"));
    QCOMPARE(named(both | Qt::KeypadModifier, Qt::Key_Asterisk), QStringLiteral("Ctrl+Shift+Num+*"));
    QCOMPARE(named(both, Qt::Key_Backtab), QStringLiteral("Ctrl+Shift+Tab"));
    // No key of this keyboard gives it: the form that Qt runs.
    QCOMPARE(named(both, Qt::Key_section), QStringLiteral("Ctrl+\u00a7"));
    test_keyboards::use(test_keyboards::german());
    QCOMPARE(named(both, Qt::Key_ParenLeft), QStringLiteral("Ctrl+Shift+8"));
    QCOMPARE(named(both, Qt::Key_Asterisk), QStringLiteral("Ctrl+Shift++"));
    QCOMPARE(key("Ctrl+Shift+\xc3\x9f"), QKeySequence(CKeyPairs::pressed(QKeyEvent(QEvent::KeyPress, Qt::Key_Question, both))));
}

void TestShiftAndSigns::theSystemTellsTheLayoutInUse()
{
#ifdef Q_OS_WIN
    CKeyboardLayout::useForTests(nullptr);
    const CKeyboardLayout layout = CKeyboardLayout::inUse();
    QVERIFY(layout.isKnown());
    QVERIFY(!layout.withShift.isEmpty());
#else
    QSKIP("Without a screen there is no keyboard; the keys are tried on a closed screen.");
#endif
}

void TestShiftAndSigns::theQuestionForAKeyKeepsBothKeysOfAPairSo()
{
    CDialogBox box(QStringLiteral("Test"), QStringLiteral("Press a key"), CDialogBox::Type::Information, {CDialogBox::Ok, CDialogBox::Cancel});
    const auto *catcher = new CKeyCatcher(box, CDialogBox::Ok, [](const QKeySequence &) { return CKeyQuestion::Obstacle(); });
    box.show();
    QTest::keyClick(&box, Qt::Key_Asterisk, both);
    QCOMPARE(text(catcher->keys()), QStringLiteral("Ctrl+Shift+8"));
    // A key without a name, such as the accents of a German keyboard, is no key for a command.
    QTest::keyClick(&box, Qt::Key_Dead_Grave, both);
    QCOMPARE(text(catcher->keys()), QStringLiteral("Ctrl+Shift+8"));
    QTest::keyClick(&box, Qt::Key_Ampersand, both);
    QCOMPARE(text(catcher->keys()), QStringLiteral("Ctrl+Shift+8, Ctrl+Shift+7"));
    box.reject();
}

void TestShiftAndSigns::itRunsInAPair()
{
    QWidget window;
    window.show();
    QStringList ran;
    CKeyPairs pairs(&window, CKeyPairs::First::Window);
    const auto pair = [&ran](const char *keys) { return CKeyPairs::Pair{key(keys), [&ran, keys] { ran.append(QString::fromLatin1(keys)); }}; };
    pairs.setPairs({pair("Ctrl+Shift+8, Ctrl+Shift+9"), pair("Ctrl+K, Ctrl++"), pair("Ctrl+K, Shift+/")});
    QTest::keyClick(&window, Qt::Key_Asterisk, both);
    QVERIFY(pairs.isWaiting());
    QTest::keyClick(&window, Qt::Key_ParenLeft, both);
    QTest::keyClick(&window, Qt::Key_K, Qt::ControlModifier);
    QTest::keyClick(&window, Qt::Key_Plus, both);
    QTest::keyClick(&window, Qt::Key_K, Qt::ControlModifier);
    // Text of an input method has no Shift.
    QInputMethodEvent typed;
    typed.setCommitString(QStringLiteral("?"));
    QCoreApplication::sendEvent(&window, &typed);
    QCOMPARE(ran, (QStringList{QStringLiteral("Ctrl+Shift+8, Ctrl+Shift+9"), QStringLiteral("Ctrl+K, Ctrl++"), QStringLiteral("Ctrl+K, Shift+/")}));
}

void TestShiftAndSigns::itRunsInAWindowWithSections()
{
    QWidget window;
    QWidget sidebar(&window);
    CSectionKeys keys(&window, &sidebar);
    keys.setKeys({{key("Ctrl+Shift+8")}, {}, {}});
    const QSignalSpy asked(&keys, &CSectionKeys::searchAsked);
    window.show();
    QTest::keyClick(&window, Qt::Key_Asterisk, both);
    QCOMPARE(asked.count(), 1);
    QTest::keyClick(&window, Qt::Key_8, Qt::ControlModifier);
    QCOMPARE(asked.count(), 1);
}

void TestShiftAndSigns::keptKeysAreCorrected()
{
    const auto corrected = [](const char *keys) { return text(CKeyPairs::corrected(key(keys))); };
    QCOMPARE(corrected("Ctrl+Shift+*"), QStringLiteral("Ctrl+Shift+8"));
    QCOMPARE(corrected("Ctrl+Shift+*, Ctrl+Shift+&"), QStringLiteral("Ctrl+Shift+8, Ctrl+Shift+7"));
    for (const char *right : {"Ctrl+*", "Ctrl++", "Ctrl+Shift+/", "Ctrl+Shift+S", "Ctrl+Shift+F5", "Ctrl+Shift+Num+*", "Ctrl+Shift+\xc2\xa7", "Ctrl+K, Ctrl+C"})
        QCOMPARE(corrected(right), QString::fromUtf8(right));
}

void TestShiftAndSigns::twoWaysToWriteAPressAreTheSameKey()
{
    QVERIFY(CKeyPairs::isSamePress(key("Ctrl++"), key("Ctrl+Shift+=")));
    QVERIFY(CKeyPairs::isSamePress(key("Ctrl+K, Ctrl+*"), key("Ctrl+K, Ctrl+Shift+8")));
    QVERIFY(!CKeyPairs::isSamePress(key("Ctrl+="), key("Ctrl+Shift+=")));
    QVERIFY(!CKeyPairs::isSamePress(key("Ctrl+Num++"), key("Ctrl+Shift+=")));
    QVERIFY(CSectionKeys::isReserved(key("Shift+8")));
    // In the question for a key it is taken, although it is written in another way.
    const Shortcuts program;
    const CKeyQuestion::Obstacle found = CKeyboardShortcutsSection::obstacle(program, program.actions().last(), key("Ctrl+Shift+="), {});
    QCOMPARE(found.kind, CKeyQuestion::Obstacle::Kind::Taken);
    QCOMPARE(found.names, QStringList{QStringLiteral("Zoom In")});
    // On a keyboard with a "+" of its own they are two keys.
    test_keyboards::use(test_keyboards::german());
    QVERIFY(!CKeyPairs::isSamePress(key("Ctrl++"), key("Ctrl+Shift+=")));
    QVERIFY(CKeyPairs::isSamePress(key("Ctrl+?"), key("Ctrl+Shift+\xc3\x9f")));
}

// On a French keyboard the digits need Shift. Two commands of a program with these keys keep them.
void TestShiftAndSigns::aDigitWithAndWithoutShiftStaysTwoKeys()
{
    test_keyboards::use(test_keyboards::french());
    QVERIFY(!CKeyPairs::isSamePress(key("Ctrl+1"), key("Ctrl+Shift+1")));
    QVERIFY(CKeyPairs::isSamePress(key("Ctrl+1"), key("Ctrl+Shift+&")));
    // The press runs the one of the two that Qt runs too, in a pair and in a window with sections.
    QWidget window;
    window.show();
    QStringList ran;
    CKeyPairs pairs(&window, CKeyPairs::First::Window);
    pairs.setPairs({{key("Ctrl+K, Ctrl+Shift+1"), [&ran] { ran.append(QStringLiteral("with Shift")); }}, {key("Ctrl+K, Ctrl+1"), [&ran] { ran.append(QStringLiteral("without")); }}});
    QTest::keyClick(&window, Qt::Key_K, Qt::ControlModifier);
    QTest::keyClick(&window, Qt::Key_1, both);
    QCOMPARE(ran, QStringList{QStringLiteral("without")});
    QWidget sections;
    QWidget sidebar(&sections);
    CSectionKeys keys(&sections, &sidebar);
    keys.setKeys({{key("Ctrl+1")}, {key("Ctrl+Shift+1")}, {}});
    const QSignalSpy asked(&keys, &CSectionKeys::searchAsked);
    sections.show();
    QTest::keyClick(&sections, Qt::Key_1, both);
    QCOMPARE(asked.count(), 1);
}

void TestShiftAndSigns::whoWaitsForTheKeyboardIsToldOnce()
{
    int told = 0;
    QObject context;
    CKeyboardLayout::whenKnown(&context, [&told] { ++told; });
    test_keyboards::use(CKeyboardLayout());
    CKeyboardLayout::whenKnown(&context, [&told] { ++told; });
    QWidget window;
    window.show();
    window.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&window));
    QCOMPARE(told, 0);
    test_keyboards::use(test_keyboards::us());
    for (int time = 0; time < 2; ++time) {
        QWidget other;
        other.show();
        other.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&other));
        QCOMPARE(told, 1);
    }
}

QTEST_MAIN(TestShiftAndSigns)
#include "test_shift_and_signs.moc"
