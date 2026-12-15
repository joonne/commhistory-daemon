/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "attachments.h"

#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QSet>

namespace RTComLogger {

namespace {

// The identifier's last name, without leading dots, so the file stays in its
// folder; the attachment's place in the message when nothing is left.
QString fileName(const QString &identifier, int place)
{
    QString name = identifier.section(QRegularExpression(QStringLiteral("[/\\\\]")), -1);
    while (name.startsWith(QLatin1Char('.')))
        name.remove(0, 1);
    return name.isEmpty() ? QStringLiteral("part%1").arg(place) : name;
}

} // namespace

QList<Attachment> attachmentsOf(const Tp::MessagePartList &parts)
{
    QList<Attachment> attachments;
    for (int i = 1; i < parts.size(); ++i) {
        const QVariant content = parts[i].value(QStringLiteral("content")).variant();
        if (content.type() != QVariant::ByteArray)
            continue;
        Attachment attachment;
        attachment.identifier = parts[i].value(QStringLiteral("identifier")).variant().toString();
        attachment.contentType = parts[i].value(QStringLiteral("content-type")).variant().toString();
        attachment.content = content.toByteArray();
        attachments << attachment;
    }
    return attachments;
}

QList<CommHistory::MessagePart> storedAttachments(const QString &folder,
                                                  const QList<Attachment> &attachments)
{
    QList<CommHistory::MessagePart> parts;
    QSet<QString> taken;
    QDir().mkpath(folder);
    for (int i = 0; i < attachments.size(); ++i) {
        const Attachment &attachment = attachments[i];
        QString name = fileName(attachment.identifier, i + 1);
        if (taken.contains(name))
            name = QStringLiteral("%1-%2").arg(i + 1).arg(name);
        taken << name;
        const QString path = folder + name;
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(attachment.content) != attachment.content.size())
            continue;
        CommHistory::MessagePart part;
        part.setContentId(name);
        part.setContentType(attachment.contentType);
        part.setPath(path);
        parts << part;
    }
    return parts;
}

} // namespace RTComLogger
