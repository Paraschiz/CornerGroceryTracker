// main.cpp
// Jessie Guzman
// CS-210
// 06/21/2026
// Corner Grocer item-tracking program.

#include "GroceryTracker.h"

#include <iostream>
#include <limits>
#include <string>

void DisplayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "   Corner Grocer Item-Tracking Program\n";
    std::cout << "========================================\n";
    std::cout << "1. Look up the frequency of a specific item\n";
    std::cout << "2. Print the frequency of all items\n";
    std::cout << "3. Print a histogram of all item frequencies\n";
    std::cout << "4. Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Enter your choice (1-4): ";
}

// Loops until the user enters an integer within the given range.
int GetValidatedChoice(int minOption, int maxOption) {
    int choice;
    while (true) {
        if (std::cin >> choice) {
            if (choice >= minOption && choice <= maxOption) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return choice;
            }
            std::cout << "Please enter a number between "
                      << minOption << " and " << maxOption << ": ";
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number ("
                      << minOption << "-" << maxOption << "): ";
        }
    }
}

int main() {
    GroceryTracker tracker("./CS210_Project_Three_Input_File.txt",
                           "frequency.dat");

    if (!tracker.LoadFromFile()) {
        std::cerr << "Error: Unable to open input file "
                  << "'CS210_Project_Three_Input_File.txt'.\n";
        return 1;
    }

    if (!tracker.BackupToFile()) {
        std::cerr << "Warning: Unable to create backup file 'frequency.dat'.\n";
    }

    int choice = 0;
    while (choice != 4) {
        DisplayMenu();
        choice = GetValidatedChoice(1, 4);

        switch (choice) {
            case 1: {
                std::cout << "\nEnter the item you wish to look up: ";
                std::string item;
                std::getline(std::cin, item);

                if (item.empty()) {
                    std::cout << "No item entered.\n";
                    break;
                }

                int frequency = tracker.GetFrequency(item);
                std::cout << "\n" << item << " was purchased "
                          << frequency << " time(s).\n";
                break;
            }
            case 2:
                std::cout << "\nItem Frequencies:\n";
                std::cout << "-----------------\n";
                tracker.PrintAllFrequencies();
                break;
            case 3:
                std::cout << "\nItem Frequency Histogram:\n";
                std::cout << "-------------------------\n";
                tracker.PrintHistogram();
                break;
            case 4:
                std::cout << "\nThank you for using the Corner Grocer "
                          << "tracking program. Goodbye!\n";
                break;
        }
    }

    return 0;
}