/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "supersede.h"

#include <QtTest>

using namespace CommHistory;
using RTComLogger::superseded;
using RTComLogger::removableByToken;
using RTComLogger::editStandingIn;

namespace {

Event message(const QString &text, qint64 at, bool read)
{
    Event event;
    event.setFreeText(text);
    event.setStartTime(QDateTime::fromMSecsSinceEpoch(at));
    event.setIsRead(read);
    return event;
}

} // namespace

class Ut_Supersede : public QObject
{
    Q_OBJECT

private slots:
    // A silent replacement is an edit: the message keeps its place and read
    // state, only its text changes.
    void aSilentReplacementEditsInPlace()
    {
        const Event edited = superseded(message(QStringLiteral("See you at six"), 1000, true),
                                        message(QStringLiteral("See you at seven"), 5000, false),
                                        true);

        QCOMPARE(edited.freeText(), QStringLiteral("See you at seven"));
        QCOMPARE(edited.startTime().toMSecsSinceEpoch(), qint64(1000));
        QVERIFY(edited.isRead());
    }

    // Any other replacement (as an SMS replaced by its sender) is shown as a
    // new message: the replacement's time, unread.
    void aReplacementTakesTheOriginalsPlaceAsNew()
    {
        const Event replaced = superseded(message(QStringLiteral("old"), 1000, true),
                                          message(QStringLiteral("new"), 5000, false),
                                          false);

        QCOMPARE(replaced.freeText(), QStringLiteral("new"));
        QCOMPARE(replaced.startTime().toMSecsSinceEpoch(), qint64(5000));
        QVERIFY(!replaced.isRead());
    }

    // A superseding message is an edit (Telepathy's "supersedes"): views can
    // tell the message was edited.
    void aSupersededMessageIsMarkedEdited()
    {
        const Event edited = superseded(message(QStringLiteral("See you at six"), 1000, true),
                                        message(QStringLiteral("See you at seven"), 5000, false),
                                        true);

        QCOMPARE(edited.extraProperty(QStringLiteral("edited")), QVariant(true));
    }

    // An edit whose original is not in the history stands in for it: it takes
    // the original's token, for later edits, and is marked edited.
    void anEditWithoutItsOriginalStandsInForIt()
    {
        const Event edit = editStandingIn(message(QStringLiteral("See you at seven"), 5000, false),
                                          QStringLiteral("original-token"));

        QCOMPARE(edit.messageToken(), QStringLiteral("original-token"));
        QCOMPARE(edit.extraProperty(QStringLiteral("edited")), QVariant(true));
    }

    // A message deleted for everyone goes from the history; only instant
    // messages are deleted this way, never an SMS with the same token.
    void onlyInstantMessagesAreRemovedByToken()
    {
        Event im = message(QStringLiteral("hi"), 1000, true);
        im.setId(3);
        im.setType(Event::IMEvent);
        Event sms = im;
        sms.setType(Event::SMSEvent);

        QVERIFY(removableByToken(im));
        QVERIFY(!removableByToken(sms));
        QVERIFY(!removableByToken(Event()));
    }
};

QTEST_GUILESS_MAIN(Ut_Supersede)
#include "ut_supersede.moc"
