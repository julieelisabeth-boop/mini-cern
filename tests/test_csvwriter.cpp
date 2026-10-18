#include <gtest/gtest.h>
#include <fstream>
#include <string>
#include <vector>
#include "CsvWriter.h"

// Reads a whole file into a vector of lines
std::vector<std::string> readLines(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

// the header must be the first line
TEST(CsvWriterTest, HeaderIsFirstLine) {
    {
        CsvWriter writer("test_header.csv");
    }
    std::vector<std::string> lines = readLines("test_header.csv");
    ASSERT_EQ(lines.size(), 1u);
    EXPECT_EQ(lines[0], "event,eventType,particleType,charge,px,py,pz");
}

// one row per particle, plus the header
TEST(CsvWriterTest, OneRowPerParticle) {
    {
        CsvWriter writer("test_rows.csv");
        Event e(1, EventType::Background);
        e.addParticle(Particle(ParticleType::Muon, -1, 1.0, 2.0, 3.0));
        e.addParticle(Particle(ParticleType::Muon, 1, 4.0, 5.0, 6.0));
        e.addParticle(Particle(ParticleType::Pion, 1, 0.5, 0.5, 0.5));
        writer.writeEvent(e);
    }
    std::vector<std::string> lines = readLines("test_rows.csv");
    EXPECT_EQ(lines.size(), 4u);
}

// a row contains the right values in the right order
TEST(CsvWriterTest, RowContent) {
    {
        CsvWriter writer("test_content.csv");
        Event e(5, EventType::ZDecay);
        e.addParticle(Particle(ParticleType::Muon, -1, 1.0, 2.0, 3.0));
        writer.writeEvent(e);
    }
    std::vector<std::string> lines = readLines("test_content.csv");
    ASSERT_EQ(lines.size(), 2u);
    EXPECT_EQ(lines[1], "5,ZDecay,Muon,-1,1,2,3");
}

// a missing folder must give a clear error, not an empty file
TEST(CsvWriterTest, ThrowsIfFolderMissing) {
    EXPECT_THROW(CsvWriter writer("no_such_folder/test.csv"), std::runtime_error);
}
