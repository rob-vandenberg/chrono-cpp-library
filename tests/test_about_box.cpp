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

#include "chrono/about_box/c_about_box.h"
#include "chrono/look/window_colours.h"
#include "chrono/look/library_look.h"

#include <QApplication>
#include <QFile>
#include <QLabel>
#include "chrono/look/window_colours.h"
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_about_box.cpp 5.0.72

// --- Version history ----------------------------------------------------
// v5.0.72: Without a colour of the program the border is the theme's group border (D-068)
// v4.0.55: A link without Check for Update; a border colour per window (D-048)
// v3.1.35: The license text in the field background
// v1.1.1: Initial release: the About box of the library, without a program around it

namespace {

QPushButton *buttonNamed(const CAboutBox &box, const QString &text)
{
    for (QPushButton *button : box.findChildren<QPushButton *>())
        if (button->text() == text)
            return button;
    return nullptr;
}

bool showsText(const CAboutBox &box, const QString &text)
{
    const QList<QLabel *> labels = box.findChildren<QLabel *>();
    return std::any_of(labels.begin(), labels.end(), [&text](const QLabel *label) { return label->isVisible() && label->text().contains(text); });
}

} // namespace

class TestAboutBox : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void itShowsTheNameVersionCopyrightLinkAndLicense();
    void withoutARepositoryThereIsNoLinkAndNoCheckForUpdate();
    void checkForUpdateAsksTheProgramAndShowsTheAnswer();
    void closeClosesIt();
    void aMissingLicenseFileGivesAnEmptyField();
    void theLicenseTextIsInTheFieldBackground();
    void aLinkWithoutCheckForUpdate();
    void everyWindowCanHaveABorderColourOfItsOwn();

private:
    QTemporaryDir m_folder;
    QString m_license;
};

void TestAboutBox::initTestCase()
{
    chrono::useLibraryLook();
    QVERIFY(m_folder.isValid());
    m_license = m_folder.filePath(QStringLiteral("LICENSE"));
    QFile file(m_license);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("\n\nThe license of the example program.\n\n");
}

void TestAboutBox::itShowsTheNameVersionCopyrightLinkAndLicense()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026,
                   .repositoryUrl = QStringLiteral("https://example.org/example"), .icon = {}, .licenseFile = m_license});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QCOMPARE(box.windowTitle(), QStringLiteral("About Example"));
    QVERIFY(showsText(box, QStringLiteral("Example 2.3.4")));
    QVERIFY(showsText(box, QStringLiteral("Copyright © 2026")));
    QVERIFY(showsText(box, QStringLiteral("https://example.org/example")));
    QCOMPARE(box.findChild<QPlainTextEdit *>()->toPlainText(), QStringLiteral("The license of the example program."));
    QVERIFY(buttonNamed(box, QStringLiteral("Check for Update"))->isVisible());
}

void TestAboutBox::withoutARepositoryThereIsNoLinkAndNoCheckForUpdate()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026, .repositoryUrl = {},
                   .icon = {}, .licenseFile = m_license});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QVERIFY(!showsText(box, QStringLiteral("href")));
    const QPushButton *check = buttonNamed(box, QStringLiteral("Check for Update"));
    QVERIFY(check == nullptr || !check->isVisible());
}

void TestAboutBox::checkForUpdateAsksTheProgramAndShowsTheAnswer()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026,
                   .repositoryUrl = QStringLiteral("https://example.org/example"), .icon = {}, .licenseFile = m_license});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QSignalSpy asked(&box, &CAboutBox::checkForUpdateRequested);
    buttonNamed(box, QStringLiteral("Check for Update"))->click();
    QCOMPARE(asked.count(), 1);
    box.setUpdateAnswer(QStringLiteral("You have the newest version."));
    QVERIFY(showsText(box, QStringLiteral("You have the newest version.")));
}

void TestAboutBox::closeClosesIt()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026, .repositoryUrl = {},
                   .icon = {}, .licenseFile = m_license});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    buttonNamed(box, QStringLiteral("Close"))->click();
    QVERIFY(!box.isVisible());
}

void TestAboutBox::aMissingLicenseFileGivesAnEmptyField()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026, .repositoryUrl = {},
                   .icon = {}, .licenseFile = m_folder.filePath(QStringLiteral("missing"))});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QVERIFY(box.findChild<QPlainTextEdit *>()->toPlainText().isEmpty());
}

void TestAboutBox::theLicenseTextIsInTheFieldBackground()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026,
                   .repositoryUrl = {}, .icon = {}, .licenseFile = m_license});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QWidget *text = box.findChild<QPlainTextEdit *>()->viewport();
    const QImage image = text->grab().toImage();
    QCOMPARE(image.pixelColor(QPoint(text->width() - 3, text->height() - 3) * image.devicePixelRatio()),
             chrono::coloursOf(text).colour(chrono::ColourRole::FieldBackground));
}

void TestAboutBox::aLinkWithoutCheckForUpdate()
{
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026,
                   .repositoryUrl = QStringLiteral("https://example.org/example"), .icon = {}, .licenseFile = m_license, .checksForUpdate = false});
    box.show();
    QVERIFY(QTest::qWaitForWindowExposed(&box));
    QVERIFY(showsText(box, QStringLiteral("https://example.org/example")));
    QVERIFY(!buttonNamed(box, QStringLiteral("Check for Update"))->isVisible());
    QVERIFY(buttonNamed(box, QStringLiteral("Close"))->isVisible());
}

void TestAboutBox::everyWindowCanHaveABorderColourOfItsOwn()
{
    CAboutBox::setFrameColour([] { return QColor(1, 2, 3); });
    const auto restore = qScopeGuard([] { CAboutBox::setFrameColour({}); });
    CAboutBox::Program program{.displayName = QStringLiteral("Example"), .version = QStringLiteral("2.3.4"), .firstReleaseYear = 2026,
                               .repositoryUrl = {}, .icon = {}, .licenseFile = m_license};
    CAboutBox shared(program);
    program.frameColour = [] { return QColor(200, 10, 20); };
    CAboutBox own(program);
    const auto border = [](CAboutBox &box) {
        QWidget *field = box.findChild<QPlainTextEdit *>()->parentWidget();
        const QImage image = field->grab().toImage();
        return image.pixelColor(image.width() / 2, 0);
    };
    for (CAboutBox *box : {&shared, &own}) {
        box->show();
        QVERIFY(QTest::qWaitForWindowExposed(box));
    }
    QCOMPARE(border(shared), QColor(1, 2, 3));
    QCOMPARE(border(own), QColor(200, 10, 20));
    // Without a colour of the program: the group border of the theme of its window, also after another theme (D-068).
    CAboutBox::setFrameColour({});
    program.frameColour = {};
    CAboutBox themed(program);
    for (const QColor &wanted : {QColor(10, 120, 30), QColor(120, 30, 10)}) {
        chrono::ColourTable colours = chrono::ColourTable::dark();
        colours.setColour(chrono::ColourRole::GroupBorder, wanted);
        chrono::giveOwnColours(&themed, colours);
        themed.show();
        QVERIFY(QTest::qWaitForWindowExposed(&themed));
        QCOMPARE(border(themed), wanted);
    }
    QCOMPARE(border(own), QColor(200, 10, 20));
}

QTEST_MAIN(TestAboutBox)

#include "test_about_box.moc"
