#pragma once

#include "MeasuredEvent.h"

// The 7 numbers HDC looks at for one event. Only measured values, never the truth
struct EventFeatures {
    int muonCount;          // particles that reached the muon chambers
    int otherCount;         // particles that stopped earlier (pions and slow muons)
    double leadingPt;       // pT of the fastest muon, 0 if there is none
    double secondPt;        // pT of the second fastest muon, 0 if there is none
    double leadingAbsEta;   // |η| of the fastest muon, 0 if there is none
    double secondAbsEta;    // |η| of the second fastest muon, 0 if there is none
    double deltaPhi;        // angle around the beam between the two fastest muons, from 0 to π
};

// Picks the 7 numbers out of a measured event
EventFeatures extractFeatures(const MeasuredEvent& event);