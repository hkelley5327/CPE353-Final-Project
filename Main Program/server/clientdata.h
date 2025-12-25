#ifndef CLIENTDATA_H
#define CLIENTDATA_H

#include <QString>
#include <QHostAddress>
#include <QtGlobal>

struct ClientData
{
    int clientId;
    QHostAddress addr;
    quint16 port = 0;
    QString username = "";
    QString color = "white";
    bool isInGame = false;
    bool isAlive = false;
    bool finishedLastLevel = false;
    bool isReady = false;
    int levelsPlayed = 1;
    int score = 0;

    ClientData(int id = -1,
               const QHostAddress &address = QHostAddress(),
               quint16 prt = 0,
               const QString &user = "",
               const QString &col = "white",
               bool inGame = false,
               bool alive = false,
               bool finished = false,
               bool ready = false,
               int level = 1,
               int sc = 0)
        : clientId(id),
          addr(address),
          port(prt),
          username(user),
          color(col),
          isInGame(inGame),
          isAlive(alive),
          finishedLastLevel(finished),
          isReady(ready),
          levelsPlayed(level),
          score(sc)
    {}
};
#endif // CLIENTDATA_H
