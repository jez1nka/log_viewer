
#include "MainWindow.h"

#include <QTableView>
#include <QStandardItemModel>
#include <QListWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QToolBar>
#include <QAction>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QHeaderView>
#include <QFileDialog>
#include <QComboBox>
#include <QDateTime>
#include <QMenuBar>
#include <QStatusBar>
#include "io/LogFileReader.h"
#include "models/LogTableModel.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Log Viewer");
    resize(1400, 900);

    setupUI();
    setupToolbar();
    setupSidebar();
    setupLogTable();
    setupDetailsPanel();
}

void MainWindow::setupUI()
{
    auto *mainSplitter = new QSplitter(Qt::Horizontal, this);

    // Sidebar
    auto *sidebar = new QWidget(mainSplitter);
    sidebar->setMinimumWidth(200);
    sidebar->setMaximumWidth(300);

    auto *sidebarLayout = new QVBoxLayout(sidebar);

    auto *filesLabel = new QLabel("LOG FILES");
    fileList_ = new QListWidget();

    fileList_->addItems({
        "app.log",
        "server.log",
        "error.log"
    });

    auto *filtersLabel = new QLabel("FILTERS");

    sidebarLayout->addWidget(filesLabel);
    sidebarLayout->addWidget(fileList_);
    sidebarLayout->addWidget(filtersLabel);
    sidebarLayout->addStretch();

    // Main content
    auto *content = new QWidget(mainSplitter);
    auto *contentLayout = new QVBoxLayout(content);

    auto *contentSplitter = new QSplitter(Qt::Vertical);

    logTable_ = new QTableView();
    logModel_ = new LogTableModel(this);
    logTable_->setModel(logModel_);

    logTable_->setModel(logModel_);
    logTable_->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );
    logTable_->setSelectionMode(
        QAbstractItemView::SingleSelection
    );
    logTable_->setAlternatingRowColors(true);
    logTable_->horizontalHeader()->setStretchLastSection(true);
    logTable_->verticalHeader()->hide();

    detailsPanel_ = new QTextEdit();
    detailsPanel_->setReadOnly(true);
    detailsPanel_->setPlaceholderText(
        "Select a log entry to see details..."
    );

    contentSplitter->addWidget(logTable_);
    contentSplitter->addWidget(detailsPanel_);
    contentSplitter->setSizes({600, 200});

    contentLayout->addWidget(contentSplitter);

    mainSplitter->addWidget(sidebar);
    mainSplitter->addWidget(content);

    mainSplitter->setSizes({250, 1150});

    setCentralWidget(mainSplitter);

    statusBar()->showMessage("Ready");
}

void MainWindow::setupToolbar()
{
    auto *toolbar = addToolBar("Main Toolbar");

    toolbar->setMovable(false);

    auto *openAction = toolbar->addAction("Open");
    auto *reloadAction = toolbar->addAction("Reload");
    auto *clearAction = toolbar->addAction("Clear");

    toolbar->addSeparator();

    searchInput_ = new QLineEdit();
    searchInput_->setPlaceholderText("Search logs...");

    searchInput_->setMaximumWidth(300);

    toolbar->addWidget(searchInput_);

    auto *levelFilter = new QComboBox();

    levelFilter->addItems({
        "All Levels",
        "DEBUG",
        "INFO",
        "WARN",
        "ERROR",
        "FATAL"
    });

    toolbar->addWidget(levelFilter);

    connect(openAction, &QAction::triggered, this, [this]() {
        const QString file = QFileDialog::getOpenFileName(
            this,
            "Open Log File",
            QString(),
            "Log Files (*.log *.txt);;All Files (*)"
        );

        if (!file.isEmpty()) {
            loadFile(file);
        }
    });

    connect(reloadAction, &QAction::triggered, this, [this]() {
        statusBar()->showMessage("Reload requested");
    });

    connect(clearAction, &QAction::triggered, this, [this]() {
        logModel_->clear();
    });
}

void MainWindow::setupSidebar()
{
    // Sidebar initialization is currently performed
    // inside setupUI().
}

void MainWindow::setupLogTable()
{
    // Table initialization is currently performed
    // inside setupUI().
}

void MainWindow::setupDetailsPanel()
{
    // Details panel initialization is currently
    // performed inside setupUI().
}

void MainWindow::loadFile(const QString& filePath)
{
    logModel_->clear();

    const auto entries = LogFileReader::read(filePath);

    for (const auto& entry : entries) {
        logModel_->appendEntry(entry);
    }

    statusBar()->showMessage(
        QString("Loaded %1 log entries")
            .arg(entries.size())
    );
}
