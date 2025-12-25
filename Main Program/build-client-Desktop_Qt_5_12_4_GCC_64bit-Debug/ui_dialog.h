/********************************************************************************
** Form generated from reading UI file 'dialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DIALOG_H
#define UI_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QLabel *label;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_3;
    QLineEdit *ipEdit;
    QLineEdit *portEdit;
    QPushButton *connectButton;
    QTabWidget *tabWidget;
    QWidget *gameTab;
    QVBoxLayout *verticalLayout_5;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_6;
    QVBoxLayout *verticalLayout_3;
    QLineEdit *usernameEdit;
    QPushButton *submitButton;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *greenButton;
    QPushButton *blueButton;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *yellowButton;
    QPushButton *redButton;
    QCheckBox *checkBox;
    QTextBrowser *textBrowser;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *messageEdit;
    QPushButton *sendButton;
    QWidget *leaderboardTab;
    QVBoxLayout *verticalLayout_6;
    QTableView *leaderboardTableView;
    QWidget *historyTab;
    QVBoxLayout *verticalLayout_8;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *horizontalLayout_7;
    QRadioButton *allPlayersButton;
    QRadioButton *currentUserButton;
    QTableView *historyTableView;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName(QString::fromUtf8("Dialog"));
        Dialog->resize(600, 500);
        verticalLayout = new QVBoxLayout(Dialog);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label = new QLabel(Dialog);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        font.setWeight(75);
        label->setFont(font);

        horizontalLayout->addWidget(label);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        ipEdit = new QLineEdit(Dialog);
        ipEdit->setObjectName(QString::fromUtf8("ipEdit"));

        horizontalLayout_3->addWidget(ipEdit);

        portEdit = new QLineEdit(Dialog);
        portEdit->setObjectName(QString::fromUtf8("portEdit"));

        horizontalLayout_3->addWidget(portEdit);

        connectButton = new QPushButton(Dialog);
        connectButton->setObjectName(QString::fromUtf8("connectButton"));

        horizontalLayout_3->addWidget(connectButton);


        verticalLayout->addLayout(horizontalLayout_3);

        tabWidget = new QTabWidget(Dialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setEnabled(true);
        QFont font1;
        font1.setBold(false);
        font1.setWeight(50);
        tabWidget->setFont(font1);
        tabWidget->setStyleSheet(QString::fromUtf8(""));
        tabWidget->setTabShape(QTabWidget::Rounded);
        gameTab = new QWidget();
        gameTab->setObjectName(QString::fromUtf8("gameTab"));
        verticalLayout_5 = new QVBoxLayout(gameTab);
        verticalLayout_5->setSpacing(6);
        verticalLayout_5->setContentsMargins(11, 11, 11, 11);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        groupBox = new QGroupBox(gameTab);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        verticalLayout_4 = new QVBoxLayout(groupBox);
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setContentsMargins(11, 11, 11, 11);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        usernameEdit = new QLineEdit(groupBox);
        usernameEdit->setObjectName(QString::fromUtf8("usernameEdit"));

        verticalLayout_3->addWidget(usernameEdit);

        submitButton = new QPushButton(groupBox);
        submitButton->setObjectName(QString::fromUtf8("submitButton"));
        submitButton->setEnabled(false);

        verticalLayout_3->addWidget(submitButton);


        horizontalLayout_6->addLayout(verticalLayout_3);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        greenButton = new QPushButton(groupBox);
        greenButton->setObjectName(QString::fromUtf8("greenButton"));
        greenButton->setEnabled(false);

        horizontalLayout_4->addWidget(greenButton);

        blueButton = new QPushButton(groupBox);
        blueButton->setObjectName(QString::fromUtf8("blueButton"));
        blueButton->setEnabled(false);
        QFont font2;
        font2.setBold(false);
        font2.setItalic(false);
        font2.setWeight(50);
        blueButton->setFont(font2);

        horizontalLayout_4->addWidget(blueButton);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        yellowButton = new QPushButton(groupBox);
        yellowButton->setObjectName(QString::fromUtf8("yellowButton"));
        yellowButton->setEnabled(false);

        horizontalLayout_5->addWidget(yellowButton);

        redButton = new QPushButton(groupBox);
        redButton->setObjectName(QString::fromUtf8("redButton"));
        redButton->setEnabled(false);

        horizontalLayout_5->addWidget(redButton);


        verticalLayout_2->addLayout(horizontalLayout_5);


        horizontalLayout_6->addLayout(verticalLayout_2);

        checkBox = new QCheckBox(groupBox);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));

        horizontalLayout_6->addWidget(checkBox);


        verticalLayout_4->addLayout(horizontalLayout_6);


        verticalLayout_5->addWidget(groupBox);

        textBrowser = new QTextBrowser(gameTab);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));

        verticalLayout_5->addWidget(textBrowser);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        messageEdit = new QLineEdit(gameTab);
        messageEdit->setObjectName(QString::fromUtf8("messageEdit"));

        horizontalLayout_2->addWidget(messageEdit);

        sendButton = new QPushButton(gameTab);
        sendButton->setObjectName(QString::fromUtf8("sendButton"));
        sendButton->setEnabled(false);

        horizontalLayout_2->addWidget(sendButton);


        verticalLayout_5->addLayout(horizontalLayout_2);

        tabWidget->addTab(gameTab, QString());
        leaderboardTab = new QWidget();
        leaderboardTab->setObjectName(QString::fromUtf8("leaderboardTab"));
        leaderboardTab->setEnabled(true);
        verticalLayout_6 = new QVBoxLayout(leaderboardTab);
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setContentsMargins(11, 11, 11, 11);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        leaderboardTableView = new QTableView(leaderboardTab);
        leaderboardTableView->setObjectName(QString::fromUtf8("leaderboardTableView"));

        verticalLayout_6->addWidget(leaderboardTableView);

        tabWidget->addTab(leaderboardTab, QString());
        historyTab = new QWidget();
        historyTab->setObjectName(QString::fromUtf8("historyTab"));
        historyTab->setEnabled(true);
        verticalLayout_8 = new QVBoxLayout(historyTab);
        verticalLayout_8->setSpacing(6);
        verticalLayout_8->setContentsMargins(11, 11, 11, 11);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setSpacing(6);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        allPlayersButton = new QRadioButton(historyTab);
        allPlayersButton->setObjectName(QString::fromUtf8("allPlayersButton"));
        allPlayersButton->setChecked(true);

        horizontalLayout_7->addWidget(allPlayersButton);

        currentUserButton = new QRadioButton(historyTab);
        currentUserButton->setObjectName(QString::fromUtf8("currentUserButton"));
        currentUserButton->setEnabled(false);

        horizontalLayout_7->addWidget(currentUserButton);


        verticalLayout_7->addLayout(horizontalLayout_7);

        historyTableView = new QTableView(historyTab);
        historyTableView->setObjectName(QString::fromUtf8("historyTableView"));

        verticalLayout_7->addWidget(historyTableView);


        verticalLayout_8->addLayout(verticalLayout_7);

        tabWidget->addTab(historyTab, QString());

        verticalLayout->addWidget(tabWidget);


        retranslateUi(Dialog);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QApplication::translate("Dialog", "Dialog", nullptr));
        label->setText(QApplication::translate("Dialog", "Bezerk Overload Client", nullptr));
        ipEdit->setPlaceholderText(QApplication::translate("Dialog", "Enter IP Address Here", nullptr));
        portEdit->setPlaceholderText(QApplication::translate("Dialog", "Enter Port # Here", nullptr));
        connectButton->setText(QApplication::translate("Dialog", "Connect", nullptr));
        groupBox->setTitle(QApplication::translate("Dialog", "Player Profile", nullptr));
        usernameEdit->setPlaceholderText(QApplication::translate("Dialog", "Enter Username Here", nullptr));
        submitButton->setText(QApplication::translate("Dialog", "Submit", nullptr));
        greenButton->setText(QApplication::translate("Dialog", "Green", nullptr));
        blueButton->setText(QApplication::translate("Dialog", "Blue", nullptr));
        yellowButton->setText(QApplication::translate("Dialog", "Yellow", nullptr));
        redButton->setText(QApplication::translate("Dialog", "Red", nullptr));
        checkBox->setText(QApplication::translate("Dialog", "Ready?", nullptr));
        messageEdit->setPlaceholderText(QApplication::translate("Dialog", "Enter Message Here", nullptr));
        sendButton->setText(QApplication::translate("Dialog", "Send", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(gameTab), QApplication::translate("Dialog", "Game", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(leaderboardTab), QApplication::translate("Dialog", "Leaderboard", nullptr));
        allPlayersButton->setText(QApplication::translate("Dialog", "All Players", nullptr));
        currentUserButton->setText(QApplication::translate("Dialog", "Current User", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(historyTab), QApplication::translate("Dialog", "History", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIALOG_H
