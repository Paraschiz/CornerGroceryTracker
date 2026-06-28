// GroceryTracker.h
// Jessie Guzman
// CS-210
// 06/21/2026
// Tracks item purchase frequencies from a text file.

#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H

#include <string>
#include <map>

class GroceryTracker {
private:
    std::map<std::string, int> itemFrequencies;
    std::string inputFileName;
    std::string backupFileName;

public:
    GroceryTracker(const std::string& inputFile, const std::string& backupFile);

    bool LoadFromFile();
    bool BackupToFile() const;
    int GetFrequency(const std::string& item) const;
    void PrintAllFrequencies() const;
    void PrintHistogram() const;
};

#endif