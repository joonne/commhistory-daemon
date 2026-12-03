/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
** This library is distributed in the hope that it will be useful, but
** WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
** or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public
** License for more details.
**
** You should have received a copy of the GNU Lesser General Public License
** along with this library; if not, write to the Free Software Foundation, Inc.,
** 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA
**
******************************************************************************/

#ifndef GROUPMATCH_H
#define GROUPMATCH_H

#include <CommHistory/Group>
#include <CommHistory/Recipient>
#include <QList>

namespace RTComLogger {

// Index of the group that messages of a text channel to target belong to,
// or -1 if there is none yet.
int findChannelGroup(const QList<CommHistory::Group> &groups,
                     const CommHistory::Recipient &target,
                     bool room);

// The conversation of a room before anyone wrote there, as a room channel
// would make it, so that the channel finds it (findChannelGroup) later.
CommHistory::Group roomConversation(const QString &localUid, const QString &room,
                                    const QString &title);

} // namespace RTComLogger

#endif
