#include "Game.h"

#include "LevelRepository.h"
#include "EventContext.h"
#include "presentation/GameUi.h"

#include "domain/Bird.h"
#include "domain/DeliveryTask.h"
#include "domain/GameConstants.h"
#include "domain/Letter.h"
#include "domain/Level.h"
#include "domain/Mailbox.h"
#include "domain/StaticObstacle.h"
#include "domain/WindField.h"
#include "domain/WindSource.h"

#include <QColor>
#include <QDebug>
#include <QFocusEvent>
#include <QFont>
#include <QFrame>
#include <QGraphicsScene>
#include <QIcon>
#include <QKeyEvent>
#include <QLineF>
#include <QPainter>
#include <QResizeEvent>
#include <QTimer>
#include <QTransform>
#include <QtMath>

#include <utility>

Game::Game(QWidget *parent, const QString &savePath)
    : QGraphicsView(parent)
    , m_storage(savePath)
{
    setWindowTitle(QStringLiteral("候鸟邮局"));
    setMinimumSize(960, 540);
    resize(1280, 720);

    QFont uiFont;
    uiFont.setFamilies({QStringLiteral("Microsoft YaHei UI"),
                        QStringLiteral("Microsoft YaHei"),
                        QStringLiteral("SimSun"),
                        QStringLiteral("Noto Sans CJK SC")});
    uiFont.setPointSize(10);
    setFont(uiFont);
    viewport()->setFont(uiFont);

    setFocusPolicy(Qt::StrongFocus);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setDragMode(QGraphicsView::NoDrag);
    setBackgroundBrush(QColor(QStringLiteral("#d8e8f1")));
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    setTransformationAnchor(QGraphicsView::AnchorViewCenter);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);

    preloadResources();
    setWindowIcon(QIcon(m_resources.pixmap(QStringLiteral(":/assets/bird/bird_idle.png"))));

    const SaveResult saveResult = m_saveData.load(&m_storage);
    if (saveResult == SaveResult::Corrupt) {
        m_startupMessage = QStringLiteral("存档损坏，已保留并备份原文件；本次会话不会自动写回。");
    } else if (saveResult == SaveResult::Incompatible) {
        m_startupMessage = QStringLiteral("存档版本不兼容，已保留原文件；本次会话不会自动写回。");
    } else if (saveResult == SaveResult::ReadWriteError) {
        m_startupMessage = QStringLiteral("无法读取存档，本次会话不会自动覆盖原文件。");
    }
    m_audio.setEnabled(m_saveData.isSoundEnabled());
    preloadAudio();
    m_score.setBestScores(m_saveData.bestScores());

    m_scene = new QGraphicsScene(this);
    m_scene->setSceneRect(0.0, 0.0, GameConstants::WorldWidth, GameConstants::WorldHeight);
    setScene(m_scene);

    m_ui = std::make_unique<GameUi>(this, &m_resources, &m_audio);
    m_ui->bind(m_scene);
    m_ui->setSoundEnabled(m_audio.isEnabled());

    connect(m_ui.get(), &GameUi::levelSelected, this, &Game::onLevelSelected);
    connect(m_ui.get(), &GameUi::quitRequested, this, &Game::onQuit);
    connect(m_ui.get(), &GameUi::loadoutSubmitted, this, &Game::onLoadoutSubmitted);
    connect(m_ui.get(), &GameUi::loadoutCancelled, this, &Game::onLoadoutCancelled);
    connect(m_ui.get(), &GameUi::resumeRequested, this, &Game::onResume);
    connect(m_ui.get(), &GameUi::retryRequested, this, &Game::onRetry);
    connect(m_ui.get(), &GameUi::mainMenuRequested, this, &Game::onMainMenu);
    connect(m_ui.get(), &GameUi::helpRequested, this, &Game::onHelpRequested);
    connect(m_ui.get(), &GameUi::helpClosed, this, &Game::onHelpClosed);
    connect(m_ui.get(), &GameUi::soundToggleRequested, this, &Game::onSoundToggleRequested);

    m_timer = new QTimer(this);
    m_timer->setTimerType(Qt::PreciseTimer);
    connect(m_timer, &QTimer::timeout, this, &Game::gameLoop);

    enterMainMenu();
    if (!m_startupMessage.isEmpty() && m_ui != nullptr) {
        m_ui->showError(m_startupMessage);
        m_startupMessage.clear();
    }
    m_timer->start(GameConstants::FrameIntervalMs);
}

Game::~Game()
{
    if (m_timer != nullptr) {
        m_timer->stop();
    }
    if (m_ui != nullptr) {
        m_ui->clearWorld();
        m_ui.reset();
    }
}

