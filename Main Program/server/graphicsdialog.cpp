#include "graphicsdialog.h"
#include "ui_graphicsdialog.h"
#include <QPixmap>
#include <QPainter>
#include <QRandomGenerator>
#include <QDebug>
#include <QGraphicsOpacityEffect>
#include <cmath>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>


GraphicsDialog::GraphicsDialog(QWidget *parent, bool networkedClient, int clientId)
    : QDialog(parent),
      ui(new Ui::GraphicsDialog),
      upPress(false), downPress(false),
      leftPress(false), rightPress(false),
      shootX(0), shootY(-1),
      shooting(this),
      isNetworkedClient(networkedClient),
      myClientId(clientId)
{
    ui->setupUi(this);

    // Setup the database when server UI is created
    if (setupDatabase())
        qDebug() << "Database ready.";
    else
        qDebug() << "Database failed to open.";

    setFixedSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    setStyleSheet("background-color: black;");

    // WALLS
    walls = new Walls(this);
    walls->generateWalls(LEVEL_SELECT);
    shooting.setWalls(walls);

    // PLAYER
    player = new QLabel(this);
    //QPixmap redSprite(":/sprites/greenSprite.png");
    QPixmap redSprite(getSpritePath("Green"));
    QPixmap scaled = redSprite.scaled(PLAYER_WIDTH, PLAYER_HEIGHT, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    int xOffset = (PLAYER_WIDTH - scaled.width()) / 2;
    int yOffset = (PLAYER_HEIGHT - scaled.height()) / 2;

    QRect playerRect;
    bool validPos = false;

    while (!validPos) {
        int randomX = QRandomGenerator::global()->bounded(WALL_THICKNESS, SCREEN_WIDTH - PLAYER_WIDTH - WALL_THICKNESS);
        int randomY = QRandomGenerator::global()->bounded(WALL_THICKNESS, SCREEN_HEIGHT - PLAYER_HEIGHT - WALL_THICKNESS);
        playerRect = QRect(randomX, randomY, PLAYER_WIDTH, PLAYER_HEIGHT);
        if (!walls->collidesWithWall(playerRect)) validPos = true;
    }

    player->setGeometry(playerRect);

    QPixmap finalPixmap(PLAYER_WIDTH, PLAYER_HEIGHT);
    finalPixmap.fill(Qt::transparent);
    QPainter p(&finalPixmap);
    p.drawPixmap(xOffset, yOffset, scaled);
    p.end();
    player->setPixmap(finalPixmap);
    player->show();

    // opacity effect for flashing
    playerEffect = new QGraphicsOpacityEffect(player);
    player->setGraphicsEffect(playerEffect);
    playerEffect->setOpacity(1.0);

    lastPlayerHit = QTime::currentTime().addSecs(-1);

    gameReady = false;
    QTimer::singleShot(CHASE_DELAY + 1000, this, [this](){
        gameReady = true;
    });

    // ENEMIES
    const int numEnemies = NUMBER_ENEMIES;
    for (int i = 0; i < numEnemies; ++i) {

        QLabel* e = new QLabel(this);
        //QPixmap enemyPix(":/sprites/enemySprite.png");
        QPixmap enemyPix(getSpritePath("Enemy"));
        QPixmap scaledEnemy = enemyPix.scaled(ENEMY_WIDTH, ENEMY_HEIGHT, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        int exOffset = (ENEMY_WIDTH - scaledEnemy.width()) / 2;
        int eyOffset = (ENEMY_HEIGHT - scaledEnemy.height()) / 2;

        int ex, ey;
        bool validPos = false;
        do {
            ex = QRandomGenerator::global()->bounded(WALL_THICKNESS, SCREEN_WIDTH - ENEMY_WIDTH - WALL_THICKNESS);
            ey = QRandomGenerator::global()->bounded(WALL_THICKNESS, SCREEN_HEIGHT - ENEMY_HEIGHT - WALL_THICKNESS);

            QRect newRect(ex, ey, ENEMY_WIDTH, ENEMY_HEIGHT);

            validPos = !newRect.intersects(player->geometry());

            for (auto prev : enemies) {
                if (prev && prev->geometry().intersects(newRect)) {
                    validPos = false;
                    break;
                }
            }

            if (walls->collidesWithWall(newRect))
                validPos = false;

        } while (!validPos);

        e->setGeometry(ex, ey, ENEMY_WIDTH, ENEMY_HEIGHT);

        QPixmap finalEnemy(ENEMY_WIDTH, ENEMY_HEIGHT);
        finalEnemy.fill(Qt::transparent);
        QPainter p2(&finalEnemy);
        p2.drawPixmap(exOffset, eyOffset, scaledEnemy);
        p2.end();

        e->setPixmap(finalEnemy);
        e->show();
        enemies.append(e);
    }

    shooting.setPlayer(player);
    shooting.setEnemies(enemies);

    // TIMERS
    moveTimer = new QTimer(this);
    connect(moveTimer,&QTimer::timeout,this,&GraphicsDialog::movementUpdate);
    moveTimer->start(PLAYER_FPS);

    enemyShootTimer = new QTimer(this);
    connect(enemyShootTimer,&QTimer::timeout,this,&GraphicsDialog::enemyShoot);
    enemyShootTimer->start(ENEMY_FIRE_RATE);
    // state emit timer (server -> clients)
    QTimer *stateTimer = new QTimer(this);
    connect(stateTimer, &QTimer::timeout, this, &GraphicsDialog::emitState);
    stateTimer->start(33); // ~30 updates per second

    // Create clock label (top-right display)
    clockLabel = new QLabel(this);
    clockLabel->setStyleSheet("color: white; font-size: 20px; font-weight: bold;");
    clockLabel->setText("Time: 00:00:000");
    clockLabel->adjustSize();
    clockLabel->move(SCREEN_WIDTH - clockLabel->width() - 20, 20);
    clockLabel->show();
    clockLabel->raise();

    // Gameplay Timer (start immediately)
    elapsedTimer.start();  // start timer immediately

    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, [this]() {
        qint64 ms = elapsedTimer.elapsed(); // milliseconds since start
        int minutes = ms / 60000;
        int seconds = (ms / 1000) % 60;
        int milliseconds = ms % 1000;

        clockLabel->setText(QString("Time: %1:%2:%3")
                            .arg(minutes, 2, 10, QChar('0'))
                            .arg(seconds, 2, 10, QChar('0'))
                            .arg(milliseconds, 3, 10, QChar('0')));
        clockLabel->adjustSize();
        clockLabel->move(SCREEN_WIDTH - clockLabel->width() - 20, 20);
        clockLabel->raise();
    });
    gameTimer->start(33); // start immediately (~30 fps)
}

GraphicsDialog::~GraphicsDialog()
{
    delete ui;
}

void GraphicsDialog::keyPressEvent(QKeyEvent *event)
{
    switch(event->key()){
        case Qt::Key_W: upPress = true; break;
        case Qt::Key_A: leftPress = true; break;
        case Qt::Key_S: downPress = true; break;
        case Qt::Key_D: rightPress = true; break;

        case Qt::Key_I: upPress = true; break;
        case Qt::Key_J: leftPress = true; break;
        case Qt::Key_K: downPress = true; break;
        case Qt::Key_L: rightPress = true; break;

        case Qt::Key_Space:
            if (!event->isAutoRepeat()) {
                if (isNetworkedClient) {
                    QJsonObject inp;
                    inp["type"] = "INPUT";
                    inp["clientId"] = myClientId;
                    inp["dx"] = shootX;
                    inp["dy"] = shootY;
                    inp["shoot"] = true;
                    inp["tick"] = (qint64)QDateTime::currentMSecsSinceEpoch();
                    emit inputGenerated(inp);
                } else {
                    // Use last known shooting direction, if zero, default to up
                    int dirX = shootX;
                    int dirY = shootY;
                    if (dirX == 0 && dirY == 0) {
                        dirX = 0;
                        dirY = -1;  // Default shooting upwards
                    }

                    int offsetX = dirX*(player->width()/2+5);
                    int offsetY = dirY*(player->height()/2+5);
                    int bx = player->x()+player->width()/2 + offsetX -5;
                    int by = player->y()+player->height()/2 + offsetY -5;

                    shooting.createPlayerBullet(bx, by, dirX, dirY);

                }
            }
            break;

        default:
            QDialog::keyPressEvent(event);
    }
}

void GraphicsDialog::keyReleaseEvent(QKeyEvent *event)
{
    switch(event->key()){
        case Qt::Key_W: upPress = false; break;
        case Qt::Key_A: leftPress = false; break;
        case Qt::Key_S: downPress = false; break;
        case Qt::Key_D: rightPress = false; break;

        case Qt::Key_I: upPress = false; break;
        case Qt::Key_J: leftPress = false; break;
        case Qt::Key_K: downPress = false; break;
        case Qt::Key_L: rightPress = false; break;

        default:
            QDialog::keyReleaseEvent(event);
    }
}

QLabel* GraphicsDialog::getClosestPlayerToEnemy(QLabel* enemy) {
    if (!enemy) return nullptr;

    QPoint epos = enemy->geometry().center();
    QLabel* best = player;
    double bestDist = QLineF(epos, player->geometry().center()).length();

    // Check networked players
    for (auto &np : netPlayers) {
        if (!np.label) continue;
        QPoint ppos = np.label->geometry().center();
        double d = QLineF(epos, ppos).length();
        if (d < bestDist) {
            bestDist = d;
             best = np.label;
        }
    }

    return best;
}

void GraphicsDialog::movementUpdate()
{
    // Local Player Movement
    int dx = 0, dy = 0;
    if (upPress) dy -= 1;
    if (downPress) dy += 1;
    if (leftPress) dx -= 1;
    if (rightPress) dx += 1;

    // Update shooting direction if moving
    if (dx != 0 || dy != 0) {
        shootX = (dx > 0) ? 1 : (dx < 0 ? -1 : 0);
        shootY = (dy > 0) ? 1 : (dy < 0 ? -1 : 0);
    }

    if (isNetworkedClient) {
        // Broadcast input to server
        QJsonObject inp;
        inp["type"] = "INPUT";
        inp["clientId"] = myClientId;
        inp["dx"] = dx;
        inp["dy"] = dy;
        inp["shoot"] = false;
        inp["tick"] = (qint64)QDateTime::currentMSecsSinceEpoch();
        emit inputGenerated(inp);
        return;
    }

    // Move local player
    int prevX = player->x();
    int prevY = player->y();
    movement.moveBy(player, dx, dy, walls);
    boundaries();

    QRect playerRect = player->geometry();

    // Collision with enemies
    for (auto e : enemies) {
        if (!e) continue;

        if (playerRect.intersects(e->geometry())) {
            if (lastPlayerHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) {
                qDebug() << "Player hit by enemy!";
                lastPlayerHit = QTime::currentTime();
            }
            player->move(prevX, prevY);
            break;
        }
    }

    // Collision with enemy bullets
    const QVector<Bullet>& enemyBullets = shooting.getEnemyBullets();
    for (int i = 0; i < enemyBullets.size(); ++i) {
        const Bullet &b = enemyBullets[i];
        if (!b.label) continue;

        if (playerRect.intersects(b.label->geometry())) {
            if (lastPlayerHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) {
                qDebug() << "Player hit by bullet!";
                lastPlayerHit = QTime::currentTime();
            }
            shooting.removeEnemyBullet(i);
            break;
        }
    }

    // Flash effect for local player
    const int FLASH_DURATION = GRACE_PERIOD;
    int elapsedBulletHit = shooting.elapsedSinceLastBulletHit();
    int elapsedPlayerHit = lastPlayerHit.msecsTo(QTime::currentTime());
    if (elapsedBulletHit < FLASH_DURATION || elapsedPlayerHit < FLASH_DURATION) {
        double alpha = 0.5 + 0.5 * sin((elapsedBulletHit + elapsedPlayerHit)/50.0);
        playerEffect->setOpacity(alpha);
    } else {
        playerEffect->setOpacity(1.0);
    }

    // Networked Players Movement
    for (auto it = netPlayers.begin(); it != netPlayers.end(); ++it) {
        NetworkPlayer &np = it.value();
        if (!np.label) continue;

        int prevX = np.label->x();
        int prevY = np.label->y();
        QRect npRect = np.label->geometry();

        // Collision with enemies
        for (auto e : enemies) {
            if (!e) continue;

            if (npRect.intersects(e->geometry())) {
                if (np.lastHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) {
                    np.lastHit = QTime::currentTime();

                    // Notify all clients
                    QJsonObject hitMsg;
                    hitMsg["type"] = "PLAYER_HIT";
                    hitMsg["clientId"] = it.key();
                    emit stateUpdated(hitMsg);
                }

                // Move back to previous position
                np.label->move(prevX, prevY);
                break;
            }
        }

        // Collision with enemy bullets
        for (int i = 0; i < enemyBullets.size(); ++i) {
            const Bullet &b = enemyBullets[i];
            if (!b.label) continue;

            if (npRect.intersects(b.label->geometry())) {
                if (np.lastHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) {
                    np.lastHit = QTime::currentTime();

                    // Notify all clients
                    QJsonObject hitMsg;
                    hitMsg["type"] = "PLAYER_HIT";
                    hitMsg["clientId"] = it.key();
                    emit stateUpdated(hitMsg);
                }

                shooting.removeEnemyBullet(i);
                break;
            }
        }
    }

    // Enemy AI Movement
    if (gameReady) {
        for (auto e : enemies) {
            if (!e) continue;

            QLabel* target = getClosestPlayerToEnemy(e);
            if (!target) continue;

            QPoint enemyPos = e->geometry().center();
            QPoint targetPos = target->geometry().center();
            double dist = QLineF(enemyPos, targetPos).length();

            if (dist < ENEMY_CHASE_RADIUS) {
                double dx = targetPos.x() - enemyPos.x();
                double dy = targetPos.y() - enemyPos.y();
                double len = sqrt(dx*dx + dy*dy);

                if (len > 0) {
                    dx /= len;
                    dy /= len;

                    double newX = e->x() + dx * ENEMY_SPEED;
                    double newY = e->y() + dy * ENEMY_SPEED;
                    QRect newRect(newX, newY, e->width(), e->height());

                    bool collides = false;
                    for (auto other : enemies) {
                        if (other && other != e && newRect.intersects(other->geometry())) {
                            collides = true;
                            break;
                        }
                    }

                    if (!walls->collidesWithWall(newRect) &&
                        !newRect.intersects(target->geometry()) &&
                        !collides)
                    {
                        e->move(newX, newY);
                    }
                }
            }
        }
    }

    // Level Progression
    bool allEnemiesDead = true;
    for (auto e : enemies) {
        if (e) { allEnemiesDead = false; break; }
    }

    if (allEnemiesDead) {
        if (walls->playerTouchesSpecialWall(player->geometry())) {
            advanceToNextLevel();
        }

        for (const NetworkPlayer &np : netPlayers) {
            if (np.label && walls->playerTouchesSpecialWall(np.label->geometry())) {
                advanceToNextLevel();
            }
        }
    }
}


void GraphicsDialog::boundaries()
{
    int x = player->x(), y = player->y();
    int w = player->width(), h = player->height();
    int maxX = width() - w, maxY = height() - h;

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x > maxX) x = maxX;
    if (y > maxY) y = maxY;

    player->move(x, y);
}

