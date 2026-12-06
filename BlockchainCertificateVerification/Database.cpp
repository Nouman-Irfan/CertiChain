#include "Database.h"
#include <QCoreApplication>

// Constructor

Database::Database()
{
    db = QSqlDatabase::addDatabase("QSQLITE", "CertificateConnection");
    db.setDatabaseName(QCoreApplication::applicationDirPath() + "/certificates.db");
}

// Destructor

Database::~Database()
{
    closeDatabase();

    db = QSqlDatabase();

    QSqlDatabase::removeDatabase("CertificateConnection");
}

// Open Database

bool Database::openDatabase()
{
    lastError.clear();

    if (!db.open())
    {
        lastError = db.lastError().text();
        return false;
    }

    QSqlQuery query(db);

    if (!query.exec("PRAGMA foreign_keys = ON"))
    {
        lastError = query.lastError().text();
        db.close();
        return false;
    }

    return true;
}

// Close Database

void Database::closeDatabase()
{
    if (db.isOpen())
    {
        db.close();
    }
}

// Check Database Connection

bool Database::isOpen() const
{
    return db.isOpen();
}

// Create Tables

bool Database::createTables()
{
    lastError.clear();

    QSqlQuery query(db);

    QString certificateTable = "CREATE TABLE IF NOT EXISTS certificates (certificate_id TEXT PRIMARY KEY NOT NULL, student_name TEXT NOT NULL, qualification TEXT NOT NULL, institution TEXT NOT NULL, issue_date TEXT NOT NULL)";

    QString blockchainTable = "CREATE TABLE IF NOT EXISTS blockchain (block_index INTEGER PRIMARY KEY, certificate_id TEXT UNIQUE NOT NULL, certificate_hash TEXT NOT NULL, timestamp TEXT NOT NULL, previous_hash TEXT NOT NULL, block_hash TEXT NOT NULL, FOREIGN KEY(certificate_id) REFERENCES certificates(certificate_id))";

    if (!query.exec(certificateTable))
    {
        lastError = query.lastError().text();
        return false;
    }

    if (!query.exec(blockchainTable))
    {
        lastError = query.lastError().text();
        return false;
    }

    return true;
}

// Check Duplicate Certificate

bool Database::certificateExists(QString certificateID)
{
    lastError.clear();

    QSqlQuery query(db);

    query.prepare("SELECT certificate_id FROM certificates WHERE certificate_id = ?");
    query.addBindValue(certificateID);

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    return query.next();
}

// Retrieve Certificate

bool Database::getCertificate(QString certificateID, Certificate& certificate)
{
    lastError.clear();

    QSqlQuery query(db);

    query.prepare("SELECT certificate_id, student_name, qualification, institution, issue_date FROM certificates WHERE certificate_id = ?");
    query.addBindValue(certificateID);

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    if (!query.next())
    {
        return false;
    }

    certificate.setCertificateID(query.value(0).toString());
    certificate.setStudentName(query.value(1).toString());
    certificate.setQualification(query.value(2).toString());
    certificate.setInstitution(query.value(3).toString());
    certificate.setIssueDate(query.value(4).toString());

    return true;
}

// Count Certificates

int Database::getCertificateCount()
{
    lastError.clear();

    QSqlQuery query(db);

    if (!query.exec("SELECT COUNT(*) FROM certificates"))
    {
        lastError = query.lastError().text();
        return -1;
    }

    if (query.next())
    {
        return query.value(0).toInt();
    }

    return -1;
}

// Save Certificate and Blockchain Block

bool Database::saveRecord(const Certificate& certificate, const Block& block)
{
    lastError.clear();

    if (certificate.getCertificateID().trimmed().isEmpty())
    {
        lastError = "Certificate ID cannot be empty.";
        return false;
    }

    if (certificate.getCertificateID() != block.getCertificateID())
    {
        lastError = "Certificate ID mismatch.";
        return false;
    }

    if (Block::generateHash(certificate.getData()) != block.getCertificateHash())
    {
        lastError = "Certificate hash mismatch.";
        return false;
    }

    if (block.calculateHash() != block.getHash())
    {
        lastError = "Invalid block hash.";
        return false;
    }

    if (!db.transaction())
    {
        lastError = db.lastError().text();
        return false;
    }

    QSqlQuery query(db);

    query.prepare("INSERT INTO certificates (certificate_id, student_name, qualification, institution, issue_date) VALUES (?, ?, ?, ?, ?)");

    query.addBindValue(certificate.getCertificateID());
    query.addBindValue(certificate.getStudentName());
    query.addBindValue(certificate.getQualification());
    query.addBindValue(certificate.getInstitution());
    query.addBindValue(certificate.getIssueDate());

    if (!query.exec())
    {
        lastError = query.lastError().text();
        db.rollback();
        return false;
    }

    query.prepare("INSERT INTO blockchain (block_index, certificate_id, certificate_hash, timestamp, previous_hash, block_hash) VALUES (?, ?, ?, ?, ?, ?)");

    query.addBindValue(block.getIndex());
    query.addBindValue(block.getCertificateID());
    query.addBindValue(block.getCertificateHash());
    query.addBindValue(block.getTimestamp());
    query.addBindValue(block.getPreviousHash());
    query.addBindValue(block.getHash());

    if (!query.exec())
    {
        lastError = query.lastError().text();
        db.rollback();
        return false;
    }

    if (!db.commit())
    {
        lastError = db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}

// Load Blockchain from Database

bool Database::loadBlockchain(Blockchain& blockchain)
{
    lastError.clear();

    QSqlQuery query(db);

    if (!query.exec("SELECT block_index, certificate_id, certificate_hash, timestamp, previous_hash, block_hash FROM blockchain ORDER BY block_index ASC"))
    {
        lastError = query.lastError().text();
        return false;
    }

    blockchain.clear();

    while (query.next())
    {
        int index = query.value(0).toInt();
        QString certificateID = query.value(1).toString();
        QString certificateHash = query.value(2).toString();
        QString timestamp = query.value(3).toString();
        QString previousHash = query.value(4).toString();
        QString hash = query.value(5).toString();

        if (!blockchain.restoreBlock(index, certificateID, certificateHash, timestamp, previousHash, hash))
        {
            lastError = "Failed to restore blockchain block.";
            blockchain.clear();
            return false;
        }
    }

    if (query.lastError().isValid())
    {
        lastError = query.lastError().text();
        blockchain.clear();
        return false;
    }

    if (!blockchain.validateChain())
    {
        lastError = "Blockchain integrity check failed.";
        return false;
    }

    return true;
}

// Return Last Error

QString Database::getLastError() const
{
    return lastError;
}