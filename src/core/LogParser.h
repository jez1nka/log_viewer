
#pragma once

#include "LogEntry.h"

#include <QString>
#include <optional>

class LogParser
{
public:
    static std::optional<LogEntry> parse(
        const QString& line
    );

private:
    static LogLevel parseLevel(
        const QString& value
    );
};
