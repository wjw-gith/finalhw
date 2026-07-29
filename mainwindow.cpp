#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "task.h"
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_username(username)
{
    ui->setupUi(this);
    setWindowTitle("Schedule - " + m_username);
    m_taskManager = new TaskManager(m_username);

    connect(ui->addBtn, &QPushButton::clicked, this, &MainWindow::onAddTask);
    connect(ui->delBtn, &QPushButton::clicked, this, &MainWindow::onDeleteTask);

    void (QDateEdit::*dateChangedSignal)(const QDate &) = &QDateEdit::dateChanged;
    connect(ui->dateEdit, dateChangedSignal, this, &MainWindow::onDateChanged);
    connect(ui->showAllBtn, &QPushButton::clicked, [this]()
    {
        m_showAll = true;
        refreshTable();
    });

    ui->dateEdit->setDate(QDate::currentDate());

    m_reminderThread = new QThread(this);
    m_reminderWorker = new ReminderWorker(m_taskManager);
    m_reminderWorker->moveToThread(m_reminderThread);

    connect(m_reminderThread, &QThread::started, m_reminderWorker, &ReminderWorker::doWork);

    connect(m_reminderWorker, &ReminderWorker::remindersReady,
        this, &MainWindow::onRemindersReady);

    connect(m_reminderThread, &QThread::finished, m_reminderWorker, &QObject::deleteLater);

    m_reminderThread->start();

    refreshTable();
}

MainWindow::~MainWindow()
{
    m_reminderWorker->stop();
    m_reminderThread->quit();
    m_reminderThread->wait();
    delete m_taskManager;
    delete ui;
}

void MainWindow::onDateChanged(const QDate &date)
{
    Q_UNUSED(date);
    m_showAll = false;
    refreshTable();
}


void MainWindow::refreshTable()
{
    QString day;
    if (!m_showAll)
    {
        day = ui->dateEdit->date().toString("yyyy-MM-dd");
    }
    QVector<Task> tasks = m_taskManager->getTasks(day);
    ui->taskTable->setRowCount(tasks.size());
    for (int i = 0; i < tasks.size(); ++i)
    {
        ui->taskTable->setItem(i, 0, new QTableWidgetItem(tasks[i].id));
        ui->taskTable->setItem(i, 1, new QTableWidgetItem(tasks[i].name));
        ui->taskTable->setItem(i, 2, new QTableWidgetItem(tasks[i].startTime));
        ui->taskTable->setItem(i, 3, new QTableWidgetItem(tasks[i].priority));
        ui->taskTable->setItem(i, 4, new QTableWidgetItem(tasks[i].category));
        ui->taskTable->setItem(i, 5, new QTableWidgetItem(tasks[i].remindTime));
    }
    ui->taskTable->resizeColumnsToContents();
}

void MainWindow::onAddTask()
{
    TaskDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted)
    {
        if (dlg.taskName().isEmpty())
        {
            QMessageBox::warning(this, "Error", "Task name cannot be empty");
            return;
        }
        if (!m_taskManager->addTask(dlg.taskName(), dlg.startTime(),
                                    dlg.priority(), dlg.category(), dlg.remindTime()))
        {
            QMessageBox::warning(this, "Error", "Failed to add (time conflict or duplicate task)");
        }
        refreshTable();
    }
}

void MainWindow::onDeleteTask()
{
    int row = ui->taskTable->currentRow();
    if (row < 0)
    {
        QMessageBox::information(this, "Info", "Please select a task first");
        return;
    }
    QString id = ui->taskTable->item(row, 0)->text();
    if (m_taskManager->deleteTask(id))
    {
        refreshTable();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Deletion failed");
    }
}

void MainWindow::onRemindersReady(const QStringList &alerts)
{
    for (const QString &msg : alerts)
    {
        QMessageBox::information(this, "Schedule Reminder", msg);
    }
}
