#include <gtest/gtest.h>
#include "Histogram.h"

// a new histogram has the right number of bins, all empty
TEST(HistogramTest, StartsEmpty) {
    Histogram h(0.0, 150.0, 75);
    EXPECT_EQ(h.getNumberOfBins(), 75);
    for (int binIndex = 0; binIndex < h.getNumberOfBins(); binIndex++) {
        EXPECT_EQ(h.getBinCount(binIndex), 0);
    }
    EXPECT_EQ(h.getValuesOutside(), 0);
}

// 0–150 in 75 bins gives bins that are 2 wide, so bin 45 is 90–92
TEST(HistogramTest, BinEdges) {
    Histogram h(0.0, 150.0, 75);
    EXPECT_DOUBLE_EQ(h.getBinLow(0), 0.0);
    EXPECT_DOUBLE_EQ(h.getBinHigh(0), 2.0);
    EXPECT_DOUBLE_EQ(h.getBinLow(45), 90.0);
    EXPECT_DOUBLE_EQ(h.getBinHigh(45), 92.0);
}

// a value goes into the bin whose edges it lies between
TEST(HistogramTest, FillGoesToRightBin) {
    Histogram h(0.0, 150.0, 75);
    h.fill(91.3);   // 90–92
    h.fill(90.0);   // exactly on the lower edge, so it still belongs to 90–92
    h.fill(92.0);   // exactly on the upper edge, so it belongs to the next bin, 92–94

    EXPECT_EQ(h.getBinCount(45), 2);
    EXPECT_EQ(h.getBinCount(46), 1);
}

// values below the start or at/above the end are counted as outside
TEST(HistogramTest, ValuesOutsideAxis) {
    Histogram h(0.0, 150.0, 75);
    h.fill(-1.0);
    h.fill(150.0);
    h.fill(200.0);
    h.fill(149.9);  // just inside, goes into the last bin

    EXPECT_EQ(h.getValuesOutside(), 3);
    EXPECT_EQ(h.getBinCount(74), 1);
}