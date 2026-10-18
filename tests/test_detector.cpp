#include <gtest/gtest.h>
#include <cmath>
#include "Detector.h"

// Puts one particle into an event, so we can send it through the detector
Event oneParticleEvent(const Particle& particle) {
    Event e(1, EventType::Background);
    e.addParticle(particle);
    return e;
}

// the measured event keeps the number and the truth label
TEST(DetectorTest, KeepsNumberAndType) {
    Detector detector(1);
    Event e(42, EventType::ZDecay);

    MeasuredEvent measured = detector.measure(e);

    EXPECT_EQ(measured.getNumber(), 42);
    EXPECT_EQ(measured.getEventType(), EventType::ZDecay);
}

// rule 1: a particle too close to the beam is not measured
TEST(DetectorTest, TooCloseToBeamIsLost) {
    Detector detector(1);
    Particle inside(ParticleType::Muon, -1, 10.0, 0.0, 11.75);    // η = 1
    Particle outside(ParticleType::Muon, -1, 10.0, 0.0, 100.18);  // η = 3

    MeasuredEvent measuredInside = detector.measure(oneParticleEvent(inside));
    MeasuredEvent measuredOutside = detector.measure(oneParticleEvent(outside));

    EXPECT_EQ(measuredInside.getParticles().size(), 1u);
    EXPECT_EQ(measuredOutside.getParticles().size(), 0u);
}

// rule 2: only muons with enough momentum reach the muon chambers
TEST(DetectorTest, OnlyFastMuonsReachMuonChambers) {
    Detector detector(1);
    Particle fastMuon(ParticleType::Muon, -1, 20.0, 0.0, 0.0);  // p = 20
    Particle slowMuon(ParticleType::Muon, -1, 2.0, 0.0, 0.0);   // p = 2, below 3
    Particle pion(ParticleType::Pion, -1, 20.0, 0.0, 0.0);      // fast, but a pion

    MeasuredEvent measuredFast = detector.measure(oneParticleEvent(fastMuon));
    MeasuredEvent measuredSlow = detector.measure(oneParticleEvent(slowMuon));
    MeasuredEvent measuredPion = detector.measure(oneParticleEvent(pion));

    EXPECT_TRUE(measuredFast.getParticles()[0].isMuonCandidate());
    EXPECT_FALSE(measuredSlow.getParticles()[0].isMuonCandidate());
    EXPECT_FALSE(measuredPion.getParticles()[0].isMuonCandidate());
}

// Measures the same particle many times and returns how much the measurements spread
double measuredSpread(const Particle& particle) {
    Detector detector(7);
    Event e = oneParticleEvent(particle);
    double trueP = particle.calculateP();

    const int n = 10000;
    double sum = 0.0;
    double sumSquares = 0.0;
    for (int i = 0; i < n; i++) {
        MeasuredEvent measured = detector.measure(e);
        double factor = measured.getParticles()[0].calculateP() / trueP;
        sum += factor;
        sumSquares += factor * factor;
    }
    double mean = sum / n;
    return std::sqrt(sumSquares / n - mean * mean);
}

// rule 3: about 1 % error in the barrel and 3 % in the endcap
TEST(DetectorTest, ResolutionBarrelAndEndcap) {
    Particle barrel(ParticleType::Muon, -1, 10.0, 0.0, 5.21);   // η = 0.5
    Particle endcap(ParticleType::Muon, -1, 10.0, 0.0, 36.27);  // η = 2

    EXPECT_NEAR(measuredSpread(barrel), 0.01, 0.001);
    EXPECT_NEAR(measuredSpread(endcap), 0.03, 0.002);
}

// same seed must give exactly the same measurement
TEST(DetectorTest, SameSeedSameMeasurement) {
    Detector a(5);
    Detector b(5);
    Event e = oneParticleEvent(Particle(ParticleType::Muon, -1, 10.0, 0.0, 5.21));  // η = 0.5

    MeasuredEvent measuredA = a.measure(e);
    MeasuredEvent measuredB = b.measure(e);

    EXPECT_DOUBLE_EQ(measuredA.getParticles()[0].getPx(), measuredB.getParticles()[0].getPx());
}
