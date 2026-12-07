#ifndef IMAGEINFO_H
#define IMAGEINFO_H

#include <QDialog>
#include <QString>
#include <QSize>

class ImageInfo : public QDialog
{
    Q_OBJECT
public:
    ImageInfo(const QString& filePath, const QSize& originalSize, const QSize& currentSize, QWidget* p = nullptr);
};

#endif // IMAGEINFO_H
