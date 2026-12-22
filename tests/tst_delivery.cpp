#include <QtTest>

#include "domain/DeliveryTask.h"
#include "domain/GameConstants.h"

class DeliveryTaskTest : public QObject
{
    Q_OBJECT

private slots:
    void initialStateHasThreePendingLetters();
    void loadValidationAndCurrentLetter();
    void loadDoesNotResetTheClock();
    void startAndLaunchRequireValidState();
    void selectLetterOnlyWorksForCarriedLetters();
    void markDeliveredOnce();
    void recoverOnlyLandedLetters();
    void timeAdvanceAndPenalty();
    void successRequiresAllDeliveredAndReturn();
    void settledStateBlocksFurtherChanges();
    void resetRoundRestoresInitialState();
};

void DeliveryTaskTest::initialStateHasThreePendingLetters()
{
    DeliveryTask task(1);

    QCOMPARE(task.letterCount(), GameConstants::MaxLetters);
    QVERIFY(task.remainingTime() > 0.0);
    QVERIFY(!task.started());
    QVERIFY(!task.returned());
    QVERIFY(!task.settled());
    QVERIFY(task.currentLetterId().isEmpty());
    QCOMPARE(task.carriedCount(), 0);
    QCOMPARE(task.deliveredCount(), 0);

    for (const auto &letter : task.letters()) {
        QVERIFY(letter->state() == LetterState::PendingPickup);
    }
}

void DeliveryTaskTest::loadValidationAndCurrentLetter()
{
    DeliveryTask task(1);

    QVERIFY(!task.load(QStringList()));
    QVERIFY(task.load({QStringLiteral("B"), QStringLiteral("A")}));
    QCOMPARE(task.carriedCount(), 2);
    QCOMPARE(task.currentLetterId(), QStringLiteral("B"));
    QVERIFY(!task.load({QStringLiteral("A")}));
    QVERIFY(!task.load({QStringLiteral("C"), QStringLiteral("C")}));
    QVERIFY(!task.load({QStringLiteral("B"), QStringLiteral("C")}));
    QVERIFY(!task.load({QStringLiteral("C"), QStringLiteral("C"), QStringLiteral("C")}));

    QVERIFY(task.load({QStringLiteral("C")}));
    QCOMPARE(task.carriedCount(), 3);
    QCOMPARE(task.currentLetterId(), QStringLiteral("B"));
    QVERIFY(!task.load({QStringLiteral("C")}));
    QCOMPARE(task.carriedCount(), 3);
}

void DeliveryTaskTest::loadDoesNotResetTheClock()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A")}));
    task.startRound();
    QVERIFY(task.advanceTime(50.0));
    const qreal remaining = task.remainingTime();

    QVERIFY(task.load({QStringLiteral("B")}));
    QCOMPARE(task.carriedCount(), 2);
    QVERIFY(qAbs(task.remainingTime() - remaining) < 1e-9);
    QVERIFY(task.started());
}

void DeliveryTaskTest::startAndLaunchRequireValidState()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A"), QStringLiteral("B")}));

    QVERIFY(task.launchCurrent(QPointF(), QPointF()) == nullptr);

    task.startRound();
    Letter *first = task.launchCurrent(QPointF(10.0, 20.0), QPointF(100.0, -60.0));
    QVERIFY(first != nullptr);
    QCOMPARE(first->id(), QStringLiteral("A"));
    QVERIFY(first->state() == LetterState::InFlight);
    QCOMPARE(task.carriedCount(), 1);
    QCOMPARE(task.currentLetterId(), QStringLiteral("B"));

    Letter *second = task.launchCurrent(QPointF(10.0, 20.0), QPointF(100.0, -60.0));
    QVERIFY(second != nullptr);
    QCOMPARE(second->id(), QStringLiteral("B"));
    QCOMPARE(task.carriedCount(), 0);
    QVERIFY(task.currentLetterId().isEmpty());
    QVERIFY(task.launchCurrent(QPointF(), QPointF()) == nullptr);
}

void DeliveryTaskTest::selectLetterOnlyWorksForCarriedLetters()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A"), QStringLiteral("B")}));
    QVERIFY(task.selectLetter(QStringLiteral("A")));
    QCOMPARE(task.currentLetterId(), QStringLiteral("A"));
    QVERIFY(task.selectLetter(QStringLiteral("B")));
    QCOMPARE(task.currentLetterId(), QStringLiteral("B"));
    QVERIFY(!task.selectLetter(QStringLiteral("C")));
    QVERIFY(!task.selectLetter(QStringLiteral("Z")));
    QCOMPARE(task.currentLetterId(), QStringLiteral("B"));

    task.startRound();
    QVERIFY(task.launchCurrent(QPointF(), QPointF()) != nullptr);
    QVERIFY(!task.selectLetter(QStringLiteral("B")));
    QVERIFY(task.selectLetter(QStringLiteral("A")));
}

