#include "dialog.h"
#include "ui_dialog.h"
#include <QApplication>
#include <QFontDatabase>
#include <QDateTime>

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);

    qApp->installEventFilter(this);

    connect(&inputTimer, &QTimer::timeout, this, &Dialog::sendInputUpdate);
    inputTimer.start(33);  // ~30 FPS input rate
    setFocusPolicy(Qt::StrongFocus);

    setLocalIpAddress();
    ui->portEdit->setText(QString::number(5678)); // sets default, can be changed later

    connect(ui->usernameEdit, &QLineEdit::returnPressed, this, &Dialog::onSubmitButtonClick);
    connect(ui->messageEdit, &QLineEdit::returnPressed, this, &Dialog::onSendButtonClick);

    connect(ui->connectButton, &QPushButton::clicked, this, &Dialog::connectToServer);
    connect(ui->submitButton, &QPushButton::clicked, this, &Dialog::submitUsername);

    connect(ui->blueButton, &QPushButton::clicked, this, &Dialog::onColorButtonClick);
    connect(ui->yellowButton, &QPushButton::clicked, this, &Dialog::onColorButtonClick);
    connect(ui->redButton, &QPushButton::clicked, this, &Dialog::onColorButtonClick);

    connect(ui->checkBox, &QCheckBox::stateChanged, this, &Dialog::setPlayerReady);
}

void Dialog::connectToServer()
{
    bool ipHasText = !ui->ipEdit->text().isEmpty();
    bool portHasText = !ui->portEdit->text().isEmpty();

    if (!ipHasText || !portHasText) { return; }

    if (validConnection)
    {
        validConnection = false;
        leaveGame();
        disconnectFromServer();
        ui->textBrowser->clear();
        ui->sendButton->setEnabled(false);
        ui->submitButton->setEnabled(false);
        ui->greenButton->setEnabled(false);
        ui->blueButton->setEnabled(false);
        ui->yellowButton->setEnabled(false);
        ui->redButton->setEnabled(false);
        ui->greenButton->setStyleSheet("");
        ui->blueButton->setStyleSheet("");
        ui->yellowButton->setStyleSheet("");
        ui->redButton->setStyleSheet("");
        ui->currentUserButton->setEnabled(false);
    }

    socket = new QUdpSocket(this);

    ip = ui->ipEdit->text();
    port = ui->portEdit->text().toUInt();

    socket->connectToHost(QHostAddress(ip), port);
    connect(socket, &QUdpSocket::readyRead, this, &Dialog::processMsg);

    if (socket->isValid())
    {
        QJsonObject connectMessage;
        connectMessage["type"] = "CONNECT";
        sendJson(connectMessage);

        connect(ui->sendButton, &QPushButton::clicked, this, &Dialog::sendMsg);
    }
}

bool Dialog::eventFilter(QObject *obj, QEvent *event)
{
    if (!validConnection) return false;

    // Only care about key presses
    if (event->type() == QEvent::KeyPress)
    {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);

        // If a text input has focus, DO NOT override typing
        if (qobject_cast<QLineEdit*>(QApplication::focusWidget()))
            return false;

        // Otherwise handle game controls
        switch (keyEvent->key())
        {
            case Qt::Key_W: up = true; break;
            case Qt::Key_A: left = true; break;
            case Qt::Key_S: down = true; break;
            case Qt::Key_D: right = true; break;

            case Qt::Key_I: up = true; break;
            case Qt::Key_J: left = true; break;
            case Qt::Key_K: down = true; break;
            case Qt::Key_L: right = true; break;

            case Qt::Key_Space: shoot = true; break;
        }
        return false; // allow Qt to continue processing
    }

    if (event->type() == QEvent::KeyRelease)
    {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);

        // Same logic as above
        if (qobject_cast<QLineEdit*>(QApplication::focusWidget()))
            return false;

        switch (keyEvent->key())
        {
            case Qt::Key_W: up = false; break;
            case Qt::Key_A: left = false; break;
            case Qt::Key_S: down = false; break;
            case Qt::Key_D: right = false; break;

            case Qt::Key_I: up = false; break;
            case Qt::Key_J: left = false; break;
            case Qt::Key_K: down = false; break;
            case Qt::Key_L: right = false; break;

            case Qt::Key_Space: shoot = false; break;
        }
        return false;
    }

    return false;
}

void Dialog::sendInputUpdate()
{
    if (!validConnection) return;

    int dx = 0, dy = 0;

    if (up) dy -= 1;
    if (down) dy += 1;
    if (left) dx -= 1;
    if (right) dx += 1;

    QJsonObject inp;
    inp["type"] = "INPUT";
    inp["clientId"] = activeClientId;
    inp["dx"] = dx;
    inp["dy"] = dy;
    inp["shoot"] = shoot;
    qDebug() << "INPUT SENT:" << inp;

    inp["tick"] = (qint64)QDateTime::currentMSecsSinceEpoch();

    sendJson(inp);
}

void Dialog::sendPlayerPosition(int clientId, int x, int y, int angle)
{
    // Keep this for future game movement support
    QJsonObject message;
    message["type"] = "POSITION";

    QJsonArray arr;
    QJsonObject pos;
    pos["clientId"] = clientId;
    pos["x"] = x;
    pos["y"] = y;
    pos["angle"] = angle;
    arr.append(pos);

    message["players"] = arr;

    sendJson(message);
}

void Dialog::onSubmitButtonClick()
{
    ui->submitButton->click();
}

void Dialog::onSendButtonClick()
{
    ui->sendButton->click();
}

