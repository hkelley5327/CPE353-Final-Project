#include "player.h"
#include "graphicsdialog.h"
#include <QPixmap>
#include <QDebug>
#include <cmath>

// Movement
void Movement::moveBy(QLabel *player, int dx, int dy, Walls *walls)
{
    if (!player) return;

    if (dx != 0 && dy != 0) {
        double factor = 1.0 / sqrt(2.0);
        dx = static_cast<int>(dx * factor * PLAYER_STEP);
        dy = static_cast<int>(dy * factor * PLAYER_STEP);
    } else {
        dx *= PLAYER_STEP;
        dy *= PLAYER_STEP;
    }

    QRect nextX(player->x() + dx, player->y(), player->width(), player->height());
    if (!walls || !walls->collidesWithWall(nextX))
        player->move(player->x() + dx, player->y());

    QRect nextY(player->x(), player->y() + dy, player->width(), player->height());
    if (!walls || !walls->collidesWithWall(nextY))
        player->move(player->x(), player->y() + dy);
}

// Shooting
Shooting::Shooting(QWidget* parent) : QObject(parent), parentWidget(parent), player(nullptr)
{
    bulletTimer = new QTimer(this);
    connect(bulletTimer, &QTimer::timeout, this, &Shooting::moveBullets);
    bulletTimer->start(BULLET_FPS); //<-- speed of bullet ~60 FPS
    lastBulletHit = QTime::currentTime().addSecs(-1);
}

