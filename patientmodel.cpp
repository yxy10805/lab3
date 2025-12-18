#include "patientmodel.h"

PatientModel::PatientModel(QObject* parent, const QSqlDatabase& db) : QSqlTableModel(parent, db) {
    setTable("Patient");
    setEditStrategy(QSqlTableModel::OnFieldChange); // 字段修改后立即保存
    select(); // 加载数据

    // 设置列名
    setHeaderData(0, Qt::Horizontal, "ID");
    setHeaderData(1, Qt::Horizontal, "身份证号");
    setHeaderData(2, Qt::Horizontal, "姓名");
    setHeaderData(3, Qt::Horizontal, "性别");
    setHeaderData(4, Qt::Horizontal, "出生日期");
    setHeaderData(5, Qt::Horizontal, "身高(cm)");
    setHeaderData(6, Qt::Horizontal, "体重(kg)");
    setHeaderData(7, Qt::Horizontal, "手机号");
    setHeaderData(8, Qt::Horizontal, "年龄");
    setHeaderData(9, Qt::Horizontal, "创建时间");
}

QVariant PatientModel::data(const QModelIndex& index, int role) const {
    if (role == Qt::DisplayRole && index.column() == 3) {
        // 性别列：0->女，1->男
        int sex = QSqlTableModel::data(index, role).toInt();
        return sex == 0 ? "女" : "男";
    }
    return QSqlTableModel::data(index, role);
}

bool PatientModel::setData(const QModelIndex& index, const QVariant& value, int role) {
    return QSqlTableModel::setData(index, value, role);
}

void PatientModel::setFilterCondition(const QString& condition) {
    setFilter(condition);
    select();
}