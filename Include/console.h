#include <iostream>
#include <iomanip>

enum menu1
{
    INVALID = -1,
    GENERATEIMAGE,
    DISPLAYORIGINALIMAGE,
    SELECTFILTER,
    APPLYCONVOLUTION,
    SHOWFILTEREDIMAGE,
    EXIT
};

void displayMenu();
void printDefaultMessage();
menu1 getUserChoice();