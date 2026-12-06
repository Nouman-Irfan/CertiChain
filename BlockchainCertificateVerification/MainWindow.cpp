#include <QDate>
#include <QColor>
#include <QStyle>
#include <QIcon>
#include <QSize>
#include <QPixmap>
#include <QSizePolicy>
#include <QScreen>
#include <QApplication>
#include <QRect>
#include "MainWindow.h"

// Constructor

MainWindow::MainWindow(bool isAdmin, QWidget* parent) : QMainWindow(parent)
{
    adminAccess = isAdmin;
    logoutRequested = false;
    manager.setAdminAccess(adminAccess);

    setWindowTitle("CertiChain - Certificate Verification System");

    // Adaptive Window Dimensions

    QScreen* screen = QApplication::primaryScreen();

    QRect availableGeometry = screen->availableGeometry();

    int windowWidth = qMin(1280, availableGeometry.width() - 40);
    int windowHeight = qMin(800, availableGeometry.height() - 40);

    setMinimumSize(qMin(900, windowWidth), qMin(550, windowHeight));

    // Initialize Interface

    setupInterface();
    applyStyles();
    connectNavigation();
    applyAccessControl();

    // Resize and Center Window

    resize(windowWidth, windowHeight);
    move(availableGeometry.center() - rect().center());

    // Initialize Backend

    if (!manager.initialize())
    {
        QMessageBox::critical(this, "Initialization Error", manager.getLastError());

        issueButton->setEnabled(false);
        verifyButton->setEnabled(false);
        recordsButton->setEnabled(false);
        blockchainButton->setEnabled(false);
        systemCheckButton->setEnabled(false);
        tamperButton->setEnabled(false);
    }

    refreshDashboard();
}

// Destructor

MainWindow::~MainWindow()
{}

// Main Interface

void MainWindow::setupInterface()
{
    mainContainer = new QWidget(this);

    mainContainer->setObjectName("mainContainer");

    setCentralWidget(mainContainer);

    QHBoxLayout* mainLayout = new QHBoxLayout(mainContainer);

    mainLayout->setContentsMargins(0, 0, 0, 0);

    mainLayout->setSpacing(0);

    sidebar = new QFrame();

    sidebar->setObjectName("sidebar");

    sidebar->setFixedWidth(240);

    stackedWidget = new QStackedWidget();

    stackedWidget->setObjectName("stackedWidget");

    mainLayout->addWidget(sidebar);

    mainLayout->addWidget(stackedWidget, 1);

    setupSidebar();

    setupPages();
}

// Create Navigation Button

QPushButton* MainWindow::createNavigationButton(QString text)
{
    QPushButton* button = new QPushButton(text);

    button->setObjectName("navigationButton");
    button->setFixedHeight(40);
    button->setIconSize(QSize(18, 18));
    button->setCursor(Qt::PointingHandCursor);
    button->setCheckable(true);

    return button;
}

// Setup Sidebar

void MainWindow::setupSidebar()
{
    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);

    sidebarLayout->setContentsMargins(16, 20, 16, 15);

    sidebarLayout->setSpacing(6);

    // CertiChain Branding

    QLabel* logo = new QLabel();

    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);

    QPixmap logoPixmap(":/branding/logo-white.png");

    logo->setPixmap(logoPixmap.scaled(200, 65, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QLabel* subtitle = new QLabel("CERTIFICATE MANAGEMENT");

    subtitle->setObjectName("subtitle");

    subtitle->setAlignment(Qt::AlignCenter);

    sidebarLayout->addWidget(logo);

    sidebarLayout->addWidget(subtitle);

    QLabel* roleLabel = new QLabel();

    roleLabel->setAlignment(Qt::AlignCenter);
    roleLabel->setObjectName("roleLabel");

    if (adminAccess)
    {
        roleLabel->setText("ADMINISTRATOR");
        roleLabel->setStyleSheet("background-color: #1E3A8A; color: #93C5FD; padding: 8px; border-radius: 6px; font-size: 11px; font-weight: bold;");
    }
    else
    {
        roleLabel->setText("GUEST ACCESS");
        roleLabel->setStyleSheet("background-color: #334155; color: #CBD5E1; padding: 8px; border-radius: 6px; font-size: 11px; font-weight: bold;");
    }

    sidebarLayout->addSpacing(8);
    sidebarLayout->addWidget(roleLabel);

    sidebarLayout->addSpacing(20);

    QFrame* separator = new QFrame();

    separator->setObjectName("separator");

    separator->setFixedHeight(1);

    sidebarLayout->addWidget(separator);

    sidebarLayout->addSpacing(15);

    QLabel* menuLabel = new QLabel("WORKSPACE");

    menuLabel->setObjectName("menuLabel");

    sidebarLayout->addWidget(menuLabel);

    dashboardButton = createNavigationButton("Dashboard");

    issueButton = createNavigationButton("Issue Certificate");

    verifyButton = createNavigationButton("Verify Certificate");

    recordsButton = createNavigationButton("All Records");

    blockchainButton = createNavigationButton("Blockchain Explorer");

    systemCheckButton = createNavigationButton("System Check");

    tamperButton = createNavigationButton("Tampering Demonstration");

    tamperButton->setIcon(style()->standardIcon(QStyle::SP_MessageBoxWarning));

    tamperButton->setToolTip("Simulate certificate modifications and detect hash mismatches");

    logoutButton = createNavigationButton("Logout");

    logoutButton->setCheckable(false);

    logoutButton->setObjectName("logoutButton");

    navigationGroup = new QButtonGroup(this);

    navigationGroup->setExclusive(true);

    navigationGroup->addButton(dashboardButton);

    navigationGroup->addButton(issueButton);

    navigationGroup->addButton(verifyButton);

    navigationGroup->addButton(recordsButton);

    navigationGroup->addButton(blockchainButton);

    navigationGroup->addButton(systemCheckButton);
    navigationGroup->addButton(tamperButton);

    // Navigation Icons

    dashboardButton->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));

    issueButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogNewFolder));

    verifyButton->setIcon(style()->standardIcon(QStyle::SP_DialogApplyButton));

    recordsButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogDetailedView));

    blockchainButton->setIcon(style()->standardIcon(QStyle::SP_DirIcon));

    systemCheckButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));

    logoutButton->setIcon(style()->standardIcon(QStyle::SP_DialogCloseButton));

    sidebarLayout->addWidget(dashboardButton);

    sidebarLayout->addWidget(issueButton);

    sidebarLayout->addWidget(verifyButton);

    sidebarLayout->addWidget(recordsButton);

    sidebarLayout->addWidget(blockchainButton);

    sidebarLayout->addWidget(systemCheckButton);

    sidebarLayout->addWidget(tamperButton);

    sidebarLayout->addStretch();

    changePasswordButton = createNavigationButton("Change Password");
    changePasswordButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogContentsView));
    changePasswordButton->setCheckable(false);

    sidebarLayout->addWidget(changePasswordButton);

    sidebarLayout->addWidget(logoutButton);

    QLabel* versionLabel = new QLabel("CertiChain v1.0.1");

    versionLabel->setObjectName("versionLabel");

    versionLabel->setAlignment(Qt::AlignCenter);

    sidebarLayout->addWidget(versionLabel);

    dashboardButton->setChecked(true);

    dashboardButton->setToolTip("View certificate statistics and blockchain health");

    issueButton->setToolTip("Register a new academic certificate");

    verifyButton->setToolTip("Verify a registered certificate");

    recordsButton->setToolTip("Search and view registered certificates");

    blockchainButton->setToolTip("Explore blockchain nodes and hash connections");

    systemCheckButton->setToolTip("Run system diagnostics and tampering simulations");

    changePasswordButton->setToolTip("Change administrator credentials");

    logoutButton->setToolTip("End the current session");
}

// Create Statistics Card

QFrame* MainWindow::createStatCard(QString title, QLabel*& valueLabel)
{
    QFrame* card = new QFrame();

    card->setObjectName("statCard");

    card->setMinimumHeight(140);

    QVBoxLayout* cardLayout = new QVBoxLayout(card);

    cardLayout->setContentsMargins(24, 20, 24, 20);

    QLabel* titleLabel = new QLabel(title);

    titleLabel->setObjectName("cardTitle");

    valueLabel = new QLabel("0");

    valueLabel->setObjectName("cardValue");

    cardLayout->addWidget(titleLabel);

    cardLayout->addSpacing(10);

    cardLayout->addWidget(valueLabel);

    cardLayout->addStretch();

    return card;
}

