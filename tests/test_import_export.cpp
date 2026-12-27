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

#include "chrono/dialog/c_dialog_box.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/import_export/c_existing_file_dialog.h"
#include "chrono/import_export/c_import_export.h"
#include "chrono/import_export/c_parts_dialog.h"
#include "chrono/import_export/c_window_parts.h"
#include "chrono/look/theme.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/sections_window/c_preferences_window.h"
#include "chrono/sections_window/c_settings_section.h"
#include "chrono/sections_window/pages/c_general_section.h"

#include <QCheckBox>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QWindow>

// --- Version ------------------------------------------------------------
// test_import_export.cpp 7.1.112

// --- Version history ----------------------------------------------------
// v7.1.112: The languages that the user defines are a part of the import and the export
// v7.1.111: The windows for files are called "Import from..." and "Export to..."
// v7.1.110: The import dialog names the program that shortcuts are of (D-092)
// v7.1.109: Shortcut files that come with a program (D-091)
// v7.1.107: The title bar of the import dialog names the file
// v7.1.105: Activate theme after import, from the File menu
// v7.1.104: Preview in the import from the File menu
// v7.1.103: Initial release: one import and one export for every Chrono program (D-085)

using chrono::ExportFile;
using chrono::FilePart;
using Theme = CGeneralProgram::Theme;

namespace {

class General : public CGeneralProgram
{
public:
    explicit General(const QString &folder) : m_custom(folder + "/custom.json", "Program") {}
    QList<Language> languages() const override { return {{"en_US", "English"}}; }
    QString language() const override { return "en_US"; }
    QString defaultLanguage() const override { return "en_US"; }
    void setLanguage(const QString &) override {}
    Theme theme() const override { return m_theme; }
    void setTheme(Theme theme) override { m_theme = theme; }
    CCustomUiTheme &customTheme() override { return m_custom; }
    int scale() const override { return 100; }
    void setScale(int) override {}
    void save() override { saved = m_theme; }
    QString factoryResetText() const override { return {}; }
    void factoryReset() override {}

    Theme saved = Theme::Light;

private:
    CCustomUiTheme m_custom;
    Theme m_theme = Theme::Light;
};

// A page with one value.
class ValuePage : public CSettingsSection
{
public:
    explicit ValuePage(QSettings &settings) : m_settings(settings) {}
    QString title() const override { return "Value"; }
    void restoreDefaults() override {}
    bool hasChanges() const override { return value != m_settings.value("page/value", 1).toInt(); }
    void save() override { m_settings.setValue("page/value", value); }
    void revert() override { value = m_settings.value("page/value", 1).toInt(); }
    void write(QSettings &settings) const override { settings.setValue("page/value", value); }
    void load(const QSettings &settings) override { value = settings.value("page/value", value).toInt(); }

    int value = 1;

private:
    QSettings &m_settings;
};

QByteArray json(const QJsonObject &object)
{
    return QJsonDocument(object).toJson();
}

QJsonObject uiTheme(bool isDark)
{
    return {{"program", "Chrono Viewer"}, {"theme", isDark ? "dark" : "light"}};
}

// As the title bar shows it.
QString titleOf(const QWidget &window)
{
    return window.windowHandle()->title();
}

QStringList buttonsOf(const QWidget &window)
{
    QList<QPushButton *> buttons = window.findChildren<QPushButton *>();
    std::sort(buttons.begin(), buttons.end(), [&window](const QPushButton *a, const QPushButton *b) { return a->mapTo(&window, QPoint()).x() < b->mapTo(&window, QPoint()).x(); });
    QStringList texts;
    for (const QPushButton *button : std::as_const(buttons))
        texts << button->text().remove('&');
    return texts;
}

QString textOf(const QWidget &window)
{
    QStringList texts;
    for (const QLabel *label : window.findChildren<QLabel *>())
        texts << label->text();
    return texts.join('\n');
}

void press(const QWidget &window, const QString &text)
{
    for (QPushButton *button : window.findChildren<QPushButton *>()) {
        if (button->text().remove('&') == text) {
            button->click();
            return;
        }
    }
    QFAIL(qPrintable("No button " + text));
}

} // namespace

// A program with shortcuts, editor themes and languages of the user, without any window.
class KeysAndThemes : public CProgramParts
{
public:
    explicit KeysAndThemes(int &taken, bool hasLanguages = false)
        : m_taken(taken)
        , m_hasLanguages(hasLanguages)
    {
    }
    QString programName() const override { return "Program"; }
    bool has(FilePart part) const override { return part == FilePart::Shortcuts || part == FilePart::EditorThemes || part == FilePart::UserLanguages; }
    QStringList exportTo(ExportFile &file, FilePart part) override
    {
        if (part == FilePart::Shortcuts)
            file.setShortcuts("Program", {{"open", "Ctrl+O"}});
        if (part == FilePart::UserLanguages && m_hasLanguages)
            file.setUserLanguages("Program", {{"Mine", "<a/>"}});
        return {};
    }
    std::optional<CFoundFile> findOther(const QString &, const QByteArray &content) const override
    {
        if (content == "shortcuts")
            return CFoundFile{.kind = CFoundFile::Kind::OtherShortcuts, .shortcuts = [] { return CImportedSettings(); }, .program = "Another++ 100%1"};
        if (content == "languages") {
            CFoundFile languages{.kind = CFoundFile::Kind::OtherLanguages, .program = "Another++ 100%1"};
            languages.content.setUserLanguages("Program", {{"Mine", "<a/>"}});
            return languages;
        }
        if (content != "a theme")
            return std::nullopt;
        CFoundFile found{.kind = CFoundFile::Kind::OtherTheme, .program = "Another++ 100%1"};
        found.content.setEditorThemes({{"Mine", QJsonObject{{"a", 1}}}});
        return found;
    }
    QStringList take(FilePart, const CFoundFile &, const CChosenParts &, QStringList &) override
    {
        ++m_taken;
        return {};
    }

private:
    int &m_taken;
    bool m_hasLanguages;
};

