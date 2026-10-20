#include "Event.h"

Event::Event(int number, EventType type)
    : number_(number), type_(type) {}

void Event::addParticle(const Particle& particle) {
    particles_.push_back(particle);
}

int Event::getNumber() const { return number_; }
EventType Event::getEventType() const { return type_; }
const std::vector<Particle>& Event::getParticles() const { return particles_; }

std::string eventTypeToString(EventType type) {
    switch (type) {
        case EventType::ZDecay:     return "ZDecay";
        case EventType::Background: return "Background";
    }
    return "Unknown";
}
