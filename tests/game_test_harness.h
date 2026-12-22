#ifndef GAME_TEST_HARNESS_H
#define GAME_TEST_HARNESS_H

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include <array>
#include <memory>

#include "control/Game.h"

class GameHarness
{
public:
    explicit GameHarness(int unlockedLevel = 1,
                         const std::array<int, 3> &bestScores = std::array<int, 3>{0, 0, 0},
                         bool soundEnabled = false)
    {
        const QString path = m_directory.filePath(QStringLiteral("save.json"));
        QJsonObject root;
        root.insert(QStringLiteral("schema_version"), 1);
        root.insert(QStringLiteral("unlocked_level"), unlockedLevel);
        root.insert(QStringLiteral("best_scores"),
                    QJsonArray{bestScores[0], bestScores[1], bestScores[2]});
        root.insert(QStringLiteral("sound_enabled"), soundEnabled);

        QFile file(path);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
            file.close();
        }

        m_game = std::make_unique<Game>(nullptr, path);
    }

    Game &game()
    {
        return *m_game;
    }

    QString savePath() const
    {
        return m_directory.filePath(QStringLiteral("save.json"));
    }

private:
    QTemporaryDir m_directory;
    std::unique_ptr<Game> m_game;
};

#endif // GAME_TEST_HARNESS_H
