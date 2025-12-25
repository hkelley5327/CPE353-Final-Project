#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QUdpSocket>
#include <QNetworkDatagram>
#include <QHostAddress>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QMap>
#include <QList>
#include <QtDebug>


#include "clientdata.h"
#include "graphicsdialog.h"

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();

signals:
    void playerColorChanged(int clientId, const QString &username, const QString &color);


protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::Dialog *ui;

    GraphicsDialog *hostedDialog = nullptr;

    QUdpSocket *socket = nullptr;
    QNetworkDatagram msg;

    // Client management
    QList<QHostAddress> clientAddresses;
    QList<quint16> clientPorts;

    QList<int> availableIds;
    QMap<QString, ClientData> clientIdMap; // key = "ip:port"

    // For relaying positions only
    QMap<int, QJsonObject> playerPositions;


    bool activeGame = false;

    // Core functions
    void tx(QJsonObject message);
    void removeClient(const QString &clientKey);
    QString getClientKeyFromClientId(int clientId);
    void broadcastActiveClients();

    // For UI labels only (kick)
    void setActiveClient(const ClientData &clientData);
    void removeActiveClient(const ClientData &clientData);

private slots:
    void configureServer();
    void startGame();
    void kickClient();
    void rx();
};

#endif // DIALOG_H