class TestImportExport : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    void filesOfEveryVersionAreRead();
    void somethingElseIsNoFileOfOurs();
    void aMergeReplacesOnlyWhatIsGiven();
    void aFileThatCannotBeWrittenStaysWhole();
    void aMarkBeforeTheTextChangesNothing();
    void afterAFullDiskTheNextImportCounts();
    void fromTheMenuEverythingIsTickedAndCountsAtOnce();
    void aPreviewFollowsTheTickBoxes();
    void aPreviewPutsNewColoursBack();
    void anImportIsTheSameWithAPreview();
    void withoutAThemeThereIsNoPreview();
    void activatingFollowsTheTickBoxes();
    void aThemeThatIsOnlyAdded();
    void theTitleNamesTheFile();
    void theTitlesOfTheFileWindows();
    void inAWindowItsOwnPartWaits();
    void theDialogIsSkippedForThePartOfTheWindowAlone();
    void theDialogAlwaysShowsForShortcuts();
    void theShortcutFilesOfTheProgram();
    void whatIsOfAnotherProgramNamesIt_data();
    void whatIsOfAnotherProgramNamesIt();
    void whatIsForAnotherProgramIsNotOffered();
    void theLanguagesOfTheUserAreAPart();
    void aThemeForVsCodeGivesItsInterfaceColours();
    void aDamagedFileIsNamed();
    void theExportOffersWhatThereIs();
    void anExistingFileIsMergedOverwrittenOrLeft();
    void aFileOfAnotherKindCannotBeMerged();

private:
    // Handles each window that opens by the next of these; every one has to be used.
    using Answer = std::function<void(QWidget &window)>;
    void answering(const QList<Answer> &answers, const std::function<void()> &action);
    QString write(const QString &name, const QByteArray &content);
    ExportFile read(const QString &path);

    std::unique_ptr<QTemporaryDir> m_folder;
    std::unique_ptr<QSettings> m_settings;
    std::unique_ptr<General> m_general;
    std::unique_ptr<CPreferencesWindow> m_window;
    ValuePage *m_page = nullptr;
    QString m_file;
    QString m_proposed;
};

void TestImportExport::init()
{
    m_folder = std::make_unique<QTemporaryDir>();
    m_settings = std::make_unique<QSettings>(m_folder->filePath("settings.conf"), QSettings::IniFormat);
    m_general = std::make_unique<General>(m_folder->path());
    m_window = std::make_unique<CPreferencesWindow>("Program", m_settings.get(), QSize(800, 500), QSize(760, 0));
    m_window->addSection(new CGeneralSection(*m_general));
    m_page = new ValuePage(*m_settings);
    m_window->addSection(m_page);
    m_file = m_folder->filePath("file.json");
    m_window->importExport().setFileDialogs({[this](QWidget *, const QString &) { return QStringList(m_file); },
                                             [this](QWidget *over, const QString &proposed, const CSaveFileDialog::Question &question) {
                                                 m_proposed = proposed;
                                                 while (QFile::exists(m_file)) {
                                                     const CSaveFileDialog::Answer answer = question(m_file, over);
                                                     if (answer == CSaveFileDialog::Answer::Leave)
                                                         return QString();
                                                     if (answer == CSaveFileDialog::Answer::Replace)
                                                         break;
                                                     m_file = m_folder->filePath("other.json");
                                                 }
                                                 return m_file;
                                             }});
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
}

void TestImportExport::cleanup()
{
    m_window.reset();
    m_general.reset();
    m_settings.reset();
    m_folder.reset();
}

void TestImportExport::answering(const QList<Answer> &answers, const std::function<void()> &action)
{
    int next = 0;
    QPointer<QWidget> last;
    QTimer timer;
    connect(&timer, &QTimer::timeout, [&] {
        QWidget *window = CWindowBlocker::current();
        if (window == nullptr || window == last || !window->isVisible())
            return;
        last = window;
        if (next < answers.size())
            answers.at(next)(*window);
        else
            window->close();
        ++next;
    });
    timer.start(5);
    action();
    QCOMPARE(next, answers.size());
}

QString TestImportExport::write(const QString &name, const QByteArray &content)
{
    m_file = m_folder->filePath(name);
    QFile file(m_file);
    if (!file.open(QIODevice::WriteOnly) || file.write(content) != content.size())
        qFatal("The file of the test can't be written");
    return m_file;
}

ExportFile TestImportExport::read(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        qFatal("The file of the test can't be read");
    return ExportFile::read(file.readAll(), "file").value();
}

