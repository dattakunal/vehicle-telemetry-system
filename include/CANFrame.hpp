#pragma once

#include <array>
#include <cstdint>

constexpr static size_t MAX_DATA_LEN = 8;

struct CANFrame
{
    uint32_t id{};
    uint8_t dlc{};
    std::array<uint8_t, MAX_DATA_LEN> data{};
    uint64_t timestamp{};
};
