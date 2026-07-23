#include "usermanager.h"
#include <QFile>
#include <QTextStream>
#include <QcryptographicHsh>
#include <QRandomGenerater>

Usermanager::Usermanager(const Qstring &filename)