// Create Placeholder Page

QWidget* MainWindow::createPlaceholderPage(QString title, QString description)
{
    QWidget* page = new QWidget();

    QVBoxLayout* layout = new QVBoxLayout(page);

    layout->setContentsMargins(35, 35, 35, 35);

    QLabel* titleLabel = new QLabel(title);

    titleLabel->setObjectName("pageTitle");

    QLabel* descriptionLabel = new QLabel(description);

    descriptionLabel->setObjectName("pageDescription");

    descriptionLabel->setWordWrap(true);

    layout->addWidget(titleLabel);

    layout->addWidget(descriptionLabel);

    layout->addStretch();

    return page;
}

// Setup Application Pages

void MainWindow::setupPages()
{
    dashboardPage = new QWidget();

    QVBoxLayout* dashboardLayout = new QVBoxLayout(dashboardPage);

    dashboardLayout->setContentsMargins(35, 35, 35, 35);

    dashboardLayout->setSpacing(20);

    QLabel* dashboardTitle = new QLabel("Dashboard");

    dashboardTitle->setObjectName("pageTitle");

    QLabel* dashboardDescription = new QLabel("Monitor your certificates and blockchain integrity.");

    dashboardDescription->setObjectName("pageDescription");

    dashboardLayout->addWidget(dashboardTitle);

    dashboardLayout->addWidget(dashboardDescription);

    QHBoxLayout* cardsLayout = new QHBoxLayout();

    cardsLayout->setSpacing(18);

    cardsLayout->addWidget(createStatCard("TOTAL CERTIFICATES", totalCertificatesLabel));

    cardsLayout->addWidget(createStatCard("BLOCKCHAIN BLOCKS", totalBlocksLabel));

    cardsLayout->addWidget(createStatCard("CHAIN INTEGRITY", chainStatusLabel));

    dashboardLayout->addLayout(cardsLayout);

    QFrame* informationCard = new QFrame();

    informationCard->setObjectName("statCard");

    QVBoxLayout* informationLayout = new QVBoxLayout(informationCard);

    informationLayout->setContentsMargins(25, 25, 25, 25);

    QLabel* informationTitle = new QLabel("Blockchain Overview");

    informationTitle->setObjectName("sectionTitle");

    QLabel* informationText = new QLabel("CertiChain uses SHA-256 cryptographic hashing, a custom singly linked list and SQLite database storage to provide tamper-evident certificate verification.");

    informationText->setObjectName("pageDescription");

    informationText->setWordWrap(true);

    informationLayout->addWidget(informationTitle);

    informationLayout->addWidget(informationText);

    dashboardLayout->addWidget(informationCard);

    dashboardLayout->addStretch();

    issuePage = createIssuePage();

    verifyPage = createVerifyPage();

    recordsPage = createRecordsPage();

    blockchainPage = createBlockchainPage();

    systemCheckPage = createSystemCheckPage();

    tamperPage = createTamperPage();

    stackedWidget->addWidget(dashboardPage);

    stackedWidget->addWidget(issuePage);

    stackedWidget->addWidget(verifyPage);

    stackedWidget->addWidget(recordsPage);

    stackedWidget->addWidget(blockchainPage);

    stackedWidget->addWidget(systemCheckPage);

    stackedWidget->addWidget(tamperPage);

    stackedWidget->setCurrentWidget(dashboardPage);
}

// Connect Navigation

void MainWindow::connectNavigation()
{
    connect(dashboardButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(dashboardPage);

            refreshDashboard();
        });

    connect(issueButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(issuePage);
        });

    connect(verifyButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(verifyPage);
        });

    connect(recordsButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(recordsPage);
            refreshRecords();
        });

    connect(blockchainButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(blockchainPage);
            refreshBlockchain();
        });

    connect(systemCheckButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(systemCheckPage);
            runSystemCheck();
        });

    connect(tamperButton, &QPushButton::clicked, this, [this]()
        {
            stackedWidget->setCurrentWidget(tamperPage);
        });

    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logout);

    connect(changePasswordButton, &QPushButton::clicked, this, &MainWindow::changePassword);
}

// Refresh Dashboard Statistics

void MainWindow::refreshDashboard()
{
    int certificateCount = manager.getTotalCertificates();

    if (certificateCount < 0)
    {
        totalCertificatesLabel->setText("Unavailable");
    }
    else
    {
        totalCertificatesLabel->setText(QString::number(certificateCount));
    }

    totalBlocksLabel->setText(QString::number(manager.getTotalBlocks()));

    if (!manager.isInitialized())
    {
        chainStatusLabel->setText("Unavailable");

        chainStatusLabel->setStyleSheet("color: #64748B;");
    }
    else if (manager.isBlockchainValid())
    {
        chainStatusLabel->setText("Valid");

        chainStatusLabel->setStyleSheet("color: #16A34A;");
    }
    else
    {
        chainStatusLabel->setText("Invalid");

        chainStatusLabel->setStyleSheet("color: #DC2626;");
    }
}

// Application Styling

