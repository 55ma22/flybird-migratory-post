#include <QApplication>

#include "control/Game.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("FlyBird"));
    QApplication::setApplicationDisplayName(QStringLiteral("候鸟邮局"));
    QApplication::setOrganizationName(QStringLiteral("MigratoryPost"));

    Game game;
    game.show();

    return app.exec();
}
