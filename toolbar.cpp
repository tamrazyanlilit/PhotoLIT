#include "toolbar.h"

#include <QToolButton>
#include <QButtonGroup>
#include <QVBoxLayout>
#include <QLabel>
#include <QStyle>
#include <QSize>
#include <QIcon>

ToolBar::ToolBar(QWidget* parent)
    : QWidget(parent)
{
    setFixedWidth(68);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 10, 6, 10);
    layout->setSpacing(8);

    buttonGroup = new QButtonGroup(this);
    buttonGroup->setExclusive(true);

    QToolButton* rotateButton = new QToolButton(this);
    rotateButton->setCheckable(true);
    rotateButton->setIcon(QIcon(":/icons/rotate.svg"));
    rotateButton->setIconSize(QSize(25, 25));
    rotateButton->setFixedSize(52, 52);
    rotateButton->setToolTip("Rotate");
    layout->addWidget(rotateButton);
    buttonGroup->addButton(rotateButton, static_cast<int>(EditingTool::Rotate));

    QToolButton* flipButton = new QToolButton(this);
    flipButton->setCheckable(true);
    flipButton->setIcon(QIcon(":/icons/flip.svg"));
    flipButton->setIconSize(QSize(25, 25));
    flipButton->setFixedSize(52, 52);
    flipButton->setToolTip("Flip");
    layout->addWidget(flipButton);
    buttonGroup->addButton(flipButton, static_cast<int>(EditingTool::Flip));

    QToolButton* resizeButton = new QToolButton(this);
    resizeButton->setCheckable(true);
    resizeButton->setIcon(QIcon(":/icons/resize.svg"));
    resizeButton->setIconSize(QSize(25, 25));
    resizeButton->setFixedSize(52, 52);
    resizeButton->setToolTip("Resize");
    layout->addWidget(resizeButton);
    buttonGroup->addButton(resizeButton, static_cast<int>(EditingTool::Resize));

    QToolButton* adjustButton = new QToolButton(this);
    adjustButton->setCheckable(true);
    adjustButton->setIcon(QIcon(":/icons/adjust.svg"));
    adjustButton->setIconSize(QSize(25, 25));
    adjustButton->setFixedSize(52, 52);
    adjustButton->setToolTip("Adjust");
    layout->addWidget(adjustButton);
    buttonGroup->addButton(adjustButton, static_cast<int>(EditingTool::Adjust));

    QToolButton* grayscaleButton = new QToolButton(this);
    grayscaleButton->setCheckable(true);
    grayscaleButton->setIcon(QIcon(":/icons/grayscale.svg"));
    grayscaleButton->setIconSize(QSize(25, 25));
    grayscaleButton->setFixedSize(52, 52);
    grayscaleButton->setToolTip("Grayscale");
    layout->addWidget(grayscaleButton);
    buttonGroup->addButton(grayscaleButton, static_cast<int>(EditingTool::Grayscale));

    QToolButton* invertButton = new QToolButton(this);
    invertButton->setCheckable(true);
    invertButton->setIcon(QIcon(":/icons/invert.svg"));
    invertButton->setIconSize(QSize(25, 25));
    invertButton->setFixedSize(52, 52);
    invertButton->setToolTip("Invert");
    layout->addWidget(invertButton);
    buttonGroup->addButton(invertButton, static_cast<int>(EditingTool::Invert));

    QToolButton* sepiaButton = new QToolButton(this);
    sepiaButton->setCheckable(true);
    sepiaButton->setIcon(QIcon(":/icons/sepia.svg"));
    sepiaButton->setIconSize(QSize(25, 25));
    sepiaButton->setFixedSize(52, 52);
    sepiaButton->setToolTip("Sepia");
    layout->addWidget(sepiaButton);
    buttonGroup->addButton(sepiaButton, static_cast<int>(EditingTool::Sepia));

    QToolButton* pixelateButton = new QToolButton(this);
    pixelateButton->setCheckable(true);
    pixelateButton->setIcon(QIcon(":/icons/pixelate.svg"));
    pixelateButton->setIconSize(QSize(25, 25));
    pixelateButton->setFixedSize(52, 52);
    pixelateButton->setToolTip("Pixelate");
    layout->addWidget(pixelateButton);
    buttonGroup->addButton(pixelateButton, static_cast<int>(EditingTool::Pixelate));

    // QToolButton* cropButton = new QToolButton(this);
    // cropButton->setCheckable(true);
    // cropButton->setText("Crop");
    // layout->addWidget(cropButton);
    // buttonGroup->addButton(cropButton, static_cast<int>(EditingTool::Crop));

    // QToolButton* selectButton = new QToolButton(this);
    // selectButton->setCheckable(true);
    // selectButton->setText("Select");
    // layout->addWidget(selectButton);
    // buttonGroup->addButton(selectButton, static_cast<int>(EditingTool::Select));

    // layout->addStretch();

    // QLabel* moreTools = new QLabel("More");
    // QToolButton* moreToolsButton = new QToolButton(this);
    // moreToolsButton->setText(">>");
    // layout->addWidget(moreTools);
    // layout->addWidget(moreToolsButton);

    connect(buttonGroup, &QButtonGroup::idClicked,
            this, [this](int id)
            {
                emit toolSelected(static_cast<EditingTool>(id));
            });
}