void MainWindow::applyStyles()
{
    setStyleSheet(R"(

        QWidget
        {
            font-family: "Segoe UI";
            font-size: 14px;
        }

        QWidget#mainContainer,
        QStackedWidget#stackedWidget
        {
            background-color: #F8FAFC;
            color: #0F172A;
        }

        QFrame#sidebar
        {
            background-color: #0F172A;
            border: none;
        }

        QLabel#logo
        {
            color: #FFFFFF;
            font-size: 30px;
            font-weight: bold;
        }

        QLabel#subtitle
        {
            color: #94A3B8;
            font-size: 10px;
            font-weight: bold;
        }

        QFrame#separator
        {
            background-color: #334155;
            border: none;
        }

        QLabel#menuLabel
        {
            color: #64748B;
            font-size: 11px;
            font-weight: bold;
            padding: 8px;
        }

        QPushButton#navigationButton,
        QPushButton#logoutButton
        {
            background-color: transparent;
            color: #CBD5E1;
            text-align: left;
            padding-left: 16px;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: 500;
        }

        QPushButton#navigationButton:hover
        {
            background-color: #1E293B;
            color: #FFFFFF;
        }

        QPushButton#navigationButton:checked
        {
            background-color: #2563EB;
            color: #FFFFFF;
        }

        QPushButton#navigationButton:disabled
        {
            color: #64748B;
        }

        QPushButton#logoutButton:hover
        {
            background-color: #991B1B;
            color: #FFFFFF;
        }

        QLabel#versionLabel
        {
            color: #64748B;
            font-size: 11px;
        }

        QLabel#pageTitle
        {
            color: #0F172A;
            font-size: 32px;
            font-weight: bold;
        }

        QLabel#pageDescription
        {
            color: #64748B;
            font-size: 14px;
        }

        QLabel#sectionTitle
        {
            color: #0F172A;
            font-size: 20px;
            font-weight: bold;
        }

        QFrame#statCard
        {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 14px;
        }

        QLabel#cardTitle
        {
            color: #64748B;
            font-size: 12px;
            font-weight: bold;
            border: none;
        }

        QLabel#cardValue
        {
            color: #0F172A;
            font-size: 36px;
            font-weight: bold;
            border: none;
        }

        QLineEdit,
        QDateEdit
        {
            background-color: #FFFFFF;
            color: #0F172A;
            border: 1px solid #CBD5E1;
            border-radius: 8px;
            padding: 10px 14px;
            min-height: 24px;
            font-size: 14px;
            selection-background-color: #2563EB;
        }

        QLineEdit:hover,
        QDateEdit:hover
        {
            border: 1px solid #94A3B8;
        }

        QLineEdit:focus,
        QDateEdit:focus
        {
            border: 2px solid #2563EB;
        }

        QPushButton#primaryButton
        {
            background-color: #2563EB;
            color: #FFFFFF;
            border: none;
            border-radius: 8px;
            padding: 12px 25px;
            font-weight: bold;
        }

        QPushButton#primaryButton:hover
        {
            background-color: #1D4ED8;
        }

        QPushButton#primaryButton:pressed
        {
            background-color: #1E40AF;
        }

        QPushButton#secondaryButton
        {
            background-color: #FFFFFF;
            color: #475569;
            border: 1px solid #CBD5E1;
            border-radius: 8px;
            padding: 12px 25px;
        }

        QPushButton#secondaryButton:hover
        {
            background-color: #F1F5F9;
        }

        QFrame#informationCard
        {
            background-color: #EFF6FF;
            border: 1px solid #BFDBFE;
            border-radius: 12px;
            padding: 15px;
        }

        QFrame#statCard QLabel
        {
            color: #0F172A;
        }

        QCalendarWidget
        {
            background-color: #FFFFFF;
            color: #0F172A;
        }

        QLabel#verificationStatus
        {
            background-color: #EFF6FF;
            color: #1D4ED8;
            border: 1px solid #BFDBFE;
            border-radius: 10px;
            padding: 20px;
            font-size: 14px;
            font-weight: bold;
        }

        QTableWidget#recordsTable
        {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
        }

        QTableWidget#recordsTable
        {
            background-color: #FFFFFF;
            alternate-background-color: #F8FAFC;
            color: #0F172A;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            gridline-color: #E2E8F0;
            selection-background-color: #DBEAFE;
            selection-color: #1E3A8A;
            outline: none;
        }

        QTableWidget#recordsTable::item
        {
            padding: 10px;
            border-bottom: 1px solid #E2E8F0;
        }

        QHeaderView::section
        {
            background-color: #F1F5F9;
            color: #475569;
            font-size: 12px;
            font-weight: bold;
            padding: 16px 8px;
            border: none;
            border-bottom: 1px solid #CBD5E1;
        }

        QScrollBar:vertical
        {
            background-color: #F1F5F9;
            width: 10px;
            border: none;
        }

        QScrollBar::handle:vertical
        {
            background-color: #CBD5E1;
            border-radius: 5px;
            min-height: 25px;
        }

            QScrollBar::add-line:vertical,
            QScrollBar::sub-line:vertical
        {
            height: 0px;
        }

        QScrollArea#blockchainScrollArea
{
    background-color: transparent;
    border: none;
}

QWidget#blockchainContainer
{
    background-color: #F8FAFC;
}

QFrame#blockCard
{
    background-color: #FFFFFF;
    border: 1px solid #CBD5E1;
    border-radius: 14px;
}

QFrame#blockCard QLabel
{
    color: #0F172A;
}

QLabel#blockBadge
{
    background-color: #DBEAFE;
    color: #1D4ED8;
    padding: 8px 12px;
    border-radius: 6px;
    font-size: 11px;
    font-weight: bold;
}

QLabel#hashLabel
{
    background-color: #F1F5F9;
    color: #334155;
    font-family: "Consolas";
    font-size: 12px;
    padding: 10px;
    border: 1px solid #E2E8F0;
    border-radius: 6px;
}

QLabel#pointerLabel
{
    background-color: #EFF6FF;
    color: #1D4ED8;
    padding: 10px;
    border-radius: 6px;
    font-weight: bold;
}

QLabel#chainArrow
{
    color: #2563EB;
    font-size: 32px;
    font-weight: bold;
}

QLabel#chainPointer
{
    color: #475569;
    font-size: 13px;
    font-weight: bold;
    padding: 10px;
}

QLabel#integrityBadge
{
    background-color: #E2E8F0;
    color: #475569;
    padding: 10px;
    border-radius: 8px;
}

QPushButton#dangerButton
{
    background-color: #DC2626;
    color: #FFFFFF;
    border: none;
    border-radius: 8px;
    padding: 12px 20px;
    font-weight: bold;
}

QPushButton#dangerButton:hover
{
    background-color: #B91C1C;
}

QPushButton#dangerButton:pressed
{
    background-color: #991B1B;
}

QDialog#passwordDialog
{
    background-color: #F8FAFC;
    color: #0F172A;
}

QDialog#passwordDialog QLabel
{
    color: #0F172A;
}

QPushButton#primaryButton:disabled
{
    background-color: #CBD5E1;
    color: #64748B;
}

QPushButton#secondaryButton:disabled
{
    background-color: #F1F5F9;
    color: #94A3B8;
}

QPushButton#dangerButton:disabled
{
    background-color: #E2E8F0;
    color: #94A3B8;
}

QLabel#hashLabel
{
    selection-background-color: #2563EB;
    selection-color: #FFFFFF;
}

QToolTip
{
    background-color: #0F172A;
    color: #FFFFFF;
    border: 1px solid #334155;
    padding: 8px;
    border-radius: 6px;
    font-size: 12px;
}

QScrollArea#pageScrollArea
{
    background-color: #F8FAFC;
    border: none;
}

QWidget#scrollContent
{
    background-color: #F8FAFC;
}

QScrollBar::add-page:vertical,
QScrollBar::sub-page:vertical
{
    background-color: #F1F5F9;
}

    )");
}

// Create Issue Certificate Page

QWidget* MainWindow::createIssuePage()
{
    QWidget* page = new QWidget();

    QVBoxLayout* layout = new QVBoxLayout(page);

    layout->setContentsMargins(35, 35, 35, 35);
    layout->setSpacing(20);

    QLabel* title = new QLabel("Issue Certificate");
    title->setObjectName("pageTitle");

    QLabel* description = new QLabel("Register a new academic certificate and secure its record using blockchain.");
    description->setObjectName("pageDescription");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(description);

    // Form Container

    QFrame* formCard = new QFrame();
    formCard->setObjectName("statCard");

    QVBoxLayout* cardLayout = new QVBoxLayout(formCard);

    cardLayout->setContentsMargins(30, 30, 30, 30);
    cardLayout->setSpacing(20);

    QLabel* formTitle = new QLabel("Certificate Information");
    formTitle->setObjectName("sectionTitle");

    cardLayout->addWidget(formTitle);

    // Form Layout

    QFormLayout* formLayout = new QFormLayout();

    formLayout->setHorizontalSpacing(25);
    formLayout->setVerticalSpacing(20);
    formLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);

    // Input Fields

    certificateIDInput = new QLineEdit();
    certificateIDInput->setPlaceholderText("e.g. CERT003");

    studentNameInput = new QLineEdit();
    studentNameInput->setPlaceholderText("Enter student's full name");

    qualificationInput = new QLineEdit();
    qualificationInput->setPlaceholderText("e.g. BS Computer Science");

    institutionInput = new QLineEdit();
    institutionInput->setPlaceholderText("Enter institution name");

    issueDateInput = new QDateEdit(QDate::currentDate());
    issueDateInput->setCalendarPopup(true);
    issueDateInput->setDisplayFormat("dd MMMM yyyy");
    issueDateInput->setMaximumDate(QDate::currentDate());

    // Add Fields

    formLayout->addRow("Certificate ID", certificateIDInput);
    formLayout->addRow("Student Name", studentNameInput);
    formLayout->addRow("Qualification", qualificationInput);
    formLayout->addRow("Institution", institutionInput);
    formLayout->addRow("Issue Date", issueDateInput);

    cardLayout->addLayout(formLayout);

    // Action Buttons

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    submitCertificateButton = new QPushButton("Issue Certificate");
    submitCertificateButton->setObjectName("primaryButton");
    submitCertificateButton->setCursor(Qt::PointingHandCursor);

    clearFormButton = new QPushButton("Clear Form");
    clearFormButton->setObjectName("secondaryButton");
    clearFormButton->setCursor(Qt::PointingHandCursor);

    buttonLayout->addStretch();
    buttonLayout->addWidget(clearFormButton);
    buttonLayout->addWidget(submitCertificateButton);

    cardLayout->addLayout(buttonLayout);

    layout->addWidget(formCard);

    // Information Card

    QFrame* informationCard = new QFrame();
    informationCard->setObjectName("informationCard");

    QVBoxLayout* informationLayout = new QVBoxLayout(informationCard);

    QLabel* informationTitle = new QLabel("Blockchain Protection");
    informationTitle->setObjectName("sectionTitle");

    QLabel* informationText = new QLabel("Each issued certificate is assigned a SHA-256 hash and linked to the previous blockchain block. Changes to the certificate information can be detected during verification.");

    informationText->setWordWrap(true);
    informationText->setObjectName("pageDescription");

    informationLayout->addWidget(informationTitle);
    informationLayout->addWidget(informationText);

    layout->addWidget(informationCard);
    layout->addStretch();

    // Connect Buttons

    connect(submitCertificateButton, &QPushButton::clicked, this, &MainWindow::issueCertificate);
    connect(clearFormButton, &QPushButton::clicked, this, &MainWindow::clearCertificateForm);

    return page;
}

