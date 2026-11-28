
#pragma once

#include "core/LogEntry.h"

#include <QString>
#include <QVector>

class LogFileReader
{
public:
    static QVector<LogEntry> read(
        const QString& filePath,
        qsizetype maxEntries = 100000
    );
};