void TestImportExport::filesOfEveryVersionAreRead()
{
    const QJsonObject settings{{"page/value", 5}};
    const QJsonObject keys{{"open", "Ctrl+O"}};
    // The first one, without parts.
    const auto oldest = ExportFile::read(json({{"program", "Program"}, {"settings", settings}}), "a");
    QVERIFY(oldest);
    QCOMPARE(oldest->settings("Program"), settings);
    QCOMPARE(oldest->makers(), QStringList("Program"));
    // With parts at the top, written with a byte order mark by an editor.
    const auto old = ExportFile::read("\xEF\xBB\xBF" + json({{"Application", QJsonObject{{"Name", "Program"}, {"Version", "1.0.0"}}}, {"Backup", QJsonObject()},
                                                              {"Settings", settings}, {"Shortcuts", keys}, {"Macros", keys}}), "a");
    QVERIFY(old);
    QCOMPARE(old->settings("Program"), settings);
    QCOMPARE(old->shortcuts("Program"), QJsonObject({{"Shortcuts", keys}, {"Macros", keys}}));
    // One editor theme takes the name of its file, and a UI theme has none.
    const auto theme = ExportFile::read(json({{"editor-theme", QJsonObject{{"program", "Chrono Text"}}}}), "Mine");
    QVERIFY(theme);
    QCOMPARE(theme->editorThemes().keys(), QStringList("Mine"));
    QCOMPARE(theme->makers(), QStringList("Chrono Text"));
    QVERIFY(!ExportFile::read(json({{"ui-theme", uiTheme(true)}}), "a")->uiTheme().isEmpty());
}

void TestImportExport::somethingElseIsNoFileOfOurs()
{
    for (const QByteArray &content : {QByteArray(), QByteArray("no JSON"), QByteArray("[1, 2]"), json({{"name", "x"}}), json({{"Application", QJsonObject{{"Name", "Program"}}}}),
                                      json({{"Application", QJsonObject{{"Name", "<b>\n"}}}, {"Settings", QJsonObject{{"a", 1}}}})})
        QVERIFY2(!ExportFile::read(content, "a"), content.constData());
}

void TestImportExport::aMergeReplacesOnlyWhatIsGiven()
{
    ExportFile present = ExportFile::read(json({{"From later", 1},
                                                {"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"a", 1}, {"b", 1}}}, {"Keyboard shortcuts", QJsonObject{{"k", 1}}}}},
                                                                         {"Other", QJsonObject{{"Settings", QJsonObject{{"o", 1}}}, {"From later", 2}}}}},
                                                {"Editor themes", QJsonObject{{"One", QJsonObject{{"n", 1}}}, {"Two", QJsonObject{{"n", 1}}}}},
                                                {"ui-theme", uiTheme(false)}}), "a").value();
    ExportFile added;
    added.setSettings("Program", {{"a", 2}});
    added.setEditorThemes({{"Two", QJsonObject{{"n", 2}}}, {"Three", QJsonObject{{"n", 2}}}});
    present.setUserLanguages("Program", {{"Mine", "old"}, {"Kept", "old"}});
    added.setUserLanguages("Program", {{"Mine", "new"}});
    present.merge(added);
    const QString path = m_folder->filePath("merged.json");
    QCOMPARE(present.write(path, "Program"), QString());
    const ExportFile merged = read(path);
    QCOMPARE(merged.settings("Program"), QJsonObject({{"a", 2}}));  // as a whole
    QCOMPARE(merged.shortcuts("Program"), QJsonObject({{"k", 1}}));
    QCOMPARE(merged.settings("Other"), QJsonObject({{"o", 1}}));
    QCOMPARE(merged.editorThemes(), QJsonObject({{"One", QJsonObject{{"n", 1}}}, {"Two", QJsonObject{{"n", 2}}}, {"Three", QJsonObject{{"n", 2}}}}));
    QCOMPARE(merged.userLanguages("Program"), QJsonObject({{"Mine", "new"}, {"Kept", "old"}}));
    QCOMPARE(merged.uiTheme(), uiTheme(false));
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonObject all = QJsonDocument::fromJson(file.readAll()).object();
    QCOMPARE(all["From later"].toInt(), 1);
    QCOMPARE(all["Programs"]["Other"]["From later"].toInt(), 2);
    QCOMPARE(all["Application"]["Name"].toString(), QString("Program"));
}

void TestImportExport::aFileThatCannotBeWrittenStaysWhole()
{
    ExportFile file;
    file.setSettings("Program", {{"a", 2}});
    QVERIFY(!file.write(m_folder->filePath("no-folder/file.json"), "Program").isEmpty());
    // The disk is full while it is written.
    QVERIFY(!file.write("/dev/full", "Program").isEmpty() || !QFile::exists("/dev/full"));
}

void TestImportExport::aMarkBeforeTheTextChangesNothing()
{
    write("file.json", "\xEF\xBB\xBF" + json({{"ui-theme", uiTheme(true)}}));
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::UiTheme});
                  dialog.actionButton()->click();
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
    QCOMPARE(m_general->saved, Theme::Custom);
}

