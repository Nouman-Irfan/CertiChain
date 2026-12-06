#include "Certificate.h"

// Default Constructor
Certificate::Certificate()
{
    certificateID = "";
    studentName = "";
    qualification = "";
    institution = "";
    issueDate = "";
}

// Parameterized Constructor
Certificate::Certificate(QString id, QString name,
    QString qualification,
    QString institution,
    QString date)
{
    certificateID = id;
    studentName = name;
    this->qualification = qualification;
    this->institution = institution;
    issueDate = date;
}

// Setters

void Certificate::setCertificateID(QString id)
{
    certificateID = id;
}

void Certificate::setStudentName(QString name)
{
    studentName = name;
}

void Certificate::setQualification(QString qualification)
{
    this->qualification = qualification;
}

void Certificate::setInstitution(QString institution)
{
    this->institution = institution;
}

void Certificate::setIssueDate(QString date)
{
    issueDate = date;
}

// Getters

QString Certificate::getCertificateID() const
{
    return certificateID;
}

QString Certificate::getStudentName() const
{
    return studentName;
}

QString Certificate::getQualification() const
{
    return qualification;
}

QString Certificate::getInstitution() const
{
    return institution;
}

QString Certificate::getIssueDate() const
{
    return issueDate;
}

// Combine Certificate Data

QString Certificate::getData() const
{
    return QString::number(certificateID.length()) + ":" + certificateID
        + QString::number(studentName.length()) + ":" + studentName
        + QString::number(qualification.length()) + ":" + qualification
        + QString::number(institution.length()) + ":" + institution
        + QString::number(issueDate.length()) + ":" + issueDate;
}