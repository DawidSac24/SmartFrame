#pragma once

#include "rain_simulation.hpp"
#include "rain_settings.hpp"
#include "vec2.hpp"

#include <span>

namespace smartframe::rain
{
    struct context
    {
        std::span<const droplet> droplets;

        math::vec2 direction;

        const settings &config;
    };
}