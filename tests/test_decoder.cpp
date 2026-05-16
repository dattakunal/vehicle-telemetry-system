#include <gtest/gtest.h>

#include "CanDecoder.hpp"

TEST(CanDecoderTest, DecodeSpeed)
{
    CanDecoder decoder;
    CANFrame frame;

    frame.id = 0x100;
    frame.dlc = 2;

    // speed = 0x1234 = 4660
    frame.data[0] = 0x34;
    frame.data[1] = 0x12;

    decoder.decode(frame);

    auto telemetry = decoder.getTelemetry();

    EXPECT_EQ(telemetry.speed, 4660);
}

TEST(CanDecoderTest, DecodeRPM)
{
    CanDecoder decoder;
    CANFrame frame;

    frame.id = 0x200;
    frame.dlc = 2;

    // rpm = 0x03E8 = 1000
    frame.data[0] = 0xE8;
    frame.data[1] = 0x03;

    decoder.decode(frame);

    auto telemetry = decoder.getTelemetry();

    EXPECT_EQ(telemetry.rpm, 1000);
}

TEST(CanDecoderTest, DecodeTemperature)
{
    CanDecoder decoder;
    CANFrame frame;

    frame.id = 0x300;
    frame.dlc = 1;

    frame.data[0] = 85;

    decoder.decode(frame);

    auto telemetry = decoder.getTelemetry();

    EXPECT_EQ(telemetry.temperature, 85);
}

TEST(CanDecoderTest, InvalidDLCForSpeed)
{
    CanDecoder decoder;
    CANFrame frame;

    frame.id = 0x100;
    frame.dlc = 1; // invalid

    frame.data[0] = 0x34;

    decoder.decode(frame);

    auto telemetry = decoder.getTelemetry();

    EXPECT_EQ(telemetry.speed, 0);
}