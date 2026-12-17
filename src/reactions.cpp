/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "reactions.h"
#include "locstrings.h"

#include <QJsonDocument>
#include <QJsonObject>

namespace RTComLogger {

namespace {
const QString REACTIONS = QStringLiteral("reactions");
const QString REACTION_TO = QStringLiteral("x-reaction-to");
const QString REACTION = QStringLiteral("x-reaction");

QString headerText(const Tp::MessagePart &header, const QString &key)
{
    return header.value(key).variant().toString();
}
}

Reaction reactionOf(const Tp::MessagePart &header)
{
    return Reaction{headerText(header, REACTION_TO), headerText(header, REACTION)};
}

CommHistory::Event reactedTo(CommHistory::Event target, const QString &reactor,
                             const QString &emoji)
{
    QJsonObject reactions = QJsonDocument::fromJson(
        target.extraProperty(REACTIONS).toString().toUtf8()).object();
    if (emoji.isEmpty())
        reactions.remove(reactor);
    else
        reactions.insert(reactor, emoji);
    if (reactions.isEmpty())
        target.removeExtraProperty(REACTIONS);
    else
        target.setExtraProperty(REACTIONS,
                                QString::fromUtf8(QJsonDocument(reactions).toJson(QJsonDocument::Compact)));
    return target;
}

QString quoteOf(const QString &text)
{
    constexpr int Longest = 30;
    QStringList lines = text.split(QLatin1Char('\n'));
    while (!lines.isEmpty() && lines.first().startsWith(QLatin1String("> ")))
        lines.removeFirst();
    const QString line = lines.join(QLatin1Char(' ')).simplified();
    return line.size() > Longest ? line.left(Longest) + QChar(0x2026) : line;
}

bool addsLine(const Reaction &reaction, bool ours, bool linesWanted)
{
    return linesWanted && !ours && !reaction.emoji.isEmpty();
}

QString reactionLine(const QString &emoji, const CommHistory::Event &target)
{
    return target.isValid() ? txt_qtn_msg_reacted_to(emoji, quoteOf(target.freeText()))
                            : txt_qtn_msg_reacted(emoji);
}

} // namespace RTComLogger