void GraphicsDialog::applyState(const QJsonObject &state)
{
    if (!isNetworkedClient) return;

    if (!state.contains("players")) return;

    QJsonArray players = state["players"].toArray();

    for (const QJsonValue &v : players) {
        if (!v.isObject()) continue;
        QJsonObject p = v.toObject();
        int cid = p["clientId"].toInt(-1);

        if (cid == myClientId && player) {
            int x = p["x"].toInt(player->x());
            int y = p["y"].toInt(player->y());
            player->move(x, y);
        }
    }
}

void GraphicsDialog::enemyShoot()
{
    if (!gameReady) return;

    for (auto e : enemies) {
        if (!e) continue;

        QLabel* target = getClosestPlayerToEnemy(e);
        if (!target) continue;

        QPoint enemyPos = e->geometry().center();
        QPoint targetPos = target->geometry().center();
        double dist = QLineF(enemyPos, targetPos).length();

        if (dist < ENEMY_FIRE_RADIUS) {
            shooting.createEnemyBullet(e, target);
        }
    }
}

void GraphicsDialog::advanceToNextLevel()
{
    static int currentLevel = LEVEL_SELECT;

    currentLevel++;

    // If we've advanced beyond level 4, it's game over (level 5)
    if (currentLevel > 4) {
        // Stop gameplay timer
        if (gameTimer && gameTimer->isActive()) {
            gameTimer->stop();
        }

        // Stop elapsed timer if using QElapsedTimer
        if (elapsedTimer.isValid()) {
            qint64 finalMs = elapsedTimer.elapsed();
            qDebug() << "Final time in ms:" << finalMs;
        }

        gameOver();
        return; // Prevent further level logic
    }

    qDebug() << "Advancing to level" << currentLevel;

    // regenerate walls
    walls->generateWalls(currentLevel);

    // delete old enemies
    for (auto &e : enemies) {
        if (e) e->deleteLater();
    }
    enemies.clear();
    if (currentLevel < 5) {
        // spawn new enemies
        const int numEnemies = NUMBER_ENEMIES;
        for (int i = 0; i < numEnemies; ++i) {
            QLabel* e = new QLabel(this);
            QPixmap enemyPix(getSpritePath("Enemy"));
            QPixmap scaledEnemy = enemyPix.scaled(ENEMY_WIDTH, ENEMY_HEIGHT,
                                                  Qt::KeepAspectRatio, Qt::SmoothTransformation);

            int exOffset = (ENEMY_WIDTH - scaledEnemy.width()) / 2;
            int eyOffset = (ENEMY_HEIGHT - scaledEnemy.height()) / 2;

            // pick a safe spawn location
            QRect spawnRect;
            bool valid = false;
            while (!valid) {
                int ex = QRandomGenerator::global()->bounded(WALL_THICKNESS, SCREEN_WIDTH - ENEMY_WIDTH - WALL_THICKNESS);
                int ey = QRandomGenerator::global()->bounded(WALL_THICKNESS, SCREEN_HEIGHT - ENEMY_HEIGHT - WALL_THICKNESS);
                spawnRect = QRect(ex, ey, ENEMY_WIDTH, ENEMY_HEIGHT);

                // check walls
                if (walls->collidesWithWall(spawnRect)) continue;

                // check local player
                if (player && spawnRect.intersects(player->geometry())) continue;

                // check networked players
                bool collidesWithNet = false;
                for (auto &np : netPlayers) {
                    if (np.label && spawnRect.intersects(np.label->geometry())) {
                        collidesWithNet = true;
                        break;
                    }
                }
                if (collidesWithNet) continue;

                // check other enemies
                bool collidesWithEnemies = false;
                for (auto prev : enemies) {
                    if (prev && prev->geometry().intersects(spawnRect)) {
                        collidesWithEnemies = true;
                        break;
                    }
                }
                if (collidesWithEnemies) continue;

                // all clear
                valid = true;
            }

            e->setGeometry(spawnRect);

            QPixmap finalEnemy(ENEMY_WIDTH, ENEMY_HEIGHT);
            finalEnemy.fill(Qt::transparent);
            QPainter p2(&finalEnemy);
            p2.drawPixmap(exOffset, eyOffset, scaledEnemy);
            p2.end();

            e->setPixmap(finalEnemy);
            e->show();
            enemies.append(e);
        }

        shooting.setEnemies(enemies);

        // re-spawn local player in safe spot
        if (player) {
            QRect safe = getSafeRandomSpawnRect(PLAYER_WIDTH, PLAYER_HEIGHT);
            player->move(safe.x(), safe.y());
        }

        // respawn networked players safely
        for (auto it = netPlayers.begin(); it != netPlayers.end(); ++it) {
            NetworkPlayer &np = it.value();
            if (!np.label) continue;

            QRect safe = getSafeRandomSpawnRect(PLAYER_WIDTH, PLAYER_HEIGHT);
            np.label->move(safe.x(), safe.y());
        }
        emitState();
    }
}