void Shooting::createPlayerBullet(int startX, int startY, int dx, int dy)
{
    if (!parentWidget || (dx == 0 && dy == 0))
        return;

    if (dx == 0 && dy == 0){
        dx = 1;
        dy = 0;
    }

    double len = sqrt(dx*dx + dy*dy);
    double vx = dx / len * PLAYER_BULLET_SPEED;
    double vy = dy / len * PLAYER_BULLET_SPEED;

    QLabel* bulletLabel = new QLabel(parentWidget);
    bulletLabel->setStyleSheet("background: transparent;");
    QPixmap bulletPix(":/sprites/playerBullet.png");
    bulletLabel->setPixmap(bulletPix.scaled(PLAYER_BULLET_WIDTH, PLAYER_BULLET_HEIGHT, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    bulletLabel->setGeometry(startX, startY, PLAYER_BULLET_WIDTH, PLAYER_BULLET_HEIGHT);
    bulletLabel->show();

    Bullet b;
    b.label = bulletLabel;
    b.dx = vx;
    b.dy = vy;
    b.target = nullptr;
    playerBullets.append(b);
}

void Shooting::createEnemyBullet(QLabel* enemyLabel, QLabel* playerLabel)
{
    if (!parentWidget || !enemyLabel || !playerLabel) return;

    int startX = enemyLabel->x() + enemyLabel->width()/2 - 5;
    int startY = enemyLabel->y() + enemyLabel->height()/2 - 5;

    double vx = playerLabel->x() + playerLabel->width()/2 - startX;
    double vy = playerLabel->y() + playerLabel->height()/2 - startY;

    double len = sqrt(vx*vx + vy*vy);

    vx = vx / len * ENEMY_BULLET_SPEED;
    vy = vy / len * ENEMY_BULLET_SPEED;

    QLabel* bulletLabel = new QLabel(parentWidget);
    QPixmap pix(":/sprites/enemyBullet.png");
    bulletLabel->setPixmap(pix.scaled(ENEMY_BULLET_WIDTH, ENEMY_BULLET_HEIGHT, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    bulletLabel->setGeometry(startX, startY, ENEMY_BULLET_WIDTH, ENEMY_BULLET_HEIGHT);
    bulletLabel->show();

    Bullet b;
    b.label = bulletLabel;
    b.dx = vx;
    b.dy = vy;
    b.target = playerLabel;
    enemyBullets.append(b);
}

void Shooting::moveBullets()
{
    // player bullets
    QVector<int> removePlayer;
    QVector<QPointer<QLabel>> removeEnemies;

    for (int i = 0; i < playerBullets.size(); ++i) {
        Bullet &b = playerBullets[i];
        if (!b.label) { removePlayer.append(i); continue; }

        int newX = b.label->x() + static_cast<int>(b.dx);
        int newY = b.label->y() + static_cast<int>(b.dy);

        // Player bullet vs networked players
        for (auto it = static_cast<GraphicsDialog*>(parentWidget)->netPlayers.begin();
             it != static_cast<GraphicsDialog*>(parentWidget)->netPlayers.end();
             ++it)
        {
            int cid = it.key();
            auto &np = it.value();

            if (!np.label) continue;

            if (b.label->geometry().intersects(np.label->geometry())) {
                qDebug() << "Network player" << cid << "hit by bullet!";

                // Mark hit for invincibility
                np.markHit();

                // Notify all clients
                QJsonObject hitMsg;
                hitMsg["type"] = "PLAYER_HIT";
                hitMsg["clientId"] = cid;
                emit static_cast<GraphicsDialog*>(parentWidget)->stateUpdated(hitMsg);
                break;
            }
        }

        if (walls && walls->bulletHitsWall(b.label)) {
            removePlayer.append(i);
            continue;
        }

        if (newX < 0 || newY < 0 || newX > parentWidget->width() || newY > parentWidget->height()) {
            removePlayer.append(i);
            continue;
        }

        b.label->move(newX, newY);

        for (int j = 0; j < enemies.size(); ++j) {
            if (!enemies[j]) continue;
            if (b.label->geometry().intersects(enemies[j]->geometry())) {
                qDebug() << "Enemy killed!";
                removePlayer.append(i);
                removeEnemies.append(enemies[j]);
                enemies[j] = nullptr;
                break;
            }
        }
    }

    // Enemy bullets
    QVector<int> removeEnemyBullets;
    for (int i = 0; i < enemyBullets.size(); ++i) {
        Bullet &b = enemyBullets[i];
        if (!b.label) { removeEnemyBullets.append(i); continue; }

        int newX = b.label->x() + static_cast<int>(b.dx);
        int newY = b.label->y() + static_cast<int>(b.dy);

        if (walls && walls->bulletHitsWall(b.label)) {
            removeEnemyBullets.append(i);
            continue;
        }

        if (newX < 0 || newY < 0 || newX > parentWidget->width() || newY > parentWidget->height()) {
            removeEnemyBullets.append(i);
            continue;
        }

        b.label->move(newX, newY);

        if (player && b.label->geometry().intersects(player->geometry())) {
            if (lastBulletHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) { //Grace period when player is hit by enemy bullet
                qDebug() << "Player hit!";
                lastBulletHit = QTime::currentTime();
            }
            removeEnemyBullets.append(i);
        }
    }

    // Cleanup
    for (int i = removePlayer.size() - 1; i >= 0; --i) {
        int idx = removePlayer[i];
        if (idx >= 0 && idx < playerBullets.size() && playerBullets[idx].label) {
            playerBullets[idx].label->deleteLater();
            playerBullets.remove(idx);
        }
    }

    for (QPointer<QLabel> eLabel : removeEnemies) {
        if (eLabel) eLabel->deleteLater();
    }

    for (int i = removeEnemyBullets.size() - 1; i >= 0; --i) {
        int idx = removeEnemyBullets[i];
        if (idx >= 0 && idx < enemyBullets.size() && enemyBullets[idx].label) {
            enemyBullets[idx].label->deleteLater();
            enemyBullets.remove(idx);
        }
    }
}

void Shooting::removeEnemyBullet(int index)
{
    if (index < 0 || index >= enemyBullets.size()) return;
    if (enemyBullets[index].label) {
        enemyBullets[index].label->deleteLater();
    }
    enemyBullets.remove(index);
}
