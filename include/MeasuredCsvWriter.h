#pragma once

#include <fstream>
#include <string>

#include "MeasuredEvent.h"

// Writes what the detector measured to a csv file, one row per measured particle
class MeasuredCsvWriter {
public:
    // Opens the file and writes the header row
    MeasuredCsvWriter(const std::string& filename);

    // Writes one row per measured particle in the event
    void writeEvent(const MeasuredEvent& measuredEvent);

private:
    std::ofstream file_;
};