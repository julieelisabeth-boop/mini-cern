#include <iomanip>
#include <iostream>
#include <vector>

#include "EventFeatures.h"
#include "HdcEncoder.h"
#include "HdcFilter.h"
#include "Histogram.h"
#include "MeasuredCsvReader.h"

int main() {
    const int TRAINING_EVENTS = 20000;   // normal events the filter learns from
    const int TEST_EVENTS = 20000;       // new events the filter has never seen

    MeasuredCsvReader reader("data/measured.csv");
    HdcEncoder encoder(3);
    HdcFilter filter(9);

    // Learn: the first background events in the file.
    // The truth (EventType) is only used to pick out normal events for training
    int trained = 0;
    while (trained < TRAINING_EVENTS && reader.hasNextEvent()) {
        MeasuredEvent event = reader.readNextEvent();
        if (event.getEventType() == EventType::Background) {
            filter.addNormal(encoder.encode(extractFeatures(event)));
            trained++;
        }
    }
    filter.finishTraining();

    // Judge: the next events in the file. The filter never sees the truth,
    // we only use it afterwards to sort the scores into background and Z
    Histogram backgroundHistogram(0.0, 4000.0, 40);
    Histogram zHistogram(0.0, 4000.0, 40);
    std::vector<int> backgroundScores;
    std::vector<int> zScores;

    int tested = 0;
    while (tested < TEST_EVENTS && reader.hasNextEvent()) {
        MeasuredEvent event = reader.readNextEvent();
        int score = filter.score(encoder.encode(extractFeatures(event)));

        if (event.getEventType() == EventType::ZDecay) {
            zHistogram.fill(score);
            zScores.push_back(score);
        } else {
            backgroundHistogram.fill(score);
            backgroundScores.push_back(score);
        }
        tested++;
    }

    std::cout << "=== Background scores (" << backgroundScores.size() << " events) ===\n";
    backgroundHistogram.print();
    std::cout << "\n=== Z scores (" << zScores.size() << " events) ===\n";
    zHistogram.print();

    // What would different limits do? Score above the limit = send on to the autoencoder
    std::cout << "\n limit | background thrown away | Z events kept\n";
    for (int limit = 1000; limit <= 2600; limit += 100) {
        int backgroundBelow = 0;
        for (int score : backgroundScores) {
            if (score <= limit) backgroundBelow++;
        }
        int zAbove = 0;
        for (int score : zScores) {
            if (score > limit) zAbove++;
        }
        std::cout << std::setw(6) << limit << " | "
                  << std::setw(20) << std::fixed << std::setprecision(1)
                  << 100.0 * backgroundBelow / backgroundScores.size() << " % | "
                  << std::setw(11) << 100.0 * zAbove / zScores.size() << " %\n";
    }
    return 0;
}
