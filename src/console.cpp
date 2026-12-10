#include "../Include/console.h"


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