GameState Game::state() const
{
    return m_state;
}

void Game::preloadResources()
{
    const QStringList paths = {
        QStringLiteral(":/assets/bird/bird_idle.png"),
        QStringLiteral(":/assets/bird/bird_flap_up.png"),
        QStringLiteral(":/assets/bird/bird_flap_down.png"),
        QStringLiteral(":/assets/bird/bird_glide.png"),
        QStringLiteral(":/assets/bird/bird_wind_glow.png"),
        QStringLiteral(":/assets/common/missing_placeholder.png"),
        QStringLiteral(":/assets/letter/letter_a.png"),
        QStringLiteral(":/assets/letter/letter_b.png"),
        QStringLiteral(":/assets/letter/letter_c.png"),
        QStringLiteral(":/assets/level/bg_level_1.png"),
        QStringLiteral(":/assets/level/bg_level_2.png"),
        QStringLiteral(":/assets/level/bg_level_3.png"),
        QStringLiteral(":/assets/level/obstacle_hard_tile.png"),
        QStringLiteral(":/assets/level/obstacle_safe_top.png"),
        QStringLiteral(":/assets/level/post_office_zone.png"),
        QStringLiteral(":/assets/level/recovery_point.png"),
        QStringLiteral(":/assets/mailbox/mailbox_a_empty.png"),
        QStringLiteral(":/assets/mailbox/mailbox_a_received.png"),
        QStringLiteral(":/assets/mailbox/mailbox_b_empty.png"),
        QStringLiteral(":/assets/mailbox/mailbox_b_received.png"),
        QStringLiteral(":/assets/mailbox/mailbox_c_empty.png"),
        QStringLiteral(":/assets/mailbox/mailbox_c_received.png"),
        QStringLiteral(":/assets/ui/bubble_bg.png"),
        QStringLiteral(":/assets/ui/icon_sound_off.png"),
        QStringLiteral(":/assets/ui/icon_sound_on.png"),
        QStringLiteral(":/assets/ui/icon_wind_empty.png"),
        QStringLiteral(":/assets/ui/icon_wind_stored.png"),
        QStringLiteral(":/assets/wind/wind_field_fixed.png"),
        QStringLiteral(":/assets/wind/wind_field_temp.png"),
        QStringLiteral(":/assets/wind/wind_source_available.png"),
        QStringLiteral(":/assets/wind/wind_source_cooldown.png"),
    };

    m_resources.preload(paths);
    if (!m_resources.missingKeys().isEmpty()) {
        qWarning() << "FlyBird missing resources:" << m_resources.missingKeys();
    }
}

void Game::preloadAudio()
{
    const QStringList names = {
        QStringLiteral("flap"),
        QStringLiteral("letter_launch"),
        QStringLiteral("letter_land"),
        QStringLiteral("letter_recover"),
        QStringLiteral("mailbox_deliver"),
        QStringLiteral("collision_penalty"),
        QStringLiteral("wind_collect"),
        QStringLiteral("wind_release"),
        QStringLiteral("ui_click"),
        QStringLiteral("level_success"),
        QStringLiteral("level_fail"),
        QStringLiteral("easter_egg_chime"),
    };

    m_audio.preload(names);
    if (!m_audio.missingNames().isEmpty()) {
        qWarning() << "FlyBird missing audio resources:" << m_audio.missingNames();
    }
}

void Game::enterMainMenu()
{
    clearInput();
    m_clock.reset();
    m_accumulator = 0.0;
    m_contacting.clear();
    m_settled = false;
    m_birdWasInPostOffice = false;
    m_birdWasInNarrowPassage = false;
    m_roundIsRetry = false;
    m_state = GameState::MainMenu;

    if (m_ui != nullptr) {
        m_ui->clearWorld();
        m_ui->clearOverlays();
    }

    m_level.reset();
    m_task.reset();
    m_bird.reset();
    m_tempWindField.reset();
    m_score.resetCurrent();

    resetTransform();
    if (m_scene != nullptr) {
        m_scene->setSceneRect(0.0, 0.0, GameConstants::WorldWidth, GameConstants::WorldHeight);
    }

    if (m_ui != nullptr) {
        m_ui->showMainMenu(m_saveData.unlockedLevel(), m_saveData.bestScores());
    }
    setFocus();
}