void TestImportExport::afterAFullDiskTheNextImportCounts()
{
#ifdef Q_OS_WIN
    QSKIP("the rights of files are other ones on Windows");
#endif
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}}));
    m_settings->setValue("page/value", 1);
    m_settings->sync();
    // After this answer, so that the message it opens is answered too.
    const auto tick = [](QWidget &window) { QTimer::singleShot(0, dynamic_cast<CPartsDialog &>(window).actionButton(), &QPushButton::click); };
    const auto import = [this] { m_window->importExport().importFiles(m_window.get()); };
    const QString folder = QFileInfo(m_settings->fileName()).absolutePath();
    QVERIFY(QFile::setPermissions(folder, QFile::ReadOwner | QFile::ExeOwner));
    answering({tick, [](QWidget &window) {
                   QVERIFY(textOf(window).contains("can't be written"));
                   window.close();
               }},
              import);
    QVERIFY(QFile::setPermissions(folder, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
    QVERIFY(m_page->value != 7);
    answering({tick}, import);
    QCOMPARE(m_page->value, 7);
}

void TestImportExport::fromTheMenuEverythingIsTickedAndCountsAtOnce()
{
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}}));
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(titleOf(dialog), QString("Import - file.json"));
                  QVERIFY(textOf(dialog).contains("This file was made by Program. You can import these parts:"));
                  QCOMPARE(dialog.chosen(), QList<FilePart>({FilePart::Settings, FilePart::UiTheme}));
                  QVERIFY(dialog.box(FilePart::Shortcuts) == nullptr);
                  QCOMPARE(buttonsOf(dialog), QStringList({"Import", "Cancel"}));
                  // Nothing ticked: nothing to import.
                  dialog.box(FilePart::Settings)->setChecked(false);
                  dialog.box(FilePart::UiTheme)->setChecked(false);
                  QVERIFY(!dialog.actionButton()->isEnabled());
                  dialog.box(FilePart::Settings)->setChecked(true);
                  dialog.box(FilePart::UiTheme)->setChecked(true);
                  dialog.actionButton()->click();
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
    QCOMPARE(m_settings->value("page/value").toInt(), 7);
    QCOMPARE(m_general->saved, Theme::Custom);
    QVERIFY(QFile::exists(m_general->customTheme().file()) && !m_window->hasChanges());
}

void TestImportExport::aPreviewFollowsTheTickBoxes()
{
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}}));
    const auto import = [this] { m_window->importExport().importFiles(m_window.get()); };
    const auto isShown = [this] { return m_general->theme() == Theme::Custom && m_general->customTheme().isThere() && m_general->customTheme().colours()->isDark(); };
    const auto isAsBefore = [this] {
        return m_general->theme() == Theme::Light && !m_general->customTheme().isThere() && !m_general->customTheme().isNew() && !QFile::exists(m_general->customTheme().file());
    };
    answering({[&](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCheckBox *preview = dialog.previewBox();
                  QCheckBox *theme = dialog.box(FilePart::UiTheme);
                  // Off the first time, at the left of the row with the buttons.
                  QVERIFY(preview != nullptr && !preview->isChecked() && preview->isEnabled() && isAsBefore());
                  QCOMPARE(preview->parentWidget(), dialog.actionButton()->parentWidget());
                  QVERIFY(preview->x() < dialog.actionButton()->x());
                  preview->click();
                  QVERIFY(isShown() && !QFile::exists(m_general->customTheme().file()));
                  // Settings can't be shown: they change nothing.
                  dialog.box(FilePart::Settings)->click();
                  QVERIFY(isShown());
                  theme->click();
                  QVERIFY(isAsBefore() && !preview->isEnabled() && preview->isChecked());
                  dialog.box(FilePart::Settings)->click();
                  QVERIFY(!preview->isEnabled());
                  theme->click();
                  QVERIFY(isShown() && preview->isEnabled());
                  preview->click();
                  QVERIFY(isAsBefore());
                  preview->click();
                  QVERIFY(isShown() && !m_settings->contains("settings-window/import-preview"));
                  press(window, "Cancel");
              }},
              import);
    QVERIFY(isAsBefore() && !m_window->hasChanges());
    QCOMPARE(m_settings->value("page/value", 1).toInt(), 1);
    QCOMPARE(m_general->saved, Theme::Light);
    // It is on the next time, until the user takes it off.
    answering({[&](QWidget &window) {
                  QVERIFY(dynamic_cast<CPartsDialog &>(window).previewBox()->isChecked() && isShown());
                  QTest::keyClick(&window, Qt::Key_Escape);
              }},
              import);
    QVERIFY(isAsBefore());
    answering({[&](QWidget &window) {
                  QVERIFY(isShown());
                  dynamic_cast<CPartsDialog &>(window).previewBox()->click();
                  window.close();
              }},
              import);
    QVERIFY(isAsBefore());
    answering({[&](QWidget &window) {
                  QVERIFY(!dynamic_cast<CPartsDialog &>(window).previewBox()->isChecked() && isAsBefore());
                  window.close();
              }},
              import);
}

