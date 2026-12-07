#include "accountmanager.h"
#include "password.h"

#include <QStandardPaths>
#include <QDir>
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

AccountManager::AccountManager(QObject* parent)
    : QObject(parent)
{
    db = QSqlDatabase::addDatabase("QSQLITE");

    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataPath);

    db.setDatabaseName(dataPath + "/photolit.db");
    qDebug() << "App data folder:" << dataPath;
    qDebug() << "Database file:" << db.databaseName();

    if (!db.open())
    {
        qDebug() << "Database connection failed:"
                 << db.lastError().text();
        return;
    }

    qDebug() << "Database connected successfully!";

    QSqlQuery query(db);
    if (!query.exec(
            "CREATE TABLE IF NOT EXISTS accounts ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "username TEXT NOT NULL UNIQUE,"
            "email TEXT NOT NULL UNIQUE,"
            "password_hash TEXT NOT NULL,"
            "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP"
            ")"))
    {
        qDebug() << "Table creation failed:"
                 << query.lastError().text();
    }
    else
    {
        qDebug() << "Accounts table is ready!";
    }
}
bool AccountManager::registerAccount(const QString& username, const QString& email, const QString& password)
{
    QString passwordHash = Password::hashPassword(password);
    if (passwordHash.isEmpty()) return false;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO accounts (username, email, password_hash) "
        "VALUES (:username, :email, :passwordHash)"
        );

    query.bindValue(":username", username);
    query.bindValue(":email", email);
    query.bindValue(":passwordHash", passwordHash);

    if (!query.exec()) return false;

    return true;
}
bool AccountManager::loginAccount(const QString& eORu,
                                  const QString& password)
{
    QSqlQuery query(db);

    query.prepare(
        "SELECT password_hash FROM accounts "
        "WHERE email = :eORu OR username = :eORu"
        );

    query.bindValue(":eORu", eORu);

    if (!query.exec()) return false;
    if (!query.next()) return false;

    QString passwordHash = query.value("password_hash").toString();

    return Password::verifyPassword(password, passwordHash);
}