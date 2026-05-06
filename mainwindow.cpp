#include "mainwindow.h"
#include "addtaskdialog.h"
#include "connection.h"
#include "ui_mainwindow.h"
#include "clientmanager.h"
#include <QDate>
#include <QDebug>
#include <QPixmap>
#include <cmath>
#include <QInputDialog>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QTableView>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_clientManager(nullptr), taskModel(nullptr),
      tableView(nullptr) {
  ui->setupUi(this);

  m_clientManager = new ClientManager(ui->wholething);
  // Corrected geometry to fit the window exactly (Total 1089 - Sidebar 211 = 878)
  m_clientManager->setGeometry(211, 0, 878, 531);
  m_clientManager->hide();

  ui->pieChartLabel->setMaximumHeight(
      160); // Prevents it from pushing buttons off the screen

  // Resurrect the beautiful brown color without any padding or font constraints
  // that break Qt's text engine
  QString safeBtnStyle = "QPushButton { background-color: #786E45; color: "
                         "white; border-radius: 4px; border: 1px solid #555; } "
                         "QPushButton:hover { background-color: #473920; }";

  ui->pushButton_3->setText("Add");
  ui->pushButton_2->setText("Modify");
  ui->pushButton->setText("Delete");
  ui->pushButton_4->setText("Sort");
  ui->btnLogTime->setText("Worker");

  ui->pushButton_3->setStyleSheet(safeBtnStyle);
  ui->pushButton_2->setStyleSheet(safeBtnStyle);
  ui->pushButton->setStyleSheet(safeBtnStyle);
  ui->pushButton_4->setStyleSheet(safeBtnStyle);
  ui->btnLogTime->setStyleSheet(safeBtnStyle);
  ui->pushButton_5->setStyleSheet(safeBtnStyle);
  ui->pushButton_6->setStyleSheet(safeBtnStyle);

  ui->pushButton_3->setMinimumHeight(40);
  ui->pushButton_2->setMinimumHeight(40);
  ui->pushButton->setMinimumHeight(40);
  ui->pushButton_4->setMinimumHeight(40);
  ui->btnLogTime->setMinimumHeight(40);
  ui->pushButton_5->setMinimumHeight(40);
  ui->pushButton_6->setMinimumHeight(40);

  ui->pushButton_3->setMaximumHeight(45);
  ui->pushButton_2->setMaximumHeight(45);
  ui->pushButton->setMaximumHeight(45);
  ui->pushButton_4->setMaximumHeight(45);
  ui->btnLogTime->setMaximumHeight(45);
  ui->pushButton_5->setMaximumHeight(45);
  ui->pushButton_6->setMaximumHeight(45);

  // Instead of squeezing into the vertical layout, put it dynamically on the
  // right side
  tableView = new QTableView(ui->Header);
  tableView->setGeometry(440, 70, 480, 380);
  tableView->setStyleSheet(
      "QTableView { background-color: white; color: black; border-radius: 8px; "
      "border: 1px solid #CCC; gridline-color: #DDD; font-size: 14pt; } "
      "QHeaderView::section { background-color: #786E45; color: white; "
      "font-weight: bold; padding: 5px; border: 1px solid #CCC; }");
  ui->widget->show(); // Show the statistics widget
  ui->listWidget_2->setStyleSheet(""); // Removing the dark background to match the notifications widget

  displayTasks();
}

MainWindow::~MainWindow() { delete ui; }

