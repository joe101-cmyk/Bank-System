

#include "include/Screens.h"
#include "include/FilesHelper.h"
#include <fstream>
#include <iostream>

int main() {
    std::ifstream f1("lastClientId.txt"); if (!f1) FilesHelper::saveLast("lastClientId.txt", 100);
    std::ifstream f2("lastEmployeeId.txt"); if (!f2) FilesHelper::saveLast("lastEmployeeId.txt", 200);
    std::ifstream f3("lastAdminId.txt"); if (!f3) FilesHelper::saveLast("lastAdminId.txt", 300);

    Screens::bankName();
    Screens::welcome();

    FileManager fm;
    while (true) {
        Screens::loginOptions();
        int choice = Screens::loginAs();
        if (choice == 0) {
            std::cout << "Exiting...\n";
            break;
        }
        if (choice < 0) {
            std::cout << "Invalid input\n";
            continue;
        }
        Screens::loginScreen(choice, fm);
    }
    return 0;
}
