#ifndef PASSWORD_H
#define PASSWORD_H

#include <QString>

class Password
{
public:
    static QString hashPassword(const QString& password);
    static bool verifyPassword(const QString& password, const QString& passwordHash);
};

#endif // PASSWORD_H
