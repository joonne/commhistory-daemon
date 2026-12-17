/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef READANNOUNCER_H
#define READANNOUNCER_H

#include <CommHistory/Group>

#include <QHash>
#include <QObject>
#include <QString>

namespace RTComLogger {

// Tells instant messaging connection managers when the user has read a
// conversation, so that they can tell the sender: the D-Bus signal
// io.github.sailfish_telepathy.History.ConversationRead(localUid, remoteUid,
// token of the latest received message) on the session bus. Also the other
// way: a chat read on another device is marked read here, up to the message
// with the token a connection manager gives in the signal
// io.github.sailfish_telepathy.Read.ReadElsewhere(token), on any object path
// (telepathy-haze also gives it as io.github.sailfish_telepathy.Haze.Read).
class ReadAnnouncer : public QObject
{
    Q_OBJECT

public:
    explicit ReadAnnouncer(QObject *parent = nullptr);

private Q_SLOTS:
    void onGroupsUpdatedFull(const QList<CommHistory::Group> &groups);
    // The user read the chat on another device up to the message with this
    // token.
    void onReadElsewhere(const QString &token);
    // telepathy-haze: the message with this token was deleted for everyone.
    void onMessageDeleted(const QString &token);

private:
    // The token last announced, by conversation.
    QHash<int, QString> m_announced;
};

} // namespace RTComLogger

#endif
