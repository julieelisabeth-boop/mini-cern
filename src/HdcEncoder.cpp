#include "HdcEncoder.h"

#include <algorithm>
#include <cmath>
#include <numeric>

const int NUMBER_COUNT = 7;   // the 7 numbers from EventFeatures

// the 4 shelves, one for each kind of number
const int COUNT_SHELF = 0;
const int PT_SHELF = 1;
const int ETA_SHELF = 2;
const int ANGLE_SHELF = 3;

HdcEncoder::HdcEncoder(unsigned int seed) : rng_(seed) {
    // the shelves                          start   end     boxes
    shelves_.push_back(makeShelf(0.0,     8.0,    8));    // count: muons or other particles
    shelves_.push_back(makeShelf(0.0,     100.0,  20));   // pT (GeV)
    shelves_.push_back(makeShelf(0.0,     2.4,    12));   // |η|
    shelves_.push_back(makeShelf(0.0,     M_PI,   18));   // angle (0 to 180 degrees)

    // which shelf each of the 7 numbers uses, in the same order as in EventFeatures
    shelfForNumber_ = {
        COUNT_SHELF,   // muonCount
        COUNT_SHELF,   // otherCount
        PT_SHELF,      // leadingPt
        PT_SHELF,      // secondPt
        ETA_SHELF,     // leadingAbsEta
        ETA_SHELF,     // secondAbsEta
        ANGLE_SHELF    // deltaPhi
    };

    // one name tag for each of the 7 numbers, so two numbers on the same shelf get different rows
    for (int i = 0; i < NUMBER_COUNT; i++) {
        nameTags_.push_back(randomRow());
    }
}

HyperVector HdcEncoder::encode(const EventFeatures& features) const {
    double values[NUMBER_COUNT] = {
        static_cast<double>(features.muonCount),
        static_cast<double>(features.otherCount),
        features.leadingPt,
        features.secondPt,
        features.leadingAbsEta,
        features.secondAbsEta,
        features.deltaPhi
    };

    // how many of the 7 rows have a 1 in each bit position
    std::vector<int> onesPerBit(HDC_DIMENSION, 0);

    for (int i = 0; i < NUMBER_COUNT; i++) {
        const Shelf& shelf = shelves_[shelfForNumber_[i]];

        int box = findBox(shelf, values[i]);                     // step 1: find the box on the shelf
        HyperVector row = shelf.boxRows[box] ^ nameTags_[i];     // step 2: put the name tag on

        for (int bit = 0; bit < HDC_DIMENSION; bit++) {          // step 3: count the votes
            if (row[bit]) {
                onesPerBit[bit]++;
            }
        }
    }

    // majority: if 4 or more of the 7 rows have a 1, the fingerprint gets a 1
    HyperVector fingerprint;
    for (int bit = 0; bit < HDC_DIMENSION; bit++) {
        fingerprint[bit] = onesPerBit[bit] >= 4;
    }
    return fingerprint;
}

HdcEncoder::Shelf HdcEncoder::makeShelf(double start, double end, int numberOfBoxes) {
    Shelf shelf;
    shelf.start = start;
    shelf.end = end;

    // the first box gets a random row
    shelf.boxRows.push_back(randomRow());

    // all bit positions in a random order, so every new box flips bits that have not been flipped yet
    std::vector<int> positions(HDC_DIMENSION);
    std::iota(positions.begin(), positions.end(), 0);
    std::shuffle(positions.begin(), positions.end(), rng_);

    // from the first to the last box, half the bits get flipped, so those two end up completely different
    int flipsPerBox = (HDC_DIMENSION / 2) / (numberOfBoxes - 1);
    int nextPosition = 0;

    for (int box = 1; box < numberOfBoxes; box++) {
        HyperVector row = shelf.boxRows.back();   // copy the box before
        for (int flip = 0; flip < flipsPerBox; flip++) {
            row.flip(positions[nextPosition]);
            nextPosition++;
        }
        shelf.boxRows.push_back(row);
    }
    return shelf;
}

int HdcEncoder::findBox(const Shelf& shelf, double value) const {
    int numberOfBoxes = static_cast<int>(shelf.boxRows.size());
    double boxWidth = (shelf.end - shelf.start) / numberOfBoxes;

    int box = static_cast<int>((value - shelf.start) / boxWidth);
    if (box < 0) {
        box = 0;                      // below the first box
    }
    if (box >= numberOfBoxes) {
        box = numberOfBoxes - 1;      // above the last box, e.g. pT over 100
    }
    return box;
}

HyperVector HdcEncoder::randomRow() {
    std::bernoulli_distribution coin(0.5);   // 50 % chance of 1
    HyperVector row;
    for (int bit = 0; bit < HDC_DIMENSION; bit++) {
        row[bit] = coin(rng_);
    }
    return row;
}