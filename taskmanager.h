#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <QString>
#include <QVector>
#include <QMutex>

struct Task
{
	QString id;
	QString name;
	QString startTime;
	QString priority;
	QString category;
	QString remindTime;
	bool reminded = false;
};

class TaskManager
{
public:
	TaskManager(const QString &username);
	bool addTask(const QString &name, const QString &start,const QString &priority, const QString &category,const QString &remind);
    bool deleteTask(const QString &id);
	QVector<Task> getTasks(const QString &day = "", const QString &month = "");
    QStringList checkReminders();

private:
	void load();
	void save();
	QString generateId();

	QString m_username;
    QString m_filename;
	QVector<Task> m_tasks;
    QMutex m_mutex;
};

#endif

