#include "logindialog.h"
#include <QIntValidator>
#include <QFont>
#include <QCloseEvent>
#include <QSettings>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QNetworkInterface>
#include <QHostAddress>
#include <QRegularExpression>

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent) {
    m_pollTimer = new QTimer(this);
    connect(m_pollTimer, &QTimer::timeout, this, &LoginDialog::readSerialData);
    setWindowTitle("Secure Authentication Required");
    setObjectName("LoginDialog");
    setStyleSheet("QDialog#LoginDialog { border-image: url(:/bg.jpg) 0 0 0 0 stretch stretch; }");
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint); 

    // Main horizontal layout for splitting Lock screen and Serial Monitor
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(50, 50, 50, 50);
    
    // ==========================================
    // LEFT PANEL: Core Authentication
    // ==========================================
    m_layout = new QVBoxLayout();
    m_layout->setAlignment(Qt::AlignCenter);

    m_statusLabel = new QLabel("Please enter your Worker ID:", this);
    QFont titleFont("Segoe UI", 24, QFont::Bold);
    m_statusLabel->setFont(titleFont);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("color: #333333; background-color: rgba(255, 255, 255, 220); padding: 15px; border-radius: 10px; margin-bottom: 30px;");

    m_idInput = new QLineEdit(this);
    m_idInput->setValidator(new QIntValidator(1, 999999, this));
    m_idInput->setPlaceholderText("ID Number");
    m_idInput->setAlignment(Qt::AlignCenter);
    m_idInput->setStyleSheet("QLineEdit { font-size: 20px; padding: 15px; border: 2px solid #AC9362; border-radius: 8px; color: #333333; background-color: #F8F8F8;} "
                             "QLineEdit:focus { border: 2px solid #786E45; background-color: #FFFFFF;}");
    m_idInput->setFixedHeight(65);
    m_idInput->setFixedWidth(350);

    m_submitBtn = new QPushButton("Verify", this);
    m_submitBtn->setStyleSheet("QPushButton { background-color: #786E45; color: white; font-size: 22px; padding: 10px; border-radius: 8px; }"
                               "QPushButton:hover { background-color: #473920; }");
    m_submitBtn->setFixedHeight(65);
    m_submitBtn->setFixedWidth(350);

    m_otherMethodBtn = new QPushButton("Other Methods", this);
    m_otherMethodBtn->setStyleSheet("QPushButton { background-color: #f8f8f8; color: #786E45; font-size: 16px; padding: 10px; border: 1px solid #786E45; border-radius: 8px; }"
                                    "QPushButton:hover { background-color: #EEE; }");
    m_otherMethodBtn->setFixedWidth(350);

    // Hide manual input by default
    m_idInput->hide();
    m_submitBtn->hide();

    m_layout->addStretch();
    m_layout->addWidget(m_statusLabel, 0, Qt::AlignCenter);
    m_layout->addSpacing(20);
    m_layout->addWidget(m_idInput, 0, Qt::AlignCenter);
    m_layout->addSpacing(20);
    m_layout->addWidget(m_submitBtn, 0, Qt::AlignCenter);
    m_layout->addSpacing(40);
    m_layout->addWidget(m_otherMethodBtn, 0, Qt::AlignCenter);
    m_layout->addStretch();

    // ==========================================
    // RIGHT PANEL: Serial Arduino Monitor
    // ==========================================
    QVBoxLayout *serialLayout = new QVBoxLayout();
    serialLayout->setAlignment(Qt::AlignTop);
    
    QLabel *monitorLabel = new QLabel("Arduino Connectivity", this);
    monitorLabel->setFont(QFont("Segoe UI", 16, QFont::Bold));
    monitorLabel->setStyleSheet("color: #555555; background-color: rgba(255, 255, 255, 220); padding: 5px; border-radius: 5px;");
    
    m_serialStatusLabel = new QLabel("Status: Disconnected", this);
    m_serialStatusLabel->setStyleSheet("color: #E74C3C; font-weight: bold; background-color: rgba(255, 255, 255, 220); padding: 5px; border-radius: 5px;");

    QHBoxLayout *controlsLayout = new QHBoxLayout();
    m_portSelector = new QComboBox(this);
    m_portSelector->setStyleSheet("padding: 5px; border: 1px solid #CCC;");
    m_portSelector->setMinimumWidth(150);
    m_portSelector->setEditable(true);
    for (int i = 1; i <= 15; ++i) {
        m_portSelector->addItem(QString("COM%1").arg(i));
    }
    m_portSelector->setCurrentText("COM5"); 

    m_connectSerialBtn = new QPushButton("Connect", this);
    m_connectSerialBtn->setStyleSheet("QPushButton { background-color: #2980B9; color: white; padding: 5px; border-radius: 4px; }");
    
    controlsLayout->addWidget(m_portSelector);
    controlsLayout->addWidget(m_connectSerialBtn);
    controlsLayout->addStretch();

    m_serialLogs = new QTextEdit(this);
    m_serialLogs->setReadOnly(true);
    m_serialLogs->setStyleSheet("background-color: #222222; color: #00FF00; font-family: Consolas; font-size: 14px;");
    m_serialLogs->setFixedWidth(400);

    m_clearLogsBtn = new QPushButton("Clear Logs", this);
    m_clearLogsBtn->setStyleSheet("QPushButton { background-color: #7f8c8d; color: white; padding: 5px; border-radius: 4px; }");

    serialLayout->addWidget(monitorLabel);
    serialLayout->addWidget(m_serialStatusLabel);
    serialLayout->addLayout(controlsLayout);
    serialLayout->addWidget(m_serialLogs, 1); 
    serialLayout->addWidget(m_clearLogsBtn);

    // Assembly
    mainLayout->addLayout(m_layout, 1);
    mainLayout->addLayout(serialLayout);

    // ==========================================
    // LOGIC BINDINGS
    // ==========================================
    connect(m_submitBtn, &QPushButton::clicked, this, &LoginDialog::verifyId);
    connect(m_idInput, &QLineEdit::returnPressed, this, &LoginDialog::verifyId);
    connect(m_connectSerialBtn, &QPushButton::clicked, this, &LoginDialog::connectToArduino);
    connect(m_clearLogsBtn, &QPushButton::clicked, this, &LoginDialog::clearLogs);
    connect(m_otherMethodBtn, &QPushButton::clicked, this, &LoginDialog::on_otherMethodClicked);
}

