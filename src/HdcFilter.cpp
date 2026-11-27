#include "HdcFilter.h"

HdcFilter::HdcFilter(unsigned int seed)
    : onesPerBit_(HDC_DIMENSION, 0), normalCount_(0), rng_(seed) {}

void HdcFilter::addNormal(const HyperVector& fingerprint) {
    // Count, for every bit position, how many normal fingerprints have a 1 there
    for (int bit = 0; bit < HDC_DIMENSION; bit++) {
        if (fingerprint[bit]) {
            onesPerBit_[bit]++;
        }
    }
    normalCount_++;
}

void HdcFilter::finishTraining() {
    std::bernoulli_distribution coin(0.5);

    // Majority vote per bit position: the normal card gets the value most normal fingerprints had there
    for (int bit = 0; bit < HDC_DIMENSION; bit++) {
        int ones = onesPerBit_[bit];
        int zeros = normalCount_ - ones;

        if (ones > zeros) {
            normalCard_[bit] = 1;
        } else if (zeros > ones) {
            normalCard_[bit] = 0;
        } else {
            normalCard_[bit] = coin(rng_);   // tie: pick 0 or 1 at random so the card is not biased
        }
    }
}

int HdcFilter::score(const HyperVector& fingerprint) const {
    // Hamming distance: XOR sets a 1 wherever the bits differ, count() adds them up
    return static_cast<int>((fingerprint ^ normalCard_).count());
}

const HyperVector& HdcFilter::getNormalCard() const {
    return normalCard_;
}
