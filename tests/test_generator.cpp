#include <gtest/gtest.h>
#include <cmath>
#include "Generator.h"

// Mass of two particles together: m^2 = E^2 − p^2
double invariantMass(const Particle& a, const Particle& b) {
    double e  = a.calculateEnergy() + b.calculateEnergy();
    double px = a.getPx() + b.getPx();
    double py = a.getPy() + b.getPy();
    double pz = a.getPz() + b.getPz();
    return std::sqrt(e * e - (px * px + py * py + pz * pz));
}

// same seed must give exactly the same events
TEST(GeneratorTest, SameSeedSameEvents) {
    Generator a(42);
    Generator b(42);
    for (int i = 1; i <= 100; i++) {
        Event ea = a.generateEvent(i);
        Event eb = b.generateEvent(i);
        EXPECT_EQ(ea.getEventType(), eb.getEventType());
        EXPECT_DOUBLE_EQ(ea.getParticles()[0].getPx(), eb.getParticles()[0].getPx());
    }
}

// the two muons in a Z event must add up to the Z mass
TEST(GeneratorTest, ZEventGivesZMass) {
    Generator gen(1);
    int zEventsChecked = 0;
    for (int i = 1; i <= 1000; i++) {
        Event e = gen.generateEvent(i);
        if (e.getEventType() != EventType::ZDecay) continue;

        const Particle& mu1 = e.getParticles()[0];
        const Particle& mu2 = e.getParticles()[1];
        EXPECT_EQ(mu1.getCharge() + mu2.getCharge(), 0);
        EXPECT_NEAR(invariantMass(mu1, mu2), 91.2, 0.01);
        zEventsChecked++;
    }
    EXPECT_GT(zEventsChecked, 0);
}

// 2 muons + 0–5 pions = 2–7 particles
TEST(GeneratorTest, EventSize) {
    Generator gen(2);
    for (int i = 1; i <= 1000; i++) {
        size_t n = gen.generateEvent(i).getParticles().size();
        EXPECT_GE(n, 2u);
        EXPECT_LE(n, 7u);
    }
}

// background muons and all pions must be inside the detector (|η| ≤ 2.4)
TEST(GeneratorTest, InsideDetector) {
    Generator gen(3);
    for (int i = 1; i <= 1000; i++) {
        Event e = gen.generateEvent(i);
        for (const Particle& p : e.getParticles()) {
            bool isZMuon = e.getEventType() == EventType::ZDecay && p.getType() == ParticleType::Muon;
            if (isZMuon) continue;
            EXPECT_LE(std::abs(p.calculateEta()), 2.4);
        }
    }
}

// about 10 % of the events should be Z decays
TEST(GeneratorTest, AboutTenPercentZ) {
    Generator gen(4);
    int zCount = 0;
    const int total = 10000;
    for (int i = 1; i <= total; i++) {
        if (gen.generateEvent(i).getEventType() == EventType::ZDecay) zCount++;
    }
    double fraction = static_cast<double>(zCount) / total;
    EXPECT_GT(fraction, 0.08);
    EXPECT_LT(fraction, 0.12);
}