bool Game::startLevel(int levelId, bool isRetry)
{
    if (levelId < 1 || levelId > 3) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("关卡编号无效。"));
        }
        return false;
    }
    if (levelId > m_saveData.unlockedLevel()) {
        if (m_ui != nullptr) {
            if (m_state == GameState::MainMenu) {
                m_ui->showMainMenu(m_saveData.unlockedLevel(), m_saveData.bestScores());
                m_ui->showError(QStringLiteral("第 %1 关尚未解锁，请先完成前一关。").arg(levelId));
            } else {
                m_ui->showHint(QStringLiteral("第 %1 关尚未解锁。").arg(levelId));
            }
        }
        return false;
    }

    LevelRepository repository;
    QString error;
    std::unique_ptr<Level> newLevel = repository.load(levelId, &error);
    if (newLevel == nullptr) {
        if (m_ui != nullptr) {
            if (m_state == GameState::MainMenu) {
                m_ui->showMainMenu(m_saveData.unlockedLevel(), m_saveData.bestScores());
                m_ui->showError(error);
            } else {
                m_ui->showHint(error);
            }
        }
        return false;
    }

    clearInput();
    m_clock.reset();
    m_accumulator = 0.0;
    m_contacting.clear();
    m_score.resetCurrent();
    m_settled = false;

    if (m_ui != nullptr) {
        m_ui->clearWorld();
        m_ui->clearOverlays();
    }

    m_level = std::move(newLevel);
    m_task = std::make_unique<DeliveryTask>(levelId);
    m_bird = std::make_unique<Bird>(m_level->birdStart());
    m_tempWindField.reset();
    m_currentLevel = levelId;
    m_roundIsRetry = isRetry;
    m_birdWasInNarrowPassage = false;
    m_birdWasInPostOffice = m_level->isPostOffice(m_bird->position());
    m_eggs.startRound(levelId, isRetry);

    if (m_scene != nullptr) {
        m_scene->setSceneRect(0.0, 0.0, m_level->worldWidth(), m_level->worldHeight());
    }

    if (m_ui != nullptr) {
        m_ui->syncWorld(m_level.get(), m_task.get(), m_bird.get(), m_tempWindField.get());
    }

    enterLoadout();
    notifyEvent(GameEvent::EnterLevel);
    notifyEvent(GameEvent::OpenLoadout);
    return true;
}

void Game::enterLoadout()
{
    if (m_level == nullptr || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    m_clock.pause();
    m_accumulator = 0.0;
    clearInput();
    m_state = GameState::Loadout;
    m_birdWasInPostOffice = m_level->isPostOffice(m_bird->position());

    if (m_ui != nullptr) {
        m_ui->syncWorld(m_level.get(), m_task.get(), m_bird.get(), m_tempWindField.get());
        m_ui->showLoadout(m_level.get(), m_task.get());
    }
    updateCamera();
    setFocus();
}

void Game::startFlying()
{
    if (m_state != GameState::Loadout || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    if (!m_task->started()) {
        if (m_task->carriedCount() == 0) {
            if (m_ui != nullptr) {
                m_ui->showHint(QStringLiteral("请至少装载一封信再出发。"));
            }
            return;
        }
        m_task->startRound();
        m_clock.start();
    } else {
        m_clock.resume();
    }

    m_bird->applyLoad(m_task->carriedCount());
    m_birdWasInPostOffice = m_level->isPostOffice(m_bird->position());
    m_state = GameState::Running;
    m_accumulator = 0.0;
    clearInput();
    syncUi();
    notifyEvent(GameEvent::StartFlying);
    setFocus();
}

void Game::togglePause()
{
    if (m_state == GameState::Running) {
        m_clock.pause();
        m_accumulator = 0.0;
        clearInput();
        m_state = GameState::Paused;
        if (m_ui != nullptr) {
            m_ui->showPause();
        }
        return;
    }

    if (m_state == GameState::Paused) {
        m_state = GameState::Running;
        m_accumulator = 0.0;
        m_clock.resume();
        if (m_ui != nullptr) {
            syncUi();
        }
        setFocus();
    }
}

void Game::requestDrop()
{
    if (m_state != GameState::Running || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    if (m_task->currentLetter() == nullptr) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("当前没有可投出的信件。"));
        }
        return;
    }

    const qreal direction = static_cast<qreal>(m_bird->direction());
    const QPointF origin = m_bird->position()
        + QPointF(direction * (GameConstants::BirdDisplayWidth / 2.0 + 2.0), 0.0);
    const QPointF velocity(m_bird->velocity().x() + direction * GameConstants::LetterLaunchBoost,
                           GameConstants::LetterLaunchVelocityY);

    Letter *launched = m_task->launchCurrent(origin, velocity);
    if (launched == nullptr) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("当前没有可投出的信件。"));
        }
        return;
    }

    m_bird->applyLoad(m_task->carriedCount());
    m_audio.play(QStringLiteral("letter_launch"));
    notifyEvent(GameEvent::DropLetter, QString(), launched->id());
    syncUi();
}

