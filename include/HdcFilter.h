#pragma once

#include <random>
#include <vector>

#include "HdcEncoder.h"

// Learns what a normal event looks like, and gives every new event a score:
// how many bits it differs from normal. Low score = normal, high score = unusual
class HdcFilter {
public:
    // The seed is only used to flip a coin when there is a tie in the vote
    HdcFilter(unsigned int seed);

    // Job 1, learn: add the fingerprint of one normal event
    void addNormal(const HyperVector& fingerprint);

    // Job 1, learn: when all normal events are added, vote them into the normal card
    void finishTraining();

    // Job 2, judge: XOR with the normal card and count the differences
    int score(const HyperVector& fingerprint) const;

    // The normal card itself, e.g. for the tests
    const HyperVector& getNormalCard() const;

private:
    std::vector<int> onesPerBit_;   // for each bit: how many normal fingerprints had a 1 there
    int normalCount_;               // how many normal fingerprints have been added
    HyperVector normalCard_;        // the normal card, made by finishTraining
    std::mt19937 rng_;              // flips the coin on a tie
};
