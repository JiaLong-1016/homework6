#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPixmap>

class QAction;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onOpenTriggered();
    void onSaveTriggered();
    void onUndoTriggered();
    void onZoomTriggered();

private:
    void createActions();
    void createMenus();
    void createToolBars();
    void createCentralWorkspace();
    void createStatusBar();

    // 共用 QAction（同時掛載於 MenuBar 與 ToolBar）
    QAction *actionOpen = nullptr;
    QAction *actionSave = nullptr;
    QAction *actionExit = nullptr;
    QAction *actionUndo = nullptr;
    QAction *actionZoom = nullptr;

    // 介面顯示元件與影像資料
    QLabel *workspaceLabel = nullptr;
    QLabel *statusInfoLabel = nullptr;
    QPixmap currentPixmap;
};

#endif // MAINWINDOW_H