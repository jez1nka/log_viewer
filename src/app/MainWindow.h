
#pragma once

#include <QMainWindow>
#include "models/LogTableModel.h"

class QTableView;
class QListWidget;
class QTextEdit;
class QLineEdit;
class LogTableModel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void setupUI();
    void setupToolbar();
    void setupSidebar();
    void setupLogTable();
    void setupDetailsPanel();

    QTableView *logTable_;
    LogTableModel *logModel_;

    void loadFile(const QString& filePath);

    QListWidget *fileList_;
    QTextEdit *detailsPanel_;
    QLineEdit *searchInput_;
};
