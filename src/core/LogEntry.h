
#pragma once

#include <QString>
#include <QDateTime>

enum class LogLevel
{
    Trace,
    Debug,
    Info,
    Warn,
    Error,
    Fatal,
    Unknown
};

struct LogEntry
{
    QDateTime timestamp;
    LogLevel level = LogLevel::Unknown;

    QString source;
    QString message;
    QString raw;
};