QString MainWindow::addTask(const QString &taskName, const QString &description,
                            int assignedWorkerId, const QDate &startDate,
                            const QDate &endDate, const QString &status) {
  // 1. Input Validation: Check for empty string fields
  if (taskName.trimmed().isEmpty() || description.trimmed().isEmpty() ||
      status.trimmed().isEmpty()) {
    return "Task Name, Description, and Status cannot be empty.";
  }

  // Input Validation: Validate assigned worker ID (assuming IDs must be
  // positive integers)
  if (assignedWorkerId <= 0) {
    return "Assigned Worker ID must be valid (greater than 0).";
  }

  // Input Validation: Ensure the end date is not before the start date
  if (endDate < startDate) {
    return "End date cannot be earlier than start date.";
  }

  // 2. Database Insertion
  QSqlQuery query;
  // Oracle requires a value for TASKID if it's not an IDENTITY column.
  // We'll use a subquery to find the next available ID.
  query.prepare("INSERT INTO TASK (TASKID, TASKNAME, DESCRIPTION, "
                "ASSIGNEDWORKERID, STARDATE, ENDDATE, STATUS) "
                "VALUES ((SELECT NVL(MAX(TASKID), 0) + 1 FROM TASK), "
                ":task_name, :description, :assigned_worker_id, "
                "TO_DATE(:start_date, 'YYYY-MM-DD'), TO_DATE(:end_date, "
                "'YYYY-MM-DD'), :status)");

  query.bindValue(":task_name", taskName.trimmed());
  query.bindValue(":description", description.trimmed());
  query.bindValue(":assigned_worker_id", assignedWorkerId);
  query.bindValue(":start_date", startDate.toString(Qt::ISODate));
  query.bindValue(":end_date", endDate.toString(Qt::ISODate));
  query.bindValue(":status", status.trimmed());

  // 3. Execution and Error Handling
  if (!query.exec()) {
    return query.lastError().text();
  }

  qDebug() << "Success: Task added successfully.";
  displayTasks(); // Refresh table
  return "";      // Empty string means success
}

void MainWindow::on_pushButton_3_clicked() {
  AddTaskDialog dialog(this);
  if (dialog.exec() == QDialog::Accepted) {
    QString error = addTask(dialog.getTaskName(), dialog.getDescription(),
                            dialog.getWorkerId(), dialog.getStartDate(),
                            dialog.getEndDate(), dialog.getStatus());

    if (error.isEmpty()) {
      QMessageBox::information(this, "Success", "Task added successfully!");
    } else {
      QMessageBox::critical(this, "Error",
                            "Failed to add task.\n\nDatabase Error: " + error);
    }
  }
}

QString MainWindow::deleteTask(int taskId) {
  QSqlQuery query;
  query.prepare("DELETE FROM TASK WHERE TASKID = :id");
  query.bindValue(":id", taskId);

  if (query.exec()) {
    if (query.numRowsAffected() > 0) {
      displayTasks(); // Refresh table
      return "";
    } else {
      return "Task ID " + QString::number(taskId) + " not found.";
    }
  } else {
    return query.lastError().text();
  }
}

void MainWindow::on_pushButton_clicked() {
  bool ok;
  int taskId =
      QInputDialog::getInt(this, tr("Delete Task"),
                           tr("Enter the ID of the task you want to delete:"),
                           0, 0, 2147483647, 1, &ok);

  if (ok) {
    QString error = deleteTask(taskId);
    if (error.isEmpty()) {
      QMessageBox::information(this, "Success", "Task deleted successfully!");
    } else {
      QMessageBox::critical(this, "Error",
                            "Failed to delete task.\n\nError: " + error);
    }
  }
}

void MainWindow::displayTasks() {
  autoCompleteTasks(); // Update timestamps automatically before refreshing views

  if (!taskModel) {
    taskModel = new QSqlTableModel(this);
    tableView->setModel(taskModel);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
  }
  taskModel->setTable("TASK");
  taskModel->setSort(0, Qt::AscendingOrder);
  if (!taskModel->select()) {
    QMessageBox::critical(this, "Table Load Error",
                          "Failed to load TASK table.\nError: " +
                              taskModel->lastError().text());
  }
  refreshSmartWidget(); // Update stats
  checkUpcomingDeadlines();
  drawDatePieChart();
}

