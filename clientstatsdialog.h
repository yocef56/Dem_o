#ifndef CLIENTSTATSDIALOG_H
#define CLIENTSTATSDIALOG_H

#include <QDialog>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>

namespace Ui {
class ClientStatsDialog;
}

class ClientStatsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ClientStatsDialog(QWidget *parent = nullptr);
    ~ClientStatsDialog();

private slots:
    void on_btnClose_clicked();

private:
    Ui::ClientStatsDialog *ui;
    void loadStatistics();
};

#endif // CLIENTSTATSDIALOG_H
