#include "dialog.h"
#include "ui_dialog.h"

#include <QNetworkInterface>
#include <QCloseEvent>
#include <algorithm>

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);

    // Setup local IP
    for (const QNetworkInterface &iface : QNetworkInterface::allInterfaces())
    {
        if (iface.flags() & QNetworkInterface::IsUp)
        {
            for (const QNetworkAddressEntry &entry : iface.addressEntries())
            {
                QHostAddress ip = entry.ip();
                if (ip.protocol() == QAbstractSocket::IPv4Protocol &&
                    ip != QHostAddress("127.0.0.1"))
                {
                    ui->ipEdit->setText(ip.toString());
                    break;
                }
            }
        }
    }

    ui->portEdit->setText("5678");
    ui->textBrowser->append("Press Configure to start a server.");

    connect(ui->configureButton, &QPushButton::clicked, this, &Dialog::configureServer);
    connect(ui->startButton, &QPushButton::clicked, this, &Dialog::startGame);

    connect(ui->button1, &QPushButton::clicked, this, &Dialog::kickClient);
    connect(ui->button2, &QPushButton::clicked, this, &Dialog::kickClient);
    connect(ui->button3, &QPushButton::clicked, this, &Dialog::kickClient);
    connect(ui->button4, &QPushButton::clicked, this, &Dialog::kickClient);

    for (int i = 1; i <= 4; ++i)
        availableIds.append(i);
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::closeEvent(QCloseEvent *event)
{
    if (socket && socket->isOpen())
    {
        QJsonObject msg;
        msg["type"] = "DISCONNECT_ALL";
        msg["message"] = "Server closing.";
        tx(msg);

        socket->close();
    }

    event->accept();
}

void Dialog::configureServer()
{
    bool ipHasText = !ui->ipEdit->text().isEmpty();
    bool portHasText = !ui->portEdit->text().isEmpty();

    if (!ipHasText || !portHasText) { return; }

    if (availableIds.size() != 1)
    {
        qDebug() << availableIds.size() << 4;
        QJsonObject disconnectAllMessage;
        disconnectAllMessage["type"] = "DISCONNECT_ALL";
        disconnectAllMessage["message"] = "Server is shutting down. Disconnecting all clients.";

        tx(disconnectAllMessage);
    }

    if (socket && socket->isOpen()) {
        qDebug() << "closing socket";
        socket->close();
        qDebug() << "Server socket disconnected.";
    }

    socket = new QUdpSocket(this);

    QString ip = ui->ipEdit->text();
    quint16 port = ui->portEdit->text().toUInt();

    // bind the socket to the specified IP and port
    bool success = socket->bind(QHostAddress(ip), port);
    if (!success)
    {
        ui->textBrowser->append("Failed to bind server socket: " + socket->errorString());
        return;
    }

    connect(socket, &QUdpSocket::readyRead, this, &Dialog::rx);

    ui->ipEdit->clear();
    ui->portEdit->clear();
    ui->textBrowser->clear();
    clientIdMap.clear();

    if (socket->isValid())
    {
        ui->textBrowser->append("Server Active: " + ip + ":" + QString::number(port));
        ui->textBrowser->append("Connect at least one client to start a multiplayer game.");

        // Enable the Start Game button if at least the local player exists
        if (clientIdMap.isEmpty()) {
             ui->startButton->setEnabled(true);
             ui->textBrowser->append("No clients connected. You can start a local game.");
         }
        else {
            ui->configureButton->setEnabled(false);
        }
    }
    activeGame = false;
}

void Dialog::startGame()
{
    if (activeGame) return;

    // ensure all clients are ready before starting
    for (auto it = clientIdMap.begin(); it != clientIdMap.end(); ++it)
    {
        if (!it.value().isReady)
        {
            ui->textBrowser->append("Cannot start game: not all clients are ready.");
            return; // exit early if any client is not ready
        }
    }

    // Create server-side graphics/simulation window
    GraphicsDialog *g = new GraphicsDialog(nullptr, false, -1);
    g->setAttribute(Qt::WA_DeleteOnClose);
    g->show();

    // If single-player (no clients connected), close the server dialog when game finishes
    if (clientIdMap.isEmpty()) {
        connect(g, &GraphicsDialog::gameFinished, this, &Dialog::close);
    }

    // Add currently connected clients into the sim
    for (auto it = clientIdMap.begin(); it != clientIdMap.end(); ++it) {
        if (it.value().clientId != -1) {
            QString uname = it.value().username;
            QString color = it.value().color;
            if (color.isEmpty())
                color = "green"; // default if no color selected

            static QVector<QPoint> spawnPoints = {
                {100, 100},
                {400, 100},
                {100, 400},
                {400, 400}
            };

            int spawnIndex = 0;

            for (auto it = clientIdMap.begin(); it != clientIdMap.end(); ++it) {
                if (it.value().clientId != -1) {
                    QString uname = it.value().username;
                    QString color = it.value().color;
                    if (color.isEmpty())
                        color = "green"; // default if no color selected

                    QPoint spawn = spawnPoints[spawnIndex % spawnPoints.size()];
                    spawnIndex++;

                    g->addNetworkPlayer(it.value().clientId, uname, color);
                    it.value().isInGame = true;
                }
            }
            it.value().isInGame = true;
        }
    }

    // Forward incoming INPUT messages to the GraphicsDialog:
    // connect a lambda or store pointer and call in rx()
    hostedDialog = g; // make hostedDialog a member pointer in Dialog

    // connect the signal so when Dialog emits playerColorChanged we update the sim
    connect(this, &Dialog::playerColorChanged,
            hostedDialog, &GraphicsDialog::addNetworkPlayer);

    // connect state updates -> tx to clients
    connect(g, &GraphicsDialog::stateUpdated, this, [this](const QJsonObject &state){
        tx(state); // broadcast authoritative positions to all clients
    });

    // Now broadcast start like before
    QJsonObject obj;
    obj["type"] = "START";
    obj["message"] = "Game Started.";
    tx(obj);

    ui->textBrowser->append("Game Started (server-hosted).");
    activeGame = true;
}

