#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QImage>
#include <QMainWindow>
#include <QString>

#include "imagethreshold.h"
#include "imagetransform.h"

class QAction;
class QLabel;

const int hisSize = 256;
const int H = hisSize;
const int W = hisSize;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

    void calcHist(QImage *srcImg, unsigned int *histMtx);
    void drawHistogram(unsigned int *hisMtx, QImage *rsltImg);
    int getThreshold(unsigned int *hisMtx);
    void getBinaryImage(QImage *srcImg, QImage *rsltImg, int TH);

private slots:
    void onOpenTriggered();
    void onSaveTriggered();
    void onGeometryTransformTriggered();
    void onHistogramTriggered();
    void onThresholdTriggered();
    void onInteractiveThresholdTriggered();
    void onZoomInTriggered();
    void onZoomOutTriggered();

private:
    void createActions();
    void createMenus();
    void createToolBars();
    void createCentralWorkspace();
    void createStatusBar();

    ImageTransform *gWin = nullptr;
    ImageThreshold *tWin = nullptr;
    QLabel *dstWin = nullptr;

    QAction *actionOpen = nullptr;
    QAction *actionSave = nullptr;
    QAction *actionExit = nullptr;
    QAction *actionGeometry = nullptr;
    QAction *actionHistogram = nullptr;
    QAction *actionThreshold = nullptr;
    QAction *actionInteractiveThreshold = nullptr;
    QAction *actionZoomIn = nullptr;
    QAction *actionZoomOut = nullptr;

    QLabel *workspaceLabel = nullptr;
    QLabel *statusInfoLabel = nullptr;

    QImage img;
    QImage dstImg;
    QString currentFilePath;
    unsigned int mtx[hisSize] = {0};
    double scaleFactor = 1.0;
};

#endif
