#include "rain_simulation.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>
#include "esp_random.h"

namespace smartframe::rain
{
    namespace
    {
        std::uint32_t random_range(std::uint32_t min, std::uint32_t max)
        {
            return min + esp_random() % (max - min + 1);
        }
    }

    bool simulation::valid(const settings &config)
    {
        return config.min_drops > 0 && config.min_drops <= config.max_drops &&
               config.max_drops <= capacity &&
               config.min_length > 0 && config.min_length <= config.max_length &&
               config.max_length <= height &&
               config.min_speed > 0 && config.min_speed <= config.max_speed &&
               config.min_angle >= -60 && config.min_angle <= config.max_angle &&
               config.max_angle <= 60;
    }

    void simulation::reset(const settings &config)
    {
        // Reject invalid ranges before changing the current simulation.
        if (!valid(config))
            return;

        // Sample an unsigned offset so the range can cross zero.
        const int degrees = config.min_angle + static_cast<int>(random_range(0, config.max_angle - config.min_angle));
        const float angle = degrees * (std::numbers::pi_v<float> / 180.0f);
        direction_ = {std::sin(angle), std::cos(angle)};
        active_count = random_range(config.min_drops, config.max_drops);

        for (std::size_t i = 0; i < active_count; ++i)
        {
            auto &drop = droplets[i];
            respawn(drop, config);
            drop.position.y = static_cast<float>(random_range(0, height - 1));
        }
    }

    void simulation::update(std::uint32_t elapsed_ms, const settings &config)
    {
        if (!valid(config))
            return;

        // Limit jumps after a long frame. At 255 px/s we cross at most one edge.
        const float dt = std::min<std::uint32_t>(elapsed_ms, 100) / 1000.0f;
        for (std::size_t i = 0; i < active_count; ++i)
        {
            auto &drop = droplets[i];
            drop.position += direction_ * (drop.speed * dt);
            if (drop.position.x < 0)
                drop.position.x += width;
            else if (drop.position.x >= width)
                drop.position.x -= width;

            const auto tail = drop.position - direction_ * (drop.length - 1);
            if (tail.y >= height)
                respawn(drop, config);
        }
    }

    void simulation::respawn(droplet &drop, const settings &config)
    {
        drop.position = {static_cast<float>(random_range(0, width - 1)), 0.0f};
        drop.speed = static_cast<std::uint8_t>(random_range(config.min_speed, config.max_speed));
        drop.length = static_cast<std::uint8_t>(random_range(config.min_length, config.max_length));
        drop.brightness = random_range(100, 255);
    }
}
