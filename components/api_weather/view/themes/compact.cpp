#include "weather_themes.hpp"
#include "gfx.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace smartframe::weather
{
void compact_theme::draw(context &frame, std::uint32_t)
{
    const auto &weather = frame.weather;
    char temp_str[16];
    snprintf(temp_str, sizeof(temp_str), "%.1fC", weather.temperature);
    gfx_draw_text(2, 2, 255, 255, 255, temp_str, FONT_5x8);
    gfx_draw_text(2, 54, 150, 150, 150, weather.main, FONT_5x8);
}
} // namespace smartframe::weather
