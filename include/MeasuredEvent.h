#pragma once

#include <vector>

#include "Event.h"
#include "MeasuredParticle.h"

// One collision as the detector saw it
class MeasuredEvent {
public:
    MeasuredEvent(int number, EventType type);

    // Adds one particle the detector measured
    void addParticle(const MeasuredParticle& particle);

    // Getters
    int getNumber() const;

    // Truth: only for checking results afterwards, the filters must never use it
    EventType getEventType() const;

    // All particles the detector measured in this collision
    const std::vector<MeasuredParticle>& getParticles() const;

private:
    int number_;
    EventType type_;
    std::vector<MeasuredParticle> particles_;
};