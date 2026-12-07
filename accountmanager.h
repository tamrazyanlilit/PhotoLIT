#ifndef ACCOUNTMANAGER_H
#define ACCOUNTMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>

class AccountManager : public QObject
{
    Q_OBJECT
public:
    AccountManager(QObject* parent = nullptr);
    bool registerAccount(const QString& username, const QString& email, const QString& passwordHash);
    bool loginAccount(const QString& eORu, const QString& password);
private:
    QSqlDatabase db;
};

#endif // ACCOUNTMANAGER_H
