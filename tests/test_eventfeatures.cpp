#include <gtest/gtest.h>
#include <cmath>
#include "EventFeatures.h"

// an event with only pions has no muon numbers, but the pions are counted
TEST(EventFeaturesTest, NoMuons) {
    MeasuredEvent e(1, EventType::Background);
    e.addParticle(MeasuredParticle(1, 0.5, 0.0, 0.0, Layer::Calorimeter));
    e.addParticle(MeasuredParticle(-1, 0.0, 0.5, 0.0, Layer::Calorimeter));

    EventFeatures f = extractFeatures(e);
    EXPECT_EQ(f.muonCount, 0);
    EXPECT_EQ(f.otherCount, 2);
    EXPECT_DOUBLE_EQ(f.leadingPt, 0.0);
    EXPECT_DOUBLE_EQ(f.secondPt, 0.0);
    EXPECT_DOUBLE_EQ(f.deltaPhi, 0.0);
}

// muon candidates and other particles are counted separately
TEST(EventFeaturesTest, CountsMuonsAndOthers) {
    MeasuredEvent e(1, EventType::Background);
    e.addParticle(MeasuredParticle(-1, 20.0, 0.0, 0.0, Layer::MuonChambers));
    e.addParticle(MeasuredParticle(1, -20.0, 0.0, 0.0, Layer::MuonChambers));
    e.addParticle(MeasuredParticle(1, 0.5, 0.5, 0.0, Layer::Calorimeter));

    EventFeatures f = extractFeatures(e);
    EXPECT_EQ(f.muonCount, 2);
    EXPECT_EQ(f.otherCount, 1);
}

// the slow muon is added first, but the fast one must still be the leading muon
TEST(EventFeaturesTest, FastestMuonComesFirst) {
    MeasuredEvent e(1, EventType::Background);
    e.addParticle(MeasuredParticle(-1, 0.0, 20.0, 0.0, Layer::MuonChambers));   // pT 20, η 0
    e.addParticle(MeasuredParticle(1, 40.0, 0.0, 30.0, Layer::MuonChambers));   // pT 40, η = asinh(30/40) = ln 2

    EventFeatures f = extractFeatures(e);
    EXPECT_NEAR(f.leadingPt, 40.0, 1e-9);
    EXPECT_NEAR(f.secondPt, 20.0, 1e-9);
    EXPECT_NEAR(f.leadingAbsEta, std::log(2.0), 1e-9);   // η of the FAST muon
    EXPECT_NEAR(f.secondAbsEta, 0.0, 1e-9);
}

// with only one muon, the second muon's numbers and Δφ stay 0
TEST(EventFeaturesTest, OneMuon) {
    MeasuredEvent e(1, EventType::Background);
    e.addParticle(MeasuredParticle(-1, 20.0, 0.0, 0.0, Layer::MuonChambers));

    EventFeatures f = extractFeatures(e);
    EXPECT_EQ(f.muonCount, 1);
    EXPECT_NEAR(f.leadingPt, 20.0, 1e-9);
    EXPECT_DOUBLE_EQ(f.secondPt, 0.0);
    EXPECT_DOUBLE_EQ(f.deltaPhi, 0.0);
}

// two muons flying in opposite directions are π (180 degrees) apart
TEST(EventFeaturesTest, BackToBackGivesPi) {
    MeasuredEvent e(1, EventType::ZDecay);
    e.addParticle(MeasuredParticle(-1, 40.0, 0.0, 0.0, Layer::MuonChambers));
    e.addParticle(MeasuredParticle(1, -40.0, 0.0, 0.0, Layer::MuonChambers));

    EventFeatures f = extractFeatures(e);
    EXPECT_NEAR(f.deltaPhi, M_PI, 1e-9);
}

// 170 and -170 degrees are only 20 degrees apart the short way around
TEST(EventFeaturesTest, DeltaPhiShortWayAround) {
    double a = 170.0 * M_PI / 180.0;
    double b = -170.0 * M_PI / 180.0;
    MeasuredEvent e(1, EventType::Background);
    e.addParticle(MeasuredParticle(-1, 30.0 * std::cos(a), 30.0 * std::sin(a), 0.0, Layer::MuonChambers));
    e.addParticle(MeasuredParticle(1, 20.0 * std::cos(b), 20.0 * std::sin(b), 0.0, Layer::MuonChambers));

    EventFeatures f = extractFeatures(e);
    EXPECT_NEAR(f.deltaPhi, 20.0 * M_PI / 180.0, 1e-9);
}
