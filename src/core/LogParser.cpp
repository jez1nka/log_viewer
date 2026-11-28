
#include "LogParser.h"

#include <QRegularExpression>

std::optional<LogEntry> LogParser::parse(
    const QString& line
)
{
    static const QRegularExpression regex(
        R"(^(\d{4}-\d{2}-\d{2}[ T]\d{2}:\d{2}:\d{2}(?:\.\d{1,3})?)\s+\[?(TRACE|DEBUG|INFO|WARN|WARNING|ERROR|FATAL)\]?\s+(\S+)\s+(.*)$)",
        QRegularExpression::CaseInsensitiveOption
    );

    const auto match = regex.match(line);

    if (!match.hasMatch()) {
        return std::nullopt;
    }

    LogEntry entry;

    const QString timestamp = match.captured(1);

    QString isoTimestamp = timestamp;

    // ISO 8601 uses T as date/time separator.
    isoTimestamp.replace(' ', 'T');

    if (isoTimestamp.contains('.')) {
        entry.timestamp = QDateTime::fromString(
            isoTimestamp,
            Qt::ISODateWithMs
        );
    } else {
        entry.timestamp = QDateTime::fromString(
            isoTimestamp,
            Qt::ISODate
        );
    }

    if (!entry.timestamp.isValid()) {
        return std::nullopt;
    }

    entry.level = parseLevel(match.captured(2));
    entry.source = match.captured(3);
    entry.message = match.captured(4);
    entry.raw = line;

    return entry;
}

LogLevel LogParser::parseLevel(
    const QString& value
)
{
    const QString level = value.toUpper();

    if (level == "TRACE") return LogLevel::Trace;
    if (level == "DEBUG") return LogLevel::Debug;
    if (level == "INFO") return LogLevel::Info;
    if (level == "WARN" || level == "WARNING")
        return LogLevel::Warn;
    if (level == "ERROR") return LogLevel::Error;
    if (level == "FATAL") return LogLevel::Fatal;

    return LogLevel::Unknown;
}
