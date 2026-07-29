QT       += core gui widgets
CONFIG   += c++17
TARGET   = schedule
TEMPLATE = app

SOURCES += \
	main.cpp \
	usermanager.cpp \
	taskmanager.cpp \
	login.cpp \
	task.cpp \
	mainwindow.cpp

HEADERS += \
	usermanager.h \
	taskmanager.h \
	login.h \
	task.h \
	mainwindow.h \
	reminderworker.h


FORMS += \
    mainwindow.ui

