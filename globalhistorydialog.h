#ifndef GLOBALHISTORYDIALOG_H
#define GLOBALHISTORYDIALOG_H

#include <QDialog>
#include <QSqlTableModel>

namespace Ui {
class GlobalHistoryDialog;
}

class GlobalHistoryDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GlobalHistoryDialog(QWidget *parent = nullptr);
    ~GlobalHistoryDialog();

private slots:
    void on_filterComboBox_currentIndexChanged(const QString &arg1);
    void on_btnClose_clicked();
    void on_searchTextChanged(const QString &text);

private:
    Ui::GlobalHistoryDialog *ui;
    QSqlTableModel *m_model;
    void loadHistory(const QString &actionFilter = "All");
};

#endif // GLOBALHISTORYDIALOG_H
