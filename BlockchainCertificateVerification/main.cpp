#include "MainWindow.h"
#include "LoginWindow.h"
#include <QtWidgets/QApplication>
#include <QDialog>
#include <QIcon>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    // Application Branding

    a.setApplicationName("CertiChain");
    a.setApplicationVersion("1.0.1");
    a.setWindowIcon(QIcon(":/branding/icon.png"));

    a.setQuitOnLastWindowClosed(false);

    while (true)
    {
        bool isAdmin = false;

        // Login Session

        {
            LoginWindow login;

            if (login.exec() != QDialog::Accepted)
            {
                return 0;
            }

            isAdmin = login.isAdmin();
        }

        // Application Session

        a.setQuitOnLastWindowClosed(true);

        MainWindow w(isAdmin);

        w.show();

        a.exec();

        if (!w.isLogoutRequested())
        {
            break;
        }

        a.setQuitOnLastWindowClosed(false);
    }

    return 0;
}