void Dialog::rx()
{
    while (socket->hasPendingDatagrams())
    {
        msg = socket->receiveDatagram();

        QString clientIP = msg.senderAddress().toString();
        quint16 senderPort = msg.senderPort();
        QByteArray incomingMsg = msg.data();
        QHostAddress senderAddress = msg.senderAddress();

        QString clientKey = QString("%1:%2").arg(clientIP).arg(senderPort);

        QJsonDocument doc = QJsonDocument::fromJson(incomingMsg);
        if (!doc.isObject()) return; // check if the received data is a valid JSON object

        QJsonObject jsonObj = doc.object();
        QString type = jsonObj["type"].toString();

        qDebug() << "rx";
        qDebug() << jsonObj;

        if (type == "DISCONNECT")
        {
            removeClient(clientKey);
            broadcastActiveClients();
            return;
        }
        else if (type == "CONNECT")
        {
            // handle new connections
            int clientId = -1;
            if (!clientIdMap.contains(clientKey) && !availableIds.isEmpty())
            {
                clientId = availableIds.takeFirst();
                clientIdMap[clientKey].clientId = clientId;
                clientIdMap[clientKey].isInGame = false;
                clientIdMap[clientKey].username = QString("Client %1").arg(clientId); // set default username

                clientIdMap[clientKey].addr = senderAddress;
                clientIdMap[clientKey].port = senderPort;
                setActiveClient(clientIdMap[clientKey]);
            }
            else
            {
                // reject the connection if no IDs are available
                QJsonObject rejectionMessage;
                rejectionMessage["type"] = "REJECTION";
                rejectionMessage["message"] = "Server is full. Try again later.";
                QJsonDocument rejectionDoc(rejectionMessage);
                socket->writeDatagram(rejectionDoc.toJson(), senderAddress, senderPort);
                ui->textBrowser->append("Connection rejected: Server is full.");
                return;
            }
            if (hostedDialog) {
                hostedDialog->addNetworkPlayer(clientId, clientIdMap[clientKey].username, clientIdMap[clientKey].color);
            }

            // notify the new client
            QJsonObject welcomeMessage;
            welcomeMessage["type"] = "WELCOME";
            welcomeMessage["message"] = "Welcome to Bezerk! You are Client " + QString::number(clientId);
            QJsonDocument welcomeDoc(welcomeMessage);
            socket->writeDatagram(welcomeDoc.toJson(), senderAddress, senderPort);

            // broadcast new connection
            QJsonObject broadcastMessage;
            broadcastMessage["type"] = "JOINED";
            broadcastMessage["message"] = QString("%1 (%2:%3) has joined the server.")
                    .arg(clientIdMap[clientKey].username)
                    .arg(clientIP)
                    .arg(senderPort);
            ui->textBrowser->append(broadcastMessage["message"].toString());
            tx(broadcastMessage);

            broadcastActiveClients();
        }
        else if (type == "INPUT")
        {
            // forward to hosted simulation if present
            if (hostedDialog) {
                hostedDialog->receiveNetworkInput(jsonObj);
            }
            continue;
        }
        else if (type == "READY")
        {
            if (jsonObj["status"].toBool() == true)
            {
                clientIdMap[clientKey].isReady = true;
            }
            else if (jsonObj["status"].toBool() == false)
            {
                clientIdMap[clientKey].isReady = false;
            }
            ui->textBrowser->append(jsonObj["message"].toString());

            QJsonObject outgoingMessage;
            outgoingMessage["type"] = "MESSAGE";
            outgoingMessage["message"] = jsonObj["message"];
            tx(outgoingMessage);
        }
        else if (type == "MESSAGE")
        {
            // handle incoming messages from clients
            QString message = jsonObj["message"].toString();

            if (clientIdMap.contains(clientKey) && !message.isEmpty())
            {
                ui->textBrowser->append(QString("%1 (%2:%3): %4")
                                         .arg(clientIdMap[clientKey].username)
                                         .arg(clientIP)
                                         .arg(senderPort)
                                         .arg(message));

                QJsonObject outgoingMessage;
                outgoingMessage["type"] = "MESSAGE";
                outgoingMessage["message"] = QString("%1 (%2:%3)> %4")
                        .arg(clientIdMap[clientKey].username)
                        .arg(clientIP)
                        .arg(senderPort)
                        .arg(message);
                tx(outgoingMessage);
            }
        }
        else if (type == "USERNAME")
        {
            QString username = jsonObj["username"].toString();
            if (clientIdMap.contains(clientKey))
            {
                clientIdMap[clientKey].username = username;
                ui->textBrowser->append(QString("Client %1 set their username to: %2")
                                         .arg(clientIdMap[clientKey].clientId)
                                         .arg(username));
            }
            broadcastActiveClients();
        }
        else if (type == "PLAYER_COLOR")
        {
            QString color = jsonObj["color"].toString();
            if (clientIdMap.contains(clientKey))
            {
                clientIdMap[clientKey].color = color;
                ui->textBrowser->append(QString("%1 set their color to: %2")
                                         .arg(clientIdMap[clientKey].username)
                                         .arg(color));

                if (hostedDialog && clientIdMap[clientKey].clientId != -1)
                {
                    int cid = clientIdMap[clientKey].clientId;
                    QString uname = clientIdMap[clientKey].username;
                    hostedDialog->addNetworkPlayer(cid, uname, color);
                }
            }

            broadcastActiveClients();
        }
    }
}

