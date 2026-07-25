#include <QApplication>
#include <iostream>
#include <iomanip>
#include "usermanager.h"
#include "login.h"
#include "mainwindow.h"
#include "taskmanager.h"

using namespace std;

int runCommandLine(int argc, char *argv[])
{
    if (argc < 4)
    {
        cout << "Usage: " << argv[0] << " <username> <password> <command> [options...]\n";
        return 1;
    }
    QString user = argv[1], pass = argv[2], cmd = argv[3];
    UserManager um;
    if (!um.authenticate(user, pass))
    {
        if (!um.registerUser(user, pass))
        {
            cerr << "Authentication failed\n";
            return 1;
        }
        cout << "New user created\n";
    }

    TaskManager tm(user);
    if (cmd == "addtask")
    {
        QString name, start, prio, cat, remind;
        for (int i = 4; i < argc; ++i)
        {
            QString a = argv[i];
            if (a == "--start" && i + 1 < argc)
            {
                start = argv[++i];
            }
            else if (a == "--priority" && i + 1 < argc)
            {
                prio = argv[++i];
            }
            else if (a == "--category" && i + 1 < argc)
            {
                cat = argv[++i];
            }
            else if (a == "--remind" && i + 1 < argc)
            {
                remind = argv[++i];
            }
            else
            {
                name += (name.isEmpty() ? "" : " ") + a;
            }
        }
        if (name.isEmpty() || start.isEmpty())
        {
            cerr << "Insufficient arguments\n";
            return 1;
        }
        tm.addTask(name, start, prio, cat, remind);
    }
    else if (cmd == "showtask")
    {
        QString day, month;
        for (int i = 4; i < argc; ++i)
        {
            if (QString(argv[i]) == "--day" && i + 1 < argc)
            {
                day = argv[++i];
            }
            else if (QString(argv[i]) == "--month" && i + 1 < argc)
            {
                month = argv[++i];
            }
        }
        QVector<Task> tasks = tm.getTasks(day, month);
        cout << left << setw(12) << "ID" << setw(20) << "Name" << setw(18) << "Start Time"
             << setw(8) << "Priority" << setw(8) << "Category" << setw(18) << "Reminder\n";
        cout << string(84, '-') << "\n";
        for (const auto &t : tasks)
        {
            cout << left << setw(12) << t.id.toStdString()
                 << setw(20) << t.name.toStdString()
                 << setw(18) << t.startTime.toStdString()
                 << setw(8) << t.priority.toStdString()
                 << setw(8) << t.category.toStdString()
                 << setw(18) << t.remindTime.toStdString() << "\n";
        }
    }
    else if (cmd == "deltask")
    {
        QString id;
        for (int i = 4; i < argc; ++i)
        {
            if (QString(argv[i]) == "--id" && i + 1 < argc)
            {
                id = argv[++i];
            }
        }
        if (id.isEmpty())
        {
            cerr << "Usage: deltask --id <ID>\n";
            return 1;
        }
        tm.deleteTask(id);
    }
    else
    {
        cerr << "Unknown command\n";
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    if (argc >= 2 && QString(argv[1]) != "run")
    {
        return runCommandLine(argc, argv);
    }

    UserManager um;
    LoginDialog login(&um);
    if (login.exec() != QDialog::Accepted)
    {
        return 0;
    }

    MainWindow w(login.username());
    w.show();
    return app.exec();
}
