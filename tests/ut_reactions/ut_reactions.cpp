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

#include <QtTest>
#include <QJsonDocument>
#include <QJsonObject>

using namespace CommHistory;
using RTComLogger::Reaction;
using RTComLogger::reactedTo;
using RTComLogger::reactionOf;
using RTComLogger::reactionLine;
using RTComLogger::quoteOf;
using RTComLogger::addsLine;

namespace {

const QString REACTIONS = QStringLiteral("reactions");

QJsonObject reactionsOf(const Event &event)
{
    return QJsonDocument::fromJson(event.extraProperty(REACTIONS).toString().toUtf8()).object();
}

Tp::MessagePart header(const QVariantMap &values)
{
    Tp::MessagePart header;
    for (auto i = values.constBegin(); i != values.constEnd(); ++i)
        header[i.key()] = QDBusVariant(i.value());
    return header;
}

} // namespace

class Ut_Reactions : public QObject
{
    Q_OBJECT

private slots:
    // A reaction is kept on the message it reacts to, under its reactor.
    void aReactionIsKeptOnItsMessage()
    {
        const Event target = reactedTo(Event(), QStringLiteral("ada"), QStringLiteral("👍"));

        QCOMPARE(reactionsOf(target), QJsonObject({{QStringLiteral("ada"), QStringLiteral("👍")}}));
    }

    // Each reactor has one reaction on a message: a new one replaces theirs,
    // and leaves the others'.
    void eachReactorHasOneReaction()
    {
        Event target = reactedTo(Event(), QStringLiteral("ada"), QStringLiteral("👍"));
        target = reactedTo(target, QStringLiteral("bo"), QStringLiteral("❤️"));
        target = reactedTo(target, QStringLiteral("ada"), QStringLiteral("😂"));

        QCOMPARE(reactionsOf(target), QJsonObject({{QStringLiteral("ada"), QStringLiteral("😂")},
                                                   {QStringLiteral("bo"), QStringLiteral("❤️")}}));
    }

    // An empty emoji takes the reactor's reaction away; once none is left the
    // message has no reactions at all.
    void anEmptyEmojiTakesTheReactionAway()
    {
        Event target = reactedTo(Event(), QStringLiteral("ada"), QStringLiteral("👍"));
        target = reactedTo(target, QStringLiteral("bo"), QStringLiteral("❤️"));

        target = reactedTo(target, QStringLiteral("ada"), QString());
        QCOMPARE(reactionsOf(target), QJsonObject({{QStringLiteral("bo"), QStringLiteral("❤️")}}));

        target = reactedTo(target, QStringLiteral("bo"), QString());
        QVERIFY(!target.extraProperties().contains(REACTIONS));
    }

    // A message whose header names a message it reacts to brings a reaction.
    void theHeaderNamesTheReaction()
    {
        const Reaction reaction = reactionOf(header({{QStringLiteral("x-reaction-to"), QStringLiteral("t1")},
                                                     {QStringLiteral("x-reaction"), QStringLiteral("👍")}}));

        QCOMPARE(reaction.target, QStringLiteral("t1"));
        QCOMPARE(reaction.emoji, QStringLiteral("👍"));
    }

    // Any other message brings none.
    void otherMessagesBringNoReaction()
    {
        QVERIFY(reactionOf(header({{QStringLiteral("message-token"), QStringLiteral("t2")}})).target.isEmpty());
    }

    // A reaction's line quotes the start of its message, leaving out the
    // lines quoting an earlier message.
    void aQuoteIsTheStartOfTheMessage()
    {
        QCOMPARE(quoteOf(QStringLiteral("> earlier\nLunch   at noon?\nOr later")),
                 QStringLiteral("Lunch at noon? Or later"));
        QCOMPARE(quoteOf(QStringLiteral("A message much longer than thirty characters")),
                 QStringLiteral("A message much longer than thi\u2026"));
    }

    // The line tells the emoji and quotes the message, or tells only the
    // emoji when the message is not known.
    void aLineTellsOfTheReaction()
    {
        Event target;
        target.setId(1);
        target.setFreeText(QStringLiteral("Lunch?"));
        QCOMPARE(reactionLine(QStringLiteral("👍"), target),
                 txt_qtn_msg_reacted_to(QStringLiteral("👍"), QStringLiteral("Lunch?")));
        QCOMPARE(reactionLine(QStringLiteral("👍"), Event()), txt_qtn_msg_reacted(QStringLiteral("👍")));
    }

    // A line tells of someone else's reaction, when lines are wanted; taking
    // a reaction away, or our own, adds none.
    void aLineTellsOfOthersReactionsWhenWanted()
    {
        const Reaction thumb{QStringLiteral("t1"), QStringLiteral("👍")};
        QVERIFY(addsLine(thumb, false, true));
        QVERIFY(!addsLine(thumb, false, false));
        QVERIFY(!addsLine(thumb, true, true));
        QVERIFY(!addsLine(Reaction{QStringLiteral("t1"), QString()}, false, true));
    }
};

QTEST_GUILESS_MAIN(Ut_Reactions)
#include "ut_reactions.moc"
