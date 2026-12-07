#include "imageinfo.h"
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileInfo>
#include <QImageReader>
#include <QImage>

ImageInfo::ImageInfo(const QString& filePath,
                     const QSize& originalSize,
                     const QSize& currentSize,
                     QWidget* p)
    : QDialog(p)
{
    setWindowTitle("Image Information");
    resize(400, 300);

    QLabel* fNameL = new QLabel("File name");
    QLabel* fSizeL = new QLabel("File size");
    QLabel* fFormatL = new QLabel("File format");
    QLabel* currDimL = new QLabel("Current dimensions");
    QLabel* origDimL = new QLabel("Original dimensions");
    QLabel* colorDepthL = new QLabel("Color Depth");


    QFileInfo fileInfo(filePath);
    QImageReader reader(filePath);
    QImage image = reader.read();

    QLabel* fName = new QLabel;
    fName->setAlignment(Qt::AlignRight);
    fName->setText(fileInfo.fileName());

    QLabel* fSize = new QLabel;
    fSize->setAlignment(Qt::AlignRight);
    double sizeKB = fileInfo.size() / 1024.0;
    fSize->setText(QString::number(sizeKB, 'f', 2) + " KB");

    QLabel* fFormat = new QLabel;
    fFormat->setAlignment(Qt::AlignRight);
    fFormat->setText(fileInfo.suffix().toUpper());

    QLabel* currDim = new QLabel;
    currDim->setAlignment(Qt::AlignRight);
    currDim->setText(QString::number(currentSize.width()) + " × " + QString::number(currentSize.height()) + " px");

    QLabel* origDim = new QLabel;
    origDim->setAlignment(Qt::AlignRight);
    origDim->setText(QString::number(originalSize.width()) + " × " + QString::number(originalSize.height()) + " px");

    QLabel* colorDepth = new QLabel;
    colorDepth->setAlignment(Qt::AlignRight);
    if (!image.isNull()){
        colorDepth->setText(QString::number(image.depth()) + " bits");
    }
    else{
        colorDepth->setText("Unavailable");
    }


    QVBoxLayout* mainLyt = new QVBoxLayout(this);

    QHBoxLayout* nameLyt = new QHBoxLayout;
    QHBoxLayout* sizeLyt = new QHBoxLayout;
    QHBoxLayout* formatLyt = new QHBoxLayout;
    QHBoxLayout* currDimLyt = new QHBoxLayout;
    QHBoxLayout* origDimLyt = new QHBoxLayout;
    QHBoxLayout* colorDepthLyt = new QHBoxLayout;

    QPushButton* closeB = new QPushButton("Close");

    nameLyt->addWidget(fNameL);
    nameLyt->addWidget(fName);
    sizeLyt->addWidget(fSizeL);
    sizeLyt->addWidget(fSize);
    formatLyt->addWidget(fFormatL);
    formatLyt->addWidget(fFormat);
    currDimLyt->addWidget(currDimL);
    currDimLyt->addWidget(currDim);
    origDimLyt->addWidget(origDimL);
    origDimLyt->addWidget(origDim);
    colorDepthLyt->addWidget(colorDepthL);
    colorDepthLyt->addWidget(colorDepth);

    mainLyt->addLayout(nameLyt);
    mainLyt->addLayout(sizeLyt);
    mainLyt->addLayout(formatLyt);
    mainLyt->addLayout(currDimLyt);
    mainLyt->addLayout(origDimLyt);
    mainLyt->addLayout(colorDepthLyt);
    mainLyt->addWidget(closeB);


    connect(closeB, &QPushButton::clicked, this, &QDialog::accept);

}
