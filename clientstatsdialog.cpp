#include "clientstatsdialog.h"
#include "ui_clientstatsdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>

ClientStatsDialog::ClientStatsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ClientStatsDialog)
{
    ui->setupUi(this);
    loadStatistics();
}

ClientStatsDialog::~ClientStatsDialog()
{
    delete ui;
}

void ClientStatsDialog::on_btnClose_clicked()
{
    accept();
}

void ClientStatsDialog::loadStatistics()
{
    int totalClients = 0;

    QSqlQuery q;
    if (q.exec("SELECT COUNT(*) FROM CLIENT")) {
        if (q.next()) totalClients = q.value(0).toInt();
    }
    
    ui->lblTotal->setText(QString("Total Clients: %1").arg(totalClients));
    ui->lblGrowth->setText("Distribution by Role");

    QPieSeries *series = new QPieSeries();

    if (q.exec("SELECT ROLE, COUNT(*) FROM CLIENT GROUP BY ROLE")) {
        while (q.next()) {
            QString role = q.value(0).toString();
            if (role.isEmpty()) role = "Unassigned";
            int count = q.value(1).toInt();
            
            double percentage = 0.0;
            if (totalClients > 0) {
                percentage = (static_cast<double>(count) / totalClients) * 100.0;
            }
            
            QPieSlice *slice = series->append(QString("%1: %2%").arg(role).arg(QString::number(percentage, 'f', 1)), count);
            slice->setLabelVisible(true);
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Clients by Role");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    ui->chartLayout->addWidget(chartView);
}
