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

enum filters 
{
    INVALIDFILTER = -1,
    AVERAGE = 1,
    SHARPEN,
    EDGEDETECTION
};

void displayMenu();
void printDefaultMessage();
menu1 getUserChoice();
filters getFilterChoice();