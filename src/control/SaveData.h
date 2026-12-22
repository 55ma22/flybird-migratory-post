#ifndef SAVEDATA_H
#define SAVEDATA_H

#include <QString>

#include <array>

class ISaveStorage;

enum class SaveResult
{
    Normal,
    Missing,
    Corrupt,
    Incompatible,
    ReadWriteError
};

class SaveData
{
public:
    SaveData();

    SaveResult load(ISaveStorage *storage);
    bool save(ISaveStorage *storage);

    int updateBest(int level, int score);
    int bestScore(int level) const;
    std::array<int, 3> bestScores() const;
    void unlockNext(int level);

    int unlockedLevel() const;
    bool isSoundEnabled() const;
    void setSoundEnabled(bool enabled);
    bool isWriteBlocked() const;
    QString lastError() const;
    void resetToDefaults();

    static int schemaVersion();

private:
    static bool isValidScoreValue(int score);

    int m_schemaVersion = 1;
    int m_unlockedLevel = 1;
    std::array<int, 3> m_bestScores = {0, 0, 0};
    bool m_soundEnabled = true;
    bool m_writeBlocked = false;
    QString m_lastError;
};

#endif // SAVEDATA_H
