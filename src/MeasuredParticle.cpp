#include "MeasuredParticle.h"
#include <cmath>

const double MUON_MASS = 0.106;  // GeV

MeasuredParticle::MeasuredParticle(int charge, double px, double py, double pz, Layer deepestLayer)
    : charge_(charge), px_(px), py_(py), pz_(pz), deepestLayer_(deepestLayer) {}

int MeasuredParticle::getCharge() const { return charge_; }
double MeasuredParticle::getPx() const { return px_; }
double MeasuredParticle::getPy() const { return py_; }
double MeasuredParticle::getPz() const { return pz_; }
Layer MeasuredParticle::getDeepestLayer() const { return deepestLayer_; }

bool MeasuredParticle::isMuonCandidate() const {
    return deepestLayer_ == Layer::MuonChambers;
}

double MeasuredParticle::calculateP() const {
    return std::sqrt(px_ * px_ + py_ * py_ + pz_ * pz_);
}

double MeasuredParticle::calculatePt() const {
    return std::sqrt(px_ * px_ + py_ * py_);
}

double MeasuredParticle::calculateEta() const {
    return std::asinh(pz_ / calculatePt());
}

double MeasuredParticle::calculatePhi() const {
    return std::atan2(py_, px_);
}

double MeasuredParticle::calculateEnergyAsMuon() const {
    double p = calculateP();
    return std::sqrt(p * p + MUON_MASS * MUON_MASS);
}

double calculateInvariantMass(const MeasuredParticle& a, const MeasuredParticle& b) {
    // total energy of the pair: unlike momentum, energy has no direction, so nothing cancels
    double energy = a.calculateEnergyAsMuon() + b.calculateEnergyAsMuon();

    // total momentum, added direction by direction, so muons flying apart cancel out
    double px = a.getPx() + b.getPx();
    double py = a.getPy() + b.getPy();
    double pz = a.getPz() + b.getPz();

    // Energy and momentum are never lost when a particle decays, so by combining the energy and direction
    // of its products we can work out how heavy the original particle was
    return std::sqrt(energy * energy - (px * px + py * py + pz * pz));
}