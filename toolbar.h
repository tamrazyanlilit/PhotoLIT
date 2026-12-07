#ifndef TOOLBAR_H
#define TOOLBAR_H

#include "editingtool.h"

#include <QWidget>

class QToolButton;
class QButtonGroup;

class ToolBar : public QWidget
{
    Q_OBJECT
public:
    ToolBar(QWidget* parent = nullptr);
signals:
    void toolSelected(EditingTool tool);
private:
    QButtonGroup* buttonGroup;
};

#endif // TOOLBAR_H
