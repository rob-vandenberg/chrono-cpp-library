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

#include "chrono/import_export/c_import_export.h"

#include "chrono/dialog/c_dialog_box.h"
#include "chrono/dialog/c_window_blocker.h"
#include "chrono/import_export/c_existing_file_dialog.h"
#include "chrono/import_export/c_parts_dialog.h"
#include "chrono/import_export/import_sentences.h"
#include "chrono/look/colour_table.h"
#include "chrono/look/ui_theme_file.h"
#include "chrono/look/ui_theme_json.h"
#include "chrono/look/window_place.h"
#include "chrono/vs_code_themes/vs_code_theme.h"
#include "chrono/vs_code_themes/vs_code_ui_colours.h"

#include <QCheckBox>
#include <QDate>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QJsonDocument>
#include <QSettings>
#include <QStandardPaths>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_import_export.cpp 7.1.112

// --- Version history ----------------------------------------------------
// v7.1.112: The languages that the user defines are a part of the import and the export
// v7.1.111: The windows for files are called "Import from..." and "Export to..."
// v7.1.109: Shortcut files that come with a program (D-091)
// v7.1.107: The title bar of the import dialog names the file
// v7.1.105: Activate theme after import, from the File menu
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: one import and one export for every Chrono program (D-085)

using chrono::ExportFile;
using chrono::FilePart;

namespace {

constexpr qint64 largestFile = 100 * 1024 * 1024;  // bytes; a file with many themes is a few percent of this
const QString folderKey = QStringLiteral("settings-window/last-used-folder");
const QString shortcutsFolderKey = QStringLiteral("shortcuts-window/last-used-folder");
const QString previewKey = QStringLiteral("settings-window/import-preview");
const QString importPlace = QStringLiteral("settings-window/import-place");
const QString exportPlace = QStringLiteral("settings-window/export-place");
const QString extension = QStringLiteral("json");
const QList<FilePart> allParts{FilePart::Settings, FilePart::UiTheme, FilePart::EditorThemes, FilePart::Shortcuts, FilePart::UserLanguages};
// After everything else of the window is set up: Qt gives a file window its size while it is made.
void keepFilePlace(QFileDialog &dialog, QSettings *settings, const QString &key)
{
    if (settings != nullptr)
        chrono::keepPlaceOfDialog(&dialog, *settings, key);
}

// "Import - theme.json". Qt takes "[*]" in a title as the mark of an unsaved document; twice, it is that text itself.
QString titleWithFile(const QString &title, const QString &path)
{
    return title + QStringLiteral(" - ") + QFileInfo(path).fileName().replace(QStringLiteral("[*]"), QStringLiteral("[*][*]"));
}

void tell(QWidget *over, CDialogBox::Type type, const QString &title, const QString &text)
{
    CDialogBox message(title, text, type, CDialogBox::Ok, over);
    message.setTextFormat(Qt::PlainText);
    message.ask();
}

QJsonObject written(const chrono::ColourTable &colours, const QString &program)
{
    const QByteArray text = chrono::uiThemeJson({}, colours, program, QString());
    return QJsonDocument::fromJson(text).object().value(QLatin1String(chrono::uiThemeSection)).toObject();
}

std::optional<QByteArray> contentOf(const QString &path)
{
    QFile file(path);
    // A folder or a device is no file to read.
    if (!QFileInfo(path).isFile() || !file.open(QIODevice::ReadOnly))
        return std::nullopt;
    if (file.size() > largestFile)
        return QByteArray();
    const QByteArray content = file.readAll();
    return file.error() == QFileDevice::NoError ? std::optional(content) : std::nullopt;
}

} // namespace

CImportExport::CImportExport(std::unique_ptr<CProgramParts> parts, QSettings *settings)
    : m_parts(std::move(parts))
    , m_settings(settings)
{
    m_dialogs.chooseImport = [this](QWidget *over, const QString &folder) {
        QFileDialog dialog(over, tr("Import from..."), folder, tr("Settings, themes and shortcuts (*.json *.jsonc *.xml)") + QStringLiteral(";;") + tr("All files (*)"));
        dialog.setOption(QFileDialog::DontUseNativeDialog);
        dialog.setFileMode(QFileDialog::ExistingFiles);
        keepFilePlace(dialog, m_settings, importPlace);
        return CWindowBlocker::ask(&dialog) == QDialog::Accepted ? dialog.selectedFiles() : QStringList();
    };
    m_dialogs.chooseExport = [this](QWidget *over, const QString &proposed, const CSaveFileDialog::Question &question) {
        CSaveFileDialog dialog(over, tr("Export to..."));
        dialog.setNameFilter(tr("Export files (*.json)") + QStringLiteral(";;") + tr("All files (*)"));
        dialog.setDefaultSuffix(extension);
        dialog.selectFile(proposed);
        dialog.setQuestion(question);
        keepFilePlace(dialog, m_settings, exportPlace);
        return CWindowBlocker::ask(&dialog) == QDialog::Accepted ? dialog.selectedFiles().value(0) : QString();
    };
}

