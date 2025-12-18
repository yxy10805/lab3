#include "customdelegate.h"

CustomDelegate::CustomDelegate(QObject* parent) : QItemDelegate(parent) {}

QWidget* CustomDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const {
    // 性别列（索引2）使用下拉框
    if (index.column() == 2) {
        QComboBox* combo = new QComboBox(parent);
        combo->addItem("女", 0);
        combo->addItem("男", 1);
        return combo;
    }
    // 出生日期列（索引4）使用日期编辑框
    else if (index.column() == 4) {
        QDateEdit* dateEdit = new QDateEdit(parent);
        dateEdit->setCalendarPopup(true);
        dateEdit->setDisplayFormat("yyyy/MM/dd");
        return dateEdit;
    }
    // 其他列使用默认文本框
    return QItemDelegate::createEditor(parent, option, index);
}

void CustomDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const {
    QVariant value = index.model()->data(index, Qt::EditRole);
    if (index.column() == 2) {
        QComboBox* combo = qobject_cast<QComboBox*>(editor);
        combo->setCurrentIndex(combo->findData(value.toInt()));
    } else if (index.column() == 4) {
        QDateEdit* dateEdit = qobject_cast<QDateEdit*>(editor);
        dateEdit->setDate(QDate::fromString(value.toString(), "yyyy/MM/dd"));
    } else {
        QItemDelegate::setEditorData(editor, index);
    }
}

void CustomDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const {
    if (index.column() == 2) {
        QComboBox* combo = qobject_cast<QComboBox*>(editor);
        model->setData(index, combo->currentData(), Qt::EditRole);
    } else if (index.column() == 4) {
        QDateEdit* dateEdit = qobject_cast<QDateEdit*>(editor);
        model->setData(index, dateEdit->date().toString("yyyy/MM/dd"), Qt::EditRole);
    } else {
        QItemDelegate::setModelData(editor, model, index);
    }
}

void CustomDelegate::updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const {
    editor->setGeometry(option.rect);
}