void TestImportExport::aPreviewPutsNewColoursBack()
{
    // Colours that wait for Apply, and Custom in use.
    QString problem;
    m_general->customTheme().use(*chrono::uiThemeIn(json({{"ui-theme", uiTheme(false)}}), QString(), &problem));
    m_general->setTheme(Theme::Custom);
    write("file.json", json({{"ui-theme", uiTheme(true)}}));
    answering({[this](QWidget &window) {
                  dynamic_cast<CPartsDialog &>(window).previewBox()->click();
                  QVERIFY(m_general->customTheme().colours()->isDark());
                  press(window, "Cancel");
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
    QCOMPARE(m_general->theme(), Theme::Custom);
    QVERIFY(!m_general->customTheme().colours()->isDark() && m_general->customTheme().isNew());
}

void TestImportExport::anImportIsTheSameWithAPreview()
{
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}}));
    QByteArray files[2];
    for (const bool isPreviewed : {false, true}) {
        cleanup();
        init();
        write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}}));
        answering({[&](QWidget &window) {
                      auto &dialog = dynamic_cast<CPartsDialog &>(window);
                      if (isPreviewed)
                          dialog.previewBox()->click();
                      dialog.actionButton()->click();
                  }},
                  [this] { m_window->importExport().importFiles(m_window.get()); });
        QCOMPARE(m_page->value, 7);
        QCOMPARE(m_settings->value("page/value").toInt(), 7);
        QCOMPARE(m_general->theme(), Theme::Custom);
        QCOMPARE(m_general->saved, Theme::Custom);
        QVERIFY(!m_general->customTheme().isNew() && !m_window->hasChanges());
        QFile kept(m_general->customTheme().file());
        QVERIFY(kept.open(QIODevice::ReadOnly));
        files[isPreviewed ? 1 : 0] = kept.readAll();
    }
    QCOMPARE(files[0], files[1]);
}

void TestImportExport::withoutAThemeThereIsNoPreview()
{
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}}));
    answering({[](QWidget &window) {
                  QVERIFY(dynamic_cast<CPartsDialog &>(window).previewBox() == nullptr && dynamic_cast<CPartsDialog &>(window).activateBox() == nullptr);
                  press(window, "Cancel");
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
}

void TestImportExport::activatingFollowsTheTickBoxes()
{
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}}));
    // Ticked each time, whatever it was before.
    for (int time = 0; time < 2; ++time) {
        answering({[](QWidget &window) {
                      auto &dialog = dynamic_cast<CPartsDialog &>(window);
                      QCheckBox *activate = dialog.activateBox();
                      QVERIFY(activate != nullptr && activate->isChecked() && activate->isEnabled());
                      QCOMPARE(activate->text(), QString("Activate theme after import"));
                      // Below the parts and above Preview.
                      const auto top = [&window](QWidget *box) { return box->mapTo(&window, QPoint()).y(); };
                      QVERIFY(top(activate) > top(dialog.box(FilePart::UiTheme)) && top(activate) < top(dialog.previewBox()));
                      dialog.box(FilePart::UiTheme)->click();
                      QVERIFY(!activate->isEnabled() && activate->isChecked());
                      dialog.box(FilePart::UiTheme)->click();
                      QVERIFY(activate->isEnabled());
                      activate->click();
                      press(window, "Cancel");
                  }},
                  [this] { m_window->importExport().importFiles(m_window.get()); });
    }
}

void TestImportExport::aThemeThatIsOnlyAdded()
{
    const auto import = [this](bool isActivated) {
        answering({[isActivated](QWidget &window) {
                      auto &dialog = dynamic_cast<CPartsDialog &>(window);
                      dialog.activateBox()->setChecked(isActivated);
                      dialog.actionButton()->click();
                  }},
                  [this] { m_window->importExport().importFiles(m_window.get()); });
    };
    write("file.json", json({{"ui-theme", uiTheme(true)}}));
    import(false);
    // The colours of Custom, which can be chosen now and isn't.
    CCustomUiTheme &custom = m_general->customTheme();
    QCOMPARE(m_general->theme(), Theme::Light);
    QCOMPARE(m_general->saved, Theme::Light);
    QVERIFY(custom.isThere() && custom.colours()->isDark() && !custom.isNew() && QFile::exists(custom.file()));
    QVERIFY(!m_window->hasChanges());
    // While Custom is in use its new colours show.
    import(true);
    QCOMPARE(m_general->theme(), Theme::Custom);
    write("file.json", json({{"ui-theme", uiTheme(false)}}));
    import(false);
    QCOMPARE(m_general->theme(), Theme::Custom);
    QVERIFY(!custom.colours()->isDark() && !custom.isNew() && !m_window->hasChanges());
}

// Each file by its name, exactly as it is.
void TestImportExport::theTitleNamesTheFile()
{
    const QByteArray content = json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}});
#ifdef Q_OS_WIN
    const QStringList names{"100%1 & more.v2.json", "second.json"};  // no file has a * there
#else
    const QStringList names{"100%1 & more.v2.json", "second.json", "a [*] b.json"};
#endif
    QStringList paths;
    QList<Answer> answers;
    QStringList titles;
    for (const QString &name : names) {
        paths << write(name, content);
        answers << [&titles](QWidget &window) {
            titles << titleOf(window);
            dynamic_cast<CPartsDialog &>(window).actionButton()->click();
        };
    }
    m_window->importExport().setFileDialogs({[paths](QWidget *, const QString &) { return paths; }, {}});
    answering(answers, [this] { m_window->importExport().importFiles(m_window.get()); });
    QStringList expected;
    for (const QString &name : names)
        expected << "Import - " + name;
    QCOMPARE(titles, expected);
}

void TestImportExport::theTitlesOfTheFileWindows()
{
    int taken = 0;
    CImportExport own(std::make_unique<KeysAndThemes>(taken), m_settings.get());
    const auto cancel = [](QWidget &window) { window.close(); };
    answering({[&](QWidget &window) {
                  QCOMPARE(titleOf(window), QString("Import from..."));
                  cancel(window);
              }},
              [&] { own.importFiles(m_window.get()); });
    // The window with the tick boxes keeps its title.
    QStringList titles;
    answering({[&](QWidget &window) {
                   titles << titleOf(window);
                   QTimer::singleShot(0, dynamic_cast<CPartsDialog &>(window).actionButton(), &QPushButton::click);
               },
               [&](QWidget &window) {
                   titles << titleOf(window);
                   cancel(window);
               },
               cancel},
              [&] { own.exportFile(m_window.get()); });
    QCOMPARE(titles, QStringList({"Export", "Export to..."}));
}

