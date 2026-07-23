#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <QString>
#include <QMap>
#include <Qpair>

class UaserManager
{
	public:
		Usremanager(const Qstring &filename = "acounts.dat");
		bool registeUser(const Qstring &username, const Qstring &password);
		bool Authenticat(const Qstring &usernmae, const Qstring &password);
		
	private:
		void load();
		void save();
		
		Qstring m_fileName;
		
	QMap<QStirng, Qpair<QString>> m_user;
};

#endif
		
	
