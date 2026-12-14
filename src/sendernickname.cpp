/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "sendernickname.h"

namespace RTComLogger {

CommHistory::Event withSenderNickname(CommHistory::Event event, const QString &nickname)
{
    const QString name = nickname.trimmed();
    if (!name.isEmpty())
        event.setExtraProperty(QStringLiteral("senderNickname"), name);
    return event;
}

} // namespace RTComLogger
