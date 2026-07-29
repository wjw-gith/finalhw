#include <QApplication>
#include <iostream>
#include <iomanip>
#include "usermanager.h"
#include "login.h"
#include "mainwindow.h"
#include "taskmanager.h"

using namespace std;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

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
