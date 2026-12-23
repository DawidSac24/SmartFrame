#include "clock_themes.hpp"

#include <gfx.h>

namespace smartframe::clock
{
    void round_theme::draw(context &frame, std::uint32_t)
    {
        // Fixed hour marks in flash. Only the hands move.
        static constexpr std::uint8_t marks[][4] = {
            {32, 8, 32, 1},
            {46, 9, 48, 5},
            {55, 18, 59, 16},
            {56, 32, 63, 32},
            {55, 46, 59, 48},
            {46, 55, 48, 59},
            {32, 56, 32, 63},
            {18, 55, 16, 59},
            {9, 46, 5, 48},
            {8, 32, 1, 32},
            {9, 18, 5, 16},
            {18, 9, 16, 5},
        };
        for (const auto &mark : marks)
            gfx_draw_line(mark[0], mark[1], mark[2], mark[3], 255, 255, 255);

        draw_hands(frame.time);
    }
}
