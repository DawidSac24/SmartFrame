#include "spotify_themes.hpp"
#include "gfx.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace smartframe::spotify
{
void default_theme::draw(context &frame, std::uint32_t)
{
    if (!frame.load_cover())
        return;
    gfx_draw_screen(frame.cache.rgb.data());
    if (!frame.track.is_playing) {
        for (int i = 0; i < 4; ++i) {
            gfx_draw_line(26 + i, 26, 26 + i, 38, 255, 255, 255);
            gfx_draw_line(34 + i, 26, 34 + i, 38, 255, 255, 255);
        }
    }
}
} // namespace smartframe::spotify
