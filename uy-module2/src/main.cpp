#include <QApplication>
#include <QFile>
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application metadata
    QApplication::setApplicationName("Uranium Yellowcake");
    QApplication::setApplicationVersion("1.0.0");
    QApplication::setOrganizationName("UY");
    
    // Set global font
    QFont defaultFont("Segoe UI", 10);
    app.setFont(defaultFont);
    
    // Create and show main window
    MainWindow window;
    window.show();
    
    return app.exec();
}