void MainWindow::drawDatePieChart() {
    QSqlQuery query("SELECT TASKNAME, STARDATE, ENDDATE FROM TASK");
    QVector<QPair<QString, int>> taskDurations;
    int totalDuration = 0;
    
    QVector<QColor> colors = { 
        QColor("#D68910"), QColor("#27AE60"), QColor("#2980B9"), 
        QColor("#8E44AD"), QColor("#E74C3C"), QColor("#16A085"),
        QColor("#F39C12"), QColor("#8E44AD"), QColor("#34495E") 
    };

    while (query.next()) {
        QString name = query.value(0).toString();
        // Qt handles dates natively but Oracle might return it as a DateTime string.
        QDate start = QDate::fromString(query.value(1).toString().left(10), Qt::ISODate);
        QDate end = QDate::fromString(query.value(2).toString().left(10), Qt::ISODate);
        
        int days = start.daysTo(end);
        if (days < 0) days = 0;
        if (days == 0) days = 1; // Give it at least 1 logical 'day' to be represented in the pie
        
        taskDurations.append(qMakePair(name, days));
        totalDuration += days;
    }

    int width = ui->pieChartLabel->width();
    int height = ui->pieChartLabel->height();
    if (width <= 100) width = 378; 
    if (height <= 50) height = 160;

    QPixmap pixmap(width, height);
    pixmap.fill(Qt::white);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    if (totalDuration == 0 || taskDurations.isEmpty()) {
        painter.setFont(QFont("Segoe UI", 12));
        painter.setPen(QColor("#444"));
        painter.drawText(pixmap.rect(), Qt::AlignCenter, "No Tasks Available to Graph");
    } else {
        int startAngle = 0;
        int padding = 15;
        int pieSize = height - (padding * 2);
        QRect pieRect(padding, padding, pieSize, pieSize);

        int legendX = pieRect.right() + 30;
        int legendY = padding + 5;
        painter.setFont(QFont("Segoe UI", 9));

        for (int i = 0; i < taskDurations.size(); ++i) {
            // Span angle is derived from fraction of 360 degrees * 16 (for drawPie)
            int spanAngle = std::round((static_cast<double>(taskDurations[i].second) * 360.0 * 16.0) / totalDuration);
            QColor color = colors[i % colors.size()];

            // Draw pie slice
            painter.setBrush(color);
            painter.setPen(Qt::white); 
            painter.drawPie(pieRect, startAngle, spanAngle);
            startAngle += spanAngle;

            // Draw legend if it fits vertically
            if (legendY + 15 <= height) {
                painter.setBrush(color);
                painter.setPen(Qt::NoPen);
                painter.drawRect(legendX, legendY - 10, 12, 12);
                
                painter.setPen(Qt::black);
                QString elidedName = painter.fontMetrics().elidedText(taskDurations[i].first, Qt::ElideRight, width - legendX - 25);
                painter.drawText(legendX + 20, legendY, elidedName);
                legendY += 22;
            }
        }
    }
    
    painter.end();
    ui->pieChartLabel->setPixmap(pixmap);
}

void MainWindow::refreshSmartWidget() {
  QSqlQuery query("SELECT STATUS, COUNT(*) FROM TASK GROUP BY STATUS");
  int total = 0;
  int completed = 0;

  while (query.next()) {
    QString status = query.value(0).toString().toUpper();
    int count = query.value(1).toInt();
    total += count;
    if (status == "COMPLETED" || status == "FINISHED" || status == "DONE") {
      completed += count;
    }
  }

  QString statsText =
      QString("<font color='#625838'><b>Workshop Stats</b></font><br><br>"
              "Total Tasks: %1<br>"
              "Completed: %2<br>"
              "Awareness: %3<br><br>"
              "<font color='#786E45'><i>Keep up the great work!</i></font>")
          .arg(total)
          .arg(completed)
          .arg(total > 0 ? QString::number((completed * 100) / total) + "% Done"
                         : "No Tasks");

  ui->pieLabel->setText(statsText);
}

QString MainWindow::modifyTask(int taskId, const QString &taskName,
                               const QString &description, int assignedWorkerId,
                               const QDate &startDate, const QDate &endDate,
                               const QString &status) {
  QSqlQuery query;
  query.prepare(
      "UPDATE TASK SET TASKNAME = :task_name, DESCRIPTION = :description, "
      "ASSIGNEDWORKERID = :assigned_worker_id, STARDATE = TO_DATE(:start_date, "
      "'YYYY-MM-DD'), "
      "ENDDATE = TO_DATE(:end_date, 'YYYY-MM-DD'), STATUS = :status WHERE "
      "TASKID = :id");

  query.bindValue(":task_name", taskName.trimmed());
  query.bindValue(":description", description.trimmed());
  query.bindValue(":assigned_worker_id", assignedWorkerId);
  query.bindValue(":start_date", startDate.toString(Qt::ISODate));
  query.bindValue(":end_date", endDate.toString(Qt::ISODate));
  query.bindValue(":status", status.trimmed());
  query.bindValue(":id", taskId);

  if (query.exec()) {
    displayTasks(); // Refresh the table
    return "";
  } else {
    return query.lastError().text();
  }
}

