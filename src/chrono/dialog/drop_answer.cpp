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

#include "chrono/dialog/drop_answer.h"

#include <QCoreApplication>
#include <QDrag>
#include <QDropEvent>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QLocalSocket>
#include <QMimeData>
#include <QPainter>
#include <QPixmap>
#include <QPointer>
#include <QTimer>
#include <QUuid>

// --- Version ------------------------------------------------------------
// drop_answer.cpp 5.1.79

// --- Version history ----------------------------------------------------
// v5.1.79: New: a drop is refused in one general way, and the sending program is told (D-074)

namespace {

constexpr int longestWait = 3000;  // milliseconds, for a receiver that is busy
constexpr int grace = 200;         // for the last words that are still on their way
constexpr int longestConnect = 500;

QString answerType()
{
    return QStringLiteral("application/x-chrono-drop-answer");
}

// To the sender of the drag that is over this program now.
QPointer<QLocalSocket>& sender()
{
    static QPointer<QLocalSocket> connection;
    return connection;
}

void say(const char* word)
{
    if (sender() != nullptr) {
        sender()->write(word);
        sender()->write("\n");
        sender()->flush();
    }
}

QPixmap forbiddenSign()
{
    QPixmap sign = QDrag(qApp).dragCursor(Qt::IgnoreAction);
    if (!sign.isNull())
        return sign;
    sign = QPixmap(24, 24);
    sign.fill(Qt::transparent);
    QPainter painter(&sign);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(Qt::red, 3));
    painter.drawEllipse(QPointF(12, 12), 9, 9);
    painter.drawLine(QPointF(6, 6), QPointF(18, 18));
    return sign;
}

} // namespace

// --- The receiver ---------------------------------------------------------

bool chrono::drop_answer::isCarried(const QMimeData* data)
{
    return data != nullptr && data->hasFormat(answerType());
}

void chrono::drop_answer::noticed(const QMimeData* data)
{
    if (!isCarried(data))
        return;
    const QString server = QString::fromUtf8(data->data(answerType()));
    if (sender() == nullptr || sender()->serverName() != server || sender()->state() != QLocalSocket::ConnectedState) {
        sender() = new QLocalSocket(qApp);
        QObject::connect(sender(), &QLocalSocket::disconnected, sender(), &QObject::deleteLater);
        sender()->connectToServer(server);
        sender()->waitForConnected(longestConnect);
    }
    say("over");
}

void chrono::drop_answer::left()
{
    say("left");
}

void chrono::drop_answer::refuse(QDropEvent* event)
{
    if (!isCarried(event->mimeData()) || !event->possibleActions().testFlag(CDropSender::refusal)) {
        event->setDropAction(Qt::IgnoreAction);
        event->ignore();
        return;
    }
    // Refused by Ignore, the drop would never be delivered, and the sender would hear nothing.
    event->setDropAction(CDropSender::refusal);
    event->accept();
    if (event->type() == QEvent::Drop)
        say("refused");
}

void chrono::drop_answer::take(QDropEvent* event, const std::function<void()>& keep)
{
    if (!isCarried(event->mimeData()) || sender() == nullptr) {
        keep();
        return;
    }
    QObject::connect(sender(), &QLocalSocket::readyRead, sender(), [from = sender().data(), keep] {
        if (from->readAll().contains("yours"))
            keep();
    });
    say("taken");
}

// --- The sender -----------------------------------------------------------

CDropSender::CDropSender()
{
    m_server.setSocketOptions(QLocalServer::UserAccessOption);
    m_server.listen(QStringLiteral("chrono-drop-") + QUuid::createUuid().toString(QUuid::WithoutBraces));
    connect(&m_server, &QLocalServer::newConnection, this, &CDropSender::listen);
}

void CDropSender::attach(QDrag* drag)
{
    drag->mimeData()->setData(answerType(), m_server.serverName().toUtf8());
    drag->setDragCursor(forbiddenSign(), refusal);
}

void CDropSender::listen()
{
    while (QLocalSocket* receiver = m_server.nextPendingConnection()) {
        const auto read = [this, receiver] {
            while (receiver->canReadLine()) {
                const QByteArray word = receiver->readLine().trimmed();
                m_over.removeAll(receiver);
                if (word == "over")
                    m_over.append(receiver);
                m_isTaken = m_isTaken || word == "taken";
                m_isRefused = m_isRefused || word == "refused";
                if (word == "taken") {
                    receiver->write("yours\n");
                    receiver->flush();
                }
            }
        };
        connect(receiver, &QLocalSocket::readyRead, this, read);
        connect(receiver, &QLocalSocket::disconnected, this, [this, receiver] { m_over.removeAll(receiver); });
        read();
    }
}

CDropSender::Result CDropSender::result(Qt::DropAction reported)
{
    QElapsedTimer waited;
    waited.start();
    while (!m_isTaken && !m_isRefused && waited.elapsed() < (reported != Qt::IgnoreAction || !m_over.isEmpty() ? longestWait : grace)) {
        QEventLoop loop;
        QTimer::singleShot(20, &loop, &QEventLoop::quit);
        loop.exec();
    }
    m_server.close();
    // Closing the connections would still call back into what is already gone.
    for (QLocalSocket* each : m_server.findChildren<QLocalSocket*>())
        each->disconnect(this);
    if (m_isTaken)
        return Result::Taken;
    return m_isRefused || reported != Qt::IgnoreAction ? Result::Refused : Result::Nobody;
}