void Game::requestSelectLetter(const QString &id)
{
    if (m_state != GameState::Running || m_task == nullptr) {
        return;
    }

    if (!m_task->selectLetter(id)) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("只能选择当前携带中的信件。"));
        }
        return;
    }
    syncUi();
}

bool Game::hasPendingLetters() const
{
    if (m_task == nullptr) {
        return false;
    }
    for (const auto &letter : m_task->letters()) {
        if (letter->state() == LetterState::PendingPickup) {
            return true;
        }
    }
    return false;
}

void Game::notifyEvent(GameEvent event,
                       const QString &objectKey,
                       const QString &letterId,
                       const QString &mailboxAddress)
{
    EventContext context;
    context.levelId = m_currentLevel;
    context.event = event;
    context.isRetry = event == GameEvent::RetryLevel ? true : m_roundIsRetry;
    if (m_task != nullptr) {
        context.remainingTime = m_task->remainingTime();
        context.roundTime = qMax(0.0, GameConstants::TimeLimitSeconds - context.remainingTime);
        context.carriedCount = m_task->carriedCount();
        context.deliveredCount = m_task->deliveredCount();
    }
    if (m_bird != nullptr) {
        context.birdPosition = m_bird->position();
    }
    context.objectKey = objectKey;
    context.letterId = letterId;
    context.mailboxAddress = mailboxAddress;

    const QVector<const EasterEggRule *> candidates = m_eggs.evaluate(event, context);
    if (candidates.isEmpty()) {
        return;
    }
    if (m_ui != nullptr && m_ui->isHintVisible()) {
        return;
    }

    const int selectedId = EasterEggManager::selectCandidate(candidates);
    const EasterEggRule *rule = m_eggs.catalog().rule(selectedId);
    if (rule == nullptr) {
        return;
    }

    if (m_ui != nullptr) {
        m_ui->showFeedback(rule->code, rule->line);
    }
    m_audio.play(rule->audioId.isEmpty()
                     ? QStringLiteral("easter_egg_chime")
                     : rule->audioId);
    m_eggs.recordShown(rule->id);
}

void Game::restartGame()
{
    if (m_level != nullptr) {
        notifyEvent(GameEvent::RetryLevel);
    }
    startLevel(m_currentLevel, true);
}

void Game::settle(bool success, const QString &reason)
{
    if (m_settled) {
        return;
    }
    m_settled = true;

    m_clock.pause();
    m_accumulator = 0.0;
    clearInput();

    QString finalReason = reason;
    if (success) {
        m_score.calculate(m_task != nullptr ? m_task->remainingTime() : 0.0);
        m_score.updateBest(m_currentLevel, m_score.currentScore());
        m_saveData.updateBest(m_currentLevel, m_score.currentScore());
        m_saveData.unlockNext(m_currentLevel);
        if (!m_saveData.save(&m_storage)) {
            finalReason += QStringLiteral("\n存档写入失败：%1").arg(m_saveData.lastError());
        }
        m_audio.play(QStringLiteral("level_success"));
    } else {
        m_score.resetCurrent();
        m_audio.play(QStringLiteral("level_fail"));
    }

    if (m_task != nullptr) {
        m_task->markSettled();
    }

    m_state = success ? GameState::Success : GameState::Failed;
    if (m_ui != nullptr) {
        m_ui->showResult(success, m_score.currentScore(), finalReason);
    }
    notifyEvent(success ? GameEvent::LevelSuccess : GameEvent::LevelFail);
    setFocus();
}

