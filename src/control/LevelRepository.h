#ifndef LEVELREPOSITORY_H
#define LEVELREPOSITORY_H

#include <QString>

#include <memory>
#include <vector>

class Level;

class LevelRepository
{
public:
    explicit LevelRepository(const QString &basePath = QStringLiteral(":/levels"));

    std::unique_ptr<Level> load(int levelId, QString *error = nullptr) const;
    std::vector<std::unique_ptr<Level>> loadAll(QString *error = nullptr) const;
    int levelCount() const;
    QString basePath() const;

private:
    QString m_basePath;
};

#endif // LEVELREPOSITORY_H
