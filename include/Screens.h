#pragma once
#include <string>
#include "FileManager.h"
class Screens {
    FileManager fm;
public:
    static void bankName();
    static void welcome();
    static void loginOptions();
    static int loginAs();
    static void invalid(int c);
    static void logout();
    static void loginScreen(int c, FileManager& fm);
    static void runApp();
};
