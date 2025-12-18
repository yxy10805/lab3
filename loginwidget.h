#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include "ui_loginwidget.h" // 包含 UI 头文件

namespace Ui {
class LoginWidget; // UI 命名空间
}

class LoginWidget : public QWidget {
    Q_OBJECT
signals:
    void loginSuccess(const QString& username);
public:
    explicit LoginWidget(QWidget* parent = nullptr);
    ~LoginWidget(); // 需手动添加析构函数
private slots:
    void on_loginBtn_clicked(); // UI 按钮自动关联的槽函数（命名规则：on_控件名_信号名）
private:
    Ui::LoginWidget *ui; // UI 实例指针
};

#endif // LOGINWIDGET_H