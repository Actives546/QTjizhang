#include <QApplication>
#include "main_window.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    app.setStyle("Fusion");
    
    MainWindow mainWindow;
    mainWindow.show();
    
    return app.exec();
}
