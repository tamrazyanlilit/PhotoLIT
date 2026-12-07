#include "signupform.h"
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QRegularExpression>
#include <QFrame>

SignUpForm::SignUpForm(QWidget* p)
    : QWidget(p)
{
    QVBoxLayout* pageLayout = new QVBoxLayout(this);
    pageLayout->setContentsMargins(25, 25, 25, 25);

    card = new QFrame(this);
    card->setMinimumWidth(360);
    card->setMaximumWidth(460);
    card->setObjectName("authCard");
    setHoliday(true);

    QVBoxLayout* mainLayout = new QVBoxLayout(card);
    mainLayout->setContentsMargins(35, 30, 35, 30);
    mainLayout->setSpacing(15);

    pageLayout->addWidget(card, 0, Qt::AlignCenter);

    QLabel* title = new QLabel("Create Account");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 26px;
    font-weight: bold;
    border: none;
)");

    QLabel* description = new QLabel("Create your PhotoLIT account");
    description->setAlignment(Qt::AlignCenter);
    description->setStyleSheet(R"(
    background-color: transparent;
    color: #D0D0C4;
    font-size: 13px;
    border: none;
)");

    QLabel* usernameLabel = new QLabel("Username");
    usernameLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 13px;
    font-weight: bold;
    border: none;
)");
    username = new QLineEdit;
    username->setPlaceholderText("Choose a username");
    username->setStyleSheet(R"(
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

    QLabel* emailLabel = new QLabel("Email");
    emailLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 13px;
    font-weight: bold;
    border: none;
)");
    email = new QLineEdit;
    email->setPlaceholderText("Enter your email");
    email->setStyleSheet(R"(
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
    password->setPlaceholderText("Create a password");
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

    QLabel* confirmLabel = new QLabel("Confirm Password");
    confirmLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    font-size: 13px;
    font-weight: bold;
    border: none;
)");
    confirmPassword = new QLineEdit;
    confirmPassword->setPlaceholderText("Re-enter your password");
    confirmPassword->setEchoMode(QLineEdit::Password);
    confirmPassword->setStyleSheet(R"(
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

    QPushButton* signUpButton = new QPushButton("Sign Up");
    signUpButton->setStyleSheet(R"(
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

    connect(email, &QLineEdit::returnPressed, this,
            [this]()
            {
                username->setFocus();
            });
    connect(username, &QLineEdit::returnPressed, this,
            [this]()
            {
                password->setFocus();
            });
    connect(password, &QLineEdit::returnPressed, this,
            [this]()
            {
                confirmPassword->setFocus();
            });
    connect(confirmPassword, &QLineEdit::returnPressed, signUpButton, &QPushButton::click);


    QLabel* loginLabel = new QLabel(
        "Already have an account? "
        "<a style='color:#7b7342; font-weight:bold;' href='login'>Log In</a>",
        this
        );
    loginLabel->setStyleSheet(R"(
    background-color: transparent;
    color: #F8F5EE;
    border: none;
    font-size: 13px;
)");

    loginLabel->setAlignment(Qt::AlignCenter);
    loginLabel->setTextFormat(Qt::RichText);
    loginLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    loginLabel->setOpenExternalLinks(false);


    mainLayout->addWidget(title);
    mainLayout->addWidget(description);
    mainLayout->addWidget(emailLabel);
    mainLayout->addWidget(email);
    mainLayout->addWidget(usernameLabel);
    mainLayout->addWidget(username);
    mainLayout->addWidget(passwordLabel);
    mainLayout->addWidget(password);
    mainLayout->addWidget(confirmLabel);
    mainLayout->addWidget(confirmPassword);
    mainLayout->addWidget(signUpButton);
    mainLayout->addWidget(loginLabel);

    connect(signUpButton, &QPushButton::clicked, this, [this]()
    {
        QString usn = username->text().trimmed();
        QString eml = email->text().trimmed();
        QString psw = password->text();
        QString cpsw = confirmPassword->text();

        if (usn.isEmpty() || eml.isEmpty() || psw.isEmpty() || cpsw.isEmpty())
        {
            QMessageBox::warning(this, "Registration", "Please fill in all fields.");
            return;
        }
        QRegularExpression emailPattern(
            R"([A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,})"
            );
        if (!emailPattern.match(eml).hasMatch())
        {
            QMessageBox::warning(
                this,
                "Registration",
                "Please enter a valid email address."
                );
            return;
        }
        if (usn.length() < 3)
        {
            QMessageBox::warning(this,"Registration", "Username must contain at least 3 characters.");
            return;
        }

        if (psw.length() < 8)
        {
            QMessageBox::warning(this, "Registration", "Password must contain at least 8 characters.");
            return;
        }
        if (psw != cpsw)
        {
            QMessageBox::warning(this, "Registration", "Passwords do not match.");
            return;
        }

        emit signUpR(usn, eml, psw);
    });

    connect(loginLabel, &QLabel::linkActivated,
            this, [this]()
            {
                emit loginR();
            });
}
void SignUpForm::clearFields()
{
    username->clear();
    email->clear();
    password->clear();
    confirmPassword->clear();
}
void SignUpForm::setHoliday(bool enabled)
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