void MainWindow::on_pushButton_2_clicked() {
  bool ok;
  int taskId =
      QInputDialog::getInt(this, tr("Modify Task"),
                           tr("Enter the ID of the task you want to modify:"),
                           0, 0, 2147483647, 1, &ok);

  if (ok) {
    // Fetch current details
    QSqlQuery query;
    query.prepare("SELECT * FROM TASK WHERE TASKID = :id");
    query.bindValue(":id", taskId);

    if (query.exec() && query.next()) {
      AddTaskDialog dialog(this);
      // Populate fields using Oracle column names exactly
      dialog.setTaskName(query.value("TASKNAME").toString());
      dialog.setDescription(query.value("DESCRIPTION").toString());
      dialog.setWorkerId(query.value("ASSIGNEDWORKERID").toInt());
      dialog.setStartDate(QDate::fromString(
          query.value("STARDATE").toString().left(10), Qt::ISODate));
      dialog.setEndDate(QDate::fromString(
          query.value("ENDDATE").toString().left(10), Qt::ISODate));
      dialog.setStatus(query.value("STATUS").toString());

      if (dialog.exec() == QDialog::Accepted) {
        QString error =
            modifyTask(taskId, dialog.getTaskName(), dialog.getDescription(),
                       dialog.getWorkerId(), dialog.getStartDate(),
                       dialog.getEndDate(), dialog.getStatus());
        if (error.isEmpty()) {
          QMessageBox::information(this, "Success",
                                   "Task modified successfully!");
        } else {
          QMessageBox::critical(this, "Error",
                                "Failed to update task.\n\nError: " + error);
        }
      }
    } else {
      QMessageBox::warning(this, "Error", "Task ID not found.");
    }
  }
}
// This searches for the typed text specifically in the DESCRIPTION column
void MainWindow::on_searchLineEdit_textChanged(const QString &arg1) {
  if (!taskModel)
    return;
  // We search for the keyword in the DESCRIPTION column
  taskModel->setFilter(QString("DESCRIPTION LIKE '%%1%'").arg(arg1));
  taskModel->select();
}

void MainWindow::on_textBrowser_textChanged() {
  // Placeholder slot for UI signal
}

void MainWindow::sortByName(bool ascending) {
  if (!taskModel)
    return;
  // Index 4 is the 'STARDATE' column in your Oracle TASK table
  taskModel->setSort(1, ascending ? Qt::AscendingOrder : Qt::DescendingOrder);
  taskModel->select();
}

void MainWindow::on_pushButton_4_clicked() { sortByName(true); }

void MainWindow::on_btnExportPDF_clicked() { exportTasksToPDF(); }

// 2. The PDF Logic
void MainWindow::exportTasksToPDF() {
  QString fileName =
      QFileDialog::getSaveFileName(this, "Export PDF", QString(), "*.pdf");
  if (fileName.isEmpty())
    return;

  QPdfWriter pdf(fileName);
  pdf.setPageSize(QPageSize(QPageSize::A4));
  pdf.setCreator("Carpentry Smart System");

  QPainter painter(&pdf);
  painter.setPen(Qt::black);
  painter.setFont(QFont("Arial", 20));

  // Title
  painter.drawText(400, 500, "Carpentry Workshop - Task Report");

  painter.setFont(QFont("Arial", 12));
  int y = 1000; // Starting vertical position

  // Iterate through your database model (Read operation)
  for (int i = 0; i < taskModel->rowCount(); ++i) {
    QString taskName = taskModel->data(taskModel->index(i, 1))
                           .toString(); // Column 1: TASKNAME
    QString status =
        taskModel->data(taskModel->index(i, 6)).toString(); // Column 6: STATUS

    painter.drawText(100, y,
                     QString("Task: %1 | Status: %2").arg(taskName, status));
    y += 500; // Move down for the next line
  }

  painter.end();
  QMessageBox::information(this, "Export Success",
                           "Task report has been saved as PDF.");
}
void MainWindow::on_pushButton_5_clicked() { exportTasksToPDF(); }