// Issue Certificate

void MainWindow::issueCertificate()
{
    if (!adminAccess)
    {
        QMessageBox::warning(this, "Access Denied", "Administrator privileges are required to issue certificates.");
        return;
    }

    QString certificateID = certificateIDInput->text().trimmed().toUpper();
    QString studentName = studentNameInput->text().trimmed();
    QString qualification = qualificationInput->text().trimmed();
    QString institution = institutionInput->text().trimmed();
    QString issueDate = issueDateInput->date().toString("yyyy-MM-dd");

    if (certificateID.isEmpty() || studentName.isEmpty() || qualification.isEmpty() || institution.isEmpty())
    {
        QMessageBox::warning(this, "Incomplete Information", "Please complete all certificate fields.");
        return;
    }

    Certificate certificate(certificateID, studentName, qualification, institution, issueDate);

    QMessageBox::StandardButton response = QMessageBox::question(this, "Confirm Certificate", "Are you sure you want to issue this certificate?", QMessageBox::Yes | QMessageBox::No);

    if (response != QMessageBox::Yes)
    {
        return;
    }

    if (manager.issueCertificate(certificate))
    {
        QMessageBox::information(this, "Certificate Issued", "Certificate has been successfully registered on the blockchain.");

        clearCertificateForm();
        refreshDashboard();
    }
    else
    {
        QMessageBox::critical(this, "Certificate Error", manager.getLastError());
    }
}

// Clear Certificate Form

void MainWindow::clearCertificateForm()
{
    certificateIDInput->clear();
    studentNameInput->clear();
    qualificationInput->clear();
    institutionInput->clear();

    issueDateInput->setDate(QDate::currentDate());

    certificateIDInput->setFocus();
}

// Create Verify Certificate Page

QWidget* MainWindow::createVerifyPage()
{
    QWidget* page = new QWidget();

    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(35, 35, 35, 35);
    layout->setSpacing(20);

    QLabel* title = new QLabel("Verify Certificate");
    title->setObjectName("pageTitle");

    QLabel* description = new QLabel("Verify the authenticity and integrity of a registered certificate.");
    description->setObjectName("pageDescription");

    layout->addWidget(title);
    layout->addWidget(description);

    // Search Card

    QFrame* searchCard = new QFrame();
    searchCard->setObjectName("statCard");

    QVBoxLayout* searchLayout = new QVBoxLayout(searchCard);
    searchLayout->setContentsMargins(25, 25, 25, 25);
    searchLayout->setSpacing(20);

    QLabel* searchTitle = new QLabel("Certificate Verification");
    searchTitle->setObjectName("sectionTitle");

    searchLayout->addWidget(searchTitle);

    QHBoxLayout* inputLayout = new QHBoxLayout();

    verifyIDInput = new QLineEdit();
    verifyIDInput->setPlaceholderText("Enter certificate ID, e.g. CERT001");

    verifySubmitButton = new QPushButton("Verify Certificate");
    verifySubmitButton->setObjectName("primaryButton");
    verifySubmitButton->setCursor(Qt::PointingHandCursor);

    inputLayout->addWidget(verifyIDInput, 1);
    inputLayout->addWidget(verifySubmitButton);

    searchLayout->addLayout(inputLayout);

    layout->addWidget(searchCard);

    // Verification Status

    verificationStatus = new QLabel("Enter a certificate ID to begin verification.");
    verificationStatus->setObjectName("verificationStatus");
    verificationStatus->setWordWrap(true);
    verificationStatus->setAlignment(Qt::AlignCenter);

    layout->addWidget(verificationStatus);

    // Certificate Details Card

    verificationResultCard = new QFrame();
    verificationResultCard->setObjectName("statCard");

    QVBoxLayout* resultLayout = new QVBoxLayout(verificationResultCard);
    resultLayout->setContentsMargins(25, 25, 25, 25);
    resultLayout->setSpacing(20);

    QLabel* resultTitle = new QLabel("Certificate Details");
    resultTitle->setObjectName("sectionTitle");

    resultLayout->addWidget(resultTitle);

    QFormLayout* detailsLayout = new QFormLayout();
    detailsLayout->setHorizontalSpacing(30);
    detailsLayout->setVerticalSpacing(20);

    verifiedIDLabel = new QLabel("-");
    verifiedNameLabel = new QLabel("-");
    verifiedQualificationLabel = new QLabel("-");
    verifiedInstitutionLabel = new QLabel("-");
    verifiedDateLabel = new QLabel("-");

    verifiedIDLabel->setTextFormat(Qt::PlainText);
    verifiedNameLabel->setTextFormat(Qt::PlainText);
    verifiedQualificationLabel->setTextFormat(Qt::PlainText);
    verifiedInstitutionLabel->setTextFormat(Qt::PlainText);
    verifiedDateLabel->setTextFormat(Qt::PlainText);

    detailsLayout->addRow("Certificate ID:", verifiedIDLabel);
    detailsLayout->addRow("Student Name:", verifiedNameLabel);
    detailsLayout->addRow("Qualification:", verifiedQualificationLabel);
    detailsLayout->addRow("Institution:", verifiedInstitutionLabel);
    detailsLayout->addRow("Issue Date:", verifiedDateLabel);

    resultLayout->addLayout(detailsLayout);

    layout->addWidget(verificationResultCard);

    verificationResultCard->hide();

    layout->addStretch();

    // Connect Buttons

    connect(verifySubmitButton, &QPushButton::clicked, this, &MainWindow::verifyCertificate);
    connect(verifyIDInput, &QLineEdit::returnPressed, this, &MainWindow::verifyCertificate);

    return page;
}

// Verify Certificate

void MainWindow::verifyCertificate()
{
    QString certificateID = verifyIDInput->text().trimmed().toUpper();

    verificationResultCard->hide();

    if (certificateID.isEmpty())
    {
        verificationStatus->setText("Please enter a certificate ID.");
        verificationStatus->setStyleSheet("background-color: #FEF3C7; color: #92400E; border-radius: 10px; padding: 20px; font-weight: bold;");
        return;
    }

    Certificate certificate;

    if (!manager.searchCertificate(certificateID, certificate))
    {
        verificationStatus->setText("Verification unsuccessful: " + manager.getLastError());
        verificationStatus->setStyleSheet("background-color: #FEE2E2; color: #DC2626; border-radius: 10px; padding: 20px; font-weight: bold;");
        return;
    }

    verifiedIDLabel->setText(certificate.getCertificateID());
    verifiedNameLabel->setText(certificate.getStudentName());
    verifiedQualificationLabel->setText(certificate.getQualification());
    verifiedInstitutionLabel->setText(certificate.getInstitution());
    verifiedDateLabel->setText(certificate.getIssueDate());

    verificationResultCard->show();

    if (manager.verifyCertificate(certificateID))
    {
        verificationStatus->setText("CERTIFICATE VERIFIED SUCCESSFULLY");
        verificationStatus->setStyleSheet("background-color: #DCFCE7; color: #15803D; border: 1px solid #86EFAC; border-radius: 10px; padding: 20px; font-size: 18px; font-weight: bold;");
    }
    else
    {
        verificationStatus->setText("VERIFICATION FAILED: " + manager.getLastError());
        verificationStatus->setStyleSheet("background-color: #FEE2E2; color: #DC2626; border: 1px solid #FCA5A5; border-radius: 10px; padding: 20px; font-size: 18px; font-weight: bold;");
    }
}

// Create Certificate Records Page

