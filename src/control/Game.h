#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QSet>
#include <QString>
#include <QStringList>

#include <memory>

#include "EasterEggManager.h"
#include "GameClock.h"
#include "GameEvent.h"
#include "GameState.h"
#include "SaveData.h"
#include "ScoreCounter.h"
#include "presentation/AudioManager.h"
#include "presentation/ResourceManager.h"
#include "storage/JsonFileStorage.h"

class Bird;
class DeliveryTask;
class GameUi;
class Level;
class WindField;
class QFocusEvent;
class QKeyEvent;
class QResizeEvent;
class QTimer;
class QGraphicsScene;

class Game : public QGraphicsView
{
    Q_OBJECT

public:
    explicit Game(QWidget *parent = nullptr, const QString &savePath = QString());
    ~Game() override;

    GameState state() const;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private slots:
    void gameLoop();
    void onLevelSelected(int levelId);
    void onLoadoutSubmitted(const QStringList &ids);
    void onLoadoutCancelled();
    void onResume();
    void onRetry();
    void onMainMenu();
    void onQuit();
    void onHelpRequested();
    void onHelpClosed();
    void onSoundToggleRequested();

private:
    void enterMainMenu();
    bool startLevel(int levelId, bool isRetry = false);
    void enterLoadout();
    void startFlying();
    void togglePause();
    void requestDrop();
    void requestSelectLetter(const QString &id);
    void requestReleaseWind();
    void applyWindForces(qreal dt);
    void processWind(qreal dt);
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
    void preloadAudio();
    void clearInput();
    void updateHorizontalInput();
    void notifyEvent(GameEvent event,
                     const QString &objectKey = QString(),
                     const QString &letterId = QString(),
                     const QString &mailboxAddress = QString());
    bool hasPendingLetters() const;

    QGraphicsScene *m_scene = nullptr;
    ResourceManager m_resources;
    AudioManager m_audio;
    std::unique_ptr<GameUi> m_ui;
    JsonFileStorage m_storage;
    SaveData m_saveData;

    std::unique_ptr<Level> m_level;
    std::unique_ptr<DeliveryTask> m_task;
    std::unique_ptr<Bird> m_bird;
    std::unique_ptr<WindField> m_tempWindField;
    GameClock m_clock;
    ScoreCounter m_score;
    EasterEggManager m_eggs;

    QTimer *m_timer = nullptr;
    QSet<QString> m_contacting;

    GameState m_state = GameState::MainMenu;
    GameState m_stateBeforeHelp = GameState::MainMenu;
    QString m_startupMessage;
    int m_currentLevel = 1;
    qreal m_accumulator = 0.0;
    bool m_keyA = false;
    bool m_keyD = false;
    bool m_birdWasInPostOffice = false;
    bool m_birdWasInNarrowPassage = false;
    bool m_roundIsRetry = false;
    bool m_settled = false;
};

#endif // GAME_H
