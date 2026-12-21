#include "imagethreshold.h"

#include <QDial>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QSpinBox>
#include <QVBoxLayout>

ImageThreshold::ImageThreshold(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("影像閥值處理"));
    resize(720, 480);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    QVBoxLayout *leftLayout = new QVBoxLayout();

    previewLabel = new QLabel(this);
    previewLabel->setFixedSize(140, 140);
    previewLabel->setScaledContents(true);
    previewLabel->setAlignment(Qt::AlignCenter);

    thresholdSpinBox = new QSpinBox(this);
    thresholdSpinBox->setRange(0, 255);
    thresholdSpinBox->setValue(100);
    thresholdSpinBox->setAlignment(Qt::AlignCenter);

    thresholdDial = new QDial(this);
    thresholdDial->setRange(0, 255);
    thresholdDial->setValue(100);
    thresholdDial->setNotchesVisible(true);

    leftLayout->addWidget(previewLabel);
    leftLayout->addWidget(thresholdSpinBox);
    leftLayout->addWidget(thresholdDial);
    leftLayout->addStretch();

    resultLabel = new QLabel(this);
    resultLabel->setMinimumSize(480, 360);
    resultLabel->setAlignment(Qt::AlignCenter);
    resultLabel->setStyleSheet("background-color: #222526;");

    mainLayout->addLayout(leftLayout);
    mainLayout->addWidget(resultLabel, 1);

    connect(thresholdDial, &QDial::valueChanged, thresholdSpinBox, &QSpinBox::setValue);
    connect(thresholdSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), thresholdDial, &QDial::setValue);
    connect(thresholdDial, &QDial::valueChanged, this, &ImageThreshold::onThresholdChanged);
}

void ImageThreshold::setSourceImage(const QImage &image)
{
    srcImg = image;
    if (srcImg.isNull()) {
        return;
    }

    previewLabel->setPixmap(QPixmap::fromImage(srcImg));
    updateBinaryImage(thresholdDial->value());
}

void ImageThreshold::onThresholdChanged(int value)
{
    if (srcImg.isNull()) {
        return;
    }
    updateBinaryImage(value);
}

void ImageThreshold::updateBinaryImage(int threshold)
{
    dstImg = QImage(srcImg.size(), QImage::Format_Mono);
    for (int j = 0; j < srcImg.height(); j++) {
        for (int i = 0; i < srcImg.width(); i++) {
            int tmpPix = (qGray(srcImg.pixel(i, j)) > threshold) ? 1 : 0;
            dstImg.setPixel(i, j, tmpPix);
        }
    }

    resultLabel->setPixmap(
        QPixmap::fromImage(dstImg).scaled(resultLabel->size(), Qt::KeepAspectRatio, Qt::FastTransformation)
        );
}