QWidget* MainWindow::createRecordsPage()
{
    QWidget* page = new QWidget();

    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(35, 35, 35, 35);
    layout->setSpacing(20);

    QLabel* title = new QLabel("Certificate Records");
    title->setObjectName("pageTitle");

    QLabel* description = new QLabel("Manage and view all certificates registered on the blockchain.");
    description->setObjectName("pageDescription");

    layout->addWidget(title);
    layout->addWidget(description);

    // Search and Refresh Controls

    QHBoxLayout* controlsLayout = new QHBoxLayout();

    recordsSearchInput = new QLineEdit();
    recordsSearchInput->setPlaceholderText("Search by ID, student name or institution...");

    refreshRecordsButton = new QPushButton("Refresh Records");
    refreshRecordsButton->setObjectName("primaryButton");
    refreshRecordsButton->setCursor(Qt::PointingHandCursor);

    controlsLayout->addWidget(recordsSearchInput, 1);
    controlsLayout->addWidget(refreshRecordsButton);

    layout->addLayout(controlsLayout);

    // Records Count

    recordsCountLabel = new QLabel("Total Records: 0");
    recordsCountLabel->setObjectName("pageDescription");

    layout->addWidget(recordsCountLabel);

    // Records Table

    recordsTable = new QTableWidget();
    recordsTable->setObjectName("recordsTable");

    recordsTable->setColumnCount(6);

    recordsTable->setHorizontalHeaderLabels({ "Certificate ID", "Student Name", "Qualification", "Institution", "Issue Date", "Status" });

    recordsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    recordsTable->verticalHeader()->setVisible(false);
    recordsTable->verticalHeader()->setDefaultSectionSize(55);

    recordsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recordsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    recordsTable->setSelectionMode(QAbstractItemView::SingleSelection);

    recordsTable->setAlternatingRowColors(true);
    recordsTable->setShowGrid(false);
    recordsTable->setWordWrap(false);

    layout->addWidget(recordsTable, 1);

    // Connect Functions

    connect(refreshRecordsButton, &QPushButton::clicked, this, &MainWindow::refreshRecords);
    connect(recordsSearchInput, &QLineEdit::textChanged, this, &MainWindow::filterRecords);

    return page;
}

// Refresh Certificate Records

void MainWindow::refreshRecords()
{
    recordsTable->setRowCount(0);

    if (!manager.isInitialized())
    {
        recordsCountLabel->setText("System unavailable.");
        return;
    }

    const Block* current = manager.getBlockchainHead();

    while (current != nullptr)
    {
        Certificate certificate;

        if (manager.searchCertificate(current->getCertificateID(), certificate))
        {
            int row = recordsTable->rowCount();

            recordsTable->insertRow(row);

            recordsTable->setItem(row, 0, new QTableWidgetItem(certificate.getCertificateID()));
            recordsTable->setItem(row, 1, new QTableWidgetItem(certificate.getStudentName()));
            recordsTable->setItem(row, 2, new QTableWidgetItem(certificate.getQualification()));
            recordsTable->setItem(row, 3, new QTableWidgetItem(certificate.getInstitution()));
            recordsTable->setItem(row, 4, new QTableWidgetItem(certificate.getIssueDate()));

            bool valid = manager.verifyCertificate(certificate.getCertificateID());

            QTableWidgetItem* statusItem = new QTableWidgetItem();

            if (valid)
            {
                statusItem->setText("Verified");
                statusItem->setForeground(QColor("#15803D"));
                statusItem->setBackground(QColor("#DCFCE7"));
            }
            else
            {
                statusItem->setText("Invalid");
                statusItem->setForeground(QColor("#DC2626"));
                statusItem->setBackground(QColor("#FEE2E2"));
            }

            statusItem->setTextAlignment(Qt::AlignCenter);

            recordsTable->setItem(row, 5, statusItem);
        }
        else
        {
            int row = recordsTable->rowCount();

            recordsTable->insertRow(row);
            recordsTable->setItem(row, 0, new QTableWidgetItem(current->getCertificateID()));
            recordsTable->setItem(row, 5, new QTableWidgetItem("Record Unavailable"));
        }

        current = current->next;
    }

    filterRecords();
}

// Filter Certificate Records

void MainWindow::filterRecords()
{
    QString searchText = recordsSearchInput->text().trimmed();

    int visibleRecords = 0;

    for (int row = 0; row < recordsTable->rowCount(); row++)
    {
        bool match = false;

        for (int column = 0; column < recordsTable->columnCount(); column++)
        {
            QTableWidgetItem* item = recordsTable->item(row, column);

            if (item != nullptr && item->text().contains(searchText, Qt::CaseInsensitive))
            {
                match = true;
                break;
            }
        }

        recordsTable->setRowHidden(row, !match);

        if (match)
        {
            visibleRecords++;
        }
    }

    recordsCountLabel->setText(QString("Showing %1 of %2 blockchain records").arg(visibleRecords).arg(recordsTable->rowCount()));
}

// Create Blockchain Explorer Page

QWidget* MainWindow::createBlockchainPage()
{
    QWidget* page = new QWidget();

    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(35, 35, 35, 35);
    layout->setSpacing(20);

    QLabel* title = new QLabel("Blockchain Explorer");
    title->setObjectName("pageTitle");

    QLabel* description = new QLabel("Explore blockchain nodes, cryptographic hashes and linked list connections.");
    description->setObjectName("pageDescription");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(description);

    // Blockchain Statistics

    QHBoxLayout* statisticsLayout = new QHBoxLayout();

    blockchainCountLabel = new QLabel("Total Blocks: 0");
    blockchainCountLabel->setObjectName("sectionTitle");

    blockchainIntegrityLabel = new QLabel("Integrity: Unknown");
    blockchainIntegrityLabel->setObjectName("integrityBadge");

    refreshBlockchainButton = new QPushButton("Refresh Blockchain");
    refreshBlockchainButton->setObjectName("primaryButton");
    refreshBlockchainButton->setCursor(Qt::PointingHandCursor);

    statisticsLayout->addWidget(blockchainCountLabel);
    statisticsLayout->addWidget(blockchainIntegrityLabel);
    statisticsLayout->addStretch();
    statisticsLayout->addWidget(refreshBlockchainButton);

    layout->addLayout(statisticsLayout);

    // Scrollable Blockchain Container

    blockchainScrollArea = new QScrollArea();
    blockchainScrollArea->setObjectName("blockchainScrollArea");
    blockchainScrollArea->setWidgetResizable(true);
    blockchainScrollArea->setFrameShape(QFrame::NoFrame);
    blockchainScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    blockchainContainer = new QWidget();
    blockchainContainer->setObjectName("blockchainContainer");

    blockchainLayout = new QVBoxLayout(blockchainContainer);
    blockchainLayout->setContentsMargins(0, 10, 10, 10);
    blockchainLayout->setSpacing(12);

    blockchainScrollArea->setWidget(blockchainContainer);

    layout->addWidget(blockchainScrollArea, 1);

    connect(refreshBlockchainButton, &QPushButton::clicked, this, &MainWindow::refreshBlockchain);

    return page;
}

// Create Blockchain Block Card