void TestImportExport::inAWindowItsOwnPartWaits()
{
    write("file.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Settings", QJsonObject{{"page/value", 7}}}}}}}, {"ui-theme", uiTheme(true)}}));
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::Settings});
                  QVERIFY(dialog.previewBox() == nullptr && dialog.activateBox() == nullptr);
                  dialog.actionButton()->click();
              }},
              [this] { m_window->importButton()->click(); });
    QCOMPARE(m_page->value, 7);
    QVERIFY(!m_settings->contains("page/value") && m_window->applyButton()->isEnabled());
    QVERIFY(!m_general->customTheme().isThere());
    m_window->apply();
    QCOMPARE(m_settings->value("page/value").toInt(), 7);
    // Both, from the button of the theme: the settings count at once, the theme waits.
    m_page->value = 1;
    m_window->apply();
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::UiTheme});
                  dialog.box(FilePart::Settings)->setChecked(true);
                  dialog.actionButton()->click();
              }},
              [this] { qobject_cast<CGeneralSection *>(m_window->section(0))->importThemeButton()->click(); });
    QCOMPARE(m_settings->value("page/value").toInt(), 7);
    QCOMPARE(m_general->theme(), Theme::Custom);
    QCOMPARE(m_general->saved, Theme::Light);
    QVERIFY(m_window->hasChanges() && !QFile::exists(m_general->customTheme().file()));
}

void TestImportExport::theDialogIsSkippedForThePartOfTheWindowAlone()
{
    write("theme.json", json({{"ui-theme", uiTheme(true)}}));
    answering({}, [this] { qobject_cast<CGeneralSection *>(m_window->section(0))->importThemeButton()->click(); });
    QCOMPARE(m_general->theme(), Theme::Custom);
    QVERIFY(m_window->hasChanges());
}

void TestImportExport::theDialogAlwaysShowsForShortcuts()
{
    int taken = 0;
    CImportExport own(std::make_unique<KeysAndThemes>(taken), m_settings.get());
    const QString file = write("keys.json", json({{"Programs", QJsonObject{{"Program", QJsonObject{{"Keyboard shortcuts", QJsonObject{{"open", "F9"}}}}}}}}));
    own.setFileDialogs({[file](QWidget *, const QString &) { return QStringList(file); }, {}});
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(titleOf(window), QString("Import - keys.json"));
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::Shortcuts});
                  dialog.reject();
              }},
              [&] { own.importFiles(m_window.get(), FilePart::Shortcuts); });
    QCOMPARE(taken, 0);
    answering({[](QWidget &window) { dynamic_cast<CPartsDialog &>(window).actionButton()->click(); }}, [&] { own.importFiles(m_window.get(), FilePart::Shortcuts); });
    QCOMPARE(taken, 1);
}

