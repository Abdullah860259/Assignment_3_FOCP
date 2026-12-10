#include <iostream>
#include <cstdlib>
#include <time.h>
#include "./Include/console.h"
using namespace std;

#define ROWS 5
#define COLS 5

void genImage(int image[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            image[i][j] = rand() % 256; // Generate a random value between 0 and 255
        }
    }
    cout << "\33[32m" << "Image generated successfully." << "\33[0m" << endl;
}

void displayImage(const int image[ROWS][COLS], int rows = 5, int cols = 5) {
    cout << "Image:\n\n";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << "\33[32m" << setw(4) << image[i][j] << " " << "\33[0m"; // Print each pixel value with a width of 4
        }
        cout << endl;
    }
    cout << endl;
}

int main()
{
    srand(time(0)); // Seed the random number generator with the current time
    bool isImageGenerated = false;
    bool isFilterSelected = false;
    bool isConvolutionApplied = false;
    filters selectedFilter = AVERAGE; // Default filter selection
    int filteredImage[ROWS][COLS] = {0}; // Initialize a 5x5 filtered image with zeros
    int primaryImage[ROWS][COLS] = {0}; // Initialize a 5x5 image with zeros
    while (true)
    {
        displayMenu();
        menu1 choice = getUserChoice();
        switch (choice)
        {
        case GENERATEIMAGE:
            isImageGenerated = true;
            genImage(primaryImage);
            break;
        case DISPLAYORIGINALIMAGE:
            if (!isImageGenerated)
            {
                cout << "\33[31m" << "Please generate an image first." << "\33[0m" << endl;
                break;
            }
            displayImage(primaryImage);
            break;
        case SELECTFILTER:
            if (!isImageGenerated)
            {
                cout << "\33[31m" << "Please generate an image first." << "\33[0m" << endl;
                break;
            }
            selectedFilter = getFilterChoice();
            if (selectedFilter == INVALIDFILTER) {
                cout << "\33[31m" << "Invalid filter choice." << "\33[0m" << endl;
                break;
            }
            cout << "\33[32m" << "Filter selected." << "\33[0m" << endl;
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
            if(!isConvolutionApplied)
            {
                cout << "\33[31m" << "Please apply convolution first." << "\33[0m" << endl;
                break;
            }
            displayImage(filteredImage);
            break;
        case EXIT:
            cout << "\33[32m" << "Exiting the program." << "\33[0m" << endl;
            cout << "\33[32m" << "Thank you for using the program!" << "\33[0m" << endl;
            cout << "\33[32m" << "BUILT BY ABDULLAH ANWAR" << "\33[0m" << endl;
            return 0;
        default:
            printDefaultMessage();
            break;
        }
    }
    return 0;
}