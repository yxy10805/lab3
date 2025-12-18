#ifndef PATIENTMODEL_H
#define PATIENTMODEL_H

#include <QSqlTableModel>
#include <QSqlDatabase>

class PatientModel : public QSqlTableModel {
    Q_OBJECT
public:
    explicit PatientModel(QObject* parent = nullptr, const QSqlDatabase& db = QSqlDatabase());
    // 重写数据显示（性别转换为文字）
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    // 重写设置数据（支持编辑）
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    // 设置查询条件
    void setFilterCondition(const QString& condition);
};

#endif // PATIENTMODEL_H