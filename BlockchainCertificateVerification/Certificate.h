#pragma once
#include <QString>

class Certificate
{
private:
    QString certificateID;
    QString studentName;
    QString qualification;
    QString institution;
    QString issueDate;

public:

    // Constructors
    Certificate();

    Certificate(QString id, QString name,
        QString qualification,
        QString institution,
        QString date);

    // Setters
    void setCertificateID(QString id);
    void setStudentName(QString name);
    void setQualification(QString qualification);
    void setInstitution(QString institution);
    void setIssueDate(QString date);

    // Getters
    QString getCertificateID() const;
    QString getStudentName() const;
    QString getQualification() const;
    QString getInstitution() const;
    QString getIssueDate() const;

    // Combine certificate data for hashing
    QString getData() const;
};