CImportExport::~CImportExport() = default;

QString CImportExport::nameOf(FilePart part, bool isOne)
{
    switch (part) {
    case FilePart::Settings:
        break;
    case FilePart::UiTheme:
        return tr("User-interface theme");
    case FilePart::EditorThemes:
        return isOne ? tr("Editor theme") : tr("Editor themes");
    case FilePart::Shortcuts:
        return tr("Keyboard shortcuts");
    case FilePart::UserLanguages:
        return tr("User Defined Languages");
    }
    return tr("Settings");
}

QString CImportExport::lastFolder(const QSettings *settings)
{
    const QString kept = settings == nullptr ? QString() : settings->value(folderKey).toString();
    return !kept.isEmpty() && QFileInfo(kept).isDir() ? kept : QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
}

void CImportExport::keepFolder(QSettings *settings, const QString &folder)
{
    if (settings != nullptr)
        settings->setValue(folderKey, folder);
}

QString CImportExport::importFolder(std::optional<FilePart> own) const
{
    if (own != FilePart::Shortcuts || m_shortcutFiles.isEmpty())
        return lastFolder(m_settings);
    const QString kept = m_settings == nullptr ? QString() : m_settings->value(shortcutsFolderKey).toString();
    if (!kept.isEmpty() && QFileInfo(kept).isDir())
        return kept;
    return QFileInfo(m_shortcutFiles).isDir() ? m_shortcutFiles : lastFolder(m_settings);
}

void CImportExport::keepImportFolder(std::optional<FilePart> own, const QString &folder)
{
    if (own != FilePart::Shortcuts || m_shortcutFiles.isEmpty())
        keepFolder(m_settings, folder);
    else if (m_settings != nullptr)
        m_settings->setValue(shortcutsFolderKey, folder);
}

QString CImportExport::exportFolder() const
{
    const QString last = lastFolder(m_settings);
    const bool isOfProgram = !m_shortcutFiles.isEmpty() && QFileInfo(last) == QFileInfo(m_shortcutFiles);
    return isOfProgram ? QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) : last;
}

void CImportExport::importFiles(QWidget *over, std::optional<FilePart> own)
{
    const QStringList paths = m_dialogs.chooseImport(over, importFolder(own));
    if (paths.isEmpty())
        return;
    keepImportFolder(own, QFileInfo(paths.first()).absolutePath());
    bool hasOwn = false;
    for (const QString &path : paths) {
        if (!importFile(path, over, own, hasOwn))
            return;
    }
}

CFoundFile CImportExport::find(const QString &path) const
{
    const std::optional<QByteArray> content = contentOf(path);
    if (!content)
        return {.kind = CFoundFile::Kind::Unreadable};
    if (std::optional<CFoundFile> other = m_parts->findOther(path, *content))
        return *other;

    CFoundFile found;
    const QString name = QFileInfo(path).completeBaseName();
    if (const std::optional<chrono::VsCodeTheme> theme = chrono::vs_code_theme::in(path)) {
        found.kind = CFoundFile::Kind::VsCodeTheme;
        if (chrono::vs_code_ui_colours::areIn(*theme))
            found.content.setUiTheme(written(chrono::vs_code_ui_colours::from(*theme), m_parts->programName()));
        if (m_parts->has(FilePart::EditorThemes)) {
            if (const QJsonObject own = m_parts->editorThemeOf(*theme); !own.isEmpty())
                found.content.setEditorThemes({{name, own}});
        } else if (chrono::vs_code_theme::hasEditorColours(*theme)) {
            found.content.setEditorThemes({{name, QJsonObject()}});
        }
        return found;
    }
    if (const std::optional<ExportFile> file = ExportFile::read(*content, name)) {
        found.content = *file;
        m_parts->update(found.content);
        m_parts->leaveOutDamaged(found.content);
    }
    // A UI theme that can't be read is none; one of an older file, which is no JSON, has the same form as the others.
    QString problem;
    const std::optional<chrono::ColourTable> colours = chrono::uiThemeIn(*content, path, &problem);
    if (colours && found.content.uiTheme().isEmpty())
        found.content.setUiTheme(written(*colours, QString()));
    else if (!colours)
        found.content.setUiTheme({});
    if (!found.content.programs().isEmpty() || !found.content.uiTheme().isEmpty() || !found.content.editorThemes().isEmpty())
        found.kind = CFoundFile::Kind::ChronoFile;
    return found;
}

