#include "clock_themes.hpp"

#include <gfx.h>

namespace smartframe::clock
{
    void square_theme::draw(context &frame, std::uint32_t)
    {
        // Fixed hour marks in flash. Only the hands move.
        static constexpr std::uint8_t marks[][4] = {
            {32, 8, 32, 1},
            {48, 4, 49, 1},
            {60, 16, 63, 15},
            {56, 32, 63, 32},
            {60, 48, 63, 49},
            {48, 60, 49, 63},
            {32, 56, 32, 63},
            {16, 60, 15, 63},
            {4, 48, 1, 49},
            {8, 32, 1, 32},
            {4, 16, 1, 15},
            {16, 4, 15, 1},
        };
        for (const auto &mark : marks)
            gfx_draw_line(mark[0], mark[1], mark[2], mark[3], 200, 200, 200);

        draw_hands(frame.time);
    }
}
