#include "loginform.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFrame>

LoginForm::LoginForm(QWidget* p)
    : QWidget(p)
{
    QVBoxLayout* pageLayout = new QVBoxLayout(this);
    pageLayout->setContentsMargins(25, 25, 25, 25);

    card = new QFrame(this);
    card->setObjectName("authCard");
    card->setMinimumWidth(360);
    card->setMaximumWidth(460);
    setHoliday(true);

    QVBoxLayout* mainLayout = new QVBoxLayout(card);
    mainLayout->setContentsMargins(35, 30, 35, 30);
    mainLayout->setSpacing(15);

    pageLayout->addWidget(card, 0, Qt::AlignCenter);

    QLabel* title = new QLabel("Welcome Back!");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 26px;
    font-weight: bold;
    border: none;
)");

    QLabel* description = new QLabel("Log in to your PhotoLIT account");
    description->setAlignment(Qt::AlignCenter);
    description->setStyleSheet(R"(
    background-color: transparent;
    color: #D0D0C4;
    font-size: 13px;
    border: none;
)");

    QLabel* eORuLabel = new QLabel("Email or username");
    eORuLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 13px;
    font-weight: bold;
    border: none;
)");
    eORu = new QLineEdit;
    eORu->setPlaceholderText("Enter your email or username");
    eORu->setStyleSheet(R"(
    QLineEdit {
        background-color: #F8F5EE;
        color: #372C41;
        placeholder-text-color: #806172;
        border: 2px solid #806172;
        border-radius: 9px;
        padding: 10px 12px;
    }

    QLineEdit:focus {
        border: 2px solid #93A052;
    }
)");


    QLabel* passwordLabel = new QLabel("Password");
    passwordLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 13px;
    font-weight: bold;
    border: none;
)");
    password = new QLineEdit;
    password->setPlaceholderText("Enter your password");
    password->setEchoMode(QLineEdit::Password);
    password->setStyleSheet(R"(
    QLineEdit {
        background-color: #F8F5EE;
        color: #372C41;
        placeholder-text-color: #806172;
        border: 2px solid #806172;
        border-radius: 9px;
        padding: 10px 12px;
    }

    QLineEdit:focus {
        border: 2px solid #93A052;
    }
)");


    loginButton = new QPushButton("Log In");
    loginButton->setStyleSheet(R"(
    QPushButton {
        background-color: #93A052;
        color: #FFFFFF;
        border: 2px solid #93A052;
        border-radius: 9px;
        padding: 9px 18px;
        font-weight: bold;
    }

    QPushButton:hover {
        background-color: #A6B365;
        border-color: #A6B365;
    }

    QPushButton:pressed {
        background-color: #7B8744;
        border-color: #7B8744;
    }
)");

    connect(eORu, &QLineEdit::returnPressed, this,
            [this]()
            {
                password->setFocus();
            });

    connect(password, &QLineEdit::returnPressed, loginButton, &QPushButton::click);

    QLabel* signUpLabel = new QLabel(
        "Don't have an account yet? "
        "<a style='color:#7b7342; font-weight:bold;' href='signup'>Sign Up</a>",
        this
        );
    signUpLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    border: none;
    font-size: 13px;
)");
    signUpLabel->setAlignment(Qt::AlignCenter);
    signUpLabel->setTextFormat(Qt::RichText);
    signUpLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    signUpLabel->setOpenExternalLinks(false);

    mainLayout->addWidget(title);
    mainLayout->addWidget(description);
    mainLayout->addWidget(eORuLabel);
    mainLayout->addWidget(eORu);
    mainLayout->addWidget(passwordLabel);
    mainLayout->addWidget(password);
    mainLayout->addWidget(loginButton);
    mainLayout->addWidget(signUpLabel);

    connect(loginButton, &QPushButton::clicked, this,
        [this]()
        {
            QString EorU = eORu->text().trimmed();
            QString psw = password->text();

            if (EorU.isEmpty() || psw.isEmpty())
            {
                QMessageBox::warning(this, "Login", "Please enter your email/username and password.");
                return;
            }

            emit loginR(EorU, psw);
        });

    connect(signUpLabel, &QLabel::linkActivated, this, [this]()
    {
        emit signUpR();
    });
}
void LoginForm::clearFields()
{
    eORu->clear();
    password->clear();
}
void LoginForm::clearPassword()
{
    password->clear();
}
void LoginForm::setHoliday(bool enabled)
{
    if (enabled)
    {
        card->setStyleSheet(R"(
            QFrame#authCard {
                background: qlineargradient(
                    x1: 0, y1: 0, x2: 1, y2: 1,
                    stop: 0 #173B35,
                    stop: 0.5 #245047,
                    stop: 1 #482832
                );
                border: 2px solid #C6A66B;
                border-radius: 24px;
            }
        )");
    }
    else
    {
        card->setStyleSheet(R"(
            QFrame#authCard {
                background: qlineargradient(
                    x1: 0, y1: 0, x2: 1, y2: 1,
stop: 0 #858F64,
stop: 0.5 #6D684F,
stop: 1 #482D49
                );
                border: 1px solid #80617C;
                border-radius: 24px;
            }
        )");
    }
}