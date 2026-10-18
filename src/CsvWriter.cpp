#include "CsvWriter.h"

#include <stdexcept>

// Turns the enums into readable text for the file
std::string eventTypeToString(EventType type) {
    switch (type) {
        case EventType::ZDecay:     return "ZDecay";
        case EventType::Background: return "Background";
    }
    return "Unknown";
}

std::string particleTypeToString(ParticleType type) {
    switch (type) {
        case ParticleType::Muon: return "Muon";
        case ParticleType::Pion: return "Pion";
    }
    return "Unknown";
}

CsvWriter::CsvWriter(const std::string& filename) : file_(filename) {
    if (!file_.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    file_ << "event,eventType,particleType,charge,px,py,pz\n";
}

void CsvWriter::writeEvent(const Event& event) {
    for (const Particle& p : event.getParticles()) {
        file_ << event.getNumber() << ','
              << eventTypeToString(event.getEventType()) << ','
              << particleTypeToString(p.getType()) << ','
              << p.getCharge() << ','
              << p.getPx() << ','
              << p.getPy() << ','
              << p.getPz() << '\n';
    }
}