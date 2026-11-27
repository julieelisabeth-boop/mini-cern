#pragma once

#include <bitset>
#include <random>
#include <vector>

#include "EventFeatures.h"

const int HDC_DIMENSION = 10000;               // number of bits in one fingerprint
using HyperVector = std::bitset<HDC_DIMENSION>;

// Turns the 7 numbers of an event into one long row of bits: the event's fingerprint.
// Standard record-based HDC encoding: shared shelves of box rows + one name tag per number
class HdcEncoder {
public:
    // Makes the codebook once: 4 shelves of box rows and 7 name tags.
    // Same seed = same codebook = same fingerprint for the same event
    HdcEncoder(unsigned int seed);

    // For each of the 7 numbers: find its box on its shelf and XOR it with its name tag.
    // Then the 7 rows vote into one fingerprint
    HyperVector encode(const EventFeatures& features) const;

private:
    // One shelf: the box rows for one kind of number (count, pT, η or angle)
    struct Shelf {
        double start;                      // where the first box starts, e.g. 0 GeV
        double end;                        // where the last box ends, e.g. 100 GeV
        std::vector<HyperVector> boxRows;  // one row per box, neighbouring boxes look alike
    };

    // Makes a shelf: the first box is random, every next box flips a few bits of the one before
    Shelf makeShelf(double start, double end, int numberOfBoxes);

    // Which box a value lands in. Values outside go into the first or the last box
    int findBox(const Shelf& shelf, double value) const;

    // A row where every bit is randomly 0 or 1
    HyperVector randomRow();

    std::mt19937 rng_;
    std::vector<Shelf> shelves_;          // 4 shelves: count, pT, η and angle
    std::vector<int> shelfForNumber_;     // which shelf each of the 7 numbers uses
    std::vector<HyperVector> nameTags_;   // one name tag for each of the 7 numbers
};