QFrame* MainWindow::createBlockCard(const Block* block)
{
    QFrame* card = new QFrame();
    card->setObjectName("blockCard");

    QVBoxLayout* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(25, 25, 25, 25);
    cardLayout->setSpacing(15);

    // Block Header

    QHBoxLayout* headerLayout = new QHBoxLayout();

    QLabel* blockTitle = new QLabel(QString("Block #%1").arg(block->getIndex()));
    blockTitle->setObjectName("sectionTitle");

    QLabel* blockBadge = new QLabel();
    blockBadge->setObjectName("blockBadge");

    if (block->getIndex() == 0)
    {
        blockBadge->setText("GENESIS BLOCK");
    }
    else
    {
        blockBadge->setText("BLOCKCHAIN NODE");
    }

    headerLayout->addWidget(blockTitle);
    headerLayout->addStretch();
    headerLayout->addWidget(blockBadge);

    cardLayout->addLayout(headerLayout);

    // Block Information

    QFormLayout* detailsLayout = new QFormLayout();
    detailsLayout->setHorizontalSpacing(25);
    detailsLayout->setVerticalSpacing(15);

    QLabel* idLabel = new QLabel(block->getCertificateID());
    idLabel->setTextFormat(Qt::PlainText);

    QLabel* timestampLabel = new QLabel(block->getTimestamp());
    timestampLabel->setTextFormat(Qt::PlainText);

    QLabel* certificateHashLabel = new QLabel(block->getCertificateHash());
    certificateHashLabel->setObjectName("hashLabel");

    QLabel* previousHashLabel = new QLabel(block->getPreviousHash());
    previousHashLabel->setObjectName("hashLabel");

    QLabel* currentHashLabel = new QLabel(block->getHash());
    currentHashLabel->setObjectName("hashLabel");

    certificateHashLabel->setWordWrap(true);
    previousHashLabel->setWordWrap(true);
    currentHashLabel->setWordWrap(true);

    certificateHashLabel->setTextFormat(Qt::PlainText);
    previousHashLabel->setTextFormat(Qt::PlainText);
    currentHashLabel->setTextFormat(Qt::PlainText);

    certificateHashLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    previousHashLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    currentHashLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    detailsLayout->addRow("Certificate ID", idLabel);
    detailsLayout->addRow("Timestamp (UTC)", timestampLabel);
    detailsLayout->addRow("Certificate Hash", certificateHashLabel);
    detailsLayout->addRow("Previous Hash", previousHashLabel);
    detailsLayout->addRow("Current Hash", currentHashLabel);

    cardLayout->addLayout(detailsLayout);

    // Linked List Pointer

    QLabel* pointerLabel = new QLabel();
    pointerLabel->setObjectName("pointerLabel");
    pointerLabel->setTextFormat(Qt::PlainText);

    if (block->next == nullptr)
    {
        pointerLabel->setText("Next Pointer: NULL (TAIL)");
    }
    else
    {
        pointerLabel->setText(QString("Next Pointer: Block #%1").arg(block->next->getIndex()));
    }

    cardLayout->addWidget(pointerLabel);

    // Individual Hash Validation

    QLabel* validationLabel = new QLabel();

    if (block->calculateHash() == block->getHash())
    {
        validationLabel->setText("Block Hash Valid");
        validationLabel->setStyleSheet("color: #15803D; background-color: #DCFCE7; padding: 10px; border-radius: 6px; font-weight: bold;");
    }
    else
    {
        validationLabel->setText("Block Hash Mismatch");
        validationLabel->setStyleSheet("color: #DC2626; background-color: #FEE2E2; padding: 10px; border-radius: 6px; font-weight: bold;");
    }

    cardLayout->addWidget(validationLabel);

    return card;
}

// Refresh Blockchain Explorer

void MainWindow::refreshBlockchain()
{
    // Remove Previously Displayed Blocks

    QLayoutItem* item;

    while ((item = blockchainLayout->takeAt(0)) != nullptr)
    {
        if (item->widget() != nullptr)
        {
            delete item->widget();
        }

        delete item;
    }

    if (!manager.isInitialized())
    {
        blockchainCountLabel->setText("Total Blocks: Unavailable");
        blockchainIntegrityLabel->setText("System Unavailable");
        return;
    }

    blockchainCountLabel->setText(QString("Total Blocks: %1").arg(manager.getTotalBlocks()));

    bool chainValid = manager.isBlockchainValid();

    if (chainValid)
    {
        blockchainIntegrityLabel->setText("Chain Valid");
        blockchainIntegrityLabel->setStyleSheet("background-color: #DCFCE7; color: #15803D; padding: 10px 15px; border-radius: 8px; font-weight: bold;");
    }
    else
    {
        blockchainIntegrityLabel->setText("Chain Invalid");
        blockchainIntegrityLabel->setStyleSheet("background-color: #FEE2E2; color: #DC2626; padding: 10px 15px; border-radius: 8px; font-weight: bold;");
    }

    if (!chainValid)
    {
        QLabel* errorLabel = new QLabel("Blockchain traversal unavailable because the chain failed validation.");
        errorLabel->setObjectName("pageDescription");
        errorLabel->setWordWrap(true);

        blockchainLayout->addWidget(errorLabel);
        blockchainLayout->addStretch();
        return;
    }

    const Block* current = manager.getBlockchainHead();

    if (current == nullptr)
    {
        QLabel* emptyLabel = new QLabel("No blocks have been registered yet.");
        emptyLabel->setObjectName("pageDescription");
        emptyLabel->setAlignment(Qt::AlignCenter);

        blockchainLayout->addWidget(emptyLabel);
        blockchainLayout->addStretch();
        return;
    }

    // Head Pointer

    QLabel* headLabel = new QLabel("HEAD");
    headLabel->setObjectName("chainPointer");
    headLabel->setAlignment(Qt::AlignCenter);

    blockchainLayout->addWidget(headLabel);

    // Traverse Singly Linked List

    while (current != nullptr)
    {
        blockchainLayout->addWidget(createBlockCard(current));

        if (current->next != nullptr)
        {
            QLabel* arrow = new QLabel(QString(QChar(0x2193)));
            arrow->setObjectName("chainArrow");
            arrow->setAlignment(Qt::AlignCenter);

            blockchainLayout->addWidget(arrow);
        }

        current = current->next;
    }

    // End of Linked List

    QLabel* tailLabel = new QLabel("TAIL / NEXT = NULL");
    tailLabel->setObjectName("chainPointer");
    tailLabel->setAlignment(Qt::AlignCenter);

    blockchainLayout->addWidget(tailLabel);
    blockchainLayout->addStretch();
}

// Create System Check Page

QWidget* MainWindow::createSystemCheckPage()
{
    QWidget* page = new QWidget();

    QVBoxLayout* pageLayout = new QVBoxLayout(page);
    pageLayout->setContentsMargins(0, 0, 0, 0);
    pageLayout->setSpacing(0);

    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setObjectName("pageScrollArea");
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QWidget* contentWidget = new QWidget();
    contentWidget->setObjectName("scrollContent");

    QVBoxLayout* layout = new QVBoxLayout(contentWidget);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(18);

    scrollArea->setWidget(contentWidget);

    pageLayout->addWidget(scrollArea);

    QLabel* title = new QLabel("System Check");
    title->setObjectName("pageTitle");

    QLabel* description = new QLabel("Perform diagnostic checks on the certificate database and blockchain.");
    description->setObjectName("pageDescription");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(description);

    // Diagnostic Controls

    QHBoxLayout* controlsLayout = new QHBoxLayout();

    QLabel* diagnosticTitle = new QLabel("System Diagnostics");
    diagnosticTitle->setObjectName("sectionTitle");

    runSystemCheckButton = new QPushButton("Run System Check");
    runSystemCheckButton->setObjectName("primaryButton");
    runSystemCheckButton->setCursor(Qt::PointingHandCursor);

    controlsLayout->addWidget(diagnosticTitle);
    controlsLayout->addStretch();
    controlsLayout->addWidget(runSystemCheckButton);

    layout->addLayout(controlsLayout);

    // Overall System Status

    systemStatusLabel = new QLabel("System check has not been performed.");
    systemStatusLabel->setObjectName("verificationStatus");
    systemStatusLabel->setAlignment(Qt::AlignCenter);
    systemStatusLabel->setWordWrap(true);

    layout->addWidget(systemStatusLabel);

    // Diagnostic Table

    systemCheckTable = new QTableWidget();
    systemCheckTable->setMinimumHeight(400);
    systemCheckTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    systemCheckTable->setObjectName("recordsTable");

    systemCheckTable->setColumnCount(3);
    systemCheckTable->setHorizontalHeaderLabels({ "Diagnostic Test", "Status", "Details" });

    systemCheckTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    systemCheckTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    systemCheckTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    systemCheckTable->verticalHeader()->setVisible(false);
    systemCheckTable->verticalHeader()->setDefaultSectionSize(45);

    systemCheckTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    systemCheckTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    systemCheckTable->setAlternatingRowColors(true);
    systemCheckTable->setShowGrid(false);
    systemCheckTable->setWordWrap(true);

    layout->addWidget(systemCheckTable, 1);

    connect(runSystemCheckButton, &QPushButton::clicked, this, &MainWindow::runSystemCheck);

    return page;
}

// Add Diagnostic Result