void MainWindow::checkUpcomingDeadlines() {
  ui->listWidget->clear();
  ui->notificationsBrowser->hide(); // Hide the old browser

  QSqlQuery query;
  query.prepare("SELECT TASKID, TASKNAME, STATUS FROM TASK ORDER BY TASKID DESC");

  if (query.exec()) {
    while (query.next()) {
      int id = query.value(0).toInt();
      QString name = query.value(1).toString();
      QString rawStatus = query.value(2).toString();
      QString status = rawStatus.toLower().trimmed();

      QString alertText;
      QListWidgetItem *item = nullptr;

      if (status == "pending" || status == "en attente" || status == "todo") {
        alertText = "🟠 Pending : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(QColor("#D68910"))); // Orange
      } else if (status == "in progress" || status == "en cours" || status == "progress" || status == "in_progress") {
        alertText = "🟡 In Progress : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(QColor("#D4AC0D"))); // Yellow
      } else if (status == "completed" || status == "fini" || status == "done" || status == "terminé") {
        alertText = "🟢 Completed : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(QColor("#27AE60"))); // Green
      } else {
        alertText = "🔵 " + rawStatus + " : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(Qt::darkGray)); // Default color
      }

      if (item) {
        item->setData(Qt::UserRole, id);
        QFont font = item->font();
        font.setBold(true);
        item->setFont(font);
        ui->listWidget->addItem(item);
      }
    }

    if (ui->listWidget->count() == 0) {
      ui->listWidget->addItem("✅ Aucune notification.");
    }
  }
}

void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item) {
  if (!item)
    return;

  bool ok;
  int targetId = item->data(Qt::UserRole).toInt(&ok);
  if (!ok)
    return; // Ignore clicks on generic messages like "Aucune alerte"

  // Find the row in taskModel with this ID
  for (int row = 0; row < taskModel->rowCount(); ++row) {
    int id = taskModel->data(taskModel->index(row, 0))
                 .toInt(); // Assuming TASKID is column 0
    if (id == targetId) {
      tableView->selectRow(row);
      break;
    }
  }
}

void MainWindow::on_btnLogTime_clicked() {
  QMap<QString, int> workerMap = {
      {"Ahmed Ben Ali", 1023}, {"Youssef Trabelsi", 4587}, {"Karim Jebali", 7312},
      {"Amira Ben Salem", 8124}, {"Sami Gharbi", 2649}, {"Nourhane Kallel", 6935},
      {"Sarra Chaari", 2758}, {"Walid Mansouri", 5891}, {"Hatem Ben Amor", 3476},
      {"Imen Saidi", 9046}
  };
  
  QStringList items;
  for(auto it = workerMap.begin(); it != workerMap.end(); ++it) {
      items << it.key();
  }
  items.sort();
  
  bool ok;
  QString item = QInputDialog::getItem(this, tr("Select Worker"),
                                       tr("Worker:"), items, 0, false, &ok);
  if (!ok || item.isEmpty()) return;
  
  int workerId = workerMap.value(item);
  
  ui->listWidget_2->clear();

  QFont baseFont = ui->listWidget->font();
  baseFont.setBold(true);

  auto addTitle = [&](const QString& text, const QColor& color) {
    QListWidgetItem* listItem = new QListWidgetItem(text);
    listItem->setFont(baseFont);
    listItem->setForeground(QBrush(color));
    ui->listWidget_2->addItem(listItem);
  };

  addTitle("The worker : " + QString::number(workerId), Qt::darkGray);
  addTitle("Name : " + item, Qt::darkGray);
  
  QListWidgetItem* spacer = new QListWidgetItem("");
  spacer->setSizeHint(QSize(10, 8));
  ui->listWidget_2->addItem(spacer);

  addTitle("Tasks :", Qt::darkGray);
  
  QSqlQuery query;
  query.prepare("SELECT TASKNAME, STATUS FROM TASK WHERE ASSIGNEDWORKERID = :id");
  query.bindValue(":id", workerId);
  
  int count = 0;
  if (query.exec()) {
      while (query.next()) {
          QString tName = query.value(0).toString();
          QString status = query.value(1).toString().toLower();
          
          QColor color = Qt::darkGray;
          
          if (status == "in progress" || status == "en cours" || status == "progress" || status == "in_progress") {
              color = QColor("#D4AC0D");
          } else if (status == "completed" || status == "fini" || status == "done" || status == "terminé") {
              color = QColor("#27AE60");
          } else if (status == "pending" || status == "en attente" || status == "todo") {
              color = QColor("#D68910");
          }
          
          QListWidgetItem* taskItem = new QListWidgetItem("   " + tName);
          taskItem->setFont(baseFont);
          taskItem->setForeground(QBrush(color));
          ui->listWidget_2->addItem(taskItem);
          count++;
      }
  }
  
  if (count == 0) {
      QListWidgetItem* taskItem = new QListWidgetItem("   No tasks assigned.");
      taskItem->setFont(baseFont);
      taskItem->setForeground(QBrush(Qt::darkGray));
      ui->listWidget_2->addItem(taskItem);
  }
}

