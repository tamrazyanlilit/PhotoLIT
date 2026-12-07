#ifndef SIGNUPFORM_H
#define SIGNUPFORM_H

#include <QWidget>
#include <QString> //maybe forward dec instead?

class QLineEdit;
class QFrame;

class SignUpForm : public QWidget
{
    Q_OBJECT

public:
    SignUpForm(QWidget* p = nullptr);
    void clearFields();
    void setHoliday(bool enabled);
signals:
    void signUpR(const QString& username, const QString& email, const QString& password);
    void loginR();
private:
    QLineEdit* username;
    QLineEdit* email;
    QLineEdit* password;
    QLineEdit* confirmPassword;
    QFrame* card;
};

#endif // SIGNUPFORM_H
