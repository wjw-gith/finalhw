#include "login.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

LoginDialog::LoginDialog(UserManager *userManager, QWidget *parent)
	: QDialog(parent), m_userManager(userManager)
{
	setWindowTitle("Login / Register");
	m_userEdit = new QLineEdit;
	m_passEdit = new QLineEdit;
	m_passEdit->setEchoMode(QLineEdit::Password);
	QPushButton *loginBtn = new QPushButton("Login");
	QPushButton *regBtn = new QPushButton("Register");

	QVBoxLayout *lay = new QVBoxLayout(this);
	lay->addWidget(new QLabel("Username:"));
    lay->addWidget(m_userEdit);
	lay->addWidget(new QLabel("Password:"));
	lay->addWidget(m_passEdit);
	QHBoxLayout *btnLay = new QHBoxLayout;
	btnLay->addWidget(loginBtn);
	btnLay->addWidget(regBtn);
	lay->addLayout(btnLay);

	connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::onLogin);
	connect(regBtn, &QPushButton::clicked, [this]()
		{
            if (m_userEdit->text().isEmpty() || m_passEdit->text().isEmpty())
            {
				QMessageBox::warning(this, "Error", "Username and password cannot be empty");
                return;
			}
            if (m_userManager->registerUser(m_userEdit->text(), m_passEdit->text()))
            {
                QMessageBox::information(this, "Success", "Registration succeeded, please login");
            }
		});
}

QString LoginDialog::username() const
{
	return m_username;
}

void LoginDialog::onLogin()
{
    if (m_userManager->authenticate(m_userEdit->text(), m_passEdit->text()))
	{
        m_username = m_userEdit->text();
		accept();
	}
	else
	{
		QMessageBox::warning(this, "Error", "Invalid username or password");
	}
}
