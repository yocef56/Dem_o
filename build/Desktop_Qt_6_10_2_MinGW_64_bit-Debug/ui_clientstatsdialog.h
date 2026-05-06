/********************************************************************************
** Form generated from reading UI file 'clientstatsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIENTSTATSDIALOG_H
#define UI_CLIENTSTATSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ClientStatsDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *lblTotal;
    QLabel *lblGrowth;
    QWidget *chartContainer;
    QVBoxLayout *chartLayout;
    QPushButton *btnClose;

    void setupUi(QDialog *ClientStatsDialog)
    {
        if (ClientStatsDialog->objectName().isEmpty())
            ClientStatsDialog->setObjectName("ClientStatsDialog");
        ClientStatsDialog->resize(600, 500);
        verticalLayout = new QVBoxLayout(ClientStatsDialog);
        verticalLayout->setObjectName("verticalLayout");
        lblTotal = new QLabel(ClientStatsDialog);
        lblTotal->setObjectName("lblTotal");
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        lblTotal->setFont(font);

        verticalLayout->addWidget(lblTotal);

        lblGrowth = new QLabel(ClientStatsDialog);
        lblGrowth->setObjectName("lblGrowth");
        QFont font1;
        font1.setPointSize(12);
        lblGrowth->setFont(font1);

        verticalLayout->addWidget(lblGrowth);

        chartContainer = new QWidget(ClientStatsDialog);
        chartContainer->setObjectName("chartContainer");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(chartContainer->sizePolicy().hasHeightForWidth());
        chartContainer->setSizePolicy(sizePolicy);
        chartLayout = new QVBoxLayout(chartContainer);
        chartLayout->setObjectName("chartLayout");

        verticalLayout->addWidget(chartContainer);

        btnClose = new QPushButton(ClientStatsDialog);
        btnClose->setObjectName("btnClose");

        verticalLayout->addWidget(btnClose);


        retranslateUi(ClientStatsDialog);
        QObject::connect(btnClose, &QPushButton::clicked, ClientStatsDialog, qOverload<>(&QDialog::accept));

        QMetaObject::connectSlotsByName(ClientStatsDialog);
    } // setupUi

    void retranslateUi(QDialog *ClientStatsDialog)
    {
        ClientStatsDialog->setWindowTitle(QCoreApplication::translate("ClientStatsDialog", "Client Statistics", nullptr));
        lblTotal->setText(QCoreApplication::translate("ClientStatsDialog", "Total Clients: 0", nullptr));
        lblGrowth->setText(QCoreApplication::translate("ClientStatsDialog", "Growth vs last month: 0%", nullptr));
        btnClose->setText(QCoreApplication::translate("ClientStatsDialog", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ClientStatsDialog: public Ui_ClientStatsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIENTSTATSDIALOG_H
