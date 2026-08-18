#include <QApplication>
#include <QFile>
#include <QDir>
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application info
    app.setApplicationName("Uranium Yellowcake");
    app.setOrganizationName("UY");
    app.setApplicationVersion("1.0.0");
    
    // Load stylesheet
    QFile styleFile(":/styles/UYStyle.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QString styleSheet = QLatin1String(styleFile.readAll());
        app.setStyleSheet(styleSheet);
        styleFile.close();
    }
    
    // Show startup screen
    MainWindow window;
    window.show();
    
    return app.exec();
}
