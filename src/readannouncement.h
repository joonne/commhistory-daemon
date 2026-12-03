/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef READANNOUNCEMENT_H
#define READANNOUNCEMENT_H

#include <CommHistory/Event>
#include <CommHistory/Group>

#include <QList>
#include <QString>

namespace RTComLogger {

// Whether the connection manager of this conversation hears that the user
// read it: an instant messaging account with nothing left unread.
bool announcesRead(const CommHistory::Group &group);

// The token of the latest received message among the conversation's events,
// which names the read state to the sender; empty when there is none.
QString latestReadToken(const QList<CommHistory::Event> &events);

// The IDs of the unread received messages among the conversation's events
// up to and including the one read on another device.
QList<int> readUpTo(const QList<CommHistory::Event> &events, const CommHistory::Event &lastRead);

} // namespace RTComLogger

#endif