void Game::updateRunning(qreal dt)
{
    if (m_state != GameState::Running || m_level == nullptr
        || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    m_eggs.update(dt);
    applyWindForces(dt);

    m_bird->updatePosition(dt);
    m_bird->clampHorizontally(m_level->worldWidth());

    const bool inNarrowPassage = m_level->isNarrowPassage(m_bird->position());
    if (inNarrowPassage && !m_birdWasInNarrowPassage) {
        notifyEvent(GameEvent::EnterNarrowPassage);
    }
    m_birdWasInNarrowPassage = inNarrowPassage;

    for (const auto &letter : m_task->letters()) {
        letter->updatePosition(dt);
    }
    processWind(dt);

    m_task->advanceTime(dt);
    resolveCollisions();
    if (m_task->timeExpired()) {
        settle(false, QStringLiteral("时间耗尽"));
        return;
    }

    processLetters();
    processRecovery();
    processPostOffice();
}

void Game::applyWindForces(qreal dt)
{
    if (m_state != GameState::Running || m_level == nullptr
        || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    auto containsPoint = [this](const QPointF &point) {
        for (const auto &source : m_level->windSources()) {
            if (source->fixedField().contains(point)) {
                return true;
            }
        }
        return m_tempWindField != nullptr
            && !m_tempWindField->isExpired()
            && m_tempWindField->contains(point);
    };

    if (containsPoint(m_bird->position())) {
        m_bird->windForce(GameConstants::BirdWindLiftAcceleration,
                          GameConstants::BirdWindMaxUpwardSpeed,
                          dt);
    }

    for (const auto &letter : m_task->letters()) {
        if (letter->state() != LetterState::InFlight) {
            continue;
        }
        if (containsPoint(letter->position())) {
            letter->windForce(GameConstants::LetterWindLiftAcceleration,
                              GameConstants::LetterWindMaxUpwardSpeed,
                              dt);
        }
    }
}

void Game::processWind(qreal dt)
{
    if (m_state != GameState::Running || m_level == nullptr
        || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    for (const auto &source : m_level->windSources()) {
        source->update(dt);
    }

    bool tempFieldExpired = false;
    if (m_tempWindField != nullptr) {
        m_tempWindField->update(dt);
        if (m_tempWindField->isExpired()) {
            m_tempWindField.reset();
            tempFieldExpired = true;
        }
    }
    if (tempFieldExpired) {
        notifyEvent(GameEvent::WindFieldExpired);
    }

    if (m_bird->hasStoredWind()) {
        return;
    }

    for (const auto &source : m_level->windSources()) {
        if (!source->isAvailable()) {
            continue;
        }
        if (QLineF(m_bird->position(), source->markerPosition()).length()
            > source->radius()) {
            continue;
        }
        if (source->collect()) {
            m_bird->storeWind();
            m_audio.play(QStringLiteral("wind_collect"));
            notifyEvent(GameEvent::CollectWind, source->id());
            break;
        }
    }
}

void Game::requestReleaseWind()
{
    if (m_state != GameState::Running || m_bird == nullptr) {
        return;
    }
    if (!m_bird->hasStoredWind()) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("还没有储存风力，先靠近风源收集。"));
        }
        return;
    }
    if (m_tempWindField != nullptr && !m_tempWindField->isExpired()) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("当前已有临时风场，等待它消失后再释放。"));
        }
        return;
    }

    const QPointF center = m_bird->position()
        + QPointF(0.0, GameConstants::TemporaryWindFieldOffsetY);
    const QRectF range(center.x() - GameConstants::WindFieldWidth / 2.0,
                       center.y() - GameConstants::WindFieldHeight / 2.0,
                       GameConstants::WindFieldWidth,
                       GameConstants::WindFieldHeight);
    auto field = std::make_unique<WindField>(
        range, true, GameConstants::TemporaryWindFieldLifeSeconds);

    if (!m_bird->consumeWind()) {
        return;
    }
    m_tempWindField = std::move(field);
    m_audio.play(QStringLiteral("wind_release"));
    notifyEvent(GameEvent::ReleaseWind);
    syncUi();
}

bool Game::resolveCollisions()
{
    if (m_level == nullptr || m_task == nullptr || m_bird == nullptr) {
        return false;
    }

    QSet<QString> newContacts;
    bool penaltyApplied = false;
    QString firstPenaltyKey;

    for (const auto &obstacle : m_level->obstacles()) {
        const QRectF bounds = obstacle->bounds();
        const QRectF birdRect = m_bird->collisionRect();
        if (!birdRect.intersects(bounds)) {
            continue;
        }

        const ContactSide side = obstacle->contactSide(birdRect);
        if (side == ContactSide::Top && obstacle->topSafe()) {
            m_bird->standOn(bounds.top());
            newContacts.insert(obstacle->id());
            continue;
        }

        m_bird->resolvePenetration(bounds, side);
        newContacts.insert(obstacle->id());
        if (!m_contacting.contains(obstacle->id())) {
            m_task->applyPenalty(GameConstants::ContactPenaltySeconds);
            penaltyApplied = true;
            if (firstPenaltyKey.isEmpty()) {
                firstPenaltyKey = obstacle->id();
            }
        }
    }

    if (m_bird->collisionRect().top() < 0.0) {
        m_bird->clampTop(0.0);
        newContacts.insert(QStringLiteral("@top"));
        if (!m_contacting.contains(QStringLiteral("@top"))) {
            m_task->applyPenalty(GameConstants::ContactPenaltySeconds);
            penaltyApplied = true;
            if (firstPenaltyKey.isEmpty()) {
                firstPenaltyKey = QStringLiteral("@top");
            }
        }
    }

    if (m_bird->collisionRect().bottom() > m_level->worldHeight()) {
        m_bird->clampBottom(m_level->worldHeight());
        newContacts.insert(QStringLiteral("@bottom"));
        if (!m_contacting.contains(QStringLiteral("@bottom"))) {
            m_task->applyPenalty(GameConstants::ContactPenaltySeconds);
            penaltyApplied = true;
            if (firstPenaltyKey.isEmpty()) {
                firstPenaltyKey = QStringLiteral("@bottom");
            }
        }
    }

    m_contacting = newContacts;
    if (penaltyApplied) {
        m_audio.play(QStringLiteral("collision_penalty"));
        notifyEvent(GameEvent::Collision, firstPenaltyKey);
    }
    return penaltyApplied;
}

