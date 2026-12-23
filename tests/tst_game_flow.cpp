#include <QApplication>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QtTest>

#include "game_test_harness.h"

#include "control/SaveData.h"
#include "storage/JsonFileStorage.h"

namespace {

QPushButton *findVisibleButton(Game &game, const QString &text)
{
    const QList<QPushButton *> buttons = game.findChildren<QPushButton *>();
    for (QPushButton *button : buttons) {
        if (button->isVisible() && button->text() == text) {
            return button;
        }
    }
    return nullptr;
}

QPushButton *findLevelButton(Game &game, int levelId)
{
    return game.findChild<QPushButton *>(QStringLiteral("levelButton%1").arg(levelId));
}

QList<QCheckBox *> findVisibleLoadChecks(Game &game)
{
    QList<QCheckBox *> result;
    const QList<QCheckBox *> checks = game.findChildren<QCheckBox *>();
    for (QCheckBox *check : checks) {
        if (check->isVisible() && check->text() == QStringLiteral("装载")) {
            result.append(check);
        }
    }
    return result;
}

bool hasVisibleLabel(Game &game, const QString &text)
{
    const QList<QLabel *> labels = game.findChildren<QLabel *>();
    for (QLabel *label : labels) {
        if (label->isVisible() && label->text() == text) {
            return true;
        }
    }
    return false;
}

bool hudWindStored(Game &game)
{
    QLabel *label = game.findChild<QLabel *>(QStringLiteral("hudWindIcon"));
    return label != nullptr && label->property("windStored").toBool();
}

int remainingSecondsFromHud(Game &game)
{
    const QList<QLabel *> labels = game.findChildren<QLabel *>(QStringLiteral("hudLabel"));
    for (QLabel *label : labels) {
        if (!label->isVisible()) {
            continue;
        }
        const QString text = label->text();
        if (!text.startsWith(QStringLiteral("剩余 "))) {
            continue;
        }
        QString number = text.mid(3);
        number.remove(QStringLiteral("s"));
        bool ok = false;
        const int value = number.toInt(&ok);
        if (ok) {
            return value;
        }
    }
    return -1;
}

} // namespace

class GameFlowTest : public QObject
{
    Q_OBJECT

private slots:
    void windIsCollectedAndReleased();
    void collisionAppliesFiveSecondPenalty();
    void deliverAllLettersAndReturnToPostOffice();
    void enteringPostOfficeWithPendingLettersOpensLoadout();
};

void GameFlowTest::windIsCollectedAndReleased()
{
    GameHarness harness;
    Game &game = harness.game();
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findLevelButton(game, 1);
    QVERIFY(startButton != nullptr);
    QVERIFY(startButton->isEnabled());
    startButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1000);

    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    loadChecks.at(0)->setChecked(true);

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    goButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Running, 1000);

    // The test level places a wind source on the start position.
    QTRY_VERIFY_WITH_TIMEOUT(hudWindStored(game), 1000);

    QTest::keyClick(&game, Qt::Key_E);
    QTRY_VERIFY_WITH_TIMEOUT(!hudWindStored(game), 1000);
}

void GameFlowTest::collisionAppliesFiveSecondPenalty()
{
    GameHarness harness;
    Game &game = harness.game();
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findLevelButton(game, 1);
    QVERIFY(startButton != nullptr);
    QVERIFY(startButton->isEnabled());
    startButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1000);

    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    loadChecks.at(0)->setChecked(true);

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    goButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Running, 1000);

    // The test bird starts inside a hard obstacle. The first fixed update
    // must report a contact and subtract five seconds from the visible timer.
    QTRY_VERIFY_WITH_TIMEOUT(remainingSecondsFromHud(game) < 180, 1000);
    const int remaining = remainingSecondsFromHud(game);
    QVERIFY(remaining > 0);
    QVERIFY(remaining <= 176);
    QVERIFY(remaining >= 160);
}

