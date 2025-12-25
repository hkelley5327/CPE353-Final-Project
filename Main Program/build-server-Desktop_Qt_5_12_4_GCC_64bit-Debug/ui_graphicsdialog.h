/********************************************************************************
** Form generated from reading UI file 'graphicsdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GRAPHICSDIALOG_H
#define UI_GRAPHICSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_GraphicsDialog
{
public:
    QVBoxLayout *verticalLayout;

    void setupUi(QDialog *GraphicsDialog)
    {
        if (GraphicsDialog->objectName().isEmpty())
            GraphicsDialog->setObjectName(QString::fromUtf8("GraphicsDialog"));
        GraphicsDialog->resize(500, 400);
        verticalLayout = new QVBoxLayout(GraphicsDialog);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));

        retranslateUi(GraphicsDialog);

        QMetaObject::connectSlotsByName(GraphicsDialog);
    } // setupUi

    void retranslateUi(QDialog *GraphicsDialog)
    {
        GraphicsDialog->setWindowTitle(QApplication::translate("GraphicsDialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GraphicsDialog: public Ui_GraphicsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GRAPHICSDIALOG_H
