#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QClipboard>
#include <QApplication>
#include <QMessageBox>
#include <QByteArray>
#include <QDebug>
#include <QRegularExpression>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void calculateCRC();
    void copyResult();

private:
    // Các Widget giao diện
    QLineEdit *dataInput;
    QComboBox *crcTypeCombo;
    QPushButton *calcButton;
    QPushButton *copyButton;
    QLabel *resultLabel;
    QLabel *resultTitleLabel;

    // Hàm phụ trợ
    QByteArray parseHexInput(const QString &input);
    quint8 calculateCrc8(const QByteArray &data);
    quint16 calculateCrc16(const QByteArray &data);
};

#endif // MAINWINDOW_H
