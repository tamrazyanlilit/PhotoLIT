#ifndef IMAGECANVAS_H
#define IMAGECANVAS_H

#include <QWidget>
#include <QPixmap>
#include <QMouseEvent>
#include <QString>
#include <QVector>

class ImageCanvas : public QWidget
{
    Q_OBJECT

public:
    ImageCanvas(QWidget *parent = nullptr);

    QString getFilePath() const;
    QSize getOriginalSize() const;
    QSize getCurrentSize() const;

    void loadImage(const QString &filePath);
    void clearImage();

    bool saveImage();
    bool saveImageAs(const QString &path);

    void resetImage();
    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;

    void rotateLeft();
    void rotateRight();
    void rotate180();

    void flipH();
    void flipV();

    void resizeImage(int w,int h, bool aspRatio);

    void setZoom(int percentage);
    int getZoom() const;
    //void selectImage();
    //void cropImage();

    void applyGrayscale();
    void applyInvert();
    void applySepia();
    void applyPixelate(int blockSize);

    void beginAdjustment();
    void applyAdjustments(int brightness, int contrast, int saturation, int temperature);
    void commitAdjustment();

    bool isEmpty() const;
signals:
    void openImageR();
    void historyAvChanged(bool canUndo, bool canRedo);
    void imageAvChanged(bool imageIsAv);
protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
private:
    QPixmap originalImage;
    QPixmap currentImage;
    QString filePath;

    QVector<QPixmap> imageHistory;
    int historyIndex = -1;
    void saveHistory();

    QPixmap adjustmentBase;
    bool adjustmentActive = false;
    void updateHAv();

    int zoomPercentage = 100;
};

#endif // IMAGECANVAS_H
