#ifndef TASK_H
#define TASK_H

#include <QDialog>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QComboBox>

class TaskDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TaskDialog(QWidget *parent = nullptr);
    QString taskName() const;
    QString startTime() const;
    QString priority() const;
    QString category() const;
    QString remindTime() const;

private:
    QLineEdit *m_nameEdit;
    QDateTimeEdit *m_startEdit;
    QComboBox *m_priorityCombo;
    QComboBox *m_categoryCombo;
    QDateTimeEdit *m_remindEdit;
};

#endif
