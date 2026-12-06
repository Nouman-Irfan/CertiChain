#pragma once

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QInputDialog>
#include "AuthManager.h"

class LoginWindow : public QDialog
{
private:
    QLineEdit* usernameInput;
    QLineEdit* passwordInput;

    QPushButton* loginButton;
    QPushButton* guestButton;

    QLabel* loginStatusLabel;

    bool admin;

    // Interface Functions

    void setupInterface();
    void applyStyles();

    // Authentication Functions

    void authenticate();
    void continueAsGuest();

    // Authentication Manager

    AuthManager authManager;

    bool authenticationReady;

    // Administrator Setup

    void initializeAuthentication();
    bool setupAdministrator();

public:
    LoginWindow(QWidget* parent = nullptr);

    bool isAdmin() const;
};