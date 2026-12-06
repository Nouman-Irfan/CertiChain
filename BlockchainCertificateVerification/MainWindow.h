#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QButtonGroup>
#include <QMessageBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QFormLayout>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QScrollArea>
#include <QFont>
#include <QDialog>
#include "AuthManager.h"
#include "CertificateManager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:

    // Backend

    CertificateManager manager;

    // Main Interface

    QWidget* mainContainer;
    QFrame* sidebar;
    QStackedWidget* stackedWidget;

    // Navigation Buttons

    QPushButton* dashboardButton;
    QPushButton* issueButton;
    QPushButton* verifyButton;
    QPushButton* recordsButton;
    QPushButton* blockchainButton;
    QPushButton* systemCheckButton;
    QPushButton* logoutButton;

    QButtonGroup* navigationGroup;

    // Application Pages

    QWidget* dashboardPage;
    QWidget* issuePage;
    QWidget* verifyPage;
    QWidget* recordsPage;
    QWidget* blockchainPage;
    QWidget* systemCheckPage;

    // Dashboard Statistics

    QLabel* totalCertificatesLabel;
    QLabel* totalBlocksLabel;
    QLabel* chainStatusLabel;

    // Interface Functions

    void setupInterface();
    void setupSidebar();
    void setupPages();
    void applyStyles();
    void connectNavigation();
    void refreshDashboard();

    QPushButton* createNavigationButton(QString text);
    QWidget* createPlaceholderPage(QString title, QString description);
    QFrame* createStatCard(QString title, QLabel*& valueLabel);

    // Issue Certificate Form

    QLineEdit* certificateIDInput;
    QLineEdit* studentNameInput;
    QLineEdit* qualificationInput;
    QLineEdit* institutionInput;
    QDateEdit* issueDateInput;

    QPushButton* submitCertificateButton;
    QPushButton* clearFormButton;

    // Issue Certificate Functions

    QWidget* createIssuePage();
    void issueCertificate();
    void clearCertificateForm();

    // Verify Certificate Page

    QLineEdit* verifyIDInput;
    QPushButton* verifySubmitButton;

    QLabel* verificationStatus;
    QLabel* verifiedIDLabel;
    QLabel* verifiedNameLabel;
    QLabel* verifiedQualificationLabel;
    QLabel* verifiedInstitutionLabel;
    QLabel* verifiedDateLabel;

    QFrame* verificationResultCard;

    // Verification Functions

    QWidget* createVerifyPage();
    void verifyCertificate();

    // Certificate Records Page

    QTableWidget* recordsTable;
    QLineEdit* recordsSearchInput;
    QLabel* recordsCountLabel;
    QPushButton* refreshRecordsButton;

    // Certificate Records Functions

    QWidget* createRecordsPage();
    void refreshRecords();
    void filterRecords();

    // Blockchain Explorer

    QScrollArea* blockchainScrollArea;
    QWidget* blockchainContainer;
    QVBoxLayout* blockchainLayout;

    QLabel* blockchainCountLabel;
    QLabel* blockchainIntegrityLabel;

    QPushButton* refreshBlockchainButton;

    // Blockchain Explorer Functions

    QWidget* createBlockchainPage();
    QFrame* createBlockCard(const Block* block);
    void refreshBlockchain();

    // System Check Page

    QLabel* systemStatusLabel;
    QTableWidget* systemCheckTable;
    QPushButton* runSystemCheckButton;

    // System Check Functions

    QWidget* createSystemCheckPage();
    void runSystemCheck();
    void addCheckResult(QString testName, bool passed, QString details);

    // Tampering Demonstration

    QLineEdit* tamperIDInput;
    QLineEdit* tamperNameInput;

    QLabel* originalHashLabel;
    QLabel* modifiedHashLabel;
    QLabel* tamperStatusLabel;

    QPushButton* simulateTamperButton;

    // Tampering Functions

    QFrame* createTamperCard();
    void simulateTampering();

    // User Role

    bool adminAccess;

    // Access Control

    void applyAccessControl();

    // Password Management

    QPushButton* changePasswordButton;

    void changePassword();

    // Session Management

    bool logoutRequested;

    void logout();

    // Tampering Demonstration Page

    QPushButton* tamperButton;
    QWidget* tamperPage;

    QWidget* createTamperPage();

public:

    MainWindow(bool isAdmin, QWidget* parent = nullptr);
    ~MainWindow();
    bool isLogoutRequested() const;
};