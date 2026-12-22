#include <QtTest>

#include "control/ScoreCounter.h"

class ScoreCounterTest : public QObject
{
    Q_OBJECT

private slots:
    void scoreFormulaUsesRemainingFullSeconds();
    void currentScoreAndReset();
};

void ScoreCounterTest::scoreFormulaUsesRemainingFullSeconds()
{
    ScoreCounter counter;

    QCOMPARE(counter.calculate(120.9), 420);
    QCOMPARE(counter.calculate(180.0), 480);
    QCOMPARE(counter.calculate(0.0), 300);
    QCOMPARE(counter.calculate(-5.0), 300);
}

void ScoreCounterTest::currentScoreAndReset()
{
    ScoreCounter counter;

    QCOMPARE(counter.currentScore(), 0);
    QCOMPARE(counter.calculate(89.5), 389);
    QCOMPARE(counter.currentScore(), 389);
    counter.resetCurrent();
    QCOMPARE(counter.currentScore(), 0);
}

QTEST_GUILESS_MAIN(ScoreCounterTest)
#include "tst_score.moc"
