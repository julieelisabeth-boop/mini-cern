#include "EventFeatures.h"

#include <algorithm>
#include <cmath>
#include <vector>

EventFeatures extractFeatures(const MeasuredEvent& event) {
    EventFeatures features{};   // all 7 numbers start at 0

    // split the particles into muon candidates and everything else
    std::vector<MeasuredParticle> muons;
    for (const MeasuredParticle& p : event.getParticles()) {
        if (p.isMuonCandidate()) {
            muons.push_back(p);
        } else {
            features.otherCount++;
        }
    }
    features.muonCount = static_cast<int>(muons.size());

    // sort the muons so the fastest one comes first
    std::sort(muons.begin(), muons.end(), [](const MeasuredParticle& a, const MeasuredParticle& b) {
        return a.calculatePt() > b.calculatePt();
    });

    if (muons.size() >= 1) { //
        features.leadingPt = muons[0].calculatePt();
        features.leadingAbsEta = std::abs(muons[0].calculateEta());
    }

    if (muons.size() >= 2) {
        features.secondPt = muons[1].calculatePt();
        features.secondAbsEta = std::abs(muons[1].calculateEta());

        double deltaPhi = std::abs(muons[0].calculatePhi() - muons[1].calculatePhi());
        if (deltaPhi > M_PI) {
            deltaPhi = 2 * M_PI - deltaPhi;   // take the short way around the beam
        }
        features.deltaPhi = deltaPhi;
    }

    return features;
}