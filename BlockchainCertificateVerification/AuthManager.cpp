#include "AuthManager.h"
#include <QCoreApplication>
#include <QPasswordDigestor>
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QDateTime>

// Constructor

AuthManager::AuthManager()
{
    db = QSqlDatabase::addDatabase("QSQLITE", "AuthConnection");
    db.setDatabaseName(QCoreApplication::applicationDirPath() + "/certificates.db");
}

// Destructor

AuthManager::~AuthManager()
{
    if (db.isOpen())
    {
        db.close();
    }

    db = QSqlDatabase();

    QSqlDatabase::removeDatabase("AuthConnection");
}

// Initialize Authentication System

bool AuthManager::initialize()
{
    lastError.clear();

    if (!db.open())
    {
        lastError = db.lastError().text();
        return false;
    }

    return createUsersTable();
}

// Create Users Table

bool AuthManager::createUsersTable()
{
    QSqlQuery query(db);

    QString sql = "CREATE TABLE IF NOT EXISTS users (user_id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE NOT NULL, password_hash BLOB NOT NULL, salt BLOB NOT NULL, iterations INTEGER NOT NULL, role TEXT NOT NULL, created_at TEXT NOT NULL)";

    if (!query.exec(sql))
    {
        lastError = query.lastError().text();
        return false;
    }

    return true;
}

// Generate Random Salt

QByteArray AuthManager::generateSalt() const
{
    QByteArray salt(32, '\0');

    for (int i = 0; i < salt.size(); i++)
    {
        salt[i] = static_cast<char>(QRandomGenerator::system()->bounded(256));
    }

    return salt;
}

// Generate Password Hash

QByteArray AuthManager::hashPassword(QString password, const QByteArray& salt, int iterations) const
{
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256, password.toUtf8(), salt, iterations, 32);
}

// Compare Password Hashes

bool AuthManager::compareHashes(const QByteArray& firstHash, const QByteArray& secondHash) const
{
    if (firstHash.size() != secondHash.size())
    {
        return false;
    }

    unsigned char difference = 0;

    for (int i = 0; i < firstHash.size(); i++)
    {
        difference |= static_cast<unsigned char>(firstHash[i]) ^ static_cast<unsigned char>(secondHash[i]);
    }

    return difference == 0;
}

// Check Existing Administrator

bool AuthManager::hasAdministrator(bool& exists)
{
    lastError.clear();
    exists = false;

    QSqlQuery query(db);

    if (!query.exec("SELECT COUNT(*) FROM users WHERE role = 'admin'"))
    {
        lastError = query.lastError().text();
        return false;
    }

    if (!query.next())
    {
        lastError = "Unable to retrieve administrator information.";
        return false;
    }

    exists = query.value(0).toInt() > 0;

    return true;
}

// Create Administrator Account

bool AuthManager::createAdministrator(QString username, QString password)
{
    lastError.clear();

    username = username.trimmed();

    if (username.isEmpty())
    {
        lastError = "Username cannot be empty.";
        return false;
    }

    if (password.length() < 12)
    {
        lastError = "Password must contain at least 12 characters.";
        return false;
    }

    bool exists;

    if (!hasAdministrator(exists))
    {
        return false;
    }

    if (exists)
    {
        lastError = "An administrator account already exists.";
        return false;
    }

    QByteArray salt = generateSalt();

    int iterations = 600000;

    QByteArray passwordHash = hashPassword(password, salt, iterations);

    if (passwordHash.size() != 32)
    {
        lastError = "Password hashing failed.";
        return false;
    }

    QString createdAt = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);

    QSqlQuery query(db);

    query.prepare("INSERT INTO users (username, password_hash, salt, iterations, role, created_at) VALUES (?, ?, ?, ?, ?, ?)");

    query.addBindValue(username);
    query.addBindValue(passwordHash);
    query.addBindValue(salt);
    query.addBindValue(iterations);
    query.addBindValue("admin");
    query.addBindValue(createdAt);

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    return true;
}

// Authenticate Administrator

bool AuthManager::authenticate(QString username, QString password)
{
    lastError.clear();

    username = username.trimmed();

    if (username.isEmpty() || password.isEmpty())
    {
        lastError = "Username and password are required.";
        return false;
    }

    QSqlQuery query(db);

    query.prepare("SELECT password_hash, salt, iterations FROM users WHERE username = ? AND role = 'admin'");

    query.addBindValue(username);

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    if (!query.next())
    {
        lastError = "Invalid username or password.";
        return false;
    }

    QByteArray storedHash = query.value(0).toByteArray();
    QByteArray salt = query.value(1).toByteArray();
    int iterations = query.value(2).toInt();

    if (storedHash.size() != 32 || salt.size() != 32 || iterations < 600000 || iterations > 2000000)
    {
        lastError = "Invalid stored authentication data.";
        return false;
    }

    QByteArray calculatedHash = hashPassword(password, salt, iterations);

    if (!compareHashes(storedHash, calculatedHash))
    {
        lastError = "Invalid username or password.";
        return false;
    }

    return true;
}

// Change Administrator Password

bool AuthManager::changePassword(QString username, QString oldPassword, QString newPassword)
{
    lastError.clear();

    username = username.trimmed();

    if (!authenticate(username, oldPassword))
    {
        return false;
    }

    if (newPassword.length() < 12)
    {
        lastError = "New password must contain at least 12 characters.";
        return false;
    }

    if (oldPassword == newPassword)
    {
        lastError = "New password must be different from the old password.";
        return false;
    }

    QByteArray salt = generateSalt();

    int iterations = 600000;

    QByteArray passwordHash = hashPassword(newPassword, salt, iterations);

    if (passwordHash.size() != 32)
    {
        lastError = "Password hashing failed.";
        return false;
    }

    QSqlQuery query(db);

    query.prepare("UPDATE users SET password_hash = ?, salt = ?, iterations = ? WHERE username = ? AND role = 'admin'");

    query.addBindValue(passwordHash);
    query.addBindValue(salt);
    query.addBindValue(iterations);
    query.addBindValue(username);

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() != 1)
    {
        lastError = "Unable to update administrator password.";
        return false;
    }

    return true;
}

// Return Last Error

QString AuthManager::getLastError() const
{
    return lastError;
}