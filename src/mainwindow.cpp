#include "mainwindow.h"
#include <QTimer>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // --- Thiết lập giao diện ---

    // 1. Tạo các widgets
    dataInput = new QLineEdit(this);
    dataInput->setPlaceholderText("Nhập mảng Hex (ví dụ: 02 EF 1A 45)");

    crcTypeCombo = new QComboBox(this);
    crcTypeCombo->addItem("CRC 8-bit (1 byte)", 1); // Mặc định
    crcTypeCombo->addItem("CRC 16-bit (2 bytes)", 2);

    calcButton = new QPushButton("Calc", this);
    copyButton = new QPushButton("Copy", this);

    resultTitleLabel = new QLabel("Kết quả CRC:", this);
    resultLabel = new QLabel("00", this); // Nhãn hiển thị kết quả
    resultLabel->setStyleSheet(
        "font-size: 18px; font-weight: bold; color: navy; padding: 5px; border: 1px solid gray;");
    resultLabel->setTextInteractionFlags(Qt::TextSelectableByMouse); // Cho phép bôi đen copy thủ công

    // 2. Sắp xếp Layout
    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(new QLabel("Dữ liệu Hex:", this));
    inputLayout->addWidget(dataInput);

    QHBoxLayout *controlLayout = new QHBoxLayout();
    controlLayout->addWidget(new QLabel("Dạng CRC:", this));
    controlLayout->addWidget(crcTypeCombo);
    controlLayout->addStretch(1);
    controlLayout->addWidget(calcButton);
    controlLayout->addWidget(copyButton);

    QHBoxLayout *resultLayout = new QHBoxLayout();
    resultLayout->addWidget(resultTitleLabel);
    resultLayout->addWidget(resultLabel);
    resultLayout->addStretch(1);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addLayout(inputLayout);
    mainLayout->addLayout(controlLayout);
    mainLayout->addLayout(resultLayout);
    mainLayout->addStretch(1);

    // 3. Thiết lập widget trung tâm
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
    setWindowTitle("CRC Calculator Qt");
    resize(500, 200);

    // --- Kết nối tín hiệu (Signals & Slots) ---
    connect(calcButton, &QPushButton::clicked, this, &MainWindow::calculateCRC);
    connect(copyButton, &QPushButton::clicked, this, &MainWindow::copyResult);
}

MainWindow::~MainWindow()
{
}

// Slot xử lý khi nhấn nút "Calc"
void MainWindow::calculateCRC()
{
    QByteArray data = parseHexInput(dataInput->text());
    if (data.isEmpty() && !dataInput->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Lỗi đầu vào", "Vui lòng nhập dữ liệu Hex hợp lệ.");
        return;
    }

    QString result;
    int crcType = crcTypeCombo->currentData().toInt();

    if (crcType == 1) {
        // Tính CRC-8 (Ví dụ dùng polynomial 0x31)
        quint8 crc = calculateCrc8(data);
        result = QString("%1").arg(crc, 2, 16, QChar('0')).toUpper();
    } else if (crcType == 2) {
        // Tính CRC-16 (Ví dụ dùng polynomial 0x1021, CRC-16-CCITT)
        quint16 crc = calculateCrc16(data);
        result = QString("%1").arg(crc, 4, 16, QChar('0')).toUpper();
    }

    resultLabel->setText(result);
}

// Slot xử lý khi nhấn nút "Copy"
void MainWindow::copyResult()
{
    QClipboard *clipboard = QApplication::clipboard();
    clipboard->setText(resultLabel->text());

    // Tạo một hộp thoại thông báo tùy chỉnh
    QMessageBox *msgBox = new QMessageBox(this);
    msgBox->setIcon(QMessageBox::Information);
    msgBox->setText("Đã sao chép kết quả vào clipboard.");
    msgBox->setWindowTitle("Thông báo");
    // Ẩn nút OK mặc định nếu bạn chỉ muốn nó tự tắt
    msgBox->setStandardButtons(QMessageBox::Ok);
    msgBox->setAttribute(Qt::WA_DeleteOnClose); // Đảm bảo đối tượng được dọn dẹp khi đóng
    msgBox->show();

    // Dùng QTimer để đóng hộp thoại sau 1000ms (1 giây)
    QTimer::singleShot(5000, msgBox, &QMessageBox::close);
    resultLabel->clear();
}

// Hàm chuyển đổi chuỗi Hex input thành QByteArray
QByteArray MainWindow::parseHexInput(const QString &input)
{
    QByteArray result;
    // Sử dụng Regular Expression để tìm tất cả các cặp ký tự Hex (0-9, a-f, A-F)
    static QRegularExpression re("\\b([0-9a-fA-F]{1,2})\\b");

    int offset = 0;
    QRegularExpressionMatch match;
    
    while ((match = re.match(input, offset)).hasMatch()) {
        bool ok;
        // Lấy byte đã bắt được
        int byteValue = match.captured(1).toInt(&ok, 16);
        if (ok) {
            result.append(static_cast<char>(byteValue));
        } else {
            qDebug() << "Lỗi phân tích byte:" << match.captured(1);
        }
        // Cập nhật vị trí bắt đầu tìm kiếm cho lần lặp tiếp theo
        offset = match.capturedEnd();
    }

    return result;
}

// --- Hàm tính CRC ---

// Hàm tính CRC-8 (Ví dụ sử dụng thuật toán Dallas/Maxim, Poly=0x31, Init=0x00, XorOut=0x00)
quint8 MainWindow::calculateCrc8(const QByteArray &data)
{
    quint8 crc = 0x00;
    quint8 polynomial = 0x31; // 00110001 (CRC-8/MAXIM)

    for (int i = 0; i < data.size(); ++i) {
        crc ^= (quint8) data[i];
        for (int j = 0; j < 8; ++j) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ polynomial;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

// Hàm tính CRC-16 (Ví dụ sử dụng thuật toán CRC-16-CCITT (Kermit), Poly=0x1021, Init=0x0000, XorOut=0x0000)
quint16 MainWindow::calculateCrc16(const QByteArray &data)
{
    quint16 crc = 0x0000;
    quint16 polynomial = 0x1021; // X^16 + X^12 + X^5 + 1

    for (int i = 0; i < data.size(); ++i) {
        crc ^= (quint16) ((quint8) data[i] << 8);
        for (int j = 0; j < 8; ++j) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ polynomial;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}
