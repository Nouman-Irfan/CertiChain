#include <QPixmap>
#include "LoginWindow.h"

// Constructor

LoginWindow::LoginWindow(QWidget* parent) : QDialog(parent)
{
    admin = false;
    authenticationReady = false;

    setWindowTitle("CertiChain - Login");
    setFixedSize(480, 600);

    setupInterface();
    applyStyles();
    initializeAuthentication();
}

// Setup Login Interface

void LoginWindow::setupInterface()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 35, 40, 25);
    mainLayout->setSpacing(15);

    // Application Branding

    // CertiChain Branding

    QLabel* logoLabel = new QLabel();

    logoLabel->setObjectName("logoLabel");
    logoLabel->setAlignment(Qt::AlignCenter);

    QPixmap logoPixmap(":/branding/logo-white.png");

    logoLabel->setPixmap(logoPixmap.scaled(320, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QLabel* subtitleLabel = new QLabel("SECURE. VERIFIED. TRUSTED.");
    subtitleLabel->setObjectName("subtitleLabel");
    subtitleLabel->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(logoLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addSpacing(15);

    // Login Card

    QFrame* loginCard = new QFrame();
    loginCard->setObjectName("loginCard");

    QVBoxLayout* cardLayout = new QVBoxLayout(loginCard);
    cardLayout->setContentsMargins(25, 25, 25, 25);
    cardLayout->setSpacing(12);

    QLabel* loginTitle = new QLabel("Administrator Login");
    loginTitle->setObjectName("loginTitle");
    loginTitle->setAlignment(Qt::AlignCenter);

    QLabel* loginDescription = new QLabel("Sign in to manage certificates.");
    loginDescription->setObjectName("loginDescription");
    loginDescription->setAlignment(Qt::AlignCenter);

    cardLayout->addWidget(loginTitle);
    cardLayout->addWidget(loginDescription);
    cardLayout->addSpacing(8);

    // Username Input

    QLabel* usernameLabel = new QLabel("Username");
    usernameLabel->setObjectName("fieldLabel");

    usernameInput = new QLineEdit();
    usernameInput->setPlaceholderText("Enter username");
    usernameInput->setFixedHeight(45);

    cardLayout->addWidget(usernameLabel);
    cardLayout->addWidget(usernameInput);

    // Password Input

    QLabel* passwordLabel = new QLabel("Password");
    passwordLabel->setObjectName("fieldLabel");

    passwordInput = new QLineEdit();
    passwordInput->setPlaceholderText("Enter password");
    passwordInput->setEchoMode(QLineEdit::Password);
    passwordInput->setFixedHeight(45);

    cardLayout->addWidget(passwordLabel);
    cardLayout->addWidget(passwordInput);

    // Login Status

    loginStatusLabel = new QLabel("");
    loginStatusLabel->setObjectName("loginStatus");
    loginStatusLabel->setAlignment(Qt::AlignCenter);
    loginStatusLabel->setWordWrap(true);
    loginStatusLabel->hide();

    cardLayout->addWidget(loginStatusLabel);

    // Login Button

    loginButton = new QPushButton("Sign In");
    loginButton->setObjectName("loginButton");
    loginButton->setFixedHeight(45);
    loginButton->setCursor(Qt::PointingHandCursor);

    cardLayout->addWidget(loginButton);

    // Separator

    QLabel* separatorLabel = new QLabel("OR");
    separatorLabel->setObjectName("separatorLabel");
    separatorLabel->setAlignment(Qt::AlignCenter);

    cardLayout->addWidget(separatorLabel);

    // Guest Button

    guestButton = new QPushButton("Continue as Guest");
    guestButton->setObjectName("guestButton");
    guestButton->setFixedHeight(45);
    guestButton->setCursor(Qt::PointingHandCursor);

    cardLayout->addWidget(guestButton);

    mainLayout->addWidget(loginCard);
    mainLayout->addStretch();

    // Footer

    QLabel* versionLabel = new QLabel("CertiChain v1.0.1");
    versionLabel->setObjectName("versionLabel");
    versionLabel->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(versionLabel);

    // Button Connections

    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::authenticate);
    connect(guestButton, &QPushButton::clicked, this, &LoginWindow::continueAsGuest);
    connect(passwordInput, &QLineEdit::returnPressed, this, &LoginWindow::authenticate);

    usernameInput->setFocus();
}

// Authenticate Administrator

void LoginWindow::authenticate()
{
    if (!authenticationReady)
    {
        loginStatusLabel->setText("Authentication system is unavailable.");
        loginStatusLabel->show();
        return;
    }

    QString username = usernameInput->text().trimmed();
    QString password = passwordInput->text();

    if (username.isEmpty() || password.isEmpty())
    {
        loginStatusLabel->setText("Please enter your username and password.");
        loginStatusLabel->show();
        return;
    }

    if (authManager.authenticate(username, password))
    {
        admin = true;

        passwordInput->clear();

        accept();
    }
    else
    {
        loginStatusLabel->setText("Invalid username or password.");
        loginStatusLabel->show();

        passwordInput->clear();
        passwordInput->setFocus();
    }
}

// Guest Access

void LoginWindow::continueAsGuest()
{
    admin = false;
    passwordInput->clear();
    accept();
}

// Return User Role

bool LoginWindow::isAdmin() const
{
    return admin;
}

// Login Styling

void LoginWindow::applyStyles()
{
    setStyleSheet(R"(

        QDialog
        {
            background-color: #0F172A;
            font-family: "Segoe UI";
        }

        QLabel#logoLabel
        {
            color: #FFFFFF;
            font-size: 38px;
            font-weight: bold;
        }

        QLabel#subtitleLabel
        {
            color: #94A3B8;
            font-size: 11px;
            font-weight: bold;
        }

        QFrame#loginCard
        {
            background-color: #FFFFFF;
            border-radius: 16px;
        }

        QLabel#loginTitle
        {
            color: #0F172A;
            font-size: 24px;
            font-weight: bold;
        }

        QLabel#loginDescription
        {
            color: #64748B;
            font-size: 13px;
        }

        QLabel#fieldLabel
        {
            color: #334155;
            font-size: 13px;
            font-weight: bold;
        }

        QLineEdit
        {
            background-color: #F8FAFC;
            color: #0F172A;
            border: 1px solid #CBD5E1;
            border-radius: 8px;
            padding-left: 12px;
            padding-right: 12px;
            font-size: 14px;
        }

        QLineEdit:focus
        {
            border: 2px solid #2563EB;
            background-color: #FFFFFF;
        }

        QPushButton#loginButton
        {
            background-color: #2563EB;
            color: #FFFFFF;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        QPushButton#loginButton:hover
        {
            background-color: #1D4ED8;
        }

        QPushButton#loginButton:pressed
        {
            background-color: #1E40AF;
        }

        QPushButton#guestButton
        {
            background-color: #FFFFFF;
            color: #334155;
            border: 1px solid #CBD5E1;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        QPushButton#guestButton:hover
        {
            background-color: #F1F5F9;
        }

        QLabel#separatorLabel
        {
            color: #94A3B8;
            font-size: 11px;
            font-weight: bold;
        }

        QLabel#loginStatus
        {
            color: #DC2626;
            background-color: #FEE2E2;
            border-radius: 6px;
            padding: 8px;
            font-size: 12px;
        }

        QLabel#versionLabel
        {
            color: #94A3B8;
            font-size: 11px;
        }

    )");
}

// Initialize Authentication

void LoginWindow::initializeAuthentication()
{
    if (!authManager.initialize())
    {
        loginStatusLabel->setText("Authentication system unavailable.");
        loginStatusLabel->show();

        loginButton->setEnabled(false);

        QMessageBox::critical(this, "Authentication Error", authManager.getLastError());

        return;
    }

    bool exists;

    if (!authManager.hasAdministrator(exists))
    {
        loginButton->setEnabled(false);

        loginStatusLabel->setText("Unable to retrieve administrator information.");
        loginStatusLabel->show();

        QMessageBox::critical(this, "Authentication Error", authManager.getLastError());

        return;
    }

    if (!exists)
    {
        if (!setupAdministrator())
        {
            loginStatusLabel->setText("Administrator setup is required. Restart the application to complete setup.");
            loginStatusLabel->show();

            loginButton->setEnabled(false);

            return;
        }
    }

    authenticationReady = true;
}

// First-Time Administrator Setup

bool LoginWindow::setupAdministrator()
{
    QMessageBox::information(this, "Welcome to CertiChain", "No administrator account exists. Please create your administrator credentials.");

    while (true)
    {
        bool accepted;

        QString username = QInputDialog::getText(this, "Administrator Setup", "Create a username:", QLineEdit::Normal, "", &accepted);

        if (!accepted)
        {
            return false;
        }

        username = username.trimmed();

        if (username.isEmpty())
        {
            QMessageBox::warning(this, "Invalid Username", "Username cannot be empty.");
            continue;
        }

        QString password = QInputDialog::getText(this, "Administrator Setup", "Create a password (minimum 12 characters):", QLineEdit::Password, "", &accepted);

        if (!accepted)
        {
            return false;
        }

        if (password.length() < 12)
        {
            QMessageBox::warning(this, "Invalid Password", "Password must contain at least 12 characters.");
            continue;
        }

        QString confirmPassword = QInputDialog::getText(this, "Confirm Password", "Enter your password again:", QLineEdit::Password, "", &accepted);

        if (!accepted)
        {
            return false;
        }

        if (password != confirmPassword)
        {
            QMessageBox::warning(this, "Password Mismatch", "The passwords do not match.");
            continue;
        }

        if (!authManager.createAdministrator(username, password))
        {
            QMessageBox::critical(this, "Registration Error", authManager.getLastError());
            return false;
        }

        QMessageBox::information(this, "Account Created", "Administrator account created successfully. You can now sign in.");

        usernameInput->setText(username);
        passwordInput->setFocus();

        return true;
    }
}