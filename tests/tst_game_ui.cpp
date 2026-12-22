#include <QApplication>
#include <QCheckBox>
#include <QCoreApplication>
#include <QDir>
#include <QFocusEvent>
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

void saveScreenshot(QWidget &widget, const QString &name)
{
    const QString directory = qEnvironmentVariable("FLYBIRD_SHOT_DIR");
    if (directory.isEmpty()) {
        return;
    }
    QDir().mkpath(directory);
    widget.grab().save(QDir(directory).filePath(name));
}

} // namespace

class GameUiTest : public QObject
{
    Q_OBJECT

private slots:
    void menuLoadoutRunningPauseRetryFlow();
    void focusOutPausesRunningGame();
    void loadoutRequiresASelection();
};

void GameUiTest::menuLoadoutRunningPauseRetryFlow()
{
    Game game;
    game.show();
    QTest::qWait(120);

    QVERIFY(game.state() == GameState::MainMenu);
    saveScreenshot(game, QStringLiteral("01-main-menu.png"));

    QPushButton *startButton = findVisibleButton(game, QStringLiteral("开始游戏"));
    QVERIFY(startButton != nullptr);
    startButton->click();
    QTest::qWait(80);

    QVERIFY(game.state() == GameState::Loadout);
    saveScreenshot(game, QStringLiteral("02-loadout.png"));

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    QVERIFY(!goButton->isEnabled());

    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    loadChecks.at(0)->setChecked(true);
    loadChecks.at(1)->setChecked(true);
    QVERIFY(goButton->isEnabled());

    goButton->click();
    QTest::qWait(80);
    QVERIFY(game.state() == GameState::Running);
    saveScreenshot(game, QStringLiteral("03-running.png"));

    // The real keyboard focus must be on Game, not on the overlay or viewport.
    QCOMPARE(QApplication::focusWidget(), static_cast<QWidget *>(&game));
    QTest::keyClick(QApplication::focusWidget(), Qt::Key_Escape);
    QVERIFY(game.state() == GameState::Paused);
    QTest::keyClick(QApplication::focusWidget(), Qt::Key_Escape);
    QVERIFY(game.state() == GameState::Running);

    QTest::keyClick(&game, Qt::Key_Escape);
    QVERIFY(game.state() == GameState::Paused);
    saveScreenshot(game, QStringLiteral("04-paused.png"));

    QPushButton *resumeButton = findVisibleButton(game, QStringLiteral("继续游戏"));
    QVERIFY(resumeButton != nullptr);
    resumeButton->click();
    QTest::qWait(80);
    QVERIFY(game.state() == GameState::Running);

    QTest::keyClick(&game, Qt::Key_Escape);
    QVERIFY(game.state() == GameState::Paused);

    QPushButton *retryButton = findVisibleButton(game, QStringLiteral("重试本关"));
    QVERIFY(retryButton != nullptr);
    retryButton->click();
    QTest::qWait(80);
    QVERIFY(game.state() == GameState::Loadout);
    saveScreenshot(game, QStringLiteral("05-loadout-after-retry.png"));

    QPushButton *backButton = findVisibleButton(game, QStringLiteral("返回主菜单"));
    QVERIFY(backButton != nullptr);
    backButton->click();
    QTest::qWait(80);
    QVERIFY(game.state() == GameState::MainMenu);
    saveScreenshot(game, QStringLiteral("06-main-menu-after-return.png"));
}

void GameUiTest::focusOutPausesRunningGame()
{
    Game game;
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findVisibleButton(game, QStringLiteral("开始游戏"));
    QVERIFY(startButton != nullptr);
    startButton->click();
    QTest::qWait(80);

    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    loadChecks.at(0)->setChecked(true);

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    goButton->click();
    QTest::qWait(80);
    QVERIFY(game.state() == GameState::Running);

    QFocusEvent focusOut(QEvent::FocusOut, Qt::ActiveWindowFocusReason);
    QCoreApplication::sendEvent(&game, &focusOut);
    QVERIFY(game.state() == GameState::Paused);
}

void GameUiTest::loadoutRequiresASelection()
{
    Game game;
    game.show();
    QTest::qWait(120);

    QPushButton *startButton = findVisibleButton(game, QStringLiteral("开始游戏"));
    QVERIFY(startButton != nullptr);
    startButton->click();
    QTest::qWait(80);
    QVERIFY(game.state() == GameState::Loadout);

    QPushButton *goButton = findVisibleButton(game, QStringLiteral("出发"));
    QVERIFY(goButton != nullptr);
    QVERIFY(!goButton->isEnabled());

    const QList<QCheckBox *> loadChecks = findVisibleLoadChecks(game);
    QCOMPARE(loadChecks.size(), 3);
    loadChecks.at(0)->setChecked(true);
    QVERIFY(goButton->isEnabled());
    loadChecks.at(0)->setChecked(false);
    QVERIFY(!goButton->isEnabled());
}

QTEST_MAIN(GameUiTest)
#include "tst_game_ui.moc"
