#pragma once
#include "api_weather.h"
#include "image_cache.hpp"

namespace smartframe::weather
{
struct context {
    const ui::view &owner;
    ui::panel_cache &cache;
    const weather_dto &weather;
    bool load_icon() const;
};
} // namespace smartframe::weather
