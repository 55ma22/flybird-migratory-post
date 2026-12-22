#include <QtTest>

#include "domain/Letter.h"
#include "domain/Mailbox.h"
#include "domain/StaticObstacle.h"

class CollisionTest : public QObject
{
    Q_OBJECT

private slots:
    void mailboxMatchesOnlyItsAddress();
    void mailboxContainsCrossingPaths();
    void mailboxReceivesOnce();
    void contactSideDetectsEachSide();
    void contactSidePrefersTopOnTies();
    void obstacleContainsPoints();
};

void CollisionTest::mailboxMatchesOnlyItsAddress()
{
    const Mailbox mailboxA(QStringLiteral("A"), QRectF(100.0, 100.0, 48.0, 36.0));
    const Mailbox mailboxB(QStringLiteral("B"), QRectF(200.0, 100.0, 48.0, 36.0));
    const Letter letterForA(QStringLiteral("letter-id-1"), QStringLiteral("A"));
    const Letter letterForB(QStringLiteral("letter-id-2"), QStringLiteral("B"));

    QVERIFY(mailboxA.matches(letterForA));
    QVERIFY(!mailboxA.matches(letterForB));
    QVERIFY(mailboxB.matches(letterForB));
    QVERIFY(!mailboxB.matches(letterForA));
}

void CollisionTest::mailboxContainsCrossingPaths()
{
    const Mailbox mailbox(QStringLiteral("A"), QRectF(100.0, 100.0, 48.0, 36.0));

    QVERIFY(mailbox.containsPath(QPointF(0.0, 118.0), QPointF(200.0, 118.0)));
    QVERIFY(mailbox.containsPath(QPointF(0.0, 118.0), QPointF(400.0, 118.0)));
    QVERIFY(mailbox.containsPath(QPointF(120.0, 0.0), QPointF(120.0, 300.0)));
    QVERIFY(!mailbox.containsPath(QPointF(0.0, 0.0), QPointF(50.0, 50.0)));

    // The receive area is expanded by the letter's half-size (10 x 7).
    QVERIFY(mailbox.containsPath(QPointF(0.0, 93.0), QPointF(200.0, 93.0)));
    QVERIFY(!mailbox.containsPath(QPointF(0.0, 92.0), QPointF(200.0, 92.0)));
    QVERIFY(mailbox.containsPath(QPointF(0.0, 143.0), QPointF(200.0, 143.0)));
    QVERIFY(!mailbox.containsPath(QPointF(0.0, 144.0), QPointF(200.0, 144.0)));
}

void CollisionTest::mailboxReceivesOnce()
{
    Mailbox mailbox(QStringLiteral("A"), QRectF(100.0, 100.0, 48.0, 36.0));

    QVERIFY(!mailbox.isReceived());
    QVERIFY(mailbox.receive(QStringLiteral("A")));
    QVERIFY(mailbox.isReceived());
    QCOMPARE(mailbox.receivedLetterId(), QStringLiteral("A"));
    QVERIFY(!mailbox.receive(QStringLiteral("A")));

    mailbox.reset();
    QVERIFY(!mailbox.isReceived());
    QVERIFY(mailbox.receivedLetterId().isEmpty());
    QVERIFY(mailbox.receive(QStringLiteral("A")));
}

void CollisionTest::contactSideDetectsEachSide()
{
    const StaticObstacle obstacle(QStringLiteral("stone"),
                                 QRectF(100.0, 100.0, 64.0, 64.0));

    QVERIFY(obstacle.contactSide(QRectF(110.0, 84.0, 24.0, 18.0)) == ContactSide::Top);
    QVERIFY(obstacle.contactSide(QRectF(80.0, 110.0, 24.0, 18.0)) == ContactSide::Left);
    QVERIFY(obstacle.contactSide(QRectF(160.0, 110.0, 24.0, 18.0)) == ContactSide::Right);
    QVERIFY(obstacle.contactSide(QRectF(110.0, 160.0, 24.0, 18.0)) == ContactSide::Bottom);
    QVERIFY(obstacle.contactSide(QRectF(0.0, 0.0, 24.0, 18.0)) == ContactSide::None);
}

void CollisionTest::contactSidePrefersTopOnTies()
{
    const StaticObstacle obstacle(QStringLiteral("tie"), QRectF(0.0, 0.0, 20.0, 20.0));
    QVERIFY(obstacle.contactSide(QRectF(0.0, 0.0, 20.0, 20.0)) == ContactSide::Top);
}

void CollisionTest::obstacleContainsPoints()
{
    const StaticObstacle obstacle(QStringLiteral("stone"),
                                 QRectF(100.0, 100.0, 64.0, 64.0));

    QVERIFY(obstacle.contains(QPointF(120.0, 120.0)));
    QVERIFY(!obstacle.contains(QPointF(99.0, 100.0)));
    QCOMPARE(obstacle.id(), QStringLiteral("stone"));
    QVERIFY(obstacle.bounds() == QRectF(100.0, 100.0, 64.0, 64.0));
    QVERIFY(!obstacle.topSafe());
    QVERIFY(obstacle.recoveryPointId().isEmpty());
}

QTEST_GUILESS_MAIN(CollisionTest)
#include "tst_collision.moc"
