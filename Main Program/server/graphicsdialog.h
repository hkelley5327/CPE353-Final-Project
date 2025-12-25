#ifndef GRAPHICSDIALOG_H
#define GRAPHICSDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QTimer>
#include <QKeyEvent>
#include <QVector>
#include <QPointer>
#include <QTime>
#include <QGraphicsOpacityEffect>
#include <QMap>
#include <QLineF>
#include <QElapsedTimer>

#include "player.h"
#include "walls.h"
#include "defs.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

#include <QJsonObject>
#include <QJsonArray>

namespace Ui { class GraphicsDialog; }

class GraphicsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit GraphicsDialog(QWidget *parent = nullptr,
                            bool networkedClient = false,
                            int clientId = -1);

    ~GraphicsDialog();

    // Apply authoritative state received from server (client mode)
    void applyState(const QJsonObject &state);
    void advanceToNextLevel();
    void handleNetworkHit(const QJsonObject &msg);

    void gameOver(); //game over sequence

    void clearAllGameElements(); // remove everything from the screen
    void showGameOverScreen();   // draw GAME OVER overlay

    QSqlDatabase db;
    bool setupDatabase();
    QString getSpritePath(const QString &name);
    struct NetworkPlayer {
        QLabel* label = nullptr;
        int shootCooldown = 0; // frames until next allowed shot
        int shootDx = 0; // optional for directional shooting
        int shootDy = -1; // default upwards
        QTime lastHit = QTime::currentTime().addSecs(-1);
        QGraphicsOpacityEffect* effect = nullptr;

        bool canBeHit() const {
            return lastHit.msecsTo(QTime::currentTime()) >= GRACE_PERIOD;
        }

        void markHit() {
            lastHit = QTime::currentTime();
        }
    };

    QMap<int, NetworkPlayer> netPlayers;
    QMap<int, QString> playerColors;


public slots:
    void receiveNetworkInput(const QJsonObject &input);
    void addNetworkPlayer(int clientId, const QString &username, const QString &color);
    void removeNetworkPlayer(int clientId);

signals:
    void inputGenerated(const QJsonObject &input);
    void stateUpdated(const QJsonObject &state);
    void gameFinished();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void movementUpdate();
    void boundaries();
    void enemyShoot();

private:
    Ui::GraphicsDialog *ui;

    QLabel *player;
    QVector<QPointer<QLabel>> enemies;

    Movement movement;
    Shooting shooting;
    Walls* walls;
    QTimer *moveTimer;
    QTimer *enemyShootTimer;

    bool upPress, downPress, leftPress, rightPress;
    int shootX, shootY;
    QTime lastPlayerHit;
    QGraphicsOpacityEffect *playerEffect;

    bool gameReady;

    void emitState();

    QRect getSafeRandomSpawnRect(int w, int h);

    // Networking flags
    bool isNetworkedClient = false;
    int myClientId = -1;

    QLabel* getClosestPlayerToEnemy(QLabel* enemy);

    // Gameplay timer UI + state
    QLabel *clockLabel = nullptr;
    QTimer *gameTimer = nullptr;
    int elapsedSeconds = 0;
    bool timerStarted = false;
    QElapsedTimer elapsedTimer;
};

#endif // GRAPHICSDIALOG_H
