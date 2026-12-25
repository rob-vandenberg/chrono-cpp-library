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


#include "editor_about.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"

#include <QEvent>
#include <QIcon>
#include <QLabel>
#include <QPointer>
#include <QSettings>

// --- Version ------------------------------------------------------------
// editor_about.cpp 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: Two kinds of high contrast and Custom (D-084)
// v5.1.75: The About window keeps its size and place (D-070)
// v4.0.55: Initial release: the About window of the editor (D-048)

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::coloursOf;

namespace {

const QString aboutName = QStringLiteral("editorAbout");

QIcon informationIcon(const QWidget* window)
{
    return chrono::messageIcon(chrono::MessageKind::Information, coloursOf(window));
}

// The icon is a picture: drawn again when the editor got other colours, or the window another scale.
class IconInWindowColours : public QObject
{
public:
    explicit IconInWindowColours(QLabel* icon)
        : QObject(icon)
        , m_icon(icon)
    {
        icon->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        const QColor colour = coloursOf(m_icon).base(BaseColour::Information);
        if (event->type() == QEvent::Paint && (colour != m_colour || m_icon->pixmap().cacheKey() != m_shown)) {
            m_colour = colour;
            m_icon->setPixmap(informationIcon(m_icon).pixmap(m_icon->size(), m_icon->devicePixelRatioF()));
            m_shown = m_icon->pixmap().cacheKey();
        }
        return QObject::eventFilter(watched, event);
    }

private:
    QLabel* m_icon;
    QColor m_colour;
    qint64 m_shown = 0;
};

CAboutBox* openAbout(const QWidget* editor)
{
    return editor->findChild<CAboutBox*>(aboutName, Qt::FindDirectChildrenOnly);
}

} // namespace

CAboutBox::Program editorProgram(QWidget* window)
{
    CAboutBox::Program program;
    program.displayName = QStringLiteral("Chrono UI Theme Editor");
    program.version = QStringLiteral(UI_THEME_EDITOR_VERSION);
    program.firstReleaseYear = 2026;
    program.repositoryUrl = QStringLiteral("https://github.com/rob-vandenberg/chrono-cpp-library");
    program.licenseFile = QStringLiteral(":/ui-theme-editor/LICENSE");
    // Until the editor has an icon of its own (D-038).
    program.icon = informationIcon(window);
    const QPointer<QWidget> owner(window);
    program.frameColour = [owner] { return coloursOf(owner).colour(ColourRole::GroupBorder); };
    return program;
}

void showEditorAbout(QWidget* editor, QSettings* settings)
{
    CAboutBox* box = openAbout(editor);
    if (box == nullptr) {
        CAboutBox::setScaling([](int pixels) { return chrono::scaledSize(pixels); });
        CAboutBox::Program program = editorProgram(editor);
        // The editor has no check for updates (Q77).
        program.checksForUpdate = false;
        box = new CAboutBox(program, editor);
        box->setObjectName(aboutName);
        box->setAttribute(Qt::WA_DeleteOnClose);
        for (QLabel* label : box->findChildren<QLabel*>()) {
            if (!label->pixmap().isNull())
                new IconInWindowColours(label);
        }
        chrono::whenScaled(box, [box] { box->rescale(); });
        if (settings != nullptr)
            box->keepPlace(*settings, QStringLiteral("about-window"));
        box->show();
    }
    box->raise();
    box->activateWindow();
}

void closeEditorAbout(const QWidget* editor)
{
    if (CAboutBox* box = openAbout(editor))
        box->close();
}
