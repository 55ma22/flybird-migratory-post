#include <QtTest>

#include "control/GameClock.h"
#include "domain/GameConstants.h"

class GameClockTest : public QObject
{
    Q_OBJECT

private slots:
    void startsStoppedAndPauses();
    void measuresClampedDtOnlyWhileRunning();
};

void GameClockTest::startsStoppedAndPauses()
{
    GameClock clock;

    QVERIFY(!clock.isRunning());
    QVERIFY(qFuzzyIsNull(clock.takeDt()));
    QVERIFY(qFuzzyIsNull(clock.takeDt()));

    clock.reset();
    QVERIFY(!clock.isRunning());
    QVERIFY(qFuzzyIsNull(clock.takeDt()));
}

void GameClockTest::measuresClampedDtOnlyWhileRunning()
{
    GameClock clock;

    clock.start();
    QVERIFY(clock.isRunning());
    QTest::qWait(30);
    const qreal runningDt = clock.takeDt();
    QVERIFY(runningDt > 0.0);
    QVERIFY(runningDt <= GameConstants::MaxFrameSeconds + 1e-9);

    clock.pause();
    QVERIFY(!clock.isRunning());
    QVERIFY(qFuzzyIsNull(clock.takeDt()));
    QTest::qWait(20);
    QVERIFY(qFuzzyIsNull(clock.takeDt()));

    clock.resume();
    QVERIFY(clock.isRunning());
    QTest::qWait(20);
    QVERIFY(clock.takeDt() > 0.0);

    clock.reset();
    QVERIFY(!clock.isRunning());
    QVERIFY(qFuzzyIsNull(clock.takeDt()));
}

QTEST_GUILESS_MAIN(GameClockTest)
#include "tst_clock.moc"
