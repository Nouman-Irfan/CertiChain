#include "Block.h"
#include <QCryptographicHash>
#include <QDateTime>

// Constructor

Block::Block(int index, const Certificate& certificate,
    QString previousHash)
{
    this->index = index;

    certificateID = certificate.getCertificateID();

    certificateHash = generateHash(certificate.getData());

    timestamp = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);

    this->previousHash = previousHash;

    next = nullptr;

    hash = calculateHash();
}

// Constructor for Restoring Stored Blocks

Block::Block(int index, QString certificateID, QString certificateHash, QString timestamp, QString previousHash, QString hash)
{
    this->index = index;
    this->certificateID = certificateID;
    this->certificateHash = certificateHash;
    this->timestamp = timestamp;
    this->previousHash = previousHash;
    this->hash = hash;

    next = nullptr;
}

// Getters

int Block::getIndex() const
{
    return index;
}

QString Block::getCertificateID() const
{
    return certificateID;
}

QString Block::getCertificateHash() const
{
    return certificateHash;
}

QString Block::getTimestamp() const
{
    return timestamp;
}

QString Block::getPreviousHash() const
{
    return previousHash;
}

QString Block::getHash() const
{
    return hash;
}

// Generate SHA-256 Hash

QString Block::generateHash(QString data)
{
    QByteArray result = QCryptographicHash::hash(
        data.toUtf8(),
        QCryptographicHash::Sha256
    );

    return QString::fromLatin1(result.toHex());
}

// Calculate Current Block Hash

QString Block::calculateHash() const
{
    QString data = QString::number(index) + ":"
        + QString::number(certificateID.length()) + ":"
        + certificateID
        + certificateHash
        + timestamp
        + previousHash;

    return generateHash(data);
}