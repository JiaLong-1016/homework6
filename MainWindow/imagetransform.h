#ifndef IMAGETRANSFORM_H
#define IMAGETRANSFORM_H

#include <QCheckBox>
#include <QDial>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QSpacerItem>
#include <QVBoxLayout>
#include <QWidget>

class ImageTransform : public QWidget
{
    Q_OBJECT

public:
    explicit ImageTransform(QWidget *parent = nullptr);
    ~ImageTransform() override = default;

    QLabel *inWin = nullptr;
    QGroupBox *mirrorGroup = nullptr;
    QCheckBox *hCheckBox = nullptr;
    QCheckBox *vCheckBox = nullptr;
    QPushButton *mirrorButton = nullptr;
    QDial *rotateDial = nullptr;
    QSpacerItem *vSpacer = nullptr;
    QHBoxLayout *mainLayout = nullptr;
    QVBoxLayout *groupLayout = nullptr;
    QVBoxLayout *leftLayout = nullptr;

    QImage srcImg;
    QImage dstImg;

private slots:
    void mirroredImage();
    void rotatedImage();
};

#endif // IMAGETRANSFORM_H