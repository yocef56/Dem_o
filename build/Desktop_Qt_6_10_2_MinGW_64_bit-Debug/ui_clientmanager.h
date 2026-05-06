/********************************************************************************
** Form generated from reading UI file 'clientmanager.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIENTMANAGER_H
#define UI_CLIENTMANAGER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ClientManager
{
public:
    QVBoxLayout *mainVerticalLayout;
    QHBoxLayout *headerLayout;
    QLineEdit *searchLineEdit;
    QSpacerItem *headerSpacer;
    QPushButton *btnAdd;
    QPushButton *btnEdit;
    QPushButton *btnDelete;
    QTableView *tableView;
    QHBoxLayout *bottomLayout;
    QFrame *qrCard;
    QHBoxLayout *horizontalLayout_2;
    QLabel *qrLabel;
    QVBoxLayout *qrInfoLayout;
    QLabel *label_3;
    QPushButton *btnSaveQR;
    QSpacerItem *bottomSpacer;
    QVBoxLayout *extraButtonsLayout;
    QPushButton *btnStats;
    QPushButton *btnHistory;
    QPushButton *btnExportPDF;

    void setupUi(QWidget *ClientManager)
    {
        if (ClientManager->objectName().isEmpty())
            ClientManager->setObjectName("ClientManager");
        ClientManager->resize(870, 531);
        ClientManager->setStyleSheet(QString::fromUtf8("QWidget#ClientManager { background-color: #FFFFFF; }\n"
"QLabel { color: #333; font-weight: bold; }\n"
"QLineEdit { padding: 8px; border: 1px solid #AC9362; border-radius: 4px; background: white; color: black; font-size: 14px; }\n"
"QPushButton { background-color: #786E45; color: white; border-radius: 6px; border: 1px solid #5D5434; padding: 10px 18px; font-weight: bold; font-size: 13px; }\n"
"QPushButton:hover { background-color: #5D5434; }\n"
"QPushButton#btnDelete { background-color: #922B21; border: 1px solid #7B241C; }\n"
"QPushButton#btnDelete:hover { background-color: #7B241C; }\n"
"QTableView { background-color: white; border: 1px solid #CCC; border-radius: 8px; gridline-color: #EEE; color: black; font-size: 14px; selection-background-color: #AC9362; }\n"
"QHeaderView::section { background-color: #786E45; color: white; font-weight: bold; padding: 5px; border: 1px solid #5D5434; }"));
        mainVerticalLayout = new QVBoxLayout(ClientManager);
        mainVerticalLayout->setSpacing(15);
        mainVerticalLayout->setObjectName("mainVerticalLayout");
        mainVerticalLayout->setContentsMargins(15, 15, 15, 15);
        headerLayout = new QHBoxLayout();
        headerLayout->setObjectName("headerLayout");
        searchLineEdit = new QLineEdit(ClientManager);
        searchLineEdit->setObjectName("searchLineEdit");
        searchLineEdit->setMinimumSize(QSize(200, 40));

        headerLayout->addWidget(searchLineEdit);

        headerSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout->addItem(headerSpacer);

        btnAdd = new QPushButton(ClientManager);
        btnAdd->setObjectName("btnAdd");

        headerLayout->addWidget(btnAdd);

        btnEdit = new QPushButton(ClientManager);
        btnEdit->setObjectName("btnEdit");

        headerLayout->addWidget(btnEdit);

        btnDelete = new QPushButton(ClientManager);
        btnDelete->setObjectName("btnDelete");

        headerLayout->addWidget(btnDelete);


        mainVerticalLayout->addLayout(headerLayout);

        tableView = new QTableView(ClientManager);
        tableView->setObjectName("tableView");
        tableView->setAlternatingRowColors(true);
        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);

        mainVerticalLayout->addWidget(tableView);

        bottomLayout = new QHBoxLayout();
        bottomLayout->setObjectName("bottomLayout");
        qrCard = new QFrame(ClientManager);
        qrCard->setObjectName("qrCard");
        qrCard->setMinimumSize(QSize(300, 120));
        qrCard->setStyleSheet(QString::fromUtf8("QFrame#qrCard { background-color: #F9F9F9; border: 1px solid #DDD; border-radius: 12px; }"));
        horizontalLayout_2 = new QHBoxLayout(qrCard);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        qrLabel = new QLabel(qrCard);
        qrLabel->setObjectName("qrLabel");
        qrLabel->setMinimumSize(QSize(100, 100));
        qrLabel->setMaximumSize(QSize(100, 100));
        qrLabel->setStyleSheet(QString::fromUtf8("border: 1px dashed #AC9362; border-radius: 4px; background: white;"));
        qrLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(qrLabel);

        qrInfoLayout = new QVBoxLayout();
        qrInfoLayout->setObjectName("qrInfoLayout");
        label_3 = new QLabel(qrCard);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #786E45;"));

        qrInfoLayout->addWidget(label_3);

        btnSaveQR = new QPushButton(qrCard);
        btnSaveQR->setObjectName("btnSaveQR");

        qrInfoLayout->addWidget(btnSaveQR);


        horizontalLayout_2->addLayout(qrInfoLayout);


        bottomLayout->addWidget(qrCard);

        bottomSpacer = new QSpacerItem(10, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        bottomLayout->addItem(bottomSpacer);

        extraButtonsLayout = new QVBoxLayout();
        extraButtonsLayout->setObjectName("extraButtonsLayout");
        btnStats = new QPushButton(ClientManager);
        btnStats->setObjectName("btnStats");

        extraButtonsLayout->addWidget(btnStats);

        btnHistory = new QPushButton(ClientManager);
        btnHistory->setObjectName("btnHistory");

        extraButtonsLayout->addWidget(btnHistory);

        btnExportPDF = new QPushButton(ClientManager);
        btnExportPDF->setObjectName("btnExportPDF");

        extraButtonsLayout->addWidget(btnExportPDF);


        bottomLayout->addLayout(extraButtonsLayout);


        mainVerticalLayout->addLayout(bottomLayout);


        retranslateUi(ClientManager);

        QMetaObject::connectSlotsByName(ClientManager);
    } // setupUi

    void retranslateUi(QWidget *ClientManager)
    {
        ClientManager->setWindowTitle(QCoreApplication::translate("ClientManager", "Client Management", nullptr));
        searchLineEdit->setPlaceholderText(QCoreApplication::translate("ClientManager", "Search workers...", nullptr));
        btnAdd->setText(QCoreApplication::translate("ClientManager", "Add Worker", nullptr));
        btnEdit->setText(QCoreApplication::translate("ClientManager", "Edit", nullptr));
        btnDelete->setText(QCoreApplication::translate("ClientManager", "Delete", nullptr));
        qrLabel->setText(QCoreApplication::translate("ClientManager", "Scan QR", nullptr));
        label_3->setText(QCoreApplication::translate("ClientManager", "Worker Identity QR", nullptr));
        btnSaveQR->setText(QCoreApplication::translate("ClientManager", "Save QR Code", nullptr));
        btnStats->setText(QCoreApplication::translate("ClientManager", "Statistics", nullptr));
        btnHistory->setText(QCoreApplication::translate("ClientManager", "Global History", nullptr));
        btnExportPDF->setText(QCoreApplication::translate("ClientManager", "Export PDF", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ClientManager: public Ui_ClientManager {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIENTMANAGER_H
