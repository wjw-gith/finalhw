#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "task.h"
#include <QTimer>
#include <QMessageBox>

MainWindow::MainWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_username(username)
{
    ui->setupUi(this);
    setWindowTitle("Schedule - " + m_username);
    m_taskManager = new TaskManager(m_username);

    connect(ui->filterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::refreshTable);
    connect(ui->dateEdit, &QDateEdit::dateChanged, this, &MainWindow::refreshTable);
    connect(ui->addBtn, &QPushButton::clicked, this, &MainWindow::onAddTask);
    connect(ui->delBtn, &QPushButton::clicked, this, &MainWindow::onDeleteTask);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::onCheckReminders);
    timer->start(30000);

    refreshTable();
}

MainWindow::~MainWindow()
{
    delete m_taskManager;
    delete ui;
}

void MainWindow::refreshTable()
{
    QString day, month;
    int idx = ui->filterCombo->currentIndex();
    if (idx == 1)
    {
        day = ui->dateEdit->date().toString("yyyy-MM-dd");
    }
    else if (idx == 2)
    {
        month = ui->dateEdit->date().toString("yyyy-MM");
    }

    QVector<Task> tasks = m_taskManager->getTasks(day, month);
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

void MainWindow::onCheckReminders()
{
    QStringList alerts = m_taskManager->checkReminders();
    for (const QString &msg : alerts)
    {
        QMessageBox::information(this, "Schedule Reminder", msg);
    }
}
