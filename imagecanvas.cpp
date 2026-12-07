#include "imagecanvas.h"
#include <QPainter>
#include <QTransform>
#include <QImage>
#include <QColor>
#include <QFileInfo>

ImageCanvas::ImageCanvas(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}
void ImageCanvas::loadImage(const QString &path)
{
    filePath = path;
    originalImage.load(path);
    currentImage = originalImage;

    imageHistory.clear();
    historyIndex = -1;
    if(!currentImage.isNull())
    {
        saveHistory();
    }
    else
    {
        filePath.clear();
        updateHAv();
    }
    emit imageAvChanged(!currentImage.isNull());
    update();
}
QString ImageCanvas::getFilePath() const
{
    return filePath;
}
QSize ImageCanvas::getOriginalSize() const
{
    return originalImage.size();
}
QSize ImageCanvas::getCurrentSize() const
{
    return currentImage.size();
}
void ImageCanvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor(41, 41, 41));

    if (currentImage.isNull())
    {
        painter.setPen(QColor(170, 170, 170));
        painter.drawText(rect(), Qt::AlignCenter, "Choose an image\nClick to browse your files");
    }
    else
    {
        QSize fittedSize = currentImage.size();
        fittedSize.scale(size(), Qt::KeepAspectRatio);
        QSize zoomedSize(fittedSize.width() * zoomPercentage / 100,
                         fittedSize.height() * zoomPercentage / 100);

        QPixmap scaledImage = currentImage.scaled(zoomedSize,
                              Qt::KeepAspectRatio, Qt::SmoothTransformation);

        painter.drawPixmap((width() - scaledImage.width()) / 2,
                           (height() - scaledImage.height()) / 2, scaledImage);
    }
}
void ImageCanvas::mousePressEvent(QMouseEvent *event)
{
    if (currentImage.isNull())
    {
        emit openImageR();
    }
    QWidget::mousePressEvent(event);
}
void ImageCanvas::clearImage()
{
    originalImage = QPixmap();
    currentImage = QPixmap();
    filePath.clear();
    imageHistory.clear();
    historyIndex = -1;
    update();
    updateHAv();
    emit imageAvChanged(false);
}
void ImageCanvas::rotateRight(){
    if (currentImage.isNull()) return;
    QTransform t;
    t.rotate(90);
    currentImage = currentImage.transformed(t);
    saveHistory();
    update();
}
void ImageCanvas::rotateLeft(){
    if (currentImage.isNull()) return;
    QTransform t;
    t.rotate(-90);
    currentImage = currentImage.transformed(t);
    saveHistory();
    update();
}
void ImageCanvas::rotate180(){
    if (currentImage.isNull()) return;
    QTransform t;
    t.rotate(180);
    currentImage = currentImage.transformed(t);
    saveHistory();
    update();
}
void ImageCanvas::flipH(){
    if (currentImage.isNull()) return;

    QTransform t;
    t.scale(-1, 1);
    currentImage = currentImage.transformed(t);
    saveHistory();
    update();
}
void ImageCanvas::flipV(){
    if (currentImage.isNull()) return;

    QTransform t;
    t.scale(1, -1);
    currentImage = currentImage.transformed(t);
    saveHistory();
    update();
}
void ImageCanvas::resizeImage(int w,int h, bool keepAspRatio){
    if (currentImage.isNull() || w <= 0 || h <= 0) return;
    if(!keepAspRatio){
        currentImage = currentImage.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        saveHistory();
        update();
        return;
    }
    currentImage = currentImage.scaled(w, h, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    saveHistory();
    update();
}
void ImageCanvas::resetImage()
{
    if (originalImage.isNull()) return;

    currentImage = originalImage;

    imageHistory.clear();
    historyIndex = -1;

    saveHistory();
    update();
}
bool ImageCanvas::isEmpty() const
{
    return currentImage.isNull();
}
void ImageCanvas::saveHistory()
{
    while(imageHistory.size() > historyIndex + 1){
        imageHistory.removeLast();
    }
    imageHistory.append(currentImage);
    historyIndex++;

    updateHAv();
}
bool ImageCanvas::canUndo() const
{
    return historyIndex > 0;
}

bool ImageCanvas::canRedo() const
{
    return historyIndex < imageHistory.size() - 1;
}
void ImageCanvas::undo()
{
    if(!canUndo()) return;
    historyIndex--;
    currentImage = imageHistory[historyIndex];
    update();
    updateHAv();
}
void ImageCanvas::redo()
{
    if(!canRedo()) return;
    historyIndex++;
    currentImage = imageHistory[historyIndex];
    update();
    updateHAv();
}
void ImageCanvas::updateHAv()
{
    emit historyAvChanged(canUndo(), canRedo());
}
void ImageCanvas::setZoom(int percentage)
{
    zoomPercentage = qBound(25, percentage, 150);
    update();
}

int ImageCanvas::getZoom() const
{
    return zoomPercentage;
}

void ImageCanvas::applyGrayscale()
{
    if (currentImage.isNull()) return;
    QImage image = currentImage.toImage();
    image = image.convertToFormat(QImage::Format_Grayscale8);
    currentImage = QPixmap::fromImage(image);
    saveHistory();
    update();
}
void ImageCanvas::applyInvert()
{
    if (currentImage.isNull()) return;
    QImage image = currentImage.toImage();
    image.invertPixels();
    currentImage = QPixmap::fromImage(image);
    saveHistory();
    update();
}
void ImageCanvas::applySepia()
{
    if (currentImage.isNull()) return;
    QImage image = currentImage.toImage();
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            QColor pixel = image.pixelColor(x, y);
            int red = pixel.red();
            int green = pixel.green();
            int blue = pixel.blue();

            int newRed = qMin(255, int(0.393 * red + 0.769 * green + 0.189 * blue));
            int newGreen = qMin(255, int(0.349 * red + 0.686 * green + 0.168 * blue));
            int newBlue = qMin(255, int(0.272 * red + 0.534 * green + 0.131 * blue));

            pixel.setRed(newRed);
            pixel.setGreen(newGreen);
            pixel.setBlue(newBlue);
            image.setPixelColor(x, y, pixel);
        }
    }
    currentImage = QPixmap::fromImage(image);
    saveHistory();
    update();
}
void ImageCanvas::applyPixelate(int blockSize)
{
    if (currentImage.isNull()) return;
    if (blockSize < 2) return;

    QImage image = currentImage.toImage();
    QSize smallSize(qMax(1, image.width() / blockSize), qMax(1, image.height() / blockSize));
    QImage smallImage = image.scaled(smallSize, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    QImage pixelatedImage = smallImage.scaled(image.size(), Qt::IgnoreAspectRatio, Qt::FastTransformation);

    currentImage = QPixmap::fromImage(pixelatedImage);
    saveHistory();
    update();
}
void ImageCanvas::beginAdjustment()
{
    if (currentImage.isNull()) return;

    adjustmentBase = currentImage;
    adjustmentActive = true;
}
void ImageCanvas::applyAdjustments(int brightness, int contrast, int saturation, int temperature)
{
    if (currentImage.isNull() || !adjustmentActive) return;
    QImage image = adjustmentBase.toImage();

    double contrastFactor = (259.0 * (contrast + 255)) / (255.0 * (259 - contrast));
    double saturationFactor = 1.0 + saturation / 100.0;

    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            QColor pixel = image.pixelColor(x, y);

            double red = pixel.red() + brightness;
            double green = pixel.green() + brightness;
            double blue = pixel.blue() + brightness;

            red = contrastFactor * (red - 128) + 128;
            green = contrastFactor * (green - 128) + 128;
            blue = contrastFactor * (blue - 128) + 128;

            double gray = 0.299 * red + 0.587 * green + 0.114 * blue;

            red = gray + saturationFactor * (red - gray);
            green = gray + saturationFactor * (green - gray);
            blue = gray + saturationFactor * (blue - gray);

            red += temperature;
            blue -= temperature;

            pixel.setRed(qBound(0, int(red), 255));
            pixel.setGreen(qBound(0, int(green), 255));
            pixel.setBlue(qBound(0, int(blue), 255));

            image.setPixelColor(x, y, pixel);
        }
    }
    currentImage = QPixmap::fromImage(image);
    update();
}
void ImageCanvas::commitAdjustment()
{
    if (!adjustmentActive) return;

    if (currentImage.toImage() != adjustmentBase.toImage())
    {
        saveHistory();
    }

    adjustmentBase = QPixmap();
    adjustmentActive = false;
}

bool ImageCanvas::saveImage()
{
    if (currentImage.isNull() || filePath.isEmpty()) return false;

    return currentImage.save(filePath);
}

bool ImageCanvas::saveImageAs(const QString &path)
{
    if (currentImage.isNull() || path.isEmpty()) return false;
    if (!currentImage.save(path)) return false;

    filePath = path;
    return true;
}