bool CImportExport::importFile(const QString &path, QWidget *over, std::optional<FilePart> own, bool &hasOwn)
{
    const CFoundFile file = find(path);
    const QString title = tr("Import");
    if (file.kind == CFoundFile::Kind::Unreadable) {
        tell(over, CDialogBox::Type::Critical, title, tr("The file can't be read.\n\n%1").arg(QDir::toNativeSeparators(path)));
        return true;
    }
    if (file.kind == CFoundFile::Kind::Nothing) {
        tell(over, CDialogBox::Type::Critical, title,
             tr("This file has nothing that %1 can import, or it is damaged.\n\n%2").arg(m_parts->programName(), QDir::toNativeSeparators(path)));
        return true;
    }

    const QStringList themes = file.content.editorThemes().keys();
    const auto isIn = [&](FilePart part) {
        switch (part) {
        case FilePart::Settings:
            return !file.content.settings(m_parts->programName()).isEmpty();
        case FilePart::UiTheme:
            return !file.content.uiTheme().isEmpty();
        case FilePart::EditorThemes:
            return !themes.isEmpty();
        case FilePart::Shortcuts:
            return file.shortcuts || !file.content.shortcuts(m_parts->programName()).isEmpty();
        case FilePart::UserLanguages:
            return !file.content.userLanguages(m_parts->programName()).isEmpty();
        }
        return false;
    };
    QList<CPartsDialog::Part> offered;
    for (const FilePart part : allParts) {
        if (m_parts->has(part) && isIn(part))
            offered.append({part, nameOf(part, themes.size() == 1), !own || own == part});
    }
    const QString made = import_sentences::whatItIs(file);
    const QString unusable = import_sentences::unusable(file, m_parts->programName(), m_parts->has(FilePart::EditorThemes), m_parts->has(FilePart::UserLanguages));
    if (offered.isEmpty()) {
        tell(over, CDialogBox::Type::Information, title, QStringList({made, unusable}).join(QLatin1Char(' ')).trimmed());
        return true;
    }
    // Shortcuts always show the dialog: they replace keys in use.
    if (own && own != FilePart::Shortcuts && offered.size() == 1 && offered.first().part == *own && unusable.isEmpty()) {
        CChosenParts chosen{{*own}, own, over};
        chosen.isNext = hasOwn;
        const bool isDone = import(file, chosen);
        hasOwn = hasOwn || isDone;
        return isDone;
    }
    // From a menu everything counts at once, so what comes in can be looked at first, and the user says whether it is in use afterwards. A window shows
    // its own part before Apply anyway.
    QList<FilePart> themeParts;
    for (const CPartsDialog::Part &each : std::as_const(offered)) {
        if (!own && m_parts->canPreview(each.part))
            themeParts.append(each.part);
    }
    CPartsDialog dialog({titleWithFile(title, path), tr("%1 You can import these parts:").arg(made), unusable, tr("Import")}, offered, over, themeParts);
    dialog.setAction([&] {
        CChosenParts chosen{dialog.chosen(), own, &dialog};
        chosen.isNext = hasOwn;
        if (!own)
            chosen.themes = dialog.isActivating() ? CChosenParts::Themes::Activated : CChosenParts::Themes::Added;
        const bool isDone = import(file, chosen);
        hasOwn = hasOwn || (isDone && own && dialog.chosen().contains(*own));
        return isDone;
    });
    if (themeParts.isEmpty())
        return dialog.exec() == QDialog::Accepted;
    const bool wasOn = m_settings != nullptr && m_settings->value(previewKey, false).toBool();
    dialog.setPreview(wasOn, [&](const QList<FilePart> &parts) { m_parts->preview(file, parts); });
    const bool isDone = dialog.exec() == QDialog::Accepted;
    m_parts->preview(file, {});
    if (const bool isOn = dialog.previewBox()->isChecked(); isOn != wasOn && m_settings != nullptr)
        m_settings->setValue(previewKey, isOn);
    return isDone;
}