void MainWindow::on_pushButton_6_clicked() {
  bool ok;
  int taskId = QInputDialog::getInt(this, tr("Task History"),
                                     tr("Enter the ID of the task:"), 0, 0,
                                     2147483647, 1, &ok);
  if (!ok) return;

  QSqlQuery query;
  query.prepare("SELECT TASKNAME, STARDATE, ENDDATE, STATUS FROM TASK WHERE TASKID = :id");
  query.bindValue(":id", taskId);

  if (query.exec() && query.next()) {
    QString taskName = query.value(0).toString();
    QDate start = QDate::fromString(query.value(1).toString().left(10), Qt::ISODate);
    QDate end = QDate::fromString(query.value(2).toString().left(10), Qt::ISODate);
    QString status = query.value(3).toString().toLower().trimmed();

    ui->listWidget_2->clear();

    QFont baseFont = ui->listWidget->font();
    baseFont.setBold(true);

    QListWidgetItem* titleItem = new QListWidgetItem("Task : " + taskName);
    titleItem->setFont(baseFont);
    titleItem->setForeground(QBrush(Qt::darkGray));
    ui->listWidget_2->addItem(titleItem);

    auto addNode = [&](const QString& text, const QColor& color) {
      QListWidgetItem* item = new QListWidgetItem(text);
      item->setFont(baseFont);
      item->setForeground(QBrush(color));
      ui->listWidget_2->addItem(item);
    };

    addNode("Created : " + start.toString("dd/MM/yyyy"), Qt::darkGray);

    if (status == "in progress" || status == "en cours" || status == "progress" || status == "completed" || status == "fini" || status == "done" || status == "terminé") {
        QDate inProgress = start.addDays(1);
        if (inProgress > end && (status == "completed" || status == "fini" || status == "done" || status == "terminé")) {
            inProgress = start;
        }
        addNode("In Progress : " + inProgress.toString("dd/MM/yyyy"), QColor("#D4AC0D")); // Yellow
    }

    if (status == "completed" || status == "fini" || status == "done" || status == "terminé") {
        addNode("Completed : " + end.toString("dd/MM/yyyy"), QColor("#27AE60")); // Green
    }

  } else {
    QMessageBox::warning(this, "Error", "Task ID not found!");
  }
}

void MainWindow::autoCompleteTasks() {
  QSqlQuery query;
  query.prepare("UPDATE TASK SET STATUS = 'Completed' "
                "WHERE (LOWER(STATUS) = 'in progress' OR LOWER(STATUS) = 'progress' OR LOWER(STATUS) = 'en cours' OR LOWER(STATUS) = 'in_progress') "
                "AND ENDDATE < TO_DATE(:today, 'YYYY-MM-DD')");
  query.bindValue(":today", QDate::currentDate().toString(Qt::ISODate));
  if (!query.exec()) {
    qDebug() << "Auto-complete tasks error:" << query.lastError().text();
  }
}

void MainWindow::on_button3_clicked() {
    ui->Header->hide();
    m_clientManager->show();
}

void MainWindow::on_button4_clicked() {
    m_clientManager->hide();
    ui->Header->show();
}
