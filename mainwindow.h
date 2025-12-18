#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "loginwidget.h"
#include "patientwidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);
private slots:
    void onLoginSuccess(const QString& username);
private:
    QStackedWidget* m_stackedWidget;
    LoginWidget* m_loginWidget;
    PatientWidget* m_patientWidget;
};

#endif // MAINWINDOW_H