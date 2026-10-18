#pragma once

#include <random>

#include "Event.h"
#include "MeasuredEvent.h"

// Turns the original event (Event) into what the detector can measure (MeasuredEvent)
class Detector {
public:
    // The seed decides the measurement errors: same seed = same measurements
    Detector(unsigned int seed);

    // Measures one whole event
    MeasuredEvent measure(const Event& event);

private:
    // Rule 1: can the detector see this particle at all? (|η| < 2.4)
    bool isInsideDetector(const Particle& original) const;

    // Rule 2: how far does the particle get? (muons above 3 GeV reach the muon chambers)
    Layer findDeepestLayer(const Particle& original) const;

    // Rule 3: how precise is the measurement? (1 % in the barrel, 3 % in the endcap)
    double findResolution(const Particle& original) const;

    std::mt19937 rng_;
};