// The window Keyboard Shortcuts starts there, and remembers its own folder; an export never goes there by itself.
void TestImportExport::theShortcutFilesOfTheProgram()
{
    QDir folder(m_folder->path());
    QVERIFY(folder.mkpath("sets") && folder.mkpath("mine") && folder.mkpath("common"));
    const QString sets = folder.filePath("sets");
    const QString mine = folder.filePath("mine");
    const QString common = folder.filePath("common");
    CImportExport::keepFolder(m_settings.get(), common);
    int taken = 0;
    CImportExport own(std::make_unique<KeysAndThemes>(taken), m_settings.get());
    own.setShortcutFilesFolder(sets);
    QStringList asked;
    QString chosen;
    own.setFileDialogs({[&](QWidget *, const QString &proposed) {
                            asked << proposed;
                            return chosen.isEmpty() ? QStringList() : QStringList(chosen + "/none.json");
                        },
                        [&](QWidget *, const QString &proposed, const CSaveFileDialog::Question &) {
                            asked << QFileInfo(proposed).absolutePath();
                            return QString();
                        }});
    const auto close = [](QWidget &window) { window.close(); };
    const auto asks = [&](std::optional<FilePart> part, const QString &at) {
        chosen = at;
        answering(at.isEmpty() ? QList<Answer>() : QList<Answer>{close}, [&] { own.importFiles(m_window.get(), part); });
        return asked.takeLast();
    };
    QCOMPARE(asks(FilePart::Shortcuts, {}), sets);
    QCOMPARE(asks(FilePart::Shortcuts, sets), sets);
    QCOMPARE(asks(FilePart::Shortcuts, mine), sets);
    QCOMPARE(asks(FilePart::Shortcuts, {}), mine);
    // The others have the folder that they had.
    QCOMPARE(asks(std::nullopt, {}), common);
    QCOMPARE(asks(FilePart::EditorThemes, {}), common);
    QCOMPARE(CImportExport::lastFolder(m_settings.get()), common);
    // Its own folder is gone.
    QVERIFY(folder.rmdir("mine"));
    QCOMPARE(asks(FilePart::Shortcuts, {}), sets);
    // From the File menu the user can go there too: the export after it doesn't.
    QCOMPARE(asks(std::nullopt, sets), common);
    QCOMPARE(asks(std::nullopt, {}), sets);
    own.exportFile(m_window.get(), FilePart::Shortcuts);
    QCOMPARE(asked.takeLast(), QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
    CImportExport::keepFolder(m_settings.get(), common);
    own.exportFile(m_window.get(), FilePart::Shortcuts);
    QCOMPARE(asked.takeLast(), common);
}

void TestImportExport::whatIsOfAnotherProgramNamesIt_data()
{
    QTest::addColumn<QByteArray>("content");
    QTest::addColumn<QString>("sentence");
    QTest::newRow("theme") << QByteArray("a theme") << "This is a theme for Another++ 100%1. You can import these parts:";
    QTest::newRow("shortcuts") << QByteArray("shortcuts") << "This file has the keyboard shortcuts of Another++ 100%1. You can import these parts:";
    QTest::newRow("languages") << QByteArray("languages") << "This file has user defined languages of Another++ 100%1. You can import these parts:";
}

void TestImportExport::whatIsOfAnotherProgramNamesIt()
{
    QFETCH(const QByteArray, content);
    QFETCH(const QString, sentence);
    int taken = 0;
    CImportExport own(std::make_unique<KeysAndThemes>(taken), m_settings.get());
    const QString file = write("theme.xml", content);
    own.setFileDialogs({[file](QWidget *, const QString &) { return QStringList(file); }, {}});
    QStringList texts;
    answering({[&texts](QWidget &window) {
                  for (const QLabel *label : window.findChildren<QLabel *>())
                      texts << label->text();
                  window.close();
              }},
              [&] { own.importFiles(m_window.get()); });
    QVERIFY2(texts.contains(sentence), qPrintable(texts.join('|')));
}

void TestImportExport::whatIsForAnotherProgramIsNotOffered()
{
    const QJsonObject other{{"Settings", QJsonObject{{"page/value", 7}}}, {"Keyboard shortcuts", QJsonObject{{"k", 1}}}};
    write("one-part.json", json({{"Programs", QJsonObject{{"Chrono Viewer", other}}}, {"ui-theme", uiTheme(true)}}));
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::UiTheme});
                  QVERIFY(dialog.box(FilePart::Settings) == nullptr && dialog.box(FilePart::Shortcuts) == nullptr);
                  QVERIFY(textOf(dialog).contains("This file was made by Chrono Viewer."));
                  QVERIFY(textOf(dialog).contains("Its settings and keyboard shortcuts can't be used in Program."));
                  press(dialog, "Cancel");
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
    QVERIFY(!m_general->customTheme().isThere());
    write("nothing.json", json({{"Programs", QJsonObject{{"Chrono Viewer", other}}}, {"Editor themes", QJsonObject{{"Mine", QJsonObject{{"n", 1}}}}}}));
    answering({[](QWidget &window) {
                  QCOMPARE(dynamic_cast<CDialogBox &>(window).text(), QString("This file was made by Chrono Viewer. Its settings, keyboard shortcuts and editor themes can't be used in Program."));
                  window.close();
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
    // Settings of this program beside those of another.
    write("both.json", json({{"Programs", QJsonObject{{"Chrono Viewer", other}, {"Program", other}}}}));
    answering({[](QWidget &window) {
                  QVERIFY(textOf(window).contains("This file was made by Chrono Viewer and Program."));
                  QVERIFY(textOf(window).contains("The settings and keyboard shortcuts of Chrono Viewer in it can't be used in Program."));
                  press(window, "Cancel");
              }},
              [this] { m_window->importButton()->click(); });
    QCOMPARE(m_page->value, 1);
    // Languages of the user, in a program that has none and from another program.
    write("languages.json", json({{"Programs", QJsonObject{{"Chrono Text", QJsonObject{{"User defined languages", QJsonObject{{"Mine", "<a/>"}}}}}}}}));
    answering({[](QWidget &window) {
                  QCOMPARE(dynamic_cast<CDialogBox &>(window).text(), QString("This file was made by Chrono Text. Its User Defined Languages can't be used in Program."));
                  window.close();
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
}

void TestImportExport::theLanguagesOfTheUserAreAPart()
{
    int taken = 0;
    CImportExport own(std::make_unique<KeysAndThemes>(taken, true), m_settings.get());
    own.setFileDialogs({[this](QWidget *, const QString &) { return QStringList(m_file); }, [this](QWidget *, const QString &, const CSaveFileDialog::Question &) { return m_file; }});
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(dialog.box(FilePart::UserLanguages)->text(), QString("User Defined Languages"));
                  QCOMPARE(dialog.chosen(), QList<FilePart>({FilePart::Shortcuts, FilePart::UserLanguages}));
                  dialog.box(FilePart::Shortcuts)->setChecked(false);
                  dialog.actionButton()->click();
              }},
              [&] { own.exportFile(m_window.get()); });
    QCOMPARE(read(m_file).userLanguages("Program"), QJsonObject({{"Mine", "<a/>"}}));
    QVERIFY(read(m_file).shortcuts("Program").isEmpty());
    // From the window of the languages, a file with nothing else needs no window that asks.
    answering({}, [&] { own.importFiles(m_window.get(), FilePart::UserLanguages); });
    QCOMPARE(taken, 1);
}

void TestImportExport::aThemeForVsCodeGivesItsInterfaceColours()
{
    write("theme.jsonc", R"({"name": "A theme", "type": "dark", // with a comment
        "colors": {"editor.background": "#101010", "sideBar.background": "#203040", "foreground": "#eeeeee",},
        "tokenColors": [{"scope": "comment", "settings": {"foreground": "#00ff00"}}]})");
    answering({[](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QCOMPARE(titleOf(dialog), QString("Import - theme.jsonc"));
                  QVERIFY(textOf(dialog).contains("This is a theme for VS Code. You can import these parts:"));
                  QVERIFY(textOf(dialog).contains("Its editor theme can't be used in Program."));
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::UiTheme});
                  dialog.actionButton()->click();
              }},
              [this] { qobject_cast<CGeneralSection *>(m_window->section(0))->importThemeButton()->click(); });
    QVERIFY(m_general->customTheme().isThere() && m_general->customTheme().colours()->isDark());
    QCOMPARE(m_general->theme(), Theme::Custom);
}