void GraphicsDialog::emitState()
{
    QJsonObject state;
    state["type"] = "POSITION";
    QJsonArray playersArr;

    // include networked players
    for (auto it = netPlayers.constBegin(); it != netPlayers.constEnd(); ++it)
    {
        int cid = it.key();
        QLabel* lab = it.value().label;
        if (!lab) continue;
        QJsonObject p;
        p["clientId"] = cid;
        p["x"] = lab->x();
        p["y"] = lab->y();
        p["angle"] = 0;
        playersArr.append(p);
    }

    // also include the local player
    if (player) {
        QJsonObject p;
        p["clientId"] = -1; // server-local player id
        p["x"] = player->x();
        p["y"] = player->y();
        p["angle"] = 0;
        playersArr.append(p);
    }

    state["players"] = playersArr;
    emit stateUpdated(state);
}

// Implement receiveNetworkInput to apply input to the proper label
void GraphicsDialog::receiveNetworkInput(const QJsonObject &input)
{
    QString type = input["type"].toString();

    // Handle player hit
    if (type == "PLAYER_HIT") {
        handleNetworkHit(input);
        return;
    }

    int clientId = input["clientId"].toInt(-1);
    if (clientId < 0) return;
    if (!netPlayers.contains(clientId)) return;

    NetworkPlayer &player = netPlayers[clientId];
    if (!player.label) return;

    int dx = input["dx"].toInt(0);
    int dy = input["dy"].toInt(0);
    bool shoot = input["shoot"].toBool(false);

    // Save previous position for collision rollback
    QRect prevRect = player.label->geometry();

    // Move the networked player's label
    movement.moveBy(player.label, dx, dy, walls);

    QRect npRect = player.label->geometry();

    // Collision with enemies
    for (auto e : enemies) {
        if (!e) continue;

        if (npRect.intersects(e->geometry())) {
            // Roll back to previous position
            player.label->setGeometry(prevRect);
            npRect = prevRect;
            break;
        }
    }

    // Keep inside window boundaries
    if (npRect.left() < 0) npRect.moveLeft(0);
    if (npRect.top() < 0) npRect.moveTop(0);
    if (npRect.right() > width()) npRect.moveLeft(width() - npRect.width());
    if (npRect.bottom() > height()) npRect.moveTop(height() - npRect.height());
    player.label->setGeometry(npRect);

    // Handle shooting cooldown
    if (player.shootCooldown > 0)
        player.shootCooldown--;

    if (shoot && player.shootCooldown == 0)
    {
        int bx = npRect.center().x() - 5;
        int by = npRect.center().y() - 5;

        int shootX = (dx > 0) ? 1 : (dx < 0 ? -1 : 0);
        int shootY = (dy > 0) ? 1 : (dy < 0 ? -1 : 0);

        shooting.createPlayerBullet(bx, by, shootX, shootY);

        player.shootCooldown = SHOOT_COOLDOWN; // reset cooldown
    }
}

