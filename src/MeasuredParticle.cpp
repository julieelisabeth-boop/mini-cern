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