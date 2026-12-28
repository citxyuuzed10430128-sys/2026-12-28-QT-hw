#include "imagetransform.h"
#include <QPainter>
#include <QtMath>
#include <algorithm>

QImage ImageTransform::mirrorHorizontal(const QImage &src)
{
    return src.flipped(Qt::Horizontal);
}

QImage ImageTransform::mirrorVertical(const QImage &src)
{
    return src.flipped(Qt::Vertical);
}

QImage ImageTransform::mirrorBoth(const QImage &src)
{
    return src.flipped(Qt::Horizontal | Qt::Vertical);
}

QImage ImageTransform::rotateByAngle(const QImage &src, qreal angle)
{
    QTransform transform;
    transform.rotate(angle);
    return src.transformed(transform, Qt::SmoothTransformation);
}

QImage ImageTransform::toGrayscale(const QImage &src)
{
    return src.convertToFormat(QImage::Format_Grayscale8);
}

QVector<int> ImageTransform::calcHist(const QImage &src)
{
    QVector<int> bins(256, 0);
    if (src.isNull()) {
        return bins;
    }

    QImage gray = (src.format() == QImage::Format_Grayscale8)
                      ? src
                      : src.convertToFormat(QImage::Format_Grayscale8);

    const int w = gray.width();
    const int h = gray.height();
    for (int y = 0; y < h; ++y) {
        const uchar *line = gray.constScanLine(y);
        for (int x = 0; x < w; ++x) {
            ++bins[line[x]];
        }
    }
    return bins;
}

QImage ImageTransform::drawHistogram(const QVector<int> &bins, int width, int height)
{
    QImage canvas(width, height, QImage::Format_ARGB32);
    canvas.fill(Qt::white);

    if (bins.size() != 256) {
        return canvas;
    }

    const int maxCount = *std::max_element(bins.begin(), bins.end());
    const int marginLeft = 40;
    const int marginRight = 16;
    const int marginTop = 18;
    const int marginBottom = 32;
    const int plotW = qMax(1, width - marginLeft - marginRight);
    const int plotH = qMax(1, height - marginTop - marginBottom);
    const int baseline = marginTop + plotH;

    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing, false);

    // 座標軸與基線
    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.drawLine(marginLeft, marginTop, marginLeft, baseline);
    painter.drawLine(marginLeft, baseline, marginLeft + plotW, baseline);

    // 刻度文字
    painter.setPen(QColor(80, 80, 80));
    painter.drawText(4, marginTop + 8, QString::number(maxCount));
    painter.drawText(14, baseline, "0");
    painter.drawText(marginLeft, height - 8, "0");
    painter.drawText(marginLeft + plotW / 2 - 12, height - 8, "128");
    painter.drawText(marginLeft + plotW - 24, height - 8, "255");

    if (maxCount <= 0) {
        return canvas;
    }

    const double binStep = static_cast<double>(plotW) / 256.0;
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(46, 134, 171));

    for (int i = 0; i < 256; ++i) {
        const int count = bins[i];
        if (count <= 0) {
            continue;
        }
        int barHeight = qRound(static_cast<double>(plotH) * static_cast<double>(count) / static_cast<double>(maxCount));
        barHeight = qBound(1, barHeight, plotH);

        const int xLeft = marginLeft + qFloor(i * binStep);
        const int xRight = marginLeft + qFloor((i + 1) * binStep);
        const int barW = qMax(1, xRight - xLeft);
        const int yTop = baseline - barHeight;

        painter.drawRect(xLeft, yTop, barW, barHeight);
    }

    return canvas;
}