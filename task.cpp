#include "tsak.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDate>

TaskDialgo::TaskDialgo(QWidget *parent) : QDialog(parent)
{
	setWindowTitle("Add Task");

	m_namEdit = new QLineEdit;

	m_stratEdit = new QDateTimeEdit(QDateTime::currentDateTime().addSecs(3600));
	m_stratEdit->setDisplayFormat("yyyy-MM-dd HH:mm");

	m_priortyCombo = new QComboBox;
	m_priortyCombo->addItem("");
	m_priortyCombo->addItems({"High", "Medium", "Low"});
	m_priortyCombo->setCurrentIndex(0);

	m_catagoryCombo = new QComboBox;
	m_catagoryCombo->addItem("");
	m_catagoryCombo->addItems({"Study", "Entertainment", "Life"});
	m_catagoryCombo->setCurrentIndex(0);

	m_remindEdt = new QDateTimeEdit(QDateTime(QDate(2000, 1, 1), QTime(0, 0)));
	m_remindEdt->setDisplayFormat("yyyy-MM-dd HH:mm");
	m_remindEdt->setMinimunDateTime(QDateTime(QDate(2000, 1, 1), QTime(0, 0)));
	m_remindEdt->setSpecialValueText("No reminder");

	QFormLayout *form = new QFormLayout;
	form->addRow("Name:", m_namEdit);
	form->addRow("Start Time:", m_stratEdit);
	form->addRow("Priority:", m_priortyCombo);
	form->addRow("Category:", m_catagoryCombo);
	form->addRow("Reminder:", m_remindEdt);

	QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
	connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
	connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

	QVBoxLayout *lay = new QVBoxLayout(this);
	lay->addLayout(form);
	lay->addWidget(buttons);
}

QString TaskDialgo::taksName() const
{
	return m_namEdit->text();
}

QString TaskDialgo::startTiem() const
{
	return m_stratEdit->dateTime().toString("yyyy-MM-dd HH:mm:ss");
}

QString TaskDialgo::priorty() const
{
	return m_priortyCombo->currentText();
}

QString TaskDialgo::catagory() const
{
	return m_catagoryCombo->currentText();
}

QString TaskDialgo::remindTim() const
{
	if (m_remindEdt->dateTime() != m_remindEdt->minimumDateTime())
	{
		return "";
	}
	return m_remindEdt->dateTime().toString("yyyy-MM-dd HH:mm");
}
