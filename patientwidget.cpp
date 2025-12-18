#include "patientwidget.h"
#include "databasemanager.h"
#include <QMessageBox>
#include <QUuid>
#include <QDateTime>

PatientWidget::PatientWidget(const QString& username, QWidget* parent) : QWidget(parent), ui(new Ui::PatientWidget), m_username(username) {
    ui->setupUi(this);

    // 初始化模型和代理
    m_patientModel = new PatientModel(this, DatabaseManager::instance().getDatabase());
    m_delegate = new CustomDelegate(this);

    // 绑定 UI 表格视图
    ui->tableView->setModel(m_patientModel);
    ui->tableView->setItemDelegate(m_delegate);
    ui->tableView->setColumnWidth(0, 80);
    ui->tableView->setColumnWidth(1, 150);
    ui->tableView->setColumnWidth(2, 80);
    ui->tableView->setColumnWidth(3, 60);
    ui->tableView->setColumnWidth(4, 120);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
}

PatientWidget::~PatientWidget() {
    delete ui;
}

// 查找按钮点击
void PatientWidget::on_searchBtn_clicked() {
    QString keyword = ui->searchEdit->text().trimmed();
    QString condition = keyword.isEmpty() ? "" : QString("NAME LIKE '%%1%' OR ID_CARD LIKE '%%1%'").arg(keyword);
    m_patientModel->setFilterCondition(condition);
}

// 添加按钮点击
void PatientWidget::on_addBtn_clicked() {
    showPatientDialog("添加患者信息");
}

// 删除按钮点击
void PatientWidget::on_deleteBtn_clicked() {
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "警告", "请选择要删除的患者！");
        return;
    }

    QString patientId = m_patientModel->data(m_patientModel->index(index.row(), 0)).toString();
    if (QMessageBox::question(this, "确认", "是否删除该患者信息？") == QMessageBox::Yes) {
        m_patientModel->removeRow(index.row());
        m_patientModel->submitAll();

        // 记录日志（同之前逻辑）
        QString logId = QUuid::createUuid().toString().remove("{").remove("}");
        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        QString sql = QString(R"(
            INSERT INTO History (ID, USER_ID, EVENT, TIMESTAMP)
            VALUES ('%1', (SELECT ID FROM User WHERE USERNAME='%2'), '删除患者 %3', '%4')
        )").arg(logId).arg(m_username).arg(patientId).arg(timestamp);
        DatabaseManager::instance().executeNonQuery(sql);
    }
}

// 修改按钮点击
void PatientWidget::on_modifyBtn_clicked() {
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "警告", "请选择要修改的患者！");
        return;
    }
    showPatientDialog("修改患者信息", index);
}

// 显示编辑对话框（使用 UI 文件）
void PatientWidget::showPatientDialog(const QString& title, const QModelIndex& index) {
    QDialog dialog(this);
    Ui::PatientDialog ui_dialog; // 对话框 UI 实例
    ui_dialog.setupUi(&dialog);
    dialog.setWindowTitle(title);

    // 编辑模式：加载数据
    if (index.isValid()) {
        ui_dialog.idCardEdit->setText(m_patientModel->data(m_patientModel->index(index.row(), 1)).toString());
        ui_dialog.nameEdit->setText(m_patientModel->data(m_patientModel->index(index.row(), 2)).toString());
        int sex = m_patientModel->data(m_patientModel->index(index.row(), 3), Qt::EditRole).toInt();
        ui_dialog.sexCombo->setCurrentIndex(ui_dialog.sexCombo->findData(sex));
        ui_dialog.dobEdit->setDate(QDate::fromString(m_patientModel->data(m_patientModel->index(index.row(), 4)).toString(), "yyyy/MM/dd"));
        ui_dialog.heightEdit->setText(m_patientModel->data(m_patientModel->index(index.row(), 5)).toString());
        ui_dialog.weightEdit->setText(m_patientModel->data(m_patientModel->index(index.row(), 6)).toString());
        ui_dialog.phoneEdit->setText(m_patientModel->data(m_patientModel->index(index.row(), 7)).toString());
        ui_dialog.idCardEdit->setEnabled(false);
    }

    // 保存按钮逻辑
    connect(ui_dialog.saveBtn, &QPushButton::clicked, [&]() {
        QString idCard = ui_dialog.idCardEdit->text().trimmed();
        QString name = ui_dialog.nameEdit->text().trimmed();
        int sex = ui_dialog.sexCombo->currentData().toInt();
        QString dob = ui_dialog.dobEdit->date().toString("yyyy/MM/dd");
        double height = ui_dialog.heightEdit->text().toDouble();
        double weight = ui_dialog.weightEdit->text().toDouble();
        QString phone = ui_dialog.phoneEdit->text().trimmed();
        int age = QDate::currentDate().year() - ui_dialog.dobEdit->date().year();
        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

        if (idCard.isEmpty() || name.isEmpty()) {
            QMessageBox::warning(&dialog, "警告", "身份证号和姓名不能为空！");
            return;
        }

        if (index.isValid()) {
            // 修改逻辑（同之前）
            int row = index.row();
            m_patientModel->setData(m_patientModel->index(row, 2), name);
            m_patientModel->setData(m_patientModel->index(row, 3), sex);
            m_patientModel->setData(m_patientModel->index(row, 4), dob);
            m_patientModel->setData(m_patientModel->index(row, 5), height);
            m_patientModel->setData(m_patientModel->index(row, 6), weight);
            m_patientModel->setData(m_patientModel->index(row, 7), phone);
            m_patientModel->setData(m_patientModel->index(row, 8), age);
            m_patientModel->submitAll();

            // 记录日志（同之前）
            QString logId = QUuid::createUuid().toString().remove("{").remove("}");
            QString patientId = m_patientModel->data(m_patientModel->index(row, 0)).toString();
            QString sql = QString(R"(
                INSERT INTO History (ID, USER_ID, EVENT, TIMESTAMP)
                VALUES ('%1', (SELECT ID FROM User WHERE USERNAME='%2'), '修改患者 %3', '%4')
            )").arg(logId).arg(m_username).arg(patientId).arg(timestamp);
            DatabaseManager::instance().executeNonQuery(sql);
        } else {
            // 添加逻辑（同之前）
            QString patientId = QUuid::createUuid().toString().remove("{").remove("}");
            QString sql = QString(R"(
                INSERT INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP)
                VALUES ('%1', '%2', '%3', %4, '%5', %6, %7, '%8', %9, '%10')
            )").arg(patientId).arg(idCard).arg(name).arg(sex).arg(dob).arg(height).arg(weight).arg(phone).arg(age).arg(timestamp);

            if (DatabaseManager::instance().executeNonQuery(sql)) {
                m_patientModel->select();

                // 记录日志（同之前）
                QString logId = QUuid::createUuid().toString().remove("{").remove("}");
                QString sqlLog = QString(R"(
                    INSERT INTO History (ID, USER_ID, EVENT, TIMESTAMP)
                    VALUES ('%1', (SELECT ID FROM User WHERE USERNAME='%2'), '添加患者 %3', '%4')
                )").arg(logId).arg(m_username).arg(patientId).arg(timestamp);
                DatabaseManager::instance().executeNonQuery(sqlLog);
            }
        }

        dialog.accept();
    });

    // 取消按钮逻辑
    connect(ui_dialog.cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    dialog.exec();
}
