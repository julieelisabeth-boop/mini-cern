#include <gtest/gtest.h>
#include <fstream>
#include <string>
#include <vector>
#include "MeasuredCsvWriter.h"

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
TEST(MeasuredCsvWriterTest, HeaderIsFirstLine) {
    {
        MeasuredCsvWriter writer("test_measured_header.csv");
    }
    std::vector<std::string> lines = readLines("test_measured_header.csv");
    ASSERT_EQ(lines.size(), 1u);
    EXPECT_EQ(lines[0], "event,eventType,charge,px,py,pz,layer");
}

// one row per measured particle, plus the header
TEST(MeasuredCsvWriterTest, OneRowPerParticle) {
    {
        MeasuredCsvWriter writer("test_measured_rows.csv");
        MeasuredEvent e(1, EventType::Background);
        e.addParticle(MeasuredParticle(-1, 1.0, 2.0, 3.0, Layer::MuonChambers));
        e.addParticle(MeasuredParticle(1, 0.5, 0.5, 0.5, Layer::Calorimeter));
        writer.writeEvent(e);
    }
    std::vector<std::string> lines = readLines("test_measured_rows.csv");
    EXPECT_EQ(lines.size(), 3u);
}

// a row contains the right values in the right order, with the layer last
TEST(MeasuredCsvWriterTest, RowContent) {
    {
        MeasuredCsvWriter writer("test_measured_content.csv");
        MeasuredEvent e(5, EventType::ZDecay);
        e.addParticle(MeasuredParticle(-1, 1.0, 2.0, 3.0, Layer::MuonChambers));
        writer.writeEvent(e);
    }
    std::vector<std::string> lines = readLines("test_measured_content.csv");
    ASSERT_EQ(lines.size(), 2u);
    EXPECT_EQ(lines[1], "5,ZDecay,-1,1,2,3,MuonChambers");
}

// a missing folder must give a clear error, not an empty file
TEST(MeasuredCsvWriterTest, ThrowsIfFolderMissing) {
    EXPECT_THROW(MeasuredCsvWriter writer("no_such_folder/test.csv"), std::runtime_error);
}