#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <time.h>
#include <algorithm>
#include <limits>
using namespace std;

#define ROWS 5
#define COLS 5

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

//function to generate a random image
void genImage(int (&image)[ROWS+2][COLS+2]) { // Use a reference to a 2D array to avoid copying
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            image[i+1][j+1] = rand() % 256; // Generate a random value between 0 and 255
        }
    }
}

//function to display the image in the console
void displayImage(const int (&image)[ROWS+2][COLS+2]) { // Use a reference to a 2D array to avoid copying
    cout << "Image:\n\n";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << "\33[32m" << setw(4) << image[i+1][j+1] << " " << "\33[0m"; // Print each pixel value with a width of 4
        }
        cout << endl;
    }
    cout << endl;
}

void applyConvolution(const int (&inputImage)[ROWS+2][COLS+2], int (&outputImage)[ROWS+2][COLS+2], filters selectedFilter) {
    // Define the kernels for each filter
    // Reverse the kernel (180-degree rotation) as required by the assignment
    float kernel[3][3];
    switch (selectedFilter) {
        case AVERAGE:
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    kernel[i][j] = (float)1/9; // Average filter kernel
            break;
        case SHARPEN:
            kernel[0][0] = 0; kernel[0][1] = -1; kernel[0][2] = 0;
            kernel[1][0] = -1; kernel[1][1] = 5; kernel[1][2] = -1;
            kernel[2][0] = 0; kernel[2][1] = -1; kernel[2][2] = 0;
            break;
        case EDGEDETECTION:
            kernel[0][0] = 0; kernel[0][1] = -1; kernel[0][2] = 0;
            kernel[1][0] = -1; kernel[1][1] = 4; kernel[1][2] = -1;
            kernel[2][0] = 0; kernel[2][1] = -1; kernel[2][2] = 0;
            break;
        default:
            cout << "\33[31m" << "Invalid filter choice." << "\33[0m" << endl;
            return;
    }

    //reverse the kernel (180-degree rotation) as required by the assignment
    float revKernel[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            revKernel[i][j] = kernel[2 - i][2 - j];
        }
    }

    // Apply convolution
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            float sum = 0;
            for (int ki = -1; ki <= 1; ki++) {
                for (int kj = -1; kj <= 1; kj++) {
                    int ni = i + 1 + ki;
                    int nj = j + 1 + kj;
                    if (ni >= 1 && ni < ROWS + 1 && nj >= 1 && nj < COLS + 1) {
                        sum += inputImage[ni][nj] * revKernel[ki + 1][kj + 1];
                    }
                }
            }
            outputImage[i+1][j+1] = max(0, min(255, sum)); // Clamp the value to be between 0 and 255
        }
    }
}

int main()
{
    srand(time(0)); // Seed the random number generator with the current time
    bool isImageGenerated = false;
    bool isFilterSelected = false;
    bool isConvolutionApplied = false;
    filters selectedFilter = AVERAGE; // Default filter selection
    int filteredImage[ROWS+2][COLS+2] = {0}; // Initialize a 5x5 filtered image with zeros
    int primaryImage[ROWS+2][COLS+2] = {0}; // Initialize a 5x5 image with zeros
    cout << "\33[32m" << "Welcome to the Image Processing Program!" << "\33[0m" << endl;
    while (true)
    {
        displayMenu();
        menu1 choice = getUserChoice();
        switch (choice)
        {
        case GENERATEIMAGE:
            isImageGenerated = true;
            cout << "\33[32m" << "Image generated successfully." << "\33[0m" << endl;
            genImage(primaryImage);
            isConvolutionApplied = false; // Reset convolution applied status when a new image is generated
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
            applyConvolution(primaryImage, filteredImage, selectedFilter);
            isConvolutionApplied = true;
            cout << "\33[32m" << "Convolution applied successfully." << "\33[0m" << endl;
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

void displayMenu() {
    std::cout << "Menu:\n";
    std::cout << "1. Generate Image\n";
    std::cout << "2. Display Original Image\n";
    std::cout << "3. Select Filter\n";
    std::cout << "4. Apply Convolution\n";
    std::cout << "5. Show Filtered Image\n";
    std::cout << "6. Exit\n";
}

void printDefaultMessage() { 
    std::cout << "\33[31m" << "Invalid choice. Please try again.\n" << "\33[0m";
}

menu1 getUserChoice() {
    int choice;
    std::cout << "Enter your choice: ";
    std::cin >> choice;
    std::cin.clear(); // Clear any error flags
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore any remaining input in the buffer

    switch (choice) {
        case 1:
            return GENERATEIMAGE;
        case 2:
            return DISPLAYORIGINALIMAGE;
        case 3:
            return SELECTFILTER;
        case 4:
            return APPLYCONVOLUTION;
        case 5:
            return SHOWFILTEREDIMAGE;
        case 6:
            return EXIT;
        default:
            return INVALID;
    }
}

filters getFilterChoice() {
    int choice;
    std::cout << "Select a filter:\n";
    std::cout << "1. Average Filter\n";
    std::cout << "2. Sharpen Filter\n";
    std::cout << "3. Edge Detection Filter\n";
    std::cout << "Enter your choice: ";
    std::cin >> choice;
    std::cin.clear(); // Clear any error flags
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore any remaining input in the buffer

    switch (choice) {
        case 1:
            return AVERAGE;
        case 2:
            return SHARPEN;
        case 3:
            return EDGEDETECTION;
        default:
            return INVALIDFILTER; // Return an invalid filter
    }
}