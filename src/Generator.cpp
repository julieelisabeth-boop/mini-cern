#include "Generator.h"

#include <cmath>

const double Z_MASS = 91.2;                   // GeV
const double SIGNAL_FRACTION = 0.10;          // 10 % of events are Z decays
const double ETA_MAX = 2.4;                   // CMS muon detector limit
const double BACKGROUND_MUON_MEAN_PT = 10.0;  // GeV
const double PION_MEAN_PT = 1.0;              // GeV
const int MAX_PIONS = 5;

Generator::Generator(unsigned int seed) : rng_(seed) {} //Generate event with random seed,
// Makes it possible ot genereate the exact event again

Event Generator::generateEvent(int number) { //generates 10% Z events and 90% background events
    if (uniform(0.0, 1.0) < SIGNAL_FRACTION) {
        return makeZEvent(number); //calls makeZEvent with is implemeneted below
    }
    return makeBackgroundEvent(number); //the same for BackgroundEvent
}

Event Generator::makeZEvent(int number) {
    Event event(number, EventType::ZDecay);

    // Fixed rule: the Z is at rest, so each muon gets half its mass as momentum
    double p = Z_MASS / 2.0;

    // Random: only the direction
    double cosTheta = uniform(-1.0, 1.0);
    double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);
    double phi = uniform(-M_PI, M_PI);

    double px = p * sinTheta * std::cos(phi);
    double py = p * sinTheta * std::sin(phi);
    double pz = p * cosTheta;

    // Fixed rule: the second muon flies exactly the opposite way, with opposite charge
    event.addParticle(Particle(ParticleType::Muon, -1, px, py, pz));
    event.addParticle(Particle(ParticleType::Muon, +1, -px, -py, -pz));

    addPions(event); 
    return event;
}

Event Generator::makeBackgroundEvent(int number) {
    Event event(number, EventType::Background);

    // Two muons that have nothing to do with each other
    for (int i = 0; i < 2; i++) {
        double pt = exponential(BACKGROUND_MUON_MEAN_PT); //fast particles usually are rare, therefore exp
        double eta = uniform(-ETA_MAX, ETA_MAX); //random unifrom eta (-2.4-2.4)
        double phi = uniform(-M_PI, M_PI); //phi is also random uniform (-pi - pi)
        event.addParticle(makeFromPtEtaPhi(ParticleType::Muon, randomCharge(), pt, eta, phi));
    }

    addPions(event);
    return event;
}

void Generator::addPions(Event& event) {
    std::uniform_int_distribution<int> count(0, MAX_PIONS);
    int numberOfPions = count(rng_);

    for (int i = 0; i < numberOfPions; i++) {
        double pt = exponential(PION_MEAN_PT);
        double eta = uniform(-ETA_MAX, ETA_MAX);
        double phi = uniform(-M_PI, M_PI);
        event.addParticle(makeFromPtEtaPhi(ParticleType::Pion, randomCharge(), pt, eta, phi));
    }
}

Particle Generator::makeFromPtEtaPhi(ParticleType type, int charge, double pt, double eta, double phi) {
    double px = pt * std::cos(phi);
    double py = pt * std::sin(phi);
    double pz = pt * std::sinh(eta);
    return Particle(type, charge, px, py, pz);
}

double Generator::uniform(double min, double max) {
    std::uniform_real_distribution<double> dist(min, max);
    return dist(rng_);
}

double Generator::exponential(double mean) {
    std::exponential_distribution<double> dist(1.0 / mean);
    return dist(rng_);
}

int Generator::randomCharge() {
    return uniform(0.0, 1.0) < 0.5 ? -1 : +1;
}