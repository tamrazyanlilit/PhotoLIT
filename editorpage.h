#ifndef EDITORPAGE_H
#define EDITORPAGE_H

#include <QWidget>
#include "editingtool.h"

class QKeyEvent;
class QPushButton;
class QSlider;
class QLabel;

class ToolBar;
class ImageCanvas;
class ToolSettingsPanel;

class EditorPage : public QWidget
{
    Q_OBJECT

public:
    EditorPage(QWidget* p = nullptr);

    void openImage();
    void closeImage();

    void saveImage();
    void saveImageAs();

    void undo();
    void redo();
    void clearAllEdits();
signals:
    void AvChanged(bool available);
    void SmChanged(const QString& message);
    void FsChanged(bool enabled);
protected:
    void keyPressEvent(QKeyEvent* event) override;
private:
    ImageCanvas* imageCanvas;
    ToolBar* toolBar;
    ToolSettingsPanel* settingsPanel;

    QPushButton* clearButton;
    QPushButton* undoButton;
    QPushButton* redoButton;
    QPushButton* infoButton;
    QPushButton* rightB;

    QWidget* zoomControls = nullptr;
    QPushButton* zoomOutButton;
    QPushButton* zoomInButton;
    QSlider* zoomSlider;
    QLabel* zoomLabel;

    QPushButton* fullscreenButton;
    bool fullScreenMode = false;
    void doFullScreen();

    void selectedT(EditingTool tool);
    void ocPanelR();
    bool adjustingImage = false;
};

#endif // EDITORPAGE_H
