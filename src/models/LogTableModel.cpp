
#include "LogTableModel.h"

#include <QColor>

LogTableModel::LogTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int LogTableModel::rowCount(
    const QModelIndex& parent
) const
{
    if (parent.isValid()) {
        return 0;
    }

    return entries_.size();
}

int LogTableModel::columnCount(
    const QModelIndex& parent
) const
{
    if (parent.isValid()) {
        return 0;
    }

    return 4;
}

QVariant LogTableModel::data(
    const QModelIndex& index,
    int role
) const
{
    if (!index.isValid() ||
        index.row() >= entries_.size()) {
        return {};
    }

    const auto& entry = entries_[index.row()];

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case 0:
                return entry.timestamp.toString(
                    "HH:mm:ss.zzz"
                );

            case 1:
                switch (entry.level) {
                    case LogLevel::Trace: return "TRACE";
                    case LogLevel::Debug: return "DEBUG";
                    case LogLevel::Info:  return "INFO";
                    case LogLevel::Warn:  return "WARN";
                    case LogLevel::Error: return "ERROR";
                    case LogLevel::Fatal: return "FATAL";
                    default: return "UNKNOWN";
                }

            case 2:
                return entry.source;

            case 3:
                return entry.message;
        }
    }

    if (role == Qt::ForegroundRole &&
        index.column() == 1) {
        switch (entry.level) {
            case LogLevel::Error:
            case LogLevel::Fatal:
                return QColor("#ff5555");

            case LogLevel::Warn:
                return QColor("#ffaa33");

            case LogLevel::Info:
                return QColor("#55aaff");

            default:
                return QColor("#aaaaaa");
        }
    }

    return {};
}

QVariant LogTableModel::headerData(
    int section,
    Qt::Orientation orientation,
    int role
) const
{
    if (orientation == Qt::Horizontal &&
        role == Qt::DisplayRole) {
        switch (section) {
            case 0: return "Time";
            case 1: return "Level";
            case 2: return "Source";
            case 3: return "Message";
        }
    }

    return QAbstractTableModel::headerData(
        section,
        orientation,
        role
    );
}

void LogTableModel::appendEntry(
    const LogEntry& entry
)
{
    const int row = entries_.size();

    beginInsertRows(QModelIndex(), row, row);
    entries_.append(entry);
    endInsertRows();
}

void LogTableModel::clear()
{
    beginResetModel();
    entries_.clear();
    endResetModel();
}

const LogEntry* LogTableModel::entryAt(int row) const
{
    if (row < 0 || row >= entries_.size()) {
        return nullptr;
    }

    return &entries_[row];
}
