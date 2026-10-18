#include <iostream>

#include "CsvWriter.h"
#include "Generator.h"

int main() {
    const int NUMBER_OF_EVENTS = 1000000;
    const unsigned int SEED = 42;

    Generator generator(SEED);
    CsvWriter writer("data/events.csv");

    int zCount = 0;
    for (int i = 1; i <= NUMBER_OF_EVENTS; i++) {
        Event event = generator.generateEvent(i);
        if (event.getEventType() == EventType::ZDecay) {
            zCount++;
        }
        writer.writeEvent(event);
    }

    std::cout << "Wrote " << NUMBER_OF_EVENTS << " events (" << zCount
              << " Z decays) to data/events.csv\n";
    return 0;
}