#include <QtTest>

#include "control/EasterEggManager.h"

class EasterEggTest : public QObject
{
    Q_OBJECT

private slots:
    void catalogContainsEighteenProvisionalRules();
    void thresholdsAndCrossRetryCounters();
    void newRoundResetsSessionCounters();
    void cooldownBlocksAndExpires();
    void candidatePriorityPrefersElevenOverTen();
};

void EasterEggTest::catalogContainsEighteenProvisionalRules()
{
    EasterEggManager eggs;
    QCOMPARE(eggs.catalog().count(), 18);

    QSet<int> ids;
    for (const EasterEggRule &rule : eggs.catalog().rules()) {
        QVERIFY(rule.id >= 1 && rule.id <= 18);
        QVERIFY(!ids.contains(rule.id));
        ids.insert(rule.id);
        QCOMPARE(rule.code, QStringLiteral("EG-%1").arg(rule.id, 2, 10, QLatin1Char('0')));
        QVERIFY(rule.threshold >= 1);
        QVERIFY(!rule.line.isEmpty());
        QVERIFY(!rule.audioId.isEmpty());
    }
    QCOMPARE(ids.size(), 18);

    const EasterEggRule *retryRule = eggs.catalog().rule(15);
    const EasterEggRule *loadoutRule = eggs.catalog().rule(16);
    QVERIFY(retryRule != nullptr);
    QVERIFY(loadoutRule != nullptr);
    QVERIFY(retryRule->crossRetry);
    QVERIFY(loadoutRule->crossRetry);
    QVERIFY(!eggs.catalog().byEvent(GameEvent::EnterLevel).isEmpty());
}

void EasterEggTest::thresholdsAndCrossRetryCounters()
{
    EasterEggManager eggs;
    EventContext context;
    context.levelId = 1;
    context.event = GameEvent::OpenLoadout;

    eggs.startRound(1, false);
    QVERIFY(eggs.evaluate(GameEvent::OpenLoadout, context).isEmpty());
    const QVector<const EasterEggRule *> candidates = eggs.evaluate(GameEvent::OpenLoadout, context);
    QCOMPARE(candidates.size(), 1);
    QCOMPARE(candidates.first()->id, 2);
    QCOMPARE(eggs.sessionCount(16), 2);

    eggs.recordShown(2);
    QVERIFY(eggs.isShown(2));
    eggs.update(8.0);

    eggs.startRound(1, true);
    QCOMPARE(eggs.roundCount(2), 0);
    QCOMPARE(eggs.sessionCount(16), 2);

    const QVector<const EasterEggRule *> thirdLoadout = eggs.evaluate(GameEvent::OpenLoadout, context);
    QCOMPARE(thirdLoadout.size(), 1);
    QCOMPARE(thirdLoadout.first()->id, 16);
    QCOMPARE(eggs.roundCount(2), 1);
    QCOMPARE(eggs.sessionCount(16), 3);
}

void EasterEggTest::newRoundResetsSessionCounters()
{
    EasterEggManager eggs;
    EventContext context;
    context.levelId = 1;
    context.event = GameEvent::OpenLoadout;

    eggs.startRound(1, false);
    eggs.evaluate(GameEvent::OpenLoadout, context);
    eggs.evaluate(GameEvent::OpenLoadout, context);
    QCOMPARE(eggs.sessionCount(16), 2);

    eggs.startRound(1, false);
    QCOMPARE(eggs.sessionCount(16), 0);
    QCOMPARE(eggs.roundCount(16), 0);

    eggs.startRound(2, false);
    QCOMPARE(eggs.levelId(), 2);
    QCOMPARE(eggs.sessionCount(16), 0);
}

void EasterEggTest::cooldownBlocksAndExpires()
{
    EasterEggManager eggs;
    EventContext context;
    context.levelId = 1;
    context.event = GameEvent::EnterLevel;

    eggs.startRound(1, false);
    const QVector<const EasterEggRule *> first = eggs.evaluate(GameEvent::EnterLevel, context);
    QVERIFY(!first.isEmpty());
    QCOMPARE(first.first()->id, 1);
    eggs.recordShown(1);
    QVERIFY(eggs.uiCooldown() > 0.0);

    // The display cooldown is global: switching levels must not clear it.
    eggs.startRound(2, false);
    QVERIFY(eggs.uiCooldown() > 0.0);
    eggs.startRound(1, false);
    QVERIFY(eggs.uiCooldown() > 0.0);

    eggs.update(3.0);
    QVERIFY(eggs.uiCooldown() > 0.0);

    eggs.startRound(1, true);
    QVERIFY(eggs.evaluate(GameEvent::EnterLevel, context).isEmpty());
    QVERIFY(!eggs.isShown(1));

    eggs.update(5.1);
    QCOMPARE(eggs.uiCooldown(), 0.0);
    const QVector<const EasterEggRule *> afterCooldown = eggs.evaluate(GameEvent::EnterLevel, context);
    QVERIFY(!afterCooldown.isEmpty());
    QCOMPARE(afterCooldown.first()->id, 1);
}

void EasterEggTest::candidatePriorityPrefersElevenOverTen()
{
    EasterEggRule ten;
    ten.id = 10;
    EasterEggRule eleven;
    eleven.id = 11;
    EasterEggRule twelve;
    twelve.id = 12;

    QCOMPARE(EasterEggManager::selectCandidate({}), -1);
    QCOMPARE(EasterEggManager::selectCandidate({&ten, &eleven}), 11);
    QCOMPARE(EasterEggManager::selectCandidate({&eleven, &ten}), 11);
    QCOMPARE(EasterEggManager::selectCandidate({&ten, &twelve}), 10);
    QCOMPARE(EasterEggManager::selectCandidate({&eleven, &twelve}), 11);
}

QTEST_GUILESS_MAIN(EasterEggTest)
#include "tst_easter.moc"
