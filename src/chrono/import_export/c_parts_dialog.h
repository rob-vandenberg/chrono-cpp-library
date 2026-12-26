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

#include "chrono/dialog/c_dialog_window.h"
#include "chrono/import_export/export_file.h"

#include <QList>
#include <QString>

#include <functional>
#include <utility>

// --- Version ------------------------------------------------------------
// c_parts_dialog.h 7.1.105

// --- Version history ----------------------------------------------------
// v7.1.105: Activate theme after import, from the File menu
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: one import and one export for every Chrono program (D-085)

class QCheckBox;
class QPushButton;

// The window of Import and that of Export: a tick box for each part, and a button that does it. The button is gray while nothing is ticked.
class CPartsDialog : public CDialogWindow
{
    Q_OBJECT

public:
    struct Texts {
        QString title;
        QString sentence;  // above the tick boxes
        QString below;     // below them; empty: nothing
        QString action;    // on the button
    };
    struct Part {
        chrono::FilePart part;
        QString name;
        bool isTicked;
    };

    // With `themes`, those of the parts that are themes, there is a tick box "Activate theme after import" below the parts, ticked. It is gray while none of
    // them is ticked.
    CPartsDialog(const Texts &texts, const QList<Part> &parts, QWidget *parent, const QList<chrono::FilePart> &themes = {});
    // What the button does; the window stays open when it gives false.
    void setAction(std::function<bool()> action) { m_action = std::move(action); }
    // Shows a tick box "Preview" beside the buttons, for the themes. `show` gets those to show now, each time that this changes; none once the
    // action starts, and again when the window stays open after it. Who calls exec() ends the preview after it. The tick box is gray like the other one.
    void setPreview(bool isOn, std::function<void(const QList<chrono::FilePart> &parts)> show);
    // Null without themes.
    QCheckBox *activateBox() const { return m_activate; }
    bool isActivating() const;
    // Null without a preview.
    QCheckBox *previewBox() const { return m_preview; }

    QList<chrono::FilePart> chosen() const;
    // Null when the part isn't offered.
    QCheckBox *box(chrono::FilePart part) const;
    QPushButton *actionButton() const { return m_button; }

protected:
    void accept() override;

private:
    QList<chrono::FilePart> chosenThemes() const;
    void showPreview();
    std::function<bool()> m_action;
    std::function<void(const QList<chrono::FilePart> &parts)> m_show;
    QList<chrono::FilePart> m_themes;
    QCheckBox *m_activate = nullptr;
    QCheckBox *m_preview = nullptr;
    QList<std::pair<chrono::FilePart, QCheckBox *>> m_boxes;
    QPushButton *m_button = nullptr;
};