void Dialog::disconnectFromServer()
{
    QJsonObject disconnectMessage;
    disconnectMessage["type"] = "DISCONNECT";
    sendJson(disconnectMessage);

    socket->disconnectFromHost();
    delete socket;
}

void Dialog::closeEvent(QCloseEvent *event)
{
    if (validConnection)
    {
        leaveGame();
        disconnectFromServer();
    }
    event->accept();
}

void Dialog::leaveGame()
{
    QJsonObject leaveMsg;
    leaveMsg["type"] = "LEAVE";
    sendJson(leaveMsg);
}

void Dialog::setPlayerReady()
{
    QJsonObject readyMsg;
    readyMsg["type"] = "READY";
    readyMsg["status"] = ui->checkBox->isChecked();
    readyMsg["message"] = QString("%1 %2")
                              .arg(playerUsername)
                              .arg(ui->checkBox->isChecked() ? "ready!" : "not ready!");
    sendJson(readyMsg);
}

void Dialog::sendMsg()
{
    QString msg = ui->messageEdit->text();
    QJsonObject jsonMessage;
    jsonMessage["type"] = "MESSAGE";
    jsonMessage["message"] = msg;
    sendJson(jsonMessage);
    ui->messageEdit->clear();
}

void Dialog::sendJson(const QJsonObject &data)
{
    QJsonDocument doc(data);
    QByteArray ba = doc.toJson(QJsonDocument::Compact);
    socket->writeDatagram(ba, QHostAddress(ip), port);
}

void Dialog::processMsg()
{
    while (socket->hasPendingDatagrams())
    {
        QByteArray ba;
        ba.resize(socket->pendingDatagramSize());
        QHostAddress sender;
        quint16 senderPort;
        socket->readDatagram(ba.data(), ba.size(), &sender, &senderPort);

        QJsonDocument doc = QJsonDocument::fromJson(ba);
        if (!doc.isObject()) return;

        QJsonObject jsonObj = doc.object();
        QString type = jsonObj["type"].toString();
        QString message = jsonObj["message"].toString();

        if (type == "WELCOME")
        {
            validConnection = true;
            ui->textBrowser->append("Connected: " + ip + ":" + QString::number(port));
            activeClientId = parseClientIdFromMsg(message);
            ui->textBrowser->append(message);
            ui->sendButton->setEnabled(true);
            ui->submitButton->setEnabled(true);
            ui->greenButton->setEnabled(false);
            ui->blueButton->setEnabled(true);
            ui->yellowButton->setEnabled(true);
            ui->redButton->setEnabled(true);
        }
        else if (type == "START")
        {
            ui->textBrowser->append("Game has started!");
        }

        else if (type == "ACTIVE_CLIENTS")
        {
            clientDataArray = jsonObj["clientData"].toArray();
            // NOOP
        }
        else if (type == "POSITION")
        {
            // NOOP
        }
        else if (type == "GAME_OVER" || type == "LEVEL_OVER" || type == "PLAYER_FINISHED")
        {
            // NOOP
        }
        else if (!message.isEmpty())
        {
            ui->textBrowser->append(message);
        }
    }
}

int Dialog::parseClientIdFromMsg(const QString &msg)
{
    QRegExp regex("You are Client (\\d+)");
    if (regex.indexIn(msg) != -1)
        return regex.cap(1).toInt();
    return -1;
}

void Dialog::onColorButtonClick()
{
    QPushButton* button = static_cast<QPushButton*>(sender());
    if (!button) return;

    QString color;
    if (button == ui->greenButton) color = "green";
    else if (button == ui->blueButton) color = "blue";
    else if (button == ui->yellowButton) color = "yellow";
    else if (button == ui->redButton) color = "red";

    setPlayerColor(color);
}

void Dialog::setPlayerColor(QString &color)
{
    playerColor = color;

    QJsonObject colorMessage;
    colorMessage["type"] = "PLAYER_COLOR";
    colorMessage["clientId"] = activeClientId;
    colorMessage["color"] = playerColor;
    sendJson(colorMessage);

    ui->textBrowser->append("Color selected: " + playerColor);
}

void Dialog::submitUsername()
{
    playerUsername = ui->usernameEdit->text();

    if (playerUsername.isEmpty())
        return;

    if (isUsernameTaken(playerUsername))
    {
        ui->textBrowser->append("Username taken.");
        return;
    }

    QJsonObject usernameMsg;
    usernameMsg["type"] = "USERNAME";
    usernameMsg["clientId"] = activeClientId;
    usernameMsg["username"] = playerUsername;
    sendJson(usernameMsg);

    ui->textBrowser->append("Username submitted: " + playerUsername);
}

bool Dialog::isUsernameTaken(QString username)
{
    for (const QJsonValue &v : clientDataArray)
    {
        QJsonObject obj = v.toObject();
        if (obj["username"].toString() == username)
            return true;
    }
    return false;
}

QString Dialog::getLocalIpAddress()
{
    QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface &interface : interfaces)
    {
        if (interface.flags() & QNetworkInterface::IsUp)
        {
            for (const QNetworkAddressEntry &entry : interface.addressEntries())
            {
                QHostAddress ip = entry.ip();
                if (ip.protocol() == QAbstractSocket::IPv4Protocol && ip != QHostAddress("127.0.0.1"))
                    return ip.toString();
            }
        }
    }
    return QString();
}

void Dialog::setLocalIpAddress()
{
    QString localIp = getLocalIpAddress();
    if (!localIp.isEmpty())
        ui->ipEdit->setText(localIp);
}

Dialog::~Dialog()
{
    delete ui;
}
