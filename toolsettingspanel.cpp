#include "toolsettingspanel.h"

#include <QStackedWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QCheckBox>
#include <QSlider>
#include <QGroupBox>

ToolSettingsPanel::ToolSettingsPanel(QWidget* parent)
    : QWidget(parent)
{
    setFixedWidth(240);
    panelTitle = new QLabel("Workspace", this);
    panelTitle->setObjectName("panelTitle");

    panelDescription = new QLabel("Choose a tool to get started.", this);
    panelDescription->setObjectName("panelDescription");

    toolSettingsPages = new QStackedWidget(this);
    toolSettingsPages->setObjectName("toolSettingsPages");

    QWidget* welcomePage = new QWidget;
    QVBoxLayout* welcomeLayout = new QVBoxLayout(welcomePage);
    QLabel* welcomeLabel = new QLabel("Select a tool to view its settings.");
    welcomeLabel->setWordWrap(true);
    welcomeLabel->setAlignment(Qt::AlignCenter);

    welcomeLayout->addWidget(welcomeLabel);


    QWidget* rotatePage = new QWidget;
    QVBoxLayout* rotateLyt = new QVBoxLayout(rotatePage);

    rotateLyt->setSpacing(14);
    rotateLyt->setContentsMargins(5, 20, 5, 5);

    QPushButton* rotateLeftB = new QPushButton("↶   Rotate Left");
    QPushButton* rotateRightB = new QPushButton("↷   Rotate Right");
    QPushButton* rotate180B = new QPushButton("↻   Rotate 180°");

    rotateLeftB->setMinimumHeight(55);
    rotateRightB->setMinimumHeight(55);
    rotate180B->setMinimumHeight(55);

    QString rotateButtonStyle = R"(
    QPushButton {
        background-color: #383838;
        color: #F2F2F2;
        border: 1px solid #555555;
        border-radius: 10px;
        padding: 10px;
        font-size: 15px;
        font-weight: bold;
        text-align: left;
    }

    QPushButton:hover {
        background-color: #4A4A4A;
        border-color: #888888;
    }

    QPushButton:pressed {
        background-color: #292929;
    }
)";
    rotateLeftB->setStyleSheet(rotateButtonStyle);
    rotateRightB->setStyleSheet(rotateButtonStyle);
    rotate180B->setStyleSheet(rotateButtonStyle);
    rotateLyt->addWidget(rotateLeftB);
    rotateLyt->addWidget(rotateRightB);
    rotateLyt->addWidget(rotate180B);
    rotateLyt->addStretch();


    QWidget* flipPage = new QWidget;
    QVBoxLayout* flipLyt = new QVBoxLayout(flipPage);

    flipLyt->setSpacing(14);
    flipLyt->setContentsMargins(5, 20, 5, 5);

    QPushButton* horizontalB = new QPushButton("↔   Flip Horizontal");
    QPushButton* verticalB = new QPushButton("↕   Flip Vertical");

    horizontalB->setMinimumHeight(55);
    verticalB->setMinimumHeight(55);

    horizontalB->setStyleSheet(rotateButtonStyle);
    verticalB->setStyleSheet(rotateButtonStyle);

    flipLyt->addWidget(horizontalB);
    flipLyt->addWidget(verticalB);
    flipLyt->addStretch();


    QWidget* resizePage = new QWidget;
    QVBoxLayout* resizeLyt = new QVBoxLayout(resizePage);
    widthInput = new QSpinBox;
    widthInput->setRange(1, 10000);
    heightInput = new QSpinBox;
    heightInput->setRange(1, 10000);
    keepAspectRatio = new QCheckBox("Keep aspect ratio");
    resizeLyt->setSpacing(16);
    resizeLyt->setContentsMargins(5, 20, 5, 5);

    QLabel* widthLabel = new QLabel("Width (px)");
    QLabel* heightLabel = new QLabel("Height (px)");

    resizeLyt->addWidget(widthLabel);
    resizeLyt->addWidget(widthInput);
    resizeLyt->addWidget(heightLabel);
    resizeLyt->addWidget(heightInput);
    resizeLyt->addSpacing(5);
    resizeLyt->addWidget(keepAspectRatio);

    QPushButton* applyResizeB = new QPushButton("Apply");
    applyResizeB->setMinimumHeight(45);

    resizeLyt->addStretch();
    resizeLyt->addWidget(applyResizeB);
    widthLabel->setStyleSheet(R"(
    color: #EAEAEA;
    font-size: 13px;
    font-weight: bold;
)");

    heightLabel->setStyleSheet(R"(
    color: #EAEAEA;
    font-size: 13px;
    font-weight: bold;
)");

    QString spinBoxStyle = R"(
    QSpinBox {
        background-color: #383838;
        color: #F2F2F2;
        border: 1px solid #555555;
        border-radius: 8px;
        padding: 8px;
        min-height: 25px;
    }

    QSpinBox:focus {
        border: 1px solid #999999;
    }
)";

    widthInput->setStyleSheet(spinBoxStyle);
    heightInput->setStyleSheet(spinBoxStyle);

    keepAspectRatio->setStyleSheet(R"(
    QCheckBox {
        color: #EAEAEA;
        spacing: 8px;
        font-size: 13px;
    }

    QCheckBox::indicator {
        width: 17px;
        height: 17px;
    }
)");

    applyResizeB->setStyleSheet(R"(
    QPushButton {
        background-color: #555555;
        color: #FFFFFF;
        border: 1px solid #777777;
        border-radius: 9px;
        padding: 9px;
        font-size: 14px;
        font-weight: bold;
    }

    QPushButton:hover {
        background-color: #686868;
    }

    QPushButton:pressed {
        background-color: #292929;
    }


)");

    // QWidget* cropPage = new QWidget;
    // QWidget* selectPage = new QWidget;

    QWidget* adjustPage = new QWidget;
    QVBoxLayout* adjustLayout = new QVBoxLayout(adjustPage);

    QLabel* brightnessTitle = new QLabel("Brightness");
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(-100, 100);
    brightnessSlider->setValue(0);
    brightnessValue = new QLabel("0");

    QHBoxLayout* brightnessLayout = new QHBoxLayout;
    brightnessLayout->addWidget(brightnessSlider);
    brightnessLayout->addWidget(brightnessValue);

    adjustLayout->addWidget(brightnessTitle);
    adjustLayout->addLayout(brightnessLayout);


    QLabel* contrastTitle = new QLabel("Contrast");
    contrastSlider = new QSlider(Qt::Horizontal);
    contrastSlider->setRange(-100, 100);
    contrastSlider->setValue(0);
    contrastValue = new QLabel("0");

    QHBoxLayout* contrastLayout = new QHBoxLayout;
    contrastLayout->addWidget(contrastSlider);
    contrastLayout->addWidget(contrastValue);

    adjustLayout->addWidget(contrastTitle);
    adjustLayout->addLayout(contrastLayout);


    QLabel* saturationTitle = new QLabel("Saturation");
    saturationSlider = new QSlider(Qt::Horizontal);
    saturationSlider->setRange(-100, 100);
    saturationSlider->setValue(0);
    saturationValue = new QLabel("0");

    QHBoxLayout* saturationLayout = new QHBoxLayout;
    saturationLayout->addWidget(saturationSlider);
    saturationLayout->addWidget(saturationValue);

    adjustLayout->addWidget(saturationTitle);
    adjustLayout->addLayout(saturationLayout);


    QLabel* temperatureTitle = new QLabel("Temperature");
    temperatureSlider = new QSlider(Qt::Horizontal);
    temperatureSlider->setRange(-100, 100);
    temperatureSlider->setValue(0);
    temperatureValue = new QLabel("0");

    QHBoxLayout* temperatureLayout = new QHBoxLayout;
    temperatureLayout->addWidget(temperatureSlider);
    temperatureLayout->addWidget(temperatureValue);

    adjustLayout->addWidget(temperatureTitle);
    adjustLayout->addLayout(temperatureLayout);


    QPushButton* resetAdjustmentsB = new QPushButton("Reset");
    adjustLayout->addStretch();
    adjustLayout->addWidget(resetAdjustmentsB);

    QString sliderStyle = R"(
    QSlider::groove:horizontal {
        height: 5px;
        background: #555555;
        border-radius: 2px;
    }

    QSlider::sub-page:horizontal {
        background: #AAAAAA;
        border-radius: 2px;
    }

    QSlider::add-page:horizontal {
        background: #555555;
        border-radius: 2px;
    }

    QSlider::handle:horizontal {
        background: #EEEEEE;
        border: 1px solid #999999;
        width: 15px;
        height: 15px;
        margin: -6px 0;
        border-radius: 8px;
    }

    QSlider::handle:horizontal:hover {
        background: #FFFFFF;
        border: 1px solid #BBBBBB;
    }
