#pragma once

// How far a particle got through the detector, from the inside out
enum class Layer {
    Tracker,       // inner layer: every charged particle is seen here
    Calorimeter,   // middle layer: pions and slow muons stop here
    MuonChambers   // outer layer: only muons get this far
};

// A particle as the detector saw it. No type: the detector must work that out itself
class MeasuredParticle {
public:
    MeasuredParticle(int charge, double px, double py, double pz, Layer deepestLayer);

    // Getters: measured values
    int getCharge() const;
    double getPx() const;
    double getPy() const;
    double getPz() const;
    Layer getDeepestLayer() const;

    // Reached the muon chambers = it must be a muon
    bool isMuonCandidate() const;

    // |p| = √(px² + py² + pz²) — total momentum
    double calculateP() const;

    // pT = √(px² + py²) — transverse momentum
    double calculatePt() const;

    // η = asinh(pz / pT) — how much it tilts towards the beam
    double calculateEta() const;

    // φ = atan2(py, px) — which way around the beam it points
    double calculatePhi() const;

    // E = √(p² + m²) with the muon mass, only meaningful for muon candidates
    double calculateEnergyAsMuon() const;

private:
    int charge_;
    double px_;
    double py_;
    double pz_;
    Layer deepestLayer_;
};