#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QSet>
#include <QString>
#include <QStringList>

#include <memory>

#include "GameClock.h"
#include "GameState.h"
#include "ScoreCounter.h"
#include "presentation/ResourceManager.h"

class Bird;
class DeliveryTask;
class GameUi;
class Level;
class QFocusEvent;
class QKeyEvent;
class QResizeEvent;
class QTimer;
class QGraphicsScene;

class Game : public QGraphicsView
{
    Q_OBJECT

public:
    explicit Game(QWidget *parent = nullptr);
    ~Game() override;

    GameState state() const;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private slots:
    void gameLoop();
    void onStartGame();
    void onLoadoutSubmitted(const QStringList &ids);
    void onLoadoutCancelled();
    void onResume();
    void onRetry();
    void onMainMenu();
    void onQuit();

private:
    void enterMainMenu();
    bool startLevel(int levelId);
    void enterLoadout();
    void startFlying();
    void togglePause();
    void requestDrop();
    void requestSelectLetter(const QString &id);
    void restartGame();
    void settle(bool success, const QString &reason);
    void updateRunning(qreal dt);
    bool resolveCollisions();
    void processLetters();
    void processRecovery();
    void processPostOffice();
    void updateCamera();
    void syncUi();
    void preloadResources();
    void clearInput();
    void updateHorizontalInput();
    bool hasPendingLetters() const;

    QGraphicsScene *m_scene = nullptr;
    ResourceManager m_resources;
    std::unique_ptr<GameUi> m_ui;

    std::unique_ptr<Level> m_level;
    std::unique_ptr<DeliveryTask> m_task;
    std::unique_ptr<Bird> m_bird;
    GameClock m_clock;
    ScoreCounter m_score;

    QTimer *m_timer = nullptr;
    QSet<QString> m_contacting;

    GameState m_state = GameState::MainMenu;
    int m_currentLevel = 1;
    qreal m_accumulator = 0.0;
    bool m_keyA = false;
    bool m_keyD = false;
    bool m_birdWasInPostOffice = false;
    bool m_settled = false;
};

#endif // GAME_H
