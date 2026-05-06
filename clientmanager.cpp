#include "clientmanager.h"
#include "ui_clientmanager.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>
#include <QInputDialog>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QFile>
#include <QFileDialog>
#include <QPdfWriter>
#include <QTextDocument>
#include <QPrinter>
#include <QDateTime>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QRegularExpressionValidator>
#include <QNetworkInterface>
#include <QHostAddress>
#include "clientstatsdialog.h"
#include "globalhistorydialog.h"

ClientManager::ClientManager(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ClientManager),
    m_selectedClientId(-1)
{
    ui->setupUi(this);
    
    // Specific styling to ensure visibility and consistency
    this->setStyleSheet(
        "QWidget#ClientManager { background-color: #FFFFFF; } "
        "QLineEdit { border: 1px solid #AC9362; border-radius: 4px; padding: 8px; color: black; background-color: white; } "
        "QPushButton { background-color: #786E45; color: white; border-radius: 6px; padding: 10px 18px; font-weight: bold; } "
        "QPushButton:hover { background-color: #5D5434; } "
        "QPushButton#btnDelete { background-color: #922B21; } "
        "QPushButton#btnDelete:hover { background-color: #7B241C; } "
        "QTableView { background-color: white; color: black; gridline-color: #EEE; selection-background-color: #AC9362; } "
        "QHeaderView::section { background-color: #786E45; color: white; font-weight: bold; padding: 5px; } "
        "QLabel { color: #333; } "
        "QFrame#qrCard { background-color: #F9F9F9; border: 1px solid #DDD; border-radius: 12px; }"
    );

    m_networkManager = new QNetworkAccessManager(this);
    connect(m_networkManager, &QNetworkAccessManager::finished, this, &ClientManager::on_qrCodeDownloaded);

    setupDatabase();
}

ClientManager::~ClientManager()
{
    delete ui;
}

QString getLocalIP() {
    foreach (const QHostAddress &address, QNetworkInterface::allAddresses()) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && address != QHostAddress(QHostAddress::LocalHost))
             return address.toString();
    }
    return "Unknown";
}

void ClientManager::logSystemHistory(const QString &clientInfo, const QString &action)
{
    QString ip = getLocalIP();
    
    int nextId = 1;
    QSqlQuery idQuery("SELECT NVL(MAX(HISTORY_ID), 0) + 1 FROM SYSTEM_HISTORY");
    if (idQuery.next()) {
        nextId = idQuery.value(0).toInt();
    }

    QSqlQuery query;
    query.prepare("INSERT INTO SYSTEM_HISTORY (HISTORY_ID, CLIENT_INFO, ACTION, IP_ADDRESS) VALUES (?, ?, ?, ?)");
    query.addBindValue(nextId);
    query.addBindValue(clientInfo);
    query.addBindValue(action);
    query.addBindValue(ip);
    query.exec();
}

void ClientManager::setupDatabase()
{
    m_model = new QSqlTableModel(this);
    m_model->setTable("CLIENT");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->select();

    m_model->setHeaderData(0, Qt::Horizontal, "ID");
    m_model->setHeaderData(1, Qt::Horizontal, "First Name");
    m_model->setHeaderData(2, Qt::Horizontal, "Last Name");
    m_model->setHeaderData(3, Qt::Horizontal, "Phone Number");
    m_model->setHeaderData(4, Qt::Horizontal, "CIN");
    m_model->setHeaderData(5, Qt::Horizontal, "Role");
    m_model->setHeaderData(6, Qt::Horizontal, "Email");

    ui->tableView->setModel(m_model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->resizeColumnsToContents();
}

void ClientManager::on_btnAdd_clicked()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Add Client");
    dialog.setStyleSheet("QDialog { background-color: white; color: black; } QLabel { color: black; font-weight: bold; } QLineEdit { color: black; background: #EEE; border: 1px solid #CCC; padding: 5px; }");
    
    QFormLayout form(&dialog);
    
    QLineEdit *firstNameEdit = new QLineEdit(&dialog);
    QLineEdit *lastNameEdit = new QLineEdit(&dialog);
    QLineEdit *phoneEdit = new QLineEdit(&dialog);
    phoneEdit->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]+$"), &dialog));
    QLineEdit *cinEdit = new QLineEdit(&dialog);
    QLineEdit *roleEdit = new QLineEdit(&dialog);
    QLineEdit *emailEdit = new QLineEdit(&dialog);
    
    form.addRow("First Name:", firstNameEdit);
    form.addRow("Last Name:", lastNameEdit);
    form.addRow("Phone Number:", phoneEdit);
    form.addRow("CIN:", cinEdit);
    form.addRow("Role:", roleEdit);
    form.addRow("Email:", emailEdit);
    
    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);
    
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    
    if (dialog.exec() != QDialog::Accepted || firstNameEdit->text().isEmpty() || lastNameEdit->text().isEmpty()) return;

    QString firstName = firstNameEdit->text();
    QString lastName = lastNameEdit->text();
    QString phone = phoneEdit->text();
    QString cin = cinEdit->text();
    QString role = roleEdit->text();
    QString email = emailEdit->text();

    int nextId = 1;
    QSqlQuery idQuery("SELECT NVL(MAX(CLIENTID), 0) + 1 FROM CLIENT");
    if (idQuery.next()) {
        nextId = idQuery.value(0).toInt();
    }

    QSqlQuery query;
    query.prepare("INSERT INTO CLIENT (CLIENTID, FIRSTNAME, LASTNAME, PHONENUMBER, CIN, ROLE, EMAIL) VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(nextId);
    query.addBindValue(firstName);
    query.addBindValue(lastName);
    query.addBindValue(phone);
    query.addBindValue(cin);
    query.addBindValue(role);
    query.addBindValue(email);

    if (query.exec()) {
        m_model->select();
        logSystemHistory(QString("%1 %2").arg(firstName, lastName), "Added");
    } else {
        QMessageBox::warning(this, "Error", "Could not add client: " + query.lastError().text());
    }
}