void LoginDialog::showEvent(QShowEvent *event) {
    if (parentWidget()) {
        QSize pSize = parentWidget()->size();
        setFixedSize(pSize.width(), pSize.height());
    } else {
        setFixedSize(1100, 700);
    }
    QDialog::showEvent(event);
}

void LoginDialog::closeEvent(QCloseEvent *event) {
    m_pollTimer->stop();
    if (m_hSerial != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hSerial);
        m_hSerial = INVALID_HANDLE_VALUE;
    }
    QDialog::closeEvent(event);
}

void LoginDialog::verifyId() {
    QString idStr = m_idInput->text();
    int id = idStr.toInt();
    m_idInput->hide();
    m_submitBtn->hide();

    QSqlQuery query;
    query.prepare("SELECT NAME FROM WORKER WHERE WORKERID = ?");
    query.addBindValue(id);
    
    bool found = false;
    QString userName = "Unknown Worker";
    if (query.exec() && query.next()) {
        found = true;
        userName = query.value(0).toString();
    }

    // Logging
    QString ip = "Unknown";
    foreach (const QHostAddress &address, QNetworkInterface::allAddresses()) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && address != QHostAddress(QHostAddress::LocalHost)) {
             ip = address.toString();
             break;
        }
    }

    int nextHistId = 1;
    QSqlQuery histIdQuery("SELECT NVL(MAX(HISTORY_ID), 0) + 1 FROM SYSTEM_HISTORY");
    if (histIdQuery.next()) nextHistId = histIdQuery.value(0).toInt();

    QSqlQuery logQuery;
    logQuery.prepare("INSERT INTO SYSTEM_HISTORY (HISTORY_ID, CLIENT_INFO, ACTION, IP_ADDRESS) VALUES (?, ?, ?, ?)");
    logQuery.addBindValue(nextHistId);
    logQuery.addBindValue(QString("ID:%1 (%2)").arg(id).arg(userName));
    logQuery.addBindValue(found ? "Worker Auth Success" : "Worker Auth Failed");
    logQuery.addBindValue(ip);
    logQuery.exec();

    if (found) {
        m_statusLabel->setText("Access Granted\nWelcome " + userName);
        m_statusLabel->setStyleSheet("color: #27AE60; font-size: 28px; font-weight: bold; background-color: rgba(255, 255, 255, 220); padding: 15px; border-radius: 10px; margin-bottom: 20px;");
        
        if (m_hSerial != INVALID_HANDLE_VALUE) {
            DWORD bw;
            WriteFile(m_hSerial, "GRANTED\n", 8, &bw, NULL);
        }
        QTimer::singleShot(3000, this, &LoginDialog::grantAccess);
    } else {
        m_statusLabel->setText("Access Denied\nInvalid ID");
        m_statusLabel->setStyleSheet("color: #E74C3C; font-size: 28px; font-weight: bold; background-color: rgba(255, 255, 255, 220); padding: 15px; border-radius: 10px; margin-bottom: 20px;");
        
        if (m_hSerial != INVALID_HANDLE_VALUE) {
            DWORD bw;
            WriteFile(m_hSerial, "DENIED\n", 7, &bw, NULL);
        }
        QTimer::singleShot(3000, this, &LoginDialog::resetToInput);
    }
}

