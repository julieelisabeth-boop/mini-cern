#pragma once
#include <vector>
#include "Particle.h"

enum class EventType {
    ZDecay,      // a Z boson decayed to two muons
    Background   // random muons, no Z
};

class Event {
public:
    Event(int number, EventType type);

    // Adds one particle produced in the collision
    void addParticle(const Particle& particle);

    // Getters: stored values
    int getNumber() const;

    // Truth: what really happened in this collision. Only for checking results, the filters must never use it
    EventType getEventType() const;

    // All particles from this collision
    const std::vector<Particle>& getParticles() const;

private:
    int number_;
    EventType type_;
    std::vector<Particle> particles_;
};