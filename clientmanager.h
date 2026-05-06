#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <QWidget>
#include <QSqlTableModel>
#include <QNetworkAccessManager>
#include <QPixmap>

namespace Ui {
class ClientManager;
}

class ClientManager : public QWidget
{
    Q_OBJECT

public:
    explicit ClientManager(QWidget *parent = nullptr);
    ~ClientManager();

private slots:
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();
    void on_btnExportPDF_clicked();
    void on_btnStats_clicked();
    void on_btnHistory_clicked();
    void on_searchLineEdit_textChanged(const QString &arg1);
    void on_tableView_clicked(const QModelIndex &index);
    void on_btnSaveQR_clicked();
    void on_qrCodeDownloaded(class QNetworkReply *reply);

private:
    Ui::ClientManager *ui;
    QSqlTableModel *m_model;
    QNetworkAccessManager *m_networkManager;
    QPixmap m_currentQR;
    int m_selectedClientId;

    void setupDatabase();
    void generateQR(const QString &data);
    void logSystemHistory(const QString &clientInfo, const QString &action);
};

#endif // CLIENTMANAGER_H
