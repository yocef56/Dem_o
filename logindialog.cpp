#include "logindialog.h"
#include <QIntValidator>
#include <QFont>
#include <QCloseEvent>
#include <QSettings>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent) {
    m_pollTimer = new QTimer(this);
    connect(m_pollTimer, &QTimer::timeout, this, &LoginDialog::readSerialData);
    setWindowTitle("Secure Authentication Required");
    setStyleSheet("QDialog { background-color: #FFFFFF; }");
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint); 

    m_validIds = {1023, 4587, 7312, 8124, 2649, 6935, 2758, 5891, 3476, 9046};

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
    m_statusLabel->setStyleSheet("color: #333333; margin-bottom: 30px;");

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

    m_layout->addStretch();
    m_layout->addWidget(m_statusLabel, 0, Qt::AlignCenter);
    m_layout->addSpacing(20);
    m_layout->addWidget(m_idInput, 0, Qt::AlignCenter);
    m_layout->addSpacing(20);
    m_layout->addWidget(m_submitBtn, 0, Qt::AlignCenter);
    m_layout->addStretch();

    // ==========================================
    // RIGHT PANEL: Serial Arduino Monitor
    // ==========================================
    QVBoxLayout *serialLayout = new QVBoxLayout();
    serialLayout->setAlignment(Qt::AlignTop);
    
    QLabel *monitorLabel = new QLabel("Arduino Connectivity", this);
    monitorLabel->setFont(QFont("Segoe UI", 16, QFont::Bold));
    monitorLabel->setStyleSheet("color: #555555;");
    
    m_serialStatusLabel = new QLabel("Status: Disconnected", this);
    m_serialStatusLabel->setStyleSheet("color: #E74C3C; font-weight: bold;");

    QHBoxLayout *controlsLayout = new QHBoxLayout();
    m_portSelector = new QComboBox(this);
    m_portSelector->setStyleSheet("padding: 5px; border: 1px solid #CCC;");
    m_portSelector->setMinimumWidth(150);
    m_portSelector->setEditable(true);
    for (int i = 1; i <= 15; ++i) {
        m_portSelector->addItem(QString("COM%1").arg(i));
    }
    m_portSelector->setCurrentText("COM5"); // Your default Arduino port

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
    serialLayout->addWidget(m_serialLogs, 1); // flex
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
    if (result() != QDialog::Accepted) {
        reject();
    }
    QDialog::closeEvent(event);
}

// ----------------------------------------------------
// NATIVE AUTHENTICATION ENGINE
// ----------------------------------------------------
void LoginDialog::verifyId() {
    int id = m_idInput->text().toInt();
    m_idInput->hide();
    m_submitBtn->hide();

    if (m_validIds.contains(id)) {
        m_statusLabel->setText("Access Granted");
        m_statusLabel->setStyleSheet("color: #27AE60; font-size: 38px; font-weight: bold; margin-bottom: 20px;");
        
        // Broadcast backwards to Arduino
        if (m_hSerial != INVALID_HANDLE_VALUE) {
            DWORD bw;
            WriteFile(m_hSerial, "GRANTED\n", 8, &bw, NULL);
        }
        QTimer::singleShot(3000, this, &LoginDialog::grantAccess);
    } else {
        m_statusLabel->setText("Access Denied");
        m_statusLabel->setStyleSheet("color: #E74C3C; font-size: 38px; font-weight: bold; margin-bottom: 20px;");
        
        if (m_hSerial != INVALID_HANDLE_VALUE) {
            DWORD bw;
            WriteFile(m_hSerial, "DENIED\n", 7, &bw, NULL);
        }
        QTimer::singleShot(3000, this, &LoginDialog::resetToInput);
    }
}

void LoginDialog::resetToInput() {
    m_idInput->clear();
    m_idInput->show();
    m_submitBtn->show();
    
    m_statusLabel->setText("Please enter your Worker ID:");
    m_statusLabel->setStyleSheet("color: #333333; margin-bottom: 30px; font-size: 24px; font-weight: bold;");
}

void LoginDialog::grantAccess() {
    accept(); 
}

// ----------------------------------------------------
// SERIAL ARDUINO PROTOCOL PROTOCOL
// ----------------------------------------------------
void LoginDialog::connectToArduino() {
    if (m_hSerial != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hSerial);
        m_hSerial = INVALID_HANDLE_VALUE;
        m_pollTimer->stop();
        m_serialStatusLabel->setText("Status: Disconnected");
        m_serialStatusLabel->setStyleSheet("color: #E74C3C; font-weight: bold;");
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
        dcbSerialParams.fDtrControl = DTR_CONTROL_ENABLE; // CRITICAL FOR ARDUINO WAKEUP
        dcbSerialParams.fRtsControl = RTS_CONTROL_ENABLE;
        SetCommState(m_hSerial, &dcbSerialParams);
        
        EscapeCommFunction(m_hSerial, SETDTR); // Force the DTR pin high

        COMMTIMEOUTS timeouts = {0};
        timeouts.ReadIntervalTimeout = MAXDWORD;
        timeouts.ReadTotalTimeoutConstant = 0;
        timeouts.ReadTotalTimeoutMultiplier = 0;
        timeouts.WriteTotalTimeoutConstant = 50;
        timeouts.WriteTotalTimeoutMultiplier = 10;
        SetCommTimeouts(m_hSerial, &timeouts);

        m_pollTimer->start(100);
        
        m_serialStatusLabel->setText("Status: Connected to " + m_portSelector->currentText());
        m_serialStatusLabel->setStyleSheet("color: #27AE60; font-weight: bold;");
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
    
    // Aggressive parsing: Find any valid 4-digit ID in the raw stream
    bool hasID = false;
    QString idFound = "";
    QString knownIds[] = {"1023", "4587", "7312", "8124", "2649", "6935", "2758", "5891", "3476", "9046"};
    for (const QString& kId : knownIds) {
        if (rawStr.contains(kId)) {
            hasID = true;
            idFound = kId;
            break;
        }
    }

    // Process if Arduino sends newline, '#', reaches 20 chars, OR finds a valid ID
    if (rawStr.contains('\n') || rawStr.contains('\r') || rawStr.contains('#') || hasID || m_serialBuffer.length() > 20) {
        QString msg = rawStr.trimmed();
        if (!msg.isEmpty()) {
            m_serialLogs->append("<< ARDUINO: " + msg);
        }
        m_serialBuffer.clear();

        if (hasID) {
            m_idInput->setText(idFound);
            verifyId();
        } else if (msg.startsWith("ID:") && msg.contains("|")) {
            QString extracted = msg.split("|").first().replace("ID:", "").trimmed();
            m_idInput->setText(extracted);
            verifyId();
        }
    }
}

void LoginDialog::clearLogs() {
    m_serialLogs->clear();
}
