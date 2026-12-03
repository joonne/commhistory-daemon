/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "historyservice.h"
#include "groupmatch.h"

#include <CommHistory/databaseio.h>
#include <CommHistory/groupmodel.h>
#include <CommHistory/recipient.h>

#include <QDBusConnection>

namespace RTComLogger {

HistoryService::HistoryService(QObject *parent)
    : QObject(parent)
{
    QDBusConnection::sessionBus().registerObject(
        QStringLiteral("/io/github/sailfish_telepathy/History"), this,
        QDBusConnection::ExportAllSlots);
}

int HistoryService::EnsureRoom(const QString &localUid, const QString &room, const QString &title)
{
    const QString accounts = QStringLiteral("/org/freedesktop/Telepathy/Account/");
    if (!localUid.startsWith(accounts) || localUid.startsWith(accounts + QStringLiteral("ring/"))
        || room.isEmpty())
        return -1;

    QList<CommHistory::Group> groups;
    if (!CommHistory::DatabaseIO::instance()->getGroups(localUid, room, groups))
        return -1;
    const int known = findChannelGroup(groups, CommHistory::Recipient(localUid, room), true);
    if (known >= 0)
        return groups.at(known).id();

    CommHistory::GroupModel model;
    CommHistory::Group conversation = roomConversation(localUid, room, title);
    return model.addGroup(conversation) ? conversation.id() : -1;
}

} // namespace RTComLogger
