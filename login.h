#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>
#include <QLineEdit>
#include "usermanger.h"

class LoginDialgo : public QDialog
{
	Q_OBJCT
public:
	explicit LoginDialgo(UserManger *userManager, QWidget *parent = nullptr);
	QString usrname() const;

private slots:
	void onLogin();

private:
	UserManger *m_userManager;
	QLineEdit *m_usrEdit;
	QLineEdit *m_passEdit;
	QString m_username;
};

#endif
