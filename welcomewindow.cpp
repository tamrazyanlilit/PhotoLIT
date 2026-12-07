#include "welcomewindow.h"
#include "loginform.h"
#include "signupform.h"
#include "snow.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include <QComboBox>
#include <QResizeEvent>
#include <QLabel>
#include <QPixmap>

WelcomeWindow::WelcomeWindow(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(900, 650);
    setObjectName("welcomeWindow");
    setAttribute(Qt::WA_StyledBackground);

    setStyleSheet(R"(
background: qlineargradient(
    x1: 0, y1: 0,
    x2: 1, y2: 1,
    stop: 0 #D5D8B5,
    stop: 0.5 #B4BB8D,
    stop: 1 #858F64
);
)");

    snowBorder = new QLabel(this);
    snowBorder->setPixmap(QPixmap(":/icons/snow-border.svg"));
    snowBorder->setScaledContents(true);
    snowBorder->raise();
    snowman = new QLabel(this);
    snowman->setPixmap(QPixmap(":/icons/snowman.svg"));
    snowman->setScaledContents(true);
    snowman->raise();

    light = new QLabel(this);
    light->setPixmap(QPixmap(":/icons/light.svg"));
    light->setScaledContents(true);
    camera = new QLabel(this);
    camera->setPixmap(QPixmap(":/icons/camera.svg"));
    camera->setScaledContents(true);


    inPages = new QStackedWidget(this);
    inPages->setStyleSheet(
        "QStackedWidget {"
        "background: transparent;"
        "border: none;"
        "}"
        );
    loginPage = new LoginForm;
    signUpPage = new SignUpForm;

    inPages->addWidget(loginPage);
    inPages->addWidget(signUpPage);
    inPages->setCurrentWidget(loginPage);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    themeBox = new QComboBox(this);
    themeBox->addItem("Original");
    themeBox->addItem("Holiday");
    mainLayout->addWidget(themeBox, 0, Qt::AlignRight);
    mainLayout->addWidget(inPages);

    snow = new Snow(this);
    snow->setGeometry(rect());
    snow->raise();
    snow->stopSnow();

    connect(themeBox, &QComboBox::currentIndexChanged, this, &WelcomeWindow::applyTheme);
    themeBox->setCurrentIndex(1);

    connect(loginPage, &LoginForm::loginR, this, &WelcomeWindow::loginR);
    connect(signUpPage, &SignUpForm::signUpR, this, &WelcomeWindow::signUpR);

    connect(signUpPage, &SignUpForm::loginR,
            this, [this]()
            {
                inPages->setCurrentWidget(loginPage);
            });
    connect(loginPage, &LoginForm::signUpR,
            this, [this]()
            {
                inPages->setCurrentWidget(signUpPage);
            });
}
void WelcomeWindow::clearLoginFields()
{
    loginPage->clearFields();
}
void WelcomeWindow::clearPassword()
{
    loginPage->clearPassword();
}
void WelcomeWindow::clearSignUpFields()
{
    signUpPage->clearFields();
}
void WelcomeWindow::applyTheme(int i)
{
    if (i == 0)
    {
        setStyleSheet(R"(
            QWidget#welcomeWindow {
                background: qlineargradient(
                    x1: 0, y1: 0,
                    x2: 1, y2: 1,
stop: 0 #B4BB8D,
stop: 0.5 #858F64,
stop: 1 #596044
                );
            }
        )");
    }
    else
    {
        setStyleSheet(R"(
            QWidget#welcomeWindow {
                background: qlineargradient(
                    x1: 0, y1: 0,
                    x2: 1, y2: 1,
                    stop: 0 #173B35,
                    stop: 0.5 #245047,
                    stop: 1 #102B29
                );
            }
        )");
    }

    if (i == 1)
    {
        snow->startSnow();
    }
    else
    {
        snow->stopSnow();
    }
    loginPage->setHoliday(i == 1);
    signUpPage->setHoliday(i == 1);

    snowBorder->setVisible(i == 1);
    snowman->setVisible(i == 1);

    light->setVisible(i == 0);
    camera->setVisible(i == 0);
}
void WelcomeWindow::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);

    if (snow != nullptr)
    {
        snow->setGeometry(rect());
        snow->raise();
    }

    snowBorder->setGeometry(
        0, height() - 100,
        width(), 100
        );
    snowBorder->raise();

    snowman->setGeometry(
        20, height() - 340,
        300, 330
        );
    snowman->raise();

    light->setGeometry(
        0, 0,
        500, 500
        );
    light->raise();

    camera->setGeometry(
        width() - 430, height() - 430,
        430, 430
        );
    camera->raise();

}