void GraphicsDialog::gameOver()
{
    // Stop gameplay timer if running
    if (gameTimer && gameTimer->isActive()) {
        gameTimer->stop();
    }

    // Remove the clock label from top-right
    if (clockLabel) {
        clockLabel->hide();
        clockLabel->deleteLater();
        clockLabel = nullptr;
    }

    // Freeze other game timers
    if (moveTimer) moveTimer->stop();
    if (enemyShootTimer) enemyShootTimer->stop();

    // Dim the screen
    QWidget *overlay = new QWidget(this);
    overlay->setStyleSheet("background-color: rgba(0, 0, 0, 180);");
    overlay->setGeometry(0, 0, width(), height());
    overlay->show();

    // Create a vertical layout for message + final time + button
    QVBoxLayout *layout = new QVBoxLayout(overlay);

    QLabel *msg = new QLabel("ALL LEVELS COMPLETED", overlay);
    msg->setStyleSheet("color: white; font-size: 32px; font-weight: bold;");
    msg->setAlignment(Qt::AlignCenter);

    // Final time in mm:ss:ms
    int totalMs = elapsedTimer.elapsed(); // QElapsedTimer
    int minutes = totalMs / 60000;
    int seconds = (totalMs % 60000) / 1000;
    int milliseconds = totalMs % 1000;

    QLabel *timeLabel = new QLabel(overlay);
    timeLabel->setText(QString("Final Time: %1:%2:%3")
                       .arg(minutes, 2, 10, QChar('0'))
                       .arg(seconds, 2, 10, QChar('0'))
                       .arg(milliseconds, 3, 10, QChar('0')));
    timeLabel->setStyleSheet("color: yellow; font-size: 24px; font-weight: bold;");
    timeLabel->setAlignment(Qt::AlignCenter);

    QPushButton *closeBtn = new QPushButton("Close Game", overlay);
    closeBtn->setStyleSheet(
        "font-size: 20px; padding: 12px; background-color: red; color: white;"
    );

    layout->addStretch();
    layout->addWidget(msg, 0, Qt::AlignCenter);
    layout->addWidget(timeLabel, 0, Qt::AlignCenter); // show final time
    layout->addWidget(closeBtn, 0, Qt::AlignCenter);
    layout->addStretch();

    // Close the dialog when button is clicked
    connect(closeBtn, &QPushButton::clicked, this, [this]() {
        emit gameFinished(); // notify parent dialog
        this->close(); // close GraphicsDialog itself
    });
}