void Dialog::tx(QJsonObject jsonObject)
{
    QJsonDocument doc(jsonObject);
    QByteArray message = doc.toJson(QJsonDocument::Compact);

    for (auto it = clientIdMap.begin(); it != clientIdMap.end(); ++it)
    {
        const ClientData &cd = it.value();
        socket->writeDatagram(message, cd.addr, cd.port);
    }
}

void Dialog::removeClient(const QString &clientKey)
{
    if (!clientIdMap.contains(clientKey))
        return;

    ClientData cd = clientIdMap[clientKey];

    // reset UI button
    removeActiveClient(cd);

    // recycle ID
    availableIds.append(cd.clientId);
    std::sort(availableIds.begin(), availableIds.end());

    clientIdMap.remove(clientKey);
}

QString Dialog::getClientKeyFromClientId(int id)
{
    for (auto it = clientIdMap.begin(); it != clientIdMap.end(); ++it)
        if (it.value().clientId == id)
            return it.key();

    return "";
}

void Dialog::broadcastActiveClients()
{
    QJsonArray arr;

    for (auto it = clientIdMap.begin(); it != clientIdMap.end(); ++it)
    {
        QJsonObject obj;
        obj["clientId"] = it.value().clientId;
        obj["username"] = it.value().username;
        obj["color"] = it.value().color;
        obj["isReady"] = it.value().isReady;
        arr.append(obj);
    }

    QJsonObject msg;
    msg["type"] = "ACTIVE_CLIENTS";
    msg["clients"] = arr;

    tx(msg);
}

void Dialog::setActiveClient(const ClientData &cd)
{
    QList<QPushButton*> btns = {
        ui->button1, ui->button2, ui->button3, ui->button4
    };

    int idx = cd.clientId - 1;
    if (idx >= 0 && idx < btns.size())
    {
        btns[idx]->setEnabled(true);
        btns[idx]->setText(cd.username);
        btns[idx]->setStyleSheet("background-color:" + cd.color);
    }
}

void Dialog::removeActiveClient(const ClientData &cd)
{
    QList<QPushButton*> btns = {
        ui->button1, ui->button2, ui->button3, ui->button4
    };

    int idx = cd.clientId - 1;
    if (idx >= 0 && idx < btns.size())
    {
        btns[idx]->setEnabled(false);
        btns[idx]->setText("Client " + QString::number(cd.clientId));
        btns[idx]->setStyleSheet("");
    }
}

void Dialog::kickClient()
{
    QPushButton *clicked = qobject_cast<QPushButton*>(sender());
    int id = -1;

    if (clicked == ui->button1) id = 1;
    else if (clicked == ui->button2) id = 2;
    else if (clicked == ui->button3) id = 3;
    else if (clicked == ui->button4) id = 4;

    QString key = getClientKeyFromClientId(id);
    if (key.isEmpty())
        return;

    // Send KICKED to that player
    QStringList parts = key.split(":");
    QHostAddress addr(parts[0]);
    quint16 port = parts[1].toUShort();

    QJsonObject obj;
    obj["type"] = "KICKED";
    obj["message"] = "You have been kicked.";

    socket->writeDatagram(QJsonDocument(obj).toJson(), addr, port);

    removeClient(key);
    broadcastActiveClients();
}
