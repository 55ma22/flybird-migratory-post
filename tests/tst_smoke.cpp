#include <QFile>
#include <QtTest>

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
};

QTEST_GUILESS_MAIN(SmokeTest)
#include "tst_smoke.moc"
