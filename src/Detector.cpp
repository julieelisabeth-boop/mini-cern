#include "Detector.h"

#include <cmath>

const double ETA_MAX = 2.4;              // CMS muon detector limit
const double MUON_MIN_P = 3.0;           // GeV: slower muons stop before the muon chambers
const double BARREL_ETA_MAX = 1.2;       // |η| < 1.2 is the barrel, beyond that the endcap
const double BARREL_RESOLUTION = 0.01;   // 1 %
const double ENDCAP_RESOLUTION = 0.03;   // 3 %

Detector::Detector(unsigned int seed) : rng_(seed) {}

MeasuredEvent Detector::measure(const Event& event) { //takes a true event and sends it through the detector to recieve the measuredevent
    MeasuredEvent measured(event.getNumber(), event.getEventType()); //makes a new empty measuredevent object with the same number and type

    for (const Particle& original : event.getParticles()) {
        // Rule 1: particles too close to the beam are never measured
        if (!isInsideDetector(original)) {
            continue;
        }

        // Rule 2: how far did it get?
        Layer layer = findDeepestLayer(original);

        // Rule 3: the momentum is measured a little wrong
        std::normal_distribution<double> error(1.0, findResolution(original)); // centred on 1.0 (a perfect measurement), spread = the resolution (1 % or 3 %)
        double factor = error(rng_); // picks this particle's error; the resolution decides how big it tends to be (1 % barrel, 3 % endcap)

        measured.addParticle(MeasuredParticle(original.getCharge(),  // charge is measured perfectly (a simplification)
                                      original.getPx() * factor,  // same factor on all three, so only the length changes,
                                      original.getPy() * factor,  // not the direction
                                      original.getPz() * factor,
                                      layer));                    // the deepest layer it reached (rule 2)
    }
    return measured;
}

// Rule 1: the detector can only see particles with |η| below the limit
bool Detector::isInsideDetector(const Particle& original) const {
    return std::abs(original.calculateEta()) < ETA_MAX;
}

// Rule 2: a muon with enough momentum reaches the muon chambers.
// Everything else stops in the calorimeter, including slow muons
Layer Detector::findDeepestLayer(const Particle& original) const {
    if (original.getType() == ParticleType::Muon && original.calculateP() > MUON_MIN_P) {
        return Layer::MuonChambers;
    }
    return Layer::Calorimeter;
}

// Rule 3: the barrel (|η| < 1.2) measures more precisely than the endcap
double Detector::findResolution(const Particle& original) const {
    if (std::abs(original.calculateEta()) < BARREL_ETA_MAX) {
        return BARREL_RESOLUTION;
    }
    return ENDCAP_RESOLUTION;
}