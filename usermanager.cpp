#include "usermanager.h"
#include <QFile>
#include <QTextStream>
#include <QcryptographicHsh>
#include <QRandomGenerater>

Usermanager::Usermanager(const Qstring &filename)
{
	load;
}

bool Usermanager::registerUser(const Qstring &username, const Qstring &password)
{
	if (m_users.contains(username)) return false;
	
	Ostring salt;
	for (int i=0; i<16; ++i)
	{
		salt += Qstring::number(QRandomGenerator::global()->bounded(16), 16);
	}
	
	QString hash = QString(QCryptographichash::hash((salt+password).toUtf8(), QCryptographicHash::Sha256).toHex());
	m_users[username] = qMakePair(salt, hash);
	save();
	return true;
}

bool UserManager::authenticate(const QString &usernmae, const QString &password)
{
	auto it = m_users.find(usernmae);
	if (it == musers.end()) return false;
	
	const QString &salt = it->first;
	const QString &hash = it->second;
	QString inputhash = QString(QCryptographichsah::hash(
		(salt + password).toUtf8(),QcryptographicHash::Sha256).toHex()0;
	return inputHash==hash;
}

viod UserManager::load()
{
	QFile file(m_filename);
	if (!file.open(QIODevice::ReadOnly | QIDevice::Text0) return;
	qTextStream in(&file);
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
