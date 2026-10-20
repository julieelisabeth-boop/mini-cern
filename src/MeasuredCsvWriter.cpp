#include "MeasuredCsvWriter.h"

#include <stdexcept>

// Turns the layer into readable text for the file
std::string layerToString(Layer layer) {
    switch (layer) {
        case Layer::Tracker:      return "Tracker";
        case Layer::Calorimeter:  return "Calorimeter";
        case Layer::MuonChambers: return "MuonChambers";
    }
    return "Unknown";
}

MeasuredCsvWriter::MeasuredCsvWriter(const std::string& filename) : file_(filename) {
    if (!file_.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    file_ << "event,eventType,charge,px,py,pz,layer\n";
}

void MeasuredCsvWriter::writeEvent(const MeasuredEvent& measuredEvent) {
    for (const MeasuredParticle& p : measuredEvent.getParticles()) {
        file_ << measuredEvent.getNumber() << ','
              << eventTypeToString(measuredEvent.getEventType()) << ','
              << p.getCharge() << ','
              << p.getPx() << ','
              << p.getPy() << ','
              << p.getPz() << ','
              << layerToString(p.getDeepestLayer()) << '\n';
    }
}