#include "mainwindow.h"

#include <QAction>
#include <QDebug>
#include <QFileDialog>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPainter>
#include <QPixmap>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>
#include <cstring>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("影像處理"));
    resize(900, 620);

    gWin = new ImageTransform();
    tWin = new ImageThreshold();

    dstWin = new QLabel();
    dstWin->resize(300, 200);
    dstWin->setScaledContents(true);
    QPixmap initPixmap(300, 200);
    initPixmap.fill(QColor(255, 255, 255));
    dstWin->setPixmap(initPixmap);

    createActions();
    createMenus();
    createToolBars();
    createCentralWorkspace();
    createStatusBar();
}

void MainWindow::createActions()
{
    actionOpen = new QAction(style()->standardIcon(QStyle::SP_DialogOpenButton), QStringLiteral("開啟檔案&O"), this);
    actionOpen->setShortcut(QKeySequence::Open);
    actionOpen->setStatusTip(QStringLiteral("開啟影像檔案"));
    connect(actionOpen, &QAction::triggered, this, &MainWindow::onOpenTriggered);

    actionSave = new QAction(style()->standardIcon(QStyle::SP_DialogSaveButton), QStringLiteral("另存新檔&S"), this);
    actionSave->setShortcut(QKeySequence::Save);
    actionSave->setStatusTip(QStringLiteral("儲存處理後的影像"));
    connect(actionSave, &QAction::triggered, this, &MainWindow::onSaveTriggered);

    actionExit = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton), QStringLiteral("結束&Q"), this);
    actionExit->setShortcut(QKeySequence::Quit);
    actionExit->setStatusTip(QStringLiteral("退出程式"));
    connect(actionExit, &QAction::triggered, this, &QWidget::close);
    connect(actionExit, &QAction::triggered, dstWin, &QWidget::close);
    connect(actionExit, &QAction::triggered, tWin, &QWidget::close);

    actionGeometry = new QAction(style()->standardIcon(QStyle::SP_BrowserReload), QStringLiteral("幾何轉換"), this);
    actionGeometry->setShortcut(tr("Ctrl+G"));
    actionGeometry->setStatusTip(QStringLiteral("影像幾何轉換"));
    connect(actionGeometry, &QAction::triggered, this, &MainWindow::onGeometryTransformTriggered);

    actionHistogram = new QAction(style()->standardIcon(QStyle::SP_FileDialogContentsView), QStringLiteral("直方圖"), this);
    actionHistogram->setShortcut(tr("Ctrl+H"));
    actionHistogram->setStatusTip(QStringLiteral("影像直方圖"));
    connect(actionHistogram, &QAction::triggered, this, &MainWindow::onHistogramTriggered);

    actionThreshold = new QAction(style()->standardIcon(QStyle::SP_DialogApplyButton), QStringLiteral("二值化"), this);
    actionThreshold->setShortcut(tr("Ctrl+T"));
    actionThreshold->setStatusTip(QStringLiteral("影像二值化"));
    connect(actionThreshold, &QAction::triggered, this, &MainWindow::onThresholdTriggered);

    actionInteractiveThreshold = new QAction(style()->standardIcon(QStyle::SP_FileDialogDetailedView), QStringLiteral("閥值化"), this);
    actionInteractiveThreshold->setShortcut(tr("Ctrl+K"));
    actionInteractiveThreshold->setStatusTip(QStringLiteral("影像閥值處理"));
    connect(actionInteractiveThreshold, &QAction::triggered, this, &MainWindow::onInteractiveThresholdTriggered);

    actionZoomIn = new QAction(style()->standardIcon(QStyle::SP_ArrowUp), QStringLiteral("放大"), this);
    actionZoomIn->setShortcut(QKeySequence::ZoomIn);
    actionZoomIn->setStatusTip(QStringLiteral("放大影像"));
    connect(actionZoomIn, &QAction::triggered, this, &MainWindow::onZoomInTriggered);

    actionZoomOut = new QAction(style()->standardIcon(QStyle::SP_ArrowDown), QStringLiteral("縮小"), this);
    actionZoomOut->setShortcut(QKeySequence::ZoomOut);
    actionZoomOut->setStatusTip(QStringLiteral("縮小影像"));
    connect(actionZoomOut, &QAction::triggered, this, &MainWindow::onZoomOutTriggered);
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu(QStringLiteral("檔案&F"));
    fileMenu->addAction(actionOpen);
    fileMenu->addAction(actionSave);
    fileMenu->addSeparator();
    fileMenu->addAction(actionExit);

    QMenu *toolMenu = menuBar()->addMenu(QStringLiteral("工具&T"));
    toolMenu->addAction(actionGeometry);
    toolMenu->addAction(actionHistogram);
    toolMenu->addAction(actionThreshold);
    toolMenu->addAction(actionInteractiveThreshold);
    toolMenu->addSeparator();
    toolMenu->addAction(actionZoomIn);
    toolMenu->addAction(actionZoomOut);
}

