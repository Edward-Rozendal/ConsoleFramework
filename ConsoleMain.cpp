#include "consoleframework.h"

#include <QThread>

#include <chrono>
#include <iostream>


void consoleMain()
{
    std::cout << "Console program started.\n";

    for (int i = 0; i < 600; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (escapePressed()) {
            std::cout << "Escape requested. Exiting loop.\n";
            break;
        }
        if (i % 10 == 0)
            std::cout << "i = " << i/10 << "\n";
    }

    std::cout << "Enter your name: ";
    std::string name;
    std::cin >> name;

    std::cout << "Hello, " << name << "\n";
}