void TestImportExport::aDamagedFileIsNamed()
{
    write("damaged.json", "{\"Programs\": {");
    answering({[](QWidget &window) {
                  QVERIFY(dynamic_cast<CDialogBox &>(window).text().startsWith("This file has nothing that Program can import, or it is damaged."));
                  window.close();
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
    m_file = m_folder->filePath("missing.json");
    answering({[](QWidget &window) {
                  QVERIFY(dynamic_cast<CDialogBox &>(window).text().startsWith("The file can't be read."));
                  window.close();
              }},
              [this] { m_window->importExport().importFiles(m_window.get()); });
}

void TestImportExport::theExportOffersWhatThereIs()
{
    // Only the settings: from their own window the file is asked for at once.
    answering({}, [this] { m_window->exportButton()->click(); });
    QVERIFY(m_proposed.endsWith("/Program " + QDate::currentDate().toString(Qt::ISODate) + ".json"));
    QCOMPARE(read(m_file).settings("Program")["page/value"].toInt(), 1);
    QVERIFY(QFile::remove(m_file));
    m_general->customTheme().use(chrono::ColourTable::dark());
    answering({[this](QWidget &window) {
                  auto &dialog = dynamic_cast<CPartsDialog &>(window);
                  QVERIFY(textOf(dialog).contains("Choose what you want to export:"));
                  QCOMPARE(buttonsOf(dialog), QStringList({"Export...", "Cancel"}));
                  QCOMPARE(dialog.chosen(), QList<FilePart>{FilePart::Settings});
                  dialog.box(FilePart::UiTheme)->setChecked(true);
                  dialog.actionButton()->click();
                  QVERIFY(QFile::exists(m_file));
              }},
              [this] { m_window->exportButton()->click(); });
    const ExportFile file = read(m_file);
    QVERIFY(!file.settings("Program").isEmpty() && !file.uiTheme().isEmpty());
    // It is a UI theme file too.
    QString problem;
    QVERIFY(chrono::loadUiTheme(m_file, &problem)->isDark());
}

void TestImportExport::anExistingFileIsMergedOverwrittenOrLeft()
{
    const QByteArray other = json({{"Programs", QJsonObject{{"Chrono Viewer", QJsonObject{{"Settings", QJsonObject{{"v", 1}}}}}}}, {"ui-theme", uiTheme(true)}});
    const QString path = write("file.json", other);
    const auto exportSettings = [this] { m_window->exportButton()->click(); };
    answering({[](QWidget &window) {
                  QVERIFY(dynamic_cast<CExistingFileDialog *>(&window) != nullptr);
                  const QString text = textOf(window);
                  QVERIFY(text.contains("Settings of Chrono Viewer") && text.contains("User-interface theme") && text.contains("Settings of Program"));
                  QCOMPARE(buttonsOf(window), QStringList({"Overwrite", "Merge", "Rename", "Cancel"}));
                  press(window, "Cancel");
              }},
              exportSettings);
    QFile left(path);
    QVERIFY(left.open(QIODevice::ReadOnly));
    QCOMPARE(left.readAll(), other);
    left.close();  // Windows replaces no file that is open
    // Enter is Merge.
    answering({[](QWidget &window) { QTest::keyClick(&window, Qt::Key_Return); }}, exportSettings);
    QVERIFY(!read(path).settings("Chrono Viewer").isEmpty() && !read(path).settings("Program").isEmpty() && !read(path).uiTheme().isEmpty());
    // Rename goes back to the window for the file, with another name in this test.
    answering({[](QWidget &window) { press(window, "Rename"); }}, exportSettings);
    QCOMPARE(m_file, m_folder->filePath("other.json"));
    QCOMPARE(read(m_file).programs(), QStringList("Program"));
    m_file = path;
    answering({[](QWidget &window) { press(window, "Overwrite"); }}, exportSettings);
    QCOMPARE(read(path).programs(), QStringList("Program"));
    QVERIFY(read(path).uiTheme().isEmpty());
}

void TestImportExport::aFileOfAnotherKindCannotBeMerged()
{
    const QString path = write("file.json", "no JSON");
    answering({[](QWidget &window) {
                  QCOMPARE(buttonsOf(window), QStringList({"Overwrite", "Rename", "Cancel"}));
                  QTest::keyClick(&window, Qt::Key_Return);  // never overwrites
              }},
              [this] { m_window->exportButton()->click(); });
    QFile left(path);
    QVERIFY(left.open(QIODevice::ReadOnly));
    QCOMPARE(left.readAll(), QByteArray("no JSON"));
}

QTEST_MAIN(TestImportExport)
#include "test_import_export.moc"
