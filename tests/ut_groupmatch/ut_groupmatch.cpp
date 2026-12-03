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
#include <QtTest>

using namespace CommHistory;
using RTComLogger::findChannelGroup;
using RTComLogger::roomConversation;

namespace {

const QString Account = QStringLiteral("/org/freedesktop/Telepathy/Account/haze/telegram/a");

Group makeGroup(int id, const QStringList &remoteUids, Group::ChatType chatType)
{
    Group group;
    group.setId(id);
    group.setLocalUid(Account);
    group.setRecipients(RecipientList::fromUids(Account, remoteUids));
    group.setChatType(chatType);
    return group;
}

} // namespace

class Ut_GroupMatch : public QObject
{
    Q_OBJECT

private slots:
    void roomGroupWithSendersMatchesRoom();
    void privateChannelSkipsRoomsOfTheSender();
    void roomConversationIsMadeAsForARoomChannel();
};

void Ut_GroupMatch::roomGroupWithSendersMatchesRoom()
{
    // libcommhistory adds every sender to a room group's recipients in memory
    const QList<Group> groups {
        makeGroup(1, {"id1"}, Group::ChatTypeP2P),
        makeGroup(2, {"chat5", "id1"}, Group::ChatTypeRoom),
    };

    QCOMPARE(findChannelGroup(groups, Recipient(Account, "chat5"), true), 1);
}

void Ut_GroupMatch::privateChannelSkipsRoomsOfTheSender()
{
    const QList<Group> groups {
        makeGroup(1, {"chat5", "id1"}, Group::ChatTypeRoom),
        makeGroup(2, {"id1"}, Group::ChatTypeP2P),
    };

    QCOMPARE(findChannelGroup(groups, Recipient(Account, "id1"), false), 1);
}

// The account page opens a group before anyone wrote there: its conversation
// is made as a room channel's, so that the room channel finds it later.
void Ut_GroupMatch::roomConversationIsMadeAsForARoomChannel()
{
    Group room = roomConversation(Account, "chat5", "Choir");

    QCOMPARE(room.localUid(), Account);
    QCOMPARE(room.recipients().value(0).remoteUid(), QString("chat5"));
    QCOMPARE(room.chatType(), Group::ChatTypeRoom);
    QCOMPARE(room.chatName(), QString("Choir"));
    room.setId(7); // as stored
    QCOMPARE(findChannelGroup(QList<Group>() << room, Recipient(Account, "chat5"), true), 0);
}

QTEST_GUILESS_MAIN(Ut_GroupMatch)
#include "ut_groupmatch.moc"
