#include "Blockchain.h"

// Constructor

Blockchain::Blockchain()
{
    head = nullptr;
    tail = nullptr;
    size = 0;
}

// Destructor

Blockchain::~Blockchain()
{
    clear();
}

// Add Block

bool Blockchain::addBlock(const Certificate& certificate)
{
    if (certificate.getCertificateID().trimmed().isEmpty())
    {
        return false;
    }

    // Prevent duplicate certificate IDs

    if (searchBlock(certificate.getCertificateID()) != nullptr)
    {
        return false;
    }

    Block* newBlock = new Block(size, certificate, getLastHash());

    if (head == nullptr)
    {
        head = newBlock;
        tail = newBlock;
    }
    else
    {
        tail->next = newBlock;
        tail = newBlock;
    }

    size++;

    return true;
}

// Restore Stored Block

bool Blockchain::restoreBlock(int index, QString certificateID, QString certificateHash, QString timestamp, QString previousHash, QString hash)
{
    if (index != size)
    {
        return false;
    }

    if (certificateID.trimmed().isEmpty())
    {
        return false;
    }

    if (searchBlock(certificateID) != nullptr)
    {
        return false;
    }

    Block* newBlock = new Block(index, certificateID, certificateHash, timestamp, previousHash, hash);

    if (head == nullptr)
    {
        head = newBlock;
        tail = newBlock;
    }
    else
    {
        tail->next = newBlock;
        tail = newBlock;
    }

    size++;

    return true;
}

// Search Block

const Block* Blockchain::searchBlock(QString certificateID) const
{
    const Block* current = head;

    while (current != nullptr)
    {
        if (current->getCertificateID() == certificateID)
        {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// Validate Blockchain

bool Blockchain::validateChain() const
{
    const Block* current = head;
    const Block* last = nullptr;

    QString previousHash = QString(64, QChar('0'));

    int expectedIndex = 0;

    while (current != nullptr)
    {
        if (expectedIndex >= size)
        {
            return false;
        }

        if (current->getIndex() != expectedIndex)
        {
            return false;
        }

        if (current->getHash() != current->calculateHash())
        {
            return false;
        }

        if (current->getPreviousHash() != previousHash)
        {
            return false;
        }

        previousHash = current->getHash();

        last = current;
        current = current->next;

        expectedIndex++;
    }

    return expectedIndex == size && last == tail;
}

// Verify Certificate

bool Blockchain::verifyCertificate(const Certificate& certificate) const
{
    if (!validateChain())
    {
        return false;
    }

    const Block* block = searchBlock(certificate.getCertificateID());

    if (block == nullptr)
    {
        return false;
    }

    QString calculatedHash = Block::generateHash(certificate.getData());

    return calculatedHash == block->getCertificateHash();
}

// Delete All Blocks

void Blockchain::clear()
{
    Block* current = head;

    while (current != nullptr)
    {
        Block* temp = current;

        current = current->next;

        delete temp;
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
}

// Getters

const Block* Blockchain::getHead() const
{
    return head;
}

int Blockchain::getSize() const
{
    return size;
}

QString Blockchain::getLastHash() const
{
    if (tail == nullptr)
    {
        return QString(64, QChar('0'));
    }

    return tail->getHash();
}