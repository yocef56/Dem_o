#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QTextEdit>
#include <QSet>
#include <QTimer>
#include <windows.h>

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private slots:
    void verifyId();
    void resetToInput();
    void grantAccess();
    void connectToArduino();
    void readSerialData();
    void clearLogs();
    void on_otherMethodClicked();

private:
    QLabel *m_statusLabel;
    QLineEdit *m_idInput;
    QPushButton *m_submitBtn;
    QPushButton *m_otherMethodBtn;
    QVBoxLayout *m_layout;

    // Serial Monitor UI
    QComboBox *m_portSelector;
    QPushButton *m_connectSerialBtn;
    QPushButton *m_clearLogsBtn;
    QTextEdit *m_serialLogs;
    QLabel *m_serialStatusLabel;

    HANDLE m_hSerial = INVALID_HANDLE_VALUE;
    QTimer *m_pollTimer;
    QByteArray m_serialBuffer;
};

#endif // LOGINDIALOG_H
