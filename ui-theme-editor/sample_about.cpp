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

#include "sample_about.h"

#include "element_roles.h"
#include "sample_dialog.h"

#include "chrono/about_box/c_about_box.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"

#include <QIcon>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPointer>

// --- Version ------------------------------------------------------------
// sample_about.cpp 3.1.49

// --- Version history ----------------------------------------------------
// v3.1.49: New: the sample About window (D-038)

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::coloursOf;
using chrono::toolbarIconIn;

namespace {

CAboutBox::Program editor()
{
    CAboutBox::Program program;
    program.displayName = QStringLiteral("Chrono UI Theme Editor");
    program.version = QStringLiteral(UI_THEME_EDITOR_VERSION);
    program.firstReleaseYear = 2026;
    program.repositoryUrl = QStringLiteral("https://github.com/rob-vandenberg/chrono-cpp-library");
    program.licenseFile = QStringLiteral(":/ui-theme-editor/LICENSE");
    return program;
}

// The About window with the information icon, until the editor has an icon of its own; in the colours being edited.
class SampleAboutBox : public SampleDialog<CAboutBox>
{
public:
    explicit SampleAboutBox(QWidget* window)
        : SampleDialog<CAboutBox>(window, withIcon(window))
        , m_iconColour(coloursOf(window).base(BaseColour::Information))
    {
        for (QLabel* label : findChildren<QLabel*>()) {
            label->setOpenExternalLinks(false);
            if (!label->pixmap().isNull())
                label->setObjectName(QStringLiteral("sampleAboutIcon"));
        }
        // The licence text paints itself: a click on it, or on its frame, shows the colours of the field.
        giveColourRoles(findChild<QPlainTextEdit*>()->parentWidget(),
                        {ColourRole::FieldBackground, ColourRole::FieldText, ColourRole::GroupBorder},
                        QStringLiteral("License field"));
    }

protected:
    bool event(QEvent* event) override
    {
        // The icon is a picture: drawn again when its colour was edited.
        if (event->type() == QEvent::Paint && coloursOf(this).base(BaseColour::Information) != m_iconColour) {
            m_iconColour = coloursOf(this).base(BaseColour::Information);
            auto* icon = findChild<QLabel*>(QStringLiteral("sampleAboutIcon"));
            icon->setPixmap(iconIn(m_iconColour).pixmap(icon->size(), devicePixelRatioF()));
        }
        return SampleDialog<CAboutBox>::event(event);
    }

private:
    static QIcon iconIn(const QColor& colour) { return toolbarIconIn(QStringLiteral("message-information"), colour); }
    static CAboutBox::Program withIcon(const QWidget* window)
    {
        CAboutBox::Program program = editor();
        program.icon = iconIn(coloursOf(window).base(BaseColour::Information));
        return program;
    }

    QColor m_iconColour;
};

} // namespace

void showSampleAbout(QWidget* window)
{
    auto* box = window->findChild<CAboutBox*>(QStringLiteral("sampleAbout"), Qt::FindDirectChildrenOnly);
    if (box == nullptr) {
        CAboutBox::setScaling([](int pixels) { return chrono::scaledSize(pixels); });
        // The frame of the licence, in the colours of the sample window.
        const QPointer<QWidget> owner(window);
        CAboutBox::setFrameColour([owner] { return coloursOf(owner).colour(ColourRole::GroupBorder); });
        box = new SampleAboutBox(window);
        box->setObjectName(QStringLiteral("sampleAbout"));
        chrono::whenScaled(box, [box] { box->rescale(); });
        box->show();
    }
    box->raise();
    box->activateWindow();
}
