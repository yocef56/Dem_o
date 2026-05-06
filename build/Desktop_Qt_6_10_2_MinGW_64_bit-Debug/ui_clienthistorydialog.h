/********************************************************************************
** Form generated from reading UI file 'clienthistorydialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIENTHISTORYDIALOG_H
#define UI_CLIENTHISTORYDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ClientHistoryDialog
{
public:
    QVBoxLayout *verticalLayout;
    QTableView *tableView;
    QPushButton *btnClose;

    void setupUi(QDialog *ClientHistoryDialog)
    {
        if (ClientHistoryDialog->objectName().isEmpty())
            ClientHistoryDialog->setObjectName("ClientHistoryDialog");
        ClientHistoryDialog->resize(500, 400);
        verticalLayout = new QVBoxLayout(ClientHistoryDialog);
        verticalLayout->setObjectName("verticalLayout");
        tableView = new QTableView(ClientHistoryDialog);
        tableView->setObjectName("tableView");
        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout->addWidget(tableView);

        btnClose = new QPushButton(ClientHistoryDialog);
        btnClose->setObjectName("btnClose");

        verticalLayout->addWidget(btnClose);


        retranslateUi(ClientHistoryDialog);
        QObject::connect(btnClose, &QPushButton::clicked, ClientHistoryDialog, qOverload<>(&QDialog::accept));

        QMetaObject::connectSlotsByName(ClientHistoryDialog);
    } // setupUi

    void retranslateUi(QDialog *ClientHistoryDialog)
    {
        ClientHistoryDialog->setWindowTitle(QCoreApplication::translate("ClientHistoryDialog", "Client History", nullptr));
        btnClose->setText(QCoreApplication::translate("ClientHistoryDialog", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ClientHistoryDialog: public Ui_ClientHistoryDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIENTHISTORYDIALOG_H
