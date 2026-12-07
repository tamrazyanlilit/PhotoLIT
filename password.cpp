#include "password.h"
#include <sodium.h>

QString Password::hashPassword(const QString& password)
{
    if (sodium_init() < 0) return QString();

    QByteArray passwordBytes = password.toUtf8();

    char hash[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str(
            hash,
            passwordBytes.constData(),
            passwordBytes.size(),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
    {
        return QString();
    }

    return QString::fromUtf8(hash);
}
bool Password::verifyPassword(const QString& password,
                              const QString& passwordHash)
{
    QByteArray passwordBytes = password.toUtf8();
    QByteArray hashBytes = passwordHash.toUtf8();

    return crypto_pwhash_str_verify(
               hashBytes.constData(),
               passwordBytes.constData(),
               passwordBytes.size()
               ) == 0;
}