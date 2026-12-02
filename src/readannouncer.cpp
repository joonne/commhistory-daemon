/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "readannouncer.h"
#include "readannouncement.h"

#include <CommHistory/ConversationModel>
#include <CommHistory/updateslistener.h>

#include <QDBusConnection>
#include <QDBusMessage>

namespace RTComLogger {

ReadAnnouncer::ReadAnnouncer(QObject *parent)
    : QObject(parent)
{
    // Messages marks a conversation read as a whole: a group update.
    auto *updates = new CommHistory::UpdatesListener(this);
    connect(updates, &CommHistory::UpdatesListener::groupsUpdatedFull,
            this, &ReadAnnouncer::onGroupsUpdatedFull);
}

void ReadAnnouncer::onGroupsUpdatedFull(const QList<CommHistory::Group> &groups)
{
    for (const CommHistory::Group &group : groups) {
        if (!announcesRead(group) || group.recipients().isEmpty())
            continue;
        CommHistory::ConversationModel model;
        model.setQueryMode(CommHistory::EventModel::SyncQuery);
        model.setResolveContacts(CommHistory::EventModel::DoNotResolve);
        model.setLimit(20);
        if (!model.getEvents(group.id()))
            continue;
        QList<CommHistory::Event> events;
        for (int row = 0; row < model.rowCount(); ++row)
            events << model.event(row);
        const QString token = latestReadToken(events);
        if (token.isEmpty() || m_announced.value(group.id()) == token)
            continue;
        m_announced.insert(group.id(), token);
        QDBusMessage signal = QDBusMessage::createSignal(
            QStringLiteral("/io/github/sailfish_telepathy/History"),
            QStringLiteral("io.github.sailfish_telepathy.History"),
            QStringLiteral("ConversationRead"));
        signal << group.localUid() << group.recipients().value(0).remoteUid() << token;
        QDBusConnection::sessionBus().send(signal);
    }
}

} // namespace RTComLogger
