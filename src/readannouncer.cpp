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
#include "notificationmanager.h"
#include "supersede.h"

#include <CommHistory/databaseio.h>
#include <CommHistory/eventmodel.h>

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
    QDBusConnection::sessionBus().connect(
        QString(), QStringLiteral("/io/github/sailfish_telepathy/Haze"),
        QStringLiteral("io.github.sailfish_telepathy.Haze.Read"), QStringLiteral("ReadElsewhere"),
        this, SLOT(onReadElsewhere(QString)));
    // Any connection manager, on any object path of its own.
    QDBusConnection::sessionBus().connect(
        QString(), QString(), QStringLiteral("io.github.sailfish_telepathy.Read"),
        QStringLiteral("ReadElsewhere"), this, SLOT(onReadElsewhere(QString)));
    QDBusConnection::sessionBus().connect(
        QString(), QStringLiteral("/io/github/sailfish_telepathy/Haze"),
        QStringLiteral("io.github.sailfish_telepathy.Haze.History"), QStringLiteral("MessageDeleted"),
        this, SLOT(onMessageDeleted(QString)));
}

void ReadAnnouncer::onMessageDeleted(const QString &token)
{
    CommHistory::Event event;
    if (!CommHistory::DatabaseIO::instance()->getEventByMessageToken(token, event)
        || !removableByToken(event))
        return;
    CommHistory::EventModel model;
    model.deleteEvent(event.id());
}

void ReadAnnouncer::onReadElsewhere(const QString &token)
{
    CommHistory::Event lastRead;
    if (!CommHistory::DatabaseIO::instance()->getEventByMessageToken(token, lastRead)
        || !lastRead.isValid() || lastRead.type() != CommHistory::Event::IMEvent)
        return;
    CommHistory::ConversationModel model;
    model.setQueryMode(CommHistory::EventModel::SyncQuery);
    model.setResolveContacts(CommHistory::EventModel::DoNotResolve);
    model.setLimit(200);
    if (!model.getEvents(lastRead.groupId()))
        return;
    QList<CommHistory::Event> events;
    for (int row = 0; row < model.rowCount(); ++row)
        events << model.event(row);
    const QList<int> ids = readUpTo(events, lastRead);
    if (ids.isEmpty())
        return;

    QList<CommHistory::Event> read;
    bool unreadLeft = false;
    for (CommHistory::Event event : events) {
        if (ids.contains(event.id())) {
            event.setIsRead(true);
            read << event;
        } else if (event.direction() == CommHistory::Event::Inbound && !event.isRead()) {
            unreadLeft = true;
        }
    }
    CommHistory::EventModel changes;
    if (!changes.modifyEvents(read))
        return;
    CommHistory::Group group;
    if (!unreadLeft && CommHistory::DatabaseIO::instance()->getGroup(lastRead.groupId(), group)
        && !group.recipients().isEmpty())
        NotificationManager::instance()->removeConversationNotifications(
            group.recipients().value(0), group.chatType());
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
