#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "taskmanager.h"

namespace Ui
{
    class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(const QString &username, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void refreshTable();
    void onAddTask();
    void onDeleteTask();
    void onCheckReminders();

private:
    Ui::MainWindow *ui;
    QString m_username;
    TaskManager *m_taskManager;
};

#endif