void GameFlowTest::deliverAllLettersAndReturnToPostOffice()
{
    GameHarness harness;
    Game &game = harness.game();
    game.show();
    QTest::qWait(120);

    QVERIFY(game.state() == GameState::MainMenu);
    QPushButton *startButton = findLevelButton(game, 1);
    QVERIFY(startButton != nullptr);
    QVERIFY(startButton->isEnabled());
    startButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1000);

    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    for (QCheckBox *check : loadChecks) {
        check->setChecked(true);
    }

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    goButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Running, 1000);

    // All three mailboxes overlap the bird start in the test level. Each Q
    // launches the current letter, which is accepted by its mailbox on the
    // next fixed update. The post office covers the world, so the final
    // delivery also satisfies the return-to-post-office condition.
    QTest::keyClick(&game, Qt::Key_Q);
    QTest::qWait(300);
    QTest::keyClick(&game, Qt::Key_Q);
    QTest::qWait(300);
    QTest::keyClick(&game, Qt::Key_Q);
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Success, 2000);

    QVERIFY(hasVisibleLabel(game, QStringLiteral("配送成功")));
    QVERIFY(findVisibleButton(game, QStringLiteral("重试本关")) != nullptr);

    JsonFileStorage storedFile(harness.savePath());
    SaveData storedProgress;
    QVERIFY(storedProgress.load(&storedFile) == SaveResult::Normal);
    QCOMPARE(storedProgress.unlockedLevel(), 2);
    QVERIFY(storedProgress.bestScore(1) >= 300);
    QVERIFY(storedProgress.bestScore(1) <= 480);
    QVERIFY(!storedProgress.isSoundEnabled());

    QPushButton *retryButton = findVisibleButton(game, QStringLiteral("重试本关"));
    QVERIFY(retryButton != nullptr);
    retryButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1000);

    QPushButton *backButton = findVisibleButton(game, QStringLiteral("返回主菜单"));
    QVERIFY(backButton != nullptr);
    backButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::MainMenu, 1000);
    QPushButton *level2Button = findLevelButton(game, 2);
    QVERIFY(level2Button != nullptr);
    QVERIFY(level2Button->isEnabled());
}

void GameFlowTest::enteringPostOfficeWithPendingLettersOpensLoadout()
{
    GameHarness harness;
    Game &game = harness.game();
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findLevelButton(game, 1);
    QVERIFY(startButton != nullptr);
    QVERIFY(startButton->isEnabled());
    startButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1000);

    // Carry only A. B and C stay pending, so leaving the post office and
    // coming back must trigger the replenishment screen.
    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    loadChecks.at(0)->setChecked(true);

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    goButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Running, 1000);

    // The bird starts inside the post office. With pending letters still on
    // the counter the HUD shows an explicit "取信" button; clicking it opens
    // the replenishment loadout page.
    QPushButton *pickupButton = game.findChild<QPushButton *>(QStringLiteral("pickupButton"));
    QVERIFY(pickupButton != nullptr);
    QTRY_VERIFY_WITH_TIMEOUT(pickupButton->isVisible(), 1500);
    pickupButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1500);
    QVERIFY(findVisibleButton(game, QStringLiteral("补装并出发")) != nullptr);
    QVERIFY(findVisibleButton(game, QStringLiteral("继续飞行")) != nullptr);

    const QList<QCheckBox *> pendingChecks = findVisibleLoadChecks(game);
    QCOMPARE(pendingChecks.size(), 2);
    for (QCheckBox *check : pendingChecks) {
        check->setChecked(true);
    }

    QPushButton *submitButton = findVisibleButton(game, QStringLiteral("补装并出发"));
    QVERIFY(submitButton != nullptr);
    submitButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Running, 1000);

    QTest::keyClick(&game, Qt::Key_Q);
    QTest::qWait(300);
    QTest::keyClick(&game, Qt::Key_Q);
    QTest::qWait(300);
    QTest::keyClick(&game, Qt::Key_Q);
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Success, 2000);
    QVERIFY(hasVisibleLabel(game, QStringLiteral("配送成功")));
}

QTEST_MAIN(GameFlowTest)
#include "tst_game_flow.moc"
