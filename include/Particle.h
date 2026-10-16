#pragma once

enum class ParticleType
{
Muon,
Noise
};

class Particle
{
public:
Particle(ParticleType type, int charge, double px, double py, double pz);

ParticleType getType() const;
int getCharge() const;
double getPx() const;
double getPy() const;
double getPz() const;

    // Rest mass, from the type: muon = 0.106, noise (pion) = 0.140
    double calculateMass() const;
    // |p| = √(px² + py² + pz²) total momentum (length of the momentum vector)
    double calculateP() const;
    // pT = √(px² + py²) transverse momentum, perpendicular to the beam (high pT = interesting)
    double calculatePt() const;
    // η = asinh(pz / pT) how much it tilts towards the beam (0 = straight out, large = close to the beam)
    double calculateEta() const;
    // φ = atan2(py, px) which way around the beam it points, like a clock hand (−π to π)
    double calculatePhi() const;
    // E = √(p² + m²) total energy: mass + motion
    double calculateEnergy() const;

private:
ParticleType type_;
int charge_;
double px_;
double py_;
double pz_;
};

