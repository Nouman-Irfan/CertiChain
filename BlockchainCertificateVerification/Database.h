#pragma once
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include "Certificate.h"
#include "Blockchain.h"

class Database
{
private:
    QSqlDatabase db;
    QString lastError;

public:
    // Constructor and Destructor
    Database();
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    // Database Connection
    bool openDatabase();
    void closeDatabase();
    bool isOpen() const;

    // Create Tables
    bool createTables();

    // Certificate Operations
    bool certificateExists(QString certificateID);
    bool getCertificate(QString certificateID, Certificate& certificate);
    int getCertificateCount();

    // Certificate and Blockchain Storage
    bool saveRecord(const Certificate& certificate, const Block& block);
    bool loadBlockchain(Blockchain& blockchain);

    // Error Handling
    QString getLastError() const;
};