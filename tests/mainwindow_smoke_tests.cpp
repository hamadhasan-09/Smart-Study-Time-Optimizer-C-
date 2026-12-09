#include "../src/mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    MainWindow window;

    if (window.windowTitle() != "Smart Study Time Optimizer") {
        std::cout << "FAIL: main window title was not initialized.\n";
        return 1;
    }

    window.show();
    app.processEvents();

    if (!window.isVisible()) {
        std::cout << "FAIL: main window did not become visible.\n";
        return 1;
    }

    window.close();
    std::cout << "Main window smoke test passed.\n";
    return 0;
}
