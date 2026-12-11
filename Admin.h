#ifndef ADMIN_H
#define ADMIN_H
#include <string>
#include <iostream>
struct Admin {
    static bool login() {
        std::string username, password;
        std::cout << "Username: ";
        if (!std::getline(std::cin, username)) return false;
        std::cout << "Password (visible): ";
        if (!std::getline(std::cin, password)) return false;
        // Demonstration only; never use hard-coded credentials in a real system.
        return username == "admin" && password == "admin123";
    }
};
#endif
