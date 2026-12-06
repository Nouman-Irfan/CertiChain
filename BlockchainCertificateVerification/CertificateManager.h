#pragma once
#include "Database.h"
#include "Blockchain.h"
#include "Certificate.h"

class CertificateManager
{
private:
    Database database;
    Blockchain blockchain;
    QString lastError;
    bool initialized;

    // Administrator Permission

    bool adminAccess;

public:
    // Constructor
    CertificateManager();

    // System Initialization
    bool initialize();

    // Certificate Operations
    bool issueCertificate(const Certificate& certificate);
    bool searchCertificate(QString certificateID, Certificate& certificate);
    bool verifyCertificate(QString certificateID);

    // System Statistics
    int getTotalCertificates();
    int getTotalBlocks() const;
    bool isBlockchainValid() const;
    bool isInitialized() const;

    // Blockchain Access
    const Block* getBlockchainHead() const;

    // Error Handling
    QString getLastError() const;

    // Access Control

    void setAdminAccess(bool access);
    bool hasAdminAccess() const;
};