// register a network player: create a label with given color/username
void GraphicsDialog::addNetworkPlayer(int clientId, const QString &username, const QString &color)
{
    if (netPlayers.contains(clientId)) return;

    QLabel* p = new QLabel(this);

    // Select correct sprite from color
    QString spritePath;
    if (color == "blue") {
        spritePath = getSpritePath("Blue");
    }
    else if (color == "yellow") {
        spritePath = getSpritePath("Yellow");
    }
    else if (color == "red") {
        spritePath = getSpritePath("Red");
    }
    else {
        spritePath = getSpritePath("Blue");
    }

    QPixmap sprite(spritePath);
    QPixmap scaled = sprite.scaled(PLAYER_WIDTH, PLAYER_HEIGHT, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // Draw centered sprite onto a transparent canvas
    QPixmap finalPixmap(PLAYER_WIDTH, PLAYER_HEIGHT);
    finalPixmap.fill(Qt::transparent);
    QPainter painter(&finalPixmap);
    int xOffset = (PLAYER_WIDTH - scaled.width()) / 2;
    int yOffset = (PLAYER_HEIGHT - scaled.height()) / 2;
    painter.drawPixmap(xOffset, yOffset, scaled);
    painter.end();

    p->setPixmap(finalPixmap);

    // Random spawn in a valid area
    QRect pos = getSafeRandomSpawnRect(PLAYER_WIDTH, PLAYER_HEIGHT);
    p->setGeometry(pos);

    p->setGeometry(pos);
    p->show();

    // Create a NetworkPlayer struct and assign
    NetworkPlayer np;
    np.label = p;
    np.shootCooldown = 0;
    np.shootDx = 0; // default shooting direction X
    np.shootDy = -1; // default shooting direction Y (upwards)
    QGraphicsOpacityEffect* effect = new QGraphicsOpacityEffect(p);
    p->setGraphicsEffect(effect);
    effect->setOpacity(1.0);
    np.effect = effect;

    netPlayers[clientId] = np;
}

// remove player
void GraphicsDialog::removeNetworkPlayer(int clientId)
{
    if (!netPlayers.contains(clientId)) return;

    NetworkPlayer player = netPlayers.take(clientId); // take the struct
    if (player.label) {
        player.label->deleteLater();
    }
}

void GraphicsDialog::handleNetworkHit(const QJsonObject &msg)
{
    int hitId = msg["clientId"].toInt(-1);
    if (hitId < 0) return;

    // Local player
    if (hitId == myClientId) {
        if (lastPlayerHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) {
            qDebug() << "Local player hit via network!";
            lastPlayerHit = QTime::currentTime();
        }
    }
    // Networked players
    else if (netPlayers.contains(hitId)) {
        NetworkPlayer &np = netPlayers[hitId];
        if (np.lastHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD) {
            qDebug() << "Networked player" << hitId << "hit!";
            np.lastHit = QTime::currentTime();

            // Flash effect
            if (np.effect) {
                np.effect->setOpacity(0.5);
                QTimer::singleShot(GRACE_PERIOD, [effect = np.effect]() {
                    effect->setOpacity(1.0);
                });
            }
        }
    }
}

QRect GraphicsDialog::getSafeRandomSpawnRect(int w, int h)
{
    QRect rect;
    bool valid = false;

    while (!valid) {
        int rx = QRandomGenerator::global()->bounded(WALL_THICKNESS,
                    SCREEN_WIDTH - w - WALL_THICKNESS);
        int ry = QRandomGenerator::global()->bounded(WALL_THICKNESS,
                    SCREEN_HEIGHT - h - WALL_THICKNESS);
        rect = QRect(rx, ry, w, h);

        // Must not be inside walls
        if (walls->collidesWithWall(rect))
            continue;

        // Must not collide with any enemies
        for (auto e : enemies) {
            if (e && rect.intersects(e->geometry())) {
                valid = false;
                goto next_try;
            }
        }

        // Must not collide with any network players
        for (auto &np : netPlayers) {
            if (np.label && rect.intersects(np.label->geometry())) {
                valid = false;
                goto next_try;
            }
        }
        valid = true;

        next_try: ;
    }
    return rect;
}

bool GraphicsDialog::setupDatabase() {
    // Setup database
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("sprites.db");

    if (!db.open()) {
        qDebug() << "Database open error:" << db.lastError();
        return false;
    }

    // Create table
    QSqlQuery q;
    if (!q.exec("CREATE TABLE IF NOT EXISTS sprites ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "name TEXT UNIQUE, "
                "image_path TEXT)"))
    {
        qDebug() << "Error creating table:" << q.lastError();
        return false;
    }

    // Insert default sprites (ignoring duplicates)
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('Blue',   ':/sprites/blueSprite.png')");
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('Red',    ':/sprites/redSprite.png')");
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('Yellow', ':/sprites/yellowSprite.png')");
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('Green',  ':/sprites/greenSprite.png')");
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('Enemy',  ':/sprites/enemySprite.png')");
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('Bullet', ':/sprites/playerBullet.png')");
    q.exec("INSERT OR IGNORE INTO sprites (name, image_path) VALUES('EBullet',':/sprites/enemyBullet.png')");

    return true;
}

QString GraphicsDialog::getSpritePath(const QString &name) {
    QSqlQuery q;
    q.prepare("SELECT image_path FROM sprites WHERE name = ?");
    q.addBindValue(name);

    if (!q.exec()) {
        qDebug() << "DB Query Error:" << q.lastError();
        return QString();
    }

    if (q.next()) {
        return q.value(0).toString();
    }

    qDebug() << "Sprite not found:" << name;
    return QString();
}
