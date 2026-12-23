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

#include "theme_file_dialog.h"

#include "hsv_table_file.h"
#include "chrono/look/toolbar_icon.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFileIconProvider>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>

// --- Version ------------------------------------------------------------
// theme_file_dialog.cpp 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: The theme of an application (D-082)
// v4.0.63: The icons of the list follow the colours of the editor (D-055)
// v4.0.55: The line stands above the file name, and is called Color space in both windows (D-046)
// v4.0.54: The Open window, formerly Load (D-047)
// v4.0.53: Initial release: the Load and Save windows with the choice HSV or RGB (D-046)

namespace {

// The folder, file and drive icons of the list, in the colours of the dialog's own window (D-055). An icon of the desktop's own
// theme stays. A child of the dialog that comes after its list, so the list, which asks from a thread of its own, goes first.
class FileIcons : public QObject, public QFileIconProvider
{
public:
    explicit FileIcons(QWidget* dialog)
        : QObject(dialog)
        , m_folder(iconFor(dialog, "folder"))
        , m_file(iconFor(dialog, "file"))
        , m_drive(iconFor(dialog, "drive"))
    {
    }

    QIcon icon(IconType type) const override
    {
        switch (type) {
        case Computer:
        case Network:
        case Drive: return m_drive;
        case File: return m_file;
        case Desktop:
        case Folder: return m_folder;
        default: return QFileIconProvider::icon(type);
        }
    }

    QIcon icon(const QFileInfo& info) const override
    {
        const QIcon given = QFileIconProvider::icon(info);
        if (!given.name().isEmpty())
            return given;
        return info.isRoot() ? m_drive : info.isDir() ? m_folder : m_file;
    }

private:
    static QIcon iconFor(const QWidget* dialog, const char* name)
    {
        return chrono::toolbarIconFor(dialog, chrono::ColourRole::ListRowBackground, QLatin1String(name));
    }

    QIcon m_folder;
    QIcon m_file;
    QIcon m_drive;
};

} // namespace

ThemeFileDialog::ThemeFileDialog(Purpose purpose, ColourSpace preselected, QWidget* parent)
    : QFileDialog(parent)
    , m_hsv(nullptr)
    , m_savedAs(nullptr)
{
    const bool opens = purpose == Purpose::Open;
    // The desktop's own window has no place for the line.
    setOption(QFileDialog::DontUseNativeDialog);
    setIconProvider(new FileIcons(this));
    // The editor asks about the file it really writes, which may have another ending than the name chosen.
    setOption(QFileDialog::DontConfirmOverwrite);
    setAcceptMode(opens ? QFileDialog::AcceptOpen : QFileDialog::AcceptSave);
    setFileMode(opens ? QFileDialog::ExistingFile : QFileDialog::AnyFile);
    setWindowTitle(opens ? QStringLiteral("Open a UI theme") : QStringLiteral("Save the UI theme"));
    setNameFilters({opens ? QStringLiteral("UI theme files (*.json *.xml *.ini)") : QStringLiteral("UI theme files (*.json)"),
                    QStringLiteral("All files (*)")});

    auto* line = new QWidget(this);
    auto* inLine = new QHBoxLayout(line);
    inLine->setContentsMargins(0, 0, 0, 0);
    m_hsv = new QRadioButton(colourSpaceName(ColourSpace::Hsv), line);
    m_hsv->setObjectName(QStringLiteral("chooseHsv"));
    auto* rgb = new QRadioButton(colourSpaceName(ColourSpace::Rgb), line);
    rgb->setObjectName(QStringLiteral("chooseRgb"));
    (preselected == ColourSpace::Hsv ? m_hsv : rgb)->setChecked(true);
    m_savedAs = new QLabel(line);
    m_savedAs->setObjectName(QStringLiteral("savedAs"));
    inLine->addWidget(m_hsv);
    inLine->addWidget(rgb);
    inLine->addSpacing(2 * fontMetrics().averageCharWidth());
    inLine->addWidget(m_savedAs);
    inLine->addStretch();
    placeAboveFileName(new QLabel(QStringLiteral("Color space:"), this), line);
    setTabOrder(m_hsv, rgb);
    if (opens) {
        connect(this, &QFileDialog::currentChanged, this, [this](const QString& path) {
            const std::optional<ColourSpace> savedIn = QFileInfo(path).isFile() ? spacesOf(path).savedIn : std::nullopt;
            m_savedAs->setText(savedIn ? QStringLiteral("This file was saved as %1").arg(colourSpaceName(*savedIn)) : QString());
        });
    }
}

void ThemeFileDialog::placeAboveFileName(QLabel* name, QWidget* line)
{
    auto* grid = qobject_cast<QGridLayout*>(layout());
    auto* fileName = findChild<QLineEdit*>(QStringLiteral("fileNameEdit"));
    auto* fileType = findChild<QComboBox*>(QStringLiteral("fileTypeCombo"));
    auto* buttons = findChild<QDialogButtonBox*>(QStringLiteral("buttonBox"));
    Q_ASSERT(grid != nullptr && fileName != nullptr && fileType != nullptr && buttons != nullptr);

    struct Place {
        int row;
        int column;
        int rowSpan;
        int columnSpan;
    };
    const auto placeOf = [grid](int index) {
        Place place{};
        grid->getItemPosition(index, &place.row, &place.column, &place.rowSpan, &place.columnSpan);
        return place;
    };
    // A grid cannot insert a row: what stands from the file name down moves one row down.
    const int row = placeOf(grid->indexOf(fileName)).row;
    for (int index = grid->count() - 1; index >= 0; --index) {
        const Place place = placeOf(index);
        if (place.row < row)
            continue;
        QLayoutItem* item = grid->takeAt(index);
        grid->addItem(item, place.row + 1, place.column, place.rowSpan, place.columnSpan, item->alignment());
    }
    grid->addWidget(name, row, 0);
    grid->addWidget(line, row, 1);

    // The Tab key follows the rows, and ends at the buttons.
    QWidget* above = fileName->previousInFocusChain();
    while (above->focusPolicy() == Qt::NoFocus && above != fileName)  // a label, which has no place in the Tab order
        above = above->previousInFocusChain();
    setTabOrder(above, m_hsv);
    setTabOrder(fileName, fileType);
    QWidget* before = fileType;
    for (const auto which : {QDialogButtonBox::Open, QDialogButtonBox::Save, QDialogButtonBox::Cancel}) {
        if (QPushButton* button = buttons->button(which)) {
            setTabOrder(before, button);
            before = button;
        }
    }
}

ColourSpace ThemeFileDialog::space() const
{
    return m_hsv->isChecked() ? ColourSpace::Hsv : ColourSpace::Rgb;
}

QString ThemeFileDialog::path() const
{
    return selectedFiles().value(0);
}

ApplicationFolderDialog::ApplicationFolderDialog(QWidget* parent)
    : QFileDialog(parent)
{
    // Like the other windows for files of the editor, not the desktop's own.
    setOption(QFileDialog::DontUseNativeDialog);
    setIconProvider(new FileIcons(this));
    setFileMode(QFileDialog::Directory);
    setOption(QFileDialog::ShowDirsOnly);
    setWindowTitle(QStringLiteral("Load application theme"));
}

QString ApplicationFolderDialog::folder() const
{
    return selectedFiles().value(0);
}
