#pragma once
#include "api_spotify.h"
#include "image_cache.hpp"

namespace smartframe::spotify
{
struct context {
    const ui::view &owner;
    ui::panel_cache &cache;
    const spotify_track_dto &track;
    bool load_cover() const;
    void get_pixel(int x, int y, uint8_t *r, uint8_t *g, uint8_t *b) const
    {
        const auto *p = cache.rgb.data() + (y * 64 + x) * 3;
        *r = p[0];
        *g = p[1];
        *b = p[2];
    }
};
} // namespace smartframe::spotify
