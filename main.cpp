#include <iostream>
#include "./Include/filters.h"
#include "./Include/console.h"
using namespace std;

int main()
{
    while (true)
    {
        displayMenu();
        menu1 choice = getUserChoice();
        switch (choice)
        {
        case GENERATEIMAGE:
            break;
        case DISPLAYORIGINALIMAGE:
            break;
        case SELECTFILTER:
            break;
        case APPLYCONVOLUTION:
            break;
        case SHOWFILTEREDIMAGE:
            break;
        case EXIT:
            cout << "\33[32m" << "Exiting the program." << "\33[0m" << endl;
            return 0;
        default:
            printDefaultMessage();
            break;
        }
    }
    return 0;
}