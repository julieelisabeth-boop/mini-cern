#pragma once
#include <fstream>
#include <string>
#include "Event.h"

class CsvWriter {
public:
    // Opens the file and writes the header row
    CsvWriter(const std::string& filename);

    // Writes one row per particle in the event
    void writeEvent(const Event& event);

private:
    std::ofstream file_;
};