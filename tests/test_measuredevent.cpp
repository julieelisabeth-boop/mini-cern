#include <gtest/gtest.h>
#include "MeasuredEvent.h"

// a new measured event starts empty
TEST(MeasuredEventTest, StartsEmpty) {
    MeasuredEvent e(1, EventType::Background);
    EXPECT_EQ(e.getNumber(), 1);
    EXPECT_EQ(e.getEventType(), EventType::Background);
    EXPECT_TRUE(e.getParticles().empty());
}

// measured particles are added in order
TEST(MeasuredEventTest, AddParticles) {
    MeasuredEvent e(7, EventType::ZDecay);
    e.addParticle(MeasuredParticle(-1, 1.0, 2.0, 3.0, Layer::MuonChambers));
    e.addParticle(MeasuredParticle(1, 0.5, 0.5, 0.5, Layer::Calorimeter));

    ASSERT_EQ(e.getParticles().size(), 2u);
    EXPECT_TRUE(e.getParticles()[0].isMuonCandidate());
    EXPECT_FALSE(e.getParticles()[1].isMuonCandidate());
}
