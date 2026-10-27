#include <gtest/gtest.h>
#include "MeasuredCsvReader.h"
#include "MeasuredCsvWriter.h"

// what we write with the writer must come back the same with the reader
TEST(MeasuredCsvReaderTest, ReadsBackWhatWasWritten) {
    {
        MeasuredCsvWriter writer("test_reader_roundtrip.csv");

        MeasuredEvent first(21, EventType::ZDecay);
        first.addParticle(MeasuredParticle(-1, -10.5, 14.75, 41.25, Layer::MuonChambers));
        first.addParticle(MeasuredParticle(1, 10.5, -14.75, -41.25, Layer::MuonChambers));
        writer.writeEvent(first);

        MeasuredEvent second(22, EventType::Background);
        second.addParticle(MeasuredParticle(1, 0.25, -0.5, 0.75, Layer::Calorimeter));
        writer.writeEvent(second);
    }

    MeasuredCsvReader reader("test_reader_roundtrip.csv");

    ASSERT_TRUE(reader.hasNextEvent());
    MeasuredEvent first = reader.readNextEvent();
    EXPECT_EQ(first.getNumber(), 21);
    EXPECT_EQ(first.getEventType(), EventType::ZDecay);
    ASSERT_EQ(first.getParticles().size(), 2u);
    EXPECT_EQ(first.getParticles()[0].getCharge(), -1);
    EXPECT_DOUBLE_EQ(first.getParticles()[0].getPx(), -10.5);
    EXPECT_DOUBLE_EQ(first.getParticles()[0].getPz(), 41.25);
    EXPECT_TRUE(first.getParticles()[1].isMuonCandidate());

    ASSERT_TRUE(reader.hasNextEvent());
    MeasuredEvent second = reader.readNextEvent();
    EXPECT_EQ(second.getNumber(), 22);
    EXPECT_EQ(second.getEventType(), EventType::Background);
    ASSERT_EQ(second.getParticles().size(), 1u);
    EXPECT_EQ(second.getParticles()[0].getDeepestLayer(), Layer::Calorimeter);

    EXPECT_FALSE(reader.hasNextEvent());
}

// a file with only the header has no events
TEST(MeasuredCsvReaderTest, EmptyFileHasNoEvents) {
    {
        MeasuredCsvWriter writer("test_reader_empty.csv");
    }
    MeasuredCsvReader reader("test_reader_empty.csv");
    EXPECT_FALSE(reader.hasNextEvent());
}

// a missing file must give a clear error
TEST(MeasuredCsvReaderTest, ThrowsIfFileMissing) {
    EXPECT_THROW(MeasuredCsvReader reader("no_such_file.csv"), std::runtime_error);
}
