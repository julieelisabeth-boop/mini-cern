#include <gtest/gtest.h>
#include <cmath>
#include "MeasuredParticle.h"

// the getters give back what we put in
TEST(MeasuredParticleTest, Getters) {
    MeasuredParticle p(-1, 3.0, 4.0, 12.0, Layer::MuonChambers);
    EXPECT_EQ(p.getCharge(), -1);
    EXPECT_DOUBLE_EQ(p.getPx(), 3.0);
    EXPECT_DOUBLE_EQ(p.getPy(), 4.0);
    EXPECT_DOUBLE_EQ(p.getPz(), 12.0);
    EXPECT_EQ(p.getDeepestLayer(), Layer::MuonChambers);
}

// only particles that reached the muon chambers count as muons
TEST(MeasuredParticleTest, MuonCandidate) {
    MeasuredParticle inTracker(1, 1.0, 1.0, 1.0, Layer::Tracker);
    MeasuredParticle inCalorimeter(1, 1.0, 1.0, 1.0, Layer::Calorimeter);
    MeasuredParticle inMuonChambers(1, 1.0, 1.0, 1.0, Layer::MuonChambers);

    EXPECT_FALSE(inTracker.isMuonCandidate());
    EXPECT_FALSE(inCalorimeter.isMuonCandidate());
    EXPECT_TRUE(inMuonChambers.isMuonCandidate());
}

// 3-4-12 gives pT = 5 and p = 13
TEST(MeasuredParticleTest, PtAndP) {
    MeasuredParticle p(-1, 3.0, 4.0, 12.0, Layer::MuonChambers);
    EXPECT_NEAR(p.calculatePt(), 5.0, 1e-9);
    EXPECT_NEAR(p.calculateP(), 13.0, 1e-9);
}

// standing still, so the energy is just the muon mass
TEST(MeasuredParticleTest, EnergyAsMuonAtRest) {
    MeasuredParticle p(-1, 0.0, 0.0, 0.0, Layer::MuonChambers);
    EXPECT_NEAR(p.calculateEnergyAsMuon(), 0.106, 1e-9);
}