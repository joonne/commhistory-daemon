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

#include <QtTest>
#include <QTemporaryDir>

using RTComLogger::Attachment;
using RTComLogger::attachmentsOf;
using RTComLogger::storedAttachments;

namespace {

Tp::MessagePart part(const QString &type, const QVariant &content, const QString &identifier)
{
    Tp::MessagePart part;
    part[QStringLiteral("content-type")] = QDBusVariant(type);
    part[QStringLiteral("content")] = QDBusVariant(content);
    if (!identifier.isEmpty())
        part[QStringLiteral("identifier")] = QDBusVariant(identifier);
    return part;
}

} // namespace

class Ut_Attachments : public QObject
{
    Q_OBJECT

private slots:
    // A part whose content is bytes is a file sent with the message (the
    // Telepathy Messages interface); text parts are the message's text.
    void bytePartsAreTheMessagesAttachments()
    {
        const Tp::MessagePartList parts{
            Tp::MessagePart(),
            part(QStringLiteral("text/plain"), QStringLiteral("Look"), QString()),
            part(QStringLiteral("image/jpeg"), QByteArray("jpeg"), QStringLiteral("view.jpg"))};

        const QList<Attachment> attachments = attachmentsOf(parts);

        QCOMPARE(attachments.size(), 1);
        QCOMPARE(attachments[0].identifier, QStringLiteral("view.jpg"));
        QCOMPARE(attachments[0].contentType, QStringLiteral("image/jpeg"));
        QCOMPARE(attachments[0].content, QByteArray("jpeg"));
    }

    // Each file is kept in the message's folder, as an MMS message's parts
    // are, and becomes one of its parts.
    void attachmentsAreKeptInTheMessagesFolder()
    {
        QTemporaryDir root;
        const QString folder = root.path() + QStringLiteral("/17/");

        const QList<CommHistory::MessagePart> parts = storedAttachments(
            folder, {Attachment{QStringLiteral("view.jpg"), QStringLiteral("image/jpeg"), QByteArray("jpeg")}});

        QCOMPARE(parts.size(), 1);
        QCOMPARE(parts[0].contentId(), QStringLiteral("view.jpg"));
        QCOMPARE(parts[0].contentType(), QStringLiteral("image/jpeg"));
        QCOMPARE(parts[0].path(), folder + QStringLiteral("view.jpg"));
        QFile file(parts[0].path());
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArray("jpeg"));
    }

    // The identifier comes from the sender: a file is kept only in the
    // message's folder, under its last name without leading dots, or its
    // place in the message when nothing is left.
    void anAttachmentStaysInTheMessagesFolder_data()
    {
        QTest::addColumn<QString>("identifier");
        QTest::addColumn<QString>("name");
        QTest::newRow("a path") << QStringLiteral("../../escape.jpg") << QStringLiteral("escape.jpg");
        QTest::newRow("a Windows path") << QStringLiteral("C:\\x\\view.jpg") << QStringLiteral("view.jpg");
        QTest::newRow("hidden") << QStringLiteral(".profile") << QStringLiteral("profile");
        QTest::newRow("dots") << QStringLiteral("..") << QStringLiteral("part1");
        QTest::newRow("none") << QString() << QStringLiteral("part1");
    }

    void anAttachmentStaysInTheMessagesFolder()
    {
        QFETCH(QString, identifier);
        QFETCH(QString, name);
        QTemporaryDir root;
        const QString folder = root.path() + QStringLiteral("/17/");

        const QList<CommHistory::MessagePart> parts = storedAttachments(
            folder, {Attachment{identifier, QStringLiteral("image/jpeg"), QByteArray("jpeg")}});

        QCOMPARE(parts.size(), 1);
        QCOMPARE(parts[0].path(), folder + name);
        QCOMPARE(parts[0].contentId(), name);
        QVERIFY(QFile::exists(folder + name));
    }

    // Two files of one message may share a name: the later one gets its
    // place in the message before it.
    void filesWithTheSameNameAreBothKept()
    {
        QTemporaryDir root;
        const QString folder = root.path() + QStringLiteral("/17/");

        const QList<CommHistory::MessagePart> parts = storedAttachments(
            folder, {Attachment{QStringLiteral("image.jpg"), QStringLiteral("image/jpeg"), QByteArray("one")},
                     Attachment{QStringLiteral("image.jpg"), QStringLiteral("image/jpeg"), QByteArray("two")}});

        QCOMPARE(parts.size(), 2);
        QCOMPARE(parts[0].path(), folder + QStringLiteral("image.jpg"));
        QCOMPARE(parts[1].path(), folder + QStringLiteral("2-image.jpg"));
        QFile first(parts[0].path());
        QVERIFY(first.open(QIODevice::ReadOnly));
        QCOMPARE(first.readAll(), QByteArray("one"));
    }
};

QTEST_GUILESS_MAIN(Ut_Attachments)
#include "ut_attachments.moc"
