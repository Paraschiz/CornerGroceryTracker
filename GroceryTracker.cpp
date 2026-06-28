// GroceryTracker.cpp
// Jessie Guzman
// CS-210
// 06/21/2026

#include "GroceryTracker.h"

#include <fstream>
#include <iostream>
#include <iomanip>

GroceryTracker::GroceryTracker(const std::string& inputFile,
                               const std::string& backupFile)
    : inputFileName(inputFile), backupFileName(backupFile) {
}

bool GroceryTracker::LoadFromFile() {
    std::ifstream inFile(inputFileName);
    if (!inFile.is_open()) {
        return false;
    }

    itemFrequencies.clear();

    std::string item;
    while (inFile >> item) {
        itemFrequencies[item]++;
    }

    inFile.close();
    return true;
}

bool GroceryTracker::BackupToFile() const {
    std::ofstream outFile(backupFileName);
    if (!outFile.is_open()) {
        return false;
    }

    for (const auto& entry : itemFrequencies) {
        outFile << entry.first << " " << entry.second << "\n";
    }

    outFile.close();
    return true;
}

int GroceryTracker::GetFrequency(const std::string& item) const {
    auto it = itemFrequencies.find(item);
    if (it == itemFrequencies.end()) {
        return 0;
    }
    return it->second;
}

void GroceryTracker::PrintAllFrequencies() const {
    if (itemFrequencies.empty()) {
        std::cout << "No data to display.\n";
        return;
    }

    for (const auto& entry : itemFrequencies) {
        std::cout << std::left << std::setw(15) << entry.first
                  << entry.second << "\n";
    }
}

void GroceryTracker::PrintHistogram() const {
    if (itemFrequencies.empty()) {
        std::cout << "No data to display.\n";
        return;
    }

    for (const auto& entry : itemFrequencies) {
        std::cout << std::left << std::setw(15) << entry.first;
        for (int i = 0; i < entry.second; i++) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}