#ifndef IMAGETRANSFORM_H
#define IMAGETRANSFORM_H

#include <QImage>
#include <QTransform>
#include <QVector>

class ImageTransform
{
public:
    static QImage mirrorHorizontal(const QImage &src);
    static QImage mirrorVertical(const QImage &src);
    static QImage mirrorBoth(const QImage &src);
    static QImage rotateByAngle(const QImage &src, qreal angle);
    static QImage toGrayscale(const QImage &src);

    static QVector<int> calcHist(const QImage &src);
    static QImage drawHistogram(const QVector<int> &bins, int width = 560, int height = 280);
};

#endif // IMAGETRANSFORM_H