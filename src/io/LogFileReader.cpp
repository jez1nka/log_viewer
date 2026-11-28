
#include "LogFileReader.h"
#include "core/LogParser.h"

#include <QFile>
#include <QTextStream>

QVector<LogEntry> LogFileReader::read(
    const QString& filePath,
    qsizetype maxEntries
)
{
    QVector<LogEntry> entries;

    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly |
                   QIODevice::Text)) {
        return entries;
    }

    QTextStream stream(&file);

    while (!stream.atEnd() &&
           entries.size() < maxEntries) {

        const QString line = stream.readLine();

        auto entry = LogParser::parse(line);

        if (entry.has_value()) {
            entries.append(std::move(*entry));
        }
    }

    return entries;
}
