#include <QFile>
#include <QtTest>

#include "domain/GameConstants.h"

class SmokeTest : public QObject
{
    Q_OBJECT

private slots:
    void resourcesAreAvailable()
    {
        QVERIFY(QFile::exists(QStringLiteral(":/assets/bird/bird_idle.png")));
        QVERIFY(QFile::exists(QStringLiteral(":/assets/level/bg_level_1.png")));
        QVERIFY(QFile::exists(QStringLiteral(":/assets/audio/flap.wav")));
    }

    void birdDisplayIsReadable()
    {
        // Playtest feedback: the bird must read clearly against the 3200x1080
        // scene. Display geometry was raised to 96x72 while the collision box
        // stays 24x18.
        QCOMPARE(GameConstants::BirdDisplayWidth, 96.0);
        QCOMPARE(GameConstants::BirdDisplayHeight, 72.0);
        QCOMPARE(GameConstants::BirdCollisionWidth, 24.0);
        QCOMPARE(GameConstants::BirdCollisionHeight, 18.0);
    }
};

QTEST_GUILESS_MAIN(SmokeTest)
#include "tst_smoke.moc"
