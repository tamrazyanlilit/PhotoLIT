#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

class QWidget;
class QPushButton;
class QLabel;
class QAction;

class WelcomeWindow;
class EditorPage;
class AccountManager;

class PhotoLIT : public QMainWindow
{
    Q_OBJECT
public:
    PhotoLIT(QWidget* p = nullptr);
private:
    QStackedWidget* pages;
    WelcomeWindow* welcomePage;
    EditorPage* editorPage;

    AccountManager* accountManager;

    void exitApplication();
};

#endif // MAINWINDOW_H
