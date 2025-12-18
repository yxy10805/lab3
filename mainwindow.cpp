#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    // 设置窗口大小
    setFixedSize(1000, 600);
    setWindowTitle("医院诊疗系统 - 用户信息管理");

    // 初始化堆叠窗口
    m_stackedWidget = new QStackedWidget(this);
    m_loginWidget = new LoginWidget(this);
    m_stackedWidget->addWidget(m_loginWidget);

    // 设置中心部件
    setCentralWidget(m_stackedWidget);

    // 连接登录成功信号
    connect(m_loginWidget, &LoginWidget::loginSuccess, this, &MainWindow::onLoginSuccess);
}

void MainWindow::onLoginSuccess(const QString& username) {
    // 登录成功后切换到患者管理界面
    m_patientWidget = new PatientWidget(username, this);
    m_stackedWidget->addWidget(m_patientWidget);
    m_stackedWidget->setCurrentWidget(m_patientWidget);
}