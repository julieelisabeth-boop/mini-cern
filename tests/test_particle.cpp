#include <gtest/gtest.h>
#include <cmath>
#include "Particle.h"

// testing getters
TEST(ParticleTest, Getters) {
    Particle p(ParticleType::Muon, -1, 3.0, 4.0, 12.0);
    EXPECT_EQ(p.getType(), ParticleType::Muon);
    EXPECT_EQ(p.getCharge(), -1);
    EXPECT_DOUBLE_EQ(p.getPx(), 3.0);
    EXPECT_DOUBLE_EQ(p.getPy(), 4.0);
    EXPECT_DOUBLE_EQ(p.getPz(), 12.0);
}

// testing muon and noise mass
TEST(ParticleTest, Mass) {
    Particle muon(ParticleType::Muon, -1, 0.0, 0.0, 1.0);
    Particle noise(ParticleType::Noise, 1, 0.0, 0.0, 1.0);
    EXPECT_NEAR(muon.calculateMass(), 0.106, 1e-9);
    EXPECT_NEAR(noise.calculateMass(), 0.140, 1e-9);
}

// 3^2 + 4^2 = 25, sqrt is 5
TEST(ParticleTest, Pt) {
    Particle p(ParticleType::Muon, -1, 3.0, 4.0, 12.0);
    EXPECT_NEAR(p.calculatePt(), 5.0, 1e-9);
}

// 9 + 16 + 144 = 169, sqrt is 13
TEST(ParticleTest, TotalMomentum) {
    Particle p(ParticleType::Muon, -1, 3.0, 4.0, 12.0);
    EXPECT_NEAR(p.calculateP(), 13.0, 1e-9);
}

// only py, so it points straight up (90 degrees)
TEST(ParticleTest, Phi) {
    Particle p(ParticleType::Muon, -1, 0.0, 5.0, 0.0);
    EXPECT_NEAR(p.calculatePhi(), M_PI / 2, 1e-9);
}

// pz is 0 so it goes straight out from the beam
TEST(ParticleTest, EtaZero) {
    Particle p(ParticleType::Muon, -1, 3.0, 4.0, 0.0);
    EXPECT_NEAR(p.calculateEta(), 0.0, 1e-9);
}

// asinh(3/4) is the same as ln(2)
TEST(ParticleTest, EtaTilted) {
    Particle p(ParticleType::Muon, -1, 4.0, 0.0, 3.0);
    EXPECT_NEAR(p.calculateEta(), std::log(2.0), 1e-9);
}

// standing still, so the energy is just the mass
TEST(ParticleTest, EnergyAtRest) {
    Particle p(ParticleType::Muon, -1, 0.0, 0.0, 0.0);
    EXPECT_NEAR(p.calculateEnergy(), 0.106, 1e-9);
}