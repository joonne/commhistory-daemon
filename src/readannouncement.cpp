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

namespace RTComLogger {

bool announcesRead(const CommHistory::Group &group)
{
    const QString accounts = QStringLiteral("/org/freedesktop/Telepathy/Account/");
    const QString phone = accounts + QStringLiteral("ring/");
    const QString account = group.localUid();
    return account.startsWith(accounts) && !account.startsWith(phone)
        && group.unreadMessages() == 0;
}

QString latestReadToken(const QList<CommHistory::Event> &events)
{
    const CommHistory::Event *latest = nullptr;
    for (const CommHistory::Event &event : events) {
        if (event.direction() != CommHistory::Event::Inbound || event.messageToken().isEmpty())
            continue;
        if (!latest || event.startTime() > latest->startTime())
            latest = &event;
    }
    return latest ? latest->messageToken() : QString();
}

QList<int> readUpTo(const QList<CommHistory::Event> &events, const CommHistory::Event &lastRead)
{
    QList<int> ids;
    for (const CommHistory::Event &event : events) {
        if (event.direction() == CommHistory::Event::Inbound && !event.isRead()
            && event.startTime() <= lastRead.startTime())
            ids << event.id();
    }
    return ids;
}

} // namespace RTComLogger
