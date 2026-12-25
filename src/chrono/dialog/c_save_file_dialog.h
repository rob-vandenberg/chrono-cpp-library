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

#pragma once

#include <QFileDialog>

#include <functional>
#include <utility>

// --- Version ------------------------------------------------------------
// c_save_file_dialog.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.96: A name that no file can have is refused in the window for saving
// v5.1.80: New: Qt's window for saving, with our own question about a file that exists (D-073)

// Qt's window for saving a file. Qt asks by itself whether a file may be replaced, with a box that is modal for Qt: the
// program's other windows then can't refuse a drop, and the box looks like no other of the program. This one asks the same,
// at the same moment, with a CDialogBox, and first whether a file of this system can have the name. No goes back to the window, with the name still in it. Shown with
// CWindowBlocker::ask(&dialog).
class CSaveFileDialog : public QFileDialog
{
    Q_OBJECT

public:
    explicit CSaveFileDialog(QWidget* parent, const QString& title);

    // What happens with a file that is there already: it is taken, the window stays open for another name, or it closes without a file.
    enum class Answer { Replace, Stay, Leave };
    using Question = std::function<Answer(const QString& path, QWidget* over)>;
    // Another question than whether the file may be replaced.
    void setQuestion(Question question) { m_question = std::move(question); }

protected:
    void done(int result) override;

private:
    Question m_question;
};
