#ifndef REMINDERWORKER_H
#define REMINDERWORKER_H

#include <QObject>
#include <QThread>
#include "taskmanager.h"

class ReminderWorker : public QObject
{
	Q_OBJECT
public:
	explicit ReminderWorker(TaskManager *taskManager, QObject *parent = nullptr)
		: QObject(parent), m_taskManager(taskManager), m_running(true) {}

public slots:

	void doWork()
	{
		while (m_running) 
		{
			QStringList alerts = m_taskManager->checkReminders();
			if (!alerts.isEmpty())
				emit remindersReady(alerts);   
            QThread::sleep(10);
		}
	}

	void stop() { m_running = false; }

signals:
	void remindersReady(const QStringList &alerts);

private:
	TaskManager *m_taskManager;
	bool m_running;
};

#endif

