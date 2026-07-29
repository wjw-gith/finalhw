#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QThread>
#include "taskmanager.h"
#include "reminderworker.h"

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
    void onRemindersReady(const QStringList &alerts);
    void onDateChanged(const QDate &date);

private:
    Ui::MainWindow *ui;
    QString m_username;
    TaskManager *m_taskManager;
    bool m_showAll = true;

    QThread *m_reminderThread;
    ReminderWorker *m_reminderWorker;
};

#endif
