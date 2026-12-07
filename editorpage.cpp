#include "editorpage.h"
#include "toolsettingspanel.h"
#include "toolbar.h"
#include "imageinfo.h"
#include "imagecanvas.h"

#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QKeyEvent>
#include <QSlider>

EditorPage::EditorPage(QWidget* p)
    : QWidget(p)
{
    setFocusPolicy(Qt::StrongFocus);
    setObjectName("editorPage");

    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(8);

    toolBar = new ToolBar(this);
    toolBar->setObjectName("toolBar");
    mainLayout->addWidget(toolBar);

    QWidget* centerWorkspace = new QWidget(this);
    centerWorkspace->setObjectName("centerWorkspace");
    QVBoxLayout* centerLayout = new QVBoxLayout(centerWorkspace);

    QHBoxLayout* controlLayout = new QHBoxLayout;
    clearButton = new QPushButton("Clear all");
    clearButton->setEnabled(false);
    undoButton = new QPushButton("Undo");
    undoButton->setEnabled(false);
    redoButton = new QPushButton("Redo");
    redoButton->setEnabled(false);
    infoButton = new QPushButton("Info");
    infoButton->setEnabled(false);

    clearButton->setObjectName("clearButton");
    undoButton->setObjectName("undoButton");
    redoButton->setObjectName("redoButton");
    infoButton->setObjectName("infoButton");

    controlLayout->addWidget(clearButton);
    controlLayout->addStretch();
    controlLayout->addWidget(undoButton);
    controlLayout->addWidget(redoButton);
    controlLayout->addStretch();
    controlLayout->addWidget(infoButton);

    centerLayout->addLayout(controlLayout);

    imageCanvas = new ImageCanvas(centerWorkspace);
    centerLayout->addWidget(imageCanvas);

    zoomControls = new QWidget(centerWorkspace);
    QHBoxLayout* zoomLayout = new QHBoxLayout(zoomControls);

    zoomOutButton = new QPushButton("-");
    zoomSlider = new QSlider(Qt::Horizontal);
    zoomLabel = new QLabel("100%");
    zoomInButton = new QPushButton("+");
    fullscreenButton = new QPushButton("Full Screen");

    zoomOutButton->setEnabled(false);
    zoomSlider->setEnabled(false);
    zoomInButton->setEnabled(false);
    fullscreenButton->setEnabled(false);
    zoomSlider->setRange(25, 150);
    zoomSlider->setValue(100);
    zoomSlider->setFixedWidth(140);

    zoomLayout->addStretch();
    zoomLayout->addWidget(zoomOutButton);
    zoomLayout->addWidget(zoomSlider);
    zoomLayout->addWidget(zoomLabel);
    zoomLayout->addWidget(zoomInButton);
    zoomLayout->addSpacing(20);
    zoomLayout->addWidget(fullscreenButton);
    zoomLayout->addStretch();

    centerLayout->addWidget(zoomControls);
    mainLayout->addWidget(centerWorkspace, 1);


    connect(imageCanvas, &ImageCanvas::openImageR, this, &EditorPage::openImage);

    connect(clearButton, &QPushButton::clicked, this, &EditorPage::clearAllEdits);
    connect(infoButton, &QPushButton::clicked, this, [this](){
        if (imageCanvas->isEmpty()) return;
        ImageInfo info(imageCanvas->getFilePath(), imageCanvas->getOriginalSize(), imageCanvas->getCurrentSize(), this);
        info.exec();
    });

    connect(imageCanvas, &ImageCanvas::historyAvChanged, this,
            [this](bool canUndo, bool canRedo) {
                undoButton->setEnabled(canUndo);
                redoButton->setEnabled(canRedo);
            });

    connect(undoButton, &QPushButton::clicked, imageCanvas, &ImageCanvas::undo);
    connect(redoButton, &QPushButton::clicked, imageCanvas, &ImageCanvas::redo);

    connect(zoomSlider, &QSlider::valueChanged, this,
            [this](int value) {
                imageCanvas->setZoom(value);
                zoomLabel->setText(QString::number(value) + "%");
            });
    connect(zoomOutButton, &QPushButton::clicked, this,
            [this]() {
                zoomSlider->setValue(zoomSlider->value() - 1);
            });
    connect(zoomInButton, &QPushButton::clicked, this,
            [this]() {
                zoomSlider->setValue(zoomSlider->value() + 1);
            });

    connect(fullscreenButton, &QPushButton::clicked, this, &EditorPage::doFullScreen);

    connect(imageCanvas, &ImageCanvas::imageAvChanged,
            this, [this](bool available) {
                clearButton->setEnabled(available);
                infoButton->setEnabled(available);
                fullscreenButton->setEnabled(available);
                zoomOutButton->setEnabled(available);
                zoomSlider->setEnabled(available);
                zoomInButton->setEnabled(available);
                settingsPanel->setImageAv(available);
            });


    QWidget* rightContainer = new QWidget(this);
    QHBoxLayout* rightLayout = new QHBoxLayout(rightContainer);

    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(4);

    rightB = new QPushButton("<");
    rightB->setFixedWidth(30);

    settingsPanel = new ToolSettingsPanel(this);
    settingsPanel->setImageAv(!imageCanvas->isEmpty());
    settingsPanel->hide();

    rightLayout->addWidget(rightB);
    rightLayout->addWidget(settingsPanel);
    mainLayout->addWidget(rightContainer);

    rightContainer->setObjectName("rightContainer");
    rightB->setObjectName("panelToggle");
    settingsPanel->setObjectName("settingsPanel");

    zoomControls->setObjectName("zoomControls");
    zoomOutButton->setObjectName("zoomButton");
    zoomInButton->setObjectName("zoomButton");
    zoomLabel->setObjectName("zoomLabel");
    fullscreenButton->setObjectName("fullscreenButton");

    connect(rightB, &QPushButton::clicked, this, &EditorPage::ocPanelR);

    connect(toolBar, &ToolBar::toolSelected, this, &EditorPage::selectedT);

    connect(settingsPanel, &ToolSettingsPanel::rotateLeftR, imageCanvas, &ImageCanvas::rotateLeft);
    connect(settingsPanel, &ToolSettingsPanel::rotateRightR, imageCanvas, &ImageCanvas::rotateRight);
    connect(settingsPanel, &ToolSettingsPanel::rotate180R, imageCanvas, &ImageCanvas::rotate180);
    connect(settingsPanel, &ToolSettingsPanel::flipHorizontalR, imageCanvas, &ImageCanvas::flipH);
    connect(settingsPanel, &ToolSettingsPanel::flipVerticalR, imageCanvas, &ImageCanvas::flipV);
    connect(settingsPanel, &ToolSettingsPanel::resizeR, imageCanvas, &ImageCanvas::resizeImage);
    connect(settingsPanel, &ToolSettingsPanel::adjustR, imageCanvas, &ImageCanvas::applyAdjustments);
    connect(settingsPanel, &ToolSettingsPanel::grayscaleR, imageCanvas, &ImageCanvas::applyGrayscale);
    connect(settingsPanel, &ToolSettingsPanel::invertR, imageCanvas, &ImageCanvas::applyInvert);
    connect(settingsPanel, &ToolSettingsPanel::sepiaR, imageCanvas, &ImageCanvas::applySepia);
    connect(settingsPanel, &ToolSettingsPanel::pixelateR, imageCanvas, &ImageCanvas::applyPixelate);

}
void EditorPage::ocPanelR()
{
    bool isOpen = settingsPanel->isVisible();
    settingsPanel->setVisible(!isOpen);
    rightB->setText(isOpen ? "<" : ">");
}
void EditorPage::selectedT(EditingTool tool)
{
    if (adjustingImage && tool != EditingTool::Adjust)
    {
        imageCanvas->commitAdjustment();
        adjustingImage = false;
        settingsPanel->resetAdjustments();
    }
    if (!adjustingImage && tool == EditingTool::Adjust && !imageCanvas->isEmpty())
    {
        imageCanvas->beginAdjustment();
        adjustingImage = true;
    }

    settingsPanel->openTool(tool);
    settingsPanel->show();
    rightB->setText(">");
}
void EditorPage::openImage()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Open Image", "",
        "Images (*.png *.jpg *.jpeg *.bmp *.webp)");

    if (!filePath.isEmpty()){
        imageCanvas->loadImage(filePath);
        zoomSlider->setValue(100);
        setFocus();
        emit AvChanged(!imageCanvas->isEmpty());
        emit SmChanged("Image opened");
    }
}
void EditorPage::closeImage()
{
    if (imageCanvas->isEmpty()) return;

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Close Image",
        "Are you sure you want to close the current image?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (reply == QMessageBox::Yes)
    {
        imageCanvas->clearImage();
        emit AvChanged(false);
        emit SmChanged("Ready");
    }
}
void EditorPage::saveImage()
{
    if (imageCanvas->isEmpty()) return;

    if (!imageCanvas->saveImage())
    {
        QMessageBox::warning(this, "Save Failed",
                             "Could not save the image.");
        return;
    }

    emit SmChanged("Image saved");
}

