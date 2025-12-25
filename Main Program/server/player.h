#ifndef PLAYER_H
#define PLAYER_H

#include <QLabel>
#include <QTimer>
#include <QObject>
#include <QVector>
#include <QWidget>
#include <QPointer>
#include <cmath>
#include <QTime>

#include <walls.h>
#include "defs.h"

struct Bullet {
    QLabel* label;
    double dx;
    double dy;
    QLabel* target; // nullptr for player bullets, player QLabel* for enemy bullets
};

class Movement
{
public:
    void moveBy(QLabel *player, int dx, int dy, Walls *walls); // add Walls* here
};

class Shooting : public QObject
{
    Q_OBJECT
public:
    explicit Shooting(QWidget* parent = nullptr);

    void createPlayerBullet(int startX, int startY, int dx, int dy);
    void createEnemyBullet(QLabel* enemyLabel, QLabel* playerLabel);
    void setPlayer(QLabel* playerLabel) { player = playerLabel; }
    void setEnemies(const QVector<QPointer<QLabel>>& enemyList) { enemies = enemyList; }
    int elapsedSinceLastBulletHit() const { return lastBulletHit.msecsTo(QTime::currentTime()); }
    void setWalls(Walls *w) { walls = w; }
    const QVector<Bullet>& getEnemyBullets() const { return enemyBullets; }
    void removeEnemyBullet(int index);

private slots:
    void moveBullets();

private:
    QVector<Bullet> playerBullets;
    QVector<Bullet> enemyBullets;
    QTimer *bulletTimer;
    QWidget* parentWidget;
    QLabel* player;
    Walls *walls;
    QVector<QPointer<QLabel>> enemies;
    QTime lastBulletHit; // track last time player was hit by a bullet for grace period
    double lastDx = 1.0; // default shooting right
    double lastDy = 0.0;
};

#endif // PLAYER_H
