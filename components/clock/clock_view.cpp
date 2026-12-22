#include "clock_view.hpp"
#include "gfx.h"

#include <cmath>
#include <ctime>
#include <numbers>

namespace
{
    constexpr float turn = 2 * std::numbers::pi_v<float>;

    void draw_hand(float turns, int length, std::uint8_t green_blue)
    {
        const float angle = turns * turn;
        const int x = 32 + std::lround(length * std::sin(angle));
        const int y = 32 - std::lround(length * std::cos(angle));
        gfx_draw_line(32, 32, x, y, 255, green_blue, green_blue);
    }
}

void smartframe::clock_view::draw(std::uint32_t)
{
    const auto now = std::time(nullptr);
    std::tm local{};
    if (!localtime_r(&now, &local) || local.tm_year < 120)
    {
        gfx_draw_text(17, 28, 255, 255, 255, "--:--", FONT_5x8);
        return;
    }

    // Fixed hour marks in flash. Only the hands move.
    static constexpr int marks[][4] = {
        {32, 8, 32, 1}, {46, 9, 48, 5}, {55, 18, 59, 16},
        {56, 32, 63, 32}, {55, 46, 59, 48}, {46, 55, 48, 59},
        {32, 56, 32, 63}, {18, 55, 16, 59}, {9, 46, 5, 48},
        {8, 32, 1, 32}, {9, 18, 5, 16}, {18, 9, 16, 5},
    };
    for (const auto &mark : marks)
        gfx_draw_line(mark[0], mark[1], mark[2], mark[3], 255, 255, 255);

    draw_hand((local.tm_hour % 12 + local.tm_min / 60.0f) / 12, 14, 255);
    draw_hand((local.tm_min + local.tm_sec / 60.0f) / 60, 22, 255);
    draw_hand(local.tm_sec / 60.0f, 24, 0);
    gfx_draw_pixel(32, 32, 255, 255, 255);
}
