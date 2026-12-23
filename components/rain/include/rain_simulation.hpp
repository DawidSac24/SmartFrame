#pragma once

#include "rain_settings.hpp"
#include "vec2.hpp"

#include <cstdint>
#include <array>
#include <span>

namespace smartframe::rain
{
    struct droplet
    {
        math::vec2 position;
        std::uint8_t speed;
        std::uint8_t length;
        std::uint8_t brightness;
    };

    class simulation
    {
    public:
        static constexpr std::size_t capacity = 32;
        static constexpr int width = 64;
        static constexpr int height = 64;

        [[nodiscard]] static bool valid(const settings &config);

        void reset(const settings &config);

        void update(std::uint32_t elapsed_ms,
                    const settings &config);

        [[nodiscard]] std::span<const droplet> particles() const
        {
            return {droplets.data(), active_count};
        }

        [[nodiscard]] math::vec2 direction() const
        {
            return direction_;
        }

    private:
        void respawn(droplet &drop,
                     const settings &config);

        std::array<droplet, capacity> droplets{};

        std::size_t active_count = 0;

        math::vec2 direction_{};
    };
}