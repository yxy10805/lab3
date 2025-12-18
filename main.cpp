#include "mainwindow.h"
#include <QApplication>
#include "databasemanager.h"
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // 连接数据库
    if (!DatabaseManager::instance().connect()) {
        QMessageBox::critical(nullptr, "错误", "数据库连接失败，程序无法启动！");
        return -1;
    }

    MainWindow w;
    w.show();

    int ret = a.exec();

    // 关闭数据库
    DatabaseManager::instance().close();
    return ret;
}
