#include <QtTest>

#include "control/ScoreCounter.h"

class ScoreCounterTest : public QObject
{
    Q_OBJECT

private slots:
    void scoreFormulaUsesRemainingFullSeconds();
    void currentScoreAndReset();
    void bestScoresOnlyImprove();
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

void ScoreCounterTest::bestScoresOnlyImprove()
{
    ScoreCounter counter;

    QCOMPARE(counter.bestScore(1), 0);
    QCOMPARE(counter.updateBest(1, 420), 420);
    QCOMPARE(counter.updateBest(1, 350), 420);
    QCOMPARE(counter.bestScore(1), 420);
    QCOMPARE(counter.updateBest(2, 300), 300);
    QCOMPARE(counter.bestScore(2), 300);
    QCOMPARE(counter.updateBest(9, 480), 0);
    QCOMPARE(counter.bestScore(3), 0);

    counter.setBestScores({400, 450, 480});
    QCOMPARE(counter.bestScore(1), 400);
    QCOMPARE(counter.bestScore(2), 450);
    QCOMPARE(counter.bestScore(3), 480);
}

QTEST_GUILESS_MAIN(ScoreCounterTest)
#include "tst_score.moc"
