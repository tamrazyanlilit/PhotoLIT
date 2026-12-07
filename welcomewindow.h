#ifndef WELCOMEWINDOW_H
#define WELCOMEWINDOW_H

#include <QWidget>
#include <QString>

class QStackedWidget;
class LoginForm;
class SignUpForm;
class QLineEdit;
class QComboBox;
class QResizeEvent;
class QLabel;

class Snow;

class WelcomeWindow : public QWidget
{
    Q_OBJECT

public:
    WelcomeWindow(QWidget* parent = nullptr);
    void clearLoginFields();
    void clearPassword();
    void clearSignUpFields();
protected:
    void resizeEvent(QResizeEvent* event) override;
signals:
    void loginR(const QString& email, const QString& password);
    void signUpR(const QString& username,
                 const QString& email,
                 const QString& password);
private:
    QStackedWidget* inPages;
    LoginForm* loginPage;
    SignUpForm* signUpPage;
    QComboBox* themeBox;

    Snow* snow;
    QLabel* snowBorder;
    QLabel* snowman;
    QLabel* light;
    QLabel* camera;

    void applyTheme(int i);
};

#endif // WELCOMEWINDOW_H