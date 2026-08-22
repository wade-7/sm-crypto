#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnBrowse_clicked();   // 浏览文件
    void on_btnHash_clicked();     // 计算哈希
    void on_btnClear_clicked();    // 清空

private:
    Ui::MainWindow *ui;
};
#endif // MAIN_WINDOW_H