void Game::processLetters()
{
    if (m_level == nullptr || m_task == nullptr) {
        return;
    }

    for (const auto &letter : m_task->letters()) {
        if (letter->state() != LetterState::InFlight) {
            continue;
        }

        bool delivered = false;
        for (const auto &mailbox : m_level->mailboxes()) {
            if (mailbox->isReceived() || !mailbox->matches(*letter)) {
                continue;
            }
            if (mailbox->containsPath(letter->lastPosition(), letter->position())) {
                if (mailbox->receive(letter->id())) {
                    m_task->markDelivered(letter->id());
                    m_audio.play(QStringLiteral("mailbox_deliver"));
                    notifyEvent(GameEvent::MarkDelivered,
                                QString(),
                                letter->id(),
                                mailbox->address());
                }
                delivered = true;
                break;
            }
        }
        if (delivered) {
            continue;
        }

        const qreal halfWidth = GameConstants::LetterCollisionWidth / 2.0;
        const qreal halfHeight = GameConstants::LetterCollisionHeight / 2.0;
        const QPointF position = letter->position();
        const QPointF lastPosition = letter->lastPosition();
        const QRectF letterRect(position.x() - halfWidth,
                                position.y() - halfHeight,
                                GameConstants::LetterCollisionWidth,
                                GameConstants::LetterCollisionHeight);
        const QRectF previousRect(lastPosition.x() - halfWidth,
                                  lastPosition.y() - halfHeight,
                                  GameConstants::LetterCollisionWidth,
                                  GameConstants::LetterCollisionHeight);

        if (letterRect.bottom() >= m_level->worldHeight()) {
            if (letter->land(QPointF(position.x(), m_level->worldHeight() - halfHeight))) {
                m_audio.play(QStringLiteral("letter_land"));
                notifyEvent(GameEvent::LetterLanded, QString(), letter->id());
            }
            continue;
        }

        for (const auto &obstacle : m_level->obstacles()) {
            const QRectF bounds = obstacle->bounds();
            if (letterRect.intersects(bounds)
                && previousRect.bottom() <= bounds.top() + 0.001
                && letterRect.bottom() >= bounds.top()) {
                if (letter->land(QPointF(position.x(), bounds.top() - halfHeight))) {
                    m_audio.play(QStringLiteral("letter_land"));
                    notifyEvent(GameEvent::LetterLanded, QString(), letter->id());
                }
                const QString recoveryPointId = obstacle->recoveryPointId();
                if (!recoveryPointId.isEmpty()) {
                    const auto recoveryPoint = m_level->recoveryPoint(recoveryPointId);
                    if (recoveryPoint.has_value()) {
                        letter->relocate(QPointF(
                            recoveryPoint->x(),
                            recoveryPoint->y() - GameConstants::RecoveryPointHeight / 2.0));
                    }
                }
                break;
            }
        }
    }
}

void Game::processRecovery()
{
    if (m_task == nullptr || m_bird == nullptr) {
        return;
    }

    bool recoveredAny = false;
    QString recoveredLetterId;
    for (const auto &letter : m_task->letters()) {
        if (letter->state() != LetterState::Landed) {
            continue;
        }
        if (letter->canRecover(m_bird->position())
            && m_task->recoverLetter(letter->id())) {
            recoveredAny = true;
            recoveredLetterId = letter->id();
        }
    }

    if (recoveredAny) {
        m_bird->applyLoad(m_task->carriedCount());
        m_audio.play(QStringLiteral("letter_recover"));
        notifyEvent(GameEvent::RecoverLetter, QString(), recoveredLetterId);
    }
}

