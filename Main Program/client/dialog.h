#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QUdpSocket>
#include <QHostAddress>
#include <QtDebug>
#include <QCloseEvent>
#include <QColor>
#include <QRegExp>
#include <QList>
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkInterface>
#include <QJsonArray>
#include <QTableView>
#include <QStandardItemModel>
#include <QCheckBox>
#include <QTimer>

class GraphicsDialog;

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();
    QString playerUsername;

public slots:
    void sendPlayerPosition(int clientId, int x, int y, int angle);

protected:
    void closeEvent(QCloseEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    Ui::Dialog *ui;
    void sendJson(const QJsonObject &data);

    QUdpSocket* socket;
    bool validConnection = false;

    QString ip;
    quint16 port;
    int activeClientId = -1;

    QString playerColor;
    QJsonArray clientDataArray;

    void disconnectFromServer();
    QString getLocalIpAddress();
    void setLocalIpAddress();
    void setPlayerColor(QString &color);
    int parseClientIdFromMsg(const QString &msg);
    bool isUsernameTaken(QString username);

    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    bool shoot = false;
    QTimer inputTimer;
    void sendInputUpdate();

private slots:
    void connectToServer();
    void leaveGame();
    void processMsg();
    void sendMsg();

    void onColorButtonClick();
    void onSubmitButtonClick();
    void onSendButtonClick();
    void submitUsername();
    void setPlayerReady();
};

#endif // DIALOG_H
