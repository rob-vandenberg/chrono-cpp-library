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

#include "window_manager.h"

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#include <QDBusUnixFileDescriptor>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTemporaryFile>
#include <QTest>
#include <QThread>
#include <QWidget>

#include <unistd.h>

// --- Version ------------------------------------------------------------
// window_manager.cpp 6.0.82

// --- Version history ----------------------------------------------------
// v6.0.82: Initial release: what KWin really gives a window (D-075)

namespace {

const QString kwin = QStringLiteral("org.kde.KWin");

// KWin's script calls this over the bus.
class Listener : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "chrono.test.Listener")

public slots:
    void tell(const QString& windows) { answer = windows; }

public:
    QString answer;
};

// Every window, as KWin has it, from the back to the front; the one with the title `toFront` first comes to the front.
QJsonArray windowsOfKwin(const QString& toFront = {})
{
    static Listener listener;
    QDBusConnection bus = QDBusConnection::sessionBus();
    static const bool isListening = bus.registerObject(QStringLiteral("/listener"), &listener, QDBusConnection::ExportAllSlots);
    if (!isListening)
        return {};
    listener.answer.clear();
    QTemporaryFile script;
    if (!script.open())
        return {};
    script.write(QStringLiteral(R"(
const all = [];
const wanted = workspace.stackingOrder.find(each => each.caption === "%2" && "%2" !== "");
if (wanted) workspace.activeWindow = wanted;
for (const each of workspace.stackingOrder) {
    if (!each.normalWindow && !each.dialog && !each.utility) continue;
    const box = area => [area.x, area.y, area.width, area.height].map(Math.round);
    all.push({pid: each.pid, minimized: each.minimized || each.hidden, caption: each.caption, id: String(each.internalId), minimize: each.minimizable, maximize: each.maximizable,
              close: each.closeable, frame: box(each.frameGeometry), contents: box(each.clientGeometry)});
}
callDBus("%1", "/listener", "chrono.test.Listener", "tell", JSON.stringify(all));
)").arg(bus.baseService(), toFront).toUtf8());
    script.close();
    static int count = 0;
    const QString name = QStringLiteral("chrono-test-%1").arg(++count);
    QDBusInterface scripting(kwin, QStringLiteral("/Scripting"), QStringLiteral("org.kde.kwin.Scripting"));
    const QDBusReply<int> id = scripting.call(QStringLiteral("loadScript"), script.fileName(), name);
    if (!id.isValid())
        return {};
    QDBusInterface(kwin, QStringLiteral("/Scripting/Script%1").arg(id.value()), QStringLiteral("org.kde.kwin.Script")).call(QStringLiteral("run"));
    (void)QTest::qWaitFor([] { return !listener.answer.isEmpty(); }, 3000);
    scripting.call(QStringLiteral("unloadScript"), name);
    return QJsonDocument::fromJson(listener.answer.toUtf8()).array();
}

// Qt can put the program's name behind the title.
QJsonObject found(const QWidget* window)
{
    for (const QJsonValue& each : windowsOfKwin()) {
        if (each[QStringLiteral("pid")].toInteger() == QCoreApplication::applicationPid()
            && each[QStringLiteral("caption")].toString().startsWith(window->windowTitle()))
            return each.toObject();
    }
    return {};
}

QRect area(const QJsonValue& numbers)
{
    return {numbers[0].toInt(), numbers[1].toInt(), numbers[2].toInt(), numbers[3].toInt()};
}

} // namespace

std::optional<TitleBar> window_manager::titleBarOf(QWidget* window)
{
    QJsonObject last;
    // The answer counts once two in a row are the same: the window is where it stays then.
    for (int turn = 0; turn < 20; ++turn) {
        const QJsonObject now = found(window);
        if (!now.isEmpty() && now == last) {
            return TitleBar{now[u"minimize"].toBool(), now[u"maximize"].toBool(), now[u"close"].toBool(), area(now[u"frame"]),
                            area(now[u"contents"]), now[u"caption"].toString()};
        }
        last = now;
        QTest::qWait(100);
    }
    return std::nullopt;
}

QImage window_manager::pictureOf(QWidget* window)
{
    const QJsonObject shown = found(window);
    int ends[2];
    if (shown.isEmpty() || pipe(ends) != 0)
        return {};
    QDBusMessage ask = QDBusMessage::createMethodCall(kwin, QStringLiteral("/org/kde/KWin/ScreenShot2"), QStringLiteral("org.kde.KWin.ScreenShot2"),
                                                      QStringLiteral("CaptureWindow"));
    ask << shown[u"id"].toString() << QVariantMap{{QStringLiteral("include-decoration"), true}, {QStringLiteral("include-shadow"), false}}
        << QVariant::fromValue(QDBusUnixFileDescriptor(ends[1]));
    const QDBusReply<QVariantMap> about = QDBusConnection::sessionBus().call(ask, QDBus::BlockWithGui, 5000);
    ask = {};
    close(ends[1]);
    QByteArray pixels;
    if (about.isValid()) {
        char part[65536];
        for (ssize_t got = read(ends[0], part, sizeof part); got > 0; got = read(ends[0], part, sizeof part))
            pixels.append(part, got);
    } else {
        qWarning("No picture: %s", qPrintable(about.error().message()));
    }
    close(ends[0]);
    if (pixels.isEmpty())
        return {};
    const QVariantMap values = about.value();
    return QImage(reinterpret_cast<const uchar*>(pixels.constData()), values.value(QStringLiteral("width")).toInt(),
                  values.value(QStringLiteral("height")).toInt(), values.value(QStringLiteral("stride")).toInt(),
                  QImage::Format(values.value(QStringLiteral("format")).toInt()))
        .copy();
}

QStringList window_manager::stack()
{
    QStringList titles;
    for (const QJsonValue& each : windowsOfKwin()) {
        if (!each[QStringLiteral("minimized")].toBool())
            titles += each[QStringLiteral("caption")].toString();
    }
    return titles;
}

void window_manager::bringToFront(const QWidget* window)
{
    windowsOfKwin(window->windowTitle());
}

QString window_manager::propertiesOf(QWidget* window)
{
    QProcess xprop;
    xprop.start(QStringLiteral("xprop"), {QStringLiteral("-id"), QString::number(window->winId()), QStringLiteral("_MOTIF_WM_HINTS"),
                                          QStringLiteral("_NET_WM_ALLOWED_ACTIONS")});
    xprop.waitForFinished(5000);
    return QString::fromUtf8(xprop.readAllStandardOutput());
}

#include "window_manager.moc"
