#include "Particle.h"
#include <cmath>

const double MUON_MASS = 0.106;  // GeV
const double PION_MASS = 0.140;  // GeV

Particle::Particle(ParticleType type, int charge, double px, double py, double pz)
    : type_(type), charge_(charge), px_(px), py_(py), pz_(pz) {}

ParticleType Particle::getType() const { return type_; }
int Particle::getCharge() const { return charge_; }
double Particle::getPx() const { return px_; }
double Particle::getPy() const { return py_; }
double Particle::getPz() const { return pz_; }

double Particle::calculateMass() const {
    switch (type_) {
        case ParticleType::Muon:  return MUON_MASS;
        case ParticleType::Pion:  return PION_MASS;
    }
    return 0.0;
}

double Particle::calculateP() const {
    return std::sqrt(px_ * px_ + py_ * py_ + pz_ * pz_);
}

double Particle::calculatePt() const {
    return std::sqrt(px_ * px_ + py_ * py_);
}

double Particle::calculateEta() const {
    return std::asinh(pz_ / calculatePt());
}

double Particle::calculatePhi() const {
    return std::atan2(py_, px_);
}

double Particle::calculateEnergy() const {
    double p = calculateP();
    double m = calculateMass();
    return std::sqrt(p * p + m * m);
}