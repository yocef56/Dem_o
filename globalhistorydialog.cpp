#include "globalhistorydialog.h"
#include "ui_globalhistorydialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QHeaderView>
#include <QHostAddress>
#include <QRegularExpression>

GlobalHistoryDialog::GlobalHistoryDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GlobalHistoryDialog)
{
    ui->setupUi(this);
    
    m_model = new QSqlTableModel(this);
    m_model->setTable("SYSTEM_HISTORY");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    
    m_model->setHeaderData(0, Qt::Horizontal, "Log ID");
    m_model->setHeaderData(1, Qt::Horizontal, "Client Info");
    m_model->setHeaderData(2, Qt::Horizontal, "Action");
    m_model->setHeaderData(3, Qt::Horizontal, "IP Address");
    m_model->setHeaderData(4, Qt::Horizontal, "Timestamp");

    ui->historyTableView->setModel(m_model);
    ui->historyTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->historyTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->historyTableView->horizontalHeader()->setStretchLastSection(true);
    ui->historyTableView->resizeColumnsToContents();

    loadHistory("All");

    // Add search bar functionality
    connect(ui->searchLineEdit, &QLineEdit::textChanged, this, &GlobalHistoryDialog::on_searchTextChanged);
}

void GlobalHistoryDialog::on_searchTextChanged(const QString &text)
{
    if (text.isEmpty()) {
        loadHistory(ui->filterComboBox->currentText());
    } else {
        QString filter = QString("(CLIENT_INFO LIKE '%%1%' OR IP_ADDRESS LIKE '%%1%')").arg(text);
        QString actionFilter = ui->filterComboBox->currentText();
        if (actionFilter != "All") {
            filter += QString(" AND ACTION = '%1'").arg(actionFilter);
        }
        m_model->setFilter(filter);
        m_model->select();
    }
}

GlobalHistoryDialog::~GlobalHistoryDialog()
{
    delete ui;
}

void GlobalHistoryDialog::loadHistory(const QString &actionFilter)
{
    if (actionFilter == "All") {
        m_model->setFilter("");
    } else {
        m_model->setFilter(QString("ACTION = '%1'").arg(actionFilter));
    }
    
    // Sort by Timestamp DESC (Column 4)
    m_model->setSort(4, Qt::DescendingOrder);
    if (!m_model->select()) {
        qDebug() << "History Load Error:" << m_model->lastError().text();
    }
}

void GlobalHistoryDialog::on_filterComboBox_currentIndexChanged(const QString &arg1)
{
    loadHistory(arg1);
}

void GlobalHistoryDialog::on_btnClose_clicked()
{
    this->close();
}
