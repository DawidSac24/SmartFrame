#include "rain_themes.hpp"
#include "gfx.h"

#include <cmath>

namespace smartframe::rain
{
    void classic_theme::draw(context &frame, std::uint32_t)
    {
        const auto &color = frame.config.color;

        for (const auto &drop : frame.droplets)
        {
            const float intensity = drop.brightness / 255.0f;

            // Diagonal samples can land on the same pixel. Keep the brighter one.
            int last_x = -1, last_y = -1;
            for (int i = 0; i < drop.length; ++i)
            {
                const auto point = drop.position - frame.direction * i;
                if (point.y < 0 || point.y >= simulation::height)
                    continue;

                // Wrap the trail along with its head, including negative x.
                int x = static_cast<int>(std::floor(point.x)) % simulation::width;
                if (x < 0)
                    x += simulation::width;
                const int y = static_cast<int>(point.y);
                if (x == last_x && y == last_y)
                    continue;
                last_x = x;
                last_y = y;

                const float fade = 1.0f - static_cast<float>(i) / drop.length;
                const float brightness = intensity * fade;
                gfx_draw_pixel(x, y,
                               static_cast<std::uint8_t>(color.r * brightness),
                               static_cast<std::uint8_t>(color.g * brightness),
                               static_cast<std::uint8_t>(color.b * brightness));
            }
        }
    }
}
