#pragma once

#include <QString>
#include <QByteArray>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

class AuthManager
{
private:
    QSqlDatabase db;
    QString lastError;

    // Password Security

    QByteArray generateSalt() const;
    QByteArray hashPassword(QString password, const QByteArray& salt, int iterations) const;
    bool compareHashes(const QByteArray& firstHash, const QByteArray& secondHash) const;

    // Database Functions

    bool createUsersTable();

public:
    // Constructor and Destructor

    AuthManager();
    ~AuthManager();

    AuthManager(const AuthManager&) = delete;
    AuthManager& operator=(const AuthManager&) = delete;

    // Initialization

    bool initialize();
    bool hasAdministrator(bool& exists);

    // Authentication

    bool createAdministrator(QString username, QString password);
    bool authenticate(QString username, QString password);

    // Password Management

    bool changePassword(QString username, QString oldPassword, QString newPassword);

    // Error Handling

    QString getLastError() const;
};