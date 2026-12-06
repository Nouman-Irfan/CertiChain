#pragma once
#include <QString>
#include "Certificate.h"

class Block
{
private:
    int index;
    QString certificateID;
    QString certificateHash;
    QString timestamp;
    QString previousHash;
    QString hash;

public:
    Block* next;

    // Constructor for New Block
    Block(int index, const Certificate& certificate, QString previousHash);

    // Constructor for Stored Block
    Block(int index, QString certificateID, QString certificateHash, QString timestamp, QString previousHash, QString hash);

    // Getters
    int getIndex() const;
    QString getCertificateID() const;
    QString getCertificateHash() const;
    QString getTimestamp() const;
    QString getPreviousHash() const;
    QString getHash() const;

    // Hashing Functions
    QString calculateHash() const;
    static QString generateHash(QString data);
};