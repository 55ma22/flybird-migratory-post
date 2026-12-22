#include "Game.h"

#include <QGraphicsScene>

Game::Game(QWidget *parent)
    : QGraphicsView(parent)
{
    setWindowTitle(QStringLiteral("候鸟邮局"));
    setScene(new QGraphicsScene(this));
    resize(1280, 720);
}