void Game::processPostOffice()
{
    if (m_level == nullptr || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    const bool inside = m_level->isPostOffice(m_bird->position());

    if (m_task->deliveredCount() == GameConstants::MaxLetters && inside) {
        m_task->markReturned();
        if (m_task->canSucceed()) {
            settle(true, QStringLiteral("三封信全部送达，并安全返回邮局。"));
            return;
        }
    }

    if (inside && !m_birdWasInPostOffice && hasPendingLetters()) {
        m_birdWasInPostOffice = inside;
        enterLoadout();
        notifyEvent(GameEvent::OpenLoadout);
        return;
    }

    m_birdWasInPostOffice = inside;
}

void Game::updateCamera()
{
    if (m_level == nullptr || m_bird == nullptr || viewport()->height() <= 0) {
        return;
    }

    const qreal scale = static_cast<qreal>(viewport()->height()) / m_level->worldHeight();
    if (scale <= 0.0) {
        return;
    }

    setTransform(QTransform::fromScale(scale, scale));

    const qreal visibleWidth = static_cast<qreal>(viewport()->width()) / scale;
    const qreal maxCenterX = m_level->worldWidth() - visibleWidth / 2.0;
    const qreal centerX = qBound(visibleWidth / 2.0,
                                 m_bird->position().x(),
                                 qMax(visibleWidth / 2.0, maxCenterX));
    centerOn(centerX, m_level->worldHeight() / 2.0);
}

void Game::syncUi()
{
    if (m_ui == nullptr || m_level == nullptr || m_task == nullptr || m_bird == nullptr) {
        return;
    }

    m_ui->syncWorld(m_level.get(), m_task.get(), m_bird.get(), m_tempWindField.get());

    const Letter *current = m_task->currentLetter();
    const QString targetAddress = current != nullptr ? current->targetAddress() : QString();
    m_ui->showStatusBar(m_score.currentScore(),
                        m_task->remainingTime(),
                        m_task->carriedCount(),
                        m_bird->hasStoredWind(),
                        targetAddress,
                        m_task->deliveredCount());

    updateCamera();
}

void Game::gameLoop()
{
    if (m_state != GameState::Running) {
        return;
    }

    const qreal rawDt = m_clock.takeDt();
    if (rawDt <= 0.0) {
        return;
    }

    m_accumulator += rawDt;
    int steps = 0;
    while (m_accumulator + 1e-12 >= GameConstants::FixedStepSeconds
           && steps < GameConstants::MaxStepsPerFrame
           && m_state == GameState::Running) {
        updateRunning(GameConstants::FixedStepSeconds);
        m_accumulator -= GameConstants::FixedStepSeconds;
        ++steps;
        if (m_state != GameState::Running) {
            break;
        }
    }

    if (m_state != GameState::Running) {
        m_accumulator = 0.0;
        return;
    }
    if (steps >= GameConstants::MaxStepsPerFrame
        && m_accumulator >= GameConstants::FixedStepSeconds) {
        m_accumulator = 0.0;
    }

    syncUi();
}

void Game::keyPressEvent(QKeyEvent *event)
{
    const int key = event->key();

    if (m_state == GameState::Running && (key == Qt::Key_A || key == Qt::Key_D)) {
        if (key == Qt::Key_A) {
            m_keyA = true;
        } else {
            m_keyD = true;
        }
        updateHorizontalInput();
        event->accept();
        return;
    }

    if (m_state == GameState::Running) {
        if (key == Qt::Key_Space) {
            if (!event->isAutoRepeat() && m_bird != nullptr) {
                if (m_bird->flap()) {
                    m_audio.play(QStringLiteral("flap"));
                }
            }
            event->accept();
            return;
        }
        if (key == Qt::Key_Q) {
            if (!event->isAutoRepeat()) {
                requestDrop();
            }
            event->accept();
            return;
        }
        if (key == Qt::Key_E) {
            if (!event->isAutoRepeat()) {
                requestReleaseWind();
            }
            event->accept();
            return;
        }
        if (key == Qt::Key_1 || key == Qt::Key_2 || key == Qt::Key_3) {
            if (!event->isAutoRepeat()) {
                const QString id = key == Qt::Key_1 ? QStringLiteral("A")
                    : key == Qt::Key_2 ? QStringLiteral("B")
                                       : QStringLiteral("C");
                requestSelectLetter(id);
            }
            event->accept();
            return;
        }
        if (key == Qt::Key_Escape) {
            if (!event->isAutoRepeat()) {
                togglePause();
            }
            event->accept();
            return;
        }
    } else if (m_state == GameState::Paused) {
        if (key == Qt::Key_Escape) {
            if (!event->isAutoRepeat()) {
                togglePause();
            }
            event->accept();
            return;
        }
    } else if (m_state == GameState::Help) {
        if (key == Qt::Key_Escape) {
            if (!event->isAutoRepeat()) {
                onHelpClosed();
            }
            event->accept();
            return;
        }
    }

    QGraphicsView::keyPressEvent(event);
}

void Game::keyReleaseEvent(QKeyEvent *event)
{
    const int key = event->key();
    if (key == Qt::Key_A) {
        m_keyA = false;
        updateHorizontalInput();
        event->accept();
        return;
    }
    if (key == Qt::Key_D) {
        m_keyD = false;
        updateHorizontalInput();
        event->accept();
        return;
    }
    QGraphicsView::keyReleaseEvent(event);
}

void Game::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    if (m_ui != nullptr) {
        m_ui->relayout();
    }
    updateCamera();
}

