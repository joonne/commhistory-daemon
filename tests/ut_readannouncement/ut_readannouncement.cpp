/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "readannouncement.h"

#include <QtTest>

using namespace CommHistory;
using RTComLogger::announcesRead;
using RTComLogger::latestReadToken;
using RTComLogger::readUpTo;

namespace {

const QString Telegram = QStringLiteral("/org/freedesktop/Telepathy/Account/haze/telegram_tdlib/telegram_1");

Group conversation(const QString &account, int unread)
{
    Group group;
    group.setId(1);
    group.setLocalUid(account);
    group.setRecipients(RecipientList::fromUids(account, QStringList() << QStringLiteral("42")));
    group.setUnreadMessages(unread);
    return group;
}

Event message(int id, Event::EventDirection direction, const QString &token, qint64 at)
{
    Event event;
    event.setId(id);
    event.setDirection(direction);
    event.setMessageToken(token);
    event.setStartTime(QDateTime::fromMSecsSinceEpoch(at));
    return event;
}

} // namespace

class Ut_ReadAnnouncement : public QObject
{
    Q_OBJECT

private slots:
    // The connection manager hears when the user read a chat, to tell the
    // sender: once nothing in it is unread.
    void aReadImConversationIsAnnounced()
    {
        QVERIFY(announcesRead(conversation(Telegram, 0)));
    }

    void aConversationWithUnreadMessagesIsNot()
    {
        QVERIFY(!announcesRead(conversation(Telegram, 2)));
    }

    // Marking the latest message read marks the chat read up to it; our own
    // messages and ones without a token name nothing to the sender.
    void theTokenIsTheLatestReceivedMessages()
    {
        const QList<Event> events = QList<Event>()
            << message(1, Event::Inbound, QStringLiteral("42:1"), 1000)
            << message(2, Event::Inbound, QStringLiteral("42:2"), 3000)
            << message(3, Event::Outbound, QStringLiteral("42:3"), 4000)
            << message(4, Event::Inbound, QString(), 5000)
            << message(5, Event::Inbound, QStringLiteral("42:0"), 2000);

        QCOMPARE(latestReadToken(events), QStringLiteral("42:2"));
        QCOMPARE(latestReadToken(QList<Event>()), QString());
    }

    // Read on another device up to a message: it and the unread received
    // messages before it are read; later ones and our own stay as they are.
    void readElsewhereMarksReceivedMessagesUpToIt()
    {
        QList<Event> events = QList<Event>()
            << message(1, Event::Inbound, QStringLiteral("42:1"), 1000)
            << message(2, Event::Inbound, QStringLiteral("42:2"), 2000)
            << message(3, Event::Outbound, QStringLiteral("42:3"), 2500)
            << message(4, Event::Inbound, QStringLiteral("42:4"), 3000);
        events[0].setIsRead(true);

        QCOMPARE(readUpTo(events, events.at(1)), QList<int>() << 2);
    }

    // SMS has its own read reports; MMS read reports are handled elsewhere.
    void phoneNetworkConversationsAreNot()
    {
        QVERIFY(!announcesRead(conversation(QStringLiteral("/org/freedesktop/Telepathy/Account/ring/tel/account0"), 0)));
        QVERIFY(!announcesRead(conversation(QStringLiteral("not-a-telepathy-account"), 0)));
    }
};

QTEST_GUILESS_MAIN(Ut_ReadAnnouncement)
#include "ut_readannouncement.moc"
