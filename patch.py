import codecs

with codecs.open('mainwindow.cpp', 'r', 'utf-8') as f:
    lines = f.readlines()

# Instead of regex, we'll rewrite the lines manually
out_lines = []
skip = False

i = 0
while i < len(lines):
    line = lines[i]
    
    # 1. Sorting Default
    if '  taskModel->setTable("TASK");' in line:
        out_lines.append(line)
        if 'taskModel->setSort(0' not in lines[i+1]:
            out_lines.append('  taskModel->setSort(0, Qt::AscendingOrder);\n')
        i += 1
        continue
    
    # 2. Sorting by Name
    if 'void MainWindow::sortByDate(bool ascending) {' in line or 'void MainWindow::sortByName(bool ascending) {' in line:
        out_lines.append('void MainWindow::sortByName(bool ascending) {\n')
        out_lines.append('  if (!taskModel)\n')
        out_lines.append('    return;\n')
        out_lines.append('  // Index 1 is the \\'TASKNAME\\' column in your Oracle TASK table\n')
        out_lines.append('  taskModel->setSort(1, ascending ? Qt::AscendingOrder : Qt::DescendingOrder);\n')
        out_lines.append('  taskModel->select();\n')
        out_lines.append('}\n')
        # Skip until end of function
        while i < len(lines) and '}' not in lines[i]:
            i += 1
        i += 1
        # Now handle the clicked method
        while i < len(lines) and 'void MainWindow::on_pushButton_4_clicked()' not in lines[i]:
            out_lines.append(lines[i])
            i += 1
        if i < len(lines):
            out_lines.append('void MainWindow::on_pushButton_4_clicked() { sortByName(true); }\n')
            i += 1
        continue

    # 3. Notification Logic
    if 'void MainWindow::checkUpcomingDeadlines() {' in line:
        # Append the new function
        notif = '''void MainWindow::checkUpcomingDeadlines() {
  ui->listWidget->clear();
  ui->notificationsBrowser->hide(); // Hide the old browser

  QSqlQuery query;
  // Fetch id, name, and status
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
        alertText = "?? Pending : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(QColor("#D68910"))); // Orange
      } else if (status == "in progress" || status == "en cours" || status == "progress" || status == "in_progress") {
        alertText = "?? In Progress : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(QColor("#D4AC0D"))); // Yellow
      } else if (status == "completed" || status == "fini" || status == "done" || status == "terminé") {
        alertText = "?? Completed : " + name;
        item = new QListWidgetItem(alertText);
        item->setForeground(QBrush(QColor("#27AE60"))); // Green
      } else {
        alertText = "?? " + rawStatus + " : " + name;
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
      ui->listWidget->addItem("? Aucune notification.");
    }
  }
}
'''
        out_lines.append(notif)
        # Skip the old function
        open_braces = 1
        i += 1
        while i < len(lines) and open_braces > 0:
            open_braces += lines[i].count('{')
            open_braces -= lines[i].count('}')
            i += 1
        continue

    # 4. Timer Logic
    if 'void MainWindow::on_btnLogTime_clicked() {' in line:
        timer = '''void MainWindow::on_btnLogTime_clicked() {
  bool ok;
  int taskId = QInputDialog::getInt(this, tr("Timer"),
                                     tr("Enter task ID to start/stop timer:"), 0, 0,
                                     2147483647, 1, &ok);
  if (!ok) return;

  if (m_activeTimers.contains(taskId)) {
    // Timer was running, stop it
    QDateTime startTime = m_activeTimers.value(taskId);
    m_activeTimers.remove(taskId);

    qint64 seconds = startTime.secsTo(QDateTime::currentDateTime());
    int minutes = qMax(1, static_cast<int>(seconds / 60)); // Log at least 1 minute

    QSqlQuery query;
    query.prepare("UPDATE TASK SET TIMESPENT_MINUTES = NVL(TIMESPENT_MINUTES, 0) + :added_minutes WHERE TASKID = :id");
    query.bindValue(":added_minutes", minutes);
    query.bindValue(":id", taskId);

    if (query.exec()) {
      QMessageBox::information(this, "Timer Stopped", QString("Timer stopped for Task ID %1.\\nLogged %2 minutes.").arg(taskId).arg(minutes));
      displayTasks();
    } else {
      QString errorText = query.lastError().text();
      if (errorText.contains("invalid identifier") || errorText.contains("ORA-00904")) {
        QMessageBox::critical(this, "Database Error",
                              "The TIMESPENT_MINUTES column does not exist. Please run in Oracle:\\n\\nALTER TABLE TASK ADD TIMESPENT_MINUTES NUMBER DEFAULT 0;");
      } else {
        QMessageBox::critical(this, "Error", "Failed to log time.\\n\\nError: " + errorText);
      }
    }
  } else {
    // Start timer by verifying if task exists
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM TASK WHERE TASKID = :id");
    checkQuery.bindValue(":id", taskId);
    if (checkQuery.exec() && checkQuery.next()) {
      if (checkQuery.value(0).toInt() > 0) {
        m_activeTimers.insert(taskId, QDateTime::currentDateTime());
        QMessageBox::information(this, "Timer Started", QString("Timer started for Task ID %1.").arg(taskId));
      } else {
        QMessageBox::warning(this, "Error", QString("Task ID %1 does not exist.").arg(taskId));
      }
    }
  }
}
'''
        out_lines.append(timer)
        open_braces = 1
        i += 1
        while i < len(lines) and open_braces > 0:
            open_braces += lines[i].count('{')
            open_braces -= lines[i].count('}')
            i += 1
        continue

    out_lines.append(line)
    i += 1

with codecs.open('mainwindow.cpp', 'w', 'utf-8') as f:
    f.writelines(out_lines)

print('Done applying all changes safely.')