void MainWindow::addCheckResult(QString testName, bool passed, QString details)
{
    int row = systemCheckTable->rowCount();

    systemCheckTable->insertRow(row);

    QTableWidgetItem* testItem = new QTableWidgetItem(testName);
    QTableWidgetItem* statusItem = new QTableWidgetItem();
    QTableWidgetItem* detailsItem = new QTableWidgetItem(details);

    if (passed)
    {
        statusItem->setText("PASSED");
        statusItem->setForeground(QColor("#15803D"));
        statusItem->setBackground(QColor("#DCFCE7"));
    }
    else
    {
        statusItem->setText("FAILED");
        statusItem->setForeground(QColor("#DC2626"));
        statusItem->setBackground(QColor("#FEE2E2"));
    }

    statusItem->setTextAlignment(Qt::AlignCenter);

    systemCheckTable->setItem(row, 0, testItem);
    systemCheckTable->setItem(row, 1, statusItem);
    systemCheckTable->setItem(row, 2, detailsItem);
}

// Run System Diagnostics

void MainWindow::runSystemCheck()
{
    systemCheckTable->setRowCount(0);

    // Test 1: System Initialization

    bool initialized = manager.isInitialized();

    addCheckResult("System Initialization", initialized, initialized ? "Certificate management system is initialized." : "System initialization failed.");

    if (!initialized)
    {
        systemStatusLabel->setText("SYSTEM UNAVAILABLE");
        systemStatusLabel->setStyleSheet("background-color: #FEE2E2; color: #DC2626; padding: 20px; border-radius: 10px; font-weight: bold;");
        return;
    }

    // Test 2: Database Accessibility

    int certificateCount = manager.getTotalCertificates();

    bool databaseValid = certificateCount >= 0;

    addCheckResult("Database Accessibility", databaseValid, databaseValid ? "SQLite database is accessible." : manager.getLastError());

    // Test 3: Blockchain Integrity

    bool chainValid = manager.isBlockchainValid();

    addCheckResult("Blockchain Integrity", chainValid, chainValid ? "Block indices, hashes and previous-hash connections are valid." : "Blockchain integrity violation detected.");

    // Test 4: Record Count Consistency

    int blockCount = manager.getTotalBlocks();

    bool countValid = databaseValid && certificateCount == blockCount;

    addCheckResult("Record Count Consistency", countValid, QString("Database certificates: %1 | Blockchain blocks: %2").arg(certificateCount).arg(blockCount));

    // Test 5: Linked List Traversal

    const Block* current = manager.getBlockchainHead();

    int traversedBlocks = 0;

    while (current != nullptr && traversedBlocks < blockCount)
    {
        traversedBlocks++;
        current = current->next;
    }

    bool traversalValid = traversedBlocks == blockCount && current == nullptr;

    addCheckResult("Linked List Traversal", traversalValid, QString("%1 of %2 blocks traversed.").arg(traversedBlocks).arg(blockCount));

    // Test 6: Certificate Hash Verification

    int verifiedCertificates = 0;

    current = manager.getBlockchainHead();

    if (chainValid && traversalValid)
    {
        while (current != nullptr)
        {
            if (manager.verifyCertificate(current->getCertificateID()))
            {
                verifiedCertificates++;
            }

            current = current->next;
        }
    }

    bool certificatesValid = chainValid && traversalValid && verifiedCertificates == blockCount;

    addCheckResult("Certificate Hash Verification", certificatesValid, QString("%1 of %2 certificate hashes verified.").arg(verifiedCertificates).arg(blockCount));

    // Test 7: SHA-256 Algorithm

    QString calculatedHash = Block::generateHash("abc");

    QString expectedHash = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";

    bool hashingValid = calculatedHash == expectedHash;

    addCheckResult("SHA-256 Algorithm", hashingValid, hashingValid ? "SHA-256 standard test vector matched." : "SHA-256 test vector mismatch.");

    // Overall System Result

    if (initialized && databaseValid && chainValid && countValid && traversalValid && certificatesValid && hashingValid)
    {
        systemStatusLabel->setText("ALL SYSTEM CHECKS PASSED");

        systemStatusLabel->setStyleSheet("background-color: #DCFCE7; color: #15803D; border: 1px solid #86EFAC; padding: 20px; border-radius: 10px; font-size: 18px; font-weight: bold;");
    }
    else
    {
        systemStatusLabel->setText("SYSTEM INTEGRITY ISSUES DETECTED");

        systemStatusLabel->setStyleSheet("background-color: #FEE2E2; color: #DC2626; border: 1px solid #FCA5A5; padding: 20px; border-radius: 10px; font-size: 18px; font-weight: bold;");
    }

    systemCheckTable->resizeRowsToContents();
    systemCheckTable->scrollToTop();

    int tableHeight = systemCheckTable->horizontalHeader()->height() + 10;

    for (int row = 0; row < systemCheckTable->rowCount(); row++)
    {
        tableHeight += systemCheckTable->rowHeight(row);
    }

    systemCheckTable->setMinimumHeight(qMax(400, tableHeight));
}

// Create Tampering Demonstration Card

QFrame* MainWindow::createTamperCard()
{
    QFrame* card = new QFrame();
    card->setObjectName("statCard");

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(25, 20, 25, 20);
    layout->setSpacing(12);

    QLabel* title = new QLabel("Tampering Demonstration");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel("Simulate a modification to a certificate and compare its cryptographic hashes without changing the database.");
    description->setObjectName("pageDescription");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(description);

    // Input Fields

    QHBoxLayout* inputLayout = new QHBoxLayout();

    tamperIDInput = new QLineEdit();
    tamperIDInput->setPlaceholderText("Certificate ID");

    tamperNameInput = new QLineEdit();
    tamperNameInput->setPlaceholderText("Modified student name");

    simulateTamperButton = new QPushButton("Simulate Tampering");
    simulateTamperButton->setObjectName("dangerButton");
    simulateTamperButton->setCursor(Qt::PointingHandCursor);

    inputLayout->addWidget(tamperIDInput);
    inputLayout->addWidget(tamperNameInput, 2);
    inputLayout->addWidget(simulateTamperButton);

    layout->addLayout(inputLayout);

    // Hash Comparison

    QFormLayout* hashLayout = new QFormLayout();
    hashLayout->setSpacing(10);

    originalHashLabel = new QLabel("-");
    originalHashLabel->setObjectName("hashLabel");
    originalHashLabel->setWordWrap(true);
    originalHashLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    modifiedHashLabel = new QLabel("-");
    modifiedHashLabel->setObjectName("hashLabel");
    modifiedHashLabel->setWordWrap(true);
    modifiedHashLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    hashLayout->addRow("Original Hash", originalHashLabel);
    hashLayout->addRow("Modified Hash", modifiedHashLabel);

    layout->addLayout(hashLayout);

    // Simulation Result

    tamperStatusLabel = new QLabel("No simulation performed.");
    tamperStatusLabel->setObjectName("pageDescription");
    tamperStatusLabel->setAlignment(Qt::AlignCenter);
    tamperStatusLabel->setWordWrap(true);

    layout->addWidget(tamperStatusLabel);

    connect(simulateTamperButton, &QPushButton::clicked, this, &MainWindow::simulateTampering);

    return card;
}

// Simulate Certificate Tampering

void MainWindow::simulateTampering()
{
    if (!adminAccess)
    {
        QMessageBox::warning(this, "Access Denied", "Administrator privileges are required.");
        return;
    }

    QString certificateID = tamperIDInput->text().trimmed().toUpper();
    QString modifiedName = tamperNameInput->text().trimmed();

    originalHashLabel->setText("-");
    modifiedHashLabel->setText("-");

    if (certificateID.isEmpty() || modifiedName.isEmpty())
    {
        tamperStatusLabel->setText("Please complete both input fields.");
        tamperStatusLabel->setStyleSheet("color: #92400E; background-color: #FEF3C7; padding: 12px; border-radius: 8px;");
        return;
    }

    Certificate certificate;

    if (!manager.searchCertificate(certificateID, certificate))
    {
        tamperStatusLabel->setText(manager.getLastError());
        tamperStatusLabel->setStyleSheet("color: #DC2626; background-color: #FEE2E2; padding: 12px; border-radius: 8px;");
        return;
    }

    if (!manager.verifyCertificate(certificateID))
    {
        tamperStatusLabel->setText("The original certificate has failed verification.");
        tamperStatusLabel->setStyleSheet("color: #DC2626; background-color: #FEE2E2; padding: 12px; border-radius: 8px;");
        return;
    }

    // Generate Original Hash

    QString originalHash = Block::generateHash(certificate.getData());

    // Modify Temporary Certificate

    certificate.setStudentName(modifiedName);

    // Generate Modified Hash

    QString modifiedHash = Block::generateHash(certificate.getData());

    originalHashLabel->setText(originalHash);
    modifiedHashLabel->setText(modifiedHash);

    // Compare Both Hashes

    if (originalHash != modifiedHash)
    {
        tamperStatusLabel->setText("TAMPERING DETECTED - Certificate hash mismatch.");
        tamperStatusLabel->setStyleSheet("color: #DC2626; background-color: #FEE2E2; padding: 12px; border-radius: 8px; font-weight: bold;");
    }
    else
    {
        tamperStatusLabel->setText("NO CHANGE DETECTED - Both hashes are identical.");
        tamperStatusLabel->setStyleSheet("color: #15803D; background-color: #DCFCE7; padding: 12px; border-radius: 8px; font-weight: bold;");
    }
}

