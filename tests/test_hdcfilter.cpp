#include <gtest/gtest.h>
#include "Detector.h"
#include "EventFeatures.h"
#include "Generator.h"
#include "HdcEncoder.h"
#include "HdcFilter.h"

// A fingerprint with a 1 at the given positions and 0 everywhere else
HyperVector fingerprintWithOnes(std::initializer_list<int> positions) {
    HyperVector fingerprint;
    for (int position : positions) {
        fingerprint[position] = 1;
    }
    return fingerprint;
}

// with 3 normal fingerprints, a position needs at least 2 of them to have a 1
TEST(HdcFilterTest, MajorityWinsAtEveryPosition) {
    HdcFilter filter(1);
    filter.addNormal(fingerprintWithOnes({0, 1, 2}));
    filter.addNormal(fingerprintWithOnes({0, 1}));
    filter.addNormal(fingerprintWithOnes({0}));
    filter.finishTraining();

    const HyperVector& normal = filter.getNormalCard();
    EXPECT_EQ(normal[0], 1);   // 3 of 3
    EXPECT_EQ(normal[1], 1);   // 2 of 3
    EXPECT_EQ(normal[2], 0);   // 1 of 3
    EXPECT_EQ(normal[3], 0);   // 0 of 3
}

// with 2 normal fingerprints most positions are ties, and the same seed must break them the same way
TEST(HdcFilterTest, SameSeedSameNormalCard) {
    HdcFilter a(5);
    HdcFilter b(5);
    for (HdcFilter* filter : {&a, &b}) {
        filter->addNormal(fingerprintWithOnes({0, 1, 2, 3}));
        filter->addNormal(fingerprintWithOnes({4, 5, 6, 7}));
        filter->finishTraining();
    }
    EXPECT_EQ(a.getNormalCard(), b.getNormalCard());
}

// the score is the number of positions where the fingerprint and the normal card differ
TEST(HdcFilterTest, ScoreCountsDifferentBits) {
    HdcFilter filter(1);
    filter.addNormal(fingerprintWithOnes({10, 20, 30}));
    filter.finishTraining();   // only one card, so the normal card is exactly that card

    EXPECT_EQ(filter.score(fingerprintWithOnes({10, 20, 30})), 0);           // identical
    EXPECT_EQ(filter.score(fingerprintWithOnes({10, 20, 30, 40, 50})), 2);   // two extra 1s
    EXPECT_EQ(filter.score(fingerprintWithOnes({10})), 2);                   // two missing 1s
    EXPECT_EQ(filter.score(fingerprintWithOnes({11, 21, 31})), 6);           // all moved
}

// the whole chain: trained only on background, Z events must on average score higher than new background events
TEST(HdcFilterTest, ZEventsScoreHigherThanBackground) {
    Generator generator(42);
    Detector detector(7);
    HdcEncoder encoder(3);
    HdcFilter filter(9);

    // learn: 3000 background events
    int trained = 0;
    int number = 1;
    while (trained < 3000) {
        MeasuredEvent event = detector.measure(generator.generateEvent(number++));
        if (event.getEventType() == EventType::Background) {
            filter.addNormal(encoder.encode(extractFeatures(event)));
            trained++;
        }
    }
    filter.finishTraining();

    // judge: new events the filter has never seen
    long backgroundSum = 0, zSum = 0;
    int backgroundCount = 0, zCount = 0;
    for (int i = 0; i < 3000; i++) {
        MeasuredEvent event = detector.measure(generator.generateEvent(number++));
        int score = filter.score(encoder.encode(extractFeatures(event)));
        if (event.getEventType() == EventType::ZDecay) {
            zSum += score;
            zCount++;
        } else {
            backgroundSum += score;
            backgroundCount++;
        }
    }

    ASSERT_GT(zCount, 0);
    double averageBackground = static_cast<double>(backgroundSum) / backgroundCount;
    double averageZ = static_cast<double>(zSum) / zCount;
    std::cout << "average score: background " << averageBackground << ", Z " << averageZ << "\n";
    EXPECT_GT(averageZ, averageBackground);
}
