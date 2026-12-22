#include <QtTest>

#include "domain/WindField.h"
#include "domain/WindSource.h"
#include "domain/Letter.h"
#include "domain/GameConstants.h"

namespace {
bool approx(qreal actual, qreal expected, qreal epsilon = 1e-6)
{
    return qAbs(actual - expected) <= epsilon;
}
}

class WindTest : public QObject
{
    Q_OBJECT

private slots:
    void fieldContainsAndLifts();
    void temporaryFieldExpires();
    void sourceCollectsAndRefreshes();
    void letterReceivesWindForceWhileFlying();
};

void WindTest::fieldContainsAndLifts()
{
    WindField field(QRectF(0.0, 0.0, 160.0, 240.0), false);

    QVERIFY(field.contains(QPointF(80.0, 120.0)));
    QVERIFY(field.contains(QPointF(0.0, 0.0)));
    QVERIFY(!field.contains(QPointF(161.0, 120.0)));
    QVERIFY(approx(field.liftFor(EntityType::Bird), 1800.0));
    QVERIFY(approx(field.liftFor(EntityType::Letter), 1400.0));
    QVERIFY(!field.isTemporary());
    QVERIFY(!field.isExpired());
    QVERIFY(approx(field.center().x(), 80.0));
    QVERIFY(approx(field.center().y(), 120.0));

    field.update(1.0);
    QVERIFY(!field.isExpired());
}

void WindTest::temporaryFieldExpires()
{
    WindField field(QRectF(0.0, 0.0, 160.0, 240.0),
                    true,
                    GameConstants::TemporaryWindFieldLifeSeconds);

    QVERIFY(field.isTemporary());
    QVERIFY(!field.isExpired());
    QVERIFY(approx(field.remainingLife(), 4.0));

    field.update(1.5);
    QVERIFY(approx(field.remainingLife(), 2.5));
    QVERIFY(!field.isExpired());

    field.update(2.5);
    QVERIFY(approx(field.remainingLife(), 0.0));
    QVERIFY(field.isExpired());
}

void WindTest::sourceCollectsAndRefreshes()
{
    const WindField fixedField(QRectF(0.0, 0.0, 160.0, 240.0), false);
    WindSource source(QStringLiteral("wind-1"),
                      QPointF(80.0, 120.0),
                      fixedField,
                      GameConstants::WindSourceCollectRadius,
                      GameConstants::WindSourceRefreshSeconds);

    QVERIFY(source.isAvailable());
    QVERIFY(!source.isOnCooldown());
    QVERIFY(source.collect());
    QVERIFY(!source.isAvailable());
    QVERIFY(source.isOnCooldown());
    QVERIFY(!source.collect());
    QVERIFY(approx(source.refreshRemaining(), 8.0));

    source.update(4.0);
    QVERIFY(approx(source.refreshRemaining(), 4.0));
    QVERIFY(source.isOnCooldown());

    source.update(4.0);
    QVERIFY(source.isAvailable());
    QVERIFY(approx(source.refreshRemaining(), 0.0));

    QVERIFY(source.collect());
    source.reset();
    QVERIFY(source.isAvailable());
    QVERIFY(approx(source.refreshRemaining(), 0.0));
    QVERIFY(source.fixedField().contains(QPointF(120.0, 80.0)));
}

void WindTest::letterReceivesWindForceWhileFlying()
{
    Letter carried(QStringLiteral("A"), QStringLiteral("A"));
    QVERIFY(carried.pickUp());
    carried.windForce(1400.0, 260.0, 0.1);
    QVERIFY(approx(carried.velocity().y(), 0.0));

    QVERIFY(carried.launch(QPointF(), QPointF()));
    carried.windForce(1400.0, 260.0, 0.1);
    QVERIFY(approx(carried.velocity().y(), -140.0));

    for (int i = 0; i < 5; ++i) {
        carried.windForce(1400.0, 260.0, 0.1);
    }
    QVERIFY(approx(carried.velocity().y(), -260.0));
}

QTEST_GUILESS_MAIN(WindTest)
#include "tst_wind.moc"
