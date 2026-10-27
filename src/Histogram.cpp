#include "Histogram.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

const int MAX_BAR_LENGTH = 50;  // characters used for the tallest bar

Histogram::Histogram(double axisStart, double axisEnd, int numberOfBins)
    : axisStart_(axisStart), axisEnd_(axisEnd),
      binWidth_((axisEnd - axisStart) / numberOfBins),
      countsPerBin_(numberOfBins, 0), valuesOutside_(0) {}

void Histogram::fill(double value) {
    if (value < axisStart_ || value >= axisEnd_) {
        valuesOutside_++;
        return;
    }
    int binIndex = static_cast<int>((value - axisStart_) / binWidth_);
    if (binIndex >= getNumberOfBins()) {
        binIndex = getNumberOfBins() - 1;  // safety for rounding errors right at the top edge
    }
    countsPerBin_[binIndex]++;
}

int Histogram::getNumberOfBins() const { return static_cast<int>(countsPerBin_.size()); }
int Histogram::getBinCount(int binIndex) const { return countsPerBin_[binIndex]; }
double Histogram::getBinLow(int binIndex) const { return axisStart_ + binIndex * binWidth_; }
double Histogram::getBinHigh(int binIndex) const { return axisStart_ + (binIndex + 1) * binWidth_; }
int Histogram::getValuesOutside() const { return valuesOutside_; }

// The tallest bin is drawn 50 characters long and the rest are scaled relative to it, since the real counts are too big to fit on the screen
void Histogram::print() const {
    int tallestBinCount = *std::max_element(countsPerBin_.begin(), countsPerBin_.end());

    for (int binIndex = 0; binIndex < getNumberOfBins(); binIndex++) {
        int barLength = 0;
        if (tallestBinCount > 0) {
            barLength = countsPerBin_[binIndex] * MAX_BAR_LENGTH / tallestBinCount;
        }
        std::cout << std::setw(6) << getBinLow(binIndex) << " -" << std::setw(6) << getBinHigh(binIndex)
                  << " | " << std::string(barLength, '#') << ' ' << countsPerBin_[binIndex] << '\n';
    }
    std::cout << "values outside the axis: " << valuesOutside_ << '\n';
}
