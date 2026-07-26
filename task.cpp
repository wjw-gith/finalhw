#include "task.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDate>

TaskDialog::TaskDialog(QWidget *parent) : QDialog(parent)
{
	setWindowTitle("Add Task");

    m_nameEdit = new QLineEdit;

    m_startEdit = new QDateTimeEdit(QDateTime::currentDateTime().addSecs(3600));
    m_startEdit->setDisplayFormat("yyyy-MM-dd HH:mm");

    m_priorityCombo = new QComboBox;
    m_priorityCombo->addItem("");
    m_priorityCombo->addItems({"High", "Medium", "Low"});
    m_priorityCombo->setCurrentIndex(0);

    m_categoryCombo = new QComboBox;
    m_categoryCombo->addItem("");
    m_categoryCombo->addItems({"Study", "Entertainment", "Life"});
    m_categoryCombo->setCurrentIndex(0);

    m_remindEdit = new QDateTimeEdit(QDateTime(QDate(2000, 1, 1), QTime(0, 0)));
    m_remindEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    m_remindEdit->setMinimumDateTime(QDateTime(QDate(2000, 1, 1), QTime(0, 0)));
    m_remindEdit->setSpecialValueText("No reminder");

	QFormLayout *form = new QFormLayout;
    form->addRow("Name:", m_nameEdit);
    form->addRow("Start Time:", m_startEdit);
    form->addRow("Priority:", m_priorityCombo);
    form->addRow("Category:", m_categoryCombo);
    form->addRow("Reminder:", m_remindEdit);

	QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
	connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
	connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

	QVBoxLayout *lay = new QVBoxLayout(this);
	lay->addLayout(form);
	lay->addWidget(buttons);
}

QString TaskDialog::taskName() const
{
    return m_nameEdit->text();
}

QString TaskDialog::startTime() const
{
    return m_startEdit->dateTime().toString("yyyy-MM-dd HH:mm:ss");
}

QString TaskDialog::priority() const
{
    return m_priorityCombo->currentText();
}

QString TaskDialog::category() const
{
    return m_categoryCombo->currentText();
}

QString TaskDialog::remindTime() const
{
    if (m_remindEdit->dateTime() != m_remindEdit->minimumDateTime())
	{
		return "";
	}
    return m_remindEdit->dateTime().toString("yyyy-MM-dd HH:mm");
}