void MainWindow::createToolBars()
{
    QToolBar *mainToolBar = addToolBar(QStringLiteral("Main Toolbar"));
    mainToolBar->setObjectName("MainToolBar");
    mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    mainToolBar->addAction(actionOpen);
    mainToolBar->addAction(actionSave);
    mainToolBar->addSeparator();
    mainToolBar->addAction(actionZoomIn);
    mainToolBar->addAction(actionZoomOut);
    mainToolBar->addSeparator();
    mainToolBar->addAction(actionGeometry);
    mainToolBar->addAction(actionThreshold);
    mainToolBar->addAction(actionHistogram);
    mainToolBar->addAction(actionInteractiveThreshold);
}

void MainWindow::createCentralWorkspace()
{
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

    if (fileName.isEmpty()) {
        return;
    }

    QImage loaded(fileName);
    if (loaded.isNull()) {
        QMessageBox::warning(this, tr("Error"), tr("Failed to load image."));
        return;
    }

    img = loaded;
    scaleFactor = 1.0;
    currentFilePath = fileName;
    workspaceLabel->setPixmap(
        QPixmap::fromImage(img).scaled(workspaceLabel->size(), Qt::KeepAspectRatio, Qt::FastTransformation)
        );
    statusInfoLabel->setText(
        tr("Opened: %1  |  %2 x %3 px").arg(fileName).arg(img.width()).arg(img.height())
        );
}

void MainWindow::onGeometryTransformTriggered()
{
    if (img.isNull()) {
        QMessageBox::information(this, tr("Notice"), tr("Please open an image first."));
        return;
    }

    if (gWin != nullptr) {
        delete gWin;
    }
    gWin = new ImageTransform();
    connect(actionExit, &QAction::triggered, gWin, &QWidget::close);

    gWin->srcImg = img;
    gWin->inWin->setPixmap(QPixmap::fromImage(gWin->srcImg));
    gWin->show();
}

void MainWindow::onSaveTriggered()
{
    QImage targetImg = img;
    if (gWin != nullptr && !gWin->dstImg.isNull()) {
        targetImg = gWin->dstImg;
    } else if (tWin != nullptr && !tWin->dstImg.isNull()) {
        targetImg = tWin->dstImg;
    } else if (!dstImg.isNull()) {
        targetImg = dstImg;
    }

    if (targetImg.isNull()) {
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
        if (targetImg.save(fileName)) {
            statusInfoLabel->setText(tr("Saved: %1").arg(fileName));
        } else {
            QMessageBox::warning(this, tr("Error"), tr("Failed to save image."));
        }
    }
}

void MainWindow::onHistogramTriggered()
{
    if (img.isNull()) {
        QMessageBox::information(this, tr("Notice"), tr("Please open an image first."));
        return;
    }

    calcHist(&img, mtx);
    drawHistogram(mtx, &dstImg);

    dstWin->setPixmap(QPixmap::fromImage(dstImg));
    if (dstWin->isVisible()) {
        dstWin->hide();
    }
    dstWin->setWindowTitle(QStringLiteral("直方圖"));
    dstWin->show();
}

