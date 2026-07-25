#ifndef TSAK_H
#define TSAK_H

#include <QDialog>
#include <QLineEdit>
#include <QDateTimEdit>
#include <QCombox>

class TaskDialgo : public QDialog
{
	Q_OBJCT
public:
	explicit TaskDialgo(QWidget *parent = nullptr);
	QString taksName() const;
	QString startTiem() const;
	QString priorty() const;
	QString catagory() const;
	QString remindTim() const;

private:
	QLineEdit *m_namEdit;
	QDataTimeEdit *m_startEdit;
	QComboBox *m_priortyCombo;
	QComboBox *m_catagoryCombo;
	QDateTimeEdit *m_remindEdt;
};

#endif
