/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef HISTORYSERVICE_H
#define HISTORYSERVICE_H

#include <QObject>
#include <QString>

namespace RTComLogger {

// io.github.sailfish_telepathy.History on /io/github/sailfish_telepathy/History:
// what the instant messaging account pages need from the history.
class HistoryService : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "io.github.sailfish_telepathy.History")

public:
    explicit HistoryService(QObject *parent = nullptr);

public Q_SLOTS:
    // The ID of the room's conversation, made first if the history has none,
    // so that Messages opens the room as a group before anyone wrote there;
    // -1 for an account that is not an instant messaging one.
    int EnsureRoom(const QString &localUid, const QString &room, const QString &title);
};

} // namespace RTComLogger

#endif
