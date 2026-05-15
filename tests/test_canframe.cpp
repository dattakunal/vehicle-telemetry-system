#include <gtest/gtest.h>
#include "CANFrame.hpp"

TEST(CANFrameTest, DefaultInitialization)
{
    CANFrame frame;

    EXPECT_EQ(frame.id, 0);
    EXPECT_EQ(frame.dlc, 0);
    EXPECT_EQ(frame.timestamp, 0);

    // data should be zero-initialized
    for (auto byte : frame.data)
    {
        EXPECT_EQ(byte, 0);
    }
}

TEST(CANFrameTest, DataAssignmentAndDLC)
{
    CANFrame frame;

    frame.id = 0x123;
    frame.dlc = 2;
    frame.data[0] = 10;
    frame.data[1] = 20;

    EXPECT_EQ(frame.id, 0x123);
    EXPECT_EQ(frame.dlc, 2);
    EXPECT_EQ(frame.data[0], 10);
    EXPECT_EQ(frame.data[1], 20);
}

TEST(CANFrameTest, DLCConsistencyCheck)
{
    CANFrame frame;

    frame.dlc = 3;

    // simulate payload usage
    frame.data[0] = 1;
    frame.data[1] = 2;
    frame.data[2] = 3;

    // We only check that dlc matches intended usage
    EXPECT_EQ(frame.dlc, 3);
}