void ClientManager::on_btnEdit_clicked()
{
    if (m_selectedClientId == -1) {
        QMessageBox::warning(this, "Select", "Please select a client first.");
        return;
    }

    QModelIndex index = ui->tableView->selectionModel()->currentIndex();
    QString currentFirstName = m_model->data(m_model->index(index.row(), 1)).toString();
    QString currentLastName = m_model->data(m_model->index(index.row(), 2)).toString();
    QString currentPhone = m_model->data(m_model->index(index.row(), 3)).toString();
    QString currentCin = m_model->data(m_model->index(index.row(), 4)).toString();
    QString currentRole = m_model->data(m_model->index(index.row(), 5)).toString();
    QString currentEmail = m_model->data(m_model->index(index.row(), 6)).toString();

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Client");
    dialog.setStyleSheet("QDialog { background-color: white; color: black; } QLabel { color: black; font-weight: bold; } QLineEdit { color: black; background: #EEE; border: 1px solid #CCC; padding: 5px; }");
    
    QFormLayout form(&dialog);
    
    QLineEdit *firstNameEdit = new QLineEdit(&dialog);
    firstNameEdit->setText(currentFirstName);
    QLineEdit *lastNameEdit = new QLineEdit(&dialog);
    lastNameEdit->setText(currentLastName);
    QLineEdit *phoneEdit = new QLineEdit(&dialog);
    phoneEdit->setText(currentPhone);
    phoneEdit->setValidator(new QRegularExpressionValidator(QRegularExpression("^[0-9]+$"), &dialog));
    QLineEdit *cinEdit = new QLineEdit(&dialog);
    cinEdit->setText(currentCin);
    QLineEdit *roleEdit = new QLineEdit(&dialog);
    roleEdit->setText(currentRole);
    QLineEdit *emailEdit = new QLineEdit(&dialog);
    emailEdit->setText(currentEmail);
    
    form.addRow("First Name:", firstNameEdit);
    form.addRow("Last Name:", lastNameEdit);
    form.addRow("Phone Number:", phoneEdit);
    form.addRow("CIN:", cinEdit);
    form.addRow("Role:", roleEdit);
    form.addRow("Email:", emailEdit);
    
    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);
    
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    
    if (dialog.exec() != QDialog::Accepted || firstNameEdit->text().isEmpty() || lastNameEdit->text().isEmpty()) return;

    QString newFirstName = firstNameEdit->text();
    QString newLastName = lastNameEdit->text();
    QString newPhone = phoneEdit->text();
    QString newCin = cinEdit->text();
    QString newRole = roleEdit->text();
    QString newEmail = emailEdit->text();

    QSqlQuery query;
    query.prepare("UPDATE CLIENT SET FIRSTNAME = ?, LASTNAME = ?, PHONENUMBER = ?, CIN = ?, ROLE = ?, EMAIL = ? WHERE CLIENTID = ?");
    query.addBindValue(newFirstName);
    query.addBindValue(newLastName);
    query.addBindValue(newPhone);
    query.addBindValue(newCin);
    query.addBindValue(newRole);
    query.addBindValue(newEmail);
    query.addBindValue(m_selectedClientId);
    
    if (query.exec()) {
        m_model->select();
        logSystemHistory(QString("%1 %2").arg(newFirstName, newLastName), "Modified");
    } else {
        QMessageBox::warning(this, "Error", "Could not update client: " + query.lastError().text());
    }
}

