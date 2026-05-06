#include "connection.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

connection::connection(QWidget *parent) : QWidget{parent} {}

bool connection::createconnect(QString &errorMsg) {
  bool test = false;

  // Use Oracle ODBC driver to connect to the actual DB
  QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");

  // use the full Net Service Descriptor format with SID=XE (common for 11g XE)
  // use the verified parameters from SQL Developer: Host=localhost, Port=1522,
  // SID=xe
  // Consolidating everything into the string sometimes fixes authentication
  // issues with QODBC
  db.setDatabaseName(
      "DRIVER={Oracle in "
      "OraDB21Home1};DBQ=localhost:1522/xe;UID=yousseff;PWD=1234;");

  // Clear these as they are now in the string above
  db.setUserName("");
  db.setPassword("");

  if (db.open()) {
    test = true;
    
    QSqlQuery query;
    // Clean up old tables as requested by user
    query.exec("DROP TABLE client_history");
    query.exec("DROP TABLE clients");

    // Create Global System History Table
    if (!query.exec("CREATE TABLE SYSTEM_HISTORY ("
               "HISTORY_ID NUMBER PRIMARY KEY, "
               "CLIENT_INFO VARCHAR2(150), "
               "ACTION VARCHAR2(50), "
               "IP_ADDRESS VARCHAR2(50), "
               "ACTION_TIME TIMESTAMP DEFAULT CURRENT_TIMESTAMP)")) {
        qDebug() << "History Table Check:" << query.lastError().text();
    }

    // Create Worker Table
    if (!query.exec("CREATE TABLE WORKER ("
               "WORKERID NUMBER PRIMARY KEY, "
               "NAME VARCHAR2(100), "
               "ROLE VARCHAR2(50))")) {
        qDebug() << "Worker Table Check:" << query.lastError().text();
    } else {
        // Populate initial workers if table was just created
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (1023, 'Ahmed Ben Ali', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (4587, 'Youssef Trabelsi', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (7312, 'Karim Jebali', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (8124, 'Amira Ben Salem', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (2649, 'Sami Gharbi', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (6935, 'Nourhane Kallel', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (2758, 'Sarra Chaari', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (5891, 'Walid Mansouri', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (3476, 'Hatem Ben Amor', 'Worker')");
        query.exec("INSERT INTO WORKER (WORKERID, NAME, ROLE) VALUES (9046, 'Imen Saidi', 'Worker')");
    }

  } else {
    // This will capture Oracle DB errors
    errorMsg = db.lastError().text();
  }

  return test;
}
