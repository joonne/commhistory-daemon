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

#include <QtTest>

using namespace CommHistory;
using RTComLogger::withSenderNickname;

class Ut_SenderNickname : public QObject
{
    Q_OBJECT

private slots:
    // The name a group member wrote under is kept with the message, for views
    // to show beside it.
    void theNicknameIsKeptWithTheMessage()
    {
        const Event event = withSenderNickname(Event(), QStringLiteral("Alice"));

        QCOMPARE(event.extraProperty(QStringLiteral("senderNickname")).toString(),
                 QStringLiteral("Alice"));
    }

    // A blank name (tdlib-purple's notices come from " ") is no name
    void aBlankNicknameIsNone()
    {
        QVERIFY(withSenderNickname(Event(), QString()).extraProperties().isEmpty());
        QVERIFY(withSenderNickname(Event(), QStringLiteral(" ")).extraProperties().isEmpty());
    }
};

QTEST_MAIN(Ut_SenderNickname)
#include "ut_sendernickname.moc"
