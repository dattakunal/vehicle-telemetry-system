#pragma once

#include "CANFrame.hpp"
#include "VehicleTelemetry.hpp"

class CanDecoder
{
private:
    VehicleTelemetry m_telemetry;

    static int decode16(const CANFrame &frame)
    {
        if (frame.dlc < 2)
            return 0;

        return frame.data[0] | (frame.data[1] << 8);
    }

public:
    void decode(const CANFrame &frame)
    {
        switch (frame.id)
        {
        case 0x100:
            m_telemetry.speed = decode16(frame);
            break;

        case 0x200:
            m_telemetry.rpm = decode16(frame);
            break;

        case 0x300:
            m_telemetry.temperature = frame.data[0];
            break;

        default:
            break;
        }
    }

    VehicleTelemetry getTelemetry() const
    {
        return m_telemetry;
    }
};