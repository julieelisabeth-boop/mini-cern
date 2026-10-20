#include <iostream>
#include "CsvWriter.h"
#include "Detector.h"
#include "Generator.h"
#include "MeasuredCsvWriter.h"

int main() {
    const int NUMBER_OF_EVENTS = 1000000;
    const unsigned int GENERATOR_SEED = 42;
    const unsigned int DETECTOR_SEED = 7;

    Generator generator(GENERATOR_SEED);
    Detector detector(DETECTOR_SEED);
    CsvWriter writer("data/events.csv");
    MeasuredCsvWriter measuredWriter("data/measured.csv");

    int zCount = 0;
    for (int i = 1; i <= NUMBER_OF_EVENTS; i++) {
        Event event = generator.generateEvent(i); //generate a "real" eventja jeg
        if (event.getEventType() == EventType::ZDecay) {
            zCount++;
        }
        writer.writeEvent(event);

        MeasuredEvent measured = detector.measure(event); //create af measured event by passing an event though the detector
        measuredWriter.writeEvent(measured); //write the data as out detector saw it
    }

    std::cout << "Wrote " << NUMBER_OF_EVENTS << " events (" << zCount
              << " Z decays) to data/events.csv and data/measured.csv\n";
    return 0;
}