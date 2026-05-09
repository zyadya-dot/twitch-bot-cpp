#include <QApplication>
#include <QStyleFactory>
#include "gui/MainWindow.h"
#include "utils/Logger.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Initialize logger
    Logger::init("twitch_bot.log");
    Logger::info("Starting Twitch Bot Control Center");
    
    // Set application properties
    app.setApplicationName("Twitch Bot Control Center");
    app.setApplicationVersion("1.0.0");
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Create and show main window
    MainWindow window;
    window.show();
    
    Logger::info("Application started successfully");
    
    return app.exec();
}