// Apply Role-Based Access Control

void MainWindow::applyAccessControl()
{
    if (adminAccess)
    {
        changePasswordButton->setVisible(true);

        setWindowTitle("CertiChain - Administrator Portal");

        issueButton->setVisible(true);
        recordsButton->setVisible(true);
        blockchainButton->setVisible(true);
        systemCheckButton->setVisible(true);
        tamperButton->setVisible(true);
    }
    else
    {
        changePasswordButton->setVisible(false);

        setWindowTitle("CertiChain - Guest Portal");

        issueButton->setVisible(false);
        recordsButton->setVisible(false);
        blockchainButton->setVisible(false);
        systemCheckButton->setVisible(false);

        submitCertificateButton->setEnabled(false);
        simulateTamperButton->setEnabled(false);
        tamperButton->setVisible(false);
    }
}

// Change Administrator Password

void MainWindow::changePassword()
{
    if (!adminAccess)
    {
        QMessageBox::warning(this, "Access Denied", "Administrator privileges are required.");
        return;
    }

    // Create Password Dialog

    QDialog dialog(this);

    dialog.setWindowTitle("Change Administrator Password");
    dialog.setFixedSize(480, 510);
    dialog.setObjectName("passwordDialog");

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    // Dialog Heading

    QLabel* title = new QLabel("Change Password");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel("Update your administrator password to maintain account security.");
    description->setObjectName("pageDescription");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(description);

    // Username

    QLabel* usernameLabel = new QLabel("Username");

    QLineEdit* usernameInput = new QLineEdit();
    usernameInput->setPlaceholderText("Enter administrator username");

    layout->addWidget(usernameLabel);
    layout->addWidget(usernameInput);

    // Current Password

    QLabel* currentPasswordLabel = new QLabel("Current Password");

    QLineEdit* currentPasswordInput = new QLineEdit();
    currentPasswordInput->setEchoMode(QLineEdit::Password);
    currentPasswordInput->setPlaceholderText("Enter current password");

    layout->addWidget(currentPasswordLabel);
    layout->addWidget(currentPasswordInput);

    // New Password

    QLabel* newPasswordLabel = new QLabel("New Password");

    QLineEdit* newPasswordInput = new QLineEdit();
    newPasswordInput->setEchoMode(QLineEdit::Password);
    newPasswordInput->setPlaceholderText("Minimum 12 characters");

    layout->addWidget(newPasswordLabel);
    layout->addWidget(newPasswordInput);

    // Confirm Password

    QLabel* confirmPasswordLabel = new QLabel("Confirm New Password");

    QLineEdit* confirmPasswordInput = new QLineEdit();
    confirmPasswordInput->setEchoMode(QLineEdit::Password);
    confirmPasswordInput->setPlaceholderText("Re-enter new password");

    layout->addWidget(confirmPasswordLabel);
    layout->addWidget(confirmPasswordInput);

    // Action Buttons

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    QPushButton* cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("secondaryButton");
    cancelButton->setCursor(Qt::PointingHandCursor);

    QPushButton* updateButton = new QPushButton("Update Password");
    updateButton->setObjectName("primaryButton");
    updateButton->setCursor(Qt::PointingHandCursor);

    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(updateButton);

    layout->addStretch();
    layout->addLayout(buttonLayout);

    // Connect Buttons

    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

    connect(updateButton, &QPushButton::clicked, &dialog, &QDialog::accept);

    // Password Validation

    while (dialog.exec() == QDialog::Accepted)
    {
        QString username = usernameInput->text().trimmed();
        QString currentPassword = currentPasswordInput->text();
        QString newPassword = newPasswordInput->text();
        QString confirmPassword = confirmPasswordInput->text();

        if (username.isEmpty() || currentPassword.isEmpty() || newPassword.isEmpty() || confirmPassword.isEmpty())
        {
            QMessageBox::warning(this, "Incomplete Information", "Please complete all fields.");
            continue;
        }

        if (newPassword.length() < 12)
        {
            QMessageBox::warning(this, "Invalid Password", "New password must contain at least 12 characters.");
            continue;
        }

        if (newPassword != confirmPassword)
        {
            QMessageBox::warning(this, "Password Mismatch", "The new passwords do not match.");
            continue;
        }

        // Update Password Through Authentication Manager

        AuthManager authManager;

        if (!authManager.initialize())
        {
            QMessageBox::critical(this, "Authentication Error", authManager.getLastError());
            return;
        }

        if (!authManager.changePassword(username, currentPassword, newPassword))
        {
            QMessageBox::warning(this, "Password Update Failed", authManager.getLastError());

            currentPasswordInput->clear();
            currentPasswordInput->setFocus();

            continue;
        }

        currentPasswordInput->clear();
        newPasswordInput->clear();
        confirmPasswordInput->clear();

        QMessageBox::information(this, "Password Updated", "Your administrator password has been successfully changed.");

        return;
    }
}

// Logout Current User

void MainWindow::logout()
{
    QMessageBox::StandardButton response = QMessageBox::question(this, "Confirm Logout", "Are you sure you want to log out?", QMessageBox::Yes | QMessageBox::No);

    if (response == QMessageBox::Yes)
    {
        logoutRequested = true;

        adminAccess = false;

        manager.setAdminAccess(false);

        close();
    }
}

// Check Logout Request

bool MainWindow::isLogoutRequested() const
{
    return logoutRequested;
}

// Create Tampering Demonstration Page

QWidget* MainWindow::createTamperPage()
{
    QWidget* page = new QWidget();

    QVBoxLayout* pageLayout = new QVBoxLayout(page);
    pageLayout->setContentsMargins(0, 0, 0, 0);

    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setObjectName("pageScrollArea");
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* contentWidget = new QWidget();
    contentWidget->setObjectName("scrollContent");

    QVBoxLayout* layout = new QVBoxLayout(contentWidget);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(20);

    // Page Heading

    QLabel* title = new QLabel("Tampering Demonstration");
    title->setObjectName("pageTitle");
    title->setWordWrap(true);

    QLabel* description = new QLabel("Demonstrate how cryptographic hashing detects unauthorized modifications to certificate information.");
    description->setObjectName("pageDescription");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(description);

    // Existing Tampering Simulator

    layout->addWidget(createTamperCard());

    // Educational Information Card

    QFrame* informationCard = new QFrame();
    informationCard->setObjectName("informationCard");

    QVBoxLayout* informationLayout = new QVBoxLayout(informationCard);
    informationLayout->setContentsMargins(25, 25, 25, 25);
    informationLayout->setSpacing(12);

    QLabel* informationTitle = new QLabel("How Tamper Detection Works");
    informationTitle->setObjectName("sectionTitle");

    QLabel* informationText = new QLabel("When certificate information is modified, its SHA-256 hash changes. Comparing the modified hash with the original registered hash allows CertiChain to detect inconsistencies in the certificate data.");
    informationText->setObjectName("pageDescription");
    informationText->setWordWrap(true);

    QLabel* safetyText = new QLabel("This demonstration uses a temporary certificate object. No database records or blockchain blocks are modified.");
    safetyText->setWordWrap(true);
    safetyText->setStyleSheet("color: #15803D; font-weight: bold;");

    informationLayout->addWidget(informationTitle);
    informationLayout->addWidget(informationText);
    informationLayout->addWidget(safetyText);

    layout->addWidget(informationCard);
    layout->addStretch();

    scrollArea->setWidget(contentWidget);
    pageLayout->addWidget(scrollArea);

    return page;
}