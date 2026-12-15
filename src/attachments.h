/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef ATTACHMENTS_H
#define ATTACHMENTS_H

#include <QByteArray>
#include <QList>
#include <QString>

#include <CommHistory/MessagePart>
#include <TelepathyQt/Types>

namespace RTComLogger {

// A file sent with a message: a Telepathy message part whose content is bytes.
struct Attachment
{
    QString identifier;
    QString contentType;
    QByteArray content;
};

// The files sent with a message, from its parts (the first is its header).
QList<Attachment> attachmentsOf(const Tp::MessagePartList &parts);

// Keeps each file in the message's folder (made when missing), as an MMS
// message's parts are kept, and gives the message parts naming them.
QList<CommHistory::MessagePart> storedAttachments(const QString &folder,
                                                  const QList<Attachment> &attachments);

} // namespace RTComLogger

#endif
