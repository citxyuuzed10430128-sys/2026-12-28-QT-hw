#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QScrollArea>
#include <QAction>
#include <QImage>
#include <QDialog>
#include <QVector>
#include <QPoint>
#include <QEvent>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void openImage();
    void saveImage();
    void processGrayscale();
    void applyMirrorH();
    void applyMirrorV();
    void applyMirrorBoth();
    void rotateRight90();
    void resetImage();
    void clearImages();
    void zoomIn();
    void zoomOut();
    void fitToWindow();
    void showHistogram();

private:
    void setupUI();
    void setupActions();
    void updateImageDisplay();
    void setImageActionsEnabled(bool enabled);
    void updatePixelInfo(const QPoint &labelPos);
    void refreshHistogramDialogIfOpen();

    // 雙視窗捲動與影像顯示元件
    QScrollArea *originalScroll;
    QScrollArea *processedScroll;
    QLabel *originalLabel;
    QLabel *processedLabel;

    // 共用 QAction
    QAction *openAction;
    QAction *saveAction;
    QAction *exitAction;
    QAction *grayscaleAction;
    QAction *mirrorHAction;
    QAction *mirrorVAction;
    QAction *mirrorBothAction;
    QAction *rotate90Action;
    QAction *resetAction;
    QAction *histogramAction;
    QAction *clearAction;
    QAction *zoomInAction;
    QAction *zoomOutAction;
    QAction *fitWindowAction;

    // 狀態列常駐元件
    QLabel *mousePosLabel;
    QLabel *infoLabel;
    QLabel *zoomLabel;

    // 重用直方圖視窗
    QDialog *histDialog = nullptr;
    QLabel *histImageLabel = nullptr;
    QLabel *histStatsLabel = nullptr;

    // 影像資料（originalImage 作為唯讀統計與還原基準）
    QImage originalImage;
    QImage processedImage;
    double zoomFactor = 1.0;
    bool fitMode = true;
};

#endif // MAINWINDOW_H