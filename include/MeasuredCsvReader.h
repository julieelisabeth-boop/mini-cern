#pragma once

#include <fstream>
#include <string>

#include "MeasuredEvent.h"

// Reads measured.csv back into MeasuredEvents, one event at a time.
class MeasuredCsvReader {
public:
    // Opens the file and skips the header row
    MeasuredCsvReader(const std::string& filename);

    // True as long as there are more events left in the file
    bool hasNextEvent() const;

    // Collects all rows with the same event number into one MeasuredEvent
    MeasuredEvent readNextEvent();

private:
    // Reads the next line of the file into nextLine_
    void readNextLine();

    std::ifstream file_;
    std::string nextLine_;   // the line that is waiting to be used
    bool hasNextLine_;       // false when the file is finished
};