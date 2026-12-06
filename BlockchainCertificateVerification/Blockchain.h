#pragma once
#include "Block.h"

class Blockchain
{
private:
    Block* head;
    Block* tail;
    int size;

public:
    // Constructor and Destructor
    Blockchain();
    ~Blockchain();

    // Prevent Shallow Copy
    Blockchain(const Blockchain&) = delete;
    Blockchain& operator=(const Blockchain&) = delete;

    // Linked List Operations
    bool addBlock(const Certificate& certificate);
    const Block* searchBlock(QString certificateID) const;
    void clear();

    // Restore Stored Block
    bool restoreBlock(int index, QString certificateID, QString certificateHash, QString timestamp, QString previousHash, QString hash);

    // Blockchain Verification
    bool validateChain() const;
    bool verifyCertificate(const Certificate& certificate) const;

    // Getters
    const Block* getHead() const;
    int getSize() const;
    QString getLastHash() const;
};