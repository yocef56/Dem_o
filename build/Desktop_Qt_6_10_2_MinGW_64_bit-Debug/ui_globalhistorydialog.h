/********************************************************************************
** Form generated from reading UI file 'globalhistorydialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GLOBALHISTORYDIALOG_H
#define UI_GLOBALHISTORYDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_GlobalHistoryDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QComboBox *filterComboBox;
    QLabel *label_2;
    QLineEdit *searchLineEdit;
    QSpacerItem *horizontalSpacer;
    QTableView *historyTableView;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *btnClose;

    void setupUi(QDialog *GlobalHistoryDialog)
    {
        if (GlobalHistoryDialog->objectName().isEmpty())
            GlobalHistoryDialog->setObjectName("GlobalHistoryDialog");
        GlobalHistoryDialog->resize(700, 500);
        verticalLayout = new QVBoxLayout(GlobalHistoryDialog);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(GlobalHistoryDialog);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        filterComboBox = new QComboBox(GlobalHistoryDialog);
        filterComboBox->addItem(QString());
        filterComboBox->addItem(QString());
        filterComboBox->addItem(QString());
        filterComboBox->addItem(QString());
        filterComboBox->addItem(QString());
        filterComboBox->addItem(QString());
        filterComboBox->setObjectName("filterComboBox");

        horizontalLayout->addWidget(filterComboBox);

        label_2 = new QLabel(GlobalHistoryDialog);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        searchLineEdit = new QLineEdit(GlobalHistoryDialog);
        searchLineEdit->setObjectName("searchLineEdit");

        horizontalLayout->addWidget(searchLineEdit);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(horizontalLayout);

        historyTableView = new QTableView(GlobalHistoryDialog);
        historyTableView->setObjectName("historyTableView");

        verticalLayout->addWidget(historyTableView);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        btnClose = new QPushButton(GlobalHistoryDialog);
        btnClose->setObjectName("btnClose");

        horizontalLayout_2->addWidget(btnClose);


        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(GlobalHistoryDialog);

        QMetaObject::connectSlotsByName(GlobalHistoryDialog);
    } // setupUi

    void retranslateUi(QDialog *GlobalHistoryDialog)
    {
        GlobalHistoryDialog->setWindowTitle(QCoreApplication::translate("GlobalHistoryDialog", "System History Audit", nullptr));
        GlobalHistoryDialog->setStyleSheet(QCoreApplication::translate("GlobalHistoryDialog", "QDialog { background-color: #F8F9FA; } QLabel { color: #333; font-weight: bold; } QTableView { background-color: white; color: black; border: 1px solid #CCC; selection-background-color: #786E45; } QPushButton { background-color: #786E45; color: white; border-radius: 4px; border: 1px solid #555; padding: 8px 15px; } QPushButton:hover { background-color: #473920; } QComboBox { padding: 5px; background: white; color: black; border: 1px solid #CCC; }", nullptr));
        label->setText(QCoreApplication::translate("GlobalHistoryDialog", "Filter by Action:", nullptr));
        filterComboBox->setItemText(0, QCoreApplication::translate("GlobalHistoryDialog", "All", nullptr));
        filterComboBox->setItemText(1, QCoreApplication::translate("GlobalHistoryDialog", "Added", nullptr));
        filterComboBox->setItemText(2, QCoreApplication::translate("GlobalHistoryDialog", "Modified", nullptr));
        filterComboBox->setItemText(3, QCoreApplication::translate("GlobalHistoryDialog", "Deleted", nullptr));
        filterComboBox->setItemText(4, QCoreApplication::translate("GlobalHistoryDialog", "Worker Auth Success", nullptr));
        filterComboBox->setItemText(5, QCoreApplication::translate("GlobalHistoryDialog", "Worker Auth Failed", nullptr));

        label_2->setText(QCoreApplication::translate("GlobalHistoryDialog", "Search:", nullptr));
        searchLineEdit->setPlaceholderText(QCoreApplication::translate("GlobalHistoryDialog", "Search IP or Client Info...", nullptr));
        btnClose->setText(QCoreApplication::translate("GlobalHistoryDialog", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GlobalHistoryDialog: public Ui_GlobalHistoryDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GLOBALHISTORYDIALOG_H
