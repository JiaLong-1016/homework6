#include "mainwindow.h"

#include <QAction>
#include <QFileDialog>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Image Studio - V1 (Pure C++)");
    resize(900, 620);

    // 依序建立 QMainWindow 五大核心區域
    createActions();
    createMenus();
    createToolBars();
    createCentralWorkspace();
    createStatusBar();
}

void MainWindow::createActions()
{
    // 1. Open Image (Ctrl+O)
    actionOpen = new QAction(style()->standardIcon(QStyle::SP_DialogOpenButton), tr("&Open..."), this);
    actionOpen->setShortcut(QKeySequence::Open);
    actionOpen->setStatusTip(tr("Open an image file"));
    connect(actionOpen, &QAction::triggered, this, &MainWindow::onOpenTriggered);

    // 2. Save Image (Ctrl+S)
    actionSave = new QAction(style()->standardIcon(QStyle::SP_DialogSaveButton), tr("&Save..."), this);
    actionSave->setShortcut(QKeySequence::Save);
    actionSave->setStatusTip(tr("Save current image"));
    connect(actionSave, &QAction::triggered, this, &MainWindow::onSaveTriggered);

    // 3. Exit (Ctrl+Q)
    actionExit = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton), tr("E&xit"), this);
    actionExit->setShortcut(QKeySequence::Quit);
    actionExit->setStatusTip(tr("Exit application"));
    connect(actionExit, &QAction::triggered, this, &QWidget::close);

    // 4. Undo (Ctrl+Z)
    actionUndo = new QAction(style()->standardIcon(QStyle::SP_ArrowBack), tr("&Undo"), this);
    actionUndo->setShortcut(QKeySequence::Undo);
    actionUndo->setStatusTip(tr("Undo last action"));
    connect(actionUndo, &QAction::triggered, this, &MainWindow::onUndoTriggered);

    // 5. Zoom (Ctrl++)
    actionZoom = new QAction(style()->standardIcon(QStyle::SP_FileDialogContentsView), tr("&Zoom"), this);
    actionZoom->setShortcut(QKeySequence::ZoomIn);
    actionZoom->setStatusTip(tr("Zoom view"));
    connect(actionZoom, &QAction::triggered, this, &MainWindow::onZoomTriggered);
}

void MainWindow::createMenus()
{
    // QMainWindow 內建 menuBar()，直接新增分類選單並掛載共用 QAction
    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(actionOpen);
    fileMenu->addAction(actionSave);
    fileMenu->addSeparator();
    fileMenu->addAction(actionExit);

    QMenu *editMenu = menuBar()->addMenu(tr("&Edit"));
    editMenu->addAction(actionUndo);

    QMenu *imageMenu = menuBar()->addMenu(tr("&Image"));
    imageMenu->addAction(actionZoom);

    QMenu *viewMenu = menuBar()->addMenu(tr("&View"));
    viewMenu->addAction(actionZoom);
}

void MainWindow::createToolBars()
{
    // 建立工具列並加入與 Menu 共用的 QAction
    QToolBar *mainToolBar = addToolBar(tr("Main Toolbar"));
    mainToolBar->setObjectName("MainToolBar");
    mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    mainToolBar->addAction(actionOpen);
    mainToolBar->addAction(actionSave);
    mainToolBar->addSeparator();
    mainToolBar->addAction(actionUndo);
    mainToolBar->addAction(actionZoom);
}

void MainWindow::createCentralWorkspace()
{
    // 純程式碼必須自行建立 centralWidget 並透過 setCentralWidget() 指定給主視窗
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->setContentsMargins(16, 16, 16, 16);

    workspaceLabel = new QLabel(tr("IMAGE WORKSPACE"), central);
    workspaceLabel->setAlignment(Qt::AlignCenter);
    workspaceLabel->setStyleSheet(
        "background-color: #222526;"
        "color: #8E9A9E;"
        "font-size: 20px;"
        "font-weight: bold;"
        "border: 2px dashed #4A5255;"
        );

    layout->addWidget(workspaceLabel);
    setCentralWidget(central);
}

void MainWindow::createStatusBar()
{
    statusInfoLabel = new QLabel(tr("Ready  |  0 x 0 px"), this);
    statusBar()->addWidget(statusInfoLabel);
}

void MainWindow::onOpenTriggered()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Open Image"),
        QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp)")
        );

    if (!fileName.isEmpty()) {
        QPixmap loaded(fileName);
        if (loaded.isNull()) {
            QMessageBox::warning(this, tr("Error"), tr("Failed to load image."));
            return;
        }

        currentPixmap = loaded;
        workspaceLabel->setPixmap(
            currentPixmap.scaled(workspaceLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)
            );
        statusInfoLabel->setText(
            tr("Opened: %1  |  %2 x %3 px").arg(fileName).arg(currentPixmap.width()).arg(currentPixmap.height())
            );
    }
}

void MainWindow::onSaveTriggered()
{
    if (currentPixmap.isNull()) {
        QMessageBox::information(this, tr("Notice"), tr("No image loaded to save."));
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("Save Image"),
        QString(),
        tr("PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;BMP Image (*.bmp)")
        );

    if (!fileName.isEmpty()) {
        if (currentPixmap.save(fileName)) {
            statusInfoLabel->setText(tr("Saved: %1").arg(fileName));
        } else {
            QMessageBox::warning(this, tr("Error"), tr("Failed to save image."));
        }
    }
}

void MainWindow::onUndoTriggered()
{
    statusBar()->showMessage(tr("Undo triggered"), 3000);
}

void MainWindow::onZoomTriggered()
{
    statusBar()->showMessage(tr("Zoom triggered"), 3000);
}