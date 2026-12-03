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

#include "groupmatch.h"

namespace RTComLogger {

int findChannelGroup(const QList<CommHistory::Group> &groups,
                     const CommHistory::Recipient &target,
                     bool room)
{
    for (int i = 0; i < groups.count(); ++i) {
        const CommHistory::Group &group = groups.at(i);
        if (!group.isValid() || !group.recipients().containsMatch(target))
            continue;
        // Room groups also list everyone who has written there
        if (room ? group.chatType() == CommHistory::Group::ChatTypeRoom
                 : group.recipients().count() == 1)
            return i;
    }
    return -1;
}

CommHistory::Group roomConversation(const QString &localUid, const QString &room,
                                    const QString &title)
{
    CommHistory::Group group;
    group.setLocalUid(localUid);
    group.setRecipients(CommHistory::Recipient(localUid, room));
    group.setChatType(CommHistory::Group::ChatTypeRoom);
    group.setChatName(title);
    return group;
}

} // namespace RTComLogger
