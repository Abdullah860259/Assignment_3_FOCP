#include <iostream>
#include <cstdlib>
#include <time.h>
#include "./Include/console.h"
using namespace std;

void genImage(int image[5][5], int rows = 5, int cols = 5) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            image[i][j] = rand() % 256; // Generate a random value between 0 and 255
        }
    }
}

void displayImage(int image[5][5], int rows = 5, int cols = 5) {
    cout << "Image:\n";
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            cout << setw(4) << image[i][j] << " "; // Print each pixel value with a width of 4
        }
        cout << endl;
    }
}

int main()
{
    srand(time(0)); // Seed the random number generator with the current time
    bool isImageGenerated = false;
    bool isFilterSelected = false;
    bool isConvolutionApplied = false;
    const int rows = 5;
    const int cols = 5;
    int primaryImage[rows][cols] = {0}; // Initialize a 5x5 image with zeros
    while (true)
    {
        displayMenu();
        menu1 choice = getUserChoice();
        switch (choice)
        {
        case GENERATEIMAGE:
            isImageGenerated = true;
            genImage(primaryImage, rows, cols);
            break;
        case DISPLAYORIGINALIMAGE:
            if (!isImageGenerated)
            {
                cout << "\33[31m" << "Please generate an image first." << "\33[0m" << endl;
                break;
            }
            displayImage(primaryImage, rows, cols);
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
            if (!isFilterSelected)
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