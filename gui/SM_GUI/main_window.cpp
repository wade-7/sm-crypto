#include "main_window.h"
#include "ui_main_window.h"

#include <QFileDialog>
#include <QMessageBox>
#include <fstream>
#include <vector>
#include "sm3/sm3.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 浏览文件：弹出文件选择框，把路径填进 filePath
void MainWindow::on_btnBrowse_clicked()
{
    QString path = QFileDialog::getOpenFileName(
        this, "选择文件", "", "所有文件 (*)");
    if (!path.isEmpty())
        ui->filePath->setText(path);
}

// 计算哈希：优先文本，其次文件
void MainWindow::on_btnHash_clicked()
{
    const QString text = ui->inputText->text();
    const QString path = ui->filePath->text();

    if (text.isEmpty() && path.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入文本或选择文件");
        return;
    }

    if (!text.isEmpty()) {
        // 文本哈希：直接调用便捷函数 sm3_hex
        const std::string hex = sm3::sm3_hex(text.toStdString());
        ui->outputText->setPlainText(QString::fromStdString(hex));
        return;
    }

    // 文件哈希：二进制读取全部字节 → sm3_hash
    std::ifstream f(path.toStdString(), std::ios::binary);
    if (!f) {
        QMessageBox::warning(this, "错误", "无法打开文件");
        return;
    }
    const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                                     std::istreambuf_iterator<char>());

    uint8_t digest[32];
    sm3::sm3_hash(bytes.data(), bytes.size(), digest);

    // 字节 → 小写十六进制字符串
    static const char hexd[] = "0123456789abcdef";
    std::string out;
    for (int i = 0; i < 32; ++i) {
        out += hexd[digest[i] >> 4];
        out += hexd[digest[i] & 0x0F];
    }
    ui->outputText->setPlainText(QString::fromStdString(out));
}

// 清空所有输入输出
void MainWindow::on_btnClear_clicked()
{
    ui->inputText->clear();
    ui->filePath->clear();
    ui->outputText->clear();
}
