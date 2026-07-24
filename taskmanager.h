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

