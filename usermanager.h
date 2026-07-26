#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <QString>
#include <QMap>
#include <QPair>

class UserManager
{
	public:
        UserManager(const QString &filename = "accounts.dat");
        bool registerUser(const QString &username, const QString &password);
        bool authenticate(const QString &username, const QString &password);

    private:
        void load();
        void save();

        QString m_filename;

        QMap<QString, QPair<QString, QString>> m_users;
};

#endif


