#include "clock_themes.hpp"

#include <gfx.h>
#include <cmath>
#include <numbers>

namespace smartframe::clock
{
    static void draw_hand(float turns, int length, std::uint8_t green_blue)
    {
        constexpr float turn = 2 * std::numbers::pi_v<float>;
        const float angle = turns * turn;
        const int x = 32 + std::lround(length * std::sin(angle));
        const int y = 32 - std::lround(length * std::cos(angle));
        gfx_draw_line(32, 32, x, y, 255, green_blue, green_blue);
    }

    void draw_hands(const std::tm &local)
    {
        draw_hand((local.tm_hour % 12 + local.tm_min / 60.0f) / 12, 14, 255);
        draw_hand((local.tm_min + local.tm_sec / 60.0f) / 60, 22, 255);
        draw_hand(local.tm_sec / 60.0f, 24, 0);
        gfx_draw_pixel(32, 32, 255, 255, 255);
    }
}