bool CImportExport::import(CFoundFile file, const CChosenParts &chosen)
{
    if (!m_parts->prepare(file, chosen))
        return false;
    // The themes come first: the settings choose among them, and have the last word about the one in use, unless the user activates the themes. What waits
    // for Apply comes on top of what counts at once.
    QList<FilePart> order;
    for (const bool isAtOnce : {true, false}) {
        for (const FilePart part : {FilePart::UiTheme, FilePart::EditorThemes, FilePart::Settings, FilePart::Shortcuts}) {
            if (chosen.parts.contains(part) && chosen.countsAtOnce(part) == isAtOnce)
                order.append(part);
        }
    }
    QStringList failed;
    QStringList notes;
    for (const FilePart part : std::as_const(order))
        notes += m_parts->take(part, file, chosen, failed);
    if (chosen.themes == CChosenParts::Themes::Activated)
        m_parts->activate(failed);
    // Last: they can bring colors for the theme that is in use then.
    if (chosen.parts.contains(FilePart::UserLanguages))
        notes += m_parts->take(FilePart::UserLanguages, file, chosen, failed);
    if (!failed.isEmpty())
        notes.prepend(tr("Not imported:") + QLatin1Char('\n') + failed.join(QLatin1Char('\n')));
    if (!notes.isEmpty())
        tell(chosen.over, failed.isEmpty() ? CDialogBox::Type::Information : CDialogBox::Type::Critical, tr("Import"), notes.join(QStringLiteral("\n\n")));
    return true;
}

ExportFile CImportExport::exported(const QList<FilePart> &parts, QStringList &notes)
{
    ExportFile file;
    for (const FilePart part : parts) {
        if (m_parts->has(part))
            notes += m_parts->exportTo(file, part);
    }
    return file;
}

void CImportExport::exportFile(QWidget *over, std::optional<FilePart> own)
{
    QStringList unused;
    const ExportFile all = exported(allParts, unused);
    QStringList notes;
    const QString program = m_parts->programName();
    QList<CPartsDialog::Part> offered;
    const auto offer = [&](FilePart part, const QJsonObject &content) {
        if (!content.isEmpty() || own == part)
            offered.append({part, nameOf(part), !own || own == part});
        else if (!own)
            (void)exported({part}, notes);  // a part of which nothing is left, because all of it is damaged
    };
    offer(FilePart::Settings, all.settings(program));
    offer(FilePart::UiTheme, all.uiTheme());
    offer(FilePart::EditorThemes, all.editorThemes());
    offer(FilePart::Shortcuts, all.shortcuts(program));
    offer(FilePart::UserLanguages, all.userLanguages(program));
    if (own && offered.size() == 1 && offered.first().part == *own) {
        save({*own}, over);
        return;
    }
    CPartsDialog dialog({tr("Export"), tr("Choose what you want to export:"), QString(), tr("Export...")}, offered, over);
    dialog.setAction([&] { return save(dialog.chosen(), &dialog, notes); });
    dialog.exec();
}

bool CImportExport::save(const QList<FilePart> &parts, QWidget *over, QStringList notes)
{
    ExportFile file = exported(parts, notes);
    std::optional<ExportFile> present;  // to merge with
    const auto question = [&](const QString &path, QWidget *window) {
        const std::optional<QByteArray> content = contentOf(path);
        present = content ? ExportFile::read(*content, QFileInfo(path).completeBaseName()) : std::nullopt;
        if (present)
            m_parts->update(*present);
        CExistingFileDialog dialog(path, present, file, window);
        const CExistingFileDialog::Answer answer = dialog.ask();
        if (answer != CExistingFileDialog::Answer::Merge)
            present.reset();
        return answer == CExistingFileDialog::Answer::Rename   ? CSaveFileDialog::Answer::Stay
               : answer == CExistingFileDialog::Answer::Cancel ? CSaveFileDialog::Answer::Leave
                                                               : CSaveFileDialog::Answer::Replace;
    };
    //: The name of a file: program and date.
    const QString name = tr("%1 %2").arg(m_parts->programName(), QDate::currentDate().toString(Qt::ISODate));
    const QString path = m_dialogs.chooseExport(over, exportFolder() + QLatin1Char('/') + name + QLatin1Char('.') + extension, question);
    if (path.isEmpty())
        return false;
    keepFolder(m_settings, QFileInfo(path).absolutePath());
    if (present) {
        present->merge(file);
        file = *present;
    }
    if (const QString reason = file.write(path, m_parts->programName()); !reason.isEmpty()) {
        tell(over, CDialogBox::Type::Critical, tr("Export"), tr("The file can't be written.\n\n%1: %2").arg(QDir::toNativeSeparators(path), reason));
        return false;
    }
    if (!notes.isEmpty())
        tell(over, CDialogBox::Type::Information, tr("Export"), notes.join(QStringLiteral("\n\n")));
    return true;
}
