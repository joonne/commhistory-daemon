/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef SENDERNICKNAME_H
#define SENDERNICKNAME_H

#include <CommHistory/Event>

namespace RTComLogger {

// The event with the name its sender wrote under (Telepathy's sender-nickname
// header), kept as the extra property "senderNickname" for views to show.
// A blank name is none.
CommHistory::Event withSenderNickname(CommHistory::Event event, const QString &nickname);

} // namespace RTComLogger

#endif
