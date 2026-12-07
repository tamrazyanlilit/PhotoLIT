#ifndef LOGINFORM_H
#define LOGINFORM_H

#include <QWidget>
#include <QString>

class QLineEdit;
class QPushButton;
class QFrame;

class LoginForm : public QWidget
{
    Q_OBJECT
public:
    LoginForm(QWidget* p = nullptr);
    void clearFields();
    void clearPassword();
    void setHoliday(bool enabled);
signals:
    void loginR(const QString& email, const QString& password);
    void signUpR();
private:
    QLineEdit* eORu;
    QLineEdit* password;
    QPushButton* loginButton;
    QFrame* card;
};

#endif // LOGINFORM_H
