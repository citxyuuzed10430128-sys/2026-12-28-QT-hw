#include "mainwindow.h"
#include "imagetransform.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QStyle>
#include <QMouseEvent>
#include <QResizeEvent>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt MainWindow 影像處理系統");
    resize(1120, 660);

    setupUI();
    setupActions();

    setMouseTracking(true);
    statusBar()->showMessage("就緒：請點擊 Open Image 載入圖片");
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    centralWidget->setMouseTracking(true);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // 左側：未處理原圖區
    QVBoxLayout *leftLayout = new QVBoxLayout();
    QLabel *leftTitle = new QLabel("【未處理原圖 (Original)】", this);
    leftTitle->setAlignment(Qt::AlignCenter);
    leftTitle->setStyleSheet("font-weight: bold; font-size: 14px; padding: 4px;");

    originalLabel = new QLabel("尚未載入圖片", this);
    originalLabel->setAlignment(Qt::AlignCenter);
    originalLabel->setStyleSheet("background-color: #f4f4f4; color: #555;");
    originalLabel->setMouseTracking(true);
    originalLabel->installEventFilter(this);

    originalScroll = new QScrollArea(this);
    originalScroll->setWidget(originalLabel);
    originalScroll->setAlignment(Qt::AlignCenter);
    originalScroll->setWidgetResizable(false);
    originalScroll->setStyleSheet("border: 2px dashed #888;");
    originalScroll->viewport()->setMouseTracking(true);

    leftLayout->addWidget(leftTitle);
    leftLayout->addWidget(originalScroll, 1);

    // 右側：處理後結果區
    QVBoxLayout *rightLayout = new QVBoxLayout();
    QLabel *rightTitle = new QLabel("【處理後影像 (Processed)】", this);
    rightTitle->setAlignment(Qt::AlignCenter);
    rightTitle->setStyleSheet("font-weight: bold; font-size: 14px; padding: 4px;");

    processedLabel = new QLabel("等待執行影像處理", this);
    processedLabel->setAlignment(Qt::AlignCenter);
    processedLabel->setStyleSheet("background-color: #f4f4f4; color: #555;");

    processedScroll = new QScrollArea(this);
    processedScroll->setWidget(processedLabel);
    processedScroll->setAlignment(Qt::AlignCenter);
    processedScroll->setWidgetResizable(false);
    processedScroll->setStyleSheet("border: 2px dashed #888;");

    rightLayout->addWidget(rightTitle);
    rightLayout->addWidget(processedScroll, 1);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);

    // 狀態列常駐元件
    mousePosLabel = new QLabel("指標位置：(-, -) | 灰階：-", this);
    mousePosLabel->setMinimumWidth(210);
    infoLabel = new QLabel("解析度：- | 總像素：-", this);
    zoomLabel = new QLabel("縮放：Fit", this);

    statusBar()->addPermanentWidget(mousePosLabel);
    statusBar()->addPermanentWidget(infoLabel);
    statusBar()->addPermanentWidget(zoomLabel);
}

