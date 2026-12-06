#include "CertificateManager.h"

// Constructor

CertificateManager::CertificateManager()
{
    initialized = false;
    lastError = "";
    adminAccess = false;
}

// Initialize System

bool CertificateManager::initialize()
{
    lastError.clear();
    initialized = false;

    if (!database.openDatabase())
    {
        lastError = database.getLastError();
        return false;
    }

    if (!database.createTables())
    {
        lastError = database.getLastError();
        return false;
    }

    if (!database.loadBlockchain(blockchain))
    {
        lastError = database.getLastError();
        return false;
    }

    initialized = true;

    return true;
}

// Issue Certificate

bool CertificateManager::issueCertificate(const Certificate& certificate)
{
    if (!adminAccess)
    {
        lastError = "Access denied. Administrator privileges are required.";
        return false;
    }

    lastError.clear();

    if (!initialized)
    {
        lastError = "System is not initialized.";
        return false;
    }

    if (certificate.getCertificateID().trimmed().isEmpty() || certificate.getStudentName().trimmed().isEmpty() || certificate.getQualification().trimmed().isEmpty() || certificate.getInstitution().trimmed().isEmpty() || certificate.getIssueDate().trimmed().isEmpty())
    {
        lastError = "All certificate fields are required.";
        return false;
    }

    if (!blockchain.validateChain())
    {
        lastError = "Blockchain integrity check failed.";
        return false;
    }

    bool exists = database.certificateExists(certificate.getCertificateID());

    if (!database.getLastError().isEmpty())
    {
        lastError = database.getLastError();
        return false;
    }

    if (exists || blockchain.searchBlock(certificate.getCertificateID()) != nullptr)
    {
        lastError = "Certificate ID already exists.";
        return false;
    }

    // Create Temporary Block

    Block newBlock(blockchain.getSize(), certificate, blockchain.getLastHash());

    // Save Certificate and Block

    if (!database.saveRecord(certificate, newBlock))
    {
        lastError = database.getLastError();
        return false;
    }

    // Insert Saved Block into Linked List

    if (!blockchain.restoreBlock(newBlock.getIndex(), newBlock.getCertificateID(), newBlock.getCertificateHash(), newBlock.getTimestamp(), newBlock.getPreviousHash(), newBlock.getHash()))
    {
        initialized = false;
        lastError = "Record saved, but blockchain restoration failed. Restart the application.";
        return false;
    }

    return true;
}

// Search Certificate

bool CertificateManager::searchCertificate(QString certificateID, Certificate& certificate)
{
    lastError.clear();

    if (!initialized)
    {
        lastError = "System is not initialized.";
        return false;
    }

    if (!database.getCertificate(certificateID, certificate))
    {
        lastError = database.getLastError();

        if (lastError.isEmpty())
        {
            lastError = "Certificate not found.";
        }

        return false;
    }

    return true;
}

// Verify Certificate

bool CertificateManager::verifyCertificate(QString certificateID)
{
    lastError.clear();

    Certificate certificate;

    if (!searchCertificate(certificateID, certificate))
    {
        return false;
    }

    if (!blockchain.validateChain())
    {
        lastError = "Blockchain integrity check failed.";
        return false;
    }

    if (!blockchain.verifyCertificate(certificate))
    {
        lastError = "Certificate verification failed. Record mismatch detected.";
        return false;
    }

    return true;
}

// Get Total Certificates

int CertificateManager::getTotalCertificates()
{
    lastError.clear();

    if (!initialized)
    {
        lastError = "System is not initialized.";
        return -1;
    }

    int count = database.getCertificateCount();

    if (count == -1)
    {
        lastError = database.getLastError();
    }

    return count;
}

// Get Total Blocks

int CertificateManager::getTotalBlocks() const
{
    return blockchain.getSize();
}

// Check Blockchain Integrity

bool CertificateManager::isBlockchainValid() const
{
    if (!initialized)
    {
        return false;
    }

    return blockchain.validateChain();
}

// Check System Initialization

bool CertificateManager::isInitialized() const
{
    return initialized;
}

// Get Blockchain Head

const Block* CertificateManager::getBlockchainHead() const
{
    return blockchain.getHead();
}

// Get Last Error

QString CertificateManager::getLastError() const
{
    return lastError;
}

// Set Administrator Permission

void CertificateManager::setAdminAccess(bool access)
{
    adminAccess = access;
}

// Check Administrator Permission

bool CertificateManager::hasAdminAccess() const
{
    return adminAccess;
}