void ClientManager::on_btnDelete_clicked()
{
    if (m_selectedClientId == -1) {
        QMessageBox::warning(this, "Select", "Please select a client first.");
        return;
    }

    int reply = QMessageBox::question(this, "Delete", "Are you sure you want to delete this client?", QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        QModelIndex index = ui->tableView->selectionModel()->currentIndex();
        QString clientInfo = m_model->data(m_model->index(index.row(), 1)).toString() + " " +
                             m_model->data(m_model->index(index.row(), 2)).toString();

        QSqlQuery query;
        query.prepare("DELETE FROM CLIENT WHERE CLIENTID = ?");
        query.addBindValue(m_selectedClientId);
        
        if (query.exec()) {
            m_model->select();
            m_selectedClientId = -1;
            ui->qrLabel->setText("Select a client to see QR");
            logSystemHistory(clientInfo, "Deleted");
        }
    }
}

void ClientManager::on_searchLineEdit_textChanged(const QString &arg1)
{
    if (arg1.isEmpty()) {
        m_model->setFilter("");
    } else {
        QString filter = QString("UPPER(FIRSTNAME) LIKE UPPER('%%1%') OR UPPER(LASTNAME) LIKE UPPER('%%1%') OR PHONENUMBER LIKE '%%1%'").arg(arg1);
        m_model->setFilter(filter);
    }
    m_model->select();
}

void ClientManager::on_tableView_clicked(const QModelIndex &index)
{
    m_selectedClientId = m_model->data(m_model->index(index.row(), 0)).toInt();
    QString firstName = m_model->data(m_model->index(index.row(), 1)).toString();
    QString lastName = m_model->data(m_model->index(index.row(), 2)).toString();
    QString cin = m_model->data(m_model->index(index.row(), 4)).toString();
    
    QString qrData = QString("ID:%1\nName:%2 %3\nCIN:%4").arg(m_selectedClientId).arg(firstName, lastName, cin);
    generateQR(qrData);
}

void ClientManager::generateQR(const QString &data)
{
    ui->qrLabel->setText("Loading QR...");
    QString urlStr = "https://api.qrserver.com/v1/create-qr-code/?size=150x150&data=" + QUrl::toPercentEncoding(data);
    QNetworkRequest request((QUrl(urlStr)));
    m_networkManager->get(request);
}

void ClientManager::on_qrCodeDownloaded(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray jpegData = reply->readAll();
        m_currentQR.loadFromData(jpegData);
        ui->qrLabel->setPixmap(m_currentQR);
    } else {
        ui->qrLabel->setText("Failed to load QR");
    }
    reply->deleteLater();
}

void ClientManager::on_btnSaveQR_clicked()
{
    if (m_currentQR.isNull()) {
        QMessageBox::warning(this, "Empty", "No QR Code available to save.");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, "Save QR Code", "", "Images (*.png *.jpg)");
    if (!fileName.isEmpty()) {
        m_currentQR.save(fileName);
        QMessageBox::information(this, "Saved", "QR Code saved successfully!");
    }
}

void ClientManager::on_btnExportPDF_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Export PDF", "ClientsReport.pdf", "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;

    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setResolution(300);

    QTextDocument doc;
    QString html = "<h1 style='color: #2980B9; text-align: center;'>Clients Report</h1>";
    html += "<p>Generated on: " + QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss") + "</p>";
    html += "<table border='1' cellspacing='0' cellpadding='5' width='100%'>";
    html += "<tr style='background-color: #EEE;'><th>ID</th><th>First Name</th><th>Last Name</th><th>CIN</th><th>Phone</th><th>Role</th></tr>";

    for (int i = 0; i < m_model->rowCount(); ++i) {
        html += "<tr>";
        html += "<td>" + m_model->data(m_model->index(i, 0)).toString() + "</td>";
        html += "<td>" + m_model->data(m_model->index(i, 1)).toString() + "</td>";
        html += "<td>" + m_model->data(m_model->index(i, 2)).toString() + "</td>";
        html += "<td>" + m_model->data(m_model->index(i, 4)).toString() + "</td>";
        html += "<td>" + m_model->data(m_model->index(i, 3)).toString() + "</td>";
        html += "<td>" + m_model->data(m_model->index(i, 5)).toString() + "</td>";
        html += "</tr>";
    }
    html += "</table>";

    doc.setHtml(html);
    doc.print(&pdfWriter);
    
    QMessageBox::information(this, "Success", "PDF Exported Successfully!");
}

void ClientManager::on_btnStats_clicked()
{
    ClientStatsDialog dialog(this);
    dialog.exec();
}

void ClientManager::on_btnHistory_clicked()
{
    GlobalHistoryDialog dialog(this);
    dialog.exec();
}
