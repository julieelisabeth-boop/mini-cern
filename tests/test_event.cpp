#include <gtest/gtest.h>
#include "Event.h"

// a new event starts empty
TEST(EventTest, StartsEmpty) {
    Event e(1, EventType::Background);
    EXPECT_EQ(e.getNumber(), 1);
    EXPECT_EQ(e.getEventType(), EventType::Background);
    EXPECT_TRUE(e.getParticles().empty());
}

// particles are added in order
TEST(EventTest, AddParticles) {
    Event e(7, EventType::ZDecay);
    e.addParticle(Particle(ParticleType::Muon, -1, 1.0, 2.0, 3.0));
    e.addParticle(Particle(ParticleType::Pion, 1, 0.5, 0.5, 0.5));

    ASSERT_EQ(e.getParticles().size(), 2u);
    EXPECT_EQ(e.getParticles()[0].getType(), ParticleType::Muon);
    EXPECT_EQ(e.getParticles()[1].getType(), ParticleType::Pion);
}
