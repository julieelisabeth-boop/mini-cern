#include "MeasuredCsvReader.h"

#include <sstream>
#include <stdexcept>
#include <vector>

// Turns the text from the file back into the enums
EventType stringToEventType(const std::string& text) {
    if (text == "ZDecay") return EventType::ZDecay;
    return EventType::Background;
}

Layer stringToLayer(const std::string& text) {
    if (text == "MuonChambers") return Layer::MuonChambers;
    if (text == "Calorimeter") return Layer::Calorimeter;
    return Layer::Tracker;
}

// Splits one line at the commas, e.g. "21,ZDecay,-1" becomes {"21", "ZDecay", "-1"}
std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

MeasuredCsvReader::MeasuredCsvReader(const std::string& filename)
    : file_(filename), hasNextLine_(false) {
    if (!file_.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    std::string header;
    std::getline(file_, header);   // skip the header row
    readNextLine();                // get the first data line ready
}

bool MeasuredCsvReader::hasNextEvent() const {
    return hasNextLine_;
}

MeasuredEvent MeasuredCsvReader::readNextEvent() {
    std::vector<std::string> fields = splitLine(nextLine_);
    int number = std::stoi(fields[0]);
    MeasuredEvent event(number, stringToEventType(fields[1]));

    // keep adding rows as long as they belong to the same event
    while (hasNextLine_) {
        fields = splitLine(nextLine_);
        if (std::stoi(fields[0]) != number) {
            break;   // a new event starts here, the line waits for the next call
        }
        event.addParticle(MeasuredParticle(std::stoi(fields[2]),
                                           std::stod(fields[3]),
                                           std::stod(fields[4]),
                                           std::stod(fields[5]),
                                           stringToLayer(fields[6])));
        readNextLine();
    }
    return event;
}

void MeasuredCsvReader::readNextLine() {
    hasNextLine_ = static_cast<bool>(std::getline(file_, nextLine_));
}