void Game::focusOutEvent(QFocusEvent *event)
{
    QGraphicsView::focusOutEvent(event);
    if (m_state == GameState::Running) {
        togglePause();
    }
}

void Game::clearInput()
{
    m_keyA = false;
    m_keyD = false;
    if (m_bird != nullptr) {
        m_bird->setHorizontalInput(0);
    }
}

void Game::updateHorizontalInput()
{
    if (m_bird == nullptr) {
        return;
    }
    if (m_state != GameState::Running) {
        m_bird->setHorizontalInput(0);
        return;
    }

    int input = 0;
    if (m_keyD) {
        ++input;
    }
    if (m_keyA) {
        --input;
    }
    m_bird->setHorizontalInput(input);
}

void Game::onLevelSelected(int levelId)
{
    if (m_state == GameState::MainMenu) {
        startLevel(levelId);
    }
}

void Game::onHelpRequested()
{
    if (m_state != GameState::MainMenu && m_state != GameState::Paused) {
        return;
    }
    m_stateBeforeHelp = m_state;
    m_state = GameState::Help;
    if (m_ui != nullptr) {
        m_ui->showHelp();
    }
    notifyEvent(GameEvent::OpenHelp);
    setFocus();
}

void Game::onHelpClosed()
{
    if (m_state != GameState::Help) {
        return;
    }

    if (m_stateBeforeHelp == GameState::Paused) {
        m_state = GameState::Paused;
        if (m_ui != nullptr) {
            m_ui->showPause();
        }
    } else {
        m_state = GameState::MainMenu;
        if (m_ui != nullptr) {
            m_ui->showMainMenu(m_saveData.unlockedLevel(), m_saveData.bestScores());
        }
    }
    setFocus();
}

void Game::onSoundToggleRequested()
{
    const bool enabled = !m_audio.isEnabled();
    m_audio.setEnabled(enabled);
    m_saveData.setSoundEnabled(enabled);
    const bool saved = m_saveData.save(&m_storage);

    if (m_ui != nullptr) {
        m_ui->setSoundEnabled(enabled);
        if (!saved) {
            m_ui->showHint(QStringLiteral("音效设置已切换，但存档写入失败：%1")
                               .arg(m_saveData.lastError()));
        }
    }
    if (enabled) {
        m_audio.play(QStringLiteral("ui_click"));
    }
    notifyEvent(GameEvent::ToggleSound);
}

void Game::onLoadoutSubmitted(const QStringList &ids)
{
    if (m_state != GameState::Loadout || m_task == nullptr) {
        return;
    }
    if (!m_task->load(ids)) {
        if (m_ui != nullptr) {
            m_ui->showHint(QStringLiteral("装载失败：请选择待取出的信件。"));
        }
        return;
    }

    m_bird->applyLoad(m_task->carriedCount());
    notifyEvent(GameEvent::ConfirmLoadout);
    startFlying();
}

void Game::onLoadoutCancelled()
{
    if (m_state != GameState::Loadout || m_task == nullptr || !m_task->started()) {
        return;
    }
    startFlying();
}

void Game::onResume()
{
    if (m_state == GameState::Paused) {
        togglePause();
    }
}

void Game::onRetry()
{
    restartGame();
}

void Game::onMainMenu()
{
    enterMainMenu();
}

void Game::onQuit()
{
    notifyEvent(GameEvent::QuitRequest);
    if (!m_saveData.isWriteBlocked()) {
        m_saveData.save(&m_storage);
    }
    close();
}
