#include <QApplication>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QtTest>

#include "control/Game.h"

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
    void collisionAppliesFiveSecondPenalty();
    void deliverAllLettersAndReturnToPostOffice();
    void enteringPostOfficeWithPendingLettersOpensLoadout();
};

void GameFlowTest::collisionAppliesFiveSecondPenalty()
{
    Game game;
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findVisibleButton(game, QStringLiteral("开始游戏"));
    QVERIFY(startButton != nullptr);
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
    Game game;
    game.show();
    QTest::qWait(120);

    QVERIFY(game.state() == GameState::MainMenu);
    QPushButton *startButton = findVisibleButton(game, QStringLiteral("开始游戏"));
    QVERIFY(startButton != nullptr);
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
    QTest::qWait(100);
    QTest::keyClick(&game, Qt::Key_Q);
    QTest::qWait(100);
    QTest::keyClick(&game, Qt::Key_Q);
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Success, 2000);

    QVERIFY(hasVisibleLabel(game, QStringLiteral("配送成功")));
    QVERIFY(findVisibleButton(game, QStringLiteral("重试本关")) != nullptr);

    QPushButton *retryButton = findVisibleButton(game, QStringLiteral("重试本关"));
    QVERIFY(retryButton != nullptr);
    retryButton->click();
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 1000);
}

void GameFlowTest::enteringPostOfficeWithPendingLettersOpensLoadout()
{
    Game game;
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findVisibleButton(game, QStringLiteral("开始游戏"));
    QVERIFY(startButton != nullptr);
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

    for (int i = 0; i < 10 && game.state() == GameState::Running; ++i) {
        QTest::keyClick(&game, Qt::Key_Space);
        QTest::qWait(190);
    }

    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Loadout, 3000);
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
    QTest::qWait(100);
    QTest::keyClick(&game, Qt::Key_Q);
    QTest::qWait(100);
    QTest::keyClick(&game, Qt::Key_Q);
    QTRY_VERIFY_WITH_TIMEOUT(game.state() == GameState::Success, 2000);
    QVERIFY(hasVisibleLabel(game, QStringLiteral("配送成功")));
}

QTEST_MAIN(GameFlowTest)
#include "tst_game_flow.moc"