void LoginDialog::resetToInput() {
    m_idInput->clear();
    m_idInput->hide(); // Keep it hidden per request until "Other Methods" is clicked
    m_otherMethodBtn->show();
    
    m_statusLabel->setText("Please enter your Worker ID:");
    m_statusLabel->setStyleSheet("color: #333333; font-size: 24px; font-weight: bold; background-color: rgba(255, 255, 255, 220); padding: 15px; border-radius: 10px; margin-bottom: 30px;");
}

void LoginDialog::grantAccess() {
    accept(); 
}

void LoginDialog::connectToArduino() {
    if (m_hSerial != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hSerial);
        m_hSerial = INVALID_HANDLE_VALUE;
        m_pollTimer->stop();
        m_serialStatusLabel->setText("Status: Disconnected");
        m_serialStatusLabel->setStyleSheet("color: #E74C3C; font-weight: bold; background-color: rgba(255, 255, 255, 220); padding: 5px; border-radius: 5px;");
        m_connectSerialBtn->setText("Connect");
        return;
    }

    QString port = "\\\\.\\" + m_portSelector->currentText();
    m_hSerial = CreateFileA(port.toStdString().c_str(), GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (m_hSerial != INVALID_HANDLE_VALUE) {
        DCB dcbSerialParams = {0};
        dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
        GetCommState(m_hSerial, &dcbSerialParams);
        dcbSerialParams.BaudRate = CBR_9600;
        dcbSerialParams.ByteSize = 8;
        dcbSerialParams.StopBits = ONESTOPBIT;
        dcbSerialParams.Parity = NOPARITY;
        dcbSerialParams.fDtrControl = DTR_CONTROL_ENABLE;
        dcbSerialParams.fRtsControl = RTS_CONTROL_ENABLE;
        SetCommState(m_hSerial, &dcbSerialParams);
        EscapeCommFunction(m_hSerial, SETDTR);

        COMMTIMEOUTS timeouts = {0};
        timeouts.ReadIntervalTimeout = MAXDWORD;
        timeouts.ReadTotalTimeoutConstant = 0;
        SetCommTimeouts(m_hSerial, &timeouts);

        m_pollTimer->start(100);
        m_serialStatusLabel->setText("Status: Connected to " + m_portSelector->currentText());
        m_serialStatusLabel->setStyleSheet("color: #27AE60; font-weight: bold; background-color: rgba(255, 255, 255, 220); padding: 5px; border-radius: 5px;");
        m_connectSerialBtn->setText("Disconnect");
        m_serialLogs->append(">> SYSTEM: Bound to " + m_portSelector->currentText() + " via WinAPI.");
    } else {
        QMessageBox::critical(this, "USB Error", "Failed to open physical USB port.");
    }
}

void LoginDialog::readSerialData() {
    if (m_hSerial == INVALID_HANDLE_VALUE) return;
    
    char buffer[256];
    DWORD bytesRead;
    if (ReadFile(m_hSerial, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
        m_serialBuffer.append(buffer, bytesRead);
    }

    if (m_serialBuffer.isEmpty()) return;

    QString rawStr = QString::fromUtf8(m_serialBuffer);
    if (rawStr.contains('\n') || rawStr.contains('\r') || rawStr.contains('#') || m_serialBuffer.length() > 20) {
        QString msg = rawStr.trimmed();
        if (!msg.isEmpty()) {
            // Mask IDs for security
            QString masked = msg;
            static QRegularExpression re("\\d{4,}");
            masked.replace(re, "****");
            m_serialLogs->append("<< ARDUINO: " + masked);

            // Logic extraction
            QRegularExpressionMatch match = re.match(msg);
            if (match.hasMatch()) {
                m_idInput->setText(match.captured(0));
                verifyId();
            }
        }
        m_serialBuffer.clear();
    }
}

void LoginDialog::clearLogs() {
    m_serialLogs->clear();
}

void LoginDialog::on_otherMethodClicked() {
    m_idInput->show();
    m_submitBtn->show();
    m_otherMethodBtn->hide();
}
