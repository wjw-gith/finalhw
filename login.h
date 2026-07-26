#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>
#include <QLineEdit>
#include "usermanager.h"

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(UserManager *userManager, QWidget *parent = nullptr);
    QString username() const;

private slots:
	void onLogin();

private:
    UserManager *m_userManager;
    QLineEdit *m_userEdit;
	QLineEdit *m_passEdit;
	QString m_username;
};

#endif
