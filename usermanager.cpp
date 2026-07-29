#include "usermanager.h"
#include <QFile>
#include <QTextStream>
#include <QCryptographicHash>
#include <QRandomGenerator>

UserManager::UserManager(const QString &filename) : m_filename(filename)
{
    load();
}

bool UserManager::registerUser(const QString &username, const QString &password)
{
    if (m_users.contains(username))
    {
        return false;
    }
    QString salt;
    for (int i=0; i<16; ++i)
	{
        salt += QString::number(QRandomGenerator::global()->bounded(16), 16);
	}
	
    QString hash = QString(QCryptographicHash::hash((salt+password).toUtf8(), QCryptographicHash::Sha256).toHex());
	m_users[username] = qMakePair(salt, hash);
	save();
	return true;
}




bool UserManager::authenticate(const QString &username, const QString &password)
{
    auto it = m_users.find(username);
    if (it == m_users.end()) return false;
	
	const QString &salt = it->first;
	const QString &hash = it->second;
    QString inputHash = QString(QCryptographicHash::hash(
        (salt + password).toUtf8(), QCryptographicHash::Sha256).toHex());
	return inputHash==hash;
}




void UserManager::load()
{
	QFile file(m_filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
	while (!in.atEnd())
	{
		QStringList parts = in.readLine().trimmed().split('\t');
		if (parts.size() >= 3)
 		{
			m_users[parts[0]] = qMakePair(parts[1], parts[2]);
        }
    }
}



void UserManager::save()
{
	QFile file(m_filename);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
	QTextStream out(&file);
	for (auto it = m_users.cbegin(); it != m_users.cend(); ++it)
	{
		out << it.key() << "\t" << it->first << "\t" << it->second << "\n";
        	
	}
}
