#include <iostream>
#include <vector>

#include "Histogram.h"
#include "MeasuredCsvReader.h"

int main() {
    MeasuredCsvReader reader("data/measured.csv");
    Histogram masses(0.0, 150.0, 75);

    int eventCount = 0;
    int pairCount = 0;

    while (reader.hasNextEvent()) {
        MeasuredEvent event = reader.readNextEvent();
        eventCount++;

        // 1. keep only the particles that reached the muon chambers
        std::vector<MeasuredParticle> muons;
        for (const MeasuredParticle& p : event.getParticles()) {
            if (p.isMuonCandidate()) {
                muons.push_back(p);
            }
        }

        // 2. try every pair of muons once
        for (size_t i = 0; i < muons.size(); i++) {
            for (size_t j = i + 1; j < muons.size(); j++) {

                // 3. a Z gives one minus and one plus, so skip pairs with the same charge
                if (muons[i].getCharge() == muons[j].getCharge()) {
                    continue;
                }

                // 4. put the mass of the pair into the histogram
                masses.fill(calculateInvariantMass(muons[i], muons[j]));
                pairCount++;
            }
        }
    }

    masses.print();
    std::cout << "Read " << eventCount << " events and filled " << pairCount << " muon pairs\n";
    return 0;
}