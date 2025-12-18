#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>
#include <QDialog>
#include "ui_patientwidget.h"
#include "ui_patientdialog.h"
#include "patientmodel.h"
#include "customdelegate.h"

namespace Ui {
class PatientWidget;
class PatientDialog;
}

class PatientWidget : public QWidget {
    Q_OBJECT
public:
    explicit PatientWidget(const QString& username, QWidget* parent = nullptr);
    ~PatientWidget();
private slots:
    void on_addBtn_clicked();
    void on_deleteBtn_clicked();
    void on_modifyBtn_clicked();
    void on_searchBtn_clicked();
private:
    void showPatientDialog(const QString& title, const QModelIndex& index = QModelIndex());
    QString m_username;
    Ui::PatientWidget *ui;
    PatientModel* m_patientModel;
    CustomDelegate* m_delegate;
};

#endif // PATIENTWIDGET_H