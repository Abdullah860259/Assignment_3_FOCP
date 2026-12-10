#include <iostream>
#include "./Include/console.h"
using namespace std;

int main()
{
    bool isImageGenerated = false;
    bool isFilterSelected = false;
    bool isConvolutionApplied = false;
    while (true)
    {
        displayMenu();
        menu1 choice = getUserChoice();
        switch (choice)
        {
        case GENERATEIMAGE:
            isImageGenerated = true;
            break;
        case DISPLAYORIGINALIMAGE:
            if (!isImageGenerated)
            {
                cout << "\33[31m" << "Please generate an image first." << "\33[0m" << endl;
                break;
            }
            break;
        case SELECTFILTER:
            if (!isImageGenerated)
            {
                cout << "\33[31m" << "Please generate an image first." << "\33[0m" << endl;
                break;
            }
            isFilterSelected = true;
            break;
        case APPLYCONVOLUTION:
            if(!isFilterSelected)
            {
                cout << "\33[31m" << "Please select a filter first." << "\33[0m" << endl;
                break;
            }
            isConvolutionApplied = true;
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