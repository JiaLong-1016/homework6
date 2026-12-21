#ifndef IMAGETHRESHOLD_H
#define IMAGETHRESHOLD_H

#include <QImage>
#include <QWidget>

class QDial;
class QLabel;
class QSpinBox;

class ImageThreshold : public QWidget
{
    Q_OBJECT

public:
    explicit ImageThreshold(QWidget *parent = nullptr);
    void setSourceImage(const QImage &image);
    QImage srcImg;
    QImage dstImg;

private slots:
    void onThresholdChanged(int value);

private:
    void updateBinaryImage(int threshold);

    QLabel *previewLabel = nullptr;
    QSpinBox *thresholdSpinBox = nullptr;
    QDial *thresholdDial = nullptr;
    QLabel *resultLabel = nullptr;
};

#endif
