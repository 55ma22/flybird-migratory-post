#include <QtTest>

#include "presentation/AudioManager.h"

class AudioTest : public QObject
{
    Q_OBJECT

private slots:
    void preloadsKnownSounds();
    void reportsMissingSound();
    void enableFlagGatesPlayback();
};

void AudioTest::preloadsKnownSounds()
{
    AudioManager audio;
    QVERIFY(audio.isEnabled());
    QVERIFY(audio.preload({
        QStringLiteral("flap"),
        QStringLiteral("letter_launch"),
        QStringLiteral("mailbox_deliver"),
        QStringLiteral("collision_penalty"),
        QStringLiteral("wind_collect"),
        QStringLiteral("wind_release"),
        QStringLiteral("level_success"),
        QStringLiteral("level_fail"),
    }));
    QVERIFY(audio.missingNames().isEmpty());
}

void AudioTest::reportsMissingSound()
{
    AudioManager audio;
    QVERIFY(!audio.preload({QStringLiteral("definitely_missing_sound")}));
    QVERIFY(audio.missingNames().contains(QStringLiteral("definitely_missing_sound")));
}

void AudioTest::enableFlagGatesPlayback()
{
    AudioManager audio;
    QVERIFY(audio.preload({QStringLiteral("flap")}));
    audio.setEnabled(false);
    QVERIFY(!audio.isEnabled());
    audio.play(QStringLiteral("flap"));
    audio.stopAll();
    audio.setEnabled(true);
    QVERIFY(audio.isEnabled());
    audio.play(QStringLiteral("not_loaded"));
}

QTEST_GUILESS_MAIN(AudioTest)
#include "tst_audio.moc"