void DeliveryTaskTest::markDeliveredOnce()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A")}));
    task.startRound();

    QVERIFY(!task.markDelivered(QStringLiteral("A")));
    QVERIFY(task.launchCurrent(QPointF(), QPointF()) != nullptr);
    QVERIFY(task.markDelivered(QStringLiteral("A")));
    QCOMPARE(task.deliveredCount(), 1);
    QVERIFY(!task.markDelivered(QStringLiteral("A")));
    QCOMPARE(task.deliveredCount(), 1);
    QVERIFY(!task.markDelivered(QStringLiteral("B")));
}

void DeliveryTaskTest::recoverOnlyLandedLetters()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A")}));
    task.startRound();
    QVERIFY(!task.recoverLetter(QStringLiteral("A")));

    QVERIFY(task.launchCurrent(QPointF(), QPointF()) != nullptr);
    Letter *letter = task.letter(QStringLiteral("A"));
    QVERIFY(letter != nullptr);
    QVERIFY(letter->land(QPointF(50.0, 60.0)));

    QVERIFY(task.recoverLetter(QStringLiteral("A")));
    QCOMPARE(task.carriedCount(), 1);
    QCOMPARE(task.currentLetterId(), QStringLiteral("A"));
    QVERIFY(!task.recoverLetter(QStringLiteral("A")));
}

void DeliveryTaskTest::timeAdvanceAndPenalty()
{
    DeliveryTask task(1);

    QVERIFY(task.advanceTime(50.0));
    QVERIFY(qAbs(task.remainingTime() - 130.0) < 1e-9);
    QVERIFY(task.applyPenalty(GameConstants::ContactPenaltySeconds));
    QVERIFY(qAbs(task.remainingTime() - 125.0) < 1e-9);
    QVERIFY(!task.advanceTime(200.0));
    QVERIFY(task.timeExpired());
    QVERIFY(qAbs(task.remainingTime()) < 1e-9);
    QVERIFY(!task.applyPenalty(1.0));
}

void DeliveryTaskTest::successRequiresAllDeliveredAndReturn()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")}));
    task.startRound();

    QVERIFY(!task.markReturned());
    QVERIFY(!task.canSucceed());

    for (const QString &expectedId : {QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")}) {
        Letter *launched = task.launchCurrent(QPointF(), QPointF());
        QVERIFY(launched != nullptr);
        QCOMPARE(launched->id(), expectedId);
        QVERIFY(task.markDelivered(expectedId));
    }

    QCOMPARE(task.deliveredCount(), 3);
    QVERIFY(!task.canSucceed());
    QVERIFY(task.markReturned());
    QVERIFY(task.canSucceed());
    QCOMPARE(task.currentLetterId(), QString());
}

void DeliveryTaskTest::settledStateBlocksFurtherChanges()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A")}));
    task.startRound();
    QVERIFY(task.markSettled());
    QVERIFY(task.settled());
    QVERIFY(!task.markSettled());

    QVERIFY(!task.load({QStringLiteral("B")}));
    QVERIFY(task.launchCurrent(QPointF(), QPointF()) == nullptr);
    QVERIFY(!task.advanceTime(1.0));
    QVERIFY(!task.applyPenalty(1.0));
    QVERIFY(!task.markReturned());
    QVERIFY(!task.canSucceed());
}

void DeliveryTaskTest::resetRoundRestoresInitialState()
{
    DeliveryTask task(1);
    QVERIFY(task.load({QStringLiteral("A"), QStringLiteral("B")}));
    task.startRound();
    QVERIFY(task.advanceTime(20.0));
    QVERIFY(task.markSettled());

    QVERIFY(task.resetRound(1));
    QVERIFY(!task.started());
    QVERIFY(!task.returned());
    QVERIFY(!task.settled());
    QVERIFY(task.currentLetterId().isEmpty());
    QCOMPARE(task.carriedCount(), 0);
    QCOMPARE(task.deliveredCount(), 0);
    QVERIFY(qAbs(task.remainingTime() - GameConstants::TimeLimitSeconds) < 1e-9);
    for (const auto &letter : task.letters()) {
        QVERIFY(letter->state() == LetterState::PendingPickup);
    }

    QVERIFY(!task.resetRound(0));
    QVERIFY(!task.resetRound(4));
}

QTEST_GUILESS_MAIN(DeliveryTaskTest)
#include "tst_delivery.moc"
