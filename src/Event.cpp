#include "Event.h"

Event::Event(int number, EventType type)
    : number_(number), type_(type) {}

void Event::addParticle(const Particle& particle) {
    particles_.push_back(particle);
}

int Event::getNumber() const { return number_; }
EventType Event::getEventType() const { return type_; }
const std::vector<Particle>& Event::getParticles() const { return particles_; }
