/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef REACTIONS_H
#define REACTIONS_H

#include <CommHistory/Event>
#include <TelepathyQt/Constants>
#include <TelepathyQt/Types>

namespace RTComLogger {

// A reaction a received message brings: its header's "x-reaction-to" names
// the message reacted to by its token, "x-reaction" the emoji, empty when
// the reaction is taken away. The target is empty for any other message.
struct Reaction
{
    QString target;
    QString emoji;
};

Reaction reactionOf(const Tp::MessagePart &header);

// The message reacted to, with the reactor's emoji kept in its "reactions"
// extra property: a JSON object of each reactor's remote ID (ours under the
// account's own ID) and emoji. An empty emoji takes the reactor's reaction
// away.
CommHistory::Event reactedTo(CommHistory::Event target, const QString &reactor,
                             const QString &emoji);

} // namespace RTComLogger

#endif
