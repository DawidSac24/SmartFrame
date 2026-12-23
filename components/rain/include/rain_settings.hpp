#pragma once

#include <cstdint>

namespace smartframe::rain
{
    struct rgb
    {
        std::uint8_t r;
        std::uint8_t g;
        std::uint8_t b;
    };

    struct settings
    {
        std::uint8_t min_drops = 15;
        std::uint8_t max_drops = 30;

        std::uint8_t min_length = 3;
        std::uint8_t max_length = 10;

        std::uint8_t min_speed = 20;
        std::uint8_t max_speed = 60;

        std::int8_t min_angle = -30;
        std::int8_t max_angle = 30;

        rgb color{40, 120, 255};
    };
}