void MainWindow::calcHist(QImage *srcImg, unsigned int *histMtx)
{
    std::memset(histMtx, 0, sizeof(unsigned int) * hisSize);
    for (int j = 0; j < srcImg->height(); j++) {
        for (int i = 0; i < srcImg->width(); i++) {
            int tmpPix = qGray(srcImg->pixel(i, j));
            histMtx[tmpPix]++;
        }
    }
}

void MainWindow::drawHistogram(unsigned int *hisMtx, QImage *rsltImg)
{
    unsigned int max = 0;
    *rsltImg = QImage(QSize(W, H), QImage::Format_RGB32);
    rsltImg->fill(Qt::white);

    for (int i = 0; i < hisSize; i++) {
        if (hisMtx[i] > max) {
            max = hisMtx[i];
        }
    }

    if (max == 0) {
        return;
    }

    QPainter painter;
    painter.begin(rsltImg);
    painter.setPen(Qt::black);
    for (int i = 0; i < hisSize; i++) {
        int top = H - 1 - static_cast<int>((static_cast<unsigned long long>(hisMtx[i]) * (H - 1)) / max);
        painter.drawLine(i, top, i, H - 1);
    }
    painter.end();
}

void MainWindow::onThresholdTriggered()
{
    if (img.isNull()) {
        QMessageBox::information(this, tr("Notice"), tr("Please open an image first."));
        return;
    }

    calcHist(&img, mtx);
    int thr = getThreshold(mtx);
    getBinaryImage(&img, &dstImg, thr);

    if (dstWin->isVisible()) {
        dstWin->hide();
    }
    dstWin->setWindowTitle(QStringLiteral("二值化 (Threshold = %1)").arg(thr));
    dstWin->setPixmap(QPixmap::fromImage(dstImg));
    dstWin->show();
}

void MainWindow::onInteractiveThresholdTriggered()
{
    if (img.isNull()) {
        QMessageBox::information(this, tr("Notice"), tr("Please open an image first."));
        return;
    }

    if (tWin != nullptr) {
        delete tWin;
    }
    tWin = new ImageThreshold();
    connect(actionExit, &QAction::triggered, tWin, &QWidget::close);

    tWin->setSourceImage(img);
    tWin->show();
}

int MainWindow::getThreshold(unsigned int *hisMtx)
{
    long long totalPixels = static_cast<long long>(img.width()) * img.height();
    if (totalPixels == 0) {
        return 128;
    }

    unsigned long long sum = 0;
    for (int i = 0; i < hisSize; i++) {
        sum += static_cast<unsigned long long>(i) * hisMtx[i];
    }
    int avg = static_cast<int>(sum / totalPixels);
    return avg;
}

void MainWindow::getBinaryImage(QImage *srcImg, QImage *rsltImg, int TH)
{
    *rsltImg = QImage(QSize(srcImg->width(), srcImg->height()), QImage::Format_Mono);
    qDebug() << "Threshold= " << TH;

    for (int j = 0; j < srcImg->height(); j++) {
        for (int i = 0; i < srcImg->width(); i++) {
            int tmpPix = (qGray(srcImg->pixel(i, j)) > TH) ? 1 : 0;
            rsltImg->setPixel(i, j, tmpPix);
        }
    }
}

void MainWindow::onZoomInTriggered()
{
    if (img.isNull()) {
        return;
    }
    scaleFactor *= 1.25;
    QSize targetSize = workspaceLabel->size() * scaleFactor;
    workspaceLabel->setPixmap(
        QPixmap::fromImage(img).scaled(targetSize, Qt::KeepAspectRatio, Qt::FastTransformation)
        );
}

void MainWindow::onZoomOutTriggered()
{
    if (img.isNull()) {
        return;
    }
    scaleFactor *= 0.8;
    QSize targetSize = workspaceLabel->size() * scaleFactor;
    workspaceLabel->setPixmap(
        QPixmap::fromImage(img).scaled(targetSize, Qt::KeepAspectRatio, Qt::FastTransformation)
        );
}
