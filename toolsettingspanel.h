#ifndef TOOLSETTINGSPANEL_H
#define TOOLSETTINGSPANEL_H

#include "editingtool.h"
#include <QWidget>

class QStackedWidget;
class QSpinBox;
class QCheckBox;
class QLabel;
class QSlider;

class ToolSettingsPanel : public QWidget
{
    Q_OBJECT
public:
    ToolSettingsPanel(QWidget* parent = nullptr);
    void openTool(EditingTool tool);
    void setImageAv(bool available);
    void resetAdjustments();
signals:
    void rotateLeftR();
    void rotateRightR();
    void rotate180R();
    void flipHorizontalR();
    void flipVerticalR();
    void resizeR(int w, int h, bool keepRatio);
    void adjustR(int brightness, int contrast, int saturation, int temperature);
    void grayscaleR();
    void invertR();
    void sepiaR();
    void pixelateR(int blockSize);
private:
    QStackedWidget* toolSettingsPages;
    QLabel* panelTitle;
    QLabel* panelDescription;

    QSpinBox* widthInput;
    QSpinBox* heightInput;
    QCheckBox* keepAspectRatio;

    QSlider* brightnessSlider;
    QSlider* contrastSlider;
    QSlider* saturationSlider;
    QSlider* temperatureSlider;

    QLabel* brightnessValue;
    QLabel* contrastValue;
    QLabel* saturationValue;
    QLabel* temperatureValue;

    QSpinBox* pixelateSize;
};

#endif // TOOLSETTINGSPANEL_H