void EditorPage::saveImageAs()
{
    if (imageCanvas->isEmpty()) return;

    QString path = QFileDialog::getSaveFileName(
        this,
        "Save Image As",
        "",
        "PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;BMP Image (*.bmp);;WebP Image (*.webp)"
        );

    if (path.isEmpty()) return;

    if (!imageCanvas->saveImageAs(path))
    {
        QMessageBox::warning(this, "Save Failed",
                             "Could not save the image.");
        return;
    }

    emit SmChanged("Image saved as " + path);
}
void EditorPage::doFullScreen()
{
    if (imageCanvas->isEmpty()) return;
    setFocus();
    fullScreenMode = !fullScreenMode;
    emit FsChanged(fullScreenMode);

    toolBar->setVisible(!fullScreenMode);
    settingsPanel->setVisible(!fullScreenMode);
    rightB->setVisible(!fullScreenMode);
    clearButton->setVisible(!fullScreenMode);
    undoButton->setVisible(!fullScreenMode);
    redoButton->setVisible(!fullScreenMode);
    infoButton->setVisible(!fullScreenMode);
    zoomControls->setVisible(!fullScreenMode);
}
void EditorPage::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_F && !imageCanvas->isEmpty())
    {
        doFullScreen();
        return;
    }
    if (event->key() == Qt::Key_Escape && fullScreenMode)
    {
        doFullScreen();
        return;
    }
    if (event->key() == Qt::Key_Plus && !imageCanvas->isEmpty())
    {
        zoomSlider->setValue(zoomSlider->value() + 25);
        return;
    }

    if (event->key() == Qt::Key_Minus && !imageCanvas->isEmpty())
    {
        zoomSlider->setValue(zoomSlider->value() - 25);
        return;
    }
    QWidget::keyPressEvent(event);
}
void EditorPage::undo()
{
    imageCanvas->undo();
}

void EditorPage::redo()
{
    imageCanvas->redo();
}
void EditorPage::clearAllEdits()
{
    QMessageBox::StandardButton reply = QMessageBox::warning(
        this,
        "Reset Image",
        "Are you sure you want to reset this image?\n\n"
        "All edits will be permanently lost and cannot be undone.",
        QMessageBox::Yes | QMessageBox::Cancel,
        QMessageBox::Cancel
        );
    if (reply == QMessageBox::Yes)
    {
        imageCanvas->resetImage();
    }
}

