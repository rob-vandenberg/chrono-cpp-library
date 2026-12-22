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

#include "editor_about.h"
#include "element_roles.h"
#include "sample_dialog.h"

#include "chrono/about_box/c_about_box.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QIcon>
#include <QLabel>
#include <QPlainTextEdit>
#include <QScreen>

// --- Version ------------------------------------------------------------
// sample_about.cpp 4.0.65

// --- Version history ----------------------------------------------------
// v4.0.65: It can stand on its own, for the button About box (D-057)
// v4.0.55: What it says comes from editor_about; its border colour is its own (D-048)
// v3.1.49: New: the sample About window (D-038)

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::coloursOf;
using chrono::toolbarIconIn;

namespace {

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
    static CAboutBox::Program withIcon(QWidget* window)
    {
        CAboutBox::Program program = editorProgram(window);
        program.icon = iconIn(coloursOf(window).base(BaseColour::Information));
        return program;
    }

    QColor m_iconColour;
};

// The one that is open, over the sample main window or on its own.
QWidget* openBox()
{
    for (QWidget* window : QApplication::topLevelWidgets()) {
        if (isSampleAbout(window) && !window->isHidden())
            return window;
    }
    return nullptr;
}

// Not shown yet. `window`: the window it belongs to, or none.
QWidget* newBox(QWidget* window)
{
    CAboutBox::setScaling([](int pixels) { return chrono::scaledSize(pixels); });
    auto* box = new SampleAboutBox(window);
    box->setObjectName(QStringLiteral("sampleAbout"));
    chrono::whenScaled(box, [box] { box->rescale(); });
    return box;
}

void toTheFront(QWidget* box)
{
    if (box->isMinimized())
        box->showNormal();
    box->show();
    box->raise();
    box->activateWindow();
}

} // namespace

void showSampleAbout(QWidget* window)
{
    QWidget* box = openBox();
    toTheFront(box != nullptr ? box : newBox(window));
}

void showSampleAboutAlone(const QWidget* editor)
{
    QWidget* box = openBox();
    // One that belongs to the sample main window makes room for one on its own, in the same place.
    QRect place;
    if (box != nullptr && box->parentWidget() != nullptr) {
        place = box->isMinimized() ? box->normalGeometry() : box->geometry();
        box->close();
        box = nullptr;
    }
    if (box == nullptr) {
        box = newBox(nullptr);
        // A factory reset ends the program without closing its windows.
        QObject::connect(qApp, &QCoreApplication::aboutToQuit, box, &QObject::deleteLater);
        if (place.isNull()) {
            box->adjustSize();
            place = QRect(QPoint(0, 0), box->size());
            place.moveCenter(editor->screen()->availableGeometry().center());
        }
        box->setGeometry(place);
    }
    toTheFront(box);
}

bool isSampleAbout(const QWidget* window)
{
    return window->isWindow() && window->objectName() == QLatin1String("sampleAbout");
}

void closeSampleAbout()
{
    if (QWidget* box = openBox())
        box->close();
}