void MainWindow::setupActions()
{
    openAction = new QAction(style()->standardIcon(QStyle::SP_DialogOpenButton), "Open Image", this);
    openAction->setShortcut(QKeySequence::Open);
    openAction->setStatusTip("開啟本機影像檔案 (Ctrl+O)");

    saveAction = new QAction(style()->standardIcon(QStyle::SP_DialogSaveButton), "Save As", this);
    saveAction->setShortcut(QKeySequence::Save);
    saveAction->setStatusTip("另存處理後的影像 (Ctrl+S)");

    exitAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton), "Exit", this);
    exitAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Q));

    grayscaleAction = new QAction(style()->standardIcon(QStyle::SP_MediaPlay), "Grayscale (灰階)", this);
    grayscaleAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_G));

    mirrorHAction = new QAction("水平鏡射", this);
    mirrorVAction = new QAction("垂直鏡射", this);
    mirrorBothAction = new QAction("雙向鏡射", this);
    rotate90Action = new QAction("順時針 90°", this);
    resetAction = new QAction(style()->standardIcon(QStyle::SP_DialogResetButton), "Reset (還原)", this);

    histogramAction = new QAction(style()->standardIcon(QStyle::SP_FileDialogDetailedView), "直方圖", this);
    histogramAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_H));

    clearAction = new QAction(style()->standardIcon(QStyle::SP_TrashIcon), "Clear (清除)", this);
    clearAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Delete));

    zoomInAction = new QAction("放大", this);
    zoomInAction->setShortcut(QKeySequence::ZoomIn);

    zoomOutAction = new QAction("縮小", this);
    zoomOutAction->setShortcut(QKeySequence::ZoomOut);

    fitWindowAction = new QAction("符合視窗", this);
    fitWindowAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_0));

    // Menu Bar
    QMenu *fileMenu = menuBar()->addMenu("File");
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    QMenu *imageMenu = menuBar()->addMenu("Image");
    imageMenu->addAction(grayscaleAction);
    imageMenu->addSeparator();
    imageMenu->addAction(mirrorHAction);
    imageMenu->addAction(mirrorVAction);
    imageMenu->addAction(mirrorBothAction);
    imageMenu->addAction(rotate90Action);
    imageMenu->addSeparator();
    imageMenu->addAction(histogramAction);
    imageMenu->addSeparator();
    imageMenu->addAction(resetAction);

    QMenu *editMenu = menuBar()->addMenu("Edit");
    editMenu->addAction(clearAction);

    QMenu *viewMenu = menuBar()->addMenu("View");
    viewMenu->addAction(zoomInAction);
    viewMenu->addAction(zoomOutAction);
    viewMenu->addAction(fitWindowAction);

    // ToolBar
    QToolBar *mainToolBar = addToolBar("Main Toolbar");
    mainToolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    mainToolBar->addAction(openAction);
    mainToolBar->addAction(saveAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(grayscaleAction);
    mainToolBar->addAction(histogramAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(mirrorHAction);
    mainToolBar->addAction(mirrorVAction);
    mainToolBar->addAction(mirrorBothAction);
    mainToolBar->addAction(rotate90Action);
    mainToolBar->addAction(resetAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(zoomInAction);
    mainToolBar->addAction(zoomOutAction);
    mainToolBar->addAction(fitWindowAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(clearAction);

    // Connections
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveImage);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    connect(grayscaleAction, &QAction::triggered, this, &MainWindow::processGrayscale);
    connect(mirrorHAction, &QAction::triggered, this, &MainWindow::applyMirrorH);
    connect(mirrorVAction, &QAction::triggered, this, &MainWindow::applyMirrorV);
    connect(mirrorBothAction, &QAction::triggered, this, &MainWindow::applyMirrorBoth);
    connect(rotate90Action, &QAction::triggered, this, &MainWindow::rotateRight90);
    connect(resetAction, &QAction::triggered, this, &MainWindow::resetImage);
    connect(histogramAction, &QAction::triggered, this, &MainWindow::showHistogram);

    connect(clearAction, &QAction::triggered, this, &MainWindow::clearImages);
    connect(zoomInAction, &QAction::triggered, this, &MainWindow::zoomIn);
    connect(zoomOutAction, &QAction::triggered, this, &MainWindow::zoomOut);
    connect(fitWindowAction, &QAction::triggered, this, &MainWindow::fitToWindow);

    setImageActionsEnabled(false);
}

void MainWindow::setImageActionsEnabled(bool enabled)
{
    grayscaleAction->setEnabled(enabled);
    mirrorHAction->setEnabled(enabled);
    mirrorVAction->setEnabled(enabled);
    mirrorBothAction->setEnabled(enabled);
    rotate90Action->setEnabled(enabled);
    resetAction->setEnabled(enabled);
    histogramAction->setEnabled(enabled);
    clearAction->setEnabled(enabled);
    zoomInAction->setEnabled(enabled);
    zoomOutAction->setEnabled(enabled);
    fitWindowAction->setEnabled(enabled);
    saveAction->setEnabled(enabled);
}

void MainWindow::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(
        this, "Open Image", "", "Images (*.png *.jpg *.jpeg *.bmp);;All Files (*.*)");

    if (fileName.isEmpty()) {
        statusBar()->showMessage("已取消開啟圖片");
        return;
    }

    QImage loadedImage(fileName);
    if (loadedImage.isNull()) {
        QMessageBox::warning(this, "錯誤", "無法載入該影像檔案！");
        return;
    }

    originalImage = loadedImage;
    processedImage = loadedImage;
    fitMode = true;
    zoomFactor = 1.0;

    setImageActionsEnabled(true);
    updateImageDisplay();

    const int totalPixels = originalImage.width() * originalImage.height();
    infoLabel->setText(QString("解析度：%1 x %2 | 總像素：%3")
                           .arg(originalImage.width())
                           .arg(originalImage.height())
                           .arg(totalPixels));
    statusBar()->showMessage("已載入：" + fileName);

    // 換圖時刷新已開啟的直方圖視窗，避免殘留上一張圖的分佈
    refreshHistogramDialogIfOpen();
}

void MainWindow::processGrayscale()
{
    if (originalImage.isNull()) return;
    processedImage = ImageTransform::toGrayscale(originalImage);
    updateImageDisplay();
    statusBar()->showMessage("灰階處理完成");
}

void MainWindow::applyMirrorH()
{
    if (originalImage.isNull()) return;
    processedImage = ImageTransform::mirrorHorizontal(originalImage);
    updateImageDisplay();
    statusBar()->showMessage("已執行水平鏡射（直方圖來源維持原圖）");
}

void MainWindow::applyMirrorV()
{
    if (originalImage.isNull()) return;
    processedImage = ImageTransform::mirrorVertical(originalImage);
    updateImageDisplay();
    statusBar()->showMessage("已執行垂直鏡射（直方圖來源維持原圖）");
}

void MainWindow::applyMirrorBoth()
{
    if (originalImage.isNull()) return;
    processedImage = ImageTransform::mirrorBoth(originalImage);
    updateImageDisplay();
    statusBar()->showMessage("已執行雙向鏡射（直方圖來源維持原圖）");
}

void MainWindow::rotateRight90()
{
    if (processedImage.isNull()) return;
    processedImage = ImageTransform::rotateByAngle(processedImage, 90);
    updateImageDisplay();
    statusBar()->showMessage("已執行順時針旋轉 90°（直方圖來源維持原圖）");
}

void MainWindow::resetImage()
{
    if (originalImage.isNull()) return;
    processedImage = originalImage;
    updateImageDisplay();
    statusBar()->showMessage("已還原為原圖");
}

void MainWindow::saveImage()
{
    if (processedImage.isNull()) {
        QMessageBox::warning(this, "警告", "尚未載入任何影像，無法存檔！");
        return;
    }

    QString savePath = QFileDialog::getSaveFileName(
        this, "Save As", "processed_output.png", "PNG (*.png);;JPEG (*.jpg);;BMP (*.bmp)");

    if (savePath.isEmpty()) {
        statusBar()->showMessage("已取消儲存");
        return;
    }

    if (processedImage.save(savePath)) {
        QMessageBox::information(this, "儲存成功", "影像已儲存至：\n" + savePath);
        statusBar()->showMessage("已儲存：" + savePath);
    } else {
        QMessageBox::critical(this, "儲存失敗", "檔案寫入失敗！");
    }
}

void MainWindow::clearImages()
{
    originalImage = QImage();
    processedImage = QImage();

    originalLabel->clear();
    originalLabel->setText("尚未載入圖片");
    originalLabel->adjustSize();

    processedLabel->clear();
    processedLabel->setText("等待執行影像處理");
    processedLabel->adjustSize();

    setImageActionsEnabled(false);
    infoLabel->setText("解析度：- | 總像素：-");
    zoomLabel->setText("縮放：Fit");
    mousePosLabel->setText("指標位置：(-, -) | 灰階：-");
    statusBar()->showMessage("已清除所有畫面");

    if (histDialog && histDialog->isVisible()) {
        histDialog->close();
    }
}

void MainWindow::zoomIn()
{
    if (originalImage.isNull()) return;
    fitMode = false;
    zoomFactor *= 1.25;
    updateImageDisplay();
}

void MainWindow::zoomOut()
{
    if (originalImage.isNull()) return;
    fitMode = false;
    zoomFactor *= 0.8;
    if (zoomFactor < 0.1) zoomFactor = 0.1;
    updateImageDisplay();
}

void MainWindow::fitToWindow()
{
    if (originalImage.isNull()) return;
    fitMode = true;
    zoomFactor = 1.0;
    updateImageDisplay();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (fitMode && !originalImage.isNull()) {
        updateImageDisplay();
    }
}

void MainWindow::updateImageDisplay()
{
    if (!originalImage.isNull()) {
        QPixmap origPix = QPixmap::fromImage(originalImage);
        QSize targetSize = fitMode
                               ? originalScroll->viewport()->size() - QSize(10, 10)
                               : originalImage.size() * zoomFactor;
        targetSize = targetSize.expandedTo(QSize(1, 1));
        origPix = origPix.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        originalLabel->setPixmap(origPix);
        originalLabel->resize(origPix.size());
    }

    if (!processedImage.isNull()) {
        QPixmap procPix = QPixmap::fromImage(processedImage);
        QSize targetSize = fitMode
                               ? processedScroll->viewport()->size() - QSize(10, 10)
                               : processedImage.size() * zoomFactor;
        targetSize = targetSize.expandedTo(QSize(1, 1));
        procPix = procPix.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        processedLabel->setPixmap(procPix);
        processedLabel->resize(procPix.size());
    }

    zoomLabel->setText(fitMode ? "縮放：Fit" : QString("縮放：%1%").arg(qRound(zoomFactor * 100)));
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == originalLabel) {
        if (event->type() == QEvent::MouseMove || event->type() == QEvent::MouseButtonPress) {
            auto *mouseEvent = static_cast<QMouseEvent *>(event);
            updatePixelInfo(mouseEvent->position().toPoint());
        } else if (event->type() == QEvent::Leave) {
            mousePosLabel->setText("影像外 | RGB：-");
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    const QPoint pt = event->position().toPoint();
    QString btnName;
    if (event->button() == Qt::LeftButton) btnName = "左鍵";
    else if (event->button() == Qt::RightButton) btnName = "右鍵";
    else if (event->button() == Qt::MiddleButton) btnName = "中鍵";
    else btnName = "其他鍵";

    statusBar()->showMessage(QString("%1按下：(%2, %3)").arg(btnName).arg(pt.x()).arg(pt.y()));
    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    const QPoint pt = event->position().toPoint();
    statusBar()->showMessage(QString("釋放：(%1, %2)").arg(pt.x()).arg(pt.y()));
    QMainWindow::mouseReleaseEvent(event);
}

void MainWindow::updatePixelInfo(const QPoint &labelPos)
{
    const QPixmap currentPix = originalLabel->pixmap();
    if (originalImage.isNull() || currentPix.isNull()) {
        mousePosLabel->setText("指標位置：(-, -) | 灰階：-");
        return;
    }

    const QSize pixSize = currentPix.size();
    const int offsetX = (originalLabel->width() - pixSize.width()) / 2;
    const int offsetY = (originalLabel->height() - pixSize.height()) / 2;
    const int imgX = labelPos.x() - offsetX;
    const int imgY = labelPos.y() - offsetY;

    if (imgX < 0 || imgY < 0 || imgX >= pixSize.width() || imgY >= pixSize.height()) {
        mousePosLabel->setText("影像外 | RGB：-");
        return;
    }

    const int srcX = qBound(0, imgX * originalImage.width() / pixSize.width(), originalImage.width() - 1);
    const int srcY = qBound(0, imgY * originalImage.height() / pixSize.height(), originalImage.height() - 1);
    const QColor c = originalImage.pixelColor(srcX, srcY);
    const int gray = qGray(c.rgb());

    mousePosLabel->setText(
        QString("(%1, %2) RGB(%3,%4,%5) | 灰階：%6")
            .arg(srcX).arg(srcY).arg(c.red()).arg(c.green()).arg(c.blue()).arg(gray));


}

void MainWindow::refreshHistogramDialogIfOpen()
{
    if (originalImage.isNull()) {
        return;
    }

    if (!histDialog) {
        histDialog = new QDialog(this);
        histDialog->setWindowTitle("灰階直方圖 (來源：originalImage)");
        histDialog->resize(620, 430);

        QVBoxLayout *layout = new QVBoxLayout(histDialog);
        histImageLabel = new QLabel(histDialog);
        histImageLabel->setAlignment(Qt::AlignCenter);

        histStatsLabel = new QLabel(histDialog);
        histStatsLabel->setWordWrap(true);
        histStatsLabel->setStyleSheet("font-size: 13px; padding: 8px; background: #f8f9fa; border: 1px solid #ddd;");

        layout->addWidget(histImageLabel);
        layout->addWidget(histStatsLabel);
    }

    const QVector<int> bins = ImageTransform::calcHist(originalImage);
    const QImage histImg = ImageTransform::drawHistogram(bins, 560, 280);
    histImageLabel->setPixmap(QPixmap::fromImage(histImg));

    int totalCount = 0;
    int maxCount = 0;
    QString nonZeroText;
    QStringList peakBins;

    for (int i = 0; i < 256; ++i) {
        totalCount += bins[i];
        if (bins[i] > maxCount) {
            maxCount = bins[i];
        }
    }

    for (int i = 0; i < 256; ++i) {
        if (bins[i] > 0) {
            nonZeroText += QString("H[%1]=%2  ").arg(i).arg(bins[i]);
            if (bins[i] == maxCount) {
                peakBins << QString::number(i);
            }
        }
    }

    histStatsLabel->setText(
        QString("總像素數：%1（寬×高：%2）｜最高柱：%3 次（灰階：%4）\n非零分布：%5")
            .arg(totalCount)
            .arg(originalImage.width() * originalImage.height())
            .arg(maxCount)
            .arg(peakBins.join(", "))
            .arg(nonZeroText.trimmed()));
}

void MainWindow::showHistogram()
{
    if (originalImage.isNull()) {
        return;
    }
    refreshHistogramDialogIfOpen();
    histDialog->show();
    histDialog->raise();
    histDialog->activateWindow();
}