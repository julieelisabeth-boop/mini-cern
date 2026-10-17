#pragma once

#include <random>

#include "Event.h"

class Generator {
public:
    // The seed decides the random numbers (same seed = same events every time)
    Generator(unsigned int seed);

    // Makes one event (10 % Z decays, 90 % background)
    Event generateEvent(int number);

private:
    // Two muons from a Z at rest: 45.6 GeV each, opposite directions and charges
    Event makeZEvent(int number);

    // Two unrelated muons with random momentum, direction and charge
    Event makeBackgroundEvent(int number);

    // Adds 0–5 slow pions to an event (both Z and background)
    void addPions(Event& event);

    // Builds a particle from pT, η, φ instead of px, py, pz
    Particle makeFromPtEtaPhi(ParticleType type, int charge, double pt, double eta, double phi);

    // Random number helpers
    double uniform(double min, double max);
    double exponential(double mean);
    int randomCharge();

    std::mt19937 rng_;
};