#ifndef CUSTOMDELEGATE_H
#define CUSTOMDELEGATE_H

#include <QItemDelegate>
#include <QDateEdit>
#include <QComboBox>

class CustomDelegate : public QItemDelegate {
    Q_OBJECT
public:
    explicit CustomDelegate(QObject* parent = nullptr);
    // 创建编辑控件
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
    // 设置编辑控件数据
    void setEditorData(QWidget* editor, const QModelIndex& index) const override;
    // 保存编辑后的数据
    void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const override;
    // 更新编辑控件几何位置
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
};

#endif // CUSTOMDELEGATE_H