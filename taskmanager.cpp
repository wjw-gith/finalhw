#include "taskmanager.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QRandomGenerator>
#include <algorithm>

TaskManager::TaskManager(const QString &username) : m_username(username)
{
	m_filename = "tasks_" + m_username + ".dat";
	load();
}

bool TaskManager::addTask(const QString &name, const QString &start,const QString &priority, const QString &category,const QString &remind)
{
    QMutexLocker locker(&m_mutex);
	for (const auto &t : m_tasks)
	{
		if (t.startTime == start)
		{
			return false;
		}
	}
	for (const auto &t : m_tasks)
	{
        if (t.name == name && t.startTime == start)
		{
			return false;
		}
	}

	Task task;
	task.id = generateId();
	task.name = name;
	task.startTime = start;
	task.priority = priority;
	task.category = category;
	task.remindTime = remind;
	task.reminded = false;
    m_tasks.push_back(task);
	save();
	return true;
}

bool TaskManager::deleteTask(const QString &id)
{
	QMutexLocker locker(&m_mutex);
    auto it = std::find_if(m_tasks.begin(), m_tasks.end(),
				[&](const Task &t)
				{
					return t.id == id;
				});
	if (it != m_tasks.end())
	{
		m_tasks.erase(it);
		save();
		return true;
	}
	return false;
}

QVector<Task> TaskManager::getTasks(const QString &day, const QString &month)
{
	QMutexLocker locker(&m_mutex);
	QVector<Task> result;
	for (const auto &t : m_tasks)
	{
		if (!day.isEmpty() && !t.startTime.startsWith(day))
		{
			continue;
		}
		if (!month.isEmpty() && !t.startTime.startsWith(month))
		{
			continue;
		}
		result.push_back(t);
	}
	std::sort(result.begin(), result.end(), [](const Task &a, const Task &b)
			{
				return a.startTime < b.startTime;
 			});
	return result;
}

QStringList TaskManager::checkReminders()
{
	QMutexLocker locker(&m_mutex);
	QString now = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm");
    QStringList alerts;
	for (auto &t : m_tasks)
	{
		if (!t.reminded && !t.remindTime.isEmpty() && t.remindTime <= now)
		{
            alerts << QString("[%1] %2 will be  %3 start at (ID:%4)")
			.arg(t.category, t.name, t.startTime, t.id);
			t.reminded = true;
		}
	}
	return alerts;
}

void TaskManager::load()
{
	QFile file(m_filename);
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		return;
	}
    QTextStream in(&file);
	while (!in.atEnd())
	{
        QStringList parts = in.readLine().trimmed().split('\t');
        if (parts.size() >= 6)
		{
			Task t;
            t.id = parts[0];
            t.name = parts[1];
            t.startTime = parts[2];
            t.priority = parts[3];
            t.category = parts[4];
            t.remindTime = parts[5];
            t.reminded = false;
			m_tasks.push_back(t);
		}
	}
}

void TaskManager::save()
{
	QFile file(m_filename);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
	{
		return;
	}
	QTextStream out(&file);
	for (const auto &t : m_tasks)
	{
		out << t.id << "\t" << t.name << "\t" << t.startTime << "\t"<< t.priority << "\t" << t.category << "\t" << t.remindTime << "\n";
	}
}

QString TaskManager::generateId()
{
	return QString::number(QDateTime::currentMSecsSinceEpoch(), 16) + "_"+ QString::number(QRandomGenerator::global()->bounded(0x10000), 16)
                 .rightJustified(4, '0');
}

