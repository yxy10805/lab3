#include "loginwidget.h"
#include "databasemanager.h"
#include <QMessageBox>

LoginWidget::LoginWidget(QWidget* parent) : QWidget(parent), ui(new Ui::LoginWidget) {
    ui->setupUi(this); // 初始化 UI
    setFixedSize(400, 300); // 固定窗口大小

    ui->verticalLayout->setContentsMargins(50, 0, 50, 0);
}

LoginWidget::~LoginWidget() {
    delete ui; // 释放 UI 资源
}

// 自动关联 UI 中的 loginBtn 按钮的 clicked 信号
void LoginWidget::on_loginBtn_clicked() {
    QString username = ui->usernameEdit->text().trimmed();
    QString password = ui->passwordEdit->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "警告", "用户名或密码不能为空！");
        return;
    }

    QString sql = QString("SELECT * FROM User WHERE USERNAME='%1' AND PASSWORD='%2'").arg(username).arg(password);
    QSqlQuery query = DatabaseManager::instance().executeQuery(sql);

    if (query.next()) {
        emit loginSuccess(username);
    } else {
        QMessageBox::critical(this, "错误", "用户名或密码错误！");
    }
}