QSlider:disabled {
    opacity: 0.4;
}

QSlider::handle:disabled {
    background: #777777;
    border: 1px solid #666666;
}

QSlider::sub-page:disabled {
    background: #444444;
}
)";
    setImageAv(false);

    brightnessSlider->setStyleSheet(sliderStyle);
    contrastSlider->setStyleSheet(sliderStyle);
    saturationSlider->setStyleSheet(sliderStyle);
    temperatureSlider->setStyleSheet(sliderStyle);

    QWidget* grayscalePage = new QWidget;
    QVBoxLayout* grayscaleLayout = new QVBoxLayout(grayscalePage);

    grayscaleLayout->setContentsMargins(5, 20, 5, 5);
    grayscaleLayout->setSpacing(18);

    QLabel* grayscaleDescription = new QLabel(
        "Remove all colors from your image and transform it into a range of gray tones."
        );
    grayscaleDescription->setWordWrap(true);
    grayscaleDescription->setAlignment(Qt::AlignCenter);
    grayscaleDescription->setStyleSheet(R"(
    QLabel {
        background-color: #383838;
        color: #EAEAEA;
        border: 1px solid #555555;
        border-radius: 10px;
        padding: 18px 12px;
        font-size: 13px;
    }
)");

    QPushButton* applyGrayscaleB = new QPushButton("Apply");

    applyGrayscaleB->setMinimumHeight(50);
    applyGrayscaleB->setStyleSheet(rotateButtonStyle + "\nQPushButton { text-align: center; }");

    grayscaleLayout->addWidget(grayscaleDescription);
    grayscaleLayout->addWidget(applyGrayscaleB);


    QWidget* invertPage = new QWidget;
    QVBoxLayout* invertLayout = new QVBoxLayout(invertPage);

    invertLayout->setContentsMargins(5, 20, 5, 5);
    invertLayout->setSpacing(18);

    QLabel* invertDescription = new QLabel(
        "Reverse the colors of your image to create a negative effect."
        );
    invertDescription->setWordWrap(true);
    invertDescription->setAlignment(Qt::AlignCenter);
    invertDescription->setStyleSheet(R"(
    QLabel {
        background-color: #383838;
        color: #EAEAEA;
        border: 1px solid #555555;
        border-radius: 10px;
        padding: 18px 12px;
        font-size: 13px;
    }
)");

    QPushButton* applyInvertB = new QPushButton("Apply");

    applyInvertB->setMinimumHeight(50);
    applyInvertB->setStyleSheet(rotateButtonStyle + "\nQPushButton { text-align: center; }");

    invertLayout->addWidget(invertDescription);
    invertLayout->addWidget(applyInvertB);


    QWidget* sepiaPage = new QWidget;
    QVBoxLayout* sepiaLayout = new QVBoxLayout(sepiaPage);

    sepiaLayout->setContentsMargins(5, 20, 5, 5);
    sepiaLayout->setSpacing(18);

    QLabel* sepiaDescription = new QLabel(
        "Give your image a warm, vintage appearance with classic sepia tones."
        );
    sepiaDescription->setWordWrap(true);
    sepiaDescription->setAlignment(Qt::AlignCenter);
    sepiaDescription->setStyleSheet(R"(
    QLabel {
        background-color: #383838;
        color: #EAEAEA;
        border: 1px solid #555555;
        border-radius: 10px;
        padding: 18px 12px;
        font-size: 13px;
    }
)");

    QPushButton* applySepiaB = new QPushButton("Apply");

    applySepiaB->setMinimumHeight(50);
    applySepiaB->setStyleSheet(rotateButtonStyle + "\nQPushButton { text-align: center; }");

    sepiaLayout->addWidget(sepiaDescription);
    sepiaLayout->addWidget(applySepiaB);

    QWidget* pixelatePage = new QWidget;
    QVBoxLayout* pixelateLayout = new QVBoxLayout(pixelatePage);

    pixelateLayout->setContentsMargins(5, 20, 5, 5);
    pixelateLayout->setSpacing(12);

    QLabel* pixelateDescription = new QLabel(
        "Create a pixelated effect by reducing the detail of your image."
        );
    pixelateDescription->setWordWrap(true);
    pixelateDescription->setAlignment(Qt::AlignCenter);
    pixelateDescription->setStyleSheet(R"(
    QLabel {
        background-color: #383838;
        color: #EAEAEA;
        border: 1px solid #555555;
        border-radius: 10px;
        padding: 18px 12px;
        font-size: 13px;
    }
)");

    QLabel* pixelSizeLabel = new QLabel("Pixel size");
    pixelSizeLabel->setStyleSheet(R"(
    color: #EAEAEA;
    font-size: 13px;
    font-weight: bold;
)");

    pixelateSize = new QSpinBox;
    pixelateSize->setRange(2, 30);
    pixelateSize->setValue(10);
    pixelateSize->setStyleSheet(spinBoxStyle);

    QPushButton* applyPixelateB = new QPushButton("Apply");
    applyPixelateB->setMinimumHeight(50);
    applyPixelateB->setStyleSheet(
        rotateButtonStyle + "\nQPushButton { text-align: center; }"
        );

    pixelateLayout->addWidget(pixelateDescription);
    pixelateLayout->addSpacing(10);
    pixelateLayout->addWidget(pixelSizeLabel);
    pixelateLayout->addWidget(pixelateSize);
    pixelateLayout->addStretch();
    pixelateLayout->addWidget(applyPixelateB);



    toolSettingsPages->addWidget(welcomePage);
    toolSettingsPages->addWidget(rotatePage);
    toolSettingsPages->addWidget(flipPage);
    toolSettingsPages->addWidget(resizePage);
    toolSettingsPages->addWidget(adjustPage);
    toolSettingsPages->addWidget(grayscalePage);
    toolSettingsPages->addWidget(invertPage);
    toolSettingsPages->addWidget(sepiaPage);
    toolSettingsPages->addWidget(pixelatePage);


    //toolSettingsPages->addWidget(cropPage);
    //toolSettingsPages->addWidget(selectPage);

    toolSettingsPages->setCurrentWidget(welcomePage);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 20, 15, 15);
    mainLayout->setSpacing(12);
    mainLayout->addWidget(panelTitle);
    mainLayout->addWidget(panelDescription);
    mainLayout->addWidget(toolSettingsPages);

    connect(rotateLeftB, &QPushButton::clicked, this, &ToolSettingsPanel::rotateLeftR);
    connect(rotateRightB, &QPushButton::clicked, this, &ToolSettingsPanel::rotateRightR);
    connect(rotate180B, &QPushButton::clicked, this, &ToolSettingsPanel::rotate180R);
    connect(horizontalB, &QPushButton::clicked, this, &ToolSettingsPanel::flipHorizontalR);
    connect(verticalB, &QPushButton::clicked, this, &ToolSettingsPanel::flipVerticalR);
    connect(applyResizeB, &QPushButton::clicked, this, [this]()
        {
            emit resizeR(widthInput->value(), heightInput->value(), keepAspectRatio->isChecked());
        });
    connect(brightnessSlider, &QSlider::valueChanged, brightnessValue, QOverload<int>::of(&QLabel::setNum));
    connect(contrastSlider, &QSlider::valueChanged, contrastValue, QOverload<int>::of(&QLabel::setNum));
    connect(saturationSlider, &QSlider::valueChanged, saturationValue, QOverload<int>::of(&QLabel::setNum));
    connect(temperatureSlider, &QSlider::valueChanged, temperatureValue, QOverload<int>::of(&QLabel::setNum));
    connect(resetAdjustmentsB, &QPushButton::clicked, this, [this]()
            {
                brightnessSlider->setValue(0);
                contrastSlider->setValue(0);
                saturationSlider->setValue(0);
                temperatureSlider->setValue(0);
            });
    connect(brightnessSlider, &QSlider::valueChanged, this, [this]()
            {
                emit adjustR(
                    brightnessSlider->value(),
                    contrastSlider->value(),
                    saturationSlider->value(),
                    temperatureSlider->value()
                    );
            });
    connect(contrastSlider, &QSlider::valueChanged, this, [this]()
            {
                emit adjustR(
                    brightnessSlider->value(),
                    contrastSlider->value(),
                    saturationSlider->value(),
                    temperatureSlider->value()
                    );
            });
    connect(saturationSlider, &QSlider::valueChanged, this, [this]()
            {
                emit adjustR(
                    brightnessSlider->value(),
                    contrastSlider->value(),
                    saturationSlider->value(),
                    temperatureSlider->value()
                    );
            });
    connect(temperatureSlider, &QSlider::valueChanged, this, [this]()
            {
                emit adjustR(
                    brightnessSlider->value(),
                    contrastSlider->value(),
                    saturationSlider->value(),
                    temperatureSlider->value()
                    );
            });
    connect(applyGrayscaleB, &QPushButton::clicked, this, &ToolSettingsPanel::grayscaleR);
    connect(applyInvertB, &QPushButton::clicked, this, &ToolSettingsPanel::invertR);
    connect(applySepiaB, &QPushButton::clicked, this, &ToolSettingsPanel::sepiaR);
    connect(applyPixelateB, &QPushButton::clicked, this, [this]()
            {
                emit pixelateR(pixelateSize->value());
            });
}
void ToolSettingsPanel::openTool(EditingTool tool)
{
    switch (tool)
    {
    case EditingTool::Rotate:
        panelTitle->setText("Rotate");
        panelDescription->setText("Rotate your image \nby 90 or 180 degrees.");
        toolSettingsPages->setCurrentIndex(1);
        break;
    case EditingTool::Flip:
        panelTitle->setText("Flip");
        panelDescription->setText("Flip your image \nhorizontally or vertically.");
        toolSettingsPages->setCurrentIndex(2);
        break;
    case EditingTool::Resize:
        panelTitle->setText("Resize");
        panelDescription->setText("Change the dimensions \nof your image.");
        toolSettingsPages->setCurrentIndex(3);
        break;
    case EditingTool::Adjust:
        panelTitle->setText("Adjust");
        panelDescription->setText("Fine-tune brightness, contrast, \nsaturation and temperature.");
        toolSettingsPages->setCurrentIndex(4);
        break;

    case EditingTool::Grayscale:
        panelTitle->setText("Grayscale");
        panelDescription->setText("Convert your image \nto shades of gray.");
        toolSettingsPages->setCurrentIndex(5);
        break;

    case EditingTool::Invert:
        panelTitle->setText("Invert");
        panelDescription->setText("Invert the colors of your image.");
        toolSettingsPages->setCurrentIndex(6);
        break;

    case EditingTool::Sepia:
        panelTitle->setText("Sepia");
        panelDescription->setText("Give your image a warm, vintage \nappearance.");
        toolSettingsPages->setCurrentIndex(7);
        break;

    case EditingTool::Pixelate:
        panelTitle->setText("Pixelate");
        panelDescription->setText("Create a pixelated effect by \nreducing image detail.");
        toolSettingsPages->setCurrentIndex(8);
        break;
    }
    // case EditingTool::Crop:
    //     panelTitle->setText("Crop");
    //     toolSettingsPages->setCurrentIndex(4);
    //     break;
    // case EditingTool::Select:
    //     panelTitle->setText("Select");
    //     toolSettingsPages->setCurrentIndex(5);
    //     break;
    //}
}
void ToolSettingsPanel::resetAdjustments()
{
    brightnessSlider->setValue(0);
    contrastSlider->setValue(0);
    saturationSlider->setValue(0);
    temperatureSlider->setValue(0);
}
void ToolSettingsPanel::setImageAv(bool available)
{
    brightnessSlider->setEnabled(available);
    contrastSlider->setEnabled(available);
    saturationSlider->setEnabled(available);
    temperatureSlider->setEnabled(available);
}