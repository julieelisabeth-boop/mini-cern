#include <gtest/gtest.h>
#include "HdcEncoder.h"

// How many bits are different between two fingerprints (XOR, then count the 1s)
int bitsDifferent(const HyperVector& a, const HyperVector& b) {
    return static_cast<int>((a ^ b).count());
}

// A Z-like event: two fast muons flying almost opposite
EventFeatures zLikeEvent() {
    EventFeatures f{};
    f.muonCount = 2;
    f.otherCount = 3;
    f.leadingPt = 44.0;
    f.secondPt = 41.0;
    f.leadingAbsEta = 1.5;
    f.secondAbsEta = 0.5;
    f.deltaPhi = 3.09;   // about 177 degrees
    return f;
}

// the same event must always give the same fingerprint
TEST(HdcEncoderTest, SameEventSameFingerprint) {
    HdcEncoder encoder(42);
    EventFeatures f = zLikeEvent();
    EXPECT_EQ(encoder.encode(f), encoder.encode(f));
}

// the same seed gives the same codebook, a different seed gives a different one
TEST(HdcEncoderTest, SeedDecidesTheCodebook) {
    HdcEncoder a(42);
    HdcEncoder b(42);
    HdcEncoder c(7);
    EventFeatures f = zLikeEvent();

    EXPECT_EQ(a.encode(f), b.encode(f));
    EXPECT_GT(bitsDifferent(a.encode(f), c.encode(f)), HDC_DIMENSION / 4);
}

// pT 44 and pT 46 are neighbouring boxes, so they must look more alike than pT 44 and pT 95
TEST(HdcEncoderTest, NeighbouringBoxesLookAlike) {
    HdcEncoder encoder(42);
    EventFeatures base = zLikeEvent();
    EventFeatures close = base;
    EventFeatures far = base;
    close.leadingPt = 46.0;   // box 45-50, next to 40-45
    far.leadingPt = 95.0;     // box 95-100, far away

    int toClose = bitsDifferent(encoder.encode(base), encoder.encode(close));
    int toFar = bitsDifferent(encoder.encode(base), encoder.encode(far));
    EXPECT_GT(toClose, 0);
    EXPECT_LT(toClose, toFar);
}

// a Z-like event must be further from a background event than from a slightly different Z event
TEST(HdcEncoderTest, ZEventDiffersFromBackground) {
    HdcEncoder encoder(42);
    EventFeatures z = zLikeEvent();

    EventFeatures otherZ = z;
    otherZ.leadingPt = 43.0;
    otherZ.secondPt = 39.0;

    EventFeatures background{};
    background.muonCount = 2;
    background.otherCount = 3;
    background.leadingPt = 8.0;
    background.secondPt = 4.0;
    background.leadingAbsEta = 0.3;
    background.secondAbsEta = 2.0;
    background.deltaPhi = 1.1;   // about 63 degrees

    int toOtherZ = bitsDifferent(encoder.encode(z), encoder.encode(otherZ));
    int toBackground = bitsDifferent(encoder.encode(z), encoder.encode(background));
    EXPECT_LT(toOtherZ, toBackground);
}

// swapping |η| between muon 1 and muon 2 is a different event, so the name tags must give a different fingerprint
TEST(HdcEncoderTest, NameTagsKeepTrackOfWhichNumber) {
    HdcEncoder encoder(42);
    EventFeatures a = zLikeEvent();   // muon 1: 1.5, muon 2: 0.5
    EventFeatures b = a;
    b.leadingAbsEta = 0.5;            // muon 1: 0.5
    b.secondAbsEta = 1.5;             // muon 2: 1.5

    EXPECT_GT(bitsDifferent(encoder.encode(a), encoder.encode(b)), 100);
}
