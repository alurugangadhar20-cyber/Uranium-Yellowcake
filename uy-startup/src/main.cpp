#include <QApplication>
#include "ui/StartupWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application info
    QCoreApplication::setApplicationName("Uranium Yellowcake");
    QCoreApplication::setApplicationVersion("1.0.0");
    QCoreApplication::setOrganizationName("UY");
    
    // Create and show startup window
    StartupWindow window;
    window.show();
    
    return app.exec();
}
