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
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer;
    QLabel *label;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *startButton;
    QTabWidget *tabWidget;
    QWidget *logTab;
    QHBoxLayout *horizontalLayout_3;
    QVBoxLayout *verticalLayout_2;
    QTextBrowser *textBrowser;
    QHBoxLayout *horizontalLayout;
    QLineEdit *ipEdit;
    QLineEdit *portEdit;
    QPushButton *configureButton;
    QWidget *manageTab;
    QVBoxLayout *verticalLayout_5;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_2;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *button1;
    QPushButton *button2;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *button3;
    QPushButton *button4;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName(QString::fromUtf8("Dialog"));
        Dialog->resize(500, 400);
        verticalLayout = new QVBoxLayout(Dialog);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        label = new QLabel(Dialog);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        font.setWeight(75);
        label->setFont(font);

        horizontalLayout_2->addWidget(label);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout_2);

        startButton = new QPushButton(Dialog);
        startButton->setObjectName(QString::fromUtf8("startButton"));
        startButton->setEnabled(false);

        verticalLayout->addWidget(startButton);

        tabWidget = new QTabWidget(Dialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        logTab = new QWidget();
        logTab->setObjectName(QString::fromUtf8("logTab"));
        horizontalLayout_3 = new QHBoxLayout(logTab);
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        textBrowser = new QTextBrowser(logTab);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));

        verticalLayout_2->addWidget(textBrowser);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        ipEdit = new QLineEdit(logTab);
        ipEdit->setObjectName(QString::fromUtf8("ipEdit"));

        horizontalLayout->addWidget(ipEdit);

        portEdit = new QLineEdit(logTab);
        portEdit->setObjectName(QString::fromUtf8("portEdit"));

        horizontalLayout->addWidget(portEdit);

        configureButton = new QPushButton(logTab);
        configureButton->setObjectName(QString::fromUtf8("configureButton"));
        configureButton->setEnabled(true);

        horizontalLayout->addWidget(configureButton);


        verticalLayout_2->addLayout(horizontalLayout);


        horizontalLayout_3->addLayout(verticalLayout_2);

        tabWidget->addTab(logTab, QString());
        manageTab = new QWidget();
        manageTab->setObjectName(QString::fromUtf8("manageTab"));
        verticalLayout_5 = new QVBoxLayout(manageTab);
        verticalLayout_5->setSpacing(6);
        verticalLayout_5->setContentsMargins(11, 11, 11, 11);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        label_2 = new QLabel(manageTab);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        verticalLayout_4->addWidget(label_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        button1 = new QPushButton(manageTab);
        button1->setObjectName(QString::fromUtf8("button1"));
        button1->setEnabled(false);

        horizontalLayout_5->addWidget(button1);

        button2 = new QPushButton(manageTab);
        button2->setObjectName(QString::fromUtf8("button2"));
        button2->setEnabled(false);

        horizontalLayout_5->addWidget(button2);


        verticalLayout_3->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        button3 = new QPushButton(manageTab);
        button3->setObjectName(QString::fromUtf8("button3"));
        button3->setEnabled(false);

        horizontalLayout_4->addWidget(button3);

        button4 = new QPushButton(manageTab);
        button4->setObjectName(QString::fromUtf8("button4"));
        button4->setEnabled(false);

        horizontalLayout_4->addWidget(button4);


        verticalLayout_3->addLayout(horizontalLayout_4);


        verticalLayout_4->addLayout(verticalLayout_3);


        verticalLayout_5->addLayout(verticalLayout_4);

        tabWidget->addTab(manageTab, QString());

        verticalLayout->addWidget(tabWidget);


        retranslateUi(Dialog);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QApplication::translate("Dialog", "Dialog", nullptr));
        label->setText(QApplication::translate("Dialog", "Bezerk Overload", nullptr));
        startButton->setText(QApplication::translate("Dialog", "Start Game", nullptr));
        ipEdit->setPlaceholderText(QApplication::translate("Dialog", "Enter IP Address Here", nullptr));
        portEdit->setPlaceholderText(QApplication::translate("Dialog", "Enter Port # Here", nullptr));
        configureButton->setText(QApplication::translate("Dialog", "Configure", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(logTab), QApplication::translate("Dialog", "Setup/Log", nullptr));
        label_2->setText(QApplication::translate("Dialog", "View Active Clients\n"
"Press button to kick!", nullptr));
        button1->setText(QApplication::translate("Dialog", "Client 1", nullptr));
        button2->setText(QApplication::translate("Dialog", "Client 2", nullptr));
        button3->setText(QApplication::translate("Dialog", "Client 3", nullptr));
        button4->setText(QApplication::translate("Dialog", "Client 4", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(manageTab), QApplication::translate("Dialog", "Manage", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIALOG_H
