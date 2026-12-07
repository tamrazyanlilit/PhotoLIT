#include "mainwindow.h"
#include "welcomewindow.h"
#include "editorpage.h"
#include "accountmanager.h"
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QLabel>
#include <QMenu>
#include <QStatusBar>
#include <QSizePolicy>
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QStackedWidget>

PhotoLIT::PhotoLIT(QWidget* p)
    : QMainWindow(p)
{
    setWindowTitle("PhotoLIT");
    resize(1200, 800);
    setMinimumSize(1000, 750);

    menuBar()->setNativeMenuBar(false);
    menuBar()->setStyleSheet(
        "QMenuBar {"
        "   font-size: 15px;"
        "}"
        "QMenuBar::item {"
        "   padding: 8px 14px;"
        "}"
        );

    QMenu* fileMenu = menuBar()->addMenu("File");
    QAction* openAction = fileMenu->addAction("Open...");
    QAction* closeAction = fileMenu->addAction("Close");
    closeAction->setEnabled(false);
    fileMenu->addSeparator();
    QAction* saveAction = fileMenu->addAction("Save");
    QAction* saveAsAction = fileMenu->addAction("Save As...");
    saveAction->setEnabled(false);
    saveAsAction->setEnabled(false);
    QAction* exitAction = fileMenu->addAction("Exit");

    QMenu* editMenu = menuBar()->addMenu("Edit");
    QAction* undoAction = editMenu->addAction("Undo");
    QAction* redoAction = editMenu->addAction("Redo");
    QAction* clearAction = editMenu->addAction("Clear All Edits");

    QMenu* helpMenu = menuBar()->addMenu("Help");
    helpMenu->addAction("About");

    QMenu* accountMenu = menuBar()->addMenu("Account");
    QAction* logOutAction = accountMenu->addAction("Log Out");

    //QMenu* settings = menuBar()->addMenu("Settings");

    accountManager = new AccountManager(this);



    pages = new QStackedWidget(this);
    welcomePage = new WelcomeWindow;
    pages->addWidget(welcomePage);

    editorPage = new EditorPage;
    pages->addWidget(editorPage);

    connect(closeAction, &QAction::triggered, editorPage, &EditorPage::closeImage);
    connect(openAction, &QAction::triggered, editorPage, &EditorPage::openImage);
    connect(undoAction, &QAction::triggered, editorPage, &EditorPage::undo);
    connect(redoAction, &QAction::triggered, editorPage, &EditorPage::redo);
    connect(clearAction, &QAction::triggered, editorPage, &EditorPage::clearAllEdits);
    connect(saveAction, &QAction::triggered, editorPage, &EditorPage::saveImage);
    connect(saveAsAction, &QAction::triggered, editorPage, &EditorPage::saveImageAs);
    connect(exitAction, &QAction::triggered, this, &PhotoLIT::exitApplication);

    connect(welcomePage, &WelcomeWindow::loginR, this,
        [this](const QString& email, const QString& password)
        {
            if (accountManager->loginAccount(email, password))
            {
                welcomePage->clearLoginFields();
                pages->setCurrentWidget(editorPage);
                menuBar()->show();
                statusBar()->show();
            }
            else
            {
                welcomePage->clearPassword();
                QMessageBox::warning(this, "Login Failed", "Incorrect username/email or password.");
            }
            });
    connect(logOutAction, &QAction::triggered, this,
        [this]()
        {
            QMessageBox::StandardButton answer =
                QMessageBox::question(this, "Log Out",
                        "Are you sure you want to log out?",
                        QMessageBox::Yes | QMessageBox::No,
                        QMessageBox::No
                    );
                if (answer == QMessageBox::Yes)
                {
                    pages->setCurrentWidget(welcomePage);
                    menuBar()->hide();
                    statusBar()->hide();
                }
            });
    connect(welcomePage, &WelcomeWindow::signUpR, this,
        [this](const QString& username, const QString& email, const QString& password)
        {
            if (accountManager->registerAccount(username, email, password))
            {
                welcomePage->clearSignUpFields();
                pages->setCurrentWidget(editorPage);
                menuBar()->show();
                statusBar()->show();
                QMessageBox::information(this, "Registration Successful", "Your account has been created!");
            }
            else
            {
                QMessageBox::warning(this, "Registration Failed", "Could not create your account. "
                                           "The username or email may already be taken.");
            }
            });
    connect(editorPage, &EditorPage::AvChanged, this, [saveAction, saveAsAction, closeAction](bool available)
            {
                closeAction->setEnabled(available);
                saveAction->setEnabled(available);
                saveAsAction->setEnabled(available);
            });
    connect(editorPage, &EditorPage::SmChanged, this, [this](const QString& message)
            {
                statusBar()->showMessage(message);
            });
    connect(editorPage, &EditorPage::FsChanged, this, [this](bool enabled)
            {
                if (enabled)
                {
                    menuBar()->hide();
                    statusBar()->hide();
                    showFullScreen();
                }
                else
                {
                    showNormal();
                    menuBar()->show();
                    statusBar()->show();
                }});

    setCentralWidget(pages);
    pages->setCurrentWidget(welcomePage);

    menuBar()->hide();
    statusBar()->showMessage("Ready");
    statusBar()->hide();
}
void PhotoLIT::exitApplication()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(
        this,
        "Exit PhotoLIT",
        "Are you sure you want to exit PhotoLIT ?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
        );
    if (reply == QMessageBox::Yes)
        close();
}
