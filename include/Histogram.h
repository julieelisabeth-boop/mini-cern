#pragma once

#include <vector>

// Counts how many values land in each bin between axisStart and axisEnd
class Histogram {
public:
    // e.g. Histogram(0, 150, 75) gives 75 bins that are 2 GeV wide
    Histogram(double axisStart, double axisEnd, int numberOfBins);

    // Adds one value to the bin it belongs in
    void fill(double value);

    // Getters
    int getNumberOfBins() const;
    int getBinCount(int binIndex) const;     // how many values landed in this bin
    double getBinLow(int binIndex) const;    // lower edge of the bin, e.g. 90 for the 90–92 bin
    double getBinHigh(int binIndex) const;   // upper edge of the bin, e.g. 92 for the 90–92 bin
    int getValuesOutside() const;            // values that fell outside the axis

    // Draws the histogram in the terminal, one bar per bin
    void print() const;

private:
    double axisStart_;
    double axisEnd_;
    double binWidth_;
    std::vector<int> countsPerBin_;
    int valuesOutside_;
};
